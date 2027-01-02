# US GAME unit-owned initialized data

[Data layout index](README.md)

These units define their complete `.data` section in their own source. Units
that still contain `GLOBAL_ASM` functions can own their data too: the retained
assembly references the C definitions by symbol. `./conker data-owners` lists
the extents the rules below fix.
Each section is placed by a `.game_rodata_<unit>_data` INFO output section in
`config/game/us-rodata.ld`; the GAME data image takes the bytes from the linked
object. The method and the first unit are described in
[game_185560_data.md](game_185560_data.md).

## Ownership

The GAME data image holds every object's `.data` in link order, then every
object's `.rodata` in the same order. IDO aligns each object's `.data` to 16
bytes. A unit's extent is therefore fixed when:

- the previous unit's last referenced address leaves only one 16-byte boundary
  before this unit's first referenced address, which becomes the start;
- this unit's last referenced address leaves only one 16-byte boundary before
  the next unit's first referenced address, which becomes the end; and
- every referenced address in the extent is referenced only by this unit.

Bytes between the last object and the end are zero (object alignment).

An extent with only one end fixed by these rules may also be owned (maintainer
ruling 2026-12-12, one end fixed): the open end goes at the nearest 16-byte
boundary that keeps only the unit's own defined objects inside, and globals
that other units read beyond it stay `extern`.

One extent with neither end fixed is owned by a maintainer ruling of 2026-12-23,
which covers that unit only: `chapter_tasks`'s 204-entry resource descriptor table
at `0x80087430`-`0x80088420`, marked "(partial)" below. Both ends sit at the
nearest 16-byte boundaries. The grounds are that no other matched unit names an
address in the table, and that it holds exactly 204 records of 20 bytes, which
`chapter_tasks` indexes with a bound of 204. Before it, the string
`"<NO TASK NAME SET!>"` ends at `0x80087427`; a following definition in the same
object would sit at `0x80087428`, so the table most likely starts a new object
at `0x80087430`, but an unreferenced eight-byte object at `0x80087428` is not
excluded. After it, the handler tables at `0x80088420` have no proven owner
and are defined in the data file `game_data_80088420.c`
([GAME data files](game_data_files.md)). Other data with neither end fixed
still needs a ruling of its own.

A second ruling of 2026-12-23 covers tables whose original source file cannot
be determined: each may be defined in a data-only C file of its own under
`src/game/data/`, marked "original file unknown", with real types and one
file per contiguous piece. No unit boundary changes with it. The files and
their evidence are in [GAME data files](game_data_files.md).

A ruling of 2026-12-24 extends that to one block that no code addresses
directly, `0x8008D690`-`0x8008F83F`: `joint_emitter_presets` reaches it only through the
16 pointers of its own table `D_8008D5E0`. It has a typed data file with the
limits of that evidence in its header comment. The ruling covers this block
only.

