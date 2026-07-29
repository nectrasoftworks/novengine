# Playability gaps inventory (docs-first)

**Date:** 2026-07-29  
**Rule:** classify PE-complete vs RE-first **before** `src/` edits.  
**Census:** terminal 3281 (`FUNCTION-CENSUS.md`).  
**Sources:** Nova Bible, CE blobs (`EV Nova/Nova Files`), PE decomp/MCP (`FUN_00416100`, `FUN_00486880`, `FUN_00486ed0`, `FUN_004872a0`, …), shipped engine read-only audit.

Legend:

| Class | Meaning |
|-------|---------|
| **PE-complete** | Enough PE/Bible/CE facts to implement clean-room without inventing constants |
| **Close** | Implementable MVP; PE chrome/exact DAT optional |
| **RE-first** | Missing PE fact; do not invent |

---

## Summary matrix

| Gap | PE / Bible anchors | Engine today | Class | Next implement step |
|-----|-------------------|--------------|-------|---------------------|
| **Main menu / boot** | splash 131→title 8000; `00486ed0` n/o/q/e/p/a; spïn 600–610; cölr128 | `MODE_MENU` + `nov_menu_*` + logo/slides/6 buttons + prefs/about | **Match** | Full PE main screen; no deferrals |
| **Escort form-up** | Max 6 (`00468920`); parent escort `ship+0x9a`; wingman FOF; form-up distance **not** PE-exported | Thrust toward player if `dist>80` while CRUISE → looks like orbit | **Close** (geometry MVP) | Slot offsets + match heading/speed; keep 80 px as documented interim |
| **NPC traffic spawn** | Syst dude list @+68; `nov_traffic_spawn_system` exists | **Never called** from `main.c` (only escorts) | **PE-complete** | Call spawn after start / leave land / hyper |
| **Radar FOF color** | NPC `fof` + escort `role=1`; intf bright/dim radar | All NPC dots hardcode red `(220,60,50)` | **PE-complete** | Color by FOF/role (friendly green, hostile red, neutral yellow) |
| **dësc `{b…}` / G / P** | Bible dual-string grammar; CE fixture license desc | Only `<PN>`-style tokens; raw `{b424…}` garbles UI | **PE-complete** | Expand `{bN}/{!bN}/{G}/{P}` in `nov_desc_expand` + bits ctx |
| **Shipyard gates** | Bible Availability/Require/Flags3/BuyRandom; CE Availability @**+108** | Tech-only in `nov_port_build_ships` | **PE-complete** (Avail + tech + BuyRandom0); Require **Close** once Contribute parse lands | Gate list like outfits; parse Availability@108 |
| **Radio / hail** | HandleShip person/hail branch; person table stride `0x794` | No hail/chatter path | **RE-first** | Export hail string source / trigger before implement |

---

## 1. Main menu / boot path — **PE-complete**

### PE call chain (confidence A)

`FUN_00416100` (engine boot / init):

1. Load data, prefs, tools, sounds, sprites, missions  
2. `"showing splash screen"` → `FUN_004aaf60` — PICT **`0x83`** (131)  
3. `"initializing main screen"` → `FUN_00486790` (layout) + later `FUN_00486880`  
4. `"opening last pilot file"` → `FUN_004ca120` (auto-open last path if present)  
5. `"doing main screen"` loop until exit flag  
6. `"main screen disposed"` → proceeds into game

### Main screen loop — `FUN_00486880`

- `"preparing main screen"` / `"setting up main screen graphics"` / `"doing main screen"`  
- Graphics: `FUN_00488380` loads **PICT 8000** title art; `FUN_0048bc90` logo **0x25e** + button slides **0x260+**  
- Loop `while (DAT_00596d39 == 0)` — event/hit-test → `FUN_00486ed0(action)`

### Menu actions — `FUN_00486ed0(param)`

| param | Hotkey (`FUN_004872a0`) | Behaviour (PE) |
|------:|-------------------------|----------------|
| 0 | **`n`** | **New pilot** — if no pilot loaded (`DAT_00596d28==0`) start immediately; else confirm STR# `0x8c` idx 8 then `FUN_00489d70` |
| 1 | **`o`** | **Open pilot** — `FUN_004c9e90`, set pilot loaded, prepare universe/missions |
| 2 | **`q`** | **Quit** — `DAT_00596d39 = 1` |
| 3 | **`e`** | Options / related (when pilot gate allows) |
| 4 | **`p`** | `FUN_00488650` (prefs path) |
| 5–6 | **`a`** | `FUN_00486120` (extra main-screen actions) |

