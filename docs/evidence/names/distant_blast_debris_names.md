# Distant blast sources and the model height test

[Names and their evidence](README.md)

These US names await review.

[The blast](../../../src/game/weapons/tracer_streams_and_blasts.c) sends event 0x1B to
types 25 and 72, the same pair as [model_effect_send_event](../../../src/game/effects/model_effects.c).
[Timer 53](../../../src/game/effects/timed_effects.c) first waits for the
counter to pass below zero, then resets it to 201 plus a random
fraction times 337. The blast starts dust and debris timers only
when the weighted zone list is present.

The two samplers add the base rate and a random part scaled by the
rate range, then multiply by the time step and total area. They walk
zone areas until one covers the selected value. The sample must be
closer to the camera than 1800 units for dust or 1400 for debris.

## The one model choice

Dust uses timer slots 51 and 52. The four bytes after the dust sprite
hold 0.9701. [Sprite update 26](../../../src/game/effects/sprite_effects.c) uses
that float to damp vertical velocity.

The debris timers use slots 54 and 55. The model and scale tables
follow the eight explosion positions. The index expression takes a
random word modulo one. The model uses update slot 8, which calls
`model_effect_move`.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A12F0` | `gBlastDebrisModelIds` | The sole byte is 7. Timer 55 writes it to the model index. |
| `D_800A12F4` | `gBlastDebrisScales` | The same index selects 0.1. Both the horizontal and vertical scales receive this factor times the random size. |

## A separate model update

Slot 17 also starts with `model_effect_move`, then compares the
updated Y coordinate at 0x3C against a float just after the 0x170-byte
model. The next word controls the optional mark. When selected, the
routine takes triangle data from 0x178, X and Z from the moving model
and Y from the saved height plus five. The purpose of the other bits
is unknown. The neighbouring blast emitter selects slot 8, so it
does not establish a caller for slot 17.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E971C` | `model_effect_move_and_test_mark_height` | Advances the model and returns zero below the saved height. Low five bits equal to 10 additionally place a texture 0x0B quad on the triangle. |
