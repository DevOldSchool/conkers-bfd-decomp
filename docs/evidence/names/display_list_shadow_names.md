# Display-list checks and projected shadows

[Names and their evidence](README.md) · [System names](system_names.md)

These names describe the US code and await review.

## Display-list callbacks

The [checker](../../../src/game/rendering/display_list_checker.c) indexes
`gDisplayListCheckCallbacks` with the first byte of a command. Both the
range walk and the context dump use this table. Its 256 words at
`0x800844B0` identify 56 distinct callbacks. All 56 bodies are empty.
The names identify the **slot** each handles. The tests for bad vertex,
triangle and list commands live separately in `display_list_check_commands`.

The command names below use the F3DEX2 definitions in
`lib/ultralib/include/PR/gbi.h` with `F3DEX_GBI_2` set, as in this unit.
The game packs four triangles into commands with high nibble 1.
See the [shadow writer](../../../src/game/rendering/projected_shadows.c) and the
[triangle reader](../../../src/game/rendering/visibility_triangle_filter.s). No slot points to
the empty function at `0x15040A4C`. Its [name](empty_entries_and_reset_state.md)
records that distinction without assigning a command.

| Opcode | Command | Was | Callback |
| --- | --- | --- | --- |
| `0x00` | `G_NOOP` | `func_1504092C` | `display_list_handle_noop` |
| `0x01` | `G_VTX` | `func_150407A0` | `display_list_handle_vtx` |
| `0x02` | `G_MODIFYVTX` | `func_150407A8` | `display_list_handle_modify_vtx` |
| `0x03` | `G_CULLDL` | `func_150407B4` | `display_list_handle_cull_dl` |
| `0x04` | `G_BRANCH_Z` | `func_150407C0` | `display_list_handle_branch_z` |
| `0x05` | `G_TRI1` | `func_1504086C` | `display_list_handle_tri1` |
| `0x06` | `G_TRI2` | `func_15040814` | `display_list_handle_tri2` |
| `0x07` | `G_QUAD` | `func_15040808` | `display_list_handle_quad` |
| `0x08` | `G_LINE3D` | `func_150407CC` | `display_list_handle_line3d` |
| `0x09–0x0F, 0x20–0xD2` | Other slots | `func_15040748` | `display_list_handle_default` |
| `0x10–0x1F` | Packed TRI4 | `func_15040820` | `display_list_handle_tri4` |
| `0xD3` | `G_SPECIAL_3` | `func_15040998` | `display_list_handle_special_3` |
| `0xD4` | `G_SPECIAL_2` | `func_150409A4` | `display_list_handle_special_2` |
| `0xD5` | `G_SPECIAL_1` | `func_150409B0` | `display_list_handle_special_1` |
| `0xD6` | `G_DMA_IO` | `func_150409BC` | `display_list_handle_dma_io` |
| `0xD7` | `G_TEXTURE` | `func_15040D6C` | `display_list_handle_texture` |
| `0xD8` | `G_POPMTX` | `func_15040A28` | `display_list_handle_pop_mtx` |
| `0xD9` | `G_GEOMETRYMODE` | `func_15040A40` | `display_list_handle_geometry_mode` |
| `0xDA` | `G_MTX` | `func_15040A34` | `display_list_handle_mtx` |
| `0xDB` | `G_MOVEWORD` | `func_15040A6C` | `display_list_handle_move_word` |
| `0xDC` | `G_MOVEMEM` | `func_15040A60` | `display_list_handle_move_mem` |
| `0xDD` | `G_LOAD_UCODE` | `func_15040A54` | `display_list_handle_load_ucode` |
| `0xDE` | `G_DL` | `func_150408F0` | `display_list_handle_dl` |
| `0xDF` | `G_ENDDL` | `func_15040A1C` | `display_list_handle_end_dl` |
| `0xE0` | `G_SPNOOP` | `func_15040938` | `display_list_handle_sp_noop` |
| `0xE1` | `G_RDPHALF_1` | `func_150407D8` | `display_list_handle_rdp_half_1` |
| `0xE2` | `G_SETOTHERMODE_L` | `func_15040908` | `display_list_handle_set_other_mode_l` |
| `0xE3` | `G_SETOTHERMODE_H` | `func_150408FC` | `display_list_handle_set_other_mode_h` |
| `0xE4` | `G_TEXRECT` | `func_150409E0` | `display_list_handle_tex_rect` |
| `0xE5` | `G_TEXRECTFLIP` | `func_150409EC` | `display_list_handle_tex_rect_flip` |
| `0xE6` | `G_RDPLOADSYNC` | `func_150408B4` | `display_list_handle_rdp_load_sync` |
| `0xE7` | `G_RDPPIPESYNC` | `func_150408A8` | `display_list_handle_rdp_pipe_sync` |
| `0xE8` | `G_RDPTILESYNC` | `func_15040890` | `display_list_handle_rdp_tile_sync` |
| `0xE9` | `G_RDPFULLSYNC` | `func_1504089C` | `display_list_handle_rdp_full_sync` |
| `0xEA` | `G_SETKEYGB` | `func_150407F0` | `display_list_handle_set_key_gb` |
| `0xEB` | `G_SETKEYR` | `func_150407FC` | `display_list_handle_set_key_r` |
| `0xEC` | `G_SETCONVERT` | `func_15040914` | `display_list_handle_set_convert` |
| `0xED` | `G_SETSCISSOR` | `func_15040920` | `display_list_handle_set_scissor` |
| `0xEE` | `G_SETPRIMDEPTH` | `func_15040D60` | `display_list_handle_set_prim_depth` |
| `0xEF` | `G_RDPSETOTHERMODE` | `func_15040D78` | `display_list_handle_rdp_set_other_mode` |
| `0xF0` | `G_LOADTLUT` | `func_15040878` | `display_list_handle_load_tlut` |
| `0xF1` | `G_RDPHALF_2` | `func_150407E4` | `display_list_handle_rdp_half_2` |
| `0xF2` | `G_SETTILESIZE` | `func_15040A10` | `display_list_handle_set_tile_size` |
| `0xF3` | `G_LOADBLOCK` | `func_150409F8` | `display_list_handle_load_block` |
| `0xF4` | `G_LOADTILE` | `func_15040884` | `display_list_handle_load_tile` |
| `0xF5` | `G_SETTILE` | `func_15040A04` | `display_list_handle_set_tile` |
| `0xF6` | `G_FILLRECT` | `func_150409D4` | `display_list_handle_fill_rect` |
| `0xF7` | `G_SETFILLCOLOR` | `func_150409C8` | `display_list_handle_set_fill_color` |
| `0xF8` | `G_SETFOGCOLOR` | `func_1504098C` | `display_list_handle_set_fog_color` |
| `0xF9` | `G_SETBLENDCOLOR` | `func_15040980` | `display_list_handle_set_blend_color` |
| `0xFA` | `G_SETPRIMCOLOR` | `func_15040974` | `display_list_handle_set_prim_color` |
| `0xFB` | `G_SETENVCOLOR` | `func_15040968` | `display_list_handle_set_env_color` |
| `0xFC` | `G_SETCOMBINE` | `func_150408C0` | `display_list_handle_set_combine` |
| `0xFD` | `G_SETTIMG` | `func_1504095C` | `display_list_handle_set_timg` |
| `0xFE` | `G_SETZIMG` | `func_15040950` | `display_list_handle_set_zimg` |
| `0xFF` | `G_SETCIMG` | `func_15040944` | `display_list_handle_set_cimg` |

