# Architecture

## Purpose

**novengine** is a portable C99 engine that plays EV Nova data.

It separates **rules** (core) from **presentation and OS** (app).
This split lets tests run game logic without a window when the path
allows it.

## Layers

```
┌─────────────────────────────────────────┐
│  novengine (src/main.c)                 │
│  Boot, argument parse, main loop        │
├─────────────────────────────────────────┤
│  novapp (STATIC library)                │
│  SDL, events, draw, session, player     │
│  frame, port UI, font, status           │
├─────────────────────────────────────────┤
│  novcore (STATIC library)               │
│  Resources, physics, combat, missions,  │
│  ports, AI, save, bits, trade, …        │
└─────────────────────────────────────────┘
```

### novcore

- Lives in `src/nov_*.c` (most modules) with public headers in `include/`.
- Parses `.rez` archives and resource records.
- Holds gameplay state types: ships, systems, missions, traffic, combat.
- Does **not** own the SDL window or the main event loop.
- Links `libm` for physics trigonometry on Linux.

### novapp

- Lives mainly under `src/` with app headers (`nov_app.h`,
  `nov_app_state.h`, `nov_font.h`, `nov_port_ui.h`, `nov_status.h`).
- Links SDL2 (and optional SDL2_ttf).
- Owns session flow: load pilot, land, hyperspace, pack/apply save.
- Owns input handlers and mode frames (menu, map, space, landed).
- Provides draw helpers and texture caches.

**Rule:** `novcore` must not include `nov_app.h`.
App state is not part of the public engine API.

### novengine

- Single translation unit: `src/main.c`.
- Loads the game directory into a `nov_store`.
- Initialises subsystems and enters the game loop.
- Each loop tick: process events → simulate → draw one mode → present.

## Game modes

Defined in `src/nov_app.h`:

| Mode | Value | Role |
|------|-------|------|
| `MODE_SPACE` | 0 | Flight and combat |
| `MODE_LANDED` | 1 | Spaceport hub and shops |
| *(retired)* | 2 | Old hyperspace screen (unused) |
| `MODE_MAP` | 3 | Galaxy map / jump picker |
| `MODE_MENU` | 4 | Main menu: new / open / prefs |

Mode 2 stays reserved so old integers do not change meaning.

## Main data flow

### Boot

1. Parse CLI (`game-dir`, `--ship`, `--system`).
2. Init store, world, combat, traffic, bits-related tables.
3. `nov_store_load_game_dir` merges `Nova.rez`, `Nova Files/`, plug-ins.
4. Validate scenario data where implemented.
5. Load art (sprites, menu, fonts, sound cues as available).
6. Enter menu or start flight state.

### Frame (space)

1. Drain SDL events (`nov_events.c`).
2. Run `space_tick` / player frame (`nov_frame_sim.c`, `nov_player.c`).
3. Update NPCs, shots, asteroids, stellar weapons, missions as wired.
4. Fill `display_pass` (`g_disp`) with screen positions.
5. Draw (`nov_frame_draw.c`, `nov_draw.c`).
6. Present the frame.

### Landed

1. Hub selection drives port UI (`nov_port_ui.c`).
2. Shops, missions, trade, news, and player info call **core** helpers.
3. Lift-off returns to `MODE_SPACE`.

### Persistence

1. Session code packs a `nov_save_blob`.
2. Writer serialises the clean-room **NOVP** format.
3. Loader unpacks into pilot, missions, bits, legal, and related maps.

See [SAVE-FORMAT.md](SAVE-FORMAT.md).

## State ownership

| Kind of state | Typical owner |
|---------------|---------------|
| Resource catalog | `nov_store` |
| Current system + stellars | `nov_world` |
| Player ship body / combat | app sim + `nov_combat` |
| NPCs in system | `nov_traffic` |
| Control bits, inventory | pilot / save blob / port |
| Active missions | mission pool + save |
| Modal dialogs, keys | app globals in `nov_app_state` |
| Message line | `nov_message_post` (app) |

Prefer **explicit parameters** for new core APIs.
Avoid new process-wide globals in `novcore`.

## Subsystem groups

| Group | Modules (examples) |
|-------|--------------------|
| I/O and bytes | `nov_endian`, `nov_rez`, `nov_rmap`, `nov_store`, `nov_path` |
| Art | `nov_rle`, `nov_shan`, `nov_pict`, `nov_cicn`, `nov_spin` via world |
| Galaxy | `nov_syst`, `nov_spob`, `nov_galaxy`, `nov_nebu`, `nov_map` |
| Flight | `nov_phys`, `nov_ship`, `nov_weap`, `nov_combat`, `nov_hyper` |
| AI / NPCs | `nov_ai`, `nov_ai_move`, `nov_traffic`, `nov_dude`, `nov_pers` |
| Economy / port | `nov_port`, `nov_outf`, `nov_trade`, `nov_junk`, `nov_oops` |
| Story | `nov_misn`, `nov_bits`, `nov_cron`, `nov_desc`, `nov_char` |
| Politics | `nov_govt`, `nov_legal`, `nov_rank`, `nov_dominate` |
| App shell | `nov_menu`, `nov_dialog`, `nov_prefs`, `nov_keys`, `nov_sound` |

Full list: [MODULES.md](MODULES.md).

## Platform replacements

The PE uses Mac Toolbox, SpriteWorld, Win32, and custom runtime tables.
This engine replaces them on purpose:

| PE area | Engine approach |
|---------|-----------------|
| Window / input | SDL2 |
| Sprite blit | Decode rle → RGBA → SDL textures |
| Fonts | SDL2_ttf + shipped TTF, or built-in glyphs |
| Paths / files | libc + `nov_path` |
| Random | Injectable `nov_rnd` / function pointers |
| Pilot file (CE `.plt`) | Separate reader; play uses NOVP |

Mark such replacements with `PE: none` or `NOT_PORTED` as appropriate.
Do not re-create PE memory layouts unless layout affects observable
behaviour or file compatibility.

## Design principles

1. **Match what the player can see and the save can hold.**
2. **Parse every resource as untrusted input.** Check lengths first.
3. **Keep endian helpers in use.** Never cast disk bytes to host structs.
4. **Complete the path:** load → state → caller → mutate → feedback →
   save → test. A helper alone is not a finished port.
5. **Annotate PE addresses** on implemented behaviour.

See [AGENTS.md](../AGENTS.md) for the full rule set.
