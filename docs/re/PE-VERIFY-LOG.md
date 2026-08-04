# Function-by-function PE verification

A running record of which `PE:` claims have been checked against the
binary rather than taken on trust, and what checking them found.

The point of writing this down: a comment saying "verified" is not
evidence. The përs record carried a block labelled "verified disk →
PE-memory mapping" with two fields at the wrong offsets, and it took
reading the shipped data to catch. Anything not listed here is unchecked,
however confident it sounds.

## Census

`tools/check_annotations.py` enforces exactly one anchor per function.
Counting the classifications across `src/*.c`:

| classification | count |
|---|---|
| `match`  | 317 |
| `close`  | 157 |
| `subset` | 251 |
| `none`   | 350 |

1079 annotated. The 408 `close`/`subset` entries are self-declared
partials; filtering their notes for ones that name something absent gives
51 concrete gaps, logged on the tracker.

## Where the audit stands

Seven slices have been swept end to end — combat and damage, AI and
traffic, missions and control bits, economy and port, world and
navigation, the UI, and persistence and resource parsers — checking every
`match` claim in each against its anchor. Roughly 160 claims examined, of
which **38 did not survive**. That is a one-in-four failure rate on the
strongest classification we have, and it is the number worth remembering:
`match` written by the person who wrote the function is a hypothesis, not
a result.

Nineteen of the thirty-eight are fixed; the rest are logged as #55-#87.

A second round then swept what the first left: PE math and the star map,
ship and interface resources, the event loop and session, and the ion,
combat, boarding and trade remainder. Another ~90 claims, another **24
wrong** — the one-in-four rate held.

Some of the largest finds of the whole audit are in that second round. A
ship carries eight stock weapon slots and we read four, so 52 of the 288
shipped classes — every carrier, the Federation Destroyer — flew
part-armed. Every shot in the game leaves from the wrong end of the hull,
because both the exit-Y and the PosZ signs are inverted and PosZ is
indexed per weapon class where the PE indexes per exit point. The
arctangent table rounds instead of truncating, biasing every angle taken
through it. And the ion mobility curve, labelled "the ramp is ours, the
Bible gives no curve", is in the binary in three places that agree
exactly — with a floor of 0.3 where we had 0.05.

A third pass then closed the file: every `match` claim in `src/*.c` has
now been read against its anchor. **296 claims, none unexamined.**

The closing pass found the assistance fee two hundred times too high —
the wealth scale is 5e-07 on the ordinary path and the 1e-04 we used for
both belongs only to the greedy arm — and found that the cap on it is a
cap and nothing more, with the rounding and both clamps living after it
and running unconditionally. It also found the arctangent table doing
two wrong things at once: rounding where the idiom truncates, and using
the exact 180/pi where the PE uses a truncated 57.2957795. Those compose
into a table where atan(1) is 45 in our build and 44 in the original.

## The close pass

All 169 `close` claims have now been read too, in five slices. A `close`
note asserts two things — that the function is equivalent apart from the
deviation it names, and that the named deviation is the only one — and
the second is where this codebase fails. Of the 169: roughly 30 came back
ACCURATE, about 20 EXEMPT (rendering), and **the rest were INCOMPLETE or
WRONG**. It is the highest-yield pass of the whole audit.

"WRONG" here usually does not mean a missed detail. It means the note
describes a function the anchor is not. A sample: `resolve_default_outfits`
said the PE reads class default outfits, where the anchor reads a ship
flag and a roll scaled by the player's combat rating. `nov_traffic_launch_defender`
said defenders launch stationary; they launch at full speed on a random
heading. `nov_misn_abort` attributed a pay rule to a function containing
no such thing, while the anchor's real content — a 64-slot ship teardown
— went unmentioned. `nov_prefs_load` cited the chär intro-picture reader.
`hub_step` claimed a "disabled-button skip" in a function that is a draw,
for a hub the PE gives no keyboard cursor at all.

Two findings from this pass are larger than anything the `match` pass
turned up. Fifty shipped missions whose entire reward is a wiped criminal
record deliver nothing, because `FUN_00440750`'s PayVal band table is
unimplemented and the CompGovt reward loop is absent altogether — so
completing a mission moves your standing with nobody while failing one
still penalises you. And every ordinary ship in the game flies on the
inertialess integrator: `HandleShip` routes `FUN_0043b020` only to
inertialess hulls and everything else to `FUN_0043b4e0`, which
accumulates one-sidedly per axis and never clamps total speed.

Three recurring shapes are worth naming, because they are how a wrong
comment survives:

**A comment that outlives its fix.** `nov_board_capture_pct`'s header
still carried the transposed crew/strength formula hours after the code
was corrected, and would have talked the next reader back out of it.

**One misreading, copied.** The x87 truncate-toward-zero idiom has now
produced six separate findings. Ghidra renders the signed halve as
`((n + 1) - (n < 0x80000000)) >> 1`, which reads like round-up and is
not; that alone caused four more. And the same dead AdjustPrice call has
been misread in three different files.

**A note that names the harmless gap.** `scriptfx_destroy_spob` said the
PE also spawns an explosion — true, and irrelevant beside the fact that
the PE reaches the whole galaxy where we reach the current system.

## The subset pass

All 278 `subset` claims have now been read as well, in six slices. That
completes the audit: **every `PE:` claim in `src/*.c` — 296 `match`, 169
`close`, 278 `subset` — has been checked against its anchor.**

They were not clean. A `subset` fails differently from the other two: it
can be technically true and still useless, disclaiming something small
while quietly omitting something large. The verdict used for that was
MISLEADING, and it was the most common outcome.

The two findings with the widest blast radius:

Police scans destroyed 716 of the 791 shipped missions. `FUN_00401800`
fails a mission only when it carries Flags 0x0020 — 75 do — and
otherwise confiscates the cargo, charges a fine and lets the mission
stand.

And ships carry a SECOND control-bit test. AppearOn at disk +0x16b gates
whether a class exists in the universe at all, distinct from the
Availability at +0x6c that gates the shipyard; the Fed Destroyer sells on
`b78 & P30` and appears on `!b333`. 135 of 288 classes set it, including
the whole Rebel navy and every cloaked Polaris hull.

