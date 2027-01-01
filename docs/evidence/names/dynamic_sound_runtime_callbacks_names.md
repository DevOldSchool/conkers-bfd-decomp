# Dynamic sound runtime callbacks

[Names and their evidence](README.md)

These US names await review.

[The sound manager](../../../src/main/init_EB00.c) contains all eight functions. The code addresses used as callbacks are 0x70000000 below the US main symbols. All eight entries are function addresses. The C declarations keep their existing types.

## Random intervals

[The intro sources](../../../src/game/levels/level_init_horror_intro.c) and [the action marker](../../../src/game/ui/action_markers.c) provide the call sites. The water test uses the first actor regardless of which of the three sound sources is updating. The dynamic record update passes addresses of the active flag, volume, pan, cents, effect mix and sample in that order. The second random choice writes the record's first halfword directly.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000EB00` | `sound_callback_random_interval` | Three dynamic sound sources in the horror intro supply this callback. It clears the sample when volume is zero or the water flag is set. On timer expiry it sets the record to a sound ID from 0x6C to 0x6E and another wait of 128 to 255 ticks. |
| `D_800CC37D` | `gFirstActorInWater` | This is gActors plus 0xAD, the in_water byte. action_marker_show also indexes this address in steps of 0x32C, one Actor per step. |

## Runtime entries

| Was | Name | Evidence |
| --- | --- | --- |
| `D_1000EB00` | `sound_callback_random_interval_runtime` | The three horror intro sources pass this callback to sound_start_dynamic for initial sound 0x6C. Its main entry is sound_callback_random_interval at 0x8000EB00. |
| `D_1000EBC4` | `sound_callback_fade_out_runtime` | Particle and spray paths use this entry for delayed attenuation. Its main entry is sound_callback_fade_out at 0x8000EBC4. |
| `D_1000EC24` | `sound_callback_play_delayed_runtime` | The delayed sources search for this entry before scheduling another instance. Its main entry is sound_callback_play_delayed at 0x8000EC24. |
| `D_1000ECCC` | `sound_callback_play_at_actor_runtime` | The actor sound wrapper passes this entry with its actor and distance parameters. Its main entry is sound_callback_play_at_actor at 0x8000ECCC. |
| `D_1000EDA0` | `sound_callback_play_at_actor_overlap_runtime` | The overlapping sound wrapper selects this version instead. Its main entry is sound_callback_play_at_actor_overlap at 0x8000EDA0. |
| `D_1000EE70` | `sound_callback_follow_actor_runtime` | Both overlays use this pointer when creating or locating a sound tied to its actor. Its main entry is sound_callback_follow_actor at 0x8000EE70. |
| `D_1000EF40` | `sound_callback_stop_when_silent_runtime` | Dynamic level sources include the sound at the horror intro origin. Its main entry is sound_callback_stop_when_silent at 0x8000EF40. |
| `D_1000EFB4` | `sound_callback_follow_actor_animation_runtime` | The animation sound calls supply a list of animation IDs alongside this entry. Its main entry is sound_callback_follow_actor_animation at 0x8000EFB4. |
