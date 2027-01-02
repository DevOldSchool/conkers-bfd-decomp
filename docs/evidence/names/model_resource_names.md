# Model resources, render effects and zone lighting

[Names and their evidence](README.md) · [Actor poses](actor_pose_names.md) · [Model attachments](model_attachment_names.md)

These US names await review. The [model loader](../../../src/game/models/model_resources.c)
keeps separate pointers to model vertices, the table of vertex offsets
and the animation routes. The [actor](../../../include/types.h) has seven
pairs of vertex pointers at offset `0x28C`, now called
`representationVertices`. Each pair belongs to one representation.
Both entries can point at the shared model data. A private copy is
possible when the actor needs different vertex data.

## Which model owns an animation route?

The lookup searches five lists in order. It takes the first model in
the matching list as the asset index for bank `0x0F`. A model outside
these lists supplies its own index. On success the loader advances past
the 16-byte header, relocates route events, counts the records before
descriptor 999 and shares the pointer and count. The failure path shares
a cleared pointer and zero count. The model used for drawing can differ
from the model that supplied its routes.

The [model header](../../../include/game_effects.h) describes bank 1.
Its vertex offsets are indices into the vertex array. The byte count
of this table divided by four is the number of offsets. That count is
distinct from the vertex or triangle count.

## Model data and animation routes

See the [route and offset evidence](../assets/naming/actor_representation_asset_semantics.md)
and the [table extents](../data-layout/game_rodata_tables.md). In the
SDK’s F3DEX2 definitions in `PR/gbi.h`, vertex, move-memory and end
commands are `0x01`, `0xDC` and `0xDF`. The triangle counter also
recognizes a packed form by its high nibble.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1503D368` | `model_relocate_display_list` | Walks eight-byte commands through G_ENDDL. Relocates the second word of G_VTX and G_MOVEMEM with index 0x0E, subject to the shared offset check. |
| `func_1503D45C` | `animation_routes_relocate_pairs` | Adds the supplied base to the first word of successive eight-byte pairs until a zero offset. The route loader passes the first header pointer and the records’ base. |
| `func_1503D510` | `model_share_animation_routes` | Copies the selected model’s route pointer and count to every member of its group. Also propagates a failed load. |
| `func_1503D5F0` | `model_get_animation_route_source` | Returns the first model in the matching list or the supplied model for a nonmember. |
| `func_1503D660` | `model_load_animation_routes` | Uses bank 0x0F and the representative model. Relocates the header and event offsets, then shares the resulting pointer and count. |
| `func_1503D804` | `model_save_texture_coordinates` | For model 0x24, saves both texture coordinates of 94 vertices in separately allocated storage on first use. |
| `func_1503D984` | `model_count_display_list_triangles` | Counts one triangle for opcode 5, two for 6 and four for a high nibble of 1. Stops each list at G_ENDDL. |
| `func_1503DA3C` | `model_get_data_byte` | Reads an indexed byte from the header’s data_address region. Returns 0xFF if absent or out of bounds. |
| `func_1503DA9C` | `actor_prepare_representation_model` | Loads model resources or prepares batches and textures on a cached model. Then prepares the actor’s vertex buffers for the selected representation. |
| `func_1503DD1C` | `model_release_flat_textures` | Walks the model’s texture descriptors and calls the immediate release helper for resolved entries, skipping the empty marker. |
| `D_800C4020` | `gModelVertexOffsets` | Tables from the vertices field of the model header. The saved-coordinate path adds the selected value to a Vtx pointer. |
| `D_800C4310` | `gModelVertexOffsetCounts` | The model loader shifts vertexSize right by two. The vertex-set loops use this count when indexing gModelVertexOffsets. |
| `D_800C5048` | `gModelNormals` | Receives the normals field of the relocated model header. |
| `D_800C5A90` | `gModelAnimationRouteCounts` | The event relocation loop measures the number of routes before descriptor 999. A zero count prevents animation allocation. |
| `D_800C6360` | `gModelSavedTextureCoords` | Pairs of signed halfwords filled from the two texture coordinates of each vertex. Freed by the model cleanup path. |
| `D_80084410` | `gModelRouteGroups` | Selects five lists of models whose routes are shared. List order determines the resource requested. |
| `D_80098888` | `gModelRouteGroupSizes` | The grouping and sharing loops use lengths 20, 3, 2, 5 and 4. |
| `D_80098860` | `gModelRouteGroup0` | Group 0 has 20 entries and uses model 0 as its route source. |
| `D_80098874` | `gModelRouteGroup1` | Group 1 has three entries and uses model 21. |
| `D_80098878` | `gModelRouteGroup2` | Group 2 has two entries and uses model 58. |
| `D_8009887C` | `gModelRouteGroup3` | Group 3 has five entries and uses model 90. Model 116 occurs twice. |
| `D_80098884` | `gModelRouteGroup4` | Group 4 has four entries and uses model 5. |

## Representation lifetime

The [actor resource routines](../../../src/game/actors/actor_spawning_and_shots.c) distinguish
a reference to shared vertices from a private allocation. The release
path compares pointers and checks other actors. The reference byte and
the model release timer have separate uses.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150832AC` | `actor_allocate_view_lights` | Allocates a light array for each active view and an ambient light. With no model limit it requests five lights for player zero and three otherwise. |
| `func_150838EC` | `actor_allocate_animation` | Checks the route pointer and count, allocates animation state, clears the first 0x40 bytes and starts the requested animation. |
| `func_15084044` | `actor_prepare_representation_vertices` | Fills the representation’s two vertex slots. Can use the shared vertices or allocate and copy private data. |
| `func_1508434C` | `actor_release_all_representation_vertices` | Iterates the actor’s representations and calls the per-entry cleanup. |
| `func_150843AC` | `actor_release_representation_vertices` | Retags private buffers, decrements the shared reference count where applicable and clears the slots. |
| `func_15084558` | `actor_release_model_resources` | Releases representation vertices and checks the other actors’ models before releasing animation routes, descriptors and model resources. |
| `D_800D1F80` | `gModelVertexReferences` | Incremented for actor buffer slots that use the model’s shared vertices. The release helper decrements it when dropping those slots. |

