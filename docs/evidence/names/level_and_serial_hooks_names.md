# Level and controller initialization hooks

[Names and their evidence](README.md)

These US names await review.

These entries have empty US bodies. The names identify the arguments
or the call sites that distinguish them. The addresses below are the
US call instructions. No original purpose is assumed.

The [eight-byte entry](../boundaries/game/mapping/game_unreferenced_return_stub_splits.md)
after `buga_ground_mark_queue_init` already has its own body and size
in the split. It still belongs to the preceding function's registered
span for comparison.

The [level loader](../../../src/game/levels/level_model_and_collision.c) supplies an index,
model address and table offset for the color groups, and the materials
address for the surface flags. Each nonempty group has two more offsets
relative to the same model. The [two drawing passes](../../../src/game/system/game_main_loop.c)
supply a display list and a view index. Their callbacks consume and
return pointers to eight-byte commands. The update callback receives a
separate argument that the US level update sets to zero.

## Initialization

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15008BE0` | `level_before_ground_effects_noop` | [effects_init_level](../../../src/game/effects/level_effect_setup.c) calls this at 0x1500E524 after texture scrolling and immediately before `buga_ground_effects_init`. |
| `func_15007644` | `serial_after_pad_setup_noop` | [serial_init](../../../src/game/system/controller_init.c) calls this at 0x1500621C after assigning all four controller pad pointers. |
| `func_15012770` | `level_effect_reset_noop` | [level_reset_effect_state](../../../src/game/levels/level_effect_defaults.c) calls this at 0x1500E5D8 between resetting the debris targets and clearing the emission point users. |
| `func_1501748C` | `player_init_mask_noop` | [player_state_init](../../../src/game/players/player_and_scene_setup.c) passes the player mask on all 16 iterations at 0x15017434. [level_load](../../../src/game/levels/level_start.c) passes `gPlayerMask` at 0x15007FF8. |

## Level loading

All three calls are in [level_load](../../../src/game/levels/level_start.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502AAF0` | `level_after_fog_init_noop` | The call at 0x15007DFC follows `fog_init_level` and takes no arguments. |
| `func_1502AAF8` | `level_before_model_load_noop` | The next empty call at 0x15007E08 receives `gLevel`, immediately before `level_load_model` receives it. |
| `func_150039B0` | `level_before_scene_groups_noop` | At 0x15007E54, the loader passes `gLevel` after building the collision trees and before `scene_groups_load`. |

## Frame updates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15165F70` | `scenery_before_texture_scroll_noop` | [level_update_scenery](../../../src/game/levels/level_scenery_callbacks.c) calls this at 0x15174A08 before `texture_scroll_update` and `level_texture_orbit_update`. |
| `func_1501C860` | `level_after_scenery_noop` | The [frame update](../../../src/game/system/game_main_loop.c) calls this at 0x150192B8 between `level_update_scenery` and `frame_buffer_index_noop`. |
| `func_1501C870` | `actor_after_visibility_noop` | In `level_update_actors` the call at 0x15018E18 follows `actors_update_visibility` and precedes the pause check. |
| `func_1515D6C8` | `level_after_reflection_queue_noop` | At 0x150193AC, `level_update` makes this empty call after `actor_queue_water_reflections`. |
