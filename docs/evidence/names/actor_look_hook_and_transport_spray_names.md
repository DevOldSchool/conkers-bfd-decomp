# Actor look hook and transport spray

[Names and their evidence](README.md)

These US names await review.

[Actor look selection](../../../src/game/actors/actor_look_targets.c) and [transport spray](../../../src/game/effects/liquids/transport_spray.c) use separate actor inputs. The first passes on an index. The second uses a player as the source of the water height.

## Actor look selection

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507E9E8` | `actor_look_target_index_noop` | For a selected actor the caller subtracts one from the candidate result. For a selected level point it subtracts one from the nonzero index carried by the point. Both paths pass the owner and this index to the empty hook. |

## Water spray

The 248-unit draw splits at 122 and 185. The rear edge is 31.5 units behind the center and spans 61 units on either side. The side edges are 61 units from the center, with a signed quarter turn applied to the rear heading.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B0A60` | `transport_spray_sample_edge` | The caller forms a forward vector from the owner's yaw and rotates it for the side vector. This helper chooses a point on the 122-unit rear edge or one of the two 63-unit sides. It writes player water height and sends the outward angle back for the velocity calculation. |
