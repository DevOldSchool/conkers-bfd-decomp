# Beam quad geometry and motion

[Names and their evidence](README.md)

These US names await review.

The [model effect table](../../../src/game/effects/model_effects.c) and the [beam effect tables](../../../src/game/effects/quad_and_beam_effects.c) select independent handlers. Slot numbers are decimal within each table.

The [attached builder](../../../src/game/effects/model_sway_and_beam_billboard.c) reads the model pointer at payload offset 0x50. The [scaled builder](../../../src/game/effects/liquids/splash_drops_and_beam_scale.c) instead reads the main effect at offsets 0x4C and 0x50. Both initialize two 64-byte template copies when buffers are created and write the four positions and flags for the current view. The [vertical update](../../../src/game/effects/beams/beam_height_and_trail_creation.c) writes the Y coordinate at 0x38.

## Model transform and beam attachment

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AE2A0` | `model_effect_sway_rotation_xz` | Model update slot 11 advances two wrapped phases at different rates and writes the sine waves to rotation X and Z. |
| `func_150AE35C` | `beam_effect_update_keep_alive` | Beam update 23 always returns one. The dispatcher treats zero as expiry. |
| `func_150AE36C` | `beam_effect_build_model_billboard` | Beam vertex callback 21 transforms the local point with the attached model's scale, rotation and position, then offsets either side by the camera yaw. |

## Scaled quads and beam motion

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151AC810` | `beam_effect_build_scaled_billboard` | Beam vertex callback 11 multiplies width and height by separate factors, then uses view yaw to place four vertices around the base. |
| `func_151AC9EC` | `beam_effect_expand_uniformly` | Beam update 11 adds the same signed amount to width and height each frame. |
| `func_151ACA20` | `beam_effect_limit_alpha_by_timer` | Second beam update 17 caps the current alpha at sixteen times the remaining timer below 16 ticks. |
| `func_151CEA20` | `beam_effect_integrate_height_and_fade` | Beam update 28 uses constant acceleration and the previous velocity to advance Y. The separate fade rises at its configured rate to a maximum of one. |
