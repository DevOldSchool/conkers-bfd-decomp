# Puff motion, falling fragments and flames

[Names and their evidence](README.md)

These US names await review.

The [puff constructor](../../../src/game/effects/particles/moving_puff.c) is the common
destination of three paths. A [rock dust point](../../../src/game/effects/ground/rock_ground_effects.c),
a [falling fragment](../../../src/game/effects/particles/falling_fragments.c) and a
[flame expiry](../../../src/game/effects/fire/flame_effects.c) each pass a pointer to
the same layout. The position mode is 1 in these calls. The other path
copies the split coordinates at +0xC through +0x14 instead.
The names describe the calls and the data they consume. They do not
identify a particular asset by appearance.

## Puff packets

The two scale values begin at +0x16, followed by their steps and
then X, Z and Y speed, gravity and lifetime. The next ten bytes
are two RGB colours, brightness, alpha, fade and end flags. Those
nine halfwords and ten bytes are still arrays in RockDustPuff.
The rock path chooses callback 0 of
[the arc table](../../../src/game/effects/beams/arc_point_callbacks.c) and sets the last
byte to 1. Its halfword at +0x26 is the initial lifetime of 600.

The update tests the lifetime after moving the scales. The table
has a no-argument function pointer type and the entry is cast.
The [restart routine](../../../src/game/effects/particles/puff_restart.c) itself expects
a pointer. The names follow the fields accessed and the address
in the table, without assuming the cast establishes the call ABI.

[Ground puffs](../../../src/game/effects/ground/actor_ground_puff.c) use a different
update and read two whole words at +0x14 and +0x18. The
[moving draw](../../../src/game/effects/effect_dispatch_and_lifetime.c) compares source
pointers after the branch that uses the supplied environment
colour. Its pointer table is distinct from the indexed
[texture array](../../../src/game/data/game_data_80090150.c)
used by beams and quads.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518CA80` | `moving_effect_create_puff` | Creates a moving effect on texture source 0 with update 9. Scales both colours by brightness and packs the two scale steps into one word. |
| `func_1518CCA8` | `puff_update` | Adds the high and low halves to the two scales. On the last tick the low nibble selects an end callback if nonzero. |
| `D_8008D5D0` | `gPuffEndCallbacks` | Two entries. The null slot is skipped. The rock dust caller requests slot 1. |
| `func_151927C0` | `puff_restart_half_step` | Entry 1 writes a lifetime of 300 and fade of 10. It halves the low byte of the step word, duplicates the result into both halves and clears the end flags. |
| `func_150C1E34` | `arc_point_rock_dust` | Fills a puff packet at the current arc point. Horizontal speeds follow the displacement from the supplied centre. Both colours use palette 0. |
| `func_15174920` | `ground_puff_update` | Moving callback 5 from actor_create_ground_puff. Caps alpha at 200 and subtracts ticks times the fade rate. The vertical scale grows by eight sevenths of the horizontal increment. |
| `D_8009053C` | `gPuffTexture` | Shared by source slots 0, 10 and 13. The draw tests this pointer for the white environment colour. |
| `D_80090538` | `gPuffTextureIds` | The single ID at the start of the puff source is 0x721. |
| `D_800907FC` | `gBlueEnvMovingTexture` | Source 16. The draw gives this pointer the blue environment colour (128, 128, 255). |
| `D_800907F8` | `gBlueEnvMovingTextureIds` | The single ID is 0x103C. |
| `D_800903D4` | `gAirBubbleTexture` | Used directly by air_bubbles_draw. One 32 by 32 frame, ID 0x4B2. |

## Falling fragments

[Cutscene commands](../../../src/game/cutscenes/cutscene_events.c) 0x27 and 2 both
use the mode for the number of iterations and the value for the
maximum horizontal spread and vertical half-range. The second
passes model 0x1E. The unused argument between the model and
event key stays unnamed. The [burst](../../../src/game/effects/particles/fragment_burst.c)
uses upward motion immediately, without the four extra bytes
that hold the ground height after a 0x170-byte model effect.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518B264` | `falling_fragments_create_model_4` | Passes model 4 and 0xFF to the common spawner. Cutscene command 0x27 supplies the centre, spread, scale and count. |
| `func_1518B2A8` | `falling_fragments_create` | Spreads models about a point, finds ground below each and appends its height. Each successful query also produces one to four smaller pieces. |
| `func_1518AD20` | `falling_fragment_split_at_ground` | Model secondary update 2. Below the stored height it emits four to seven children of the same model plus a rising puff, then returns zero. Children above scale 0.25 can split again. |
| `func_1518B1AC` | `fragment_test_ground_height` | Secondary update 3 for the smaller pieces. Returns zero below the appended height. |
| `func_1518B1D8` | `fragment_fade_by_height_and_time` | Secondary update 4. Limits alpha by four times the timer, half the integer height above ground and 255. |
| `func_1518B6B0` | `fragment_burst_create` | Cutscene command 0x2B. Launches three to ten pieces of model 4 and a rising puff at the supplied point. |

## Flame motion

[flame_create](../../../src/game/effects/fire/flame_effects.c) copies a 0x50-byte
motion block after the beam. The caller packet is only 0x48 bytes.
Its first five floats after the position bound width and height,
with the fifth giving an occasional higher target. The two
halfwords at +0x20 and +0x22 bound frame speed. The timer is at
+0x24. The last four floats specify acceleration, the ceiling and
two rates. Compare the [circle](../../../src/game/effects/fire/flame_lava_and_rising_beams.c),
[disc](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c),
[ground](../../../src/game/effects/particles/explosion_aftermath.c) and
[zone](../../../src/game/zones/zone_effect_setup.c) constructors.

