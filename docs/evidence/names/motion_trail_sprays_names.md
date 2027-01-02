# Motion trail bursts, texture selection and cutscene sprays

[Names and their evidence](README.md)

These US names await review.

The [trail emission loops](../../../src/game/effects/particle_spread_and_emission.c)
share the [motion constructor](../../../src/game/effects/trails/trail_motion.c).
The bytes previously read as green, enabled, red and blue feed
the texture index, trail flags, motion flags and intensity.
The adjacent float and halfword pairs select gravity and ring
capacity. Follow the assignments into TrailMotionParams and
TrailEffectParams in the [effect declarations](../../../include/game_effects.h).

The [trail draw path](../../../src/game/effects/trails/trail_effects.c)
passes the word at 0x28 to effect_draw_lights only for flag 0x20.
The [0x0D handler](../../../src/game/effects/actors/model_0d_death_burst.c) supplies
the actor's groundMaterial. Follow the word through
[effect_draw_lights](../../../src/game/effects/ground_effects_and_render_helpers.c),
lights_draw_nearest and [light_get_ambient_at](../../../src/game/rendering/lights_and_zone_actions.c).
Without a zone override, bits 5 and 6 select a multiplier of
256, 192, 128 or 64 before shifting right eight.

## Trail emission

A regular burst forwards the word at 0x84 to offset 0x18
in the constructor input. The [0x25](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c)
and [0x44](../../../src/game/effects/actors/model_44_death_burst.c) packets leave
this word unset. Both use trail flags 1, so the draw code does
not choose the copied word as its light input. This observation
does not remove the uninitialized read.

The [image selector](../../../src/game/effects/ground_effects_and_render_helpers.c) and
[flame jet](../../../src/game/effects/characterflamethrower.c)
share two of the [texture records](../../../src/game/data/game_data_80090150.c)
with the special modes. The list length follows from the next
record. No image identity is inferred from a number alone.
[Beam drawing](../../../src/game/effects/quad_and_beam_effects.c) uses the same
argument for descriptor flag 0x04000000. The
[liquid trail constructor](../../../src/game/effects/liquids/liquid_effects.c)
sets flags 0x35 and forwards the material word from the emitter.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15151A38` | `trail_motion_emit` | Chooses velocity by yaw, pitch and speed. Samples width, gravity, alpha, capacity and timer for each moving trail. |
| `func_15151670` | `trail_motion_emit_from_surface` | Uses a triangle basis. Aligns its normal with the supplied normal before adding a random offset in the plane. |
| `D_80091564` | `gTrailMotionTextureIds` | The 16-word list indexed by motion.texture in the trail draw code and by selector 2 in texture_get_image. |
| `D_800915A4` | `gTrailMotionTexture` | The draw path writes the selected image ID into this 16 by 64 record. |
| `D_800915B0` | `gFlameJetTexture` | The flame jet copies this 32 by 32 record. Selector 4 returns its image ID 0x916. |
| `D_80091514` | `gEffectMode3Texture` | Selector 3 reads the image ID 0x1C3D from the start of this record. The dimensions follow the same layout as the other two. |

## Cutscene effects

The [event dispatcher](../../../src/game/cutscenes/cutscene_events.c)
passes the scene index as the event key. The [handlers](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c)
write the trail configurations as groups of words, bytes and
halfwords. The byte at 0x38 is the texture index. The callbacks
start at 0x3C, light count and mask at 0x58, render settings
at 0x60 and fade timing at 0x80.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C1F60` | `cutscene_emit_negative_z_sprays` | Event 0x2E emits two trail batches and liquid drops at X 8152, Y 40, Z -309. |
| `func_150C2290` | `cutscene_emit_positive_z_spray` | The second call from 0x2E emits a trail batch at X 8152, Y 40, Z 309. |
| `func_150C2424` | `cutscene_emit_spray_lines` | The third call distributes trail and drop callbacks along two fixed lines using slots 1 and 3. |
| `func_150C251C` | `cutscene_spray_fade` | Trail motion secondary slot 4. Writes eight times the remaining timer to alpha, capped at 255. |
| `func_150C2804` | `cutscene_create_blood_trail` | Event 0x39 mode zero supplies the addresses of all three track position components and the time until the paired event. |

## Arc point callbacks

See the [arc callback array](../../../src/game/effects/beams/arc_point_callbacks.c).
The line dispatcher passes the sample position as arguments
three through five. The point and vertical dispatchers also
pass angles. Both secondary fade callbacks retain the original
negative checks on values reduced to a byte.
For slot 25, the [sprite callback](../../../src/game/effects/actors/model_0d_death_burst.c)
copies a single float as extra data. The selected sprite update
at index 10 uses it to damp horizontal motion. Compare the
[texture 10 callback](../../../src/game/effects/trails/texture_10_arc_trail.c) and the
[liquid callback](../../../src/game/effects/actors/bite_blood_and_splatter.c) for two
different uses of the angle arguments.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C2558` | `arc_point_cutscene_spray` | Slot 1 passes one moving trail to the emitter, with randomized Z around the point and callback 4. |
| `func_150C16C0` | `arc_point_texture_10_trail` | Slot 2 creates a moving trail using texture index 10, a direction from the arc and secondary callback 5. |
| `func_150C1978` | `arc_trail_fade` | Trail motion secondary slot 5 uses the same timer times eight cap as the cutscene spray. |
| `func_150C2700` | `arc_point_cutscene_drops` | Slot 3 starts a liquid drop burst at the point using kind 6. |
| `func_151B0050` | `arc_point_liquid_trail` | Slot 21 uses the two supplied angles to compute velocity and calls liquid_trail_create. |
| `func_150B879C` | `arc_point_model_0d_sprite` | Slot 25 emits texture 0x29 with horizontal velocity at the supplied angle. The model 0x0D death burst selects it. |
