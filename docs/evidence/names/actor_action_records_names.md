# Actor actions and move reactions

[Names and their evidence](README.md)

These US names await review.

## Choosing an action

[actor_find_action_by_kind](../../../src/game/actors/actor_movement_combat_and_animation.c) walks the
model's action records in steps of 24 bytes. A record starts with its kind,
sound and frame count. Three four-byte phases follow at offset 0x0A.

In `actor_start_action_phase`, a nonzero first halfword of the phase
goes straight to `actor_play_animation` as the animation ID. Zero ends
the action. The speed byte divided by 100 sets the animation rate.
The last byte supplies the phase time with bit 0 cleared. Its low bit
also goes to `hitActionFlags`. The carrier code checks bits 0 and 1
of the last phase separately.

The [actor](../../../include/types.h) has two counters.

- At 0x10C `actionPhaseTime` starts at the phase time times 100.
  `actor_update_stunned` subtracts `gActorTimeStepPercent`. A carried
  actor can also use the value divided by 100 as a height offset.
- At 0x10F `actionFramesLeft` starts at the record's frame count in
  phase zero. Physics subtracts `gFrameSteps` unless there is a carrier.
  [actor_check_death](../../../src/game/actors/actor_death.c) checks it for zero.

## Receiving a hit

The [move](../../../include/game_objects.h) has a 0x28-byte stride in
both [tables](../../../src/game/data/game_data_8009A220.c).
`actor_apply_hit` masks the byte at 0x0F for damage and tests flags in
the same byte. Both it and `actor_start_death_action` copy the three
floats at 0x14, 0x18 and 0x1C to horizontal velocity, vertical velocity
and gravity.

A hit copies the reaction byte at 0x20 to `hitReactionParam`.
`actor_update_stunned` uses a tenth of it to approach zero speed.
[Impact handler 13](../../../src/game/animation/actor_animation_events.c) uses the same byte
as the attacker's script key. The immunity override comes from the
attacking move at 0x22. When bit 7 is set its low six bits replace
the victim's immunity count.
