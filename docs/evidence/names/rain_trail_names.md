# Rain, spray and actor trails

[Names and their evidence](README.md)

These US names await review.

Three paths make streaks and splashes in US GAME. They have
different sources of motion. The [rain](../../../src/game/effects/scenery/rain.c)
wraps individual drops around a centre in front of camera zero.
A [line emitter](../../../src/game/effects/liquids/spray_emitter.c) chooses points
between two endpoints. [Actor trails](../../../src/game/effects/trails/actor_trail_emitter.c)
start at two points on the model box and turn with the actor.
The last two paths use the [trail motion tables](../../../src/game/effects/trails/trail_motion.c).

The rain controller requests up to four drops per call and tries
one ground splash per thirty live drops. Motion uses elapsed ticks.
The per-call counts matter when reproducing the rain at a different
update rate. Ground splashes use independent XZ samples. They do not
locate the impact of a particular falling drop.

## Camera rain

The [Windmill update](../../../src/game/effects/windmill_and_cutscene_effects.c) calls the
controller for view zero. The [event dispatcher](../../../src/game/events/event_effect.c)
sets its mode. [Level callback 4](../../../src/game/levels/level_rain_and_timer.c)
has the same call followed by a timer reset. The
[level list](level_functions.md) records no scene for this slot.

Compare the [texture records](../../../src/game/data/game_data_80090150.c)
with the [upright sprite callbacks](../../../src/game/effects/effect_dispatch_and_lifetime.c).
The packet's texture and callback are at +0xA0 and +0xA2.
Flag 1 hides a new drop until it wraps. Flag 2 removes it on a wrap.
These flags are in the word at packet offset 0x80.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15178EB0` | `rain_reset` | Called by effects_init_level. Sets the idle state and the two timers and clears the drop table pointer. |
| `func_15178EFC` | `rain_set_mode` | Effect command 3 passes its first argument here. Mode 2 tears down all 300 slots. Mode 3 can restart the build-up during a fade. |
| `func_15179008` | `rain_update` | Advances the gust timer and the drop count. Changes sound 0x6F with the count and requests ground splashes. |
| `func_150DEC90` | `level_update_rain_and_reset_timer` | Entry 4 of gLevelUpdateCallbacks calls rain_update with index zero and clears the state timer. No specific level is implied. |
| `func_151794C8` | `rain_update_center` | Applies camera pitch and yaw to a 500-unit forward offset and adds the camera position. |
| `func_15179600` | `rain_create_drop` | Requests an upright sprite with texture 0x11 and callback 1. Saves the index and keeps the returned pointer on success. |
| `func_151797B0` | `rain_update_drop` | Uses the gust strength and random input to tilt the fall. Wraps each coordinate by 1000 units when it leaves the camera volume. |
| `func_15179AB8` | `rain_retire_one_drop` | Searches backwards from the count and sets flag 2 on one drop. The update destroys that drop on a wrap. |
| `func_15179B14` | `rain_create_ground_splashes` | Chooses random points near the rain centre. At each ground hit it requests a square sprite with texture 0x12 and callback 14. |
| `func_15179CB0` | `rain_update_splash_alpha` | Callback 14. The distance from camera zero in XZ reduces the initial alpha of 255. |
| `D_800DD430` | `gRainSoundHandle` | The return value of sound_play_with_pan for sound 0x6F. Passed to sound_set_parameter and sound_stop. |
| `D_800DD432` | `gRainGustTimer` | Counts down in frame ticks. The controller chooses a new strength and interval at zero. |
| `D_800DD433` | `gRainGustStrength` | Alternates between low and high ranges. Scales the random adjustment to each drop's angle. |
| `D_800DD434` | `gRainMode` | Records the requested mode. The controller consults it in idle and at full density. |
| `D_800DD436` | `gRainDropCount` | Increases on successful creation and decreases when a retiring drop wraps. Full density is 300. |
| `D_800DD438` | `gRainCenter` | Three halfwords written from camera zero. The drop update tests a half-extent of 500 along each axis. |
| `D_800DD440` | `gRainDrops` | Points at the 300-entry allocation. The drop update clears its own slot before destruction. |
| `D_800DD444` | `gRainStateTimer` | Counts elapsed ticks in idle and during build-up. When the rain subsides it holds the starting drop count for the sound fade. |
| `D_800DD446` | `gRainState` | Selects idle, build-up, full density, gradual retirement or bulk retirement in the rain controller. |
| `D_80090690` | `gRainDropTexture` | Entry 0x11 in gEffectTextureSources. A single 16 by 64 image used for the narrow drops. |
| `D_800906C4` | `gSplashSpriteTexture` | Entry 0x12, shared between rain splashes and the two actor trail impact callbacks. |
| `D_8009069C` | `gSplashSpriteTextureIds` | Ten frame IDs for the 16 by 16 splash animation. |

## Spray trails

The [diameter constructor](../../../src/game/effects/liquids/spray_emitter_diameter.c),
[Windmill](../../../src/game/levels/level_effect_defaults.c) and
[Dog Fish](../../../src/game/levels/level_init_dog_fish.c) all supply the same
sequence of values. The first two angles and their ranges take
eight bytes. Six floats give the start and the displacement.
One random fraction scales all three components of that displacement.
The active emitter keeps the copied data at +0x10. Its additional
state starts at +0x60. Its ripple test uses the lower endpoint.
No liquid query sets that height.

The Dog Fish initializer stores the flat quads separately. Compare
the four writes with the [cleanup loop](../../../src/game/placed_objects/spin_wave_and_dog_fish_quads.c).
The next address is used as an end pointer here.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15008BF0` | `spray_emitter_create_across_diameter` | Converts the angles into byte turns, starts at the centre minus a radius and sets the end displacement to twice the radius. |
| `func_15189900` | `spray_emitter_create` | Creates a type 0x1A, copies the 0x50-byte spray parameters, looks up the spatial leaf at the midpoint and saves the lower endpoint height. |
| `func_15189A00` | `spray_emitter_update` | Checks visibility and periodically tests the cameras. Accumulates a rate over time, then gives each new trail a position, width, velocity, gravity and lifetime. |
| `func_15189EBC` | `spray_trail_check_water` | Secondary motion slot 10. Below the saved height the tail can create a ripple. It then selects motion 4 to shrink the trail. |
| `func_1500F290` | `dog_fish_create_animated_quad` | The Dog Fish initializer calls this four times. Sets texture 0x38 and a random frame step for a flat quad with both extents 110. |
| `D_800D98D0` | `gDogFishAnimatedQuads` | Stores those four quad pointers. The cleanup loop ends at the next word after the fourth. |
| `func_150C522C` | `dog_fish_destroy_animated_quads` | Walks the four pointers, destroys non-null effects and clears each entry. |

