# Ranks (`ränk`) — PE reverse

**Date:** 2026-07-30 · **Confidence:** A (loader decompiled field-by-field;
every consumer reached from a raw-image xref sweep of the table pointer;
cross-checked against all 31 shipped `ränk` resources)
**Binary:** `EV Nova.exe` (Ghidra project `session`, `/EV Nova.exe-009211`)
**Bible:** `EV Nova/Documentation/Nova Bible.txt` §`ränk` lines **4509–4680**,
set-string operators lines **405/409**, desc tags lines **3395–3421**.

## PE anchors

| Address | Role |
|---------|------|
| `004bd3c0` | `ShipEconomyLoad` — the big resource loader; the `ränk` pass is at `004c5fd0`–`004c6c8f` |
| `004ac560` | `Setup.c:460` — `DAT_005914c4 = NewPtr(0x9000)` (the rank table) |
| `004acac0` | teardown — `DisposePtr(DAT_005914c4)` |
| `00427df0` | **ActivateRank(rank\*)** — logs `"activating rank "`, flags 0x0001 / 0x0010 |
| `00427f40` | **DeactivateRank(rank\*)** — logs `"deactivating rank "`, flags 0x0002 / 0x0020 |
| `00449370` | control-bit **set-string evaluator** — `case 'K'` @`00449d1d`, `case 'L'` @`00449d64` |
| `00448020` / `00448050` | set-string entry points: `00449370()` then `0046d4b0()`. They differ by one argument — `00448050` takes a **mission slot** and stashes it in `DAT_00776b00` for the duration, clearing it to −1 on return. The only operator that reads it is `Q`, which expands the message's `<...>` tags against that slot (`FUN_004444f0`). So the same `Qnnn` shows raw tags from a crön and resolved ones from a mission. Ported as `nov_bits_ctx.misn_slot` / `nov_bits_msg_expands` |
| `0046d4b0` | **RecomputeGovtPlayerFlags** — rank flags 0x0100 / 0x0200 → govt`+0x84` / `+0x85` |
| `0046e860` | `GetGovtPlayerFlag(govt, which)` — `which=0` → `+0x84`, `which=1` → `+0x85` |
| `0046cca0` | **GetPlayerContribute(\*lo, \*hi)** — ship + ranks + missions + outfits |
| `0046cd80` | `TestRequire(lo, hi)` — the Require/Contribute gate |
| `00466fc0` | crime handler — flags 0x0004 / 0x0040 revocation (`docs/re/legal-record.md`) |
| `00466cb0` | **AdvanceOneDay** — pays rank salary at `00466d64` |
| `00491f30` | **SpaceportDialog** — builds the two rank price multipliers at `00491fc2`–`00492011` |
| `0049d640` | **AdjustPrice(base, mult, itemTech, spobTech)** — where the multiplier lands |
| `0047e470` | **HailShip** — flags 0x0400 / 0x0800 at `0047ecb1` / `0047ecc1` |
| `004444f0` | **ExpandDescTags** — `<PRK>` `<SRK>` `<RRK>` `<PRKnnn>` `<SRKnnn>` |
| `0049c050` | **PlayerInfoBuildText** — "Your ranks and honors:" list |
| `0049a540` | **PlayerInfoDraw** — daily Income/Expenses line includes rank salary |
| `004c7dd0` / `004cb260` | pilot write / read — rank-active array |
| `004ca2c0` | pilotlog dumper — `"\nActive ranks:\n"`, `"  %s (%i)\n"` |

## Globals

| Global | Meaning |
|--------|---------|
| `DAT_005914c4` | base of the rank table, `NewPtr(0x9000)` = **128 slots × stride 0x120** |
| `DAT_00863bf0` | scratch `Handle` for the `ränk` resource during load |
| `DAT_007354b6` | i16 index of the **most recently activated** rank (`<RRK>`), −1 = none |
| `DAT_007354b8` / `DAT_007354ba` | govt index scratch for `<PRKnnn>` / `<SRKnnn>` (parser `0044a915`) |
| `DAT_007d4bbc` | float **outfit** price multiplier (rank product) |
| `DAT_007d4bc0` | float **ship** price multiplier (rank product) |
| `_DAT_00575948` | double `0.01` (verified by `read_bytes`) |
| `DAT_005912d0` | govt table, stride `0x88`; `+0x84`, `+0x85` are rank-derived booleans |

