# Actor impact bursts

[Names and their evidence](README.md)

These US names await review.

[Actor impacts](../../../src/game/actors/actor_death_and_projectiles.c) and [shot impacts](../../../src/game/actors/actor_spawning_and_shots.c) use both [explosion helpers](../../../src/game/effects/particles/particle_explosions.c). Each starts a fireball, large shake and large rumble at the supplied point. Their last steps differ.

## Impact explosions

[particle_spread_create](../../../src/game/effects/particle_spread_and_emission.c) interprets the first eight bytes as base and range pairs for yaw and pitch. In its `ParticleAngleSpread` view the stream counts follow at 0x08, particle counts at 0x34 and callback index at 0x58.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D7120` | `explosion_create_with_particle_spread` | Both callers supply just a point, event key and group. The helper puts the point in a stack preset with stream count 6 plus a range of 4, then submits it to particle_spread_create. |
| `func_150D728C` | `explosion_create_with_particle_streams` | The negated direction is the stream axis. With the shot's surface triangle it calls particle_streams_emit_from_triangle. With a null surface, as in the actor path, it calls particle_streams_emit_about_axis. |

## Model burst

[actor_kind_35_burst.c](../../../src/game/effects/actors/actor_kind_35_burst.c) declares the two arrays together. The name refers to the calling branch, without giving a gameplay identity to model 16.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151DCDE0` | `actor_kind_35_model_burst` | When kind 0x35 has active flags above the water surface, its removal path passes a point 20 units above the actor. The burst copies this point, selects a count base of 12 and range of 5, and emits models with radius 26. |
| `D_800AB550` | `gActorKind35BurstModels` | The sole model ID passed to model_effect_emit is 16. Model count is one. |
| `D_800AB554` | `gActorKind35BurstScales` | The parallel one-element scale array supplies 1.0 for model 16. |
