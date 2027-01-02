# Wall contact spray and falling beam callbacks

[Names and their evidence](README.md)

These US names await review.

The [wall response](../../../src/game/actors/actor_movement_combat_and_animation.c) passes the pre-correction position to [the mark and spray routine](../../../src/game/effects/ground/wall_mark_and_spray.c). The packet's two views agree at the [surface emitter](../../../src/game/effects/particle_spread_and_emission.c). The halfwords at 0x38 and 0x3A set the timer. Bytes at 0x48 and 0x49 set alpha. The ranges at 0x4C and 0x50 supply gravity. The word at 0x6C supplies damping.

[Beam update 25](../../../src/game/effects/quad_and_beam_effects.c) reads the copied velocity, gravity, damping and three angular rates at offsets 0, 0xC, 0x10 and 0x14 through 0x1C. The middle angular rate is zero. The other two vary independently. The adjacent quad and falling beam routines have separate [quad](../../../include/game_effects.h) and beam callback slots. Proximity alone does not tie those callbacks to this spray.

## Wall contact

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B9ED0` | `actor_create_wall_mark_and_spray` | The model 0xC wall response supplies the actor and its old X and Z. A backward ray finds the hit for an optional surface mark and the spray. |
| `func_151511FC` | `beam_emit_surface_spray` | Forms a triangle basis, orients its normal, picks velocities around it and creates beams with a 32-byte motion payload. |

## Update slots in wall_mark_and_spray

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150BA35C` | `quad_effect_fade_last_64` | Quad update 3 writes four times the remaining timer into the alpha byte below 64. |
| `func_150BA37C` | `beam_effect_fall_and_spin` | Beam update 4 applies downward acceleration 0.6, advances the position and adds two angular rates scaled by the frame step. |
| `func_150BA424` | `beam_effect_fade_above_height` | Second beam update 2 ends below the reference Y. Otherwise it takes the smaller of the timer and height fades, each capped at 255. |
