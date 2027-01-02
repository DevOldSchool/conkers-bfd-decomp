# Level effect resets and scene hooks

[Names and their evidence](README.md)

These US names await review.

[level_load](../../../src/game/levels/level_start.c) clears [ground fire sweeps](../../../src/game/effects/fire/ground_fire_reset.c) and selects the first [reset pointer](../../../src/game/effects/effect_reset_callbacks.c). Both pointers reach the [step reset](../../../src/game/effects/particles/particle_emitter_reset.c). The [emitter check](../../../src/game/effects/particles/particle_emitters_and_sprites.c) indexes the four bytes by actor. [level_reset_effect_state](../../../src/game/levels/level_effect_defaults.c) calls the [debris reset](../../../src/game/effects/debris_and_fade_reset.c) and clears the flag for [event effect 2](../../../src/game/events/event_effect.c). The [Boiler Room initializer](../../../src/game/levels/level_init_harbour_and_boiler_room.c) also clears it. No visual effect is inferred from the flag.

The [initializer](../../../src/game/effects/level_effect_setup.c) and [update](../../../src/game/levels/level_scenery_callbacks.c) tables are indexed separately by scene header bytes 0x0A and 0x0B. No US bank 0x15 header examined selects initializer 7 or update 11. Their names refer to table positions.

## Level effect reset

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15008840` | `ground_fire_sweeps_reset` | The level loader calls this to zero all eight pointers in gGroundFireSweeps. |
| `func_15008930` | `effect_run_reset_callbacks` | The selector chooses a one-entry list for 1 or 2. After any callbacks it invalidates gRenderLastTexture with -1. |
| `D_80082BD0` | `gEffectResetCallback1` | Selected for 1, the value passed by level_load. Points at the emitter step reset. |
| `D_80082BD4` | `gEffectResetCallback2` | Selected for 2 and points to the same reset. |
| `func_150089D0` | `particle_emitter_reset_elapsed_steps` | Writes 0xFF to all four per-actor elapsed step counters. The emitter checks these against the interval before emitting. |
| `func_15008A10` | `debris_reset_targets` | Resets the look target to zero and finds actor 1 for both gConkerActor and gDebrisContactActor. |
| `D_800D9920` | `gEventEffect2Flag` | Case 2 of event_create_effect writes one. Case 2 of event_dispatch_effect_native_4, level_reset_effect_state and level_w2_boilerroom_init clear the byte. |

## Empty scene slots

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150106A0` | `level_init_7_noop` | Entry 7 in the initializer table returns immediately. |
| `func_150DE320` | `level_update_11_noop` | Entry 11 in the level update table takes the usual argument and has an empty body. |
