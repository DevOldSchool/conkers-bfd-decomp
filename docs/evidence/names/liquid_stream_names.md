# Falling liquid streams, jets and drip effects

[Names and their evidence](README.md)

These US names await review.

Two [placed object](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) and
[actor action](../../../src/game/players/player_aim_and_actions.c) paths lead to
[the stream](../../../src/game/effects/liquids/liquid_stream_update.c). The delayed path
begins on a boiler lift. The direct path sets a pull target using
zone 12 in Rock Solid and zone 2 otherwise. It selects stream 5
and 0 respectively. The names refer to the callers and motion.
They leave the identity of the liquid open.

## Falling stream

[The constructor and dispatcher](../../../src/game/effects/trails/trail_effects.c)
allocate a 0xA0-byte trail header, its data block and the point array.
The header is a [TrailEffect](../../../include/game_effects.h).
Offsets +0x2F through +0x31 select the two updates and the draw.
The optional third update at +0x24 comes from the creation parameters.
The lights begin at +0x34, followed by the light position at +0x54,
a ground record at +0x60 and view buffers at +0x84.

The stream's first update reads +0x2D as the oldest point and +0x2E
as the next insertion point. [The emission loop](../../../src/game/effects/liquids/liquid_stream_draw.c)
writes the latter and advances the former when the buffer fills.
Both files view +0x94 as an array of 0x18-byte samples and +0x98 as
the state pointer. Each sample ends with vertical speed, width, alpha
and a texture coordinate. The draw shifts that byte left six places.
It takes the axis order from state +0x60.

[The lift timer](../../../src/game/effects/liquids/boiler_lift_stream.c) chooses the XZ signs
in object ID order as (+, -), (-, -), (+, +), (-, +). Magnitudes are
650 and the initial Y is 736. Actor 6 must be present. Animation 6
sets the impact height to 498, otherwise it is -37. For the two pull
targets the impact heights are 40.4 and 90. The trail, drop and flat
mark accumulators are separate. Mark Y is independent of impact Y.
The words at state +0x44 through +0x5C remain unnamed because these
readers do not distinguish their roles.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DBD70` | `liquid_stream_create` | Creates a trail with 24-byte points, 0x120 bytes of state and slot 4 for both updates and the draw. Cases 0 and 5 place the stream near the two pull targets. Cases 1 through 4 put it above four corners. |
| `func_150DC558` | `liquid_stream_update` | Applies vertical acceleration to existing points. At the impact height, emits liquid trails, moving drops and optional flat quads. Trims the oldest points and ramps alpha across the first four. |
| `func_150DCEA0` | `liquid_stream_emit` | Adds points along the swaying source path and emits drops at the top. After the emission timer passes zero, fades the four newest points and clears the secondary update. |
| `func_150DD640` | `liquid_stream_draw` | Draws a strip two vertices wide using view yaw and the width of each point. The per-point byte supplies a texture coordinate. |
| `func_150DDED0` | `boiler_lift_schedule_stream` | Called from placed_object_update_boiler_lift. Creates a 100-tick timer and maps object IDs 0xFB through 0xFE to cases 1, 2, 4 and 3. Destroys the timer for all other IDs. |
| `func_150DDF88` | `boiler_lift_stream_start` | Timer expiry slot 2. The first byte after the timed effect selects the stream. |
| `func_150DE2C4` | `boiler_stream_drop_shrink` | Moving callback 12 selected for the four lift streams. Subtracts 26 from both scales and ends the drop if either falls below 10. |
| `D_800903C8` | `gPullStreamDropTexture` | One 16 by 16 frame, ID 0x714. Both the top and impact emitters use this source for cases 0 and 5. |
| `D_80090414` | `gBoilerStreamDropTexture` | Five 32 by 32 frames. Both emitters in cases 1 through 4 use this source with step 0xAB. |
| `D_80090400` | `gBoilerStreamDropTextureIds` | IDs 0xFD3 to 0xFD7 in order. |
| `D_80090834` | `gPullStreamRibbonTextureIds` | Texture slot 24. One 32 by 32 frame with ID 0x4A9. |
| `D_80090838` | `gBoilerStreamRibbonTextureIds` | Texture slot 25. One 32 by 64 frame with ID 0xFDB and reversed texture axes in the draw. |

## Trail hits and marks

The [trail table](../../../src/game/effects/trails/trail_motion.c) separates ground
hits from the ordinary and secondary updates. Both hit routines read
the last ground argument as the triangle and the previous argument as
the height. The two pairs of IDs are entries in
[gTextureSources](../../../src/game/data/game_data_80090150.c).
The impact trails in liquid_stream_update call
[liquid_trail_create](../../../src/game/effects/liquids/liquid_effects.c), whose own
ground hit is slot 7. The shared quad fade is independent of that
selection.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DDFAC` | `trail_hit_create_large_splat` | Trail motion hit slot 3. Sets the motion update to 4 and places a quad of size 10 to 80 at the tail XZ and supplied height. |
| `func_150DE12C` | `trail_hit_create_small_splat` | Hit slot 4. Uses the same path with size 10 to 20 and colour alpha 170. |
| `func_150DE2A4` | `quad_effect_fade_32_slot_5` | Both hit paths and the stream impact quads select update 5. Below 32 ticks it sets alpha to eight times the remaining timer. |
| `D_80091520` | `gSmallSplatTexture27Ids` | Slot 27 is the first small mark choice, ID 0x3B6. |
| `D_80091524` | `gSmallSplatTexture28Ids` | Slot 28 is the second small mark choice, ID 0x3B7. |
| `D_80091528` | `gLargeSplatTexture29Ids` | Slot 29 is the first large mark choice, ID 0xFD9. Also used by stream impact quads. |
| `D_8009152C` | `gLargeSplatTexture30Ids` | Slot 30 is the second large mark choice, ID 0xFDA. Also used by stream impact quads. |

