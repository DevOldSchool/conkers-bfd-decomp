# Player death and camera transitions

[Names and their evidence](README.md)

These US names await review.

[player_die](../../../src/game/players/player_death_and_respawn.c) stores its selector in actor extension byte 0x121. During an existing death it only accepts type 9, and only when the stored type differs. The stage is the byte before it. [Actor query 0xE3](../../../src/game/events/event_actor.c) returns a separate shared value.

The [camera](../../../src/game/camera/camera_camera.c) uses the Y coordinate of the actor point as a spring target for lookAt.y. gLevel is a 32-bit value at 0x800BE9F0. The signed halfword at offset two in the big-endian image also reaches [task_start_level_list](../../../src/game/events/task_scripts.c).

The local extension view agrees with [ActorExtension](../../../include/types.h) at 0x46 (bitten), 0x120 (deathStage), 0x121 (deathType) and 0x1AC (onFire). The fire flag selects script value 2 before the type-specific switch, which can replace that value.

## Player transitions

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507CD0C` | `player_begin_death_wipe` | Sets death stage 3. Starts a closing wipe only if the actor's slot is within the active view range. |
| `D_800D18A9` | `gPlayerDeathScriptValue` | player_die sets this byte to 0 through 3 depending on the extension and death type. Actor query 0xE3 returns it. |
| `D_80086B80` | `gPlayerOutSetupDL` | The player-out display starts by calling this texture setup list, which selects G_CC_DECALRGBA. |

## Camera data

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507E1D0` | `actor_get_camera_look_point` | Transforms a local Y offset of 30 times the actor scale by joint 12 for state 1, joint 3 for state 30 or the first joint otherwise. Falls back to the actor position without matrices. |
| `D_800BE9F2` | `gLevelLowHalf` | Signed low halfword of gLevel used by camera initialization and the level task list. |
