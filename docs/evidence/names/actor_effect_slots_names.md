# Actor effect and movement hooks

[Names and their evidence](README.md)

These US names await review.

[Actor startup](../../../src/game/effects/actor_start_effects.c) indexes gActorStartEffectCallbacks using [model and level selectors](../../../src/game/data/game_data_800A5E60.c). The [actor state effect](../../../src/game/effects/actor_state_effect_update.c), [script command](../../../src/game/actors/actor_script_commands.c) and [sprite update and draw](../../../src/game/effects/sprite_effects.c) tables have independent numbering. All indices here are decimal. The slot identifies each empty routine without assigning an effect to it.

[thrown_object_update](../../../src/game/actors/actor_death_and_projectiles.c) passes X, Z and Y plus 50 to the [height search](../../../src/game/effects/sprite_hooks_and_surface_height.c). The signed side test is the Y component of the cross product of the two triangle edges from vertex zero. The search divides candidate heights by 256, compares absolute distances, and retains the earlier candidate on a tie. It can select a height above the reference.

## Startup and actor state

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514E824` | `actor_start_effect_noop_9` | Empty handler at index 9 of gActorStartEffectCallbacks. |
| `func_1514D96C` | `actor_start_effect_noop_11` | Empty handler at index 11 of gActorStartEffectCallbacks. |
| `func_1514DB58` | `actor_start_effect_noop_13` | Empty handler at index 13 of gActorStartEffectCallbacks. |
| `func_1514DE88` | `actor_start_effect_noop_21` | Empty handler at index 21 of gActorStartEffectCallbacks. |
| `func_1514DE38` | `actor_start_effect_noop_34` | Empty handler at index 34 of gActorStartEffectCallbacks. |
| `func_1514DE44` | `actor_start_effect_noop_35` | Empty handler at index 35 of gActorStartEffectCallbacks. |
| `func_1514DE2C` | `actor_start_effect_noop_40` | Empty handler at index 40 of gActorStartEffectCallbacks. |
| `func_151AA170` | `actor_state_effect_noop_8` | Empty handler at slot 8 in the separate actor state effect table. |

## Script moves

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15075BB8` | `actor_script_begin_move_flag_2` | Command 36 begins movement then sets bit 0x2 in moveFlags. |
| `func_150779A8` | `actor_script_go_to_path_point_mode_11` | Command 105 initializes the path point move then changes moveMode to 11. |

## Actor and sprite effects

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151045E0` | `actor_draw_type_3_entry_noop` | Called before the [scripted movement update](../../../src/game/actors/tank_controls_and_immune_states.c) changes the actor draw type to 3. The hook is empty. |
| `func_15104608` | `actor_shot_part_hit_noop` | Called with three hit coordinates and the owner in cases 9 and 10 of [actor_apply_shot_part_damage](../../../src/game/actors/actor_spawning_and_shots.c). The hook is empty. |
| `func_151045F4` | `sprite_effect_update_keep_alive` | Update callback 18 always returns 1. Zero would mark the sprite dead. |
| `func_15104620` | `sprite_effect_allow_draw` | Draw callback 2 always returns 1. Zero would skip drawing in this view. |
| `func_15104634` | `collision_find_nearest_upward_height` | Out of the surfaces with a positive Y normal, returns the height closest to the reference Y through an output pointer. |
