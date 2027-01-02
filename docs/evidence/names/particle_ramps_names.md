# Particle ramps and stream bursts

[Names and their evidence](README.md)

These US names await review.

[The timed emitters](../../../src/game/effects/particles/sparks_and_particle_streams.c) and their sprite
callers share texture slot 39 in
[gTextureSources](../../../src/game/data/game_data_80090150.c).
They do not all use the same callback table. The slot numbers below
refer to the [timer](../../../src/game/effects/timed_effects.c),
[moving](../../../src/game/effects/effect_dispatch_and_lifetime.c) or
[sprite](../../../src/game/effects/sprite_effects.c) tables as indicated.

## Timed spark emitters

The first two halfword pairs at source +0x18 choose the frame step
and peak scale. Lifetime is derived separately from the number
of frames times the integer quotient of 256 by the frame step.
The count at +0x10 accumulates rate times the frame step in time
units. Emission occurs while the count is strictly greater than one.

The secondary data starts at +0x50 of a moving effect. The outward
path uses 0x22 bytes. Its first two ramps precede the motion fields
and the last two follow those fields. The scattered version uses 0x14
bytes. The falling version uses 0x1C, with the last two ramps controlling
environment grey and alpha in that order. On the first gravity change
the limit is set to -9999.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A11E4` | `spark_emit_outward` | Timed tick 2 starts at the source. Divides a random radial displacement by half the lifetime and records three integer and fractional velocity pairs. |
| `func_151A175C` | `spark_update_outward` | Moving update 16 applies these velocities while the timer exceeds the half-life threshold. It also runs the alpha and size ramps. |
| `func_151A18DC` | `spark_start_scatter_emitter` | Timed expiry 3 starts a new timed effect with tick 3 and a 0x20-byte source. Clears its fractional emission count. |
| `func_151A1998` | `spark_emit_scattered` | Timed tick 3. Starts at a random point within the supplied radius and appends the four ramps without velocity data. |
| `func_151A1E34` | `spark_update_scattered` | Moving update 17. Alpha ramps over the first and last quarters and scale over the two halves. Limits use integer shifts. |
| `func_151A1EE8` | `spark_start_falling_emitter` | Timed expiry 4 starts tick 4 with a 0x24-byte source that adds a base and range for scale change. |
| `func_151A1FB4` | `spark_emit_falling` | Timed tick 4. Initializes four ramps, a scale increment and a delayed gravity value from 80 to 160. |
| `func_151A24A8` | `spark_begin_fall` | Moving update 18. Below half the initial lifetime it changes the callback to 19 and the render word to 0x520003. Sets the three environment channels together. |
| `func_151A25E0` | `spark_update_fall` | Moving update 19. Continues size, gravity and alpha logic and writes the environment grey on every call. |
| `D_80090880` | `gParticleRampTextureIds` | The single 32 by 32 frame at texture 39, ID 0x78A. All three moving paths and the spread sprite select it. |

## Spark fade thresholds

The [moving](../../../src/game/effects/trails/trail_sparks_and_debris_expiry.c) and
[sprite](../../../src/game/weapons/missile_smoke_and_exhaust.c) callbacks use the same
[six halfwords](../../../include/game_effects.h). The moving
payload follows 0x50 bytes and the sprite payload follows 0xA8.
The size change is a signed increment times elapsed ticks. The
alpha and colour values come directly from the remaining timer.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A77C0` | `moving_spark_begin_fade` | Moving update 20. Handles the alpha and size limits and switches to 21 at the colour limit, setting the render word to 0xC000F. |
| `func_151A787C` | `moving_spark_continue_fade` | Moving update 21. Multiplies the remaining lifetime by the colour rate for all three environment channels. |
| `func_151A483C` | `sprite_spark_begin_fade` | Sprite update 0, selected by blood_drip_emit_red_sprite. Switches to 1 and modes 0x5203 below the colour threshold. |
| `func_151A4900` | `sprite_spark_continue_fade` | Sprite update 1. Continues the size and alpha tests, setting intensity to timer times colour rate. |

