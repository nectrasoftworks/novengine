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
| spïn 607 → rlëD 8020/8021 | **rollover** 136×98 × 7 | frame i = glow for button i; frame 6 = neutral/none |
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

### Rollover glow (`0048c210` + `0048c580`)

- Only active once all slides are done; evaluated at most once per tick.
- Hit test = **pixel-mask** point-in-sprite over button sprites 0..5, first
  match; no hit → target = neutral frame (count−1 = 6).
- Fade level 0..32: target == current → level += 4 (cap 32); target changed
  and level > 0 (16-bit mode) → level −= 4, keep current; level == 0 →
  switch current to target. Full fade-in ≈ 8 ticks.
- Draw: rollover sprite frame = current button index, at cölr rollover pos,
  blended by level/32 (16-bit); other depths draw unblended (`00470ee0`).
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
(`00468450`). Ship thumbnail (shïp gfx index @class+0xa0c) drawn centered at
(cx, cy+280). No pilot → STR# 2002 idx 0x114 centered box (cx±150, cy+310).
Dead pilot → idx 0x115 fmt with name; literal name "Kenny" swaps in a
hardcoded string (`DAT_0056ce68` easter egg).

### Loop niceties (`00486880`)

- Idle throttle: when all slides done and window inactive-ish flags set,
  sleep 30 ticks between iterations.
- Version check (Reggie) once at boot — non-goal for engine.

## Engine mapping (this pass)

- `nov_menu_anim`: PE tick rates (60 fps slides, 5-tick logo), rint stagger,
  slide start/finish events for snd 602/603 cues.
- `nov_menu_hover`: fade state machine as above; neutral = frame 6.
- `nov_menu_xform`: **one** uniform cover transform for art + all positions
  (fixes stretch-vs-cover misalignment); PE itself never scales (Close).
- main.c: rollover spïn 607 loaded + drawn with alpha = level×255/32;
  press/release tracking with frame 1 only while held; snd 600/601 cues.
- Residuals (Close): rect hit-test instead of pixel mask; pilot status
  panel text; splash centered-unscaled; About/Prefs DLOG chrome.
