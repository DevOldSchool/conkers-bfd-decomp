# Actor ground effects and release queues

[Names and their evidence](README.md)

These US names await review.

[actor_start_ground_effect](../../../src/game/effects/ground_effects_and_render_helpers.c) takes an
actor and an event parameter. It picks a selector by model, calls that
selector with the material effect kind and actor, then uses its result
as an index into a second table. A positive timer starts or renews an
attachment of kind 0x1A. The loop over those attachments passes their
remaining time to the handlers. Immediate handlers get zero for time.

The selector numbers below are from actor_get_effect_selector_callback_index.
Handler numbers are from the callbacks' return values and the second
table. They are two separate number spaces. Names for positions describe
the joint selected for the ground effect. They make no assumption about
which side of the model is left or right.

## Ground effect dispatch

The two selectors using the Outside Molehole test are in
[conker_ground_effects.c](../../../src/game/effects/ground/conker_ground_effects.c) and
[shc_soldier_ground_decal.c](../../../src/game/effects/ground/shc_soldier_ground_decal.c). The latter can
return 6 or 3. Neither implies a call to handler 13. The name of
handler 13 below is based on its actual joint probe.

The liquid emission packet is laid out as the two arguments to
[liquid_trail_emit](../../../src/game/effects/particle_spread_and_emission.c). The first
eight bytes are yaw and pitch ranges. The part at +8 has the
[position and value pairs](../../../include/game_effects.h)
of LiquidTrailEmission. The two scales multiply the width and
speed pairs separately.

