# Lift sprites, lamp motion and view timer events

[Names and their evidence](README.md)

These US names await review.

The [lamp creator and swing update](../../../src/game/effects/scenery/swinging_beam_lamp.c), [lift control](../../../src/game/levels/bronto_cavern_and_impact_debris.c) and [attachment event sender](../../../src/game/actors/actor_attachments.c) independently identify three effect paths.

## Model and sprite motion

[The event dispatcher](../../../src/game/effects/model_effects.c) and [lamp rate setter](../../../src/game/effects/scenery/swinging_beam_lamp_ramp.c) agree on the model. [The sprite helper](../../../src/game/effects/particles/lift_sprite_semicircle.c) adds the reference center at index count, separate from the emitted sprites.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B9660` | `swinging_beam_lamp_start_ramp` | Model event 0x1B selects index 0x22. After the 0x170-byte ModelEffect the timer and rates at 0x18, 0x1C and 0x20 are exactly those read by swinging_beam_lamp_swing. For five time units it adds the two rates scaled by the frame time step. |
| `func_1518CD20` | `lift_emit_semicircle_sprites` | Lift transitions pass the moving object to the emitter. It transforms 25 to 35 points on a radius-114 half circle plus the center, then scales each displacement from the center into a sprite velocity. |

## Actor view timer

[Creation, cancellation and update](../../../src/game/effects/actors/actor_view_timer.c) agree on the eight-byte block after the timed effect. The pointer and byte key precede a signed countdown at offset six. The update decrements it only while the actor has a camera.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15100180` | `actor_view_timer_send_cancel` | Attachment type 0x37 sends timed event 0x48 with the actor and its unique ID. The view timer event handler destroys the timer if either the pointer or the ID matches. |
