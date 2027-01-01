# Rocket attachments and missile smoke

[Names and their evidence](README.md)

These US names await review.

[Rocket creation and release](../../../src/game/weapons/rockets_and_explosions.c)
identify four attachments to the model effect. These are a light,
a sprite, a beam and an optional trail. The separate
[missile path](../../../src/game/weapons/missile_smoke_and_exhaust.c) uses a trail of
successive joint positions. Its exhaust emitter has an independent
lifetime.

## Attachments and launch flash

[The beam](../../../src/game/weapons/rocket_ribbon_and_smoke.c) starts with both
endpoints at the rocket and gives its second endpoint a quarter of
the initial velocity. The model release clears the pointer at
beam +0x110 and destroys the other attachments. The optional
trail is only requested for a last view index below 2 and a player
count including bots below 4. The two
[ribbon entry points](../../../src/game/effects/quad_and_beam_effects.c) rotate the
order of the same four corners.

The trace fields follow the result written by
[shot_cast_ray](../../../src/game/actors/actor_spawning_and_shots.c). After each water
crossing the code saves the surface for the splash and resumes
0.1 units farther along the ray. It retains the cumulative distance
to the last crossing. The model update uses that distance divided by
the speed of 200 to time the splash.
The [two firing paths](../../../src/game/animation/actor_animation_events.c) place a count
of one or three in the first word of the query. Filter 3 passes it
and the following actor pointers to rocket_can_hit_actor, which
tests the candidate against that many entries.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B8400` | `rocket_create_ribbon` | Creates a beam with no texture, four bytes after the beam for the rocket pointer, primary update 27 and vertex callback 25. |
| `func_151B85AC` | `rocket_ribbon_update` | Reads this pointer to follow the rocket and advances the other endpoint using the stored velocity. Sets flag 1 once detached. |
| `func_151B863C` | `rocket_ribbon_build_vertices` | Vertex slot 25 forwards the beam and view to the unit scale ribbon with the near pair first. |
| `func_1513FA70` | `beam_effect_build_ribbon_start_pair` | Both scales are one. Mode 1 puts both vertices of the starting cross section in slots 0 and 1. |
| `func_1513FA2C` | `beam_effect_build_ribbon_side_pair` | Same scales, mode 0. The first two vertices are at opposite ends on the same side of the ribbon. |
| `func_151B8668` | `rocket_create_smoke_trail` | Passes the rocket position component addresses, a 300 tick lifetime and black sprite emitter 3 to blood_trail_create. |
| `func_151B8908` | `rocket_create_sprite` | Chooses one of four textures and copies the initial position. rocket_create keeps the result at state +0x84. |
| `D_800AA490` | `gRocketRibbonColors` | Four white corners with alpha 255 for the start and zero at the other end. Passed to beam_effect_create_with_colors. |
| `D_800AA4B8` | `gRocketSpriteTextureChoices` | The rocket sprite chooses one of the four source indices 96 through 99 with the low two random bits. |
| `D_800AA930` | `gRocketFlashStartOffset` | First input to the joint 9 transform. Used as the flash start together with the first transformed point. |
| `D_800AA93C` | `gRocketFlashSpriteOffset` | The second transformed position goes to both muzzle_flash_sprite_create and rocket_launch_light_create. |
| `D_800AA948` | `gRocketFlashEndOffset` | Local end of the flash passed alongside the start to muzzle_flash_create. |
| `D_800AA954` | `gRocketMuzzleJoints` | The three joint indices selected by rocket_get_muzzle_position are 9, 4 and 4. |
| `D_800AA958` | `gRocketMuzzleOffsets` | Three offsets transformed with those same joint indices in order for the default case and actor IDs 0x77 and 0x28. |

## Texture source indices

The [texture source records](../../../src/game/data/game_data_80090150.c)
at 96 through 99 each advertise three frames. The starting symbols
are only one word apart. These names identify the first word of
each overlapping sequence. The rocket sprite starts at frame zero
with a frame speed of zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800909A8` | `gRocketSprite96Start` | Source 96 starts here with ID 0x923. |
| `D_800909AC` | `gRocketSprite97Start` | Source 97 starts here with ID 0x924. |
| `D_800909B0` | `gRocketSprite98Start` | Source 98 starts here with ID 0x925. |
| `D_800909B4` | `gRocketSprite99Start` | Source 99 starts here with ID 0x926. |
| `D_80090B04` | `gMissileSmokeTextureIds` | Source 31 used to texture the missile smoke strip. The single ID is 0x549. |

## Missile smoke

The 0x30-byte request starts with the owner, its unique ID, a joint
index and a local offset. The 0x50-byte working copy adds the previous
point, fractional point count, texture coordinate, age and scroll offset.
Both the 0x18-byte point and its draw view put the width at +0xC
and intensity at +0x10. New points start at intensity 170 with a
delay of 40 and lose seven per tick after that delay.

The ring has 50 slots. Insertion advances the tail on collision with
the head. Losing a previously valid joint detaches the trail and arms
a restart timer with a copy of the original request. A matching,
visible actor with joint matrices can restart it. Exhaust uses the
same joint separately in a timed emitter. Its burst fields follow the
[shared sprite emitter](../../../src/game/effects/particle_spread_and_emission.c).
Insertion starts only above one pending point. The previous
position follows the last interpolation step. A tick which only
increases the pending count leaves that reference position unchanged.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A361C` | `missile_smoke_trail_age` | Trail update 6 ages the live points, fades their intensity after a delay and expands their width. |
| `func_151A3BE4` | `missile_smoke_trail_draw` | Draw slot 6 uses the live range, fade settings and texture source 31 for a view facing strip. |
| `func_151A4CE0` | `missile_smoke_trail_event` | Event slot 8 handles removal and actor replacement using the owner and its key. |
