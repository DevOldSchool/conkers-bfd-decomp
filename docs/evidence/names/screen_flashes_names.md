# Screen flashes, fades and cutscene bands

[Names and their evidence](README.md)

These US names await review.

[Fade and flash drawing](../../../src/game/effects/screen/fades_flashes_and_wipes.c)
uses three different timers. A fade divides elapsed ticks
by duration, with a nonzero override taking precedence.
A view flash uses a fixed color and alpha while its timer
is nonzero. The single screen flash uses a phase byte
and calls the rectangle routine for view zero.

[Cutscene event 0x38](../../../src/game/cutscenes/cutscene_events.c)
uses a phase step of four when the supplied step is zero.
With the pulse enabled the color fraction is zero. The
other path reads an uninitialized fraction, as the existing
exception records. The names leave that behavior intact.

## Screen and view overlays

The separate timed view flash copies eight bytes after
a 0x28-byte [timed object](../../../src/game/effects/timed_effects.c).
The first four bytes are RGBA, followed by a view selector
and an aligned halfword at offset six. The halfword is
initial alpha divided by duration. Tick 0x39 multiplies
it by the remaining timer. Draw 3 uses the resulting
byte when the view matches. The event key goes to the
fifth argument of effect_create.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1517F720` | `screen_flash_start` | Cutscene command 0x38 supplies a pair index, duration, phase step, alpha 127 and a nonzero pulse flag. |
| `D_8008D010` | `gScreenFlashColorPairs` | The single declared pair goes from red to yellow. The pulsing branch uses the first color. |
| `D_800DDD88` | `gScreenFlashPhaseStep` | Multiplied by the tick count before addition to the phase byte. |
| `D_800DDD89` | `gScreenFlashPhase` | Reset at start and passed to math_sin_byte on a pulsing draw. |
| `D_800DDD8A` | `gScreenFlashPairIndex` | Index of the two RGB triples. The draw has no visible range check. |
| `D_800DDD8B` | `gScreenFlashAlpha` | Zero skips the draw. Otherwise this is the maximum for the pulsing branch. |
| `D_800DDD8C` | `gScreenFlashPulse` | Selects the sine term for intensity. The other branch uses the alpha directly. |
| `D_800DDDAC` | `gFadeToOpaque` | Nonzero uses progress toward 255. Zero subtracts that progress from 255. |

## Cutscene bands

[The draw order](../../../src/game/system/game_main_loop.c)
places these bands after the flares and white overlay.
The upper and lower edges use entries 12 and 13 of
the shared texture table. A null pointer or zero progress
leaves the display list untouched.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15181EE0` | `cutscene_draw_closing_bands` | Uses black fills and two textured edges 30 pixels high. They meet at seven tenths of the height of view zero. |
| `D_800DDE18` | `gCutsceneBandPercent` | Command 0x3B sets this pointer to track offset 0x28 or clears it. The draw scales the value by 0.01 and clamps to the unit interval. |
