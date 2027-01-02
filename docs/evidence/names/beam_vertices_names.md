# Muzzle flashes and beam geometry

[Names and their evidence](README.md)

These US names await review.

[The flash constructor](../../../src/game/weapons/bullet_hole_and_muzzle_flash.c) creates
a beam using texture source 95 and a separate sprite. The
[cutscene variant](../../../src/game/effects/patch_drips_fade_and_flash.c) supplies
a pair of local endpoints and one transformed point. The
[beam update and draw](../../../src/game/weapons/muzzle_flash_geometry.c) use a
0x30 byte payload after the 0x110 byte effect. Event dispatch
requires flag 0x400000. Set 5 maps to slot 2 of the event
table, which reaches the [owner handler](../../../src/game/weapons/muzzle_flash_event.c).

## Flash beam and sprite

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E06D8` | `cutscene_flash_joint_2` | Cutscene action 0x4A passes the actor and variant. Transforms the chosen start at joint 2 for the sprite and passes both points to muzzle_flash_create. |
| `D_80088988` | `gCutsceneFlashJoint` | Index 2 selects the same matrix for the sprite and beam. |
| `D_800A0F70` | `gCutsceneFlashStarts` | Two points at X 17 and -17, Z 90. |
| `D_800A0F88` | `gCutsceneFlashEnds` | The corresponding endpoints at Z 150. |
| `func_15102D90` | `muzzle_flash_update_endpoints` | Beam update 41 checks activity and the unique ID. Transforms both stored points by joint or attachment and sets the valid bit. |
| `func_15102EB8` | `muzzle_flash_build_vertices` | Vertex callback 22 requires that bit. Interpolates between the points, then uses the camera direction to give the strip its width. |
| `func_15102D50` | `muzzle_flash_owner_event` | Callback set 5 selects event slot 2. It passes the actor and key at offsets 0x110 and 0x114 to effect_follow_owner_event. |

## Triangle and beam setup

The [allocator and tables](../../../src/game/effects/quad_and_beam_effects.c) assign
independent update, secondary update, expiry and vertex indices.
The ground variant requests vertex slot 12 and destroys the effect
if either basis calculation fails.

BeamDrawState expands the ground record at 0x78. Its height,
object, flags, active byte and placed object correspond to the
fields at 0, 0x18, 0x1C, 0x1D and 0x20 of
[CollisionSurfaceHit](../../../include/game_collision.h).
[BeamEffect](../../../include/game_effects.h) also locates the
light data at 0x9C and the vertex template at 0xC0.

The quad draw view now follows QuadEffect for the color alpha
and intensity bytes at 0x2D and 0x29. The light call uses the
light block at 0x84 and the position at 0xA4. The four bytes at
0x80 remain opaque in that view.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1513C804` | `quad_effect_create_on_triangle_alt` | Same no-light triangle setup and failure cleanup as quad_effect_create_on_triangle. This entry skips an extra argument after the descriptor. |
| `func_1513D4B8` | `beam_effect_create_with_vertex_colors` | Passes the supplied colors to beam_effect_create_with_colors with the light count and mask both zero. |
| `func_1513D6FC` | `beam_effect_set_ground_axes` | The ground constructor reserves 24 bytes for two vectors. The routine uses triangle slopes in one mode and a basis from the triangle normal in the other. |
| `func_1513CFD0` | `quad_effect_ignore_event` | The single quad event pointer selects this empty handler. |
| `func_1513E070` | `beam_effect_ignore_event` | Slot zero. The dispatcher takes it for disabled events, sets 0 and 2 and unknown sets. |

## Beam vertex callbacks

Both billboard wrappers use the same vertex routine. The argument
selection there reads byte 3 of a word on big-endian MIPS. The
first wrapper has a void declaration despite the table cast.
The names record the call each wrapper makes without drawing
conclusions about its C return convention.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1513E83C` | `beam_effect_build_scaled_quad_vertices` | Vertex slot 0 scales the three rotated basis vectors before transforming the four corners. |
| `func_1513F114` | `beam_effect_build_tilted_billboard` | Vertex slot 3 takes the signed projection of the XZ difference along view right. The square root of its magnitude controls a tilt of at most a quarter turn. |
| `func_1513EE14` | `beam_effect_build_rotated_quad_vertices` | Vertex slot 23 transforms the four width and height corners into a separate array of points. |
| `func_15140190` | `beam_effect_rotate_quad_in_place` | Vertex slot 30 calls matrix_transform_point with outputs in the same corner array as its inputs. |
| `func_1513EAD8` | `beam_effect_build_billboard_vertices` | Uses view yaw for the horizontal axis and a fraction of the height for the vertical offset. The low byte of the second argument selects the corner order. |
| `func_1513EDB4` | `beam_effect_build_billboard_default` | Vertex slot 34 calls the helper with zero. |
| `func_1513EDE4` | `beam_effect_build_billboard_shifted` | Vertex slot 35 calls it with one, moving the first corner to the last vertex. |

## Texture combine modes

[The key function](../../../src/game/effects/ground_effects_and_render_helpers.c) ignores its second
argument. Resetting the cached value to zero in the
[effect draw pass](../../../src/game/effects/effect_dispatch_and_lifetime.c) leaves it
distinct from the keys of all 92 entries.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A4BA8` | `gEffectCombineInputs` | One 16 byte row per mode. The first eight values supply cycle zero and the next eight supply cycle one of gDPSetCombine. |
| `func_15143044` | `render_combine_mode_key` | Returns 0x7FFF minus the mode index. The render helper compares this value against gEffectCombineMode before emitting commands. |