---

## 1. Disk record

Resource type `ränk` = MacRoman `72 8a 6e 6b`; the PE pushes it as the immediate
`0x728a6e6b` (`004c5ff6`). **Record size 0x98 = 152 bytes** — proven twice:
`FUN_004cd100(DAT_00863bf0, 0x98)` at `004c618f`, and all 31 shipped resources
are exactly 152 bytes (`./nov-list "EV Nova" --type rank`).

All scalars are **big-endian**, no padding, no alignment holes.

| Off | Size | Field | Notes |
|----:|-----:|-------|-------|
| `0x00` | i16 | **Weight** | display/selection priority |
| `0x02` | i16 | **AffilGovt** | *resource* holds the govt **ID**; the loader stores `ID − 128`, or `−1` if `ID < 128` |
| `0x04` | i16 | **PriceMod** | percent; loader clamps `< 1` → **100** |
| `0x06` | i32 | **Salary** | credits/day; may be negative |
| `0x0a` | i32 | **SalaryCap** | `< 1` means "no cap" |
| `0x0e` | u32 | **Contribute** low 32 bits | Bible bits 1–32 |
| `0x12` | u32 | **Contribute** high 32 bits | Bible bits 33–64 |
| `0x16` | u16 | **Flags** | see §2 |
| `0x18` | char[64] | **ConvName** | NUL-terminated, garbage allowed after the NUL |
| `0x58` | char[64] | **ShortName** | NUL-terminated |
| — | — | *(full name)* | the **resource name**, not part of the record |