The [beam tables](../../../src/game/effects/quad_and_beam_effects.c) separate vertex,
expiry and update indices. Below five ticks, growth and flicker
select the final secondary update stored at motion offset +0x48
and clear the countdown bit. The two paths set the timer to
100 and 300 respectively.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15149A94` | `flame_grow` | Secondary beam callback 14 selected by flame_create. Changes to 13 after the enabled dimensions pass 95 percent of their targets. |
| `func_15149838` | `flame_flicker` | Callback 13 periodically chooses new targets for width, height and frame speed. Approaches each at its own rate. |
| `func_15149BF4` | `flame_shrink` | Callback 15 decays both dimensions by the configured fraction. Stops below two units in either dimension. |
| `func_15149C58` | `flame_rise_and_shrink` | Callback 16 also integrates the vertical velocity and position. Stops above the configured ceiling or below four units in either dimension. |
| `func_1514AF74` | `flame_shrink_with_acceleration` | Callback 28 uses the same shrink fraction with vertical motion including half the acceleration times the squared time step. Stops below ten units in either dimension. |
| `func_15149D18` | `flame_build_vertices` | Beam vertex callback 10. Builds the bottom and top edges from width, height and view yaw. |
| `func_15149EC4` | `flame_emit_puff_on_expiry` | Beam expiry callback 1. Copies the position into a puff with colours from palettes 3 and 4 and zero initial scale. |
| `func_1514A6A0` | `beam_build_vertices_to_progress` | Beam vertex callback 4. Interpolates the end of the visible beam from start to end using the progress field. |
| `D_8009153C` | `gFlameTexture19Ids` | Five 16 by 32 frames beginning with 0x8FF. Selected explicitly by choice 1 and as one of the two default possibilities. |
| `D_80091550` | `gFlameTexture20Ids` | Five frames starting at 0x904. The other branch of the default random choice. |
| `D_800901F0` | `gFlameTexture113Ids` | Choice 2 selects slot 0x71. Five frames beginning with 0x909 and skipping 0x90A. |

## Emitter cleanup and ground glow

zone_create_flame_emitter copies a 0x70-byte payload after the
timed effect. The [update](../../../src/game/effects/fire/flame_emitter_and_column.c) adds
density times area times the frame step to the pending count.
The area is four times the product of the half extents for a box
or pi times squared radius for the round shapes. The pairs for
timer, acceleration, shrink rate, growth rate and alpha are bases
and ranges. The optional cue 0x4D handle at +0x44 is read as
+0x30 plus +0x14 on both release paths.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A5CAC` | `flame_emitter_free_later` | Stops the emitter sound for a nonzero handle, then calls timed_effect_free_later. |
| `func_151A5CEC` | `flame_emitter_free` | Stops the same sound before calling timed_effect_free. |
| `func_151A5D2C` | `flame_emitter_stop_sound` | Forwards the handle and effect to sound_stop. |
| `func_151A6350` | `flame_column_build_vertices` | Vertex callback 32 used by flame_column_create. Sets the texture span along the strip and fades the upper edge. |
| `func_151A5D58` | `ground_glow_create` | Creates a triangle-aligned orange quad on source 56. Rejects nonpositive lifetimes and adds 20 ticks for the fade. |
| `func_150D65F0` | `ground_glow_create_random` | Supplies a size from 150 to 250, alpha from 130 to 200 and a lifetime from 50 to 80 ticks. |
| `D_800908AC` | `gGroundGlowTextureIds` | Twenty frames on source 56. Each of ten 64 by 64 texture IDs occurs twice. |

## Flame column

A [zone](../../../src/game/zones/zone_effect_setup.c) starts disabled, with
a timed trigger in callback set 0x2C. Event 0x35 checks a list
of IDs and starts a column at an eligible zone. It stores the
source actor from the message at +0x10 of the trigger payload.
[The hit path](../../../src/game/effects/fire/flame_column_release_and_trigger.c) reads the same
word at +0x38 of the timed effect and subtracts the actor base.

The beam uses cleanup set 10. The [column update and cleanup](../../../src/game/effects/fire/flame_column_update.c)
read the extra 0x1C bytes after the 0x110-byte beam. The vertex
builder reads texture start, length and alpha at +0x114, +0x11C
and +0x126. The light pointer is at +0x120 and the danger flag
at +0x127. The latter is the second bit passed from the zone.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A6600` | `flame_column_update` | Secondary beam callback 40. Wraps a scroll coordinate at 2048, pulses the lower alpha and emits sprites within the zone radius. Optionally marks a danger area for bots. |
| `func_151A6AB8` | `flame_column_cleanup` | Disables the owning zone, stops the dynamic sound attached to it and destroys the optional light. |
| `func_151A6B10` | `flame_column_free_later` | Runs column cleanup and then beam_effect_free_later. |
| `func_151A6B3C` | `flame_column_free` | Runs column cleanup and then beam_effect_free. |
| `func_151A6BD8` | `flame_column_find_trigger` | Walks the timed effect lists for callback set 0x2C with the requested zone at payload offset zero. The hit routine uses its source actor. |
| `D_800909F8` | `gFlameColumnTextureIds` | Source 107 selected in flame_column_create, a single 32 by 32 frame with ID 0x916. |
| `D_8009085C` | `gFlameColumnParticleTextureIds` | Source 40 selected in the column update, a single 16 by 16 frame with ID 0xBA6. |