## Display-list traversal

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15040A78` | `display_list_call_handlers_in_range` | Walks from the list start, follows nested lists and dispatches from the first selected command through the last. The [matrix test](../matching/pending_functions_20270101.md#matrix-command-in-func_15040a78) survives in ECTS. |
| `D_800848B0` | `gDisplayListCheckTextureImage` | Saves word 1 of G_SETTIMG for the cached asset lookup after dispatch. |
| `D_800C68A0` | `gDisplayListCheckPipeSyncPending` | Drawing commands set it. G_RDPPIPESYNC clears it. A state change while set triggers diagnostics. |
| `D_800C68A1` | `gDisplayListCheckDepth` | Counts nested G_DL visits and trips the limit at 20. |

## Shadow projection and texture

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15184368` | `shadow_prepare_projection` | Chooses a light or fallback, fits a projection to eight corners and writes the fixed matrix. Its return value sets the distance cutoff for the next light. |
| `func_15184DF0` | `shadow_get_caster_distance_and_extents` | Rejects distances above 2000 and degenerate bounds. Returns the camera distance and pads the measured extents by 1.3. |
| `func_15184FA4` | `shadow_draw_actor_to_texture` | Selects the offscreen color image and draws the model. The receiver pass loads that image as a 64 × 64 intensity texture. |
| `D_8008D3E0` | `gShadowVertexBudget` | Sizes the receiver and vertex allocations. The next budget is the emitted count plus 48 if the limit was reached. |
| `D_8008D3E8` | `gShadowTextureViewport` | The viewport loaded for drawing into the shadow texture has X and Y scale and translation of 128 quarter pixels. |
| `D_8008D3F8` | `gShadowBoxCorners` | The eight sign triples multiply the measured half extents before transformation. |
| `D_8008D410` | `gShadowReceiverSetupList` | Enables texturing and combines the sampled mask with shade before drawing receivers. |
| `D_8008D448` | `gShadowTextureSetupList` | Clears the 64 × 64 target and sets the inset scissor before drawing the caster. |
| `D_800DDFB0` | `gShadowLightPositions` | Per-projection light positions approach the chosen target by 30 percent or snap to it. |
| `D_800DE010` | `gShadowFallbackLightOffset` | Added to the actor position after scaling when no eligible point light is found on the first pass. |
| `D_800DE01C` | `gShadowMaxVertices` | Caps the vertex budget and triggers a reduction in projection reach. |
| `D_800DE020` | `gShadowReachRecoveryThreshold` | Below this vertex count the reach moves back toward the scene setting. |
| `D_800DE024` | `gShadowMinVertices` | Raises small vertex budgets to the level minimum before allocation. |
| `D_800DE028` | `gShadowReach` | Approaches the scene shadow level, shrinks under load and sets how far the projection extends past the actor. |
| `D_800DE02C` | `gShadowBaseAlpha` | Computed from actor lighting and root offset, then faded toward zero at the far plane. |
| `D_800DE030` | `gShadowViewportDepthScale` | Multiplies the copied viewport Z translation before a ten-bit right shift. |
| `D_800DE034` | `gShadowSkipPointLights` | Nonzero bypasses the point light search. |
| `D_800DE038` | `gShadowPassesPerActor` | Upper bound on the inner light loop for each caster. |
| `D_800DE03C` | `gShadowDistanceScale` | Scales the fallback offset, maximum light distance and reach. |
| `D_800DE040` | `gShadowLimitLightSlope` | When enabled the minimum light height depends on horizontal distance as well as the ten-unit floor. |
| `D_800DE041` | `gShadowRequireMarkedTriangles` | When set, only level triangles with draw mark 1 enter the receiver bitmap. |
| `D_800DE048` | `gShadowTextureBuffer` | Storage rounded up to the next 64-byte boundary for the render target. |
| `D_800DF088` | `gShadowTextureAddress` | Aligned address used for both G_SETCIMG and the receiver texture load. |
| `D_800DF090` | `gShadowReceiverViewports` | Copies of the viewports with adjusted depth translation, loaded before drawing receivers. |
| `D_800DF0D0` | `gShadowPerspectiveNorm` | Per-projection normalization values written by guPerspectiveF and loaded with G_MOVEWORD. |
| `D_800DF0E0` | `gShadowExcludedActors` | Character flags zone subtype 8 sets bits by slot and the caster loop skips matching bits. |
| `D_800DF0E1` | `gShadowReducedProjectionMask` | The other character flags zone subtype 8 path sets bits by slot. The projection checks the whole byte and reduces both height and reach if any bit is set. |
| `D_800DF0F8` | `gShadowViewMatrices` | The transform from light to actor is used to fit the box and transform receiver vertices. |
| `D_800DF2F8` | `gShadowProjectionMatrices` | Fixed matrices indexed by projection and frame buffer, loaded for the caster draw. |
| `D_800DF6F8` | `gShadowLightDistance` | Starts as the light-to-actor vector length and feeds the distance cutoff and far plane after adjustment. |

