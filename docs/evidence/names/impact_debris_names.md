# Actor impact slots and splitting model debris

[Names and their evidence](README.md)

These US names await review.

[The impact table](../../../src/game/animation/actor_animation_events.c) takes
the attacker, target and action pointer in that order.
[actor_apply_hit and actor_receive_attack](../../../src/game/actors/actor_movement_combat_and_animation.c)
index it by the move handler. Three empty functions have
distinct slots and addresses. The last entries include the
[death and rumble callbacks](../../../src/game/effects/actors/actor_impact_effects.c).

## Actor impact table

The [actor layout](../../../include/types.h) places gravity
at 0x24 and the hit rule set at 0x239. The cutscene control
for value 0x49 in [cutscene_events.c](../../../src/game/cutscenes/cutscene_events.c)
writes the three words starting at 0x2E4 by index. The slot 6
name refers to index 1 only. These words serve different roles
for different actors.

The debris callback reads the three coordinates stored by
actor_test_attack before actor_receive_attack. The existing
exception for X and Z with attack trait 0x80 still applies.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15074BD8` | `actor_impact_noop_0` | Empty function at index zero. |
| `func_15074BEC` | `actor_impact_noop_1` | Empty function at index one. |
| `func_15074C00` | `actor_impact_rule_5_debris` | Slot 3. Tests the low seven bits of the target's hitRuleSet for 5 and requests debris model 22. |
| `func_15074DEC` | `actor_impact_set_attacker_word_1` | Slot 6 sets the second of the attacker's three script words to 1. |
| `func_151949E0` | `actor_impact_noop_16` | Empty function at index 16. |
| `func_150750A4` | `actor_impact_set_gravity_5` | Slot 29 stores 5.0 at float index 9 of the first argument, the attacker's gravity at 0x24. |
| `func_15195698` | `actor_impact_burst_dead_player` | Slot 34 splits the target, hides the body and calls player_die with cause 6 for a player at zero health. Separately clears the attacker's health for model 0x47. |
| `func_15195738` | `actor_impact_rumble_view_0` | Slot 36 requests 20 to 30 ticks of strength 8 and view mask 1. |

## Model debris

Both [packets](../../../src/game/levels/bronto_cavern_and_impact_debris.c) pass the address
of the count field and a separate four-halfword angle array.
The [emitter](../../../src/game/effects/particle_spread_and_emission.c) selects update 13
and the requested ground slot when the random fraction is below
the threshold. Otherwise it selects update 8 with no ground slot.

The first generation copies one float of 0.65 after the model.
On a split, the next generation uses the same model number and
a size based on the current XZ scale. These two children have
ground chance 1, callback 10 and no extra payload. The
[ground table](../../../src/game/effects/model_effects.c) sends them
directly to the bounce test.

Slot 13 is independent. The [fragment switch](../../../src/game/effects/blood.c)
uses this ground callback for Rockman, Rockman with bow tie
and Rockwoman. The model burst requests five to nine pieces.
The local bursts declare their scale pointers as s32 pointers.
Each producer stores the address of a float. The emission loop
loads a float through that address, which is aligned in both
records. The declarations remain as found.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C04C0` | `impact_create_splitting_debris` | Passes a single model and unit scale with an initial count of 9 to 13, contact chance 0.752 and ground callback 14. |
| `D_800A0108` | `gImpactDebrisScale` | The initial scale multiplier. The size base and range are separate fields. |
| `func_15150400` | `model_effect_emit_with_ground` | Selects between ground testing and free motion. Supports an optional payload and separate yaw and pitch ranges. |
| `func_150C0648` | `impact_debris_split_or_bounce` | Ground slot 14 tests the float payload for a split. Either emits two more pieces and sprites or calls model_effect_bounce_until_slow. |
| `D_800A010C` | `gSplitDebrisScale` | Unit multiplier for the pair of child models. |
| `func_150C01DC` | `rock_fragment_break_on_ground` | Ground slot 13 for the rock profile emits model 5 and a sprite burst, then returns zero. |
| `D_800A0100` | `gRockFragmentChipModel` | The one-entry list of additional models for ground slot 13. |
| `D_800A0104` | `gRockFragmentChipScale` | Unit multiplier for that list. |

## Paired emitters

Effect 1 in [event creation](../../../src/game/events/event_effect.c)
and case 1 in [cutscene playback](../../../src/game/cutscenes/cutscene_events.c)
supply a duration. Its low halfword goes to the lifetime argument
of [particle_emitter_create](../../../src/game/effects/particles/particle_emitters_and_sprites.c).
The source gives no specific name for the scene feature.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BEF7C` | `particle_emitter_create_mirrored_z_pair` | Creates a matching pair at X 8155 and Y 37. Z starts at 380 and changes sign before the second call. |
