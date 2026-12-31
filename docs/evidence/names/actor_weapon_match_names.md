# Names of actor events, hits, guns, lights, the race and bots

[Names and their evidence](README.md) · [Actor and script names](actor_script_names.md) · [Effect names](effect_names.md)

These 582 names, 535 functions and 47 globals, come from what the code does. They
follow our conventions and wait for the maintainer's review. Each reason was read in
the C. The [recompiled game](#checked-in-the-running-game) then showed which of the
functions run and who calls them.

## Lights: zones, lamps and pulse tracks

A zone of a level names the light it wants by a number in
`gZoneLightEffectCallbacks`. "Settings row" is the row of the table that the light's
creator reads.

| Was | Name | Why |
| --- | --- | --- |
| `func_150092DC` | `zones_setup_lights` | calls zone_setup_light for every zone; once for each level load |
| `func_15009334` | `zone_setup_light` | acts on the light kinds of a zone only: makes a point light, or sets the ambient color or the default directional color |
| `func_1500A94C` | `zone_light_start_effect` | calls the entry of gZoneLightEffectCallbacks a zone names for its new light |
| `func_1500AB5C` | `zone_ambient_start_effect` | calls the entry of gZoneAmbientEffectCallbacks an ambient light zone names |
| `D_80082BFC` | `gZoneLightEffectCallbacks` | called by zone_light_start_effect with the light and the entry number |
| `D_80082D60` | `gZoneAmbientEffectCallbacks` | called by zone_ambient_start_effect |
| `func_150095D8` | `zone_light_start_swing_50` | entry 1: calls light_effect_create_swing_50 |
| `func_15009600` | `zone_light_start_flicker_20` | entry 2: calls light_effect_create_flicker_20 |
| `func_15009628` | `zone_light_start_event_set` | entries 3 to 6: a light effect without an update; only its callback set, from a small table, differs |
| `func_1500969C` | `zone_light_start_follow_object` | entry 7: calls light_effect_create_on_placed_object |
| `func_150096C4` | `zone_light_start_event_set_2` | entries 8 to 12: the same as entries 3 to 6 with another table |
| `func_15009740` | `zone_light_start_swing_127` | entry 13: calls light_effect_create_swing_127 |
| `func_15009768` | `zone_light_start_sparks_row_0` | entry 14: light_effect_create_sparks with settings row 0, no sound |
| `func_150097A4` | `zone_light_start_swing_28` | entry 15: calls light_effect_create_swing_28 |
| `func_150097CC` | `zone_light_start_sparks_with_model` | entry 16: sparks with settings row 2, and a model effect made from the light |
| `func_15009894` | `zone_light_start_loud_sparks_row_0` | entry 20: light_effect_create_sparks with settings row 0 and the spark sounds |
| `func_150098D0` | `zone_light_start_flicker_22` | entry 21: calls light_effect_create_flicker_22 |
| `func_150098F8` | `zone_light_start_color_pulse_row_1` | entry 22: light_effect_create_color_pulse with settings row 1 |
| `func_15009944` | `zone_light_start_flicker_row_1` | entry 23: light_effect_create_flicker with settings row 1 |
| `func_15009990` | `zone_light_start_cycle` | entries 24 to 27: light_effect_create_cycle; the phase callbacks and the placed object come from tables |
| `func_15009AA0` | `zone_light_start_flashes_row_1` | light_effect_create_flashes with settings row 1 |
| `func_15009AEC` | `zone_light_start_flicker_row_2` | light_effect_create_flicker with settings row 2 |
| `func_15009B38` | `zone_light_start_flicker_row_20` | light_effect_create_flicker with settings row 20 |
| `func_15009B84` | `zone_light_start_flicker_row_3` | light_effect_create_flicker with settings row 3 |
| `func_15009BD0` | `zone_light_start_pulse_track_90` | adds a pulse track and a light whose range follows it by up to 90 |
| `func_15009C7C` | `zone_light_start_pulse_track_50` | adds a pulse track and a light whose range follows it by up to 50 |
| `func_15009F74` | `zone_light_start_pulse_track_60` | adds a pulse track and a light whose range follows it by up to 60 |
| `func_15009D28` | `zone_light_start_swing_row_1` | light_effect_create_swing with settings row 1 |
| `func_15009D6C` | `zone_light_start_swing_row_2` | light_effect_create_swing with settings row 2 |
| `func_15009DB0` | `zone_light_start_flicker_row_4` | light_effect_create_flicker with settings row 4 |
| `func_15009DFC` | `zone_light_start_flicker_row_5` | light_effect_create_flicker with settings row 5 |
| `func_15009E48` | `zone_light_start_loud_sparks_row_1` | light_effect_create_sparks with settings row 1 and sound |
| `func_15009E84` | `zone_light_start_swing_row_3` | light_effect_create_swing with settings row 3 |
| `func_15009EF4` | `zone_light_start_switched_sparks_row_3` | loud sparks with settings row 3 and callback set 0x23, whose events 0x27 and 0x28 switch the light off and on |
| `func_15009F30` | `zone_light_start_switched_swing_row_4` | a swing with settings row 4 and callback set 0x24, whose events switch the light the other way round |
| `func_1500A028` | `zone_light_start_swing_row_5` | light_effect_create_swing with settings row 5 |
| `func_1500A06C` | `zone_light_start_swing_row_6` | light_effect_create_swing with settings row 6 |
| `func_1500A0B0` | `zone_light_start_flicker_row_7` | light_effect_create_flicker with settings row 7 |
| `func_1500A0FC` | `zone_light_start_flicker_row_9` | light_effect_create_flicker with settings row 9 |
| `func_1500A148` | `zone_light_start_flicker_row_10` | light_effect_create_flicker with settings row 10 |
| `func_1500A194` | `zone_light_start_flicker_row_11` | light_effect_create_flicker with settings row 11 |
| `func_1500A1E0` | `zone_light_start_loud_sparks_row_4` | light_effect_create_sparks with settings row 4 and sound |
| `func_1500A21C` | `zone_light_start_swing_row_7` | light_effect_create_swing with settings row 7 |
| `func_1500A260` | `zone_light_start_flashes_row_2` | light_effect_create_flashes with settings row 2 |
| `func_1500A2F4` | `zone_light_start_fade` | light_effect_create_fade with one of two selectors |
| `func_1500A33C` | `zone_light_start_swing_row_8` | light_effect_create_swing with settings row 8 |
| `func_1500A380` | `zone_light_start_swing_row_9` | light_effect_create_swing with settings row 9 |
| `func_1500A3C4` | `zone_light_start_flicker_row_15` | light_effect_create_flicker with settings row 15 |
| `func_1500A410` | `zone_light_start_swing_row_10` | light_effect_create_swing with settings row 10 |
| `func_1500A454` | `zone_light_start_sparks_row_5` | light_effect_create_sparks with settings row 5, no sound |
| `func_1500A490` | `zone_light_start_swing_row_11` | light_effect_create_swing with settings row 11 |
| `func_1500A4D4` | `zone_light_start_swing_row_12` | light_effect_create_swing with settings row 12 |
| `func_1500A518` | `zone_light_start_swing_row_13` | light_effect_create_swing with settings row 13 |
| `func_1500A55C` | `zone_light_start_color_pulse_row_1_again` | the same calls as zone_light_start_color_pulse_row_1, a second entry |
| `func_1500A5A8` | `zone_light_start_flicker_row_17` | light_effect_create_flicker with settings row 17 |
| `func_1500A5F4` | `zone_light_start_flicker_row_18` | light_effect_create_flicker with settings row 18 |
| `func_1500A640` | `zone_light_start_flicker_row_19` | light_effect_create_flicker with settings row 19 |
| `func_1500A68C` | `zone_light_start_flicker_row_21` | light_effect_create_flicker with settings row 21 |
| `func_1500A6D8` | `zone_light_start_pendulum` | light_effect_update_pendulum on a placed object with fixed lengths |
| `func_1500A79C` | `zone_light_start_flicker_row_22` | light_effect_create_flicker with settings row 22 |
| `func_1500A7E8` | `zone_light_start_long_pendulum` | the same with another object table and a length of 400 |
| `func_1500A8C8` | `zone_light_start_sparks_row_6` | light_effect_create_sparks with settings row 6, no sound |
| `func_1500A904` | `zone_light_start_loud_sparks` | light_effect_create_sparks with sound; the settings row comes from the entry number |
| `func_1516127C` | `light_effect_create_swing_50` | a light whose range swings 40 either side of 50, from a random phase (update entry 1) |
| `func_15161494` | `light_effect_create_swing_127` | a light whose range swings 100 either side of 127 (update entry 1) |
| `func_15161540` | `light_effect_create_swing_28` | a light whose range swings 27 either side of 28, from a random phase (update entry 1) |
| `func_15161334` | `light_effect_create_flicker_20` | a light with update entry 2, the random change of range, and fixed values that start with 20 |
| `func_15162034` | `light_effect_create_flicker_22` | the same with fixed values that start with 22 |
| `func_15161408` | `light_effect_create_on_placed_object` | a light with update entry 3, on placed object 0xF9 |
| `func_151615F8` | `light_effect_create_sparks` | makes a light with update entry 4 and one of nine peak ranges |
| `func_151607A4` | `light_effect_update_sparks` | update entry 4: at random moments one to five short flashes that rise to a peak and stop |
| `func_15160954` | `light_spark_start` | picks speed and delay of the next flash and plays the spark sound if the light has one |
| `func_151618BC` | `spark_play_sound` | plays one of ten sounds at a position |
| `func_15160600` | `light_effect_update_tuned_range` | update entry 0: takes the range from the tuning value "scale" |
| `func_151619A0` | `light_effect_create_on_cutscene_track` | makes a light with update entry 9 for the cutscene track given |
| `func_15161A68` | `light_effect_follow_cutscene_track` | update entry 9: position, color and range from a cutscene track |
| `func_15161E24` | `light_effect_create_on_actor` | makes a light at an actor with update entry 10 and the owner data |
| `func_15161F4C` | `light_effect_actor_event` | event entry of lights on an actor: event 0 destroys the light, event 0x2D moves it to the other actor, then its own callback |
| `func_15163FEC` | `light_effect_joint_event` | the same for lights on a joint |
| `func_15164134` | `light_effect_ray_event` | the same for lights with a ray |
| `func_151640C0` | `light_effect_joint_destroy_event` | joint event entry 1: event 0x29 destroys the light of the actor named |
| `func_151643A8` | `light_effect_ray_set_hidden_event` | ray event entry 1: events 0x40 and 0x41 set and clear one flag |
| `func_15162EF8` | `light_cycle_turn_on` | phase callback 0: sets the flag of the placed object and sends event 0x24 to the beam effects |
| `func_15162F50` | `light_cycle_turn_off` | phase callback 1: clears the flag and sends event 0x25 |
| `func_15163414` | `light_effect_create_at_pointers` | makes a light that reads its position through three pointers |
| `func_15163504` | `light_effect_follow_pointers` | update entry 14: copies the position from three pointers, then an update of its own |
| `func_151635A8` | `light_effect_pointers_event` | event entry of the same lights: calls the event table |
| `D_8008B36C` | `gLightEffectPointersUpdateCallbacks` | called by light_effect_follow_pointers |
| `D_8008B370` | `gLightEffectPointersEventCallbacks` | called by light_effect_pointers_event |
| `func_15163704` | `light_effect_update_half_swing` | update entry 15: one half turn of the sine change of range, then the light ends |
| `func_151638E0` | `light_effect_follow_pulse_track` | update entry 16: range from the level of a pulse track |
| `func_1516387C` | `light_effect_create_with_settings` | fills the settings from its arguments and calls light_effect_create_with_light |
| `func_1516381C` | `light_effect_create_without_update` | a light effect with only a callback set |
| `func_15163B98` | `light_effect_swing_with_object` | update entry 17: the swing, until its placed object is disabled |
| `func_15163BE8` | `light_effect_create_swing_at_joint` | makes a green light at joint 1 of an actor that swings with settings row 6 |
| `func_15163CD0` | `light_effect_swing_at_joint` | joint entry 0: the swing for that light |
| `func_151639D0` | `light_effect_switch_event` | event entry 35: event 0x27 turns the light off, 0x28 turns it on |
| `func_15163A18` | `light_effect_inverse_switch_event` | event entry 36: event 0x27 turns the light on, 0x28 turns it off |
| `func_151643F8` | `light_effect_follow_object_point` | update entry 21: calls light_move_to_object_point |
| `func_1516441C` | `light_move_to_object_point` | puts the light at a point of a placed object |
| `func_151903D0` | `light_effect_flicker_on_actor` | update entry 18: flicker and light_move_to_actor |
| `func_15190400` | `light_effect_destroy_with_actor_event` | event entry 37: event 0 of its actor destroys the light |
| `func_15108850` | `swinging_lamp_create` | makes the mesh of a hanging lamp and the light of update entry 8; entry 19 of the zone light table |
| `func_15108E10` | `swinging_lamp_update_light` | update entry 8: puts the light where a ray from the lamp's tilted axis meets the level |
| `func_15009870` | `zone_light_start_swinging_lamp` | entry 19: calls swinging_lamp_create; the front end has the one light that uses it |
| `func_151B8DB0` | `swinging_beam_lamp_create` | makes a swinging lamp model with a light and a beam at one of a few fixed places |
| `func_15009818` | `zone_light_start_swinging_beam_lamp_0` | swinging_beam_lamp_create with place 0 |
| `func_15009844` | `zone_light_start_swinging_beam_lamp_1` | swinging_beam_lamp_create with place 1 |
| `func_1500A2AC` | `zone_light_start_swinging_beam_lamp` | swinging_beam_lamp_create with place 2 to 5 |
| `func_151B9214` | `swinging_beam_lamp_swing` | model update entry 9: sine swing whose size and speed return to their targets |
| `func_151B9408` | `swinging_beam_lamp_update_light` | light update entry 7: light and beam follow the tilted model |
| `func_150F25A0` | `light_effect_follow_model_tilt` | light update entry 22: a point 495 below the tilted model effect |
| `func_15187EC0` | `pulse_track_add` | takes the next of five records of gPulseTracks: kind, rate and two colors; -1 when all are used |
| `func_15187F90` | `pulse_tracks_reset` | clears gPulseTracks and the count; called at level load |
| `func_15187FC0` | `pulse_track_get_color` | copies the current color of a pulse track |
| `func_15188010` | `pulse_track_get_level` | copies the level, 0 to 1, of a pulse track |
| `func_1518804C` | `pulse_track_set_level` | stores a level, limited to 0 to 1 |
| `func_151880C0` | `pulse_tracks_update` | moves every track by its kind: fixed, sine, blink pattern or random ramps with pauses |
| `D_800DF700` | `gPulseTracks` | five records of a level between 0 and 1 and the color it gives |
| `D_800DF7B4` | `gPulseTrackCount` | number of records in use; raised by pulse_track_add |
| `D_800A7390` | `gPulseTrackBlinkTimes` | waits between the blinks of kind 2 |
| `func_1515D6D0` | `view_begin_lighting` | writes zero lights, turns lighting on and writes the scales of the view matrix; once for each draw of a view |
| `func_1515EF74` | `view_update_light_scales` | takes the scales from the diagonal and the last row of a fixed-point matrix |
| `func_1515F008` | `matrix_get_fixed_element` | reads one element of an Mtx as a float |
| `func_1515F040` | `light_scale_set_fixed` | stores a scale as 16.16, limited to the range |
| `func_1515F0AC` | `light_scale_set_integer` | stores a scale as an integer, limited to the range |
| `D_800DCD10` | `gViewLightScales` | the four values written by view_begin_lighting |
| `func_1515D914` | `lights_draw_nearest` | picks the nearest point lights for a position, writes them with the ambient color and adds the display list commands |
| `func_1515E278` | `light_get_ambient_at` | ambient color at a point: of the zone it is in, else gAmbientLightColor darkened by the ground material |
| `func_1515E43C` | `light_get_directional_at` | the two colors and amounts of the directional light at a point: of the zone it is in, else the level's |
| `func_1515E544` | `lights_write_commands` | the display list commands for a buffer of lights already filled in |
| `func_1515E888` | `light_tint_color_at` | adds the lights of the last level draw to a sprite's color by distance |
| `func_1515EB84` | `light_find_zone_at` | first enabled zone of a list that contains a point |
| `func_1515EC78` | `light_write_point_light` | writes one point light, with its direction if asked, into a light buffer |
| `func_1515F10C` | `point_light_free` | takes a light out of gPointLights and frees it |
| `D_800DCD80` | `gAmbientLightZones` | list of the zones that set the ambient color, read by light_get_ambient_at |
| `D_800DCD84` | `gDirectionalLightZones` | list of the zones with a directional light, read by light_get_directional_at |
| `D_800DCD24` | `gDirectionalLightColor` | color of the level's directional light; black after a reset |
| `D_800DCD28` | `gDirectionalAmbientColor` | color that tints the ambient light together with it; white after a reset |
| `D_800DCD3C` | `gDirectionalLightAmount` | how far gDirectionalLightColor moves from the ambient color to white |
| `D_800DCD3D` | `gDirectionalAmbientAmount` | the same for gDirectionalAmbientColor |
| `D_800DCD30` | `gViewLightDirections` | direction of the directional light for each view |
| `D_800DCD40` | `gBlackLight` | a light of zeros, bound to the slot after the point lights when the draw asks for one more |
| `D_800D9E10` | `gLevelLightBuffers` | light buffer of the level for each view |
| `D_800D9E20` | `gLevelLightMax` | lights in each of these buffers, 11 |
| `D_800D9E21` | `gLevelLightCount` | lights written for the last level draw |
| `D_800D9E28` | `gLevelLights` | the point lights chosen for the last level draw |
| `D_800D9BD0` | `gLevelAmbientLights` | ambient light of the level for each view and frame buffer |

## Ground sprites

`ground_sprites_create` reads the level's list of types and calls the placing method
of each one for the triangles it covers.

| Was | Name | Why |
| --- | --- | --- |
| `func_1500AF08` | `ground_sprite_add` | writes one entry of gGroundSprites and gives the next index |
| `func_1500B1F4` | `ground_sprites_scatter_on_triangle` | method 0: places sprites on a triangle by a list of weights |
| `func_1500B3B0` | `ground_sprites_place_pattern` | method 4: places a fixed pattern around the middle of a triangle, on its plane |
| `func_1500B714` | `ground_sprite_place_with_sound` | method 1: one sprite at the middle of a triangle with a sound |
| `D_80082D80` | `gGroundSpritePatterns` | patterns of method 4: count and x and z offsets |
| `D_80095C64` | `gGroundSpriteScatterWeights` | weights of method 0 |
| `D_8008CEB8` | `gGroundSpriteMethods` | placing methods called by ground_sprites_create |
| `func_1500AD84` | `ground_sprite_type_init` | frames, size and flags of one type from its texture |
| `func_1500ABA0` | `ground_sprites_load_choices` | loads the level's list of ground sprite types |
| `func_1500AC14` | `ground_sprites_find_textures` | source and size of the texture of each type |
| `D_800BE4A0` | `gGroundSpriteChoices` | the level's list of ground sprite types |
| `D_800DDA90` | `gGroundSpriteTextures` | source, buffer and size of each type's texture |

## Actor physics, hits and players

| Was | Name | Why |
| --- | --- | --- |
| `func_15055E50` | `actor_keep_in_zone_set` | keeps the actor inside or outside the pillars of its zone set |
| `func_15056150` | `bullshark_keep_in_range` | keeps actor 8 within unk2E8 of a point of its path |
| `func_150562FC` | `actor_update_carried` | places an actor that is carried and picks its action from the carrier's animation |
| `func_150585F0` | `actor_update_stunned` | runs the hit action of a stunned actor, phase by phase |
| `func_15058898` | `actor_update_ground` | moves the actor against walls and finds ground, water and material under it |
| `func_15058EA4` | `actor_keep_height_between` | sets gravity above and below a band and limits the vertical speed |
| `func_15058F24` | `actor_update_floating` | lets an actor float at the water surface as deep as its weight says |
| `func_15059140` | `actor_update_physics` | the shared step of an actor: move, gravity, collisions, ground, floating, attack |
| `func_150593C4` | `actor_apply_current` | moves extraVelocity2 towards a current of given heading and speed |
| `func_15059444` | `actor_update_water_current` | finds the current of the level's water for a swimmer |
| `func_150611E8` | `actor_apply_current_along_path` | current along the nearest part of a spawn path, with the speed stored in its points |
| `func_1505959C` | `actor_attach_to_carrier` | the actor is now carried; starts the lift animation of the carrier |
| `func_150597FC` | `actor_test_pick_up` | lets a player who touches a stunned or liftable actor pick it up |
| `func_15059C84` | `actor_move` | adds the velocity from speed, heading, pitch and the extra velocities to the position |
| `func_1505A3A8` | `actor_approach_speed` | brings xz_velocity to a target with given gain and loss |
| `func_1505A9AC` | `player_update_landing` | ground contact, falls and landing of a player |
| `func_1505B5F8` | `actor_update_landing` | the same for other actors, with fall damage and bounce |
| `func_1505C140` | `actor_get_angle_from_facing` | angle between one actor's facing and the direction to the other |
| `func_1505C1E4` | `actor_receive_attack` | picks the reaction to a move by the target's hit rules and applies it |
| `func_1505C7D8` | `actor_test_attack` | tests the current attack move against all actors in reach |
| `func_1505D2B8` | `actor_start_death_action` | starts action unk10E with the speeds of a move, called only by actor_die |
| `func_1505D34C` | `collision_rotate_offset` | rotates and scales an offset by a yaw |
| `func_1505D408` | `actor_push_out_of_actor` | moves an actor out of another by rank and sets gActorTouchMask |
| `func_1505D5D0` | `actor_collide_with_volume` | tests against one extra volume of an actor and pushes out of it |
| `func_1505DADC` | `actor_find_target_in_front` | nearest actor inside an angle and pitch and not behind a wall |
| `func_1505DDA8` | `actor_find_player_ahead` | player inside an angle at the distance the actor soon covers |
| `func_1505DF10` | `actor_get_offset_to_actor` | squared distance, heading and height difference to an actor |
| `func_1505E060` | `animation_save_for_blend` | copies the current animation and its pose to blend from |
| `func_1505E0C4` | `animation_start` | starts an animation of a model or actor, with blend, speed and time |
| `func_1505E7CC` | `actor_find_action_by_kind` | index of the action record of a kind in the model's animation route |
| `func_1505E874` | `actor_start_action_phase` | starts the next phase of the current action with animation, sound and speeds |
| `func_1505EFD0` | `actor_find_by_player_index` | actor with the playerIndex |
| `func_1505F298` | `player_choose_animation` | animation and target speed of a player from input and state |
| `func_1506045C` | `player_update_context_action` | starts or ends the action that the context button gives at this place |
| `func_15060BA4` | `player_add_health` | adds to health, at most 6; false if it is full |
| `func_15060D54` | `actor_detach_riders` | clears parentIndexPlusOne of all actors attached to the one that goes |
| `func_15062800` | `actors_swap` | swaps two actor records and corrects what refers to them |
| `func_15062AC4` | `actor_update_collision_ratios` | collisionRadiusOverHeight and collisionHeightOverRadius |
| `func_15062B84` | `actor_update_hit_ratios` | hitRadiusOverHeight and hitHeightOverRadius |
| `func_15062E24` | `actors_scroll_model_texture` | scrolls texture coordinates of all actors with a model |
| `func_15062FC0` | `actor_scroll_texture` | scrolls texture coordinates of one actor from the last frame's vertices |
| `func_15063254` | `player_change_kind` | removes the player's actor and spawns it again as another kind at the same place |

## Animation events

`actor_run_animation_events` calls the handler of an event with
`gActorEventParameter` set. The distances in the reasons of the channel 1 and 2 sounds
count for actors without a camera; one with a camera plays the sound without them.

| Was | Name | Why |
| --- | --- | --- |
| `D_80086150` | `gActorCallbacks` | functions run by number from an animation event or a script command (actor_event_run_callback, actor_script_run_callback) |
| `D_800D1874` | `gActorEventParameterFloat` | copy of the event parameter read as a float |
| `D_800D1878` | `gActorEventNewTime` | animation time returned by actor_run_animation_events; an event that loops the animation sets it |
| `D_800D1880` | `gActorEventsContinue` | cleared by an event that moves the animation time, which ends the loop over the events |
| `D_800D187C` | `gActorEventPendingSound` | sound of event 9 kept, plus one, until event 0xA adds up to three variants |
| `func_1506B3B8` | `actor_play_turn_to_player` | picks the turn animation from the angle to the player and waits for it |
| `func_1506B4EC` | `actor_event_turn_to_player` | animation event for actor_play_turn_to_player |
| `func_1506B634` | `player_pick_drunk_walk` | picks extension->drunkWalk at random from the drunk or the hangover list |
| `func_1506BCC8` | `actor_event_bounce` | gives an actor on the ground the event's upward velocity, scaled by its speed in state 0x16 |
| `func_1506BDE8` | `actor_event_set_y_velocity_deep` | sets the upward velocity only below height -1750 |
| `func_1506BE84` | `actor_event_clear_disable_run` | clears disable_run |
| `func_1506BE98` | `actor_event_set_target_speed` | sets target_speed |
| `func_1506BEDC` | `actor_event_start_attack_move` | sets attackMoveIndexPlusOne and attackMoveTimeLeft |
| `func_1506BF1C` | `actor_event_play_surface_sound_above_water` | actor_event_play_surface_sound unless the actor is under water |
| `func_1506BF5C` | `actor_event_play_surface_sound` | plays the event's sound, by request for one actor kind only, or picked by the ground material and scaled by speed |
| `func_1506C32C` | `actor_event_play_sound_variant` | plays one of up to four sounds given by two events |
| `func_1506C460` | `thrown_object_create` | makes the object an actor throws, in interaction state 4; at most five exist |
| `func_1506CE6C` | `actor_event_throw_object` | aims by joint, camera or aim pitch, then thrown_object_create with the speed of the event's mode |
| `func_1506D2E8` | `actor_event_launch_missile` | frees an attached actor by id and sends it ahead with a rocket trail; Haybot Wars |
| `func_1506D4F4` | `actor_event_freeze_animation` | sets the speed of the current animation to 0.01; its time is kept, so it does not start again |
| `func_1506D538` | `actor_event_lose_life` | the player loses a life outside cutscenes |
| `func_1506D570` | `actor_event_blink` | sets blinkTimer to 0 |
| `func_1506D6B4` | `actor_event_set_underwater_expression` | sets one of two expressions by health if the actor is in deep water |
| `func_1506D74C` | `actor_event_finish_climb_up` | moves the actor 70 up and forward onto the ledge and starts animation 0x0F |
| `func_1506D934` | `actor_event_allow_restart` | sets the flag that lets actor_play_animation start the animation that already plays |
| `func_1506D958` | `actor_event_set_child_flag` | on the attached actor whose unkAB is the event's low byte, clears bit 0 of unk101 (not drawn) and then sets the bits of the event's second byte |
| `func_1506DA94` | `actor_event_ground_puff` | actor_create_ground_puff, once |
| `func_1506DE04` | `actor_event_two_ground_puffs` | actor_create_ground_puff, twice |
| `func_15174690` | `actor_create_ground_puff` | rising sprite just behind the feet of an actor that is not near water; also made on landing |
| `func_1506DBD4` | `actor_event_remove_child` | clears the action stage and removes the attached actor |
| `func_15054A5C` | `actor_finish_action_with_child` | clears actionStage and removes the given actor |
| `func_1506DC10` | `actor_event_play_effort_voice` | plays one of four voice sounds, or sound 9 under water |
| `func_1506DCA4` | `actor_event_set_work_word_1` | sets unk2E8, the second of three free words of the actor |
| `func_1506DCC0` | `actor_event_set_work_word_2` | sets unk2EC |
| `func_150729B4` | `actor_event_set_work_word_0` | sets unk2E4 |
| `func_1506DD6C` | `actor_event_set_matrix_physics` | sets extension->matrix_physics; 0 also turns the movement to the facing angle |
| `func_1506DE84` | `actor_event_ground_effect` | starts one of ten effects at the actor's feet |
| `func_1506E0EC` | `actor_create_large_square_effect` | effects at four corners 270 away and along the sides between them |
| `func_1506E2CC` | `actor_create_small_square_effect` | effects along the sides of a square 100 away |
| `func_1506E5FC` | `actor_event_play_channel2_to_1800` | event sound on channel 2, full volume within 300 and silent from 1800 |
| `func_1506E63C` | `actor_event_play_channel2_to_800` | event sound on channel 2, full volume within 100 and silent from 800 |
| `func_1506E67C` | `actor_event_play_channel2_to_1300` | event sound on channel 2, full volume within 190 and silent from 1300 |
| `func_1506E6BC` | `actor_event_play_channel2_to_3000` | event sound on channel 2, full volume within 300 and silent from 3000 |
| `func_1506E6FC` | `actor_event_play_channel2_to_4000` | event sound on channel 2, full volume within 700 and silent from 4000 |
| `func_1506E73C` | `actor_event_play_channel2_to_8000` | event sound on channel 2, full volume within 3000 and silent from 8000 |
| `func_1506E77C` | `actor_event_play_channel2_quiet_to_1800` | the quieter channel 2 sound, full volume within 300 and silent from 1800 |
| `func_1506E7BC` | `actor_event_play_channel2_quiet_to_3000` | the quieter channel 2 sound, full volume within 300 and silent from 3000 |
| `func_1506E7FC` | `actor_event_play_sound_on_ground` | actor_event_play_channel2_to_1800 if the actor is on the ground and has hit nothing |
| `func_1506E848` | `actor_event_play_sound_if_not_playing` | channel 2 sound, unless that sound already plays; full volume within 80, silent from 800 |
| `func_1506E898` | `actor_event_play_voice` | plays the event's sound as a voice |
| `func_1506E8D8` | `actor_event_play_channel1_to_1800` | event sound on channel 1, full volume within 300 and silent from 1800 |
| `func_1506E918` | `actor_event_play_channel1_to_800` | event sound on channel 1, full volume within 100 and silent from 800 |
| `func_1506E958` | `actor_event_play_channel1_to_1300` | event sound on channel 1, full volume within 190 and silent from 1300 |
| `func_1506E998` | `actor_event_play_channel1_to_3000` | event sound on channel 1, full volume within 300 and silent from 3000 |
| `func_1506E9D8` | `actor_event_play_channel1_to_4000` | event sound on channel 1, full volume within 700 and silent from 4000 |
| `func_1506EA18` | `actor_event_play_channel1_to_8000` | event sound on channel 1, full volume within 3000 and silent from 8000 |
| `func_1506EA58` | `actor_event_play_channel1_quiet_to_3000` | the quieter channel 1 sound, full volume within 300 and silent from 3000 |
| `func_1506ECD0` | `actor_event_hold_last_frame` | sets bit 15 of the animation state's id, which keeps the last frame at the end |
| `func_1506ED0C` | `actor_event_start_jump` | sets counter5 and jumpStage 1 |
| `func_1506ED68` | `actor_event_block_hover_and_slam` | sets unkA9 to 5, which refuses the slam, and jumpStage to 0, which allows no hover; the jump goes on |
| `func_1506ED90` | `actor_event_set_script_time` | sets the time left of the script command |
| `func_1506EE60` | `actor_event_motion_trail` | motion_trail_start, or motion_trail_stop with parameter 0 |
| `func_1506EEAC` | `actor_event_hide_trail_parts` | motion_trail_set_hidden_parts |
| `func_15188810` | `motion_trail_start` | adds a motion trail to an actor, or extends the time of its trail |
| `func_15188A9C` | `motion_trail_stop` | sets the time of an actor's trail to 0 |
| `func_151898C0` | `motion_trail_set_hidden_parts` | sets the model parts left out of an actor's trail |
| `func_1506EEF4` | `actor_event_start_tile_motion` | sets tileMotion and its two values and clears its counters |
| `func_15071DC8` | `actor_event_start_ground_effect` | actor_start_ground_effect with the event parameter |
| `func_15071DF4` | `actor_event_start_surface_effect` | actor_start_surface_effect |
| `func_15192800` | `actor_start_surface_effect` | calls the effect for the actor's kind and the ground material |
| `func_15071F54` | `actor_event_finish_death` | player_finish_death with the event parameter as time |
| `func_1507C8E0` | `player_finish_death` | sets deathStage 2 and the time until the next stage |
| `func_15071FB0` | `actor_event_end_action_phase_on_ground` | sets the time left of the action phase to 0 if the actor is on the ground |
| `func_15072E7C` | `actor_event_set_action_time` | sets the time left of the action phase |
| `func_15072E98` | `actor_event_scale_animation_speed` | multiplies the animation speed by the event's float |
| `func_15072EC0` | `actor_event_end_action_phase_at_slow_animation` | sets the time left of the action phase to 0 if the animation speed is below the event's float |
| `func_15071FDC` | `actor_event_throw_rider` | launches the player who stands on the actor's child, with the speeds in unk_2D8 |
| `func_150723AC` | `actor_event_remove_actor` | removes the actor with the event's id |
| `func_150723E0` | `actor_event_remove_attached_actor` | removes the actor with the event's id if it is attached to another |
| `func_15072420` | `actor_event_spawn_child` | spawns the actor with the event's id and attaches it to a joint |
| `func_1507266C` | `actor_event_grab_target` | attaches the script target to a joint, removes its collision and sets its script |
| `func_15072740` | `actor_event_attach_target` | attaches the script target to a joint |
| `func_1507F640` | `player_play_idle` | picks and starts the standing or waiting animation of a player; dies without health |
| `func_15072F10` | `actor_event_fire_shot` | takes one round from the gun and casts a shot along the aim |
| `func_15073118` | `thrown_sprite_create` | makes a sprite actor in interaction state 0x21 that leaves a joint with a speed and gravity |
| `func_1507342C` | `actor_event_throw_sprite` | thrown_sprite_create in four ways; mode 0 may aim at the camera; Raptor Food |
| `func_150738E8` | `actor_event_launch_carried` | frees the carried actor with script 6 and starts animation 0x97 |
| `func_15073A50` | `actor_event_hit_grabbed` | hits the grabbed actor, clears its immunity first and sends it off |
| `func_15073C50` | `actor_event_fly_at_target_height` | sets the flight height to that of the script target plus the parameter |
| `func_15073CB8` | `actor_event_release_fangy` | ends the script wait of Fangy, id 0x53, while its wanted animation is 0x1F |
| `func_15073D74` | `actor_event_detach_actor` | detaches the actor with the event's id |
| `func_15073DA4` | `actor_event_throw_object_row_2_or_18` | throws an object ahead at speed 150 with thrown_object_create, row 18 of D_80099AD8 if the event has a parameter and row 2 if not; both rows start at the same place of joint 9, and gravity begins after 60 ticks |
| `func_15073E2C` | `actor_event_throw_object_row_11` | throws an object of row 11 at speed 80; flags 0xE aim it at player 0 with a random turn |
| `func_15073EA4` | `actor_event_throw_object_row_12` | the same with row 12, at speed 60 |
| `func_15073F78` | `actor_event_clear_action_flags` | clears bits of `hitActionFlags`, the flags of the hit action |
| `func_15073FA0` | `actor_event_spawn_projectile` | spawns the projectile actor with the event's id at the joint of the owner's gun |
| `func_15074644` | `actor_event_set_action_stage` | sets actionStage |
| `func_15074664` | `actor_event_set_sound_filter` | turns sound filter 5 of the actor on or off |
| `func_150746F0` | `actor_event_take_health` | takes the parameter from the health of the player or rider, with a red flash in first person |
| `func_1507488C` | `actor_event_skip_by_work_word` | skips events if bits of a work word are set or clear |
| `func_150748F4` | `actor_event_set_player_has_hit` | sets hasHit of player 0 |
| `func_15074980` | `actor_event_mark_near_players` | sets extension->chasing of the players within the range |
| `func_15074A94` | `actor_event_scale_by_distance` | sets the wanted scale from 0.3 at 200 to full at 1500 away from the player |
| `func_15074B7C` | `actor_event_go_to_time` | moves the animation time to the parameter |
| `func_1507515C` | `actor_find_rider` | finds the actor attached to the given one; the player who rides the race hover board or the mech |
| `func_15193CA0` | `actor_create_wound_spray` | blood, stuffing or sparks for a hit, by the kind of actor, in a large or a small form |

## Ends of animations

`actor_play_animation` takes a number in `gAnimationEndCallbacks`. `func_1507BDB0`
calls that function when the animation ends.

| Was | Name | Why |
| --- | --- | --- |
| `D_8008630C` | `gAnimationEndCallbacks` | functions run when an animation ends; actor_play_animation stores one in the animation state and func_1507BDB0 calls it |
| `func_1506AF74` | `animation_end_play_38` | starts animation 0x38 |
| `func_1506AFE0` | `animation_end_play_48` | starts animation 0x48 |
| `func_1506B020` | `animation_end_play_39` | starts animation 0x39 |
| `func_1506B078` | `animation_end_play_d1` | starts animation 0xD1, faster the higher the actor is in the water |
| `func_1506B198` | `animation_end_play_next_and_hold` | the same as actor_event_next_animation, but the last argument 1 holds the last frame |
| `func_1506B1E8` | `animation_end_play_3c` | starts animation 0x3C |
| `func_1506B228` | `animation_end_play_54` | starts animation 0x54 |
| `func_1506B268` | `animation_end_play_0f` | clears the run block and starts animation 0x0F |
| `func_1506B2BC` | `animation_end_carry_player` | if the player stands on the actor's first child, the actor goes to its script 4 |
| `func_1506B328` | `animation_end_play_3e` | starts animation 0x3E |
| `func_1506B370` | `animation_end_lose_life` | the player loses a life |
| `func_1506B50C` | `animation_end_finish_script_wait` | sets the time left of the script command to 0 |
| `func_1506B520` | `animation_end_get_up_or_die` | starts the get-up animation, or player_die without health |
| `func_1506B5E4` | `animation_end_fade_out` | fades the actor out and stops its animation |
| `func_1506B740` | `animation_end_drunk_walk` | counts a stumble down, then picks the next drunk walk half the time |
| `func_1506B7F4` | `animation_end_resume_drunk_walk` | clears the run block and picks one of two drunk walks |
| `func_1506B82C` | `animation_end_unblock_run` | clears the run block and starts the idle animation |
| `func_1506B860` | `animation_end_play_b5` | starts animation 0xB5 |
| `func_1506B88C` | `animation_end_play_b6` | starts animation 0xB6 |
| `func_1506B8B4` | `animation_end_finish_action` | clears extension->currentAction and the run block, then the idle animation |
| `func_1506B8F4` | `animation_end_play_de` | starts animation 0xDE |
| `func_1506B91C` | `animation_end_play_bf` | starts animation 0xBF |
| `func_1506B944` | `animation_end_play_c5` | clears the run block and starts animation 0xC5 |
| `func_1506B984` | `animation_end_play_af` | starts animation 0xAF |
| `func_1506B9AC` | `animation_end_clear_wanted` | sets wantedAnimation to 0 |
| `func_1506B9C0` | `animation_end_learn_action` | sets the bit of the current context action in gKnownActions, then the idle animation |
| `func_1506D898` | `animation_end_start_climb_down` | ends the step onto a climb zone from its top: moves the actor 80 down, starts the climb down animation 0x297 and clears climbFromTop |
| `func_15071ED4` | `animation_end_play_59` | starts animation 0x59 |
| `func_15071F14` | `animation_end_play_24` | starts animation 0x24 |
| `func_15072918` | `animation_end_remove` | removes the actor |
| `func_15072940` | `animation_end_remove_mode_1` | removes the actor with mode 1 |
| `func_15072968` | `animation_end_play_2c` | starts animation 0x2C and blocks running for 25 |
| `func_150729D0` | `animation_end_nearly_sober` | sets drunkenness to 1 and the default expression 0x15 |
| `func_15072A40` | `animation_end_finish_grenade_throw` | clears grenadeThrowStage and the action |
| `func_15072A7C` | `animation_end_play_18a_at_random` | counts its calls and starts animation 0x18A more likely each time |
| `func_15072AF8` | `animation_end_play_next` | starts the animation with the next number |
| `func_15072B44` | `animation_end_play_follow_up` | starts the animation that a list gives for the one that ended |
| `func_15073C28` | `animation_end_play_idle` | calls player_play_idle |

## Impacts

A hit rule names one of these functions. `actor_apply_hit` calls it with the
attacker, the target and the action.

| Was | Name | Why |
| --- | --- | --- |
| `D_80086694` | `gActorImpactCallbacks` | functions actor_apply_hit runs for a hit rule, with the attacker, the target and the action |
| `func_15074C80` | `actor_impact_thrown_object` | a thrown object that hits: leaves the axe or knife in a dead target and ends the object |
| `func_15074E80` | `actor_impact_bite_and_grab` | blood of the bite and the player attached to joint 6 |
| `func_15074EE8` | `actor_impact_grab_joint_7` | the player attached to joint 7 |
| `func_15074FD4` | `actor_impact_grab` | the player attached to joint 6, or 0x14 for a Gargoyle, and the wound spray |
| `func_15074F30` | `actor_impact_set_attacker_script` | gives the attacker the script that the hit rule left in the target |
| `func_15074F48` | `actor_impact_throw_to_spot` | sends the target in the direction from the attacker to the point x -2641, z 3039, at 0.03 of that distance |
| `func_15075050` | `actor_impact_recoil` | tips the attacker and makes it hop |
| `func_150750C4` | `actor_impact_kill` | blood, then the target dies with cause 8 |
| `func_151942B0` | `actor_impact_wound_spray` | actor_create_wound_spray, large |
| `func_151942E8` | `actor_impact_wound_spray_small` | actor_create_wound_spray, small |

## Actor script commands

These belong to `gActorScriptCommands`; see
[Actor and script names](actor_script_names.md#actor-script-commands).

| Was | Name | Why |
| --- | --- | --- |
| `func_15075AAC` | `actor_script_move_unless_at_point` | begins a move to the current path point, ended at once if the x and z distances to path entry argument 1 add up to less than 40; in the other commands entry n + 1 is path point n |
| `func_15075D38` | `actor_script_fly_at_target` | chase with mode 0xE, in which a flyer sets its upward speed to reach the target's height with it |
| `func_15075D64` | `actor_script_go_to_player` | move with mode 0xC, towards the script target, which it sets to player 0; the sight checks go on |
| `func_15075F40` | `actor_script_charge_target` | move with mode 3, towards the script target without the near and sight checks |
| `func_15076220` | `actor_script_keep_beside_target` | orbit mode with bit 0 of moveFlags, in which the place is relative to the target's facing and the actor stops and faces it there |
| `func_1507659C` | `actor_script_raise` | adds 100 times the argument to the height, or sets it to 1800 |
| `func_15076768` | `actor_script_control_flame_jet` | stops the flame jet, or makes a ground effect under the actor |
| `func_15076F40` | `actor_script_remove_time_1000` | the same as actor_script_remove, with 1000 in unk21C in place of 10000 |
| `func_15076FA8` | `actor_script_scatter` | moves the actor by a random offset, or sets a least speed |
| `func_15077AA0` | `actor_script_set_hit_rules` | sets hitRuleSet |
| `func_15077E9C` | `actor_script_play_voice` | plays the voice given by two arguments at the actor |
| `func_15078874` | `actor_script_set_state` | sets unk251, the actor's own state number that scripts set and test |
| `func_15078890` | `actor_script_skip_by_state` | skips commands if the state is, or is not, the argument |
| `func_15078900` | `actor_script_skip_by_target_state` | the same test on the state of the script target |
| `func_15079390` | `actor_script_control_attached_effects` | actor_control_attached_effects with the three arguments |
| `func_150793D8` | `actor_script_place_path_point_near_player` | puts a path point 550 from the player in a random direction, inside a square of 1200 |
| `func_1507965C` | `actor_script_set_script_of_actor` | sets the script of the actor with the given id |
| `func_150796CC` | `actor_script_skip_if_actor_stunned` | skips if the actor with the given id is stunned; the third argument makes it set that actor's immune instead |
| `func_15079A58` | `actor_script_set_respawn_delay` | sets the wait before the actor's spawn record is used again |
| `D_800D2110` | `gSpawnDelays` | time until each spawn record can be used again, counted down by gFrameSteps |
| `func_15079F6C` | `actor_script_set_flight` | sets the flight height, its speed and the width in which a flyer keeps the height |
| `func_15079FBC` | `actor_script_run_with_player` | runs in the player's direction at the player's speed while the player rides, else goes to another script |
| `func_1507A808` | `actor_script_change_move_flags` | keeps the bits of moveFlags in the first argument and sets those in the second |
| `func_1507B234` | `actor_script_play_channel1_to_1800` | sound of the next word on channel 1, full volume within 300 and silent from 1800 |
| `func_1507B280` | `actor_script_play_channel1_to_3000` | sound on channel 1, full volume within 300 and silent from 3000 |
| `func_1507B2CC` | `actor_script_play_channel2_to_1800` | sound on channel 2, full volume within 300 and silent from 1800 |
| `func_1507B318` | `actor_script_play_channel2_to_3000` | sound on channel 2, full volume within 300 and silent from 3000 |
| `func_1507B364` | `actor_script_play_channel1_to_4000` | sound on channel 1, full volume within 700 and silent from 4000 |
| `func_1507B3B0` | `actor_script_play_channel2_to_4000` | sound on channel 2, full volume within 700 and silent from 4000 |
| `func_1507B3FC` | `actor_script_play_channel1_to_8000` | sound on channel 1, full volume within 3000 and silent from 8000 |
| `func_1507B448` | `actor_script_play_channel1_to_1300` | sound on channel 1, full volume within 190 and silent from 1300 |
| `func_1507B494` | `actor_script_play_channel2_to_1300` | sound on channel 2, full volume within 190 and silent from 1300 |
| `func_1507B4E0` | `actor_script_play_channel1_to_800` | sound on channel 1, full volume within 100 and silent from 800 |
| `func_1507B52C` | `actor_script_play_channel2_to_800` | sound on channel 2, full volume within 100 and silent from 800 |
| `func_1507BA48` | `actor_script_play_random_voice` | plays a voice sound from a range at the actor |
| `func_15060A9C` | `actor_play_voice_sound` | plays a sound over the actor's others, or on its channel if it has one; full volume |
| `func_15060B04` | `actor_play_voice_sound_at_volume` | the same with the volume given |
| `func_15053430` | `actor_die` | what happens to an actor without health: the action, effect, fade or removal that its model's flags ask for |
| `func_15055B0C` | `actor_become_corpse` | interaction state 0x27, holds the animation without collision for the given time |
| `func_15053694` | `actor_die_with_fade` | interaction state 8 without collision, and a fade |
| `func_15055A2C` | `explosion_play_sound` | plays an explosion sound at a point |
| `func_1507D754` | `actor_create_death_effect` | effect made when an actor dies, by its kind |

## Guns, bullets, rockets and explosions

`actor_callback_*` functions are entries of `gActorCallbacks`. Animation events and
scripts call them by number.

| Was | Name | Why |
| --- | --- | --- |
| `func_1505D1C4` | `area_attack_apply` | sets up the spare actor 25 at a point with an attack move and tests it against the actors, so that all in reach are hit |
| `func_15081690` | `shot_cast_ray` | casts a ray at the level and at the actors and gives the nearest hit; used by every shot |
| `func_150E1570` | `shot_hit_first_actor` | finds the nearest actor on a line and applies an area attack at it |
| `func_15145740` | `actor_get_aim_vectors` | aim direction of an actor, with a side and an up vector, from its yaw and aim pitch |
| `func_15143E24` | `actor_get_aim_heading` | facing angle less the aim offset, 256 per turn |
| `func_15102B38` | `muzzle_flash_create` | short beam with a flash texture tied to the joint of a gun |
| `func_151D5148` | `actor_use_round` | takes one round from gunBeforeReload and raises attackCount |
| `func_151D3F14` | `muzzle_flash_light_create` | yellow light of a few frames at a gun's muzzle |
| `func_151C56A4` | `muzzle_flash_small_light_create` | the same light with a smaller radius |
| `func_151C5588` | `attached_gun_muzzle_flash_create` | muzzle_flash_create with the sizes of the attached gun, set 0x46 |
| `func_151C5280` | `attached_gun_fire` | flash and light at the muzzle of attachment 0x46 and one bullet along the aim |
| `func_151C6D70` | `twin_gun_muzzle_flash_create` | muzzle_flash_create for one of the two hand guns |
| `func_151C62D0` | `twin_gun_fire` | light, flash, shell and bullet of the gun in one of the two hands |
| `func_151C6A28` | `twin_gun_fire_slow_bullet` | the same with a slow_bullet_create, used while matrix_physics is on |
| `func_150F7470` | `slow_bullet_create` | bullet as a model that flies along a traced path; made only while matrix_physics is on |
| `func_151044F4` | `player_get_matrix_physics` | matrix_physics of player 0 |
| `func_151D4408` | `shell_casing_create` | spinning model 0x25 that falls from a gun as it fires |
| `func_151D5714` | `shell_casing_create_at_joint` | shell_casing_create at two offsets of a joint |
| `func_151D4668` | `gun_smoke_stop` | ends the gun smoke of an actor by event 0x3C |
| `func_151D469C` | `gun_smoke_create` | timed effect that lets smoke rise from the muzzle of a gun of the given kind |
| `func_151D4794` | `gun_smoke_update` | adds smoke sprites at the muzzle while the gun is held still |
| `func_151D4D58` | `gun_smoke_create_both_hands` | gun_smoke_create for the guns of both hands |
| `D_8008FC70` | `gGunSmokePositionCallbacks` | give the muzzle position for each kind of gun smoke |
| `func_151C6974` | `gun_smoke_get_left_hand_position` | muzzle position for smoke kind 0 |
| `func_151C69A0` | `gun_smoke_get_right_hand_position` | muzzle position for smoke kind 1 |
| `func_151D3E6C` | `gun_blast_hit_actors` | area attack halfway between two points in front of a gun |
| `func_151C229C` | `bullet_create` | beam effect that flies along a traced path, hits actors and calls what ends it |
| `func_151C2734` | `bullet_update` | moves the bullet, tests actors, ends it at its range and plays the sound of a near miss |
| `func_151C2AD0` | `bullet_write_vertices` | vertex callback of the bullet beam |
| `func_151C436C` | `bullet_update_drift` | moves the drift of the bullet towards its goal |
| `func_151C43E0` | `bullet_test_actors` | casts the ray of one step and hits the actor found |
| `func_151C4510` | `bullet_move` | adds the velocity to the position |
| `func_151C455C` | `bullet_update_range` | counts the path down and calls the end callback |
| `func_151C2EF0` | `bullet_hit_actor` | bullet_damage_actor with the data of the effect |
| `func_151D4DAC` | `bullet_damage_actor` | hit effects and actor_take_hit for an actor that a bullet reached |
| `func_151C2F48` | `bullet_end_hit_world` | end callback 0: effects where the bullet meets the level |
| `D_8008FBD0` | `gBulletEndCallbacks` | called at the end of a bullet by its kind |
| `D_8008FBE8` | `gBulletPassSounds` | sounds of a near miss and the distance for each |
| `D_800E0940` | `gBulletHitObjectCallback` | set by a level to be told which placed object a bullet hits |
| `func_151C2050` | `bullet_post_hit_cue` | sends the music a cue with material, volume and pan of a hit while certain tracks play |
| `func_151C4B0C` | `bullet_trace_path` | finds start, direction, end and hit of a bullet's path |
| `func_151D5B6C` | `shot_get_excluded_actors` | bit mask with the actors that a ray cannot meet cleared |
| `D_80086C90` | `gShotFilterCallbacks` | decide by number if a shot may hit an actor |
| `func_151C1940` | `shot_filter_rocket` | filter 3: rocket_can_hit_actor |
| `func_151C02E4` | `rocket_can_hit_actor` | false for the owner, for listed actors and for actors that are not there |
| `func_151C0698` | `rocket_create` | launches a rocket from the player's view or gun |
| `func_151C1180` | `rocket_update` | moves the rocket, tests level and actors, makes the explosion that fits |
| `func_151C196C` | `rocket_trace_path` | finds the path of a rocket and what it ends at |
| `func_151C1D5C` | `rocket_trace_through_water` | casts the ray on past liquid surfaces and keeps the first one |
| `func_151C1570` | `rocket_release` | ends the linked effects and the sound |
| `func_151C15FC` | `rocket_free_later` | free callback: rocket_release, then the later free |
| `func_151C1628` | `rocket_free` | free callback: rocket_release, then the free |
| `func_151C1814` | `rocket_receive_event` | replaces the owner when two actors change places |
| `func_151C110C` | `rocket_update_sound` | keeps the sound at the rocket |
| `func_151C1654` | `rocket_hit_actors` | area attacks of the explosion, by the kind of rocket |
| `func_151C1798` | `rocket_get_muzzle_position` | muzzle position for three kinds of actors |
| `func_151C1860` | `rocket_launch_light_create` | small light at the launch |
| `func_151C1FB8` | `rocket_launch_rumble` | rumble of the player who fires |
| `func_151C0098` | `explosion_create_on_actor` | explosion where a rocket hits an actor |
| `func_151BFE84` | `explosion_create_on_ground` | explosion with scorch mark where a rocket hits the level |
| `func_151BFDA0` | `explosion_create_in_air` | explosion without a surface |
| `func_151BFC40` | `explosion_init_particles` | settings of the particles thrown out, fewer with more views |
| `func_151C0360` | `explosion_scorch_create` | scorch_mark_create with random size and time |
| `func_151C0418` | `explosion_large_light_create` | white light, radius up to 180 |
| `func_151C04F8` | `explosion_fireball_create` | expanding model of the explosion |
| `func_151C05A4` | `explosion_large_shake` | explosion_shake_views with reach 800 to 2000 |
| `func_151C05F0` | `explosion_large_rumble` | explosion_rumble_create with reach 800 to 2000 |
| `func_151C0644` | `explosion_smoke_create` | smoke_column_create for two to three seconds |
| `func_150E7FEC` | `scorch_mark_create` | dark quad on the triangle that was hit, with fade |
| `func_150E83AC` | `smoke_column_create` | timed effect that lets smoke rise from a place |
| `func_150E8470` | `smoke_column_update` | adds the smoke sprites |
| `func_151D3FF4` | `explosion_light_create` | reddish light of an explosion |
| `func_151D5404` | `explosion_rumble_create` | rumble for every view, weaker with distance |
| `func_151D5334` | `explosion_shake_views` | shakes the camera of every view, weaker with distance |
| `func_15164F0C` | `camera_shake_effect_create` | starts one of the ready-made shakes for a view |
| `func_15165628` | `camera_shake_effect_create_from` | makes the shake effect from amounts and three times |
| `func_151D5514` | `explosion_sparks_create` | particle spread of an explosion |
| `func_1514FCE8` | `particle_spread_create` | makes particles with values drawn from the ranges of a setting |
| `func_151D40D4` | `explosion_hit_actors` | two area attacks at an explosion, the inner and the outer one |
| `func_151D42E8` | `explosion_hit_actors_once` | one area attack at an explosion |
| `func_15103E40` | `missile_explode` | scorch mark, smoke, shake, sound and area attack of an exploding missile actor |
| `func_150C1260` | `heavy_step_effect_create` | dust ring, stones and marks at joint 0xD or 0x11 of a heavy actor as its foot comes down |
| `func_1506F0C4` | `actor_callback_heavy_step_left` | heavy_step_effect_create at joint 0xD |
| `func_1506F0F0` | `actor_callback_heavy_step_right` | heavy_step_effect_create at joint 0x11 |
| `func_1506F524` | `actor_callback_stop_flame_jet` | flame_jet_stop |
| `func_1506FCC8` | `actor_callback_flame_jet_6` | flame_jet_create of kind 6 |
| `func_1506FCFC` | `actor_callback_flame_jet_5` | flame_jet_create of kind 5 |
| `func_1506FB60` | `actor_callback_fire_twin_gun` | twin_gun_fire, or twin_gun_fire_slow_bullet, for hand 0 or 1 from the callback number 0x13 or 0x14 |
| `func_150701C4` | `actor_callback_fire_attached_gun` | attached_gun_fire |
| `func_15070144` | `actor_callback_fire_rocket` | rocket_create, for the player with rumble |
| `func_15070C40` | `actor_explode_as_missile` | missile_explode at the actor |
| `func_15070CDC` | `actor_callback_explode_as_missile_1` | actor_explode_as_missile with 1 |
| `func_15070D00` | `actor_callback_explode_as_missile_0` | actor_explode_as_missile with 0 |
| `func_15071434` | `actor_callback_shotgun_far` | shotgun_fire with the second argument 1, which also makes the far part of the blast |
| `func_15071470` | `actor_callback_shotgun` | shotgun_fire with both arguments 0 |
| `func_150714AC` | `actor_callback_shotgun_last` | shotgun_fire with the third argument 1 |
| `func_150FF840` | `shotgun_fire` | round, light, flash and blast of the gun at joint D_80088BB0 |
| `func_150FFCC8` | `shotgun_hit_from_muzzle` | muzzle position and axes of that gun, and the area attack at the muzzle |
| `func_150714E8` | `actor_callback_shotgun_casing` | shell_casing_create_at_joint for the shotgun's joint |
| `func_15071888` | `actor_callback_small_casing` | shell_casing_create_at_joint with scale 0.7 |
| `func_15071544` | `actor_callback_gun_smoke_4` | starts gun smoke of kind 4 again |
| `func_1507158C` | `actor_callback_gun_smoke_2` | starts gun smoke of kind 2 again |
| `func_150715D4` | `actor_callback_gun_smoke_3` | starts gun smoke of kind 3 again |
| `func_150718E4` | `actor_callback_sparks_at_foot` | spark_burst_create at a random one of four foot joints |
| `func_151C329C` | `spark_burst_create` | burst of sparks with a flash and a light at a point |
| `func_151C36D8` | `spark_burst_small_create` | the same with smaller and slower sparks |
| `func_1507DE4C` | `actor_hide_head` | hides the joints of the head and takes off what is attached to them |
| `func_15136C3C` | `actor_burst_into_parts` | body fragments, blood spray and drops of an actor by its fragment profile |
| `func_15145A50` | `actor_hide_body` | draw type 3 and the state without a body, or the fade of actor_die_with_fade |
| `func_15194BF0` | `actor_impact_gib` | bursts the actors that can burst and hides the body |
| `func_1517F488` | `view_flash_start` | color, strength and time of the flash over a view |
| `func_1510F8CC` | `material_get_kind` | the low five bits of a ground material |
| `func_15102920` | `bullet_hole_create` | mark on the triangle that a shot hit |

## The race

The entry of each racer is a record of `gRaceEntries`.

| Was | Name | Why |
| --- | --- | --- |
| `func_15086BD0` | `path_nodes_get_distance` | distance between two path nodes, 0 if one is missing |
| `func_15086C70` | `path_node_find_zone` | zone at the position of a path node |
| `func_1508907C` | `path_node_find_link` | linked node of a given type and mark, not the one it came from |
| `func_150870D0` | `race_entries_create` | makes gRaceEntries from the start node and the number of entries |
| `func_15087350` | `race_entry_update` | moves an entry along the track to where its actor is, with direction, speed and side |
| `func_15087DCC` | `race_entry_set_group` | sets the group of an entry and finds its next two nodes again |
| `func_15087E54` | `race_entry_limit_heading` | keeps the actor's heading within 0x2400 of the track's direction |
| `func_15087EF0` | `race_entry_turn_to_middle` | sets the actor's heading along the track and towards its middle |
| `func_15087FC4` | `race_entry_set_actor` | sets the actor of an entry |
| `func_15087FEC` | `race_entry_set_target_side` | sets targetTrackSide, given in 256 parts |
| `func_1508802C` | `race_entry_give_to_script` | hands a player who has finished to a script: computer controlled, immune, state 2 |
| `func_150880F8` | `race_entry_finish` | gives the entry its place and ends the race for it |
| `func_150881CC` | `race_entry_get_side` | trackSide in 256 parts |
| `func_15088218` | `race_entry_get_progress` | steps and phase as one number, 16 for a node |
| `func_15088270` | `race_entry_get_speed` | speed of an entry |
| `func_150882B0` | `race_entry_get_lap` | lap of an entry |
| `func_150882E4` | `race_entry_get_gap_by_rank` | finds the entry some ranks away and gives its index with the distance in progress |
| `func_150883B0` | `race_entry_find_nearest_in_direction` | nearest racer ahead of the entry, or behind it if the second argument is negative |
| `func_1508855C` | `race_entry_find_by_actor` | index of the entry of an actor |
| `func_150885EC` | `race_entry_copy_progress` | copies an entry but keeps actor and state of the target |
| `func_1508868C` | `race_entry_allocate_extra` | takes a free one of the extra entries for an actor |
| `func_15088780` | `race_entry_free_extra` | gives the extra entry of an actor back |
| `func_150887F8` | `race_camera_is_at_path_end` | true when the first entry's camera has no further node |
| `func_15088824` | `race_entry_reset` | default values of an entry |
| `func_150888A8` | `race_find_next_node` | next track node after two known ones, with a choice at a fork |
| `func_15088A08` | `race_entry_advance` | adds to phase and steps on to the next or previous node |
| `func_15088D58` | `race_place_player_on_track` | puts a player who comes back at the middle of the track, past places where that is not allowed |
| `func_15088F30` | `race_entry_get_curve` | four points of the curve at the entry's track side |
| `func_150891E8` | `race_camera_update_finish` | camera on the rail at the finish for an entry in state 2 |
| `func_150896EC` | `race_camera_update_path` | camera along the path of nodes of type 6 |
| `D_800D2398` | `gRaceEntryCount` | number of racers' entries |
| `D_800D2399` | `gRaceExtraEntryCount` | number of entries behind them for thrown things |
| `D_800D2394` | `gRaceExtraEntryMask` | bits of the extra entries in use |
| `D_800D239A` | `gRaceNextPlace` | place the next finisher gets |

## Bots and match items

`gBotTable` holds the lists of all players and bots of a match.

| Was | Name | Why |
| --- | --- | --- |
| `func_15086D94` | `path_links_find_crossing` | tests a line against the links between path nodes and gives the nearest crossing |
| `func_15089BC0` | `bot_table_init` | loads the table for the match mode to gBotTable and sets up its lists |
| `func_1508A1BC` | `bot_update_enemy_ranking` | orders the enemies of one bot by cost, one bot at each call |
| `func_1508A6FC` | `bot_table_update` | timers, deaths and hits of all players and bots |
| `func_1508B194` | `player_get_team_kills` | teamKills of a player |
| `func_1508B1D4` | `player_clear_team_kills` | sets teamKills to 0 |
| `func_1508B20C` | `bot_add_danger_area` | adds a point with radius that bots inside have to leave |
| `func_1508B2A8` | `path_find_exits_from_area` | walks the path links from a node and collects up to eight nodes outside the radius |
| `func_1508B3F8` | `bots_find_danger_exits` | finds the exit node for each bot inside one of the areas |
| `func_1508B9BC` | `bot_choose_target` | target of the current bot from cost and weight |
| `func_1508BC20` | `bot_init_enemy_weights` | random order of weights, so that bots prefer different enemies |
| `func_1508C1A4` | `bot_test_sight` | casts rays between two actors and sets their bits in sightMasks |
| `func_1508C5B8` | `bot_update_sight` | bot_test_sight for the next pairs |
| `func_1508C9CC` | `bot_get_next_index` | next bot in turn that is in play |
| `func_1508CA88` | `bot_get_next_player` | next player in turn |
| `func_1508CAD8` | `bot_aim_at_target` | turns a bot and its aim to an actor; the fourth argument picks the position of that actor or its point at 0x1A4. Leads the target at skill 3 and above and in table 0xB9 |
| `func_1508D850` | `bot_update_fire` | decides by distance, sight and skill if a bot fires |
| `func_1508DA1C` | `match_items_init` | no one holds an item, every item has its first timer |
| `func_1508DAEC` | `match_item_drop` | the player loses the held item, which stays there or goes back later |
| `func_1508DC24` | `match_items_update` | gives out, moves and returns the items and changes the weapon of each player |
| `func_1508E6D0` | `bot_get_action_range` | range in which a bot uses each weapon action |
| `func_1508E780` | `player_action_get_attachment` | attachment for each weapon action, put on by script command 0x4B and taken off by 0x4C |
| `func_1508E89C` | `player_take_over_bot` | a player who is out takes the actor of a bot: the actors are swapped, the bot's lives, held item and other table values are copied to the player, and the bot gets the bit in gPlayersOutMask |
| `func_1508EB90` | `player_run_script_command` | runs a script command on the actor of a player |
| `D_800872E8` | `gBotAccuracyChances` | percent chance, by bot skill, to aim without error; a failed roll sets aimError, or the wanted aim side and drop |
| `D_80087320` | `gBotFireDelays` | delay before a bot fires, by skill and distance |

## Display list check

Nothing calls this code in the retail game.

| Was | Name | Why |
| --- | --- | --- |
| `func_15040350` | `display_list_check` | walks a display list and checks its commands and addresses; called by nothing |
| `func_150403C8` | `display_list_check_commands` | the walk itself, called again for lists inside the list |
| `func_1504072C` | `display_list_test_address` | true if an address is not a multiple of 8 |
| `func_15040754` | `display_list_test_vertex_command` | true if a vertex command has a wrong range or address |
| `func_1504082C` | `display_list_test_triangle_command` | true if one of the three index bytes is odd; they hold the vertex index times two |
| `func_150408CC` | `display_list_test_list_command` | true if a display list command has a wrong address |
| `func_15040CC8` | `display_list_call_handlers_around` | calls the handler of each command from 20 before the given one to 9 after it; all handlers are empty and the result of the lookup at the end is dropped |
| `D_800844B0` | `gDisplayListCheckCallbacks` | handler for each display list command; every handler is empty |
| `D_800C6860` | `gDisplayListCheckSegments` | segment addresses found on the walk |

## Checked in the running game

The recompiled game played 27 scripted cases without a window: the seven local
matches, 19 story parts and the pause menu. It logged every call with its caller, by
address, so the logs made for the [effect names](effect_names.md) serve here too.
432 of the 535 functions ran.

| Names | What happened |
| --- | --- |
| `actor_receive_attack` | called by `actor_test_attack` 1,408 times and by `actor_take_hit` 450 times, in 20 cases |
| `bullet_hit_actor`, `bullet_test_actors` | the first runs only from the second, 914 times |
| `twin_gun_fire_slow_bullet` | only in Peace at Last, 261 times from `actor_callback_fire_twin_gun`; the other story parts with this gun use `twin_gun_fire` |
| `rocket_create`, `rocket_hit_actors` | Casualty Dept. and Countdown: 80 rockets, and 78 explosions tested against the actors |
| `missile_explode` | Casualty Dept.: 14 times, each from `actor_explode_as_missile` |
| `actor_callback_heavy_step_left`, `actor_callback_heavy_step_right` | Drunken Gits: three times each |
| `actor_impact_gib` | 32 times from `actor_apply_hit`, 29 of them in Casualty Dept. |
| `player_change_kind` | eight times in Count Batula, Mr. Barrel and Peace at Last |
| `actor_apply_current_along_path` | only in the four cases whose level has a current: Mr. Barrel, the pause case, the Poo Cabin and Zombies |
| `race_entry_update` | only the race and Drunken Gits; `race_entry_finish` ran twice in the race |
| `race_camera_update_path`, `race_camera_update_finish` | the race: 360 and 56 calls from `race_update_cameras` |
| `bot_update_sight`, `bot_get_next_index`, `match_items_update` | the matches with bots, and nowhere else |
| `ground_sprites_scatter_on_triangle` | 360 times from `ground_sprites_create` through `gGroundSpriteMethods` |
| `light_scale_set_fixed` | called only by `view_update_light_scales`, in all 27 cases |

These 64 entries of the callback, event, script and zone light tables never ran, so
their names rest on the code alone:
`actor_callback_explode_as_missile_1`, `actor_callback_flame_jet_5`,
`actor_callback_flame_jet_6`, `actor_callback_gun_smoke_2`,
`actor_callback_gun_smoke_3`, `actor_callback_shotgun`,
`actor_callback_shotgun_far`, `actor_callback_small_casing`,
`actor_callback_stop_flame_jet`, `actor_event_blink`,
`actor_event_block_hover_and_slam`, `actor_event_bounce`,
`actor_event_clear_action_flags`, `actor_event_clear_disable_run`,
`actor_event_end_action_phase_at_slow_animation`,
`actor_event_end_action_phase_on_ground`, `actor_event_fire_shot`,
`actor_event_freeze_animation`, `actor_event_ground_puff`,
`actor_event_lose_life`, `actor_event_play_channel1_to_1300`,
`actor_event_play_channel2_quiet_to_3000`, `actor_event_play_channel2_to_8000`,
`actor_event_play_sound_if_not_playing`,
`actor_event_play_surface_sound_above_water`, `actor_event_play_voice`,
`actor_event_set_action_time`, `actor_event_set_child_flag`,
`actor_event_throw_object_row_2_or_18`, `actor_event_turn_to_player`,
`actor_event_two_ground_puffs`, `actor_impact_grab_joint_7`,
`actor_impact_kill`, `actor_impact_set_attacker_script`,
`actor_impact_throw_to_spot`, `actor_script_control_attached_effects`,
`actor_script_keep_beside_target`, `actor_script_move_unless_at_point`,
`actor_script_play_channel1_to_1300`, `actor_script_raise`,
`actor_script_remove_time_1000`, `actor_script_scatter`,
`animation_end_fade_out`, `animation_end_finish_grenade_throw`,
`animation_end_finish_script_wait`, `animation_end_lose_life`,
`animation_end_play_24`, `animation_end_play_39`, `animation_end_play_3c`,
`animation_end_play_54`, `animation_end_play_af`, `animation_end_play_b6`,
`animation_end_play_bf`, `animation_end_play_c5`, `animation_end_play_de`,
`animation_end_play_next`, `animation_end_play_next_and_hold`,
`animation_end_remove_mode_1`, `animation_end_start_climb_down`,
`zone_light_start_flicker_row_10`, `zone_light_start_flicker_row_7`,
`zone_light_start_swing_127`, `zone_light_start_swing_row_2`,
`zone_light_start_swing_row_6`.

Neither did these 39 other functions:
`actor_find_by_player_index`, `actor_play_turn_to_player`,
`actor_start_death_action`, `actors_swap`, `bot_add_danger_area`,
`bot_aim_at_target`, `bot_get_next_player`, `bot_update_fire`,
`display_list_call_handlers_around`, `display_list_check`,
`display_list_check_commands`, `display_list_test_address`,
`display_list_test_list_command`, `display_list_test_triangle_command`,
`display_list_test_vertex_command`, `explosion_hit_actors_once`,
`ground_sprite_place_with_sound`, `light_effect_create_at_pointers`,
`light_effect_create_swing_127`, `light_effect_create_swing_at_joint`,
`light_effect_create_without_update`, `light_effect_follow_object_point`,
`light_effect_follow_pointers`, `light_effect_joint_destroy_event`,
`light_effect_pointers_event`, `light_effect_swing_at_joint`,
`light_effect_update_tuned_range`, `light_move_to_object_point`,
`path_find_exits_from_area`, `player_clear_team_kills`, `player_take_over_bot`,
`race_entry_allocate_extra`, `race_entry_copy_progress`,
`race_entry_find_nearest_in_direction`, `race_entry_free_extra`,
`race_entry_get_gap_by_rank`, `rocket_free`, `rocket_get_muzzle_position`,
`shot_hit_first_actor`.

No case watched the values of the globals. Their names come from the functions that
read and write them.

## Left as they are

The code tells what these do only in part, so they keep their address names:

- in `actor_animation_events.c`, the handlers that are empty and those that set `unk100`, `unk1CB`,
  `unk1FF`, `unk200` or `unk2F8`;
- the script commands that set `unk238`, `unk101` or `unk2F8`;
- the empty handlers of `gDisplayListCheckCallbacks`;
- `func_1508BF14` in the bot code, whose result has no known use.

## Members

A commit of their own names two members of `Actor`.

| Was | Name | Why |
| --- | --- | --- |
| `unk223` | `moveMode` | every movement command of a script sets it, and `actor_run_script_movement` picks the kind of movement by it |
| `unk22C` | `moveFlags` | bits that change this movement: `actor_script_change_move_flags` and the start functions of the modes set them, the movement code tests them |

`include/types.h` lists the values. Mode 7, mode 0xB and flag 2 are left out: the
code sets them, but what they are for is not clear.
