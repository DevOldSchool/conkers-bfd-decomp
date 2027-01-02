# Level texture loads, segments and animated surfaces

[Names and their evidence](README.md)

These US names await review.

The [scene loader](../../../src/game/levels/level_model_and_collision.c)
walks a zero-terminated ID list selected by the scene header.
The [texture data](../../../src/game/data/game_data_80090150.c)
also includes short frame lists, individual IDs and one shared
array indexed from three places. The names keep the original
table boundaries, including those inferred from neighboring data.

At startup [main_thread](../../../src/main/init_1050.c) uses
0x80082B20 as temporary space for an offset table, then unpacks
GAME data at the same address. The first object there after
unpacking is gLevelAssetLists. Both the main and GAME symbol
files record this name.

## Scene lists and shared texture IDs

The [placed-object table](../../../src/game/data/game_data_80089320.c)
points at entry 5 with a count of 3. [The reset](../../../src/game/levels/level_effect_defaults.c)
runs during [level setup](../../../src/game/effects/level_effect_setup.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082B20` | `gLevelAssetLists` | Slot zero is null. level_load_model indexes by assetList and loads the flat assets through the first zero. |
| `D_8009016C` | `gLevelAssetList1` | Five IDs plus the terminator. Pointer table entry 1. |
| `D_80090184` | `gLevelAssetList2` | Fifteen IDs plus the terminator. Entry 2. |
| `D_800901C4` | `gLevelAssetList3` | Ten IDs plus the terminator. Entry 3. |
| `D_80090150` | `gLevelAssetList4` | Six IDs plus the terminator. Entry 4. |
| `D_80090324` | `gLevelSegmentTextureIds` | Heist reads indices 0 to 4. A placed object uses 5 to 7, and Harbour reads 8 to 12. |
| `func_1500E5C0` | `level_reset_effect_state` | Level setup initializes the footstep queue and clears state for several levels, including the scroll counters, texture selectors and patch flag. |

## Harbour

[Update](../../../src/game/levels/level_update_harbour.c) finds the texture image
commands for segments 2 to 4 and advances the horizontal tile
coordinate by one sixteenth of the counter, rounded down, times
the tick count. [Draw](../../../src/game/levels/harbour_draw_and_yaw.c) chooses
image 8 or the current frame starting at 9.
[The actor switch](../../../src/game/animation/actor_joint_adjustments.c) and the direct
matrix stores identify the joint adjustment.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088984` | `gHarbourTextureZones` | Indices 59, 60 and 61. Each one controls both the image and the scroll speed for its segment. |
| `func_150DF8C0` | `harbour_texture_zone_disabled` | Returns whether the zone at the supplied index into that table is disabled. |
| `D_800D9950` | `gHarbourScrollTicks` | Three unsigned counters. While the corresponding zone is disabled they rise to 96, otherwise reset to zero. |
| `D_800A0FA0` | `gHarbourYawSpeedLimits` | The yaw update selects positive 0.55 below 11 and negative 0.55 above 55. The current spin then approaches the selected value. |
| `func_150DFDA4` | `harbour_set_joint_1_position` | Copies the actor X and Z into joint 1 and fixes Y at 2706. The joint update dispatches here for ID 0x60. |

## Heist

[The update and draw functions](../../../src/game/levels/multiplayer_heist.c)
share the five states. The first two segments cycle over the
first three IDs four frames at a time. Segments 4 through 8
each select ID 3 or 4.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088BC0` | `gHeistLightSelectors` | Five selectors 9 to 13 used by light_effect_send_event when a switch changes. |
| `D_800BE500` | `gHeistLightStates` | Five bytes toggled by the update. The draw pass selects one of two textures for each corresponding segment. |

## Dino Arena and Volcano Race

[Dino Arena](../../../src/game/levels/dino_arena_texture_swings.c) clamps the high
position byte to a frame from 0 to 4.
[Volcano Race](../../../src/game/levels/multiplayer_volcano_race.c) uses a different
phase step with the same five frames.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C8350` | `texture_swings_update` | Steps ten speeds toward their targets and reflects the positions at the ends of the animation. |
| `D_80088810` | `gDinoArenaTextureTables` | Two pointers. Each swing selects a table, with indices outside the two tables reset to zero. |
| `D_80088900` | `gVolcanoRaceTextureTables` | Another copy of the two pointers. Entries 0 through 3 in the drawing loop use the first table and 4 through 5 use the second. |
| `D_80090230` | `gArenaRaceTextureFrames0` | Five texture IDs selected by the first pointer in both tables. |
| `D_80090244` | `gArenaRaceTextureFrames1` | Five IDs selected by the second pointer in each. |
| `D_800D9910` | `gVolcanoRaceTexturePhase` | The level update adds ticks shifted left six. Drawing takes the high byte and offsets it by 13 times the segment index before reduction modulo five. |

## Scrolling textures

The texture indices used during [Haunted House setup](../../../src/game/levels/level_init_haunted_house.c)
lead to four handles in [the update](../../../src/game/levels/haunted_house_and_target_rings.c).
[Haunted Outhouse](../../../src/game/levels/level_init_haunted_outhouse.c) and
[Bee Cavern](../../../src/game/levels/level_effect_defaults.c) supply fixed speeds.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE4F0` | `gHauntedHouseScrollHandles` | Allocated as four pointers. The update sets the speed of each handle after initialization. |
| `D_80090310` | `gHauntedHouseObjectScrollTexture` | The same ID goes to the secondary display list and objects 0xFA and 0xF9. |
| `D_80090314` | `gHauntedHouseMainScrollTexture` | Passed to texture_scroll_add for the main display list. |
| `D_80090318` | `gHauntedOuthouseVerticalTexture` | Scroll speed 0, 8. |
| `D_8009031C` | `gHauntedOuthouseHorizontalTexture` | Scroll speed 8, 0. |
| `D_80090320` | `gBeeCavernScrollTexture` | Used in both display lists with speed 0, -8. |

## Cutscene and attachment textures

See the stores to the two texture slots in the
[control event](../../../src/game/cutscenes/cutscene_events.c) and the
[attachment switch](../../../src/game/actors/actor_attachments.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090214` | `gCutsceneBoneTextureIds` | Both bone texture slots read this table using the record byte at offset 5. Five entries fit before the next ID. No bounds check is implied. |
| `D_80090228` | `gAttachment8DBelow100Texture` | Case 0x8D assigns this ID to texture zero when player zero's stat 6 is below 100. |
| `D_8009022C` | `gAttachment8DAtLeast100Texture` | The same case uses this ID for the other branch. |

## Air gauge

[The air gauge update](../../../src/game/ui/hud_gauges_timer_and_radar.c)
narrows each ID to 16 bits. The two unread words between the
IDs retain their address labels.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090258` | `gAirGaugeBelow960Texture` | Resources 0 and 1 for a level below 960. |
| `D_80090264` | `gAirGauge960To1199Texture` | Resources 0 and 1 from 960 to 1199. |
| `D_80090260` | `gAirGaugeAtLeast1200Texture` | Resources 0 and 1 from 1200 onward. |
| `D_8009026C` | `gAirGaugeBelow480Texture` | Resources 2 and 3 below 480. |
| `D_80090270` | `gAirGaugeAtLeast480Texture` | Resources 2 and 3 from 480 onward. |

## Initialization dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082D90` | `gLevelInitCallbacks` | effects_init_level reads the initializer byte from the scene header. Nonzero values select this table. Entries 12, 14 and 15 initialize Dino Arena, Heist and Harbour. |
