# Pilot save/load MVP (S8)

**PE:** Pilot files under `Pilots/`; full format not fully RE'd. Init chain loads last pilot (`FUN_00416100` "opening last pilot file").

## Clean-room format `novpilot` v1

Little-endian file:
```
magic "NOVP" (4)
version u16 = 1
credits i32
ship_id i16
syst_id i16
fuel i32
day i32
cargo[6] i32
bits[64] u8  (512 bits)
inv_count i16
inv[] { id i16, count i16, unit_price i32 }
escort_count i16
escorts[] { ship_id i16, hire_cost i32, name[32] }
```

Keys: **F5** save `Pilots/novslot0.npil`, **F9** load (when data dir known).
