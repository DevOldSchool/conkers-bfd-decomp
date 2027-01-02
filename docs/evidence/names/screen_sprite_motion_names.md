# Screen sprite motion and overlap testing

[Names and their evidence](README.md)

These US names await review.

[The screen effect code](../../../src/game/effects/screen/screen_effects.c)
copies a 0x58-byte packet to offset 0x10 and stores the update
selector immediately after it. The low nibble selects the update.
A zero selector skips the call. The event table instead uses
the byte at offset 0x2A. The constructor examines overlap only
with a non-null list and a positive count. It compares event
slots, then checks both axes with inclusive edges.

## Screen sprite control

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A6030` | `gScreenOverlapTypes` | The two list indices 93 and 87 visited in each group by screen_effect_overlaps. |

## Cutscene marker

[The cutscene interpreter](../../../src/game/cutscenes/cutscene_events.c)
uses variant 19 in both modes. Mode 2 scales the supplied
value by 0.01 times 300 and subtracts 150. The sender raises
a screen event without checking any individual marker ID.

Compare [the parent](../../../src/game/levels/poo_boss_and_cutscene_markers.c) and
[the particle](../../../src/game/cutscenes/cutscene_marker_particle.c). The first
motion payload stores a flag byte, phase, starting X and X
displacement. Event 0x52 can restart the motion in flight.
The emitted particles use another four words, two velocities,
acceleration and the previous Y plus 15. The destination is
written after emission. The bounce keeps 30 percent of the
horizontal speed and takes negative 15 percent of the absolute
vertical speed. Texture choice 2 returns 29 for these particles.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150CF680` | `cutscene_create_hopping_marker` | Mode 0 of cutscene effect 19 creates update 12 at X -300 and Y 72 with event slot 8. |
| `func_150CFC38` | `cutscene_hop_marker_to_x` | Mode 2 sends event 0x52 with the requested screen X. |
| `func_150CFBEC` | `cutscene_marker_event` | Event 8 stores the current X as origin and the difference to the destination as travel. Resets phase. |
| `func_150CF800` | `cutscene_marker_update` | Advances phase by 0.19 times the step and follows a half sine. At one, emits two to five particles before writing the final position. |
| `func_150CFC60` | `cutscene_marker_particle_update` | Update 13 integrates velocity and downward acceleration then bounces at a fixed height. |
| `D_80090B28` | `gCutsceneMarkerTextureIds` | Texture 193 in gTextureSources. The hopping marker uses it for the duration of the effect. |

## Sway and camera drops

In [the puff emitter](../../../src/game/effects/windmill_and_cutscene_effects.c)
the timer effect layout gives the group at 1, the event key
at 0x0C and the remaining lifetime at 0x0E. Follow those bytes
through the two screen constructors. The sway uses four floats
in order, center X, amplitude, phase and angular speed.

[The sight](../../../src/game/effects/effects_sight.c)
passes a camera to view_drops_create. The [drop emitter](../../../src/game/effects/effects_sfx_w1_bee_cavern.c)
reads byte 0x23D of that pointer. This is Camera.viewIndex,
despite the legacy Actor cast at this load. Direct event 0x21
compares the owner, and event 0 compares the actor's camera
at 0x318 to the same owner. A drop uses sight event 7 with
the selector byte at payload offset 0x0D cleared.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AF7C4` | `cutscene_update_puffs_and_sparks` | Timed update 75. The two independent timers are initialised by cutscene effect 11. The first creates a tall untextured sprite with sway, the other a spark. |
| `func_150AFBF4` | `screen_effect_sway_x` | Update 6 adds the phase increment times the frame step, wraps and computes the new X from the sine. |
| `func_150BE1C4` | `view_drop_update` | Update 10. Adds the payload speed times the frame step to Y and returns zero past 120. |
| `D_80090ACC` | `gViewDropTextureIds` | Texture 171 in gTextureSources. The timed view drop emitter starts each sprite at Y -120. |