## Flat assets and placed objects

[flat_asset_load and flat_asset_release_unused](../../../src/game/system/flat_asset_cache_and_tint.c)
use two bookkeeping arrays. A retained load increments a reference byte
up to 255. The other array, already named `gFlatAssetUsers`, holds
state and flags. Compare [state 3](../../../src/game/system/texture_list_release.c)
with [state 2 and the direct free path](../../../src/game/placed_objects/texture_bindings_and_release.c).
The [reset](../../../src/game/levels/level_model_and_collision.c) also selects which levels
restrict the scan.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510D720` | `flat_asset_release_delayed` | Drops a reference. The last reference schedules state 2 for the release scan. The existing flat_asset_release uses state 3. |
| `func_1510D7AC` | `flat_asset_release_immediate` | When the count reaches zero, frees the extra allocation if flagged, frees the main data, restores the −1 pointer and clears the state. |
| `func_1510D874` | `placed_object_add_texture_binding` | Appends an object, pixel and palette bases and segment numbers while the count is below eight. |
| `func_1510D8C0` | `placed_object_emit_texture_segments` | Emits gSPSegment for each matching pixel base and for its palette if present. |
| `D_800D9ED0` | `gPlacedObjectTextureBindingCount` | Reset by placed_object_reset_texture_binding_count. Bounds both insertion and the draw loop. |
| `D_800D9ED8` | `gPlacedObjectTextureBindings` | Eight binding records. Each supplies a pixel segment and an optional palette segment. |
| `D_800D9F60` | `gFlatAssetScanRestricted` | Set for the barn interior and volcano race by flat_assets_reset. The release loop then requires a second flag before scanning. |

## Reflected actors and attachments

The [reflection queue](../../../src/game/rendering/actor_reflections.c) starts the record
with a matrix address. The next four bytes hold alpha, red, green and
blue. Actor index, actor ID, attachment ID and the attachment flag
complete the 12-byte record. The draw paths read the same offsets.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15034F30` | `actor_build_reflection_matrices` | Modes 0 and 1 reflect height about a plane. Mode 2 rotates into local space, reflects X and rotates back. The routine can also update opacity. |
| `func_150356C8` | `actor_reserve_reflection` | Returns the next 12-byte record and advances the count. At 15 entries it returns null. |
| `func_15035714` | `actor_reflection_is_culled` | Tests the model bounds against the view. A nonzero result makes the caller drop the entry before reserving joint matrices. |
| `func_15035D6C` | `attachment_draw_reflections` | Selects records by actor and attachment IDs. Combines reflection alpha with attachment opacity and sets the matrix segment. |
| `D_800C3F08` | `gActorReflections` | Record storage used by the actor and attachment draw paths. The byte stride agrees with the typed entries in actor_draw_queued_models. |

