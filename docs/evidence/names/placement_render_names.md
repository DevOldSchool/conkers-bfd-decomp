# Placement rendering and scenery

[Names and their evidence](README.md) · [Placed objects](placed_object_names.md) · [Actor poses](actor_pose_names.md) · [Surface math](math_collision_names.md)

These US names await review. Three indices describe one drawn
placement. The [visibility pass](../../../src/game/placed_objects/placed_object_update_and_draw.c)
writes a placement index and depth to a view's list. The renderer
uses the placement index to address a matrix in the current frame
buffer. A trail has its own indices into a history of those matrices.

- **View.** The [loader](../../../src/game/placed_objects/placed_object_loading.c) allocates
  four bytes per placed object per view. At 0x80089240 the four
  references name the addresses of these pointers. The first
  declaration covers the array and the other three are interior labels.
- **Frame.** Two allocations hold one 64-byte fixed-point matrix per
  placement. Initial setup writes both buffers. The [draw preparation
  pass](../../../src/game/system/game_main_loop.c) subsequently builds the matrices
  of visible objects. A placement with transform source 3 retains its
  initial transform.
- **Sample.** The [object trail sampler](../../../src/game/effects/trails/motion_trails.c)
  looks up its owner in view 0. For each of the two frame buffers it
  stores three 64-byte matrices. Actor trails instead store three
  complete sets of joint matrices per frame buffer.

To check the callback pairs, compare the three two-entry tables at
the end of the trail unit. The actor constructor selects type 0 and
the cutscene object's constructor selects type 1. The two release
functions have identical bodies. Their positions in the table
distinguish them.

## Placed object transforms and contacts

The [contact dispatcher](../../../src/game/placed_objects/placed_object_update_and_draw.c) applies
platform motion to actor coordinates. The point helper starts with
the displacement from the object, rotates about the local axes in
X, Z, Y order, then adds linear motion. The actor wrapper also
converts Y spin from degrees to binary angle units.

