# Actor model drawing and tint parameters

[Names and their evidence](README.md)

These US names await review.

[Actor rendering](../../../src/game/actors/actor_draw_and_pose.c) reads tintMode at 0xA4 before applying the tint. The three parameter bytes change roles with that mode. [Scene events](../../../src/game/cutscenes/cutscene_events.c) install a direct color and a track value pointer. The [actor event command](../../../src/game/events/event_actor.c) writes the mode, parameters and data word together.

| Mode | tintData at 0xA0 | tintParam0 | tintParam1 | tintParam2 |
| --- | --- | --- | --- | --- |
| 1 | Direct alpha below 0x100 or a pointer to a percentage | Red | Green | Blue |
| 2 and 3 | Unused by the color calculation | Black fade amount | Step | Unused |
| 4 and 5 | Packed ARGB | Cosine phase | Phase step | Pulse fade amount |
| 6 and 7 | Packed ARGB | Tint amount | Step | Unused |

A requested tint goes from mode 6 to mode 7 after a single increase, even when the amount is below 255. Repeated requests put it back in mode 6 without replacing the in-progress color. Without another request it decays in mode 7.

The visibility hook has no side effects in this build. Its distance argument comes from the loop before the camera-specific and forced visibility masks.

## Drawing setup and visibility

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80084160` | `gActorDrawSetupDL` | actor_draw_all and actor_draw_model call this list to load the modelview matrix and set lighting and geometry state. |
| `D_80084190` | `gActorDrawCleanupDL` | Both paths use this list to clear geometry flags and reset the environment and primitive colors. |
| `D_800C3E98` | `gActorModelIdentityMatrix` | The model draw path calls guMtxIdent here and loads the matrix from physical address 0xC3E98. |
| `func_1502E9FC` | `actor_visibility_distance_noop` | The empty function receives the actor and the largest absolute result from view_test_box after the per-view loop. |
