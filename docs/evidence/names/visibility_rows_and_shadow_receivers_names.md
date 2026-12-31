# Visibility rows and shadow receivers

[Names and their evidence](README.md)

These US names await review.

The [visibility loader](../../../src/game/levels/level_geometry.c) passes a stream
and its codebook to the assembly in [visibility_row_index.s](../../../src/game/rendering/visibility_row_index.s).
The stream, row starts and decode tree reappear together in
[visibility_decode_row](../../../src/game/rendering/view_box_and_visibility.s).

[Shadow projection](../../../src/game/rendering/projected_shadows.c) collects triangles
from the level and then from nearby placed objects. Both collectors
in [shadow_receivers.s](../../../src/game/rendering/shadow_receivers.s) write three 20-byte
vertex records per triangle.

The US symbol names also identify internal continuations and helpers with
private register conventions. The maintained assembly keeps its address
labels.

Tests of the US entry with an allocation stub covered 24 synthetic
prefix trees with 2 to 256 leaves. All 176 row starts and all leaf paths
agreed with independent bit counts. A second test intercepted the common
object search and checked the eight arguments on 18 calls.

## Compressed rows

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150183D0` | `visibility_index_rows` | After building the tree the routine saves the stream pointer and allocates four bytes per row. It stores the byte position and bits left before decoding the requested number of symbols. The first record is (-1, 0). |
| `func_15018500` | `visibility_build_decode_tree` | This helper gets the codebook from the outer stack frame. Each of 256 code and length pairs with a nonzero length supplies a path to a leaf. Child links are byte offsets into the six-byte nodes under gVisibilityDecodeTree. |

## View and placement tests

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A6354` | `view_test_box_current_return` | Both outcomes of view_test_box_current jump here. The last three instructions restore $f20 and $f21 and return the test result already in $v0. |
| `D_8009F6A0` | `gViewBoxExtentScale` | The current view test multiplies the box dimensions by the float 0.70710677 before subtracting those margins from the absolute transformed coordinates. |
| `func_150A6500` | `collision_list_objects_at_xz` | The [actor movement code](../../../src/game/collision/collision_queries_and_triggers.c) passes integer X and Z, a count destination and an index to skip. This entry repeats X and Z as the other ends of the ranges and supplies Y from -10000 to 20000 to the common search. |

## Projected shadows

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A5B90` | `shadow_emit_level_receivers` | The caller supplies a bitmap and an output range. The collector visits marked level triangles, checks their XZ bounds and returns the advanced vertex pointer. The caller divides the advance by 20. |
| `func_150A5E44` | `shadow_emit_placed_receivers` | The second collector visits gCollisionFirstObjectList. Its triangle words are offsets into each object's vertices. It appends the projected records in the same format. |
| `func_150A613C` | `shadow_transform_receiver_vertex` | Both collectors use this private helper for each corner. It transforms the source vertex, scales X and Y and sets the near, far and four side bits in $t3. |
