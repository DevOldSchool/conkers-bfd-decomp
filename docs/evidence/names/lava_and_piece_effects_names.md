# Lava and thrown debris impacts

[Names and their evidence](README.md)

These US names await review.

[Actor impact slots](../../../src/game/animation/actor_animation_events.c) 21 and 35
lead to [the two dispatchers](../../../src/game/effects/actors/actor_impact_effects.c).
The [thrown pieces](../../../src/game/effects/actors/actor_thrown_pieces.c) use the
model index at offset 4 of the impact target. Only 0x3E and
0xA6 pass the caller's test.

[The lava routine](../../../src/game/effects/fire/flame_lava_and_rising_beams.c) is also used
by [the flame jet script](../../../src/game/actors/actor_script_commands.c)
with the current actor's X and Z and a fixed height of -390.

## Thrown pieces

Both bursts address the same fields of RandomModelBurst.
The first table argument is a list of models, the next one
a list of size multipliers. Each call passes a count of one.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B06B0` | `actor_emit_thrown_pieces` | Uses the impacted actor's position and the other actor's aim heading plus 64. Model 0xA6 adds a spark burst 50 units higher. The other branch adds two kinds of liquid trails. |
| `D_8009F810` | `gThrowA6DebrisModels` | The single model 226 passed to model_effect_emit in the 0xA6 case. |
| `D_8009F814` | `gThrowA6DebrisScales` | The corresponding factor is 1.0 for the burst with base size 0.707. |
| `D_8009F818` | `gThrowDefaultDebrisModels` | The single model 57 on the remaining path, reached for model 0x3E by the impact callback. |
| `D_8009F81C` | `gThrowDefaultDebrisScales` | The corresponding factor is 1.0 for the burst with base size 0.049. |

## Lava burst

Compare the local trail packet with MotionTrailEmission in
[motion_trail_emit](../../../src/game/effects/particle_spread_and_emission.c).
Offsets 0x38, 0x39 and 0x54 supply texture, flags and intensity.
The earlier local names suggested color channels.
The two halfwords at 0x30 and 0x32 control point capacity.

The [motion table](../../../src/game/effects/trails/trail_motion.c) takes slot
12 from the second callback word. The
[ground beam](../../../src/game/effects/quad_and_beam_effects.c) takes update
18 and second update 29 directly. Its texture is source 56.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514B364` | `lava_impact_create_effects` | Looks for ground from 200 units above the input to 200 below it. A hit creates two trail bursts, surrounding flames and a growing ground beam. |
| `func_1514B844` | `lava_trail_fade` | Second motion trail update 12. Caps alpha at sixteen times the remaining timer during the final sixteen ticks. |
| `func_1514B87C` | `lava_ground_beam_grow` | Beam update 18. Adds the same step to width and height, based on the value at 0x4C initialized from 0.2. |
| `func_1514B8B0` | `lava_ground_beam_fade` | Second beam update 29. Applies the sixteen-tick cap to beam alpha. |
