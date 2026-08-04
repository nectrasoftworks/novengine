# Module index

This document maps public modules to roles.

Headers live in `include/nov_*.h`.
Sources live in `src/nov_*.c` unless noted.
App-only pieces use headers under `src/`.

## Foundation

| Module | Role |
|--------|------|
| `nov_types` | Fixed-width types, result codes, Mac fourcc type |
| `nov_endian` | Big-endian read helpers for resource and save bytes |
| `nov_path` | Path join helpers |
| `nov_log` | Diagnostic narrative to stdout |
| `nov_rnd` | Random source used by spawn and chance logic |
| `nov_notify` | Bridge for player-facing messages from core to app |
| `nov_unimplemented` | Stub logger for deferred PE entry points (generated) |

## Resource I/O

| Module | Role |
|--------|------|
| `nov_rez` | Open old BRGR `.rez` archive into memory |
| `nov_rmap` | Parse `resource.map`; type format and ASCII aliases |
| `nov_store` | Multi-file catalog, lookup by `(type, id)`, plug-in override |
| `nov_validate` | Scenario warnings (loader-style diagnostics) |

## Graphics data

| Module | Role |
|--------|------|
| `nov_rle` | Decode `rlëD` / `rle8` sprite sheets to RGBA |
| `nov_shan` | Ship animation / gun exit fields (`shän`) |
| `nov_pict` | Subset Mac PICT decode (nebulae and landscapes) |
| `nov_cicn` | Colour icon decode (map art, target brackets) |
| `nov_nebu` | Nebula resources and active nebula selection |
| `nov_display` | Per-object screen placement for the draw pass |

## Galaxy and map

| Module | Role |
|--------|------|
| `nov_syst` | System (`sÿst`) records: links, spobs, interference |
| `nov_spob` | Stellar (`spöb`) records: services, strength, weapons |
| `nov_galaxy` | Graph of systems for map and travel |
| `nov_map` | Map projection and hyperspace destination selection |
| `nov_mapinfo` | Right-panel trade and shop summary for a system |
| `nov_world` | Runtime system: stellars, land radius, gate light, regen |
| `nov_hyper` | Jump sequence state inside the player update |
| `nov_pemap` | PE star-map predicates (reference rules) |
| `nov_interf` | Sensor interference (static on radar) |
| `nov_starfield` | Background star scroll |

## Ships and combat

| Module | Role |
|--------|------|
| `nov_ship` | Hull class (`shïp`) flight and outfit-relevant fields |
| `nov_weap` | Weapon (`wëap`) records |
| `nov_outf` | Outfit (`oütf`) records |
| `nov_phys` | Continuous flight physics (float degrees / libm) |
| `nov_pemath` | PE degree tables (quantised angles) for fidelity work |
| `nov_combat` | Shots, beams, damage application hooks |
| `nov_pd` | Point defence pass |
| `nov_ion` | Ionization charge on ships |
| `nov_jam` | Guided weapon jamming vs government ECM |
| `nov_asteroid` | Asteroid field slots and update |
| `nov_shiprt` | PE-style per-ship runtime record (scaffold for ports) |

## AI and traffic

| Module | Role |
|--------|------|
| `nov_ai` | AI decision layer (`AI_Routines` family) |
| `nov_ai_move` | Movement state steering executor |
| `nov_traffic` | NPC pool, FX, FOF, integration with combat |
| `nov_dude` | Dude pools (random ship classes + AI type) |
| `nov_pers` | Special persons (`përs`) |
| `nov_flet` | Fleet definitions and spawn parameters |
| `nov_escort` | Escort fleet hire, orders, limits |
| `nov_board` | Boarding / plunder odds and dialog support |
| `nov_hail` | Radio hail and comm responses |

## Port and economy

| Module | Role |
|--------|------|
| `nov_port` | Outfit/ship lists, inventory, port services logic |
| `nov_trade` | Six standard commodities |
| `nov_junk` | Specialised junk commodities |
| `nov_oops` | Planetary disasters that skew prices |
| `nov_rules` | Cross-cutting rules: landing, bombs, tribute glue |

## Missions and story

