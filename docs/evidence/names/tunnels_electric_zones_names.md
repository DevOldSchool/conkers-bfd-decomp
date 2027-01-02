# Tunnels switches and electric zones

[Names and their evidence](README.md)

These US names await review.

[placed_object_update_drop_and_return](../../../src/game/placed_objects/placed_object_doors_and_vertices.c) chooses the [switch callback](../../../src/game/zones/electric_danger_zones.c) for LEVEL_WMP_TUNNELS. On event 0x35, [flame_column_event](../../../src/game/effects/fire/flame_emitter_and_column.c) reads a count, a pointer to byte IDs and a source actor. On 0x38, electric_rectangle_event reads the actor directly.

[zone_create_electric_rectangle](../../../src/game/zones/zone_effect_setup.c) installs [tick 61 and event set 46](../../../src/game/effects/timed_effects.c). The payload starts at 0x28. Its zone starts disabled and its timer starts at -1. Event 0x38 stores the actor at 0x98 and sets 300 ticks when the zone is disabled. The next update enables the zone. Each burst matches [ElectricArcChainConfig](../../../src/game/effects/beams/electric_arcs.c) with five floats for scale, width and speed, followed by spread, jitter, life, segment count and color ranges. On expiry the update sends 0x39 and 0x4B, then disables the zone on the following tick. [zone_apply_hit_6002e](../../../src/game/rendering/lights_and_zone_actions.c) converts that same actor pointer to the source index for actor_take_hit or passes -1 if absent.

## Tunnels switches

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15104A80` | `tunnels_switch_send_event` | The drop-and-return object selects this callback in Tunnels. It scans 25 contact bits for the first interacting actor and sends event 0x35 for objects F9 through F7 or 0x38 for F6. |
| `D_800A2380` | `gTunnelsFlameIdsF9` | Object 0xF9 copies these nine bytes into the ID list of its flame column event. |
| `D_800A238C` | `gTunnelsFlameIdsF8` | Object 0xF8 uses this second list of nine flame column IDs. |
| `D_800A2398` | `gTunnelsFlameIdsF7` | Object 0xF7 uses the third list. Together the three lists cover IDs 0 through 26 once. |

## Electric zones

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510550C` | `electric_arc_chain_destroy_on_4b` | Arc chain event slot 2 destroys the effect for 0x4B, which the rectangle sends when its timer crosses below zero. |
| `func_15105C24` | `electric_rectangle_find_by_zone` | Searches both groups of both timed effect types for event set 0x2E and a matching zone in the first payload word. The zone hit handler reads the source actor from the result. |
| `func_15014220` | `zone_create_red_arc_emitter` | Zone type 3 slot 18 sets flag 4 and creates a timer with tick 0x26 and event 0x24. These select red_arc_emitter_tick and red_arc_emitter_event. |
| `func_1501407C` | `zone_reset_type12_effect_3` | Slot 3 in the type 12 effect table clears a byte and returns success. The purpose of the byte is unknown. |
