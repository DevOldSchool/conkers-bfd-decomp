# Wave and collision return points

[Names and their evidence](README.md)

These US names await review.

The [other collision hooks](collision_loop_and_hook_labels_names.md) use a
similar convention. The code constructs an address, then saves it
in a link register or stack slot. Each of these addresses falls
inside a retained routine, so the US GAME map marks it as
`type:label`. The maintained assembly keeps the address labels.

## Triangle loops

In [the surface tests](../../../src/game/collision/collision_surfaces.s), the path
that visits all triangles saves its caller's return address in
$f15 and puts the loop address in $ra before testing a triangle.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_150A4AF4` | `collision_next_unfiltered_triangle` | The all-triangles path starts $t8 at zero and uses `gCollisionTriangleCount` as the limit. Here it passes the next index to the shared test. |

## Wave results

The [vertex normal loop](../../../src/game/rendering/vertex_waves.s) puts the return
address in $v0 and jumps to the byte-angle cosine routine. The sine
steps use a quarter-turn shift. The two direction results and the two
tilt results give the normal components.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_150A75BC` | `vertex_wave_after_phase_cos` | The cosine of the phase difference supplies the height displacement before the loop asks for the corresponding sine. |
| `D_150A75F0` | `vertex_wave_after_phase_sin` | The returned sine is scaled by 64 and converted to an integer tilt angle. |
| `D_150A760C` | `vertex_wave_after_tilt_cos` | The cosine of the tilt, scaled by 127, supplies the vertical component. |
| `D_150A7624` | `vertex_wave_after_tilt_sin` | The sine of the tilt supplies the horizontal magnitude. The next angle comes from the direction byte. |
| `D_150A763C` | `vertex_wave_after_direction_cos` | The code saves the direction cosine in $f3 and requests the quarter-turn shift. |
| `D_150A7654` | `vertex_wave_after_direction_sin` | The returned direction sine and saved cosine split the horizontal magnitude into the two remaining components. |

## Push-out and ledge hooks

[The collision routines](../../../src/game/collision/actor_triangle_push_and_ledge.s) share a stack
frame layout. The ledge search at 0x150AC3E4 and the push-out entry
at 0x150AB1F0 use different triangle tests in the same slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_150AC480` | `ledge_test_triangle` | The ledge entry stores this at `HOOK_TRIANGLE`. It tests edges in a frame facing along the actor's heading. |
