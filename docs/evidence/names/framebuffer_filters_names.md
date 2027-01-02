# Framebuffer filters, actor mosaic and camera pulse

[Names and their evidence](README.md)

These US names await review.

The [class table](../../../src/game/effects/effect_dispatch_and_lifetime.c)
uses different records for the CPU pixel filters and the
color pulse. The first class has no ordinary draw callback.
The [framebuffer walker](../../../src/game/effects/colourframebuffer.c)
applies those effects from both groups.

## Colour framebuffer effects

Apply slot 1 processes the sight warp. The initial flags
skip one pass, suppress the effect during cutscenes and check
the wipe and opacity of view zero. In slot 2 the [cutscene
wrapper](../../../src/game/effects/windmill_and_cutscene_effects.c) calls the existing
pixel routine at 0x150B1DB0 with an end address 292 times
216 halfwords from the start. The source and destination are
the same. Cutscene effect 11 also starts a separate emitter.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515FF74` | `colour_framebuffer_create` | Type 52. Copies an eight-byte descriptor to offset 0x0E and reserves caller data from 0x18. |
| `func_1515FFEC` | `colour_framebuffer_update` | Decrements the timer with flag 1. A negative timer or a zero update result destroys the effect. |
| `func_15160090` | `colour_framebuffer_event` | Uses the unsigned byte at payload offset 6 and skips null callbacks. |
| `func_151600D8` | `colour_framebuffer_read_tuning` | Update 0 reads the four controls for position and size in S and T and scales them by 0.001. |
| `D_8008B0D0` | `gColourFramebufferUpdateCallbacks` | Two update slots. Only the signed selector -1 skips the lookup. |
| `D_8008B0E4` | `gColourFramebufferEventCallbacks` | Slot zero is null. Slot 1 removes a sight warp and 2 tracks a mosaic owner. |
| `D_800A6670` | `gColourFramebufferType` | The one-element type list for color_framebuffer_send_event. Its entry is 52. |
| `func_150AF738` | `cutscene_create_grayscale_filter` | Starts a timed filter in apply slot 2 with no update or event. |
| `func_150AF790` | `colour_framebuffer_grayscale_from_green` | Passes 0x1ECC0 bytes of pixels to the routine that copies green to both red and blue. |

## Actor mosaic

[The mosaic constructor](../../../src/game/effects/screen/actor_mosaic.c)
sets the step to 10000. Each column and row repeats the
current source until the accumulator reaches 65536. The pixel
pass runs toward lower addresses. When the next row already
has the same mapping it copies that row.

The remap view declares two 640-entry halfword arrays and
spans 0xA30 bytes. Only 0x8F0 bytes follow the base effect in
this allocation. The row array begins at 0x530 and the last
row used after clipping is 215. These accesses fit within the
allocation. The declared tail does not establish more storage.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150CE150` | `actor_create_mosaic_filter` | Stores the actor, key, extents and sampling step in a type 52 payload. Update 1, apply 0 and event 2. |
| `func_150CE200` | `actor_mosaic_project` | Tests the actor and projects the region about a point on joint 52. Clips the rectangle to 0 through 291 and 0 through 215. |
| `D_800A07F0` | `gActorMosaicJointOffset` | The point transformed by joint 52 before projection. |
| `func_150CE450` | `actor_mosaic_apply` | Builds source indices for each column and row with a fixed point accumulator and repeats source pixels across each block. |
| `func_150CE694` | `actor_mosaic_event` | Event 0x2D exchanges either owner for the other. Code zero removes the effect by actor address or key. |

## Red channel pulse

In [the pulse unit](../../../src/game/effects/screen/framebuffer_pulse.c)
the timer never counts down from zero. A running timer ends
the effect on reaching zero. The red channel moves by two
per tick between 144 and 255. Green and blue stay fixed.
The event selector also controls the call to sound_set_filter.

The tile loop uses rows of eight for the first pass and 54
for any remaining columns. Both are clipped at the bottom
of the selected view. [The sight constructor](../../../src/game/effects/effects_sight.c)
adds a camera pointer immediately after the 0x20-byte record.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A5170` | `framebuffer_pulse_draw_tiles` | Draws the current framebuffer through the pulse color in strips of up to 256 columns, then handles the remaining columns. |
| `func_151CBB6C` | `sight_pulse_event` | Pulse event slot 1 compares the saved camera with the subject on event 0x21 or with the actor's camera on event zero. |
| `D_8008F900` | `gFramebufferPulseDrawCallbacks` | Byte 0x14 selects the only draw routine. |
| `D_8008F904` | `gFramebufferPulseEventCallbacks` | Byte 0x19 selects no action or the camera removal test. |
| `D_800A8D70` | `gFramebufferPulseType` | The value 90 passed as a one-entry list by framebuffer_pulse_send_event. |
