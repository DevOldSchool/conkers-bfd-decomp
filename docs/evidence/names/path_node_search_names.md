# Path node searches and height groups

[Names and their evidence](README.md)

These US names await review.

See the [node loader and searches](../../../src/game/levels/path_node_search.c),
[distance and crossing checks](../../../src/game/levels/path_racing_and_bots.c) and
[actor queries](../../../src/game/events/event_actor.c).

## Reading the node graph

The caller in `level_start.c` passes `gLevel`. The first header
halfword is the node count. The [navigation variants](../data-layout/us_navigation_variants.md)
document the independent check for readers of the second halfword.
The stored field name in the asset format stays the same.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087294` | `gPathNodeHeaderHalfword` | The loader copies the second signed halfword of the bank 0x19 record. There is no known US reader or established meaning for its value. |
| `func_15085BE8` | `path_nodes_build_height_groups` | Collects Y extrema for six group IDs. Returns one when adjacent occupied groups overlap in height. |
| `D_800D2358` | `gPathHeightGroupCount` | Number of groups with at least one point. |
| `D_800D237C` | `gPathHeightGroups` | IDs in ascending group order, skipping empty groups. |
| `D_800D2360` | `gPathHeightLimits` | First of the float boundaries. Each is halfway between the lower group's maximum Y and the next group's minimum Y. The scan ends with 100000. |
| `func_15085DA8` | `path_nodes_group_at_height` | Scans past each limit less than or equal to Y, then returns the corresponding group ID. |

## Finding a step

`Actor.pathNodeHints` keeps two indices with different uses. Event
command 0x5D writes the node to avoid at +0x212. The [actor script](../../../src/game/actors/actor_script_commands.c)
passes it with count one unless it is 0xFF. Query 0xCA reuses the
nearest node at +0x213 when the actor has no current node.

The reported distance does not include the 5000 avoidance cost.
For a single edge the step is already the goal, so the remaining
distance is zero. With a longer route, `path_node_find_zone` checks
for zones of type 0xB. The backtrack in `func_15086364` can measure directly across
consecutive points with zones.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15085DF8` | `path_nodes_find_nearest` | Filters by type and group, allowing -1 for either. Type zero also rejects a crossing on the way to the point. Returns 0xFF on failure. |
| `D_8008729C` | `gPathNodeSearchHint` | Event query 0xCA provides its previous node. A qualifying hint supplies an initial squared distance bound with 10 added. The search consumes it and still scans for the result. |
| `D_800D2354` | `gPathSearchDistance` | The nearest search stores the square root of its best squared distance. Route search resets this to zero and sums geometric distances from the first step toward the goal. The actor copies it into goalPathDistance. |
