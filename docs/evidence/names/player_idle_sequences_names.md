# Player idle selection and playback

[Names and their evidence](README.md)

These US names await review.

[Player idle playback](../../../src/game/players/player_idle.c) has three
levels of indexing. A candidate set holds sequence numbers. A
sequence holds frame indices and ends in zero. A frame holds an
animation ID and its playback settings. For example, set 7 selects
sequence 28, which begins with frame 63 and animation 444.
The animation IDs below are decimal. They are the IDs passed to
`actor_play_animation`, before any model-specific remapping.

A repeated number in a candidate list does not give it five times
the probability. The first pass removes duplicates and excludes the
last five history entries. When this leaves no choices the second
pass takes the older half of the matching history, with at least
one if any matched. It uses sequence zero when none match.
Sequences 17 and 18 enter history together.

## Selection and playback

The [actor declarations](../../../include/types.h) give a stride
of 0x32C and the model ID at offset 4. Thus 0x800B85A4 plus
100 strides is 0x800CC2D4. Compare the other lookup in
[player_aim_and_actions.c](../../../src/game/players/player_aim_and_actions.c).

At offset 0x58 of the player extension, the idle state begins
with a mode, a one-byte playback delay and an elapsed tick count.
The separate signed timer at 0x66 is set to 500 before
[body_drip_create](../../../src/game/effects/liquids/actor_splashes_and_wakes.c). Expiry or
the long idle path sends event 13. The two actor bytes at 0x139
and 0x13A supply a sequence and the number of updates it may
override normal selection. The selector checks the sequence is
below 33.

