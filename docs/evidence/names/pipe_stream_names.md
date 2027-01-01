# Pipe stream trails and their cutscene presets

[Names and their evidence](README.md)

These US names await review.

The [pipe explosion](../../../src/game/effects/pipeexplode.c) and
[cutscene effect 8](../../../src/game/cutscenes/cutscene_events.c) both reach
[the stream constructor](../../../src/game/effects/liquids/pipe_stream.c).
The [cutscene preset](../../../src/game/effects/arc_stream_light_and_shot_effects.c) with index 0
reproduces the second pipe's origin (1005, 351, -1706) and facing
234. Its two horizontal factors use cosine at 234 and at 234 minus
64. The start is 150 units back from the pipe.

The name covers the stream effect. The code also emits smaller
trails from the same position. It does not identify the material.

## Stream control

The first 0x40 bytes are a shared [parameter block](../../../include/game_effects.h).
The constructor appends the starting speed scale, point accumulator,
texture coordinate, target scale, phase and child accumulator. It
copies this block only after the allocation succeeds. For drawing,
trail flag 2 connects the newest point back to the origin. Clearing
it lets the strip run out from its newest remaining point.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B3F5C` | `pipe_stream_create` | Creates a trail with point stride 0x24, payload size 0x58, callback set 9 and update and draw indices 7. Starts dynamic sound 0x221 on success. |
| `func_150B648C` | `cutscene_create_pipe_stream` | Called with the record byte for effect 8. Builds the same direction, origin and parameters as pipe_explosion_create for pipe 1 when the byte is zero. |
| `func_150B3DD0` | `pipe_stream_stop_all` | Native effect 4, case 8. Broadcasts trail event 5 followed by timed event 0x18 for IDs 0, 2, 4, 1, 3 and 5. The pipe explosion uses these pairs with event 0x17. |
| `func_150B538C` | `pipe_stream_event` | Trail event callback 9. Stops emission on event 5 regardless of the message. |
| `func_150B5060` | `pipe_stream_stop_emission` | Clears updateCallback2 and the origin flag. Sets bit 0 of the payload flags so the first update can finish when fewer than two points remain. |
| `func_150B3E74` | `pipe_stream_free_later` | Stops sound 0x221 at the integer trail position with a range of 4000 before calling trail_effect_free_later. |
| `func_150B3EE8` | `pipe_stream_free` | Same position and sound arguments before trail_effect_free. |

## Point ring

[The trail tables](../../../src/game/effects/trails/trail_effects.c) use slot 7 for
the two updates and drawing and slot 9 for both releases and the
event. The half width scales the cross product after normalization.
The byte at 0x20 of each point feeds the S coordinate shifted by 6.
The halfword at 0x1C supplies opacity, multiplied by the stream alpha
and shifted right by 8. Bits 1 and 2 of the payload flags choose
independent fades from the oldest and newest ends.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B40E8` | `pipe_stream_update_points` | First update 7. Resets opacity weights, ages the ring, advances positions and half widths and copies the oldest position to the lighting point. |
| `func_150B4294` | `pipe_stream_emit_points` | Second update 7. Varies launch scale by phase, advances the two emission counters and adds points at the head. A full ring moves the tail forward. |
| `func_150B4710` | `pipe_stream_draw` | Trail draw 7. Uses texture source 146. Multiplies the normalized camera-facing perpendicular by half width and writes vertices on both sides. |
| `func_150B5088` | `pipe_stream_emit_child_trails` | Spends one unit of the second counter per motion trail. Adds a random spherical offset to the direction and passes texture 6, width and gravity. |
| `D_8009FBF0` | `gPipeStreamChildPresets` | One record. The callers select row 0 with radius 5, speed 2 plus a range of 3, lifetime 70 and capacity 4 through 7. |

## Cutscene data

The [point and origins](../../../src/game/data/game_data_8009FC30.c)
come just before [the remaining five tables](../../../src/game/effects/particles/spark_trail_bursts.c).
The three-row extent follows the linked layout. The cutscene reader
has no bounds check.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009FC3C` | `gPipeStreamOrigins` | Kinds 1 and 2 copy one position. Kind 0 computes a position and skips the zero triple. |
| `D_8009FC60` | `gPipeStreamGravity` | Added to each point's vertical velocity after multiplication by the elapsed time. |
| `D_8009FC6C` | `gPipeStreamWidthRates` | Each point grows by this value times the time step. |
| `D_8009FC78` | `gPipeStreamHalfWidths` | Initial distance from a point to either edge of the strip. |
| `D_8009FC84` | `gPipeStreamPointLifetimes` | A signed count of ticks copied to each new point. Negative remaining time marks it expired. |
| `D_8009FC8C` | `gPipeStreamCapacities` | The creator receives the low half of a word and stores it in the capacity byte. Both wrapping indices use this value. |
| `D_8009FC30` | `gSparkJoint5Offset` | The preceding vector belongs to a different path. actor_get_joint_5_point transforms it by joint 5 for actor_spark_bursts_update. |
