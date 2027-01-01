# Animation playback and visible actor pass

[Names and their evidence](README.md)

These US names await review.

[The playback functions](../../../src/game/animation/animation_step.c) accept either the actor's animation or the playback state at the front of an attached model. The [shared layout](../../../include/types.h) explains the fields at 0x04, 0x08, 0x10, 0x18, 0x3A and 0x3C. No change to either layout is needed.

## Playback

[Attached models](../../../src/game/models/attached_models.c) pass the frame time step with no actor. For an actor, [draw preparation](../../../src/game/actors/actor_draw_and_pose.c) uses its time scale and the selected cutscene event gate. The word at 0x28 gates playback and is compared before and after the end callback. It is separate from the animation ID and stop bit at 0x04.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507BDB0` | `animation_advance` | Scales the time step by playback speed. Forward playback can invoke the end callback, wrap or stop on the last frame. Reverse playback wraps below the start. The blend countdown decreases by blendStep times gFrameTicks. |
| `func_1507C22C` | `actors_advance_visible_animations` | The unpaused draw preparation path calls this for slot zero after attachments. It checks 25 actor slots, interaction state, task bit 0x200, cutscene control, animation presence and visibility before advancing each eligible entry. |