Follow the request byte from
[setup](../../../src/game/players/respawn_points_and_idle_reset.c) and
[command 0x69](../../../src/game/events/event_actor.c).
The look check adds a candidate in phase 2 once its count reaches
four. It compares squared distance strictly against 1,000,000.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1507EB80` | `player_idle_append_sequence` | Adds one byte only if the resulting count is less than 40. |
| `func_1507EBB8` | `player_idle_append_set` | Copies a whole candidate list using its length byte and the same strict bound. |
| `func_1507EC38` | `player_idle_filter_candidates` | Excludes repeats and recent choices. Returns one only for the fallback that recycles history entries. |
| `func_1507EE58` | `player_idle_remember_sequence` | Pushes the selection. For 17 and 18 it then pushes the other member of the pair. |
| `func_1507EEB8` | `player_idle_push_history` | Moves entries 0 through 3 one place toward the end. Writes the new sequence in slot zero. |
| `func_1507EEF4` | `player_idle_update_phase` | Enters phase 1, switches to 2 at count three, then returns to 1 at a random threshold from eight to eleven. |
| `func_1507EFA0` | `player_idle_forget_oldest_match` | Scans slots 4 down to 0. Clears the first entry equal to the recycled choice. |
| `func_1507EFD0` | `player_idle_choose_sequence` | Collects candidates by override, script flags, drip timer, health, action, attachment, level and phase. Selects a filtered sequence and resets its cursor. |
| `func_1507F454` | `player_idle_advance_sequence` | Returns one for sequence zero or on reaching a terminator. Otherwise the cursor has moved to the next frame. |
| `func_1507F4C0` | `player_idle_selection_threshold` | Phase zero gives 180 through 239. Later phases give zero in Rock Solid and otherwise 60 through 119 or zero through 29. |
| `func_1507F54C` | `player_play_carry_idle` | Uses the carried actor model to choose one of five animations when the encoded index is at least 100. |
| `func_1507FC2C` | `player_idle_apply_frame_flags` | Maps the active frame onto the music beat and detects rising and falling edges for actor bit zero and three audio controls. |
| `func_1507FEA0` | `player_update_idle_state` | Decrements the override once per update, counts idle ticks outside cutscenes and processes drip expiry and frame flags. |
| `func_1507FF94` | `player_idle_send_drip_end` | Sends event 13 with the actor pointer and unique ID to both the body drip and timed effects. |
| `func_1507FFD8` | `player_idle_has_look_target` | Requires zone 4 subtype 5 or 11. Accepts the first effect within 1000 units that passes the actor look test. |
| `func_15016670` | `player_reset_idle_requests` | Clears all script request bits at setup. |
| `D_800D18C0` | `gPlayerIdleRequests` | Command 0x69 ORs byte 2 into this field. Mask 2 selects sequence 3, mask 1 selects candidate set 4 and mask 4 changes the Rock Solid pool. |
| `D_800D18C4` | `gPlayerIdleMusicTrack` | The rising edge of flag 4 cycles through tracks 21, 22 and 23 from a zero initial value. The falling edge stops the selected track. |
| `D_800B85A4` | `gCarriedActorModelIds` | Address of actor zero's model byte minus 100 actor strides. Both readers index this byte base by the encoded carried actor times 0x32C. |
| `D_80086C50` | `gPlayerIdleLookEffectTypes` | The three entries are effect list indices 21, 22 and 23 in group zero. |

## Sequence data

The [read-only tables](../data-layout/game_rodata_tables.md)
give the frame and sequence extents. Sequence zero begins with
a terminator, so the player can select a single fallback frame
by action or health. Frame index 10 controls the music track.
Frames 63 through 65 set bit 0x10 for beat-driven playback.
The prop names use the player's animation events. Parse the logical
routes in US bank 15 entry zero with
[model_attachment_events.py](../../../scripts/model_attachment_events.py).
Opcodes 105 and 106 add and remove an
[attachment set](actor_attachment_sets_names.md).
Follow that set to the object in bank 9 and compare the
[reviewed object labels](../../../config/model-inspection.json).

| Sequence | Add route | Remove route | Set | Bank 9 entry | Object |
| --- | --- | --- | --- | --- | --- |
| 4 | 155 | 155 | 59 | 141 | Pocket watch |
| 13 | 94 | 96 | 43 | 131 | Juggling balls |
| 14 | 85 | 86 | 32 | 28 | Mask and snorkel |
| 15 | 73 | 129 | 31 | 137 | Drinks can |
| 16 | 17 | 41 | 28 | 136 | Magazine |
| 17, 18 | 369 | 371 | 19 | 135 | Spiral panel |
| 20 | 13 | 14 | 21 | 25 | Handheld console |
| 22 | 145 | 148 | 39 | 31 | Blowtorch |

The association is with the sequence. A shared animation or
animation pair can have other uses elsewhere. The event list alone
does not establish how often the player will see any of these.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009B8B0` | `gPlayerIdleFrames` | Seventy eight-byte records. Each begins with an animation ID. The speed byte is divided by 100 and the duration byte by 10. |
| `D_80086BA0` | `gPlayerIdleSequences` | The frame cursor selects one byte of the current sequence. Zero ends it. |
| `D_8009BAE0` | `gPlayerIdleDefaultFrames` | Index 0. Only a terminator. The player may substitute a contextual frame. |
| `D_8009BB70` | `gPlayerIdleAction9AFrames` | Index 1. Frame 58. Animation 127. |
| `D_8009BB74` | `gPlayerIdleAction9BFrames` | Index 2. Frame 59. Animation 324. |
| `D_8009BB68` | `gPlayerIdleScriptedFrames` | Index 3. Frame 56. Animation 175. |
| `D_8009BB64` | `gPlayerIdlePocketWatchFrames` | Index 4. Frame 55. Animation 155. |
| `D_8009BB60` | `gPlayerIdlePhaseTwo5Frames` | Index 5. Frame 54. Animation 154. |
| `D_8009BB3C` | `gPlayerIdlePhaseTwo6Frames` | Index 6. Frames 40, 43, 41, 42, 47. Animations 135, 137, 187, 136, 138. |
| `D_8009BB44` | `gPlayerIdlePhaseTwo7Frames` | Index 7. Frames 44, 46, 45, 45, 45, 45, 46, 46, 45, 45, 45, 45, 45, 45, 46, 46, 46, 46, 47. Animations 135, 137, 136, 136, 136, 136, 137, 137, 136, 136, 136, 136, 136, 136, 137, 137, 137, 137, 138. |
| `D_8009BB58` | `gPlayerIdlePhaseTwo8Frames` | Index 8. Frames 48, 49, 50. Animations 103, 115, 134. |
| `D_8009BB34` | `gPlayerIdlePhaseTwo9Frames` | Index 9. Frame 38. Animation 130. |
| `D_8009BB38` | `gPlayerIdlePhaseTwo10Frames` | Index 10. Frame 39. Animation 131. |
| `D_8009BB2C` | `gPlayerIdleDripWaitFrames` | Index 11. Frame 15. Animation 82. |
| `D_8009BB30` | `gPlayerIdleSequence12Frames` | Index 12. Frame 16. Animation 97. |
| `D_8009BB24` | `gPlayerIdleJugglingFrames` | Index 13. Frames 32, 33, 35, 36, 34. Animations 94, 95, 179, 250, 96. |
| `D_8009BB1C` | `gPlayerIdleSnorkelFrames` | Index 14. Frames 26, 27, 28. Animations 85, 87, 86. |
| `D_8009BB20` | `gPlayerIdleDrinksCanFrames` | Index 15. Frames 29, 30, 31. Animations 73, 71, 129. |
| `D_8009BB18` | `gPlayerIdleMagazineFrames` | Index 16. Frames 23, 24, 25. Animations 17, 38, 41. |
| `D_8009BB00` | `gPlayerIdleSpiralPanelAFrames` | Index 17. Frames 18, 19, 19, 19, 19, 19, 20. Animations 369, 370, 370, 370, 370, 370, 371. |
| `D_8009BB08` | `gPlayerIdleSpiralPanelBFrames` | Index 18. Frames 18, 19, 19, 19, 21, 19, 19, 21, 19, 19, 22, 19, 19, 20. Animations 369, 370, 370, 370, 372, 370, 370, 372, 370, 370, 378, 370, 370, 371. |
| `D_8009BAE4` | `gPlayerIdlePhaseTwo19Frames` | Index 19. Frames 4, 5, 6, 4, 1. Animations 4, 4, 3, 4, 15. |
| `D_8009BAF8` | `gPlayerIdleHandheldFrames` | Index 20. Frames 9, 10, 11. Animations 13, 415, 14. |
| `D_8009BAFC` | `gPlayerIdlePhaseTwo21Frames` | Index 21. Frame 17. Animation 37. |
| `D_8009BB5C` | `gPlayerIdleBlowtorchFrames` | Index 22. Frames 51, 52, 53. Animations 145, 148, 186. |
| `D_8009BAEC` | `gPlayerIdleSequence23Frames` | Index 23. Frame 12. Animation 91. |
| `D_8009BAF0` | `gPlayerIdleSequence24Frames` | Index 24. Frame 7. Animation 37. |
| `D_8009BAF4` | `gPlayerIdleSequence25Frames` | Index 25. Frame 7. Animation 37. |
| `D_8009BB6C` | `gPlayerIdleScripted26Frames` | Index 26. Frame 57. Animation 294. |
| `D_8009BB88` | `gPlayerIdleRockSolid27Frames` | Index 27. Frames 60, 61, 61, 62. Animations 441, 442, 442, 443. |
| `D_8009BB90` | `gPlayerIdleRockSolidBeatFrames` | Index 28. Frames 63, 63, 63, 63, 64, 64, 64, 64, 63, 63, 63, 63, 65, 65, 65, 65. Animations 444, 444, 444, 444, 459, 459, 459, 459, 444, 444, 444, 444, 460, 460, 460, 460. |
| `D_8009BB78` | `gPlayerIdleAction35AFrames` | Index 29. Frame 66. Animation 357. |
| `D_8009BB7C` | `gPlayerIdleAction35BFrames` | Index 30. Frame 67. Animation 554. |
| `D_8009BB80` | `gPlayerIdleAction22AFrames` | Index 31. Frame 68. Animation 189. |
| `D_8009BB84` | `gPlayerIdleAction22BFrames` | Index 32. Frame 69. Animation 553. |

