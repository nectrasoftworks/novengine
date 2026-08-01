# Screenshot fidelity: what the real game shows that we don't

Working from sixteen screenshots of the original, compared against our
render. This is the state to pick up from.

Two things are already fixed and committed (see the end). Everything else is
open, and the list below is ordered by what unblocks what.

## Evidence gathered so far

These are established, not assumed. They save re-deriving.

**STR# 2002 "misc strings" is the player-facing message list** — 396
entries. It is the mechanism behind the bottom-left line in the
screenshots. `strdump 2002 1 400` in the scratchpad tooling dumps it.

Two properties that matter for implementing it:

- Messages are *composed from fragments*, not stored whole. "Launching from
  Earth on July 9th, 1177 NC." is `[55]` + planet + `[60] "on"` + date.
  Arrivals pick their leading fragment by *how* you arrived: `[43]` Entering
  the / `[44]` Jumping into the / `[45]` Arriving in the / `[46]` Exiting
  hypergate in the / `[47]` Passing through a wormhole into the, then the
  system, then `[48] "system on"`, then the date.
- The leading fragment is chosen *at random* for flavour. `[55]` Launching
  from / `[56]` Blasting off from / `[57]` Taking off from / `[58]` Leaving
  / `[59]` Departing all say the same thing. Hardcoding one will read as
  subtly wrong over a long session. Use `nov_rnd` so it stays reproducible.

Indices found: 30/31 hyperspace range, 35–42 disable/bomb/jump refusals,
49–54 stellar/escort/hail failures, 61–70 fees and too-far/too-fast
refusals, 126/130/131/132 boarding, 287 "Ship disabled.". Index 131 is
verbatim the line in the boarding screenshot.

**Seven HUD skins ship, not the three the screenshots happen to show:**

```
ïntf 128 Default    ïntf 131 Rebellion   ïntf 133 Pirate
ïntf 129 Polaris    ïntf 132 Auroran     ïntf 134 Vell-os
ïntf 130 Federation
```

One per storyline. `src/main.c` loads 128 and nothing ever changes it. The
bottom decoration art differs per set, not only the colours.

**STR# 129 "Keys" is a keycode→name table, not an action list.** Entry *i*
names Mac virtual keycode *i+7*, for the Mac build's prefs UI. It does not
say which actions exist or what they are bound to, and it does not apply to
the PE at all, which carries its own name table in the executable and uses
PC set‑1 scancodes. The action set came out of the binary instead — see
[docs/re/keys.md](re/keys.md).

## Open tasks

### 1. Target selection — DONE, unblocks 2, 3, 9

The PE's action set is recovered: **[docs/re/keys.md](re/keys.md)** has all
34 rebindable slots, their factory bindings, and the dispatcher site for
each. `search_code` was never needed — `list_xrefs` on the binding globals
plus `disassemble` on each site did it, and `read_bytes` on the PE's own
keycode→name table at `0x005776dc` settled the keycode space (PC set‑1
scancodes, not Mac virtual keycodes). The shipped PDF manual in
`EV Nova/Documentation` then confirmed the action names independently.

Two corrections came out of it: STR# 129 is the *Mac* build's name table
and never carried the slot mapping, and `docs/re/spaceport.md` has the map
and player-info keys swapped.

