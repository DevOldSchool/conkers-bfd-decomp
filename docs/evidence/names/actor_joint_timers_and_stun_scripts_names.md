# Timed actor joint motion and stun scripts

[Names and their evidence](README.md)

These US names await review.

The shared [Actor](../../../include/types.h) and two local views use the
same byte offsets. The reads connect each command to what it controls.
The names describe the slots in the command stream. Which physical joint
moves depends on the model.

## Joint fields

[The caller](../../../src/game/animation/actor_joint_commands.c) passes two joint selectors to
actor_append_model_joint_angles. A selector of 0xFF skips that joint.
The local JointAngleActor reads both groups directly. The signedness of
some members differs between the two views. This change keeps both layouts
and the existing declarations.

| Actor offset | Shared member | Read or write |
| --- | --- | --- |
| 0x1FE | firstJointAmount | Scales the first angle. The update clamps the sum of amount and step to 0 through 255. |
| 0x1FF | firstJointMode | Zero closes the range, two opens it and three runs the timed motion. [Lip sync](../../../src/game/animation/lip_sync.c) also drives it. |
| 0x200 | firstJointTicks | In mode three a count below the frame step clears both the count and the mode. Equality instead leaves mode three with zero ticks. |
| 0x201 | firstJointRange | [Cutscene command 0x17](../../../src/game/cutscenes/cutscene_events.c) sets the range. A zero range selects the default scale. |
| 0x202, 0x203 | firstJointSpreadAndStep | The local view reads the spread for the second component and the step to advance the first joint. The shared view keeps the pair together. |
| 0x204 | secondJointAmount | Signed halfword scaled for the second joint. |
| 0x206 | secondJointMode | Cutscene command 0x16 sets this independently of the first joint. |
| 0x207 | secondJointTicks | The second joint has its own countdown in mode three. |
| 0x208 | secondJointRange | Command 0x16 also sets this signed range. Its sign controls direction. |
| 0x209 | secondJointStep | Added to the second amount. The writer changes its sign during motion. |

## Stun recovery

In [the stun update](../../../src/game/actors/actor_movement_combat_and_animation.c) a nonzero
`stunEndScriptKey` at +0x238 is copied into `pendingStunScriptKey` at
+0x23A. The US load and store are at 0x1505883C and 0x1505884C.
At 0x15056B20 actor_run_script_movement checks the pending key, looks up
a command with selector 4, clears the script timer and consumes the key.
The command that replaces an actor's script also clears the pending key.

## Entry points

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150730A4` | `actor_event_time_first_joint` | The [event handler](../../../src/game/animation/actor_animation_events.c) selects mode 3 for the first joint and stores the event parameter as its tick count. The [command writer](../../../src/game/animation/model_joint_offsets.c) decrements that count only in mode 3. |
| `func_150764C8` | `actor_script_set_stun_end_key` | The [script command](../../../src/game/actors/actor_script_commands.c) copies its first argument to Actor +0x238. [Event command 0x83](../../../src/game/events/event_actor.c) writes the same byte. The stun update reads it when the stun count reaches zero. |
