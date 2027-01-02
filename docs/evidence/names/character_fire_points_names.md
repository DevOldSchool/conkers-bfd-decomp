# Character fire presets and joint point sets

[Names and their evidence](README.md)

These US names await review.

[The selector and constructor](../../../src/game/effects/fire/character_fire.c)
use the actor model byte at offset 4. The selector writes a
settings row, then tests the variant argument. Every accepted
model allows variant zero only. A request for another variant
can write the row and still return failure.

[The list lookup](../../../src/game/effects/fire/character_fire.c)
has a narrower domain. Models 0x5A, 0x5F, 0x74 and 0x7A
can be passed to the constructor but have no list in this
lookup. They share row 4 with 0x75.

## Fire presets

[Scene playback](../../../src/game/cutscenes/cutscene_events.c)
indexes the returned byte list and passes its entry as the
variant. Case 24 of [event_create_effect](../../../src/game/events/event_effect.c)
uses its own one-byte array containing zero. The case leaves
the subscript unchecked.
[The records](../../../src/game/data/game_data_800A7460.c)
each use a different point set. Settings row numbers and
point set numbers are separate indices.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518F51C` | `character_fire_create` | Rejects a missing owner or unsupported model and variant, then calls the record constructor with the selected 0x50-byte settings. |
| `func_1518FDC4` | `character_fire_select_row` | Maps actor IDs to the indices of the 19 settings pointers. Returns zero for an unknown model or a nonzero variant. |
| `func_1519003C` | `character_fire_get_variants` | Sets the output count to one and returns a list for a known model. The default returns a null pointer and count zero. |
| `D_800A74D8` | `gCharacterFireSettings` | Nineteen settings records. The signed word at offset 0x44 indexes the point sets. |
| `D_8008D630` | `gCharacterFireRows` | Each pointer selects the start of one settings record. The requested variant adds 0x50 times its index. |

## Emission points

The [loader](../../../src/game/effects/particle_lists.c)
gets a decompressed size in bytes. The fire emitter reads a
joint byte at offset zero and local XYZ at offset four. Each
point selects a 64-byte matrix belonging to the owner.

The settings cover all sets except number 6.
[Electric shock](../../../src/game/effects/actors/actor_electric_shock.c)
acquires and releases that one. The
[asset reader](../../../scripts/model_emission_points.py)
independently checks the loader, consumer and asset ID table
by address. Entry 447 is absent from this table.

The 20 entries contain 1,963 points in total. The
[initialisation loop](../../../src/game/levels/level_effect_defaults.c)
clears 20 user counts. A release at zero is a no-op.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D2AB0` | `emission_points_acquire` | Increments the user count. Loads bank 9 for a count below two and divides the unpacked size by 16. |
| `func_151D2B4C` | `emission_points_release` | Decrements a nonzero count and tags the allocation with 4 on the transition to zero. |
| `func_150B57C4` | `electric_shock_release_points` | Releases set 6, paired with the acquire in actor_electric_shock_create. |
| `D_800AB140` | `gEmissionPointAssetIds` | The 20 bank 9 entries in selector order. Index 19 holds 433 and indices 12 and 13 hold 446 and 445. |
| `D_800E0950` | `gEmissionPointUsers` | Byte counters shared by the acquire and release routines. |
| `D_800E0968` | `gEmissionPointCounts` | Halfword counts used as the divisor to choose a random point. |
| `D_800E0990` | `gEmissionPointSets` | Bank 9 load results, accessed as arrays of joint IDs and local positions. |

## Variant lists

All 19 lists contain one zero byte. The addresses differ.
The models given here are the cases of the variant lookup.
Each row also gives the point set selected by its settings,
the bank 9 entry and its decoded count.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A7AC8` | `gCharacterFireVariantsForRow0` | Models 0x00, 0x01, 0x02, 0x03, 0x04. Point set 0, entry 432, 52 points. |
| `D_800A7ACC` | `gCharacterFireVariantsForRow1` | Model 0x49. Point set 5, entry 438, 137 points. |
| `D_800A7AD0` | `gCharacterFireVariantsForRow2` | Model 0x58. Point set 2, entry 435, 131 points. |
| `D_800A7AD4` | `gCharacterFireVariantsForRow3` | Model 0x50. Point set 1, entry 434, 75 points. |
| `D_800A7AD8` | `gCharacterFireVariantsForRow4` | Model 0x75. Point set 4, entry 437, 119 points. |
| `D_800A7ADC` | `gCharacterFireVariantsForRow5` | Model 0x80. Point set 3, entry 436, 140 points. |
| `D_800A7AE0` | `gCharacterFireVariantsForRow6` | Models 0x11, 0x14, 0x3B, 0x98, 0x99. Point set 7, entry 440, 99 points. |
| `D_800A7AE4` | `gCharacterFireVariantsForRow7` | Model 0x16. Point set 8, entry 441, 100 points. |
| `D_800A7AE8` | `gCharacterFireVariantsForRow8` | Models 0x88, 0x90. Point set 9, entry 442, 79 points. |
| `D_800A7AEC` | `gCharacterFireVariantsForRow9` | Model 0x9C. Point set 10, entry 443, 88 points. |
| `D_800A7AF0` | `gCharacterFireVariantsForRow10` | Model 0x9D. Point set 11, entry 444, 88 points. |
| `D_800A7AF4` | `gCharacterFireVariantsForRow11` | Model 0x9F. Point set 13, entry 445, 78 points. |
| `D_800A7AF8` | `gCharacterFireVariantsForRow12` | Model 0xA0. Point set 12, entry 446, 83 points. |
| `D_800A7AFC` | `gCharacterFireVariantsForRow13` | Models 0x87, 0xB0. Point set 14, entry 448, 88 points. |
| `D_800A7B00` | `gCharacterFireVariantsForRow14` | Model 0xB1. Point set 15, entry 449, 75 points. |
| `D_800A7B04` | `gCharacterFireVariantsForRow15` | Model 0xB4. Point set 16, entry 450, 83 points. |
| `D_800A7B08` | `gCharacterFireVariantsForRow16` | Models 0x70, 0xB2. Point set 17, entry 451, 98 points. |
| `D_800A7B0C` | `gCharacterFireVariantsForRow17` | Model 0x53. Point set 18, entry 452, 177 points. |
| `D_800A7B10` | `gCharacterFireVariantsForRow18` | Model 0x96. Point set 19, entry 433, 38 points. |
