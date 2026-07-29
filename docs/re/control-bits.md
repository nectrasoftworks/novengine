# Control bits (Nova ncb)

**Sources:**
- Ambrosia *Nova Bible* — Test expressions / Set expressions (primary A-grade grammar).
- CE mïsn string scan (Nova Files): AvailBits / OnAccept / OnSuccess / OnFailure / OnAbort offsets.
- PE: `"propagating mission bit effects"` in `docs/re/decomp/00416100_FUN_00416100.c`; GHIDRA-BIBLE §17 #4 still open for **VM entry address**.

## Grammar (Bible)

### Test expressions
- Empty → **true**
- `bN` / `BN` / bare `N` → bit N set?
- `!` negation, `&` and, `|` or, `( )` grouping
- `G` gender (engine: 1 = male default)
- `Pxxx` registered (engine: always 1 for BYO CE)
- `Oxxx` has outfit, `Exxx` explored (engine: 0 until wired)

### Set expressions
- `bN` / bare `N` → set bit
- `!bN` → clear
- `^bN` → toggle
- Space-separated ops; no parentheses
- `R(a b)` random — engine skips group (no mutation inside)
- `Sxxx` `Kxxx` `Axxx` … — engine skips (cash/gov side effects deferred)

## CE mïsn disk offsets (empirical)

| Field | Offset | Kind |
|-------|--------|------|
| AvailBits | `0x5c` | test |
| OnAccept | `0x25a` | set |
| OnSuccess | `0x359` | set |
| OnFailure | `0x458` | set |
| OnAbort | `0x557` | set |

## Engine

- `nov_bits` — 10000 bits (`NOV_BITS_MAX`)
- `nov_bits_eval` — test VM
- `nov_bits_apply` — set VM
- `nov_misn_build_offers` — gates on AvailBits
- accept → OnAccept; complete → OnSuccess; fail → OnFailure; abort → OnAbort
- S5 high-pay (>20k) still also requires bit 7

## Tests

`nov-test-bits`: Bible examples + CE AvailBits shapes + set apply + b9999.  
`nov-test-misn`: OnSuccess applied on land complete.

## Deferrals

- Named PE VM function (xrefs from string / `00416100` bit propagation).
- Outfit BuyOn / OnPurchase disk fields.
- O/E context, R() random branch, S/K cash/gov ops.
