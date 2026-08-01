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

**STR# 129 "Keys" is a keycode→name table, not an action list.** It maps Mac
virtual keycodes to display names for the prefs UI. It does *not* tell us
which actions exist or their defaults, so it does not answer task 1. Our own
`nov_prefs.c` is a key=value text file of our own design and says nothing
about the original either.

## Open tasks

### 1. Target selection — BLOCKER for 2, 3, 9

The engine has no target concept. `include/nov_keys.h` has thrust, reverse,
left, right, fire, secondary, afterburner, land, hyper, jump, map, hail,
board — and nothing else. Tab is bound to cycling hyperspace destinations.
This is the same gap that forced the hail handler to use "nearest hostile"
as a stand-in during the code review.

Needs the PE's action set and default bindings. **Genuinely blocked**: the
data does not carry them (see STR# 129 above), so this needs Ghidra, and
`search_code` has never finished indexing — it has been "indexing" for
25+ minutes while `decompile_function` works fine. Resolving that is a
prerequisite, not a side quest.

Also needs: a selected-target slot in `sim_state`, cycling that skips
cloaked and dead ships, and clearing when the target dies or the player
jumps. Slot reuse is a live hazard — `traffic_forget_slot` already exists
for exactly this class of dangling reference.

### 2. HUD target panel *(blocked by 1)*

Name in bright text, class subtitle under it, the red targeting picture,
then a status row — "Shield: 100%" and government abbreviation, or
"Disabled" / "Derelict". "No Target" centred when nothing is selected.

Ours (`src/nov_status.c` ~line 500) is text-only and shows the nearest
landable stellar with "approach" / "ready L land", which is a different
thing entirely. The picture half is unblocked: PICT 3000+ decodes correctly
now. Draw it additively — the art marks transparency with black.

### 3. Targeting corner brackets *(blocked by 1)*

Four corner brackets at the target's bounding box, in the interface set's
colour — blue in the screenshot because that shot is on the blue skin, so
the colour comes from the ïntf. They surround stellars as well as ships.
Nothing like this exists today.

### 4. Bottom-left message line

Fully specified — see the STR# 2002 evidence above. Needs a message slot in
the app state, a post function, a decay timeout, drawing bottom-left in
flight and on the map, and routing the player-facing messages to it.

Judgement call to make explicitly: most current `printf`/`nov_log` calls are
developer diagnostics — spawn logs, weapon dumps — and must not appear on
screen. Only what a player is meant to read.

### 5. HUD interface set switching

Plumbing is clear: make the status bar reloadable with a different id, free
the old textures, verify all seven load. What is *not* established is how
the game picks the id — a control bit, a mission field, or something else.
Do not invent it. A working mechanism with the trigger wired to one
clearly-marked site and an honest note beats a guessed rule.

### 6. Ship info dialog (shipyard Info button)

Large modal: full-bleed beauty shot (PICT 20000+id, which
`src/nov_port_ui.c` already knows as a preview fallback), a title bar with
the full name, a three-column stats grid — Speed/Accel/Turn/Shields/Armor/
Guns/Turrets, Space/Cargo/Energy/Length/Mass/Crew, Standard Weapons — and a
Done button. Check first whether our Info button exists and does nothing.

### 7. Star map contents

Several separable pieces: an orange/yellow triangle marking the current
mission's destination system; a green route line with green square markers
along the plotted course; a right-hand info panel with Destination System,
Government, Legal Status, Goods Traded and Services; two lines under the map
reading "Ports:" and "Navigation Hazards:", with the date bottom-right.
Buttons: Hide Borders, Clear Route, Find, zoom, Done.

We already draw border blobs and system dots. Audit each piece against
`nov_mapui.c` before assuming any of it is missing.

### 8. Boarding/plunder dialog

Panel headed "Select what to plunder from this ship:" over Cargo, Credits,
Ammo, Energy rows with amounts, plus "Capture Odds: 0% (Unregistered!)".
Button grid: Energy, Cargo, Ammo, Credits, Capture Ship, Abort — greyed
rather than hidden when there is nothing to take. We have the boarding
logic, so this is likely presentation; check whether capture odds and the
capture path exist at all.

### 9. Hail dialog dressing *(blocked by 1)*

Two columns: message text, a box reading "Class: … (government)" and
"Status: …" with the status in green, then Greetings / Request Assistance /
Close Channel. On the right a large colour portrait — the PICT 5000+ art the
shipyard preview uses.

### 11. Outfitter panel

Four-column icon grid with an owned-count badge in each cell's top-right and
a red border on the selection; description well; large item picture; Item
Price / You Have / Item Mass / Available, and a status line ("Can't have any
more!"). Scroll arrows as two red circles. Buy greys out when unavailable.
Compare against ours before scoping — the panel exists.

### 12. Mission briefing modal

Multi-paragraph wrapped narrative in a bordered panel over the landed
screen, single Okay button. We have the text; it goes to stdout.

### 13. Intro story sequence

A composed page of backstory laid around three framed images over faint
blueprint linework. Ends "…Captain.", so it is the last of a sequence.
Nothing like it exists. Lowest priority: seen once per pilot.

### 14. Gambling video — a decision, not a task

A video plays over the landing screen. The original used QuickTime, so this
is media decode rather than UI. Worth deciding to skip deliberately.

## Already fixed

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
