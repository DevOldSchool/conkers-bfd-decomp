# Names of effects and the helpers they use

[Names and their evidence](README.md) · [Actor and script names](actor_script_names.md) · [Game flow names](game_flow_names.md)

These 574 names, 448 functions and 126 globals, come from what the code does.
They follow our conventions and wait for the maintainer's review. Each reason was
read in the C. The [recompiled game](#checked-in-the-running-game) then showed
which of the functions run and who calls them.

## Quads and beams

`gEffectTypes` has one record for each effect type. "Destroy callback" and
"release callback" are its last two function fields. `effect_destroy` calls the
first, which ends in `effect_free_later`; the second ends in `effect_free`.
Many types keep tables of their own, indexed by the callback set of the effect.

| Was | Name | Why |
| --- | --- | --- |
| `func_1513C060` | `quad_effect_update` | update of the two quad types (0x1B, 0x4A) in gEffectTypes |
| `func_1513C350` | `quad_effect_create` | makes a 0x1B, 0x61 or 0x4A effect from the quad parameters; every other quad creator calls it |
| `func_1513C4EC` | `quad_effect_create_flat_with_lights` | the flat quad creator that also attaches light storage |
| `func_1513C5B0` | `quad_effect_create_flat` | quad_effect_create, then level vertices around the position |
| `func_1513C650` | `quad_effect_create_on_triangle_with_lights` | the on-triangle creator that also attaches light storage |
| `func_1513C73C` | `quad_effect_create_on_triangle` | quad_effect_create, then vertices laid on the ground triangle passed in |
| `func_1513C8D4` | `quad_effect_free_later` | the one entry of the quad free-later table; releases the lights and calls effect_free_later |
| `func_1513C900` | `quad_effect_free` | the one entry of the quad free table; releases the lights and calls effect_free |
| `func_1513C92C` | `quad_effect_release_lights` | frees the light storage of a quad effect; called by its two free functions |
| `func_1513C9B0` | `quad_effect_call_free_later` | destroy callback of the quad types; calls the free-later table by callbackSet |
| `func_1513C9FC` | `quad_effect_call_free` | release callback of the quad types; calls the free table by callbackSet |
| `func_1513CBF0` | `quad_effect_draw` | draw callback of the quad types |
| `func_1513CF9C` | `quad_effect_call_event` | event callback of the quad types; calls the event table by callbackSet |
| `func_1513CB58` | `beam_effect_call_free_later` | destroy callback of the beam types; calls the free-later table by callbackSet |
| `func_1513CBA4` | `beam_effect_call_free` | release callback of the beam types; calls the free table by callbackSet |
| `func_1513CFE4` | `beam_effect_update` | update of the beam types (0x1C, 0x49, 0x56) in gEffectTypes |
| `func_1513D594` | `beam_effect_create_on_ground_with_lights` | the on-ground creator that also attaches light storage |
| `func_1513D668` | `beam_effect_create_on_ground` | makes a beam effect whose two axis vectors lie on a ground triangle |
| `func_1513DB00` | `beam_effect_draw` | draw callback of the beam types |
| `func_1513DF9C` | `beam_effect_call_event` | event callback of the beam types; calls the event table by callbackSet |
| `func_1513E084` | `beam_effect_follow_owner_event` | beam event entry: event 0 destroys the beam of the actor, event 0x2D moves it to the other actor |
| `func_1513E13C` | `quad_effect_set_flat_vertices` | writes four vertices at one height, turned by an angle |
| `func_1513E2AC` | `quad_effect_set_triangle_vertices` | writes four vertices on the plane of a triangle |
| `func_1513E6E8` | `beam_effect_update_motion` | beam update entry 1: velocity, gravity and size growth |
| `func_1513F4B0` | `beam_effect_build_axis_vertices_from_data` | beam vertex entry: passes the two axis vectors stored after the effect to the axis vertex builder |
| `func_1513F680` | `beam_effect_set_callbacks` | stores the two update, the expired and the vertex callback indices of a beam |
| `func_1513F6C0` | `quad_effect_set_callbacks` | stores the update and expired callback indices of a quad |
| `func_1513F6E8` | `beam_effect_grow` | beam update entry: adds the growth rates to width and height |
| `func_1513F728` | `beam_effect_move_with_gravity` | beam update entry: damping, gravity and a lowest fall speed |
| `func_1513FAB4` | `beam_effect_build_ribbon_vertices` | vertices of a ribbon between two points, turned to the camera |
| `func_1513FFF4` | `quad_set_texture_coordinates` | writes s and t of four vertices from the texture size and two mirror flags |
| `func_151400D0` | `quad_set_vertex_colors` | writes one color and alpha into four vertices |
| `func_151403A8` | `beam_effect_send_event` | sends an event to the beam types listed in gBeamEffectTypes |
| `func_151403DC` | `quad_effect_send_event` | sends an event to the quad types listed in gQuadEffectTypes |
| `func_15140410` | `beam_effect_build_axis_vertices` | four vertices around the position from two axis vectors, width and height |
| `func_151406AC` | `effect_list_sort_by_texture` | pre-draw callback of two beam types; reorders the list by texture number |
| `D_80089C70` | `gQuadEffectUpdateCallbacks` | called by quad_effect_update by the quad's update index |
| `D_80089CA8` | `gQuadEffectExpiredCallbacks` | called by quad_effect_update when the timer ends |
| `D_80089CB8` | `gBeamEffectUpdateCallbacks` | called by beam_effect_update by the first update index |
| `D_80089D60` | `gBeamEffectUpdateCallbacks2` | called by beam_effect_update by the second update index |
| `D_80089E10` | `gBeamEffectExpiredCallbacks` | called by beam_effect_update when the timer ends |
| `D_80089E1C` | `gBeamEffectVertexCallbacks` | called by beam_effect_draw to write the vertices |
| `D_80089EB8` | `gQuadEffectStartList` | start display list of the quad and beam types in gEffectTypes |
| `D_80089ED8` | `gQuadEffectEndList` | end display list of the quad and beam types in gEffectTypes |
| `D_80089EE8` | `gQuadEffectFreeLaterCallbacks` | called by quad_effect_call_free_later by callbackSet |
| `D_80089EF0` | `gQuadEffectFreeCallbacks` | called by quad_effect_call_free by callbackSet |
| `D_80089EF8` | `gBeamEffectFreeLaterCallbacks` | called by beam_effect_call_free_later by callbackSet |
| `D_80089F2C` | `gBeamEffectFreeCallbacks` | called by beam_effect_call_free by callbackSet |
| `D_80089F60` | `gQuadEffectEventCallbacks` | called by quad_effect_call_event by callbackSet |
| `D_80089F64` | `gBeamEffectEventCallbacks` | called by beam_effect_call_event by callbackSet |
| `D_800A5168` | `gBeamEffectTypes` | the four beam type numbers: 28, 73, 86, 98 |
| `D_800A5178` | `gQuadEffectTypes` | the three quad type numbers: 27, 97, 74 |

## Flare beams

| Was | Name | Why |
| --- | --- | --- |
| `func_151407D0` | `flare_beam_effect_create` | makes a FlareBeamEffect (beam callback set 3) with the flare fields after the beam |
| `func_151408A4` | `flare_beam_build_vertices` | vertex callback of flare beams |
| `func_151411A4` | `flare_beam_free_later` | common entry of the flare beam free-later table |
| `func_151411C4` | `flare_beam_free` | common entry of the flare beam free table |
| `func_151411E4` | `flare_beam_call_free_later` | beam free-later entry 3: counts the flare down and calls the flare table |
| `func_15141250` | `flare_beam_call_free` | beam free entry 3: counts the flare down and calls the flare table |
| `func_151412BC` | `flare_beams_sample_depth` | reads the depth buffer at the screen position of every flare beam |
| `func_1514143C` | `flare_beam_update_linked_position` | second update entry: copies the beam position to the position it is linked to |
| `func_15141478` | `flare_beam_flicker_size` | second update entry: random change of the size |
| `func_15141564` | `flare_beam_pulse_size` | second update entry: sine change of the size |
| `func_151415D4` | `flare_beam_cycle_size` | second update entry: holds, raises, holds and lowers the size in a cycle |
| `func_151416E8` | `flare_beam_call_event` | beam event entry 4: calls the flare event table by the flare's kind |
| `func_151417C4` | `flare_beams_send_event` | sends an event to the flare beams |
| `func_1514182C` | `flare_beam_set_direction` | stores the direction vector and its flag |
| `D_800DC9F0` | `gFlareBeamCount` | raised by the flare creator, lowered by its two free callbacks |
| `D_80089F90` | `gFlareBeamVisibleCallbacks` | called with the view before a flare is drawn; 0 hides it |
| `D_80089F9C` | `gFlareBeamFreeLaterCallbacks` | called by flare_beam_call_free_later |
| `D_80089FE4` | `gFlareBeamFreeCallbacks` | called by flare_beam_call_free |
| `D_8008A02C` | `gFlareBeamEventCallbacks` | called by flare_beam_call_event |

## Trails

| Was | Name | Why |
| --- | --- | --- |
| `func_15147740` | `trail_effect_update` | update of the trail types (0x22, 0x4D) in gEffectTypes |
| `func_151479E0` | `trail_effect_call_free_later` | destroy callback of the trail types; table by callbackSet |
| `func_15147A30` | `trail_effect_call_free` | release callback of the trail types; table by callbackSet |
| `func_15147C4C` | `trail_effect_draw` | draw callback of the trail types |
| `func_15147D1C` | `trail_effect_call_event` | event callback of the trail types; table by callbackSet |
| `func_15147D64` | `trail_effect_send_event` | sends an event to the two trail types of gTrailEffectTypes |
| `D_8008A200` | `gTrailEffectUpdateCallbacks` | called by trail_effect_update by the first update index |
| `D_8008A23C` | `gTrailEffectUpdateCallbacks2` | called by trail_effect_update by the second update index |
| `D_8008A284` | `gTrailEffectUpdateCallbacks3` | called by trail_effect_update by the third update index |
| `D_8008A2A4` | `gTrailEffectDrawCallbacks` | called by trail_effect_draw |
| `D_8008A2F0` | `gTrailEffectFreeLaterCallbacks` | called by trail_effect_call_free_later |
| `D_8008A340` | `gTrailEffectFreeCallbacks` | called by trail_effect_call_free |
| `D_8008A390` | `gTrailEffectEventCallbacks` | called by trail_effect_call_event |
| `D_800A5760` | `gTrailEffectTypes` | the two trail type numbers: 77, 34 |
| `func_15147EB8` | `trail_motion_update` | trail update entry 1 for trails made by trail_effect_create_with_motion |
| `func_1514803C` | `trail_motion_draw` | trail draw entry 1 for the same trails |
| `func_151488C4` | `trail_motion_grow` | motion entry 1: moves the head and adds points until the trail is full |
| `func_15148AF4` | `trail_motion_move` | motion entry 2: moves the head without adding points |
| `func_15148BA4` | `trail_motion_move_and_collide` | motion entry 3: moves the head and tests the path against the level |
| `func_15148DE0` | `trail_motion_shrink` | motion entry 4: removes points from the tail, then ends |
| `func_15148EF8` | `trail_motion_stop_on_hit` | hit callback: selects motion entry 4, so the trail stops and shrinks |
| `func_151490C8` | `trail_motion_fade` | second motion entry: alpha from the time left |
| `func_15149104` | `trail_motion_free` | trail free entry 1, for both tables: frees the points of a motion trail |
| `D_8008A3E0` | `gTrailMotionUpdateCallbacks` | called by trail_motion_update by the first motion index |
| `D_8008A3F8` | `gTrailMotionUpdateCallbacks2` | called by trail_motion_update by the second motion index |
| `D_8008A42C` | `gTrailMotionEndCallbacks` | called by trail_motion_update when the trail ends |
| `D_8008A430` | `gTrailMotionHitCallbacks` | called on a hit with a surface other than type 3 |
| `D_8008A450` | `gTrailMotionWaterHitCallbacks` | called on a hit with surface type 3, which the other hit code treats as water |
| `func_1515C2F0` | `colored_trail_create` | makes a trail effect (callback set 10) whose points carry a color and alpha |
| `func_1515C388` | `colored_trail_update_points` | trail update entry 8: moves the points with their velocity and gravity |
| `func_1515C534` | `colored_trail_update_fade` | second trail update entry 8: lowers alpha and width of each point |
| `func_1515C6F4` | `colored_trail_draw` | trail draw entry 8 |
| `func_1515CF9C` | `colored_trail_grow` | grow entry of the colored trail table |
| `func_1515D030` | `colored_trail_shrink` | shrink entry of the colored trail table |
| `D_8008B084` | `gColoredTrailLengthCallbacks` | the grow and the shrink function, called by colored_trail_update_points |

## Model effects

| Was | Name | Why |
| --- | --- | --- |
| `func_151321D0` | `model_effect_update` | update of the model types (0x19, 0x48) in gEffectTypes |
| `func_151323AC` | `model_effect_call_free_later` | destroy callback of the model types; table by callbackSet |
| `func_151323F8` | `model_effect_call_free` | release callback of the model types; table by callbackSet |
| `func_15132444` | `model_effect_release_resource` | gives back the loaded model; called by the two free functions |
| `func_15132570` | `model_effect_free_later` | common entry of the model free-later table |
| `func_1513259C` | `model_effect_free` | common entry of the model free table |
| `func_151325C8` | `model_effect_release_lights` | frees the light storage of a model effect |
| `func_15132A88` | `model_effect_update_matrix` | second update of the model types; calls the matrix table |
| `func_15132B80` | `model_effect_draw` | draw callback of the model types |
| `func_15132DDC` | `model_effect_move_and_collide` | update entry 1: moves, turns and tests the path against the ground and walls |
| `func_15133588` | `model_effect_call_event` | event callback of the model types; table by callbackSet |
| `func_15133510` | `model_effect_build_scaled_matrix` | matrix entry 0: rotation, position and three more scales |
| `func_15133760` | `model_effect_build_matrix` | matrix entry 2: rotation and position with the two sizes only |
| `func_151337C0` | `model_effect_move` | update entry 8: velocity, gravity and rotation without a ground test |
| `func_15133894` | `model_effect_move_and_test_ground` | update entry 13: moves and calls the ground callback below the ground height |
| `func_151339D4` | `model_effect_bounce` | ground callback 6: turns the velocity at the ground and lowers it |
| `func_15133A50` | `model_effect_stop_on_ground` | ground callback 7: clears the velocity |
| `func_15133A94` | `model_effect_copy_joint_matrix` | matrix entry 5: takes the matrix from a joint of the actor |
| `func_15133B98` | `model_effect_bounce_until_slow` | ground callback 10: bounces and stops below a speed |
| `func_15133C58` | `model_effect_bounce_with_sound` | ground callback 12: model_effect_bounce_until_slow with a random sound |
| `func_15133DE8` | `model_effect_destroy_with_actor_event` | event entry 5: destroys the effect when its actor is removed |
| `func_15133E3C` | `model_effect_send_event` | sends an event to the model types |
| `D_800898B0` | `gModelEffectUpdateCallbacks` | called by model_effect_update by the first update index |
| `D_80089914` | `gModelEffectUpdateCallbacks2` | called by model_effect_update by the second update index |
| `D_80089934` | `gModelEffectGroundCallbacks` | called on a hit with the ground |
| `D_80089974` | `gModelEffectWallCallbacks` | called on a hit with a wall |
| `D_8008997C` | `gModelEffectExpiredCallbacks` | called when the timer ends |
| `D_8008998C` | `gModelEffectMatrixCallbacks` | called by model_effect_update_matrix |
| `D_800899A4` | `gModelEffectDrawCallbacks` | called by model_effect_draw before the model is drawn |
| `D_800899B0` | `gModelEffectFreeLaterCallbacks` | called by model_effect_call_free_later |
| `D_800899D4` | `gModelEffectFreeCallbacks` | called by model_effect_call_free |
| `D_800899F8` | `gModelEffectEventCallbacks` | called by model_effect_call_event |

## Sprite effects

| Was | Name | Why |
| --- | --- | --- |
| `func_151303EC` | `sprite_effect_update` | update of the sprite types (0x2B, 0x47, 0x52) in gEffectTypes |
| `func_15130A9C` | `sprite_effect_draw` | draw callback of the sprite types |
| `func_151316AC` | `sprite_effect_damp_vertical` | update entry: damps the vertical velocity |
| `func_151316DC` | `sprite_effect_damp_horizontal` | update entry: damps the horizontal velocity |
| `func_1513170C` | `sprite_effect_damp` | update entry: damps the horizontal and the vertical velocity |
| `func_1513173C` | `sprite_effect_free_later` | common entry of the sprite free-later table |
| `func_1513175C` | `sprite_effect_free` | common entry of the sprite free table |
| `func_1513177C` | `sprite_effect_call_free_later` | destroy callback of the sprite types; table by callbackSet |
| `func_151317C8` | `sprite_effect_call_free` | release callback of the sprite types; table by callbackSet |
| `func_151318E8` | `vector_damp_vertical` | multiplies y by a factor once per tick |
| `func_15131918` | `vector_damp_horizontal` | multiplies x and z by a factor once per tick |
| `func_151319A4` | `sprite_effect_test_landing` | update entry: calls the landing test |
| `func_15131AFC` | `sprite_effect_damp_and_test_landing` | update entry: [damps all three axes](stuffing_landing_names.md), then tests for landing |
| `func_15131B3C` | `sprite_effect_damp_horizontal_and_test_landing` | update entry: the horizontal damping, then the landing test |
| `func_15131B7C` | `sprite_effect_bounce` | landing entry: turns the vertical velocity and lowers it |
| `func_15131C2C` | `sprite_effect_call_event` | event callback of the sprite types; table by callbackSet |
| `func_15131D4C` | `sprite_effect_send_event` | sends an event to the three sprite types of gSpriteEffectTypes |
| `D_80089760` | `gSpriteEffectUpdateCallbacks` | called by sprite_effect_update |
| `D_80089800` | `gSpriteEffectExpiredCallbacks` | called by sprite_effect_update when the timer ends |
| `D_80089804` | `gSpriteEffectDrawCallbacks` | called by sprite_effect_draw |
| `D_80089814` | `gSpriteEffectFreeLaterCallbacks` | called by sprite_effect_call_free_later |
| `D_80089844` | `gSpriteEffectFreeCallbacks` | called by sprite_effect_call_free |
| `D_80089874` | `gSpriteEffectLandingCallbacks` | called by the landing test |
| `D_80089878` | `gSpriteEffectEventCallbacks` | called by sprite_effect_call_event |
| `D_800A37F0` | `gSpriteEffectTypes` | the three sprite type numbers: 43, 71, 82 |
| `D_800A3860` | `gModelEffectTypes` | the two model type numbers passed by model_effect_send_event |

## Light effects

| Was | Name | Why |
| --- | --- | --- |
| `func_151603FC` | `light_effect_update` | update of the light type (0x35) in gEffectTypes |
| `func_151604A0` | `light_effect_call_event` | event callback of the light type; table by callbackSet |
| `func_1516065C` | `light_effect_swing` | update entry 1: calls light_swing_range |
| `func_15160684` | `light_effect_flicker` | update entry 2: calls light_flicker_range |
| `func_151606A8` | `light_effect_follow_placed_object` | update entry 3: takes the position from a placed object |
| `func_15160B74` | `light_effect_follow_joint` | update entry 5: takes the position from an actor's joint |
| `func_15160CDC` | `light_effect_create_ray` | makes a light with a ray (callback set 17, update entry 6) |
| `func_15160E30` | `light_effect_follow_ray` | update entry 6: casts a ray from the actor's joint and puts the light at the hit point |
| `func_15161714` | `light_effect_detach_and_free_later` | free-later entry 16: takes the light off its actor first |
| `func_15161740` | `light_effect_detach_and_free` | free entry 16: takes the light off its actor first |
| `func_1516176C` | `light_effect_detach_ray_and_free_later` | free-later entry 17: the same for a light with a ray |
| `func_15161798` | `light_effect_detach_ray_and_free` | free entry 17: the same for a light with a ray |
| `func_15161804` | `light_effect_call_free_later` | destroy callback of the light type; table by callbackSet |
| `func_15161860` | `light_effect_call_free` | release callback of the light type; table by callbackSet |
| `func_15161F2C` | `light_effect_follow_actor` | update entry 10: calls light_move_to_actor |
| `func_15162110` | `ambient_light_create_pulse` | makes the callback that moves the ambient light color between two colors |
| `func_151621B8` | `ambient_light_update_pulse` | its update |
| `func_151623F4` | `light_effect_create_color_pulse` | makes a light whose color moves between two colors (update entry 11) |
| `func_15162510` | `light_effect_pulse_color` | update entry 11: the change of color |
| `func_15162740` | `light_effect_create_flicker` | makes a light with update entry 2, the random change of range |
| `func_1516284C` | `light_effect_create_flicker_at` | the same with a new light at a position |
| `func_1516295C` | `light_effect_create_cycle` | makes a light with update entry 12 |
| `func_15162B28` | `light_effect_update_cycle` | update entry 12: goes through the phases of an on and off cycle |
| `func_15162FAC` | `light_effect_create_flashes` | makes a light with update entry 13 |
| `func_151630F4` | `light_effect_update_flashes` | update entry 13: short bursts of flashes with random waits |
| `func_15163604` | `light_effect_create_swing` | makes a light with update entry 1, the sine change of range |
| `func_15163CF8` | `light_swing_range` | sine change of the light's range between two limits |
| `func_15163DEC` | `light_flicker_range` | random change of the light's range between two limits |
| `func_15163F50` | `light_move_to_actor` | puts the light at an actor's position plus an offset |
| `func_15164208` | `light_effect_create_fade` | makes a light with update entry 20 |
| `func_1516429C` | `light_effect_update_fade` | update entry 20: lowers the range by a fixed part each update |
| `func_1516434C` | `light_effect_fade_event` | event entry 39: event 0x33 sets the range and color it fades from |
| `func_151644A8` | `light_effect_update_pendulum` | update entry 23: hangs the light from a placed object by its two angles |
| `func_151644F4` | `light_set_pendulum_position` | position of a point a given length from a pivot, turned by two angles |
| `D_8008B0F0` | `gLightEffectUpdateCallbacks` | called by light_effect_update |
| `D_8008B150` | `gLightEffectEventCallbacks` | called by light_effect_call_event |
| `D_8008B1F8` | `gLightEffectJointCallbacks` | called by light_effect_follow_joint |
| `D_8008B208` | `gLightEffectFreeLaterCallbacks` | called by light_effect_call_free_later |
| `D_8008B2B0` | `gLightEffectFreeCallbacks` | called by light_effect_call_free |
| `D_8008B358` | `gLightEffectActorEventCallbacks` | called by the event entry of lights on an actor |
| `D_8008B364` | `gLightEffectCyclePhaseCallbacks` | called by light_effect_update_cycle at a phase change |
| `D_8008B374` | `gLightEffectJointEventCallbacks` | called by the event entry of lights on a joint |
| `D_8008B37C` | `gLightEffectRayEventCallbacks` | called by the event entry of lights with a ray |

## Emitters

An emitter takes a record of base and range pairs. It makes base plus random(range)
effects and picks each speed, angle, size and life time the same way.

| Was | Name | Why |
| --- | --- | --- |
| `func_1514F640` | `particle_cone_from_surface` | fills the cone (axis and two side vectors) from the plane of a triangle |
| `func_1514F6E8` | `particle_cone_normalize` | makes the three vectors of the cone unit vectors |
| `func_1514F808` | `particle_cone_random_direction` | a random direction inside the cone |
| `func_15150D1C` | `liquid_splat_emit_by_rays` | casts random rays by yaw and pitch and puts a splat on each triangle hit |
| `func_1515080C` | `model_effect_emit_each` | makes one model effect for each model of a list |
| `func_15151D6C` | `model_effect_emit_from_surface` | makes count random model effects in a cone about the normal of a triangle |
| `func_15152190` | `model_effect_emit` | makes count random model effects by yaw and pitch ranges |
| `func_15152520` | `animated_model_effect_emit` | makes count random animated model effects |
| `func_15152874` | `fading_beam_emit` | makes count random beams with func_150CCEB0 |
| `func_15152ABC` | `particle_color_from_palette` | color callback: one of the five colors of D_800A5FE0 |
| `func_15152B38` | `colored_trail_emit` | makes count random colored trails |
| `func_15152F70` | `motion_trail_emit` | makes count random motion trails |
| `func_15153298` | `moving_effect_emit` | makes count random moving effects |
| `func_15153634` | `sprite_effect_emit` | makes count random sprite effects |
| `func_151539B4` | `line_effect_emit` | makes count random line effects |
| `func_15153CCC` | `liquid_trail_emit_in_cone` | makes count random liquid trails inside a cone |
| `func_15153C84` | `liquid_trail_emit_from_surface` | builds the cone from a triangle, then liquid_trail_emit_in_cone |
| `func_15153F18` | `liquid_trail_emit` | makes count random liquid trails by yaw and pitch ranges |
| `func_1514FF44` | `liquid_drop_emit_in_cone` | makes count random liquid drops inside a cone |
| `func_1514FEFC` | `liquid_drop_emit_from_surface` | builds the cone from a triangle, then liquid_drop_emit_in_cone |
| `func_15150178` | `liquid_drop_emit` | makes count random liquid drops by yaw and pitch ranges |
| `func_151541B8` | `model_effect_create_expanding` | makes a model effect with update entry 15 |
| `func_1515452C` | `model_effect_update_expanding` | update entry 15: size grows with the square root of time while the alpha falls |
| `func_15154884` | `model_effect_create_pulse` | makes a model effect with update entry 18 |
| `func_15154A88` | `model_effect_update_pulse` | update entry 18: size and alpha follow a sine |

## Liquids

One number from 0 to 12 selects the textures and colors of a liquid. 0 is the
blood of `blood.c`; the other kinds have no name in the code.

| Was | Name | Why |
| --- | --- | --- |
| `func_151D9014` | `liquid_drop_create` | makes a sprite drop with a size, a life time and a liquid kind (0 to 12) |
| `func_151D93F4` | `liquid_drop_update` | sprite update entry 0x21: wobble and landing of a drop |
| `func_151D9450` | `liquid_drop_update_wobble` | sprite update entry 0x22: changes width and height with two angles |
| `func_151D9534` | `liquid_drop_land` | landing step of a drop: bounce or splash by kind |
| `func_151D9B8C` | `liquid_splat_create` | lays a quad with the splat texture of a liquid kind on a triangle |
| `func_151D9EB0` | `liquid_splat_update_drip` | callback made by liquid_splat_create on a ceiling: a falling drop from time to time |
| `func_151D9FC0` | `liquid_splash_create` | makes a ripple and a rising beam for a liquid kind |
| `func_151DA6F8` | `liquid_trail_create` | makes a motion trail with the trail texture of a liquid kind |
| `func_151DA938` | `liquid_trail_hit_ground` | trail hit callback 7: a splat or puddle at the hit point |
| `func_151DAA88` | `liquid_trail_hit_water` | trail water hit callback 4: a splash at the hit point |
| `func_151DB5D0` | `liquid_mist_create` | makes a sprite with the mist color of a liquid kind |
| `func_151DB97C` | `liquid_mist_update` | sprite update entry 5: damps and fades the mist |
| `func_151DBCBC` | `liquid_ripple_create` | makes a level quad with the ripple texture and the ripple color of a kind |
| `D_8008FCD0` | `gLiquidDropTextureCallbacks` | texture of a drop by liquid kind; called by liquid_drop_create |
| `D_8008FD04` | `gLiquidSplatTextureCallbacks` | texture of a splat by liquid kind; called by liquid_splat_create |
| `D_8008FD38` | `gLiquidMistColorCallbacks` | color of the mist by liquid kind; called by liquid_mist_create |
| `D_800AB3F4` | `gLiquidTrailTextures` | trail texture by liquid kind; read by liquid_trail_create |
| `D_800AB414` | `gLiquidRippleColors` | ripple color by liquid kind; read by liquid_ripple_create |

## Blood and stains

| Was | Name | Why |
| --- | --- | --- |
| `func_1513418C` | `blood_drip_create` | makes the drip effect (type 0x28) |
| `func_151342BC` | `blood_drip_update` | update of type 0x28 in gEffectTypes |
| `func_151346D0` | `blood_drip_draw` | draw callback of type 0x28 |
| `func_151346EC` | `blood_drip_free_later` | common entry of the drip free-later table |
| `func_1513470C` | `blood_drip_free` | common entry of the drip free table |
| `func_1513472C` | `blood_drip_call_free_later` | destroy callback of type 0x28; table by callbackSet |
| `func_1513477C` | `blood_drip_call_free` | release callback of type 0x28; table by callbackSet |
| `func_151347CC` | `blood_drip_event` | event callback of type 0x28 |
| `func_15134908` | `blood_trail_create` | makes effect type 0x2A |
| `func_151349D0` | `blood_trail_update` | update of type 0x2A |
| `func_15134C98` | `blood_trail_event` | event callback of type 0x2A |
| `func_15134DAC` | `blood_spray_create` | makes effect type 0x29 |
| `func_15134E48` | `blood_spray_update` | update of type 0x29 |
| `func_151352EC` | `blood_spray_free_later` | common entry of the spray free-later table |
| `func_1513530C` | `blood_spray_free` | common entry of the spray free table |
| `func_1513532C` | `blood_spray_call_free_later` | destroy callback of type 0x29; table by callbackSet |
| `func_151353A8` | `blood_spray_call_free` | release callback of type 0x29; table by callbackSet |
| `func_15135480` | `blood_spray_event` | event callback of type 0x29 |
| `func_15136404` | `blood_splat_around_actor` | puts blood splats on the ground within a radius of an actor |
| `func_15136698` | `ground_stain_create_growing` | lays a dark beam on a ground triangle with second update entry 26 |
| `func_151368A8` | `ground_stain_update_growing` | second beam update entry 26: adds a rate to the size and fades out at the end |
| `func_15136A1C` | `quad_effect_fade_out` | quad update entry 13: lowers the alpha over the last 32 ticks |
| `func_15136F50` | `blood_create_hit` | flash, mist, trails and splats at the point where a shot hit |
| `func_15137610` | `actor_create_hit_effects` | picks the hit effects of an actor by its ID and calls blood_create_hit for most of them |
| `D_80089A70` | `gBloodDripEmitCallbacks` | called by blood_drip_update along the path of the drip, once for each unit that time and distance add up to |
| `D_80089AAC` | `gBloodDripFreeLaterCallbacks` | called by blood_drip_call_free_later |
| `D_80089AD4` | `gBloodDripFreeCallbacks` | called by blood_drip_call_free |
| `D_80089B70` | `gBloodSprayFreeLaterCallbacks` | called by blood_spray_call_free_later |
| `D_80089B88` | `gBloodSprayFreeCallbacks` | called by blood_spray_call_free |
| `D_80089B1C` | `gBloodSprayUpdateCallbacks` | called by blood_spray_update |
| `D_80089AFC` | `gBloodTrailEmitCallbacks` | called by blood_trail_update along the path of the trail, once for each unit that time and distance add up to |
| `D_80089B18` | `gBloodTrailUpdateCallbacks` | called by blood_trail_update |
| `D_80089B5C` | `gBloodSprayPowerCallbacks` | called by blood_spray_update for the strength |

## Attached, marker, screen, line and mesh effects

| Was | Name | Why |
| --- | --- | --- |
| `func_1514D15C` | `actor_create_start_effects` | called by actor_spawn; runs the start callbacks chosen by the actor's ID |
| `func_1514CA80` | `actor_get_start_effects` | three start numbers and a mask from the actor's ID |
| `func_1514D310` | `actor_destroy_attached_effects` | called by actor_remove; destroys every effect on the actor's list |
| `func_1514D3B0` | `actor_control_attached_effects` | sends a command to the attached effects of a kind and of the kinds below it |
| `func_1514D4B8` | `attached_effect_kind_includes` | walks the child and sibling fields of gAttachedEffectKinds |
| `func_1514EBA4` | `attached_effect_create` | called by actor_attach_effect; makes the list record (type 0x24) |
| `func_1514ED3C` | `attached_effect_find_object` | finds the record of an object on an actor's list |
| `func_1514ED8C` | `attached_effect_remove` | unlinks a record from the actor's list and destroys it |
| `func_1514E89C` | `effect_control_active` | command 0 toggles, 1 sets, 2 clears the active flag of an effect |
| `func_1514EA1C` | `joint_emitter_control` | command callback: selects the joint table, else effect_control_active |
| `func_1514F130` | `light_effect_control` | command callback: 0xD turns the light on, 0xE off, else effect_control_active |
| `func_1514E830` | `attached_effect_destroy_object` | destroy entry 0: effect_destroy |
| `func_1514E850` | `attached_effect_destroy_joint_emitter` | destroy entry 1: joint_emitter_clear, then effect_destroy |
| `D_8008AA70` | `gActorStartEffectCallbacks` | called by actor_create_start_effects |
| `D_8008AB58` | `gAttachedEffectDestroyCallbacks` | called by actor_destroy_attached_effects by the kind's second field |
| `D_8008AB64` | `gAttachedEffectControlCallbacks` | called by actor_control_attached_effects by the kind's first field |
| `D_8008ABE8` | `gAttachedEffectKinds` | one record per kind: control, destroy, child, sibling |
| `func_15155780` | `action_marker_create` | makes effect type 0x50 and loads shared model 0xA6 |
| `func_151557FC` | `action_marker_show` | shows the marker of an actor for a time at a height |
| `func_1515589C` | `action_marker_update` | update of type 0x50: shows the marker when the actor's availableAction is set |
| `func_15155CFC` | `action_marker_draw` | draw callback of type 0x50: the model above the actor, turned to the camera |
| `func_15155EF8` | `action_marker_free` | destroy and release callback of type 0x50 |
| `func_15155FD4` | `action_marker_find` | finds the marker of an actor index in the lists of type 0x50 |
| `func_15156028` | `action_marker_event` | event callback of type 0x50: destroy with the actor, follow a swap |
| `func_15154C90` | `screen_effect_update` | update of types 0x57 and 0x5D in gEffectTypes |
| `func_15155564` | `screen_effect_call_event` | event callback of those types |
| `func_151555AC` | `screen_effect_overlaps` | tells whether a new screen effect would cover one with the same event callback |
| `func_1515572C` | `screen_effect_send_event` | sends an event to the two screen effect types |
| `D_8008ACC8` | `gScreenEffectUpdateCallbacks` | called by screen_effect_update |
| `D_8008AD04` | `gScreenEffectEventCallbacks` | called by screen_effect_call_event |
| `D_800A6038` | `gScreenEffectTypes` | the two screen effect type numbers: 93, 87 |
| `func_15156190` | `line_effect_create` | makes effect type 0x2C or 0x53, a moving line with two ends and three colors |
| `func_151563B8` | `line_effect_update` | update of those types: moves the two ends and fades |
| `func_151564F8` | `line_effect_draw` | draw callback of those types |
| `func_15156F94` | `line_effect_release_slots` | releases the vertex slots of a line effect |
| `func_15156FB8` | `line_effect_free_later` | destroy callback of those types |
| `func_15156FE4` | `line_effect_free` | release callback of those types |
| `func_15157010` | `animated_model_effect_create` | makes effect type 0x36, 0x4C or 0x5B with its own animated model |
| `func_151571C4` | `animated_model_effect_release_lights` | frees its light storage |
| `func_15157248` | `animated_model_effect_free_later` | destroy callback of those types |
| `func_1515728C` | `animated_model_effect_free` | release callback of those types |
| `func_151572D0` | `animated_model_effect_update` | update of those types |
| `func_15157420` | `animated_model_effect_draw` | draw callback of those types |
| `func_15157898` | `animated_model_effect_create_with_motion` | the creator with the motion record used by update entry 0 |
| `func_15157AA8` | `animated_model_effect_move` | update entry 0: velocity, gravity and rotation |
| `func_15157D88` | `animated_model_effect_event` | event callback of those types |
| `func_15158078` | `animated_model_effect_send_event` | sends an event to the three types |
| `D_8008AD90` | `gAnimatedModelEffectUpdateCallbacks` | called by animated_model_effect_update by the first index |
| `D_8008ADA0` | `gAnimatedModelEffectUpdateCallbacks2` | called by animated_model_effect_update by the second index |
| `D_8008ADBC` | `gAnimatedModelEffectDrawCallbacks` | called by animated_model_effect_draw before the model is drawn |
| `D_800A6060` | `gAnimatedModelEffectTypes` | the three type numbers: 54, 76, 91 |
| `func_151580B0` | `display_list_effect_create_with_lights` | the creator that also attaches light storage |
| `func_151581D8` | `display_list_effect_create` | makes effect type 0x37 or 0x55, which draws one display list |
| `func_15158224` | `display_list_effect_update` | update of those types |
| `func_151582C8` | `display_list_effect_draw` | draw callback of those types |
| `func_15158684` | `display_list_effect_move` | update entry 0: velocity, gravity and rotation |
| `func_15158A20` | `display_list_effect_release_lights` | frees its light storage |
| `func_15158AA4` | `display_list_effect_free_later` | destroy callback of those types |
| `func_15158AD0` | `display_list_effect_free` | release callback of those types |
| `func_15158B3C` | `display_list_effect_event` | event callback of those types |
| `D_8008AE00` | `gDisplayListEffectUpdateCallbacks` | called by display_list_effect_update |
| `D_8008AE0C` | `gDisplayListEffectMatrixCallbacks` | called by display_list_effect_draw for the matrix |
| `func_1513B5E0` | `mesh_effect_create` | makes effect type 0x38 or 0x54 with its own vertices |
| `func_1513B798` | `mesh_effect_update` | update of those types |
| `func_1513B83C` | `mesh_effect_draw` | draw callback of those types |
| `func_1513B9A8` | `mesh_effect_free_later` | the one entry of the mesh free-later table |
| `func_1513B9DC` | `mesh_effect_free` | the one entry of the mesh free table |
| `func_1513BA10` | `mesh_effect_call_free_later` | destroy callback of those types; table by callbackSet |
| `func_1513BA44` | `mesh_effect_call_free` | release callback of those types; table by callbackSet |
| `func_1513BA78` | `mesh_effect_event` | event callback of those types |
| `D_80089C18` | `gMeshEffectUpdateCallbacks` | called by mesh_effect_update |
| `D_80089C28` | `gMeshEffectDrawCallbacks` | called by mesh_effect_draw |
| `D_80089C44` | `gMeshEffectFreeLaterCallbacks` | called by mesh_effect_call_free_later |
| `D_80089C54` | `gMeshEffectFreeCallbacks` | called by mesh_effect_call_free |

## Actor states, bubbles, bolts, arcs, ropes, particle lists and rumble

| Was | Name | Why |
| --- | --- | --- |
| `func_15158BD0` | `actor_state_effect_create` | makes effect type 0x2E, which watches the state of an actor |
| `func_15158CD4` | `actor_state_effect_free_later` | destroy callback of type 0x2E |
| `func_15158D00` | `actor_state_effect_free` | release callback of type 0x2E |
| `func_15158D2C` | `actor_state_effect_update` | update of type 0x2E: tests the actor's states and runs the callbacks |
| `func_15158FA4` | `actor_state_effect_event` | event callback of type 0x2E |
| `func_1515BE50` | `actor_velocity_effect_create` | makes effect type 0x32 with the position and last position of an actor |
| `func_1515BF50` | `actor_velocity_effect_free_later` | destroy callback of type 0x32 |
| `func_1515BF7C` | `actor_velocity_effect_free` | release callback of type 0x32 |
| `func_1515BFA8` | `actor_velocity_effect_update` | update of type 0x32: works out the speed from the two positions |
| `func_1515C0B8` | `actor_velocity_effect_event` | event callback of type 0x32 |
| `func_1515C1A0` | `actor_get_hit_cylinder` | center, radius and height of the actor's hit cylinder |
| `func_1515C244` | `actor_get_collision_cylinder` | center, radius and height of the actor's collision cylinder |
| `func_15159890` | `bubble_create` | makes a rising sprite with texture 0x2F under water |
| `func_15159594` | `bubble_update_and_surface` | sprite update entry 3: bubble_update, then ends with a ripple at the water surface |
| `func_151596BC` | `bubble_update` | sprite update entry 4: sways, changes size and limits the rising speed |
| `func_1515A974` | `bubble_emitter_create_for_zone` | makes a scatter effect over a zone whose emit callback makes bubbles |
| `func_1515AF90` | `underwater_bubble_emitter_create` | makes a timed emitter of bubbles near the camera |
| `func_151A7950` | `lightning_bolt_create` | makes effect type 0x2D |
| `func_151A7A90` | `lightning_bolt_update` | update of type 0x2D |
| `func_151A7D6C` | `lightning_bolt_draw` | draw callback of type 0x2D |
| `func_151A8340` | `lightning_bolt_subdivide` | halves a segment and moves the middle by a random amount |
| `func_151A8560` | `lightning_bolt_release_slots` | releases its vertex slots |
| `func_151A8584` | `lightning_bolt_free_later` | destroy callback of type 0x2D |
| `func_151A85D4` | `lightning_bolt_free` | release callback of type 0x2D |
| `func_151A8A20` | `lightning_bolt_call_event` | event callback of type 0x2D; table by callbackSet |
| `D_8008F940` | `gLightningBoltUpdateCallbacks` | called by lightning_bolt_update |
| `D_8008F94C` | `gLightningBoltFreeLaterCallbacks` | called by lightning_bolt_free_later |
| `D_8008F958` | `gLightningBoltFreeCallbacks` | called by lightning_bolt_free |
| `D_8008F964` | `gLightningBoltEventCallbacks` | called by lightning_bolt_call_event |
| `func_15105CE0` | `electric_arc_create` | makes effect type 0x40, a jittered beam along a Bezier curve |
| `func_1510608C` | `electric_arc_update` | update of type 0x40 |
| `func_15106214` | `electric_arc_update_curve` | places the points of the arc on the curve |
| `func_15106610` | `electric_arc_jitter_points` | moves the points by random amounts |
| `func_151067B8` | `electric_arc_draw` | draw callback of type 0x40 |
| `func_15106E78` | `electric_arc_release` | gives back the points and slots |
| `func_15106EF8` | `electric_arc_free_later` | destroy callback of type 0x40 |
| `func_15106F24` | `electric_arc_free` | release callback of type 0x40 |
| `func_15106F50` | `electric_arc_call_event` | event callback of type 0x40 |
| `func_151064B4` | `bezier_weight_0` | (1 - t) cubed |
| `func_151064DC` | `bezier_weight_1` | 3 t (1 - t) squared |
| `func_15106510` | `bezier_weight_2` | 3 t squared (1 - t) |
| `func_15106540` | `bezier_weight_3` | t cubed |
| `D_80088C10` | `gElectricArcUpdateCallbacks` | called by electric_arc_update |
| `D_80088C28` | `gElectricArcEventCallbacks` | called by electric_arc_call_event |
| `func_15107A20` | `actor_get_surface_point` | point on the actor's collision shape at a yaw and pitch |
| `func_150C5370` | `tether_line_create` | makes effect type 0x46, a textured line between two points |
| `func_150C5568` | `tether_line_update` | update of type 0x46 |
| `func_150C56A4` | `tether_line_draw` | draw callback of type 0x46 |
| `func_150C5430` | `tether_line_free_later` | common entry of its free-later table |
| `func_150C5450` | `tether_line_free` | common entry of its free table |
| `func_150C5470` | `tether_line_call_free_later` | destroy callback of type 0x46 |
| `func_150C54C0` | `tether_line_call_free` | release callback of type 0x46 |
| `func_150C5510` | `tether_line_detach_and_free_later` | the entry that first takes the line off its actor |
| `func_150C553C` | `tether_line_detach_and_free` | the same for the free table |
| `func_150C5CC4` | `tether_line_call_event` | event callback of type 0x46 |
| `func_150C5D0C` | `tether_line_follow_owner_event` | event entry 1: destroy with the actor, follow a swap |
| `func_150C5B88` | `tether_line_follow_actor` | update entry 0: puts the end on the actor |
| `func_150C5BD4` | `tether_line_follow_joint` | update entry 1: puts the end on a joint of the actor |
| `D_80088760` | `gTetherLineUpdateCallbacks` | called by tether_line_update |
| `D_800887B8` | `gTetherLineFreeLaterCallbacks` | called by tether_line_call_free_later |
| `D_800887C0` | `gTetherLineFreeCallbacks` | called by tether_line_call_free |
| `D_800887C8` | `gTetherLineEventCallbacks` | called by tether_line_call_event |
| `func_151D2BA4` | `listed_particle_create` | makes effect type 0x3D and puts it on a particle list |
| `func_151D2C40` | `listed_particle_update` | update of type 0x3D |
| `func_151D2DCC` | `listed_particle_free_later` | destroy callback of type 0x3D |
| `func_151D2E14` | `listed_particle_free` | release callback of type 0x3D |
| `func_151D2E5C` | `listed_particle_event` | event callback of type 0x3D |
| `func_151D2F00` | `particle_list_create` | makes effect type 0x3E, the owner of a list of particles |
| `func_151D2F90` | `particle_list_update` | update of type 0x3E |
| `func_151D3130` | `particle_list_release` | unlinks and gives back what the list holds |
| `func_151D31F4` | `particle_list_free_later` | destroy callback of type 0x3E |
| `func_151D3220` | `particle_list_free` | release callback of type 0x3E |
| `func_151D324C` | `particle_list_event` | event callback of type 0x3E |
| `func_151D3308` | `particle_list_add` | links a particle into the list |
| `func_151D3354` | `particle_list_remove` | unlinks a particle from the list |
| `func_151D33B8` | `particle_list_destroy_particles` | destroys every particle of the list |
| `func_151D343C` | `particle_list_send_event` | sends an event to type 0x3E |
| `D_8008FC40` | `gListedParticleUpdateCallbacks` | called by listed_particle_update |
| `D_8008FC48` | `gListedParticleEndCallbacks` | called when a listed particle ends |
| `D_8008FC4C` | `gParticleListUpdateCallbacks` | called by particle_list_update |
| `D_8008FC50` | `gParticleListShownCallbacks` | called when the actor comes into view |
| `D_8008FC54` | `gParticleListHiddenCallbacks` | called when the actor goes out of view |
| `D_8008FC58` | `gParticleListExpiredCallbacks` | called when the timer ends |
| `D_8008FC5C` | `gParticleListFreeCallbacks` | called by particle_list_release |
| `D_8008FC64` | `gParticleListEventCallbacks` | called by particle_list_event |
| `func_151B30B0` | `holten_rope_create` | makes effect type 0x33 of holtenrope.c |
| `func_151B3184` | `holten_rope_update` | update of type 0x33 |
| `func_151B32C8` | `holten_rope_draw` | draw callback of type 0x33 |
| `func_151B3A34` | `holten_rope_call_event` | event callback of type 0x33 |
| `func_151B3A7C` | `holten_rope_build_straight_points` | update entry 0: points on a straight line between the ends |
| `func_151B4C1C` | `holten_rope_release` | gives back the points and slots |
| `func_151B4C6C` | `holten_rope_free_later` | destroy callback of type 0x33; the same body as the free function |
| `func_151B4C98` | `holten_rope_free` | release callback of type 0x33 |
| `D_8008FAF0` | `gHoltenRopeEndCallbacks` | called by holten_rope_update for the end points |
| `D_8008FAF8` | `gHoltenRopeUpdateCallbacks` | called by holten_rope_update for the points between |
| `D_8008FB10` | `gHoltenRopeRenderCallbacks` | called by holten_rope_draw for the render state |
| `D_8008FB68` | `gHoltenRopeEventCallbacks` | called by holten_rope_call_event |
| `D_8008FB70` | `gHoltenRopeFreeCallbacks` | called by holten_rope_release |
| `func_151D8A24` | `rumble_effect_update` | update of type 0x3F |
| `func_151D8B24` | `rumble_effect_stop` | stops the motor of the player's pad |
| `func_151D8B88` | `rumble_effect_free_later` | destroy callback of type 0x3F |
| `func_151D8BB4` | `rumble_effect_free` | release callback of type 0x3F |
| `func_151D8D5C` | `rumble_effect_event` | event callback of type 0x3F |
| `func_151D8C00` | `rumble_effect_update_distance` | strength from the distance to the player |
| `D_8008FCC0` | `gRumbleEffectUpdateCallbacks` | called by rumble_effect_update |

## Scrolling textures, flocks, flames, joint emitters and scatter

| Was | Name | Why |
| --- | --- | --- |
| `func_1519582C` | `texture_scroll_init` | clears the list of scrolling textures at level start |
| `func_15195868` | `texture_scroll_find_tile_command` | finds the tile size command of a texture in a display list |
| `func_15195984` | `texture_scroll_create` | makes one record of the scroll list |
| `func_15195AA8` | `texture_scroll_add` | adds scrolling of a texture in a level display list, with x and y speeds |
| `func_15195DD4` | `texture_scroll_add_to_list` | adds scrolling to one display list |
| `func_15195FB0` | `texture_scroll_add_to_object` | the same for the display list of a placed object |
| `func_15195FF0` | `texture_scroll_update` | called from the level update; moves each texture and writes the tile size commands |
| `func_15196318` | `texture_scroll_set_speed` | stores new x and y speeds in a record |
| `func_15183ACC` | `creature_flock_load_model` | loads model 0xAD plus the kind of a creature flock |
| `func_15183C28` | `creature_flock_release_model` | frees a flock model and its textures |
| `func_15183D28` | `creature_flock_update_models` | called from level_update; releases unused flock models and animates the others |
| `func_15183BA4` | `creature_flock_draw_setup` | pre-draw callback of the flock types: the setup display list of the model |
| `D_800DDE80` | `gCreatureFlockModels` | models loaded by creature_flock_load_model |
| `D_800DDF78` | `gCreatureFlockSetupLists` | setup display lists read by creature_flock_draw_setup |
| `func_15196330` | `flame_jet_free_later` | trail free-later entry 3 |
| `func_151963B4` | `flame_jet_free` | trail free entry 3 |
| `func_15196438` | `flame_jet_create` | makes a trail effect with trail entries 2 (points, emit, draw) |
| `func_15196748` | `flame_jet_update_points` | trail update entry 2 |
| `func_15196B4C` | `flame_jet_update_emit` | second trail update entry 2 |
| `func_15197148` | `flame_jet_draw` | trail draw entry 2 |
| `func_15198054` | `flame_jet_event` | trail event entry 3 |
| `func_15197A7C` | `flame_jet_stop` | sends event 8 for an actor |
| `func_151994B8` | `flamethrower_trail_create` | makes a trail effect with trail entries 12 |
| `func_1519986C` | `flamethrower_trail_event` | trail event entry 14 |
| `func_15199928` | `flamethrower_trail_free_later` | trail free-later entry 14 |
| `func_15199954` | `flamethrower_trail_free` | trail free entry 14 |
| `func_15199980` | `flamethrower_trail_release` | what the two free functions share |
| `func_15199A10` | `flamethrower_trail_update_points` | trail update entry 12 |
| `func_15199C34` | `flamethrower_trail_update_emit` | second trail update entry 12 |
| `func_1519B4B8` | `flamethrower_trail_draw` | trail draw entry 12 |
| `func_1518D1C0` | `joint_emitter_create_preset` | joint_emitter_create for an actor from a preset number; can first destroy the actor's other emitters |
| `func_1518D6E0` | `joint_emitter_update` | update of type 0x21 in gEffectTypes |
| `func_1518E308` | `joint_emitter_clear` | ends the particles of a joint emitter |
| `func_1518E37C` | `joint_emitter_set_table` | clears the emitter and selects another table |
| `func_1518E4A0` | `joint_emitter_release` | joint_emitter_clear and actor_detach_effect; called by the two free functions |
| `func_1518E4CC` | `joint_emitter_free_later` | destroy callback of type 0x21 |
| `func_1518E4F8` | `joint_emitter_free` | release callback of type 0x21 |
| `func_1518F45C` | `joint_emitter_send_event` | sends an event to type 0x21 |
| `func_1518F49C` | `joint_emitter_event` | event callback of type 0x21 |
| `func_151A8B20` | `scatter_effect_create` | makes a timed effect that calls back at random points of a circle or zone |
| `func_151A8CEC` | `scatter_effect_update` | its update: counts by area and time and calls the emit callback |
| `func_151A8F1C` | `scatter_effect_random_zone_point` | random point in its zone |
| `func_151A8F6C` | `scatter_effect_random_circle_point` | random point in its circle |
| `func_151A9024` | `scatter_effect_event` | its event callback |
| `D_8008F970` | `gScatterEffectEmitCallbacks` | called by scatter_effect_update for each point |
| `D_8008F980` | `gScatterEffectTestCallbacks` | called by scatter_effect_update; 0 ends the effect |
| `D_800DDF68` | `gCreatureFlockModelStates` | set by creature_flock_load_model; creature_flock_update_models frees a model when it reaches -2 |
| `func_15190770` | `body_drip_create` | makes effect type 0x20, drops that run off an actor's joints |
| `func_15190840` | `body_drip_free_later` | destroy callback of type 0x20 |
| `func_1519086C` | `body_drip_free` | release callback of type 0x20 |
| `func_15190898` | `body_drip_update` | update of type 0x20 |
| `func_15191980` | `body_drip_event` | event callback of type 0x20 |
| `func_15191B8C` | `body_drip_send_event` | sends an event to type 0x20 |

## Effect lists

| Was | Name | Why |
| --- | --- | --- |
| `func_151671E8` | `effect_call_second_callbacks` | calls callback1 of every effect; the partner of effect_call_first_callbacks |
| `func_15167D84` | `moving_effect_create` | makes effect type 5 or one like it with a velocity |
| `func_15167E0C` | `moving_effect_update` | update of types 5, 0x3B and 0x42 |
| `func_15168118` | `moving_effect_draw` | draw callback of types 5 and 0x42 |
| `D_8008C9C8` | `gMovingEffectUpdateCallbacks` | called by moving_effect_update |
| `func_15167AD8` | `animated_effect_create` | makes effect type 3 |
| `func_15167B44` | `animated_effect_update` | update of type 3 |
| `func_15167C58` | `animated_effect_draw` | draw callback of type 3 |
| `D_8008CA20` | `gAnimatedEffectUpdateCallbacks` | called by animated_effect_update |
| `D_8008CB64` | `gEffectFrameCallbacks` | three functions that func_1516706C calls once a frame |
| `func_1516706C` | `effect_call_frame_callbacks` | calls every entry of gEffectFrameCallbacks |
| `func_15168F84` | `effect_get_layer_types` | first and last effect type of a draw layer |
| `func_15169040` | `effect_send_event_to_all` | effect_send_event to every type |
| `func_15169070` | `effect_send_event_to_types` | sends an event to a range of types |
| `func_1516968C` | `effect_destroy_by_key` | destroys the effects whose key byte matches |

## Vector, matrix, zone and color helpers

| Was | Name | Why |
| --- | --- | --- |
| `func_151419D0` | `timed_effect_actor_event` | event callback of timed effects with an actor: event 0 destroys, 0x2D follows a swap |
| `func_15141A7C` | `actor_start_ground_effect` | picks a handler by the ground material and starts it for the actor |
| `func_15141CC0` | `ground_material_get_effect_kind` | effect kind of a ground material, with the level's exceptions |
| `func_15141E38` | `actor_start_effect_handler` | runs a handler of gActorEffectHandlers under a timer |
| `func_15141F78` | `ground_decal_create` | lays a quad with a texture on the triangle hit under an actor |
| `func_15142444` | `actor_find_with_joints` | finds an actor by ID, or takes the one given, if it has joint matrices |
| `func_151424F4` | `matrix_build_fixed_scaled` | fixed-point matrix from two sizes, three angles, three scales and a position |
| `func_15142600` | `matrix_build_look_along` | matrix that points from one position to another |
| `func_15142838` | `matrix_build_fixed` | fixed-point matrix from two sizes, three angles and a position |
| `func_15142914` | `matrix_build` | the float version of matrix_build_fixed |
| `func_151429E0` | `color_palette_random` | a random color of one of the palettes of D_8008A160 |
| `func_15142A80` | `cubic_weight_0` | Lagrange weight of the point at -1 |
| `func_15142AC0` | `cubic_weight_1` | Lagrange weight of the point at 0 |
| `func_15142B04` | `cubic_weight_2` | Lagrange weight of the point at 1 |
| `func_15142B44` | `cubic_weight_3` | Lagrange weight of the point at 2 |
| `func_151436B4` | `vector_from_yaw_pitch` | vector of a length from yaw and pitch in radians |
| `func_15143D18` | `range_clamp` | puts a range and two limits in order and clamps the range to the limits |
| `func_1514401C` | `texture_animate_frame` | next frame number from the frame speed and the frame count |
| `func_151441A4` | `effect_get_prim_color` | primitive color of an effect by its color mode |
| `func_151442FC` | `effect_get_env_color` | environment color of an effect by its color mode |
| `func_151444DC` | `wrap_to_range` | adds or takes away the span until the value is within the limits |
| `func_15144598` | `zone_get_area` | floor area of a zone by its shape |
| `func_1514462C` | `zone_get_volume` | volume of a zone by its shape |
| `func_1514470C` | `zone_random_point` | random point inside a zone |
| `func_151432BC` | `zone_random_ground_point` | random x and z inside a zone with its top and bottom heights |
| `func_15144AA8` | `camera_get_view_yaw` | view yaw of a camera brought into 0 to 360 |
| `func_15144C8C` | `angle_difference_radians` | shortest difference of two angles |
| `func_151452C4` | `ray_intersect_sphere` | distances along a ray to a sphere |
| `func_151451F0` | `ray_intersect_sphere_within` | the same, limited by the ray's length |
| `func_151454BC` | `camera_is_within_distance` | tells whether a camera is nearer to a point than a distance |
| `func_15145548` | `segment_closest_point` | nearest point of a segment to a point |
| `func_1514563C` | `line_closest_point` | nearest point of a line to a point |
| `func_15145974` | `vector_to_yaw_pitch` | yaw and pitch in degrees of a vector |
| `func_15145AD8` | `actor_ray_hits_ellipsoid` | tests a ray against the ellipsoid of the actor's hit size |
| `func_15145CD0` | `placed_object_transform_point_list` | moves points through an object's matrix; takes arrays of pointers |
| `func_15145DB4` | `placed_object_transform_points` | the same for plain arrays |
| `func_15146078` | `vector_get_perpendiculars` | two unit vectors at right angles to a vector |
| `func_151462C8` | `effect_draw_lights` | lighting commands for a model drawn by an effect |
| `func_151464B8` | `view_mask_is_hidden` | true when a view mask names none of the active views |
| `func_15146508` | `effect_send_actors_swapped_event` | sends event 0x2D for two actors to all effects |
| `func_1514654C` | `attachment_transform_points` | moves points through an attachment's matrix |
| `func_1514306C` | `texture_get_image` | image address or number for a texture and frame, by source mode |
| `func_151695F0` | `effect_send_actor_event_to_all` | sends an event with an actor and its key to all effects; called by actor_remove |
| `func_1516962C` | `effect_send_actor_event_to_type` | the same for one effect type |

## Checked in the running game

The recompiled game played 27 scripted cases without a window: the seven local
matches, 19 story parts and the pause menu. It logged every call with its caller.
369 of the 448 functions ran. Frame numbers count from the start of a case.

| Names | What happened |
| --- | --- |
| the update functions of the types | `effect_call_first_callbacks` calls each of them, and `effect_draw_layer` calls the draw functions |
| the `call_free_later` functions | `effect_destroy` calls the one in the type's record, which calls the common or a special entry of its own table |
| `gFlareBeamCount`, `flare_beam_effect_create`, `flare_beam_call_free_later` | race: 10 from the start of the level at 2618; it falls by 2 when a player dies (2950, 2954, 3175, 3313, 3420) and rises by 2 later; the level load at 3563 sets it to 0 |
| `gCreatureFlockModelStates`, `creature_flock_load_model`, `creature_flock_release_model` | Wasps' Revenge: the states of models 2 to 5 become 1 when they load at 1085; an unused model goes to 0, -1 and -2 in three frames and its setup list is then 0 |
| `electric_arc_create`, `electric_arc_draw` | Frying Tonight: 3,720 arcs from 994 to 3387, while the live wires are on; 167 in Haybot Wars, 63 in Power's Off and a few in three other cases |
| `bezier_weight_0` to `bezier_weight_3` | only `electric_arc_update_curve` calls them |
| `line_effect_create` | Frying Tonight and Haybot Wars: almost always from `line_effect_emit` |
| `lightning_bolt_create`, `lightning_bolt_subdivide` | Casualty Dept.: four bolts from 41145 to 42235 |
| `rumble_effect_update`, `rumble_effect_stop` | Casualty Dept.: runs from 28512; `rumble_effect_free_later` stops the motor |
| `ambient_light_update_pulse` | the Heist: once a frame for 3,847 frames |
| `light_effect_create_cycle`, `flare_beams_send_event` | Casualty Dept.: between 10220 and 15939 |
| `texture_scroll_add` | called only by the start functions of levels; `texture_scroll_update` runs once for each frame of `level_update_scenery` |
| `flamethrower_trail_create`, `flamethrower_trail_draw` | Barry and Co. three trails, Pisstastic one, Power's Off nine |
| `liquid_drop_land` | makes splats on the ground and splashes in water; `liquid_trail_hit_ground` and `liquid_trail_hit_water` run on the hits of a trail |
| `action_marker_create`, `action_marker_draw` | `actor_create_start_effects` makes it with the first player; it is on the draw list in every case |
| `scatter_effect_random_zone_point` | the only point function used; `scatter_effect_random_circle_point` did not run |
| `actor_create_start_effects`, `actor_destroy_attached_effects` | `actor_spawn` calls the first for every actor, `actor_remove` the second |

These 36 release functions never ran. The cases free their effects through the
`free_later` functions, which do the same up to the last call:
`actor_velocity_effect_free`, `animated_model_effect_free`,
`beam_effect_call_free`, `blood_drip_call_free`, `blood_drip_free`,
`blood_spray_call_free`, `blood_spray_free`, `body_drip_free`,
`display_list_effect_free`, `electric_arc_free`, `flame_jet_free`,
`flamethrower_trail_free`, `flare_beam_call_free`, `flare_beam_free`,
`holten_rope_free`, `joint_emitter_free`, `light_effect_call_free`,
`light_effect_detach_and_free`, `light_effect_detach_ray_and_free`,
`lightning_bolt_free`, `line_effect_free`, `listed_particle_free`,
`mesh_effect_call_free`, `mesh_effect_free`, `model_effect_call_free`,
`model_effect_free`, `particle_list_free`, `quad_effect_call_free`,
`quad_effect_free`, `rumble_effect_free`, `sprite_effect_call_free`,
`sprite_effect_free`, `tether_line_call_free`, `tether_line_detach_and_free`,
`tether_line_free`, `trail_effect_call_free`.

These 43 other functions never ran in the cases, so their names rest on the code
alone: `actor_find_with_joints`, `actor_ray_hits_ellipsoid`,
`ambient_light_create_pulse`, `animated_model_effect_send_event`,
`beam_effect_grow`, `beam_effect_move_with_gravity`,
`beam_effect_update_motion`, `blood_splat_around_actor`,
`bubble_update_and_surface`, `colored_trail_shrink`, `cubic_weight_0`,
`cubic_weight_1`, `cubic_weight_2`, `cubic_weight_3`,
`display_list_effect_create`, `display_list_effect_move`,
`effect_send_actors_swapped_event`, `flame_jet_create`, `flame_jet_draw`,
`flame_jet_event`, `flame_jet_free_later`, `flame_jet_stop`,
`flame_jet_update_emit`, `flame_jet_update_points`, `flare_beam_cycle_size`,
`flare_beam_pulse_size`, `liquid_drop_emit_from_surface`, `matrix_build`,
`matrix_build_look_along`, `model_effect_bounce`, `moving_effect_emit`,
`quad_effect_create_flat_with_lights`, `quad_effect_fade_out`,
`quad_effect_send_event`, `scatter_effect_random_circle_point`,
`sprite_effect_damp_and_test_landing`, `sprite_effect_send_event`,
`sprite_effect_test_landing`, `tether_line_follow_actor`,
`texture_animate_frame`, `trail_motion_fade`, `trail_motion_stop_on_hit`,
`wrap_to_range`.

## Left as they are

The code tells what these do only in part, so they keep their address names: the
functions that pick the texture and mist color of each liquid (`func_151D8E6C`
to `func_151D8FE0`, `func_151D97A8` to `func_151D9B34`, `func_151DB004` to
`func_151DB4CC`), the ground sprites of `ground_sprite_emitter.c`, the emitter of type 0x1F
in `actor_trail_emitter.c`, and the third update function of the flamethrower trail
(`func_1519A9A4`).
