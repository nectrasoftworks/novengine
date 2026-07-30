# Whole-binary census sweep

The scorecard tracks 63 curated PE roots. That says those are matched; it
does not by itself say no *untracked* function hides behaviour we lack.
This is the sweep that checks.

## Method

1. Enumerate every function: **3207** `FUN_*` symbols.
2. Find the ones that touch game state, by locating references to the
   twelve runtime tables — ship `DAT_005912a0`, shipclass `a4`, spöb `a8`,
   sÿst `b0`, wëap `b4`, shot `bc`, oütf `c8`, gövt `d0`, përs `d4`,
   asteroid `d8`, mïsn `DAT_005914b4`, ränk `DAT_005914c4` — and mapping
   each hit back to its containing function. That gives **387**.
3. Subtract everything cited anywhere in `docs/re/` or in `src/` comments:
   **310** already examined, leaving **77** never looked at.
4. Decompile all 77 and triage.

## Result

Of the 77, exactly one contains a user-facing string, and it was a real
gap: **`00440930` MissionFail**.

```c
MissionFail(slot):
    run OnFailure (mïsn runtime +0x4e9)
    if (CompGovt != -1)
        for every system owned by CompGovt:
            record -= (CompReward + 1) / 2        /* half, rounded up */
    clear the active flag
    if (+0x3f != -1) show the failure text
```

We ran OnFailure and nothing else — CompGovt and CompReward were not even
parsed. Disk offsets pinned across all 791 CE missions: **CompGovt at
+0x2e** (-1 or 128..176, i.e. raw government ids) and **CompReward at
+0x30** (-200..50). Now implemented.

The other 76 are helpers with no strings whose behaviour is already covered
elsewhere — e.g. `0041ba80` is system population, which is
`nov_traffic_spawn_system` here.

## The bug this sweep exposed

Chasing CompGovt's id convention turned up that **PE rebases government ids
by -0x80 at load** (`004bdcdd`: valid 0x80..0x17f, else -1) so its runtime
tables are 0-based, whereas ours keep the raw 128-based ids and
`nov_govt_get` indexes by them. Our `chär` and `ränk` parsers were
faithfully copying PE's rebase — which made them compare 0-based ids
against 128-based ones and **match nothing**. The chär starting legal
record and every rank price modifier were silently dead. Both fixed to keep
raw ids, with the reason recorded at each site so nobody "corrects" them
back toward the PE.

That is the argument for sweeping rather than trusting the scorecard: the
scorecard rows were green while two shipped features did nothing.
