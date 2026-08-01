# Main screen (R16 deepen) — PE reverse

**Date:** 2026-07-29 · **Confidence:** A (decomp + disasm + DAT/const reads)
**PE anchors (renamed in Ghidra project `session`):**
`MainScreenLoop` `00486880` · `MainScreenPrepare` `00486790` ·
`MainScreenTitleDraw` `00488380` · `MainScreenLoadAnims` `0048bc90` ·
`MainScreenAnimTick` `0048bfb0` · `MainScreenDrawAnims` `0048c3c0` ·
`MainScreenHoverTick` `0048c210` · `MainScreenRolloverDraw` `0048c580` ·
`MainScreenCompose` `004873b0` · `MainScreenClickTrack` `004861b0` ·
`MainScreenAction` `00486ed0` · `MainScreenHotkeys` `004872a0` ·
`MainScreenLoadSounds` `0048b250` · `SplashDraw` `004aaf60`.

## Assets

| Resource | Content | Notes |
|----------|---------|-------|
| PICT 131 | splash | drawn **centered, unscaled** on black (`004aaf60`) |
| PICT 8000 | title 1024×768 | centered on window; art origin = window center − (512, 384); **resting buttons are baked into this art** |
| spïn 606 → PICT 8010 | logo strip 654×209 × 7 | random flicker |
| spïn 607 → rlëD 8020/8021 | **rollover panel** 136×98 × 7 | fixed-position icon display: frame i = full icon art for button i (0 = DNA/new-person, 1 = person+up-arrow, 5 = question mark, …); frame 6 = neutral glyphs |
| spïn 600–605 → rlëD 8050–8055 (+masks 8060–8065) | buttons ~120×61 × 2 | frame 0 idle, frame 1 **pressed** (mouse-down only) |
| spïn 608–610 → PICT 8030–8032 | slide strips ~350×64 × 11/10/11 | one strip per button **row** |
| cölr 128 | layout | see offsets below |
| snd 600–603 | press / release / slide-start / slide-end | volumes: press+release **10**, slides **50** (`0048b250`, call sites) |
| STR# 2002 | main-screen text | 0x113 dead-msg, 0x114 no-pilot, 0x115 deceased-fmt, labels 0xfb/0xff/0x100/0xfe/0xfc/0x116/0x117, 0x18c unknown-system |

### cölr 128 offsets (BE i16, disasm `004c6750`–`004c6b10`)

| Offset | Field |
|--------|-------|
| +0x72 … +0x89 | 6 × button (x, y) pairs — CE: (349,400) (344,464) (345,528) (555,401) (581,464) (580,528) |
| +0xe0/+0xe2 | logo (191,162) |
| +0xe4/+0xe6 | **rollover** position |
| +0xe8 … +0xf2 | 3 × slide (x, y) — (343,399) (337,462) (337,526) |

All positions are art-relative; screen pos = art origin + value. PE never
scales the art (small windows get ±60 px nudges in `00488380`).

## Behavior (all timing in Mac ticks = 1/60 s)

### Slides (`0048bc90` init, `0048bfb0` tick)

- Start staggered: `pos[0] = −1`; `pos[i] = round(pos[i−1] − count[i−1] × 0.5)`
  (0.5 = `DAT_00575938` double; ROUND is x87 half-even → CE counts 11/10/11
  give −1, −6, −11).
- Advance **+1 frame per tick** (60 fps), all three in the same tick loop.
- Frame 0 reached → play snd 602 vol 50; last frame reached → snd 603 vol 50.
- pos ≥ count → set 32000 (done). Any mouse click while sliding snaps all
  three to 32000 + full redraw, then the click still hit-tests.
- Buttons i and i+3 are drawn only once slide i is done (`004873b0`):
  rows = (New+Enter), (Open+Prefs), (Quit+About).

### Logo (`0048bfb0`)

Every **5 ticks**: frame = random(frame_count), rerolled until ≠ previous
(do-while). Random flicker, not a cycle.

### Rollover panel (`0048c210` + `0048c580`)

- Only active once all slides are done; evaluated at most once per tick.
- Hit test = **pixel-mask** point-in-sprite over button sprites 0..5, first
  match; no hit → target = neutral frame (count−1 = 6).
- Fade level 0..32: target == current → level += 4 (cap 32); target changed
  and level > 0 (16-bit mode) → level −= 4, keep current; level == 0 →
  switch current to target. Full fade-in ≈ 8 ticks.
- Draw: rollover sprite frame = current button index, at cölr rollover pos,
  blended by level/32 (16-bit); other depths draw unblended (`00470ee0`).
  The frames are ~full-coverage images (93–100 % non-black), so this is a
  small display panel cross-fading between per-button icons and the neutral
  glyph art — **not** a glow outline over the buttons.
