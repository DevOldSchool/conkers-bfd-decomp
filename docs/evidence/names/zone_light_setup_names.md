# Zone point lights and ambient selections

[Names and their evidence](README.md)

These US names await review.

[zone_setup_light](../../../src/game/zones/zone_lights_and_ground_sprites.c) supplies the arguments in the order used by [point_light_create](../../../src/game/rendering/lights_and_zone_actions.c). The latter sets position, color, object mask, disabled flag, group and range on the new list node. light_set_ambient accepts an RGB triple when the priority meets or exceeds the current one.

zone_dispatch_action passes an Actor and a Zone to the action array. Actions 1 and 2 read the unique ID at 0x3B and a word at 0x1C in those [layouts](../../../include/types.h). Action 1 calls one of three ambient handlers for actor ID 1. Action 2 has only a partial test in the linked code. The high bound in C follows action 1 and cannot be recovered independently from that test.

## Lighting and zone actions

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515D5AC` | `point_light_create_for_zone` | zone_setup_light passes the three position coordinates and the color bytes in red, green, blue order. The wrapper forwards all ten arguments to point_light_create. |
| `func_1515FB70` | `zone_check_action_2_selection` | Action 2 tests the actor ID and the sign of the zone selection. The body has no visible action. |