| Module | Role |
|--------|------|
| `nov_misn` | Mission (`mïsn`) parse, offer, progress, goals |
| `nov_bits` | Control bits 0..9999 and expression evaluation |
| `nov_scriptfx` | Set-expression effects that leave the pilot blob |
| `nov_cron` | Timed universe events (`crön`) |
| `nov_desc` | Description (`dësc`) load |
| `nov_desc_expand` | Token expansion (`<DST>`, `{bN …}`, gender, …) |
| `nov_char` | Starting character template (`chär`) |
| `nov_news` | Bar news composition |
| `nov_playerinfo` | Player-info prose builders |

## Politics and standing

| Module | Role |
|--------|------|
| `nov_govt` | Government (`gövt`) relations and flags |
| `nov_legal` | Per-system legal record propagation |
| `nov_rank` | Ranks / honours (`ränk`) |
| `nov_dominate` | Demand tribute and defender fleets |

## UI resources and shell (core-side)

| Module | Role |
|--------|------|
| `nov_strl` | STR# string lists |
| `nov_intf` | Interface rect layouts (`ïntf`) |
| `nov_ditl` | DITL item walk (Mac dialog items) |
| `nov_dialog` | Engine modal dialog widgets (stand-in for DLOG) |
| `nov_menu` | Main menu actions, colours, button geometry |
| `nov_prefs` | Preferences fields and dialog mapping |
| `nov_keys` | Rebindable control map and defaults |
| `nov_sound` | Named sound cue play / test counters |
| `nov_profile` | Frame profiler slots |
| `nov_pilotlog` | Text pilot dump (`pilotlog.txt` style) |
| `nov_plt` | CE `.plt` pilot reader (compatibility research) |
| `nov_save` | Clean-room NOVP pilot save read/write |
| `nov_peports` | PE spaceport button row layouts (reference) |

## App layer (`novapp`)

These are not in `include/` as a stable public API for `novcore`.

| File | Role |
|------|------|
| `nov_app.h` | Shared app types: modes, player frame, draw decls |
| `nov_app_state.h` / `.c` | Global app state and mode frame declarations |
| `nov_events.c` | SDL event handlers |
| `nov_frame_sim.c` | Space simulation tick |
| `nov_frame_draw.c` | Menu / map / world draw frames |
| `nov_player.c` | Player update (input, fuel, land dwell, jump) |
| `nov_session.c` | Hull load, land/port, hyperspace, save pack/apply |
| `nov_draw.c` | Textures, brackets, shots, stellars, stars |
| `nov_mapui.c` | Map UI drawing and interaction glue |
| `nov_port_ui.c` / `.h` | Landed hub and shop presentation |
| `nov_dlgui.c` | Dialog UI helpers |
| `nov_scriptfx_app.c` | App-side script effect application |
| `nov_font.c` / `.h` | Bitmap / TTF text |
| `nov_status.c` / `.h` | Status bar |
| `main.c` | Entry point and loop dispatch |

## Tools (not libraries)

| Binary | Role |
|--------|------|
| `nov-list` | List resources |
| `nov-export-sprite` | Export sprites |
| `nov-test-*` | Automated tests (see [TESTING.md](TESTING.md)) |

Python / Ghidra helpers under `tools/` support PE census and annotation
checks. See [RE-WORK.md](RE-WORK.md).

## Naming conventions

| Pattern | Meaning |
|---------|---------|
| `nov_*` | Engine symbol |
| Resource spellings `shïp`, `spöb`, … | MacRoman fourcc as in Nova / EVNEW |
| ASCII aliases `ship`, `spob`, … | For CLI and tests via `nov_type_parse` |
| `PE: FUN_00xxxxxx` | Provenance note on a function |
| `NOV_ERR_*` | Negative result codes |

## How to add a module

1. Add `include/nov_foo.h` and `src/nov_foo.c`.
2. Register `src/nov_foo.c` in `CMakeLists.txt` (`NOV_CORE_SOURCES` or
   `novapp` sources).
3. Keep gameplay pure of SDL unless the module is app-layer.
4. Add `nov-test-foo` with synthetic fixtures.
5. Annotate every public function with a `PE:` (or `TODO(RE):`) line.
6. Update this index when the module is stable.
