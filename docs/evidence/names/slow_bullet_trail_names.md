# Slow bullets and their cutscene trail

[Names and their evidence](README.md)

These US names await review.

Compare the [two bullet constructors](../../../src/game/weapons/slow_bullet.c)
and their [model update slots](../../../src/game/effects/model_effects.c).
Both request model 0x2F and 0xB4 bytes of additional storage.
The free shot copies the full 0xB4-byte state and the tracked
one copies a 0x14-byte prefix.

## Bullet motion

[Tracing](../../../src/game/weapons/bullet_trace.c) supplies a ShotPath
and a lifetime. Each tick uses the smaller of that lifetime
and the frame step for movement. The actor ray uses the distance
for this step. A hit type of at least two triggers damage and
ends the shot. Position still advances. The normal expiry path
uses the new position for the optional flash.

Flag 1 enables the flash. A path longer than 150 also sets it.
Flag 2 enables the actor check. The sound follows the current
position before movement.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F78B4` | `slow_bullet_update` | Model update 19 takes a step limited by the remaining flight time, checks for actor hits and samples trail points every 70 units. |
| `func_150F7F8C` | `slow_bullet_create_impact_flash` | At a hit or the end of flight this starts an expanding model for 9 to 12 ticks and adds a muzzle flash light. |

## Trail beams

Both branches send update 0x24 and vertex callback 0x21 to
[the beam constructor](../../../src/game/effects/quad_and_beam_effects.c).
The 0x2C-byte payload starts at 0x110. Its first six floats
give the two axes. The next five are time left, phase, angular
step, base size and amplitude. Size uses the old phase.
Alpha likewise uses the old remaining time before decrement.

For free flight, distance divided by 70 must exceed one
to enter the loop. Each emission spends 70 units and the
corresponding time at the supplied inverse speed. Failed
allocations still advance the sample point.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F7E20` | `slow_bullet_trail_update` | Beam update 36 sets alpha from time remaining and oscillates both dimensions together. Returns zero once the remaining time is negative. |
| `func_150F7F58` | `slow_bullet_trail_build_vertices` | Vertex callback 33 sends both perpendicular vectors at the start of the payload to beam_effect_build_axis_vertices. |

## Cutscene track

[Playback case 10](../../../src/game/cutscenes/cutscene_events.c)
passes the track position and the time delta. The model
reads the current track values each tick. A segment must
exceed 20 units for a beam. The interval per point is the
accumulated time divided by the segment length in steps
of 20. Both paths subtract the age at the sample from 27.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F802C` | `cutscene_create_slow_bullet` | Case 10 stores a pointer to track XYZ and its three angles. Requests effect model 0x2F with update 20. |
| `func_150F81BC` | `cutscene_slow_bullet_update` | Copies position and rotation from the track and places the same texture 0x7A beams every 20 units of the segment. |
