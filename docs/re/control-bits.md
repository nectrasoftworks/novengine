# Control bits MVP (S5)

**PE / Bible:**
- Bible: pilot control bits; mission CompBitSet / FailBitSet; outfit OnPurchase.
- PE open item: GHIDRA-BIBLE §17 #4 “Decode control-bit expression VM”.
- Existing decomp mentions bit effects in mission/outfit strings; full expression VM not exported.

## Clean-room MVP

- `nov_bits`: 512-bit array (0–511).
- Ops: `nov_bits_test(b)`, `nov_bits_set(b)`, `nov_bits_clear(b)`.
- Expression MVP (subset of common plugin patterns):
  - empty / null → true
  - single number `N` → bit N set
  - `!N` → bit N clear
  - `N&M` → both set
  - `N|M` → either set
- Gate: outfit shop can require bit via `nov_outf` optional field; missions can require bit on offer.

## Deferral

Full PE string grammar (registers, ranges, complex boolean) until VM export.
