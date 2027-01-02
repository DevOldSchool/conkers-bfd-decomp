# Red arc sprite and texture frames

[Names and their evidence](README.md)

These US names await review.

The [timed and sprite handlers](../../../src/game/effects/beams/red_arc_emitter.c)
connect three callbacks to the image in inline texture slot 116.
[Timed effect](../../../src/game/effects/timed_effects.c) tick 38 uses the
state at offset 0x28. Event 36 changes bit zero of the byte eight
bytes into that state. For the child,
[sprite update](../../../src/game/effects/sprite_effects.c) 24 selects a frame.
The child has flag 0x8000 and draw slot 3 suppresses drawing while
the blink is in its middle interval. If a step from this interval
lands exactly at zero, the draw callback stays at 3. Overshooting
zero restores the default draw path. This describes the two visible arcs and
the timing, without identifying a character or a scene.

## Emission and blinking

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151082D0` | `red_arc_emitter_tick` | Adds a random rate times the frame step. Each whole unit above one emits a sprite if enabled. Both paths spend the units. |
| `func_15108658` | `red_arc_sprite_update` | Uses the first and last 7.5 and 15 percent of the lifetime for the two dimmer frames. A blink pauses the lifetime and hides the sprite during its middle interval. |
| `func_151087FC` | `red_arc_emitter_event` | Codes 0x2B and 0x2C set and clear the emission bit. |

## Particle images

Each array below belongs to a numbered row in
[gTextureSources](../../../src/game/data/game_data_80090150.c).
The [texture key](../../../src/game/effects/ground_effects_and_render_helpers.c) in the default
case reads that row's ID table by frame. For slot 57 see the direct
use in [wake_trails.c](../../../src/game/effects/trails/wake_trails.c). The two
[slow bullet updates](../../../src/game/weapons/slow_bullet.c) pass slot
122 to the beam renderer.

For visual names, follow the runtime IDs through the
[texture catalog](../../../scripts/texture_catalog.py) and inspect
the decoded sources before tinting. The pointer table for
[effect textures](../../../src/game/effects/effect_dispatch_and_lifetime.c) is separate.
Some images appear in both tables.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090740` | `gWhiteShardTextureIds` | Source 5, ID 0x79C. A white irregular fragment with a dark round mark. |
| `D_800915D0` | `gRubbleMarkTextureIds` | Source 6, ID 0x364. A ring of broken blocks and a dark center. |
| `D_800915D4` | `gPaleRubbleMarkTextureIds` | Source 7, ID 0xE11. A pale cluster of broken blocks. |
| `D_80090828` | `gGoldBeadTextureIds` | Source 10, ID 0xF80. A small rounded shape with a highlight on the left. |
| `D_8009082C` | `gBrownOrbTextureIds` | Source 11, ID 0xD0C. The same brown sphere as entry 23 in gEffectTextureSources. |
| `D_80090830` | `gAmberRingTextureIds` | Source 12, ID 0xFDE. The same amber ring as effect entry 24. |
| `D_80090858` | `gYellowSplatTextureIds` | Source 18, ID 0x1C03. A yellow mark with rounded rays extending in multiple directions. |
| `D_8009081C` | `gGoldSpeckledBeadTextureIds` | Source 37, ID 0xD93. The speckled version of the shape in source 10. |
| `D_800908A4` | `gWhiteHorizontalStreakTextureIds` | Source 53, ID 0x183. A narrow white streak across the middle of the image. |
| `D_800908FC` | `gTrailStripTextureIds` | Source 57, ID 0x1C2C. The trail renderer uses this descriptor and passes 0x39 as the lookup key. |
| `D_80090914` | `gLongRedDropTextureIds` | Source 63, ID 0x403. A vertical red drop with a bright narrow reflection. |
| `D_80090A28` | `gSlowBulletBeamTextureIds` | Source 122, ID 0xC80. Both slow bullet update paths set texture 0x7A on a beam. The image is a light disc with a dark center. |
| `D_80090A34` | `gGrayGradientTextureIds` | Source 125, ID 0x11D6. A 16 by 16 grayscale gradient from darker edges to a bright middle. |

## Cracks and marks