## Candidate sets

The pointer table and length bytes must be paired by index.
Set 2 supplies a single candidate with value zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80086C24` | `gPlayerIdleCandidateSets` | Eleven lists of sequence numbers. The selector appends a whole list only when there is room. |
| `D_8009BBF0` | `gPlayerIdleCandidateCounts` | The respective lengths in bytes, including repeated candidates. |
| `D_8009BBA4` | `gPlayerIdlePhaseOneCandidates` | Set 0. Phase 1 gets seven entries. Sequences 13, 14, 15, 16, 17, 18, 20. |
| `D_8009BBAC` | `gPlayerIdlePhaseTwoCandidates` | Set 1. Phase 2 starts with nine. Sequences 6, 7, 8, 9, 10, 19, 21, 5, 4. |
| `D_8009BBB8` | `gPlayerIdleDefaultCandidates` | Set 2. The restricted model, state and level cases select zero. Sequence 0. |
| `D_8009BBBC` | `gPlayerIdleLookTargetCandidates` | Set 3. Appended in phase 2 if a nearby target passes the look test. Sequence 22. |
| `D_8009BBC0` | `gPlayerIdleScriptedCandidates` | Set 4. Script flag 1 selects sequence 26. Sequence 26. |
| `D_8009BBC4` | `gPlayerIdleAction9Candidates` | Set 5. Action 9. Sequences 1, 1, 1, 1, 1, 2. |
| `D_8009BBDC` | `gPlayerIdleAttachment23Candidates` | Set 6. Having attachment 0x17 changes the second pool. Sequences 17, 18, 6, 8, 9, 10, 19, 21, 5, 4. |
| `D_8009BBE8` | `gPlayerIdleRockSolidCandidates` | Set 7. Rock Solid without bit 2. Sequence 28. |
| `D_8009BBEC` | `gPlayerIdleRockSolidAlternatesCandidates` | Set 8. Rock Solid with mask 4. Sequences 27, 28. |
| `D_8009BBCC` | `gPlayerIdleAction35Candidates` | Set 9. Action 0x23. Sequences 29, 29, 29, 29, 29, 30. |
| `D_8009BBD4` | `gPlayerIdleAction22Candidates` | Set 10. Action 0x16. Sequences 31, 31, 31, 31, 31, 32. |