Labels themselves are STR#/PICT chrome (not plain ASCII in the PE image).

### Engine today (R16 Match)

- Boot: splash PICT 131 → title PICT 8000 + spïn 600–605 buttons (cölr 128 positions) + logo 606 + slides 608–610 (`nov_menu_anim_*`).
- Actions: n/o/q/e/p/a via `nov_menu_decide` (New/Open/Quit/Resume/Prefs/About).
- Prefs/About: modal overlays (PE `00488650` / `00486120` entry points; full DLOG chrome not required for Match).

### Done criteria

- Boot enters menu mode; New → char defaults → space; Open/Continue → load NOVP if present → space; Quit exits.  
- Six PE button spins + logo + slides load; no main-menu “deferred” residual on scorecard.  
- Smoke/log shows menu→space transition.

---

## 2. Escort form-up vs orbit — **Close** (geometry MVP)

### PE / Bible

| Fact | Source | Confidence |
|------|--------|------------|
| Max 6 escorts | `FUN_00468920` | A |
| Escort DITL 1012 | `FUN_00446150` | A |
| Parent escort link | ship `+0x9a` (GAME-LOOP) | A |
| Wingman fights hostiles, friendly FOF | engine docs + AI_Routines role | B |
| **Formation slot offsets / hold distance** | **not exported** in census notes | — |

### Engine today (`nov_traffic_step` wingman CRUISE)

```
if dist > 80: turn toward player, thrust = 1
else: idle thrust
```

No lateral slot, no match player velocity/heading when in band → perpetual approach/overshoot reads as **orbit**.

### Classification

- **PE-complete:** escort is wingman (role=1), engages hostiles, does not attack player, respawns with fleet.  
- **Close / interim constants:** form-up distance **80 px** (already in `escorts.md`); slot offsets = clean-room fleet diamond (document as non-PE).  
- **RE-first:** exact PE formation matrix / escort scale in GetMaxSpeed NPC path.

### Done criteria

- With no hostiles, escort holds within ~80–120 px of a **slot** relative to player (not continuous circling).  
- Unit test on shipped `nov_traffic_step` / AI path.

---

## 3. NPC traffic spawn — **PE-complete**

### PE / data

- System dude IDs: syst blob **+68**, 8× i16 (engine already reads in `nov_traffic_spawn_system`).  
- Dude → first ship via dude resource (engine `dude_first_ship`).  
- Special mission ships: `nov_misn_spawn_specials` (Match R7).

### Engine today

| Call site | Present? |
|-----------|----------|
| `nov_traffic_spawn_system` definition | **yes** (`src/nov_traffic.c`) |
| Call from `main.c` on start / land leave / hyper | **no** (only `nov_escort_spawn_in_space`) |
| Heuristic FOF on traffic ships | yes (even-id friendly heuristic — govt matrix still deferred) |

### Classification

- **PE-complete** to wire spawn (API + syst dudes exist).  
- Full govt hostility matrix remains later (**Close** FOF heuristic OK for play).

### Done criteria

- After enter system, `traffic` has ≥1 non-escort NPC; test invokes shipped spawn.

---

## 4. Radar FOF coloring — **PE-complete**

### Engine today (`nov_status.c` `status_draw_radar`)

- Stellars: intf bright radar color.  
- Player: green.  
- **All** live NPCs: fixed `SDL_SetRenderDrawColor(ren, 220, 60, 50, 255)` — ignores `npc.fof` and `role`.

### PE / design facts

- Escorts spawn with `FOF_FRIENDLY`, `role=1`.  
- Traffic uses `NOV_FOF_*`.  
- Exact PE RGB table for radar blips: **not** exported → use readable friendly green / hostile red / neutral amber (**Close** colors).

### Classification: **PE-complete** (logic) / **Close** (palette)

### Done criteria

- Escort dots not hostile-red; hostiles red; friendlies green (or intf-derived).

---

## 5. dësc flag strings `{b…}` / G / P — **PE-complete**

### Bible (A)

Mutable dësc sequences:

```
{bXXX "string one" "string two"}
{!bXXX "…" "…"}
{G "male" "female"}
{P "registered" "unregistered"}
```

- Bit true (after optional `!`) → first string; else second (or empty if omitted).  
- No compound bit tests inside `{}` (unlike control-bit test expressions).  
- Escaped `\"` inside strings allowed.

### CE fixture (on-disk)

From `Nova Data 3.rez` outfit desc:

```text
Requires: Missile Weapons License{b424 "You stare at this item, and the others around it, for several long, sad moments, knowing that you may never be able to buy any of them ever again." ""}
```