> **The Bible's field order is wrong.** It lists Weight, AffilGovt, Contribute,
> Salary, SalaryCap, Flags, PriceMod (lines 4529–4643). The real order is
> Weight, AffilGovt, **PriceMod**, Salary, SalaryCap, **Contribute**, Flags.
> Verified instruction-by-instruction in the loader: resource `+0x04` →
> runtime `+0x08` at `004c60e8`/`004c60ec` (the field the price code multiplies
> by `0.01`), resource `+0x06` → runtime `+0x0c` (Salary) and `+0x0a` →
> `+0x10` (SalaryCap) at `004c60ce`/`004c60d7`, resource `+0x0e`/`+0x12` →
> runtime `+0x14`/`+0x18` (the fields OR'd into the Contribute mask), resource
> `+0x16` → runtime `+0x1c` (Flags). The shipped data agrees: ränk 144 decodes
> to Salary 350 / SalaryCap 350000 only under this order, and the PriceMod
> column (85, 60, 80, 100, 50, 95, 75, 10) is only percentages under it.

### Runtime slot (stride `0x120` = 288, 128 slots, ids 128–255)

| Off | Size | Field |
|----:|-----:|-------|
| `+0x00` | u8 | **active** (the saved bit) |
| `+0x01` | u8 | **loaded** (resource exists) |
| `+0x02` | i16 | slot index 0…127 (written by `004b0c20`, the new-pilot reset) |
| `+0x04` | i16 | Weight |
| `+0x06` | i16 | AffilGovt **index** (`ID − 128`, or −1) |
| `+0x08` | i16 | PriceMod (already clamped) |
| `+0x0c` | i32 | Salary |
| `+0x10` | i32 | SalaryCap |
| `+0x14` | u32 | Contribute lo |
| `+0x18` | u32 | Contribute hi |
| `+0x1c` | u16 | Flags |
| `+0x1e` | char[0x80] | **full name** — the resource name, `;`-comment stripped, `strncpy` limit `0x7f` |
| `+0x9e` | char[0x40] | ConvName |
| `+0xde` | char[0x40] | ShortName |
| `+0x11e` | — | 2 bytes slack (stride is `0x120`) |

Name post-processing (`004c6113`–`004c619a`): `FUN_004ce480` fetches the
resource name as a Pascal string, `FUN_004cd230` truncates it at the **last
`;`** (also eating the spaces before it), `FUN_0046d250` converts Pascal → C,
then `FUN_004d6030(dst, src, 0x7f)`. So `"Federation Naval Rank of
Commander;Fed 1"` displays as `"Federation Naval Rank of Commander"`, and
`"; Rebel 1"` (ränk 148) becomes the **empty string** — which is how the shipped
data hides its purely-mechanical ranks from the player-info screen.

If the resource is missing the loader zeroes `+0x01`, `+0x1e`, `+0x9e`, `+0xde`
and sets `+0x06 = −1`.

### The 31 shipped `ränk` resources (decoded with the layout above)

| id | name (post-`;`) | Wt | Govt | PriceMod | Salary | SalaryCap | Contrib lo | Flags | ConvName | ShortName |
|---|---|--:|--:|--:|--:|--:|--|--|---|---|
| 128 | Federation Naval Rank of Commander | 1 | 128 | 85 | 200 | 0 | 0x7b | 0x0b08 | Commander | Commander |
| 129 | Plenipotentiary Federation Ambassador… | 30 | 128 | 60 | 500 | 0 | 0x1ff | 0x0f08 | Federation Ambassador | Ambassador |
| 130 | Ory'hara | 2 | 130 | 80 | 0 | 0 | 0 | 0x0f08 | Ory'hara | Ory'hara |
| 131–136 | T5 … T0 | 2 | 136 | 100 | 0 | 0 | 0 | 0x0f08 | T5…T0 | T5…T0 |
| 137 | Ory-Hara | 2 | 141 | 80 | 150 | 0 | 0 | 0x0b08 | Ory-Hara | Ory-Hara |
| 138 | Knight of Red Branch | 20 | 144 | 50 | 750 | 0 | 0 | 0x0f08 | Sir Knight | Sir |
| 139 | Warrior of the Heraan House | 1 | 135 | 95 | 150 | 0 | 0 | 0x0b08 | Heraani Warrior | Warrior |
| 140 | KarHallarn: Leader of the pack | 2 | 135 | 80 | 250 | 0 | 0 | 0x0f08 | KarHallarn: Pack-Leader | KarHallarn |
| 141 | Thurokiir of the Heraan House | 3 | 135 | 50 | 500 | 0 | 0 | 0x0f08 | Heraan Thurokiir | Thurokiir |
| 142 | Thurokiir of the First House | 4 | 129 | 50 | 500 | 0 | 0 | 0x0f08 | First Thurokiir | Thurokiir |
| 143 | Pirate Guild-Master | 1 | 176 | 50 | 750 | 0 | 0 | 0x0f08 | Guild Master | Guild Master |
| 144 | Pirate Guild-Master | 1 | 176 | 75 | 350 | **350000** | 0 | 0x0f08 | Guild Master | Guild Master |
| 145 | United Shipping Courier | 1 | 190 | **0**→100 | 0 | 0 | 0 | 0x0d08 | United Shipping Courier | Courier |
| 146 | Member of the Guild of Bounty Hunters | 1 | 149 | 0→100 | 0 | 0 | 0 | 0x0d00 | Member of the Guild… | Bounty Hunter |
| 147 | Have Access to Hypergate System | 1 | 183 | 0→100 | 0 | 0 | 0 | 0x0208 | Have Access to Hypergate System | Hypergate Access |
| 148 | *(empty)* | 0 | 141 | 100 | 0 | 0 | 0 | 0x0144 | *(empty)* | *(empty)* |
| 149 | Director of the Bureau of Internal Investigation | 2 | 128 | **10** | 1000 | 0 | 0x1ff | 0x0f08 | Bureau Director | Director |
| 150 | *(empty)* | 0 | 147 | 100 | 0 | 0 | 0 | 0x0144 | *(empty)* | *(empty)* |
| 151 | Cunjo Hunter | 0 | **−1** | 0→100 | 0 | 0 | 0 | 0x0008 | Cunjo Hunter | Cunjo Hunter |
| 152 | Sworn Enemy of the Wild Geese | 1 | **−1** | 0→100 | 0 | 0 | 0 | 0x0008 | Sworn Enemy of the Wild Geese | Sworn Enemy |
| 153–158 | *(empty)* — duel protectors | 1 | 129/131/132/133/134/135 | 0→100 | 0 | 0 | 0 | 0x0140 | *(empty)* | *(empty)* |

Contribute hi is 0 for every shipped rank. Note 148/150/153–158 have empty
names *and* empty ConvName/ShortName: they exist only for their flags.

---

## 2. Flags (runtime `+0x1c`, resource `+0x16`)

Every bit the PE reads, and the single site that reads it. **`0x0080` is never
read** — it is unused.

| Bit | Bible (4569–4627) | PE site | What actually happens |
|-----|-------------------|---------|-----------------------|
| `0x0001` | deactivate same-govt ranks on activate | `00427e37` | on transition inactive→active, walk all 128 slots; clear `active` on every slot that is active **and** loaded **and** `slot != self` **and** same `AffilGovt` **and** *not* `0x0008`. If the cleared slot was `DAT_007354b6`, reset it to −1 |
| `0x0002` | deactivate same-govt ranks on deactivate | `00427f89` | same loop on active→inactive; **no `slot != self` guard** (self is already inactive so it fails the `active` test) |
| `0x0004` | revoke if you destroy/disable an affiliated ship | `004670f0` | in `00466fc0` (crime): fires for crime `kind == 1` (disable) or `kind == 3` (destroy) |
| `0x0008` | permanent | all four loops above | exempts the rank from every implicit deactivation; **`L`xxx still works** |
| `0x0010` | deactivate lower-weighted same-govt ranks on activate | `00427eac` | as `0x0001`, plus `other.Weight < self.Weight` |
| `0x0020` | deactivate lower-weighted same-govt ranks on deactivate | `00427ff8` | as `0x0002`, plus `other.Weight < self.Weight` |
| `0x0040` | revoke on **any** crime | `004670e9` | fires for every crime kind 0–4 |
| `0x0100` | govt won't auto-attack | `0046dc46` | sets govt`+0x84 = 1` for the rank's govt **and every allied govt**; read via `0046e860(govt, 0)` from `0040e940` (AI target pick), `0040fb7e` / `0040fd5a` (is-hostile-to-player), `0041ab1e` (`ApplyShotDamage`), `00410616`, `00459a86`, `00462b09`, `00466138`, `0046641d`, `0048037d` |
| `0x0200` | land regardless of MinStatus | `0046dc5c` | sets govt`+0x85 = 1` likewise; read via `0046e860(govt, 1)` from **`TryLandOrDock 00459354`** — bypasses the "you may not land" branch |
| `0x0400` | can always request battle assistance | `0047ecb1` | in `HailShip`: skips the pay/refuse dialog (`0047f9c0`) and immediately runs `00410b00` (assist) + `00413610(ship, 1)` (**call reinforcements**) |
| `0x0800` | allied ships repair/refuel free | `0047ecc1` | in `HailShip`: the "request assistance" branch takes `result = 1` instead of calling the price-demand dialog `0047f9c0`. Applies to **any ship whose govt is allied with the rank's govt** (`FUN_0046bc90`), not only same-govt |

Notes:

* `0x0100`/`0x0200` are **not** consulted directly. `0046d4b0` clears
  govt`+0x84`/`+0x85` for all 256 govts, then re-derives them from all active
  ranks with `flags & 0x0300` and `AffilGovt != −1`, spreading to allies via
  `FUN_0046bc90`. It runs after every set-string (`00448020`/`00448050`) and
  from 16 other places (landing, system entry, ship change, pilot load…). A
  rank change that does **not** go through `00448020` leaves them stale.
* `0x0004`/`0x0040` only fire when `00466fc0`'s 4th argument (`misn_index`) is
  `−1`. **Mission-flagged crimes never revoke a rank.** Also, if the victim's
  govt has govt-flag `0x0800` (no legal record), `00466fc0` returns early and
  nothing is revoked.
* `0x0800` is also granted unconditionally by govt flag `+0x22 & 0x0010`
  (`0047ecbf`) — independent of ranks.
* There is **no** planet-side free repair/refuel from ranks. `00491f30`
  (SpaceportDialog) touches the rank table only to build the price multipliers.

---

## 3. PriceMod

Set once when the spaceport dialog opens (`00491f30`, `00491f9e`–`00492011`):

```c
outfit_mult = 1.0f;  ship_mult = 1.0f;              /* DAT_007d4bbc / DAT_007d4bc0 */
if (spob->govt != -1)                                /* spöb runtime +0x0a */
    for (i = 0; i < 128; i++)
        if (rank[i].active && rank[i].loaded &&
            govts_allied(spob->govt, rank[i].affil_govt)) {   /* FUN_0046bc90 */
            outfit_mult *= rank[i].price_mod * 0.01f;
            ship_mult   *= rank[i].price_mod * 0.01f;
        }
```

* **Both outfits and ships**, with the same factor. Two globals only because
  they are consumed by different screens.
* **Multiplicative stacking** across every held rank that matches. Two 50%
  ranks on the same planet ⇒ 25%.
* Matching is `FUN_0046bc90(spobGovt, rankGovt)` — same govt **or allied**
  (shared entries in the govt Allies/`+0x26` × Class/`+0x2e` tables), and
  `false` if either govt has flag `0x0800`. A rank with `AffilGovt == −1` never
  matches (guarded by `spob->govt != -1` plus `0046bc90(-1, x)` → 0 unless both
  are −1; ränk 151/152 therefore have no price effect).
* `PriceMod == 0` in the resource is **not** "free" — the loader rewrites any
  value `< 1` to `100` (`004c60f7`), so 0 and negatives mean "unchanged".
* The multipliers are only recomputed on entering a spaceport; they are stale
  (last planet's value) elsewhere, which does not matter because no in-flight
  code reads them.

### Where the multiplier lands — `AdjustPrice 0049d640`

```c
int AdjustPrice(int base, float mult, short item_tech, short spob_tech)
{
    if (base <= 0) return 0;
    int p = base;
    if (item_tech < 6 && spob_tech < 6 && item_tech < spob_tech && base > 99)
        p = round(base * (100 - 3*(spob_tech - item_tech)) * 0.01f);
    p = round(p * mult);
    if      (p > 100000) p = (p / 1000) * 1000;
    else if (p >  10000) p = (p /  100) *  100;
    else if (p >    100) p = (p /   10) *   10;
    if (p < 1) p = 1;
    return p;
}
```

`item_tech` is the outfit's TechLevel (oütf `+0x04` → runtime `+0x00`) or the
ship's TechLevel (shïp `+0x2e` → runtime `+0x0a`); `spob_tech` is the landed
stellar's TechLevel (spöb `+0x0c` → runtime `+0x12`). The low-tech discount is
orthogonal to ranks but is in the same function, so an implementation that adds
PriceMod must apply it **after** the tech adjustment and **before** the
round-to-a-nice-number step.

Call sites:

| Site | Uses |
|------|------|
| `0048ea70` OutfitShopDialog (`0048f73b`, `0048f881`, `0048ffd0`), `00490c70` | `outfit_mult` with the outfit's cost (oütf runtime `+0x24`) |
| `00492f30` shipyard (`004937dc`, `00493897`, `00493cbc`), `004948b0` | `ship_mult` with the ship's cost (shïp runtime `+0x58`) |

`00491950` and `00498dc0` were listed here too and do not belong: they are the
**purchasable** predicates of §11, not multipliers. `00491950` *calls*
AdjustPrice (`0049d640`) alongside TestRequire (`0046cd80`) and four IsAlly
(`0046bc90`) tests to answer "can this be bought here", which is presumably how
they came to be lumped in with the pricing.

`00498dc0` is not a pricing function at all. It XORs the pair of dwords at
`DAT_005912a0 + 0x4b7a0` against four magic constants and, when none match,
clears `DAT_007d4c00` — the shipyard's can-buy flag. It is a registration
check, and the ship you cannot buy is not priced out of reach, it is switched
off. We model registration as `nov_bits_ctx.paid` (the `P` operator) and have
no equivalent gate on the shipyard, which is the right outcome rather than a
missing feature.

| PE | Effect |
|----|--------|
| `004948b0` / `00492f30` | the **trade-in** value (`FUN_00469100` = 25% of ship cost + Σ owned-outfit value) is *also* passed through `AdjustPrice` with `ship_mult` — a discount rank lowers your trade-in too |

Commodity/cargo prices do **not** go through `0049d640` and are unaffected.

---

## 4. Salary

Paid inside `AdvanceOneDay 00466cb0` (`00466d64`), i.e. **once per game day**.
EV Nova advances the date one day per landing (`00491f30` calls `00466cb0` at
`00492860`; see `docs/re/spaceport.md`), plus the other seven callers
(`004229d0`, `00440410`, `00447d90`, `0044d371`, `0044f3d0`, `00455e10`).

```c
for (i = 0; i < 128; i++) {
    if (!rank[i].active || !rank[i].loaded) continue;
    if (rank[i].salary == 0) continue;
    if (credits < rank[i].salary_cap || rank[i].salary_cap < 1)
        credits += rank[i].salary;          /* ship record +0xa0 */
    if (credits < 0) credits = 0;
}
```

* The cap test uses credits **before** the payment and is a strict `<`.
  `SalaryCap < 1` (0 or −1) means unlimited, matching the Bible (line 4561).
* Salary may be negative (a standing fee); credits are floored at 0.
* No govt/allied check and no planet check — salary accrues wherever you are,
  even for a rank whose `AffilGovt` is −1.
* `PlayerInfoDraw 0049a540` (`0049b90e`) recomputes the same sum for the
  **Income:** line (STR# 2002 #265) opposite **Expenses:** (#264, escort
  upkeep = 1% of each escort's ship cost per day). Ranks with a cap already
  exceeded are excluded from the displayed income.

---

## 5. Granting, revoking, persistence

**Grant/revoke** — Bible lines 405/409, `Kxxx` / `Lxxx` in any control-bit set
string. `00449370`:

```
case 'K': i = id - 128; if (0 <= i && i < 128) ActivateRank  (&rank[i]);  /* 00449d1d */
case 'L': i = id - 128; if (0 <= i && i < 128) DeactivateRank(&rank[i]);  /* 00449d64 */
```

(The `FUN_0044a980`/`FUN_0044a9d0` pair around each call only saves/restores the
parser's 0x2000-byte text buffer, because the activate/deactivate log messages
reuse it.)

`ActivateRank` sets `DAT_007354b6 = self.index` **unconditionally**, even when
the rank was already active — so `<RRK>` tracks the last `K` executed, not the
last actual transition. `DeactivateRank` resets it to −1 if it pointed at this
rank. `004b3350` (new pilot / reset) sets it to −1. It is **not saved**, which
is exactly the Bible's warning at line 3421 ("the most recently activated rank
pointer isn't cached between game sessions").

Other revocation paths: the crime handler `00466fc0` (flags 0x0004 / 0x0040),
and the implicit same-govt sweeps of flags 0x0001 / 0x0002 / 0x0010 / 0x0020.
There is no "rank expires" timer.

One oddity: `0044fff0` (the main event loop) contains a hard-coded
`ActivateRank(&rank[19])` at `00452793`–`0045279e` — rank index 19 = **ränk
147, "Have Access to Hypergate System"** — inside what looks like a cheat/debug
path that also sets three globals and calls `00463260` + `0046d4b0`. Not
verified as reachable in normal play; flagged, not relied upon.

**Persistence.** The pilot file carries **two** blocks, not one:
`DAT_00863f14` (`0xe952`, the record documented in `docs/re/pilot-file-ce.md`)
and `DAT_00863f18` (`0x66fe`, version `300` at `+0x00`). Ranks live in the
second block:

| Offset in block B | Size | Field |
|---|---|---|
| `+0x00` | i16 | block version — must be ≥ 300 (`0x6b` → return `-0x2d`, `< 300` → `-0x2a`) |
| `+0x5dde` | 128 × i16 | **rank active flags**, 1 = active, 0 = inactive, index = id − 128 |
| `+0x5ede` | char[15] | pilot/player name |

Write `004c949b` (`004c7dd0`): `block[0x5dde + i] = rank[i].active ? 1 : 0`.
Read `004cb561` (`004cb260`):

```c
if (block[0x5dde+i] == 0)        rank[i].active = 0;
else if (!rank[i].loaded)      { rank[i].active = 0;
                                 log("warning: pilot file contains invalid rank"); }
else                             rank[i].active = 1;
```

Nothing else about ranks is persisted — Weight/PriceMod/Salary/flags all come
back from the resources, and `DAT_007354b6` (`<RRK>`) is lost.

> **Doc correction for `docs/re/pilot-file-ce.md`:** that file describes only
> block A and does not mention block B at all. Block B (`0x66fe` bytes,
> version 300) additionally holds per-stellar tribute counters at `+0x06` and
> `+0x2086` (0x800 × i16 each), three i16s at `+0x5dd8`…`+0x5ddc`, a 0x40-byte
> string at `+0x5d98`, the rank array at `+0x5dde`, and the pilot name at
> `+0x5ede`.

---

## 6. Missions, availability, and text

### Availability is Contribute-only

There is **no rank field on `mïsn`** and no rank test anywhere in the mission
availability code. Ranks influence availability solely through their 64
Contribute bits, exactly as the Bible says (line 4545).

`GetPlayerContribute 0046cca0` builds the mask from four sources, OR'd:

1. the player's **current ship class** (shïp runtime `+0xa30`/`+0xa34`);
2. every **active + loaded rank** (`+0x14`/`+0x18`);
3. every **active mission** (mission table `DAT_005914c0`, stride `0x350`,
   512 slots, `+0x40`/`+0x44`, gated on `+0x28 < 1`);
4. every **owned outfit** (`DAT_005993b4[i] > 0`, outfit table `DAT_005912c8`
   stride `0x37c`, `+0x368`/`+0x36c`).

`TestRequire 0046cd80(lo, hi)` returns true iff `(lo & mask_lo) == lo &&
(hi & mask_hi) == hi`. Its callers are the full surface a rank's Contribute
can gate:

| Caller | Gate |
|--------|------|
| `00441b40` `MisnAvail` | **mission availability** (Require) |
| `00439500`, `00439750`, `004398b0` | mission/daily bookkeeping tests |
| `00457580` `TryLandOrDock` | landing Require |
| `00469e90`, `0046a220` | stellar/derived availability |
| `00491950` | outfit purchasable |
| `00498dc0` | ship purchasable |

### Description tags (`ExpandDescTags 004444f0`)

| Tag | Field used | Selection |
|-----|-----------|-----------|
| `<PRK>` | ConvName `+0x9e` | active + loaded + **non-empty ConvName**, highest Weight; else STR# 2002 **#341 = "captain"** |
| `<SRK>` | ShortName `+0xde` | same rule on ShortName |
| `<RRK>` | full name `+0x1e` | `rank[DAT_007354b6]`; if −1 → "captain" |
| `<PRKnnn>` / `<SRKnnn>` | ShortName `+0xde` | filtered by `AffilGovt == nnn − 128`; see the bug below |

The tag numbers are parsed at `0044a915`: `nnn` must be in `128…383`, and the
parser stores `nnn − 128` into `DAT_007354b8` for a `P` tag or `DAT_007354ba`
for an `S` tag.

> **Two verified PE bugs in `<PRKnnn>`/`<SRKnnn>`** (disassembly at
> `004457dd`–`0044599e` and `00445cf8`/`00445d34`):
>
> 1. **Both use ShortName** (`+0xde`, `004458a8` and `00445988`). The Bible
>    (line 3403) says `<PRKnnn>` is "same as `<PRK>`", i.e. ConvName. It is not.
> 2. **The two result buffers are crossed.** The buffer filled by filtering on
>    `DAT_007354b8` (the `<PRK…>` number) lives at `[ESP+0x344]` and is
>    registered under **`<SRK%i>`** (`00445d50`); the buffer filled by filtering
>    on `DAT_007354ba` lives at `[ESP+0x384]` and is registered under
>    **`<PRK%i>`** (`00445d18`). Consequence: a description containing only
>    `<PRK128>` always expands to "captain", because the buffer bound to it was
>    filled from the (unset, −1) `<SRK…>` filter. This is what the Bible's
>    "you can only do this once per description, or bad things might happen"
>    is describing.

### Player-info screen

`PlayerInfoBuildText 0049c050` (`0049cc8a`…`0049d346`) emits a section headed by
STR# 2002 **#274 = "Your ranks and honors:"** followed by `\r\r`, but only if
the list is non-empty. The list contains:

* every **active + loaded rank with a non-empty full name** (`+0x1e`), emitted
  in **descending Weight** order (repeated max-scan passes, ties emitted
  together in slot order);
* plus every **owned outfit whose oütf flags (`+0x16`) have `0x2000`**.

Items are joined with `","` + `" "`, and STR# 2002 **#392 = "and"** is inserted
before the final entry (Oxford comma: `"A, B, and C"`; for two entries the PE
produces `"A, and B"`).

`PlayerInfoDraw 0049a540` draws the same dialog and adds the **Income:** /
**Expenses:** figures described in §4. The pilotlog dumper `004ca2c0` prints
`"\nActive ranks:\n"` then `"  %s (%i)\n"` per active rank (name, id), or
`"  none\n"`.

---

## 7. Everything else `ränk` touches

* **Table sizing.** Exactly 128 slots (ids 128–255). A plug-in `ränk` with a
  higher id is never loaded; `Kxxx`/`Lxxx` with an out-of-range id is a no-op.
* **Debug log.** `"activating rank <name>\n"` / `"deactivating rank <name>\n"`
  via `FUN_00470120`, using the **display name** (`+0x1e`), so ranks with a
  `;`-only name log as an empty string.
* **Escorts / reinforcements.** Flag `0x0400` calls `00413610(ship, 1)` in the
  hail path, which is the same "call in reinforcements" entry the govt-level
  code uses.
* **No effect** on: combat rating, legal record values themselves (ranks are
  only *consumers* of crime events), cargo prices, landing fees, bar/BBS
  presence, or mission `AvailRating`/`AvailRecord`.

---

## Engine status (`novengine`)

Updated 2026-08-01. The `ränk` **parser and table now exist** —
`nov_rank_parse` / `nov_rank_table_load` in `src/nov_rank.c`, loaded at
boot from `src/main.c` — so the first item of the list below is done.
This section previously said there was no parser at all; that had been
true and stopped being true without the doc noticing.

What still stands: there is **no rank state on the pilot**, so nothing
ever awards or revokes one. `src/nov_bits.c` parses `K`/`L` into
`nov_bits_fx.rank_on[]` / `rank_off[]` and the only consumer is a
`printf`. Nothing assigns `nov_desc_ctx.rank_long` / `rank_short`, so
`<PRK>`/`<SRK>`/`<RRK>` still resolve to their `"captain"` default.
`docs/re/spaceport.md` gap #11 already records the missing PriceMod.

### Prioritised implementation list

1. ~~**`ränk` resource parser + 128-slot table**~~ — **done**
   (`src/nov_rank.c`). Record layout §1, PriceMod
   clamp `<1 → 100`, AffilGovt `<128 → −1`, `;`-truncated name. Nothing else
   can be built without it.
2. **Activate/deactivate + wire up `rank_on`/`rank_off`** (§5), including the
   0x0001/0x0002/0x0010/0x0020 sweeps, the 0x0008 exemption and the
   `most_recent_rank` index.
3. **Save/load** the 128 active flags (§5); add them to `NOVP` and to the CE
   `.plt` reader/writer at block B `+0x5dde`.
4. **PriceMod** (§3) — product over allied-govt active ranks, applied inside
   the existing price path together with the tech adjustment and the
   round-to-nice-number step, for outfits, ships **and** trade-in.
5. **Contribute aggregation** (§6) — add rank Contribute to the player mask so
   mission/outfit/ship/landing Require gates respond to ranks.
6. **Salary** (§4) — in the per-day tick, with the `credits < cap` rule and the
   floor at 0; surface it on the player-info Income line.
7. **Derived govt flags** (§2) — `no_auto_attack` / `always_allow_landing` per
   govt, recomputed after every set-string, consumed by the hostility check and
   by `TryLandOrDock`'s MinStatus gate.
8. **Hail flags 0x0400 / 0x0800** (§2) — free repair/refuel and guaranteed
   battle assistance from ships allied with the rank's govt.
9. **Crime revocation** (§2) — hook `nov_legal_apply` for flags 0x0004 / 0x0040,
   remembering the `misn_index == −1` and govt-flag-`0x0800` exemptions.
10. **Text** — `<PRK>`/`<SRK>`/`<RRK>` from real rank data (§6) and the
    "Your ranks and honors:" section of the player-info screen. Decide
    explicitly whether to reproduce the `<PRKnnn>` crossing bug.
