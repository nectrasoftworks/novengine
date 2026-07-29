# Audio MVP (S9)

**PE:** `FUN_00416100` strings `"loading sounds"` / `"starting music"`; dispose in `FUN_004acac0` `"disposing sounds"`. weap resources include sound id field (`nov_weap.sound`).

## Clean-room MVP

- `nov_sound` module: init/shutdown; `nov_sound_play(tag)` increments counters (testable without hardware).
- Optional SDL audio device open (silence stream) to prove init path.
- Combat fire and boom call `nov_sound_play("weap")` / `"boom"`.

## Deferrals

Real snd/rez decode, music beds, volume prefs, SDL_mixer.
