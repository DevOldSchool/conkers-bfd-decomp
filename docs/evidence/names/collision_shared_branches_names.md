# Collision branch targets

[Names and their evidence](README.md)

These US names await review.

Both targets are reached by branches and jumps without a link.
Neither is a separately callable function. Each remains inside
the original retained span as a `type:label` symbol. The two C
declarations keep their previous types. They have no C calls.
The maintained assembly keeps its address labels.

## Branch targets inside existing spans

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A3BAC` | `collision_check_triangle_bounds` | The [triangle loop](../../../src/game/collision/collision_surfaces.s) uses the current index and bounds base already in registers. It tests X and Z with a two-unit margin. Three other paths jump directly to these checks. |
| `func_150AC2D8` | `ledge_restore_search_frame` | The [shared exit](../../../src/game/collision/actor_triangle_push_and_ledge.s) restores the saved integer and floating-point registers and releases the search frame. Both the main search and the short result path jump here. |