## Shadow receiver selection

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D3680` | `gShadowProjectionScaleX` | Reciprocal of the maximum absolute projected X ratio, clamped to at least one. |
| `D_800D3684` | `gShadowProjectionScaleY` | The corresponding scale for Y. The assembly collector loads both before transforming vertices. |
| `D_800D3688` | `gShadowFarZ` | The lower Z limit in light space. Alpha fades to zero here. |
| `D_800D368C` | `gShadowNearZ` | The largest transformed box Z becomes the upper Z limit and the start of the fade. |
| `D_800D3690` | `gShadowReceiverTriangles` | Both collectors pass the current collision triangle array to assembly here. |
| `D_800D3694` | `gShadowTriangleBitmapEnd` | Points one word past the highest selected triangle bit. |
| `D_800DF0E4` | `gShadowReceiverObjectCount` | Number of placed objects left after bounds and flag checks, consumed by the assembly loop. |
| `D_800DF0E8` | `gShadowReceiverMinX` | Center X minus search radius. |
| `D_800DF0EC` | `gShadowReceiverMaxX` | Center X plus search radius. |
| `D_800DF0F0` | `gShadowReceiverMinZ` | Center Z minus search radius. |
| `D_800DF0F4` | `gShadowReceiverMaxZ` | Center Z plus search radius. |

## Shadow polygon clipping

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15185DD4` | `shadow_clip_against_plane` | Takes a polygon around one plane, retains inside vertices and inserts an intersection each time the edge crosses the plane. |
| `D_8008D498` | `gShadowClipIntersections` | The ten entries select the intersection calculation by plane. Opposite halves share the same calculation. |
| `D_8008D4C0` | `gShadowClipTests` | The matching predicates decide which side to keep. |