- Buttons themselves are **never** highlighted on hover — hover feedback is
  exclusively this sprite. Boot-with-pilot (skip-anim) pre-sets level=32.

### Click tracking (`004861b0`)

1. Mouse-down: pixel-mask hit; miss → nothing.
2. Hit: snd 600 vol 10; redraw hit button with **frame 1**, others frame 0.
3. While button held: rollover keeps ticking; dragging onto a different
   button re-presses it (snd 600 + frame 1, restore old to frame 0);
   dragging off all buttons plays snd 601 (cancel-feel).
4. Release on a button → that action; release also plays snd 601.

### Actions (`00486ed0`) / hotkeys (`004872a0`)

| # | Key | Action | PE details |
|---|-----|--------|-----------|
| 0 | n | New Pilot | if pilot loaded: confirm ALRT STR# 0x8c idx 8 first; `FUN_00489d70` |
| 1 | o | Open Pilot | file dialog `004c9e90`; prepare universe + per-syst init; avail-mission timers re-roll `random(70)+70` |
| 2 | q | Quit | saves window-pos pref (id 0xf) |
| 3 | e | **Enter Ship** | blocked (error snd `DAT_0059156c` vol 10) when no pilot or pilot dead |
| 4 | p | Preferences | `00488650` |
| 5/6 | a | About | `00486120` |
| — | x | debug: prompt string → control-bit set-expr via `FUN_004444f0(0,-1)` (**R4 lead**) |

### Pilot status panel (`004873b0`, pilot loaded && alive)

Text rows relative to art center (cx=center x, cy=center y): left column
labels at cx−190, values cx−185; right column labels cx+120, values cx+125;
rows y = cy+250 … cy+346 step 12. Content: pilot name, ship class name +
subtitle, current system (0x18c fallback), combat rating (`00469030`), date
(`00468450`). Ship thumbnail: target picture **PICT 3000+gfx** where gfx =
shïp gfx index @class+0xa0c (`FUN_004aeda0`: own resource index n when PICT
3000+n exists, else fallback index @+0xa08; shipyard pic id @+0xa0a =
5000+n likewise). Drawn via the `DAT_00596d44` PicHandle table, QuickDraw
mode 0x22 (**addOver** — additive over the art), horizontally centered on
cx, top edge at cy+280. No pilot → STR# 2002 idx 0x114 centered box
(cx±150, cy+310).
Dead pilot → idx 0x115 fmt with name; literal name "Kenny" swaps in a
hardcoded string (`DAT_0056ce68` easter egg).

### Loop niceties (`00486880`)

- Idle throttle: when all slides done and window inactive-ish flags set,
  sleep 30 ticks between iterations.
- Version check (Reggie) once at boot — non-goal for engine.

## Dialogs (PE Mac DLOG/DITL → custom widgets)

PE drives these with the Mac Dialog Manager (`FUN_004cf760` NewDialog,
`FUN_004cfdd0` ModalDialog, `FUN_004cfd40` SetControlValue, ALRTs via
`FUN_004977d0`). The engine has no Dialog Manager, so `nov_dialog`
(clean-room) supplies label/button/checkbox/radio/edit/stepper/list items
with PE-local coordinates, and `main.c` draws them.

### Preferences — `00488650`, DLOG/DITL **4003** ("new prefs dialog")

26 DITL items; the engine reads the real resource for **labels and rects**
(falls back to a two-column grid when absent):