| Unit | Extent | Payload | Objects |
| --- | --- | --- | --- |
| `level_model_and_collision` | `0x80082B20`-`0x80082B40` | 20 | five-entry scene asset-list table |
| `level_camera_callbacks` | `0x80082B40`-`0x80082BB0` | 108 | 27-entry scene callback table |
| `save_slots_and_settings` | `0x80082BB0`-`0x80082BD0` | 17 (20) | two flag bytes, two unreferenced words and a slot-table pointer |
| `effect_reset_callbacks` | `0x80082BD0`-`0x80082BE0` | 8 | two `func_150089D0` callbacks |
| `zone_lights_and_ground_sprites` (partial) | `0x80082BE0`-`0x80082D90` | 428 | four packed index groups, an 89-entry callback table, an 8-entry callback table and three `f32` table pointers into later `.rodata` |
| `level_effect_setup` | `0x80082D90`-`0x80082E30` | 152 | 38-entry scene initializer table |
| `zone_effect_setup` | `0x80082E30`-`0x80082F80` | 328 | object-type dispatch table, a six-byte frame initializer and five sub-type callback tables |
| `font_loading` | `0x80082F80`-`0x80082F90` | 8 | one ROM range |
| `game_main_loop` (partial) | `0x80082F90`-`0x80082FA0` | 1 (4) | `func_150198FC`'s static `s8` frame counter, 0 |
| `actor_vertex_colors` | `0x80084040`-`0x80084060` | 20 | five colour-ramp pointers into its `.rodata` |
| `controller_rumble_and_saves` | `0x80084060`-`0x80084070` | 9 (12) | `u8[4]` `{0, 1, 2, 3}` and two flag bytes |
| `cutscene_tracks` | `0x80084070`-`0x80084100` | 136 | two `s8` load keys and eight ROM-range records |
| `cutscene_spawn_binding` | `0x80084100`-`0x80084110` | 4 | one callback of `func_1501D348`; the owner is strong, not proven |
| `cutscene_events` (partial) | `0x80084110`-`0x80084160` | 74 (76) | two RGB colours, four local initializers of `func_1502460C` and one of `func_150265CC` |
| `actor_draw_and_pose` | `0x80084160`-`0x800841C0` | 88 | two display lists |
| `actor_attachments` (partial) | `0x800841C0`-`0x80084230` | 100 | 25-entry node callback table |
| `slingshot_bands` (partial) | `0x80084350`-`0x80084380` | 48 | one display list |
| `actor_look_targets` | `0x80084380`-`0x80084410` | 137 (140) | 24 animation-list pointers into its `.rodata`, an eight-word frame initializer, a ring index and five motion offsets |
| `model_resources` | `0x80084410`-`0x80084430` | 20 | five model-group pointers into its `.rodata` |
| `detached_parts` | `0x80084430`-`0x80084480` | 72 | six three-entry state tables |
| `task_list` (partial) | `0x80084480`-`0x800844B0` | 34 (36) | `s16` flag, `func_1503F9F0`'s static `s16` countdown 5, two `s32` and three byte state words, the string `"ERROR"` |
| `display_list_checker` (partial) | `0x800844B0`-`0x800848C0` | 1,028 | 256-entry display-list command handler table, one `s32` |
| `font8x12` (partial) | `0x800848D0`-`0x80085930` | 4,192 | 80 glyph characters, an unreferenced two-command display list, the 4,096-byte font texture |
| `text_layout_and_draw` (partial) | `0x80085930`-`0x800859A0` | 104 | 95-character glyph map, glyph bitmap and metric buffer pointers |
| `hud_layouts_and_ring_buffer` (partial) | `0x800859E0`-`0x80085CE0` | 756 | 92 HUD selector records, the `"%s%s"`-prefixed conversion buffer, `func_15043384`'s static `s32` frame counter, 0 |
| `collision_queries_and_triggers` (partial) | `0x80085E80`-`0x80085EA0` | 32 | work and completion callback tables |
| `fixed_inverse_trig` | `0x80085EC0`-`0x80085FD0` | 262 (264) | three `u16` interpolation tables |
| `vector_math` | `0x80085FD0`-`0x80085FF0` | 28 | seven `f32` arcsine constants |
| `quaternion_math` | `0x80085FF0`-`0x80086000` | 12 | `s32[3]` next-axis cycle `{1, 2, 0}` |
| `actor_and_player_updates` (partial) | `0x80086000`-`0x800860C0` | 192 | one `s32` that `actor_reset` clears, two two-entry tables of level callbacks and the 43-entry table of interaction state callbacks |
| `actor_movement_combat_and_animation` (partial) | `0x800860C0`-`0x80086100` | 52 | three six-entry selection tables, four morph offsets |
| `player_aim_and_actions` | `0x80086100`-`0x80086110` | 8 | `s32[2]` `{57, 53}`: the initializer of the local `voices` array in `func_15065A5C` |
| `projectile_effect_dispatch` | `0x80086110`-`0x80086150` | 60 | 15-entry callback table |
| `actor_animation_events` | `0x80086150`-`0x80086730` | 1496 | four handler tables (111, 60, 165 and 37 entries) and one unreferenced word |
| `actor_script_commands` (partial) | `0x80086730`-`0x80086AA0` | 880 | 214-entry script command table and a three-entry default script table |
| `player_death_and_respawn` (partial) | `0x80086B80`-`0x80086BA0` | 32 | one display list |
| `player_idle` | `0x80086BA0`-`0x80086C60` | 188 | 33 frame-sequence pointers, 11 byte-string pointers and `s32[3]` target groups |
| `actor_hit_spheres` | `0x80086C60`-`0x80086C90` | 48 | 12 collision-sphere list pointers |
| `actor_spawning_and_shots` | `0x80086C90`-`0x80087240` | 1452 | five hit filters, two unreferenced zero words, six model-list pointers and 175 command-list records |
| `actor_animation_model` | `0x80087240`-`0x80087260` | 28 | seven model-group pointers |
| `path_node_search` (partial) | `0x80087290`-`0x800872A0` | 13 (16) | two `s16` header fields and two `u8` point indices |
| `path_racing_and_bots` (partial) | `0x800872A0`-`0x80087390` | 228 | record pointer, eight five-entry tables indexed by `D_800E0BD0`, a 5x3 range table, `func_1508DC24`'s counter, two byte tables and a count |
| `hud_gauges_timer_and_radar` (partial) | `0x80087390`-`0x800873D0` | 60 | one display list, the four-byte initializer of the local `bars` array in `func_150918EC` (`0x800873B0`) and four byte tables |
| `sprite_drawing` (partial) | `0x800873D0`-`0x80087410` | 64 | two display lists |
| `chapter_tasks` (partial) | `0x80087430`-`0x80088420` | 4,080 | 204 twenty-byte resource descriptors: name, packed id, two `u16` fields and two dependency-list pointers into the unit's `.rodata` (ruling of 2026-12-23) |
| `animation_joint_matrices` (partial) | `0x80088540`-`0x800885B0` | 108 | 17 state words and an unreferenced five-entry handler table |
| `random_and_approximate_length` (partial) | `0x800885B0`-`0x800885C0` | 8 | `s64` random seed |
| `event_script_interpreter` (assembly) | `0x800885C0`-`0x800886E0` | 284 | six dispatch tables of the event script interpreter: 5 entries, 7 + 7 + 7 operand-mode handlers, 31 operations, 14 native functions; defined in `src/game/events/event_script_interpreter.s` |
| `windmill_camera_and_death_drips` (partial) | `0x800886E0`-`0x800886F0` | 8 | one entry-list record |
| `effects/pipeexplode` (partial) | `0x80088700`-`0x80088710` | 6 (8) | `s16[3]` particle kinds |
| `camera_update_barn_inside` (partial) | `0x80088710`-`0x80088720` | 4 | `s32` 999 |
| `beam_quad_and_debris_callbacks` (partial) | `0x80088740`-`0x80088750` | 4 | one `s32` sound id |
| `heavy_footstep` | `0x80088750`-`0x80088760` | 4 | one pointer, stored by `projection_footsteps_and_sparks` |
| `tether_lines` (partial) | `0x80088760`-`0x800887D0` | 112 | callback tables and two unreferenced display lists |
| `actor_mark_8_and_drips_4` | `0x800887D0`-`0x800887E0` | 12 | zero vector |
| `actor_mark_9_and_drips_5` | `0x800887E0`-`0x800887F0` | 12 | zero anchor vector |
| `cog_land_gears` | `0x800887F0`-`0x80088800` | 8 | an unreferenced zero word and the `s32` ambience flag |
| `camera_update_dino_arena` | `0x80088800`-`0x80088810` | 4 | zero word |
| `dino_arena_texture_swings` | `0x80088810`-`0x80088820` | 8 | pointer pair into `0x80090230` |
| `impact_ring_and_stomp` (partial) | `0x80088820`-`0x80088870` | 72 | count/pointer pair, two unreferenced display lists, callback tables |
| `fading_beam_and_arena_particles` | `0x80088870`-`0x80088890` | 24 | emitter word, five `f32` angle offsets |
| `poo_boss_and_cutscene_markers` | `0x80088890`-`0x800888A0` | 16 | four `s32` scroll offsets |
| `captions` (partial) | `0x800888A0`-`0x800888C0` | 24 | entry and per-state callback tables |
| `camera_update_u_bend` (partial) | `0x800888C0`-`0x800888F0` | 36 | nine `f32` colour channels |
| `multiplayer_volcano_race` (partial) | `0x80088900`-`0x80088910` | 8 | pointer pair into `0x80090230` |
| `cutscene_rings` | `0x80088910`-`0x80088950` | 60 | one-entry beam parameter tables |
| `canyon_rocket_and_objects` | `0x80088950`-`0x80088960` | 16 | two 8-byte lookups |
| `explosion_aftermath` | `0x80088960`-`0x80088980` | 24 | two `f32[3]` base and range tables |
| `camera_update_outside_molehole` | `0x80088990`-`0x800889E0` | 80 | five four-entry colour and id tables |
| `shot_tracer` | `0x800889E0`-`0x80088A00` | 32 | one unreferenced display list |
| `molehole_tracers` | `0x80088A00`-`0x80088A10` | 8 | an unreferenced zero word and the `s32` state flag |
| `tracer_beam_vertices_and_impact` (partial) | `0x80088A10`-`0x80088A20` | 4 | callback table |
| `tracer_streams_and_blasts` | `0x80088A20`-`0x80088A90` | 101 (104) | three callback tables (3, 2 and 2 entries), eight line segment pointers, then the initializers of five local arrays: `s32[2]` `{4, 5}` (`func_150E7290`), `u8[1]` `{0x44}` (`func_150E75A0`), two `s32[3]` lists (`func_150E76D0`) and the pair `{25, 72}` (`func_150E8930`) |
| `camera_update_tank_factory` | `0x80088A90`-`0x80088AA0` | 4 | zero flag |
| `tank_factory_shot_tests` | `0x80088AA0`-`0x80088AD0` | 48 | four- and eight-entry id tables |
| `green_vapor_and_actor_tint` | `0x80088AD0`-`0x80088B00` | 36 | nine `f32` colour channels |
| `lightning_beam_and_actor_glow` (partial) | `0x80088B00`-`0x80088B10` | 6 (8) | `u16[3]` weights |
| `drifting_models` (partial) | `0x80088B20`-`0x80088B40` | 28 | two choice records, one-entry callback table |
| `horror_intro_drift_requests` | `0x80088B40`-`0x80088B50` | 5 (8) | two zero `u8` flags, each 4-byte aligned by IDO |
| `damage_release_and_cutscene_gun` | `0x80088B50`-`0x80088B60` | 1 (4 word-rounded) | `u8` 23 |
| `twin_jets_zone_lights_and_million_display` (partial) | `0x80088B60`-`0x80088B70` | 1 (4) | `u8` flag |
| `gun_slot_3` (partial) | `0x80088B80`-`0x80088B90` | 1 (4) | `u8` 9 |
| `gun_slot_2` | `0x80088B90`-`0x80088BA0` | 5 (8) | two `u8` 9, each 4-byte aligned by IDO |
| `gun_slot_5` | `0x80088BA0`-`0x80088BB0` | 1 (4) | `u8` 9 |
| `shotgun` | `0x80088BB0`-`0x80088BC0` | 1 (4) | `u8` 9 |
| `multiplayer_heist` | `0x80088BC0`-`0x80088BD0` | 5 (8) | five-byte copy source |
| `muzzle_flash_geometry` | `0x80088BD0`-`0x80088BE0` | 16 | four-entry kind table |
| `electric_arcs` | `0x80088BE0`-`0x80088C50` | 100 | two unreferenced display lists, four callback tables |
| `swinging_lamp` | `0x80088C50`-`0x80088C60` | 16 | two dispatch descriptors |
| `line_emitters_and_twin_smoke` (partial) | `0x80088C60`-`0x80088C70` | 12 | one- and two-entry callback tables |
| `ground_shadows` (partial) | `0x800890C0`-`0x80089120` | 96 | one unreferenced display list |
| `ground_queries_and_spatial_tree` | `0x80089120`-`0x80089130` | 4 | `u8[4]` flags |
| `sky_render` (partial) | `0x80089130`-`0x80089200` | 206 (208) | `s32[7][5]` id table, its seven row pointers, five view callbacks, `func_15111AF4`'s five local array initializers |
| `placed_object_update_and_draw` | `0x80089200`-`0x80089260` | 88 | an unread aiming record of uncertain original ownership, `func_15112520`'s static `s16` sound delay, two zero words for alignment in the combined unit, four per-view draw-list pointers and two per-frame matrix pointers |
| `placed_object_target_motion` (partial) | `0x80089260`-`0x80089320` | 192 | sixteen rows of six `s16`: the sounds of each sound set |
| `camera_swim_and_follow` (partial) | `0x800894C0`-`0x800894E0` | 20 | `f32` pitch, an unreferenced zero word, `Vec3f` offset |
| `camera/camera_camera` | `0x800894E0`-`0x800894F0` | 12 | `u16[2][3]` ids |
| `camera_angle_offsets` | `0x800894F0`-`0x80089520` | 40 | two five-value `f32` rows |
| `camera_commands` | `0x80089520`-`0x80089550` | 48 | counter, two `s32[4]`, `Vec3f` |
| `camera_fixed_point` | `0x80089550`-`0x80089560` | 2 | `s16` count; the second object of the former `camera_commands` ([boundary](../boundaries/game/game_object_seams.md)) |
| `camera_free_and_menu` (partial) | `0x80089560`-`0x80089590` | 48 | three zero `f32[4]` |
| `camera_obstacle_scan` (partial) | `0x80089590`-`0x800895C0` | 36 | four 8-byte records, `f32` distance |
| `level_camera_updates` (partial) | `0x80089670`-`0x80089700` | 144 | 36-entry update table |
| `sprite_effects` | `0x80089700`-`0x800898B0` | 420 | two unreferenced display lists, seven particle callback tables |
| `model_effects` | `0x800898B0`-`0x80089A20` | 364 | twelve particle callback tables |
| `effects/blood` | `0x80089A20`-`0x80089BC0` | 412 | 20 id-list pointers, twelve callback tables, four kind groups |
| `mesh_effects` | `0x80089BC0`-`0x80089C70` | 164 | two unreferenced display lists, four callback tables |
| `quad_and_beam_effects` | `0x80089C70`-`0x80089F90` | 800 | effect callback tables, two unreferenced display lists, hook and event tables |
| `flare_beams` | `0x80089F90`-`0x8008A080` | 236 | visibility, release and event tables, one id pair |
| `ground_effects_and_render_helpers` | `0x8008A080`-`0x8008A1D0` | 332 | one zero word, the twelve effect selector callbacks of the actor models, 20 effect handler records, twelve unreferenced zero bytes, nine rows of four RGB shades |
| `trail_effects` | `0x8008A1D0`-`0x8008A3E0` | 520 | two unreferenced display lists, seven callback tables |
| `trail_motion` | `0x8008A3E0`-`0x8008A470` | 132 | five callback tables |
| `timed_effects` | `0x8008A470`-`0x8008AA00` | 1,424 | two unreferenced display lists, six callback tables |
| `arc_point_callbacks` | `0x8008AA00`-`0x8008AA70` | 104 | 26-entry callback table |
| `actor_start_effects` | `0x8008AA70`-`0x8008AC60` | 488 | 58-entry action table, signal and query tables, 50 pointers into `.rodata` |
| `particle_spread_and_emission` | `0x8008AC60`-`0x8008AC70` | 4 | one-entry colour callback table |
| `screen_effects` | `0x8008AC70`-`0x8008AD30` | 184 | two unreferenced display lists, two callback tables |
| `action_markers` | `0x8008AD30`-`0x8008AD40` | 16 | one unreferenced display list |
| `line_effects_and_sparking_walls` | `0x8008AD40`-`0x8008AD60` | 24 | one unreferenced display list |
| `model_animation_effects` | `0x8008AD60`-`0x8008ADD0` | 112 | two unreferenced display lists, four callback tables |
| `actor_state_effect_update` | `0x8008AFD0`-`0x8008B040` | 112 | 23-entry callback table, five rule pointers |
| `actor_water_state_and_bubbles` | `0x8008B040`-`0x8008B050` | 2 (4) | `u16` id pair `{0x3B, 0x3C}` |
| `flat_quad_update` | `0x8008B050`-`0x8008B080` | 48 | two unreferenced display lists, update and action tables |
| `colored_trails` (partial) | `0x8008B080`-`0x8008B090` | 12 | update and action callback tables |
| `lights_and_zone_actions` (partial) | `0x8008B090`-`0x8008B0D0` | 60 | 12-entry and 3-entry callback tables |
| `effects/colourframebuffer` | `0x8008B0D0`-`0x8008B0F0` | 32 | three callback tables |
| `effects/light` | `0x8008B0F0`-`0x8008B390` | 660 | eleven callback tables |
| `camera_shake_effect` | `0x8008B390`-`0x8008B3A0` | 12 | two callback tables |
| `expanding_quads` | `0x8008B3A0`-`0x8008B3E0` | 56 | one display list |
| `triple_strips` | `0x8008B3E0`-`0x8008B480` | 152 | six vertices and one display list |
| `effect_dispatch_and_lifetime` | `0x8008B480`-`0x8008CB70` | 5872 | two display lists, the 104-record class table, two callback tables, a 70-entry resource pointer table and a three-entry callback table |
| `particle_emitters_and_sprites` | `0x8008CB70`-`0x8008CC20` | 165 (168) | two display lists, a nine-entry callback table, four 11-byte tables, two `f32[3]` and a `u8[3][3]` |
| `particle_rings_and_actor_bursts` | `0x8008CC20`-`0x8008CC30` | 3 (4) | `u8[3]` `{0x45, 0x53, 0x68}`: the initializer of the local `colors` array in `func_151718F0` |
| `ground_decals` | `0x8008CC30`-`0x8008CC70` | 64 | two display lists |
| `level_fog` | `0x8008CC70`-`0x8008CD00` | 144 | nine 16-byte output settings |
| `level_scenery_callbacks` | `0x8008CD00`-`0x8008CD90` | 132 | a byte other units read, a 27-entry callback table, an unreferenced zero word and two two-entry draw callback tables |
| `tumbling_strips` | `0x8008CD90`-`0x8008CEB0` | 280 | six vertices and four display lists |
| `ground_sprite_rendering` | `0x8008CEB0`-`0x8008CFF0` | 312 | two counters, a six-entry creator table, a 5x8 choice table and one display list |
| `flare_sprites` | `0x8008CFF0`-`0x8008D010` | 30 (32) | an `f32[3]` position, a two-entry position table and three byte pairs |
| `fades_flashes_and_wipes` | `0x8008D010`-`0x8008D050` | 64 | a six-byte colour pair and one display list |
| `wave_surface_motion` | `0x8008D050`-`0x8008D0B0` | 96 | four 24-byte presets |
| `creature_flock_models` | `0x8008D0B0`-`0x8008D3E0` | 812 | 14 56-byte wave records in two tables and seven pointers into `.rodata` |
| `projected_shadows` | `0x8008D3E0`-`0x8008D4F0` | 264 | a word, a viewport, eight cube corners, two display lists, an unreferenced zero pair and two ten-entry callback tables |
| `radial_spikes` (partial) | `0x8008D4F0`-`0x8008D580` | 140 | two display lists, a four-vertex quad and the degrees-to-radians `f32` static of `func_15187D6C` |
| `motion_trails` (partial) | `0x8008D580`-`0x8008D5A0` | 24 | three two-entry callback tables |
| `flare_beam_joint_attachment` (partial) | `0x8008D5A0`-`0x8008D5B0` | 16 | four-entry callback table |
| `display_list_debris` | `0x8008D5B0`-`0x8008D5C0` | 16 | two index pairs |
| `effect_queue` | `0x8008D5C0`-`0x8008D5D0` | 12 | callback table |
| `moving_puff` | `0x8008D5D0`-`0x8008D5E0` | 8 | callback table |
| `joint_emitter_presets` (partial) | `0x8008D5E0`-`0x8008D630` | 80 | 16 pointers to 12-byte records in the data file `game_data_8008D690.c`, two two-entry callback tables |
| `character_fire` (partial) | `0x8008D630`-`0x8008D680` | 80 | 19 pointers to 0x50-byte records in an earlier unit's `.rodata`, one-entry callback table |
| `actor_surface_effect` (partial) | `0x8008F840`-`0x8008F870` | 40 | two four-entry handler tables and the two-entry table that points at them |
| `effects/characterflamethrower` (partial) | `0x8008F870`-`0x8008F8D0` | 88 | 15 callback tables and a three-id group |
| `ground_bits_ring` (partial) | `0x8008F8D0`-`0x8008F8E0` | 2 (4) | `u8[2]` `{0x80, 0x80}` |
| `sparks_and_particle_streams` | `0x8008F8E0`-`0x8008F900` | 20 | two-entry callback table, four `u8[3]` colours |
| `framebuffer_pulse` | `0x8008F900`-`0x8008F910` | 12 | one-entry and two-entry callback tables |
| `lightning_bolts` | `0x8008F910`-`0x8008F970` | 96 | two display lists and five callback tables |
| `scatter_effect` (partial) | `0x8008F970`-`0x8008F980` | 16 | four-entry emit callback table |
| `joint_dust_pair` (partial) | `0x8008FAD0`-`0x8008FAF0` | 24 | two `Vec3f` offsets |
| `effects/holtenrope` | `0x8008FAF0`-`0x8008FB80` | 132 | state, update and render callback tables, two display lists, two callback tables |
| `actor_pair_strand` | `0x8008FB80`-`0x8008FB90` | 5 (8) | two `u8` 1, each 4-byte aligned by IDO |
| `projectile_and_linked_trails` (partial) | `0x8008FB90`-`0x8008FBA0` | 16 | two callback tables with the same two selectors |
| `vehicle_and_projectile_effects` | `0x8008FBA0`-`0x8008FBC0` | 24 | the initializers of two local three-element arrays in `func_151BBA9C` |
| `life_pickup_and_lives_display` | `0x8008FBC0`-`0x8008FBD0` | 3 (4) | three selector bytes `{4, 2, 3}` |
| `bullet_motion_and_hits` | `0x8008FBD0`-`0x8008FC10` | 56 | six-entry callback table, eight sound/range pairs |
| `effects/effects_sight` | `0x8008FC10`-`0x8008FC30` | 28 | four-entry callback table, two unreferenced zero words, four colour bytes |
| `joint_strands_and_ground_tracks` (partial) | `0x8008FC30`-`0x8008FC40` | 12 | position callback table |
| `particle_lists` | `0x8008FC40`-`0x8008FC70` | 44 | eight callback tables |
| `gunfire_and_explosion_effects` (partial) | `0x8008FC70`-`0x8008FCA0` | 44 | seven-entry callback table and two two-entry pointer tables |
| `follow_trails` | `0x8008FCA0`-`0x8008FCC0` | 20 | three callback tables |
| `rumble_effects` | `0x8008FCC0`-`0x8008FCD0` | 4 | one-entry callback table |
| `liquid_effects` | `0x8008FCD0`-`0x8008FD70` | 156 | three 13-entry callback tables |
| `menu_and_match_flow` (partial) | `0x8008FEF0`-`0x8008FFC0` | 208 | menu counters and flags, nine RGB page colours, four `s8` row offsets, four menu selector bytes, `func_151E43DC`'s static `s8` stick position, and the per-mode byte and `f32` tables of `func_151E6C1C` |
| `menu_and_hud_draw` (partial) | `0x8008FFC0`-`0x80090150` | 392 | two 13-entry mode callback tables, a display list, a sprite record, digit and power-of-ten tables, `func_151EB06C`'s static `s8` frame counter, `func_151EC3E8`'s static `u8` fade and sprite-id tables, two display lists, a resource pointer and a second sprite record |

`actor_state_effect_update` does not meet the end rule on references alone: its last
referenced address is `0x8008B02C`. The five-entry table there points at the
unit's own rule arrays at `0x800A62E0`-`0x800A6350` and fills the extent to
`0x8008B040`, the first address referenced by `actor_water_state_and_bubbles`.

Payload sizes are rounded up to whole words, as the linker scripts require.
Trailing zeros inside a table (for example the last word of `effect_queue`)
are counted as alignment.

`task_list` does not meet the start rule on references alone; ownership fixes
it. `func_1503EF4C` (`detached_parts`) reads `D_8008446C[2]` = `0x80084474`
(`lw %lo(D_8008446C)($v0)` with `$v0` = hi + `a0`*4; `li a0,2` at `0x1503F190`
and `0x1503F300`). The ROM words there are {0, 0, `0x800988FC`}, the sixth of
six 12-byte tables at stride `0xC` from `0x80084430`, so the 16-byte block at
`0x80084470` belongs to `detached_parts` and cannot start this unit.
`func_1503F9F0` reads its countdown at `0x80084484` as a function-scope static
(score 0; the `extern` and file-scope forms score 1785), and `D_80084480`
shares that 16-byte block, so the half-word at `0x80084480` that `game_main_loop`
and `camera_camera` test is defined by the same object file, as its first
definition. The end is fixed by content: `"ERROR\0"` occupies
`0x8008449C`-`0x800844A1` and `display_list_checker`'s callback table starts at
`0x800844B0`.

`game_main_loop` starts at `0x80082F90`, where `font_loading`'s placed extent ends.
`func_150198FC` reads and writes the byte there (`lb`/`sb %lo(D_80082F90)` at
`0x150199E0`-`0x15019B08` in the reference) as a function-scope static: the
static scores 0 apart from relocations, the `extern` form scores 1285. The ROM
words `0x80082F90`-`0x80082FA7` are zero. `D_80082FA0` and `D_80082FA4` are
also used by `zone_effect_setup`, `impact_ring_and_stomp`, `model_effects` and `bullet_motion_and_hits`, and
`view_render_setup` reads `0x80082FA8`, so the end is placed at the first 16-byte
boundary. The two words at `0x80082FA0` are defined in the data file
`game_data_80082FA0.c` ([GAME data files](game_data_files.md)); whether they
belong to this object stays open.

