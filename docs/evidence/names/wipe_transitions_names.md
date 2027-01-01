# Wipe transitions, reticles and cutscene positioning

[Names and their evidence](README.md)

These US names await review.

[The transition code](../../../src/game/effects/screen/fades_flashes_and_wipes.c)
shares one level and speed per player between the death
and opening sequences. Zero is open. At intermediate levels
the visible radius is 400 minus 399 times the level.
At one the screen is covered.

## Closing and opening

The closing sequence uses the actor extension's death
stage. The opening sequence instead uses its own byte
per player. It first descends to 0.9, oscillates and holds
there, then runs to zero. In multiplayer the opening call
starts a black fade lasting 25 ticks.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A7260` | `gWipeFirstStop` | Level at death stage 3 indexed by last view. The single view uses 0.8 and the others use 0.9. |
| `D_800A7270` | `gWipeSecondStop` | All four entries are 0.965. Death stage 6 stops here and advances the actor to stage 7. |
| `D_800DDD70` | `gWipeOscillationTicks` | The closing and opening paths both set a 30-tick countdown and use it to attenuate the sine term. |
| `D_800DDD74` | `gWipeOscillationPhase` | Closing adds 20 per tick and opening subtracts 20. The byte supplies math_sin_byte. |
| `D_800DDD80` | `gWipeOpenHoldTicks` | The opening sequence holds for 60 ticks after oscillation and then resumes with speed -0.009. |
| `D_800DDE3C` | `gWipeOpenStages` | Opening advances from initial motion to oscillation, hold and final motion. Zero ends this path. |

## Mirrored drawing

The center is stored as an offset from the view's half
width and half height. The world input goes through
the view projection matrix and a divide by W. Screen
input skips projection. The two coordinates are clamped
to the interval from -10000 to 10000 before subtraction.

The largest four corners use shared texture 1. The additional
half-radius layer uses texture 2. The quarter-radius passes
apply the same animation frame at (32, 28) and (28, 32).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1517FB9C` | `wipe_draw_mirrored_corners` | Emits four texture rectangles at offsets around the center and reverses texture steps by quadrant. |
| `func_15181D00` | `wipe_set_reticle` | Sets the mode. A nonzero selection stops movement, clears the center offset and sets level 0.73. Zero clears the level. |
| `D_8008D018` | `gWipeSetupDL` | The first list called when drawing a nonzero wipe. It sets geometry, shading and conversion state and turns texturing off. |
| `D_800DDE1C` | `gWipeReticleModes` | Nonzero adds a cross and second texture layer. One adds corner marks. Two adds the animated texture twice. |
| `D_800DDD78` | `gWipeReticleFrames` | Mode 2 cycles entries 3 to 5 of the shared image table, advancing after the two smaller mirrored passes. |

## Cutscene override

[The event interpreter](../../../src/game/cutscenes/cutscene_events.c)
sets all three pointers together. The active flag selects
these inputs over the ordinary wipe level.
[Reset](../../../src/game/effects/debris_and_fade_reset.c) clears the flag.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DDE40` | `gCutsceneWipeActive` | Event 0x64 sets the override and its three track pointers. The draw uses full closure if cutscene state is no longer 1. |
| `D_800DDE44` | `gCutsceneWipePercent` | Value at track offset 0x28 multiplied by 0.01 and clamped to zero through one. |
| `D_800DDE48` | `gCutsceneWipeXPercent` | Value at track offset 0x24 scaled by one percent of the width of view zero. |
| `D_800DDE4C` | `gCutsceneWipeYPercent` | Value at track offset 0x2C scaled by negative one percent of the height of view zero. |
