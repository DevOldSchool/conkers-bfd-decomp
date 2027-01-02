# Electric arc curves and owner links

[Names and their evidence](README.md)

These US names await review.

Check [the electric arc source](../../../src/game/effects/beams/electric_arcs.c)
from electric_arc_create through electric_arc_release. An
arc instance carries both a curve and the state needed to
keep its start attached.

## Curve storage

The allocation adds count curve records, count plus two
draw points and a caller-supplied tail. The position array
includes the start and the contact. Its two extra points
explain the difference in counts.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151061E0` | `electric_arc_curve_points` | Starts immediately after the 0x88-byte instance. The caller uses one 0x34-byte curve record per interior point. |
| `func_151061EC` | `electric_arc_draw_points` | Skips those records. The jitter pass fills this second array and the drawing pass reads it. |

## Tangents

The update computes a cubic Bézier position and its
derivative from the same four points. The tangent at 0x10
is the input to vector_get_perpendiculars. The jitter pass
uses the two perpendicular vectors at 0x1C and 0x28.
The timer uses a base plus a draw from zero through the
stored range, inclusive.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15106558` | `bezier_weight_derivative_0` | The derivative of the start weight is -3(1-t)². |
| `func_15106584` | `bezier_weight_derivative_1` | The derivative of the first control weight is 9t²-12t+3. |
| `func_151065BC` | `bezier_weight_derivative_2` | The derivative of the second control weight is -9t²+6t. |
| `func_151065EC` | `bezier_weight_derivative_3` | The derivative of the end weight is 3t². |

## Owner updates

When the starting point changes, either update sets the
caller's byte and straightens the curve controls. The
surface creator sets the update index to 0 and the mode to
2. The joint creator uses 1 and 3. Both event callbacks pass
the owner pointer and its key four bytes later to
[effect_follow_owner_event](../../../src/game/effects/effect_dispatch_and_lifetime.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15107924` | `electric_arc_follow_surface` | Update slot 0. Checks the actor and its key, then recomputes the point on the actor's collision surface. |
| `func_15107E48` | `electric_arc_follow_joint` | Update slot 1. Also requires joint matrices and transforms an offset from the chosen matrix. |
| `func_15107F54` | `electric_arc_joint_position` | Transforms one local offset. Both creation and the follow callback use this helper. |
| `func_151078E4` | `electric_arc_surface_event` | Event slot 2. Forwards the owner and key of the surface attachment. |
| `func_15107F98` | `electric_arc_joint_event` | Event slot 3. Uses the same event inputs on the joint attachment. |

## Release

The chain update requests four extra bytes and saves the
parent effect there. The chain starts at the end of the
0x28-byte timer. Its child pointer is eight bytes further
in. The release helper and electric_arc_chain_destroy_child
access this same slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088C18` | `gElectricArcReleaseCallbacks` | Four slots indexed by the same mode as the event table. Called before the end sprites are destroyed. |
| `func_15107604` | `electric_arc_clear_chain_child` | Only release slot 1 is populated. It follows the saved parent pointer, clears the chain's child at 0x30 and returns the saved link. |
