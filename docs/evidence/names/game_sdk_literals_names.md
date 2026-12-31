# Projection angles and decoder scale

[Names and their evidence](README.md)

These US names await review.

The US GAME symbol map records two [projection factors](../data-layout/us_sdk_literal_symbols.md)
and the [last scalar in the decoder](../data-layout/us_decoder_rodata_symbols.md).
The instruction addresses distinguish equal literals in the same function.
The source still expresses each value in place.

## Perspective

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80098DB0` | `gPerspectiveHalfAngleXScale` | [0x15047F30](../../../lib/libultrare/src/libultrare/gu/perspective.c). In `guPerspectiveF`, π/360 converts the horizontal field of view from degrees to half-angle radians. The cosine and sine give matrix entry [0][0]. |
| `D_80098DB4` | `gPerspectiveHalfAngleYScale` | [0x15047F60](../../../lib/libultrare/src/libultrare/gu/perspective.c). The second load applies the same conversion to the vertical field of view for entry [1][1]. |

## Decoder scale table

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800B0C48` | `gMp3HalfScaleStep` | [0x151F42A4](../../../lib/libultrare/src/libultrare/mp3/decoder.c). In the loop in `mp3dec_init`, the load supplies the multiplier for `halfScale` after each table store. This is the repeated step, distinct from the initializer. |