When bit **424** is clear, the long stare clause must **disappear** (second string empty). When set, full sentence appears. Unexpanded `{b424…}` is what produces the reported garble/truncation (“may never bea…”).

### Engine today

- `nov_desc_expand`: mission tokens `<PN> <PAY> …` only.  
- Port UI expands mission briefings; outfit/ship desc often draws raw `desc.text`.

### Done criteria

- Expand fixture with bit 424 off → no stare clause, no `{` left.  
- Bit 424 on → full stare text.  
- Same for `{G…}` / `{P…}` with ctx flags.

---

## 6. Shipyard availability gates — **PE-complete** (core) / **Close** (Require mask)

### Bible (A)

| Rule | Effect |
|------|--------|
| TechLevel | Must match spob tech / special tech |
| **Availability** | Control-bit test; false → cannot buy; Flags3 **0x0100** → hide if false |
| **Require** × player **Contribute** (ship+outfits) | 64-bit AND match; Flags3 **0x0200** → hide if unmet |
| **BuyRandom** | 0 → never for sale |
| AppearOn | Dude spawn only (not shipyard list) |

### CE ship blob (1860 bytes) — scanned

| Offset | Field (observed) | Example |
|--------|------------------|---------|
| +46 | TechLevel | Fed ships tech 14 |
| +48 | Cost i32 | |
| +74 | Flags | |
| **+108** | **Availability** C string (255-byte field) | Fed Destroyer `b78 & P30`; Mod Starbridge `!b424 & P30`; Shuttle empty |
| +363 | AppearOn (255) | Fed Destroyer `!b333` |
| +618 | OnPurchase (255) | often `b8888` placeholders |
| +976 | OnCapture / further set expr | |

Require/Contribute u32 pair disk offsets: **not locked this pass** (binary fields before +108 need EVNEW-aligned confirmation). Implement **Availability + tech + BuyRandom≠0** first; add Require when offsets confirmed.

### Engine today

`nov_port_build_ships`: cost>0 + `nov_spob_offers_tech` only — **no** Availability, Require, BuyRandom, Flags3.

Outfits already gate Availability in `nov_port_build_outfits` (R8 Match).

### Done criteria

- Ship with Availability `b78 & P30` omitted without bits; present with bits.  
- Tech gate unchanged.  
- Tests call shipped `nov_port_build_ships` with pilot bits fixture.

---

## 7. Radio / hail — **RE-first**

| Evidence | Status |
|----------|--------|
| HandleShip person/hail branch; person table `DAT_005912d4` stride `0x794` | Named only |
| Hail dialogue tables / STR# mapping | **not exported** |
| `"hail"` plain string in PE image | absent |

**Do not invent chatter.** Deepen PE person hail path or mark residual RE-first on scorecard.

---

## Engine wiring map (read-only audit)

| Area | Locus | Gap |
|------|-------|-----|
| Boot modes | `src/main.c` + `nov_menu.*` | `MODE_MENU` + PE n/o/q + PICT 8000 |
| Traffic spawn | `nov_traffic_spawn_system` | unused from main |
| Escort AI | `nov_traffic_step` wingman branch | form-up incomplete |
| Radar | `nov_status.c` | FOF ignored |
| Desc | `nov_desc_expand.c` | no `{b}/{G}/{P}` |
| Shipyard | `nov_port_build_ships` | tech only |
| Radio | — | missing |

---

## Implementation order (after this inventory)

1. dësc `{b}/{G}/{P}` + fixture test (pure library, unblocks port copy)  
2. Shipyard Availability@108 + tech (+ BuyRandom when parsed)  
3. Wire `nov_traffic_spawn_system` on enter-system paths  
4. Radar FOF colors  
5. Escort form-up slots (Close geometry)  
6. Main menu mode (PE action set)  
7. Radio: leave RE-first unless PE deepen succeeds  

---

## Scorecard IDs (to add when implementing)

| ID | Topic | Disposition now |
|----|-------|-----------------|
| R16 | Main menu MODE_MENU | **Match** — 6 buttons + logo/slides + n/o/q/e/p/a; no deferrals |
| R17 | Escort form-up slots | Close |
| R18 | Traffic spawn call sites | PE-complete → implement |
| R19 | Radar FOF colors | PE-complete → implement |
| R20 | dësc bit dual-strings | PE-complete → implement |
| R21 | Shipyard Availability/Require | PE-complete (Avail) / Close (Require offsets) |
| R22 | Radio/hail | RE-first |

Census remains terminal; no re-tag of 3281 bulk rows required for this pass.
