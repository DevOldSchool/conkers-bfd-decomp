# Ledges and collision layers

[Names and their evidence](README.md)

These US names await review.

In [collision_queries_and_triggers.c](../../../src/game/collision/collision_queries_and_triggers.c),
`actor_collide_with_triangles` clears the two ledge heights, checks
enabled layers 3 down to 0 for pushes and optionally checks 0 to 2
for ledges. It restores layer zero and the extra push switch. The
[collision search](../../../src/game/collision/actor_triangle_push_and_ledge.s) documents the
registers at the tests and stores.

## Collision passes

See the [layer flags](../../../src/game/collision/ground_queries_and_spatial_tree.c),
[tree setup](../../../src/game/levels/level_model_and_collision.c) and
[camera pass](../../../src/game/camera/camera_obstacle_scan.c). The camera can
temporarily switch off layers 1 and 2 and change the three
control bytes. For the extra push test, the value in $f4 comes
from the edge calculation. The reason for the threshold remains
unclear. The minimum Y name records a store. It need not imply
that every triangle search uses that bound.
For a check on the actor box, use model 0x25 above ground,
draw type zero and a height of 100. With interaction state
0x2C, 0x2D or 0x2E the instructions read a word at frame offset
0x20 without first storing the actor index there. With three
players, a prior word of 2 gives height 100 and center offset 50.
A prior word of 3 gives height 50 and center offset 75. Ordinary
state 1 uses the computed index. These are controlled inputs
to the US routine, with the size lookup held fixed. They do
not show which combinations occur in a playthrough.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80089120` | `gCollisionLayerEnabled` | Four bytes initialized to one. The triangle and ray searches check the byte for the selected layer. |
| `D_80089123` | `gCollisionLastLayerEnabled` | The last byte of the same array. The descending loop starts here with layer 3. |
| `D_800DBE62` | `gCollisionTreesReady` | Cleared on level load and set after building the collision trees and loading visibility. |
| `D_800DBE74` | `gCollisionQueryMinY` | The level ground search stores its minimum Y here alongside the three query coordinates. |
| `D_800CBDD8` | `gActorCollisionHeight` | Height for the actor triangle test. Can include the vertical distance moved during the update. |
| `D_800CBDDC` | `gActorCollisionCenterY` | Vertical offset of the box center above the actor position. Often half the height but can be zero or shifted up. |
| `D_800CBDD2` | `gCollisionBlockAllSlopes` | A nonzero switch skips the test that discards non-solid triangles with normalized Y at least 0.5. |
| `D_800CBDD3` | `gCollisionExtraPushTest` | Allows the extra comparison against 0.8 to send a candidate to the plane push. |
| `D_800CBDD4` | `gCollisionSkipMoveLimit` | When set, bypasses the 60-unit movement limit. |

## Placed objects

The [object search](../../../src/game/rendering/view_box_and_visibility.s) spans
heights from -10000 to 20000 in this entry point. The skip
argument is zero or an object index plus one. Check the two
halfword stores in the list builder. The first list takes
objects with both kind bits clear. The list spacing does not
establish that the routine enforces a limit of 40.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15045714` | `collision_list_objects_at_point` | Selects layer 2 and passes X and Z to 0x150A6500 with a skip value. Stores the returned first count and forwards storage for the second count. |
| `D_800D37E0` | `gCollisionFirstObjectList` | Halfword object indices for the first list. The second list starts 40 halfwords later. |
| `D_800D3830` | `gCollisionSecondObjectList` | The list selected by kind bit 0x40. Also passed to the vertex builder and surface query. |

## Ledge results

After testing the heights, the
[player](../../../src/game/players/player_movement_and_slopes.c) takes the stored X
and Z and uses the edge height minus 25. The two possible
angles are in degrees before conversion.

At 0x150AC964 the search computes a possible object number in
$t2. Immediately before the halfword store it replaces $t2
with 1. Compare the [object contact](../../../src/game/actors/actor_and_player_updates.c)
and [hanging actor](../../../src/game/placed_objects/placed_object_update_and_draw.c) reads.
This store cannot distinguish the placed objects.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CBDF4` | `gLedgeAheadY` | Height of the forward edge, or the initial -32768. |
| `D_800CBD94` | `gLedgeAheadAngle` | The forward adjustment. The player adds it to yaw and subtracts 90 degrees. |
| `D_800CBDF8` | `gLedgeBehindY` | Height tested next, also initialized to -32768. |
| `D_800CBD98` | `gLedgeBehindAngle` | The rear adjustment. The player adds it to yaw and adds 90 degrees. |
| `D_800CBDFC` | `gLedgeHangX` | Player X when the ledge is taken. |
| `D_800CBD90` | `gLedgeHangZ` | Player Z when the ledge is taken. |
| `D_800CBDA0` | `gActorLedgeContacts` | One halfword per actor. The search writes a flag, but two C readers treat nonzero as an object number. |
