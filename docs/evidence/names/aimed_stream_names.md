# Context action 3 and its aimed stream

[Names and their evidence](README.md)

These US names await review.

[The player dispatcher](../../../src/game/players/player_aim_and_actions.c) starts
this effect in action 3 after checking the hangover state.
[The stream code](../../../src/game/effects/liquids/aimed_stream.c) checks
the same action at extension offset 0x78. The owner fields
at 0x3B, 0x1CA and 0x31C are the unique ID, health and
extension in [Actor](../../../include/types.h).

## Launch and control

[actor_get_aim_vectors](../../../src/game/effects/ground_effects_and_render_helpers.c)
returns the tilted axis scaled by 1000. The field previously
called length multiplies its components for the new point's
velocity. The manual path tests heldButtons bit 0x2000,
adjusting that multiplier between 0.017241 and 0.042931.
[bot_aim_at_target](../../../src/game/levels/path_racing_and_bots.c) computes
a multiplier from distance and a sine wave and sends it
directly. The event does not clamp the value.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D8B10` | `aimed_stream_get_origin` | Copies the actor position with 20 added to Y for the initial and subsequent samples. |
| `func_150D8B3C` | `aimed_stream_get_axis` | Uses the tilted axis that actor_get_aim_vectors writes to its fourth argument, with the angle step selected by multiplayer mode. |
| `func_150D8B88` | `aimed_stream_create` | Starts the sound, stores the actor and unique ID and allocates a 50-point trail. Clears the manual control flag for a computer-controlled actor. |
| `func_150DA5EC` | `aimed_stream_send_speed` | Sends trail event 0x44 with the actor, key and launch multiplier. |
| `func_150DA50C` | `aimed_stream_event` | Event 0x44 updates the multiplier on a pointer or key match. Event 0 destroys the trail and 45 exchanges owners. |

## Points and rendering

Compare the arguments of trail_effect_create with
[the callback tables](../../../src/game/effects/trails/trail_effects.c).
The allocation reserves 80 bytes for the payload and 36 per
point. Bytes 0x2C to 0x2E in the header are count, tail and
head. The position at 0x54 is the one used for lighting.
The actor extension halfword at 0x1AA counts attacks.
The third update scrolls S by -395 per time unit and fades
alpha over the last 19.8 percent of the length.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D8D84` | `aimed_stream_advance_point` | Advances position using the old velocity and half the acceleration times the squared step. Adds -1.9120001 times the step to vertical speed. |
| `func_150D8E1C` | `aimed_stream_stop_emission` | Clears the second update, changes the trail flags and sets the remaining timer to 40. |
| `func_150D8E4C` | `aimed_stream_update_points` | First update 14. Advances the existing points, copies the oldest position and increments the owner's attack count at 61 ticks. |
| `func_150D8FAC` | `aimed_stream_emit` | Second update 1. Stops on a different action or zero health. Interpolates the launch origin and axis, then inserts points at 0.38 per time unit. |
| `func_150D942C` | `aimed_stream_trace` | Third update 5. Traces the polyline from its newest end. Clips to a hit or arc length 1195, handles the target, then computes texture coordinates and alpha. |
| `func_150D9C7C` | `aimed_stream_draw` | Draw 17. Builds the strip toward the camera from the recorded positions, texture coordinates and alpha values. |
| `D_80090A74` | `gAimedStreamTextureIds` | Draw 17 loads texture source 146, a single 64 by 16 frame with ID 0x1C3D. Another trail draw in pipe_stream uses it too. |

## Impacts and release

The local hit record agrees with
[ShotPath](../../../include/game_collision.h) at the actor,
distance, position, triangle and type. Type 1 is a surface
hit. The code treats types 2 and above as actor hits. The
special actor branches write a script key at 0x232 and
clear the script command word at 0x218. The byte at 0x125
is the immunity field. Models 0x33 and 0x3A select the mist
sprite path.

The [liquid trail emitter](../../../src/game/effects/particle_spread_and_emission.c)
takes width, gravity, speed, count, capacity, lifetime and
alpha pairs in that order. The two final halfwords are the
fade settings. The [sprite update table](../../../src/game/effects/sprite_effects.c)
selects the mist callback. Both trail release slots are 2.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DA67C` | `aimed_stream_emit_impact` | Uses the shot type to choose surface and actor emissions. Maintains separate counters for splats, trails and mist. |
| `func_150DA628` | `aimed_stream_mist_update` | Sprite update 36. Passes the phase, phase steps and amplitudes to horizontal sway and damps the sprite velocity. |
| `func_150DA484` | `aimed_stream_stop_sound` | Stops the nonzero sound handle from offset 0x30 of the trail payload. |
| `func_150DA4B4` | `aimed_stream_free_later` | Stops the sound before trail_effect_free_later. |
| `func_150DA4E0` | `aimed_stream_free` | Stops the sound before trail_effect_free. |