`placed_object_update_and_draw` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): its last referenced address is `0x80089250` and
`placed_object_target_motion`'s first is `0x80089260`. `sky_render`'s last reference is
`0x800891FC`, so references alone leave the start anywhere from `0x80089200` to
`0x80089230`. `func_15112520` keeps its sound delay at `0x80089234` as a
function-scope static (`lh`/`sh` in the reference; the static scores 0, the
`extern` form 3545), so the object starts at or before `0x80089230`, the
nearest boundary. The words at `0x80089230`
(`0x001B0000`) and `0x80089238`-`0x8008923F` (zero) are not referenced by native
code. The [separate compilation check](game_unread_data.md#aim-tracking-and-the-draw-list-references)
reproduces the zeros by section alignment. The original variable boundaries
remain open. The twelve unreferenced `f32` values at
`0x80089200`-`0x8008922F` stayed outside under the nearest-boundary rule until
2026-12-24. Together with the two half-words at `0x80089230` they have the shape of one
`AimTrackingParams` record (twelve `f32`, then `u16` sound 27 and delay 0),
so the extent started inside an object. The unit now defines the whole record.
That it is this unit's is strong, not proven, since no code or data word refers
to it ([unread data](game_unread_data.md)). `motion_trails` reads `0x80089240` and
`0x80089250`, and `placed_object_loading` reads `0x80089250`; both keep their `extern`.

`placed_object_target_motion` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `placed_object_update_and_draw`'s last referenced address is `0x80089250` and this
unit's first is `0x80089260`. There stands `D_80089260`, the sounds of each
sound set, which it reads at columns 0, 2, 4 and 5 of a row. Its next
reference, `0x80089320`, shares a 16-byte block with the table at
`0x80089324`, which only `placed_object_texture_animation` reads, so the end is placed at
`0x80089320`, the nearest boundary that keeps only this table inside. The 192
bytes are exactly sixteen rows of six `s16`; no reader bounds the row
(`placed_object_target_motion` takes it from bits 10 and up of a word, `placed_object_sound_and_slide` from a
16-bit field), so the count of 16 is the space up to `0x80089320`.
`placed_object_spring_x_and_rebound`, `placed_object_doors_and_vertices` and `placed_object_sound_and_slide` read the table too and keep
their `extern`: they link after this unit and cannot own bytes before
`0x80089320`. What rests on position is that `placed_object_spin_and_drop`, `placed_object_platform_tilt`,
`placed_object_scroll_and_bob` and `placed_object_spinner`, which link between `placed_object_update_and_draw` and this
unit and refer to nothing here, have no `.data`. The units from `placed_object_spin_and_drop`
to `placed_object_follow_and_sink` are one original object (no code padding between them, one
run of literals at `0x800A2F70`-`0x800A337F`), which makes that certain and
makes this table the first of that object; the tables after it, up to
`0x8008946B`, are in the data file `game_data_80089320.c`
([GAME data files](game_data_files.md)).

`menu_and_match_flow` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): its last referenced address is `0x8008FFBC`, the end of the 12-byte table at
`0x8008FFB0` that `func_151E6C1C` uses as a loop bound (`0x151E72B0`), and
`menu_and_hud_draw`'s first is `0x8008FFC0`. The unit is the
[merge](../boundaries/game/families/game_raw_reconciled_empty_stub_splits.md#merged-object-at-0x1ddc200x1e84b0)
of the former `menu_and_match_flow`, `game_20BDA0` and `game_20F9A0`. While they were
separate, `game_20F9A0` owned only `0x8008FF30`-`0x8008FFC0`; the merge supersedes
that start.

- **Start.** `func_151DDC20` keeps the last stick position at `0x8008FEF4`, and
  its C reproduces the ROM only when that byte is a function-scope static (score
  0; as a global 4200). The object therefore starts at or before `0x8008FEF0`, the
  nearest boundary, where the extent is placed.
- **`0x8008FD70`-`0x8008FEF0` is not this unit's by the rule.** The rule ends
  the extent at `0x8008FEF0`. The 384 bytes before it, from the end of
  `liquid_effects`'s placed extent, are defined in the data file
  `game_data_8008FD70.c` ([GAME data files](game_data_files.md)): original file
  unknown. This unit reads or writes almost all of them, and
  `func_151E51EC` calls `D_8008FDEC[mode]`, a table at `0x8008FDEC` of twelve
  functions, all of this unit, which no other unit reads. If that table is
  defined in this unit's object, the object reaches back to it and everything
  from the table to the static is this unit's; that is a premise the bytes do
  not prove, because a table of a unit's functions can be defined in another
  object. The other possible owners are `options_and_menu_dma`, which reads the three
  23-entry option tables at `0x8008FE54`, `0x8008FE6C` and `0x8008FE84`, and
  `quit_to_title`, which stores to `0x8008FD8C`, `0x8008FD90` and `0x8008FDA4`
  (both link directly before this unit), or an object that holds only data.
  Objects start on 16-byte addresses at `0x8008FE20`, `0x8008FE30`,
  `0x8008FE40` and `0x8008FEF0`, and at every 16-byte address from
  `0x8008FD70` to `0x8008FDE0`, so an object boundary at any of them is not
  excluded. The two `f32` at `0x8008FE1C` and `0x8008FE20` are never read by
  this unit; their readers are `hud_layouts_and_ring_buffer`, `hud_gauges_timer_and_radar` and `menu_and_hud_draw`.
  The other readers from outside (`menu_and_hud_draw` and `actor_spawning_and_shots` for the slot
  table at `0x8008FE44`, `menu_and_hud_draw` for `0x8008FDE8`, `0x8008FE2C` and
  `0x8008FE40`, `save_slots_and_settings` for `0x8008FE30`) link outside the neighbours and
  cannot own any of it. The counts that rest on fit, and the form in which
  `func_151E1214` reads `D_8008FEE4[-team - 1]`, are recorded with the objects
  in the data file and on its page.
- **Other statics.** `func_151DE8F0` needs `0x8008FEFC`, `func_151DF574` needs
  `0x8008FF08`, `0x8008FF24`, `0x8008FF28`, `0x8008FF2C` and `0x8008FF30`, and
  `func_151E43DC` needs `0x8008FF3C` (`lb`/`sb` in the reference; the
  register-promoted store-back after the argument setup only appears for the
  static, which scores 0 apart from relocations, the `extern` form 650).
  `func_151DDC20`, `func_151DE8F0`, `func_151DF574` and `func_151E43DC` are matched
  and hold their statics.
- **Other readers.** `menu_and_hud_draw` reads `0x8008FEF0` and `0x8008FEF8` and keeps
  its `extern` declarations. It links after this unit, and its own `.data` starts at
  `0x8008FFC0`, so it cannot own them.
- **`0x8008FF34`-`0x8008FF3B`.** `func_151E1744` copies the word at `0x8008FF34`
  (four `s8` of -12) into a local. No instruction names `0x8008FF38` (`00020304`),
  but `func_151E2834` reads `0x8008FF37 + D_8008FD88` after counting
  `D_8008FD88` up from 1, so it reads these four bytes.
- **Tables.** Those from `0x8008FF40` to `0x8008FFBB` are referenced only by
  `func_151E6C1C` and `func_151E7DC0`.

`menu_and_hud_draw` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `menu_and_match_flow`'s last referenced address is `0x8008FFBC` and this unit's
first is `0x8008FFC0`. Its references continue to `0x80091828`, inside a
12-byte sprite-record table that runs past `0x80091850` and that `hud_gauges_timer_and_radar`
also reads, so the end is not fixed by references. `func_151EC3E8` keeps its
fade level at `0x800900D4` as a function-scope static (`lbu`/`sb` at
`0x151EC404`-`0x151EC518`; the static scores 0, every `extern` or file-scope
form 1255), so the object reaches at least that byte; the eight-word table at
`0x800900D8` (`func_151EC648`), the byte at `0x800900F8` and the five-word
table at `0x800900FC` end at `0x80090110`. The next 48 bytes are read only by
this unit too: `func_151EDBDC` calls the display lists at `0x80090110` (pipe
sync, texture on, end) and `0x80090128` (texture off, end) around its copies,
`func_151EDF4C` sets and fills the resource pointer at `0x80090138`, which
`func_151EE184` reads, and `func_151EEBE8` stores and reads the word at
`0x8009013C`. That word starts a `TextureSource`: `func_151EEBE8` passes its
address (`addiu` at `0x151EEFBC`) to `func_151ED430`, which reads the size at `+6`
and `+8` (`lhu` at `0x151ED4B0` and `0x151ED4EC`) and the format after it, so the
record (id 0, one frame, 64 by 22 texels, RGBA, 16-bit) ends at `0x80090148`. The
two words from there to `0x80090150` are zero; no instruction forms their address
and no data word holds it. The end is placed at `0x80090150`, the only 16-byte
boundary between the record's end and the next referenced address, `0x80090150`
itself: the id lists that `level_model_and_collision`'s table at `0x80082B20` points at begin
there, and this unit does not reference them.
Whether the globals from `0x80090150` on that this unit reads belong to the same
object stays open; they remain `extern`. The two 13-entry tables at
`0x8008FFC0` and `0x8008FFF4` are indexed by the same mode byte
`D_800E0B94` and hold this unit's functions. `0x80090060` is also read by
`hud_layouts_and_ring_buffer`, which keeps its `extern`. `func_151EB06C` keeps its frame counter at
`0x800900B8` as a function-scope static too (`lb`/`sb` at
`0x151EB178`-`0x151EB2D0`, no other function references it): with the static the
function scores 0, with the file-scope definition 25.

`display_list_checker` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `task_list`'s placed extent ends at `0x800844B0`, where this unit's
256-entry handler table starts. `func_15040A78` and `func_15040CC8` call the
entry for each display-list command's opcode byte, and every entry is one of
this unit's functions (`0x15040748`-`0x15040D78`). `func_15040350`,
`func_150403C8` and `func_15040CC8` use the word at `0x800848B0` (zero in the
ROM); no other unit references the extent. `framebuffer_squares`, which links between this unit and `font8x12`, is
matched C without `.data`. That does not exclude it as the owner of the zero block
`0x800848C0`-`0x800848CF`: a variable nothing reads leaves no trace in matched code.
The block has a data-only file since 2026-12-25, with all three units as candidates
([record](game_unread_data.md#three-zero-blocks-in-data-only-files)).

`font8x12` has only its end fixed, by content (maintainer ruling 2026-12-12,
one end fixed). `func_150412C0` loads the texture at `0x80084930` with
`0xF3000000 0x077FF200` (`G_LOADBLOCK` of 2048 16-bit texels after
`0xFD90003F`/`0xFD900000`), so the texture occupies 4,096 bytes and ends at
`0x80085930`, the first address `text_layout_and_draw` references.
`func_15041480` compares a byte against the 80 characters at `0x800848D0`
(`i < 0x50`), which fill `0x800848D0`-`0x8008491F` without a terminator. The
words `0x80084920`-`0x8008492F` (`00000000 00000000 DF000000 00000000`, a
`G_NOOP` and a `G_ENDDL`) lie between those two objects and are not referenced
by native code or by any data word; their definition only reproduces the bytes.
The start is placed at the unit's first object, `0x800848D0`.

`text_layout_and_draw` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `font8x12`'s texture ends at `0x80085930`, where this unit's
95-character glyph map starts (`func_15042C40` searches `i < 0x5F`; the string's
terminator is `0x8008598F`). `func_150417AC` and `func_150428D4` read the
pointers at `0x80085990` and `0x80085994` (`0x800C68B0`, the 95 224-byte glyph
bitmaps, and `0x800CBBD0` = `0x800C68B0` + 95 * 224, the four-byte glyph
metrics), which `font_loading` also uses; `font_loading` links earlier and keeps
its `extern`s. `0x80085998`-`0x8008599F` are zero. The display list at
`0x800859A0`, which this unit, `task_list`, `hud_layouts_and_ring_buffer` and `text_boxes` all
use, and the unreferenced words after it (four `f32` 4096.0 and
`0x101F0000 0`, through `0x800859DF`) can belong to `text_layout_and_draw` or
`hud_layouts_and_ring_buffer`, so the end is placed at `0x800859A0`; they are defined in the
data file `game_data_800859A0.c` ([GAME data files](game_data_files.md)), the
unreferenced words after the list (`0x800859C8`-`0x800859DF`) as data that
nothing reads.

`hud_layouts_and_ring_buffer` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed), and by content, as for `task_list`: `func_15043384` counts frames in
the word at `0x80085CD0` (`lw`/`sw` at `0x150433BC`-`0x150433D4` and the read at
`0x1504386C`; no other function references it) as a function-scope static: the
static scores 0, a file-scope static 690 and the `extern` form 700. The ROM words
`0x80085CD0`-`0x80085CDF` are zero, so the counter is the unit's last object and
the rest is object alignment. At `0x80085CE0` a 52-entry table of
`{ char *, u32 }` records starts whose strings are the `.rodata` at
`0x80098C70`-`0x80098D3F`; that `.rodata` begins on a 16-byte boundary after
this unit's (`0x80098B90`-`0x80098C67`, then 8 zero bytes), so the table
belongs to a later object and this unit's `.data` ends at `0x80085CE0`. The
start is placed at the unit's first referenced object, `0x800859E0`: the
92 eight-byte HUD selector records that `func_15043384` indexes by
`kindSelector - 1` (it also compares the record pointer with `0x80085AA8`,
record 25), then the 13-byte buffer at `0x80085CC0`. `func_15042ECC` copies each
conversion (`"%d"`, `"%s"`, `"%f"`) to `0x80085CC4` and passes `0x80085CC0`,
which prefixes it with the fixed `"%s%s"`, as the format for floats, so the
buffer is one object. The display list and words before `0x800859E0` stay
outside (see `text_layout_and_draw`).

`collision_queries_and_triggers` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): libultra `cosf`'s `.data`, placed at `0x80085EA0` by
`config/game/us-sdk.ld`, follows it. `func_15044A28` calls the work callback at
`0x80085E80` indexed by a node's `test` and, when it returns nonzero, the
completion callback at `0x80085E8C` indexed by `action`; all seven functions
(`0x15044B78`-`0x15044E88`) are this unit's, and the first completion entry is
`NULL`. The start is placed at `0x80085E80`: the `{ char *, u32 }` table at
`0x80085CE0`-`0x80085E7F` is not referenced by native code, and its strings
(`.rodata` `0x80098C70`-`0x80098D3F`, just before this unit's `f32` constants
at `0x80098D40`) could belong to `matrix_transforms`, `matrix_local_translation` or this unit.

`fixed_inverse_trig` meets both rules. libultra `sinf`'s placed `.data` ends at
`0x80085EC0`, this unit's first reference. `func_150485E0` interpolates in
three `u16` tables chosen by the input range: 61 entries at `0x80085EC0`
(`0`-`0x7800`, step `0x200`), 64 at `0x80085F3C` (`0x7800`-`0x7FE0`, step
`0x20`) and 5 at `0x80085FBC` (`0x7FE0`-`0x8000`, step 8); each table holds
both end points (the shared values `0x1CF6` and `0x039A` repeat), and for the
input `0x8000` the interpolation also reads the zero half-word after the last
table with weight 0. The last table ends at `0x80085FC6`, past the boundary
`0x80085FC0`, so the extent ends at `0x80085FD0`, `vector_math`'s first
reference. Only this unit references the extent.

`vector_math` and `quaternion_math` meet both rules. `func_15048C30` (an arcsine)
reads the seven `f32` constants `0x80085FD0`-`0x80085FE8` and no other unit
does; `quaternion_math`'s first reference is `0x80085FF0`. `func_15049CB8` copies
the 12-byte cycle `{1, 2, 0}` at `0x80085FF0`. `actor_reset` stores zero to
`0x80086000` and `actor_and_player_updates`'s first reference is `0x80086004`, so
`actor_and_player_updates`'s `.data` starts at `0x80086000` (the boundary at or below its
first reference) and `quaternion_math`'s ends there. `expf`, `math_pow`,
`math_tan` and `logf`, which link between the two, therefore have no `.data`.

