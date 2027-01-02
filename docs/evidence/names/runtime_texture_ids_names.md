# HUD and menu drawing and texture IDs

[Names and their evidence](README.md)

These US names await review.

These symbols carry small integer values through relocations.
[The asset loader](../../../src/game/system/flat_asset_cache_and_tint.c) indexes its size
table by that value. The two zero sizes at 1767 and 1768 consume no
streams. For an ID after the gap the physical stream number is two
less than the ID. The names refer to the runtime IDs.

Use the [runtime texture catalog](../../../scripts/texture_catalog.py)
to look up a resource and check its stored and decoded bytes. The
[menu draws](../../../src/game/ui/menu_and_hud_draw.c) also supply the tile
counts and the sequence for the larger images. The numbers on the
sky tiles use the [draw loop's](../../../src/game/rendering/sky_render.c)
zero-based indices. Scene selection 1 puts face 2 at 0x162B with
twelve tiles per column. Pausing in the Harbour keeps exactly the
six positions where the return trip can replace those tiles.

## Signs and eyes

| Was | Name | Evidence |
| --- | --- | --- |
| `D_1C0` | `gScrollRightTextureId` | In mode 1 or 3 the [sign](../../../src/game/placed_objects/spin_wave_and_dog_fish_quads.c) selects the 64 by 32 texture spelling RIGHT. |
| `D_2C1` | `gScrollWrongTextureId` | The mode 0 and 2 choice spells WRONG. The pair are the same size and use CI8. |
| `D_507` | `gPauseScoreEyesClosedId` | The [pause score model](../../../src/game/ui/menu_and_hud_draw.c) substitutes the closed eyelids when fewer than seven ticks remain on the blink timer. |
| `D_508` | `gPauseScoreEyesOpenId` | The other branch loads the open eyes into the same segment. |

## Pause menu

| Was | Name | Evidence |
| --- | --- | --- |
| `D_7D3` | `gPauseContinueLeftId` | First half of the Continue button, drawn from two consecutive 32 by 32 RGBA tiles. |
| `D_7D4` | `gPauseContinueRightId` | The companion tile completes the word. Both are requested together. |
| `D_7F1` | `gPauseNoDarkId` | The unlit N of the yes or no choice. |
| `D_7F2` | `gPauseNoLitId` | The highlighted version of the same N. |
| `D_7F6` | `gPauseCashIconId` | The dollar sign that the pause HUD draws immediately before the cash value. |
| `D_7FB` | `gSaveFrameCornerId` | The 48 by 32 frame corner loaded at the start of `menu_draw_save_slot`. |
| `D_7FC` | `gPauseQuitFirstId` | QU and IT are consecutive tiles. The pause code requests the base and the next ID. |
| `D_80E` | `gPauseRestartFirstId` | The multiplayer branch requests both halves of Restart starting at this ID. |
| `D_82F` | `gPauseYesDarkId` | The unlit Y of the choice. |
| `D_830` | `gPauseYesLitId` | The highlighted Y, paired with the previous entry. |

## Screens and results

| Was | Name | Evidence |
| --- | --- | --- |
| `D_843` | `gResultPlayerNumbersId` | One texture contains P1 to P4 in a two by two grid. The result table selects a part for each player. |
| `D_85D` | `gBootNintendoLogoFirstId` | The first 64 by 64 intensity tile of the Nintendo logo in `menu_draw_boot_logos`. |
| `D_87B` | `gJoinPurpleMarkerId` | Purple player figure selected in the join menu. The pointer cast passes the number through the image union. |
| `D_887` | `gHudClockAndGraveId` | The clock and RIP marker on the result table and save slot screen share this image. |
| `D_888` | `gResultSkullAndTargetId` | The same size as the clock sheet. The result table selects from a skull, crosshairs and a weapon. |
| `D_88C` | `gJoinMultiFirstId` | The join menu passes this tile to the image draw. The next two tiles complete MULTI. |
| `D_891` | `gPauseHeadingFirstId` | The three consecutive tiles read PAUSED. The HUD also uses them for the heading over the pause results. |
| `D_89C` | `gBootRareLogoId` | The small R logo in the boot sequence. A join menu use adds two to reach the red START button. |

## Overlays and scores

| Was | Name | Evidence |
| --- | --- | --- |
| `D_A48` | `gScrollingOverlayTextureId` | The [overlay draw](../../../src/game/effects/screen/scrolling_overlay.c) loads this 64 by 64 intensity and alpha texture before scrolling. |
| `D_CF1` | `gMatchMapTextureId` | The 64 by 64 [map](../../../src/game/ui/hud_gauges_timer_and_radar.c) when match flag 0x40 is clear. |
| `D_CF2` | `gMatchAlternateMapTextureId` | With flag 0x40 the map load takes this ID. The radar uses the following resource. |
| `D_D0F` | `gPlayerOutSkullId` | The texture loaded by [player_out_draw](../../../src/game/players/player_death_and_respawn.c) shows a skull. |
| `D_D10` | `gTeamScoreIconsFirstId` | `hud_draw_team_scores` selects among this texture and the following two for the score icons. |
| `D_D13` | `gMatchCrossTextureId` | The `showCross` branch in `hud_draw_match_players` loads this 32 by 32 RGBA16 texture. |
| `D_D14` | `gMatchDigitSheetId` | The match HUD loads this sheet of digits and draws subrectangles from it in the score rows. |
| `D_D16` | `gHudIconSheetsFirstId` | `hud_load_icons` adds the set index to this ID. Each 64 by 64 CI4 sheet has a palette starting at byte 2048. |
| `D_11AD` | `gTimerDigitsFirstId` | The [timer](../../../src/game/ui/hud_gauges_timer_and_radar.c) adds the remainder after division by ten and loads a 16 by 32 digit. |

## Harbour sky

| Was | Name | Evidence |
| --- | --- | --- |
| `D_1647` | `gSkyHarbourColumn2Row4Id` | The pause loop keeps this face 2 tile. It is 28 tiles after the start of the face. |
| `D_1648` | `gSkyHarbourColumn2Row5Id` | The loop also keeps this ID and its successor, the last two rows in this column of the patch. |
| `D_1653` | `gSkyHarbourColumn3Row4Id` | Twelve tiles after the tile in column 2, on the same row. |
| `D_1654` | `gSkyHarbourColumn3Row5Id` | The second pair that the loop skips over in the adjacent column. |
| `D_1673` | `gSkyHarbourReturnFirstId` | The replacement tiles begin here. The alternate index walks two columns of three rows each. |

## Queued string width

`HudLayoutNode.measureWidth` controls a call to `text_measure`.
A nonzero value requests the width even when the remaining layout
flags are zero. A flag value of 1 also requests the width and is
the only test that shifts x by half of it. The three preceding
bytes have no identified consumer.

In [the HUD and menu callbacks](../../../src/game/ui/menu_and_hud_draw.c)
the first argument advances past each display list command. The
credits and title intro callbacks return it unchanged as an integer.
The results screen and join menu pass zero for the pause layout.
The paused HUD passes one. With `refreshScores` set, the two score
draws update `gTeamScoresShown`. Otherwise they use the stored
values. The slot image selector receives `gSaveSlots[].status`.

[The time display](../../../src/game/ui/hud_gauges_timer_and_radar.c) divides ticks by
60 and converts the remainder to hundredths. It queues the segments
at the supplied y and shifts x for each part. The icon loader sets
its output byte only after writing the texture commands.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CBD6F` | `gHudLayoutMeasureWidth` | [hud_parse_and_queue_layout](../../../src/game/ui/hud_layouts_and_ring_buffer.c) copies the byte to offset 0x15 of each node. After drawing, `hud_draw_queued_layouts` restores the default of 0x80. |