Implemented: `g_sim.target` holds the selected NPC slot (PE player record
`+0x70`), and `nov_traffic_target_cycle` / `_nearest` / `_valid` in novcore
reproduce `FUN_00461bd0` / `FUN_00462bd0` / `FUN_00462850`, including the
modifiers — shift reverses the cycle, ctrl lets it see your own escorts,
alt lets the nearest search reach a disabled ship so it can be boarded.
Bound to `` ` ``, `R` and `N`, the PE's own keys.

Slot reuse is handled by revalidating on every read through
`nov_target_current()` rather than by a despawn hook, and the target is
cleared wherever the NPC pool is rebuilt. The hail handler no longer uses
its "nearest hostile" stand-in; it hails the actual target.

Still open here: the PE also keeps a *stellar* selection (`+0x6a`/`+0x6c`)
that the star map and the land key share. That is task 7's business.

### 2. HUD target panel — DONE

`FUN_0045f530`, reached through the dirty-flag pump at `0045d320`. Name,
`SubTitle` under it, PICT 3000+gfx composited additively, shield/armour
state bottom-left, government bottom-right, "No Target" (STR# 2002 [349])
when nothing is selected. Screenshot-checked against the original.

Two shïp flags gate the status line, both named verbatim in the Bible:
`0x0100` shows % armour instead of "Shields Down", `0x0200` hides the
state entirely. `SubTitle` was an unparsed C string at disk `+0x6e6`;
`nov_ship` carries it now.

The PE's name chain is a mission ship's own name, then the përs name
(`+0xc8d0`), then the hull class. The përs step is wired; **still open**
is the mission-ship name, which needs the mïsn runtime record we do not
carry. Subtitles have the same three-step chain and only the class step
exists.

### 3. Targeting corner brackets — DONE

`FUN_0042ede0`. The colour does **not** come from the ïntf, as this doc
assumed — it is fixed cicn art, four corners × four states: cicn
10008-10011 red (attacking you), 10012-10015 yellow, 10016-10019 green
(your own escorts and their fighters), 10020-10023 grey (disabled). The
manual calls the second band blue; the shipped art is olive-yellow, so
the art wins.

This needed a cicn decoder, which did not exist — `nov_mapui.c` had a
note about not being able to draw the mission markers for the same
reason. `nov_cicn.c` + `nov-test-cicn`; the trap is that pixelSize is at
PixMap`+0x20` here, not `+0x2c`.

Stellars get them too (`0042eac0`, cicn 10000-10007): band 0 blue for an
inhabited stellar, band 1 green for an uninhabited one — the runtime
`+0x46` that `FUN_004b4220` derives from spöb Flags `0x0020`. Drawing
these replaced the placeholder chrome that used to mark planets: a green
double-rect on the landing target, an orange rect on a landable
neighbour, a grey circle on everything else, none of it in the original.

Stellar selection now exists (PE nav mode 2), so the brackets follow the
actual selection and carry their own convergence flash, as the PE's do.
Keys `1`-`4` and F1-F4 pick the system's nth stellar, `5` picks the
nearest landable one — the PE uses F5 for that, which is this engine's
quick-save, and that is the one deliberate deviation. The nav readout
shows "Stellar Navigation" over the destination, a branch that had been
written but was dead because nothing ever set mode 2.

The land key is selection-driven now, as the PE's is: `L` acts on the
selected stellar, and with nothing selected it selects the nearest usable
one first (`0044e8c0` → `FUN_00462db0`) and lands on that — so pressing
`L` near a planet still works. Its refusals are the PE's own strings.

### 4. Bottom-left message line — DONE, needs more callers

`FUN_0047e2d0` posts, `FUN_0042f1b0` counts down: one slot, 240 ticks
(eight seconds), white 12pt, no queue — a new message replaces the old.
`nov_message_post` plus `post_launch_message` / `post_arrival_message`,
which compose from STR# 2002 with the random lead fragment through
`nov_rnd`.

The judgement call was made as the doc asked: only player-facing text is
routed to the line, and the spawn/weapon diagnostics stay on stdout.

Callers now: launch, hyperspace arrival, the landing refusals
(too-far/too-fast/unable/fee, from `TryLandOrDock`), the hail failures
([53]/[54]), the police-scan contraband line and "Repairs complete".

**Still open:** the disable/bomb/jump refusals ([35]–[42]) and the
hyperspace-range pair ([30]/[31]), whose sites either do not exist yet or
still print developer wording.

### 5. HUD interface set switching — DONE

The trigger did not have to be guessed after all. `FUN_004cda50` picks by
**the hull the player is flying**: the ship's inherent combat government,
else its inherent attributes government, gives a gövt whose `Interface`
field names the ïntf; anything unresolved falls back to 128. The Bible
says the same thing in words — "ID of an ntf resource to use when the
player is flying a ship whose inherent attributes govt or inherent combat
govt is equal to this govt type".

The shipped data confirms it cleanly: every government points at the ïntf
matching its own name, Federation hulls give 130 "Federation Status bar",
pirate hulls 133 "Pirate status bar". Two new parsed fields carry it —
shïp `InherentGovt` (disk `+0x48`, range-decoded into two govt slots) and
gövt `Interface` (disk `+0xac`).

All seven load and each brings its own PICT 700–706, so the bottom
decoration changes with the colours, as the screenshots show.

### 6. Ship info dialog (shipyard Info button) — DONE

The Info button did not exist at all, so there was nothing doing nothing.

It is DLOG 1019 "Shipyard Info + photo" over PICT 8507, a modal drawn on
top of the shipyard: item 7 the full-bleed beauty shot (PICT 20000+id),
item 3 the title bar, item 5 the stats in three columns, item 8 the
standard weapons, item 1 Done. The shipyard's own Info button is DITL 1004
item 10, and its label is STR# 150 [48] "Info". Reachable by clicking it
or with `I`.

Labels are STR# 2002 [229]–[242], not invented — Speed, Accel, Turn,
Guns, Turrets, Space, Length, Mass, Crew, Standard Weapons.

**Still open:** the PE also shows **Length** in metres ([235] + [244]
"m"); we do not parse a length field on shïp, and the row is left out
rather than filled with something else.

### 7. Star map contents — audited, partly done

The audit, piece by piece:

| Piece | State |
|-------|-------|
| Mission destination markers | **Done** — real cicn 15000/15001 art now |
| Right panel: Destination | was already there |
| Right panel: Government | **Done** |
| Border blobs, system dots, links | were already there |
| Selection brackets, zoom, Find, route plotting | were already there (keys, not buttons) |
| Green route **line** with square markers | **missing** |
| Right panel: Legal Status | **missing** — needs a mapping |
| Right panel: Goods Traded, Services | **missing** — needs the system's spöb list |
| "Ports:" / "Navigation Hazards:" lines | **missing** |
| Date bottom-right | **missing** |
| On-screen buttons for the above | **missing** — the actions exist as keys |

Two notes on what "missing" costs. **Legal Status** comes from STR# 134
("No Record" … "Public Enemy"); which entry a record score maps to is a
threshold table nobody has reversed, so the row is left out rather than
guessed. The **mission markers** were placeholder coloured squares with a
comment saying we had no cicn decoder — we do now (task 3), so they draw
the real art.

### 8. Boarding/plunder dialog — DONE, unverified visually

Capture odds and the capture path both existed: `include/nov_board.h` is a
complete model of `FUN_00482940` — the loot roll, the four take actions,
the danger multiplier per action, the scuttle check and
`nov_board_capture_pct`. It had simply never been wired to a UI. `B` used
to resolve the whole boarding in one keypress and despawn the victim.

Now `B` opens DLOG 1011 over PICT 8515 and the boarding is the
conversation the PE makes it: the panel lists what the ship turned out to
be carrying, each take rolls the scuttle check first and then raises the
danger, and Capture Ship rolls against the odds. Buttons for a category
the ship has none of are greyed, not hidden. Strings are STR# 2002 [109],
[110], [111], [112], [7] and [113]; button labels STR# 150 [40]–[44] and
[35].

ModType 25 (marines) is now summed onto the pilot — the capture formula
wanted it and nothing had ever aggregated it.

**Unverified visually:** photographing it needs a disabled ship in range,
which needs a fight; the nearest NPC in the test save is thousands of
pixels away. The entry path is confirmed — `B` with nothing boardable
posts the PE's refusal.

**Still open:** "(Unregistered!)" beside the odds is a CE shareware nag
and is not in STR# 2002; it will be in the `-Reg Strings` resources.

### 9. Hail dialog dressing — DONE

DLOG 1007 "Communications" over PICT 8511, and its DITL maps onto the
screenshot exactly: item 10 the reply text top-left, item 12 the
class/status box under it, items 3/2/1 the three stacked replies, item 11
the 200×200 portrait filling the right half. Button labels are STR# 150
[21]–[23]. Status draws green, as the PE has it.

**Still open:** the three replies all just close the channel. Greetings
and Request Assistance have their own PE paths (the assistance one is the
fee/repair negotiation at `0047f9c0`), and the escort command menu is a
different dialog again.

### 11. Outfitter panel — audited, partly done

The panel, description well, item picture, scroll arrows and Buy all
existed. Added: the **stats block** (DITL 1002 item 9) reading Item Price
/ You Have / Item Mass / Available from STR# 2002 [215]–[218], and the
**status line** (item 3), [219] "Can't have any more!" when the hull will
not take another.

**Still open:** the list is a single column of text rows where the PE has
a **four-column icon grid** with an owned-count badge in each cell and a
red border on the selection. That is the biggest single visual difference
left in the port screens, and it needs the oütf item icons — which
resource holds them has not been established yet.

### 12. Mission briefing modal — DONE

Two different things were conflated here. The *offer* text already drew in
a bordered panel with Accept/Cancel (`LAND_OFFER`) and always had. What
went to stdout was the **post-accept briefing** — Bible `BriefText`, "the
desc to show in the dialog that comes up when you accept a mission" —
which is a separate dësc id at disk +52 that `nov_misn.c` did not parse
at all.

It parses now, and every one that is set resolves to a real dësc (misn 129
→ 5351, 130 → 5352, and so on). Accepting a mission with one shows it in
a wrapped modal with a single Okay, over whatever screen you accepted
from.

**Still open:** the PE builds these panels from PICT 8524–8526, a
three-slice stretchable frame, and we draw our own panel because no
stretch-blit path exists yet. Also unverified visually — the generated
"Ferry Passengers" missions the test save offers have no BriefText, so
reaching one needs a storyline mission.

### 13. Intro story sequence — scoped, not built

Confirmed absent: nothing in the tree draws an intro page, and the PE
side has not been located either. Before building anything, the thing to
find is which resource drives the sequence — the page is a composed
layout (three framed images over blueprint linework, wrapped prose
ending "…Captain."), so it is almost certainly a PICT per page plus a
dësc, sequenced somewhere off the New Pilot path (`00489d70`).

Deliberately left: it is seen once per pilot, and every other item on
this list is seen every session.

### 14. Gambling video — a decision, not a task

A video plays over the landing screen. The original used QuickTime, so this
is media decode rather than UI. Worth deciding to skip deliberately.

## Already fixed

**Target display, brackets and message line** (tasks 2/3/4 above) — see
each entry for what remains.

**cicn decoding.** The PE decodes colour icons for the targeting brackets
and the map's mission markers; we had no decoder, so neither could be
drawn. `nov_cicn.c` with `nov-test-cicn` over all 29 shipped icons.

**Planar PICT decoding.** QuickDraw packType 4 stores a row as colour planes
— all red bytes, then green, then blue — and we read it as interleaved
pixels. Seventy-three PICTs were affected; sixty of them are the per-ship
targeting displays, which rendered as rainbow noise. Also the player-info
panel chrome, which would have looked broken for this reason rather than for
a missing feature. The decoder now has its first test.

**Main screen pilot panel.** Draws the target picture the PE uses rather
than the flight sprite; composites it additively so it is not in a black
box; and draws the panel text in the red pair carried by `cölr` rather than
in pale blue. The earlier justification for using the flight sprite was
written against the corrupt decode, not against the art.

## Missing runtime plumbing

Several of the gaps above are the same two PE runtime tables seen from
different angles — the mïsn runtime and the escort slot array. They are
tracked in **[docs/re/MISSING-RUNTIME.md](re/MISSING-RUNTIME.md)** with
what each one blocks and where its writers are, so the next person to hit
one does not re-derive it. Add to that file whenever a feature has to
approximate because a record is missing.

## A process note

Two agents were launched at these tasks and both were stopped as
unproductive. The reason is worth recording: the tasks above are
*screen-sized outcomes*, not units of work. Handed one, an agent has to
choose its own scope, and that reads as wild exploration because it is.

Compounding it, one was sent to investigate with a tool already known to be
broken (`search_code`), and neither was preceded by the cheap check —
querying the shipped data — that answered two of the open questions in under
a minute.

Before delegating any of these: decompose to something with a definite end
condition, confirm the tools it needs actually work, and check the data
first. The data has been the faster answer every time so far.
