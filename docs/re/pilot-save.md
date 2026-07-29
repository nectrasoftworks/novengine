# Pilot save/load (S8)

**PE:** Pilot files under `Pilots/`; full CE format not fully RE'd (R10 **RE-first**).  
Init chain loads last pilot (`FUN_00416100` "opening last pilot file").

## Clean-room format `NOVP` v2

Little-endian file written by `nov_save_write` / read by `nov_save_read`.

```
magic "NOVP" (4)
version u16 = 2
credits i32
ship_id i16
syst_id i16
fuel i32
day i32
cargo[6] i32
bits[NOV_BITS_BYTES] u8
inv_count i16
inv[] { id i16, count i16, unit_price i32 }
escort_count i16
escorts[] { ship_id i16, hire_cost i32, name[32] }
# --- v2 ---
legal i32
combat_rating i32
dominated_any i32
dominated_spob i16
mission_count i16
missions[] {
  misn_id i16, name[64],
  accept/travel/return/accept_syst i16,
  cargo_type/qty, pickup/dropoff, can_abort, ship_goal/count i16,
  pay_val i32,
  visited_travel, cargo_picked/dropped, deadline_day,
  kills_*, combat_goal_done, escort_required, special_* i32
}
```

**v1** files (no mission/meta tail) still load; missions empty.

Keys: **F5** save `Pilots/novslot0.npil`, **F9** load.  
F5 packs pilot meta + active missions; F9 re-parses mïsn defs from the store when ids resolve so On* strings stay live.

## Tests

- `nov-test-save` — v2 meta + mission pack/unpack  
- `nov-test-playloop` — multi-session mission restore slice  
