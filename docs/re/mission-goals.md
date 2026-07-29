# Mission goals S6 (kill + escort)

**PE / Bible:**
- ShipCount special ships: Bible mïsn ShipCount; PE mission slots in `FUN_0043f100` / cargo path `004438d0`.
- Kill/bounty: PE combat kill counting; mission ship goals incomplete in decomp — clean-room uses ShipCount as kill quota when cargo_qty==-1 and ship_count>0.
- Escort mission: protect wingman until return (uses fleet + travel/return).

## Clean-room

1. **Kill goal:** if `ship_count > 0` and no cargo requirement, need `kills_needed = ship_count` combat kills after accept (player traffic.kill_count delta).
2. **Escort goal:** if mission name contains "Escort" or ship_count>0 with pickup none and cargo none — require hired escort alive until return land; fail if all escorts dead.
3. Cargo goals remain S1.

## Deferrals

Special ship spawn tables, exact PE goal flags.