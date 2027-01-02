# Array offsets and frame buffers

[Names and their evidence](README.md)

These US names await review.

Each name belongs to an address the US code constructs when
working with a larger array. In particular, an end label marks the
limit used in a loop comparison. No new allocation starts there
on the evidence of that comparison alone.

## New game flags

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C3A64` | `gFirstWatchedFlagsLowWord` | [save_start_new_game](../../../src/game/system/save_slots_and_settings.c) clears 69 eight-byte entries starting at `gCutscenesWatched`. The stores at 0x150064F8 and 0x15006514 clear the first entry's high and low words in big-endian order. |
| `D_800C3A68` | `gWatchedFlagsFromSecondEntry` | The loop starts at `gCutscenesWatched + 1` after that first pair of stores. Its end address 0x800C3C88 is exactly 68 more entries away. |

## Loop limits

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DC63A` | `gModelResourceUsersEnd` | [model_resources_reset](../../../src/game/zones/zone_model_and_sprite_spawns.c) clears 233 halfwords from 0x800DC468, stopping at this address. |
| `D_800DCD23` | `gAmbientLightColorEnd` | [light_get_ambient_at](../../../src/game/rendering/lights_and_zone_actions.c) scales the three bytes at 0x800DCD20 when no ambient zone covers the point. This is the address after blue. |
| `D_800E0964` | `gEmissionPointUsersEnd` | [level_reset_effect_state](../../../src/game/levels/level_effect_defaults.c) stops after clearing 20 bytes starting at 0x800E0950. |

## Emitter cooldowns

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DD2A1` | `gActor1EmitterElapsedSteps` | Byte 1 of `gParticleEmitterElapsedSteps`. [The emitter](../../../src/game/effects/particles/particle_emitters_and_sprites.c) indexes this four-byte array by actor number and resets a counter when the interval is met. |
| `D_800DD2A2` | `gActor2EmitterElapsedSteps` | The third load and store in `particle_emitter_advance_cooldowns` update the counter for actor index 2, saturating at 255. |
| `D_800DD2A3` | `gActor3EmitterElapsedSteps` | The last load and store update actor index 3. The emission path accepts only indices below four. |

## EEPROM

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800E0A31` | `gEepromPifSecondSkipByte` | One byte after `__osEepPifRam`. [The EEPROM routines](../../../src/game/system/eeprom_write_and_demo_input.c) skip four channels with zero bytes and place the command at byte four. Both the write and status paths form this address while walking the prefix. |

## Second frame buffers

Both pointer arrays have two elements. The code sometimes uses
the address of the second element directly. The suffix `1` means
the frame buffer index, with the first slot at index zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE9CC` | `gDisplayListBuffer1` | [display_list_alloc](../../../src/game/rendering/display_list_allocation.c) puts the second display list at `gDisplayLists[1]`. [game_update_message](../../../src/game/system/game_main_loop.c) frees element zero and then the pointer four bytes later at this address. |
| `D_800C3E84` | `gActorMatrixBuffer1` | [actor_matrices_alloc](../../../src/game/actors/detached_parts_and_actor_matrices.c) allocates two buffers of 64 bytes per matrix. The second store goes four bytes past `gActorMatrices`. [actor_matrices_begin_frame](../../../src/game/actors/actor_draw_and_pose.c) reads the array by frame index. |
