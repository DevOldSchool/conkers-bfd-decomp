# Names of the engine systems

[Names and their evidence](README.md) · [Function names](function_names.md) · [Level functions](level_functions.md)

These 561 names come from what the code does. They follow our conventions and
wait for the maintainer's review. Each reason was checked in the C
or the maintained assembly, with a sample of the uses for a global. The
[recompiled game](#checked-in-the-running-game) then showed whether the function
runs, or the value changes, when the name says it should.
"Role comment" means that the source had a reviewed comment at the function that
says what it does.

A `func_1000xxxx` is the main function `func_8000xxxx` by the address GAME calls it
by, and both images use one name.

## Memory, scheduler and the frame

| Was | Name | Why |
| --- | --- | --- |
| `D_800BE615` | `gLevelChange` | kind of level change that waits; 0 for none |
| `D_800DD2C0` | `gLevelEntrances` | entrance of the level that each player starts at |
| `D_800BE9F8` | `gPreviousLevel` | level left behind; only differs from gLevel while the next level loads, then gets its number |
| `D_800BE620` | `gScreenWidth` | width of the frame buffer in pixels |
| `D_800BE624` | `gScreenHeight` | height of the frame buffer in pixels |
| `D_800BE9C4` | `gDepthBuffer` | depth image that every frame sets |
| `D_8002AAE8` | `gFrameBuffers` | the two colour images |
| `D_800BE9C8` | `gDisplayLists` | the two display list buffers |
| `D_800BE9D0` | `gDisplayListHead` | where the next command of the frame goes |
| `D_800BEBA4` | `gDisplayListLimit` | drawing stops adding commands above this number |
| `D_800BEAC0` | `gPaused` | the level does not update while it is set |
| `D_800BEAC1` | `gPauseRequested` | the pause menu sets and clears it; gPaused follows at the end of the frame |
| `D_800BE900` | `gSerialQueue` | message queue of the serial interface: controllers, rumble and EEPROM |
| `D_800BEA08` | `gFrameTicksUnscaled` | gFrameTicks before gFrameTimeDivisor slows it |
| `D_800BE9A0` | `gFrameSteps` | whole steps of 1/30 s in this frame |
| `D_800BEA10` | `gGameQueue` | messages of the game thread |
| `D_800BEAA8` | `gPendingFrames` | graphics tasks sent and not yet reported as done |
| `D_800BEAD4` | `gGraphicsTask` | task record of the frame being built |
| `D_800E0A98` | `gPausePlayer` | player who opened the pause menu |
| `D_8002AC5C` | `gShuttingDown` | set on the reset button; stops EEPROM writes and frame effects |
| `D_8003B1E8` | `gGraphicsTaskQueue` | graphics tasks for the scheduler |
| `D_8003B218` | `gSchedulerQueue` | messages of the scheduler thread |
| `D_8002AC50` | `gSchedulerGraphicsTask` | graphics task that the scheduler runs |
| `D_8002AC54` | `gSchedulerAudioTask` | audio task that the scheduler runs |
| `D_80038098` | `gHeapEnd` | address after the heap |
| `D_800380B4` | `gHeapFirstBlock` | block at the lowest address |
| `D_800380B8` | `gHeapFreeHead` | first free block |
| `D_800380BC` | `gHeapFreeTail` | last free block |
| `D_800E9D10` | `gHeapStart` | start of the heap |
| `D_8003A582` | `gGraphicsTaskState` | what the graphics task does: idle, runs, yields |
| `D_8003B238` | `gRetraceCount` | retraces since the last frame; gFrameTicks gets it |
| `D_8003B234` | `gSchedulerClients` | list of the queues that get the scheduler's messages |
| `func_15015E80` | `display_list_alloc` | allocates gDisplayLists by the command count of the scene header |
| `func_1501A39C` | `display_list_write_header` | writes the first commands of both display lists |
| `func_1501C730` | `level_request_change` | sets gLevelChange and the next level |
| `func_1501878C` | `game_update_message` | handles one message of gGameQueue: builds a frame or counts a finished one |
| `func_15019F20` | `frame_update_time_step` | computes the frame times from gFrameTicks |
| `func_15019130` | `level_update` | updates everything of the level once a frame |
| `func_1501C880` | `display_list_submit` | ends the display list and sends the graphics task |
| `func_80003BD0` | `memory_init` | makes the heap one free block |
| `func_80004250` | `memory_age_blocks` | once a frame: frees blocks with tag 2 and lowers tags 3 and 4 |
| `func_10004250` | `memory_age_blocks` | the same function by the address GAME calls it by; main's name |
| `func_80004308` | `memory_free_temporary` | frees every block with a tag from 1 to 4 |
| `func_10004308` | `memory_free_temporary` | the same function by the address GAME calls it by; main's name |
| `func_800050A0` | `scheduler_init` | makes the queues and starts the scheduler thread |
| `func_100050A0` | `scheduler_init` | the same function by the address GAME calls it by; main's name |
| `func_800051C8` | `scheduler_add_client` | links a queue into gSchedulerClients |
| `func_80004DB0` | `scheduler_start_next_graphics_task` | takes the next graphics task when its frame buffer is free |
| `func_80004F00` | `scheduler_start_graphics_task` | loads and starts it; sets gFrameTicks |
| `func_80005020` | `scheduler_finish_graphics_task` | shows the frame and reports the task as done |
| `D_800BE9B4` | `gLevelStartKind` | 2 in the first frame after a level is set directly, 1 after a door, 0 from then on |
| `func_80003C40` | `memory_alloc` | the name that the same function already has in GAME, `func_10003C40` |
| `func_80003C6C` | `memory_alloc_block` | takes a block from the start or, by its fourth argument, the end of the heap; `memory_alloc` calls it |
| `func_10003C6C` | `memory_alloc_block` | the same function by the address GAME calls it by; main's name |

## Sound and music

| Was | Name | Why |
| --- | --- | --- |
| `D_80041F00` | `gMusicPaused` | set while music_set_paused holds the music |
| `D_8002AC6C` | `gAudioTimerPending` | timer that starts the audio task is set |
| `D_8002AE40` | `gAudioStarted` | the audio thread runs |
| `D_8002AE44` | `gAudioFrameCount` | audio frames made |
| `D_8003A581` | `gAudioTaskRunning` | an audio task runs on the RSP |
| `D_8003C900` | `gSequencePlayers` | the three sequence players |
| `D_8003CD48` | `gSequenceMarkers` | eight markers of each sequence player |
| `D_8003E390` | `gAudioTaskRecords` | the three audio task records |
| `D_8003E5D0` | `gAudioQueue` | messages of the audio thread |
| `D_8003E608` | `gAudioCompletionQueue` | message when an audio task is done |
| `D_80040F84` | `gAudioShortFrameCooldown` | audio frames before another short one |
| `D_80040F88` | `gAudioShortFrameSamples` | samples of a short audio frame |
| `D_80040F8C` | `gAudioFrameSamples` | samples of a normal audio frame |
| `D_800417B0` | `gMusicPlayerRecords` | music record that each sequence player plays |
| `D_80041F68` | `gSoundListeners` | one listener per view |
| `D_800427F4` | `gVoiceStream` | number of the MP3 stream that plays |
| `func_151E7E9C` | `sound_apply_output_option` | stereo, mono or surround by the option |
| `func_80009400` | `audio_thread` | main loop of the audio thread |
| `func_800095A0` | `audio_make_frame` | builds one audio frame and sends its task |
| `func_80008C6C` | `sequence_go_to_marker` | sets a sequence player to one of its markers |
| `func_8000B1FC` | `music_find_record` | record of a tune, playing or about to |
| `func_8000D96C` | `music_change` | fades from one tune to another |
| `func_1000D96C` | `music_change` | the same function by the address GAME calls it by; main's name |
| `func_8000DE1C` | `music_stop` | stops one tune, or all for 0 |
| `func_1000DE1C` | `music_stop` | the same function by the address GAME calls it by; main's name |
| `func_8000DF68` | `music_set_volume` | volume of a tune, at once or in steps |
| `func_1000DF68` | `music_set_volume` | the same function by the address GAME calls it by; main's name |
| `func_8000E2F4` | `music_set_paused` | stops and starts the players that do not play through a pause |
| `func_1000E2F4` | `music_set_paused` | the same function by the address GAME calls it by; main's name |
| `func_8000E46C` | `music_set_channel_volume` | volume of the channels in a mask, in percent |
| `func_1000E46C` | `music_set_channel_volume` | the same function by the address GAME calls it by; main's name |
| `func_8000F6B8` | `sound_get_volume_and_pan` | both from the nearest listener |
| `func_8000F91C` | `sound_update_position` | new volume and pan for a playing sound |
| `func_80010E78` | `sound_start_at_position` | sound_start with the volume and pan of a position |
| `func_10010E78` | `sound_start_at_position` | the same function by the address GAME calls it by; main's name |
| `func_80010F30` | `sound_play_with_pan` | plays a sound with a volume and a pan |
| `func_10010F30` | `sound_play_with_pan` | the same function by the address GAME calls it by; main's name |
| `func_80011BB8` | `sound_update_listeners` | fills gSoundListeners from the cameras |
| `func_8001263C` | `voice_play` | starts an MP3 stream with a volume and a pan |
| `func_1001263C` | `voice_play` | the same function by the address GAME calls it by; main's name |
| `func_800127D0` | `voice_is_playing` | state of the MP3 stream |
| `func_100127D0` | `voice_is_playing` | the same function by the address GAME calls it by; main's name |
| `func_8000F568` | `sound_pick_variant` | picks one of several consecutive sounds and repeats none until all have played |
| `func_1000F568` | `sound_pick_variant` | the same function by the address GAME calls it by; main's name |

## Controllers, saves and options

| Was | Name | Why |
| --- | --- | --- |
| `D_800BE718` | `gControllerPrevious` | buttons of the frame before, copied before the pads are read |
| `D_80084060` | `gPlayerPads` | pad that each player reads |
| `D_800BE740` | `gControllerConnectedMask` | one bit for each pad that answered |
| `D_800BE728` | `gPlayerControllers` | pad data of each player |
| `D_80082BB4` | `gSaveRequest` | EEPROM job that save_process_request does next; 0 for none |
| `D_800BE3EC` | `gSaveRequestSlot` | slot or record of that job |
| `D_800BE358` | `gSaveBuffer` | the 128 bytes of one save record |
| `D_800BE3F8` | `gSaveSlots` | newest save of each of the three slots |
| `D_800BE3DF` | `gCheckpointLevel` | level that a saved game restarts in; saved |
| `D_800BE3E0` | `gCheckpointEntrance` | entrance of that level; saved |
| `D_800D2E60` | `gKnownActions` | one bit per action that the player has done once; saved |
| `D_8008FE6C` | `gOptionMinimums` | lowest value of each option |
| `D_8008FE84` | `gOptionMaximums` | highest value of each option |
| `D_8008FE54` | `gOptionDefaults` | value that an option gets when it is out of range |
| `D_800AB64C` | `gOptionRecords` | text and kind of each option on its page |
| `D_800E9D00` | `gCheatFlags` | one bit per unlocked cheat |
| `D_800E0A20` | `gEepromWriteQueue` | queue of the EEPROM write in progress, NULL for none |
| `D_800E0A24` | `gEepromWriteAddress` | next EEPROM block |
| `D_800E0A28` | `gEepromWriteData` | next 8 bytes to write |
| `D_800E0A2C` | `gEepromWriteRemaining` | bytes left |
| `func_15006234` | `controller_init` | finds the controllers and starts the serial queue |
| `func_1501BBB8` | `controller_read` | reads the pads into gControllerPads |
| `func_1501C1B0` | `rumble_update` | starts and stops the motors |
| `func_1501C57C` | `save_process_request` | does the job in gSaveRequest |
| `func_15006590` | `save_load_record` | reads one save record from EEPROM and applies it |
| `func_15006BEC` | `save_write_slot` | packs the progress into gSaveBuffer and writes a record |
| `func_15007440` | `options_load` | reads gOptions from EEPROM |
| `func_15007558` | `options_save` | writes gOptions to EEPROM |
| `func_15007668` | `options_request_save` | asks save_process_request for options_save |
| `func_150076BC` | `save_request_load` | asks for save_load_record |
| `func_15007718` | `save_request_write` | asks for save_write_slot |
| `func_15007778` | `save_reset_state` | clears the slots and the progress in memory |
| `func_15017790` | `task_reset_all` | clears the done bits, the known actions and the task states |
| `func_151DD9E4` | `options_reset_invalid` | gives an option out of its range its default |
| `func_151DCEF0` | `eeprom_write_start` | starts a timer that writes the data block by block; the SDK's `osEepromLongWrite` is another function |
| `func_151DCFD8` | `eeprom_write_poll` | writes the next block; returns 0 when nothing is left |
| `func_151E3344` | `option_menu_update` | role comment |
| `func_151EEFF0` | `cheat_flags_clear` | clears gCheatFlags |
| `func_1505A5CC` | `controller_stick_magnitude` | gives how far the stick is pushed, scaled and limited to 35 |
| `D_80087260` | `gStartingLives` | lives a player starts with; 3 in a race, 99 without a limit |
| `D_800D2130` | `gStartingGrenades` | grenades a player starts a match with |

## Menus, text and the HUD

| Was | Name | Why |
| --- | --- | --- |
| `D_800E0BD8` | `gMenuTexts` | pointers to the loaded menu texts |
| `D_800E0B94` | `gMenuScreen` | screen that runs; it selects the update and the draw callback |
| `D_8008FDEC` | `gMenuUpdateCallbacks` | one update function for each menu screen |
| `D_8008FFF4` | `gMenuDrawCallbacks` | one draw function for each menu screen |
| `D_800E0A90` | `gMenuTicks` | time on the screen; the timed screens compare it |
| `D_8008FDD4` | `gMenuState` | state of the front-end menus |
| `D_8008FF00` | `gChapterSelected` | chapter chosen on the chapters page |
| `D_8008FF04` | `gSubChapterSelected` | part of that chapter |
| `D_800AB710` | `gTeamModes` | number of teams and the team limits of each team mode |
| `D_800AB74C` | `gCharacterLimits` | characters allowed by number of players |
| `D_80085930` | `gGlyphCharacters` | character of each glyph |
| `D_80085990` | `gGlyphBitmaps` | one byte per pixel for each glyph of a font |
| `D_80085994` | `gGlyphMetrics` | width and offset of each glyph of a font |
| `D_80082F80` | `gFontRomRanges` | ROM range of each font |
| `func_15042D78` | `hud_set_layout_flags` | role comment |
| `func_15042D94` | `hud_queue_layout_at` | role comment |
| `func_15042E3C` | `hud_queue_layout_at_current_position` | role comment |
| `func_15042ECC` | `hud_parse_and_queue_layout` | role comment |
| `func_150432BC` | `hud_set_layout_scale` | role comment |
| `func_150432CC` | `hud_attach_layout_to_object` | role comment |
| `func_150432FC` | `hud_set_layout_position` | role comment |
| `func_1504332C` | `hud_set_primary_rgba` | role comment |
| `func_15043384` | `hud_draw_queued_layouts` | draws the list that hud_queue_layout_at fills |
| `func_150417AC` | `text_draw` | draws a string glyph by glyph |
| `func_150428D4` | `text_measure` | width, height and depth of a string |
| `func_15015920` | `font_load` | reads the ROM range of a font and decodes its glyphs |
| `func_15015A38` | `font_decode_glyph` | unpacks one glyph to one byte per pixel |
| `func_15093B58` | `radar_draw` | draws the radar of a match |
| `func_150938BC` | `timer_draw` | draws the timer display |
| `func_1509CF28` | `chapter_load_tasks` | loads the task list of a chapter |
| `func_1509D054` | `chapter_free_tasks` | frees it |
| `func_1509D08C` | `chapter_get_task` | task of one part of a chapter |
| `func_1516B6BC` | `text_box_draw` | draws a speech bubble |
| `func_151E51EC` | `menu_update` | calls the update callback of gMenuScreen |
| `func_151E84B0` | `menu_draw` | calls the draw callback of gMenuScreen |
| `func_151E6964` | `menu_load_text` | loads a menu text and fills gMenuTexts |
| `func_151DDC20` | `menu_update_in_play` | update callback in the level: opens and runs the pause menu |
| `func_151DE6D4` | `menu_update_boot_logos` | update callback of the logos |
| `func_151DE8F0` | `menu_update_title` | update callback of the title room |
| `func_151DF1BC` | `menu_update_options` | the options page |
| `func_151DF574` | `menu_update_chapters` | the chapters page |
| `func_151E0B70` | `menu_update_join` | players join a match |
| `func_151E1214` | `menu_update_bots` | number of computer players |
| `func_151E1744` | `menu_update_teams` | team choice |
| `func_151E30C4` | `chapter_start` | starts the chosen part of a chapter |
| `func_151E327C` | `game_continue` | starts the level at the checkpoint |
| `func_151E4DD8` | `menu_update_game_over` | update callback of the game over screen |
| `func_151E8214` | `credits_start` | starts the credits |
| `func_151EADFC` | `hud_draw_number` | draws a number digit by digit |
| `func_151EB06C` | `hud_draw` | draws the scores, the cash and the chocolate |
| `func_151EBB50` | `menu_draw_boot_logos` | draw callback of the logos |
| `func_151EC648` | `menu_draw_join` | draws the players who join |
| `D_8008FE40` | `gJoinedPlayerCount` | players who have joined on the match menu; goes from 1 to 2 when the second pad presses START |
| `D_8008FE44` | `gMenuSlotPlayers` | player in each slot of the match menu, -2 for a bot and -1 for an empty slot |
| `D_8008FD78` | `gMatchTicksLeft` | time left in a match; 36,000 for ten minutes and 2 less each frame |
| `D_800E0BD0` | `gBotSkill` | skill of the bots, from the match options; index into the bot tables |
| `D_800D2450` | `gTimerDisplayTicks` | time that the timer shows, in thirtieths of a second |

## Cutscenes

| Was | Name | Why |
| --- | --- | --- |
| `D_800C35EA` | `gCutsceneState` | 1 while the cutscene of that slot plays |
| `D_800C35E8` | `gCutsceneIndex` | number of the playing cutscene in its level |
| `D_800C35C4` | `gPendingCutscene` | number + 1 of the cutscene that starts after the level change, 0 for none |
| `D_800C35B0` | `gCutsceneTime` | time of the cutscene; it ends at gCutsceneLength |
| `D_800C35B8` | `gCutscenePreviousTime` | gCutsceneTime of the last update |
| `D_800C3640` | `gCutsceneLength` | largest end time of the tracks |
| `D_800C363A` | `gCutsceneTrackCount` | number of tracks of the cutscene |
| `D_800C3958` | `gCutsceneTrackStates` | current values of each track |
| `D_800C35F0` | `gCutsceneTrackChannels` | what each track drives |
| `D_800C3668` | `gCutsceneResources` | loaded resource of each slot |
| `D_800C3A50` | `gCutsceneCurves` | curve records of each slot |
| `D_800C3A60` | `gCutscenesWatched` | one 64-bit mask per level, one bit per cutscene; saved |
| `D_800C3C88` | `gCutsceneSkipState` | 0 no skip, 1 waits for the fade, 2 done |
| `D_800C3C89` | `gCutsceneSkipTicks` | ticks left of the fade before the skip |
| `D_800C3C9C` | `gCutsceneUnskippable` | not 0 ignores the skip button |
| `func_1501D258` | `cutscene_mark_watched` | sets a bit of gCutscenesWatched |
| `func_1501D2C4` | `cutscene_is_watched` | tests it |
| `func_1501D348` | `cutscene_start` | starts a cutscene of the level |
| `func_1501D1D4` | `cutscene_load_resource` | loads the resource of a slot |
| `func_1501DF04` | `cutscene_skip` | jumps to the end of the cutscene |
| `func_1501E05C` | `cutscene_can_skip` | tests the button, gCutsceneUnskippable and the watched bit |
| `func_1501E1B4` | `cutscene_update_skip` | runs the fade before the skip |
| `func_1501E400` | `cutscene_update` | advances gCutsceneTime |
| `func_1501E540` | `cutscene_free` | frees the resource and the curves of a slot |
| `func_1501E81C` | `cutscene_end` | stops the cutscene and gives the actors back |
| `func_15022190` | `cutscene_set_origin` | sets the place and angle at which the next cutscene plays |
| `func_150229E4` | `cutscene_controls_actor` | tells whether a track of the running cutscene moves an actor, or its parent |
| `func_15023BB0` | `cutscene_find_event` | finds the next event of one kind on a cutscene track |
| `D_800C3638` | `gCutsceneActorsOnly` | 1 while a cutscene runs: actors without a track in it are neither updated nor drawn |
| `D_800C3671` | `gCutsceneIsGeneric` | 1 while one of the scenes that every level shares plays |
| `D_800C35C8` | `gCutscenePathPointCounts` | per track, points on its path |
| `D_800C3868` | `gCutscenePaths` | per track, the points of its path |
| `D_800C35D8` | `gCutsceneEventCounts` | per track, number of events |
| `D_800C3688` | `gCutsceneEvents` | per track, the events |

## Tasks and event scripts

| Was | Name | Why |
| --- | --- | --- |
| `D_800D2F40` | `gLevelTasks` | tasks to start with the level |
| `D_800D2F3C` | `gLevelTaskCount` | number of them |
| `D_800D2F48` | `gEventScripts` | list of the loaded event scripts |
| `D_800D3840` | `gEventArgumentCount` | arguments of the current native call; handlers test it for optional ones |
| `func_150ADAF0` | `event_script_run` | runs an event script from one of its entries |
| `func_150AE280` | `event_script_abandon` | leaves the running script |
| `func_1509BE40` | `event_script_query` | calls one of gEventQueryHandlers from C |
| `func_1509BFB0` | `event_script_command` | calls one of gEventCommandHandlers from C |
| `D_800884D4` | `gEventCommandHandlers` | native functions that act; the counterpart of gEventQueryHandlers |
| `D_80088498` | `gEventQueryHandlers` | native functions that only return a value |
| `func_1509B4A0` | `task_start_level_list` | starts the tasks of gLevelTasks that may run |
| `func_1509B5AC` | `task_start` | loads the script of a task and runs its first entry |
| `func_1509B704` | `task_find_script` | loaded script of a task |
| `func_1509B810` | `event_script_insert` | puts a script into gEventScripts, sorted by its key |
| `func_1509B8FC` | `event_script_load` | loads the script of a task from bank 14 |
| `func_1509BBA0` | `task_run_scripts` | runs one entry of all loaded scripts |
| `func_1509CA10` | `task_get_name` | role comment |
| `func_1509CA30` | `task_get_level` | level of a task in gTaskTable |
| `func_1509CA50` | `task_get_entrance` | entrance of a task in gTaskTable |
| `func_1509CBD4` | `task_check_dependencies` | are the tasks done that this one needs |
| `D_8009E470` | `gTaskNoDependencies` | empty list for tasks that depend on nothing |

## Math, vectors and matrices

| Was | Name | Why |
| --- | --- | --- |
| `func_15047C00` | `cosf` | `src/gu/cosf.c`; bound to the SDK object already |
| `func_15047D60` | `sinf` | `src/gu/sinf.c`; bound to the SDK object already |
| `func_150ADA20` | `random_u32` | advances the generator and returns 32 bits |
| `func_150ADA68` | `random_fraction` | the same as a float from 0 to 1 |
| `func_150ADACC` | `random_set_seed` | sets the state of the generator |
| `func_150AD780` | `math_cos` | cosine of an angle in radians |
| `func_150AD78C` | `math_sin` | sine of an angle in radians |
| `func_150AD8B0` | `vector_cross` | cross product |
| `func_150AD900` | `vector_dot` | dot product |
| `func_150AD930` | `vector_magnitude` | length of a vector; the maintained assembly twin of vector_length |
| `func_150AD960` | `math_approximate_distance` | distance of two points of a plane without a square root |
| `func_150AD9A0` | `math_approximate_length` | length of an integer vector without a square root |
| `func_150497E0` | `math_catmull_rom` | Catmull-Rom spline through four values |
| `func_15049688` | `math_spring_angle_to_target` | math_spring_to_target for an angle in degrees |
| `func_150A7B80` | `matrix_identity_fixed` | writes an Mtx |
| `func_150A7BC0` | `matrix_identity` | writes 4x4 floats |
| `func_150A7D00` | `matrix_translate_fixed` | writes the Mtx that moves by (x, y, z) |
| `func_150A7DA0` | `matrix_translate` | the same as 4x4 floats |
| `func_150A7DF0` | `matrix_rotate_fixed` | writes the Mtx that turns by three angles in degrees |
| `func_150A8050` | `matrix_rotate` | the same as 4x4 floats |
| `func_150A7A48` | `matrix_multiply` | product of two 4x4 float matrices |
| `func_150A7790` | `matrix_to_fixed` | 4x4 floats to an Mtx |
| `func_150A9984` | `matrix_array_to_fixed` | converts float matrices in place |
| `func_150A7960` | `matrix_transform_point` | gives x, y and z |
| `func_150A7A00` | `matrix_transform_point_w` | gives x, y, z and w |
| `func_15143134` | `matrix_transform_offset` | turns an offset into a position with a joint matrix, float or fixed; a zero offset gives the matrix position |
| `func_15145EA4` | `matrix_transform_offsets` | the same for a list |
| `func_15142314` | `matrix_get_position` | position in the last row of a joint matrix, float or fixed |
| `func_1508EF80` | `vector_rotate_about_point` | turns a point about another one on the y axis |
| `func_150A81D0` | `animation_build_matrices` | unpacks one or two poses and builds the joint matrices |
| `func_1505A630` | `math_heading` | gives the 16-bit heading of a direction from its two components |
| `func_1505A250` | `math_approach_xz` | moves a point towards another by at most one step, scaled by the actor time step |
| `func_15144BC8` | `math_wrap_degrees` | brings an angle into 0 to 360 degrees and returns it |
| `func_15048758` | `math_wrap_degrees_in_place` | brings the angle it is pointed at into 0 to 360 degrees |
| `func_15144528` | `math_wrap_range` | adds or subtracts the length of a range until a value is inside it |
| `func_15049148` | `vector_scale` | multiplies a vector by a number |
| `func_151450B4` | `vec3f_cross` | gives the cross product of two vectors |
| `func_15144A74` | `vec3f_dot` | gives the dot product of two vectors |
| `func_1503E5F8` | `matrix_decompose` | splits a matrix into position, three angles and three scales |
| `func_15144E80` | `triangle_get_normal` | gives a triangle's normal, or 0 if two of its corners are the same |
| `func_1514373C` | `math_polar_to_xz` | turns an angle and a length into x and z |
| `func_1514672C` | `vector_is_in_world` | tests a position against the largest coordinates a level can have |
| `func_15131958` | `vector_damp` | multiplies a vector by a factor once per frame tick |

## Players, actors and attachments

| Was | Name | Why |
| --- | --- | --- |
| `D_800BE616` | `gMultiplayer` | set for the eight levels of the multiplayer matches, cleared for all others |
| `D_800B0DF0` | `gSceneHeader` | header of the loaded scene |
| `D_8008FD8C` | `gPlayerCountWithBots` | players of the match, computer players included |
| `D_8008FD90` | `gPlayerCount` | players with a controller |
| `D_80088720` | `gConkerActor` | actor with identifier 1 |
| `D_800D20FC` | `gSpawnRecords` | spawn records of the level, the players first |
| `D_800D2100` | `gSpawnRecordCount` | number of them |
| `D_800D210C` | `gSpawnStates` | one byte per spawn record, not 0 while its actor exists |
| `D_800D212C` | `gRespawnPoints` | respawn points of the level |
| `D_800D2104` | `gSpawnPaths` | path of each spawn record |
| `D_800D2108` | `gSpawnPathLengths` | number of points of each path |
| `D_800D2138` | `gPlayerState` | the player block |
| `D_80087270` | `gPlayerAppearances` | character of each player, passed to player_set_stat |
| `D_800D2350` | `gPathNodes` | navigation nodes of the level |
| `D_80087290` | `gPathNodeCount` | number of them |
| `D_800D23B0` | `gBotTable` | state of the computer players |
| `D_800D24C8` | `gAirGauge` | the air gauge model |
| `D_800C4488` | `gModelDisplayLists` | display lists of each model |
| `D_800C4778` | `gModelDisplayListCounts` | number of them |
| `D_800C48F0` | `gModelAltDisplayLists` | altDisplayLists of each model header |
| `D_800C5C08` | `gModelVertexBatches` | runs of vertices that one matrix moves, by model |
| `D_800D1588` | `gModelAnimationRoutes` | animation routes of each model |
| `D_800C3EE0` | `gActorAttachments` | list of the models attached to actors |
| `D_80086CC4` | `gAttachmentSets` | models and actors that one attachment number adds |
| `D_800D154C` | `gActorCurrent` | actor that is being updated; gDebugActorIndex is its number |
| `D_800D1580` | `gActorEventParameter` | parameter of the animation event that is being handled |
| `D_800D1550` | `gActorTimeStep` | time scale of the current actor times its speed |
| `D_800D1890` | `gActorScriptArgument0` | first byte after the opcode of the actor script command |
| `D_800D1891` | `gActorScriptArgument1` | second byte |
| `D_800D1892` | `gActorScriptArgument2` | third byte |
| `D_800D1893` | `gActorScriptArgument3` | fourth byte |
| `func_150A4B04` | `actor_build_vertices` | world vertices and triangle bounds of one actor's model |
| `func_150AB1F0` | `actor_push_out_of_triangles` | moves the actor out of the triangles its box touches |
| `func_150AC3E4` | `actor_find_ledge` | looks for an edge that a falling actor can hold |
| `D_800C3E90` | `gActorMatricesFixed` | set after the actors are drawn, when their joint matrices are fixed point; cleared by the next update |
| `func_15015F40` | `multiplayer_update_flag` | sets gMultiplayer by the level number |
| `func_1502BAD0` | `actor_draw_all` | draws the actors of one pass |
| `func_1502C408` | `actor_draw_sprite` | draws an actor that is a flat picture |
| `func_1502C974` | `actor_draw` | picks the model, the fog and the opacity, then draws |
| `func_1502CCFC` | `actor_draw_model` | emits the display lists of the model |
| `func_1502E4C4` | `actor_update_visibility` | finds the views that see the actor |
| `func_15030AF4` | `attachment_create` | adds a model to a joint of an actor |
| `func_15030E08` | `attachment_draw_all` | draws the attachments of one pass |
| `func_15030F94` | `attachment_draw_for_actor` | draws the attachments of one actor |
| `func_150311C4` | `attachment_draw` | draws one attachment |
| `func_150836CC` | `actor_remove_attachment_set` | removes the models and actors of one row of gAttachmentSets |
| `func_15083568` | `actor_add_attachment_set` | adds them |
| `func_15060F28` | `actor_remove` | frees everything of an actor |
| `func_1505ED34` | `actor_find_free` | free actor record, or one that may be replaced |
| `func_1505F188` | `actor_reset` | clears a record and sets the defaults |
| `func_1506160C` | `actor_fade` | starts a fade of the actor |
| `func_1506196C` | `actor_get_view_opacity` | opacity of the actor in one view |
| `func_1505E650` | `actor_play_animation` | starts an animation with speed and blend time |
| `func_15060A30` | `actor_play_sound` | plays a sound at the actor |
| `func_1505A72C` | `actor_distance` | distance of two actors |
| `func_15072208` | `actor_find_child` | nth actor whose parent is the given one |
| `func_150626EC` | `actor_remove_children` | removes the actors whose parent is the given one |
| `func_15082A44` | `actor_spawn` | makes the actor of a spawn record |
| `func_15083AC8` | `actor_spawn_child` | makes an actor that rides on a joint of another |
| `func_1507D4F8` | `player_lose_life` | takes one life from a player |
| `func_15085710` | `player_set_stat` | the setter for player_get_stat |
| `func_15080500` | `player_set_context_action` | sets the action that the B button does in a zone |
| `func_1514EC1C` | `actor_attach_effect` | links an effect to an actor |
| `func_1514EDF0` | `actor_detach_effect` | unlinks it |
| `func_151E5FAC` | `player_get_count` | number of players of the match |
| `func_15086CBC` | `path_node_get_position` | position of a node |
| `func_15086D48` | `path_node_find_index_by_id` | node with that identifier |
| `func_1505A6F8` | `actor_distance_xz` | gives the horizontal distance between two actors |
| `func_1505A770` | `actor_apply_gravity` | changes an actor's height and vertical speed by its gravity, down to -500 |
| `func_150599C8` | `actor_turn_towards` | turns an actor towards a heading at a limited rate |
| `func_1503F404` | `actor_matrix_decompose` | does the same for an actor matrix, which can be fixed-point (`gActorMatricesFixed`) |
| `func_1507C3E0` | `actor_get_size` | gives an actor's height, width and depth |
| `func_15044380` | `actor_collide_with_triangles` | runs the triangle collision of an actor for each collision layer |
| `func_15044660` | `actor_set_collision_box` | sets the height and centre of the box that the triangle collision uses |
| `func_1505D6F0` | `actor_collide_with_actors` | tests an actor against all others by their radii and records the ones it touches |
| `func_1507CD64` | `player_die` | starts a player's death: chooses animation and sound by cause and sets `deathStage`; entered at frame 11268 in Count Batula, 88 frames before `player_lose_life` |
| `func_1507C8FC` | `player_update_deaths` | advances the death of every player and calls `player_lose_life` when the screen is covered |
| `func_1507A3E8` | `actor_script_read_word` | joins the four argument bytes of an actor script command into one word |
| `func_15075400` | `actor_script_skip_to` | moves the script of the current actor forward, by a count or to a marker |
| `func_1504CB98` | `player_update` | updates one player-controlled actor each frame: reads the pad, picks speed and heading, collides |
| `D_800CC284` | `gActorPad` | pad of the actor being updated |
| `D_800CC288` | `gActorButtonsPressed` | buttons newly pressed on `gActorPad` |
| `D_800CC290` | `gActorButtonsHeld` | buttons held on `gActorPad` |
| `D_800CC280` | `gActorCameraYaw` | heading of the camera that the stick direction is added to |
| `D_800CC264` | `gActorTimeStepPercent` | `gActorTimeStep` in hundredths; 100 in normal play |
| `D_800CC268` | `gActorTouchMask` | one bit per actor that the current one touches |
| `D_800872A0` | `gRaceEntries` | racers of the running race; allocated at the first frame of a race, 0 otherwise |
| `D_800D23A8` | `gRaceReversed` | race option that turns the direction of the course round |
| `D_800C6660` | `gDetachedParts` | loose parts that models have shed |

## Zones, collision and placed objects

| Was | Name | Why |
| --- | --- | --- |
| `D_800D3094` | `gZoneCount` | number of records in gZones |
| `D_800D309C` | `gZoneBounds` | bounding box of each zone |
| `D_800D3300` | `gSurfaceCandidates` | surfaces that the last search over or under a point found |
| `D_800DBE48` | `gSpatialTree` | root of the area tree |
| `D_800DBEE8` | `gPlacedObjectDrawCounts` | placed objects to draw in each view |
| `D_800DBEF8` | `gPlacedObjectVertices` | world vertices of each placed object |
| `D_800DBF94` | `gPlacedObjectContactMasks` | one bit per actor that touched the placed object |
| `func_150A6760` | `visibility_decode_row` | decodes one row of visibility data into the area tree |
| `func_150A44F0` | `placed_object_build_vertices` | world vertices and triangle bounds of the listed placed objects |
| `func_150A3A70` | `collision_find_level_surfaces` | level triangles over or under a point |
| `func_150A43E0` | `collision_find_placed_object_surfaces` | the same for the listed placed objects |
| `func_150A4FA0` | `collision_find_actor_surfaces` | the same for actors' models |
| `func_150A3FC4` | `collision_triangle_height` | height of one triangle at a point |
| `func_150A64C8` | `placed_object_list_at_point` | lists the placed objects at a point, up to a height |
| `func_1510F800` | `collision_select_layer` | makes one collision layer the current one |
| `func_150AC9C0` | `collision_cast_ray` | finds a triangle that a ray hits |
| `func_1510FD20` | `spatial_tree_find_leaf` | leaf of the area tree at (x, z) |
| `func_1510FE30` | `spatial_tree_leaf_index` | number of that leaf |
| `func_150A09D0` | `zone_update_all` | tests the zones and calls their handlers |
| `func_150A11C4` | `zone_check_actor` | one zone and one actor |
| `func_150A1DA0` | `zone_test_actor` | returns 0 when the actor is inside the zone |
| `func_150A29C8` | `zone_test_actor_by_index` | the same by number; players use the bits of the last update |
| `func_150A24C0` | `zone_spawn_creatures` | spawns the creatures of a zone |
| `func_15112A80` | `placed_object_update_visibility` | finds the placed objects that each view sees |
| `func_15114188` | `placed_object_dispatch_contacts` | calls the contact callback for each bit of gPlacedObjectContactMasks |
| `func_15114D24` | `placed_object_play_sound` | plays or stops the sound of a placed object |
| `func_151135C4` | `placed_object_draw_all` | draws the visible placed objects |
| `func_151137D4` | `placed_object_draw` | draws one placed object |
| `func_15114A1C` | `placed_object_free_vertices` | frees the world vertices that were not used |
| `func_1510F8D8` | `collision_get_level_height` | gives the height of the level surface nearest below a point |
| `D_800DBE3C` | `gCollisionTriangles` | triangles of the selected collision layer |
| `D_800DBE40` | `gCollisionTriangleBounds` | x and z bounds of each of them |
| `D_800DBE44` | `gCollisionTriangleHeights` | lowest and highest y of each of them |
| `D_800DBE4C` | `gCollisionTriangleCount` | number of triangles in the selected layer |
| `D_800DBE50` | `gCollisionLayer` | selected collision layer: 0 and 1 level, 2 placed objects, 3 actors |
| `D_800DBE5C` | `gCollisionSurfaceFlags` | surface flags of the level's triangles |
| `D_800C6650` | `gTargetPoints` | points of a level that can be picked as a target; `TargetPoint` |

## Views and cameras

| Was | Name | Why |
| --- | --- | --- |
| `D_800BE628` | `gViews` | one render view record per player view, and one for the whole screen |
| `D_800BE630` | `gViewOrder` | view number to draw at each place of the frame |
| `D_800D9B1C` | `gFarPlane` | far distance of the view, from the scene header |
| `D_800D9B20` | `gNearPlane` | near distance of the view, from the scene header |
| `D_800D9D10` | `gViewProjectionMatrices` | view matrix times projection matrix of each view |
| `D_800DC2A0` | `gViewMatrices` | fixed-point view matrices of the two frames |
| `D_800D35E0` | `gViewScaleX` | x scale that turns the side planes into \|x\| < \|z\| |
| `D_800D35E4` | `gViewScaleY` | the same for y |
| `D_800DC2B0` | `gViewCommandQueues` | ring of 20 camera commands per view |
| `D_800DD1D8` | `gViewYawSin` | sine of the yaw of each view |
| `D_800DD1E8` | `gViewYawCos` | cosine of the yaw of each view |
| `D_800894B0` | `gCameraFrameCount` | frames that camera_update_all has run |
| `D_800A34B0` | `gCameraDistancePresets` | distance and height of each distance preset |
| `func_150A6210` | `view_test_box_current` | is a box in the current view, by gViewScaleX and gViewScaleY |
| `func_150A6360` | `view_test_box` | is a box in a given view, by its side planes |
| `func_1501A490` | `view_set_scissor` | scissor of a view, or of the whole screen for 0xFF |
| `func_1501A8C0` | `view_layout` | places the views on the screen |
| `func_1501B22C` | `view_update_planes` | side planes of a view from its field of view |
| `func_1510B128` | `view_set_field_of_view` | sets the angles and the offset of a view |
| `func_1510B690` | `view_update_projections` | fills gViewProjectionMatrices |
| `func_15122AE0` | `camera_update_all` | updates the camera of every view |
| `func_15122C5C` | `camera_update` | updates one camera |
| `func_15123568` | `camera_update_zoom` | the zoom button changes the distance preset |
| `func_15124B18` | `camera_apply_distance_preset` | target distance and height from gCameraDistancePresets |
| `func_15123934` | `camera_save_mode` | stores the mode of the camera in a slot and sets another one |
| `func_151239CC` | `camera_restore_mode` | takes the mode of a slot back |
| `func_15128CB0` | `camera_process_commands` | runs the commands of gViewCommandQueues |
| `func_1512D604` | `camera_command_next` | takes the next command of the ring |
| `func_1512D6B0` | `camera_command_is_empty` | tests the ring |
| `func_1512D748` | `camera_shake` | starts a shake with one of the presets |
| `func_1512B1B8` | `camera_scan_depth` | looks for walls in one row of the depth image |
| `func_1512B53C` | `camera_clear_depth` | clears that row for some frames |
| `func_1512D390` | `camera_orbit_from_buttons` | the C buttons turn the camera |
| `func_15144CEC` | `view_project_point` | world position to screen position in one view |
| `func_1517F9F4` | `viewport_fill_rect` | fill rectangle, kept inside a view |
| `D_800DBFF4` | `gCameraSnapFrames` | per view, frames left in which the camera and models jump instead of moving smoothly; 4 at a cut, then down to 0 |
| `D_800BE668` | `gViewCenters` | centre of each view on the screen, by number of views |
| `D_800D9C10` | `gViewMatricesFloat` | view matrix of each view as floats, the source of `gViewMatrices` |

## Drawing, textures and level geometry

| Was | Name | Why |
| --- | --- | --- |
| `D_800DBE88` | `gSkyVertices` | sky vertices of each view and frame |
| `D_800DCD78` | `gPointLights` | list of the point lights |
| `D_8008B4A8` | `gEffectTypes` | callbacks and flags of each effect type |
| `D_800DD190` | `gEffectWalkDepth` | depth of nested walks through an effect list |
| `D_800DD198` | `gEffectWalkNext` | next effect of each walk, so that an effect may remove itself |
| `D_8008B0D8` | `gColourFramebufferCallbacks` | one function for each kind of colour framebuffer effect |
| `D_800DDD18` | `gGroundSprites` | upright sprites on the ground, sorted by x or z |
| `D_800DDD20` | `gGroundSpriteCount` | number of them |
| `D_800DDD64` | `gFlares` | list of the lights with a lens flare |
| `D_800DDDA0` | `gFadeColors` | fade colour of each view |
| `D_800DDDB0` | `gFadeTicks` | time since the fade of the view began |
| `D_800DDE28` | `gFadeDurations` | length of the fade of each view |
| `D_800DDDC0` | `gFadeOpacityOverrides` | opacity used instead of the fade when it is not 0 |
| `D_800DDDC8` | `gWipeLevels` | how far the wipe of the view has gone, 0 to 1 |
| `D_800DDDD8` | `gWipeSpeeds` | change of gWipeLevels per tick |
| `D_800DDDE8` | `gWipeCenters` | centre of the wipe of each view |
| `D_800BE570` | `gMotionTrailBuffer` | image that the motion trail blends in |
| `D_800BE574` | `gMotionTrailAlpha` | opacity of the motion trail |
| `D_800BE575` | `gMotionTrailMode` | where in the frame the motion trail is drawn |
| `D_80091D20` | `gFlatAssetSizes` | stored size of each flat asset |
| `D_800D2C90` | `gResolvedTexture` | texture_source_resolve fills it for the load that follows |
| `D_800D2C9C` | `gTextureLutMode` | texture LUT bits of the texture loaded last, ORed into the other mode |
| `D_80090B60` | `gTextureSources` | texture descriptions that effects select by number |
| `D_800A4AC8` | `gRenderModes` | the two cycles of each render mode that effects select by number |
| `D_800A4AA0` | `gBeamDefaultColors` | corner colours of a beam that brings none |
| `func_1501A680` | `render_set_color_image` | points the colour image at the current frame buffer |
| `func_1501A6CC` | `render_fill_rect` | fill rectangle, kept inside the screen |
| `func_1502B350` | `asset_read` | allocates and reads one entry, unpacked when it is compressed |
| `func_1502B6BC` | `asset_load_relocated` | asset_load, then adds the address to the offsets in the entry |
| `func_1502B7F0` | `asset_load_path` | asset_load that returns the pointer by argument |
| `func_15095060` | `texture_source_resolve` | fills gResolvedTexture from a texture description |
| `func_15094F70` | `texture_source_load` | resolves a texture description and emits its load commands |
| `func_15142E24` | `render_load_texture` | loads a texture when it differs from the last |
| `func_15095B08` | `sprite_compute_screen_rect` | screen rectangle of a sprite |
| `func_15095D34` | `sprite_draw_screen_rect` | draws that rectangle |
| `func_1509629C` | `image_draw_tiled` | draws a picture that is larger than the texture memory in strips |
| `func_1510B9D0` | `level_draw` | draws the level geometry |
| `func_1510D0EC` | `flat_asset_load` | returns a flat asset, read from ROM when it is not in memory |
| `func_1510D404` | `flat_asset_release_unused` | frees the flat assets that no frame used |
| `func_151670C0` | `effect_call_first_callbacks` | calls the first callback of the type for every effect |
| `func_15167310` | `effect_update_all` | updates every effect |
| `func_151674F8` | `effect_draw_layer` | draws the effect types of one layer |
| `func_1515FDA0` | `colour_framebuffer_run_effects` | runs the effects that change the finished frame buffer |
| `func_1513D2F0` | `beam_effect_create_with_colors` | makes a beam effect with corner colours |
| `func_1513D524` | `beam_effect_create` | the same with gBeamDefaultColors |
| `func_15130280` | `sprite_effect_create_with_ground` | makes a sprite effect; the third argument fills its ground block |
| `func_15130374` | `sprite_effect_create` | the same without a ground block |
| `func_1515548C` | `screen_effect_create` | makes a screen effect |
| `func_15147A80` | `trail_effect_create` | makes a trail effect |
| `func_15147DA0` | `trail_effect_create_with_motion` | the same with motion parameters |
| `func_1516037C` | `light_effect_create_with_light` | makes the effect that owns a given point light |
| `func_1515F170` | `point_light_set_group_disabled` | turns the point lights of a group off or on |
| `func_15154D80` | `screen_effect_draw` | draws a screen effect |
| `func_151D5D60` | `double_buffer_get` | allocates two buffers at first use and returns the one of this frame |
| `func_1517EE40` | `fade_start` | starts a fade of a view to or from a colour |
| `func_1517EF00` | `fade_get_opacity` | opacity of the fade now |
| `func_1517F08C` | `fade_draw_rect` | fills a view with a colour |
| `func_1517F3A0` | `fade_draw` | draws the fade of a view |
| `func_1517F40C` | `fade_is_finished` | gFadeTicks reached the duration |
| `func_1517F448` | `fade_update` | advances gFadeTicks |
| `func_1517F814` | `wipe_set_center` | centre of the wipe from a world position |
| `func_15180580` | `wipe_draw` | draws the wipe |
| `func_15178B98` | `swarm_find_by_id` | swarm with that identifier |
| `func_15178BE4` | `swarm_follow_target` | the swarm follows an object |
| `func_15178C34` | `swarm_move_to` | the swarm flies to a position |
| `func_15178DA4` | `swarm_destroy` | stops the sound and removes the members |
| `func_151787AC` | `swarm_update` | moves the swarm |
| `func_1517E1AC` | `flare_sample_depth` | reads the depth image at each flare |
| `func_15183290` | `creature_flock_spawn` | spawns a group of creatures round a home |
| `func_15176B84` | `creature_update_fade` | fades a creature in and out |
| `func_15184150` | `shadow_measure_actor` | centre and size of an actor's shadow |
| `func_15185F24` | `shadow_clip_polygon` | clips a shadow polygon |
| `func_1518652C` | `shadow_collect_level_receivers` | level triangles that the shadow falls on |
| `func_151873E4` | `shadow_collect_placed_object_receivers` | triangles of placed objects that it falls on |
| `func_15186794` | `shadow_draw_all` | draws the shadows of a view |
| `func_151872B0` | `shadow_init_level` | shadow limits of a level |
| `func_151C96DC` | `sight_beam_is_on` | tests a flag of the sight beam |
| `func_151CB110` | `sight_warp_apply` | bends the picture in the sight |
| `func_151D5E90` | `framebuffer_draw_copy` | draws an image over the frame buffer |
| `func_151D61B0` | `framebuffer_blur` | blurs a 16-bit image in memory |
| `func_151D6778` | `motion_trail_draw` | blends gMotionTrailBuffer into the frame |
| `func_15169804` | `effect_free_later` | moves an effect to list 1; the next passes over the lists move it to list 0 and then free it (`gEffectTypes` entries 0 and 1) |
| `func_1516979C` | `effect_free_now` | calls the type's own free callback, or frees the block, without the detour over the waiting lists |
| `func_1516944C` | `effect_send_event_to_type` | sends one event to all effects of one type |
| `func_15168B10` | `effect_move_to_list` | unlinks an effect and links it into another list |
| `func_15167010` | `effect_call_init_callbacks` | calls the first callback of every effect type once |
| `func_151696DC` | `effect_leave_walks` | steps every walk over the lists past an effect that is about to go |
| `func_15062D10` | `model_scroll_texture` | moves the tile of one texture command in a model's display list |
| `func_1515D480` | `light_alloc_array` | allocates a cleared array of lights |
| `func_1515D440` | `light_alloc_ambient` | allocates a cleared ambient light |
| `func_1515D4D4` | `light_set_ambient` | sets the ambient colour unless a higher priority has set it already |
| `func_1515D520` | `point_light_alloc` | allocates a point light at the end of `gPointLights` |
| `func_1515D5F8` | `point_light_create` | creates a point light with position, range and colour |
| `func_15181D70` | `wipe_start_closing` | starts the wipe that covers the screen; the level rises by 0.01 steps from the frame of a death |
| `func_15181E18` | `wipe_start_opening` | starts the wipe that uncovers the screen; the level falls from 1 at the first frame of a chapter |
| `func_15181CC8` | `wipe_is_open` | tells whether the wipe covers nothing |
| `func_1517EFAC` | `fade_is_opaque` | tells whether the fade covers the screen |
| `func_1514ECE0` | `attached_effect_find` | finds an attached effect of one kind in a list |
| `D_800DCD20` | `gAmbientLightColor` | ambient colour of the level |
| `D_800DCD27` | `gAmbientLightPriority` | priority of the last change to it |
| `D_800DCD7C` | `gAmbientLightChanged` | set when it changes, for the code that builds the lights |
| `D_800BE4E0` | `gTextureSwings` | textures that swing to and fro |
| `D_800DC468` | `gModelResourceUsers` | per model, number of effects that use its resource |

## Checked in the running game

The recompiled game played 40 scripted cases without a window: chapter starts,
story routes, the seven local matches, the pause menu and the title menus. It
logged the renamed globals after every frame and every call with its caller.
Frame numbers count from the start of a case and depend on its input script.

| Names | What happened |
| --- | --- |
| `gPauseRequested`, `gPaused` | START at frame 1260 sets the request at 1261 and the pause at 1262; START at 1500 clears them at 1505 and 1506 |
| `gPlayerCount`, `gPlayerCountWithBots` | 1 and 1 in the story; 2 and 2 in a deathmatch of two players; 2 and 4 in the heist, which adds two bots |
| `gJoinedPlayerCount`, `gMenuSlotPlayers` | the second pad presses START at 1900: 1 to 2, and slots 0, -1 to 0, 1; the bot menu then puts -2 in two more slots |
| `gMenuScreen` and the `menu_update_*` functions | 11 at the logos, 1 and 3 at the title, 7 while a level starts, 0 in play; only the function of the open menu runs |
| `gMatchTicksLeft`, `gStartingLives` | 36,000 for a match of ten minutes, 2 less each frame; 3 lives in a race, 99 in a deathmatch |
| `gRaceEntries` | 0 until the first frame of a race, then a pointer |
| `gLevelStartKind` | 2 in the first frame after the title, 1 after a door, 0 in every other frame |
| `gCutsceneState`, `gCutsceneIndex`, `gCutsceneActorsOnly` | change in the frames in which the game's log starts and ends a cutscene |
| `player_die`, `wipe_start_closing`, `gWipeLevels`, `player_lose_life` | in Count Batula: death at 11268, the wipe rises from 0 by 0.02 a frame from 11269, the life goes at 11356, the wipe opens from 11357 |
| `gWipeLevels` | 1 in the first frame of a chapter, then down to 0 |
| `gFadeTicks`, `gFadeDurations` | at the first frame of the Barry fight (244) the duration becomes 30, and the ticks rise by 2 each frame |
| `gCameraSnapFrames` | 4 at a cut, then 3, 2, 1, 0 |
| `gAmbientLightColor` | 157, 157, 157 from the first frame of Count Batula; 17, 14, 16 at the title |
| `gCollisionLayer` | 0 for the level, 2 and 3 after placed objects and actors were tested |
| `gKnownActions` | bits appear one at a time as the story teaches an action, and stay |
| `gControllerConnectedMask` | bit 0 always set with one pad, bits 0 and 1 with two |
| `options_request_save`, `options_save`, `eeprom_write_start` | leaving the options menu at 1420 calls the first, the next frame the other two |

These 23 GAME functions never ran in the cases, so their names rest on the
code alone: `cheat_flags_clear`, `colour_framebuffer_run_effects`, `controller_init`, `cosf`, `credits_start`, `cutscene_is_watched`, `eeprom_write_poll`, `font_decode_glyph`, `font_load`, `game_continue`, `hud_attach_layout_to_object`, `matrix_identity`, `matrix_to_fixed`, `menu_update_game_over`, `motion_trail_draw`, `random_set_seed`, `save_write_slot`, `sight_beam_is_on`, `sight_warp_apply`, `sinf`, `swarm_move_to`, `task_get_name`, `timer_draw`.