## Cutscene jet

The [jet path](../../../src/game/cutscenes/cutscene_flame_jet.c) uses two different
emission layouts. In [motion_trail_emit](../../../src/game/effects/particle_spread_and_emission.c)
the halfwords at +0x30 through +0x36 choose capacity and lifetime.
In moving_effect_emit they set the two scale ranges. The earlier
pair at +0x24 and +0x26 in the latter supplies gravity. The byte
at +0x28 goes into the moving callback, +0x29 into the flags and
the word at +0x38 into the source pointer.
The [command handler](../../../src/game/cutscenes/cutscene_events.c) reduces
modes of two or greater to one.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DB9E0` | `cutscene_create_flame_jet` | Command 0x35 forwards the tracked actor and scene index. Mode zero selects flame jet 1 and two kinds of particles. Mode one selects flame jet 2. |
| `func_150DBC60` | `cutscene_flame_jet_emit_trails` | Timed update slot 0 on the 30-tick effect from mode zero. Reuses the trail origin and angles at a lower count, speed and width. |
| `D_80090514` | `gFlameJetParticleTexture` | Passed to moving_effect_emit at the jet origin. A single 16 by 16 frame with ID 0xBA6, also used by the character flamethrower. |

## Drips and trail fades

The [death drip path](../../../src/game/camera/windmill_camera_and_death_drips.c) starts five
timed effects. Their payloads keep the owner, its current unique ID
and the attachment point. Expiry emits 12 to 20 trails followed
by one growing sprite. The word used for the latter is at offset
0xC8 in [gEffectTextureSources](../../../src/game/effects/effect_dispatch_and_lifetime.c).
The existing word alias remains intact.

The [trail burst](../../../src/game/effects/trails/trail_ring_burst.c) selects a different
fade rate. The [quad updates](../../../src/game/effects/quad_and_beam_effects.c) at
slots 4 and 5 operate on the same timer and alpha offsets.
Upright sprites can also use the moving callback table. The name
of slot 10 follows its casts and operations, without assuming
every drop selects that slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009F760` | `gDeathDripAttachments` | Set zero points to these five attachment indices and initial delays. The owner ID guards the joint lookup on expiry. |
| `D_80090704` | `gDeathDripBurstTexture` | Slot 50 in the moving texture pointer table. The death drip burst loads this pointer through the word at 0x8008CB14. |
| `func_150AECCC` | `upright_sprite_fall_and_stretch` | Moving callback 10 uses the upright packet. Caps the falling speed at 0x1400, subtracts its integer part from Y and grows half-height to at most 25. |
| `func_150AED4C` | `death_drip_burst_grow` | Moving callback 11 used by death_drip_expire. Grows both scales together. Exceeding the supplied limit clamps them and switches fade to 70. |
| `func_150AED9C` | `death_drip_trail_fade` | Secondary motion update 2 chosen for the trails in death_drip_expire. Multiplies the remaining timer by eight and caps the result at 255. |
| `func_150AEDD8` | `quad_effect_fade_32_slot_4` | Quad update 4 uses the same timer threshold and multiplier as slot 5. |
| `func_150AF1C0` | `trail_ring_burst_fade` | Secondary motion update 3 selected by actor_create_trail_ring_burst. Uses 32 times the timer, capped at 255. |