Two entries in the recurring-shapes list below earned their place here.
The x87 truncate idiom reached **eight** findings and has now been swept
out of the tree. And the government-index trap took a fifth and sixth
victim, in `nov_flet_link` twice over — once for the missing `-1 <
syst_govt` guard and once for a whole unbanded match arm that makes a
plain LinkSyst name two systems.

The pass also found notes anchored to a typedef, to an orphan comment
block, and — in `draw_message_line` — to a function whose entire content
is the thing the note disclaimed.

On the UI, the review's first job was to separate the exempt from the
real, because SDL rendering is a deliberate placeholder and UI behaviour
is not. Pixel output, fonts, sprite decoding, the texture cache and
fit-to-window scaling are exempt and are listed as such on #54 so nobody
re-files them. Which dialog variant is chosen, which buttons are greyed
or dropped, what text is composed into them, and how a press is tracked
are not exempt, and are #80-#86.

Two things the sweep confirmed about method. Reading the shipped data
still beats reading the binary: the single largest find of the sweep —
weapon Durability sitting at disk +0x68 while we read +0x5a, which is
BurstCount — was settled in one query by dumping both columns and seeing
that they are disjoint by weapon kind. And a wrong offset defends itself.
The header comment above `durability` had drawn the obvious conclusion
from the wrong column, "no CE guided weapon sets it, so every missile
dies to the first hit", and that reasonable-sounding sentence is what a
reader would have trusted.

## Checked and confirmed

