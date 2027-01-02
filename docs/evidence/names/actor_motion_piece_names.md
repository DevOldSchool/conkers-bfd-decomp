# Joint spray correction, actor velocity and animated fragments

[Names and their evidence](README.md)

These US names await review.

The previous joint name at 0x151937F4 conflated the callback
set with the joint number. The [actor callback table](../../../src/game/animation/actor_animation_events.c)
selects the joint ten burst at index 53 and the spray at index
54. The script subcommand at 0x78/4 in
[game_C4DC0](../../../src/game/events/event_actor.c) invokes both.

## Joint selection

The [caller](../../../src/game/effects/actors/joint_pieces_and_blood_spray.c) passes the
address of the first byte. [blood_spray_create](../../../src/game/effects/blood.c)
copies 0x3C bytes to effect offset 0x18. The update indexes
joint matrices with the byte at 0x20. The free dispatchers index
by the byte at 0x50. On its first visible tick, the joint zero
spray transforms points (-28, 6, 1) and (-58, -3, -31).
It selects update and emit slots 3 and uses a 750-tick timer.
The timer must go below zero for timeout.

Both the moving spray and the joint ten burst create model 0xA0
with animation set 0x13. The [burst emitter](../../../src/game/effects/particle_spread_and_emission.c)
uses an inclusive count range of 8 to 15 objects. The spherical
vector supplies the linear velocity and the other three random
components supply spin. Compare [movement and matrix update](../../../src/game/effects/model_animation_effects.c)
at payload offsets 0x10 and 0x1C. Both callers' motion prefixes
occupy 0x34 bytes. The existing constructor copies 0x38. The
trailing word stays unresolved and both copy lengths are preserved.

| Was | Name | Evidence |
| --- | --- | --- |
| `actor_create_joint_4_blood_spray` | `actor_create_joint_0_blood_spray` | The constructor passes joint byte 0 at packet offset 8. Offset 0x38 selects free callback set 4. |
| `actor_callback_joint_4_blood_spray` | `actor_callback_joint_0_blood_spray` | Actor callback 54 passes gActorCurrent to the joint zero constructor. |

## Attached velocity

[Type 0x32](../../../src/game/effects/flat_quad_and_actor_velocity.c) stores the
vector at 0x38. The lookup returns status separately and
leaves the output untouched on failure. The moving spray
compares the vector length with 8.1 and also checks that the
owner is out of water. The [dispatch tables](../../../src/game/effects/effect_dispatch_and_lifetime.c)
also call the frame reset independently of per-object update.
The roles of the two reset words remain open.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515C0F8` | `actor_get_reverse_velocity` | Finds attachment kind 0x16 and returns a pointer to the previous position minus the current position per unit time. |
| `func_1515C158` | `actor_velocity_effect_reset_frame` | Frame hook 1 walks both type 0x32 lists and resets two trailing words to their creation values, zero and minus one. |
| `func_151787A4` | `effect_frame_noop` | Frame hook 2 is an empty function. Its address is still present in the three-entry dispatch table. |
