# Names of flames, the camera, timed effects, the sight and blood

[Names and their evidence](README.md) · [Effect names](effect_names.md) · [Actor, weapon and match names](actor_weapon_match_names.md)

These 876 names, 791 functions and 85 globals, come from what the code does. They
follow our conventions and wait for the maintainer's review. Each reason was read in
the C, and a second pass then tried to refute each name from the body alone. The
[recompiled game](#checked-in-the-running-game) showed which of the functions run.

## Flamethrowers and flame jets

A flamethrower trail and a flame jet are records of `characterflamethrower.c`. Their
beam, trail and light parts pick update functions from tables by number.

| Was | Name | Why |
| --- | --- | --- |
| `func_151957B0` | `texture_scroll_alloc_node` | allocates a node and puts it at the head of a two-way list; texture_scroll_create and the binding function use it |
| `func_15195D00` | `texture_scroll_bind_command` | adds a display list and the index of its tile command to a scroll's own list, unless that pair is there already |
| `D_800E08E0` | `gTextureScrollBindingTail` | tail of the list of display list bindings: set only when texture_scroll_alloc_node fills an empty list |
| `D_800E08E4` | `gTextureScrollBindingHead` | head of the same list: every new binding is stored here |
| `D_800E08E8` | `gTextureScrollTail` | tail of the list of scrolls; the searches start here and follow the previous links |
| `D_800E08EC` | `gTextureScrollHead` | head of the list of scrolls: every new scroll is stored here |
| `D_800E08F0` | `gTextureScrollNextUnnamedId` | identity of the next scroll made without a texture; starts at -2 and counts down |
| `func_151979F8` | `flame_jet_get_power_fixed_low` | power entry 0: always 1.32; the power multiplies the vector between the two nozzle points into the speed of a jet point |
| `func_15197A0C` | `flame_jet_get_power_tuned` | power entry 1: a tuning value called "power", divided by 100 |
| `func_15197A68` | `flame_jet_get_power_fixed_high` | power entry 2: always 10.9 |
| `func_15197AB4` | `flame_jet_beam_move` | beam update entry 0xA, used by flame_jet_emit_beams: moves both ends of the beam with gravity and damping |
| `func_15197BBC` | `flame_jet_beam_grow_and_fade` | second beam update entry 0xB: the size changes by a factor that the jet sets to -0.012, so it grows; the last ticks fade the alpha |
| `func_15197C10` | `flame_jet_beam_build_vertices` | beam vertex entry 9: a quad facing the camera from the start of the beam through its second point and beyond; its length is the distance between the two points times the beam's height, which the jet starts at about 3.4 or 4.5 |
| `func_15198110` | `flame_jet_emit_beams` | flame-textured beams, orange and about 40 percent opaque, thrown from two neighbouring jet points with the points' own velocities; flame_jet_update_points calls it once for a point whose intensity fell below the limit |
| `func_15198570` | `flame_jet_hit_first_player` | hit entry 0: a jet point inside the hit volume of actor 0 hurts it, sets it on fire and cuts the jet there |
| `func_1519897C` | `flame_jet_hit_flock_creatures` | hit entry 1: creatures of effect types 0x15 to 0x17 near a jet point change to type 0x18 and model 5 |
| `func_151987CC` | `flame_jet_cut_at_actors` | hit entry 2: cuts the jet at the first point near any actor but its owner; nobody is hurt |
| `func_15198C60` | `flame_jet_start_sound` | start sound entry 0: plays sound 0x1AA and returns its handle |
| `func_15198C90` | `flame_jet_move_sound` | sound update entry 0: moves the sound to the oldest point of the jet |
| `func_15198D40` | `flame_jet_stop_sound` | end sound entry 0: stops the jet's sound |
| `func_15198D88` | `flame_jet_emit_trails` | trail effects from the nozzle, spread around its direction; called by flame_jet_update_emit at the rate in the jet's record |
| `func_151990AC` | `flame_jet_emit_moving_effects` | the same with moving_effect_create and the texture D_80090514 |
| `func_151993B4` | `flame_jet_stop_emitting` | clears the emitting flag and sets the two flags that fade the near end and end the effect when under two points are left; called for events 0, 2 and 8 |
| `func_151993E4` | `flame_jet_enable_zone` | start entry 0: clears the disabled byte of the zone that belongs to the owner's id (6 to 11) |
| `func_1519944C` | `flame_jet_disable_zone` | end entry 0: sets that byte |
| `func_15199834` | `flamethrower_trail_stop` | sends event 0x26 for an actor, which destroys its flamethrower trail |
| `func_1519BE1C` | `flamethrower_trail_move_point` | moves a point by its velocity and gravity over a time |
| `func_1519BEB8` | `flamethrower_trail_enable_zone` | start entry 0: clears the disabled byte of the zone that belongs to the owner's id |
| `func_1519BF20` | `flamethrower_trail_disable_zone` | end entry 0: sets that byte |
| `func_1519BF8C` | `flamethrower_trail_start_sound` | start sound entry 0: plays sound 0x1AA and returns its handle |
| `func_1519BFBC` | `flamethrower_trail_move_sound` | sound update entry 0: moves the sound to the oldest point of the trail |
| `func_1519C06C` | `flamethrower_trail_stop_sound` | end sound entry 0: stops the trail's sound |
| `func_1519C09C` | `flamethrower_light_create` | makes a light effect that follows a flamethrower trail; called by flamethrower_trail_create if flag 1 is set |
| `func_1519C200` | `flamethrower_light_free_later` | light free-later entry 0x22 |
| `func_1519C22C` | `flamethrower_light_free` | light free entry 0x22 |
| `func_1519C258` | `flamethrower_light_release` | clears the trail's pointer to its light; called by the two free functions |
| `func_1519C26C` | `flamethrower_beam_move` | beam update entry 0x1F: moves both ends of the beam with gravity and damping |
| `func_1519C4E4` | `flamethrower_beam_shrink_and_fade` | second beam update entry 0x22: lowers the width and height by a factor each tick, and the last ticks lower the alpha |
| `func_1519C56C` | `flamethrower_beam_build_vertices` | beam vertex entry 0x1A: a quad along the beam that faces the camera |
| `func_1519C910` | `flamethrower_trail_test_animation` | continue entry 0: true while the owner plays one of the two animations stored in the trail |
| `func_1519C948` | `flamethrower_trail_attack_28` | attack entry 0: attack 0x1C at each quarter of the length |
| `func_1519C970` | `flamethrower_trail_attack_29` | attack entry 1: attack 0x1D at each half of the length |
| `func_1519C998` | `flamethrower_trail_attack_29_dense` | attack entry 2: attack 0x1D at each fifth of the length |
| `func_1519CDB0` | `flamethrower_trail_apply_attacks` | calls area_attack_apply at even steps along the trail for the owner |
| `func_1519C9C4` | `flamethrower_timer_create_trail` | expired entry 7 of the timed effects: makes a flamethrower trail for the stored actor |
| `func_1519CD64` | `flamethrower_timer_update` | tick entry 0x23 of the timed effects: ends the timer if its actor is gone |
| `D_8008F870` | `gFlameJetPowerCallbacks` | the three power functions; read by flame_jet_create and flame_jet_update_emit |
| `D_8008F87C` | `gFlameJetStartCallbacks` | called once by flame_jet_create |
| `D_8008F880` | `gFlameJetHitCallbacks` | called by flame_jet_update_points each update; 0 ends the jet |
| `D_8008F88C` | `gFlameJetEndCallbacks` | called by the two free functions |
| `D_8008F890` | `gFlameJetStartSoundCallbacks` | called by flame_jet_create; the result is the sound handle |
| `D_8008F894` | `gFlameJetMoveSoundCallbacks` | called by flame_jet_update_points |
| `D_8008F898` | `gFlameJetStopSoundCallbacks` | called by the two free functions |
| `D_8008F8A4` | `gFlamethrowerTrailStartCallbacks` | called once by flamethrower_trail_create |
| `D_8008F8A8` | `gFlamethrowerTrailAttackCallbacks` | called by the third update function of the trail |
| `D_8008F8B4` | `gFlamethrowerTrailEndCallbacks` | called by flamethrower_trail_release |
| `D_8008F8B8` | `gFlamethrowerTrailStartSoundCallbacks` | called by flamethrower_trail_create; the result is the sound handle |
| `D_8008F8BC` | `gFlamethrowerTrailMoveSoundCallbacks` | called by flamethrower_trail_update_points |
| `D_8008F8C0` | `gFlamethrowerTrailStopSoundCallbacks` | called by flamethrower_trail_release |
| `D_8008F8C4` | `gFlamethrowerTrailContinueCallbacks` | called by flamethrower_trail_update_points; 0 ends the trail |
| `func_15014004` | `zone_store_flamethrower_zone` | zone init entry 0: stores the zone in gFlamethrowerZones at the index in unk_1C |
| `D_800E0900` | `gFlamethrowerZones` | six zones, one for each owner id 6 to 11; the start and end callbacks of the flames switch them on and off |
| `func_15070C18` | `actor_callback_stop_flamethrower` | calls flamethrower_trail_stop for the current actor |

## The camera and helpers

| Was | Name | Why |
| --- | --- | --- |
| `func_15123070` | `camera_update_relative_yaw` | sets relativeYaw: the actor's yaw less the camera's, less 180; in zone sub-types 10 and 14 yaw less the direction between the faced point and focus |
| `func_1512317C` | `camera_update_aim_mode` | goes to movement mode 0x100 when button 0x10 is pressed and nothing in the way (falling, stunned, carried, on fire, dead), and back to the saved mode when it is let go |
| `func_15123508` | `camera_store_pan_direction` | stores -1 or 1 in unk6B0 for buttons 2 and 1 while the mode flag for panning is set |
| `func_151236D0` | `camera_update_special_flags` | sets the flags for climbing, drunk, transport and under water, and calls the enter, stay and leave functions of the water surface |
| `func_15123A54` | `camera_update_distance` | picks targetDistance, shortens it to the wall behind the actor, eases distance to it and places the camera at that distance |
| `func_15124770` | `camera_set_second_actor` | stores a second actor (0: none); focus is then the middle of the two |
| `func_151247C0` | `camera_update_focus` | moves focus to the actor, or to the middle of the two actors, and copies x and z to lookAt |
| `func_15124C38` | `camera_update_look_at_height` | height of the point looked at, from the actor's height, action and depth; writes lookAt.y, or the caller's variable if one is given |
| `func_1512523C` | `camera_update_pitch` | pitch from position to lookAt, less pitchOffset, plus addedPitch |
| `func_15125330` | `camera_update_yaw` | yaw from the horizontal direction between position and lookAt |
| `func_15125394` | `camera_update_mode_index` | movementModeIndex: number of the lowest bit set in movementMode |
| `func_151253CC` | `camera_update_scene_view` | the update in movement mode 0x40000, in which scenes place the camera: only angles and the view matrix; returns 0 in other modes |
| `func_15125490` | `camera_test_actor_depth` | for an actor in water: 0 under 100 units from the surface, 1 over 300; in between the result is not set |
| `func_15125594` | `camera_update_angles` | pitch, yaw, the yaw with offset used for drawing, and the direction |
| `func_15125608` | `camera_set_zoom_speeds` | writes 3.0 and 2.5 to distanceSpeedXZ and distanceSpeedY; camera_update_zoom calls it when the preset button changes the distance |
| `func_151256BC` | `camera_update_sway` | sways the view with a slow sine while the actor is drunk or a menu is shown, and lets it die down afterwards |
| `func_15125924` | `camera_update_swim_mode` | goes to movement mode 0x80 when the actor is deep in water, and back when it is not |
| `func_15125A6C` | `camera_update_front_view` | in action 0x2A puts a scene camera in front of the actor, facing it; takes it away afterwards |
| `func_15125C40` | `camera_force_aim_button` | in actions 3 and 0x1A holds button 0x10 down for the player, two frames after the action starts |
| `func_15125DB4` | `camera_filter_buttons` | takes away or forces camera buttons by action, movement mode and state of the actor |
| `func_15126138` | `camera_follow_actor` | updates focus and the height looked at, and notes whether the actor moved |
| `func_1512623C` | `camera_get_first_person_eye` | position of the eye: a point on joint 3 or 4, or three quarters up the actor |
| `func_15126378` | `camera_update_first_person` | starts, runs and ends the first person view of the actions that have one; returns 1 while it runs |
| `func_15127520` | `camera_update_zoom_sound` | sound callback of the first person view: one sound while the zoom changes, another when it stops |
| `func_151277B0` | `camera_update_turn_sound` | sound callback of the first person view: sound 0x61C while the view keeps turning, 0x61D when it stops |
| `func_151279A0` | `player_update_first_person` | the same view for a player without a camera update: only the view angles, origin and target in the extension |
| `func_15127EB8` | `camera_leave_first_person` | restores the mode, removes the sight, sets the field of view back and shows the actor in this view again |
| `func_15127FEC` | `camera_start_blend` | sets blend stage 1 and stores the point looked at; camera_process_commands calls it when a scene ends with a blend time |
| `func_15128030` | `camera_update_blend` | moves lookAt, distance, height, yaw and offsets from the scene's end to the normal camera over the blend time |
| `func_151283B8` | `camera_run_movement_mode` | calls the function of the current movement mode |
| `func_151284C4` | `camera_finish_update` | builds the view matrix, stores the actor's position and counts snapUpdates down; after a second with both sides blocked puts the camera on the actor |
| `func_15128540` | `camera_run_exclusive_mode` | runs the modes that replace the normal update (scene, menu, close view, overview, first person); returns 0 when the normal update has to run |
| `func_1512868C` | `camera_reset_to_player` | clears the save slots and goes back to movement mode 1 on the player of this view |
| `func_15128774` | `camera_place_on_actor` | puts the camera at the actor's position, facing as the actor does, and asks for one update without smoothing |
| `D_800894E0` | `gCameraZoomSounds` | two rows of three sounds: zoom changing, zoom stopped, zoom at its end; row by the top bit of the sound's key |
| `func_151287E0` | `camera_update_angle_offsets` | eases pitchOffset and yawOffset to values from the relative yaw and the actor's speed, by the row angleOffsetPreset |
| `D_800894F0` | `gCameraAngleOffsetPresets` | five numbers a row, chosen by angleOffsetPreset; read only by camera_update_angle_offsets |
| `func_15122440` | `camera_move_swim` | function of movement mode 0x80, for actors swimming under water or flying: behind the actor, with its pitch |
| `func_15122980` | `camera_move_follow` | function of movement modes 1 and 0x800: turns partly with the actor's movement, then distance, height and floor |
| `func_15129934` | `camera_move_fixed` | function of movement mode 0x40: stays at the camera point until lookAt is farther than fixedMaxDistance |
| `func_15121C80` | `camera_move_behind_actor` | function of movement mode 8: turns yaw to behind the actor |
| `func_151220D0` | `camera_move_follow_current_yaw` | function of movement mode 2: takes yaw from where the camera is, then as mode 1 |
| `func_15122170` | `camera_move_face_point` | function of movement mode 0x400: keeps the actor between the camera and the faced point |
| `func_15120158` | `camera_move_aim` | function of movement mode 0x100, entered with the aim button |
| `func_1512DEA4` | `camera_move_along_line` | function of movement mode 0x800000: moves along the line that camera_init_line sets |
| `func_1512DD50` | `camera_init_line` | start and direction of a line through a zone, from the zone's centre, half length and angles |
| `func_1512A360` | `camera_update_menu_view` | calls menu_update_camera for the view; movement mode 0x80000 |
| `func_1512E4B0` | `camera_update_close_view` | movement mode 0x100000: 60 units from a player's head height, turned with the player |
| `func_151219D0` | `camera_update_overview` | movement mode 0x200000: one view of all players and bots; looks at their largest x, middle z and mean height plus 150, from further along x at a distance that grows with their spread in z only |
| `func_1512C490` | `camera_build_view_matrix` | adds the offsets, writes the view matrix and turns it by shake, roll, offsets and the view animation |
| `func_1512D070` | `camera_stretch_view` | scales the view matrix by a slow sine under water, when drunk and in menus |
| `func_1512D238` | `camera_load_view_animations` | loads the four view animations and their lengths |
| `func_1512D2E4` | `camera_start_view_animation` | stores the number of the animation and sets stage 1 |
| `func_1512D2F8` | `camera_update_view_animation` | stage 1 to 2, then counts frames and ends at the length |
| `D_800DC280` | `gCameraViewAnimations` | the four animations loaded by camera_load_view_animations: 24 bytes a frame |
| `D_800DC290` | `gCameraViewAnimationLengths` | their lengths in frames: size divided by 24 |
| `func_1512ABF8` | `camera_init_depth_scan` | copies the scan settings for each view and halves them for split screen and by a quarter in two tunnels; clears the hits |
| `func_1512AD54` | `camera_swing_past_obstacle` | scans the depth row around lookAt and turns the camera round lookAt by the angle found |
| `func_1512B100` | `camera_update_obstacle_scan` | runs the scan and swing unless the mode, a zone, climbing or transport forbids it |
| `func_1512B5FC` | `camera_depth_hit_store` | stores the pixel distance and depth difference of a hit and whether the distance grows |
| `func_1512B630` | `camera_depth_hit_test` | compares a depth difference with the limit; state 2 inside the inner part of the scan, 1 outside, 0 for no hit |
| `func_1512B730` | `camera_get_swing_angle` | angle from the hits at the left and right; counts the times for both sides blocked |
| `D_80089590` | `gCameraDepthScanDefaults` | width, height and limits of the depth scan for each distance preset; copied by camera_init_depth_scan |
| `D_800DC200` | `gCameraDepthScanSettings` | the copy for each view and distance preset |
| `D_800DC0C0` | `gCameraDepthHits` | four hits and a side for each view |
| `func_1512BB10` | `camera_resolve_collision` | moves the camera out of walls and floors with actor_collide_with_triangles |
| `func_1512C068` | `camera_update_control_yaw` | when the camera is closer than 42 units, sets the yaw used for the stick to the side; eases it back afterwards |
| `func_1512C150` | `camera_ease_control_yaw` | moves controlYaw towards yaw by a share that grows each step; at 1 controlYaw is given up |
| `func_1512E140` | `camera_update_height` | eases the height above the base to targetHeight, under the ceiling and over the water |
| `func_1512A390` | `camera_update_floor` | finds the floor and water below the camera and from them baseY, the level the height is measured from |
| `func_1512D980` | `camera_shake_update` | offsets and roll of the running shake from sines, with its rise, falls and end |
| `func_1512D6F0` | `camera_shake_stop` | clears the shake of a view and sets state 5 |
| `D_800DC2C0` | `gCameraShakes` | one shake for each view; written by the shake functions and read by camera_build_view_matrix |
| `func_1512E8E0` | `camera_apply_zone` | puts the settings of the camera zone in force, by its sub-type, and undoes those of the zone before |
| `func_1512FE00` | `camera_apply_zone_flags` | sets or clears mode flags by the zone's number unk8 after saving the mode |
| `func_15130230` | `camera_run_level_update` | calls the scene's own camera function, if it has one |
| `D_80089670` | `gLevelCameraUpdateCallbacks` | the camera functions of the levels, by cameraUpdateCallback of the scene header |
| `func_1512D66C` | `camera_clear_commands` | sets both indices of the view's command queue to 0 |
| `func_150054C4` | `camera_init` | clears a camera and gives it the player, mode, presets and planes to start with |
| `func_1511FC60` | `camera_start_aim` | sets up angle, offsets and distance for movement mode 0x100; called when that mode starts |
| `func_151216F8` | `camera_set_aim_offsets` | upward and side offsets and distance of the aiming view, by action and level |
| `func_151218C4` | `camera_check_aim_release` | when button 0x10 is up: sets the values for going back from aiming and removes the sight |
| `func_15121490` | `player_update_aim_view` | view origin, target and direction in the extension while button 0x10 is held in the gun actions; for a player without a camera update |
| `func_15121C00` | `camera_turn_to_yaw` | eases yaw to a given angle at given rates |
| `D_800DC000` | `gCameraBlendDistance` | distance during a blend; written by camera_update_blend, read by camera_update_distance |
| `D_800DC004` | `gCameraBlendHeight` | height during a blend; written by camera_update_blend, read by camera_update_height |
| `D_800894C0` | `gSwimCameraPitch` | pitch kept by camera_move_swim until the actor's differs by 10 degrees |
| `D_80089520` | `gCameraIgnoredSceneEnds` | how many scene end commands are still to be ignored; set by an event command |
| `D_80089524` | `gCameraSceneFirstPersonView` | firstPersonView of each view when its scene started |
| `D_80089534` | `gCameraSceneAimState` | aimState of each view when its scene started |
| `D_800DC010` | `gCameraSceneBackups` | copies of the cameras made at a scene's start and put back at its end |
| `D_800D2DB0` | `gCameraSceneReturnYaw` | yaw that replaces returnYaw at the next scene end; 999 for none |
| `D_800DC020` | `gCameraPoints` | the level's camera points, loaded by cameras_init_level |
| `D_80089550` | `gCameraPointCount` | number of them: size divided by 24 |
| `D_800DC024` | `gCameraFixedPoint` | the point the fixed camera uses; written and read only while a zone sets it |
| `func_15096970` | `camera_point_views_clear` | clears the three timed views from camera points; called at level start |
| `func_150969A0` | `camera_point_view_test_earlier` | 1 if an entry before the given one is in use |
| `func_15096A68` | `camera_point_view_update` | starts the view from a camera point, and ends it when its time is over or the actor is dead |
| `func_15096D08` | `camera_point_views_update` | updates the entries in use, stopping at the first that is still running |
| `func_15097798` | `camera_point_view_move_back` | moves camera and focus away from the point looked at while such a view runs |
| `D_800D2DC0` | `gCameraPointViews` | three timed views from camera points: state, view, point, time and flags |
| `D_800D2DB4` | `gCameraPointViewActive` | 1 while a view from a camera point is shown |
| `D_800D2DB8` | `gCameraPointViewLookAtY` | lookAt.y kept when such a view starts and put back at its end |
| `D_800D2E30` | `gCameraPointViewSpeeds` | how fast camera_point_view_move_back moves; 1 unless the command gives a number |
| `func_15096D78` | `event_command_camera` | event command handler 0xC: moves, modes, offsets, shake and views of one camera |
| `func_1509759C` | `event_query_camera` | event query handler 0xE: yaw, distance to a camera point and side of an actor |
| `func_1509C440` | `event_command_cutscene` | event command handler 0: starts a scene now or stores it to start later |
| `func_1509C7C8` | `event_query_cutscene` | event query handler 0: whether a scene, or this one, runs |
| `func_1509C8FC` | `cutscene_set_origin_to_actor` | sets the origin of a scene, or of the one to come, to an actor's position and the camera's yaw |
| `func_1515BA1C` | `camera_water_stay` | called each update under water; makes the bubble emitter of the view |
| `func_1515BA54` | `camera_water_leave` | called when the camera comes out of the water; makes the splats on the screen |
| `func_1515BA80` | `camera_water_enter_at_once` | called when the camera gets under water by a jump; removes the splats |
| `func_1515BAAC` | `camera_water_enter` | called when the camera goes under water; removes the splats |
| `func_1515B5F4` | `screen_liquid_splats_remove` | sends event 0xB for a view, which destroys its splats |
| `func_1515B62C` | `screen_liquid_splat_event` | event entry 1 of the screen effects: destroyed by event 0xB for its view |
| `func_1515B674` | `screen_liquid_splats_create` | ten splats on the screen with the splat texture of the level's liquid |
| `func_1515B994` | `screen_liquid_splat_update` | update entry 2 of the screen effects: moves down the screen faster and faster and gets longer |
| `func_15048C30` | `math_asin` | arc sine as a ratio of polynomials; 1 gives half pi |
| `func_15048F20` | `vector_add` | sum of two vectors |
| `func_15048F58` | `vector_subtract_second` | first less second, the other way round than vector_subtract |
| `func_1504917C` | `vector_normalize_or_zero` | scales a vector to length 1 and leaves the zero vector as it is, which vector_normalize does not test |
| `func_150491EC` | `vector_get_direction` | unit vector from the first point to the second |
| `func_15048FC8` | `vector_get_yaw_degrees` | horizontal direction of a vector in degrees, 0 to 360 |
| `func_150490A8` | `vector_get_yaw_byte` | the same in 256 steps |
| `func_15048720` | `math_lerp_degrees` | between two angles the short way round |
| `func_15048B10` | `matrix_invert_rigid` | inverse of the turn and shift of a matrix; its scale is left out |
| `func_1510B32C` | `view_set_field_of_view_twice` | sets the field of view now and keeps the values for the next frame |
| `func_1510B458` | `view_set_clip_planes` | builds the projection with a near and a far plane, 0 for the scene's, and keeps them for the next frame |
| `func_1510B51C` | `views_apply_clip_planes` | the second time, for the other frame buffer |
| `func_1510B5F8` | `view_build_projection` | perspective matrix of a view, converted to fixed point |
| `D_800D9AF0` | `gViewFieldOfViewPending` | 1 when a field of view waits for views_apply_field_of_view |
| `D_800D9AF8` | `gViewPendingClipPlanes` | near and far plane of each view for the next frame; -1 for none |
| `D_800D9B18` | `gViewClipPlanesPending` | 1 when planes wait for views_apply_clip_planes |
| `func_1512C20C` | `camera_apply_keep_out` | pushes the camera out of the upright cylinder set by a zone (keepOutX, keepOutZ, keepOutRadius) and clears the request |
| `D_800895B0` | `gCameraKeepOutDistance` | distance from focus to the camera after such a push, 0 without one; written by camera_apply_keep_out, tested by camera_update_distance |

## Electricity, sparks and lightning

A timed effect calls its tick function each frame. "Tick 0x3C" is the entry of the
tick table that the maker names.

| Was | Name | Why |
| --- | --- | --- |
| `func_150DFEFC` | `electrified_actor_effect_update` | gives its actor flickering white lights, electric arcs and spark bursts at random intervals |
| `func_150E02C0` | `electrified_actor_effect_event` | event callback of the electrified actor effect: event 0x3D ends it, the rest follow the actor |
| `func_15107700` | `actor_electric_arc_create` | casts a ray outward from a point on the actor's surface and makes an arc to the surface it hits |
| `func_15107B78` | `actor_spark_burst_create` | makes a spark burst at a point on the actor's surface given by yaw and pitch |
| `func_15107C1C` | `actor_joint_electric_arc_create` | casts a ray from a point fixed to a joint and makes an arc to the surface it hits |
| `func_15107AE0` | `electric_arc_set_straight_axes` | puts the two control points of an arc at one and two thirds of the straight line |
| `func_150151D4` | `zone_create_electric_arc_emitter` | zone callback that makes the timed effect with tick 0x3C, electric_arc_emitter_update |
| `func_15104C44` | `electric_arc_emitter_update` | makes electric arcs at random while its time runs |
| `func_15104FF8` | `electric_arc_emitter_event` | event 0x38 starts the emitter for 300 ticks |
| `func_15015354` | `zone_create_electric_rectangle` | zone callback that works out the corners of the zone's rectangle and makes the timed effect with tick 0x3D |
| `func_151050B0` | `electric_rectangle_update` | while its time runs, makes chains of arcs between two different sides of the rectangle |
| `func_15105548` | `electric_rectangle_event` | event 0x38 starts the arcs for 300 ticks |
| `func_15015644` | `zone_create_electric_danger` | zone callback that makes the timed effect with tick 0x44, electric_danger_update |
| `func_15105BC8` | `electric_danger_update` | while it is on, marks its place as a danger area for the bots |
| `func_15105848` | `electric_danger_event` | event 0x38 makes one burst of trails and switches the danger on, event 0x39 switches it off |
| `func_151058B4` | `electric_danger_emit_burst` | emits a number of trails that grows with the area of the zone |
| `func_15015300` | `zone_create_electric_effect` | calls the maker in gElectricZoneMakers that the zone's setting picks |
| `D_80082F70` | `gElectricZoneMakers` | the electric rectangle and the electric ring |
| `func_1500EE94` | `zone_create_electric_ring` | makes the timed effect with tick 0x46 for a zone |
| `func_150B6110` | `electric_ring_update` | while the zone is not in state 1, makes chains of arcs between points on the ring at the top of the zone; sends event 0x4A when it enters state 1 |
| `func_15106F98` | `electric_arc_chain_create` | makes a chain of 2^n arcs between two points and jitters the points between them |
| `func_151070F8` | `electric_arc_chain_subdivide` | places the middle point between two points of the chain at a random share of the way and repeats for both halves |
| `func_151072BC` | `electric_arc_chain_update` | once the current arc has gone, creates the next arc of the chain, and ends after the last |
| `func_151076A4` | `electric_arc_chain_event` | passes an event to the handler that the chain selected |
| `func_1510764C` | `electric_arc_chain_free_later` | free-later callback: destroys the current arc first |
| `func_15107678` | `electric_arc_chain_free` | free callback: destroys the current arc first |
| `func_1510761C` | `electric_arc_chain_destroy_child` | destroys the arc of the chain that is still there |
| `D_80088C38` | `gElectricArcChainEventCallbacks` | handlers for events sent to an arc chain |
| `func_150124A0` | `barn_arena_create_sparking_walls` | casts thirty rays from the middle of the arena, keeps the points they hit and makes the timed effect with tick 7 |
| `func_15156B54` | `sparking_walls_update` | after a random delay makes sparks and a white light at one of the kept points |
| `func_150B53D0` | `actor_electric_shock_create` | makes the timed effect with tick 0x24 for an actor |
| `func_150B54A8` | `actor_electric_shock_update` | keeps a white tint on its actor and makes electric arcs and spark bursts on it |
| `func_150B5840` | `actor_electric_shock_event` | event 0 ends the effect of its actor, event 0x2D changes the actor |
| `func_150B57E8` | `actor_electric_shock_free_later` | free-later callback |
| `func_150B5814` | `actor_electric_shock_free` | free callback |
| `func_15011A78` | `actor_create_joint_arcs` | makes the timed effect with tick 0x55 for an actor |
| `func_150F64DC` | `joint_arcs_update` | after a random delay plays a sound and makes a light and two or three arcs from a point of its actor |
| `func_150F6850` | `joint_arcs_event` | event callback: follows or ends with its actor |
| `func_150EEF80` | `lightning_beam_create` | makes a beam from a slot of an actor to the actor with id 0x12, with two lightning bolts and a glow |
| `func_150EEE00` | `actor_fire_lightning_beam` | unless the slot's part is hidden, makes the lightning beam and a short white light at the slot |
| `func_150EF38C` | `lightning_beam_update` | keeps the beam between the slot of its actor and the target, and ends when either is gone |
| `func_150EFB80` | `lightning_beam_sparks_update` | emits trails from the far end of the beam while it hits something |
| `func_150F02C0` | `lightning_beam_sparks_free_later` | free-later callback: clears the beam's pointer to the sparks first |
| `func_150F02EC` | `lightning_beam_sparks_free` | free callback: clears the beam's pointer to the sparks first |
| `func_150F0318` | `lightning_beam_sparks_unlink` | clears the beam's pointer to the sparks |
| `func_1500EE18` | `actor_spark_bursts_create` | makes the timed effect with tick 0x45 for an actor |
| `func_150B5950` | `actor_spark_bursts_update` | at random makes a burst at its actor and one at a point of joint 5 |
| `func_150B5A3C` | `spark_trail_burst_create` | throws five to ten colored trails from a point |
| `func_150B5C38` | `spark_trail_burst_create_large` | throws 13 to 20 colored trails from a point |

## Timed effects of zones and levels

| Was | Name | Why |
| --- | --- | --- |
| `func_150F4D5C` | `camera_drifting_model_emitter_create` | makes the timed effect whose tick (0x56) is camera_drifting_model_emitter_update |
| `func_150F4DEC` | `camera_drifting_model_emitter_update` | on the frames its condition allows, starts models at a point beside the camera and sends them to a point on its other side |
| `func_150F51BC` | `drifting_models_take_request` | returns the request flag and clears it; the only condition of the camera emitter |
| `func_150F51A0` | `zone_request_drifting_models` | zone callback that sets the request flag the camera emitter takes |
| `D_80088B40` | `gDriftingModelsRequested` | set by the zone callback, returned and cleared by the emitter's condition |
| `func_150F4570` | `drifting_model_create` | creates a model that travels from the first point to the second at the given speed while it circles around that line |
| `D_80088B20` | `gDriftingModelChoices` | two sets of model ids and sizes, from which the two emitters pick one at random |
| `D_80088B38` | `gDriftingModelConditions` | conditions the camera emitter can test before it starts a model |
| `func_150FAA40` | `zone_drifting_model_emitter_create` | makes one emitter that sends models from zone 35 to zone 34, unless one exists |
| `func_150FAAEC` | `zone_drifting_model_emitter_update` | starts drifting models from a random point of the first zone to one of the second |
| `func_150FACE4` | `zone_drifting_model_emitter_event` | destroys the emitter on events 0x4E and 0x4F |
| `D_80088B60` | `gZoneDriftingModelEmitterStarted` | set when the zone emitter is created, which keeps a second one from being made |
| `func_150E1060` | `placed_object_smoke_emitter_create` | makes the emitter for one of the two placed objects in gSmokeEmitterObjectIds |
| `func_150E114C` | `placed_object_smoke_emitter_update` | emits smoke sprites from a point fixed to its placed object, while that object can be seen |
| `D_800A0FE0` | `gSmokeEmitterObjectIds` | ids of the two placed objects that get a smoke emitter |
| `func_15013778` | `zone_create_bubble_column` | zone callback that makes the timed effect with tick 0x19, bubble_column_update |
| `func_15159C08` | `bubble_column_update` | emits bubbles that rise from a disc through the height of the zone |
| `func_150139AC` | `zone_create_flame_emitter` | zone callback that makes a flame emitter from the template the zone's setting picks |
| `func_151A5660` | `flame_emitter_update` | starts flames at random points of its region, with sizes, life and speeds drawn from the template's ranges |
| `D_80095FA0` | `gFlameEmitterTemplates` | the six sets of ranges for a zone's flame emitter |
| `func_15014094` | `zone_create_ground_beam_emitter` | zone callback that makes the timed effect with tick 0x21, ground_beam_emitter_update |
| `func_151CE6D0` | `ground_beam_emitter_update` | starts upright beams on the ground at random points of the zone |
| `func_150142EC` | `zone_create_explosion_emitter` | zone callback that makes the timed effect with tick 0x29, explosion_emitter_update |
| `func_150E9E34` | `explosion_emitter_update` | starts explosions at random points of its zone |
| `func_150E9890` | `explosion_burst_create` | makes a flame-colored sprite, a number of model fragments thrown upward and a short white light at a point |
| `func_150144B8` | `zone_create_bullet_sweep_emitter` | zone callback that makes the timed effect with tick 0x2A, bullet_sweep_emitter_update |
| `func_151C4644` | `bullet_sweep_emitter_update` | starts a sweep of bullets after a random delay |
| `func_151C4820` | `bullet_sweep_update` | fires the bullets of one sweep while it turns |
| `func_1501474C` | `zone_create_moving_light_emitter` | zone callback that packs the zone's colour and speeds and makes the timed effect with tick 0x2C |
| `func_150EAB10` | `moving_light_emitter_update` | starts lights that travel between a random point on one side of a rectangle and one on the other side, in either direction |
| `func_15014B60` | `zone_create_rotating_lights` | zone callback that makes the timed effect with tick 0x2E, rotating_lights_update |
| `func_150D1C30` | `rotating_lights_update` | turns six coloured lights that are cast on the walls from one point |
| `func_150D1F6C` | `rotating_lights_event` | switches the lights on and off, sets their speed, stops or destroys them |
| `func_150D20B0` | `rotating_lights_free_later` | free-later callback: destroys the six lights first |
| `func_150D20DC` | `rotating_lights_free` | free callback: destroys the six lights first |
| `func_150D2054` | `rotating_lights_destroy_children` | destroys each of the six light effects that exists |
| `func_15014F6C` | `zone_create_beam_fan_emitter` | zone callback that makes the timed effect with tick 0x31, beam_fan_emitter_update |
| `func_150D26F0` | `beam_fan_emitter_update` | starts a beam fan at random intervals while it is switched on |
| `func_150D32FC` | `beam_fan_emitter_event` | event callback of the emitter: event 0x34 starts a single beam fan |
| `func_150D278C` | `beam_fan_create` | makes a red, green or blue beam fan with a random first angle and turning speed |
| `func_150D2924` | `beam_fan_update` | emits beams from one point to a point that turns around a circle |
| `func_15015104` | `zone_create_flame_column` | zone callback that disables the zone and makes the timed effect that starts a flame column on event 0x35 |
| `func_151A5F70` | `flame_column_event` | on event 0x35 with the effect's id in the list, starts the column if the zone is disabled, and enables the zone |
| `func_151A6068` | `flame_column_create` | creates an upright beam with the flamethrower trail's texture and the radius and height of its zone; flag 1 adds an orange flickering light and sound 0x1AA |
| `func_150106D0` | `zone_create_green_vapor_emitter` | zone callback that makes the timed effect with tick 0x59, green_vapor_emitter_update |
| `func_150EC520` | `green_vapor_emitter_update` | starts vapor vents at random points on the ground of the zone, at a rate by its area |
| `func_150EC6B0` | `green_vapor_vent_update` | emits green sprites that rise from one point on the ground |
| `func_1500A990` | `zone_ambient_start_color_cycle` | ambient callback that makes the timed effect with tick 0x2D, ambient_color_cycle_update |
| `func_150D2450` | `ambient_color_cycle_update` | sets the ambient light from three sine waves, one for each color |
| `func_15011F20` | `zone_ambient_start_bright_red_flicker` | ambient callback that makes the timed effect with tick 0x47 |
| `func_150D1B40` | `ambient_bright_red_flicker_update` | moves the red of the ambient light at random between 86 and 255 |
| `func_15011FA0` | `zone_ambient_start_dim_red_flicker` | ambient callback that makes the timed effect with tick 0x48 |
| `func_150D149C` | `ambient_dim_red_flicker_update` | moves the red of the ambient light at random between 50 and 123 |
| `func_150120B0` | `zone_ambient_start_switched_light` | ambient callback that makes the timed effect with tick 0x1E and the event callback that can stop it |
| `func_150FA468` | `ambient_switched_light_event` | events 0x4C to 0x4F: stop and go dark, run again, stop, stop and go to full light |
| `func_150D2110` | `strobe_light_create` | counts one more strobe light and makes its timed effect |
| `func_150D21CC` | `strobe_light_update` | repeats a cycle of a lit and a dark part, and sets full ambient light in the lit part |
| `func_150D22F4` | `strobe_light_draw` | covers the view with white in the lit part and with black in the dark part, each at its own opacity |
| `func_150D227C` | `strobe_light_free_later` | free-later callback: takes the strobe light off the count |
| `func_150D22A8` | `strobe_light_free` | free callback: takes the strobe light off the count |
| `func_150D22D4` | `strobe_light_uncount` | takes one from gStrobeLightCount |
| `D_800D9900` | `gStrobeLightCount` | number of strobe lights that exist |
| `func_150D2374` | `strobe_light_emitter_update` | starts a strobe light of random length after a random delay, again and again |
| `func_1515D088` | `zone_create_colored_trail_emitter` | makes a trail emitter from one of the two rows of gColoredTrailEmitterSettings |
| `func_1515D130` | `colored_trail_emitter_update` | emits colored trails from random points on the upper half of a sphere around the zone's origin |
| `D_800A64A0` | `gColoredTrailEmitterSettings` | the two rows of rates, sizes and speeds a zone's trail emitter can use |
| `func_1515AA84` | `scatter_effect_emit_smoke_source` | emit callback of a scatter effect: makes the timed effect with tick 0x3F at the point |
| `func_151A0A10` | `ground_bits_ring_create` | keeps the place of an actor and the kind of ground below it and makes the timed effect with tick 1 |
| `func_151A0AF8` | `ground_bits_ring_update` | throws a few small bits up from a circle of random size around the kept place |
| `func_151DC8BC` | `smoke_vent_create` | makes the timed effect with tick 0x5B at a point, with a burst first if asked |
| `func_151DC97C` | `smoke_vent_update` | emits sprites that rise from its point |
| `func_150B1EE0` | `scatter_effect_emit_smoke_vent` | emit callback of a scatter effect: makes the timed effect with tick 0x49 at the point |
| `func_150B1F90` | `scatter_smoke_vent_update` | emits sprites that rise from its point |
| `func_151CF898` | `ground_vapor_create_near_camera` | at random, finds the ground in front of the camera and makes the timed effect with tick 0x20 there |
| `func_150AF328` | `ground_vapor_update` | emits sprites that rise from its point on the ground |
| `func_150C29F0` | `disc_flame_emitter_expire` | starts a flame at a random point of its disc and waits for its next turn |
| `func_150E8854` | `distant_blast_timer_create` | makes the timed effect with tick 0x35, called when three war levels start |
| `func_150E88C0` | `distant_blast_timer_update` | after a random delay of 201 to 538 calls distant_blast_create |
| `func_150E8A80` | `distant_blast_dust_create` | makes the timed effect with tick 0x33 for 30 to 70 ticks |
| `func_150E8B1C` | `distant_blast_dust_update` | starts dust sources at random points of the weighted zones, less than 1,800 from the camera |
| `func_150E8D5C` | `distant_blast_dust_source_update` | emits brown sprites around its point |
| `func_150E90DC` | `distant_blast_debris_create` | makes the timed effect with tick 0x36 for 5 to 30 ticks |
| `func_150E9178` | `distant_blast_debris_update` | starts debris sources at random points of the weighted zones, less than 1,400 from the camera |
| `func_150E93DC` | `distant_blast_debris_source_update` | emits model pieces from its point |
| `func_150E68B0` | `zone_fire_tracer` | at random, and not in one cutscene, starts a stream of shots from one place to another |
| `func_150E6B84` | `tracer_stream_update` | fires shots whose direction swings around the line to the target |
| `func_15149550` | `flame_create` | creates an upright beam with one of two moving flame textures, or a third, that changes its width and height |
| `func_1514AB5C` | `flames_create_in_circle` | makes the given number of flames at random points of a circle, with sizes from ranges |
| `func_1514AD9C` | `flame_create_short_lived` | makes one flame of random size for 16 to 32 ticks |
| `func_1514B034` | `flames_create_around_point` | makes 16 to 27 short flames within 42 of a point |
| `func_15013DE8` | `zone_create_flame` | zone callback that makes one flame that fits the width and height of the zone |
| `func_150DF4B8` | `ground_point_create_flame` | makes a flame of random size at a point found on the ground |
| `func_150C2C00` | `distant_flame_emitter_update` | starts flames 3,900 to 5,178 from the middle of the level, only on the side the camera is on |
| `func_150E8930` | `distant_blast_create` | shakes the camera, starts the rumble, makes dust and debris in the weighted zones and plays two low sounds |
| `func_151CD2C0` | `zone_create_liquid_column` | makes the timed effect that starts a zone's liquid column on an event |
| `func_151CD3CC` | `zone_liquid_column_event` | by id: 0x17 starts the column and enables the zone, 0x18 stops it, 0x23 disables the zone |
| `func_151CD4C0` | `liquid_column_create` | makes the trail that falls from the top of the zone |
| `func_151CE47C` | `liquid_column_stop` | lets the falling trail run out |
| `func_15011D60` | `zone_create_damage_stages` | zone callback that finds the eight placed objects of its row and makes their timed effect |
| `func_150F887C` | `damage_stages_event` | event 0x42 clears the active mark of the last of the eight objects and sets it on the others, event 0x3F goes on to the next stage |
| `func_150F892C` | `damage_stages_advance` | while actors with id 0x98 play animation 0x1EB, goes on to the next of the eight objects after a delay, with a sound, a shake, debris and sparks |
| `func_150F9794` | `damage_stages_free_later` | free-later callback |
| `func_150F97C0` | `damage_stages_free` | free callback |
| `D_800A1C00` | `gDamageStageObjectIds` | placed object ids of the eight stages, for each row |
| `func_15109ED4` | `placed_object_line_emitter_create` | makes the timed effect with tick 0x1B for a placed object |
| `func_15109FB8` | `placed_object_line_emitter_update` | emits at random points along lines fixed to the placed object |
| `func_15109848` | `line_emitter_emit_sprites` | emit callback 0: a small sprite and trails from the point |
| `func_15109C20` | `line_emitter_emit_models` | emit callback 1: a small model piece from the point |
| `D_80088C64` | `gLineEmitterEmitCallbacks` | the two emit callbacks |
| `func_15193390` | `drip_emitter_expire` | starts a falling drip from its point to the given height and waits 100 to 227 ticks |
| `func_15011B00` | `frontend_drip_emitter_create` | makes a drip emitter for the front end level |
| `func_1500F378` | `dog_fish_drip_emitter_create` | makes a drip emitter for the dog fish level |
| `func_1500EB30` | `barn_outside_drip_emitter_create` | makes a drip emitter for the level outside the barn |
| `func_1500F9D0` | `cog_land_drip_emitter_create` | makes a drip emitter for the level of the cogs |

## Timed effects of actors and views

| Was | Name | Why |
| --- | --- | --- |
| `func_150ECA68` | `actor_tint_effect_create` | makes the timed effect that keeps a colour on an actor for a time or without end |
| `func_150ECB8C` | `actor_tint_effect_update` | asks for its tint each frame, and ends when the actor is gone |
| `func_150ECB4C` | `actor_tint_effect_event` | event callback of the tint: follows or ends with its actor |
| `func_150ECC00` | `actor_splash_and_tint_green` | makes a water splash at the actor and keeps a green tint on it |
| `func_150BA4C0` | `actor_debris_burst_create` | makes the timed effect that throws pieces off an actor for 15 to 23 ticks |
| `func_150BA55C` | `actor_debris_burst_update` | starts pieces at random points on the side the actor faces and throws them outward |
| `func_150BA8F0` | `actor_debris_burst_event` | event callback of the burst: follows or ends with its actor |
| `func_150F10D4` | `actor_mist_trail_create` | makes the timed effect with tick 0x4C, which remembers the actor's last position |
| `func_150F1170` | `actor_mist_trail_update` | leaves large sprites at random points along the way the actor moved since the last tick |
| `func_150F15F8` | `actor_mist_trail_event` | event 0x43 ends the trail of its actor, the rest follow the actor |
| `func_151BF81C` | `lives_display_update` | slides the icon and the two digits in and out, and ends when the game is paused |
| `func_151BF340` | `lives_display_create` | shows an icon and the two digits of the player's stat 3 less one, at most 99 |
| `func_151BFBFC` | `lives_display_event` | event 0x57 destroys the display |
| `func_151BFBA4` | `lives_display_free_later` | free-later callback: destroys the icon and digits first |
| `func_151BFBD0` | `lives_display_free` | free callback: destroys the icon and digits first |
| `func_151BFB2C` | `lives_display_destroy_parts` | destroys the icon and both digits |
| `func_151B1AB0` | `actor_joint_dust_pair_create` | surface callback for actor id 0x53 that makes the timed effect with tick 0x15 for 60 ticks |
| `func_151B1B34` | `actor_joint_dust_pair_update` | emits the sprite of the footstep dust, moving level and outward, from points at joints 32 and 25 of its actor |
| `func_151B1FAC` | `actor_joint_dust_pair_event` | event callback of the dust pair: event 0x2D changes its actor, and it ends with its actor |
| `func_150AEB9C` | `actor_create_death_drips` | makes a timed effect for each entry of a death drip set, each with its own delay and joint |
| `func_150AE790` | `death_drip_expire` | makes a trail that falls from its joint when its delay has run out |
| `func_150AEDF8` | `death_drip_event` | event callback of a waiting drip: follows or ends with its actor |
| `D_800886E0` | `gDeathDripSets` | the delay and the joint of each drip of a set |
| `func_151B2060` | `reins_create` | makes the timed effect that keeps ropes between a mount and the actor with id 1 |
| `func_151B2100` | `reins_update` | when the rider mounts or dismounts, destroys the ropes and makes those of the new state |
| `func_151B22F4` | `reins_get_state` | returns 1 when the rider hangs from joint 1 of the mount, otherwise 2 |
| `func_151B2348` | `reins_create_held_ropes` | makes the ropes for state 1, fixed to joints of the rider |
| `func_151B2690` | `reins_create_loose_ropes` | makes the two ropes and the line for state 2, all fixed to the mount |
| `func_151B222C` | `reins_destroy_ropes` | destroys the three ropes and the line that exist |
| `func_151B220C` | `reins_destroy` | calls reins_destroy_ropes |
| `func_151B229C` | `reins_free_later` | free-later callback: destroys the ropes first |
| `func_151B22C8` | `reins_free` | free callback: destroys the ropes first |
| `func_151B2F04` | `reins_event` | event callback of the reins: changes either actor when event 0x2D replaces it |
| `func_151B2974` | `rein_line_draw` | draws a textured strip between two points of one joint, turned to the camera |
| `func_151B2EC4` | `rein_line_event` | event callback of the line: follows or ends with its actor |
| `func_151B2FE8` | `rein_line_free_later` | free-later callback: clears the pointer to the line in the reins first |
| `func_151B3014` | `rein_line_free` | free callback: clears the pointer to the line in the reins first |
| `func_151B2FD0` | `rein_line_unlink` | clears the pointer to the line in the reins that own it |
| `func_151B09BC` | `bite_blood_create` | makes the timed effect that lets blood, or stuffing, run from the mouth of an actor, by the kind of its victim |
| `func_151B0B88` | `bite_blood_update` | moves its eleven points with the joints of the actor and starts a trail at them at random |
| `func_151B19A4` | `bite_blood_event` | events 0 and 0x13 end the effect of its actor, event 0x2D changes the actor |
| `func_151B1918` | `bite_blood_clear_points` | destroys the effect of each of the eleven points and empties them |
| `func_151B1A58` | `bite_blood_free_later` | free-later callback: clears the points first |
| `func_151B1A84` | `bite_blood_free` | free callback: clears the points first |
| `func_150F6DE4` | `aim_marker_create` | makes a blue and a red marker sprite for an actor's aim |
| `func_150F706C` | `aim_marker_update` | places both markers where the actor's aim hits, shows the red one and tints the target when an actor is hit, otherwise the blue one |
| `func_150F7310` | `aim_marker_event` | event 0x3E ends the markers of its actor, the rest follow the actor |
| `func_150F740C` | `aim_marker_free_later` | free-later callback: destroys both markers first |
| `func_150F7438` | `aim_marker_free` | free callback: destroys both markers first |
| `func_150F739C` | `aim_marker_destroy_children` | destroys both markers and takes the effect off the actor |
| `func_150F2C8C` | `actor_start_effect_target_rings` | start effect that makes the timed effect with tick 0x5C |
| `func_15182670` | `view_color_flash_create` | covers a view with a color that starts at the given opacity and fades over its time |
| `func_15182748` | `view_color_flash_update` | works out the opacity from the time left |
| `func_15182768` | `view_color_flash_draw` | draws the colored rectangle in its own view |
| `func_150FC438` | `actor_gunfire_create` | makes the timed effect with tick 0x27 that fires for an actor while its animation lasts |
| `func_150FC614` | `actor_gunfire_update` | fires from the left and the right side of the actor in turn and starts the rumble |
| `func_150FC818` | `actor_gunfire_event` | event 0 ends the gunfire of either actor, event 0x2D changes the actors |
| `func_150DECC0` | `explosion_with_aftermath_create` | throws fifteen model pieces, shakes the views, makes sparks, a light and smoke at a point, and starts the timer for the aftermath |
| `func_150DF334` | `explosion_aftermath_expire` | makes a smoke column on the ground below the point and three to five flames around it |
| `func_15192920` | `actor_feet_dust_create` | surface callback that makes the timed effect with tick 0x14 |
| `func_151929A4` | `actor_feet_dust_update` | emits the sprite of the footstep dust 20 to either side of its actor just above the ground, for 35 ticks |
| `func_15193234` | `actor_feet_dust_event` | event callback of the feet dust: event 0x2D changes its actor, and it ends with its actor |
| `func_15192D48` | `actor_side_dust_create` | makes the timed effect with tick 0x18 for the time given |
| `func_15192DF0` | `actor_side_dust_update` | emits the sprite of the footstep dust from both sides of joint 1 of its actor |
| `func_151932E0` | `actor_side_dust_event` | event callback of the side dust: event 0x2D changes its actor, and it ends with its actor |
| `D_800DCA30` | `gSparkingWallPoints` | the thirty points on the walls of the arena where sparks can start |
| `func_151001B4` | `actor_view_timer_create` | makes the timed effect with tick 0x4E for an actor |
| `func_151002BC` | `actor_view_timer_update` | counts down while its actor has a camera |
| `func_15100230` | `actor_view_timer_event` | event 0x48 ends the timer of its actor, the rest follow the actor |
| `func_150D5440` | `actor_ground_spray_create` | makes the timed effect with tick 0x38 for an actor |
| `func_150D54C8` | `actor_ground_spray_update` | throws sprites out from both sides of its actor while it is less than 8 above ground of material 14 |
| `func_150D596C` | `actor_ground_spray_event` | events 0, 3 and 0x2F end the effect of its actor, event 0x2D changes the actor |
| `func_150D5A2C` | `actor_ground_spray_free_later` | free-later callback; only calls timed_effect_free_later |
| `func_150D5A4C` | `actor_ground_spray_free` | free callback; only calls timed_effect_free |
| `func_150B0C58` | `transport_spray_create` | makes the timed effect with tick 0x58 for the actor that carries a rider |
| `func_150B0D20` | `transport_spray_update` | emits sprites beside its actor while the rider is on transport surface 2 and faster than 26 |
| `func_150B0CE0` | `transport_spray_event` | event callback: follows or ends with its actor |
| `func_150CF530` | `player_ground_vapor_update` | calls the maker of ground vapor for the first actor |
| `func_151D0058` | `joint_strand_create` | makes the timed effect that draws one strand between two joints while the actor keeps its animation |
| `func_151D0128` | `joint_strand_update` | ends the strand when its actor has another animation |
| `func_151D014C` | `joint_strand_draw` | draws a curved textured strip between a point at joint 2 and one at the joint of its index |
| `func_151D08F0` | `joint_strand_event` | events 0 and 0x18 end the strands of their actor, event 0x2D changes the actor |
| `func_151D0F60` | `actor_ground_track_create` | makes the timed effect that leaves a trail under a point of an actor |
| `func_151D1138` | `actor_ground_track_update` | feeds the trail while the actor moves on dry ground, and ends the trail otherwise |
| `func_151D1328` | `actor_ground_track_event` | event callback: follows or ends with its actor |
| `func_151D1388` | `actor_ground_track_free_later` | free-later callback: ends the trail first |
| `func_151D13B4` | `actor_ground_track_free` | free callback: ends the trail first |
| `D_8008FC30` | `gGroundTrackPointCallbacks` | functions that find the point an actor's ground track starts from |
| `func_150F5C08` | `actor_joint_5_smoke_create` | makes the timed effect with tick 0x51 for the time given |
| `func_150F5C98` | `actor_joint_5_smoke_update` | emits faint smoke sprites from a point at joint 5 of its actor, along the joint's z axis |
| `func_150F6138` | `actor_joint_5_smoke_event` | event callback: follows or ends with its actor |
| `func_15191BE0` | `actor_liquid_stream_create` | makes the timed effect with tick 0x1D from a point at a joint of an actor |
| `func_15191D54` | `actor_liquid_stream_update` | emits drops from the point in a cone |
| `func_1519277C` | `actor_liquid_stream_event` | event callback: follows or ends with its actor |
| `func_1514F3CC` | `actor_start_effect_body_drops` | start effect that makes the timed effect with tick 0x3A |
| `func_150CF140` | `actor_body_drops_update` | makes liquid drops at random points on the surface of its actor |
| `func_150CF484` | `actor_body_drops_event` | event 0 ends the effect of its actor, event 0x2D changes the actor |
| `func_150BDE90` | `view_drops_create` | makes the timed effect with tick 0x4F for a view |
| `func_150BDF0C` | `view_drops_update` | lets a drop run down its view after a random delay |
| `func_150BE150` | `view_drops_event` | event 0x21 or the end of the owner's actor ends the effect |
| `func_150E7994` | `screen_impact_marks_create` | shakes the camera, starts the rumble and makes the timed effect that adds marks across the screen |
| `func_150E7C9C` | `screen_impact_marks_update` | adds each mark of the stored curve in turn with a sound panned to its place, and ends after the last |
| `func_1502EA98` | `actor_request_tint` | keeps the color and the highest opacity of a tint and sets its state to rising; starts at once at full when asked |
| `func_1502EAFC` | `actor_update_tint` | raises the tint for the frame it was asked for, then lowers it, and handles the other fade states |
| `func_1502EC34` | `actor_get_tint` | returns the color and opacity of the actor's tint for its state |
| `func_150C4120` | `actor_fuse_effect_create` | makes the timed effect with tick 0x53 for an actor with a fuse, or for the bomb it carries |
| `func_150C44A4` | `actor_fuse_effect_update` | moves a glow and its sparks and smoke down the fuse as the actor's time runs out |
| `func_150C4B60` | `actor_fuse_effect_event` | events 0x55 and 0x56 show and hide the fuse, the rest follow the actor |
| `func_150C4B08` | `actor_fuse_effect_free_later` | free-later callback: destroys the glow first |
| `func_150C4B34` | `actor_fuse_effect_free` | free callback: destroys the glow first |
| `func_150C4AD8` | `actor_fuse_effect_destroy_glow` | destroys the glow sprite if there is one |
| `func_150F2D14` | `target_rings_update` | when its actor takes a new target, sends out three rings from joint 15 and tints the target red |
| `func_150F3194` | `target_rings_event` | event callback: follows or ends with its actor |
| `func_1501175C` | `actor_create_underside_beam` | makes a beam and a light and the timed effect with tick 0x54; called by actor_start_effect_beam_and_arcs |
| `func_150F6178` | `underside_beam_update` | keeps the beam between two points below the root joint of its actor |
| `func_150F63C0` | `underside_beam_event` | event callback: follows or ends with its actor |
| `func_150F631C` | `underside_beam_destroy_children` | destroys the beam and the light |
| `func_150F6368` | `underside_beam_free_later` | free-later callback: destroys the beam and light first |
| `func_150F6394` | `underside_beam_free` | free callback: destroys the beam and light first |
| `func_150F9BB0` | `twin_jets_create_timed` | makes two jets with glows at joint 1 of an actor for 70 ticks |
| `func_150FA1B8` | `twin_jets_update_timed` | keeps the two downward jets at joint 1 of its actor |
| `func_151BD828` | `twin_jets_create` | makes two jets with glows at joint 1 of an actor, without an end |
| `func_151BDD8C` | `twin_jets_update` | keeps the two backward jets at joint 1 of its actor, unless it is hidden in all views |
| `func_151BE0AC` | `twin_jets_event` | event 0x3B ends the jets of its actor, the rest follow the actor |
| `func_151BE1B8` | `twin_jets_free_later` | free-later callback: destroys the jets and glows first |
| `func_151BE1E4` | `twin_jets_free` | free callback: destroys the jets and glows first |
| `func_151BE138` | `twin_jets_destroy_children` | destroys both jets and both glows |
| `func_1519F3B8` | `wake_trails_start` | makes the left and the right wake trail of an actor |
| `func_1519F400` | `wake_trails_stop` | detaches both wake trails and destroys the two restart timers |
| `func_1519F1C8` | `wake_trail_create` | makes the wake trail of one side, 6 or 7, colored for the level's liquid |
| `func_1519EF90` | `wake_trail_get_point` | point beside the actor, at right angles to its movement, at the height of the water |
| `func_1519F48C` | `wake_trail_detach` | clears the pointers between a trail and its actor and lets the trail run out |
| `func_1519F7F0` | `wake_trail_update` | adds points while the actor moves; when the actor has no point, detaches and makes the restart effect |
| `func_151A084C` | `wake_restart_update` | makes the wake trail again once the joints of its actor exist |
| `func_151A0928` | `wake_restart_unlink` | clears the pointer to the restart effect of its side |
| `func_151A09B4` | `wake_restart_event` | event 0 ends the restart effect of its actor |
| `func_151A3390` | `missile_effects_create` | gives a missile its smoke trail, drips, exhaust, sound and light |
| `func_151A3504` | `missile_smoke_trail_create` | makes the trail that follows a point at a joint of the missile |
| `func_151A37C0` | `missile_smoke_trail_update` | adds points to the trail; when the missile cannot be seen, detaches and makes the restart effect |
| `func_151A4E34` | `missile_get_trail_point` | point at the missile's joint; 0 when it has no joints or is hidden in all views |
| `func_151A4E9C` | `missile_smoke_trail_detach` | lets the trail run out |
| `func_151A4ECC` | `missile_trail_restart_update` | makes the trail again once the missile can be seen |
| `func_151A4F7C` | `missile_trail_restart_event` | event 0 ends the restart effect of its missile |
| `func_151A4590` | `missile_drip_create` | makes a drip effect of 14.7 at joint 1 of the missile |
| `func_151A499C` | `missile_exhaust_create` | makes the timed effect with tick 5 for the missile |
| `func_151A4A38` | `missile_exhaust_update` | emits sprites from joint 1 of the missile, turned with its movement |
| `func_151A4D88` | `missile_exhaust_event` | event 0 ends the exhaust of its missile, event 0x2D changes the actor |
| `func_151918BC` | `body_drip_restart_update` | makes the body drip again once the joints of its actor exist |
| `func_15191A84` | `body_drip_restart_event` | ends the restart for its actor on 0xC, 0xE, 0x50 and for all on 0x4E; event 0xD gives it 100 ticks more |
| `func_150FB8C0` | `actor_gunfire_shoot` | fires one bullet from the left or right side of the actor |
| `func_150FC974` | `actor_gunfire_destroy_child` | destroys the effect that goes with the gunfire |
| `func_150FC9A4` | `actor_gunfire_free_later` | free-later callback: destroys that effect first |
| `func_150FC9D0` | `actor_gunfire_free` | free callback: destroys that effect first |
| `func_150E75A0` | `screen_impact_mark_create` | makes one mark on the screen with texture 0x44 at a point |
| `func_1519E304` | `joint_trail_get_point` | point at the trail's joint, moved part of the way from the last point |
| `func_1519D030` | `joint_trail_create` | makes a trail at a joint of an actor from a row of gJointTrailTypes |
| `func_1519D454` | `joint_trail_update` | adds points to the trail while its actor moves |
| `func_1519CF70` | `joint_trail_stop` | ends the trails of one type with event 6 |
| `D_800A8B80` | `gJointTrailTypes` | rates, joint, offset and colors of each type of joint trail |
| `func_1519E464` | `joint_trail_restart_update` | makes the joint trail again once the joints of its actor exist |
| `func_1519E570` | `joint_trail_restart_event` | event 0 ends the restart for its actor, event 0x2D changes the actor |
| `func_1519E8CC` | `joint_trail_restart_free_later` | free-later callback: takes the effect off the actor first |
| `func_1519E8F8` | `joint_trail_restart_free` | free callback: takes the effect off the actor first |
| `func_1519E3BC` | `joint_trail_pair_start` | makes the joint trails of types 3 and 4 and the timer that ends them |
| `func_1519E688` | `joint_trail_pair_stop` | ends the joint trails of types 3 and 4 and their timer |
| `func_1519E65C` | `joint_trail_pair_expire` | ends the joint trails of types 3 and 4 |
| `func_1519E61C` | `joint_trail_pair_event` | events 0 and 9 destroy the timer |
| `func_1519E6BC` | `joint_trail_pair_watch_animation` | stops the pair and makes the effect that waits for the actor's animation to end |
| `func_1519E754` | `joint_trail_pair_watch_update` | when the actor leaves animation 0x7C after more than 200 ticks, starts the pair |
| `func_1519E818` | `joint_trail_pair_watch_event` | event 0 ends the watch of its actor, event 0x2D changes the actor |
| `func_1519E924` | `joint_trail_pair_watch_free_later` | free-later callback: clears gJointTrailPairWatch |
| `func_1519E948` | `joint_trail_pair_watch_free` | free callback: clears gJointTrailPairWatch |
| `D_800E0920` | `gJointTrailPairWatch` | the effect that waits for the animation to end, or 0 |
| `func_151B5240` | `actor_pair_strand_create` | makes the drawn strand between the actors with ids 0x17 and 0x16; it thins in the middle as it gets longer |
| `func_151B5328` | `actor_pair_strand_draw` | draws a textured strip between a joint of each actor |
| `func_151B5A9C` | `actor_pair_strand_event` | event 0 of either actor destroys the strand, event 0x2D changes the actors |
| `func_151925C4` | `actor_start_liquid_stream` | starts a stream with the settings of its character: Conker, id 0x10, 0x58 or 0x79; others get none |
| `func_150B60E0` | `actor_get_joint_5_point` | point at a fixed offset from joint 5 |
| `func_15109410` | `actor_joint_9_line_emitter_create` | makes the timed effect with tick 0x1A for an actor |
| `func_151094FC` | `actor_joint_9_line_emitter_update` | emits at random points along a six-segment line fixed to joint 9 of its actor, with one of two emit callbacks |
| `func_1510A870` | `actor_joint_9_line_emitter_event` | event 0x2D changes the actor |
| `func_1510A344` | `actor_twin_smoke_create` | makes the timed effect with tick 0x1C for an actor |
| `func_1510A40C` | `actor_twin_smoke_update` | emits smoke sprites from one of two points at joint 9 of its actor |
| `func_1510A8CC` | `actor_twin_smoke_event` | event 0x2D changes the actor |
| `func_150BABE0` | `actor_create_heavy_footstep` | at joint 0x11 or 0x1A makes dust, a mark on the ground and a sound |
| `func_151D0024` | `joint_strands_stop` | sends event 0x18, which ends the strands of the actor |
| `func_1519072C` | `actor_stop_particle_emitters` | ends the particle lists and joint emitters of the actor |
| `func_151B01B8` | `bite_blood_burst_create` | throws blood or stuffing from joint 6 of an actor, by the kind of its victim |
| `func_151AABC4` | `actor_create_foot_ripple` | makes a ripple and some drops where a joint of the actor meets the ground |
| `func_150FED30` | `actor_gun_fire_bullet` | uses a round and fires a bullet along the actor's aim |
| `func_150FF084` | `actor_gun_fire_slow_bullet` | uses a round and fires a slow bullet along the actor's aim, with a muzzle light and a shell casing |

## Captions

A caption is a text that is shown line by line in one of four styles.

| Was | Name | Why |
| --- | --- | --- |
| `func_150CFD20` | `caption_find_line_end` | walks to the next line separator (0xBD) or the end of the text |
| `func_150CFD5C` | `caption_find_end` | walks to the end of the text |
| `func_150CFD84` | `caption_get_line_length` | length of the line at the pointer, and the place where it ends |
| `func_150CFDB8` | `caption_get_longest_line` | length of the longest line of the text |
| `func_150CFE3C` | `caption_copy_line` | copies the current line into the buffer of the current page and ends it with 0 |
| `func_150CFE98` | `caption_show_next_line` | moves to the next line of the text, swaps the page and copies the line |
| `func_150CFF10` | `caption_create` | makes the timed effect that shows a text line by line, with two line buffers and room for the state of its style |
| `func_150D0034` | `caption_draw` | calls the draw callback of the caption's style and ends the caption when it returns 0 |
| `func_150D00C0` | `caption_event` | event 0x51 with the caption's id shows the next line, other events go to the style's event callback |
| `func_150D0134` | `caption_create_subtitle` | makes a caption of style 0, drawn by caption_draw_subtitle |
| `func_150D01A0` | `caption_draw_subtitle` | draws the line in yellow near the bottom of the screen and fades from the last line to it |
| `func_150D02B4` | `caption_create_typed` | makes a caption of style 1, drawn by caption_draw_typed |
| `func_150D032C` | `caption_draw_typed` | draws the line in green after a "C:>" prompt, one letter after another, with a cursor |
| `func_150D04C4` | `caption_create_white` | makes a caption of style 2, drawn by caption_draw_white |
| `func_150D0534` | `caption_draw_white` | draws the line in white near the top left and fades from the last line to it |
| `func_151D70CC` | `caption_follow_owner_event` | event callback of captions that belong to an actor: follows or ends with it |
| `D_800888A0` | `gCaptionDrawCallbacks` | the four caption styles |
| `D_800888B0` | `gCaptionEventCallbacks` | event callbacks of a caption: none, or follow the owner |

## Actor callbacks and the effects they start

`actor_callback_*` functions are entries of `gActorCallbacks`. Animation events and
scripts call them by number.

| Was | Name | Why |
| --- | --- | --- |
| `func_150BB760` | `actor_shed_piece_ahead` | for an actor with id 0x20 only: throws one model piece from its body in the direction it moves |
| `func_150BCBBC` | `actor_shed_piece_aside` | for an actor with id 0x20 only: every other time, throws one model piece to either side of its path |
| `func_1506EFC8` | `actor_callback_shed_piece_ahead` | calls actor_shed_piece_ahead for the current actor, unless its id is 0x8C |
| `func_1506F004` | `actor_callback_shed_piece_aside` | calls actor_shed_piece_aside for the current actor |
| `func_1506F02C` | `actor_callback_debris_burst` | makes a debris burst on the current actor |
| `func_1506F05C` | `actor_callback_liquid_stream_50` | starts the current character's liquid stream for 50 ticks |
| `func_1506F090` | `actor_callback_liquid_stream` | starts the current character's liquid stream without an end |
| `func_1506F11C` | `actor_callback_heavy_footstep_0` | heavy footstep at joint 0x11 |
| `func_1506F14C` | `actor_callback_heavy_footstep_1` | heavy footstep at joint 0x1A |
| `func_150AEEB0` | `actor_create_trail_ring_burst` | throws thirty trails upward and outward from a ring of 100 around the actor |
| `func_1506F17C` | `actor_callback_trail_ring_burst` | calls actor_create_trail_ring_burst for the current actor |
| `func_1506F1A8` | `actor_callback_flamethrower_joint_12` | starts a flamethrower trail with fixed settings at joint 12 |
| `func_1506F54C` | `actor_callback_flamethrower_joint_13` | starts a flamethrower trail with fixed settings at joint 13 |
| `func_15070898` | `actor_callback_flamethrower_joint_9` | starts a flamethrower trail with fixed settings at joint 9 |
| `func_1506FBE8` | `actor_callback_ground_bits_ring_70` | makes the ring of thrown bits around the current actor for 70 ticks |
| `func_1506FC1C` | `actor_callback_ground_bits_ring_40` | makes the ring of thrown bits around the current actor for 40 ticks |
| `func_1506FC50` | `actor_callback_joint_trail_pair_stop` | calls joint_trail_pair_stop |
| `func_1506FC74` | `actor_callback_joint_trail_pair_watch` | calls joint_trail_pair_watch_animation for the current actor |
| `func_150B3AB0` | `actor_create_joint_25_impact` | shakes the camera, starts the rumble and makes a light and an upright ring of 40 to 70 lines flying outward at a point of joint 25 |
| `func_1506FC9C` | `actor_callback_joint_25_impact` | calls actor_create_joint_25_impact for the current actor |
| `func_1506FDF0` | `actor_callback_foot_ripple_0` | ripple where the first of the listed joints meets the ground |
| `func_1506FE1C` | `actor_callback_foot_ripple_1` | ripple where the second of the listed joints meets the ground |
| `func_1506FE48` | `actor_callback_four_foot_ripple_0` | first of four callbacks in a row, one for each listed joint |
| `func_1506FE74` | `actor_callback_four_foot_ripple_1` | second of the four |
| `func_1506FEA0` | `actor_callback_four_foot_ripple_2` | third of the four |
| `func_1506FECC` | `actor_callback_four_foot_ripple_3` | fourth of the four |
| `func_151AB930` | `actor_liquid_spray_create` | makes the timed effect with tick 0xE for an actor, colored for the level's liquid |
| `func_151AB9C8` | `actor_liquid_spray_update` | for 60 ticks, while the animation stays the same, throws drops up and out from around the actor |
| `func_151ABD54` | `actor_liquid_spray_event` | event 0 ends the spray of its actor, event 0x2D changes the actor |
| `func_1506FF50` | `actor_callback_liquid_spray` | calls actor_liquid_spray_create for the current actor |
| `func_150CBF80` | `actor_create_ground_impact` | on the ground below a joint, by the row of gGroundImpactTypes: a mark that grows and fades, tinted by its z coordinate, with dust, a ring wave, thrown models and a rumble |
| `func_1506FF78` | `actor_callback_ground_impact_0` | calls actor_create_ground_impact for the current actor with row 0 of gGroundImpactTypes |
| `func_1506FFAC` | `actor_callback_ground_impact_1` | calls actor_create_ground_impact for the current actor with row 1 of gGroundImpactTypes |
| `func_1506FFE0` | `actor_callback_ground_impact_2` | calls actor_create_ground_impact for the current actor with row 2 of gGroundImpactTypes |
| `D_800A0640` | `gGroundImpactTypes` | the three kinds of ground impact: texture and joint point, alpha, size and growth of the mark, and a turn of the heading |
| `func_150CCD90` | `dust_get_color_at_z` | color from white at z 0 to brown further back |
| `func_150CA150` | `actor_create_stomp` | shakes the camera, starts the rumble and makes a ring wave and marks on the ground below the actor |
| `func_15070014` | `actor_callback_stomp` | calls actor_create_stomp for the current actor |
| `func_1507003C` | `actor_callback_bite_blood` | makes the mouth blood burst and the running blood on the current actor |
| `func_151AECA0` | `actor_create_ground_splatter` | throws blood trails, puts 7 to 12 splats around the actor and a growing stain below it |
| `func_15070084` | `actor_callback_ground_splatter` | calls actor_create_ground_splatter for the current actor |
| `func_151B03B8` | `actor_create_wide_splatter` | like actor_create_ground_splatter, with 12 to 17 splats further out |
| `func_150700B4` | `actor_callback_wide_splatter` | calls actor_create_wide_splatter for the current actor |
| `func_15193660` | `actor_create_joint_10_pieces` | throws 8 to 15 animated model pieces from joint 10 |
| `func_150700E4` | `actor_callback_joint_10_pieces` | calls actor_create_joint_10_pieces for the current actor |
| `func_151937F4` | `actor_create_joint_0_blood_spray` | starts a [joint zero spray](actor_motion_piece_names.md) with a 750-tick timer |
| `func_15070114` | `actor_callback_joint_0_blood_spray` | calls actor_create_joint_0_blood_spray for the current actor |
| `func_151C9740` | `actor_create_explosion` | makes an explosion at the actor, or a water splash when it is in water |
| `func_150701F4` | `actor_callback_explosion` | calls actor_create_explosion for the current actor |
| `func_15070224` | `actor_callback_flicker_light` | makes a white light of 4 to 6 at the current actor for 4 to 8 ticks |
| `func_15070300` | `actor_callback_launch_rocket` | launches a rocket for the driver of the current actor, or throws the object, with muzzle flash, light and rumble |
| `func_15070690` | `actor_callback_fire_lightning_beam` | fires the lightning beam of the slot that the callback number gives |
| `func_150EEF40` | `actor_stop_lightning_beam` | sends event 0x43 to the beam of one slot of the actor |
| `func_150706C4` | `actor_callback_stop_lightning_beam` | calls actor_stop_lightning_beam with the callback number minus 0x3E; at entries 0x40 and 0x41 that is slot 2 or 3, which no lightning beam has, so no beam ends |
| `func_150F03F8` | `actor_fire_side_bullet` | fires a bullet with a light from one of two points, when the actor's unk2EC is 90 or more |
| `func_150706F8` | `actor_callback_fire_side_bullets` | fires a bullet from each of the two points whose part is not hidden |
| `func_150EBEC0` | `actor_fire_scattered_bullet` | casts a ray ahead from joint 2 and fires a bullet from one of two points to within 80 of the hit |
| `func_15070760` | `actor_callback_fire_scattered_bullet_0` | scattered bullet from point 0 |
| `func_15070794` | `actor_callback_fire_scattered_bullet_1` | scattered bullet from point 1 |
| `func_15070D24` | `actor_callback_muzzle_flash` | makes a muzzle flash and a light at joint 1 of the current actor |
| `func_15070F60` | `actor_create_twin_muzzle_flash` | makes a muzzle flash, a light, a rumble and a shake at joint 1 or 2 of the current actor |
| `func_15071230` | `actor_callback_twin_muzzle_flash_joint_2` | calls actor_create_twin_muzzle_flash for joint 2 |
| `func_15071254` | `actor_callback_twin_muzzle_flash_joint_1` | calls actor_create_twin_muzzle_flash for joint 1 |
| `func_15071278` | `actor_callback_start_gunfire` | starts gunfire for the current actor that lasts as long as its animation |
| `func_15071360` | `actor_callback_fire_carried_gun` | fires a bullet, or a slow bullet with the matrix cheat, and starts the rumble of its view |
| `func_15071628` | `actor_callback_start_joint_strand` | starts the strand whose number the callback number gives |
| `func_15071668` | `actor_callback_stop_joint_strands` | ends the strands of the current actor |
| `func_15071690` | `actor_callback_large_spark_trail_burst` | makes the large trail burst at a point of joint 5 |
| `func_150716EC` | `actor_callback_rumble` | starts the rumble for views near the current actor |
| `func_150F0BEC` | `actor_create_glow` | makes a glowing sprite on an actor |
| `func_15071764` | `actor_callback_start_glow_of_actor_18` | gives the actor with id 0x12 a glow, a mist trail and a light |
| `func_150717E0` | `actor_callback_stop_glow_of_actor_18` | ends the glow and the mist trail of the actor with id 0x12 |
| `func_15071830` | `actor_callback_twin_jets` | makes the timed twin jets on the current actor |
| `func_15071860` | `actor_callback_stop_particle_emitters` | ends the particle lists and joint emitters of the current actor |
| `func_150FA520` | `actor_create_joint_5_splash` | throws liquid trails and drops from one of three points of joint 5 and makes a spreading sprite there |
| `func_15071998` | `actor_callback_joint_5_splash_0` | splash from point 0 |
| `func_150719CC` | `actor_callback_joint_5_splash_1` | splash from point 1 |
| `func_15071A00` | `actor_callback_joint_5_splash_2` | splash from point 2 |
| `D_800A1CFC` | `gJoint5SplashOffsets` | the three points of joint 5 |
| `func_151D09A8` | `actor_create_joint_2_spray` | throws bursts from a point of joint 2 along its direction |
| `func_15071A34` | `actor_callback_joint_2_spray` | calls actor_create_joint_2_spray for the current actor |
| `func_15071A64` | `actor_callback_drip_over_stunned_player` | every other time, makes a small wound spray at joint 15 while the first actor is stunned and alive |
| `func_15071B18` | `actor_callback_wound_spray_and_pieces` | at one of three points of joint 7, makes at random a wound spray and model pieces |
| `D_80099BC8` | `gWoundSprayAndPiecesOffsets` | the three points of joint 7 |
| `func_150F2230` | `actor_create_joint_19_spark_burst` | makes a spark burst 100 from joint 19 in a random direction |
| `func_15071D08` | `actor_callback_joint_19_spark_burst` | calls actor_create_joint_19_spark_burst for the current actor |
| `func_15073F1C` | `actor_event_set_attachment_3c_time` | sets unk_38 of the attachment of type 0x3C to 2400 |
| `func_1514C678` | `arc_run_point_callback` | calls one of the point callbacks for a number of random points on an arc |
| `func_15143E94` | `camera_shake_unless_in_zone` | shakes the camera and starts the rumble when a player is outside the zone given |
| `D_8008AA00` | `gArcPointCallbacks` | the callbacks arc_run_point_callback and its twin can call for each point |
| `func_151A0C0C` | `arc_point_throw_ground_bit` | point callback 4: throws one small bit steeply upward, with one of two pictures by the ground kind |

## Start effects, flare beams and follow trails

`actor_create_start_effects` calls these for a new actor, by its model or by its level
and id.

| Was | Name | Why |
| --- | --- | --- |
| `func_1514D564` | `actor_start_effect_tether_line` | draws a line from a fixed point of the level to the actor |
| `func_1514D64C` | `actor_start_effect_red_flare_beams` | makes two red flare beams at joint 0x2B |
| `func_1514D978` | `actor_start_effect_state_effect_1` | makes the actor state effect of kind 1 |
| `func_1514D9F4` | `actor_start_effect_state_effect_1_and_type_30` | makes the actor state effect of kind 1 and the type 0x30 effect |
| `func_1514DB64` | `actor_start_effect_reins` | in the Dino Arena, makes the reins between the actor and actor 1 |
| `func_1514DB98` | `actor_start_effect_vehicle_set_16` | calls actor_create_vehicle_effects; entry 0x16 |
| `func_1514F110` | `actor_start_effect_vehicle_set_1d` | calls actor_create_vehicle_effects; entry 0x1D |
| `func_1514F194` | `actor_create_vehicle_effects` | gives a vehicle its two ground tracks, engine sound, lights and exhaust smoke |
| `func_1514DBB8` | `actor_start_effect_white_light` | puts a white light on joint 2 |
| `func_1514DC38` | `actor_start_effect_random_sparks` | gives the actor the random spark bursts |
| `func_1514DC5C` | `actor_start_effect_ground_track` | makes the ground track of type 0 |
| `func_1514DC84` | `actor_start_effect_hide_part_1` | hides the part with bit 2 |
| `func_1514DC98` | `actor_start_effect_hide_parts_710` | hides the parts with the bits 0x710 |
| `func_1514DE50` | `actor_start_effect_after_padlock` | requests attachment actions 0x35 and 0x68, but only when the bunker padlock task is done |
| `func_1514DFD0` | `actor_start_effect_join_actor_9` | makes the actor a child of the actor with id 9 |
| `func_1514E00C` | `actor_start_effect_orange_beam_20` | makes an orange flare beam of size 20 at joint 6 and a trail |
| `func_1514E194` | `actor_start_effect_orange_beam_16` | makes an orange flare beam of size 16 at joint 6 and a trail |
| `func_1514E31C` | `actor_start_effect_yellow_beam` | makes a yellow flare beam and an orange light at joint 0xC |
| `func_1514E5B8` | `actor_start_effect_boiler_light_11` | joint emitter 5 and a white light; used for the boiler room actor 11 |
| `func_1514E668` | `actor_start_effect_boiler_light_12` | joint emitter 5 and a white light; used for the boiler room actor 12 |
| `func_1514E508` | `actor_start_effect_boiler_light_13` | joint emitter 5 and a white light; used for the boiler room actor 13 |
| `func_1514E718` | `actor_start_effect_emitter_5_and_light` | joint emitter 5 and a white light; used for the boiler room actors 7 to 10 |
| `func_1514E7C8` | `actor_start_effect_emitter_7` | makes a joint emitter of preset 7 |
| `func_1514F44C` | `actor_start_effect_emitter_5` | makes a joint emitter of preset 5 |
| `func_1514E87C` | `attached_effect_destroy_point_light` | destroy callback 2: destroys the attached point light |
| `func_1514E920` | `attached_effect_control_flare_beam` | control callback 1: 0 turns bit 1 of the beam round, 1 shows it and 2 hides it |
| `func_1514EE70` | `actor_start_effect_velocity` | makes the velocity effect of the actor |
| `func_1514EECC` | `actor_start_effect_expression_light` | makes a red light and a flare beam at a joint, lit only while the actor's expression is 0 |
| `func_1514F308` | `actor_start_effect_ray_light` | makes a ray light at the actor |
| `func_1514F4A8` | `actor_start_effect_point_trail_1` | makes a trail that follows point 1 of the actor |
| `func_1514F4D8` | `actor_start_effect_point_trail_2` | makes a trail that follows point 2 of the actor |
| `func_1514F508` | `actor_start_effect_point_trail_3` | makes a trail that follows point 3 of the actor |
| `func_1514F538` | `actor_start_effect_point_trail_4` | makes a trail that follows point 4 of the actor |
| `func_1514F568` | `actor_start_effect_fuse` | makes the fuse effect of the actor |
| `func_1514F590` | `actor_start_effect_beam_and_arcs` | makes the beam below the root joint and the electric arcs |
| `func_1514F5CC` | `actor_start_effect_type_25` | makes the type 0x25 effect at the actor |
| `func_15010538` | `actor_start_effect_electrified` | makes a blue light and the timed effect with tick 0x50, electrified_actor_effect_update |
| `D_800A5ED8` | `gActorStartEffectsByModel` | start effect callback for each row that a model id selects |
| `D_8008AB90` | `gActorStartEffectsByLevel` | for each level row, the start effect callbacks of its actors |
| `func_15189FF0` | `flare_beam_create_on_joint` | makes a flare beam that follows a point at a joint of an actor |
| `func_1518A094` | `flare_beam_update_on_joint` | moves the beam with its joint, runs its visibility test and ends when the actor is gone |
| `D_8008D5A0` | `gFlareBeamVisibilityTests` | tests that decide whether a flare beam on a joint is lit |
| `func_151C9B64` | `flare_beam_test_neutral_expression` | lit only while the actor's expression is 0 |
| `func_151C9B30` | `light_effect_joint_test_neutral_expression` | sets the light on only while the actor's expression is 0 |
| `func_151D74B0` | `actor_point_trail_create` | makes the trail that follows one of the listed points of an actor |
| `func_151D71B0` | `follow_trail_create` | makes the timed effect with tick 0x42, which owns a trail |
| `func_151D7264` | `follow_trail_update` | runs the position callback, starts the trail when it is allowed and ends it when it is not |
| `func_151D7830` | `follow_trail_start` | creates the trail at the point and keeps it |
| `func_151D77C8` | `follow_trail_end` | lets the trail run out within 20 ticks and forgets it |
| `func_151D73A8` | `follow_trail_event` | passes an event to the event callback of its kind |
| `func_151D7424` | `follow_trail_free_later` | free-later callback: ends the trail first |
| `func_151D7450` | `follow_trail_free` | free callback: ends the trail first |
| `func_151D7404` | `follow_trail_destroy` | calls follow_trail_end |
| `func_151D75C4` | `follow_trail_update_actor_point` | puts the trail at the listed point of its actor; stops it in first person and while the actor is not fully opaque |
| `func_151D7538` | `follow_trail_event_actor_point` | event 0x3D ends the trails of the actor, the rest follow the actor |
| `func_151D7724` | `follow_trail_check_part_and_animation` | stops the trail while part 2 is hidden or during animation 4, 0xA or 0xC |
| `func_151D7770` | `follow_trail_check_not_idle` | stops the trail during animation 0 |
| `func_151D779C` | `follow_trail_check_out_of_water` | stops the trail while the actor is in water |
| `D_8008FCA0` | `gFollowTrailUpdateCallbacks` | position callback of each kind of follow trail |
| `D_8008FCA4` | `gFollowTrailEventCallbacks` | event callback of each kind of follow trail |
| `D_8008FCA8` | `gFollowTrailChecks` | extra tests that can stop the trail of an actor point |

## Tripwire beams, the sight and zone callbacks

| Was | Name | Why |
| --- | --- | --- |
| `func_151C71A0` | `zone_create_tripwire_beam` | zone callback that finds both ends and makes the beam between them |
| `func_151C756C` | `tripwire_beam_create` | makes the beam, its flares, end models and sound |
| `func_151C7E98` | `tripwire_beam_build_vertices` | builds the strip of the beam, turned to the camera |
| `func_151C82D0` | `tripwire_beam_update` | moves the texture, updates the sound and looks for something that crosses the beam |
| `func_151C8674` | `tripwire_beams_check_actor` | sends event 0x20 for an actor in a beam's zone |
| `func_151C86AC` | `tripwire_beam_event` | switches the beam on or off or explodes it, by zone, or when the actor sent crosses it |
| `func_151C87AC` | `tripwire_beam_update_sound` | mutes the hum of the beam while it is off |
| `func_151C87E0` | `tripwire_beam_hits_actor` | tests the actor's cylinder against the line of the beam |
| `func_151C899C` | `tripwire_beam_explode` | explosions, lights and marks at both ends, damage to the actors near, then destroys the beam |
| `func_151C8FCC` | `tripwire_beam_create_flare` | makes the flare at one end |
| `func_151C9198` | `tripwire_beam_create_end_models` | makes the models at the ends |
| `func_151C94D4` | `tripwire_beam_free_later` | free-later callback: ends the sound, flares and models first |
| `func_151C95D8` | `tripwire_beam_free` | free callback: ends the sound, flares and models first |
| `func_151C970C` | `tripwire_beam_send_command` | sends 0 on, 1 off or 2 explode to the beam of a zone |
| `func_151C9AC0` | `actor_create_water_splash` | makes a water splash 2 above the ground height of the actor |
| `func_151C9BA0` | `sight_create_for_action` | makes the sight for the action of the actor and the number of views |
| `func_151C9DE8` | `sight_create_full` | makes the sight with side sprites, scales, crosshair, zoom bar and radar |
| `func_151C9ED4` | `sight_remove` | ends the sight of a view with event 0x21 and turns the radar off |
| `func_151C9F38` | `sight_create_zoom_bar` | makes the bar that shows the zoom |
| `func_151CA6A0` | `sight_create_corners_5d` | makes four corner sprites with textures 0x5D and 0x73 |
| `func_151CAD28` | `sight_create_corners_65` | makes four corner sprites with textures 0x65 and 0x72 |
| `func_151CAACC` | `sight_event` | event 0x21 of its view ends the sprite, other events go to its own callback |
| `func_151CAB78` | `sight_create_dot` | makes one sprite in the middle, with texture 100 |
| `func_151CB49C` | `sight_framebuffer_event` | ends a framebuffer effect on event 0x21 of its view |
| `func_151CB510` | `sight_update_alpha` | moves the alpha 40 percent of the way to its full value while button 0x2000 is held and the attack delay is 0, otherwise towards 0 |
| `func_151CB5FC` | `sight_create_side_sprites` | makes two mirrored sprites at the sides |
| `func_151CB918` | `sight_event_shot` | event 0x37 makes the sprite jump |
| `func_151CB970` | `sight_update_side_sprite` | brings the sprite back after the jump and moves it with the zoom |
| `func_151CBBE0` | `sight_update_zoom_marker` | turns a marker around the middle with the zoom |
| `func_151CBC60` | `sight_update_zoom_bar` | sets the length and color of the zoom bar |
| `func_151CC1D4` | `sight_get_zoom` | zoom of the camera from 0 to 1 for a view |
| `func_151CC290` | `sight_flash_zoom_bar` | sends event 0x46 to the zoom bar of a view |
| `func_151CC2BC` | `sight_zoom_bar_event` | event 0x46 makes the bar red for 35 ticks |
| `func_151CC524` | `sight_create_angle_scales` | makes the scales for yaw and pitch |
| `func_151CC77C` | `sight_update_angle_scale` | moves the scale with the yaw or pitch of the camera |
| `func_151CC840` | `sight_create_crosshair` | makes a sprite in the middle and four marks around it |
| `func_151CCD1C` | `sight_create_single_sprite` | makes one sprite with texture 0xB4, used with more than one view |
| `func_151CCE94` | `sight_create_framebuffer_effect` | in multiplayer, makes the type 0x5A effect for the view |
| `func_151CCF08` | `sight_create_panels` | makes the four panel sprites |
| `func_151CD224` | `sight_update_panel` | moves the panel with the zoom |
| `D_8008FC10` | `gSightEventCallbacks` | event callbacks of the sprites of a sight |
| `func_151A4FD0` | `framebuffer_pulse_create` | makes the type 0x5A effect |
| `func_151A5070` | `framebuffer_pulse_update` | updates the type 0x5A effect |
| `func_151A5130` | `framebuffer_pulse_draw` | draws the type 0x5A effect in its own view |
| `func_151A55D4` | `framebuffer_pulse_event` | event callback of the type 0x5A effect |
| `func_151A561C` | `framebuffer_pulse_send_event` | sends an event to all effects of type 0x5A |
| `func_15160274` | `color_framebuffer_send_event` | sends an event to the color framebuffer effects |
| `func_1501370C` | `zone_run_type_12_callback` | runs the callback of gZoneType12Callbacks for the zone's subtype |
| `D_80082EA0` | `gZoneType12Callbacks` | callbacks by subtype for zones of entry 0xC |
| `func_1501396C` | `zone_run_type_3_callback` | runs the callback of gZoneType3Callbacks for the zone's subtype |
| `D_80082ECC` | `gZoneType3Callbacks` | callbacks by subtype for zones of entry 3 |
| `D_80082E30` | `gZoneInitCallbacks` | callback that zones_run_init runs for each kind of zone |

## Liquids, blood and impacts

A liquid kind selects the textures and colors of splats, drops and ripples. A fragment
profile, a row of `D_800A3FD8`, says what an actor breaks into.

| Was | Name | Why |
| --- | --- | --- |
| `func_151D8E20` | `liquid_get_level_kind` | the liquid kind of the level, which the callers use as the color of splats and drops |
| `D_800E0A10` | `gLevelLiquidKind` | the liquid kind that liquid_get_level_kind returns |
| `func_151DA08C` | `liquid_splash_create_flat` | makes the flat splat beam on the water for a splash |
| `func_151DA368` | `liquid_splash_flat_update` | makes the size of the splat wobble and emits mist |
| `func_151DA6A8` | `liquid_splash_flat_update_2` | second update callback of the flat splat: lets it grow slowly |
| `func_151DAB58` | `liquid_splash_sprite_create` | makes an upright sprite with a drop texture on the ground |
| `func_151DADA0` | `liquid_splash_sprite_update_2` | second update callback: stretches the sprite and presses it flat again |
| `func_151DAE28` | `liquid_splash_sprite_build_vertices` | builds the quad of the upright sprite |
| `func_151DBAA8` | `liquid_trail_emit_upward` | emits liquid trails with upward angles |
| `func_151DBBD4` | `ground_point_create_splat` | makes a splat of random size 5 above a point found on the ground |
| `D_8008FA60` | `gGroundPointCallbacks` | what to make at each random ground point: a splat or a flame |
| `func_151A9834` | `ground_points_run_callback` | finds the ground at random points of a circle and calls one of gGroundPointCallbacks for each |
| `func_151DBE80` | `liquid_ripple_create_on_ground` | makes a ripple on the surface found below a point |
| `func_151DC034` | `liquid_hit_sprite_create` | makes the sprite of a hit with the texture of the liquid kind |
| `D_800AB320` | `gLiquidHitTextures` | texture of a hit sprite for each liquid kind |
| `func_151DC260` | `liquid_wound_spray_create` | throws a wound spray of trails and drops from a point |
| `func_151DC484` | `liquid_wound_spray_create_small` | throws a smaller wound spray from a point |
| `func_151ABE40` | `surface_splash_create` | makes the drops, ripples and sprites of a water splash by preset |
| `func_1513416C` | `quad_effect_update_fade_out` | update callback 1: in the last 32 ticks the opacity is eight times the time left |
| `func_15134CEC` | `blood_screen_drip_update` | update callback of a drip on the screen |
| `func_15135424` | `blood_spray_transform_points` | two points of the spray in the level, from offsets at its actor's joint |
| `func_1513555C` | `blood_spray_event_set_2` | part of blood_spray_event for callback set 2 |
| `func_151355B8` | `blood_spray_event_set_1` | part of blood_spray_event for callback set 1 |
| `func_15135658` | `blood_spray_update_full_power` | update callback 0, run at the start of each burst: sets the power to 1 |
| `func_15135670` | `blood_spray_power_from_tuning` | power callback 0: reads the power from the tuning value "power" |
| `func_151356D4` | `blood_screen_splat_create` | makes a blood splat on the screen |
| `func_15135BF8` | `blood_screen_splat_update` | update callback of the screen splat |
| `func_15135DD0` | `blood_create_along_direction` | makes mist in water, otherwise trails and drops along a direction |
| `func_15136918` | `blood_quad_create_on_triangle` | makes a quad with texture 0x55 on a triangle |
| `func_15136A50` | `blood_trail_create_with_drops` | makes a blood trail with emit callback 5, which leaves drops |
| `func_15136AE4` | `blood_trail_emit_drop` | emit callback 5: leaves a drop of liquid kind 0 on the path of the trail, moving the same way at 0.25 to 0.36 of the step |
| `func_1513783C` | `player_burst_on_ground` | throws the fragments of the player's body from its middle, all but the first two of its list, can add a stain and a pulsing model on the ground below, and hides the body; used after a fatal fall and on deadly ground in the Dino Arena |
| `func_15137C64` | `blood_get_hit_axes` | two axes at right angles to the direction of a hit |
| `func_15137E10` | `blood_spray_update_random_power` | update callback 5, run at the start of each burst: sets a random power from 0.58 to 0.63 |
| `func_15137E60` | `blood_spray_emit_drop` | emit callback 5: throws one drop |
| `func_151C5E74` | `blood_spray_emit_drop_kind_1` | emit callback 6: like emit callback 5, with a drop of liquid kind 1 |
| `func_150F695C` | `blood_spray_emit_drop_random_size` | emit callback 8: throws one drop of liquid kind 1 and random size |
| `func_15137F30` | `blood_spray_get_drop` | fills the settings of one drop from the spray |
| `D_80089B38` | `gBloodSprayEmitCallbacks` | emit callback of each kind of blood spray |
| `func_15138120` | `actor_create_neck_spray` | starts a blood spray with its sound: at the neck, joint 0xC, or at joint 1 when the last argument is 0 |
| `func_151382E0` | `actor_create_head_trail_burst` | throws blood trails from the place of the head |
| `func_15138424` | `actor_throw_head` | throws the model of the head |
| `func_151389A8` | `head_model_land` | ground callback of the thrown head |
| `func_15139578` | `head_part_land` | ground callback of the thrown parts of the head |
| `func_15138BC0` | `actor_create_head_loss` | neck spray, trails and the thrown head |
| `func_15138C80` | `actor_create_head_burst` | neck spray, trails and the parts of the head for the actor's fragment profile |
| `func_15138E98` | `head_burst_create_profile_3_5_6` | parts of the head for the fragment profiles 3, 5 and 6 |
| `func_15139768` | `head_burst_create_profile_2_15` | parts of the head for the fragment profiles 2 and 15, with stuffing |
| `func_15139D74` | `head_burst_create_profile_1_12_13` | parts of the head for the fragment profiles 1, 12 and 13 |
| `func_1513A594` | `head_burst_create_profile_4` | only small bits, for fragment profile 4 |
| `func_1513A6E0` | `head_burst_create_profile_0_7` | parts of the head for the fragment profiles 0 and 7 |
| `func_1513ABB8` | `head_burst_create_profile_8_9` | parts of the head for the fragment profiles 8 and 9 |
| `func_1513B0F8` | `head_burst_create_profile_16` | parts of the head for fragment profile 16 |
| `func_1513A5E0` | `fragment_small_bits_burst` | throws small bits from a point |
| `func_1513A48C` | `fragment_large_bits_burst` | throws larger bits from a point |
| `func_1513A24C` | `actor_emit_fragments` | throws every fragment model of the actor's profile and sends event 0x45 |
| `func_1513B0B8` | `fragment_model_event` | event 0x45 counts down and at the end sets flag 0x80 of the model |
| `func_151AA48C` | `actor_create_neck_blood_spray` | starts the blood spray that belongs to a state effect of the actor |
| `func_151AA5A4` | `blood_spray_update_with_sound` | update callback 1, run at the start of each burst: plays one of two sounds |
| `func_151AA6D8` | `blood_spray_emit_cloud` | emit callback 0: a cloud sprite at the speed of the spray |
| `func_151AAA4C` | `blood_spray_power_cosine` | power callback 1: a base with a cosine added |
| `func_151AABA0` | `blood_spray_check_active` | returns the active flag and clears it, so that the owner must set it again |
| `func_151AAB50` | `blood_spray_free_later_owned` | free-later callback 1: clears the owner's pointer first |
| `func_151AAB78` | `blood_spray_free_owned` | free callback 1: clears the owner's pointer first |
| `func_151938E4` | `blood_spray_update_constant_power` | update callback 3, run at the start of each burst: sets the power to 0.402 |
| `func_151938FC` | `blood_spray_emit_pieces_when_moving` | emit callback 3: throws animated model pieces, only out of water while the actor moves at 8.1 or faster |
| `func_151BD42C` | `blood_spray_update_smoke` | update callback 4, run at the start of each burst: sets the time that blood_spray_power_growing uses back to 0 |
| `func_151BD43C` | `blood_spray_emit_smoke` | emit callback 4: a smoke sprite from the actor |
| `func_151BD750` | `blood_spray_power_growing` | power callback 3: grows with the time since the burst started |
| `func_151BD2F8` | `actor_create_smoke_spray_pair` | starts two mirrored smoke sprays on an actor |
| `func_150D11B4` | `blood_spray_update_random_low_power` | update callback 6, run at the start of each burst: sets a random power from 0.35 to 0.5 |
| `func_150D1204` | `blood_spray_emit_mist` | emit callback 7: mist along the spray |
| `func_150C71C0` | `blood_spray_emit_axis_mist` | emit callback 1: mist along the axis of the spray |
| `func_151A4638` | `blood_drip_emit_red_sprite` | emit callback 1: a dark red sprite on the path of the drip that moves the same way |
| `func_151AA30C` | `blood_drip_emit_in_water` | emit callback 2: only below the water surface of its actor, a sprite that moves up or down with the drip's own step |
| `func_151A7610` | `blood_trail_emit_sprite` | emit callback 1: a sprite on the path of the trail that moves the same way, its size scaled by the value stored after the trail |
| `func_15159BB0` | `blood_trail_emit_bubble` | emit callback 2: a bubble without speed on the path of the trail |
| `func_150C2898` | `blood_trail_emit_drop_kind_6` | emit callback 6: leaves a drop of liquid kind 6 on the path of the trail, moving the same way at 0.25 to 0.36 of the step |
| `func_150E03F8` | `blood_drip_emit_sparks` | emit callback 11: sparks on the path of the drip, thrown at random and along with its movement |
| `func_151B5BF0` | `pulsing_model_2_create` | makes model 2 with update callback 5, which makes its size pulse twice and plays sound 0x502 once per cycle; it can bounce only when arg11 is set, and the only caller passes 0 |
| `func_151B6010` | `pulsing_model_3_create` | makes model 3 with update callback 6, which makes its size swing with a steady sine; it can bounce only when arg11 is set, and the only caller passes 0 |
| `func_1514F8F8` | `particle_streams_emit_in_cone` | emits particle streams in a cone around an axis |
| `func_1514FBFC` | `particle_streams_emit_from_triangle` | emits particle streams from a triangle along its normal |
| `func_15194B1C` | `actor_burst_upper_body` | starts a blood spray at joint 1, throws the fragments without the last two of the list and hides the joints 1 to 15, so the lower half of the body stays |
| `func_15194A68` | `actor_impact_lose_head` | impact callback: hides the head, makes the head loss and the extra effects of the cheat |
| `func_151949F4` | `impact_create_cheat_effects` | in single player, with cheat flag 8 set, a hit by player 0 creates the type 0x64 effect, at most once per 0x4B0 of its timer: it stops time, darkens the picture and turns the camera to the target for a while |
| `func_15194B94` | `actor_impact_burst_upper_body` | impact callback: bursts the upper body of the target with a blood spray at joint 1, or makes a wound spray for the character 0x53 |
| `func_151AF4D0` | `actor_create_blood_from_row` | makes blood along the direction in one row of a table |
| `func_151C577C` | `stuffing_create_hit` | makes the hit effect of an actor filled with stuffing |
| `func_151C5F44` | `stuffing_sprite_create` | makes one flying sprite of stuffing |
| `func_15194588` | `actor_impact_attacker_blood_sprays` | impact callback: starts two mirrored blood sprays on the attacker for 500 ticks and, when the target is Conker, throws blood trails from the target |
| `func_151945CC` | `actor_impact_blood_ahead` | impact callback: throws blood or stuffing away from the attacker, 270 above the target |
| `func_15194810` | `actor_impact_blood_burst` | impact callback: for Conker and character 0x53, throws blood trails in all directions |
| `func_15194794` | `actor_impact_start_bite_blood` | makes the mouth blood on the attacker, and the wound of a bitten Conker |
| `func_15194D80` | `actor_impact_fire` | impact callback: sets the target on fire without damage from the fire |
| `func_15194DA4` | `actor_impact_fire_with_damage` | impact callback: sets the target on fire; in multiplayer the fire also does damage in the attacker's name |
| `func_15194E54` | `actor_impact_throw_pieces` | impact callback: for targets with the ids 0x3E and 0xA6 only, throws model pieces from the target the way the attacker aims |
| `func_15194EA8` | `actor_impact_flash_and_gib` | impact callback: covers the target's view with a white flash and tears the actor to pieces |
| `func_15194F48` | `actor_impact_explode` | impact callback: makes an explosion 50 above the target, throws its fragments without blood and hides the body; a player or bot also dies with cause 6 |
| `func_150F85A0` | `actor_impact_white_sparks` | impact callback: a short white light and a burst of white trails 50 above the target's position |
| `func_15195528` | `actor_impact_hit_from_side` | impact callback: hit effects at both sides of the target, by the way the attacker faces |
| `func_15195650` | `actor_impact_bite_blood` | impact callback: makes the mouth blood on the attacker |

## Checked in the running game

The recompiled game played 27 scripted cases without a window: the seven local
matches, 19 story parts and the pause menu. It logged every call with its caller, by
address, so the logs made for the [effect names](effect_names.md) serve here too.
613 of the 791 functions ran. A run shows that a function is called, not that its name
is right. A later review of the names that never ran corrected 45 of them and their
siblings.

| Names | What happened |
| --- | --- |
| `flame_create` | all 27 cases, mostly from `flame_emitter_update` |
| `tripwire_beam_explode` | Countdown, Peace at Last and Power's Off: nine times, each from `tripwire_beam_event`; `zone_create_tripwire_beam` was called 156 times |
| `sight_create_for_action` | six story parts, always from the camera code, 42 times from `camera_start_aim` |
| `actor_gun_fire_bullet`, `actor_gun_fire_slow_bullet` | only in Peace at Last: 483 and 18 times, from `actor_callback_fire_carried_gun` |
| `actor_gunfire_shoot` | from `actor_gunfire_update`, 1,113 times in three story parts |
| `actor_impact_fire_with_damage` | Barry + Co: three times from `actor_apply_hit` |
| `actor_create_head_burst` | six story parts, 66 times from `bullet_damage_actor`; `actor_create_head_loss` never ran |
| `missile_effects_create` | Casualty Dept. and Haybot Wars: 25 times, from the events that spawn a projectile or launch a missile |
| `actor_create_vehicle_effects` | Casualty Dept. and the tank match, the first from `actor_start_effect_vehicle_set_1d`, the second from `actor_start_effect_vehicle_set_16` |
| `actor_ground_spray_update` | the race, Drunken Gits and Raptor Food, so the name says nothing about wheels |
| `transport_spray_update` | nine cases, most of them in Count Batula |
| `reins_create` | once, in Raptor Food, from `actor_start_effect_reins` |
| `joint_strand_create` | Sloprano: 54 times from `actor_callback_start_joint_strand` |
| `lives_display_create` | six story parts: 11 times, each from `level_load` |
| `distant_blast_create` | Casualty Dept., Countdown and Power's Off: 57 times, 53 of them from `distant_blast_timer_update` |
| `damage_stages_advance` | only in Peace at Last, from `damage_stages_event` |

178 functions never ran, so their names rest on the code alone. 22 of them are free
callbacks, which run when `effect_free_now` frees an effect at once:
`actor_electric_shock_free`, `actor_fuse_effect_free`,
`actor_ground_spray_free`, `actor_ground_track_free`, `actor_gunfire_free`,
`aim_marker_free`, `bite_blood_free`, `damage_stages_free`,
`electric_arc_chain_free`, `flamethrower_light_free`, `follow_trail_free`,
`joint_trail_pair_watch_free`, `joint_trail_restart_free`,
`lightning_beam_sparks_free`, `lives_display_free`, `rein_line_free`,
`reins_free`, `rotating_lights_free`, `strobe_light_free`, `tripwire_beam_free`,
`twin_jets_free`, `underside_beam_free`.

The other 156:
`actor_burst_upper_body`, `actor_callback_explosion`,
`actor_callback_four_foot_ripple_0`, `actor_callback_four_foot_ripple_1`,
`actor_callback_four_foot_ripple_2`, `actor_callback_four_foot_ripple_3`,
`actor_callback_ground_impact_0`, `actor_callback_ground_impact_1`,
`actor_callback_ground_impact_2`, `actor_callback_joint_19_spark_burst`,
`actor_callback_joint_25_impact`, `actor_callback_joint_trail_pair_watch`,
`actor_callback_liquid_spray`, `actor_callback_stop_glow_of_actor_18`,
`actor_callback_stop_lightning_beam`, `actor_callback_trail_ring_burst`,
`actor_create_ground_impact`, `actor_create_head_loss`,
`actor_create_joint_19_spark_burst`, `actor_create_joint_25_impact`,
`actor_electric_shock_event`, `actor_feet_dust_event`,
`actor_impact_attacker_blood_sprays`, `actor_impact_bite_blood`,
`actor_impact_burst_upper_body`, `actor_impact_explode`, `actor_impact_fire`,
`actor_impact_flash_and_gib`, `actor_impact_hit_from_side`,
`actor_impact_lose_head`, `actor_impact_white_sparks`,
`actor_joint_5_smoke_create`, `actor_joint_5_smoke_event`,
`actor_joint_5_smoke_update`, `actor_joint_9_line_emitter_create`,
`actor_joint_9_line_emitter_event`, `actor_joint_9_line_emitter_update`,
`actor_joint_dust_pair_create`, `actor_joint_dust_pair_event`,
`actor_joint_dust_pair_update`, `actor_liquid_spray_create`,
`actor_liquid_spray_event`, `actor_liquid_spray_update`,
`actor_pair_strand_create`, `actor_pair_strand_draw`, `actor_pair_strand_event`,
`actor_side_dust_event`, `actor_stop_lightning_beam`, `actor_throw_head`,
`actor_twin_smoke_create`, `actor_twin_smoke_event`, `actor_twin_smoke_update`,
`ambient_dim_red_flicker_update`, `attached_effect_control_flare_beam`,
`blood_quad_create_on_triangle`, `blood_screen_drip_update`,
`blood_spray_emit_mist`, `blood_spray_free_owned`,
`blood_spray_power_from_tuning`, `blood_spray_update_full_power`,
`blood_spray_update_random_low_power`, `blood_trail_emit_drop_kind_6`,
`camera_init_line`, `camera_move_along_line`, `camera_set_second_actor`,
`camera_turn_to_yaw`, `camera_update_close_view`, `camera_update_overview`,
`caption_create_subtitle`, `caption_create_typed`, `caption_draw_subtitle`,
`caption_draw_typed`, `damage_stages_free_later`, `electric_arc_emitter_event`,
`electric_arc_emitter_update`, `electric_danger_emit_burst`,
`electric_danger_event`, `electric_danger_update`, `electric_rectangle_event`,
`electric_rectangle_update`, `flame_column_create`, `flame_column_event`,
`flame_create_short_lived`, `flame_jet_beam_build_vertices`,
`flame_jet_beam_grow_and_fade`, `flame_jet_beam_move`,
`flame_jet_cut_at_actors`, `flame_jet_disable_zone`, `flame_jet_emit_beams`,
`flame_jet_emit_moving_effects`, `flame_jet_emit_trails`,
`flame_jet_enable_zone`, `flame_jet_get_power_fixed_high`,
`flame_jet_get_power_fixed_low`, `flame_jet_get_power_tuned`,
`flame_jet_hit_first_player`, `flame_jet_hit_flock_creatures`,
`flame_jet_move_sound`, `flame_jet_start_sound`, `flame_jet_stop_emitting`,
`flame_jet_stop_sound`, `flamethrower_timer_create_trail`,
`flamethrower_timer_update`, `flamethrower_trail_attack_28`,
`flamethrower_trail_test_animation`, `framebuffer_pulse_create`,
`framebuffer_pulse_draw`, `framebuffer_pulse_event`, `framebuffer_pulse_update`,
`head_burst_create_profile_16`, `head_burst_create_profile_1_12_13`,
`head_burst_create_profile_3_5_6`, `head_burst_create_profile_4`,
`head_model_land`, `impact_create_cheat_effects`, `joint_trail_pair_event`,
`joint_trail_pair_expire`, `joint_trail_pair_start`,
`joint_trail_pair_watch_animation`, `joint_trail_pair_watch_event`,
`joint_trail_pair_watch_free_later`, `joint_trail_pair_watch_update`,
`joint_trail_restart_event`, `joint_trail_restart_free_later`,
`joint_trail_restart_update`, `line_emitter_emit_models`,
`line_emitter_emit_sprites`, `matrix_invert_rigid`,
`placed_object_line_emitter_create`, `placed_object_line_emitter_update`,
`player_burst_on_ground`, `pulsing_model_2_create`, `pulsing_model_3_create`,
`screen_impact_marks_create`, `screen_impact_marks_update`,
`sight_create_corners_5d`, `sight_create_single_sprite`, `sight_update_alpha`,
`sight_update_zoom_marker`, `strobe_light_create`, `strobe_light_draw`,
`strobe_light_emitter_update`, `strobe_light_free_later`,
`strobe_light_uncount`, `strobe_light_update`, `twin_jets_create`,
`twin_jets_update`, `vector_subtract_second`, `wake_restart_event`,
`wake_restart_unlink`, `wake_restart_update`,
`zone_ambient_start_dim_red_flicker`, `zone_create_electric_arc_emitter`,
`zone_create_electric_danger`, `zone_create_electric_rectangle`,
`zone_create_flame_column`.

No case watched the values of the globals. Their names come from the functions that
read and write them.

[Camera water effects](camera_water_effects_names.md) now identifies
`func_1515B21C` from both callback tables and distinguishes the two dry hook
call sites.

## Left as they are

The code tells what these do only in part, so they keep their address names:

- `D_800A3FD8`, the fragment profiles: `scripts/game_element_names.py` works out
  addresses from this name;
- `func_1514DA38`, `func_1514DAA4`, `func_1514DB18`, `func_1514DCF4`, `func_1514DE94`,
  `func_1514E9FC`, `func_1514EB6C` and `func_1514EB8C` of the start effects;
- `func_1514DD2C` to `func_1514DE0C`: eight start effects with the same body, which
  requests the attachment actions 0x35 and 0x68;
- the empty start effects `func_1514D96C`, `func_1514DB58`, `func_1514DE2C`,
  `func_1514DE38`, `func_1514DE44`, `func_1514DE88` and `func_1514E824`;
- `func_15072A14`, which clears `unk66` of the actor's extension: what reads that value
  is not known;
- `func_150627D4`, `func_150335C8`, `func_1502460C`, `func_15048864`,
  `func_1515C0F8`, `func_15141970`, `func_15194408` and `func_15194FF4`;
- the pickers of liquid textures and mist in `game_2062D0.c`, `func_151D8E6C` to
  `func_151D8FE0`, `func_151D97A8` to `func_151D9B34` and `func_151DB004` to
  `func_151DB4CC`: they differ only in the texture they return;
- the empty functions `func_15128680`, `func_1512C200`, `func_1512C47C`,
  `func_1512D368`, `func_1512D380`, `func_15121C64`,
  `func_150F9788`, `func_1519EF70`, `func_151AB920` and `func_151949E0`.
