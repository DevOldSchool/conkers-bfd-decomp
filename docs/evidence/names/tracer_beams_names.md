# Tracer beam and impact callbacks

[Names and their evidence](README.md)

These US names await review.

[The stream](../../../src/game/weapons/tracer_streams_and_blasts.c) builds a direction of
length five and passes it to [the constructor](../../../src/game/weapons/tracer_beam_create.c).
[The beam allocator](../../../src/game/effects/quad_and_beam_effects.c) copies the 0x58-byte
packet at offset 0x18. It puts the 0x30-byte impact record after
the 0x110-byte beam. Its two update indices are 15 and 21, its expiry
index is zero and its vertex index is 15.

[The first update](../../../src/game/weapons/tracer_beam_vertices_and_impact.c) uses the vector
at 0x40 for movement and the float at 0x50 as the speed scale.
The vertex callback uses that same vector to extend the strip
backwards. It multiplies by the length parameter at 0x30 without
normalising the vector.

## Moving strip

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E5FD0` | `tracer_beam_create` | Sets up texture 0x41, lifetime, direction, speed scale and both dimensions. Copies the ray result after the beam on success. |
| `func_150E6230` | `tracer_beam_update` | Checks the sign against the initial one when flag 1 is set. Advances all three coordinates even on the frame that returns zero. |
| `func_150E679C` | `tracer_beam_fade` | Caps alpha at 32 times the remaining timer below eight ticks. Returns one even when alpha reaches zero. |
| `func_150E63A0` | `tracer_beam_build_vertices` | Uses a cross product with the view to offset the four corners. The two vertices at the trailing end get zero alpha. |

## Surface crossing

[`collision_cast_ray`](../../../src/game/collision/collision_raycast.c) at 0x150AC9C0
stores the triangle pointer at the destination of argument 6. From
0x150AD200 it takes argument 7 and copies three XYZ triples of signed
halfwords. Here that starts at payload offset 0x14 and spans the
first 16 bytes of the following range as well. The mark passes the
same address to `quad_effect_create_on_triangle`.

The test uses the sign of the dot product of the remaining displacement
with the impact point itself. The initial sign comes from the constructor.
The stream passes -1, so a crossing there stops the beam without
dispatching slot 0. The table identifies a mark callback but does
not establish a live caller that selects it.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088A10` | `gTracerImpactCallbacks` | The signed selector at payload offset 0x2C indexes this table on a sign change unless it is -1. |
| `func_150E67D0` | `tracer_beam_create_impact_mark` | Slot 0 places a texture 0x3A quad on the saved triangle at the impact point with width and height 50. Returns zero. |
