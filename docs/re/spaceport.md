# Spaceport (landed / docked) — PE reverse

**Date:** 2026-07-30 · **Confidence:** A (decomp + disasm + real DITL/DLOG/STR# reads)
**Binary:** `EV Nova.exe` (Ghidra project `session`, `/EV Nova.exe-009211`)

**PE anchors**

| Address | Role |
|---------|------|
| `00455e10` | **LandSequence** — whole landed episode: setup → spaceport dialog → takeoff |
| `00491f30` | **SpaceportDialog** — DLOG/DITL 1000, the hub menu loop |
| `00492c40` | SpaceportDraw — background PICT + name + landscape + description |
| `004928a0` | SpaceportFilter — key/mouse → DITL item code (no Ghidra function symbol; disassembly only) |
| `0049fe10` | SpaceportHitTest — 7 buttons, enable gates, mouse-down press tracking |
| `004a0220` | SpaceportButtonsDraw — draws the 7 buttons (labels + enabled/hilite state) |
| `0048e970` | LandscapeLoad — PICT 8500 chrome + landscape PICT |
| `004250f0` | **AutoRefuelOnLanding** — ModType 19 "auto-refueller" outfit |
| `00463a20` | `GetMaxFuel` (named in project) — ship Fuel + ModType 12 |
| `00463550` / `004637a0` | GetMaxShield (ModType 4) / GetMaxArmor (ModType 6) |
| `00466cb0` | AdvanceOneDay (date + mission timers + tribute accrual) |
| `00448670` | OfferMissionAtLoc(availLoc) — spaceport uses `availLoc == 3` |

Ship-record offsets used below (all verified): `+0x38` **fuel** (float; proven by
the pilotlog dumper `004ca2c0` which prints `"Fuel: %0.2f"` from
`DAT_005912a0+0x38`), `+0x54` **shields**, `+0x58` **armour** (both proven by
`ApplyDamage 004192d0`), `+0xa0` **credits**, `+0x6c` current spöb index,
`+0x74` current sÿst index.

Spöb runtime record: base `DAT_005912a8`, stride **0x498**, `DAT_005912ac` =
pointer to the landed one. `+0x0a` Govt, `+0x0c` MinStatus, `+0x0e` Type,
`+0x26` CustPicID, `+0x28` CustSndID, `+0x30` **Flags** (u32), `+0x34`
**Flags2** (u16), `+0x38` landing fee (i32), `+0x44` "is a real stellar",
`+0x46` **dominated** (u8), `+0x48` name (0x40 bytes), `+0x466`/`+0x468`
tribute counters.

`+0x46` is the *dominated* flag, not "visited": `00480030` (planet comm /
Demand Tribute) sets it to 1 when the defence fleet is beaten and clears it to
0 when the player loses domination, and `MisnAvail 00441b40` tests it for
AvailRecord −32000 / −32001, which the Bible defines as "player has dominated
the stellar in question" / "…at least one stellar". `docs/re/pilot-file-ce.md`
labels the matching 0x800-byte pilot-file block "visited/known" — **that label
is wrong and should be corrected to `dominated`**.

---

## 1. The dialog: DLOG/DITL **1000** "Spaceport", PICT **8500**

`00491f30` → `FUN_004cf760(1000, FUN_00492c40, &LAB_004928a0)`.
`0048e970` loads `FUN_004b9050(0x2134)` = **PICT 8500** as the window chrome.

DLOG 1000 bounds → window **618 × 517**. DITL 1000 has 15 items; PE only ever
touches 12 of them.

| DITL | Rect (l,t,r,b) | Purpose |
|-----:|----------------|---------|
| 1 | 242,551,442,576 (off-window) | pseudo-item: mouse-down event → `0049fe10` hover/press tracking |
| 2 | 452,549,520,579 (off-window) | pseudo-item: **Map** (`004a3aa0`, DLOG 2000) — key only |
| 3 | 159,297,462,315 | stellar **name**, spöb`+0x48`, font `DAT_0085fb12` size 18. Also pseudo-item **Player Info** (`00499c10`, DLOG 1017) — key only |
| 4 | **471,416,616,441** | button **Recharge** |
| 5 | 3,3,615,288 | **landscape** picture well; click replays the ambient sound |
| 6 | 160,327,461,512 | **description** well (styled text) |
| 7 | **3,414,148,439** | button **Trade Center** |
| 8 | **471,375,616,400** | button **Outfitter** |
| 9 | **471,333,616,358** | button **Shipyard** |
| 10 | **3,374,148,399** | button **Mission BBS** |
| 11 | **3,333,148,358** | button **Bar** |
| 12 | **471,456,616,481** | button **Leave** |
| 13 | 3,456,148,481 | **dead** — never referenced by any PE code path |
| 14 | 524,550,592,580 (off-window) | pseudo-item: **Escorts** (`00446150`, DLOG 1022) — key only |
| 15 | 605,548,637,580 (off-window) | pseudo-item: idle → re-run `00448670(3)` spaceport mission offer |

So the visible layout is a fixed 4 + 4 grid with one empty cell:

```
+-----------------------------------------------------------+
|                     landscape (item 5)                    |
+-----------------------------------------------------------+
                  <stellar name> (item 3)
  [Bar        ]        description well       [Shipyard   ]
  [Mission BBS]           (item 6)            [Outfitter  ]
  [Trade Cente]                               [Recharge   ]
  ( item 13 —                                 [Leave      ]
    never used )
```

### Buttons — the definitive list (`0049fe10` + `004a0220`)

Both functions walk the **same 7-entry table** in this order. Labels come from
**STR# 150 "button labels"**; `004a0220` indexes a cached 0x100-stride array at
`DAT_007d83aa` with the 0-based indices below (STR# index = value + 1).

| # | DITL | STR# 150 idx (1-based) | Label | Enabled when | Key |
|--:|-----:|----------------------:|-------|--------------|-----|
| 0 | 12 | 1 | **Leave** | always | Return, Esc |
| 1 | 4 | 6 | **Recharge** | `!(Flags & 0x20)` **and** `credits > 0` **and** `fuel < GetMaxFuel` | `r`, `f` |
| 2 | 7 | 7 | **Trade Center** | `Flags & 0x0002` (commodity exchange) | `c`, `t` |
| 3 | 8 | 8 | **Outfitter** | `Flags & 0x0004` (can outfit) | `o` |
| 4 | 9 | 9 | **Shipyard** | `Flags & 0x0008` (can buy ships) | `s` |
| 5 | 10 | 16 | **Mission BBS** | `!(Flags & 0x20)` (cached in `DAT_007d4c02`) | `n` |
| 6 | 11 | 10 | **Bar** | `Flags & 0x0040` (has bar) | `b` |

Bible flag names (spöb Flags, Bible "The spöb resource"): `0x0002` commodity
exchange, `0x0004` outfit, `0x0008` shipyard, `0x0020` "Stellar is uninhabited
(no traffic control or refuelling)", `0x0040` bar.

**Buttons are never removed or re-flowed.** `004a0220` always draws all seven in
their fixed DITL rects; a disabled one is drawn with mode `-2` (greyed) via
`FUN_004d17c0` + `FUN_004a3340` (3-slice button art PICT 7500–7502) and
`0049fe10` refuses to return it. That is the 1:1 behaviour to match.

`0049fe10` also implements press-tracking: on mouse-down it redraws the hit
button hilited (`FUN_004a0220(index)`), then loops while the button is held,
re-evaluating the hit rect each iteration so dragging off un-hilites and
dragging back re-hilites; it returns −1 if released off the original button.

Off-screen pseudo-items reached only by the configurable in-flight keys
(`00469d10` key-pref test): `DAT_005914f8` → **Map** (default `M`),
`DAT_00591518` → **Player Info** (default `P`), `DAT_00591536` → Escorts
(default `I`). These first two were written the wrong way round here; the
full binding table is [keys.md](keys.md). The Escorts item additionally
requires ≥ 1 live escort slot without flag `0x400` (`DAT_005914b8`, 16
slots × 0x14).

Corrected 2026-08-01: the DITL rows above had the two dialog *addresses*
crossed as well. Verified in the binary — `00499c10` calls
`NewDialog(0x3f9 = 1017)`, so it is Player Info, and `004a3aa0` calls
`NewDialog(2000)`, so it is the Map.

### Text and assets

* **Name** — spöb`+0x48`, drawn in item 3, Geneva-ish `DAT_0085fb12` at 18 pt.
* **Description** — `FUN_004c6d50(&DAT_0072f30c, spobIndex + 0x80)` → **dësc
  resource ID = spöb resource ID** (Bible: dësc 128–2175 "Stellar object
  descriptions, shown when landed on a planet"). Rendered as styled text into
  item 6 with font/size `DAT_00735684` / `DAT_00735686`.
* **Landscape** — `0048e970`: `CustPicID` (spöb`+0x26`) if ≥ 128, else
  **PICT 10000 + Type** (spöb`+0x0e`). Blitted into item 5.
* **Ambient sound** — `CustSndID` (spöb`+0x28`) if ≥ 128 **and** the Ambient
  Sounds pref (`DAT_005914de`) is on. Flags2 `0x0010` → looped (restarted
  whenever `FUN_004d6770` reports it stopped); otherwise replayed on a timer of
  `480 + random(480)` ticks (8–16 s at 60 Hz), and immediately on clicking the
  landscape (item 5).
* **Rank price modifiers** — on entry, `00491f30` scans 128 **ränk** records
  (`DAT_005914c4`, stride 0x120): for each active rank whose govt is allied with
  the stellar's govt (`FUN_0046bc90(spöb+0x0a, rank+6)`), multiply
  `DAT_007d4bbc` (outfit prices, read by `0048ea70`) and `DAT_007d4bc0` (ship
  prices, read by `00492f30`) by `PriceMod × 0.01` (`DAT_00575948` = 0.01).
  Matches Bible ränk `PriceMod` ("100 equals 100% of original price").
* **Spaceport missions** — `00448670(3)` is called once on entry and again on
  pseudo-item 15; Bible AvailLoc `3` = "In the main spaceport dialog".

---

## 2. REFUELLING — definitive

### 2a. The "Recharge" button (the normal way)

**There is an explicit button.** STR# **150 index 6** = `"Recharge"`, DITL 1000
item **4**, right column third row. Hot-keys `r` and `f`.

Handler — `00491f30`, `local_12 == 4`, gated again on `!(Flags & 0x20)`:

```
max     = GetMaxFuel(playerShip)          ; 00463a20
fuel    = round(ship+0x38)                ; current fuel snapped to integer
deficit = round(max - fuel)
if (spob+0x46 == 0) {                     ; NOT dominated → you pay
    bought  = min(deficit, credits)       ; ship+0xa0
    credits -= bought
} else {                                  ; dominated stellar → free
    bought  = deficit
}
ship+0x38 = fuel + bought
```

* **Cost = 1 credit per unit of fuel.** No multiplier, no tech-level term, no
  govt term, no rank `PriceMod`.
* Bible: "Fuel — Fuel capacity. 100 = 1 jump", so **a full jump's worth of fuel
  costs 100 credits**.
* **Partial fills are allowed**: if you cannot afford the whole deficit you buy
  exactly as much as your credits cover and end at 0 credits.
* **Free at a stellar you have dominated** (spöb`+0x46`).
* Max fuel = ship class `Fuel` + Σ owned outfits with **ModType 12** ("fuel
  capacity increase") — `GetMaxFuel 00463a20`.

Enable gate (`0049fe10` and `004a0220` agree):
`!(Flags & 0x20) && credits > 0 && fuel < GetMaxFuel`.
Note the PE quirk: with **0 credits the button is greyed even on a dominated
stellar**, where the fuel would have been free.

Gating is **only** the `0x20` "uninhabited" flag — refuelling has nothing to do
with having a shipyard, outfitter, bar or trade centre. Every inhabited stellar
sells fuel.

### 2b. Automatic refuelling on landing (`004250f0`)

`00455e10` calls `004250f0()` immediately on landing **iff** `!(Flags & 0x20)`
(at an uninhabited stellar it plays `DAT_00591564` instead). `004250f0`:

```
if (player owns any outfit with ModType 0x13 /* 19 */) {
    if (round(fuel) < GetMaxFuel) {
        deficit = round(max - fuel)
        bought  = min(deficit, credits)
        credits -= bought
        fuel    += bought
    }
}
```

ModType **19** is the Bible's **"auto-refueller"**, which the Bible documents as
*"ignored"* (oütf ModType table). **The Bible is wrong / stale here — the PE
implements it.** Same 1 cr/unit price, same partial-fill clamp, but note it does
**not** check the dominated flag, so an auto-refueller always pays.

### 2c. There is no other fuel source at port

Fuel regeneration (ship `FuelRegen`, outfit ModType 18 "fuel scoop", ModType 29)
only runs in flight. Nothing else in the landed path writes `ship+0x38`.

---

## 3. Ship repair when docked — there is none, because it is free and automatic

There is **no repair button, no repair cost and no repair prompt**. `00455e10`,
immediately after the spaceport dialog returns and before the ship is placed
back in space, does:

```
ship+0x54 = GetMaxShield(ship)     ; 00463550 — class+0x5c + Σ ModType 4
ship+0x58 = GetMaxArmor(ship)      ; 004637a0 — class+0x60 + Σ ModType 6
```

Unconditional — no flag test, no credit test, and it happens at uninhabited
stellars too. **Shields and armour are restored to full, for free, every time
you land.** So the answer to "cost formula per point of armour" is: *there
isn't one.*

(The only credits-for-armour mechanic in the game is the ModType 49 "repair
system" outfit, which repairs in flight — Bible oütf ModType table.)

### Time cost of landing

`00455e10` calls `AdvanceOneDay 00466cb0` **once, unconditionally** — landing
always burns one day (date advance + mission time-limit decrement + tribute
accrual for dominated stellars).

On top of that, `00491f30` on exit:

| Flag | Set by | Extra days |
|------|--------|-----------:|
| `DAT_007d4c04` | Outfitter `0048ea70` (`0048ee8e`, `0049024a`) | **+1** |
| `DAT_007d4c05` | Shipyard `00492f30` (`00493750`) | **+4** |

and if either fired it also clears `ship+0x70` (`= 0xffff`).

---

## 4. Submenus (contents / behaviour, high level)

All are modal children opened from `00491f30`; each is its own DLOG + PICT and
each has its own button-row draw function in the `0049f1f0 … 004a2f50` family
that pulls labels out of the same STR# 150 cache. `004a2f50` is the odd one
out: not a row at all, but the loader for the nine three-slice button PICTs
(7500+ and 7600+) the rows draw with.

The **DITL order in the table below is the ordinal order**, and it is not the
item order — the outfitter fetches item 7 before item 4, so sorting by item
would swap Buy and Sell. The drawer compares its highlight argument against
the ordinal, never the item number. Ported as `nov_pe_row_*` in
`nov_peports.h`, where the caption indices are the PE's own zero-based ones;
the numbers below are one higher because they count STR# 150 entries from 1.

Disabled beats highlighted: the loop is `if (!enabled) … else if (ordinal ==
highlight) …`, so a disabled button never reaches the highlight test even
while it is the one being pressed.

Still open: the per-ordinal **enable predicates**. They read shop state
(`DAT_007d4c00`/`c01` can-buy/can-sell, `DAT_007d4baa`/`bac` scroll offsets,
`DAT_007d4ba0` selection) that we do not hold, and Ghidra's local naming does
not reliably give the array order, so the flags were left unported rather than
guessed at.

| Sub-dialog | PE | DLOG / DITL | PICT | Buttons (DITL → STR# 150) |
|------------|----|-------------|------|---------------------------|
| **Trade Center** | `0048c730`, buttons `004a06a0` | 1001 | 8510 | 13 → 2 "Buy", 14 → 3 "Sell", 1 → 5 "Done" |
| **Outfitter** | `0048ea70`, buttons `0049fbb0` | 1002 | 8502 | 7 → 2 "Buy", 4 → 3 "Sell", 1 → 5 "Done", 10/11 → 19/20 scroll arrows |
| **Shipyard** | `00492f30`, buttons `0049f6f0` | 1004 | 8501 | 10 → 48 "Info", 1 → 4 "Buy Ship" (or 13 "Hire Escort"), 7 → 5 "Done", 12/13 → 19/20 arrows |
| **Mission BBS** | `0043c470`, buttons `004a1290` | 1006 | 8505 | 1 → 26 "Accept", 7 → 1 "Leave" |
| **Mission offer** | `00442510` | 1016 / 1020 (+pict) | — | Accept / Decline |
| **Bar** | `0047c8e0`, buttons `004a2810` | 1013 / 1021 (+pict) | 8503 / 8504 | items 1/2/3/5 only |
| **Escorts** | `00446150`, buttons `004a1520` | 1022 | 8517 | Done / Dismiss / list |
| **Player Info** | `004a3aa0`, buttons `0049f1f0` | 1017 | — | tabs STR# 150 36–39 General/Cargo/Extras/Honors, 61 "Jettison Cargo", Done |
| **Map** | `00499c10` | 2000 | — | Done, zoom ±, Show/Hide Borders, Find, Clear Route |
| **Gamble** | `0047dc50` | 1015 / 1023 | 8530+ | Bet 1000 / Bet 5000 |
| **Holovid / news** | `0047d180` | 1014 | — | Okay |

* **Trade Center** — DITL 1001 shows the 6 standard commodities in rows
  (items 4–11), a description well (item 12) and a status line (item 15).
  Price levels come from spöb Flags' per-commodity nibbles via `FUN_00469d30`;
  the spread multiplier is **1.25** normally, **1.10** when the player's legal
  record with the stellar's govt is negative, **1.50** when the stellar is
  **dominated** (`spob+0x46`, `0048c730` line ~40). Low = base ÷ mult,
  Medium = base, High = base × mult, floor 5 credits. crön and mission cargo
  price adjustments are applied on top. Base prices STR# 4004, names
  STR# 4000/4001, abbreviations STR# 4002.
* **Bar** — DITL 1013 (or 1021 with a PICT) is a 2 × 2 button block over a
  description well (item 7) fed by dësc `10000 + (spöbID − 128)`. Only items
  1/2/3/5 are in-frame/enabled; item 5 is Hire Escort, gated on `00468920`.
  Bar missions are AvailLoc 1 (`00448670(1)`).
* **Mission BBS** — DITL 1006: scrolling mission list (items 2/3), title
  (item 5) and description well (item 4), Accept / Leave. Offer set comes from
  `MisnAvail 00441b40` (AvailLoc 0) with AvailBits / AvailRecord / AvailRating
  / DispWeight ordering.
* **Outfitter / Shipyard** — list + description + picture wells; prices scaled
  by the rank `PriceMod` product computed at spaceport entry (§1). Purchases
  cost extra in-game days as tabulated in §3.

---

## 5. Strings used by the spaceport

| Resource | Index | Text / use |
|----------|-------|------------|
| STR# **150** "button labels" | 1 | `Leave` |
| | 6 | `Recharge` |
| | 7 | `Trade Center` |
| | 8 | `Outfitter` |
| | 9 | `Shipyard` |
| | 10 | `Bar` |
| | 16 | `Mission BBS` |
| | 2/3/5 | `Buy` / `Sell` / `Done` (sub-dialogs) |
| | 4 / 13 | `Buy Ship` / `Hire Escort` |
| | 26 / 48 | `Accept` / `Info` |
| | 19 / 20 | `^` / `&` — scroll arrow glyphs |
| **dësc** | spöb ID (128–2175) | spaceport description text (item 6) |
| **dësc** | 10000 + (spöbID − 128) | bar description |
| STR# **2002** "misc strings" | 55–59 | takeoff verbs: `Launching from`, `Blasting off from`, `Taking off from`, `Leaving`, `Departing` (one picked at random) |
| | 60 | `on` — joins the stellar name and the date in the takeoff banner |
| | 61 | `You don't have enough` (fee refusal prefix) |
| | 62/63/64 | `to pay the hypergate fee.` / `docking fee.` / `landing fee.` |
| | 101 | `Welcome to` (landing clearance) |
| | 102–105 | `[Hypergate fee is` / `[Docking fee is` / `[Landing fee is` / `.]` |
| PICT | 8500 (0x2134) | spaceport window chrome |
| PICT | 7500–7502 | 3-slice button art |
| PICT | 10000 + Type | default landscape |

Takeoff banner (`00455e10`, only when `DAT_007cab1c >= 3`) is assembled as
`STR#2002[55..59] + " " + <stellar name> + " " + STR#2002[60] + " " + <date>` and
shown for 240 frames.

---

## 6. Gaps in the current engine (`src/main.c`, `src/nov_port_ui.c`)

1. **No Recharge button at all.** `include/nov_port_ui.h` has
   `HUB_LEAVE/OUTFIT/SHIPYARD/BAR/MISSIONS/TRADE`, `HUB_MAX = 6`. PE has 7 with
   Recharge at DITL item 4. This is the user's reported bug.
2. **Fuel is free and automatic.** `enter_landed()` (`src/main.c:2091`) does
   `vitals->fuel = vitals->max_fuel;` on landing. PE never refuels on landing
   unless the player owns a ModType 19 auto-refueller, and it always charges
   1 cr/unit (except on a dominated stellar).
3. **Armour is never repaired.** `src/main.c:2092-2093` sets shields to max and
   carries the comment *"Armor not auto-repaired on land (Bible: needs
   outfitter)"* — that is wrong. PE restores **both** shields and armour to max,
   free, on every takeoff (`00455e10`).
4. **Buttons are re-flowed instead of greyed.** `land_build_hub()`
   (`src/main.c:1900`) builds a variable-length list and
   `nov_port_ui_bind_hub()` packs it into slots `11,10,7,13,9,8,4,12` in order.
   PE keeps fixed positions and greys unavailable services, and **never uses
   item 13**.
5. **Leave is bound to DITL item 1** (`k_spob_leave_item = 1`,
   `src/nov_port_ui.c:66`). Item 1 is a mouse-event pseudo-item whose rect is
   *below the window*, so the Leave button is not drawn where PE draws it. Leave
   is **item 12**.
6. **Mission BBS is unconditional** (`src/main.c:1919`). PE gates it on
   `!(Flags & 0x20)` — an uninhabited stellar has no BBS.
7. **No landing day-tick.** PE advances the date by 1 day per landing, +1 more
   if the outfitter was used, +4 more if a ship was bought.
8. **No spaceport-level mission offers** (AvailLoc 3, `00448670(3)`).
9. **No keyboard shortcuts** `r`/`f`/`c`/`t`/`o`/`s`/`n`/`b`/Esc on the hub.
10. **No ambient sound** (spöb CustSndID, Flags2 0x0010 loop vs 8–16 s replay)
    and no landscape-click replay.
11. **No rank `PriceMod`** multiplier on outfit/ship prices.
12. **Domination state is a single `dominated_spob` id**
    (`include/nov_port.h:74`); PE keeps a per-stellar byte (spöb`+0x46`, 2048
    entries in the pilot file). Needed for free fuel, no landing fee, forced
    landing clearance, the 1.50 trade spread and AvailRecord −32000/−32001.

### Doc correction

`docs/re/pilot-file-ce.md` calls the `+0xdece` 0x800-byte block "per-stellar
visited/known flags → `spob+0x46`". It is the **dominated** flag (see the
offset preamble at the top of this file);
`00480030` writes it on successful tribute demand.
