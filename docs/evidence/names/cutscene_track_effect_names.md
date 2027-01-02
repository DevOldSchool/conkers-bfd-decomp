# Cutscene track effects and attachment timers

[Names and their evidence](README.md)

These US names await review.

[Cutscene playback](../../../src/game/cutscenes/cutscene_events.c) supplies the address
of X in a track state. Its first eight floats match the position, rotation
and two scales consumed by the [track effects](../../../src/game/cutscenes/cutscene_track_effects.c).
The model and beam store that pointer in a four-byte allocation after
the effect. They read current values on each callback.

For scene command 0xC, compare the packet with the payload at offset
0x10 in [animated_effect_update and animated_effect_draw](../../../src/game/effects/effect_dispatch_and_lifetime.c).
The source is followed by frame, step, position, scale, fade and callback.
The event supplies the vertical offset and sets a step of 0x100.

## Playback and attachment lifetime

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008CA50` | `gEffectTextureSource1` | The second word of gEffectTextureSources. Command 0xC supplies it as the texture source of an animated effect at the track position. |
| `func_1519E970` | `cutscene_attachment_timer_create` | Playback assigns the returned type 0x26 effect to the link target at 0x30. Stores the owner and remaining event time plus two addresses from the track. |
| `func_1519EA04` | `cutscene_attachment_timer_update` | Type 0x26 update. While bit 0 is set it subtracts frame ticks. A negative timer destroys the effect, first clearing the owner link when the byte at 0x28 is zero. |

## Model and beam tracks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519EA78` | `cutscene_emit_model_burst` | Builds a RandomModelBurst at the supplied position with a base count of ten. Passes one model ID and its scale to model_effect_emit. |
| `func_1519EB8C` | `cutscene_track_model_create` | Initializes a model from track position and rotation, multiplies both scales by 0.1 and retains a pointer to the track after the result. |
| `func_1519ED24` | `cutscene_track_model_update` | Slot 21 of gModelEffectUpdateCallbacks. Copies the current position and rotation and repeats the 0.1 scale conversion. |
| `func_1519ED84` | `cutscene_track_beam_create` | Supplies the track position and two dimensions times ten to beam_effect_create_with_colors with update index 39. Saves the track pointer in the four extra bytes. |
| `func_1519EF04` | `cutscene_track_beam_update` | Slot 39 of gBeamEffectUpdateCallbacks. Updates width, height, the three values at offset 0x40 and position from the retained track. |
