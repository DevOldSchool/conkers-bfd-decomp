# Display list effects, spinning debris and geometry

[Names and their evidence](README.md)

These US names await review.

The [display list effect](../../../src/game/effects/display_list_effects.c) is
registered for types 0x37 and 0x55. The creator chooses between
them and copies 0x44 bytes into the effect at 0x10. The update
and matrix slots come from separate signed bytes at 0x12 and 0x13.
The draw code sends the geometry masks to
[render_set_geometry_mode](../../../src/game/effects/ground_effects_and_render_helpers.c)
and the computed colors to the primitive and environment commands.

## Display list callbacks

See the [callback table extents](../data-layout/game_185560_data.md).
Slot 0 reads motion at 0xF8. Slot 1 puts the same motion fields
eight bytes later. Slot 2's matrix callback interprets the first
float at 0xF8 as a scale input. These are alternative views of the
payload. A matrix slot by itself does not identify the update slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515858C` | `display_list_effect_build_matrix` | Matrix slot 0 rotates using the three angles at 0xF8, writes the position into row 3 and scales the upper 3 by 3 using 0x104. |
| `func_15158920` | `display_list_effect_build_scaled_matrix` | Matrix slot 2 starts with the identity. It uses the float at 0xF8 divided by 255 for uniform scale. |
| `func_15158AFC` | `display_list_effect_fade_alpha` | Update slot 2. Below the threshold caps the first color alpha by timer times rate. The debris update calls it as well. |
| `D_8008AE18` | `gDisplayListEffectIdentityMatrix` | A 4 by 4 identity copied before applying translation and scale in slot 2. |

## Spinning pieces

In the [debris constructor](../../../src/game/effects/particles/display_list_debris.c)
the two values 12 and 21 at 0xF8 and 0xFC are the threshold and
rate for the fade. Rotation, scale, velocity, spin, vertical
acceleration and damping follow at 0x100. Compare the burst in
[particle_spread_and_emission](../../../src/game/effects/particle_spread_and_emission.c) with the
[actor emitter](../../../src/game/effects/actors/actor_debris_burst.c). Both put
the random spin in X and Z and zero the Y component.

The [0x0D helpers](../../../src/game/effects/actors/model_0d_death_burst.c) share the
center and size calculation. The debris helper uses fixed event
key 0xFF and group 1. The sprite helper passes its arguments
through.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518A3C0` | `display_list_debris_create` | Installs callback 1 in both slots, chooses a geometry list and appends a fade header and a motion record after the lights. |
| `func_1518A5F4` | `display_list_debris_update` | Applies the fade, gravity and per-tick damping on all three axes. Integrates translation and rotation. |
| `func_1518A914` | `display_list_debris_build_matrix` | Matrix slot 1 uses the rotation and scale at 0x100 to account for the fade header. |
| `func_15150F90` | `display_list_debris_emit` | Uses the burst's count and ranges to generate an orientation, velocity, spin, scale, gravity and lifetime per piece. |
| `func_150B82D0` | `actor_death_model_0d_emit_debris` | Distributes 35 to 60 pieces around the model 0x0D burst center. Multiplies the Y component by the height to radius ratio. |
| `func_150B85C0` | `actor_death_model_0d_create_sprite` | Creates one texture 0x29 sprite there, with half extents set from radius and height. |
| `D_8008D5B0` | `gDebrisListIndices` | Geometry indices 0 and 1, selected by the low random bit if the alternate flag is zero. |
| `D_8008D5B8` | `gDebrisAltListIndices` | Geometry indices 2 and 3 in the other branch. |

## Geometry lists

Each list loads its own [vertex array](../../../src/game/data/game_data_800A6080.c)
with gsSPVertex. The shapes follow the vertex coordinates and
triangle indices. The two pairs of debris selectors cover the first
four slots. The fifth list is named for its geometry alone.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008AFB8` | `gDisplayListEffectGeometry` | Five display list addresses indexed by the byte at 0x16. The order differs from the order of the definitions. |
| `D_8008AE60` | `gDebrisBipyramidDL` | Slot 0 draws two three-sided pyramids sharing their triangular base. |
| `D_8008AEA8` | `gDebrisTetrahedronDL` | Slot 1 draws four faces on four vertices. |
| `D_8008AF38` | `gDebrisAltBipyramidDL` | Slot 2 uses the same six triangles and positions as slot 0, with a different set of vertex bytes. |
| `D_8008AF80` | `gDebrisAltTetrahedronDL` | Slot 3 uses the same four faces as slot 1 with a different vertex array. |
| `D_8008AEE0` | `gDisplayListEffectOctahedronDL` | Slot 4 draws eight triangles between the six axis endpoints. |
| `D_800A6080` | `gDebrisBipyramidVertices` | Five vertices for slot 0, with the tips at Z -255 and 255. |
| `D_800A60D0` | `gDebrisTetrahedronVertices` | Four vertices for slot 1, with three at Z -255. |
| `D_800A6170` | `gDebrisAltBipyramidVertices` | The five vertices loaded by the first alternate list. |
| `D_800A61C0` | `gDebrisAltTetrahedronVertices` | The four vertices loaded by the second alternate list. |
| `D_800A6110` | `gDisplayListEffectOctahedronVertices` | Six vertices at ±255 on X, Y and Z for slot 4. |
