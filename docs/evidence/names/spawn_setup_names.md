# Spawn records, paths and actor sound slots

[Names and their evidence](README.md)

These US names await review.

[Level loading](../../../src/game/levels/level_start.c) supplies
the level number to [spawn setup](../../../src/game/levels/spawn_data.c).
The fixed records occupy 0xF0 bytes in the default case and
0x300 bytes for the eight listed multiplayer levels. At 48
bytes per [record](../../../include/types.h) those prefixes
are 5 and 16 records. The [bank 0E list](../data-layout/us_spawn_records.md)
follows the chosen prefix. The loader then allocates the state
and delay arrays for their combined count.

[spawns_update](../../../src/game/actors/actor_spawning_and_shots.c) runs the
two ranges separately. Its prefix argument selects the range
ending at the split. The distance gate within an attempted
spawn uses its own fixed index test of 5.

## Record ranges and paths

When the delay reaches zero, that call still returns without
spawning. The distance modes compare squared XZ distance to
650, 1300 or 2750 squared. Flag 8 rejects a visible box in any
active view. The ID chooser can skip record zero on a restart,
so its name makes no guarantee that the result is unused.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150169A0` | `spawns_load_level` | Resets the model tables, copies the selected prefix, appends bank 0E and initializes paths. Applies player appearances, loads actor sounds, fills zero IDs and attempts both ranges. |
| `D_800D2101` | `gSpawnPrefixCount` | Saved before the level records are appended. The path lookup subtracts it from the record index. |
| `func_15017114` | `spawns_load_paths` | Each player or bot gets two points. For the remaining records from the split onward, nonzero offsets in bank 0x10 give the points relative to the bank entry. |
| `func_15004F30` | `model_reset_resource_tables` | Clears the vertex, descriptor, reference count, release timer, route, batch, triangle and texture-coordinate tables for 187 models. |
| `func_15083DA0` | `spawns_choose_record_id` | Starts at 1. Each matching ID advances the candidate and resets the scan index before the loop increments it. Caps the result at 255. |
| `func_150825C0` | `spawns_try_record` | Skips occupied, inactive, sentinel and delayed entries before the distance and view tests. Calls actor_spawn with the record and index. |

## Actor setup and updates

The [update loop](../../../src/game/actors/actor_and_player_updates.c) advances both
counters. The [movement code](../../../src/game/actors/actor_movement_combat_and_animation.c)
reads the count. The [player code](../../../src/game/players/player_movement_and_slopes.c)
uses the steps in a periodic expression. Only the count is
reset in this spawn loader.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D1548` | `gActorUpdateCount` | Zeroed at spawn setup. Incremented by one per actors_update. Movement skips a step when it equals one. Also used as the address just after gActors. |
| `D_800CC250` | `gActorUpdateSteps` | actors_update adds gFrameSteps. Player effects use the low bits for a phase and alternating states. |
| `func_150829D8` | `actor_init_no_shove_flags` | Called on spawn and during zone handling. Updates the noShoveFlags bits, setting bit 1 for the default level case only when the extension test passes. |
| `func_15084C30` | `actor_randomize_model_94_animation` | Checks model index 0x94. Chooses the animation time by reducing a random word modulo the animation duration. |

## Model sound tables

The [bank 12 layout](../data-layout/us_actor_sounds.md)
gives 24 slots per populated table. [actor_event_resolve_sound](../../../src/game/animation/actor_animation_events.c)
uses the table when the sound index is at least 2000. The
loader tests the pointer outside the model range check. An
out-of-range type can therefore encounter the previous pointer.
The names describe the actual tests without assuming such a
record occurs in a level.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15016850` | `spawns_load_actor_sound_tables` | Scans the model bytes of spawn records. For a new model below 187 it loads its bank 0x12 table and records a non-null pointer. |
| `D_800BE590` | `gActorSoundTableCount` | Initialized to zero. Counts the model IDs and pointers saved together by the loader. |
| `D_800BE598` | `gActorSoundTableModels` | The model ID at each index is compared during loading and again when an actor spawns. |
| `D_800BE5A8` | `gActorSoundTables` | The sound event indexes first by the actor's saved soundTableIndex, then by the masked sound ID minus 2000. |
| `func_15084CB0` | `actor_find_sound_table` | Finds the first matching model index in the parallel list and returns its slot. Returns zero when none matches. |
