# View shake presets and scene camera state

[Names and their evidence](README.md)

These US names await review.

The shake state has two access paths. Script command 17 normally waits for the state written by camera_shake_stop, but its optional fifth argument can force a restart. Both use the same per-view records. The other scene flags are independent. In particular, the tank factory code shows when the flag is written, without identifying a separate consumer.

The camera scripts use [actor query](../../../src/game/events/event_actor.c) 0xBB for the parent's spawn index (-1 if absent), 0xBC for carriedActor and 0x9A for horizontal distance. In the arena, (distance - 300) divided by 900 is clamped to the unit interval and used to blend the ranges, distance and height. The two local camera layouts are particular views of camera storage.

## Camera shake

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800895D0` | `gCameraShakePresets` | [camera_shake](../../../src/game/camera/camera_shake.c) selects a row at ten times the preset index. Each of [nine rows](../../../src/game/data/game_data_800895D0.c) supplies four frequencies, four durations and two levels in that order. |
| `D_800DC310` | `gCameraShakeStateWords` | The [camera event handler](../../../src/game/camera/camera_point_views.c) checks word zero of row viewIndex for 5 before starting a shake. This is an alias at gCameraShakes + 0x50, the state member of [CameraShake](../../../include/types.h). The 26-word stride is the full 0x68 bytes per view. camera_shake_stop writes 5 there. |

## Local offsets

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800894C8` | `gSwimCameraInitialOffset` | [camera_move_swim](../../../src/game/camera/camera_swim_and_follow.c) initializes its offset from this zero vector before selecting distance and rotating it by pitch and yaw. |
| `D_80089544` | `gCameraShotInitialOffset` | [camera_process_commands](../../../src/game/camera/camera_commands.c) copies (0, 0, -400) for shot modes 0 and 2 and rotates the offset using the shot angles. |

## Persistent scene choices

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088710` | `sBarnCameraSelection` | [Barn Inside](../../../src/game/camera/camera_update_barn_inside.c) keeps the last selection from queries 0x4024 through 0x4027. With the sentinel 999 replaced by 0x9003 or 0x9009 through 0x900B, it sends the low twelve bits to command 4 on 0x4000. |
| `D_80088800` | `gDinoArenaCameraRestored` | [Dino Arena](../../../src/game/camera/camera_update_dino_arena.c) clears this latch in the boss sequence. Restoring the transport slot or seeing an unset latch takes the camera back through the aim and distance setup and sets the latch. |
| `D_80088A90` | `gTankFactoryTransportCameraActive` | [Tank Factory](../../../src/game/camera/camera_update_tank_factory.c) sets it to one on the branch that requests mode 8 in the transport slot, even if camera_save_mode returns zero. A successful restore clears it. |
| `D_80088B44` | `gHorrorIntroSoundTicks` | [The intro update](../../../src/game/levels/horror_intro_drift_requests.c) counts down in states 3 and 4. Expiry plays sound 0xF and sets the next interval to 192 through 255 ticks. |
