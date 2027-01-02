# Detached parts and model attachments

[Names and their evidence](README.md) · [Transform helpers](math_collision_names.md) · [Data layout](../data-layout/game_rodata_tables.md)

These US names await review. Two systems use actor joint matrices in
different ways. A detached part starts with the transform of one joint.
An attachment follows a joint or another attachment and can have a model
and animation of its own.

## Reading the tables

- [actor_detach_parts](../../../src/game/actors/detached_parts.c) converts an actor
  pointer to an array index. A group of −1 selects both full mask words.
  For a specific group the two masks come from the table for that kind.
  The three parent tables have 27, 31 and 45 entries in kind order.
  The names keep the kind numbers because the actor identities are
  unconfirmed.
- [attachment_update_all](../../../src/game/actors/actor_attachments.c) looks up an
  actor by ID. It updates parents before children. Slot zero in the
  callback table is null. Each other entry takes an attachment and
  an actor. A nonzero result tells the update loop to destroy the node.
- [attached_model_create](../../../src/game/models/attached_models.c) passes addresses
  for joints and joint count to the same model loader used by rigid
  attachments. The matrix buffers belong to the animated model.
- [The texture tables](../../../src/game/data/game_data_80090150.c) include
  nine frames and a separate array of 29 texture IDs. The latter also
  serves level textures. The symbol map retains its existing size.

## Detached part motion