[liquid_trail_create](../../../src/game/effects/liquids/liquid_effects.c) stores
the two scale values as gravity and width. Its four other inputs
give the trail capacity, alpha, fade start and fade rate. The
direction vector is built with a speed drawn from its own pair.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008A084` | `gActorGroundEffectSelectors` | Twelve entries indexed by actor_get_effect_selector_callback_index. Slot 11 is null. |
| `D_8008A0B4` | `gActorGroundEffectHandlers` | Twenty records of a handler and a time. The entry reached through the selector is also the one indexed by the timer payload. |
| `D_800A5200` | `gMoleholeGroundEffectZones` | IDs 0x402E through 0x4033 copied for the six-zone test used by both selectors in Outside Molehole. |
| `func_151420F8` | `actor_in_molehole_ground_effect_zone` | Tests zone_find_first_actor_hit against the six copied IDs and returns whether any matched. |
| `func_15142180` | `ground_effect_emit_liquid_trails` | Sends the angle block and position block to liquid_trail_emit. The decal handlers pass the liquid kind and the ground hit object. |
| `func_15146970` | `conker_select_ground_effect` | Selector 0 covers the Conker models. Maps kinds 0 through 8, with a zone check for kind 6 and a level check for kind 1. |
| `func_150C1A2C` | `rock_select_ground_effect` | Selector 1 for Rockman and Rockwoman returns 7. |
| `func_150D8A20` | `big_big_guy_select_ground_effect` | Selector 2 for Big Big Guy returns 8. |
| `func_150BAA00` | `hay_covered_haybot_select_ground_effect` | Selector 3 for the hay-covered model returns 9. |
| `func_150B2480` | `haybot_select_ground_effect` | Selector 4 for the exposed Haybot returns 10. |
| `func_150CB1E0` | `buga_select_ground_effect` | Selector 5 for Buga the Knut returns 11. |
| `func_151AF6C0` | `dinosaur_select_ground_effect` | Selector 6 for Dino Baby, Fangy and Red Dinosaur returns 12. |
| `func_150EB030` | `shc_soldier_select_ground_effect` | Selector 7. For kind 1 in Outside Molehole selects 6 inside the zones or 3 outside, otherwise declines. |
| `func_150F237C` | `experiment_select_ground_effect` | Selector 8 for The Experiment returns 14. |
| `func_150BEAA8` | `bugger_lugs_select_ground_effect` | Selector 9 returns 17 for kinds 0 and 1. |
| `func_150BED28` | `cow_select_ground_effect` | Selector 10 returns 18 for kinds 0 and 1. |

## Foot positions and timed ground marks

The [Conker handlers](../../../src/game/effects/ground/conker_ground_effects.c) use the
same event parameter as the joint probe. Decal numbers here are
the first argument to ground_decal_create. Liquid numbers are the
indices in the [texture table](../../../src/game/effects/liquids/liquid_effects.c).
The distinct timers in the handler table explain the reciprocals
of 85 and 130 in the decal calls.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15146890` | `conker_get_ground_effect_point` | Event value 1 takes joint 19 and 2 takes joint 23. Optionally searches for ground from 10 above to 50 below. |
| `func_15146BB8` | `conker_ground_decal_11` | Handler 0 selects the first texture of the pair. |
| `func_15146BD8` | `conker_ground_decal_12` | Handler 1 selects the second. |
| `func_15146BF8` | `conker_ground_decal_pair` | Creates ground decal 11 or 12, scales by timer over 130 and adds liquid trails of kind 2 for timers at least 115. |
| `func_15146A98` | `conker_ground_particle_burst` | Handler 2 builds a kind 3 particle burst at the selected joint. |
| `func_15146D60` | `conker_ground_decal_10` | Handler 3 passes texture 10 and scales by the remaining fraction of 85 ticks. |
| `func_15146E84` | `conker_ground_liquid_splash` | Handler 4 picks a liquid from the level, emits trails early and randomly makes a splat or splash sprite at the ground height. |
| `func_15147040` | `conker_ground_dust_ring` | Handler 5 calls arc point callback 22 at 5 to 15 points around the joint. |
| `func_15147318` | `conker_ground_liquid_decal_0` | Handler 6 takes the texture callback at index 0 and emits kind 0 trails. |
| `func_15147478` | `conker_ground_liquid_decal_6` | Handler 15 takes the texture callback at index 6 and emits kind 6 trails. |
| `func_151475D8` | `conker_ground_liquid_decal_11` | Handler 16 takes the texture callback at index 11 and emits kind 11 trails. |
| `D_8008FD1C` | `gLiquidSplatTextureCallback6` | At gLiquidSplatTextureCallbacks + 6 words, points to liquid_pick_splat_texture_kind_6. |
| `D_8008FD30` | `gLiquidSplatTextureCallback11` | At gLiquidSplatTextureCallbacks + 11 words, points to liquid_pick_splat_texture_kind_11. |
| `func_150EAF50` | `ground_effect_get_joint_33_or_29` | Handler 13 takes joint 33 for event 1 and 29 for 2, with the same optional ground test. |
| `func_150EB090` | `ground_decal_at_joint_33_or_29` | Handler 13 places decal 10 with a scale proportional to the timer over 85. |
| `func_150BE9B0` | `bugger_lugs_get_ground_effect_point` | Handler 17 probes under joint 23, 20, 12 or 16 for events 4, 5, 6 or the default. |
| `func_150BEACC` | `bugger_lugs_ground_decal` | Handler 17 places decal 11 at 3.177 times the remaining fraction of 85 and emits kind 2 trails for timers at least 76. |
| `func_150BEC30` | `cow_get_ground_effect_point` | Handler 18 uses joints 25, 22, 12 and 16, with the same vertical range. |
| `func_150BED4C` | `cow_ground_decal` | Handler 18 places decal 11 at twice the remaining fraction of 85 and uses the same early trail condition. |

## Immediate ground effects

