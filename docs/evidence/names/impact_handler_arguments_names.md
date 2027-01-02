# Impact callbacks and their actor views

[Names and their evidence](README.md)

These US names await review.

[actor_apply_hit](../../../src/game/actors/actor_movement_combat_and_animation.c) passes the attacker,
victim and address of its action byte to the selected handler.
`actor_receive_attack` uses the same actor order and supplies a local
output buffer. [gActorImpactCallbacks](../../../src/game/animation/actor_animation_events.c)
holds 37 entries. Handler 30 passes the third argument on to the bite
effect and writes 0x27 through it when it kills the victim. Most
handlers ignore that argument.

The callback views share offsets with [Actor](../../../include/types.h).

- Handlers 9 and 12 test the word at zero for interaction state 1 and
  set immunity at 0x125 on both actors. Handler 15 does the same through
  the shared type.
- [Blood and fire effects](../../../src/game/effects/actors/actor_impact_effects.c) select the
  model by the byte at 0x04. The wound spray handlers use the victim,
  choosing the small spray in slot 33 and the regular one in slot 28.
- The explosion in slot 24 and [white sparks](../../../src/game/zones/impact_sparks_and_damage_stages.c)
  in slot 25 take the victim's coordinates at 0x14, 0x18 and 0x1C and
  add 50 to its height.