The three [callback arrays](../../../src/game/actors/detached_parts.c) select a
launcher, a start handler and an update handler by kind. The first two
kinds share an update handler. The mask and timer labels inside
`gDetachedParts` are existing views into the first 16-byte slot. Each
subsequent actor advances by a full slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1503DF48` | `detached_parts_update` | Waits for joint matrices, allocates the per-actor part array and starts newly selected parts. Runs the kind callback, physics and matrix update while active. |
| `func_1503E1F4` | `detached_parts_is_selected` | Tests a bit of the first mask for indices below 32 and uses the second word for the remaining indices. |
| `func_1503E260` | `detached_parts_release` | Marks the slot inactive, frees its array, clears the pointer and restores the actor’s view bit. |
| `func_1503E3C4` | `detached_part_capture_transform` | Copies a joint matrix and removes the parent transform when present. Decomposes the result into the starting position, rotation and scale. |
| `func_1503E82C` | `detached_parts_apply_matrices` | Rebuilds active joint matrices from the moving parts and their parents. |
| `func_1503EA54` | `detached_parts_integrate` | Advances position, rotation and vertical velocity by the frame ticks for active roots only. |
| `func_1503EB78` | `detached_part_randomize_motion` | Randomizes velocity and spin, then assigns gravity of −0.3. |
| `func_1503ECA0` | `detached_parts_bounce` | Tests the floor five units above level height. Fast impacts reverse half the vertical velocity, slower impacts stop motion. |
| `func_1503EEC0` | `detached_parts_update_until_actor_removal` | Applies the floor test and decrements the slot timer, removing the actor on expiry. |
| `func_1503EF4C` | `detached_parts_test_group` | Checks the group masks against both stored words. A single shared bit satisfies each nonzero mask. |
| `func_1503EFC4` | `detached_parts_start_kind_0` | Starts a 120-tick timer and assigns random vertical velocities to the first kind. |
| `func_1503F078` | `detached_part_launch_kind_0` | First launch callback. Supplies factors 2 and 2 with the full random byte range. |
| `func_1503F0AC` | `detached_part_launch_kind_1` | Second launch callback. Supplies factors 1 and 2 with the alternate random mask. |
| `func_1503F0D8` | `detached_part_launch_kind_2` | Third launch callback. Supplies factors 2.06 and 3 with the alternate random mask. |
| `func_1503F108` | `detached_parts_start_kind_1` | Starts a 140-tick timer, hides two parts and assigns upward velocity to part 4. |
| `func_1503F16C` | `detached_parts_start_kind_2` | Starts a 300-tick timer and switches visible model parts according to the three mask groups. |
| `func_1503F2B0` | `detached_parts_update_until_release` | Bounces the third kind until timeout, releases its detached parts and hides the corresponding actor parts. |
| `D_80084430` | `gDetachedPartLaunchers` | Called per newly active part with the part and actor index. |
| `D_8008443C` | `gDetachedPartsStartHandlers` | Runs once for each processed request, after launching the selected parts. |
| `D_80084448` | `gDetachedPartsUpdateHandlers` | The first two kinds remove the actor at timeout. The third releases its parts. |
| `D_80084454` | `gDetachedPartParents` | Selects a parent list by kind. A value of −2 omits a joint and −1 identifies an independently moving root. |
| `D_80084460` | `gDetachedPartHideMaps` | Optional part-to-hidden-bit maps read by the release routine. All three pointers are null in the US table. |
| `D_8008446C` | `gDetachedPartGroupMasks` | Selects the group masks for actor_detach_parts and the corresponding group test. |
| `D_80098890` | `gDetachedPartParentsKind1` | Parent indices for the second kind, 31 entries. |
| `D_800988B0` | `gDetachedPartParentsKind0` | Parent indices for the first kind, 27 entries. |
| `D_800988CC` | `gDetachedPartParentsKind2` | Parent indices for the third kind, 45 entries. |
| `D_800988FC` | `gDetachedPartMasksKind2` | Three pairs of mask words. Only the third kind has a non-null group table. |
| `D_80098914` | `gDetachedPartCounts` | The lengths 27, 31 and 45 bound part allocation, motion and matrix loops. |
| `D_800C6664` | `gDetachedPartsFirstMask` | First mask at offset 4 from gDetachedParts, accessed with a stride of four words per actor. |
| `D_800C6668` | `gDetachedPartsSecondMask` | Second mask at offset 8, accessed with the same stride. |
| `D_800C666C` | `gDetachedPartsTimer` | Timer at offset 0xC from the first slot. The third kind adds 0x10 per actor to reach it. |

## Attachment lifetime and transforms

The [list operations](../../../src/game/actors/actor_attachments.c) distinguish an
actor’s unique ID, an attachment ID and an occurrence among matching
nodes. The ID lookup tries the supplied actor first and can fall back
to another actor. Indexed removal checks the actor ID on every match.
The matrix resolver follows the parent chain. The model buffers
and animation state are in [attached_models.c](../../../src/game/models/attached_models.c).
The assembly comment in `animation_joint_matrices.s` refers to the matrix builder by
its stable ID `func_1503F4B0`.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502FE10` | `shared_model_acquire` | Loads bank 9 and relocates the display lists on the first use. Reuses the header thereafter and increments the user count. |
| `func_1502FFD8` | `attachment_load_model` | Chooses the rigid or animated model path and prepares shared or double-buffered vertices for the attachment. |
| `func_15030158` | `attachment_destroy` | Runs cleanup when requested, releases resources, unlinks the node and frees it. |
| `func_150302F0` | `actor_remove_attachments_by_id` | Passes 0xFF to the indexed removal helper to remove every matching ID. |
| `func_15030310` | `actor_remove_attachment_by_index` | Selects matches by actor ID and attachment ID. Skips the requested number, or removes all for 0xFF. |
| `func_150303E4` | `actor_remove_all_attachments` | Destroys all nodes whose actorId matches the actor’s unique ID. |
| `func_15030468` | `attachment_update_all` | Updates roots before children, runs node callbacks and checks animation, lifetime and parent references. Removes nodes that fail these checks. |
| `func_15030D54` | `attachment_set_placement` | Allocates and writes the local translation and three angles, allocating the matrices if needed. |
| `func_15031070` | `attachment_resolve_matrices` | Returns parent and joint matrix addresses for the current buffer, recursively following a parent attachment as needed. |
| `func_1503192C` | `actor_set_attachment_opacity` | Looks up a matching node and writes its opacity. |
| `func_150319CC` | `attachment_find_by_id` | Prefers the requested actor. If no match is found for that actor or the actor is null, searches again by attachment ID alone. |
| `func_15031A50` | `attachment_apply_actor_effects` | Starts type-specific effects on the actor, including a light and a height change. |
| `func_15031C14` | `attachment_clear_actor_effects` | Called on ordinary destruction. Reverses the height change or stops effects and dynamic sounds according to type. |
| `func_150335C8` | `attachment_create_from_actor_transform` | Adds a set to the target joint, transforms the source actor into joint space and stores its local placement. |
| `func_15033BDC` | `attachment_update_dynamic_sound` | Follows the owning actor’s position. Handles type 0x37 animation changes and switches a fuse sound as its timer runs down. |
| `func_15033E28` | `actor_collect_attachments` | Writes each matching attachment pointer to the output array and returns its count. |
| `func_15033E84` | `actor_first_attachment` | Walks the list until the first matching actor ID and returns that node or null. |
| `func_15033EC4` | `attachment_swap_actor_ids` | Exchanges both owner IDs throughout the list. Called when actors exchange identity in actor_movement_combat_and_animation.c. |
| `func_1503F4B0` | `attached_model_build_matrices` | With a parent matrix, builds the joint matrices for the current buffer, converts them to fixed point and sets matricesReady. |
| `func_1503F5B8` | `attached_model_start_animation` | Forwards the animation and model set to animation_start in actor_movement_combat_and_animation.c. A forced restart cancels blending. The animation ID is stored there and the blend duration sets blendStep. |
| `func_1503F62C` | `attached_model_create` | Allocates an AttachedModel, acquires the shared joint data and allocates two matrix buffers at 64 bytes per joint. |
| `func_1503F7B8` | `attached_model_release` | Retags both matrix buffers and frees the model record. |
| `D_800841C0` | `gAttachmentCallbacks` | Table indexed by the node callback byte. The update removes the node if the selected callback returns nonzero. |
| `D_80090274` | `gAttachmentTextureFrames` | Nine texture IDs indexed by the animation-frame callback in attachment_tiles_smoke_and_beam.c. |
| `D_80090298` | `gSharedTextureIds` | Shared 29-entry table used by attachments and scrolling level textures. Its size is preserved in the symbol map. |