## Ground shadow effects

[Effect 0x4B](../../../src/game/effects/effect_dispatch_and_lifetime.c) points to the
[ground-shadow routines](../../../src/game/rendering/ground_shadows.c) and their
setup display list. The [actor](../../../src/game/actors/actor_draw_and_pose.c)
and [placed object](../../../src/game/placed_objects/placed_object_update_and_draw.c) callers supply
different source modes. The [projected shadow pass](display_list_shadow_names.md)
uses its own geometry.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510D970` | `ground_shadow_create` | Creates effect 0x4B and initializes both sets of four vertex texture coordinates. Stores the source, mode, texture index and flags. |
| `func_1510DA84` | `ground_shadow_update` | Uses the actor or placed object as its source. Computes ground height, floor slopes, quad positions and alpha. |
| `func_1510E120` | `ground_shadow_draw` | Uses the current matrix and vertex buffer, loads a flat texture by index and draws the quad with its current alpha. |
| `func_1510E388` | `collision_triangle_slopes` | Solves for the change in Y per unit X and Z from a triangle. Accepts vertex pointers or a coordinate array. The callers test its success result. |
| `func_1510E634` | `ground_shadow_restore_matrix` | Post-draw callback for effect 0x4B. Emits a matrix command using gMatrixIdentity. |
| `D_800890C0` | `gGroundShadowSetupDisplayList` | Display list in the same effect record as the update, draw and restore callbacks. Turns on texturing and selects the combiner and culling state. |
| `D_80091770` | `gGroundShadowTextureIds` | Three asset IDs indexed by the texture byte in ground_shadow_draw. |

## View tint

[views_reset_tint](../../../src/game/rendering/view_tint_reset.c) loads the
[presets](../../../src/game/data/game_data_800A2CD0.c) for four views.
[Zone events](../../../src/game/zones/zone_triggers.c) can provide another target.
The [update](../../../src/game/system/flat_asset_cache_and_tint.c) adds the positive adjustment
to the primitive color or its negative magnitude to the environment
color. Both channels are capped at 127.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1510CB10` | `view_update_tint` | Moves the three current channels toward the override or default. Adds a cosine wave and adjusts the primitive and environment colors separately. |
| `D_800D9E70` | `gViewTintPhases` | Per-view RGB phases. The cosine uses the high eight bits of each 12-bit phase. |
| `D_800D9E88` | `gViewTintRates` | Added to the phases every update, one value per channel and view. |
| `D_800D9E98` | `gViewTintAmplitudes` | Multiply the channel cosine values. |
| `D_800D9EA8` | `gViewTintCurrent` | Per-view RGB values advanced by up to twice the number of elapsed ticks toward the target. |
| `D_800D9EB4` | `gViewTintBase` | Default RGB target shared by the views. |
| `D_800D9EB8` | `gViewTintOverrides` | RGB targets supplied by the zone code for a particular view. The first channel enables the override and is cleared after use. |
| `D_800A2CD0` | `gViewTintPresets` | Seven rows selecting a rate, amplitude and base triplet. Indexed by the scene’s viewTint setting. |
| `D_800A2CE8` | `gViewTintRatePresets` | All seven presets select the one stored rate triplet. |
| `D_800A2CEC` | `gViewTintAmplitudePresets` | Seven RGB amplitude triplets. |
| `D_800A2D04` | `gViewTintBasePresets` | Seven RGB base triplets. |