| function | anchor | what was verified |
|---|---|---|
| `nov_outf_price` | FUN_0046e910 | Identical. The PE multiplies whenever Flags 0x0200 is set and falls back to the base cost when the product comes out smaller; our `mass > 0` guard reaches the same answer for every input including zero and negative. |
| `nov_outf_mass_tons` | FUN_0046e950 | Identical, including the two easy things to get wrong: a zero or negative mass comes back verbatim rather than as zero, and the proportional scale is the double `0.01` at `0x00575738`. |
| `nov_legal_delta` constants | FUN_00467140 | `0.5` at `0x005757c8`, `0.25` at `0x005757f0`, `0.65` at `0x005757e8`, and the ±32000 clamp as floats at `0x005757e0`/`0x005757e4`. All four as used. |
| `nov_cloak_level_hides` | FUN_0046c7a0 | The three thresholds are data: 24, 8 and 16 at `0x00575840`/`44`/`48`. Checking them also showed all three tests are strictly greater-than, which ours was not — fixed. |
| `nov_board_start_danger` | FUN_00482940 | `rnd(26) + 15`, exactly. |
| `nov_board_danger_mult` | FUN_00482940 | All four multipliers read out of the binary: cargo and outfits `2.0` at `0x00575900`, money `1.25` at `0x00575908`, fuel `1.5` at `0x005758e0`. |
| `nov_board_risk_triggers` | FUN_00482940 | `rnd(100) <= danger`, exactly. |
| boarding constants | FUN_00484230 | The escort fraction `0.1` at `0x00575920`, the divisor `10.0` at `0x00575928`, the ×100 at `0x005758f8` and the money fraction `0.025` at `0x00575910`. All four as used — which is what made the transposed formula worth finding rather than assuming a constant was off. |
| `nov_misn_avail_stel_ok` / `avail_stel_govt` | FUN_00441b40 | Every band, after the government-index rebase was fixed. The PE compares rebased 0-based indices and our `+128` cancels against `nov_spob.government`, which keeps the raw resource id. |
| `nov_misn_avail_ship_ok` | FUN_00441b40 | All four bands exact: 128-896, 1128-1896, 2128-2384, 3128-3384, default arm passes. |
| `nov_misn_roll_ok` | FUN_00441b40 | `AvailRandom < 1` fails, `>= 100` short-circuits, `roll <= AvailRandom` passes. The table is filled `rnd(100)+1`. |
| `nov_misn_offer_dest_elsewhere` | FUN_00441b40 | The same-system test really is gated on AvailStel not naming a specific stellar — `sVar4 < 0x80 \|\| 0x87f < sVar4`. 341 of the 791 shipped missions sit in that range, so getting this backwards would have suppressed all of them. |
| `nov_misn_avail_record_ok` | FUN_00441b40 | All four arms and both operators: 0 passes, -32000 tests this spöb, -32001 tests any, positive is `AvailRecord <= legal`, negative is `legal <= AvailRecord`. |
| `nov_misn_offer_cost` / `_affordable` / `_fits_hold` / `_wants_fuel` / `_ship_ok` | FUN_00441b40, FUN_0043f100 | Verbatim, including the `-50000` sentinel arithmetic, the Flags2 bit-0 hold gate, the 100.0 fuel constant at `0x00575510`, and the 0x2000/0x4000 AiType pairings. |
| `nov_misn_offer_state_init` / `_enter` / `_next` / `_mark_refused` / `nov_misn_pool_remove` | FUN_00448670 | The whole offer-board walk: the loc-3 keep, the list order, the exact-AvailLoc filter, the refused byte set only on decline, and the shift-down on accept. |
| `nov_calendar_month_days` / `_add_days` / `_format` | FUN_00466c40, FUN_00468450 | Leap years on plain `year & 3` with the sign fixup and **no** 100/400 rule; STR# 137 index `month + 0xc`; ordinals 25/26/27 by `day % 10` with 28 forced for `10 < day < 14`. Separators read out of the binary. |
| `require_ok` (crön) | FUN_0046cd80 | `(req & ~have) == 0` on both words, exactly. |
| `nov_legal_status_index` | FUN_00468d90 | The whole ladder, all fifteen rungs, as overwriting tests rather than if/else, then dominated and xenophobic on top. |
| `nov_govt_classmate` | FUN_0046bff0 | Identity, then range, then one index walked across both class arrays — slot-for-slot, not any-against-any. |
| `nov_map_*` (project, zoom, border radius / weight / shade, borders_restart) | FUN_004a8100, 004a74f0, 004aa070, 004aa620, 004a9d10 | Eleven constants read out of the binary and all correct: scale 0.5625, zoom gates 0.5 / 2.0, multipliers 0.75 / 1.3333, radii 11.0 / 22.0, weights 0.4 / 0.2, shade 0.5. |
| `nov_hyper_clear_of_center` | FUN_00465610 + 0044c220 | Base 1000, `+= ModVal x qty` for ModType 23, and — decoded from the FCOMP/FNSTSW rather than assumed — blocked when `d2 <= r2`, so our `>` is right. |
| `nov_hyper_has_fast_jump` / `nov_hyper_departure_ticks` / `add_polar` / `nov_hyper_map_heading` | FUN_0046d080, 0046efb0, 0043b4a0, 0043b670 | Confirmed; the tick counts themselves live in sound resources and cannot be read from the executable. |
| `nov_world_select_best` / `nov_world_day_tick` / `stellar_land_radius` | FUN_00462db0, 00466cb0, 00462410 | The 500 px selection radius as `250000.0`, the transit mask, the armour regen arm with its `DeadTime < 0` pin, and the 150 px default land radius. |
| `spawn_frag` (asteroid) | FUN_00421e60 | Field for field and in the same `rnd()` order, including the `(rnd(41)+80) x SpinRate x 0.01` and the `rnd(2)` sign flip. |
| `nov_pilot_rating_index` | FUN_00469030 | All ten thresholds verbatim, each an independent overwriting test. |
| `nov_port_day_rolls` / `_outf_in_stock` / `_ship_in_stock` / `build_outfits_for` (list logic) / `build_ships` | FUN_00466cb0, 0046a220, 00469e90 | The daily roll order and its RNG consumption, and both shop filter chains test for test — tech ladder, availability, require, roll, sell-anywhere, DispWeight dedup, repeated-max emit. |
| `nov_port_outfit_require_applies` / `_can_sell` / `_trade_in_*` / `_refuel_units` | FUN_00491950, 0048ea70, 00469100, 00491f30 | All four encodings of the require bands including which treat `govt == -1` as in scope; the per-unit sell guards; the 0.25 / 0.5 trade-in fractions; the partial-fill refuel. |
| `junk_match` / `nov_junk_price` / `nov_junk_parse` / `trade_spread` / `trade_row_price` / `trade_apply` | FUN_0048c730, 004bd3c0 | The whole jünk and commodity path, including the break on the inner loop only, the absence of a five-credit floor on jünk, and the three spread constants 1.25 / 1.1 / 1.5 with the dominated case applied last. |
| `nov_weap_speed_cs` / `_decay_loss` / `_asteroid_damage` / `_turret_blind` | FUN_004bd3c0, 00435830, 00436ff0, 0046b360 | The 100.0 speed divisor; decay as strictly-greater so the period is `Decay+1`; beam-to-mass and projectile-to-energy with the x10 on Flags2 0x8000; the 46/136 turret arcs with weapon and hull flags ORed. |
| `nov_weap_is_beam` / `_is_turret` / `_is_point_defense` / `_is_secondary` / `_is_guided` / `_is_planet_type` / `_is_fighter_bay` | various | Every one corroborated at a use site in the PE rather than from the Bible alone: PD is guidance {9,10}, beams {0,3,10}, secondary is `Flags & 2`, guided is guidance 1, planet-type is `Flags2 & 0x400`, fighter bay is 99. |
| `nov_ai_order_is_emerging` / `_is_fighting` / `_is_plundering` | FUN_004159c0, 00410f00, 00415e80 | 21 / 4 / 13, each cross-checked against the order-name pool at `0x0056b010`. |
| `nov_govt_has_class` | FUN_0046bc90 | Confirmed, along with the consistent `+0x0e` disk-to-memory shift on the class and ally arrays. |
| `nov_pilot_cargo_used` / `nov_pilot_sees_cloaked` / `nov_pilot_dominates_any` | FUN_0046a5d0, 004652a0, 00441b40 | Confirmed; the cloak-see mapping of `ModVal & 2` / `& 1` to the two query kinds is the right way round. |
| `nov_outf_cloak_fuel_drain` / `_shield_drain` | 00464db0, 00465090 | `(ModVal >> 4) & 0xf` and `(ModVal >> 8) & 0xf`, read from the raw listing — Ghidra has no function at the first address. |
| `bearing_to` / `dist2_to` / `nov_ai_angle_to` / `traffic_heading_to` | FUN_0043b670, 0043b710 | Algebraically identical on all four quadrants and the degenerate case. The PE quantises to whole degrees through a runtime-built arctan table; ours is continuous. |
| `nov_menu_anim_init` / `_btn_visible` / `_slide_draw_frame` | FUN_0048bc90, 004873b0, 0048c3c0 | The whole main-menu animation, including the x87 half-even correction and the 0.5 at `_DAT_00575938`. |
| `dialog_origin` | FUN_004cf760 | The DLOG's stored top-left is discarded and only its size used, with the same truncating integer halve. |
| `spob_item_for_hub` / `hub_btn_str` | FUN_004a0220 | Seven rects in the PE's order (items 12, 4, 7, 8, 9, 10, 11) and the label table `{0,5,6,7,8,15,9}` against our 1-based equivalent, odd 15/16 mission-BBS entry included. |
| `nov_bar_gamble_play` | FUN_0047dc50 | Byte for byte, including the nested reroll that only fires when the first draw repeats the last card. |
| `app_counted` / `join` / `sort_entries` | FUN_0049c050 | The a/an/two/three chain, the serial comma appearing only when `2 < total`, and the stable descending sweep. |
| `nov_playerinfo_daily_expenses` | FUN_0049a540 | In full, including truncation at every step and the 0.01 at `_DAT_00575948`. |
| `nov_pers_parse` / `nov_char_*` / `nov_oops_*` | FUN_004bd3c0, 004cd4b0, 00424f90 | Every disk offset in three parsers checked against the shipped records rather than the code: 516 përs, the one chär, 19 öops. Each column can be what we claim it is. |
| `nov_strl_*` / `nov_store_*` / `nov_type_eq` / `nov_rmap_parse` / `nov_rle_decode` / `nov_sprite_pe_*` | various | The resource plumbing, traced case by case — including the comment stripper on five inputs and the archive walk's stride 0x110 with the id at +0xc. |

