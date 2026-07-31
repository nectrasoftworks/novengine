# Mission goals (kill + escort + special-ship + time)

**PE / Bible:**
- ShipCount / ShipGoal: Bible mïsn; PE mission slots in `FUN_0043f100` / cargo path `004438d0`.
- Disk CE layout (see `nov_misn_parse` header): ShipGoal @38, TimeLimit @0x40,
  CanAbort @0x42 (walkthrough sweep proved the +0x40/+0x42 pair; an earlier
  revision's @68 read is wrong — it is −1 across CE).
- Kill/bounty: ShipGoal **0** (Destroy) + ShipCount → kill quota.
- Escort: ShipGoal **3** (Escort) → hired wingman must stay alive; land complete needs fleet count > 0.
- Observe/Rescue/Chase: ShipGoal **4/5/6** (Bible): observe = specials must be
  onscreen; rescue = specials start disabled, board one; chase = specials all
  destroyed or driven to jump out.
- TimeLimit: days; deadline fails via `nov_misn_on_day_pass` (hyper) and land timeout scan.

## Clean-room

1. **Kill goal:** `ship_goal == DESTROY` (or legacy none) + `ship_count > 0` + no cargo → `kills_needed`.
2. **Disable goal:** `ship_goal == DISABLE` → `special_quota`; `nov_misn_update_special_goals` counts living role=2 with PE disable thr.
3. **Board goal:** `ship_goal == BOARD` → `special_quota`; `nov_misn_note_boarded` on capture/plunder of role=2.  
4. **PickupMode BOARD:** same API loads mission cargo once (`try_add_mission_cargo`) so CE storyline cargo chains (e.g. misn 350/394/639) can complete.
5. **Escort goal:** `ship_goal == ESCORT` (or name contains "Escort") → `escort_required`; fail if `escort_alive==0`; complete only if `escort_fleet_count > 0`.
6. **Observe goal:** `ship_goal == OBSERVE` → quota forced to 1; done when a
   living role=2 special shares the system (`specials_spawned && alive>0`).
   Cloak is not modeled, so presence stands in for "onscreen".
7. **Rescue goal:** `ship_goal == RESCUE` → quota forced to 1; specials spawn
   with `disabled=1`; `nov_misn_note_boarded` (role 2) completes it.
8. **Chase goal:** `ship_goal == CHASE` → done when specials seen alive this
   system visit (`specials_seen`) are all destroyed or hypered out. The seen
   latch (reset with `specials_spawned` each visit) keeps a failed spawn from
   counting as an empty battlefield.
9. **Time limit:** `time_limit > 0` → `deadline_day = cal.day + time_limit`; fail past deadline.
10. **CanAbort:** `can_abort == 0` blocks `nov_misn_abort` / abort_first.
11. Cargo goals remain S1.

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
| behav 0 / goal DESTROY / CHASE | HOSTILE role=2 |
| goal OBSERVE / RESCUE / BOARD / DISABLE | NEUTRAL role=2 (RESCUE also disabled) |

`nov_misn_spawn_specials` after hyper / leave land; once per system visit (`specials_spawned`).

## Deferrals

Exact -3/-4 system resolution via spob→syst; special-ship AI depth beyond FOF
(e.g. observe targets that actively evade, cloak for OBSERVE).