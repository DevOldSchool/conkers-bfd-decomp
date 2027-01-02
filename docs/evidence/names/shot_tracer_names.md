# Shot tracers, bullet sweeps and surface impacts

[Names and their evidence](README.md)

These US names await review.

Three paths meet at impact effects. A tracer draws a strip along a
shot and can cast against the world or test actors. A sweep moves
a point over the ground and calls bullet_create. A bullet is a beam
with its own path record, hit flags and end callback. The class
numbers and callback slots below are from the
[effect table](../../../src/game/effects/effect_dispatch_and_lifetime.c).

## Tracer strip and emitter

In [shot_tracer.c](../../../src/game/weapons/shot_tracer.c) movement
multiplies +0xA8 by gFrameTicks. The next float is checked for
zero before a target-distance comparison. The draw uses +0xBC
and +0xC0 as half-width and strip length. It adds and
subtracts a scaled normal for each endpoint. The byte at +0xDB
starts at zero and the draw writes one. While it is clear the
update halves all three components of the direction.

Attach mode transforms two triples through a joint. It starts the
pulse timer at minus the idle time. On crossing that limit the timer
returns to the active time. A separate byte controls which pulses
can emit a travelling shot. The [actor callbacks](../../../src/game/animation/actor_animation_events.c)
and [joint pair](../../../src/game/effects/windmill_and_cutscene_effects.c) provide the offsets.
The animation check compares +0xE0 with the owner's animation ID
and accepts -1 for no restriction.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E1AB0` | `shot_tracer_create` | Allocates 0x100 bytes of type 11. Computes yaw and pitch from two points and fills the texture coordinates of both quads. |
| `func_150E1D14` | `shot_tracer_update` | Advances the point, optionally tests actors along the step and clips the strip to the remaining distance. Attached mode can emit separate tracers. |
| `func_150E28DC` | `shot_tracer_draw` | Offsets the strip endpoints on each side of a camera cross product, loads the selected texture and emits two triangles. |
| `D_800889E0` | `gShotTracerSetupDL` | Class 11 start list clears culling and lighting and selects the RGBA decal combiner. |
| `func_150E2DA4` | `shot_tracer_pass_display_list` | Returns the display list cursor unchanged. The post hook passes the view index as the second argument. |
| `func_150E2F90` | `shot_tracer_post_draw` | Class 11 post hook. Forwards the cursor and view to the pass-through helper. Its own C definition returns void. |
| `func_150E2FC0` | `shot_tracer_event` | On event 45 swaps the owner and the accompanying actor key in either direction. |
| `func_150E2DB4` | `shot_tracer_attach` | Uses the two joint-local points, active and inactive times, lifetime and actor test flag with half-width 40 and length 400. |
| `func_150E2EA4` | `shot_tracer_attach_sized` | Exposes half-width, length and travel speed as well. Both attach helpers select texture 0x27 and set mode 1. |
| `D_800D9960` | `gPlayerShotImpacts` | A 28-byte record for each player. A match on yaw and pitch reuses the point, normal and ricochet chance. |
| `func_150AFE64` | `actor_fire_joint_2_or_3_tracers` | Transforms the two points at local Z -20 and -150 and also attaches the short-lived emitter to the same joint. |
| `func_1506F8F0` | `actor_callback_tracer_joint_20_x482` | Attaches a five-tick tracer starting at local X 482 on joint 20. |
| `func_1506F9C0` | `actor_callback_tracer_joint_20_x241` | The same joint and timing with the two X values shifted down by 241. |
| `func_1506FA90` | `actor_callback_tracer_joint_26` | Attaches to joint 26 with local points (-181, -218, -1) and (-681, -584, -2). |
| `func_1506FD30` | `actor_callback_tracer_joint_1` | Attaches at local Z 345 and 414 on joint 1, with actor tests enabled and travel speed 50. |

## Passing fire near the camera

[Outside Molehole](../../../src/game/levels/level_update_outside_molehole.c) calls the
[tracer update](../../../src/game/weapons/molehole_tracers.c). The
[ground sampler](../../../src/game/weapons/camera_shot_impacts.c) uses the same
intensity. These names describe the enabled branch. The code here
does not establish when the switch is set in play.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E5AE0` | `molehole_update_tracers` | Advances the intensity cycle, scatters impacts at the current intensity and sends tracers between points on a circle of radius 3000 about camera zero. |
| `D_80088A04` | `gMoleholeTracersActive` | Only value 1 enters the update. The decay path clears it when intensity runs out. |
| `D_800D9A10` | `gMoleholeTracerCycleTicks` | Advances by gFrameTicks. Above 130 resets to a nonpositive random value. Above 30 permits the intensity to rise. |
| `D_800D9A0C` | `gMoleholeTracerTargetIntensity` | The rise path adds twice the tick count while intensity is below this value. |
| `D_800D9A14` | `gMoleholeTracerIntensity` | Controls the number of ground tests and the count and chance of tracer creation. |
| `D_800D9A04` | `gMoleholeTracerHeadingDegrees` | Both angles are centred here. One gets 180 added before conversion to radians. |
| `D_800D9A08` | `gMoleholeTracerSpreadDegrees` | The sampled offset is twice a random remainder minus this value. |
| `func_150E41C0` | `shot_impacts_update_camera_center` | Projects 500 from camera zero using pitch and yaw and stores the three integer components. |
| `D_800D99F0` | `gCameraShotImpactCenter` | The random ground queries offset X and Z from this point. |
| `func_150E42F8` | `shot_impacts_sample_ground` | Looks up the ground triangle and material at the sampled X and Z. Requests strength 0 impacts for nonzero kinds. |
| `func_150E4514` | `shot_impacts_scatter_near_camera` | Updates the centre and requests one ground sample per 30 units of intensity. |

