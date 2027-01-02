#include "types.h"
#include "globals.h"
#include "game_functions.h"

/*
 * Data-only source file: US GAME .data 0x80088C90-0x800890BC (1,068 bytes, placed with the four zero
 * bytes up to 0x800890C0).
 * Original file unknown. The table stands between the placed .data of line_emitters_and_twin_smoke, which ends at
 * 0x80088C70, and that of ground_shadows, which starts at 0x800890C0. Twelve units link there and could
 * have defined it: those two and line_and_smoke_events, cutscene_frontend_image, frontend_clock, view_frustum_test, view_projection,
 * level_draw, level_texture_orbit, flat_asset_cache_and_tint, texture_list_release and texture_bindings_and_release. None of them reads it and none of
 * the ten between has placed .data. The one-end rule of 2026-12-12 gives the range to neither neighbour.
 * Read by: placed_object_loading (placed_objects_load indexes it with the handler id of a level placement record) and
 * event_placed_object (event_command_placed_object, case 10, indexes it with a script argument). Both link far earlier and
 * cannot own it. Neither tests the index against a count.
 * Count: 89 by fit. 87 elements are proven: the largest handler id in the ROM's placement records is 86
 * (727 records of the 54 bank-0B lists and 511 bank-0C child records; 69 different ids). Elements 87 and
 * 88 are all zero and rest on fit: 89 elements end at 0x800890BC, four bytes before the next object.
 * With 87 elements the 28 zero bytes after them would be padding and a 16-byte zero object that nothing
 * reads. All-zero elements also occur inside the proven part (0, 15 and 35).
 * The two identical 16-byte records in front of the table, which no code or data word refers to, are in
 * game_data_80088C70.c.
 * Casts: 20 of the 82 update functions (83 entries) are defined with a unit-local type for the object
 * (a struct of their own, void *, u8 * or f32 *) instead of PlacedObject *; each is cast below. The five
 * contact functions (nine entries) have the member's type.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

typedef struct CameraZFlags CameraZFlags;
typedef struct FrontEndClockHands FrontEndClockHands;
typedef struct PlacedObjectMorph PlacedObjectMorph;
typedef struct ProximityHinge ProximityHinge;
typedef struct VertexGroupMesh VertexGroupMesh;
typedef struct DeformedTextureObject DeformedTextureObject;
typedef struct FlameMeshObject FlameMeshObject;
typedef struct TextureRotationMesh TextureRotationMesh;
typedef struct NeighborRotationMesh NeighborRotationMesh;
typedef struct LinkedScrollMesh LinkedScrollMesh;
typedef struct ActorScrollMesh ActorScrollMesh;
typedef struct TextureWaveMesh TextureWaveMesh;
typedef struct DoorPanel DoorPanel;
typedef struct CavernMotionMesh CavernMotionMesh;
typedef struct LinkedTileScroll LinkedTileScroll;

void placed_object_update_lift(PlacedObject *lift);
void placed_object_contact_lift(PlacedObject *object, Actor *actor);
void placed_object_update_sliding_door(PlacedObject *object);
void placed_object_contact_door(PlacedObject *object, Actor *actor);
void placed_object_spin_y(PlacedObject *object);
void placed_object_tilt_x_from_contact(PlacedObject *object);
void placed_object_contact_tilt(PlacedObject *object, Actor *actor);
void placed_object_lower_on_contact(PlacedObject *object);
void placed_object_shake_and_drop(PlacedObject *object);
void placed_object_update_cavern_rotation_and_scroll(u8 *object);
void placed_object_update_cavern_mesh_motion(CavernMotionMesh *object);
void placed_object_alpha_from_pulse(PlacedObject *object);
void placed_object_scroll_relative_to_actor(ActorScrollMesh *object);
void placed_object_update_boiler_lift(PlacedObject *object);
void placed_object_rotate_mesh_from_neighbors(NeighborRotationMesh *mesh);
void placed_object_rock_xz(PlacedObject *object);
void placed_object_update_health_pickup(PlacedObject *object);
void placed_object_update_group_visibility(PlacedObject *object);
void placed_object_update_flame_mesh(FlameMeshObject *object);
void placed_object_update_linked_scroll(LinkedScrollMesh *object);
void placed_object_animate_wavy_texture(TextureWaveMesh *object);
void placed_object_update_marker(PlacedObject *object);
void placed_object_rebound_x(PlacedObject *object);
void placed_object_bind_rotating_texture_pairs(void *object);
void placed_object_animate_scrolling_texture(PlacedObject *object);
void placed_object_update_linked_angle_bits(LinkedTileScroll *object);
void placed_object_update_cog_drive(PlacedObject *object);
void placed_object_step_vertical_platform(PlacedObject *object);
void placed_object_move_with_progress_byte(PlacedObject *object);
void placed_object_counterrotate_cog(PlacedObject *object);
void placed_object_rotate_cog(PlacedObject *object);
void placed_object_scroll_with_cog_speed(PlacedObject *object);
void placed_object_bob_y(PlacedObject *object);
void placed_object_animate_deformed_texture(DeformedTextureObject *placedObject);
void placed_object_update_x_spin_wave(PlacedObject *object);
void placed_object_scroll_bound_texture(PlacedObject *object);
void placed_object_update_vertical_door(PlacedObject *object);
void placed_object_swing_to_right_angle(PlacedObject *object);
void placed_object_update_sway(PlacedObject *object);
void placed_object_animate_bobbing_texture(PlacedObject *object);
void placed_object_spring_x(PlacedObject *object);
void placed_object_move_on_activation(PlacedObject *object);
void placed_object_contact_activate_motion(PlacedObject *object, Actor *actor);
void placed_object_update_proximity_tilt(PlacedObject *object);
void placed_object_update_harbour_yaw(PlacedObject *object);
void placed_object_update_frontend_clock(FrontEndClockHands *clock);
void placed_object_update_frontend_pendulum(PlacedObject *object);
void placed_object_update_canyon_bob(PlacedObject *object);
void placed_object_activate_pair_fd_fe(PlacedObject *object);
void placed_object_update_paddock_spinner(PlacedObject *object);
void placed_object_follow_surface_height(PlacedObject *object);
void placed_object_update_jitter_tilt(PlacedObject *object);
void placed_object_start_texture_scroll(PlacedObject *object);
void placed_object_update_y_door_mode_3(PlacedObject *object);
void placed_object_update_55_noop(PlacedObject *object);
void placed_object_interpolate_packed_path(PlacedObject *object);
void placed_object_spin_x(PlacedObject *object);
void wave_surface_update_vertices(PlacedObject *water);
void placed_object_bob_and_sway(PlacedObject *object);
void placed_object_spin_in_state_3(PlacedObject *object);
void placed_object_rotate_texture(TextureRotationMesh *object);
void placed_object_delayed_fade_out(PlacedObject *object);
void placed_object_update_four_panel_door(DoorPanel *object);
void placed_object_bob_and_sink(PlacedObject *object);
void placed_object_contact_start_sink(PlacedObject *object, Actor *actor);
void placed_object_follow_camera_arc(PlacedObject *object);
void placed_object_raise_and_hide(PlacedObject *object);
void placed_object_slide_paired_z(PlacedObject *object);
void placed_object_update_motion_with_sound(PlacedObject *object);
void placed_object_move_between_points(PlacedObject *object);
void placed_object_update_71_noop(PlacedObject *object);
void placed_object_update_drop_and_return(PlacedObject *object);
void placed_object_move_to_target(void *object);
void placed_object_approach_spin_rates(f32 *object);
void placed_object_interpolate_morph_frames(PlacedObjectMorph *object);
void placed_object_spring_z(PlacedObject *object);
void placed_object_update_proximity_hinge(ProximityHinge *object);
void placed_object_spring_y(PlacedObject *object);
void placed_object_update_y_door_mode_0(PlacedObject *object);
void placed_object_update_z_door(PlacedObject *object);
void placed_object_animate_vertex_transform(VertexGroupMesh *object);
void placed_object_copy_position_by_id(PlacedObject *object);
void placed_object_set_flag_by_camera_z(CameraZFlags *object);
void placed_object_fade_by_camera_distance(PlacedObject *object);
void placed_object_follow_actor_12(PlacedObject *object);

/* The update and contact callbacks of each kind of placed object, and whether contact is tested for all actors. */
PlacedObjectBehavior gPlacedObjectBehaviors[89] = {
    { NULL, NULL, 0 },
    { placed_object_update_lift, placed_object_contact_lift, 0 },
    { placed_object_update_lift, NULL, 0 },
    { placed_object_update_sliding_door, placed_object_contact_door, 0 },
    { placed_object_spin_y, NULL, 0 },
    { placed_object_tilt_x_from_contact, placed_object_contact_tilt, 0 },
    { placed_object_lower_on_contact, NULL, 0 },
    { placed_object_shake_and_drop, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_cavern_rotation_and_scroll, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_cavern_mesh_motion, NULL, 0 },
    { placed_object_alpha_from_pulse, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_scroll_relative_to_actor, NULL, 0 },
    { placed_object_update_boiler_lift, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_rotate_mesh_from_neighbors, NULL, 0 },
    { placed_object_rock_xz, NULL, 0 },
    { NULL, NULL, 0 },
    { placed_object_update_health_pickup, NULL, 0 },
    { placed_object_update_group_visibility, NULL, 0 },
    { NULL, NULL, 1 },
    { (void (*)(PlacedObject *))placed_object_update_flame_mesh, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_linked_scroll, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_animate_wavy_texture, NULL, 0 },
    { placed_object_update_marker, NULL, 0 },
    { placed_object_rebound_x, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_bind_rotating_texture_pairs, NULL, 0 },
    { placed_object_animate_scrolling_texture, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_linked_angle_bits, NULL, 0 },
    { placed_object_update_cog_drive, NULL, 0 },
    { placed_object_step_vertical_platform, NULL, 0 },
    { placed_object_move_with_progress_byte, NULL, 0 },
    { placed_object_counterrotate_cog, NULL, 0 },
    { placed_object_rotate_cog, NULL, 0 },
    { placed_object_scroll_with_cog_speed, NULL, 0 },
    { placed_object_bob_y, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_animate_deformed_texture, NULL, 0 },
    { NULL, NULL, 0 },
    { placed_object_update_x_spin_wave, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_scroll_bound_texture, NULL, 0 },
    { placed_object_update_vertical_door, NULL, 0 },
    { placed_object_swing_to_right_angle, NULL, 0 },
    { placed_object_update_sway, NULL, 0 },
    { placed_object_animate_bobbing_texture, NULL, 0 },
    { placed_object_spring_x, NULL, 0 },
    { placed_object_move_on_activation, placed_object_contact_activate_motion, 0 },
    { placed_object_update_proximity_tilt, NULL, 0 },
    { placed_object_update_harbour_yaw, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_frontend_clock, NULL, 0 },
    { placed_object_update_frontend_pendulum, NULL, 0 },
    { placed_object_update_canyon_bob, NULL, 0 },
    { placed_object_activate_pair_fd_fe, NULL, 0 },
    { placed_object_update_paddock_spinner, NULL, 0 },
    { placed_object_follow_surface_height, NULL, 0 },
    { placed_object_update_jitter_tilt, NULL, 0 },
    { placed_object_start_texture_scroll, NULL, 0 },
    { placed_object_update_y_door_mode_3, placed_object_contact_door, 0 },
    { placed_object_update_55_noop, NULL, 0 },
    { placed_object_interpolate_packed_path, NULL, 0 },
    { placed_object_spin_x, NULL, 0 },
    { wave_surface_update_vertices, NULL, 1 },
    { placed_object_bob_and_sway, NULL, 0 },
    { placed_object_spin_in_state_3, NULL, 0 },
    { placed_object_follow_transformed_point, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_rotate_texture, NULL, 0 },
    { placed_object_delayed_fade_out, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_four_panel_door, NULL, 0 },
    { placed_object_bob_and_sink, placed_object_contact_start_sink, 0 },
    { placed_object_follow_camera_arc, NULL, 0 },
    { placed_object_raise_and_hide, NULL, 0 },
    { placed_object_slide_paired_z, NULL, 0 },
    { placed_object_update_motion_with_sound, NULL, 0 },
    { placed_object_move_between_points, NULL, 0 },
    { placed_object_update_71_noop, NULL, 0 },
    { placed_object_update_drop_and_return, placed_object_contact_lift, 0 },
    { placed_object_spin_z, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_move_to_target, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_approach_spin_rates, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_interpolate_morph_frames, NULL, 0 },
    { placed_object_spring_z, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_update_proximity_hinge, NULL, 0 },
    { placed_object_spring_y, NULL, 0 },
    { placed_object_update_y_door_mode_0, placed_object_contact_door, 0 },
    { placed_object_update_z_door, placed_object_contact_door, 0 },
    { (void (*)(PlacedObject *))placed_object_animate_vertex_transform, NULL, 1 },
    { placed_object_copy_position_by_id, NULL, 0 },
    { (void (*)(PlacedObject *))placed_object_set_flag_by_camera_z, NULL, 0 },
    { placed_object_fade_by_camera_distance, NULL, 0 },
    { placed_object_follow_actor_12, NULL, 0 },
    { NULL, NULL, 0 }, /* 87: beyond the largest id in the data; by fit */
    { NULL, NULL, 0 }, /* 88: by fit */
};
