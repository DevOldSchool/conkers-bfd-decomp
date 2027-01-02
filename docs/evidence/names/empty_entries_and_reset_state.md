# Empty entries, reset stores and unread tables

[Names and their evidence](README.md)

These US names await review. A module prefix locates a body in the
reconstruction. A reset name records when the game writes a value.
Neither identifies an original source spelling.

## Empty bodies

The [GAME splits](../boundaries/game/mapping/game_unreferenced_return_stub_splits.md),
[reconciled entries](../boundaries/game/families/game_raw_reconciled_empty_stub_splits.md)
and [main objects](../boundaries/main/main_unassigned_code_owners.md)
establish the boundaries. The bodies below return without computing a
result. A search of US calls, address formation and pointer words found no
consumer. In particular, an empty routine between two handlers does not
acquire the opcode of either one.

For the GAME names, check the enclosing group against the 16-byte
alignment of an IDO text contribution. A function starting inside a
16-byte block cannot start another such object. Likewise, if the next
function starts within the block, the two cannot be separate objects.
This gives a minimum group, even where several objects may fit in
today's file. The names below describe a single distinguishable empty
entry in each group. Multiple indistinguishable entries in the detached
part, death and beam/quad code keep their addresses.

| US entry | Name | Evidence |
| --- | --- | --- |
| `func_150045BC` | `placed_object_loader_noop` | Inside the group containing the load, mesh pointer cache and initialization in `placed_object_loading.c`. |
| `func_15040A4C` | `display_list_unassigned_noop` | Between geometry mode and microcode in `display_list_checker.c`. None of the [256 slots](display_list_shadow_names.md) selects it. |
| `func_15040D90` | `framebuffer_noop` | The first member of `framebuffer_squares.c`, in the same contribution as both framebuffer square drawers. Saves only `a0`. |
| `func_15044658` | `collision_triangle_noop` | Ends the group containing `actor_collide_with_triangles` and `collision_transform_triangle` in `collision_queries_and_triggers.c`. |
| `func_15073070` | `actor_event_unassigned_noop` | Shares a block with the camera shake and first joint event handlers. None of the 165 words in `gActorEventCallbacks` selects it. |
| `func_15086C68` | `path_node_noop` | Ends the contribution containing `path_nodes_get_distance` before `path_node_find_zone` in `path_racing_and_bots.c`. |
| `func_1508E6C8` | `match_items_noop` | Ends the group containing match item initialization, drop and update in the same file. |
| `func_15094E98` | `vertex_noop` | The other three functions in `vertex_slots_and_texture_rotation.c` load vertex slots and rotate texture coordinates in `Vtx` records. No internal aligned break. |
| `func_1511C540` | `placed_object_behavior_noop` | Starts an inseparable group of eleven entries including `placed_object_rock_xz` and `placed_object_update_group_visibility`. No object kind is assigned. |
| `func_15121C64` | `camera_noop` | Shares the end of `camera_overview.c` with `camera_turn_to_yaw`. Saves all four argument registers. |
| `func_1515BE48` | `flat_quad_noop` | A second return after `flat_quad_effect_draw` in `flat_quad_and_actor_velocity.c`. The next function starts aligned at 0x1515BE50. Debug has the second return at 0x151600E8 and ECTS at 0x1514B860, followed there by two padding words. |
| `func_1516D2D8` | `text_box_noop` | Last in the seven-entry group including text box positioning and clamping to the current view. |
| `func_1516ECA4` | `particle_sprite_unassigned_noop` | The neighboring color ramp and scaled fade functions are the first two `gParticleSpriteUpdates` entries. This body is absent from the table. |
| `func_15195824` | `texture_scroll_noop` | In the group with scroll node allocation, initialization and tile command lookup. |
| `func_151B5E8C` | `pulsing_model_2_noop` | The other members of this four-function contribution create, update and stop the sound of pulsing model 2. |
| `func_151DE6CC` | `menu_unassigned_noop` | In the menu group containing in-play, boot logo and title processing. Neither menu callback table assigns a screen to it. |
| `func_16001AB0` | `debugger_noop` | The debugger's `debugger_0000.c` ends with four register saves and a return. Its formatter and memory routines do not supply a call. |
| `func_800038C0` | `main_variadic_noop` | Standalone main object with an eight-byte frame and four argument saves. The format parameter in the C model is unconfirmed. |
| `func_800039B0` | `main_bare_noop` | The other standalone empty main object. A return, delay slot and two padding words fill all 16 bytes. [Two SDK members](../libraries/libultra_us_residual_boundary_audit.md) fit equally well. |
| `func_80005298` | `scheduler_noop` | The scheduler object at 0x50A0–0x5570 has a separate return after the completed `reset_init` epilogue. |