The actor model identifies these handlers even when a selector
ignores both its arguments. Other callers can also invoke a handler
directly. For example the [cutscene event code](../../../src/game/cutscenes/cutscene_events.c)
calls both Haybot handlers.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C19C0` | `rock_get_ground_effect_point` | Event 1 takes joint 24 and 2 takes joint 21. |
| `func_150C1A40` | `rock_ground_effect` | Handler 7 takes the point above, creates an expanding quad and emits model effects. |
| `func_150D88E0` | `big_big_guy_get_ground_effect_point` | Transforms a local point through joint 18, 21, 15 or 24, chosen by events 3 through 6. |
| `func_150D8A34` | `big_big_guy_ground_effect` | Handler 8 uses that point and creates an expanding quad four units above the actor's ground height. |
| `func_150BA930` | `haybot_get_ground_effect_point` | Takes the actor's X and Z and prefers ground Y to actor Y. Optionally checks the ground over a 200-unit span. |
| `func_150BAA14` | `hay_covered_haybot_ground_effect` | Handler 9 applies rumble and camera shake, then creates a quad and arc effects if ground was found. |
| `func_150B2494` | `haybot_ground_effect` | Handler 10 runs arc callback 7 at ground height and creates rumble and light. |
| `func_150F22D0` | `experiment_get_ground_effect_point` | Events 3 through 8 select six joints at intervals of four, from 41 to 61. Transforms the same local offset through each. |
| `D_800A1920` | `gExperimentGroundSparkOffset` | Point (0, -45, 0) passed to matrix_transform_offset. |
| `func_150F2390` | `experiment_ground_sparks` | Handler 14 calls spark_burst_create on that point. |

## Marks on the ground and their arc callbacks

[Buga](../../../src/game/effects/ground/buga_ground_effects.c) and
[the dinosaurs](../../../src/game/effects/ground/dinosaur_ground_effects.c) pass different
second update indices to beam_effect_create_on_ground. They differ
in how growth ends and when fading starts. Both use an extra eight
bytes at +0x128. The two similar quad fades are named by their
[own slots](../../../src/game/effects/quad_and_beam_effects.c). Those slots alone
do not establish which actor owns a quad.

[arc_run_point_callback](../../../src/game/effects/beams/arc_point_callbacks.c) passes
the point in arguments 3 to 5, then the centre and the angle.
The texture 0x29 particles here are dust by their ground emission,
outward motion, and the same sprite in
[actor_joint_dust_pair_update](../../../src/game/effects/ground/joint_dust_pair.c).
Other effects also use that texture. The heavy footstep emits points
5 and 6 in [heavy_footstep.c](../../../src/game/effects/ground/heavy_footstep.c).
The two Buga clouds are distinct despite the colour argument of
the second call. Point 15 never reads that colour.

The final argument of each point callback goes to the sprite or
model constructor. Following the wrappers to
[effect_create](../../../src/game/effects/effect_dispatch_and_lifetime.c) shows this is the
key at +0x0C. effect_destroy_by_key compares it with the event
subject on events 15 and 16. The liquid trail path passes the same
argument via trail_effect_create_with_motion and trail_effect_create.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150CB0E0` | `buga_get_ground_effect_point` | Transforms the offset for joint 40 or 47. The optional ground probe starts 100 above and ends 500 below the result. |
| `D_800A05EC` | `gBugaJoint40GroundOffset` | The first event uses this offset of -7 along local X. |
| `D_800A05E0` | `gBugaJoint47GroundOffset` | The second uses +7. |
| `func_150CB1F4` | `buga_ground_effect` | Handler 11 uses textures 0x4C and 0x4B, places a beam on the ground, queues it and emits arcs 14 and 15. |
| `func_150CBA30` | `buga_ground_mark_update` | Second beam update 23 grows both extents while a separate duration is positive and fades once timer flag 1 is set. |
| `func_150CB7CC` | `quad_effect_fade_32_slot_10` | Quad update 10 caps alpha at eight times the timer below 32. |
| `func_151AF5C0` | `dinosaur_get_ground_effect_point` | Takes joint 32 or 25 and applies the corresponding offset before the optional ground test. |
| `D_800AA0FC` | `sDinosaurJoint32GroundOffset` | First event transforms (19, 0, 25) at joint 32. |
| `D_800AA0F0` | `sDinosaurJoint25GroundOffset` | Second transforms (-19, 0, 25) at joint 25. |
| `func_151AF6D4` | `dinosaur_ground_effect` | Handler 12 places texture 0x50 at ground height with its timer already running and emits arc 16. |
| `func_151AFC08` | `dinosaur_ground_mark_update` | Second beam update 22 grows while the beam timer exceeds the tail threshold and fades below 32. |
| `func_151AFBD4` | `quad_effect_fade_32_slot_11` | Quad update 11 has the same cap as slot 10. This is a separate body. |
| `func_151470FC` | `arc_point_conker_ground_dust` | Point 22 creates a texture 0x29 sprite and appends damping 0.94 for sprite update 10. |
| `func_150BAFEC` | `arc_point_heavy_footstep_dust` | Point 5 uses the same texture, sizes from 800, and damping 0.95 for sprite update 2. |
| `func_150BB260` | `heavy_footstep_dust_update` | Sprite update 2 multiplies X and Z velocity by the factor at +0xA8 once per tick. |
| `func_150BB498` | `arc_point_heavy_footstep_fragment` | Point 6 throws model 31 along the arc angle with gravity, X and Z spin and model update 1. |
| `func_150CBABC` | `arc_point_buga_ground_dust` | Point 14 uses texture 0x29 and damping 0.962 for sprite update 7. |
| `func_150CBCE0` | `buga_ground_dust_update` | Sprite update 7 applies the factor after the sprite to X and Z velocity for each tick. |
| `func_150CB800` | `arc_point_buga_ground_fragment` | Point 15 emits model 32 with a random launch pitch, gravity and spin. Selects model update 2. |
| `func_150CBE88` | `model_effect_move_with_gravity_and_spin` | Model update 2 applies velocity, half the gravity times the squared time step to Y, then gravity to velocity and all three rotation speeds. |
| `func_151AFC88` | `arc_point_dinosaur_ground_dust` | Point 16 creates a texture 0x29 sprite with damping 0.949 for sprite update 6. |
| `func_151AFEA4` | `dinosaur_ground_dust_update` | Sprite update 6 reads the factor after the sprite and damps X and Z once per tick. |

