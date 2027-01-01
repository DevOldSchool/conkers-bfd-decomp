# Level rendering state and view lighting

[Names and their evidence](README.md)

These US names await review.

The [spawn path](../../../src/game/actors/actor_spawning_and_shots.c) sets a byte for actors with bit 0x800000. [The culling test](../../../src/game/actors/actor_draw_and_pose.c) checks that bit before calling visibility_cull_actor. [The index scan](../../../src/game/rendering/visibility_culling.c) checks the same mask. The index identifies a candidate, with no claim that the actor is visible.

[View lighting](../../../src/game/rendering/view_light_direction.c) keeps a pitch and a yaw per view. The smoothing rate is 0.1 when camera word 0x698 is nonzero. Otherwise a nonzero snap word gives rate 1 and the default is 0.03. Pausing skips both the angle changes and the vector write.

The [level load sequence](../../../src/game/levels/level_start.c) resets vertex effects and morph caches. [Vertex effects](../../../src/game/effects/scenery/vertex_effects.c) share object buffers by ID. With the low two flag bits equal to one, six arguments fill the color wave. The [wave renderer](../../../src/game/rendering/vertex_waves.s) at 0x150A7360 reads these as base and range pairs. The even bytes supply red, green and blue at vertex offsets 12 through 14. It multiplies the wave value by the odd bytes.

## Actor culling candidates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15005270` | `actor_reset_cull_candidates` | Clears both the flag and index when starting a level. |
| `D_800C67F0` | `gActorCullCandidateSeen` | Set on spawn for noShoveFlags bit 23. That bit gates visibility_cull_actor in the visibility update. |
| `D_800C67F1` | `gActorCullCandidateIndex` | Retains the selected actor slot until the scan finds another with the same flag. |
| `func_1503F964` | `actor_advance_cull_candidate` | Scans cyclically from the next actor through slot 24 and back to zero until a new flagged actor is found or the old slot is reached. |

## View lighting

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501B320` | `view_update_light_direction` | Tracks camera pitch and view yaw unless paused, limits yaw separation to 90 degrees and converts the resulting direction to three signed bytes. |
| `D_800BE6C0` | `gViewLightPitch` | Four pitch angles in degrees. Each one feeds the vertical component and the horizontal scale for the view. |
| `D_800BE6D0` | `gViewLightYaw` | Four yaw angles in degrees. The shortest angle difference drives the step toward the view yaw. |
| `func_1501B640` | `view_prepare_light_direction` | The level loader passes view 0 and view_begin_frame passes its view index. This wrapper calls view_update_light_direction. |

## Level setup

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15012780` | `vertex_effects_reset` | Clears both pointers and the count used by the vertex update loop. |
| `func_15177410` | `vertex_effect_create` | Appends an allocated effect, detects a shared object ID and builds per-vertex phase, direction and amplitude data. |
| `func_15008DD0` | `model_morph_cache_reset` | Clears both cache pointers in the level load path. |
| `func_15016680` | `respawn_clear_points` | Clears gRespawnPoints without touching the storage it referenced. |
| `func_1500E70C` | `level_reset_beach_event_state` | Calls the event zone and sound cooldown reset only for LEVEL_WMP_BEACH. |