`actor_and_player_updates`: only its start is fixed by a reference; the end is
`actor_movement_combat_and_animation`'s first read at `0x800860C0` (maintainer ruling 2026-12-12, one
end fixed). The paragraph above gives the start. `func_1504A730` calls
`D_80086004[D_800B0DF0->actorPreUpdateCallback]` and
`D_8008600C[D_800B0DF0->actorPostUpdateCallback]` around each actor's update,
each a table of a null entry and one function of `split_half_and_raptor_nest`; two entries are
what fits up to the next referenced address, and the index is a level byte.
Between them it calls `D_80086014[p->interaction_state]`, and `cutscene_tracks`
(`func_15022998`) calls entries 4 and `0x1B` of that table. The readers do not
bound the index. Code sets states up to `0x2A`: `func_15055C88` of
`actor_death_and_projectiles` sets `0x29` (entry 41 is that unit's `func_15055D48`), and
`func_15053430` of `actor_death` stores `0x2A` (`*(s32 *)arg0 = 0x2A`), so
entry 42, the last word at `0x800860BC` (`func_15055BF8`, a function of
`actor_death_and_projectiles`), is used. The table has 43 entries by that store and by its
exact end at `0x800860C0`, where `func_1505959C` of `actor_movement_combat_and_animation` reads its
first table; no count rests on fit. States `0x2C` to `0x2E`, which
`func_15044660` of `collision_queries_and_triggers` and `func_1507C3E0` of `actor_size` test,
would index past the table into `actor_movement_combat_and_animation`'s data, so actors in those
states cannot reach this dispatch. The initialisers hold twelve casts, each
because a callee declares its parameter differently from the table's entry
type: ten in `D_80086014`, whose entries take a `struct127 *`, on nine
functions (`func_15052458` and `func_150548D8`, declared with an `s32`;
`func_15052464`, `func_15053894`, `func_150B1484`, `func_150B17DC`,
`func_150C3574` and `func_150C3994`, the last entered twice, with a `u8 *`;
`func_150D13A0` with a `struct GameFE850State *`), and one each in
`D_80086004` and `D_8008600C`, whose entries take a `void *`, on
`func_150D1410` and `func_150D146C`, declared with an `s32`. All 43 words are code addresses
or zero, and 19 of the 37 functions lie in `player_movement_and_slopes` to `actor_death_and_projectiles`, which
are one original object with this unit: no code padding separates them, and
their literals follow each other off 16-byte addresses from `0x80099140` to
`0x8009941F`. `actor_movement_combat_and_animation`'s code starts after a padding word, so its object
starts no earlier than its own first reference. `actor_reset` stores zero to
`0x80086000` and reads nothing here; it and `cutscene_tracks` link far earlier,
cannot own the addresses, and keep their `extern` declarations (ruling of
2026-12-07 on other units' reads inside an owned extent).

`actor_movement_combat_and_animation` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): `player_aim_and_actions`'s placed extent starts at `0x80086100`. `func_1505959C`
indexes three six-entry tables by its selection 0-5: the animation (`u16` at
`0x800860C0`) and rate (`f32` at `0x800860CC`) it passes to `func_1505E650`,
and the value it passes to `func_1505E7CC` (`u16` at `0x800860E4`).
`func_15061B4C` copies the four morph offsets at `0x800860F0`. The start is
placed at `0x800860C0`, the unit's first object; the words before it are the
function table `actor_and_player_updates` indexes by interaction state (see `actor_and_player_updates`). The later
globals this unit reads (`0x8008630C`, `0x80086694`, `0x80086AA0`) stay
`extern`.

`particle_rings_and_actor_bursts` is placed by its one reference and its object size: IDO emits the
three-byte initializer of `func_151718F0`'s local `Game19EDA0Color colors[]` as
the unit's whole `.data` (0x10 bytes with alignment). `func_151700D8`
(`particle_emitters_and_sprites`) copies one 9-byte object from `D_8008CC0C` (`lw 0x0($t9)`,
`lw 0x4($t9)`, `lbu 0x8($t9)` at `0x15170188`-`0x15170194`) and indexes the copy
as `u8[3][3]` (row address `index * 3 + sp 0x114` at `0x15170244`-`0x15170258`;
`lbu 0/1/2($s1)` at `0x1517039C`-`0x151703C8`), so `particle_emitters_and_sprites`'s `.data` runs
through `0x8008CC14`, and the only 16-byte boundary in
(`0x8008CC14`, `0x8008CC20`] is `0x8008CC20`. `placed_object_breakup` and `placed_object_edge_particles`,
which lie between the two units, are fully matched C without `.data`.
`0x8008CC23`-`0x8008CC2F` are zero. The display list at `0x8008CC30` belongs to
the next unit: the data pointers at `0x8008B7C4` and `0x8008C254` reference
`0x8008CC30` (and `0x8008B7D8`/`0x8008C268` reference `0x8008CC58`), and those
table entries carry the callbacks `0x15171FC0`/`0x151720C4`, which are
`ground_decals` functions.

`path_racing_and_bots` meets both alignment rules but is not exclusive: its extent is
bounded, and other units read three globals inside it (maintainer ruling of
2026-12-07: a bounded extent is owned by its unit, which defines those globals;
the other units declare them `extern`). The start is fixed because
`path_node_search`'s last referenced address is `0x8008729C` and `path_racing_and_bots`'s first
is `0x800872A0`; the end because its last is `0x80087380` and `hud_gauges_timer_and_radar`'s
placed `.data` starts at `0x80087390`. The readers from other units are
`actor_death_and_projectiles`, `hud_gauges_timer_and_radar` and `menu_and_match_flow` (`0x800872A0`), `event_script_interpreter`
(`0x80087358`, `func_150ADAF0`) and `player_and_scene_setup` and `placed_object_update_and_draw`
(`0x80087380`). None of them can own these addresses: `player_and_scene_setup` and
`actor_death_and_projectiles` link before `path_node_search`, and `hud_gauges_timer_and_radar`, `event_script_interpreter`,
`placed_object_update_and_draw` and `menu_and_match_flow` link at or after `0x80087390`.
`0x800872A4`-`0x800872AF`, `0x8008730C`-`0x8008731F`, `0x80087344`-`0x80087357`
and `0x80087378`-`0x8008737F` are not referenced by native code; their
variable boundaries are not known and the C definitions only reproduce the
bytes. `func_1508DC24` reads and writes the byte at `0x80087340` as a
function-scope static (the register-promoted `lb`/`addiu`/`sb` at
`0x1508E248`-`0x1508E25C`).

`heavy_footstep`, `horror_intro_drift_requests`, `shotgun` and `gunfire_and_explosion_effects` are bounded in the
same way as `path_racing_and_bots`: both ends meet the alignment rules and the only
other readers or writers link far before the extent, so they cannot own it.
`projection_footsteps_and_sparks` stores `0x80088750`; `level_effect_defaults` and `level_init_horror_intro` store
`0x80088B40`; `actor_animation_events` reads `0x80088BB0`; `shotgun` reads `0x8008FC8C`
and `0x8008FC94`, the first entries of the two-entry tables `gunfire_and_explosion_effects`
indexes in `func_151D57F8`. `gunfire_and_explosion_effects`'s callback table at `0x8008FC70`
holds seven handlers of earlier units (`twin_gun`, `gun_slot_2`,
`gun_slot_3`, `shotgun`, `gun_slot_5`, `carried_gun`), and its pointer
tables hold `0x800A2130`/`0x800A19E0` and `0x80088BB0`/`0x80088B10`; the word at
`0x8008FC9C` is zero. `beam_quad_and_debris_callbacks` also reports `bounded`
(`0x80088720`-`0x80088750`): `model_0d_debris_hits`, which links directly before it, is
the only reader of `0x80088734` and `0x8008873C`, so the references do not
decide whether `0x80088720`-`0x80088740` belongs to `model_0d_debris_hits` or to
`beam_quad_and_debris_callbacks`. `beam_quad_and_debris_callbacks` is placed for `0x80088740`-`0x80088750` only
(maintainer ruling 2026-12-12, one end fixed): its last referenced address is
`0x80088740`, the sound id `func_150B963C` plays, and `heavy_footstep`'s first is
`0x80088750`, which fixes the end; the start is the nearest boundary that
keeps only that word inside. `wall_mark_and_spray`, `actor_debris_burst` and `hay_covered_haybot_ground`,
which link between the two, refer to nothing here, so the twelve zero bytes
after the word are taken as this object's padding. The two units are one
original object (their literals follow each other off a 16-byte address at
`0x8009FDD4`, and no code padding separates them), and the variables below
`0x80088740`, which both use, are in the data file `game_data_80088720.c`
([GAME data files](game_data_files.md)). If `model_0d_debris_hits` and `beam_quad_and_debris_callbacks` are
that one object (the finding above; a merge of the two units is listed for
the maintainer and not made here), the object would own
`0x80088720`-`0x80088750` with both ends fixed: `camera_update_barn_inside`'s placed extent
ends at `0x80088720` and `heavy_footstep`'s first reference is `0x80088750`. That
is why the data file for `0x80088720`-`0x80088740` names that object as its
possible owner; as the units are mapped, neither can take those 32 bytes.

`radial_spikes` does not meet the start rule on references alone: its first
referenced address is `0x8008D538`. Content fixes the start at `0x8008D4F0`.
`projected_shadows`, the unit directly before it, ends its `.data` with the ten-entry
callback table at `0x8008D4C0` (targets `0x15185554`-`0x15185DAC`, all
`projected_shadows` functions) and two zero words through `0x8008D4EC`. The display
lists at `0x8008D4F0` (six commands, `gsSPEndDisplayList` at `0x8008D518`) and
`0x8008D520` (three commands, end at `0x8008D530`) have no code reference; the
only data words that point at them are in the record at `0x8008B5E0`, which
carries the callbacks `0x15187978` and `0x15187A98`, both `radial_spikes`
functions. `func_15187A98` loads the four vertices at `0x8008D538` with
`gsSPVertex(D_8008D538, 4, 0)` (`0x01004008`), which ends them at `0x8008D578`.
`func_15187D6C` reads the `f32` at `0x8008D578` as a function-scope static
(score 0; the `extern` form scores 120), `0x8008D57C` is zero, and
`motion_trails`'s callback table starts at `0x8008D580`.

`colored_trails` and `flat_quad_update` each index an update and an action table with
the byte fields at `0x38` and `0x39` of their state; `flat_quad_update`'s pair ends
at `0x8008B080`, where `colored_trails`'s begins. `zone_lights_and_ground_sprites`'s callback table
has 89 entries, one per index its bounds check allows (`1`-`88`, plus `0`).

`projectile_effect_dispatch` starts where `player_aim_and_actions`'s placed extent ends, `0x80086110`.
`projectile_effect_callbacks`, which links between the two, is fully matched C without `.data`.
`func_1506AC8C` dispatches through the table there after checking
`0 <= arg1 < 15`, so it has 15 entries: ten `projectile_effect_callbacks` handlers and five of
this unit's. The word at `0x8008614C` is zero and `0x80086150` starts
`actor_animation_events`'s table, whose 99 non-null entries are all `actor_animation_events`
functions.

`actor_animation_events` therefore starts at `0x80086150`. Its end is fixed by content:
`actor_script_commands` (the next unit) dispatches script opcodes through the table at
`0x80086730`, whose 211 non-null entries are all `actor_script_commands` functions, and
`0x80086728`-`0x8008672F` are zero. The extent is bounded, not exclusive:
`actor_script_commands` reads `0x80086150` (`func_1507B884`) and `actor_movement_combat_and_animation` reads
`0x8008630C` (`func_1505E0C4`) and `0x80086694` (`func_1505B9C4`,
`func_1505C1E4`); both link outside the extent and keep their `extern`
(maintainer ruling of 2026-12-07). The four referenced addresses split the
extent into tables whose entries share one signature: 111 `void (s32)`
handlers at `0x80086150`, 60 `void (void)` handlers at `0x8008630C`, 165
`void (void)` handlers at `0x800863FC` (indexed by the event id in
`func_1506AD30`) and 37 three-argument action handlers at `0x80086694`, most of
them `actor_impact_effects` functions. The word `0x0FA10CDF` at `0x80086690` is not a
pointer and is not referenced by native code; its definition only reproduces
the bytes. `actor_movement_combat_and_animation` read `0x8008630C` as `s32[]`; the reference loads a
word and stores it, so its `extern` now names the function-pointer table and
casts the loaded entry, which keeps `func_1505E0C4` byte-identical.

`actor_script_commands` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed). `func_1507BC14` dispatches opcodes below `0xF7` through
`0x80086730`; the 214 entries end at `0x80086A88`, where the default script
table `func_1507BB28` searches begins: two `{script, key}` records naming the
unit's own `.rodata` script `gActorDefaultScript` and a `NULL` terminator, ending at
`0x80086AA0`. The 56-pointer table from `0x80086AA0`, which `actor_movement_combat_and_animation` reads,
points at byte scripts at `0x8009A42C`-`0x8009A69C` in `.rodata` between this
unit's and `actor_size`'s, so whether it belongs to this unit, `animation_step` or
`actor_size` stays open; the extent ends at `0x80086AA0`, the boundary after
the unit's last object. `GameA28B0ScriptEntry.value` holds that script pointer
and is now typed `u8 *`; `func_1507BB28` casts it on return and is unchanged.

`player_death_and_respawn` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed). `func_1507DB6C` calls the four-command display list at `0x80086B80`
(`gsSPEndDisplayList` at `0x80086B98`), and `player_idle`'s table starts at
`0x80086BA0`. Whether the `0x80086AA0` table belongs to this unit stays open,
so the start is the nearest boundary, `0x80086B80`.

