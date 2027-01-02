# Vertex waves, upright sprites and pixel masks

[Names and their evidence](README.md)

These US names await review.

The [vertex effect update](../../../src/game/effects/scenery/vertex_effects.c) selects one
of five routines in [vertex_waves.s](../../../src/game/rendering/vertex_waves.s). It
passes base vertices or the current buffer when an earlier effect shares
the object. The low three flag bits select the attribute and amplitude
source. Each routine adds a cosine displacement to source Y and advances
the phase once per call.

The maintained assembly keeps its address labels. The names of the US
entries also appear in the split used for original-code checks.

A run of the two height-only routines over 2,048 vertices reproduced
the displaced heights for shared and per-vertex amplitudes. It also
checked phase wrapping in both directions and confirmed that bytes
outside each Y field were preserved.

## Vertex effects

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A6FA0` | `vertex_wave_heights_per_vertex` | Flags 4. The caller supplies vertexPhases and vertexAmplitudes. The loop reads an amplitude for each vertex and writes only the height. |
| `func_150A70C0` | `vertex_wave_heights` | Flags 0. One amplitude from the wave parameters applies throughout the loop. No colour or normal component is written. |
| `func_150A71C8` | `vertex_wave_colours` | Flags 1. The caller adds colorWave to the shared-amplitude case and the loop also stores colour components. |
| `func_150A7360` | `vertex_wave_colours_per_vertex` | Flags 5. The caller supplies both colorWave and vertexAmplitudes. The loop updates heights and colours. |
| `func_150A751C` | `vertex_wave_normals_per_vertex` | Flags 6. The caller supplies vertexDirections in place of the colour table. The loop also updates the three signed normal components. |
| `func_150A76F0` | `vertex_wave_cosine` | The normal loop supplies an angle in $t4 and a continuation in $v0. The helper masks the angle to eight bits and uses symmetry to read gMathCosTable. The result is in $f8. |

## Sprite and pixel operations

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A6860` | `upright_sprite_draw` | [Sprite setup](../../../src/game/effects/effect_dispatch_and_lifetime.c) registers this callback with upright_sprite_update. The [renderer](../../../src/game/rendering/upright_sprite_draw.s) transforms the four corners and emits the textured sprite. |
| `func_150B1DB0` | `colour_copy_green_to_rgb` | The [framebuffer effect](../../../src/game/effects/windmill_and_cutscene_effects.c) passes the same pixel base for input and output. The [loop](../../../src/game/effects/screen/grayscale_from_green.s) replicates each RGBA16 green value into the other colour channels and keeps alpha. |
| `D_8009F8D0` | `gColourGreenMask` | The loop loads four copies of 0x07C0 in one 64-bit word. These select bits 6 through 10 of each pixel for the two shifted copies. |
| `D_8009F8D8` | `gColourGreenAlphaMask` | The second mask repeats 0x07C1, keeping the original green and alpha bits between the copies. |
| `func_150A7770` | `memory_fill_bytes` | The [byte store loop](../../../src/game/system/memory_fill_bytes.s) writes the low byte of $a1 starting at $a0 and advances the address until the count in $a2 reaches zero. It stores once before testing the count. |
