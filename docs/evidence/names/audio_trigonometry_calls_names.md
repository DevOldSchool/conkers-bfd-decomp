# Audio calls into GAME trigonometry

[Names and their evidence](README.md)

These US names await review.

The main link places these two call targets in the 0x85 range. The low
28 bits of each jump identify the [GAME entry](../../../config/symbols/game-us.txt).
The `_game` suffix on `sinf` identifies the copy selected by the
filter. As in the [main symbol list](../../../config/symbols/us.txt),
`_main` on the angle lookup identifies the entry in the main link.

The two calls at 0x8000A57C and 0x8000B0A8 take one float. The
GAME definition of `math_asin_lookup` spells the intermediate
`value` as a second parameter. It assigns it before use. The
[GAME caller](../../../src/game/actors/detached_parts.c) also declares one
input. These names leave those declarations and the definition
as they stand.

## Filter oscillation

| Was | Name | Evidence |
| --- | --- | --- |
| `func_85047D60` | `sinf_game` | The [filter](../../../src/main/init_11FA0.c) passes a time-scaled angle at 0x8001216C, 0x800121E4 and 0x80012280. All three calls select the GAME sine. Main also links its own SDK sine at 0x80026540. |

## Direction angles

| Was | Name | Evidence |
| --- | --- | --- |
| `func_850487E0` | `math_asin_lookup_main` | Both [sound positioning calls](../../../src/main/init_A420.c) multiply the result by 128 divided by pi and truncate it to an integer. The signed angle comes from the [lookup](../../../src/game/math/asin_lookup.c) at 0x150487E0. |