The [storage ruling](../../../scripts/texture_pinned_storage.py)
covers resource 1208. Its single zero byte is all that is present.
No drawing of this slot is assumed.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090840` | `gEmptySlot32TextureIds` | Source 32, ID 0x4B8. Points to the one-byte empty resource. The descriptor still says 64 by 64, IA8. |
| `D_80090844` | `gBranchingCrackTextureIds` | Source 33, ID 0x4B9. Two forked cracks enter from the left edge. |
| `D_80090848` | `gThreeWayCrackTextureIds` | Source 34, ID 0x4BA. A junction of three long cracks. |
| `D_8009084C` | `gRadialCracksTextureIds` | Source 35, ID 0x4BB. Radiating fractures with an open ring in the middle. |
| `D_80090850` | `gConcentricCracksTextureIds` | Source 36, ID 0x4BC. Several loops with cracks running outward. |
| `D_80090928` | `gConcentricCracks68TextureIds` | Source 68, ID 0xA68. The concentric fracture pattern also seen at source 36, here with a different resource ID. |
| `D_8009092C` | `gForkedCrack69TextureIds` | Source 69, ID 0xA66. Three branches meet right of center. |
| `D_80090930` | `gForkedCrack70TextureIds` | Sources 70 and 71, ID 0xA67. A bent fork. Both source records point to this one word. |
| `D_80090934` | `gForkedCrack72TextureIds` | Source 72, ID 0xA63. A fork running diagonally down to the right. |
| `D_80090938` | `gForkedCrack73TextureIds` | Source 73, ID 0xA64. Three branches reach the left and right sides. |
| `D_8009093C` | `gForkedCrack74TextureIds` | Source 74, ID 0xA65. A fork with a kink in each of its two right branches. |
| `D_800909FC` | `gGoldPointedMarkTextureIds` | Source 109, ID 0x4C2. Same image as effect source 55. |
| `D_80090A00` | `gBrownPointedMarkTextureIds` | Source 110, ID 0x4BF. Same image as effect source 58. |
| `D_80090A04` | `gGoldRoundMarkTextureIds` | Source 111, ID 0x4C1. Same image as effect source 56. |
| `D_80090A08` | `gBrownRoundMarkTextureIds` | Source 112, ID 0x4BE. Same image as effect source 59. |

## Stripes and drops

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090A3C` | `gBlueStripedConeTextureIds` | Source 129, ID 0x1C47. A blue taper with two light bands. |
| `D_80090A40` | `gGreenStripedConeTextureIds` | Source 130, ID 0x1C48. Green version of the same pattern. |
| `D_80090A44` | `gRedStripedConeTextureIds` | Source 131, ID 0x1C49. Red version of the same pattern. |
| `D_80090A48` | `gYellowStripedConeTextureIds` | Source 132, ID 0x1C4A. Yellow version of the same pattern. |
| `D_80090AAC` | `gBrownVerticalDropTextureIds` | Source 163, ID 0x53C. Dark orange streak ending in a brown drop. |
| `D_80090AB4` | `gWhiteVerticalDropTextureIds` | Source 165, ID 0x7A3. A white drop with a fine red edge. |
| `D_80090AB8` | `gRedVerticalDropTextureIds` | Source 166, ID 0x401. Same image as effect source 41. |
| `D_80090ABC` | `gBlueVerticalDropTextureIds` | Source 167, ID 0x105D. Same blue image as gDripSpriteTexture in effect slot 69. |

## Sprite sequence and symbols

For slots 194 and 195 the resource names describe the original
64 by 32 CI8 images. The two descriptors both say 16 by 16 RGBA16.
The mismatch precludes inferring a final on-screen image from these
records alone.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090A0C` | `gRedArcPairTextureIds` | Source 116, IDs 0x1DF, 0x1DD, 0x1DE. Red arcs against black. Sprite update 24 selects these three images by time remaining. |
| `D_80090B18` | `gYellowFlameEyesTextureIds` | Source 189, ID 0x10DF. The yellow shape has flame tips and a pair of small eyes at its base. |
| `D_80090B2C` | `gAngledEyePairTextureIds` | Source 194, ID 0x506. CI8 resource with two eyes, green lids and one visible pupil. |
| `D_80090B30` | `gRoundEyePairTextureIds` | Source 195, ID 0x508. CI8 resource with two pale round eyes and one visible pupil. |
| `D_80090B5C` | `gDollarSignTextureIds` | Source 206, ID 0x7F6. A green dollar sign with a gold border. |