The [receiver collectors](../../../src/game/rendering/shadow_receivers.s) transform positions
into light space looking down negative Z. Thus the lateral bounds are
`z < x < -z` and `z < y < -z`. The first six passes clip to the volume.
The optional split cuts at X and Y zero, assigning equality to the
nonpositive half. Each intersection interpolates the source position
that ends up in `Vtx.v.ob`, independently of the projected coordinates
used for texture lookup.

| Slot | Keep | Predicate | Intersection | Plane |
| --- | --- | --- | --- | --- |
| 0 | `y > z` | `func_15185554` → `shadow_inside_min_y` | `func_15185454` → `shadow_intersect_min_y` | `y = z` |
| 1 | `x < -z` | `func_1518567C` → `shadow_inside_max_x` | `func_1518557C` → `shadow_intersect_max_x` | `x = -z` |
| 2 | `y < -z` | `func_151857B0` → `shadow_inside_max_y` | `func_151856A8` → `shadow_intersect_max_y` | `y = -z` |
| 3 | `x > z` | `func_151858D4` → `shadow_inside_min_x` | `func_151857DC` → `shadow_intersect_min_x` | `x = z` |
| 4 | `z > farZ` | `func_151859FC` → `shadow_inside_far` | `func_151858FC` → `shadow_intersect_far` | `z = farZ` |
| 5 | `z < nearZ` | `func_15185B28` → `shadow_inside_near` | `func_15185A28` → `shadow_intersect_near` | `z = nearZ` |
| 6 | `x <= 0` | `func_15185C44` → `shadow_is_nonpositive_x` | `func_15185B54` → `shadow_intersect_zero_x` | `x = 0` |
| 7 | `x > 0` | `func_15185D84` → `shadow_is_positive_x` | `func_15185B54` → `shadow_intersect_zero_x` | `x = 0` |
| 8 | `y > 0` | `func_15185DAC` → `shadow_is_positive_y` | `func_15185C6C` → `shadow_intersect_zero_y` | `y = 0` |
| 9 | `y <= 0` | `func_15185D5C` → `shadow_is_nonpositive_y` | `func_15185C6C` → `shadow_intersect_zero_y` | `y = 0` |