To distinguish argument saves, compile empty functions with the project
IDO flags and compare their bodies before padding. One word and one
pointer both reproduce the single save. Four through six word parameters
and two 64-bit integers all reproduce the four saves without a frame.
Variadic controls with one through six named words reproduce the framed
body. This cannot recover the parameter types or an argument count.
Running each US entry with two different argument patterns and guards
around the stack confirmed the stores and restoration of the stack
pointer. The sixteen other entries in the table just return.

## Stores with a known lifetime

These are the observed writes and copies. In particular, a clear alone
does not establish a flag, a counter, a color channel or a field in a
save file. The numerical suffixes below follow the order of simultaneous
stores or copies.

| US label | Name | Store or copy |
| --- | --- | --- |
| `D_80086000` | `gActorResetWord` | `actors_reset` clears this word separately after clearing 0x4F4C bytes of actors and before selecting the reset view mode. The following two callback tables are untouched. |
| `D_800C3E70` | `gActorDrawPrepResetByte` | `actor_prepare_all_for_draw` clears it after updating attachments, whether or not pause suppresses animation. |
| `D_800CBD6C` | `gHudLayoutExtraByte0` | `hud_parse_and_queue_layout` copies it to node offset 0x12 after the primary color. |
| `D_800CBD6D` | `gHudLayoutExtraByte1` | The next byte goes to offset 0x13. |
| `D_800CBD6E` | `gHudLayoutExtraByte2` | The last goes to 0x14. `hud_draw_queued_layouts` clears all three, restores primary RGBA to white and sets the following measure width to 0x80. |
| `D_800D1930` | `gLipSyncResetWord` | Third word cleared by `lip_sync_reset` after the morph index and mode. The corresponding third stores are at 0x1507FA84 in debug and 0x1507B244 in ECTS. |
| `D_800D2E45` | `gSaveNewGameMarker` | `save_start_new_game` writes one after resetting the tasks, checkpoint and play time. Neither task initialization nor reset writes it. |
| `D_800D2E50` | `gTaskResetBuffer` | `task_reset_all` clears these 16 bytes directly, between the indirect 27-byte task bit clear and the nine bytes of known actions. |
| `D_800D3278` | `gZoneActorCheckResetWord` | `zone_check_actor` clears it per actor after setting the minimum water height and before looking up cached bounds. |
| `D_800D3584` | `gCollisionTreeQueryResetWord` | `collision_find_level_surfaces` clears it at 0x150A3A84 only on the tree path. The [maintained assembly](../../../src/game/collision/collision_surfaces.s) keeps the address spelling. |
| `D_800D987C` | `gZoneType12Effect3ResetByte` | Slot 3 of `gZoneType12EffectCallbacks` clears this byte and returns one. |
| `D_800D9921` | `gBoilerRoomEffectResetByte` | Both `level_reset_effect_state` and `level_w2_boilerroom_init` clear it beside `gEventEffect2Flag`. |
| `D_800D9928` | `gBoilerRoomEffectResetArray0` | The first of two 14-byte ranges cleared by the same two routines. |
| `D_800D9938` | `gBoilerRoomEffectResetArray1` | The second range. Both loops leave the two bytes between the ranges alone. |
| `D_800D9B84` | `gViewColorResetTriplet0` | `views_init_level_lights_and_planes` clears this additional triple after both four-view color arrays. Its base also marks the end of the environment array. |
| `D_800D9B88` | `gViewColorResetTriplet1` | Same three iterations, with a one-byte gap after the first triple. |
| `D_800D9B8B` | `gViewColorResetByte0` | First 0xFF store after the loop, immediately past the second triple. |
| `D_800D9B8C` | `gViewColorResetByte1` | Second 0xFF store, before the level light allocation loop. |
| `D_800DD1F8` | `gEffectListRenderResetHalfword` | `effect_draw_layer` clears it with the render state for a column with a draw routine and a nonempty list. |
| `D_800DD404` | `gEffectsLevelResetByte` | `effects_init_level` sets it to 0xFF and clears the two level texture timing bytes before the optional scene initializer. |
| `D_800DDD61` | `gFlareInitResetByte` | `flares_init` clears it with the node list and white overlay even when no node is created. The texture-loaded byte at 0x800DDD60 is independent. |
| `D_800E0A8C` | `gMenuTitleAndLevelResetByte` | [Title startup and level loading](level_and_title_resets_names.md) clear it unconditionally and conditionally, respectively. No setter is known. |
| `D_800E0C78` | `gMatchHudInactiveResetHalfword` | `hud_draw` clears it outside multiplayer, while paused or on a pause request. `hud_draw_screen` also clears it with `gPauseScoreModel` for nonzero menu screens. |