## Sweep handles and shot emission

The [command dispatcher](../../../src/game/events/event_effect.c) decodes
the handle with a right shift of six before passing it to the
[lookup or stop function](../../../src/game/effects/fire/ground_fire_sweep.c). When
there is no free slot a new object still gets index zero and is
returned without being put in the table. Handle 1 is therefore
ambiguous in that case. The position query checks the table.
The stop function walks the lists.

In [bullet_create](../../../src/game/weapons/bullet_motion_and_hits.c), argument 20
is the end callback and argument 21 is the hit flag word at +0xA4
of the payload. The sweep sends index 1 for the first successful
bullet in an update without a tracking position, otherwise 2.
[bullet_damage_actor](../../../src/game/weapons/gunfire_and_explosion_effects.c) adds flags
to that word for actor_take_hit.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E3020` | `ground_fire_sweep_create` | Creates type 0x27 with its start, target, speed and optional source and tracking inputs. Looks for a free slot among eight. |
| `D_800D99D0` | `gGroundFireSweeps` | Eight pointers, cleared together at setup. Position lookup checks both the bounds and the object's type. |
| `func_150E3208` | `ground_fire_sweep_between_points` | Divides the approximate distance by a duration for speed. Returns the slot plus one on allocation. |
| `func_150E32D0` | `ground_fire_sweep_toward_actor` | Supplies the actor to track and a speed, with no position pointer. |
| `func_150E3340` | `ground_fire_sweep_follow_position` | Uses the supplied source, start, target position pointer and timer for the cutscene path. |
| `func_150E3414` | `ground_fire_sweep_toward_actor_with_sound` | Supplies a source and a start as well as an actor and starts dynamic sound 0x2D0. |
| `func_150E33CC` | `ground_fire_sweep_sound_callback` | Callback passed at that start. A non-null value is posted with cue 2. |
| `func_150E3514` | `ground_fire_sweep_destroy` | Clears only its own slot. Stops the sound when present, plays 0x2D7 at the source and destroys the effect. |
| `func_150E35DC` | `ground_fire_sweep_stop` | Walks both groups of type 39, stopping objects matching the one-based handle, or all for zero. |
| `func_150E36BC` | `ground_fire_sweep_get_position` | Writes the three position coordinates only for a live sweep in the requested slot. |
| `func_150E3738` | `ground_fire_sweep_update` | Tracks an actor, a supplied point or a fixed target. Finds ground for bullet_create and accounts for source flashes separately. |
| `func_15103254` | `muzzle_flash_sprite_create` | Used at the source by the sweep and by muzzle_flash_create. Picks a texture and sets both half extents, alpha, timer and view mask. |
| `D_80088BD0` | `gMuzzleFlashSpriteTextures` | The four texture indices 96 through 99 selected by the low two random bits. |

## Surface effects

In [shot_impact_particles.c](../../../src/game/weapons/shot_impact_particles.c) the first
material field selects the upright sprite and the second selects
the decal. Strength scales the decal size and indexes a pair of
sprite dimensions. The upright update uses indices 0x90 and 0x98
in the effect for age and frame. These are 0x80 and 0x88 in the
packet after the link and key.

The [triangle calculation](../../../src/game/collision/collision_triangle_bounds.c) stores
the plane at 0x800CC210 through 0x800CC21C. The Y calculation in
[zone_lights_and_ground_sprites.c](../../../src/game/zones/zone_lights_and_ground_sprites.c) also uses all four
coefficients. The [ground callback](../../../src/game/effects/model_effects.c)
uses the normal to reflect the velocity.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E4550` | `shot_impact_create` | Looks up the material, handles the high bit separately, selects a decal, particles, optional sparks and an upright sprite, and updates a player's ricochet chance. |
| `D_800A1070` | `gShotImpactMaterials` | Twenty records of two texture numbers, spark chance, secondary kind and size inputs. |
| `D_800A1110` | `gShotImpactSpriteSizes` | Width and height pairs for strengths 0, 1 and 2. Height also scales the secondary particles. |
| `D_800A111C` | `gShotImpactDecalScales` | The factors 0.33, 1 and 2 multiply the random size argument for decals. |
| `func_150E4928` | `placed_object_create_shot_impact` | Searches surfaces near the object, uses its single material or per-triangle material and transforms the triangle before requesting a strength 1 impact. |
| `func_150E4CBC` | `shot_impact_sprite_update` | Upright sprite callback 13 grows the height over nine ticks, then lowers alpha by 17 per tick and ends by setting frame to -1. |
| `func_150E4E04` | `shot_impact_emit_particles` | Chooses the particle source by secondary kind. Uses the triangle normal when available and can also request a model fragment. |
| `D_8009187C` | `gShotImpactKind17Texture` | Source loaded for secondary kind 17. |
| `D_800918A0` | `gShotImpactSharedTexture` | Common source for secondary kinds 4, 9 and 10. |
| `D_80090520` | `gShotImpactKind8Texture` | Source for secondary kind 8, which also has its own scale range. |
| `D_800918AC` | `gShotImpactDefaultTexture` | Fallback source for the other secondary kinds. |
| `func_150E5558` | `shot_impact_create_fragment` | Launches model 6, 8 or 7 with random rotation speed and ground callback 3. |
| `func_150E5810` | `model_effect_bounce_on_ground` | Ground callback 3 stops slow motion. Otherwise reflects velocity about the surface normal or reverses Y without a triangle, then applies damping. |
| `func_15049350` | `collision_compute_triangle_plane` | Stores the unnormalised cross product of the two edges and its dot product with the first vertex. Used by the bounce and the particle emitter. |

