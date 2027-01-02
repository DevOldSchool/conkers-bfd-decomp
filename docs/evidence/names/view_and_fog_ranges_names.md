# Camera values and fog ranges

[Names and their evidence](README.md)

These US names await review.

[The fog initializer](../../../src/game/rendering/level_fog.c) treats scene
header halfwords 0x3C and 0x40 as a pair. If both are zero it changes
only the second to 100. It interleaves these values with the start and
end of the primary range when populating preset zero.

The positions repeat in each 16-byte preset. In all eight fixed
presets the value at offset 6 is smaller than the one at 0xA. Six have
the pair 943 and 948, even where the primary values differ. The other
pairs are 3943 and 30948, and 956 and 993. The [debug and ECTS
builds](../../beta-evidence.md) have the same eight pairs at table
bases 0x80065C80 and 0x80074080.

[The blend](fog_blend_names.md) interpolates these two values independently
with the same fraction as the primary range. A destination of -1
writes the active values, otherwise it writes the corresponding
members of another preset. The word `secondary` identifies that
second pair in the fog data. Its use after interpolation is unknown.

## Active range

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DD2EE` | `gFogSecondaryStart` | The output pointer for preset offset 6 receives the interpolation of the two lower endpoints. The initializer takes this value from scene header offset 0x3C. |
| `D_800DD2EA` | `gFogSecondaryEnd` | The output pointer for preset offset 0xA receives the interpolation of the two upper endpoints. The initializer takes this value from scene header offset 0x40, including the fallback of 100. |

## Camera for the current view

The two values are selected from the current camera's pitch. The
name records what selects the value. There is no known use that
would establish its units or its role later in the frame.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D3674` | `gViewValueByPitchSign` | In [view_begin_frame](../../../src/game/system/game_main_loop.c), the load at 0x1501900C takes `Camera.pitch` from the camera for this view. The halfword stores at 0x15019030 and 0x15019034 select −1000 for a negative pitch and 5000 otherwise. The same tests and values occur in debug at 0x15018BD0 and ECTS at 0x15016CF0. |