The aiming routine has no known caller. Its coordinates and arithmetic
identify the target and sound timer. The [record and alignment
checks](../data-layout/game_unread_data.md#aim-tracking-and-the-draw-list-references)
identify the parameter layout and explain the two zero words in the
combined C unit. The original device and source boundary remain open.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15113218` | `placed_objects_build_draw_matrices` | Walks the visible draw lists and writes fixed-point matrices at 64 bytes per placement. Source 3 keeps the load-time matrix. |
| `func_15113C88` | `placed_objects_update_shadows` | Checks per-view alpha, flags and the shadow setting, then creates or destroys each placement's ground shadow. |
| `func_150442C0` | `matrix_translate_local` | Adds the supplied displacement along the three matrix basis vectors to the translation row. Called for a transform sourced from an actor. |
| `func_15114348` | `placed_object_move_point` | Rebuilds the local axes, applies X, Z and Y spin to a point about the object and adds the three linear velocities. |
| `func_1511473C` | `placed_object_carry_actor` | Moves the actor's position with the object and adds its Y spin in 16-bit angle units. Under a further condition it also updates the facing angle. |
| `func_15114CC4` | `placed_object_update_sound_position` | Dynamic sound callback. Reads the owner, copies its coordinates to the source and returns zero on the update path. |
| `func_15114F04` | `placed_object_set_sound_volume_and_pitch` | Calls the dynamic volume and pitch setter with the same callback and owner used by the placed object sound starter. |
| `func_15114F44` | `collision_check_layer_pointers` | In three levels tests the high nibble and word alignment of all three triangle pointers in each of the first two layers. Marks the last activity on failure. |
| `D_800DBF9C` | `gCollisionLayerCheckInput0` | The checker saves its first incoming word after walking both layers. The final store is at 0x15115060. |
| `D_800DBFA0` | `gCollisionLayerCheckInput1` | The same path stores the second input at 0x1511506C. |
| `D_800DBFA4` | `gCollisionLayerCheckInput2` | The third store at 0x15115074 completes the snapshot. No caller or use establishes coordinates or other units for these words. |
| `func_15112520` | `aim_track_first_actor` | Steers yaw and pitch toward actor 0 at Y plus 65 within range and angle limits, or toward the configured angles otherwise. No caller establishes the device. |
| `D_80089200` | `gAimTrackingParams` | The twelve floats and two halfwords fit the same parameters in US, EU, debug and ECTS. No direct reference establishes an active default. |
| `D_80089238` | `gPlacedObjectDrawListRefAlignment` | Eight zero bytes keep the next pointer table at offset 0x40 in the combined source. Compiling the aiming code alone yields the same bytes without this definition. |
| `D_800DBEC0` | `gAimFirstActorDistanceSquared` | Sum of three squared deltas used for range and sound tests by the aiming routine. |
| `D_80089234` | `sAimTurnSoundDelay` | Local static. A large turn arms the sound with −1, then a positive delay counts down by one per call. |
| `D_80089240` | `gPlacedObjectDrawListRefs` | Four addresses of per-view draw list pointers. Visibility writes indices and depths through these references. |
| `D_800DBED0` | `gPlacedObjectDrawLists` | Loader allocates four bytes per placement for each view. The three interior symbols below also have separate declarations. |
| `D_800DBED4` | `gPlacedObjectDrawListView1` | Address of element 1, used by the second draw list reference. |
| `D_800DBED8` | `gPlacedObjectDrawListView2` | Address of element 2, used by the third draw list reference. |
| `D_800DBEDC` | `gPlacedObjectDrawListView3` | Address of element 3, used by the fourth draw list reference. |
| `D_80089250` | `gPlacedObjectMatrixBufferRefs` | Two addresses selected by the frame buffer index. Both the draw code and the motion trail sampler dereference them. |
| `D_800DBEE0` | `gPlacedObjectMatrixBuffer0` | First allocation of 64 bytes per placement. |
| `D_800DBEE4` | `gPlacedObjectMatrixBuffer1` | Second allocation of 64 bytes per placement. Initialization copies each eligible fixed-point matrix across. |
| `D_800DBEFC` | `gPlacedObjectVertexFreeDelay` | [Loading](../../../src/game/placed_objects/placed_object_loading.c) allocates one byte per placement. [Vertex preparation](../../../src/game/collision/collision_surfaces.s) sets the indexed byte to three even on a cache hit. The delayed path of `placed_object_free_vertices` decrements a nonzero byte and frees on the next eligible call after zero. The immediate path bypasses it. |
| `D_800DBF08` | `gPlacedObjectSharedMatrix0` | The initializer calls `matrix_identity` here. Transform source 255 selects this matrix for frame buffer zero. The fixed-point conversion reads the same base plus the frame index times 64. |
| `D_800DBF48` | `gPlacedObjectSharedMatrix1` | Second identity initialization and the 0x40-byte step in the shared transform branch for the other frame buffer. These are the shared inputs to conversion, distinct from the two output buffer pointers. |
| `func_15004574` | `placed_object_cache_mesh_pointers` | Caches the command and source vertex pointers for the selected index unless it is 255. |
| `D_800DBF88` | `gPlacedObjectMeshIndex` | Set to 255 during loading. Used as the placement index for the two cached pointers. |
| `D_800DBF8C` | `gPlacedObjectCachedCommands` | Receives the commands pointer from the selected placement. |
| `D_800DBF90` | `gPlacedObjectCachedSourceVertices` | Receives the source vertex pointer from the same placement. |
| `func_151194D4` | `placed_object_mark_vertex_group` | Walks mesh commands, matches a vertex by XYZ, assigns a group and recursively marks qualifying vertices. |
| `func_151196D4` | `placed_object_init_vertex_groups` | Seeds groups beyond a distance threshold, then packs a rotation pair selector and angle for the slot 82 vertex updater. |

### Drawing and fault checks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150A50C0` | `visibility_filter_tri1_commands` | Both [level drawing](../../../src/game/rendering/level_draw.c) and placement drawing supply a source list, write cursor and view matrix. [The assembly](../../../src/game/rendering/visibility_triangle_filter.s) loads the vertex offset and two matrix columns, then enters the side-plane and depth tests in `visibility_copy_side_tested_triangles`. Only TRI1 commands take the triangle test. |
| `func_151733D8` | `fog_display_list_passthrough` | The [fog unit](../../../src/game/rendering/level_fog.c) returns its first argument unchanged. Level drawing passes 1 and placement drawing passes 0 as the second argument. Neither path advances the cursor in this routine. The unreachable tail remains MATCH-PENDING. |
| `func_150AD770` | `game_raise_syscall` | The [retained entry](../../../src/game/system/game_raise_syscall.s) begins with `syscall 0`. The layer check and other error paths record the last activity before calling it. |
| `D_150AD770` | `gGameSyscallPc` | [The debugger](../../../src/debugger/debugger_0000.c) compares the saved PC with the same instruction and tests Cause against 0x20. This main-side byte address aliases the GAME function. |

### US instruction checks

With an identity view matrix and a side factor of one, a list containing
VTX, TRI1, TRI2 and ENDDL kept TRI1 for a triangle inside the view and
one crossing it. A triangle entirely left, right or behind was dropped.
All five cases copied TRI2 and returned the cursor just past the last
written command. Both values of the fog routine's second argument
preserved the cursor.

A cache hit for placement 1 set just its delay byte to three. Intercepting
`memory_free` over five passes showed a release on pass one for an ordinary
object, pass four for that cached object with transform source 3, and pass
two for a masked object starting at one. The object with flags70 bit 0 set
cleared its handle without freeing. In the shared matrix branch, source
255 with the scaled frame register set to zero and four loaded the two
matrices in order.

Of level values 0 through 255, only 0x12, 0x13 and 0x36 saved the three
distinct input words. For each of three pointers in both layers, a bad high
nibble or unaligned pointer set activity 0x0C00005A before the call to
`game_raise_syscall`. The check intercepted that call before the instruction
ran. It does not test exception handling.

## Motion trail history

The [cutscene event handler](../../../src/game/cutscenes/cutscene_events.c)
distinguishes the two start paths. Compare the immediate removal path
with the stop routine and with the update that fades an expired trail.
The list and matrix block have different lifetimes.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518894C` | `motion_trail_start_for_object` | Extends an existing object timer or creates a type 1 trail with three entries and a 384-byte matrix buffer. |
| `func_15188A58` | `motion_trail_append` | Sets next to null, then appends to the end or writes the head of an empty list. |
| `func_15188AD0` | `motion_trail_remove_actor` | Unlinks the matching actor node, tags the matrix buffer with 2 and frees the node. Stopping only sets the timer to zero. |
| `func_15188E48` | `motion_trail_sample_actor` | Sample slot 0. Shifts the saved joint matrices between frame buffers and copies the owner's current matrices into the newest entry. |
| `func_15188F84` | `motion_trail_sample_object` | Sample slot 1. Searches view 0's draw list for the object and copies its fixed-point matrix. A miss clears the filled count. |
| `func_15189118` | `motion_trails_limit_actor_step` | Walks the history back from the live actor. If the first joint exceeds the step limit, repositions the joints by that ratio. |
| `func_151895A4` | `motion_trail_release_actor_buffer` | Release slot 0. Tags the actor trail buffer with 2 when the fade reaches zero. |
| `func_151895CC` | `motion_trail_release_object_buffer` | Release slot 1. Performs the same operation for the placed object list. |
| `func_151895F4` | `motion_trail_draw_actor` | Draw slot 0. Supplies the saved joint block and alpha to actor draw mode 4, then restores the original hidden parts. |
| `func_151897A4` | `motion_trail_draw_object` | Draw slot 1. Calls the placed object renderer for each saved matrix with a scaled alpha, then restores the object's alpha. |
| `D_8008D580` | `gMotionTrailSampleCallbacks` | Two entries indexed by trail type on a timed update, before fading. |
| `D_8008D588` | `gMotionTrailReleaseCallbacks` | The fade-out branch calls the matching entry immediately before freeing the node. |
| `D_800DF7C0` | `gActorMotionTrailMatrices` | Matrix address for the current saved actor pose, read by the actor renderer. |
| `D_800DF7C4` | `gActorMotionTrailAlpha` | Fade multiplied by the sample weight and shifted down eight bits. The renderer scales actor opacity by this byte. |

## Visibility and surface queries

The [collision tree builder](../../../src/game/levels/level_geometry.c)
returns node and leaf counts for layer 0. Each leaf supplies one
[visibility row](../data-layout/us_visibility_reconstruction.md).
The row has a bit for every node and is rounded up to 16 bytes.
The [assembly index builder](../../../src/game/rendering/visibility_row_index.s) takes
the resulting stride and leaf count in that order.

The [query wrappers](../../../src/game/collision/ground_queries_and_spatial_tree.c) have similar
argument lists. Follow the two Y limits to the placed object overlap
test in [view_box_and_visibility.s](../../../src/game/rendering/view_box_and_visibility.s). Only the
range wrapper forwards those arguments. The final option controls
the fallback-height test. The common query retains its existing
rule exception for the compiler-deleted test.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150025FC` | `visibility_load_level` | Loads the stream and codebook from consecutive bank 5 entries and calls the assembly row index builder. A missing stream clears the global stream pointer. |
| `D_800DBE28` | `gVisibilityRowBytes` | Node count rounded up to bytes and aligned to 16. Passed as the first argument to the row index builder. |
| `D_800DBE2A` | `gVisibilityNodeCount` | Receives the node count for collision layer 0. There is one bit per node before row alignment. |
| `D_800DBE2C` | `gVisibilityRowCount` | Receives the leaf count for layer 0 and becomes the second argument to the row index builder. |
| `func_1503F800` | `visibility_cull_point_xz` | Descends the layer 0 tree. A missing view bit or an exhausted search returns 1. A containing leaf with the bit set returns 0. |
| `func_1503F904` | `visibility_cull_actor` | Tests the actor's truncated X and Z coordinates against the requested view. |
| `func_15005EA0` | `camera_reset_distance_preset` | Sets distance and angle offset presets to 1, enables all four distance choices and applies the distance preset. |
| `func_15018F08` | `view_draw_second_level_pass` | Runs the second level callback, draws layer 1 in both passes and draws ground sprites with argument 2. |
| `func_15002F40` | `collision_set_actor_floor_margin` | Sets the margin to 150 for the two volcano races, otherwise 85 in multiplayer and 50 in single player. |
| `D_800DBE64` | `gCollisionActorFloorMargin` | The surface query uses this value for an actor and a fixed 50 otherwise. |
| `func_1510E670` | `collision_candidate_has_nonnegative_normal_y` | Uses the cross product of the triangle edges. A missing triangle and a negative Y component both return zero. |
| `func_1510E7A4` | `collision_query_ground_in_range` | Passes both caller-supplied Y limits to the common query with the last option cleared. |
| `func_1510E82C` | `collision_query_ground_default` | Supplies Y limits −10000 and 20000 and clears the last option. |
| `func_1510E8BC` | `collision_query_ground_with_fallback_mode` | Uses the same fixed limits even though it receives two extra floats. Forwards the final argument that can suppress the fallback search. |
| `func_1510E950` | `collision_query_surfaces` | Collects candidate surfaces by layer. Selects ground height, optionally returns water height and records ceiling height separately. A close placement contact can set the actor bit in its mask. |
| `func_1510F648` | `collision_get_placed_object_height` | Searches layer 2 for a placed object surface. Returns the first candidate's height divided by 256, or −10000 on a miss. |
| `func_1510F720` | `collision_collect_overlapping_leaves` | Uses strict X and Z bounds to descend the spatial tree and writes overlapping leaf pointers for the shadow walk. |
| `func_1510F820` | `collision_get_slope_direction` | Returns raw triangle slopes and a vector in that direction scaled to length 50. A flat triangle uses (1, 0). |
| `D_800DBE54` | `gCollisionHighestCandidateY` | Initialized to −10000. The candidate loop replaces it whenever the height under test is larger. |
| `D_800DBE58` | `gCollisionCeilingY` | Receives the same value that the query writes to the actor ceiling field when an actor is supplied. |
| `D_800DBE60` | `gCollisionGroundObjectIndexPlusOne` | Set to zero before the query. On the placed object material path it receives the candidate ID plus one, which selects the contact mask. |
| `D_800DBE68` | `gCollisionQueryX` | Receives the X coordinate at the start of the query and in the separate position-based collision path. |
| `D_800DBE6C` | `gCollisionQueryY` | Same two assignments for Y. |
| `D_800DBE70` | `gCollisionQueryZ` | Same two assignments for Z. |

## Scenery textures

The [Dino Arena initializer](../../../src/game/levels/level_init_dino_arena.c)
creates both the ten texture swings and the single orbit record.
The [orbit updater](../../../src/game/rendering/level_texture_orbit.c) computes the
offsets inside the primary branch and reuses them in the secondary
branch. A secondary-only record would read uninitialized offsets.
The existing exception and code are unchanged in this respect.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1500FE30` | `texture_swings_init` | Allocates ten records in two groups of five, chooses initial positions and copies each target speed into its active speed. |
| `func_1500FF9C` | `level_dino_arena_init_texture_orbit` | Registers the arena texture with rate 173 and amplitude 117. Called from the Dino Arena level initializer. |
| `func_15000AC0` | `level_texture_orbit_reset` | Clears the registration count during level loading. |
| `func_1510BF60` | `display_list_find_texture_vertex_span` | Scans for the requested texture occurrence. Uses the triangle indices to choose the first vertex and the size of the span. |
| `func_1510C4AC` | `level_texture_orbit_create` | Refuses a second record. Saves the original S and T values for the primary and secondary display lists. |
| `func_1510C8A8` | `level_texture_orbit_update` | Advances a phase by the tick-scaled rate. Applies sine to S and cosine to T relative to the saved coordinates. |
| `func_151749A0` | `level_texture_advance_frame` | Increments the frame when the elapsed ticks exceed the first argument, wraps at the second and clears the tick counter. |
| `D_800B0E04` | `gLevelSecondaryDisplayList` | Interior label for element 1 of the four level display list pointers. The orbit creator uses the second set of level vertices. |
| `D_800917B8` | `gDinoArenaOrbitTextureId` | The arena passes this texture ID for the primary span. The secondary search takes the ID directly. |
| `D_800D9E60` | `gLevelTextureOrbits` | Stores the pointer to the sole registered orbit record. |
| `D_800D9E64` | `gLevelTextureOrbitCount` | A byte reset on load, checked before allocation and used as the bound in the scenery update. |
| `D_800DD405` | `gLevelTextureFrame` | Level setup clears it. The Harbour draw reads it as a frame offset and another draw uses it divided by four. |
| `D_800DD406` | `gLevelTextureFrameTicks` | Byte accumulator for the timed frame changes in the safe and harbour callbacks. |

## Ground sprite selection and drawing

The six [method pairs](../../../src/game/effects/ground/ground_sprite_rendering.c)
give a role to three similar [triangle scatterers](../../../src/game/zones/zone_lights_and_ground_sprites.c).
Each uses the same interpolation weights. The stored animation length
and the matching update function distinguish slots 2, 3 and 5.
Slots 0 and 4 have no update function.

The level's list of resource choices and the variant choices below
have different layouts. A slot maps to a texture descriptor and a
variant row. The sprite's variant selects one of eight entries in
that row. The vertex builder can then reuse the very same method
index that created the sprite.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1500BE40` | `ground_sprites_reset_vertex_buffers` | Clears both frame buffer pointers and sets the draw capacity to 110. |
| `func_1500B8F4` | `ground_sprites_place_rising` | Method 2. Scatters the requested count on a triangle and writes 87 to the slot's animation length. |
| `func_1500BAB8` | `ground_sprites_place_held_frame` | Method 3. The same scatter with an animation length of 8 and the hold on frame 3. |
| `func_1500BC7C` | `ground_sprites_place_arcing` | Method 5. The scatter with an animation length of 33 and the parabolic height update. |
| `func_1517B500` | `ground_sprite_update_height` | Method 1. Advances the phase at three halves of its input, wraps by texture frame count and varies height around 41. |
| `func_1517B6E8` | `ground_sprite_update_rising` | Method 2. From phase 0x600, shifts X and Y, reduces alpha and holds the frame at 6. |
| `func_1517B7A8` | `ground_sprite_update_held_frame` | Method 3. Holds phase at 0x300 from 0x300 through 0x500 inclusive, then subtracts 0x200. |
| `func_1517B7F8` | `ground_sprite_update_arcing` | Method 5. Uses a quadratic Y offset about phase 0x600 and skips the sprite from 0xD00. |
| `func_1517B89C` | `ground_sprites_sort_by_axis` | Partitions the sprite array recursively by X or Z according to the selected axis. |
| `func_1517BBAC` | `ground_sprites_build_visible` | Chooses the sort axis and traversal direction from view yaw. Tests distance, updates the selected resource and builds four vertices per accepted sprite. |
| `func_1517CFC4` | `ground_sprites_unpack_textures` | Processes each pending texture buffer into the slot's first frame, frees the source on that path and clears the buffer field. |
| `func_1517D074` | `ground_sprite_draw_billboard` | Uses the supplied yaw, radius, height and texture dimensions to emit a quad with two triangles. |
| `func_1517D578` | `ground_sprite_queue_billboard` | Stores a position, yaw, dimensions and frame when the queue has fewer than three entries. |
| `func_1517D5FC` | `ground_sprite_queue_for_view` | Uses the selected camera's yaw and the billboard phase divided by eight. Called by the cutscene track player. |
| `func_1517DE5C` | `ground_sprites_update_visible` | Clears the 15 active flags, rebuilds around actor 0 with radius 1500 and clears inactive frame references. |
| `func_1517E05C` | `ground_sprites_set_touch_point` | Stores the XYZ point for a test against sprites within 80 units. The test uses zero X to mean inactive. |
| `D_8008CEB0` | `gGroundSpriteBillboardCount` | The queue increments it up to three. The flush loop drains it in reverse order. |
| `D_8008CEB4` | `gGroundSpriteSortAxis` | Selects the partition coordinate. A change in view direction can trigger a new sort. |
| `D_8008CF00` | `gGroundSpriteVariantChoices` | Five rows of eight creator indices and parameters. Both creation and update use the slot's row and the sprite variant. |
| `D_8008CFA0` | `gGroundSpriteSetupDL` | The draw path calls this list to load the model-view matrix and select geometry, texture and combine modes. |
| `D_80095CE0` | `gGroundSpriteTextureInfo` | The 69 texture descriptors provide dimensions, frame counts, sizes and flags. The original size is retained. |
| `D_800DD470` | `gGroundSpriteTouchPoint` | Three coordinates written by the interaction setter. The visible sprite pass clears X at the end. |
| `D_800DD478` | `gGroundSpriteFrameAddresses` | The draw code indexes 26 frame addresses per texture slot. The first address also receives the unpacked texture data. |
| `D_800DDB80` | `gGroundSpriteTexCoordLimits` | The loader computes the maximum S and T from each texture. Quad construction copies them to the outer corners. |
| `D_800DDBC0` | `gGroundSpriteTextureIds` | Maps one of 15 resource slots to an index in the texture descriptors. |
| `D_800DDBD0` | `gGroundSpriteAnimationLengths` | Shifted left by eight to form the phase limit. Several placement methods overwrite the texture's original frame count. |
| `D_800DDBE0` | `gGroundSpriteTouchedFrames` | The alternate frame index used by the vertex builder when the touched byte exceeds 32. |
| `D_800DDC00` | `gGroundSpriteTwoPhaseMask` | Selects between two phases by the last argument's low bit. Otherwise the sprite index selects one of four. |
| `D_800DDC04` | `gGroundSpriteBounceMask` | The update reflects phases at the ends when the slot bit is set and wraps them otherwise. |
| `D_800DDC08` | `gGroundSpriteRandomDirectionMask` | Enables random changes to the direction bits in the reflecting branch. |
| `D_800DDC10` | `gGroundSpriteReverseBits` | Four bits per slot. Set bits subtract speed and a reflected phase toggles its bit. |
| `D_800DDC40` | `gGroundSpriteNearestDistances` | Initialized to 32767 for each slot and replaced when a closer sprite is found. |
| `D_800DDC80` | `gGroundSpriteChoiceRows` | The low byte of the slot's selector with bit 7 removed. Used as the row of the creator table. |
| `D_800DDC90` | `gGroundSpritePhases` | Four fixed-point phases per slot. Creation initializes 60 values and the generator reads one by the sprite's phase index. |
| `D_800DDD0C` | `gGroundSpriteDrawCapacity` | Set to 110 at reset. Both the visible sprite loop and the separate billboard draw test this limit. |
| `D_800DDD10` | `gGroundSpriteVertexBuffers` | Two pointers selected by the frame buffer index. The draw path reads groups of four vertices. |
| `D_800DDD1C` | `gGroundSpriteBillboardPhase` | The flush advances by five and wraps at 200. The queue helper selects a frame by shifting right three. |
| `D_800DDD24` | `gGroundSpriteBillboardTextureBase` | Passed to the flush, which adds the selected frame times 1280 before drawing. |
| `D_800DDD28` | `gGroundSpriteBillboards` | Three queued records. The last one appended is the first one drawn. |
| `D_800DDD58` | `gGroundSpriteDrawCount` | The visible pass writes the count. Flushing the separate billboard queue saves and restores it. |
| `D_800BE438` | `gGroundSpriteDimensions` | Stores half-width and height from the texture descriptor. The sprite creator scales those two values down by four. |
| `D_800BE478` | `gGroundSpriteTriangleCounts` | Cleared per resource, incremented for each triangle with that resource and checked before loading textures. |
| `D_800DDBF0` | `gGroundSpriteDrawPasses` | Texture flag 0x80 selects pass 2, otherwise pass 1. The builder stores the pass in the second vertex flag and the draw loop compares it with the requested pass. |
