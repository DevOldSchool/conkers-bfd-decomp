# Unread tables and a directional light preset

[Names and their evidence](README.md)

These US names await review.

These US names describe data that has no known US reader. They do
not assign a caller to a table based on its neighbors. See the
[unread data survey](../data-layout/game_unread_data.md) for the
uncertainty about file boundaries.

To check the texture IDs, count nonempty entries before each ID
in the [flat asset size table](../../../scripts/hud_assets.py).
The two empty slots at 1767 and 1768 put the eye and brown
textures two files earlier in the extracted sequence. The lava
textures come before those slots.

## Letters and angles

Index the four rows by the signs of x and y, adding 1 for negative x
and 2 for negative y. The second column applies when the magnitude
of y exceeds that of x. Bits 15 and 14 give a starting angle in
quarter turns. Bit 0 means subtract the acute angle. The other bits
are zero.

For example, the negative-x, positive-y row holds 0x8001 and 0x4000.
The first gives 180 degrees minus the angle to the x axis. The second
gives 90 degrees plus the angle to the y axis. Both yield 135 degrees
on the diagonal. This describes the values, with no known code that
reads the table. [US math_atan2](../../../src/game/math/math_atan2.c)
computes its angle with an arccosine.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80085CE0` | `gTextLatin1AccentGlyphs` | [Each of the 52 entries](../../../src/game/data/game_data_80098C70.c) points to a one-character string. The next byte repeats its Latin-1 code. Each of the 25 lowercase and uppercase pairs shares a glyph index. The other entries are ß and ÿ. |
| `D_8009A210` | `gMathOctantAngleCodes` | [Eight halfwords](../../../src/game/data/game_data_8009A210.c) give the quarter turn and the direction of the correction in each octant. Combining them with the 33 arctangent samples below reproduces all 264 directions within 0.000003 degrees. |
| `D_8009A324` | `gMathAtanDegrees` | [All 33 entries](../../../src/game/data/game_data_8009A220.c) agree with the arctangent of `i / 32` in degrees to within 0.000003 degrees. |
| `D_8009A3A8` | `gMathScaledTangent` | The next 33 floats follow `45 * tan(i * pi / 128)` to within 0.000002 except at index 2. The stored 2.107082 differs from the computed 2.210708. |

## Colors and texture IDs

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A6DF0` | `gColorRgbSwatches` | [Five RGB triples](../../../src/game/data/game_data_800A6DF0.c) give red, yellow, green, blue and magenta in order. The next byte is outside the palette. |
| `D_8009025C` | `gUnusedHalfClosedEyeTexture` | [Between the air gauge IDs](../../../src/game/data/game_data_80090150.c). Texture 0x793 shows a horizontal eyelid across the middle of the eye. |
| `D_80090268` | `gUnusedSlantedEyeTexture` | Texture 0x797 has a diagonal lid rising to the right. Both eye textures are 32 × 64 like the neighboring 0x791 and 0x796. |
| `D_8009030C` | `gUnusedBrownSurfaceTexture` | The word after `gSharedTextureIds` is 0xD07. The 32 × 32 image shows a rough brown surface. |
| `D_800917BC` | `gUnusedLavaTextureIds` | Seven consecutive IDs, 0x14D through 0x153, immediately follow the texture number in `gDinoArenaOrbitTextureId`. The 64 × 64 images show the same red and yellow lava pattern with shifting bright patches. |

## Mirrored points

The [US table](../../../src/game/weapons/twin_gun.c) has ten vectors. Each
pair has equal Y and Z components and opposite X components. This
[part of the twin gun unit](../data-layout/game_rodata_tables.md)
begins with two matrix offsets and five pairs of attachment points.

The same 248 bytes occur together at 0x80083CD0 in the debug build.
The ECTS build has the first 128 bytes at 0x80090940. None of the
ten vectors that follow in US occur in its GAME data. The name
describes the arrangement of the vectors. Their use is unknown.

The [lightning unit](../../../src/game/effects/beams/lightning_beam.c) has three
consecutive pairs, followed by the joint and visibility bytes.
The same 80 bytes occur just once in each GAME data image,
at 0x800A15F0 in US, 0x8007A660 in debug and 0x800883C0 in ECTS.
In each build the firing routine and beam update take their
offsets from the first pair. The bolt update takes them from the
third. The middle pair spans 300 units instead of 156.

The [actor callbacks](../../../src/game/animation/actor_animation_events.c) at indices
0x3E and 0x3F fire from slot 0 or 1. The next two send a stop
event. They do not fire from the wider pair. No use of that
pair is known.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAB80` | `gTwinGunMirroredPointPairs` | Each pair differs only in the sign bit of the X component. The five pairs occupy the 120 bytes immediately after `gTwinGunShotStartOffsets`. |
| `D_800A1608` | `gLightningWidePointPair` | The points at X −150 and 150 lie between the beam starts and the bolt offsets, both at X −78 and 78. All three pairs have the same order and values in US, debug and ECTS. |

## Directional lighting

The US [data](../../../src/game/data/game_data_80088C70.c) contains
two identical 16-byte sequences. Both follow the line emitter
callbacks, as they do in the debug build at 0x800612A0. The
[ECTS build](../../beta-evidence.md) has one such sequence at
0x8006EFE8 near the corresponding callbacks.

The ECTS code at 0x15022BC4 reads RGB components from offsets 0
and 4 and one byte each from offsets 8 and 12. It puts them at
0x800CD0E4, 0x800CD0E8, 0x800CD0FC and 0x800CD0FD respectively.
The fallback in the ECTS routine at 0x1514DDD4 reads those values
in the same order as [light_get_directional_at](../../../src/game/rendering/lights_and_zone_actions.c)
reads the two colors and two amounts in US.

The [unread data survey](../data-layout/game_unread_data.md)
covers the two copies together. Only a single copy has a known
reader in ECTS. The purpose of keeping two copies in US is unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088C70` | `gDirectionalLightPresetCopies` | Each 16-byte copy contains two RGB triples followed by the directional and ambient amounts, 125 and 50. The four parts start on word boundaries. The only reader found is in ECTS. |

## Burn the Bats task lists

Both [lists](../../../src/game/events/chapter_tasks.c) contain one task
and a terminator. The task number changes with the build.

| Build | First list | Second list | Only task |
| --- | --- | --- | --- |
| US | 0x8009E5F0 | 0x8009E614 | 62 |
| Debug | 0x800776A0 | 0x800776C4 | 61 |
| ECTS | 0x800854E0 | 0x80085504 | 55 |

To check the identity, find the task with the name `Burn The Bats`
and packed ID 0x2000001B. The next row is the task in both lists.
Its dependencies include that named row and the barn exit task.
The table starts at 0x80087430 in US and 0x8005FB00 in debug with
20 bytes per row. In ECTS it starts at 0x8006D40C with 28 bytes per
row. In each case the last two words point to lists.

As in the [task survey](task_dependencies_names.md), neither list
has a known owner. The suffixes follow address order. The contents
cannot distinguish dependencies from related tasks.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009E5F0` | `gTaskUnusedBurnTheBatsList1` | Follows the Poke the Stacks dependencies. The sole entry is `TASK_BURN_THE_BATS`, followed by 0xFFFF. |
| `D_8009E614` | `gTaskUnusedBurnTheBatsList2` | Follows the Giant Haystack dependencies. The list contains the same task and terminator in all three builds. |
