# Box, ledge and ray tests

[Names and their evidence](README.md)

These US names await review.

The [point test](../../../src/game/collision/collision_box_face_outcode.s) and [triangle tests](../../../src/game/collision/collision_box_and_triangle_tests.s)
use the half sizes written by `collision_set_box_size`. The box is centered
at the origin. The three point tests use the same coordinates in `$f3`
through `$f5` and separate sets of bits. The full triangle tests return
one for rejection and zero for contact.

[The C wrapper](../../../src/game/collision/collision_triangle_bounds.c) passes nine words by
value. The internal path already has the coordinates in registers.
Names for the internal entries describe their register contracts. The
assembly sources and the boundaries of the original routines stay fixed.

## Box outcodes

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AA470` | `collision_box_face_outcode` | The six bits mark x, y and z beyond each positive and negative face. Equality with a face does not set a bit. |
| `func_150AA4D0` | `collision_box_edge_outcode` | Four signed sums per pair of axes give 12 tests against the corresponding sums of half sizes. |
| `func_150AA5A8` | `collision_box_corner_outcode` | The eight choices of signs on the sum of the three coordinates give eight tests against the sum of all three half sizes. |
| `func_150AA644` | `collision_box_segment_outcode` | The face test uses B + t times (A minus B), so zero selects endpoint B. The returned bits are masked with the requested faces. |

## Triangle overlap

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AA814` | `collision_triangle_rejects_point` | The triangle bounds provide an early rejection. The next tests check the signs of cross products with each edge. The routine returns zero for a point inside the triangle. |
| `D_8009F6E0` | `gCollisionTriangleBoundsMargin` | The load at 0x150AA824 reads 0.005. This expands the bounds used by the point test before its edge tests. |
| `func_150AA9A0` | `collision_store_triangle_plane` | The first two edge vectors give an unnormalized cross product. This normal and its dot product with the first vertex go into gTrianglePlaneX through gTrianglePlaneDot. |
| `func_150AAA20` | `collision_box_rejects_loaded_triangle` | The three vertices arrive in registers f23 through f31. The path combines face, edge and corner outcodes with segment and plane tests. |
| `func_150AAD98` | `collision_box_rejects_triangle_by_value` | The public C wrapper calls this entry. It saves the high floating-point registers and loads three vertices from the argument words before the same overlap test. |

## Ledges and rays

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AC9B0` | `actor_finish_ledge_search` | The finish slot of [actor_find_ledge](../../../src/game/collision/actor_triangle_push_and_ledge.s) goes straight to the shared exit. The other finish slot can write the actor position. |
| `D_8009F6F0` | `gLedgeAngleAndNormalLimits` | The first float is pi divided by 180 and converts yaw to radians. The second float at offset four is 0.9, the lower limit used on the vertical component of the unit normal. |
| `D_8009F6F8` | `gLedgeVerticalSlope` | A zero difference along the horizontal axis uses 90000 for the slope and stores the other coordinate in the intercept slot. |
| `D_8009F6FC` | `gLedgeHangDistanceSquared` | The constant term of the quadratic subtracts 441 from the squared distance. The solutions place the actor 21 units from the edge line. |
| `D_8009F700` | `gLedgeRadiansToDegrees` | The angle from the inverse tangent is multiplied by 180 divided by pi before storing the facing angle. |
| `func_150AD364` | `collision_ray_test_triangle` | [collision_cast_ray](../../../src/game/collision/collision_raycast.s) passes the triangle index, direction, origin and best distance in registers. On a closer hit this path replaces the distance, hit point, record pointer and triangle index. |
