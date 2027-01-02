# Blood on screen and on the ground

[Names and their evidence](README.md)

These US names await review.

[The screen splat](../../../src/game/effects/blood.c)
uses a 0x58-byte packet followed by a separate 0x18-byte
movement record. The two pairs of texture numbers index
[gTextureSources](../../../src/game/data/game_data_80090150.c).
[Overlap testing](../../../src/game/effects/screen/screen_effects.c) checks
the event byte at 0x2A. A splat uses update 3 and event 2.
Its flecks have no update, use event 3 and skip the test.

## Blood on the screen

While the signed growth timer is positive at entry, both
coordinates change and both half sizes grow at a fixed rate.
Afterwards X stays put. The update applies acceleration to Y
and grows both half sizes in proportion to absolute X speed.
An exact edge at plus or minus 200 still counts as in bounds.

The packet's byte 0x23 becomes screen byte 0x33. Both
[color selectors](../../../src/game/effects/ground_effects_and_render_helpers.c) take it
after two RGBA inputs. The same argument comes from intensity
in the beam and quad draw paths. With the splat's environment
mode 9 it supplies all three RGB components. The alpha comes
from the second color, the one reduced by the screen fade.
The first RGBA input is white. Nothing interpolates two alpha
values here.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80089BA0` | `gBloodScreenSplatTextures` | Chooses 58 or 59 with one random bit. Only 58 can have flag 4 set. |
| `D_80089BA4` | `gBloodScreenOverlapEvent` | Value 2 passed by address as a one-element filter. It matches the main splat, but excludes the satellites. |
| `D_80089BA8` | `gBloodScreenFleckTextures` | The smaller surrounding sprites use texture 60 or 61 and event slot 3. |
| `D_80090900` | `gBloodSplatTexture58Ids` | Frame table for 58. A single 32 by 32 image. |
| `D_80090904` | `gBloodSplatTexture59Ids` | Frame table for 59. The other full-size splat. |
| `D_80090908` | `gBloodSplatTexture60Ids` | Frame table for 60. A single 16 by 16 image. |
| `D_8009090C` | `gBloodSplatTexture61Ids` | Frame table for 61. The other small image. |

## Blood on the ground

The [beam and quad constructors](../../../src/game/effects/quad_and_beam_effects.c)
give the three-dimensional uses. The growing stain puts
a rate after the beam at 0x128. Secondary update 26 adds
that rate times the frame step to width and height.
Ground quad update 13 and the growing stain both cap alpha
at eight times the remaining timer below 32. Both constructors
add 32 to a finite input duration. A duration of -1 uses
a timer of 300 without enabling the countdown.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80089BAC` | `gGrowingStainTextures` | The same four texture numbers as the two screen pairs. The stain uses two random bits to select one. |
| `D_80090968` | `gBloodGroundQuadTextureIds` | Texture 85 in the packet passed by blood_quad_create_on_triangle to quad_effect_create_on_triangle. |