## Bullet end callbacks

The [table of six callbacks](../../../src/game/weapons/bullet_motion_and_hits.c) starts
with bullet_end_hit_world. The next two are in
[bullet_end_and_beam_growth.c](../../../src/game/weapons/bullet_end_and_beam_growth.c). For the other
three see [scattered_bullet.c](../../../src/game/weapons/scattered_bullet.c),
[actor_gunfire.c](../../../src/game/weapons/actor_gunfire.c) and
[electric_danger_zones.c](../../../src/game/zones/electric_danger_zones.c). The two words
passed as one-element lists supply the model index and the scale
multiplier in [model_effect_emit_from_surface](../../../src/game/effects/particle_spread_and_emission.c).
The surface effect routine can also suppress probabilities according
to the surface. The figures here describe its input arguments.
The burst packet at +0x1C has seven colour bytes followed by
alpha and its range. The word at +0x08 sets geometry. The flags
at +0x5C instead go to the sprite. The two bytes at +0x60 select
update and expiry. The caller passes a third view mask to
sprite_effect_emit, which assigns it to the packet viewMask.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E4010` | `bullet_end_area_attack` | End callback 1 calls area_attack_apply when the bullet's hit flags are nonzero, adding 0x60000. |
| `func_150E411C` | `bullet_end_sweep_impact` | End callback 2 is used for subsequent sweep shots and position tracking. Supplies four nonzero emission probabilities and both view masks set to 0xFF. |
| `func_150EC45C` | `bullet_end_full_impact` | End callback 3 requests a quad, beam and sprite burst with probability 1 and a light with probability 0. |
| `func_150FC368` | `bullet_end_impact_except_owner_view` | End callback 4 masks the beam out of the valid human owner's view and keeps the quad visible in all views. |
| `func_1510558C` | `bullet_end_hole_and_fragments` | End callback 5 creates a hole and can add sparks or emit model pieces at the hit. |
| `D_800A23A4` | `gBulletImpactFragmentModel` | Model choice 133 passed as a single-element list to model_effect_emit_from_surface. |
| `D_800A23A8` | `gBulletImpactFragmentScale` | The matching single scale, 0.1. |
| `func_151C3B0C` | `bullet_create_surface_effects` | Maps level and surface to an effect kind, then tests the quad, beam, burst and light chances. The quad and beam have separate view masks. |
| `func_150E4174` | `beam_effect_grow_by_xz_rates` | Beam update 34 adds the X and Z rates in the vector at +0x4C to width and height, scaled by the time step. |
| `func_151C2E4C` | `actor_is_other_active_actor` | Checks against the excluded actor, zero interaction state and ID 0xFF. |
| `func_151C2E94` | `actor_is_other_active_player` | Adds a player index check against 0xFF to the same predicate. |

## Actor hit spheres and ray tests

Follow the [model lookup](../../../src/game/actors/actor_hit_spheres.c)
into the pointer and count tables, in pointer order. The names of
the models follow the enumerations in
[blood.c](../../../src/game/effects/blood.c) and
[ground_effects_and_render_helpers.c](../../../src/game/effects/ground_effects_and_render_helpers.c).
Set 11 serves several different models. Set 9 has no identified
model in this table.

[shot_cast_ray](../../../src/game/actors/actor_spawning_and_shots.c) writes type 1 for
the world, 2 for the ellipsoid and 3 for the joint test. For type
3 it stores the joint at +0x56, priority at +0x58 and sphere index
at +0x5A. The joint test keeps the first hit and replaces it only
for a closer intersection of at least the current priority. It
writes the local distance again after the loop. The selected
point and the final reported distance can have different origins.
The two existing views of the ray result retain their signedness.

The 19 bytes in `gThrownObjectMoves` select attack moves. See the
[table and its explosion entry](actor_table_elements_names.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009BD30` | `gActorHitSphereModels` | Twenty-three model entries searched by actor ID. Each gives a sphere set index. |
| `D_80086C60` | `gActorHitSphereSets` | Twelve pointers. The ray and overlap tests index them by the same set number as the counts. |
| `D_8009CBCC` | `gActorHitSphereCounts` | Number of records to transform in each set. |
| `D_8009BD8C` | `gFangyHitSpheres` | Set 0 has 7 spheres for model 83. |
| `D_8009BDFC` | `gConkerHitSpheres` | Set 1 has 42 spheres shared by models 0 through 4. |
| `D_8009C3E8` | `gWiseGuyHitSpheres` | Set 2 has 43 spheres for model 59. |
| `D_8009C598` | `gTedizHitSpheres` | Set 3 has 21 spheres for models 90, 116 and 122. |
| `D_8009C288` | `gTedizVariant2HitSpheres` | Set 4 has 35 spheres for model 117. |
| `D_8009C66C` | `gShcSoldierVariantHitSpheres` | Set 5 has 42 spheres for model 128. |
| `D_8009C810` | `gUgaBugaHitSpheres` | Set 6 has 31 spheres for model 136. |
| `D_8009C948` | `gSurfPunkSunglassesHitSpheres` | Set 7 has 27 spheres for model 144. |
| `D_8009BFA0` | `gConkerBlackOutfitHitSpheres` | Set 8 has 37 spheres for model 150. |
| `D_8009BDD4` | `gActorHitSphereSet9` | Set 9 has 4 spheres and no entry in the model lookup. |
| `D_8009CA58` | `gZombieHitSpheres` | Set 10 has 37 spheres shared by models 159 and 160. |
| `D_8009C114` | `gActorHitSphereSet11` | Set 11 has 37 spheres shared by models 156, 157, 178, 180, 176 and 177. |
| `func_1508108C` | `actor_find_hit_sphere_model` | Searches the model table for the actor ID. Returns the row or -1. |
| `func_15080D20` | `actor_test_forward_sphere_attack` | Rotates a forward displacement by attacker pitch and yaw, tests the target spheres and can trigger an area attack. Returns joint plus one on overlap. |
| `func_15081574` | `actor_attack_first_sphere_model` | Scans the 25 actor slots for the requested model and outputs the first one whose sphere passes the forward test. |
| `func_1508114C` | `shot_intersect_joint_spheres` | Tests a bounding sphere, transforms each visible joint sphere, and records the chosen sphere number, joint, priority and local offset. |
| `func_15081C20` | `shot_intersect_actor_ellipsoid` | Scales Y by the radius to half-height ratio before the sphere test and converts both intersection points back. |
| `func_15081E78` | `shot_apply_hit` | Handles misses, world surfaces and both types of actor hit, with specific handling for priority 10 and a return value for each outcome. |
| `func_15081E0C` | `actor_apply_shot_part_damage` | In single player sets nonzero health to 7 and passes the priority to the part mask helper except for a distant priority 10 hit. |
| `func_1507DF10` | `actor_hide_parts_by_hit_priority` | Priorities 4 through 9 choose masks for hidden parts and joints. Each case writes the corresponding response bit. |

## Shot filters and ownership

The table has five callbacks including shot_filter_rocket at 3.
Both shot_cast_ray and shot_get_excluded_actors test the return
value before considering an actor. The excluded actor bit mask
and the callback index are separate inputs. The two active-actor
predicates above describe only their own conditions. They are
absent from this table. The [bullet event](../../../src/game/weapons/bullet_trace.c)
instead compares the stored owner by address.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FC930` | `shot_filter_exclude_models_12_23_73_8a` | Slot 0 rejects exactly model IDs 0x12, 0x23, 0x73 and 0x8A. |
| `func_150FF6B4` | `shot_filter_exclude_helmet_weasel` | Slot 1 rejects only model 0x98, the black helmet and uniform Weasel. |
| `func_151C6290` | `shot_filter_exclude_tediz_set` | Slot 2 rejects 0x5A, 0x74 and 0x7A, precisely the models sharing hit sphere set 3. |
| `func_150EF784` | `shot_filter_only_model_28` | Slot 4 accepts exactly model 0x28. |
| `func_151C4AB0` | `bullet_owner_event` | Beam event 45 replaces a matching owner pointer and key with the other event participant. |