## Particle streams

[The spread and cone paths](../../../src/game/effects/particle_spread_and_emission.c)
pass the ranges in [ParticleSpreadConfig](../../../include/game_objects.h)
or its angle-based extension. The additional eight bytes in the
latter are a base and range for each angle. The spherical routine
in [game_16EE20](../../../src/game/effects/ground_effects_and_render_helpers.c) uses the second
angle for vertical motion and the first for X and Z.

For particle i in a stream of n the intended speed factor is
1 - i/n and the size is the starting size plus i/n of the growth.
The implementation accumulates this fraction in single precision.
The first burst uses a smaller maximum capacity and lifetime than
[the second](../../../src/game/effects/particles/particle_stream_burst.c). Their lifetime ranges
overlap. Both use the sprite position plus its offset when bit
0x1000 is set. The threshold and step for intensity are independent
of the usual sprite alpha fade.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514FB98` | `particle_streams_emit_about_axis` | Constructs two perpendiculars to the emitter axis. On success it passes these, the axis and the spread to particle_streams_emit_in_cone. |
| `func_151A2A14` | `particle_stream_emit_by_angles` | Called with the two random angles and speed from particle_spread_create. Selects the spherical velocity generator. |
| `func_151A2AD4` | `particle_stream_emit_by_vector` | Used by particle_streams_emit_in_cone with its computed velocity and no angles. |
| `func_151A2B84` | `particle_stream_scale_velocity` | Multiplies the given vector by one minus the fraction through the stream. |
| `func_151A2BD0` | `particle_stream_velocity_from_angles` | Calls math_spherical_to_vector with yaw, pitch and speed times that same factor. |
| `func_151A2C24` | `particle_stream_emit` | Walks the fraction from zero in steps of one over count. Builds a random spatial offset and a directed velocity and selects a colour per particle. |
| `D_8008F8E8` | `gParticleStreamColors` | Four triples indexed by the low two bits of a random word. Black, dark red, white and grey. |
| `func_151A26EC` | `particle_stream_create_sprite` | Creates a square sprite on texture 39, with update 17, damping, a separate intensity ramp and an optional timed burst. |
| `func_151A2960` | `particle_stream_update_sprite` | Fades intensity, tests for a timed burst in single player and then calls sprite_effect_damp. Clears the burst timer to -1 after dispatch. |
| `D_8008F8E0` | `gParticleStreamBurstCallbacks` | The byte at sprite offset 0xB6 chooses one of two calls to colored_trail_emit. Index -1 disables the burst. |
| `func_151A2F0C` | `particle_stream_burst_8_to_14` | Callback 0 requests 8 to 14 trails with lifetime 17 to 35 and capacity 3 to 4. |
| `func_151A3150` | `particle_stream_burst_10_to_25` | Callback 1 requests 10 to 25 trails with lifetime 15 to 45 and capacity 3 to 5. |

## Blood trail callbacks

[The blood trail](../../../src/game/effects/blood.c) supplies a
position, three frame deltas and the trail pointer. Both the
[black sprite](../../../src/game/weapons/rocket_ribbon_and_smoke.c) and the
[red sprite](../../../src/game/effects/trails/blood_trail_red_sprite.c) add a multiple of
the negative displacement per time step to a random velocity.
The [owner check](../../../src/game/weapons/projectile_trails_and_twin_jets.c) uses the first
word of the extra area for an actor pointer.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15134CD4` | `blood_trail_emit_none` | Slot 0 of the blood trail emitter table. Its body is empty. |
| `func_151B86F4` | `blood_trail_emit_black_sprite` | Slot 3 uses zero RGB and a size from 75 to 130 in the stream sprite constructor. |
| `func_151BC370` | `blood_trail_emit_red_sprite` | Slot 4 passes RGB 203, 0, 0 with size from 202 to 326. |
| `func_151BC580` | `blood_trail_check_owner` | The only blood trail update entry. Reads the actor after the trail and returns zero if its interaction state is zero. |