The checks used isolated US instruction ranges with guarded memory,
including the real length-specific clears. Unrelated calls such as
allocation and scene callbacks were intercepted. Vary the eight HUD
layout bytes independently of their destinations, all 256 incoming
title bytes, the eight multiplayer/pause/request combinations and
the tree switch at zero, one and minus one. For the level defaults,
compare a zero initializer index with a callback that observes the
bytes on entry. For flares, vary both the switch and the position
pointer. These tests establish what the tested paths write. They
cannot rule out an indirect reader elsewhere.

## Initialized data

### Values with no known US reader

The following names describe the stored values. The same sequences
occur in EU, debug and ECTS. See the [unread data survey](../data-layout/game_unread_data.md)
for the limits on assigning an original file or consumer.

| US label | Name | Evidence |
| --- | --- | --- |
| `D_800859C8` | `gTextUnitScales` | Four copies of 4096.0 after the text display list. In `hud_layouts_and_ring_buffer.c` the text scale is multiplied by 4096. In `text_layout_and_draw.c` the scaled width and height are divided by 4096. Each stored value represents unit scale in those units. The eight bytes after them remain unidentified. |
| `D_8008730C` | `gBotSkillFractions` | Five entries with numerators 0, 1, 2, 3, 0 over 40 in the skill table run from 0x800872B0. The same 142 bytes include `gBotAimRates` before this array and the start of `gBotFireDelays` after it. Both neighbors use `gBotSkill`. What these fractions would scale is unknown. |
| `D_80087350` | `gEventHalfwordByteCounts` | Byte lengths for zero through four halfwords beside the event operand counts. The 40-byte pair starts at 0x800876F0 in EU, 0x8005F9D0 in debug and 0x8006D2C0 in ECTS. |
| `D_800A00E0` | `gGeometryCardinalPoints` | Four halfword records. Read as triples, their second coordinates are all 1035 and their horizontal offsets point along the four cardinal axes. The fourth field is always 200. Neither a radius nor a particular level is established. |

The event relation can be checked independently of any proposed
interpreter code. In each nonempty US bank 14 program, start 32 bytes
in. Read the opcode from the low six bits of the instruction halfword.
Use the following stride and stop at the header's constant-data offset,
or the program end when that offset is zero.

