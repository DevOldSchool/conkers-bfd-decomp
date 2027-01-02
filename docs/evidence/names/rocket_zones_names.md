# Tank Factory and Canyon projectile effects

[Names and their evidence](README.md)

These US names await review.

[Level reset](../../../src/game/effects/level_effect_setup.c) clears two independent
rocket callbacks. [Tank Factory](../../../src/game/levels/level_init_tank_factory.c)
installs the step test. [Canyon](../../../src/game/levels/level_init_warboss_canyon_and_machine_gun_nest.c)
installs the impact handler. The
[rocket update and hit paths](../../../src/game/weapons/rockets_and_explosions.c)
establish their different arguments and return conventions.

## The zone test and Tank Factory

[The segment test](../../../src/game/zones/zone_cylinder_intersection.c) rotates the two
endpoints using the cached yaw and pitch. The radial quadratic uses
the local X and Z direction and halfWidth as radius. A zero radial
direction returns false even if the segment crosses the cap.

[The Tank Factory checks](../../../src/game/weapons/tank_factory_shot_tests.c) share
the endpoint routine with [shot impacts](../../../src/game/actors/actor_spawning_and_shots.c).
If actor 9 is absent, only zone 76 is tested. A hit there writes
one to the zone value and the function still returns zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A34B0` | `zone_test_cylinder_segment` | Checks the disabled byte and the low two shape bits before calling the cylinder intersection. |
| `func_150A3504` | `zone_intersect_cylinder_segment` | Clips the endpoint interval against the height range and squared radius in local space. Returns the first common point in world coordinates. |
| `D_800E0930` | `gRocketStepCallback` | Cleared with the level callbacks. Tank Factory sets this hook. rocket_update supplies the current position, step delta and hit output. |
| `func_150EB430` | `tank_factory_test_rocket_step` | Adds the rocket delta to the start point and passes both endpoints to the shared shot test. |
| `func_150EB484` | `tank_factory_test_shot_segment` | Checks the target zones in order before the other blocking zones. The Tank Factory case of the shot impact handler also calls this with endpoints on either side of the hit. |
| `D_80088AA0` | `gTankFactoryTargetZones` | Zone IDs 1, 2, 4 and 3. The first intersection disables the zone, stores the one-based table index on actor 9 and starts an explosion. |
| `D_80088AB0` | `gTankFactoryBlockZones` | Zone IDs 45 through 52 return a hit without the target side effects. |
| `func_150EBC80` | `tank_factory_explode_target` | Starts smoke at the zone base and requests rumble and camera shake. Starts lights, sparks and expanding effects at the base and halfway up. |

## Canyon rocket hits

[The impact callback](../../../src/game/levels/canyon_rocket_and_objects.c) copies both
eight-byte lists and visits every entry, including the four with
zero object IDs. An empty level updater happens to share this unit. This
callback assignment supplies no evidence of a level for its slot, 11.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800E0934` | `gRocketImpactCallback` | The Canyon initializer installs the callback. rocket_hit_actors passes the three integer coordinates before selecting the damage kind. |
| `func_150DE32C` | `canyon_handle_rocket_impact` | Checks all eight zones for the impact point. Sets the low state bits of a placed object or disables the zone if the object ID is zero. |
| `D_80088950` | `gCanyonRocketZones` | Eight zone indices passed to zone_contains_point for a rocket impact. |
| `D_80088958` | `gCanyonRocketObjectIds` | Placed object IDs 246, 243, 240 and 237 for the first four zones. The remaining four bytes are zero. |

## Canyon beam and lights

Canyon initialization copies zones 72 and 73 to the
[emitter](../../../src/game/effects/beams/canyon_zone_beam.c) at timer +0x28.
The countdown starts at zero and is reset to 200 through 400
after each attempt. Beam +0x110 receives a 40-byte copy containing
velocity, duration and the two axes.

The same initializer starts a five tick timer with expiry 9
when TASK_CANYON_LOCK is set. The
[paired sends](../../../src/game/effects/lighting/canyon_lights.c) use the selector tables
from the preceding unit. Event 0x22 destroys matching
[lights](../../../src/game/effects/light.c) and
[flare beams](../../../src/game/effects/beams/flare_beams.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150DE7C0` | `canyon_emit_zone_beam` | Timed tick 94 takes random points in two zones, chooses a texture and sends the normalized motion to beam update 40. |
| `D_800A0D00` | `gCanyonBeamTextures` | Texture indices 190 and 191. The latter scales the speed by 0.18 before calculating the travel time. |
| `D_80090B1C` | `gCanyonBeamTextureIds` | Texture source 190 points at the single ID 0x4FC. |
| `D_80090B20` | `gCanyonSlowBeamTextureIds` | Texture source 191 points at the single ID 0x4FD. |
| `func_150DEACC` | `canyon_zone_beam_update` | Applies the velocity in the appended state and ends the effect when its remaining travel time goes below zero. |
| `func_150DEB58` | `canyon_zone_beam_build_vertices` | Beam vertices 38. At a pitch of at least five in the last view, forwards the side and forward axes at +0x120 and +0x12C. |
| `func_150DEBE0` | `canyon_lock_clear_lights` | Expiry 9 runs after the Canyon lock task check. Clears light and flare pairs zero through three. |
| `func_150DEC28` | `canyon_clear_light_pair` | Sends event 0x22 to the light and flare selectors at the supplied index. Event command 0x11 is another caller. |
| `D_800A0D08` | `gCanyonLightSelectors` | Light callback selectors for the eight pairs. |
| `D_800A0D28` | `gCanyonFlareSelectors` | Flare selectors read with the same index. |

## Scripted explosion

[Native effect dispatch](../../../src/game/events/event_effect.c) identifies the
fixed-position explosion in tank_factory_shot_tests. The trigger alone does
not identify its scenery or establish that a rocket causes it.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EB8C4` | `event_create_explosion_with_fragments` | Native effect dispatch 4 case 41. Starts smoke, sparks, a light and an expanding model, then launches four fragments. |
| `D_800A1490` | `gEventExplosionPosition` | Position passed to the sparks, light and expanding model. |
| `D_800A149C` | `gEventExplosionSmokePosition` | Base of the smoke column, below the other effects at the same X and Z. |
| `D_800A14A8` | `gEventExplosionFragmentPositions` | Starting positions copied to the four model effect packets. |
| `D_800A14D8` | `gEventExplosionFragmentModels` | The four bytes 0xA8 through 0xAB go to modelIndex. |