## Attachment callbacks

The rows follow the order of [gAttachmentCallbacks](../../../src/game/actors/actor_attachments.c).
The tile callbacks use the SDK’s `G_SETTILESIZE` command, opcode `0xF2`
(signed byte −14 in `PR/gbi.h`). See the [texture](../../../src/game/levels/boiler_room_and_attachment_tiles.c),
[frame](../../../src/game/effects/actors/attachment_tiles_smoke_and_beam.c), [light](../../../src/game/effects/lighting/attachment_light_brightness.c),
[sprite](../../../src/game/effects/actors/attachment_throw_sprite.c) and [timer](../../../src/game/effects/actors/timed_tile_and_electrified_actor.c)
callbacks outside the main unit.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D82BC` | `attachment_update_texture_and_tile` | Slot 1 selects texture 6 or 7 of the shared table, then moves the tile for part of animation 0x0D. |
| `func_15031E2C` | `attachment_cycle_texture` | Slot 2 repeats texture indices 9, 10, 11, 11, 10, 9. |
| `func_15031E7C` | `attachment_animate_fourth_tile` | Slot 3 varies the fourth tile-size command with the actor animation. |
| `func_150F56B0` | `attachment_update_texture_frame` | Slot 4 computes a texture frame from the actor’s animation time and applies it to texture slot zero. |
| `func_15031FC8` | `attachment_select_animation` | Slot 5 maps the actor’s state and animation to a model animation and may start it or request removal. |
| `func_1503327C` | `attachment_play_until_animation_end` | Slot 6 starts animation zero when needed and requests removal at the last frame. |
| `func_15033328` | `attachment_expire_on_dry_ground` | Slot 7 resets a 30-tick timer in water or above submerged ground. Counts down when dry and outside cutscenes. |
| `func_150C73E0` | `attachment_update_light_brightness` | Slot 8 updates brightness and hidden parts as its timer runs down, sending light events when the visible parts change. |
| `func_150331B8` | `attachment_sync_animation_time` | Slot 9 copies the actor’s animation time to the model and clamps it before the duration. |
| `func_150C8730` | `attachment_throw_sprite` | Slot 10 creates a thrown sprite on the selected animations and requests removal. |
| `func_15033440` | `attachment_update_joint_and_spin` | Slot 11 moves selected types to joint zero for draw type 5. Types 0x27 and 0x35 also rotate about Z. |
| `func_150DFDD0` | `attachment_update_timed_tile` | Slot 12 drives the tile origin and visible parts from a timer and requests removal at timeout. |
| `func_150334B8` | `attachment_scroll_tile` | Slot 13 steps and wraps the coordinates in a tile-size command. |
| `func_1503378C` | `attachment_check_allowed_animation` | Slot 14 retains type 0x11 for six specific animations and requests removal otherwise. |
| `func_150337E4` | `attachment_toggle_texture` | Slot 15 alternates indices 25 and 26 every 16 ticks. |
| `func_15033838` | `attachment_update_beam` | Slot 16 starts and stops a beam at animation-dependent times via the preset and actor event helpers in actor_beam_presets.c. |
| `func_150339C8` | `attachment_scroll_tile_and_update_sound` | Slot 17 runs the tile scroller, then starts or stops a dynamic sound according to the time divisor. |
| `func_15033AD8` | `attachment_update_fuse_sound` | Slot 18 adds a bot danger area in multiplayer and starts sound 0x513 after a delay. The sound callback checks grenadeFuse. |
| `func_150D83D8` | `attachment_ramp_tile_offset` | Slot 19 responds to animations 0x18D and 0x18E by ramping an offset up and down, updating the texture and tile command. |
| `func_15033E00` | `attachment_expire_on_draw_type_3` | Slot 20 requests removal exactly when drawType equals 3. |
| `func_150F5A54` | `attachment_animate_first_tile` | Slot 21 changes the first tile-size command over frames 69–84 of animation 5. |
| `func_150333A8` | `attachment_hide_near_water` | Slot 22 hides the node near the water surface and requests removal in water, unless a cutscene is playing. |
| `func_15033F0C` | `attachment_check_action_9` | Slot 23 requests removal outside action 9 when the extension exists and the stage differs from 3. Paused during cutscenes. |
| `func_15033F70` | `attachment_check_actions_12_and_22` | Slot 24 makes the same check for actions 0x0C and 0x16. |

## Beam presets

Slot 16 calls the [preset and event helpers](../../../src/game/effects/beams/actor_beam_presets.c).
The [beam constructor](../../../src/game/effects/beams/actor_beam_create.c) copies the values
from the [three tables](../../../src/game/data/game_data_800A21A0.c).
The two vector arrays each occupy 84 bytes. The symbol map keeps the
seven-byte extent of the joint table.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15100600` | `beam_effect_create_for_actor` | Records the owning actor, camera view, endpoints, joint and lifetime in the state of a new beam. It also prepares the glow. |
| `func_151026BC` | `beam_effect_create_preset` | Selects a pair of points and a joint with one index. Chooses red and green by actor type before calling the actor beam constructor. |
| `func_151027E8` | `beam_effect_send_owner_event` | Passes the actor pointer and unique ID to beam_effect_send_event with event 0x1A. |
| `D_800A21A0` | `gBeamPresetStarts` | Seven vectors, passed as the start argument at a stride of 12 bytes. |
| `D_800A21F4` | `gBeamPresetEnds` | Seven vectors, passed as the end argument with the same stride. |
| `D_800A2248` | `gBeamPresetJoints` | Seven bytes, one per pair of vectors. Update 21 reads the byte as a [joint index](actor_beam_names.md). |