`player_idle` is fixed at both ends by content. The 33 pointers at
`0x80086BA0` (`func_1507F454`, `func_1507F640`, `func_1507FC2C`) and the 11 at
`0x80086C24` (`func_1507EBB8`, with lengths in `D_8009BBF0`) point at byte
sequences at `0x8009BAE0`-`0x8009BBEF`, inside the unit's own `.rodata`
(`0x8009B8B0`, the frame table it indexes, to `0x8009BD10`, where `lip_sync`'s
starts). `actor_expressions`, between this unit and `player_death_and_respawn`, has no room for
`.data`. `func_1507FFD8` copies the three target groups at `0x80086C50`;
`0x80086C5C` is zero, and `actor_hit_spheres`'s table at `0x80086C60` points into its
own `.rodata`.

`actor_hit_spheres` starts at `0x80086C60`, the only 16-byte boundary after
`player_idle`'s last referenced address. `func_15080D20` and `func_1508114C`
index the sphere lists at `0x80086C60` in step with the twelve counts in
`D_8009CBCC`, so the table has twelve entries and ends at `0x80086C90`, where
`actor_spawning_and_shots`'s hit filters begin. Every list lies in `0x8009BD8C`-`0x8009CBCB`,
between the unit's first `.rodata` reference (`0x8009BD30`) and its count
table.

`actor_spawning_and_shots` is fixed at both ends by content and is bounded: `gunfire_and_explosion_effects`
reads `0x80086C90` and `actor_animation_events` reads `0x80086CAC`, both linking outside the
extent (maintainer ruling of 2026-12-07). It starts where `actor_hit_spheres`'s table
ends. `func_15081690` calls the five filters at `0x80086C90` (handlers of
`gunfire_filter_and_cleanup`, `carried_gun`, `tediz_shot_filter`, `rockets_and_explosions` and `lightning_beam`);
`0x80086CA4`-`0x80086CAB` are zero and not referenced by native code, and
their definition only reproduces the bytes. `func_150839B8` and `func_15084488` index
the six model lists at `0x80086CAC` by a defaults byte (entry 0 is `NULL`), and
`func_15083568` and `func_150836CC` read the `{u8 *entries, u8 count}` records
from `0x80086CC4`. All 175 records point into the unit's `.rodata`
(`0x8009CDF0`-`0x8009D900`) with counts 1 or 2; the next word pair would be
`{0, 0x8009D920}`, not a record, and `0x80087240` is the table
`actor_animation_model` scans, so the extent ends there.

`actor_animation_model` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed). `func_15084D00` scans seven groups through `0x80087240`, whose
pointers name the unit's `.rodata` groups at `0x8009D920`-`0x8009D953`
(sizes in `D_8009D954`). The bytes from `0x80087260` to `0x8008728F` are read
only by other units (`player_and_scene_setup`, `player_death_and_respawn`, `menu_and_match_flow`, `menu_and_hud_draw`,
`hud_gauges_timer_and_radar`, `event_task` and `level_start`), so whether they
belonged to this unit or to `path_node_search` stayed open, and the extent ends at the
first boundary, `0x80087260`. Since 2026-12-25 the unit is `func_15084D00` alone,
and these 32 bytes are its whole `.data`
([boundary](../boundaries/game/game_object_seams.md)); the unit behind it is `respawn_points_and_stats`.

`path_node_search` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): `path_racing_and_bots`'s placed extent starts at `0x800872A0`. Its first
referenced address is `0x80087290`, the nearest boundary. The two half-words
(`lh`/`sh`) and the two bytes (`sb`, `lbu`, both `0xFF` in the ROM) are its
image size and point indices; `event_actor` also reads the bytes and keeps its
`extern`.

`sprite_drawing` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): it starts where `hud_gauges_timer_and_radar`'s placed extent ends. `func_15094F40` and
`func_15096934` call the display lists at `0x800873D0` (seven commands) and
`0x80087408` (`gsSPEndDisplayList` only); `actor_draw_and_pose` and `text_layout_and_draw` call
them too. The word at `0x80087410`, which `event_task` tests, and the string
`"<NO TASK NAME SET!>"` from `0x80087414` are not referenced by this unit, so
the extent ends at `0x80087410`.

`animation_joint_matrices` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed), by content. Its handwritten functions load and store the seventeen
words `0x80088540`-`0x80088580` with `lw`/`sw` (`actor_draw_and_pose` also reads
`0x80088554`, `0x80088558` and `0x8008857C`). The five `{handler, 1}` pairs
from `0x80088584`, naming `actor_look_targets` functions, are not referenced by native
code, but they start off a 16-byte boundary and so belong to the same object
as the word at `0x80088580`; `0x800885AC` is zero and `random_and_approximate_length`'s seed is at
`0x800885B0`. The unreferenced `"%d\n"` at `0x80088530` could be this unit's
or an earlier one's, so the start is the nearest boundary, `0x80088540`.

`random_and_approximate_length` has only its end fixed: its last referenced address is
`0x800885B0` (the 64-bit seed, `ld`/`sd`) and `event_script_interpreter`'s first is
`0x800885C0`. The start is the nearest boundary, `0x800885B0`.
`event_script_interpreter` has both ends fixed and owns `0x800885C0`-`0x800886E0`
(2026-12-24). Its six tables hold addresses inside `func_150ADAF0`, which C
cannot express, so they are the `.data` section of the unit's maintained
assembly source, `src/game/events/event_script_interpreter.s`, written with the labels of the
routine; this is original assembly, not C. That the owner is this object and
no neighbour:
- the unit is an object of its own in the code: padding words stand before
  `0x150ADAF0` and after `func_150AE280`;
- `event_script_interpreter` is the only reader of every address in the range (six
  `lui`/`addiu` pairs of `func_150ADAF0` name the six tables);
- the start is fixed: `random_and_approximate_length`'s only variable, the seed at `0x800885B0`,
  is followed by eight zero bytes, which a table of words directly after it
  in the same object would not need unless an alignment directive stood
  there, and `0x800885C0` is a 16-byte address;
- the end is fixed: the last table ends at `0x800886DC`, one zero word
  follows, and `windmill_camera_and_death_drips`'s record starts at `0x800886E0`;
- between the two neighbours link only `event_script_interpreter` and `model_sway_and_beam_billboard` (the
  three C functions split from it on 2026-12-23), and `model_sway_and_beam_billboard` reads no
  `.data`, and the tables name labels that are local to the routine, which a
  C file cannot reach.
One table of the interpreter is not in its object: `D_80087358`, the 31
operand counts (one byte for each operation), stands in `path_racing_and_bots`'s
`.data`. So "its tables are in its object" is not a rule here; the owner of
these six rests on position, the sole reader and the two fixed ends. That
table of 31 does support the count of the operation table.
What rests on fit: the counts of the six tables (no index is checked against
a length; each table ends where the next one starts) and the zero word at
`0x800886DC`, taken as padding and not as a fifteenth native function.
The assembled unit's `.text` and `.data` equal the ROM (per-object check,
relocations applied).

`windmill_camera_and_death_drips` has only its start fixed, by content (maintainer ruling
2026-12-12, one end fixed): `event_script_interpreter`'s table at `0x800886A4` holds
addresses inside its own functions through `0x800886D4` and a `event_swarm`
handler at `0x800886D8`, so no later object starts before `0x800886E0`.
`func_150AEB9C` reads the count and pointer at `0x800886E0`; the five entries
are the unit's `.rodata` at `0x8009F760`. The colours at `0x800886F0`, read only
by `effects/light`, which links much later, could belong to this unit, to the
matched units after it or to `effects/pipeexplode`, so the extent ends at
`0x800886F0`.

`effects/pipeexplode` has only its end fixed: `camera_update_barn_inside`'s placed extent
starts at `0x80088710`. `func_150B37C8` copies the three `s16` particle kinds
at `0x80088700` whole; the start is the nearest boundary, `0x80088700`.

`actor_mark_9_and_drips_5` starts at `0x800887E0`, where `actor_mark_8_and_drips_4`'s placed extent ends;
`func_150C6D90` copies the zero vector there whole. `cog_land_gears` reads the
flag at `0x800887F4` (`func_150C79BC`), so its object starts at `0x800887F0`,
the only 16-byte boundary in (`0x800887E0`, `0x800887F4`]; that ends
`actor_mark_9_and_drips_5`, and `camera_update_dino_arena`'s placed extent ends `cog_land_gears`. The units
between them (`mist_sprays` to `camera_update_cog_land`) reference no data. The zero word at
`0x800887F0` is not referenced by native code.

`fading_beam_and_arena_particles` starts at `impact_ring_and_stomp`'s placed end, `0x80088870`.
`func_150CD7F8` copies the five `f32` at `0x80088874` whole, which ends the
object at `0x80088888` and the extent at `0x80088890`, where `poo_boss_and_cutscene_markers`'s
four scroll words start; `captions`'s placed extent ends `poo_boss_and_cutscene_markers`. Both
are bounded (maintainer ruling 2026-12-07): `level_effect_defaults` and `level_init_dino_arena`
store `0x80088870`, and `u_bend_and_split_spray` updates `0x80088890`-`0x8008889C`; they
keep their `extern`.

