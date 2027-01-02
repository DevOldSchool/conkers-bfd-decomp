# Triangle and box tests

[Names and their evidence](README.md)

These US names await review.

The [C wrapper and setters](../../../src/game/collision/collision_triangle_bounds.c)
and [box test](../../../src/game/collision/collision_box_and_triangle_tests.s) share the same
scratch values. The [callers](../../../src/game/levels/level_geometry.c)
pass `BoxTriangleVertices`, nine words containing the three
XYZ triples relative to the box center. One checks for zero
and another assigns the result to `rejected`.

## Box test

The full dimensions are stored before the zero-width guard.
A zero width still gives zero half width. Only the divisions
use the substitute. In the assembly test, registers
$f16 and $f17 hold the two ratios. They scale the Y and Z
coordinates of intersections.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15049260` | `collision_box_rejects_triangle` | Passes the three vertices by value to 0x150AAD98. Returns zero for contact and one for separation. |
| `func_150492CC` | `collision_set_box_size` | Stores three full dimensions, their halves and the two ratios used to scale the triangle test. |
| `D_800CC220` | `gCollisionBoxWidth` | The complete X size supplied to the setter. |
| `D_800CC224` | `gCollisionBoxHeight` | The complete Y size. |
| `D_800CC228` | `gCollisionBoxDepth` | The complete Z size. |
| `D_800CC22C` | `gCollisionBoxHalfWidth` | Half the X size, used in the face checks. |
| `D_800CC230` | `gCollisionBoxHalfHeight` | Half the Y size. |
| `D_800CC234` | `gCollisionBoxHalfDepth` | Half the Z size. |
| `D_800CC238` | `gCollisionBoxHeightOverWidth` | Height divided by width, using 0.001 as the denominator for zero width. |
| `D_800CC23C` | `gCollisionBoxDepthOverWidth` | Depth divided by the same denominator. Read at the previous address plus four. |

## Plane

In `collision_compute_triangle_plane` the edges are vertex
zero minus vertex one and vertex zero minus vertex two, in
that order. For a point on the plane, X times x plus Y times y
plus Z times z equals the dot product. Compare the
[height calculation](../../../src/game/zones/zone_lights_and_ground_sprites.c), the
[normal with reversed sign](../../../src/game/weapons/shot_impact_particles.c)
and the [actor calculation](../../../src/game/actors/actor_movement_combat_and_animation.c)
that uses only the change in height. The
[actor collision search](../../../src/game/collision/actor_triangle_push_and_ledge.s)
can reuse the scratch values on each triangle. An early
rejection need not replace the previous plane.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC210` | `gTrianglePlaneX` | X component of the cross product of the two triangle edges. |
| `D_800CC214` | `gTrianglePlaneY` | Y component. The height calculation explicitly tests this for zero. |
| `D_800CC218` | `gTrianglePlaneZ` | Z component. |
| `D_800CC21C` | `gTrianglePlaneDot` | Dot product of the unnormalized normal with vertex zero. |
