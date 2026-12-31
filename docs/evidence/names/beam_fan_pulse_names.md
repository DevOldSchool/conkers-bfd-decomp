# Beam fan and pulsing model updates

[Names and their evidence](README.md)

These US names await review.

[beam_fan_update](../../../src/game/effects/beams/beam_fan.c) requests beam vertex callback 0x1F and second update 0x26 from the [beam tables](../../../src/game/effects/quad_and_beam_effects.c). The first two words of the 48-byte spark payload supply the S coordinates. The two bases, amplitudes, phases and rates follow in pairs. The final words hold the remaining time and alpha per tick.

The constructors for [model 2](../../../src/game/effects/pulsing_model_2.c) and [model 3](../../../src/game/effects/pulsing_model_3.c) put the initial phase and base scale after the model effect. Both [update slots](../../../src/game/effects/model_effects.c) call model_effect_move_and_test_ground after setting the scales. Flag 1 enables the ground callback on descent. Both constructors add a fade interval determined by the shift argument to a finite timer.

## Beam fan

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D2D6C` | `beam_fan_build_vertices` | Beam vertex slot 31 crosses the segment with the camera-to-midpoint vector. Vertices at the start use the second S coordinate and those at the end use the first. |
| `func_150D317C` | `beam_fan_update_spark` | Second beam update slot 38 wraps the two phases, calculates both S values and multiplies the remaining life by the alpha rate. |

## Pulsing models

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B5E94` | `pulsing_model_2_update` | Model update 5 varies both scales by five percent through two sine periods, then holds the base scale until the phase resets with sound 0x502. |
| `func_151B5FCC` | `pulsing_model_2_stop_sound` | Expiry slot 2 stops the low halfword of a nonzero sound handle and clears it. |
| `func_151B6254` | `pulsing_model_3_update` | Model update 6 varies both scales continuously by 6.1 percent around the base and wraps at one full period. |
