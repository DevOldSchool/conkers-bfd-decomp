# HUD digits, pause timing and model commands

[Names and their evidence](README.md)

These US names await review.

[The number loop](../../../src/game/ui/menu_and_hud_draw.c)
limits its input to 0 through 9999999. It divides by
successive powers of ten from the largest down and keeps
the remainder. It skips leading zeros except for the final
digit. The X and Y coordinates are shifted left by two.
The step is 96 quarter pixels for each displayed digit,
even when flat_asset_load returns the failure sentinel.

## Decimal digits

[The ten indexed frame lists](../../../src/game/data/game_data_80090150.c)
at 196 through 205 have the same ordering as the
decimal table. Each has one RGBA32 frame. This identifies
the images independently of where those ten slots appear.
The HUD number loop uses the direct table.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090074` | `gHudDigitTextureIds` | The quotient indexes these ten texture IDs directly. The rectangle uses a 32 by 32 RGBA image. |
| `D_8009009C` | `gHudDigitPowers` | Seven divisors from 1 to 1000000. The draw loop reads the copy on the stack. |
| `D_80090B34` | `gHudDigit0FrameIds` | Texture source 196 holds the same ID 0x8B2 as entry 0 in the digit list. |
| `D_80090B38` | `gHudDigit1FrameIds` | Texture source 197 holds the same ID 0x890 as entry 1 in the digit list. |
| `D_80090B3C` | `gHudDigit2FrameIds` | Texture source 198 holds the same ID 0x8AB as entry 2 in the digit list. |
| `D_80090B40` | `gHudDigit3FrameIds` | Texture source 199 holds the same ID 0x8A8 as entry 3 in the digit list. |
| `D_80090B44` | `gHudDigit4FrameIds` | Texture source 200 holds the same ID 0x882 as entry 4 in the digit list. |
| `D_80090B48` | `gHudDigit5FrameIds` | Texture source 201 holds the same ID 0x881 as entry 5 in the digit list. |
| `D_80090B4C` | `gHudDigit6FrameIds` | Texture source 202 holds the same ID 0x8A2 as entry 6 in the digit list. |
| `D_80090B50` | `gHudDigit7FrameIds` | Texture source 203 holds the same ID 0x8A1 as entry 7 in the digit list. |
| `D_80090B54` | `gHudDigit8FrameIds` | Texture source 204 holds the same ID 0x880 as entry 8 in the digit list. |
| `D_80090B58` | `gHudDigit9FrameIds` | Texture source 205 holds the same ID 0x88F as entry 9 in the digit list. |

## Pause and join

Both frame and page bytes stay function-local, as in
[the data layout evidence](../data-layout/game_unit_data.md).
[Scene setup](../../../src/game/cutscenes/cutscene_tracks.c) initializes
the score adjustment to -1. In [the cutscene handler](../../../src/game/cutscenes/cutscene_events.c)
value 0x83 copies the field at 6. A zero adjustment makes
the displayed amount zero and 32000 makes it one million.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800900B8` | `sPauseHudFrames` | The pause path resets this counter on close and increments it until five before fading the HUD in. Scene mode 4 releases assets on the first frame. |
| `D_800900F8` | `sJoinImagePage` | Remembers the settled page. Returning to page zero with negative travel speed selects image page 4 during the transition. |
| `D_800C3C9E` | `gCutscenePauseScoreAdjustment` | Command 0x83 stores the halfword. The pause HUD subtracts ordinary values during a cutscene, with special cases for -1, 0 and 32000. |

## UI model

[The attached model constructor](../../../src/game/models/attached_models.c)
returns vertices through its fifth parameter. The draw
code uses them for segment 1. The byte after the part
count counts down for the pause score model. It resets
to 15 plus the low seven random bits and selects between
resources 0x507 and 0x508 at a threshold of seven.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090110` | `gUiModelTextureOn` | The first display list called after building the attached model matrices. Synchronizes the pipe and enables texturing at scale 0x8000 on both axes. |
| `D_80090128` | `gUiModelTextureOff` | The list called after the copied model parts. Disables texturing and ends the list. |