## Queues for ground marks

In [effect_queue.c](../../../src/game/effects/effect_queue.c) the update
and push paths agree on the direction of both links. The entry
constructor covers the same bytes through integer members. The
release callback receives the payload. It is the entry that the
queue itself destroys. Timeout is shared by the entire queue.
A new push resets it. After it goes negative the update removes
one entry per call and leaves the timer negative. The heavy
footstep queue therefore evicts on capacity while the Buga queue
can also drain on timeout.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518AADC` | `effect_queue_create` | Allocates type 0x1D and initializes capacity, both timer fields, flags and an empty list. |
| `func_1518AB60` | `effect_queue_entry_create` | Allocates type 0x1E and stores the payload and release callback index between empty links. |
| `func_1518ABD0` | `effect_queue_push` | Appends to the newest end, resets the timer and removes the oldest entry if over capacity. Also runs the release callback on failure. |
| `func_1518AA10` | `effect_queue_update` | For a nonempty queue removes the oldest entry when the timer is already negative. Otherwise flag 1 enables a countdown by gFrameTicks. |
| `D_8008D5C0` | `gEffectQueueReleaseCallbacks` | Slot zero is null. Slots 1 and 2 start the timer for the two kinds of mark. |
| `func_15012470` | `heavy_footstep_queue_init` | Creates a four-entry queue with countdown disabled. |
| `D_80088750` | `gHeavyFootstepQueue` | Holds the queue passed the quad created on the hit triangle in actor_create_heavy_footstep. |
| `func_150BB408` | `heavy_footstep_mark_start_fade` | Release 1 sets the timer and fade threshold to 50, the rate to 5 and the update callback to 6. |
| `func_150BB450` | `quad_effect_fade_from_tail` | Quad update 6 multiplies the timer by the rate in the extra four bytes and caps alpha below the stored threshold. |
| `func_15008B90` | `buga_ground_effects_init` | Calls the Buga queue initializer during effect setup. |
| `func_15008BB0` | `buga_ground_mark_queue_init` | Creates a queue of 12 entries with a 1000-tick timeout and countdown enabled. |
| `D_800D98E0` | `gBugaGroundMarkQueue` | Passed the ground beam and release index 2 by buga_ground_effect. The address also marks the end of the four Dog Fish quad slots. |
| `func_150CBF5C` | `buga_ground_mark_start_fade` | Release 2 sets timer flag 1 and the 32 ticks used by the beam update. |

## Detaching the actor timer

The timer created by actor_start_effect_handler uses callback set
0x32. In the [timer tables](../../../src/game/effects/timed_effects.c), both
free hooks and timed_effect_actor_event occupy that index. The
unprototyped dispatch and existing casts are unchanged.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15141970` | `ground_effect_timer_detach` | Passes the object and the actor at word 11 to actor_detach_effect. The owner follows the handler index at +0x28. |
| `func_15141990` | `ground_effect_timer_free_later` | Slot 50 of the deferred free table calls the detach helper. |
| `func_151419B0` | `ground_effect_timer_free` | Slot 50 of the free table calls the same helper. |
