# Area attacks and hit rules

[Names and their evidence](README.md)

These US names await review.

[The actor array](../../../include/globals.h) has 26 elements.
The regular [draw loop](../../../src/game/actors/actor_draw_and_pose.c) stops
before slot 25. In
[actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c), `area_attack_apply`
resets this last actor, fills its fields, temporarily uses index
25 and then restores the previous index. `actor_take_hit` uses the
same actor as the source of an individual hit.

For each field alias subtract 0x800D121C and compare the result with
[Actor](../../../include/types.h). With a stride of 0x32C, slot 25
is exactly 0x800CC2D0 + 25 × 0x32C. The hit test numbers targets
from one. The hit mask uses bit (target number minus one).

## Actor slots and attack fields

See the [24-actor count](../../../src/game/actors/flying_carrier.c).
For the ray origin, compare the stack point passed by
[gunfire_and_explosion_effects.c](../../../src/game/weapons/gunfire_and_explosion_effects.c) with the
`Vec3f` read through the actor field in `actor_test_attack`.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC5FC` | `gActorsAfterFirst` | Starts one stride after actor zero and spans 24 records. The Haunted House count checks all of them. |
| `D_800D121C` | `gAreaAttackActor` | Slot 25. Its address is both the end of ordinary iteration and the source for an area attack. |
| `D_800D1230` | `gAreaAttackX` | X position at offset 0x14. |
| `D_800D1234` | `gAreaAttackY` | Y position at offset 0x18. |
| `D_800D1238` | `gAreaAttackZ` | Z position at offset 0x1C. |
| `D_800D1292` | `gAreaAttackMoveAngle` | Movement angle at 0x76. Both attack entry points set it. |
| `D_800D1296` | `gAreaAttackFacingAngle` | Facing at 0x7A. The individual hit path copies the movement angle here too. |
| `D_800D12EC` | `gAreaAttackMoveIndexPlusOne` | Offset 0xD0. The low byte of the attack argument plus one selects the move. |
| `D_800D1330` | `gAreaAttackTimeLeft` | Offset 0x114. The area path sets the move timer to 100. |
| `D_800D1340` | `gAreaAttackOwner` | Offset 0x124. Owner index plus one. An index of -1 clears it. |
| `D_800D1359` | `gAreaAttackCarrier` | Offset 0x13D. With move trait 0x2000 the ray test compares the target number to this byte. |
| `D_800D1368` | `gAreaAttackXZScale` | Horizontal scale at 0x14C, initialized to 0.5. |
| `D_800D136C` | `gAreaAttackYScale` | Vertical scale at 0x150, also 0.5. |
| `D_800D1510` | `gAreaAttackRayOrigin` | Offset 0x2F4. This use of the attachedEffects slot supplies the optional starting point for the obstruction ray. |

## Hit rules

The [tables](../../../src/game/data/game_data_8009A220.c)
supply the rule and reaction records. The high bit of a rule's
action reverses the ID test. Actions 5, 6 and 7 form a base at
the chosen reaction minus the incoming move index. Applying
the same index in `actor_apply_hit` selects that reaction.
The original move still supplies traits, sound and other inputs.
The flag mask applied to the reaction controls the health loss.
Counting by pointer and length gives 156 rule visits over 155
distinct records. Sets 24 and 25 both include record 84.
Records 71 and 85 are outside the counted ranges. The final
rule in set 7 has action 0x83. After the earlier tests fail,
a move ID other than 255 is handled without applying a hit.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009A42C` | `gActorHitRules` | Contiguous run of 157 four-byte entries. Set pointers can start inside this run. |
| `D_80086AA0` | `gActorHitRuleSets` | Pointers selected by the low seven bits of the receiving actor's hitRuleSet. |
| `D_8009A6A0` | `gActorHitRuleCounts` | The 56 byte counts bound the loop for the corresponding pointers. |
| `D_8009A6D8` | `gHitReactionMoves` | Twenty alternate moves. The death action uses the same records for vertical velocity, forward velocity and gravity. |

## Carry setup

The index starts at zero. Model 0x57 sets it to 1 and carrier
model 0x9B then selects 2. Carried models 0x5E, 0x3C and 0x89
select 3, 4 and 5 after the carrier test.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800860C0` | `gCarrierAnimations` | Selected by the model checks in actor_attach_to_carrier and passed to actor_play_animation on the carrier. |
| `D_800860CC` | `gCarrierAnimationSpeeds` | Second parallel array. Its six floats supply the speed argument of the same call. |
| `D_800860E4` | `gCarriedActionKinds` | Used to select an action on the carried actor. Entry 2 uses 0x39 and the rest use 0xD. |
