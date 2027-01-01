# Attached and released joint particles

[Names and their evidence](README.md)

These US names await review.

Read each 64-byte definition starting at 0x8008E940
in [the emitter data](../../../src/game/data/game_data_8008D690.c).
Bytes 0x38 to 0x3A select the two initial updates and
the vertex builder. The next four bytes replace those
callbacks and the expiry callback on release.
[The update loop](../../../src/game/effects/actors/joint_emitter_presets.c) sets the
two endpoints to the current and previous positions while
attached. It stores 0x58 bytes after the 0x110-byte beam.

[Beam dispatch](../../../src/game/effects/quad_and_beam_effects.c) uses
separate tables for movement, the second update and vertices.
The same numeric index can have a different meaning in each.

## Size and animation while attached

Both routines use the same first 32 bytes of payload.
The halfwords at 0x1C and 0x1E are countdowns for slot 9,
where zero is still valid, and readiness flags for slot 12.
Slot 9 resets them to random values from 0 to 16 and 0 to 5.
The additional timer at 0x2C uses 0 to 14. The final
frame speed change truncates toward zero on each update.
In slot 12 the end values for width and height can be below
the starting values. Definition 13 uses this ordering.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518F1A0` | `joint_particle_vary_size_and_frame_speed` | Second update 9. Changes targets at three independent intervals. Beam fields at 0x2C, 0x30 and 0x24 follow them. |
| `func_1518F384` | `joint_particle_approach_fixed_size` | Second update 12. Picks a width and height once and retains the targets for the remaining updates. |

## Movement and fading after release

The motion record starts with 0x30 bytes of size and
animation state. A velocity vector follows, then three floats
for vertical acceleration, horizontal drag and fractional
shrink. The first two feed the movement callbacks and the
third feeds the second update. Eight definitions use a negative
shrink fraction. Of those, definition 14 increases height
while retaining the same width.

The alpha change uses a strict timer comparison and takes the
low byte of the product. It does not clamp to 255. The beam's
frame step scales vertical acceleration and displacement.
Horizontal drag and the dimension changes apply once per call.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518EF54` | `joint_particle_move_and_blend_endpoints` | Movement 7 applies drag and vertical acceleration, moves both endpoints, then blends the second toward the first. |
| `func_1518F058` | `joint_particle_move_endpoints` | Movement 8 translates both endpoints equally using the updated velocity. |
| `func_1518F108` | `joint_particle_scale_and_fade` | Second update 7 scales both dimensions by subtracting a fraction of each and fades below the threshold. |
| `func_1518F15C` | `joint_particle_scale_height_and_fade` | Second update 8 scales only the height and uses the same timer-based alpha. |

## Geometry

In slot 5 the projection uses the view cosine on X and the
negative view sine on Z. Multiplying by the inverse time step
gives a signed speed. Its magnitude goes through a square root
and the swing multiplier at payload offset 0x50. The angle is
limited to a quarter turn before conversion to a byte.

Slot 6 forms a cross product at each end. For a collinear
view the transverse offset is zero. Definition 1 gives an
example where the height fraction can exceed one.

The swing is asymmetric in the US code. At 0x1518E8F8 a
negative converted integer branches to 0x1518E8E8 and
becomes -1. The mask at 0x1518E904 then gives angle 255.
At a capped speed the two directions therefore use 255
and 64. A value between -1 and 0 truncates to zero first.
This is a property of the compiled conversion to an unsigned
byte. It need not hold for another compiler.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518E73C` | `joint_particle_build_swing_vertices` | Vertex 5. A view-facing strip leans according to projected motion between the current and previous positions. |
| `func_1518EB10` | `joint_particle_build_segment_vertices` | Vertex 6. Width sets the transverse offset. Height sets the fraction along the segment used for the far vertices. |