## Actor trails

The [actor event command](../../../src/game/events/event_actor.c)
uses subcommand 0x17 to choose between the
[two list walks](../../../src/game/effects/trails/actor_trail_emitters.c). The destroy
path assigns the owner before testing it. Passing an owner does
not restrict removal to that actor.

In [actor_update_model_box_points](../../../src/game/actors/actor_look_targets.c)
the first two matrix axes are scaled by half-width and height.
Adding and subtracting the width vector gives the two triples at
actor offsets 0x1AC and 0x1B2. The third axis supplies the direction
bytes at 0x1B8. Motion 5 uses the X and Z bytes to orient the trail.

The existing MATCH-PENDING note in the emitter update still
applies. The names describe the live operations. The empty test
remains unresolved.

The shared Actor names follow those stores. boxFrontX, boxFrontY
and boxFrontZ are the translation plus the scaled third axis.
boxTopY uses the translation plus the height vector's Y component.
boxPointA and boxPointB are represented by separate X, Y and Z
halfwords. Point A adds the half-width vector and point B subtracts
it. Without a usable joint matrix the two triples can coincide.
boxForward is the direction scaled to signed bytes. These meanings
apply to [Actor](../../../include/types.h), independent of similarly
numbered fields in the actor extension.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518BA90` | `actor_trail_find_or_create` | Searches both effect lists for type 0x1F by actor pointer or unique ID. Chooses one of two parameter sets for supported models. |
| `func_1518BBF4` | `actor_trail_destroy_all` | A non-null owner causes a walk over both type 0x1F lists. The first condition for destroying each visited node is already true. |
| `func_1518BCD0` | `actor_trail_emitter_create` | Allocates type 0x1F, copies the 0x1C-byte settings and randomizes the two countdowns independently. |
| `func_1518BD60` | `actor_trail_emitter_update` | Checks the owner, unique ID and joint matrices. Each of its two timers can start a trail linked to a model box point. |
| `func_1518C850` | `actor_trail_emitter_event` | Event 0x2D swaps the actor reference and ID. Event zero can destroy the emitter. |
| `func_1518C0B8` | `actor_trail_grow_from_box` | Motion 5 places points relative to one of two box corners. Near capacity it adds the corner's movement to the velocity and hands off to motion 2 or 3. |
| `func_1518C540` | `actor_trail_fade` | Secondary motion 1 sets alpha to eight times the remaining timer, capped at 255. |
| `func_1518C57C` | `actor_trail_hit_ground` | Hit slot 2 makes a splash sprite at the trail tail's XZ and the supplied height. |
| `func_1518C69C` | `actor_trail_hit_water` | Water hit slot 1 places the same splash sprite and also requests a liquid ripple. |

## Timed drips

The [timed effect table](../../../src/game/effects/timed_effects.c) selects
[drip_emitter_expire](../../../src/game/effects/liquids/drip_sprites.c) at expiry
index 1. The Dog Fish initializer fills in the position, impact
height and ripple switch at +0x28. If no impact height is supplied,
the callback chooses a point 200 units below the start and turns
the ripple off.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151934B4` | `drip_sprite_update` | Entry 15 in gMovingEffectUpdateCallbacks. Grows a sprite, accelerates it downwards and can request a ripple at the supplied height before ending the animation. |
| `D_80090474` | `gDripSpriteTexture` | Entry 0x45. The expiry callback sets the 16 by 64 texture and the drip update together. |

## Radial sprites

In [radial_sprites.c](../../../src/game/effects/radial_sprites.c) the emitter and
its children have different lifetimes. The emitter's count is tested
before the first loop. The second loop runs four times. The local
feeding vy in the child creation code is a speed. The child's
lifetime has the separate constant 0x190. Mode zero can spawn a
decal and play a sound. Mode one uses sine and cosine to vary the
two scale components.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B9BF0` | `radial_sprite_emitter_create` | Type 7. Stores the count, timer, position or position pointer, velocity ranges, texture and scale settings. |
| `func_151B9CB0` | `radial_sprite_emitter_update` | Emits the configured number of sprites and four more with a higher vertical speed and wider spread. Removes the emitter when its lifetime goes negative. |
| `func_151B9690` | `radial_sprite_create` | Offsets the spawn point along a random heading. Gives the sprite horizontal velocity in that direction and stores its initial height and target scale in one word. |
| `func_151B9964` | `radial_sprite_update` | Moving effect callback zero. Pulses or shrinks the sprite, fades on descent and checks for a return to its initial height. |
| `D_800906F8` | `gRadialSpriteDecalTexture` | Index 0x13 chosen for the optional decal at the starting height in mode zero. |
| `D_800906D0` | `gRadialSpriteDecalTextureIds` | Ten frame IDs for the 64 by 64 decal texture. |