| DITL | Kind | Item | PE global | Engine field |
|-----:|------|------|-----------|--------------|
| 1 | Button | OK | — | `NOV_DLG_ACT_OK` |
| 2 | Check | Share Processor Time | `DAT_005914d6` | `share_cpu` |
| 4/5 + 6/7 | Text + arrows | Sound Volume (STR# **136** 1..9) | `DAT_005914e2` | `volume` 0..8 |
| 8 | Check | Intro Music | `DAT_005914d0` | `intro_music` |
| 9 | Check | QuickTime Movies | `DAT_005914d3` | `qt_movies` |
| 10 | Check | Smoke Trails | `DAT_005914d5` | `smoke_trails` |
| 11 | Check | Run in a window | `DAT_005914d9` | `windowed` |
| 12–15 | Check | Ship Animations / Engine Glows / Running Lights / Weapon Effects | `DAT_005914da/db/dd/dc` | `ship_anims`, `engine_glows`, `running_lights`, `weapon_fx` |
| 16 | Button | Key Settings → DITL 4002 | — | live: opens the key dialog (`build_keys_dialog`) |
| 18 | Check | Parallax Starfield | `DAT_005914d7` | `parallax` |
| 20 | Check | Ambient Sounds | `DAT_005914de` | `ambient_snd` |
| 21 | Check | Hyperspace Effects | `DAT_005914e0` | `hyper_fx` |
| 22 | Check | Check For Updates | `DAT_005914e1` | `check_updates` (engine never phones home) |
| 23/24 + 25/26 | Text + arrows | Brightness (STR# **139**) | `DAT_005914e4` 0..6 | `brightness` |

PE marks `DAT_007d1fa2` when windowed/graphics prefs change (restart-needed
flag) — the engine applies them live instead. Settings persist to
`<data>/Pilots/prefs.txt`; OK saves + applies, Cancel reloads from disk.

**Applied in-engine:** Engine Glows (skips glow draw), Sound Volume (0 mutes
cues via `nov_sound_set_volume`), Brightness (frame dim in `present_frame`,
PE uses a gamma ramp), Run in a window (`SDL_SetWindowFullscreen`). The rest
are stored and surfaced but have no engine consumer yet.

### New Pilot — `00489d70` → dialog `0048a7e0`

PE seeds a **random** pilot name and ship name from STR# **128**: pilot
name = idx `random(3)+1` (CE: Shane Merrol / Cade Connelly / Goroth
Obarskyr), ship name = idx `random(3)+4` (Hunter / Hawkeye / Maverick) —
one pick from three candidates each, re-rolled on **every** New Pilot
entry. The dialog then collects name / ship name / gender, and
`FUN_00497900` runs a 0x40-length name entry for the **pilot file**, whose
default is idx `random(3)+7` (Ring of Glory / Snowy Owl / Cardinal
Virtue). Results land in `DAT_005997cc` (pilot), `DAT_005999cc` (ship),
`DAT_00734c1c` = (first char lowercased == `m` → 1) gender, and
`DAT_00596d2f` = strict play. Strict play matters for physics:
`GetMaxSpeed` skips the ×1.5 player bonus when it is set
([afterburner.md](afterburner.md)). New pilot also resets outfit counts,
per-system visited flags, shields/armor/fuel to max, and re-rolls mission
availability timers.

Engine: dialog collects the same four values into `nov_pilot`
(`name`, `ship_name`, `gender`, `strict`), persisted as **NOVP v3**.
Defaults re-roll random STR# 128 picks (idx 1–3 / 4–6) on every entry,
as PE does. The pilot-**file** name is a fifth dialog field (default idx
7–9, re-rolled too); OK writes `Pilots/<file>.npil` immediately —
creating `Pilots/` on demand — and F5/F9 stick to the active file, as
does Open. No fixed slot remains.

### Open Pilot — `004c9e90`

PE calls `GetOpenFileNameA` **unconditionally** — an empty pilots folder
still shows a picker you can cancel; on success it prepares the universe and
returns to the main screen. Engine: scrollable list of `Pilots/*.npil`
with Open/Cancel; `nov_menu_decide` therefore always reports `open_save`.

### About — `00486120`

PE builds a text blob and shows it (plus a Konami-style easter egg on
`0x2a`/`0x36`). Engine: static credits box, OK to close.

### Confirms — ALRT STR# **140**

Index 8 "There's already a pilot file loaded. Are you sure you want to create
a new one?" gates New over a loaded pilot; index 10 "Are you sure you want to
quit?" is PE's quit confirm. Engine reads the strings from the resource with a
built-in fallback.

## Engine mapping (this pass)

- `nov_menu_anim`: PE tick rates (60 fps slides, 5-tick logo), rint stagger,
  slide start/finish events for snd 602/603 cues.
- `nov_menu_hover`: fade state machine as above; neutral = frame 6.
- `nov_menu_xform`: **one** uniform cover transform for art + all positions
  (fixes stretch-vs-cover misalignment); PE itself never scales (Close).
- main.c: rollover spïn 607 loaded + drawn with alpha = level×255/32,
  neutral frame when idle (arrow-key selection shows an icon until the
  mouse moves — engine keyboard aid; PE has hotkeys only);
  press/release tracking with frame 1 only while held; drag re-press
  (snd 600) and drag-off cancel cue (snd 601); snd 600/601 cues.
- main.c: pixel-mask hit-testing (`menu_hit_mask6`) against frame-0 alpha
  of the button rlëDs — PE SpritePtInMask `00475e20`; rect fallback only
  when sprites are absent (text menu).
- main.c: pilot panel with STR# 2002 labels, PICT 3000+idx ship thumbnail
  (additive, centered cx / top cy+280), no-pilot notice idx 0x114; splash
  drawn bare (no engine hint text); hotkey bar only in text fallback.
- main.c: New Pilot defaults re-roll STR# 128 idx 1–3 / 4–6 per entry.
- Residuals (Close): pilot-file name prompt (STR# 128 idx 7–9 default;
  engine saves to a fixed slot); dead-pilot 0x115/Kenny panel string
  (engine has no loaded-but-dead state); About/Prefs DLOG chrome.
