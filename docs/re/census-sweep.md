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


## The bug class, and the test shape that catches it

Both dead features shared one shape: **the parse was right and the effect
was dead**, because two sides of a comparison used different id
conventions. Parse-level tests cannot see that — they check what a record
decodes to, never whether anything downstream matches it.

Two changes so it cannot recur quietly:

1. **`nov_char_apply_legal` is now a function**, not inline in the caller,
   so the seeding can be tested end to end: build a legal map, apply a
   template, assert a record actually changed. Same for ranks — the price
   test now goes through `nov_rank_parse` rather than constructing the
   record by hand, which is precisely what let the old test stay green.
2. **Id conventions are audited.** Every `>= 128` in `src/` is a validity
   check ("below 128 means unset"), which is correct. The only rebases left
   are `chär` ShipType and System1-4, which become indices and are turned
   back into resource ids with `128 + idx` at the point of use. Government
   ids are raw 128-based everywhere: sÿst `+102`, spöb `+20`, ränk `+0x02`,
   chär `+0x0e`, mïsn CompGovt `+0x2e`, and `nov_govt_get` indexes by them.

A fixture note worth keeping: a zeroed `nov_govt_table` makes every
government allied with every other, because class 0 matches ally 0. Real
gövt records use -1 for unused class/ally/enemy slots. Both effect tests
build the table with `fixture_govt` for that reason — a zeroed one hides
exactly the mismatch the test is there to find.


## Second sweep: the UI and audio paths

The table sweep only sees functions that touch game state. A function could
affect the game without touching those tables — a UI or audio path. So a
second sweep with a different criterion: extract every printable string in
`.rdata`/`.data` (**1106**), find code references to each, and map them to
the containing function.

**281** functions reference a string. Subtracting everything already cited
in `docs/re/` or `src/`, and everything above `0x4d0000` (the MSVC runtime),
leaves **50** in the game's own address range.

Forty-two of the fifty are **SpriteWorld** — the Mac sprite library the CE
port links in, which names itself in its own assertions: `SpriteWorld.c`,
`SpriteFrame.c`, `SpriteLayer.c`, `BlitPixieInterface.c`,
`SpriteWorldUtils.c`, `SpriteCompiler.c`, `SWParticles.c`. That is rendering
infrastructure SDL replaces wholesale, not game logic.

Of the remaining eight:

| Function | What it is | Verdict |
|---|---|---|
| `0x488080` | `"reggie version check returned nil"`, `"latest version is "` | Ambrosia's online registration/version check. Not game logic, and the service no longer exists. |
| `0x49d7c0` | `"9:Nova Files:%s"`, `"9:Nova Plug-ins:%s"` | resource path building — `nov_store_load_game_dir` |
| `0x4bd090` | writes `"9:EVNova.ini"` | a CE-port settings flush. The shipped `EVNova.ini` is **entirely commented out** — it is a template recording the Mac key-binding resource 129. `nov_prefs` fills the same role. |
| `0x4ab9d4` | `"creating scratch frames"` | sprite buffer allocation |
| `0x4abd8d` | `"error loading color table, ID "` | cölr loading, which we have |
| `0x4b0a30` | stellar sprite PICT→RLE conversion errors | we load spïn→rlëD directly |
| `0x46f500` | `" - failed or has no resource fork"` | resource-fork error path |
| `0x46fa30` | `"%8i iterations %8i ms %8.1f ms average"` | the profiler's own dump, which we have |

**`SWParticles` has zero callers** — dead library code linked in and never
used by EV Nova. Nothing to port.

So the second criterion finds no game-logic gap. Together the two sweeps
cover every function that touches game state *or* references a string,
which is every path that can produce observable behaviour.
