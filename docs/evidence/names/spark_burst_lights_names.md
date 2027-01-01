# Spark flashes and actor light settings

[Names and their evidence](README.md)

These US names await review.

[Start effect 42](../../../src/game/effects/actor_start_effects.c) makes a
[300-tick timer](../../../src/game/levels/level_init_barn_arena.c) with an eight-byte
payload. It saves the actor and the unique key from offset 0x3B.
[Tick 69](../../../src/game/effects/particles/spark_trail_bursts.c) sets the timer to -1
if the actor is inactive or its key has changed. When the actor
has joint matrices, two independent tests below 0.10824 select
sparks at the actor position and the offset on joint 5.

## Spark bursts

[The sprite renderer](../../../src/game/effects/sprite_effects.c) negates
the S step for flag 0x40 and the T step for flag 0x80. Both flags
come from separate random bits. The [shot path](../../../src/game/actors/actor_spawning_and_shots.c)
can also request a [view flash](../../../src/game/effects/arc_stream_light_and_shot_effects.c).
That flash affects view zero independently of the sprite and light.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B5E34` | `spark_burst_create_flash` | Both spark trail constructors call this after the colored trails. Creates a stationary white sprite using texture 43 with independently randomized S and T directions. |
| `func_150B6000` | `spark_burst_create_light` | Both constructors also call this with the same position, event key and group. The white light lasts 3 to 11 ticks with range 55 through 255. |
| `func_150B6754` | `shot_create_spark_flash` | Called just after the large spark burst on a type 2 shot against model 0x94. Sends RGB (204, 204, 255), alpha 200 through 255 and a duration of 15 to 25 ticks to the view flash constructor. |

## Light selectors

[light_effect_follow_joint](../../../src/game/effects/light.c)
uses the update selector after the LightOwner payload. The two
tests are [nonzero](../../../src/game/effects/joint_angle_scorch_and_lighting.c) and
[zero](../../../src/game/effects/effects_sight.c) on the expression
byte. The [range callback](../../../src/game/effects/arc_stream_light_and_shot_effects.c) reads
textureIndex[0]. All three retain the effect when they disable its light.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B66DC` | `light_effect_joint_set_range_from_texture` | Joint callback 1 disables the light at texture index 15, selects range 20 at index 16, and range 40 for every other index. |
| `func_150D88AC` | `light_effect_joint_test_expression` | Joint callback 2 enables the light for a nonzero expression. Callback 3 tests the same byte with the opposite polarity. |