`camera_update_u_bend` and `multiplayer_volcano_race` have one end fixed each (maintainer ruling
2026-12-12): `camera_update_u_bend` starts at `captions`'s placed end and its nine
`f32` end at `0x800888E4`; `multiplayer_volcano_race`'s pointer pair at `0x80088900` ends
at `cutscene_rings`'s placed start. The zero block `0x800888F0`-`0x800888FF` is
not referenced and stays outside both, in a
[data-only file](game_unread_data.md#three-zero-blocks-in-data-only-files).

`explosion_aftermath` starts at `canyon_rocket_and_objects`'s placed end. `func_150DECC0` indexes
`D_80088960` and `D_8008896C` with the values of `D_800A0EC8`, which are 0.0 to
2.0, so each is an `f32[3]` and the data ends at `0x80088978`; the block at
`0x80088980` holds bytes that `level_update_harbour` and `patch_drips_fade_and_flash` read.

`camera_update_outside_molehole` starts at `0x80088990`: `patch_drips_fade_and_flash`'s last reference is
`0x80088988`. `func_150E1860` loops over five four-entry tables; its
reference to `0x800889E0` is only the loop end pointer
(`addiu %lo(D_800889E0)` at `0x150E18F0`). The display list at
`0x800889E0`-`0x800889FF` has no code reference; the only data word pointing at
it, `0x8008B6F4`, is in a record that carries the `shot_tracer` callbacks
`0x150E1D14`, `0x150E28DC`, `0x150E2F90` and `0x150E2FC0`, so the list starts
`shot_tracer` and ends `camera_update_outside_molehole`. `molehole_tracers` reads `0x80088A04`, so its
object starts at `0x80088A00`, which ends `shot_tracer`; `tracer_beam_vertices_and_impact`'s placed
extent ends `molehole_tracers`. The zero word at `0x80088A00` is not referenced.

`tracer_streams_and_blasts` is the object that the former `tracer_streams_and_blasts`, `game_114740`,
`game_114B80`, `game_115D70` and `game_115F30` are since their
[merge](../boundaries/game/families/game_raw_actor_classification_emitter.md#merged-object-at-0xe68b00xe9890).
Both ends are fixed: `tracer_beam_vertices_and_impact`'s only referenced address is `0x80088A10`
and this unit's first is `0x80088A20`; its last is `0x80088A80` (eight bytes)
and `camera_update_tank_factory` reads `0x80088A90`. Only this unit's code refers to an
address in the extent. `func_150E68B0` calls through `gTracerStartCallbacks`,
`gTracerTargetCallbacks` and `gTracerAimCallbacks` with the start, end and motion numbers of an
emission source, `func_150E6E34` reads `gTracerFirstLine` and `gTracerSecondLine`, and
`func_150E6F18` reads `gTracerPathSegments[random % 6]`; the eight pointers name the
unit's line segments at `0x800A11D0`-`0x800A1290`. The 44 bytes from
`0x80088A5C` are read as initializers of local arrays: each function copies
the bytes to its stack and reads only the copy, which is how IDO compiles a
local array with an initializer, and the code is the ROM's with the arrays
written that way. A global of a wrapper struct type copied into the local
gives the same code, so the bytes do not prove it; four independent items
would then each be exported for one foreign reader. In
`func_150E7290` that holds only with every local declared inside the `if`
block, the array first. The three bytes after the byte at `0x80088A64` are
alignment. Before the merge the range `0x80088A20`-`0x80088A7F` had no owner,
because three units' references shared its 16-byte blocks, and `game_115D70`
owned `0x80088A80`-`0x80088A90` alone.

`tank_factory_shot_tests` starts at `camera_update_tank_factory`'s placed end. `func_150EB484` loops over
four ids at `0x80088AA0` and eight at `0x80088AB0`; its reference to
`0x80088AD0` is the loop end pointer. `green_vapor_and_actor_tint`'s nine `f32` follow at
`0x80088AD0`-`0x80088AF3` (`func_150ECC70`), and `lightning_beam_and_actor_glow` reads
`0x80088B00`. `lightning_beam_and_actor_glow` has only its start fixed: its `u16[3]` weights end
at `0x80088B06` and the extent at the nearest boundary; the byte 9 at
`0x80088B10`, which `gunfire_and_explosion_effects`'s `D_8008FC94` points at, stays outside.

`drifting_models` has only its end fixed (`horror_intro_drift_requests` is placed at
`0x80088B40`): two 12-byte choice records at `0x80088B20` (a count and
pointers into `.rodata` at `0x800A19F0`-`0x800A1A24`) and the one-entry
callback table at `0x80088B38` (`func_150F51BC` of `horror_intro_drift_requests`).
`twin_jets_zone_lights_and_million_display` reads the second record's fields `0x80088B2C`-`0x80088B34`; it
links after `horror_intro_drift_requests` and keeps its `extern`.

`twin_jets_zone_lights_and_million_display` starts at `damage_release_and_cutscene_gun`'s placed end with its flag byte; the end
is the nearest boundary and the zero block `0x80088B70`-`0x80088B7F` stays
outside, in a [data-only file](game_unread_data.md#three-zero-blocks-in-data-only-files). `gun_slot_3` reads `0x80088B80` and `gun_slot_2` reads
`0x80088B94`; the only boundary in (`0x80088B80`, `0x80088B94`] is
`0x80088B90`, which ends `gun_slot_3` (start at the nearest boundary) and
starts `gun_slot_2`, which `gun_slot_5`'s placed extent ends. `actor_animation_events`
reads the byte at `0x80088B90` (bounded).

`muzzle_flash_geometry` starts at `multiplayer_heist`'s placed end; `func_15103254` indexes
the four kinds at `0x80088BD0` with `func_150ADA20() & 3`. The display lists
at `0x80088BE0` and `0x80088C00` have no code reference; the only data words
pointing at them, `0x8008C1B8` and `0x8008C1CC`, are in a record that carries
the `electric_arcs` callbacks `0x1510608C`, `0x151067B8`, `0x15106EF8`,
`0x15106F24` and `0x15106F50`, so `muzzle_flash_geometry` ends and `electric_arcs` starts at
`0x80088BE0`. `electric_arcs`'s four tables run to its last non-zero word at
`0x80088C40`; `swinging_lamp`'s two descriptors (copied whole into the frame)
fill `0x80088C50`-`0x80088C5F`, and `line_emitters_and_twin_smoke` reads `0x80088C60`.
`line_emitters_and_twin_smoke` has only its start fixed; its tables end at `0x80088C6C`. The
handler table at `0x80088C38` was declared `u8` and read through casts in
`func_151076A4`; it is now typed, and the function's bytes are unchanged.

`ground_shadows` has only its end fixed. The display list at
`0x800890C0`-`0x8008911F` has no code reference; the only data word pointing at
it, `0x8008C3F4`, is in a record that carries the `ground_shadows` callbacks
`0x1510DA84`, `0x1510E120` and `0x1510E634`, and `ground_queries_and_spatial_tree` reads
`0x80089120`. The start is the nearest boundary; the 16-byte records from
`0x80088C70` and the behaviour table from `0x80088C90` that `placed_object_loading` and
`event_placed_object` read stay outside. The table is defined in the data file
`game_data_80088C90.c` ([GAME data files](game_data_files.md)); the two records
have no reader and a file of their own. `ground_queries_and_spatial_tree`'s four flag bytes are also used
by `collision_queries_and_triggers` and `camera_obstacle_scan` (bounded). The seven row pointers at
`0x800891BC` point into the `s32[7][5]` id table at `0x80089130`, so the table
is `sky_render`'s and ends `ground_queries_and_spatial_tree`. `func_15111AF4` copies the five
small arrays at `0x800891EC`-`0x800891FD` whole into its frame (`lhu`/`lw` at
`0x15111B10`-`0x15111B38`); in the matched C they are its local array
initializers. IDO emits `.data` in definition order, so the three tables are
defined before the function. `sky_render`'s end is the nearest boundary,
`0x80089200` (maintainer ruling 2026-12-12); the values at `0x80089200` are
described for `placed_object_update_and_draw`. `level_geometry` and `menu_and_hud_draw` read
`0x800891BC`.

`camera_swim_and_follow` reads `0x800894C0` and the `Vec3f` at `0x800894C8`;
`camera_camera` reads `0x800894E0`, the only boundary after them, which ends
`camera_swim_and_follow` and starts `camera_camera`. `camera_swim_and_follow`'s start is the nearest
boundary: `0x800894B0`, which `camera_setup` and `camera_camera` use, stays
outside. `camera_camera`'s two `u16[3]` rows end at `0x800894EC` and
`camera_angle_offsets` reads `0x800894F0`. `func_151287E0` reads rows of
`D_800894F0[][5]`; the second ends at `0x80089518`, and `camera_commands`, the next
unit, reads `0x80089520`, so both rows are `camera_angle_offsets`'s and `camera_commands`
starts at `0x80089520`. `camera_free_and_menu`'s placed extent ends `camera_fixed_point` (the second object of the
former `camera_commands`);
`camera_setup` and `camera_point_views` read or write globals inside it (bounded).
`camera_obstacle_scan` starts at `camera_free_and_menu`'s placed end; its four records and the
`f32` at `0x800895B0` (also read by `camera_camera`) end at `0x800895B4` and
the extent at the nearest boundary. `0x800895C0`-`0x800895CF` (the word 1 at
`0x800895C4`) is not referenced and has a data file of its own.

`level_camera_updates` has only its end fixed: its 36-entry update table at
`0x80089670` (indexed by `D_800B0DF0->field_F`) ends at `0x80089700`, where
`sprite_effects`'s display lists start. The start is the nearest boundary; the
depth-encoding table at `0x80089630`, which `camera_obstacle_scan`, `flare_beams`,
`depth_samples` and `flare_sprites` read, stays outside.

`flat_quad_update` reads its update and action tables at `0x8008B078` and
`0x8008B07C`. The display lists before them run `0x8008B050`-`0x8008B067` and
`0x8008B068`-`0x8008B077`; the second crosses `0x8008B070`, so the object that
holds `0x8008B078` holds both lists and starts at `0x8008B050` (`0x8008B060` and
`0x8008B070` are inside lists). The only data words pointing at the lists,
`0x8008C86C` and `0x8008C880`, are in a record that carries `0x1515BAE0`
(`flat_quad_update`) and `0x1515BBF0` (`flat_quad_and_actor_velocity`); `flat_quad_and_actor_velocity` links after
`flat_quad_update` and could own the lists only by also owning the tables
`flat_quad_update` indexes. `actor_water_state_and_bubbles`'s `u16` at `0x8008B040` ends at the
nearest boundary, `0x8008B050`.

The effect units from `sprite_effects` to `model_animation_effects` start with display lists
that native code does not reference. Each list is pointed at only from records
in `effect_dispatch_and_lifetime`'s object table that carry that unit's callbacks:
`sprite_effects` (`0x8008BD60`, `0x8008C310`, `0x8008C54C`), `mesh_effects`
(`0x8008C004`, `0x8008C5B4`), `quad_and_beam_effects` (`0x8008BA20`, `0x8008BA54`,
`0x8008C378`, `0x8008C3AC`, `0x8008C61C`), `trail_effects` (`0x8008BB8C`,
`0x8008C448`), `timed_effects` (`0x8008BBC0`, `0x8008C7F0`), `screen_effects`
(`0x8008C650`, `0x8008C788`), `action_markers` (the word at `0x8008C50C`, beside
its callbacks `0x1515589C` and `0x15155CFC`), `line_effects_and_sparking_walls` (`0x8008BD94`,
`0x8008C580`) and `model_animation_effects` (`0x8008BF9C`, `0x8008C414`, `0x8008C720`).
The lists start those units and end the units before them. The callback tables
are split at the addresses the code references; each unit's last table runs to
the next unit's first reference, and the entry kinds confirm it:

- `sprite_effects`'s event table at `0x80089878` (handlers taking an object, a
  message and an id byte) continues to `0x151BE558`, `0x150D6E60`,
  `0x150D7068` and `0x150F1020` at `0x80089894`-`0x800898A3`, all handlers of
  that kind; `model_effects`'s first table at `0x800898B0` holds update
  functions.
- `model_effects`'s event table at `0x800899F8` ends at `0x80089A1B` with the
  handlers `0x15133DE8`, `0x1513B0B8` and `0x150F4CFC`; `effects/blood`'s
  pointer table, which `ground_spray_and_fragments` also reads, starts at `0x80089A20`.
- `effects/blood`'s kind groups end at `0x80089BBB`, before
  `mesh_effects`'s first list at `0x80089BC0`.
- `mesh_effects`'s last table ends at `0x80089C63`; `quad_and_beam_effects` reads
  `0x80089C70`.
- `quad_and_beam_effects`'s event table at `0x80089F64` holds eleven handlers to
  `0x80089F8F`; `flare_beams`'s visibility table at `0x80089F90` holds functions
  taking an object and an `s16`.
- `flare_beams`'s 18-entry event table and its id pair end at `0x8008A07B`, and
  `ground_effects_and_render_helpers` reads `0x8008A084`, so `flare_beams` ends at `0x8008A080`.
- `ground_effects_and_render_helpers` starts there and is placed to `0x8008A1D0`: its colour table
  ends at `0x8008A1CB` and the four bytes after it are zero. The start is an
  exception to the rule that a unit's own code names its first address: only
  `depth_samples` names `0x8008A080`, and the word is `ground_effects_and_render_helpers`'s by
  position, one boundary lying between `0x8008A07B` and `0x8008A084`. The end
  rests on the reading that the lists at `0x8008A1D0` start `trail_effects`'s
  data: data words in `effect_dispatch_and_lifetime`'s records name them, `trail_effects`'s own
  code first reads `0x8008A200`, and `conker_ground_effects`, which links between the
  two units, has no `.data`. In every reading of the lists the bytes
  `0x8008A080`-`0x8008A1CF` are in `ground_effects_and_render_helpers`'s section. Its objects, in
  order:
  - `0x8008A080`, one zero word. `ground_effects_and_render_helpers` does not read it.
    `func_151742EC` of `depth_samples` indexes it as a table of colour
    callbacks (`0x15174424`), but the index is set only by `func_151745F0`,
    which no GAME code calls and no GAME data word points to, so that call
    never runs. The word is
    defined as a one-entry table of the type of that call,
    `void (*[1])(void *, s32, s32, s32)`; whether it is an object of its own
    or entry 0 of one 13-entry table with the selector callbacks the ROM does
    not show. `depth_samples` links later, cannot own the address, and reads it
    through the declaration in `include/globals.h`.
  - `0x8008A084`, `s32 (*D_8008A084[12])()`: the effect selector of
    each kind of actor model. `func_15141C0C` returns 0 to 11 and
    `func_15141DA4` tests the index against 12; entry 11 is null.
    `func_15141A7C` calls an entry with the value of `func_15141CC0` and the
    actor, and the result is an index into the next table or -1.
  - `0x8008A0B4`, `ActorEffectHandler D_8008A0B4[20]` (`include/game_effects.h`):
    a handler and a word. `func_15141DA4` tests the index against 20; entry 19
    is `{ NULL, -1 }`. The word is the value `func_15141E38` gives the timer
    of the object it makes or finds for the effect among those attached to
    the actor with id `0x1A` (the first argument of `func_15149130`, and the
    `s16` at `0xE` of the object), so the member is named `timer`; when it is
    not positive `func_15141A7C` makes no object and calls the handler at
    once.
  - `0x8008A154`, twelve zero bytes that no code reads and no data word points
    to, written as `s32[3]`. A 21st handler record and one word fit as well,
    and so does an all-zero row of four colours in front of the colour table;
    nothing decides.
  - `0x8008A160`, `ColorRgb D_8008A160[9][4]`: four shades of nine colours.
    `func_151429E0` picks one of the four shades of a row at random. Its
    thirteen callers pass rows 0, 1, 3, 4 and 8, so at least nine rows are
    used; nothing bounds the row, and no more than nine fit before the end of
    the section.

  The tables hold functions of eleven other units. Neither table type has a
  parameter list, as `D_8008A3E0` of `trail_motion` already has none, because
  the ROM does not show one list. For the handler, `func_15141A7C` passes three
  arguments in its loop (`0x15141BC4`) and four in its direct call (the effect
  index stays in `$a3` from `0x15141B08` to the `jalr` at `0x15141B58`). For
  the selector, the caller passes the actor in `$a1`; the one selector that
  reads its second parameter, `func_150EB030`, takes a pointer, `func_15146970`
  takes `void *`, and the nine that do not read it are defined with an `s32`.
  Six handlers are defined with other parameter types than the other thirteen
  (`func_15146BB8` and `func_15146BD8` `void (s32, s32, s32)`, `func_15146E84`
  `void (void *, s32, s32)`, `func_150C1A40` `void (GameEEE70State *, s32,
  s32)`, `func_150BAA14` `void (struct127 *, u8, s32)`, `func_150F2390` `void
  (void *, s32, void *)`). No definition was changed. One cast stays, on
  `func_150BAA14` in the initialiser: its `u8` parameter is not what an
  unprototyped call passes, and the compiler warns without the cast. The calls
  have no cast. An earlier form of this commit gave both tables parameter lists
  and needed eleven casts, among them `(s32)` on the actor pointer; a second
  reader showed that the ROM supports neither list. The reads of the tables
  themselves use the members; `func_151429E0` reproduces the ROM as
  `D_8008A160[arg0] + (func_150ADA20() & 3)`, not as
  `&D_8008A160[arg0][func_150ADA20() & 3]`, which adds in another order.
- `trail_effects`'s 18-entry event table ends at `0x8008A3D7` and `trail_motion`
  reads `0x8008A3E0`; `trail_motion`'s last table ends at `0x8008A463`, before
  `timed_effects`'s lists.
- `timed_effects`'s event table at `0x8008A8D8` has 74 entries, like its two
  74-entry hook tables at `0x8008A688` and `0x8008A7B0`, and ends at
  `0x8008AA00`, where `arc_point_callbacks`'s 26-entry table starts; `actor_start_effects`
  reads `0x8008AA70`.
- `actor_start_effects`'s action table at `0x8008AA70` has 58 entries: the index lists
  it reads in `.rodata` reach 57. `func_1514D15C` calls entry 23 directly; it
  was declared as the separate global `D_8008AACC` and is now
  `D_8008AA70[23]`, with unchanged bytes. Its two pointer tables end at
  `0x8008AC57`; `cutscene_events` also reads `0x8008ABE8` (bounded).
- `particle_spread_and_emission`'s one-entry table at `0x8008AC60` ends where `screen_effects`'s
  lists start; `screen_effects`'s event table ends at `0x8008AD27`, before
  `action_markers`'s list at `0x8008AD30`. `model_animation_effects` ends at `display_list_effects`'s
  placed start; `dog_fish_life_pickup` calls the draw entry at `0x8008ADA8` (bounded).

`level_model_and_collision` starts the GAME data image at `0x80082B20`, its first and only
referenced address (`func_150031EC` indexes it by the asset-list byte at `0x4B`
of `D_800B0DF0` and loads a list pointer from each entry). The table holds five
words: a zero for index 0, which the code skips, and four pointers to zero-ended
lists at `0x80090150`-`0x800901C4`. `0x80082B34`-`0x80082B3F` are zero, and no
other object can start before the next boundary, so `level_camera_callbacks`'s table
starts at `0x80082B40`. `func_15005A60` calls `D_80082B40[i]` for a non-zero
scene byte `i`; the 27 words from `0x80082B40` are a zero and 26 callbacks of
`camera_init_cog_land_and_windmill`-`camera_init_presets_0_and_2`, the units between `level_camera_callbacks` and `save_slots_and_settings`, and
`0x80082BAC` is zero. `save_slots_and_settings` reads `0x80082BB4`, so its object starts on
the boundary `0x80082BB0`; `effect_reset_callbacks`'s placed extent fixes the end. The
extent is bounded (maintainer ruling 2026-12-07): `controller_rumble_and_saves` reads the flag
byte at `0x80082BB4`, and `menu_and_match_flow` reads `0x80082BBC` and writes
`0x80082BC0`; both link after `effect_reset_callbacks`. `0x80082BB0` (`0xFF000000`) and
`0x80082BB8` (zero) are not referenced by native code, and the C definitions
only reproduce their bytes. `0x80082BBC` holds `0x800BE2F2`, two bytes into the
`.bss` array `D_800BE2F0` that `func_15007168` clears before it fills the
10-byte slots through this pointer; `menu_and_match_flow` declares the same pointer
`s8 *` and reads the 10-byte records through it.

`level_effect_setup` starts at `0x80082D90`, the boundary after `zone_lights_and_ground_sprites`'s placed
extent, and `func_1500E470` calls `D_80082D90[i]` for a non-zero scene byte `i`
at `0xA` of `D_800B0DF0`. The table holds a zero and 37 scene initializers of
the units from `level_effect_defaults` to `level_init_war` through `0x80082E24`; the two words
to `0x80082E2F` are zero and `zone_effect_setup`'s first referenced address is
`0x80082E30`, so the end is fixed by content.

`actor_vertex_colors`'s table at `0x80084040` holds five pointers into this unit's
`.rodata`: `func_1501B660` reads its step counts at `0x80096920` and
`controller_rumble_and_saves`'s first `.rodata` reference is `0x80096960`, and the pointers
`0x80096928`-`0x8009694C` lie between them. That fixes the start by content
(the preceding display-list tables end at `0x8008403F`); the end is the next
boundary, `0x80084060`, which is `controller_rumble_and_saves`'s first referenced address.
`controller_rumble_and_saves` is bounded in the same way as `path_racing_and_bots`: `0x80084060`-`0x80084068`
are its own index map and flags, its last referenced address leaves only the
boundary `0x80084070`, `cutscene_tracks`'s first, and the other readers and writers of
`0x80084060` (`wall_mark_and_spray`, `rumble_effects` and `menu_and_match_flow`) link far after it.

`slingshot_bands` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): `func_150368C4` branches to the display list at `0x80084350` (six
commands, `gsSPEndDisplayList` at `0x80084378`), and `actor_look_targets`'s table starts
at `0x80084380`. `0x80084350` is itself a 16-byte boundary. The five vertices at
`0x80084300`-`0x8008434F`, read only by `slingshot_band_init`, which links far earlier,
could belong to this object or to an earlier unit's; they stay outside.
`actor_look_targets`'s start is fixed by content: the 24 pointers at `0x80084380` point
at `u16` lists between `slingshot_bands`'s last `.rodata` object (`0x80097D80`) and
`actor_joint_chains`'s first (`0x800986F0`), around this unit's first referenced
`.rodata` address `0x80097E7C`, and `func_15039CC8` reads their lengths from
`D_80098050`. The end is fixed by the alignment rule (last reference
`0x80084404`, a five-byte table, then `model_resources`'s first at `0x80084410`).
`func_150379DC` copies the eight words at `0x800843E0` into its frame and keeps a
ring index in the word at `0x80084400`; since round-45 they are the initializer
of its local `types` array and its function static `sIndex`, and the compiled
`.data` is unchanged.
`model_resources`'s five pointers at `0x80084410` point at byte lists in this unit's
`.rodata` (`0x80098860`-`0x80098887`, after `actor_joint_chains`'s last referenced
`.rodata` word at `0x8009885C`), whose lengths `func_1503D510` reads from
`0x80098888`; the table ends at `0x80084424` and `detached_parts`'s first referenced
address is `0x80084430`. `detached_parts`'s six three-entry tables
(`0x80084430`-`0x80084477`) are indexed by the same state; the callbacks are this
unit's functions and the data pointers point into its `.rodata` after
`0x80098890`. `task_list`'s placed extent fixes the end.

`zone_effect_setup` starts at `0x80082E30`, where `level_effect_setup`'s table ends, and
`font_loading`'s placed extent fixes the end. Only this unit references the extent.
`zones_run_init` indexes the 26-word table at `0x80082E30` by the type byte.
IDO places the six-byte initializer of `zone_create_flare_beam`'s local
`objectIds` array at `0x80082E98`. The function copies it to the frame with
`lw` and `lhu`, then selects one ID for modes 13 through 18.
`func_1501370C`, `func_1501396C` and `func_15013FC4` index the tables at
`0x80082EA0` (11 words), `0x80082ECC` (23 words) and `0x80082F40` (12 words) by a
sub-type byte; each ends where the next referenced table starts, and the entry
types confirm the split at `0x80082F28`: `0x80082F24` holds `func_15008BF0`, an
`s32 (*)(void *)` handler like the rest of `D_80082ECC`, while `func_15013C38`
bounds its index below 6 and calls the six `(void *, f32)` handlers of
`zone_model_and_sprite_spawns` from `0x80082F28`. `func_15015300` bounds its index below 2 for the
table at `0x80082F70`; `0x80082F78`-`0x80082F7F` are zero.

`cutscene_tracks` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `controller_rumble_and_saves`'s placed extent ends at `0x80084070`, this unit's first
referenced address. `func_1501CC3C` keeps the last loaded index and adjustment
in the bytes at `0x80084070` and `0x80084074` (`lb`/`sb`, both `0xFF` in the
ROM) and reads the eight 16-byte ROM-range records at `0x80084078`
(`index << 4`). The two words at `0x800840F8` are zero. `func_1501D348` calls
entry `arg3` from `0x800840FC` only for a non-zero `arg3`, so it never reads
that word, and the first entry it can read is `0x80084100`, `func_15023870` of
`cutscene_spawn_binding`, which links between this unit and `cutscene_events`. That is a table
counted from 1, `D_80084100[arg3 - 1]`, which compiles to the same code, and the
two zero words are this unit's end padding. An earlier version defined them as
eight bytes of data. `cutscene_spawn_binding` defines the entry: it fills a 16-byte block of
its own ([unread data](game_unread_data.md)). That owner is strong, not proven.

`cutscene_events` has only its end fixed: its last reference is `0x80084148`, the
18-byte aggregate `func_150265CC` copies into its frame (`lw` x4 and `lhu 0x10`),
which ends at `0x8008415A`, and `actor_draw_and_pose`'s first referenced address is
`0x80084160`. The five aggregates `func_1502460C` and `func_150265CC` copy
(`0x80084118`, 9 bytes; `0x80084124`, 6; `0x8008412C`, 16; `0x8008413C`, 9;
`0x80084148`, 18) have the shape of local initializers, so this unit's object
reaches back to `0x80084118` and starts at or before `0x80084110`, the nearest
boundary, where the extent is placed. The two RGB triples at `0x80084110` are
read by `func_15029BB8` and by `cutscene_tracks`'s `func_1501DAAC`, which keeps its
`extern`. In round-45 `func_1502460C` matched with the first four aggregates as
initialized locals; the compiler emits them right after `D_80084110` in order of
use, with the same bytes at the same addresses. `func_150265CC` then matched with
`0x80084148` as its initialized local `colours`, which the compiler emits after them.
`actor_draw_and_pose` is bounded: its display lists at `0x80084160` (six commands) and
`0x80084190` (five commands, end at `0x800841B0`) follow `cutscene_events`'s last
object, and `actor_attachments`'s first referenced address is `0x800841C0`.
`hud_gauges_timer_and_radar`, which links far after it, also calls both lists and keeps its
`extern`. The matrix command loads `0x00089470`, the physical address of
`D_80089470`, named `D_89470` as in `projected_shadows`.
`actor_attachments` has only its start fixed: the 25-word table at `0x800841C0`
(`func_15030468` calls `D_800841C0[node->callback]` for a non-zero callback byte)
holds this unit's node handlers and seven of later units; `0x80084224`-`0x8008422F`
are zero. The 51 pointers at `0x80084230` (counted as 50 here before) that
`actor_draw_and_pose`'s `func_1502DB84` reads as `D_80084230[jointTable - 1]` (`D_8008422C[i]` until 2026-12-24) point at byte lists
`0x80097B70`-`0x80097C74`, between this unit's last `.rodata` word (`0x80097B68`,
its literal since 2026-12-24) and `actor_joint_commands`'s first (`0x80097C80`). Both the
lists and the pointers are padded to 16-byte addresses in front and behind, so
they belong neither to the object that holds this unit's literals nor to
`actor_joint_commands`'s, and they have the data-only file
`game_data_80097B70.c` ([GAME data files](game_data_files.md)); the extent of
this unit ends at `0x80084230`.