## Zone actions and ambient light

Event case 9 in [zone_triggers.c](../../../src/game/zones/zone_triggers.c)
calls the [zone dispatcher](../../../src/game/rendering/lights_and_zone_actions.c). Slot 1
selects an ambient callback. The [cavern initializer](../../../src/game/levels/level_init_bronto_cavern.c)
seeds its state. The bound of the empty test in slot 2 is unproved,
so that entry keeps its address name. The hit names retain the observed
codes. The numbers do not identify the cause of a hit. See also
[slot 3](../../../src/game/effects/windmill_and_cutscene_effects.c), [slot 4](../../../src/game/effects/fire/flame_column_release_and_trigger.c)
and [slot 9](../../../src/game/zones/impact_sparks_and_damage_stages.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515F1B0` | `weighted_zone_create` | Allocates a WeightedZone, records the zone, its volume and its area, and clears the next link. |
| `func_1515F25C` | `weighted_zone_prepend` | Inserts the supplied node before the current head. The caller passes the address of gWeightedZones. |
| `func_1515F270` | `zone_dispatch_action` | Called by event case 9. Bounds the word at zone offset 0x18 to the 12 table slots and calls a non-null handler with the actor and zone. |
| `func_1515F2B8` | `zone_apply_hit_6001d` | Slot 0 calls actor_take_hit with code 0x6001D, the facing angle and source −1. |
| `func_1515F2E8` | `zone_select_ambient_light` | Slot 1 checks actor byte 0x3B for 1, then zone offset 0x1C for a valid ambient handler index. |
| `func_150AF2E0` | `zone_create_ground_vapor` | Slot 3 passes the top and bottom heights of the zone to ground_vapor_create_near_camera. |
| `func_151A6B68` | `zone_apply_hit_60034` | Slot 4 looks up the associated actor, passing its index or −1 with hit code 0x60034. |
| `func_1515FB94` | `zone_apply_hit_6002d` | Slot 5 passes hit code 0x6002D, the facing angle and source −1. |
| `func_1515FC60` | `zone_burst_player` | Slot 6 can skip an inner radius. Otherwise it applies hit 0x2F, bursts the actor into parts, hides the body and calls player_die. |
| `func_1515FC34` | `zone_apply_hit_33` | Slot 7 uses hit code 0x33 with the fixed angle 0xC000. |
| `func_1515FBC4` | `zone_apply_hit_6002e` | Slot 8 gets a source actor index or −1 for code 0x6002E. |
| `func_150F884C` | `zone_send_timed_effect_event` | Slot 9 passes the zone pointer to timed_effect_send_event with event 0x3F. |
| `func_1515F338` | `zone_ambient_preset_0` | Moves the stored RGB channels halfway toward 97, 96 and 98 and sets the ambient color. |
| `func_1515F5C4` | `zone_ambient_preset_1` | Uses the same update toward 229, 253 and 160. |
| `func_1515F850` | `zone_pulse_ambient_light` | Uses sine to set three targets, smooths each channel toward its target and advances the phase by 0.071 times the frame step. |
| `D_8008B090` | `gZoneActionHandlers` | The 12 entries of zone_dispatch_action. Slot 10 is null and slot 11 requests drifting models. |
| `D_8008B0C0` | `gZoneAmbientHandlers` | Three entries selected by the second zone parameter in slot 1. |
| `D_800DCD94` | `gZoneAmbientRed` | Smoothed red channel. Initialized from the current ambient color in level_w1_bronto_cavern_init. |
| `D_800DCD98` | `gZoneAmbientGreen` | Smoothed green channel, initialized and consumed with red. |
| `D_800DCD9C` | `gZoneAmbientBlue` | Smoothed blue channel, initialized and consumed with red. |
| `D_800DCDA0` | `gZoneAmbientPhase` | Starts at zero in the cavern initializer. The pulsing handler wraps this angle at two pi. |
