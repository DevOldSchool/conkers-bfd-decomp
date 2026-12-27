# Names of actors, their scripts, sound, music and the frame

[Names and their evidence](README.md) · [System names](system_names.md) · [Game flow names](game_flow_names.md)

These 559 names, 474 functions and 85 globals, come from what the code does.
They follow our conventions and wait for the maintainer's review. Each reason was
read in the C, with a sample of the uses for a global. The
[recompiled game](#checked-in-the-running-game) then showed which of the
functions run, and when some of the values change.

A `func_8000xxxx` of main that GAME calls had the second name `func_1000xxxx`
there; both images now use the one name.

## The frame, levels, views and cutscenes

| Was | Name | Why |
| --- | --- | --- |
| `func_15007830` | `game_main` | starts every module, then loads a level and runs its frames in a loop |
| `func_150186D0` | `game_run_level` | handles game messages until a level change, then finishes the last EEPROM write |
| `func_1501905C` | `game_begin_frame` | reads the pads, advances the time step and updates rumble, music and sounds |
| `func_15018F80` | `view_begin_frame` | updates the fade of a view before it is drawn |
| `func_15019464` | `view_draw_level` | viewport, scissor and level model of a view |
| `func_150195A0` | `view_draw_scene` | placed objects, actors, shadows and effects of a view |
| `func_15018E88` | `view_draw_above_water` | effect layer 0 and the first draw function of the level |
| `func_15019414` | `game_update_overlays` | first callbacks of new effects and hud_update, between the scene and the full-screen parts |
| `func_150198FC` | `screen_draw_overlays` | parts over the whole screen: motion trail, the pause picture, the HUD during play and effect layer 3 |
| `func_15019BB8` | `view_draw_fades` | fade, wipe and effect layer 4 of a view |
| `func_15019CC8` | `view_draw_front` | effect layer 5, and actors of draw group 6 in LEVEL_FRONTEND |
| `func_15019E60` | `screen_draw_hud` | hud_draw_screen and the queued texts over the whole screen |
| `func_15018DFC` | `level_update_actors` | zones, actors, player health and deaths |
| `func_1510B958` | `view_update_scale` | gViewScaleX and gViewScaleY from the values of a view |
| `func_1510B7B4` | `view_load_matrices` | projection, view matrix, clip ratios and depth settings of a view |
| `func_15174AA4` | `level_draw_first_callback` | calls the first draw function that the scene header selects |
| `func_15174B48` | `level_draw_second_callback` | calls the second one |
| `D_8008CD74` | `gLevelFirstDrawCallbacks` | functions that firstDrawCallback of the scene header selects |
| `D_8008CD7C` | `gLevelSecondDrawCallbacks` | functions that secondDrawCallback selects |
| `func_15188D00` | `motion_trails_draw` | draws one of the lists of motion trails |
| `D_800DF7C8` | `gMotionTrails` | lists of motion trails |
| `D_8008D590` | `gMotionTrailDrawCallbacks` | draw function for each type of motion trail |
| `func_1517E28C` | `flares_draw` | draws every flare with an intensity |
| `func_15015FBC` | `views_set_layouts` | sizes and centres of the views for each number of players |
| `func_15007A20` | `game_clear_bss` | clears the variables of GAME at the start |
| `func_1509C120` | `task_move_done_bits` | moves the task bits to a new block at random |
| `func_150031EC` | `level_load_model` | loads the level model: display lists, vertices, colour groups and textures |
| `func_15003120` | `level_relocate_color_groups` | makes the pointers of the colour groups of one model absolute |
| `func_150039E0` | `placed_objects_load` | loads the placed objects of the level and their models |
| `func_150045C4` | `placed_objects_init` | first matrices, vertices and ground height of the placed objects |
| `func_150049A4` | `level_relocate_display_list` | adds the load address to the vertex, list and light pointers of a level display list |
| `func_15004AAC` | `placed_object_fit_radius` | sets width and depth from the farthest vertex if they are 0 |
| `func_15000AD0` | `sky_init_level` | vertices, textures and colours of the sky of a level |
| `func_15002FB4` | `level_load_header` | loads the scene header and the tasks of a level |
| `D_800B0E10` | `gLevelVertices` | vertices of the four display lists of the level |
| `D_800B0E40` | `gLevelVertexCounts` | their number |
| `D_800B0E30` | `gLevelColorGroups` | colour groups of each level model |
| `D_800B0E34` | `gLevelColorGroupCounts` | their number |
| `D_800B0E38` | `gLevelModelCount` | entries of the level model |
| `D_800B0E50` | `gLevelModels` | table of the level models |
| `D_800DBF00` | `gPlacedObjectLevelCount` | placed objects that the level itself has |
| `D_800DBF98` | `gPlacedObjectExtraCount` | extra ones behind them |
| `func_150C851C` | `texture_swings_set_target` | new random targets for gTextureSwings around a level from 0 to 255 |
| `func_15080228` | `cutscene_update_lip_sync` | reads the mouth shapes in the voice stream and sets them on the speaking actor |
| `func_1501C53C` | `rumble_stop_all` | rumble_stop for the four pads |
| `func_15017930` | `zones_load` | reads the zones of the level and prepares their bounds and sound state |
| `func_15017B20` | `zones_build_bounds` | fills gZoneBounds and the bit sets of the zones to test |
| `func_1500BE68` | `ground_sprites_reset` | sets gGroundSpriteCount and the batch counters to 0 |
| `func_1510B070` | `views_set_clip_planes` | sets gNearPlane, gFarPlane and the ortho matrix |
| `func_15125690` | `camera_set_snap_frames` | raises the entry of gCameraSnapFrames of the view |
| `func_15125628` | `cameras_update_snap_frames` | counts the four entries of gCameraSnapFrames down |
| `func_15085B70` | `path_nodes_load` | loads gPathNodes and gPathNodeCount |
| `func_150A0D8C` | `zones_queue_reflections` | queues actors inside zones of kind ZONE_KIND_REFLECTION |
| `func_15113180` | `placed_objects_mark_updates` | sets view mask bit 0x40 on objects that are seen and have an update function |
| `func_15113E54` | `placed_objects_update` | calls the update function of the marked objects |
| `func_15044A28` | `trigger_volumes_update` | runs the test and action of each trigger volume and removes the finished ones |
| `D_800CBE00` | `gTriggerVolumes` | head of the list of trigger volumes |
| `D_80085E80` | `gTriggerVolumeTests` | test functions, indexed by the test of a trigger volume |
| `D_80085E8C` | `gTriggerVolumeActions` | action functions, indexed by the action of a trigger volume |
| `func_150242F8` | `cutscene_run_events` | runs the events between the previous and the current cutscene time |
| `func_1501EC38` | `cutscene_update_paths` | works out the position of every track at the cutscene time |
| `func_15020EC4` | `cutscene_apply_tracks` | gives the track positions to the cameras, actors and objects |
| `func_1501E2F8` | `cutscene_check_end` | ends the cutscene once its time reaches its length |
| `func_1502178C` | `cutscene_move_actor` | moves the actor of a track of kind 2 to the track position |
| `func_15087CC0` | `race_update_cameras` | updates the camera of every race entry whose actor has one |
| `func_15094EA0` | `view_multiply_matrices` | multiplies the view matrix by the projection of the view |
| `D_800D2CA8` | `gViewCombinedMatrices` | products made by view_multiply_matrices, 0x40 bytes per view |
| `func_1510FC34` | `view_update_leaf` | finds the spatial tree leaf of the camera and decodes its visibility row |
| `func_151749F8` | `level_update_scenery` | runs the update callback the scene header names |
| `D_8008CD04` | `gLevelUpdateCallbacks` | update callbacks, indexed by updateCallback of the scene header |
| `func_15188B74` | `motion_trails_update` | counts the timers of a view's motion trails and frees the finished ones |
| `func_15177A94` | `vertex_effects_update` | moves or colors the vertices of the objects with an effect |
| `D_800DD410` | `gVertexEffects` | effects run by vertex_effects_update |
| `D_800DD418` | `gVertexEffectCount` | number of entries in gVertexEffects |
| `func_151814FC` | `wipes_update` | moves gWipeLevels of every active view and steps the death stage |
| `D_800DDE20` | `gWipesActive` | 1 for each view whose wipe runs |
| `func_1517F75C` | `view_flashes_update` | counts the flash time of every view down |
| `func_1517F4D8` | `view_flash_draw` | draws the flash rectangle of a view while its time runs |
| `D_800DDE10` | `gViewFlashTimers` | ticks left of the flash of each view |
| `D_800DDD9C` | `gViewFlashAlphas` | alpha of the flash of each view |
| `D_800DDD90` | `gViewFlashColors` | red, green and blue of the flash of each view |
| `func_1517F7B4` | `screen_flash_update` | counts the time of the screen flash down and steps its phase |
| `func_1517F564` | `screen_flash_draw` | draws the screen flash, a color or a swing between two colors |
| `D_800DDE08` | `gScreenFlashTimer` | ticks left of the screen flash |
| `func_15172F70` | `white_overlay_draw` | draws a white rectangle over the first view |
| `D_800DD2D0` | `gWhiteOverlayAlpha` | alpha of the white rectangle, 0 for none |
| `func_1515D69C` | `point_lights_reset_views` | clears visibleViews and cacheMask of every point light |
| `func_1510B3B0` | `views_apply_field_of_view` | applies and clears the field of view changes asked for in this frame |
| `D_800D9AC0` | `gViewPendingFieldOfView` | three floats per view, -1 when no change waits |
| `func_15000940` | `views_reset_tint` | sets the tint colors of the four views from the scene header |
| `func_15181DC8` | `wipe_reset` | sets level, speed, center and active flag of a view's wipe to 0 |
| `func_1517E080` | `flare_create` | allocates a flare and links it at the end of gFlares |
| `func_1517EAAC` | `flare_project_point` | world point to screen position, 0 when it is behind the view |
| `func_1510CDB8` | `render_set_tint_colors` | sets the primitive and environment colors from the tint of a view |
| `func_1517D690` | `ground_sprites_flush` | adds the queued ground sprites to the vertex buffer |
| `func_1517D7B0` | `ground_sprites_draw` | draws the ground sprites of one layer |
| `func_1508295C` | `spawns_update` | updates each spawn record of the fixed or the added part of the list |
| `func_1502378C` | `cutscene_update_actors` | updates the actors a cutscene controls, or all actors without one |
| `func_1509BA04` | `event_scripts_update` | runs or removes each entry of gEventScripts |
| `func_15005818` | `camera_place_at` | puts a camera at a position, looking at the actor, without a glide |

## Level collision

`collision_load_level` turns the display lists of the level into triangles, sorted
in three layers, and builds a tree over x and z for each layer.

| Was | Name | Why |
| --- | --- | --- |
| `func_15003668` | `collision_load_level` | collects the triangles of the level model and the placed objects in the three layers |
| `func_150038A0` | `collision_build_trees` | builds the search trees of the layers |
| `func_150039BC` | `collision_set_surface_flags` | points gCollisionSurfaceFlags into the material table of the level model |
| `func_15004CE0` | `display_list_relocate_lights` | adds the load address to the light pointers only |
| `func_15001460` | `collision_add_display_list` | adds the triangles of a display list to the layer |
| `func_15001970` | `collision_alloc_triangles` | block for the triangles, with the size of the level |
| `func_15001A08` | `collision_tree_alloc` | block for the search trees; twice the size if a word of the ROM differs |
| `func_15001B10` | `collision_tree_add_node` | takes the next node of the block |
| `func_15001B5C` | `collision_tree_write_byte` | writes a byte behind the nodes |
| `func_15001B8C` | `collision_tree_write_short` | writes a short behind the nodes |
| `func_15001BC8` | `collision_tree_build` | builds the four-way tree of a layer |
| `func_15001CEC` | `collision_tree_build_single` | builds a tree of one node for a layer |
| `func_15001DE0` | `collision_tree_split` | makes a node and splits it in four while it holds enough triangles |
| `func_15002008` | `collision_tree_write_triangles` | writes the triangles of a leaf as differences between their numbers |
| `func_15002248` | `collision_tree_select_triangles` | lists the triangles that touch a square and their lowest and highest point |
| `func_15002560` | `collision_tree_link` | sets the link to the next node for a search that skips a branch |
| `func_150026C4` | `collision_layer_begin` | selects a layer and starts its count at 0 |
| `func_150026E8` | `collision_layer_end` | stores the number of triangles of the layer |
| `func_15002724` | `collision_count_display_list` | adds the triangles of a display list to the count |
| `func_15002754` | `collision_layer_alloc` | takes space for the counted triangles of the layer |
| `func_150027F8` | `display_list_count_triangles` | counts the triangles of a display list |
| `func_15002878` | `collision_get_max_triangles` | largest number of triangles of a layer |
| `func_150028BC` | `model_build_vertex_batches` | vertex batches and triangle table of a model from its display list |
| `D_800DBE38` | `gCollisionCount` | triangles counted or written so far in the layer |
| `D_800DBE18` | `gCollisionLayerCounts` | triangles of each layer |
| `D_800DBDD8` | `gCollisionLayerTriangles` | triangles of each layer |
| `D_800DBE08` | `gCollisionTrees` | search tree of each layer |
| `D_800B0DDC` | `gCollisionTreeData` | block of the search trees |
| `D_800B0DE0` | `gCollisionTreeEnd` | next free byte in it |
| `D_800B0DC4` | `gCollisionTriangleData` | block of the triangles |
| `D_800B0DC0` | `gCollisionTriangleEnd` | next free address in it |
| `D_800B0DCC` | `gCollisionTreeNodeCount` | nodes made |
| `D_800B0DD0` | `gCollisionTreeLeafCount` | leaves made |
| `D_800B0DD8` | `gCollisionTreeMinTriangles` | fewer triangles than this make a leaf |
| `D_800B0DD4` | `gCollisionTreeMinSize` | a smaller square makes a leaf |
| `D_80091C04` | `gLevelTriangleDataSizes` | size of the triangle block for each level |
| `D_80091AF0` | `gLevelCollisionTreeSizes` | size of the tree block for each level |

## Actors and players

| Was | Name | Why |
| --- | --- | --- |
| `func_15085ABC` | `players_store_health` | saves the health of the players in a mask as a player stat |
| `func_1507C370` | `players_update_size` | measures each player with actor_get_size |
| `func_15035FE8` | `actor_draw_queued_models` | draws the queued extra models that are not marked as hidden |
| `func_1507DB6C` | `player_out_draw` | picture in the view of a player that is out, faded in and out |
| `D_800D18A2` | `gPlayersOutFading` | views whose player-out picture fades away |
| `D_800D18A4` | `gPlayersOutAlpha` | alpha of this picture for each view |
| `func_15017498` | `player_state_reset` | clears gPlayerState |
| `func_1507E7E4` | `actor_set_timed_expression` | expression of an actor with a priority and a time, if the present one gives way |
| `func_1506BB64` | `actor_play_current_voice` | voice_play_at_actor for the current actor with the voice of its animation event |
| `func_15080430` | `actor_set_mouth_shape` | expression of an actor for one mouth shape |
| `func_15004E80` | `actor_matrices_alloc` | allocates two frame buffers of matrixCount matrices |
| `func_1502C380` | `actor_matrices_begin_frame` | points the free matrix at the buffer of this frame and sets the used count to 0 |
| `func_1502E474` | `actor_matrices_to_fixed` | turns the used float matrices into fixed point and sets gActorMatricesFixed |
| `D_800C3E80` | `gActorMatrices` | joint matrix buffers, one per frame buffer |
| `D_800C3E7C` | `gActorMatrixCount` | matrices in each buffer, from the scene header |
| `D_800C3E7A` | `gActorMatricesUsed` | matrices used in this frame |
| `D_800C3E88` | `gActorMatrixNext` | next free matrix of this frame |
| `func_15004F00` | `actor_attachments_reset` | empties the gActorAttachments list |
| `func_15004E00` | `detached_parts_reset` | clears every entry of gDetachedParts |
| `func_15016370` | `players_reset_size` | sets height, width and depth of every player to the standing size |
| `func_15034F20` | `actor_reflections_reset` | sets the count of queued reflections to 0 |
| `func_15035808` | `actor_reflection_queue` | queues a copy of an actor, mirrored at a height or plane, up to 15 |
| `func_15036148` | `actor_queue_water_reflections` | queues actors above water at the height of the water |
| `D_800C3F00` | `gActorReflectionCount` | number of queued reflections, at most 15 |
| `func_1502DB20` | `model_get_joint_count` | joints of a model; four less for the models listed in the switch |
| `D_800C4ED0` | `gModelJointCounts` | joint count of each model, read by model_get_joint_count |
| `func_150347E8` | `actors_hide_joints` | actor_hide_joints for every actor with hiddenJoints |
| `func_15034728` | `actor_hide_joints` | zeroes the rotation part of the matrices of the hidden joints |
| `func_15172D28` | `player_respawn_at_entrance` | places the player at a level entrance and clears the lost state |
| `func_150619A8` | `actors_update_visibility` | updates view opacity and visibleFlags of every actor |
| `func_150617BC` | `actor_update_view_opacity` | moves the opacity of the actor in each view towards 0 or 255 |
| `func_150623F4` | `actor_should_update` | true for players, cutscene actors and actors that are drawn or in range |
| `func_1507E73C` | `actor_update_expression` | counts expressionTimer down, blinks and goes back to the default |
| `func_15061B4C` | `actors_scroll_textures` | scrolls the textures of the models that need it, once per model |
| `func_1504A730` | `actors_update` | updates every actor for the frame |
| `func_1504ADD0` | `actors_update_late` | second pass over the actors, for models 0x28 and 0x77 |
| `func_1505B9C4` | `actor_apply_hit` | gives the victim the direction, speed and action of the move that hit it |
| `func_1505C1A4` | `actor_get_moves` | move table of the actor's model, or the default table |
| `D_8009A9F8` | `gDefaultMoves` | move table of actors whose model has none |
| `func_1505A184` | `math_heading_offset` | offset for a heading, a pitch and a length; the result is half the length |
| `func_1506AD30` | `actor_run_animation_events` | runs the animation events up to the given time |
| `func_1505DFDC` | `actor_reset_animation` | forgets the loaded animation so that the next one starts anew |
| `func_15085430` | `player_place_at_respawn` | asks respawn_choose_point for a point and places player and camera there |
| `func_15056B08` | `actor_run_script_movement` | runs the script, then turns and moves the actor to its target or path point |
| `func_1505693C` | `actor_path_area_contains` | true when an actor is inside the circle of path entry 0, or the circle has no radius |
| `func_1505841C` | `actor_update_wanted_animation` | works out the rate and plays wantedAnimation |
| `func_15059B54` | `actor_turn_move_angle` | turns moveAngle towards targetAngle by at most the turn step |
| `func_15056A00` | `actor_start_turn_animation` | picks an animation from D_80099A3C for the angle and direction of the turn |
| `func_15060778` | `actor_play_sound_on_channel` | starts a sound on one of the two sound handles of the actor |
| `func_15083FB0` | `actor_find_index_by_id` | actor_find_by_id as an index, -1 if none |
| `func_1505F0AC` | `actor_find_active_by_id` | first actor in use with the model id |
| `func_1505EEB0` | `actor_find_by_interaction_state` | first actor with the interaction_state, and its index |
| `func_15062B50` | `actor_set_collision_half_height` | scales the value by y_scale into collisionHalfHeight |
| `func_15062B1C` | `actor_set_collision_radius` | scales the value by xz_scale into collisionRadius |
| `func_15062BDC` | `actor_set_scale` | sets both scales and rescales the hit and collision sizes |
| `func_1503DE70` | `actor_detach_parts` | marks parts of an actor's model as detached, from a table or all of them |
| `func_1503DF0C` | `detached_parts_add` | adds part masks to the actor's entry of gDetachedParts |
| `func_1507EB4C` | `actor_set_default_expression` | sets defaultExpression and applies it |
| `func_150721E8` | `actor_get_first_child` | actor_find_child with index 0 |

## Actor script commands

A script command is five bytes: the index in `gActorScriptCommands` and four
arguments, `gActorScriptArgument0` to `gActorScriptArgument3`. `actor_script_run`
reads them. "Skips commands" means a call of `actor_script_skip_to`.

| Was | Name | Why |
| --- | --- | --- |
| `D_80086730` | `gActorScriptCommands` | handlers indexed by the first byte of a script command, called by actor_script_run |
| `func_1507BC14` | `actor_script_run` | counts the script timer down and runs commands until one sets the timer again |
| `func_15075498` | `actor_script_set_animation` | sets wantedAnimation and the movementControl bits of a move command |
| `func_15075548` | `actor_script_begin_move` | sets the time, speed and animation of a move to the path point |
| `func_15075650` | `actor_script_go_to_path_point` | picks a path point, given or random, and begins the move |
| `func_15075884` | `actor_script_move_timed` | begins a move with the speed that covers the distance in the given time |
| `func_15075938` | `actor_script_skip_by_previous_path_point` | skips commands by comparing the path point before the current one |
| `func_15075A50` | `actor_script_skip_by_path_point` | skips commands when the path point is, or is not, the given one |
| `func_15075B60` | `actor_script_patrol` | a path move that also checks for a near target |
| `func_15075B8C` | `actor_script_patrol_to_path_point` | the same to a chosen path point |
| `func_15075BE8` | `actor_script_set_sight_script` | writes sightScriptKey |
| `func_15075C24` | `actor_script_set_y_velocity` | writes y_velocity and gravity |
| `func_15075CA0` | `actor_script_chase` | moves to the target actor |
| `func_15075CCC` | `actor_script_intercept` | moves to where the target will be, with interceptSpeed |
| `func_15075D0C` | `actor_script_chase_outside_area` | chases without the check that the target is in the path circle |
| `func_15075D9C` | `actor_script_go_to_target` | moves to the target actor without the near and sight checks of a chase |
| `func_15075DE8` | `actor_script_jump_to_script` | goes on with the script of the given key |
| `func_15075E6C` | `actor_script_flee` | moves away from the target: the target angle is turned by half a turn |
| `func_15075E98` | `actor_script_set_wide_sight_script` | writes wideSightScriptKey |
| `func_15075EB4` | `actor_script_skip_randomly` | skips commands with the chance in percent |
| `func_15075F00` | `actor_script_set_near_script` | writes nearScriptKey, nearRange and nearAngle |
| `func_15075F6C` | `actor_script_set_hop` | writes y_velocity, gravity and hopVelocity |
| `func_1507602C` | `actor_script_jump_to_path_point` | sets the time and y_velocity of a jump that lands on the path point |
| `func_150761C8` | `actor_script_orbit_path_point` | circles the path point with orbitRadius |
| `func_150761F4` | `actor_script_orbit_target` | circles the target actor with orbitRadius |
| `func_15076250` | `actor_script_play_sound_on_channel` | actor_play_sound_on_channel with the channel in the third argument |
| `func_15076340` | `actor_script_skip_if_no_hit` | skips commands while hasHit is 0 |
| `func_15076394` | `actor_script_set_near_range` | writes nearRange |
| `func_150763B0` | `actor_script_set_turn_steps` | writes moveTurnStep and faceTurnStep |
| `func_150764E4` | `actor_script_set_hit_rule_set` | writes hitRuleSet |
| `func_15076500` | `actor_script_set_sight_delay` | writes sightDelay |
| `func_1507652C` | `actor_script_set_immune` | writes immune of the actor or its owner |
| `func_15076608` | `actor_script_set_sharp_turn_script` | writes sharpTurnScriptKey |
| `func_15076624` | `actor_script_add_no_shove_flags` | sets bits of noShoveFlags |
| `func_15076678` | `actor_script_clear_no_shove_flags` | clears bits of noShoveFlags |
| `func_150766D0` | `actor_script_wait_for_ground` | repeats itself while the actor is above the given height |
| `func_150767F4` | `actor_script_skip_if_behind_target` | skips commands when the actor is behind the target's facing angle |
| `func_150768DC` | `actor_script_find_target` | nearest actor in the sight cone, then starts a script |
| `func_15076B5C` | `actor_script_target_found_actor` | makes the found actor the target |
| `func_15076B78` | `actor_script_set_draw_type` | writes drawType |
| `func_15076B94` | `actor_script_go_to_actor_id` | moves to an actor with the given model id |
| `func_15076C7C` | `actor_script_fade_out` | actor_fade with mode 1 |
| `func_150771F0` | `actor_script_fade` | actor_fade with the mode, step and target of the command |
| `func_15076CB4` | `actor_script_face_target_angle` | copies targetAngle to moveAngle |
| `func_15076CCC` | `actor_script_remove` | removes the actor |
| `func_15076D04` | `actor_script_set_xz_velocity` | writes xz_velocity |
| `func_15076D3C` | `actor_script_set_scale` | sets both scales from hundredths |
| `func_15076DF4` | `actor_script_set_interaction_state` | writes interaction_state |
| `func_15076E50` | `actor_script_hop_randomly` | jumps in a random direction |
| `func_15076F78` | `actor_script_set_root_offset` | writes rootOffsetY and its target |
| `func_150770E4` | `actor_script_skip_if_target_slower` | skips commands when the target's xz_velocity is below the value |
| `func_15077190` | `actor_script_play_sound_with_volume` | sound_play_at_actor_overlap with the volume of the command |
| `func_15077294` | `actor_script_set_health` | sets health or takes one off |
| `func_150772E8` | `actor_script_detach_parts` | actor_detach_parts for the whole kind |
| `func_1507A270` | `actor_script_detach_part_set` | actor_detach_parts for one row of the kind |
| `func_15077364` | `actor_script_set_movement_rates` | writes animationRateControl, acceleration and deceleration |
| `func_15077404` | `actor_script_change_animation_rate` | sets animationRateControl or changes it over time |
| `func_150774B4` | `actor_script_skip_at_goal_node` | skips commands when pathNode is the goal |
| `func_15077508` | `actor_script_choose_path_node` | picks the next path node and makes it path point 0 |
| `func_150778F0` | `actor_script_next_path_point` | steps pathPointIndex inside the path range |
| `func_150779D4` | `actor_script_skip_if_near` | skips commands when actor 0 or the target is within the distance |
| `func_15078074` | `actor_script_skip_if_any_near` | skips commands when any actor is within the distance |
| `func_1507839C` | `actor_script_skip_by_target_distance` | skips commands by the distance or height to the target |
| `func_15077ABC` | `actor_script_set_orbit` | writes orbitRadius and orbitStep, with a random start angle |
| `func_15077B14` | `actor_script_set_landed_on_script` | writes landedOnScriptKey |
| `func_15077B44` | `actor_script_play_sound` | actor_play_sound with the id of the command |
| `func_150799B4` | `actor_script_play_random_sound` | the same with a random number added to the id |
| `func_15077B80` | `actor_script_add_task_attributes` | sets bits of taskAttributes |
| `func_15077BE4` | `actor_script_clear_task_attributes` | clears bits of taskAttributes |
| `func_15077BB4` | `actor_script_set_script_by_id` | starts a script on the actor with the model id |
| `func_15079334` | `actor_script_set_found_actor_script` | starts a script on the found actor |
| `func_15077C1C` | `actor_script_set_sight_range` | writes sightRange |
| `func_15077C38` | `actor_script_choose_target` | first or nearest actor with the model id or interaction_state |
| `func_15078358` | `actor_script_target_actor_id` | makes the actor with the model id the target |
| `func_1507A2F8` | `actor_script_target_random_actor` | makes a random actor with the model id the target and keeps the old one |
| `func_1507A3B4` | `actor_script_restore_target` | makes the kept actor the target again |
| `func_15077DA0` | `actor_script_set_path_point` | writes pathPointIndex |
| `func_15077DBC` | `actor_script_place_at_path_point` | moves the actor onto a path point |
| `func_15078544` | `actor_script_set_path_point_from_target` | writes a path point as an offset from the target |
| `func_1507A100` | `actor_script_set_path_point_coordinate` | writes one coordinate of a path point |
| `func_15077EEC` | `actor_script_set_hit_player_script` | writes hitPlayerScriptKey |
| `func_15077F08` | `actor_script_set_max_turn_step_change` | writes maxTurnStepChange |
| `func_15077F34` | `actor_script_set_turn_animation` | writes turnAnimationSet and turnAnimationRate |
| `func_15077F64` | `actor_script_turn_to_path_point` | starts a turn animation when the path point is far enough to the side |
| `func_1507813C` | `actor_script_skip_if_target_gone` | skips commands when the target is not in use |
| `func_150781A4` | `actor_script_seek_actor` | writes soughtId, soughtRange and the scripts it starts |
| `func_150781F4` | `actor_script_skip_by_path_point_distance` | skips commands by the distance to a path point |
| `func_150798F8` | `actor_script_skip_by_current_path_point_distance` | the same for the current path point |
| `func_150782CC` | `actor_script_set_arrival_distance` | writes arrivalDistance |
| `func_150782E8` | `actor_script_skip_by_unique_id` | skips commands by unique_id |
| `func_15078520` | `actor_script_skip` | always skips commands |
| `func_1507879C` | `actor_script_skip_by_target_animation_time` | skips commands by the animation time of the target |
| `func_15078A08` | `actor_script_copy_target_animation_time` | copies the animation time of the target |
| `func_15078A60` | `actor_script_test_value` | compares one of nineteen values of an actor with the command |
| `func_1507900C` | `actor_script_skip_if_player_value` | skips commands when the test holds for actor 0 |
| `func_1507903C` | `actor_script_jump_if_player_value` | starts a script when the test holds for actor 0 |
| `func_15079090` | `actor_script_skip_if_value` | skips commands when the test holds for this actor |
| `func_150790C4` | `actor_script_jump_if_value` | starts a script when the test holds for this actor |
| `func_1507911C` | `actor_script_skip_if_coordinate_below` | skips commands when x or y of an actor is below the value |
| `func_15079228` | `actor_script_take_hit_from_zone` | actor_take_hit in the direction away from its zone |
| `func_150792E0` | `actor_script_set_script_key` | writes scriptKey |
| `func_15079570` | `actor_script_jump_at_target` | sets the y_velocity of a jump that lands on the target |
| `func_15079880` | `actor_script_begin_move_at_player_speed` | begin_move with the speed of actor 0 plus an offset, within limits |
| `func_1507A164` | `actor_script_match_player_speed` | sets stickSpeed to the speed of actor 0 plus an offset, within limits |
| `func_15079928` | `actor_script_set_expression` | sets a timed expression |
| `func_15079988` | `actor_script_set_default_expression` | actor_set_default_expression with the argument |
| `func_15079A28` | `actor_script_set_fall_action` | writes fallAction and fallActionHeight |
| `func_15079A98` | `actor_script_heading_to_path_start` | heading from an actor to path entry 0 |
| `func_15079B30` | `actor_script_change_value` | sets or steps a counter or another value of an actor |
| `func_15079F24` | `actor_script_set_time_scale` | writes timeScale from a table |
| `func_15079F50` | `actor_script_set_hit_action` | writes hitActionOverride |
| `func_1507A2A4` | `actor_script_chase_random_animation` | a chase with one of several animations |
| `func_1507A3CC` | `actor_script_set_sight_height` | writes sightHeight |
| `func_1507A428` | `actor_script_show_only_parts` | hides every part but those of the mask |
| `func_1507A47C` | `actor_script_show_parts` | clears bits of hiddenParts |
| `func_1507A4D4` | `actor_script_hide_parts` | sets bits of hiddenParts |
| `func_1507A528` | `actor_script_set_path_direction` | sets or reverses the step added to pathPointIndex |
| `func_1507A620` | `actor_script_skip_by_heading` | skips commands by the heading to the target or targetAngle |
| `func_1507A6FC` | `actor_script_get_pad_buttons` | buttons of a controller |
| `func_1507A71C` | `actor_script_skip_if_buttons` | skips commands while the buttons are held |
| `func_1507A774` | `actor_script_skip_if_level` | skips commands in the given level |
| `func_1507A7C0` | `actor_script_set_disable_run` | writes disable_run |
| `func_1507A7DC` | `actor_script_remove_attachment_set` | actor_remove_attachment_set with the argument |
| `func_1507A838` | `actor_script_skip_if_health` | skips commands when health is the value |
| `func_1507A878` | `actor_script_shake_camera` | camera_shake with the arguments |
| `func_1507A8A8` | `actor_script_skip_if_player_attached` | skips commands when actor 0 is attached to another actor, or in multiplayer |
| `func_1507A8EC` | `actor_script_skip_by_target_id` | skips commands by the model id of the target |
| `func_1507A984` | `actor_script_attach_to_actor` | attaches the actor to a joint of another one, or detaches it |
| `func_1507AA48` | `actor_script_set_angles` | sets targetAngle, moveAngle or facingAngle in one of nine ways |
| `func_1507ACB0` | `actor_script_set_path_range` | writes firstPathPoint and pathPointLimit |
| `func_1507ACE0` | `actor_script_set_turn_step` | writes both bytes of both turn steps |
| `func_1507ADE0` | `actor_script_set_face_turn_time` | sets the turn step that reaches targetAngle in the given time |
| `func_1507AD30` | `actor_script_set_drop_script` | writes dropScriptKey and dropHeight |
| `func_1507AD60` | `actor_script_set_zone_set` | writes zoneSetId |
| `func_1507AD7C` | `actor_script_add_movement_control` | sets bits of movementControl |
| `func_1507ADAC` | `actor_script_clear_movement_control` | clears bits of movementControl |
| `func_1507AE94` | `actor_script_set_hit_size` | writes hitRadius and hitHalfHeight |
| `func_1507AF3C` | `actor_script_set_hit_center` | writes hitCenterY |
| `func_1507AF98` | `actor_script_set_hit_offset` | writes hitSideOffset and hitForwardOffset |
| `func_1507B040` | `actor_script_face_facing_angle` | copies facingAngle to moveAngle |
| `func_1507B058` | `actor_script_control_child` | fades the first child or starts a script on it |
| `func_1507B15C` | `actor_script_set_disable_jump` | writes disable_jump |
| `func_1507B178` | `actor_script_set_collision_size` | writes collisionCenterY, collisionHalfHeight or collisionRadius |
| `func_1507B578` | `actor_script_start_attack_move` | writes attackMoveIndexPlusOne and its time |
| `func_1507B5C4` | `actor_script_skip_by_available_action` | skips commands by availableAction |
| `func_1507B630` | `actor_script_press_b` | presses button 0x4000 once the actor stands and may run |
| `func_1507B6E0` | `actor_script_wait_until_ready` | repeats itself until the actor stands and may run |
| `func_1507B734` | `actor_script_press_buttons` | writes the pressed or held buttons and their time |
| `func_1507B7BC` | `actor_script_zigzag` | a path move whose heading swings to both sides |
| `func_1507B7E8` | `actor_script_skip_by_target_down` | skips commands by whether the target is stunned or out |
| `func_1507B884` | `actor_script_run_callback` | calls the entry of D_80086150 the argument names |
| `func_1507B8F4` | `actor_script_skip_if_computer_player` | skips commands in multiplayer for a computer player |
| `func_1507B958` | `actor_script_set_float_weight` | writes floatWeight |
| `func_1507BAF8` | `actor_script_set_impact_sound` | writes impactSound |
| `func_1507B974` | `actor_script_skip_by_path_point_value` | skips commands by the value stored with a path point |

## Animation events

`actor_run_animation_events` sets `gActorEventParameter` from the event record and
calls the handler of its number in `gActorEventCallbacks`.

| Was | Name | Why |
| --- | --- | --- |
| `D_800863FC` | `gActorEventCallbacks` | handlers of the animation events, called with gActorEventParameter set |
| `func_1506E46C` | `actor_event_resolve_sound` | turns the parameter into a sound id: busy check, actor sound table, chance and variant |
| `func_1506BA4C` | `actor_event_play_channel2` | plays the parameter on the actor's second sound channel, or stops the channel for 0 |
| `func_1506BAD8` | `actor_event_play_channel1` | plays the parameter on the actor's first sound channel, or stops it for 0 |
| `func_1506BBA8` | `actor_event_play_channel2_quiet` | the same channel at half the volume |
| `func_1506BC24` | `actor_event_play_channel1_quiet` | the same channel at half the volume |
| `func_1506B100` | `actor_event_play_animation` | plays an animation on gActorCurrent |
| `func_1506B14C` | `actor_event_next_animation` | plays the animation after the current one |
| `func_1506BCA0` | `actor_event_set_y_velocity` | writes y_velocity |
| `func_1506BE2C` | `actor_event_set_gravity` | writes gravity |
| `func_1506BE54` | `actor_event_set_gravity_tenths` | writes gravity from tenths |
| `func_1506BEC0` | `actor_event_set_disable_run` | writes disable_run |
| `func_1506C418` | `actor_event_stop_sound` | stops the first sound channel of the actor |
| `func_1506C43C` | `actor_event_stop_sound_channel2` | stops the second sound channel of the actor |
| `func_1506D584` | `actor_event_set_expression` | sets a timed expression from the parameter |
| `func_1506DA78` | `actor_event_set_immune` | writes immune |
| `func_1506DB5C` | `actor_event_set_xz_velocity` | writes xz_velocity |
| `func_1506DB84` | `actor_event_set_hit_rule_set` | writes hitRuleSet |
| `func_1506DBA0` | `actor_event_set_turn_steps` | writes the turn steps |
| `func_1506DCDC` | `actor_event_set_health` | writes health |
| `func_1506DD00` | `actor_event_add_no_shove_flags` | sets bits of noShoveFlags |
| `func_1506DD44` | `actor_event_clear_no_shove_flags` | clears bits of noShoveFlags |
| `func_1506EA98` | `actor_event_throw_carried` | throws the carried actor |
| `func_1506EBC0` | `actor_event_drop_carried` | drops the carried actor |
| `func_1506EC50` | `actor_event_loop_in_air` | repeats the animation while the actor is in the air |
| `func_1506ECF0` | `actor_event_set_hop_velocity` | writes hopVelocity |
| `func_1506EDAC` | `actor_event_set_movement_control` | writes movementControl |
| `func_1506EDF0` | `actor_event_add_movement_control` | sets bits of movementControl |
| `func_1506EDC8` | `actor_event_clear_movement_control` | clears bits of movementControl |
| `func_1506EE14` | `actor_event_add_task_attributes` | sets bits of taskAttributes |
| `func_1506EE38` | `actor_event_clear_task_attributes` | clears bits of taskAttributes |
| `func_1506EED8` | `actor_event_set_wall_script` | writes wallScriptKey |
| `func_1506EF5C` | `actor_event_set_tile_offset` | sets tileMotion 5 and one pair of look offsets |
| `func_1506EFB4` | `actor_event_stop_tile_motion` | clears the time left of the tile motion |
| `func_15071E20` | `actor_event_set_acceleration` | writes acceleration |
| `func_15071E3C` | `actor_event_set_deceleration` | writes deceleration |
| `func_15071E58` | `actor_event_play_animation_from` | plays an animation from the start time in the low byte |
| `func_15071F80` | `actor_event_skip_in_cutscene` | adds one to specialCounter while a cutscene runs |
| `func_15071D38` | `actor_event_run_callback` | calls the entry of D_80086150 the parameter names |
| `func_15071D78` | `actor_event_run_callback_on_child` | the same with the first child as gActorCurrent |
| `func_150722F0` | `actor_event_fade_child` | fades the first child |
| `func_150727AC` | `actor_event_set_animation_speed` | writes the animation speed in tenths |
| `func_150727F0` | `actor_event_set_children_script` | starts a script on every attached actor |
| `func_15072DD8` | `actor_event_add_attachment_set` | adds an attachment set |
| `func_15072E38` | `actor_event_remove_attachment_set` | removes an attachment set |
| `func_150721A4` | `actor_event_fade` | starts a fade of the actor |
| `func_15072EF4` | `actor_event_set_stunned` | writes stunned |
| `func_15073054` | `actor_event_set_sight_delay` | writes sightDelay |
| `func_1507233C` | `actor_event_show_only_parts` | hides every part but those of the mask |
| `func_15072360` | `actor_event_show_parts` | clears bits of hiddenParts |
| `func_15072388` | `actor_event_hide_parts` | sets bits of hiddenParts |
| `func_15073078` | `actor_event_shake_camera` | camera_shake with the parameter as strength |
| `func_150739A4` | `actor_event_set_loop_time` | writes animationLoopTicks |
| `func_150739C0` | `actor_event_loop_for_time` | jumps back in the animation until animationLoopTicks runs out |
| `func_15073A28` | `actor_event_set_stick_speed` | writes stickSpeed |
| `func_15073CF4` | `actor_event_set_collision_radius` | actor_set_collision_radius with the parameter |
| `func_15073D34` | `actor_event_set_collision_half_height` | actor_set_collision_half_height with the parameter |
| `func_15073F5C` | `actor_event_set_bounce_factor` | writes bounceFactor |
| `func_150747E4` | `actor_event_set_parent_script` | starts a script on the actor this one is attached to |
| `func_15074840` | `actor_event_add_attack_count` | adds to attackCount |
| `func_15074870` | `actor_event_set_turn_animation_set` | writes turnAnimationSet |
| `func_1507490C` | `actor_event_set_carried_script` | starts a script on the carried actor |
| `func_15074A44` | `actor_event_set_break_stun` | writes breakStun |
| `func_15074A6C` | `actor_event_skip_if_not_carrying` | adds one to specialCounter when nothing is carried |

## Music

| Was | Name | Why |
| --- | --- | --- |
| `func_8000B1B0` | `music_find_player_record` | returns the record of the tune with this id among the three music players |
| `func_8000B294` | `music_clear_owner` | records that wait for this one now own themselves |
| `func_8000B2F4` | `music_alloc_record` | takes a free entry of gSoundTunes and fills in the defaults of the tune |
| `func_8000B3D4` | `music_queue_record` | puts a tune behind a playing one, or on a free player |
| `func_8000B548` | `music_get_playing_ids` | writes the ids of up to three tunes that have a player and returns their number |
| `func_8000B8B8` | `music_update_molehole` | update of tune 0x13: in the level outside the molehole gMusicCueValue sets the volume of a channel |
| `func_8000BC28` | `music_update_texture_swings` | update of tune 25: passes the volume of two channels to texture_swings_set_target |
| `func_8000BCBC` | `music_update_harbour` | update of tune 33: channel volumes follow the distance and height of the camera in LEVEL_W2_HARBOUR |
| `func_8000BF60` | `music_update_frontend` | update of tune 0x22: volume and pan of channel groups from three points of LEVEL_FRONTEND |
| `func_8000C530` | `music_update_cue_channels` | plays one of three cue channels with the volume and pan of gMusicCueDetail |
| `func_8000C7E8` | `music_update_rock_solid` | update of tune 0x3E: volume by distance outside, and the change to tune 0x3D inside LEVEL_W1_ROCK_SOLID |
| `func_8000CA18` | `music_update_u_bend` | update of tune 0x54: volume by the distance to a point of LEVEL_W1_U_BEND |
| `func_8000CAE4` | `music_update_bronto_throat` | update of tune 0x58: sound filter and channels for LEVEL_W1_BRONTO_THROAT |
| `func_8000CBF0` | `music_fade_players` | sets fade target and rate for the players in a mask |
| `func_8000CC54` | `music_apply_volume` | multiplies the four volumes of a record and sends the result to its sequence player |
| `func_8000CD40` | `music_step_value` | moves a value to its target by a rate times gFrameTicks |
| `func_8000CDA0` | `music_sync_reached` | tells if the beats that a change waits for have come |
| `func_8000CEAC` | `music_update_beats` | reads the beat messages of a player and updates the beat states and levels |
| `func_8000D2F8` | `music_update_player` | update of one music player: jumps, tune changes, fades and the update function of the tune |
| `func_8000D758` | `music_update` | update of the three players each frame; lowers tunes under a jingle or a voice |
| `func_8000DEC4` | `music_release_stopped` | frees the records of tunes that have stopped |
| `func_8000E054` | `music_pause_tune` | pauses or resumes one tune |
| `func_8000E0F8` | `music_has_no_successor` | 1 if the tune plays and nothing is queued behind it |
| `func_8000E17C` | `music_stop_for_skip` | stops the tunes of kinds 1 and 3 when a cutscene is skipped |
| `func_8000E40C` | `music_set_target_volume` | sets the volume that a tune moves to, 0 to 0x7FFF |
| `func_8000E588` | `music_set_channels_percent` | sets the volume of the channels in a mask in percent |
| `func_8000E654` | `music_jump_to_marker` | goes to a marker of the sequence now, or at the next sync point |
| `func_8000E8F0` | `music_get_sync_flags` | sync flags of the player of a tune |
| `func_8000E934` | `music_reset` | stops the three players and clears all records |
| `func_8000EA94` | `music_play_sound_option` | starts one of tunes 0x51 to 0x53 for the sound option; menu_update_options calls it |
| `D_8002B074` | `gMusicTuneInfo` | volume, flags, update function and marker count of each of the 150 tunes |
| `D_8002B9D4` | `gMusicBeatModes` | what each beat bit does |
| `D_8002B9F4` | `gMusicBeatMasks` | beat bits that each kind of message sets |
| `D_800418AC` | `gMusicSyncFlags` | beats that came in this frame, for each player |
| `D_80041970` | `gMusicBeatStates` | on or off state of each beat bit |
| `D_800418B0` | `gMusicBeatLevels` | level of each beat bit, 0x8000 at the beat and falling; animations follow it |
| `D_800417C0` | `gMusicBeatSteps` | fall of each beat level in a tick |
| `D_80041890` | `gMusicBeatTime` | time of the last beat |
| `D_800418A0` | `gMusicBeatInterval` | time between the last two beats |
| `D_800419A0` | `gMusicBeatPlayer` | player that sent the last beat |
| `D_80041E58` | `gMusicBeatQueues` | message queues that the three sequence players send beats to |
| `D_80041EA0` | `gMusicBeatMessages` | messages of these queues |
| `func_8000B830` | `music_update_underwater_volume` | volume 0x3E8 while the camera is under water, else 0x4650 |
| `func_8000C934` | `music_update_underwater` | the under-water tune at full volume while the camera is under water, else lower |
| `func_15000000` | `music_init` | message queues of the three sequence players, then music_reset |
| `func_150000B0` | `music_start_level` | starts the tunes of the scene header, or keeps those that play |

## Sound, sequences and audio memory

| Was | Name | Why |
| --- | --- | --- |
| `func_8000EBC4` | `sound_callback_fade_out` | sound callback: waits, then lowers the volume to 0 |
| `func_8000EC24` | `sound_callback_play_delayed` | sound callback: plays the sound once the delay is over |
| `func_8000ECCC` | `sound_callback_play_at_actor` | sound callback: sound_play_at_actor after the delay |
| `func_8000EDA0` | `sound_callback_play_at_actor_overlap` | sound callback: sound_play_at_actor_overlap after the delay |
| `func_8000EE70` | `sound_callback_follow_actor` | sound callback: moves the sound with its actor and ends it when the actor goes |
| `func_8000EF40` | `sound_callback_stop_when_silent` | sound callback: stops the voice while the sound is out of range |
| `func_8000F1A8` | `sound_reset` | clears the dynamic sounds and the 16 sound handles |
| `func_8000F248` | `sound_init_level` | sound state and volume for a level; level_load calls it |
| `func_8000F4D8` | `sound_id_is_playing` | searches the 16 handles for a sound id that plays |
| `func_8000F9D4` | `sound_update_pan` | sets the pan of a playing sound from a position, not its volume |
| `func_80010720` | `sound_play_at_actor_overlap_delayed` | sound_play_at_actor_overlap, after a delay if there is one |
| `func_80010AA8` | `sound_stop_actor_sounds` | stops the two sounds of an actor; actor_remove calls it |
| `func_80010FFC` | `sound_start_at_actor` | starts a sound at an actor with a range that grows with the size of its model |
| `func_8001123C` | `sound_stop_later` | queues the stop of a sound, or stops it if the queue is full |
| `func_800112BC` | `sound_queue_stop` | adds a handle to the stop queue with a delay in updates |
| `func_80011310` | `sound_update_stop_queue` | stops the sounds whose delay is over |
| `func_8001147C` | `sound_get_id` | sound id of a handle, or -1 |
| `func_800114D0` | `sound_get_listener_volume_and_pan` | volume and pan of a point for the nearest listener |
| `func_80011624` | `sound_update_dynamic_sounds` | position, volume, pan and callback of each dynamic sound |
| `func_80011EB8` | `sound_pick_surface_sound` | chooses a sound from a table by surface and variant |
| `D_8002C240` | `gSoundSurfaceSounds` | first sound and number of variants for 20 surfaces |
| `D_80041F10` | `gSoundStopQueue` | handles that wait to be stopped |
| `D_80041F50` | `gSoundStopQueueCount` | entries in this queue |
| `func_80011FA0` | `sound_set_filter` | chooses the sound filter of this frame |
| `func_80011FB0` | `sound_set_cutscene_filter` | filter that a cutscene event sets; it goes before the others |
| `func_80011FDC` | `sound_set_actor_filter` | filter that an animation event of an actor sets |
| `func_80011FEC` | `sound_reset_filters` | clears the three filter choices; level_load calls it |
| `func_80012020` | `sound_update_filter` | moves gain and frequency of the filter to the chosen one and sends them to the sequence players |
| `D_80042770` | `gSoundFilter` | filter for this frame |
| `D_80042774` | `gSoundFilterCutscene` | filter of the cutscene |
| `D_80042778` | `gSoundFilterActor` | filter of an actor |
| `func_8000A420` | `sound_get_attenuation` | volume and pan from the distance and direction to one listener |
| `func_8000A750` | `sound_get_path_attenuation` | the same for the nearest point on a path of the level |
| `func_8000B060` | `sound_get_direction_pan` | pan from a direction on the ground; bit 7 is set behind the listener |
| `func_80008570` | `sequence_set_message_queue` | queue that gets the messages of a sequence player |
| `func_800085F8` | `sequence_disable_channel` | sends controller 0xFC with 0 to a channel |
| `func_8000862C` | `sequence_enable_channel` | sets the channel in the mask of the player and sends controller 0xFC with 0xFF |
| `func_800088F0` | `sequence_set_channels_enabled` | turns the channels in a mask on or off |
| `func_800086FC` | `sequence_set_channel_behind` | sends bit 7 of the pan, which is set for a source behind the listener |
| `func_80008A4C` | `sequence_get_channel_fade_volume` | reads the fade volume of a channel |
| `func_80008B2C` | `sequence_get_tempo` | calls alCSPGetTempo |
| `func_80008B60` | `sequence_set_effect_param` | sends one parameter of an effect section to a player |
| `func_80008F90` | `audio_create_manager` | sample rate, frame size, buffers, synthesizer and thread of the audio manager |
| `func_800093CC` | `audio_stop_thread` | stops the audio thread; the reset thread calls it |
| `func_800097CC` | `audio_dma_read` | returns the buffer that holds these sample data, or starts a read |
| `func_80009980` | `audio_dma_new` | sets the DMA state up and returns audio_dma_read, as the audio library asks for |
| `func_800099BC` | `audio_dma_release_old` | waits for the reads of the frame and frees buffers that no frame used |
| `func_80009B2C` | `audio_bank_release` | lowers the use count of an instrument buffer |
| `func_80009B4C` | `audio_bank_release_now` | the same, and frees the buffer at 0 |
| `func_80009B90` | `audio_bank_retain` | raises the use count |
| `func_80009BE4` | `audio_bank_free` | puts a buffer on the free list and restores the pointer that named it |
| `func_80009CBC` | `audio_bank_fetch` | loads an instrument or its wave data into a buffer |
| `func_80009FFC` | `audio_bank_fetch_new` | sets the buffer lists up and returns audio_bank_fetch |
| `func_8000A03C` | `audio_bank_finish_reads` | takes finished reads off the pending list and makes their pointers absolute |
| `func_8000A348` | `audio_bank_free_unused` | frees every active buffer without a user |
| `D_800406B8` | `gAudioDmaBuffers` | the 52 sample buffers |
| `D_80040AC8` | `gAudioBankBuffers` | the 50 instrument buffers |
| `D_80040F78` | `gAudioDmaState` | used and free lists of the sample buffers |
| `D_800406A0` | `gAudioBankState` | lists of the instrument buffers |
| `D_8002AE48` | `gAudioDmaReadCount` | sample reads started in this frame |
| `D_8002AE50` | `gAudioBankReadCount` | instrument reads that are not finished |
| `D_80041298` | `gAudioDmaQueue` | queue of the finished sample reads |
| `D_800416F0` | `gAudioBankQueue` | queue of the finished instrument reads |
| `D_8003E3A0` | `gAudioThread` | thread of the audio manager |
| `func_80012588` | `voice_init` | sets up the voice stream player and the queue of its text |
| `func_80012560` | `voice_queue_text` | callback of the voice stream: puts its text in the queue |
| `func_800126E8` | `voice_read_text` | takes one text from this queue |
| `func_800125CC` | `voice_stop_for_level` | stops or fades a voice at a level change |
| `func_80012718` | `voice_play_at_actor` | voice_play with volume and pan from the position of an actor |
| `func_8000EFB4` | `sound_callback_follow_actor_animation` | keeps the sound at the actor while it plays one of the listed animations |

## Memory, ROM, threads and assets

| Was | Name | Why |
| --- | --- | --- |
| `func_15043A00` | `ring_buffer_init` | sets the data, size and both positions of a ring buffer |
| `func_15043BB8` | `ring_buffer_write` | adds a record with its length in front; 1 if it does not fit |
| `func_15043CA4` | `ring_buffer_read` | takes the next record and returns its length |
| `func_80003930` | `memory_set_limits` | end of the heap and of the buffers above it, by the size of the memory |
| `D_80038080` | `gMemoryExpanded` | 0 for 4 MB; the 8 MB addresses and the larger tables depend on it |
| `func_800039C0` | `video_init` | screen size, depth buffer, video mode and the first frame buffer |
| `func_8000440C` | `memory_find_largest_block` | finds the largest free block of the heap |
| `D_800380B0` | `gHeapLargestBlock` | largest free block |
| `D_8002AC30` | `gHeapLargestSize` | its size |
| `func_80004470` | `rom_init` | PI manager and the queues of the ROM reads |
| `func_80004674` | `rom_wait_reads` | waits for all reads that rom_read started without waiting |
| `func_800046E4` | `rom_read_chunked` | reads in parts of 0x14000 bytes and waits for each |
| `func_8000480C` | `rom_read_direct` | reads a short block through the PI registers, without the manager |
| `D_8003A571` | `gRomPendingReads` | reads that are not finished |
| `D_800388C8` | `gRomReadQueue` | queue of these reads |
| `func_800049E0` | `scheduler_thread` | thread that starts the audio and graphics tasks at each retrace |
| `func_80004FE0` | `scheduler_try_finish_graphics_task` | finishes the graphics task, or waits for the next retrace |
| `func_80005218` | `reset_init` | queue and thread for the reset button |
| `func_800052A0` | `reset_thread` | waits for the reset button, then stops the threads, the screen and the rumble motors |
| `func_800010F8` | `idle_thread` | starts the main thread and then waits at priority 0 |
| `func_80001194` | `main_thread` | memory, frame buffers, video and code of the game, then the game itself |
| `func_80005948` | `motor_make_data` | _MakeMotorData of the SDK's src/io/motor.c with our reply type: fills the block that writes to the pak |
| `func_150061B0` | `serial_init` | queue of the serial interface and the four pads |
| `func_150034B4` | `flat_assets_reset` | marks every flat asset as not loaded |
| `func_15003570` | `flat_assets_read_sizes` | reads the first four bytes of each flat asset, its unpacked size, at the start |
| `D_800B87A0` | `gFlatAssetUnpackedSizes` | unpacked size of each flat asset |
| `D_800BC448` | `gFlatAssetUsers` | users of each flat asset and the flag 0x40 |
| `func_1501CC3C` | `microcode_load` | reads the two microcodes the scene header asks for, unless they are loaded |

## Checked in the running game

The recompiled game played 16 scripted cases without a window: the seven local
matches, eight story parts and the pause menu. It logged the renamed globals that
fit in the log after every frame, and every call with its caller. 342 of the 474
functions ran. Frame numbers count from the start of a case.

| Names | What happened |
| --- | --- |
| `collision_build_trees`, `zones_load`, `placed_objects_load`, `path_nodes_load`, `sky_init_level`, `music_start_level`, `sound_init_level` | once for each level load |
| `gCollisionLayerCounts`, `gCollisionTreeNodeCount`, `gCollisionTreeLeafCount`, `gLevelVertexCounts`, `gLevelModelCount`, `gPlacedObjectLevelCount` | race: all change together at the level loads, at 11, 13, 2618 and 3563; the return to the front end at 3563 gives the values of 13 again |
| `gActorMatrixCount`, `gActorMatricesUsed` | race: 465 matrices in the front end and 400 in the level; the used count stays below that and changes with the actors on screen |
| `actor_matrices_begin_frame`, `actor_matrices_to_fixed`, `music_update`, `sound_update_filter` | once for each frame |
| `level_update_scenery` | once for each frame, but not in the 648 paused frames of the pause menu case nor in 52 frames of Sloprano |
| `gActorReflectionCount`, `actor_reflection_queue`, `zones_queue_reflections` | all cases: the front end queues one reflection at 14 |
| `gWipesActive` | race: 1 for a player at 2950, 2954, 3175, 3313 and 3420; it is 0 again 87 frames later except for the last one, which the level load ends; the wipe also runs at the deaths in Count Batula (11269) and Mr Barrel (10501) |
| `gPlayersOutAlpha`, `player_out_draw` | race: when the first player is out at 3507 the alpha rises by 4 a frame |
| `gVertexEffectCount`, `vertex_effects_update` | Raptor Food: 2 from 15026 to 15155, which are the frames in LEVEL_W1_U_BEND |
| `music_update_u_bend`, `music_update_underwater` | Raptor Food: the first from 14963 to 15157, the second from 15026 to 15189 |
| `gSoundStopQueueCount`, `sound_stop_later`, `sound_queue_stop` | Bats Tower: a stop queued with a delay of 1 update at 4661 is gone at 4664; the same again at 7393 |
| `gMotionTrails`, `motion_trails_update` | Bats Tower: a trail of the first list from 1826 to 1849 |
| `gMusicBeatPlayer` | Mr Barrel: changes between players 0 and 1 from 1130 to 1544 |
| `actor_script_run` | calls the script commands; a few commands also call another one |
| `actor_run_animation_events` | calls the event handlers; the ones that play sounds, start animations or drop an actor also have other callers |

These values stayed 0, so the runs say nothing about their names:
`gScreenFlashTimer`, `gSoundFilter`, `gSoundFilterActor`, `gSoundFilterCutscene`,
`gTriggerVolumes`, `gPlayersOutFading`, `gViewFlashAlphas`, `gViewFlashTimers` and
`gWhiteOverlayAlpha`.

These 17 functions belong to the start of the game, which is over before the log
begins: `audio_create_manager`, `flat_assets_read_sizes`, `game_clear_bss`,
`game_main`, `idle_thread`, `main_thread`, `memory_set_limits`, `music_init`,
`reset_init`, `reset_thread`, `ring_buffer_init`, `rom_init`,
`scheduler_thread`, `sequence_set_message_queue`, `serial_init`, `video_init`,
`voice_init`.

These 115 functions never ran in the cases, so their names rest on the code
alone: `actor_detach_parts`, `actor_event_fade`, `actor_event_fade_child`,
`actor_event_loop_for_time`, `actor_event_next_animation`,
`actor_event_play_animation_from`, `actor_event_run_callback_on_child`,
`actor_event_set_acceleration`, `actor_event_set_animation_speed`,
`actor_event_set_carried_script`, `actor_event_set_collision_half_height`,
`actor_event_set_deceleration`, `actor_event_set_disable_run`,
`actor_event_set_gravity_tenths`, `actor_event_set_health`,
`actor_event_set_hop_velocity`, `actor_event_set_immune`,
`actor_event_set_loop_time`, `actor_event_set_movement_control`,
`actor_event_set_parent_script`, `actor_event_set_stunned`,
`actor_event_set_wall_script`, `actor_event_shake_camera`,
`actor_event_show_only_parts`, `actor_event_skip_if_not_carrying`,
`actor_find_by_interaction_state`, `actor_get_first_child`,
`actor_play_current_voice`, `actor_script_add_task_attributes`,
`actor_script_begin_move_at_player_speed`,
`actor_script_chase_random_animation`, `actor_script_clear_task_attributes`,
`actor_script_control_child`, `actor_script_copy_target_animation_time`,
`actor_script_detach_part_set`, `actor_script_detach_parts`,
`actor_script_face_facing_angle`, `actor_script_face_target_angle`,
`actor_script_fade_out`, `actor_script_find_target`,
`actor_script_get_pad_buttons`, `actor_script_go_to_actor_id`,
`actor_script_go_to_target`, `actor_script_hop_randomly`,
`actor_script_intercept`, `actor_script_jump_if_player_value`,
`actor_script_jump_if_value`, `actor_script_jump_to_path_point`,
`actor_script_match_player_speed`, `actor_script_orbit_target`,
`actor_script_play_sound_on_channel`, `actor_script_play_sound_with_volume`,
`actor_script_press_b`, `actor_script_press_buttons`, `actor_script_remove`,
`actor_script_remove_attachment_set`, `actor_script_restore_target`,
`actor_script_seek_actor`, `actor_script_set_draw_type`,
`actor_script_set_fall_action`, `actor_script_set_float_weight`,
`actor_script_set_found_actor_script`, `actor_script_set_hit_action`,
`actor_script_set_hit_player_script`, `actor_script_set_hit_rule_set`,
`actor_script_set_hop`, `actor_script_set_impact_sound`,
`actor_script_set_interaction_state`, `actor_script_set_landed_on_script`,
`actor_script_set_near_range`, `actor_script_set_path_point_coordinate`,
`actor_script_set_path_point_from_target`, `actor_script_set_root_offset`,
`actor_script_set_script_by_id`, `actor_script_set_script_key`,
`actor_script_set_sharp_turn_script`, `actor_script_set_sight_height`,
`actor_script_shake_camera`, `actor_script_show_only_parts`,
`actor_script_skip_by_available_action`, `actor_script_skip_by_path_point`,
`actor_script_skip_by_target_animation_time`, `actor_script_skip_by_unique_id`,
`actor_script_skip_if_any_near`, `actor_script_skip_if_buttons`,
`actor_script_skip_if_health`, `actor_script_skip_if_target_gone`,
`actor_script_skip_if_target_slower`, `actor_script_take_hit_from_zone`,
`actor_script_target_actor_id`, `actor_script_target_found_actor`,
`actor_script_target_random_actor`, `actor_script_turn_to_path_point`,
`actor_script_wait_for_ground`, `actor_script_wait_until_ready`,
`audio_stop_thread`, `detached_parts_add`, `motor_make_data`,
`music_pause_tune`, `music_play_sound_option`, `music_update_bronto_throat`,
`music_update_harbour`, `music_update_rock_solid`, `rom_read_chunked`,
`rom_read_direct`, `scheduler_try_finish_graphics_task`,
`sequence_enable_channel`, `sequence_get_tempo`,
`sound_callback_play_at_actor_overlap`, `sound_get_direction_pan`,
`sound_id_is_playing`, `sound_play_at_actor_overlap_delayed`,
`sound_update_pan`, `views_set_layouts`, `voice_play_at_actor`.