`effect_dispatch_and_lifetime`'s class table at `0x8008B4A8` holds 104 records of `0x34` bytes
(`func_15167010` walks `0x1484` bytes, 101 records; `D_800DCE50` has 104
columns). Each record names the callbacks and the start and end display lists
(`+0x10` and `+0x24`) of one object type. A display list referenced only from
records whose callbacks belong to one unit is that unit's object, as for
`particle_rings_and_actor_bursts` and `radial_spikes` above; the chain from `effects/light` to
`projected_shadows` follows from that and from the references below.

`effects/light` starts where `effects/colourframebuffer` ends. Its last
referenced table, `D_8008B37C` (indexed by the byte at `0x3D`,
`func_15164134`), holds `{NULL, func_151643A8}`, a `light` function, through
`0x8008B383`; `camera_shake_effect`'s first reference is `0x8008B390`.
`camera_shake_effect`'s two tables (`D_8008B390`, `D_8008B394`) end at `0x8008B39C`.
The display list at `0x8008B3A0` is referenced only by class record 4
(`0x8008B578`), whose callbacks `func_15166204`, `func_15166268` and
`func_151668B8` are `expanding_quads` functions, so `expanding_quads`, which links
between the two, owns `0x8008B3A0`-`0x8008B3E0`; `creature_flock_vertex_flap` and
`scenery_texture_scroll_hook` have no `.data`. `triple_strips` starts at its first reference,
the six vertices `func_15166D68` loads (`0x0100600C`, `D_8008B3E0`), and owns
the display list at `0x8008B440`, referenced only by class record 13
(`0x8008B74C`, callbacks `func_15166B50`, `func_15166D68`, `func_15166F6C`,
`func_15166FD8`). The eight zero bytes at `0x8008B478` cannot start a display
list of the same object (a `Gfx` there would sit at `0x8008B478`), and the
display lists at `0x8008B480` and `0x8008B498` belong to records 14 and 16,
whose own callbacks are `effect_dispatch_and_lifetime`'s (`func_15168870`, `func_15168BAC`,
`func_15168C4C`), so `triple_strips` ends at `0x8008B480`.

`effect_dispatch_and_lifetime` (`0x8008B480`-`0x8008CB70`) meets both ends by content: it
starts where `triple_strips` ends (its display lists at `0x8008B480` and
`0x8008B498` are the start and end lists of records 14 and 16), and its last
object, the three-entry table `D_8008CB64`, ends at `0x8008CB70`, where
`particle_emitters_and_sprites` starts (below). Between them lie the class table, the callback
tables `D_8008C9C8` (22 entries, indexed in `func_15167E0C` and `func_15168870`) and `D_8008CA20`
(11 entries), and the resource pointer table `D_8008CA4C` (70 entries, which
point at 12-byte records from `0x80090388` to `0x800918D0`). Other units read
globals inside the extent and keep their extern (maintainer ruling of
2026-12-07): `cutscene_events` (`0x8008CA50`), `actor_draw_and_pose`, `upright_sprite_draw`,
`shot_tracer`, `triple_strips`, `particle_emitters_and_sprites`, `ground_decals`, `actor_ground_puff`,
`swarm_members`, `moving_puff` and `radial_sprites` (`0x8008CA4C`), `tiled_image_effect`
(`0x8008CA20`), `fragment_splash_and_bounce` (`0x8008CADC`), `actor_special_movement` (`0x8008CAE0`),
`windmill_camera_and_death_drips` (`0x8008CB14`) and `swarm_members` (`0x8008CA64`). They link
before `effect_dispatch_and_lifetime` or after `particle_emitters_and_sprites`'s start, so none can own these
addresses. `D_8008CA4C` is defined as `u8 *[]`, the declaration of
`effect_dispatch_and_lifetime`, `actor_draw_and_pose`, `triple_strips`, `ground_decals` and `moving_puff`;
the other readers still declare it as `s32`, `void *[]` or a pointer table of
their own record type. The class records and tables name callbacks of more
than 60 units; their prototypes are in `game_functions.h`, except the draw
callbacks whose signatures use `Gfx`, which the header cannot name and which
`effect_dispatch_and_lifetime` declares itself. `func_1516706C` now bounds its loop with
`&D_8008CB64[3]` instead of an `extern` for `0x8008CB70`.

`particle_emitters_and_sprites` starts at `0x8008CB70`. `effect_dispatch_and_lifetime`'s last object is the
three-entry table `D_8008CB64`: `func_1516706C` loops from `0x8008CB64` to
`0x8008CB70`, so its `D_8008CB70` operand is the end of that table, not a
reference to the display list there. The display lists at `0x8008CB70` and
`0x8008CB90` are referenced only by class records 18 (`0x8008B850`) and 103
(`0x8008C994`), whose callbacks `func_1516D678` and `func_1516D738` are
`particle_emitters_and_sprites` functions, so `tiled_image_effect`, `fragment_splash_and_bounce`, `text_box_creation` and
`text_boxes`, which link in between, have no `.data`. `particle_rings_and_actor_bursts`'s
placed extent ends it. `func_1516F024` and `func_151700D8` copy the 11-byte
tables, the two `f32[3]` and the `u8[3][3]` whole into their frames, the code
IDO emits for local initializers; the externs lose their `const`, which these
copies do not need.

`ground_decals` owns the display lists at `0x8008CC30` and `0x8008CC58`
(records 15 and 67, callbacks `func_15171FC0` and `func_151720C4`); they end at
`0x8008CC70`, `level_fog`'s first reference. `level_fog`'s
`Game1A0790Output` table has nine 16-byte entries (`func_151733E4`
interpolates between them; `func_151732E0` refreshes entry 0) through
`0x8008CCFF`. `level_scenery_callbacks`'s callback table `D_8008CD04` shares the next
16-byte block, so its `.data` starts at `0x8008CD00`; `level_vertex_color_blend`,
`depth_samples` and `actor_ground_puff` have no `.data`. The byte at `0x8008CD00` that
`level_effect_setup`, `hud_gauges_timer_and_radar` and `effects/sight` read lies inside it (all three
link earlier and keep their extern). `func_151749F8`, `func_15174AA4` and
`func_15174B48` call their tables only for a non-zero index, so `D_8008CD74`
and `D_8008CD7C` have at least two entries each, and the object reaches
`0x8008CD84`; the end is the next boundary, `0x8008CD90`. The word at
`0x8008CD70` is not referenced by native code.

