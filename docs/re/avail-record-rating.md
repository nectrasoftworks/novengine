# Mission AvailRecord / AvailRating (legal + combat rating)

**Sources (PE / Bible, not invented):**
- Ambrosia *Nova Bible* — mïsn **AvailRecord** / **AvailRating** fields; Appendix I (Combat Ratings), Appendix II (Legal Status); chär Status1–4 / Kills.
- CE mïsn scan: `@4` AvailRecord, `@6` AvailRating (BE i16); common CE values `rec=1..6`, `rat=0` or small positives; `-1` rating ignore.
- PE pilot dump: `FUN_004ca2c0` prints `Legal status: %i (in system %i)` and `Kills: %i` (`docs/re/decomp/004ca2c0_FUN_004ca2c0.c`).

## Bible rules (clean-room)

### AvailRecord
| Value | Meaning |
|-------|---------|
| `0` | Ignored |
| `> 0` | Pilot legal in this system must be **≥** value |
| `< 0` (not dominate) | Pilot legal must be **≤** value (more criminal) |
| `-32000` | Player has **dominated this stellar** |
| `-32001` | Player has **dominated at least one** stellar |

Legal is a signed standing value (positive = good, negative = criminal). Appendix II labels (Clean / Citizen / Criminal…) are display tiers over government crime tolerance; **AvailRecord compares the raw legal number**.

### AvailRating
| Value | Meaning |
|-------|---------|
| `-1` | Ignored |
| `0+` | Pilot combat rating must be **≥** value |

Combat rating is the PE kill/strength sum (Bible Appendix I thresholds for *labels* only; AvailRating uses the raw rating number).

## Engine

| Piece | Locus |
|-------|--------|
| Gate helpers | `nov_misn_avail_record_ok`, `nov_misn_avail_rating_ok` |
| Offer filter | `nov_misn_build_offers(..., pilot)` applies both when `pilot != NULL` |
| Pilot fields | `nov_pilot.legal`, `.combat_rating`, `.dominated_any`, `.dominated_spob` |
| Progress MVP | Each new traffic kill: `combat_rating = kill_count`, `legal += Δkills` |

## Tests

- `nov-test-misn`: pure table for record/rating/dominate gates.
- CE blob parse still covers On* / AvailBits; offer list integration uses pilot when main builds board.

## Deferrals

- Per-government / per-system legal table (PE array at `DAT_00733bc8` family).
- Full crime-tolerance normalization for display strings (STR# 134).
- chär Status1–4 bootstrap of starting legal (Trader chär has Govt/Status unused → 0).
- Dominate stellar action path (flags only until politics).
