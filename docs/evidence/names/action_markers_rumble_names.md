# Actor action markers and rumble distance

[Names and their evidence](README.md)

These US names await review.

The [marker](../../../src/game/ui/action_markers.c) is effect type 0x50. It stores a countdown at 0x0E, actor index at 0x10 and state at 0x11. Both draw states 1 and 3 use the phase byte to bob above the actor. State 2 removes the light and waits for availableAction to clear. Compare [actor event 28](../../../src/game/animation/actor_animation_events.c) with the [cutscene skip path](../../../src/game/cutscenes/cutscene_events.c).

[explosion_rumble_create](../../../src/game/weapons/gunfire_and_explosion_effects.c) constructs one payload per view. The [rumble update](../../../src/game/system/rumble_effects.c) measures distance from that view's camera, writes strength 8 inside the full range and 0 past the falloff. In between it applies the supplied slope. The previous level at 0x16 avoids repeating an unchanged request. The [arc chain dispatcher](../../../src/game/effects/beams/electric_arcs.c) uses an independent event table.

## Action markers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15155F3C` | `action_marker_actor_event` | Actor event 28 finds the current actor's marker. It returns state 2 to idle and advances state 3 to the waiting state. |
| `func_15155F90` | `action_marker_on_cutscene_skip` | The cutscene skip path selects actor 0 before calling this helper. It changes the explicitly shown state 3 into state 1, which also checks the available action. |

## Rumble and arc events

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D8BE0` | `rumble_effect_update_from_position` | Rumble update slot 0 passes the 28-byte payload immediately after the effect to rumble_effect_update_distance. |
| `D_800AB300` | `gRumbleEffectTypes` | rumble_effect_send_event passes this single-entry list containing type 0x3F to effect_send_event. |
| `func_150B6450` | `electric_arc_chain_destroy_on_4a` | Event slot 1 of the electric arc chain destroys the effect when the event is 0x4A. |
