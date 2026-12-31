# Lens flare placement, depth tests and draw tables

[Names and their evidence](README.md)

These US names await review.

[Level setup](../../../src/game/levels/level_start.c) calls
[flares_init](../../../src/game/effects/lighting/flare_init.c). A nonzero lighting
switch and a position from the scene header enable the initial
kind 0 node with flags 3. Bit 1 selects level projection and
bit 2 also drives the white overlay. The adjacent byte
[gFlareInitResetByte](empty_entries_and_reset_state.md) clears even
when the scene disables flares. No reader establishes its purpose.

[Flare beam cleanup](../../../src/game/effects/beams/flare_beams.c) releases
the attached node at offset 0x154 before the callback selected
at 0x168. These match offsets 0x44 and 0x58 relative to the
0x110-byte BeamEffect.

## Placement and light

The [lighting switch](../../../src/game/effects/light.c)
is called from level setup and cutscene playback. The three
[color triples](../../../src/game/data/game_data_800886F0.c)
have distinct destinations or conditions even where their
values coincide. The names track the cases that read them.
They do not imply a change on every level.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15009150` | `flares_init` | Clears the list and overlay, then optionally makes the scene node at full intensity. |
| `func_1517E134` | `flare_free` | Unlinks a matching head or successor and frees it. Returns without freeing a missing non-null node. |
| `func_151645C4` | `level_set_flare_lighting` | Writes the flag checked during setup and drawing. Also selects level lighting, including the Windmill group 10 toggle. |
| `D_800DCDD0` | `gLevelFlareEnabled` | Checked before level flare creation and each time a level node is projected. |
| `D_8008CFF0` | `gLevelFlarePosition1` | The only non-null position array. Coordinates -73, 80 and -95 feed flare_project_point. |
| `D_8008CFFC` | `gLevelFlarePositions` | The scene header indexes the two pointers. Selector zero has no position. |
| `D_800886F0` | `gFlareOnAmbientColor` | Three 255 bytes copied to gAmbientLightColor in the enabled Bank Entrance case and via Windmill fallthrough. |
| `D_800886F4` | `gFlareOnSceneColor` | A separate white triple copied to gSceneHeader->color in the same cases. |
| `D_800886F8` | `gFlareOffAmbientColor` | The disabled path copies 48, 56 and 95 for Windmill, Dog Fish, Barn Outside and Bank Entrance. |

## Projection and drawing

[flares_draw](../../../src/game/effects/lighting/flare_sprites.c) treats
encoded depth 0xFFFC as clear for the level node. Other nodes
use the shared [depth ranges](../../../src/game/data/game_data_80089630.c)
and compare projected depth minus decoded depth with 30.
For a node with flag 4, a direction cosine below the threshold
returns success **before** writing the output depth or updating
the node depth. A failed projection also omits the output
write. The caller still evaluates the difference. This records
the existing control flow without assigning a defined depth to
those paths.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1517EC1C` | `flare_project_and_decode_depth` | Projects a node's world position. On the normal path it decodes the sampled depth and calculates the projected depth using viewport scale and translation. |
| `D_80089630` | `gDepthEncodings` | Eight shift and base pairs. The top three bits of the sampled depth select the pair for decoding the next eleven bits. |
| `func_1517E4A8` | `flare_draw_sprites` | Approaches target brightness by ten per tick, optionally adjusts the white overlay by five per tick and draws the indicated number of sprites on the screen center line. |
| `func_1517EA4C` | `flare_append_draw_setup` | Appends three commands before texture_load_resolved on the first flare drawn in the pass. |
| `D_800DDD60` | `gFlareTextureLoaded` | Cleared before the list walk and set on the first texture load. Subsequent nodes share the texture. |
| `D_800903AC` | `gLensFlareTexture` | The pointer passed to texture_load_resolved is also stored in the flare sprite. The resolved record specifies 64 by 64. |
| `D_8008D004` | `gFlareSizeRows` | Maps flare kinds 0 and 1 to rows 0 and 1 of the size table. |
| `D_8008D008` | `gFlareSpriteCounts` | Counts 7 and 3 bound the drawing loop and the index within each size row. |
| `D_8008D00C` | `gFlareDistanceFactors` | Multipliers 1 and 30 apply to the squared distance in pixels before division by ten. |
| `D_800A7250` | `gFlareSpriteSizes` | Entries scale sprite width and height and contribute to the vertical offset. Four bytes in row 1 lie beyond the draw count. |