## Checked and wrong

| function | anchor | claimed | actually |
|---|---|---|---|
| `nov_legal_delta` | FUN_00467140 | `match` | That function is the whole flood fill, not the delta. Corrected to `subset`; two behavioural gaps logged (duplicate-system chain, stop condition). |
| `nov_escort_can_hire` | FUN_00468920 | `match` | The limit of six is right, the counting is not. The PE counts live ships parented to the player, in escort state, and **not linked to a mission**; we count roster entries. Corrected to `close`. |
| `capture_finish` | FUN_00482940 | `match` | Two differences. The PE rolls `rnd(10)` on a **successful** capture and scuttles the prize on zero — one capture in ten ends with nothing, and we never roll it. And its arms are transposed: the PE's default makes the **captured** ship your escort while you keep your own; ours makes the old ship the escort and moves you into the prize. Corrected to `close`; logged. |
| `nov_board_capture_pct` | FUN_00484230 | `match` | **Crew and strength were transposed.** The PE divides the boarder's total STRENGTH by ten times the victim's Strength; the flat +10 goes on CREW against five times the victim's Crew; marines are strength, not crew. We had every one of those the other way round. Fixed, not just re-annotated — every constant was already correct, so the formula was the only thing wrong. |
| `nov_weap_parse` durability | FUN_004bd3c0 | field offset | **Durability is disk +0x68, not +0x5a; +0x5a is BurstCount.** The loader says so and the shipped data says so twice over — across all 81 CE weapons the two columns are disjoint, +0x68 nonzero on exactly the eight guided munitions point defence shoots at and +0x5a on exactly the rapid-fire guns. Every missile in the game had durability 0. Fixed, with a data-backed regression test. |
| AvailRating wiring | FUN_00441b40 @ 00441ec8 | `match` | The comparison is against rating **points**, the strength-weighted accumulator, not the kill count we were passing. 222 shipped missions gate on it and twelve ask for 10000 or more, so those chains never opened. Fixed. |
| `nov_world_gravity_step` | FUN_0046e2f0 | `match` | The floor on the scaled squared distance is **30.0**, not 0.01 — the pull stops growing 548 px out, not 10 px. Gravity was up to three thousand times too strong up close. The test meant to catch it compared two distances that both sat inside the floor. Fixed. |
| `nov_govt_allied` | FUN_0046bc90 | `match` | Identity is the PE's **first** statement, before any range test, so two independents are allies. We returned false on a negative id first. Fixed. |
| `nov_govt_enemy` | FUN_0046bdf0 | `match` | An out-of-range pair does not return false — it skips the Enemies lists and lands on the xenophobia test anyway. So a xenophobe is an enemy of the unaffiliated, and we left independent traffic unmolested. Fixed. |
| `nov_port_build_outfits_for` pricing | FUN_0048ea70 | `match` | **The outfit shop does not adjust prices.** All three PE outfit sites call AdjustPrice and clobber the result unread (0048f743, 0049000b, 00490f2f), pricing off raw OutfitPrice; only the ship path stores it (00494b57). Rank PriceMod and the low-tech discount were moving outfit prices that the original leaves alone. Fixed. |
| `nov_flet_quote_digits` | FUN_004259b0 | `match` | The first `#` of a run rolls 1-9 and only the rest roll 0-9, so a number can never have a leading zero. Ours rolled 0-9 throughout. Fixed. |
| `nov_traffic_spawn_pickup_v` | FUN_0041f800 | `match` | Three constants wrong: the angle takes **two** rolls (`+rnd(30) -rnd(15)`, not `rnd(30)-15`) and the speed is `(rnd(40)+30)/100`, not `(rnd(15)+30)/30`. Fixed; the missing position offset logged. |
| `nov_reinforce_can_call` | FUN_00413610 | `match` | The ally gate is asked flat out with no short circuit for a government-less flët, which we let through. Fixed; the missing force parameter and cooldown reset logged as #78. |
| `nov_ai_retreat_on_shields` | FUN_00402e50 | `match` | The retreat is nested inside a has-target guard we never check, and a përs overrides the courage-class threshold. #76. |
| `nov_traffic_target_nearest` | FUN_00462bd0 | `match` | The PE takes the nearest **hostile**; we have no hostility test at all. #77. |
| `nov_jam_chance` / `_check` / `nov_combat_apply_jamming` / `nov_jam_from_govt` | FUN_00431530, 00464810 | `match` | Wrong formula (`100 - draw < strength`, additive, against a draw fixed at spawn — not `min(vuln, strength)` re-rolled per frame), wrong outcome ordering, and the government halving has no AiType condition. #55. |
| `nov_combat_apply_interference` | FUN_0041fd30 | `match` | Confusion is rolled **once at spawn**, not every frame. #56. |
| `nov_combat_split_shot` | FUN_00420d30 | `match` | Guidance constant off by one (PE compares 6, `NOV_GUIDE_BOMB` is 5) and the whole per-child target-acquisition arm is absent. #57. |
| `apply_blast` | FUN_00437780 | `match` | Right box, wrong set: we skip player escorts, which the PE treats as ordinary ships. #58. |
| `nov_traffic_spawn_explosion` | FUN_004211d0 | `match` | The 1000-1063 arm is unimplemented and negatives spawn where the PE spawns nothing. #59. |
| `nov_combat_next_secondary` | 0044eab4 | `match` | Two eligibility filters missing, so W lands on weapons the PE refuses. #60. |
| `stamp_shot` | FUN_0041fd30 | `match` | The per-shot jam draws and the random animation frame are not stamped. #63. |
| `nov_weap_blast_ion` / `nov_pd_range` | FUN_0046f3f0, 0043a310 | `match` | Both round half-up where the PE truncates; `nov_pd_range`'s base also ignores the submunition chain. #61, #62. |
| `build_offer_list` destinations | FUN_00441b40 | `match` | The PE rejects a mission whose destination cannot be placed; we store -1 and offer it. #64. |
| `nov_misn_offer_from_ship_ok` | FUN_00441b40 | `match` | The dominate sentinels fall through to the numeric compare in ship mode; we exempt them. #65. |
| `nov_misn_pool_rebuild` / `nov_misn_auto_abort` | FUN_0043cf00, 00447d90 | `match` | Unstable DispWeight sort, and two clamps the PE does not have. #66. |
| `nov_bits_eval` / `nov_bits_apply` | FUN_00447f20, 00448020 | `match` | Wrappers claiming `match` over callees that claim `close` on the same anchor; the PE's leading-token whitelist is absent, so a top-level `[` expression is false there and true here. #67. |
| `nov_spob_can_land_state` / `_is_port_state` | FUN_0046e3f0, 0046e440 | `match` | We reject uninhabited and transit stellars the PE accepts. #69. |
| `nov_map_route_commit` | FUN_004a8080 | `match` | No duplicate-system resolution, and it cancels the destination on a miss where the PE writes nothing. #70. |
| `nov_galaxy_known_level` / `_wormhole_dest` | 00456ca0 | `match` | Level 1 lives in a different field (`+0x1ec`, not `+0x90 == 2`), and unlinked wormholes must connect only to other unlinked wormholes. #71. |
| `nov_asteroid_hit` / `nov_asteroid_spawn` | FUN_00462550, 00421830 | `match` | The parent slot is freed **after** the fragment loop, not before, and the animation frame is seeded randomly. #72. |
| `ang_diff` / `nov_world_grav_exempt` | FUN_0046b210, 0046e120 | `match` | The PE anchor returns an unsigned magnitude; and grav_exempt is missing its hull-flag arm. #73. |
| `nov_pilot_cloak_scan_bit3` / `nov_port_outfit_at_max` / `nov_rank_adjust_price` | FUN_0046ca60, 004656a0, 0049d640 | `match` | The NPC scan arm is missing; the max tally reads one mod slot of four and never fills `limit_out`; and the price rounds where the PE truncates. #74. |
| `trade_apply` / `trade_qty_start` | FUN_0048c730 | `match` | The arms match but the free-hold ceiling they clamp against ignores escort capacity. #75. |
| `nov_misn_pool_select` / `roll_ship_strings` / `nov_misn_accept_offer` | FUN_0043cf00, 0043f8c0 | `match` | Behaviour correct; anchors wrong or shared. Two functions cannot both `match` one 200-line routine. #68. |
| `nov_plt_parse` date | FUN_004cb260 | field offsets | **Day and year were swapped.** `004cbe71`..`004cbe91` writes +0x14 to 0x73545a, +0x16 to 0x73545c and +0x18 to 0x735458; NewPilot fills the same three globals from the chär's day/month/year, which is how 23/6/1177 becomes the 23rd of June 1177. Every imported CE pilot arrived on day 1177 of year 23. Fixed. The doc's field table had the destination column right and only the names wrong, which is why it read as confirmation. |
| `nov_hail_bribable` | FUN_0047e470 | `match` | The PE's first question is whether the ship has a government at all — an unaffiliated one always takes money. The arm had no parameter to live in. Fixed. |
| `nov_pers_link_ok` | FUN_004235c0 | `match` | The last three bands are guarded on the system having a government, without which the 20000 band is satisfied by all 91 independent systems; and the first band starts at 9999, not 10000, because the comparison is against a zero-based index where -1 means independent. Fourth instance of the index-versus-id trap. Fixed. |
| `nov_char_load` | FUN_004cd290 | `match` | That function is the default-chär scan, not a fetch by id — the PE has no fetch-a-chär-by-id at all, only by resource name. #87. |
| `check_spobs` / `check_systs` | FUN_004bd3c0 | `match` | Missing the transit-body gate, so twenty stellars draw warnings the PE never prints; and the reciprocal-link warning names the wrong system as the source. #87. |
| `offer_as_active` | FUN_0043d240 | `match` | That function resolves the offer's travel and return bands into spöbs and sets four fields ours never touches; ours is a field-copy shim over already-resolved values. #54. |
| `draw_target_brackets` | FUN_0042ede0 | `match` | The red band is "currently targeting you or an escort, timer expired, not disabled, AI type outside a set of eight" — not government hostility. #86. |
| `nov_playerinfo_extras` / `_honor_outfits` | FUN_0049c050 | `match` | The extras blob does not end with the item list — the trade-in value follows it; and the honors blob groups and counts rather than emitting bare names. #84. |
| `nov_ship_parse` weapon slots | FUN_004bd3c0 @004c1abc | `subset` | **Eight stock weapon slots, not four.** The second four are at disk +0x6ce/+0x6d6/+0x6de and the loader reads both halves in one i = 0..3 loop into one eight-entry array. 52 of the 288 shipped classes populate the second half, every one of them with all four of the first slots already full. Fixed, with a data-backed test. |
| `nov_ion_mobility` | FUN_00463e70 | `close` | The curve was said to be ours because "the Bible gives no curve" — it is in the binary in three places that agree exactly, `1 - min(frac, 0.7)` above a charge of 0.2. Floor 0.3, not 0.05. Fixed. |
| `nov_plt_parse` / `nov_hail_bribable` / `nov_pers_link_ok` | — | `match` | See the rows above; all three fixed. |
| main-screen panel wiring | — | n/a | Not a `match` claim but found the same way, by comparing a screenshot of the original: the legal-status line printed the system's name, the combat rating printed a bare kill count where the PE shows one of STR# 138's eleven words, and the date read the no-chär fallback. Fixed. |
| credits formatting | FUN_00465af0 | none | The original abbreviates — "123,456", then "2.29M" above a million, hundredths truncated. We printed the raw integer everywhere. Fixed. |
| `nov_ship_parse` InherentGovt | FUN_004bd3c0 @004c1497 | `subset` | The attribute and combat bands are transposed; 192 of 288 hulls are in the affected band. Invisible today only because the one consumer that distinguishes them is inverted the same way. #89. |
| `nov_shan_parse` / `nov_shan_gun_world_offset` | FUN_004b4ee0, 0046c5c0 | `subset`/`match` | Exit-Y sign, PosZ sign, and PosZ indexed per class where the PE indexes per exit point. #88. |
| `nov_pe_trig_init` / `nov_starfield_*` / `nov_profile_end` | 00461830, 0046ebf0, 0042e590, 0046fe80 | `match` | Four more `floorf(x + 0.5f)` where the PE truncates, plus a star X offset that subtracts the sprite width rather than half the viewport. #91. |
| `space_tick` | FUN_004186b0 | `match` | The PE runs AI before the shot loop; we run shots first. One frame of skew on every seeker. #91. |
| `goods_of` / `nov_mapinfo_goods` / `nov_mapinfo_ports` | FUN_00468210, 004682d0, 004a51f0 | `match` | The commodity-exchange bit is not checked, and the port list drops hypergates the PE shows. #92. |
| `trade_qty_start` / outfit sell prompt | FUN_0049e8e0 | `match` | Every Sell prompt was captioned "Amount to bet:" — the caption index is chosen by a mode argument only the gamble passes as 2. Fixed. |
| `scriptfx_change_ship` / `scriptfx_regen_spob` | FUN_00449370 | `match` | A hull swap healed, recharged and refuelled the player; and stellar regeneration reaches only the current system where the PE reaches the whole galaxy. First fixed, second #93. |
| `nov_board_roll` / `nov_ion_add` / `nov_ship_inertialess` / `nov_interf_blank` | various | `match` | Transposed Booty arm; a clamp the PE does not have; a missing escort arm; an RNG draw the PE burns and we skip. #90, #92. |
| `nov_hail_assist_price` | FUN_0047e470, 0047f9c0 | `close` | **The fee was two hundred times too high.** 5e-07 (0x005758a8) is the ordinary wealth scale; the 1e-04 (0x005758b0) we used for both arms belongs only to the Flags-0x8000 one. And the rounding to thousands and both clamps sit after the cap and run whether it fired or not, so the answer is always a round thousand in [1000, 20000] — nesting them inside the cap let a poor pilot be quoted 900. Fixed. |
| `nov_hail_pay_line` | FUN_004826a0 | `match` | The amount goes through the abbreviating credits formatter, not `%ld` — "1.23M credits", not "1234567 credits". Fixed, using the port of that routine that was already in the tree. |
| `nov_hail_bribe` / `_bribe_demand` / `_is_own_escort` | FUN_0047f9c0, 0047e470 | `match` | No player-entered offer exists in the PE; declining is an insult that sets the ship on you and adds a permanent 1000 to the next demand. The demand is the same figure as the assistance fee, not a caller's base scaled by mood. And the own-escort test has three terms, the third being the mission link. #95. |
| eight functions on FUN_0047e470 | — | `match` | Only `nov_hail_info` earns it, being the only one that reproduces a complete branch rather than lifting an expression out of six hundred lines. The rest downgraded. |
| `nov_pe_trig_init` | FUN_00461830 | `match` | Rounding where the idiom truncates, **and** the exact 180/pi where the PE uses a truncated 57.2957795. Together those make atan(1) 45 here and 44 there. Fixed, and the test now pins the quirk. |
| `nov_body_thrust_write_pf` | FUN_0043b020 | `match` | The heading is truncated to a whole degree and goes through the PE's 360-entry tables, so thrust direction is one of exactly 360 vectors; we used a continuous sinf/cosf. Fixed. |
| `nov_message_post` / `sync_status_bar_intf` / `update_player` | 0047e2d0, 004cda50, 0044aa70 | `match` | A missing suppression gate; an anchor that is really the ïntf parser, with the two inherent governments read in an order that is wrong twice over and cancels; and a routine Ghidra will not decompile, downgraded on those grounds rather than on a found defect. #94. |
| `apply_blast` / `dist2_to` | FUN_00437780 | `match` (holds) | The BlastRadius loop verified statement-for-statement: the square AABB with `<=`, flat mass/energy damage inside it (falloff is ionization's alone), the "attack" argument passed as zero so blast victims blame nobody, and the owner-skip `target == owner && (Flags 0x0100 \|\| owner != 0)` that makes the player — and only the player — eat their own blast without the sparing bit. Our scoping (player held outside the NPC array) reproduces it. #51. |
| `nov_combat_split_shot` / `nov_weap_sub_heading` / `nov_weap_sub_allowed` | FUN_00420d30 | `match` (holds) | Verified against the split: SubType/-1 and SubCount<1 gate, SubLimit `> 0 && <= depth`, sub-level + 1, Guidance-6 children inheriting the parent velocity, the positive-theta uniform spread `theta - rnd(2*theta+1)` and the negative-theta even fan `-(|theta|*(count-1))/2 + |theta|*index` with the PE's integer halving. Seeker re-acquisition is a documented modelling difference, not a defect. #51. |
| `nov_asteroid_hit` | FUN_00462550 | `match` (holds) | The four steps verified: resource boxes `(rnd(101)+50) * YieldQty / 100` truncated with box size `(type>>2)+1`; the particle burst; the explosion; and sub-asteroids `rnd(FragCount) + FragCount/2` (the PE's floored signed halve) picking between the two fragment types. The #72 fixes (parent slot freed last, so a full field spawns no fragments) hold. #51. |
| `nov_interf_mod_clamp` / the outfit-apply loop | FUN_0046abb0 | `match` -> **bug found** | The clamp holds, but FUN_0046abb0 sums ModType 24 over ALL FOUR mod slots and nov_port_rebuild_ship read only the primary. Two shipped outfits carry it in a secondary slot — "Physical Sense" (252, ModVal 50) and "Sigma Electrical Rewiring" (334, ModVal 20) — so their interference reduction was silently dropped. Fixed; a real-data test pins it. #51. |
| `nov_port_rebuild_ship` / `nov_port_apply_outf` | FUN_0046d4b0, FUN_00463xxx stat scans | **systemic bug** | The single-slot read was not confined to interference: the whole per-mod handling — the pilot-modifier switch AND the base-stat applier — read only the primary of an outfit's four mod slots. Shipped combo outfits place Shield/ShieldRech/Armor/Accel/Speed/Turn/Fuel, Murk, Jam, IonDissipate and MaxTurrets in secondary slots (ModType 8 alone on 39 outfits), and all of them were dropped. Both now iterate all four slots, as the PE does. Real-data tests pin Sigma Electrical Rewiring's ShieldRech +50 and interference +20. #51. |
| all-slot mod audit | — | swept | Following the systemic fix, audited every remaining single-slot ModType read. Already correct (scan all four): `nov_jam_strength`, `nov_outf_find_mod`, `nov_port_outfit_at_max` (ModType 27), the afterburner and ramscoop rate scans. Fixed: the NPC cloak in `resolve_default_outfits` (faithfulness — no stock outfit puts cloak in a secondary slot). The AMMO check in `nov_validate` is a diagnostic and left. #51. |
| `nov_damage_apply` / `resolve_player_kill` | FUN_004192d0, FUN_004688e0 | `subset` (holds) | The shield/armor arithmetic verified against the damage core: energy off shields (+0x54), mass off armor (+0x58) only once shields are down, the shield floor -MaxShields x 0.1 (_DAT_00575208), and the no-kill armor-to-1.0 clamp. The exactly-zero-armor kill boundary was checked directly: FUN_004688e0's threshold _DAT_00575744 is 0.0, so a ship dies at armor <= 0 — matching our kill-at-<=0, and correctly distinct from the stellar < 0 (#115). The knockback, FOF/aggression and mission-ship arms of the anchor are the callers' or open, as the subset note says. #51. |
| `nov_junk_price` | FUN_0048c730 | `match` (holds) | base x spread bought-here, base / spread otherwise, truncated — matches the two price builds. #51. |
| `nov_ai_calc_odds` + the player-rating scale | FUN_004133f0 | `subset` (holds) | The ratio hostile / max(1, self+ally) matches, and the caller's player-strength term was checked against the anchor: rating / (shuttle Strength x 0x1900) clamped to the two constants, which read_bytes confirms are _DAT_005750d8 = 1.0 and _DAT_005751a0 = 2.0. Our caller uses `clamp(rating/(base x 6400), 1, 2)` — exact. #51. |
| `nov_misn_roll_ok` / `nov_misn_avail_record_ok` / `nov_misn_avail_rating_ok` | FUN_00441b40 | `subset` (holds) | The three availability gates verified against MisnAvail: AvailRandom passes on roll <= AvailRandom (>= 100 always, < 1 never); AvailRecord is record >= AvailRecord for positive, record <= AvailRecord for negative, with the -32000/-32001 dominated bands; AvailRating is rating >= AvailRating (< 1 ignored). MisnAvail's closing loop also matches the mission index at runtime image +0x4d, independently confirming the #46 id offset. #51. |
| `nov_board_capture_pct` | FUN_00484230 | `match` (holds) | Verified against the capture tail: strength/(target x 10) x 100, +10 when crew > target_crew x 5, marines in the numerator, the negative-marines flat add, +5 - rnd(11) jitter, clamp [1, 75], and the govt-0x800 / can't-hire zeroes. read_bytes confirms every constant: escort frac 0.1 (_DAT_00575920), crew factor 10.0 (_DAT_00575928), x100 (_DAT_005758f8), max 0x4b. The PE truncates the base pct before the integer additions; since those are all integers, floor(base)+ints == floor(base+ints), so our end-truncation is equivalent. #51. |

## Bible-only band (57 functions)

The 57 match claims anchored to a Bible field rather than a PE routine
(`nov_spob_is_hypergate` Flags2 0x1000, `nov_weap_is_turret` Guidance
3/4/7/8/9/10, `nov_ship_jump_days` = 1 + (mass>99) + (mass>199), the
guidance-mode predicates, the dësc-id ranges, the QuickDraw PackBits
unpackers, ...) have no distinct PE function to decompile — the field
value IS the specification. They are exercised on the shipped data by
the corpus and validate tests. Spot-checked `nov_ship_jump_days` (holds)
and the guidance overlaps (PD 9/10 subset of turret 3/4/7/8/9/10, as
EV Nova defines). Verified to the extent the Bible allows.

## Progress note (this session)

Swept the combat/damage, economy, AI and mission-availability priority
bands. All ~14 functions checked held against their anchors EXCEPT one,
which turned up the session's headline defect: the whole per-outfit
handling (`nov_port_rebuild_ship` + `nov_port_apply_outf`) read only the
primary of an outfit's four mod slots, silently dropping every
Shield/Armor/Accel/Speed/Turn/Fuel, Murk, Jam, IonDissipate,
MaxTurrets and Interference mod a combo outfit placed in a secondary
slot (ModType 8 on 39 shipped outfits alone). Fixed and tested. The
match-verification epic remains open — this is a representative sample,
not the full 315 — but the priority bands are swept and the biggest
class of bug it targets is closed.

## Method

For a function claiming `match`, decompile its anchor and compare
statement by statement, paying attention to:

- **what the PE counts or iterates**, which is where `nov_escort_can_hire`
  went wrong — the same limit over a different set;
- **the boundary cases**: zero, negative, and the exact comparison
  operator. `IsCloaked` was three strictly-greater tests and we had one
  of them as `>=`;
- **constants**, which can be read straight out of the binary with
  `read_bytes` and are the cheapest thing to confirm;
- **whether the anchor is the right function at all**. A big PE function
  decomposed into several of ours should have one of them anchored
  `subset` rather than all of them `match`.

## Full sweep (8-agent parallel pass + triage)

The 257 PE-anchored `match` claims were split into eight batches and
decompiled by parallel readers, each reporting divergences only. The 57
Bible-only claims were reviewed separately (above). Every reported
divergence was then re-verified against the decompile before any edit;
the fixes that landed, and the claims found faithful, follow.

### Divergences fixed

- **`nov_port_rebuild_ship` / `nov_port_apply_outf`** — read only the
  primary of an outfit's four mod slots (headline defect; see the
  progress note above).
- **`nov_traffic_spawn_pickup_v`** — jettison pods used a cos/sin push
  swapped from `add_polar`; now `x += sin·mag, y -= cos·mag`.
- **`nov_traffic_launch_defender`** — launched the dëde's first ship;
  the PE makes a weighted pick over the ship list.
- **`nov_asteroid_spawn`** — implemented only the box-fill arm; the PE's
  per-frame top-up (FrameSimUpdate, param 1) seeds at the view EDGE.
  Added the edge arm and a one-shot box fill on system entry.
- **`nov_outf_mass_tons`** — scaled proportional mass with `0.01f`; the
  PE constant is the double `0.01` (0x00575738), one ULP larger, so an
  exact-multiple-of-100 product truncated a ton low.
- **`nov_map_project` / `nov_map_border_weight`** — rounded
  (`floorf(x+0.5)`, `(int)(v+0.5)`); the PE uses the x87 FIST idiom and
  truncates toward zero.
- **`nov_map_gate_select`** — a miss cleared only `nav_index`; the PE
  clears both nav fields (`+0x6a` and `+0x6c`).
- **`nov_reinforce_can_call`** — a forced call skipped the `odds<=0`
  gate. In FUN_00413610 that gate (player+0xc914 <= 0) sits before the
  ally check and `param_2` never reaches it; force skips only the later
  fleet-MaxOdds tolerance. Split into two gates.
- **`scriptfx_change_ship`** — healed a disabled player to FULL armour
  after a hull swap and clamped armour/shields DOWN to the new maxima.
  FUN_00449370's step loop lifts armour only until the ship clears its
  disable threshold and never clamps down.
- **`nov_stellar_anim_step`** — a Flags2 0x0001 (frame-0-between) stellar
  animated 0,1,0,1 forever; a single modulo counter cannot remember the
  next real frame. Added the PE's second counter (spob +0x478) for the
  0,1,0,2,0,3 sequence; the plain/random strips now also discard the
  timer remainder and step at most once per call (FUN_0042cd10).
- **`nov_combat_fire_aimed`** — applied the 0.8 freefall-bomb velocity
  scale to every bomb-firer and never dropped the muzzle add. FUN_0041fd30
  scales and drops the muzzle only for the player's ship (index 0) on
  Guidance 5/6; NPCs keep the muzzle and are not scaled. Gated on the
  player team. (Function is `close`, not `match`.)
- **`nov_oops_active_at`** — returned the FIRST matching disaster; the
  PE (FUN_0048c730) resets to base and re-adds each disaster's delta in
  slot order, so the LAST overlapping disaster on a commodity wins.

### Reclassified

- **`nov_galaxy_wormhole_dest`** — `match` → `close`. The unlinked branch
  deviates on purpose: the PE picks one random wormhole galaxy-wide and,
  if it lands on a LINKED one, drops the player back in the current
  system (a jump to self); we pick uniformly among only-unlinked
  wormholes and always deliver a real destination. Deviation stated.

### Reviewed, no divergence

- **`nov_map_route_clear`** — the "also clear nav dest" report was wrong:
  the PE fills the route array (DAT_00735404) and the button flag, NOT
  the nav destination. Our armed jump correctly survives; the test that
  asserts this is right.
- **`nov_port_outfit_can_sell`** — the caller sells unit-by-unit (qty=1)
  and breaks on the first failing guard, which IS the PE's partial-batch
  behaviour. The function is never called with qty>1.
- **`nov_ai_retreat_on_shields`** — the `max_shields<=0` guard matches the
  PE's natural result (0 max ⇒ no retreat); the negative-pers-threshold
  case still fires as documented.
- **`nov_port_ship_in_stock`** — the extra `buy_random>=1` guard is
  redundant with `buy_random>=roll` (roll in [1,100]) for zero and
  negative BuyRandom; behaviour is identical.

## Low-severity band (second agent pass)

A follow-up pass decompiled six functions the first sweep had flagged
only as notes. Two were genuine, one is an inactive cheat, three held.

### Fixed

- **`nov_playerinfo_extra_outfits` / `_honor_outfits`** — iterated
  `pilot->inv` (pickup order) with an unstable sort. FUN_0049c050 sweeps
  the dense resource-indexed outfit array: extras come out descending
  DispWeight with an ascending-index tie-break and a group's rank is its
  lowest-id (leader) member's; honors come out in plain ascending-index
  order with no weight sort. Now sweeps in ascending outfit id, sorts
  extras with a stable descending insertion sort, and emits honors
  unsorted.
- **`nov_body_thrust_write_additive_pf`** — guarded every axis on the
  cap. FUN_0043b4e0 applies the cap only when step and cap components are
  both strictly positive or both strictly negative; otherwise (the only
  reachable case being a zero cap with a non-zero step — MaxSpeed 0 while
  thrusting off-axis) it adds the step unconditionally. Reproduced the
  three-way branch, so a MaxSpeed-0 hull now accelerates unbounded as the
  engine does.

### Documented (inactive cheat)

- **`nov_weap_asteroid_damage`** — the PE (FUN_0042f270) multiplies
  asteroid damage by 2 when the DAT_00596d34 "double damage" cheat is on.
  It is 0 in normal play and needs a cheat global we do not carry;
  omission noted in the anchor.

### Reviewed, no divergence

- **`outfit_apply_buy` / outfitter checkout** — the PE's per-unit order
  (apply+add, then charge, ship recalc once after) yields the same final
  credits/inventory/ship as our charge-then-apply-then-rebuild, since
  neither reads the other's quantity and the rebuild is idempotent. The
  PE's cash-underflow clamp is unreachable dead code (every unit is gated
  on full price first), matching our per-unit stop.
- **`nov_misn_avail_stel_ok`** — every AvailStel band matches; our
  narrower id bounds map the extra ranges to non-matching ids, so both
  reject identically. The one unmodelled arm (DAT_00773eea auto-pass) is
  a caller-context global, outside this pure predicate.
- **`nov_menu_anim_init`** — the 0.5 stagger (_DAT_00575938) and the CE
  -1/-6/-11 slide counts reproduce FUN_0048bc90 exactly; the
  DAT_00735489 snap-to-end arm is handled by our tick's skip path.
