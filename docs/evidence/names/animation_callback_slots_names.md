# Animation end and event callback slots

[Names and their evidence](README.md)

These US names await review.

[actor_animation_events](../../../src/game/animation/actor_animation_events.c) holds three distinct tables. The numbers below are decimal, zero-based indices. [actor_script_run_callback](../../../src/game/actors/actor_script_commands.c) selects gActorCallbacks at 0x80086150. [The animation player](../../../src/game/actors/actor_movement_combat_and_animation.c) takes the end handler from gAnimationEndCallbacks at 0x8008630C. The animation event loop uses the event ID to select gActorEventCallbacks at 0x800863FC.

The empty entries have distinct addresses except for the nine slots sharing one handler. Their names describe the dispatch and behavior visible in this build. The purpose of the flag at actor offset 0x1CB is unknown.

Actor byte 0x100 is a separate set of flags. The event 68 write, bit changes in the jump and climb handlers, and tests in player_choose_animation, actor_update_landing and player_update_landing tie these flags to movement animation.

## Animation ends

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1506D950` | `actor_animation_shared_noop` | Empty target shared by animation end indices 0, 7, 25, 26 and 27 and event IDs 0, 15, 21 and 27. |
| `func_1506B070` | `animation_end_noop_5` | Empty routine at index 5 of gAnimationEndCallbacks. |
| `func_1506B368` | `animation_end_noop_15` | Empty routine at index 15 of gAnimationEndCallbacks. |
| `func_1506B5A4` | `animation_end_noop_19` | Empty routine at index 19 of gAnimationEndCallbacks. |
| `func_1506B5AC` | `animation_end_noop_20` | Empty routine at index 20 of gAnimationEndCallbacks. |
| `func_1506B3B0` | `animation_end_noop_29` | Empty routine at index 29 of gAnimationEndCallbacks. |
| `func_15073C48` | `animation_end_noop_50` | Empty routine at index 50 of gAnimationEndCallbacks. |
| `func_15073F54` | `animation_end_noop_53` | Empty routine at index 53 of gAnimationEndCallbacks. |
| `func_1506B5B4` | `animation_end_21_set_flag` | Entry 21 writes 1 to the current actor byte at 0x1CB, as does animation_end_play_39. |
| `func_1506B5CC` | `animation_end_22_set_flag` | Entry 22 makes the same store as entry 21 through a separate function. |

## Animation events

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1506D4EC` | `actor_event_noop_16` | Empty handler for event ID 16 in gActorEventCallbacks. |
| `func_1506DCF8` | `actor_event_noop_45` | Empty handler for event ID 45 in gActorEventCallbacks. |
| `func_1506DDB8` | `actor_event_noop_50` | Empty handler for event ID 50 in gActorEventCallbacks. |
| `func_1507304C` | `actor_event_noop_120` | Empty handler for event ID 120 in gActorEventCallbacks. |
| `func_1506ED4C` | `actor_event_set_movement_animation_flags` | Event 68 copies the parameter byte into the flags tested by player_choose_animation and the landing paths. |

## Parameter callbacks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1506F8C0` | `actor_callback_11_pass_zeros` | Entry 11 calls the empty three-argument hook with the current actor and two zeros. |
| `func_1519EF70` | `actor_callback_11_noop` | Empty hook called from entry 11 of gActorCallbacks. |
| `func_1506FEF8` | `actor_callback_41_pass_zero` | Entry 41 forwards the current actor and zero to the shared empty hook. |
| `func_1506FF24` | `actor_callback_42_pass_one` | Entry 42 forwards the current actor and one to the same hook. |
| `func_151AB920` | `actor_callback_41_42_noop` | Empty two-argument hook shared by the callbacks at indices 41 and 42. |
| `func_1507161C` | `actor_callback_noop_91` | Empty callback at index 91 of gActorCallbacks. |
