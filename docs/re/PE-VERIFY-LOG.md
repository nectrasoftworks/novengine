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

## Checked and confirmed

| function | anchor | what was verified |
|---|---|---|
| `nov_outf_price` | FUN_0046e910 | Identical. The PE multiplies whenever Flags 0x0200 is set and falls back to the base cost when the product comes out smaller; our `mass > 0` guard reaches the same answer for every input including zero and negative. |
| `nov_outf_mass_tons` | FUN_0046e950 | Identical, including the two easy things to get wrong: a zero or negative mass comes back verbatim rather than as zero, and the proportional scale is the double `0.01` at `0x00575738`. |
| `nov_legal_delta` constants | FUN_00467140 | `0.5` at `0x005757c8`, `0.25` at `0x005757f0`, `0.65` at `0x005757e8`, and the ±32000 clamp as floats at `0x005757e0`/`0x005757e4`. All four as used. |
| `nov_cloak_level_hides` | FUN_0046c7a0 | The three thresholds are data: 24, 8 and 16 at `0x00575840`/`44`/`48`. Checking them also showed all three tests are strictly greater-than, which ours was not — fixed. |

## Checked and wrong

| function | anchor | claimed | actually |
|---|---|---|---|
| `nov_legal_delta` | FUN_00467140 | `match` | That function is the whole flood fill, not the delta. Corrected to `subset`; two behavioural gaps logged (duplicate-system chain, stop condition). |
| `nov_escort_can_hire` | FUN_00468920 | `match` | The limit of six is right, the counting is not. The PE counts live ships parented to the player, in escort state, and **not linked to a mission**; we count roster entries. Corrected to `close`. |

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