`tumbling_strips` starts at `0x8008CD90` with the six vertices its display list
`D_8008CDF0` loads (`gsSPVertex(D_8008CD90, 6, 0)`; `func_1517A3A0` emits the
list), followed by the start display lists of class records 8, 9, 12 and 89
(`0x8008CE20`, `0x8008CE40`, callbacks `func_1517A1EC`, `func_1517A3A0`,
`func_1517A958`) and the list both call, which ends at `0x8008CEA8`.
`ground_sprite_rendering`'s first reference is `0x8008CEB0`; `model_morph_vertices` has no `.data`.
`ground_sprite_rendering` (`0x8008CEB0`-`0x8008CFF0`), `flare_sprites`
(`0x8008CFF0`-`0x8008D010`), `fades_flashes_and_wipes` (`0x8008D010`-`0x8008D050`),
`wave_surface_motion` (`0x8008D050`-`0x8008D0B0`) and `creature_flock_models`
(`0x8008D0B0`-`0x8008D3E0`) link back to back, and each ends where the next
one's first referenced object starts: `ground_sprite_rendering`'s display list
`D_8008CFA0` ends at `0x8008CFE8`, and `0x8008CFF0` is the `f32[3]` that only
`flare_sprites`'s pointer table `D_8008CFFC` points at; `fades_flashes_and_wipes`'s display
list `gWipeSetupDL` ends at `0x8008D050`; `wave_surface_motion`'s four 24-byte presets
end at `0x8008D0B0`; `creature_flock_models`'s seven pointers (`func_15183D28` loops
`i < 7`) end at `0x8008D3DC`, and `projected_shadows`'s first reference is
`0x8008D3E0`. The earlier readers keep their extern (maintainer ruling of
2026-12-07): `zone_lights_and_ground_sprites` (`0x8008CEB0`-`0x8008CF00`), `flare_init`
(`0x8008CFFC`), `wave_surface_banks` (`0x8008D050`), `creature_flock_members` and `creature_flock_sway`
(`0x8008D0B0`). The display list at `0x8008CFA0` begins with
`DA380003 00089470`, the physical address of the matrix `D_80089470`, and the
`0x8008D3C0` pointers hold `0x800A72DC`-`0x800A72E4`, `.rodata` before
`creature_flock_models`'s placed `.rodata`. The matrix operand is written `&D_89470`, the
symbol `actor_draw_and_pose` and `projected_shadows` use for that physical address; the
pointers are kept as found.

`projected_shadows` (`0x8008D3E0`-`0x8008D4F0`) reads and writes the word at
`0x8008D3E0` in `func_15186794`; the next object is a viewport (`0xDC080008`
in `func_15184FA4`), which IDO aligns to 8 bytes, leaving `0x8008D3E4` zero.
The display list at `0x8008D410` is drawn by `func_15186794` (`gSPDisplayList`,
address at `0x15186C6C`) and also ends the loop over the eight cube corners
`D_8008D3F8` (`addiu %lo(D_8008D410)` at `0x151849EC`). The zero pair at
`0x8008D440` is not referenced by native code and is kept as the bytes show. `radial_spikes`'s placed start ends the unit.

`character_fire` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `joint_emitter_presets`'s placed extent ends at `0x8008D630`. `func_1518F51C`
reads the 19 words at `0x8008D630`, pointers `0x800A74D8` + n * `0x50` to
consecutive 0x50-byte records that `func_1518F5D0` copies whole. The records
lie in `.rodata` between `actor_trail_emitter`'s `0x800A7440` and `joint_emitter_presets`'s
`0x800A7B14`, so they belong to an earlier unit and stay `extern`.
`func_1518F7C4` and `func_1518F858` index the one-entry tables at `0x8008D67C`
and `0x8008D680` with the state bytes at `0x88` and `0x89`; `character_fire_damage`'s
`func_15190550` indexes `0x8008D684` with the byte at `0x8A`. `0x8008D680` and
`0x8008D684` share one 16-byte block, so one object holds both, and references
do not say whether it is this unit's, `character_fire_damage`'s or that of a unit
linking between them. The end is placed at `0x8008D680`, the nearest boundary
that keeps only this unit's objects: the pointer table and `0x8008D67C` end
there. The callbacks at `0x8008D67C` and `0x8008D680` are `character_fire_damage`
functions, the one at `0x8008D688` is `fire_source_and_emitter_stop`'s.

`actor_surface_effect` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): `effects/characterflamethrower`'s placed extent starts at
`0x8008F870`. `func_15192800` calls `D_8008F860[kind][mode]`, with the kind
0 or 1 from `func_151928B0` and the mode 1-3; `0x8008F860` holds
`{0x8008F840, 0x8008F850}`, and no other code or data word refers to
`0x8008F840`-`0x8008F86F`. The two four-entry tables hold `func_15192920`
(`actor_feet_and_side_dust`) and `func_151B1AB0` (`joint_dust_pair`) at index 2 and zero
elsewhere. The start is placed at `0x8008F840`, the nearest boundary: the
word before it ends the last of the sixteen 12-byte records at
`0x8008F780`-`0x8008F83F` that `joint_emitter_presets`'s table points at.
`0x8008F868`-`0x8008F86F` are zero.

`sparks_and_particle_streams` starts where `ground_bits_ring`'s placed extent ends, `0x8008F8E0`.
Its end is fixed by content: `func_151A2C24` copies the 12-byte colour group
at `0x8008F8E8` whole (`u8 rgb[4][3]`), which crosses `0x8008F8F0`, so the
object runs to the next boundary, `0x8008F900`, `framebuffer_pulse`'s first
reference. The table at `0x8008F8E0` (`func_151A2960`, state byte `0xB6`) holds
`func_151A2F0C` of this unit and `func_151A3150` of `particle_stream_burst`.

`lightning_bolts`'s two display lists at `0x8008F910` (pipe sync, matrix load of
`D_80089470`, texture on, end) and `0x8008F930` (texture off, end) have no
code reference; the only data words that point at them are in the record at
`0x8008BDC8` (`0x8008BDDC` and `0x8008BDF0`), whose callbacks `0x151A7A90`,
`0x151A7D6C`, `0x151A8A20`, `0x151A8584` and `0x151A85D4` are all `lightning_bolts`
functions. The unit therefore starts at `0x8008F910`, which also ends
`framebuffer_pulse` (`func_151A5130` indexes `0x8008F900` by the byte at `0x14`,
`func_151A55D4` indexes `0x8008F904` by the byte at `0x19`; `0x8008F90C` is
zero). The units linking between the two reference no `.data`. `lightning_bolts`
ends at `0x8008F970`, where `scatter_effect`'s references start.

`scatter_effect` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed). `func_151A8CEC` indexes the four-entry emit table at `0x8008F970` and
the test table at `0x8008F980`. `zone_scatter_dispatch`'s `func_151A9060` reads eight
entries from `0x8008F984` (its bound check allows 0-7), and `scatter_quads_and_beams`
reads `0x8008F9A4` in the same 16-byte block as the eighth entry, so
`0x8008F980`-`0x8008FA6F` is one object read by all three units (see
Deferred). The end is placed at `0x8008F980`, the nearest boundary that keeps
only this unit's objects.

`joint_dust_pair` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed), by content: `func_151B1B34` copies the two `Vec3f` offsets at
`0x8008FAD0` and `0x8008FADC` whole, so the object runs to `0x8008FAE8` and
the next boundary, `0x8008FAF0`, is `effects/holtenrope`'s first reference.
The start is placed at `0x8008FAD0`, the nearest boundary: the block before
ends the fourth 0x18-byte emitter record of the table at `0x8008FA70` that
`body_drips` reads ([GAME data files](game_data_files.md)). `0x8008FAE8`-`0x8008FAEF` are zero.

`effects/holtenrope` starts at `0x8008FAF0`, where `joint_dust_pair`'s object
ends, and ends where `actor_pair_strand`'s placed extent starts, `0x8008FB80`. The
display lists at `0x8008FB18` (pipe sync, matrix load of `D_80089470`, texture
on, convert, end) and `0x8008FB40` (texture off, YUV convert, end) have no code
reference; the only data words that point at them are in the record at
`0x8008BF00` (`0x8008BF14` and `0x8008BF28`), whose callbacks `0x151B3184`,
`0x151B32C8`, `0x151B3A34`, `0x151B4C6C` and `0x151B4C98` are all
`effects/holtenrope` functions. The state table at `0x8008FAF0` also holds
`rein_line_draw_and_events`'s `func_151B2FA0`, and the table at `0x8008FB70` its
`func_151B2950`; both are indexed by holtenrope code. The word at `0x8008FB6C`
is zero and not referenced by native code; it is defined as the second entry
of the table at `0x8008FB68`, which the same state byte at `0x44` indexes as
the table at `0x8008FB70`.

`projectile_and_linked_trails` uses two entries in each table. `func_1506AC0C` sends an actor
with selector 0 and `func_150B0094` sends a model with selector 1.
`func_151B7328` selects the position callback at `0x8008FB90` and saves
the selector at byte 8 of the ring state. Its callback set is 16, which
routes events through `gTrailEffectEventCallbacks[16]` to
`func_151B82CC`. The load at
`0x151B82E8` reads that byte. At `0x151B82F4` the game reads the event
callback from `0x8008FB98 + 4 * selector` and tests it for null. The
zero word at `0x8008FB9C` is the model's null entry. The actor entry
holds `func_151B8318`.

`vehicle_and_projectile_effects` starts where `projectile_and_linked_trails`'s placed extent ends, `0x8008FBA0`.
`func_151BBA9C` copies `{45, 46, 42}` from `0x8008FBA0` and
`{1.0, 1.0, 1.0}` from `0x8008FBAC` whole and passes them to `func_15152190`
as its `s32 *` ids and `f32 *` weights, so the two copies are the
initializers of local arrays, which IDO emits as the unit's `.data`. The
second ends at `0x8008FBB8`, so the next boundary, `0x8008FBC0`, ends the unit
and starts `life_pickup_and_lives_display`, whose `func_151BEEE0` copies the three selector
bytes there whole. `bullet_motion_and_hits` starts at `0x8008FBD0`, the next boundary,
and ends at `0x8008FC10`: its sound table at `0x8008FBE8` has eight entries
(`func_151C2734` indexes it with `random & 7`), which end at `0x8008FC08`.
`effects/effects_sight` starts there and ends where `joint_strands_and_ground_tracks`'s placed
extent starts, `0x8008FC30`. The two zero words at `0x8008FC20` follow
the four declared sight event callbacks. The [panel event lookup](../names/sight_overlay_names.md)
at `0x151CAB54` reads them with selectors 4 and 5. The units
linking between `vehicle_and_projectile_effects` and `life_pickup_and_lives_display`, and between `bullet_motion_and_hits` and
`effects/effects_sight`, reference no `.data`.

`follow_trails` starts where `gunfire_and_explosion_effects`'s placed extent ends, `0x8008FCA0`.
Its packet table at `0x8008FCA8` holds `func_151D7724`, `func_151D7770` and
`func_151D779C`, all this unit's functions; the last crosses `0x8008FCB0`, so
the unit ends at `0x8008FCC0`. `rumble_effects` holds one callback there
(`func_151D8A24`, `func_151D8BE0`) and ends at `0x8008FCD0`, where
`liquid_effects`'s three 13-entry tables of its own functions begin
(`0x8008FCD0`, `0x8008FD04` and `0x8008FD38`, the bases its code indexes).
They end at `0x8008FD6C`, and the word there is zero, so `liquid_effects` ends at
`0x8008FD70`. The extent is bounded (maintainer ruling 2026-12-07): `poo_boss_and_cutscene_markers`
and `actor_liquid_stream` read `0x8008FCD0`, `lightning_beam_sparks_and_flare` reads `0x8008FD00` (the
first table's last entry), and `conker_ground_effects` and `camera_water_effects` read the second
table (`conker_ground_effects` also its entries at `0x8008FD1C` and `0x8008FD30`). All of
them link before `liquid_effects` and keep their `extern`; `conker_ground_effects` now
declares `D_8008FD04` as the array it is.

## Deferred

- The `{ char *, u32 }` table at `0x80085CE0`-`0x80085E7F`: `matrix_transforms`,
  `matrix_local_translation` or `collision_queries_and_triggers` (see `collision_queries_and_triggers`). It has a data file since
  2026-12-24 ([unread data](game_unread_data.md)).
- `actor_water_state_and_bubbles`, `camera_water_effects` and `flat_quad_update`: the unreferenced display
  lists at `0x8008B050`-`0x8008B077` could belong to any of these units.
- `0x80086AA0`-`0x80086B7F`: the 56 script pointers `actor_movement_combat_and_animation` reads could
  belong to `actor_script_commands`, `animation_step`, `actor_size` or `player_death_and_respawn`.
- `0x80088420`-`0x8008850F`: four 15-entry handler tables that `event_script_interpreter`
  and `task_scripts` read, holding handlers of `camera_point_views` to `event_zone`,
  could belong to `chapter_tasks` (whose descriptor table before them is owned by
  the ruling of 2026-12-23), any matched unit after it or `event_counters`; so
  `event_counters`'s two `u16[6]` tables at `0x80088510` have neither end fixed,
  and the one-end rule gives `event_counters` nothing. All six tables are defined
  in the data file `game_data_80088420.c`
  ([GAME data files](game_data_files.md)), which says what is missing.
- `0x80088530`-`0x8008853F`: the string `"%d\n"` and twelve zero bytes that
  no code or data word refers to. They could be `animation_joint_matrices`'s or an earlier
  unit's; the earliest is `event_counters` if it defines the `u16` tables, which
  is not shown either. The string has a data file ([unread data](game_unread_data.md)).

- `0x80088C70`-`0x80088C8F`: two identical 16-byte records that no code or
  data word refers to. The behaviour table after them
  (`0x80088C90`-`0x800890BF`, read by `placed_object_loading` and `event_placed_object`) is defined
  in the data file `game_data_80088C90.c`; no owner among
  `line_emitters_and_twin_smoke`-`ground_shadows` is fixed for either. The records have a data file
  too ([unread data](game_unread_data.md)).
- `0x800895C0`-`0x800895CF`: four words (0, 1, 0, 0) that no code reads, in a
  data file ([unread data](game_unread_data.md)). The camera shake presets at `0x800895D0` and the depth-encoding table at
  `0x80089630` after them have data files of their own
  ([GAME data files](game_data_files.md)).
- `actor_attachments` to `slingshot_bands`: `0x80084300`-`0x8008434F`, five vertices read
  only by `slingshot_band_init`. The 51 byte-list pointers in front of them,
  `0x80084230`-`0x800842FB`, which `actor_draw_and_pose` reads, have the data file
  `game_data_80097B70.c` since 2026-12-24, with the lists they point at
  ([GAME data files](game_data_files.md)).


Ranges that this page gives to no unit and that now have typed data-only
files, because the references still decide no single owner
([GAME data files](game_data_files.md)): `0x800859A0`-`0x800859DF`
(`game_data_800859A0.c`), `0x80087260`-`0x80087287` (`game_data_80087260.c`),
`0x80087410`-`0x80087427` (`game_data_80087410.c`),
`0x80088420`-`0x80088527` (`game_data_80088420.c`), `0x800886F0`-`0x800886FA`
(`game_data_800886F0.c`), `0x80088720`-`0x8008873F` (`game_data_80088720.c`),
`0x80088980`-`0x80088988` (`game_data_80088980.c`), `0x80088B10`
(`game_data_80088B10.c`), `0x80089320`-`0x8008946B` (`game_data_80089320.c`),
`0x80089470`-`0x800894B3` (`game_data_80089470.c`), `0x8008D680`-`0x8008D68B`
(`game_data_8008D680.c`), `0x8008F980`-`0x8008FA67` (`game_data_8008F980.c`)
and `0x8008FD70`-`0x8008FEEC` (`game_data_8008FD70.c`).

## Verification

`make game-integrated-raw`: every placement's payload matches the US ROM, the
alignment bytes are zero, the GAME data image matches with 54,492 linked bytes,
and `conker.game.us.integrated.bin` is unchanged (OK).
