# Surface dust handlers

[Names and their evidence](README.md)

These US names await review.

[The actor event](../../../src/game/animation/actor_animation_events.c) forwards the current actor and an event parameter. [The dispatcher](../../../src/game/effects/ground/actor_surface_effect.c) uses the actor's model index and ground material. It does not read that parameter. Material kind 5 selects slot 2 only in LEVEL_W1_DINO_ARENA. Kind 6 selects slot 3 and everything else selects slot 1. Both tables leave slots 1 and 3 empty.

The row lookup reads the same byte as [Actor.id](../../../include/types.h). The record here contains only the prefix needed for that read.

## Surface effects

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151928B0` | `actor_get_surface_effect_row` | Reads Actor.id at offset 4. Writes row 0 for models 0 to 4 and row 1 for model 0x53. Other models return zero without setting a row. |
| `D_8008F840` | `gFeetDustHandlers` | Row 0. Slot 2 points to actor_feet_dust_create and the other three slots are null. |
| `D_8008F850` | `gJointDustPairHandlers` | Row 1. Only slot 2 is set, to actor_joint_dust_pair_create. |
| `D_8008F860` | `gSurfaceEffectHandlers` | The two row pointers in the order used by actor_start_surface_effect. |
