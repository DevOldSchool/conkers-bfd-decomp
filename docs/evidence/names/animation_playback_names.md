# Animation playback and stored frames

[Names and their evidence](README.md)

These US names await review.

The [actor](../../../include/types.h) points to an `AnimationPlayback`
at offset 0x2D0. An [attached model](../../../include/game_objects.h)
starts with the same 0x3E0 bytes. The [attached model update](../../../src/game/models/attached_models.c)
passes that address to the frame reader and the pose builder. The
[actor path](../../../src/game/actors/actor_draw_and_pose.c) passes the actor and the
reader takes the pointer from it.

## The playback record

[Starting a clip](../../../src/game/actors/actor_movement_combat_and_animation.c) uses the directory entry
at the selected route's descriptor index and the one after it. The
first gives the descriptor ROM address and size. The second starts the
stored frames. A zero frame ROM value marks a reset playback record.
For a clip with zero stride the loader stores 1. The reader tests the
stride before using this word as a ROM address.

[Advancing the time](../../../src/game/animation/animation_step.c) looks at the same
words through `AnimationPlaybackPrefix`. The callback index at route
offset 2 selects an entry of [gAnimationEndCallbacks](../../../src/game/animation/actor_animation_events.c).
Playback calls this entry when time reaches the last frame. Comparing
the frame ROM word before and after the call detects a change of clip.
The two views still declare the callback's argument differently. The
call passes the new time.

| Offset | Field | Evidence |
| --- | --- | --- |
| 0x00 | End callback | Set from the route, then called when playback crosses the last frame |
| 0x10, 0x14 | Speed | One step adds speed times the time step. Saving a blend copies the speed |
| 0x18, 0x1C | Duration | Starts at descriptor byte 3. A value of 255 selects overrides for certain models |
| 0x20, 0x24 | Loop start | Added to the time left over on a forward wrap and used as the lower bound in reverse |
| 0x28, 0x2C | Frame ROM | The reader adds the stored frame index times the stride |
| 0x30, 0x34 | Frame data | The aligned read destination plus the byte displacement of the requested frame |
| 0x38, 0x39 | Next frame offset | The reader writes a stride or the distance to a separate read of frame zero |

## The two tracks

Saving for a blend copies the current time, speed, loop start, duration,
next frame offset, frame ROM and 0x1D0 descriptor bytes to the previous
track. It leaves the frame data addresses alone. The reader refreshes
these for both tracks when the old animation still has positive weight.

The [pose builder](../../../src/game/animation/animation_joint_matrices.s) uses the descriptor
at 0x40 and the previous one at 0x210. It loads signed root bases at
descriptor bytes 0, 2 and 4. Byte 1 includes the extra slot. The two
nibbles at byte 6 give root X and Y bit widths. The low nibble at byte
7 gives the Z width and the high bits select options. The loader takes
the turn from byte 11 when bit 0x20 is set. The reader and the unpacker
add one to byte 8 to obtain the interval between stored frames.
