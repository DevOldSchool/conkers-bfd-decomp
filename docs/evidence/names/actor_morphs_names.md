# Actor expression morphs and lip sync

[Names and their evidence](README.md)

These US names await review.

[Expression application](../../../src/game/actors/actor_expressions.c) copies morph and morphDuration from the model expression to actor offsets 0x134 and 0x135, with an optional duration override. [Scene events](../../../src/game/cutscenes/cutscene_events.c) and the [lip sync path](../../../src/game/animation/lip_sync.c) write the same fields. [Actor preparation](../../../src/game/actors/actor_draw_and_pose.c) passes both bytes to the vertex routine.

[Actor spawning](../../../src/game/actors/actor_spawning_and_shots.c) checks the same two configurations as the [vertex interpolator](../../../src/game/models/model_morph_vertices.c). The 12-byte per-actor blend holds the fraction, rate, previous and current morphs and hold count. The model resource cache is separate. Asset bank 0x13 takes group, set and slot indices. The interpolator uses the selected vertex counts for both the coordinate loop and cache writeback.

The five-entry lip sync cycle is independent of explicit mouth shape messages. The level-driven routine has no known caller. Its local countdown subtracts the frame ticks, but only the new morph duration is stored when the result is negative.

## Expression and mouth updates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507E2B0` | `actor_update_blink_timer` | Ticks blinkTimer, toggles the two eye controls and chooses the next delay when the eyes open. |
| `func_15080200` | `lip_sync_reset` | Clears the mouth mode, cycle index and one further word during level initialization. |
| `func_15080348` | `actor_update_lip_sync_from_level` | Compares a level against 1000 in mode 1. In the other active mode it steps through morphs on values above 1000 and a negative local countdown. |
| `D_800D1928` | `gLipSyncMode` | actor_set_mouth_shape selects 0 for rest, 2 for the morph cycle or a boolean when the actor has no expression records. |
| `D_800D192C` | `gLipSyncMorphIndex` | The cycle advances this index, wraps at five and saves it after assigning the actor morph. |
| `D_8009BD10` | `gLipSyncMorphs` | Five morph values 0 through 4 indexed by the cycle. |
| `D_800427F0` | `gLipSyncLevel` | The updater tests this signed word and clears it after processing an active mode with a non-null actor. Its producer and units are unknown. |

## Vertex morph cache

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1517AD00` | `actor_blend_morph_vertices` | Called from actor preparation with the two morph bytes and actor index. Interpolates three signed coordinates per vertex and writes back the modified vertex range with osWritebackDCache. |
| `func_1517ABB0` | `model_tick_morph_cache` | Each nonzero resource has its timer decremented or is freed when the timer is already zero. |
| `D_800A7230` | `gModelMorphConfigs` | Two records select the representation model, morph slot count and three vertex counts. |
| `D_800DD460` | `gModelMorphCache` | A table per model group, indexed by vertex set and morph slot. Previous and current resources each receive timer 3. |