```c
count = gEventOperandCountsPlusOne[opcode];
stride = gEventHalfwordByteCounts[count] + ((word & 0x40) ? 2 : 0);
```

The walk agrees with the [decoded instruction stream](../../../scripts/event_codec.py)
on all 62,491 opcodes and all 203 end positions. Counts 1 through 4
occur 1,443, 35,670, 12,914 and 12,464 times. Omitting the extra
halfword gives the wrong length on 2,053 wide instructions. Index zero
is unused. The US interpreter references the counts at 0x150ADBCC and
0x150ADBE4. No direct reference to the five lengths was found.

### Alignment in combined C units

These names describe the space required by the current C definitions.
They do not establish original object boundaries. For a control,
omit each range separately in a copy of the combined source. The
following symbol moves earlier by exactly the amount in the last
column. For the positive check, build separate IDO contributions and
link their sections at the addresses below. The natural end padding
then reproduces those bytes without explicit zero definitions.

| US label | Name | Next aligned content | Bytes |
| --- | --- | --- | ---: |
| `D_80086CA4` | `gActorRepresentationEntriesAlignment` | First non-null representation pointer at 0x80086CB0 | 8 |
| `D_800872A4` | `gBotSkillTableAlignment` | `gBotPlayerCostScales` at 0x800872B0 | 12 |
| `D_80087344` | `gEventTableAlignment` | `gEventHalfwordByteCounts` at 0x80087350 | 12 |
| `D_80087378` | `gSceneGroupCountAlignment` | `gSceneGroupCount` at 0x80087380 | 8 |
| `D_8008A154` | `gRandomColorPaletteAlignment` | `gRandomColorPalettes` at 0x8008A160 | 12 |
| `D_8008AE58` | `gDebrisDisplayListAlignment` | `gDebrisBipyramidDL` at 0x8008AE60 | 8 |

Use [the split checker](../../../scripts/source_unit_split_check.py)
to compare linked text, read-only data and initialized data to the US
images. The following trials matched in all three sections.

| Combined source | Text starts | Data starts | Read-only starts |
| --- | --- | --- | --- |
| `actor_spawning_and_shots.c` | 0x15081690, 0x150825C0 | 0x80086C90, 0x80086CB0 | 0x8009CBE0, 0x8009CC30 |
| `path_racing_and_bots.c` | 0x15086BD0, 0x15089BB0, 0x1508EB90, 0x1508ECC0 | 0x800872A0, 0x800872B0, 0x80087350, 0x80087380 | 0x8009D9E0, 0x8009DA20, none, none |
| `ground_effects_and_render_helpers.c` | 0x15141970, 0x151429E0 | 0x8008A080, 0x8008A160 | 0x800A5200, 0x800A5480 |
| `display_list_effects.c` | 0x151580B0, none | 0x8008ADD0, 0x8008AE60 | 0x800A6070, 0x800A6080 |

- **Actor representations.** Keep the five shot filters together.
  Only for the second test object, omit the null list pointer and
  subtract one from both `linkedList` subscripts. This gives the same
  linked addresses. Of the 186 populated bank 11 defaults, 11 have
  nonzero `linkedCount` and together use exactly indices 1 through 5.
  The checked-in list retains entry zero at 0x80086CAC.
- **Bot and event data.** Keep `gRaceEntries` with the race code,
  the skill tables and function-local attachment cursor with the bot
  and item code, both event tables with `player_run_script_command`,
  and the count with the scene group code. The byte cursor at
  0x80087340 already has three bytes of compiler padding before the
  twelve explicit bytes. Splitting before `bot_get_action_range`
  instead fails the read-only data comparison.
- **Palettes.** End the first data contribution with the ground effect
  handlers. The matching split does not rule out a further unused
  handler record in the original source.
- **Debris.** The second contribution has no code. Link its display
  lists with the vertices from `game_data_800A6080.c`. All 0x170
  bytes of data and 0x180 bytes of read-only data agree.
