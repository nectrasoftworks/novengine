# Mission goals (kill + escort + time)

**PE / Bible:**
- ShipCount / ShipGoal: Bible mïsn; PE mission slots in `FUN_0043f100` / cargo path `004438d0`.
- Disk CE layout (see `nov_misn_parse` header): ShipGoal @38, CanAbort @66, TimeLimit @68.
- Kill/bounty: ShipGoal **0** (Destroy) + ShipCount → kill quota.
- Escort: ShipGoal **3** (Escort) → hired wingman must stay alive; land complete needs fleet count > 0.
- TimeLimit: days; deadline fails via `nov_misn_on_day_pass` (hyper) and land timeout scan.

## Clean-room

1. **Kill goal:** `ship_goal == DESTROY` (or legacy none) + `ship_count > 0` + no cargo → `kills_needed`.
2. **Disable goal:** `ship_goal == DISABLE` → `special_quota`; `nov_misn_update_special_goals` counts living role=2 with PE disable thr.
3. **Board goal:** `ship_goal == BOARD` → `special_quota`; `nov_misn_note_boarded` on capture/plunder of role=2.  
4. **PickupMode BOARD:** same API loads mission cargo once (`try_add_mission_cargo`) so CE storyline cargo chains (e.g. misn 350/394/639) can complete.
4. **Escort goal:** `ship_goal == ESCORT` (or name contains "Escort") → `escort_required`; fail if `escort_alive==0`; complete only if `escort_fleet_count > 0`.
5. **Time limit:** `time_limit > 0` → `deadline_day = cal.day + time_limit`; fail past deadline.
6. **CanAbort:** `can_abort == 0` blocks `nov_misn_abort` / abort_first.
7. Cargo goals remain S1.

## Special ships (ShipSyst / ShipDude)

**Disk:** ShipCount@32, ShipSyst@34, ShipDude@36, ShipGoal@38, ShipBehav@40.

| ShipSyst | Engine MVP |
|----------|------------|
| -6 follow | spawn in current system |
| -1 accept | spawn if current == accept_syst |
| 128+ | spawn if current == id |
| -2…-5 | spawn in current (approx) |

| ShipBehav / Goal | FOF |
|------------------|-----|
| behav 1 / goal ESCORT | FRIENDLY role=2 |
| behav 0 / goal DESTROY | HOSTILE role=2 |

`nov_misn_spawn_specials` after hyper / leave land; once per system visit (`specials_spawned`).

## Deferrals

Exact -3/-4 system resolution via spob→syst; board/disable/observe/rescue AI goals beyond FOF.