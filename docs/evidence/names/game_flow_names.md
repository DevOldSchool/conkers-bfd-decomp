# Names of menus, matches, sound, level loading and effects

[Names and their evidence](README.md) · [System names](system_names.md) · [Function names](function_names.md)

These 424 names come from what the code does. They follow our conventions and
wait for the maintainer's review. Each reason was read in the C, with a sample
of the uses for a global. The [recompiled game](#checked-in-the-running-game)
then showed when most of the functions run.

A `func_8000xxxx` of main that GAME calls had the second name `func_1000xxxx`
there; both images now use the one name.

## Menus, options, matches and saves

| Was | Name | Why |
| --- | --- | --- |
| `func_151DE7D4` | `menu_start_title` | clears the title variables and calls menu_open_title; a cutscene command calls it |
| `func_151DE85C` | `menu_open_title` | requests the front end level with gMenuScreen 3 and the menu camera at stop 5 |
| `func_151DE81C` | `menu_update_title_intro` | update of screen 1, the scene before the title: fades in and starts the read of the options |
| `func_151DFF38` | `menu_update_save_slot` | pages 3 to 5 of the title menu: shows score and time of a save slot, starts or erases it |
| `func_151E0424` | `menu_update_match_select` | setup screen 0: chooses one of the rule sets of the page |
| `func_151E09DC` | `menu_update_match_options` | setup screen 2: options of the chosen rule set |
| `func_151E2284` | `menu_update_results_page` | setup screen 3: the results inside the front end; calls menu_update_results |
| `func_151E43DC` | `menu_update_results` | update of screen 6: result of the match, play again or leave |
| `func_151E4264` | `menu_update_match_intro` | update of screen 5: cutscene before a match; a button or its end starts the match |
| `func_151E4EE8` | `menu_update_fade_out` | update of screen 7: raises gMenuFade to 255 and then calls gMenuFadeCallback |
| `func_151E82B8` | `menu_update_credits` | update of screen 8: steps through the blocks of the credits text |
| `func_151E83E8` | `menu_update_credits_end` | update of screen 9: last cutscene of the credits, then back to the title scene |
| `func_151E22BC` | `match_options_load` | copies the saved settings of the rule set into gOptions |
| `func_151E2404` | `match_options_store` | copies gOptions into the saved settings and requests their write |
| `func_151E24F0` | `match_add_partners` | gives each player a second unused controller as a partner slot, with appearance 10 |
| `func_151E2834` | `match_start` | fills the match variables from the rule set and the options and requests the level |
| `func_151E4314` | `match_start_intro` | starts the cutscene before the match, or the match when the rule set has none |
| `func_151E4BD8` | `match_show_results` | after a match: chooses the closing cutscene or the results and requests the level |
| `func_151E4DC4` | `menu_show_game_over` | sets gMenuScreen to 10, menu_update_game_over |
| `func_151E4E00` | `menu_return_to_title` | fade callback that leaves the results or the end picture for the front end |
| `func_151DDBA0` | `game_quit_to_title` | fade callback that leaves a running game for the front end |
| `func_151E5034` | `menu_state_reset` | clears the fields of gMenuState |
| `func_151E50C8` | `menu_init` | at the start of the game: default options, gMenuState, first level and screen 11 |
| `func_151E530C` | `menu_update_fade_in` | lowers gMenuFade, or raises it while the menu camera travels to the other room |
| `func_151E53E8` | `game_end` | ends the game: results in a match, the end picture in the story |
| `func_151E557C` | `player_pads_reset` | gives player n controller n in gPlayerPads |
| `func_151E55A8` | `menu_update_pulse` | moves gMenuPulse up and down between 0 and 255 |
| `func_151E564C` | `match_is_free_for_all` | returns gMatchFreeForAll |
| `func_151E565C` | `match_update_ranking` | computes gMatchPlaces and tells whether the match is over |
| `func_151E5F64` | `player_get_team` | team of a player; in the story the player's index |
| `func_151E5FF4` | `match_record_hit` | counts hits, kills and hits on the own team, and plays the attacker's remark |
| `func_151E6BFC` | `menu_text_reset` | forgets the loaded menu text |
| `func_151E6C1C` | `menu_update_camera` | moves the camera between the stops of the menu rooms |
| `func_151E7F60` | `menu_spawn_character` | puts the chosen character of a player on the join screen |
| `func_151E81EC` | `menu_characters_reset` | clears gMenuCharacters |
| `func_151E7EF8` | `menu_check_code` | applies the sound option and compares the checksum of menu_update_in_play; clears a word of main on a difference |
| `func_151DD970` | `options_reset` | sets gOptions to gOptionDefaults |
| `func_1517EFDC` | `fade_covers_all_views` | tells whether every view is in a fade or a wipe |
| `func_1500764C` | `options_request_load` | sets gSaveRequest to 6, options_load |
| `func_15007684` | `match_settings_request_load` | sets gSaveRequest to 4, match_settings_load |
| `func_150076A0` | `match_settings_request_save` | sets gSaveRequest to 5, match_settings_save |
| `func_15007750` | `save_request_erase` | sets gSaveRequest to 3, save_erase_slot |
| `func_1500707C` | `save_erase_slot` | overwrites the start of each copy of the slot with 0xFF |
| `func_150064E0` | `save_start_new_game` | clears tasks, watched cutscenes, checkpoint and time |
| `func_15007168` | `match_settings_reset` | default settings of the ten rule records |
| `func_1500727C` | `match_settings_load` | reads the settings from the EEPROM and resets them when the checksum is wrong |
| `func_15007360` | `match_settings_save` | writes the settings with their checksum |
| `func_1509C2A4` | `level_allows_saving` | false for the front end, the cutscene levels and the warzones |
| `func_1509C3A0` | `save_update_checkpoint` | makes the next level the checkpoint and requests a save when one is pending |
| `func_1507D1D8` | `player_respawn` | removes the dead player's actor and spawns it again |
| `func_15084D70` | `respawn_choose_point` | chooses one of gRespawnPoints, in a match far from the opponents |
| `func_1507E114` | `respawn_find_checkpoint` | after a death: takes the checkpoint as next level and finds its point |
| `func_1507DFE4` | `respawn_play_cutscene` | plays the generic cutscene of a return at the respawn point |
| `D_800E0BE0` | `gOptions` | values of the 23 options, between gOptionMinimums and gOptionMaximums |
| `D_8008FE2C` | `gMenuChoice` | choice of the open menu that the stick moves, 0 at first |
| `D_8008FE34` | `gOptionCursor` | option that the option menu has selected |
| `D_8008FE38` | `gOptionCursorMove` | 0 to 1 while the option menu turns to the next option |
| `D_8008FE3C` | `gOptionCursorMoveSpeed` | step of gOptionCursorMove for each tick |
| `D_8008FDE8` | `gMenuMarkerMove` | -1 to 1 while the marker slides to another line; 0 at rest |
| `D_8008FDE4` | `gMenuMarkerLine` | line the marker comes from |
| `D_8008FDE0` | `gOptionsChanged` | an option of the match was changed; match_options_store runs on leaving |
| `D_800E0A82` | `gOptionValueFade` | -255 to 255 while an option's old value fades out and the new one in |
| `D_800E0A84` | `gOptionValueOld` | the old value that fades out |
| `D_800E0C00` | `gMenuSlotTeams` | team of each of the 16 player slots |
| `D_800E0A95` | `gMenuPageFade` | opacity of the open menu page |
| `D_800E0A96` | `gMenuPageNext` | page or step that follows when gMenuPageFade reaches 0; -1 for none |
| `D_800E0A94` | `gMenuTravelFade` | opacity of the menu from the travel of the menu camera |
| `D_800E0B96` | `gMenuFade` | opacity of the black cover over the menu |
| `D_8008FD74` | `gMenuFadeSpeed` | change of gMenuFade for each tick; 255 waits for the wipe |
| `D_800E0A88` | `gMenuFadeCallback` | function that menu_update_fade_out calls at full cover |
| `D_800E0B95` | `gMenuScreenPrevious` | gMenuScreen before the last change |
| `D_800E0B97` | `gMenuPulse` | brightness that menu_update_pulse moves |
| `D_800E0B98` | `gMenuPulseFalling` | direction of gMenuPulse |
| `D_800E0B9A` | `gMenuButtonsPressed` | buttons of the player that the open menu listens to |
| `D_800E0A97` | `gMenuMusic` | number of the menu music that plays |
| `D_800E0A80` | `gCreditsText` | first text of the credits block that shows; -1 after the last |
| `D_8008FDCC` | `gHudFade` | opacity of the pause and result displays |
| `D_8008FE28` | `gMenuIgnoreFrames` | frames in which menu_update ignores the buttons |
| `D_8008FEEC` | `gPauseCooldown` | frames until the pause menu can open or close again |
| `D_8008FEF0` | `gPauseCloseFrames` | frames until the pause ends after the choice |
| `D_8008FD98` | `gPauseConfirmYes` | yes is chosen in the question of the pause menu |
| `D_8008FD9C` | `gMatchRestart` | the match starts again with the same slots |
| `D_8008FD80` | `gMenuStep` | step within the open screen; menu_update_results shows the results from 2 on |
| `D_8008FDA4` | `gTitleLoadStep` | reads of the title menu that are done: four save copies, then the match settings |
| `D_8008FDA8` | `gSaveSlotPlaying` | save slot of the running game, -1 for none |
| `D_8008FDB0` | `gSubChapterCursor` | line of the chapter menu's list |
| `D_8008FD88` | `gMatchSlotCount` | slots in use, with the partners |
| `D_8008FD70` | `gMatchPartnerCount` | partner slots that match_add_partners made |
| `D_800E0BCE` | `gMatchPartnerSlots` | slot of the partner of players 0 and 1, 0 for none |
| `D_8008FD7C` | `gMatchFirstAppearance` | appearance of player 0 when the match started |
| `D_8008FD94` | `gPlayersAlive` | players without the bots that still have lives |
| `D_800BE618` | `gPlayersAliveWithBots` | the same with the bots |
| `D_800D18A0` | `gPlayersOutMask` | bit for each player without lives |
| `D_8008FDA0` | `gBotCount` | bots chosen in the bot menu |
| `D_8008FDC4` | `gTeamSizeShift` | players moved from the second team to the first |
| `D_8008FDC8` | `gMatchFreeForAll` | the rule set has no teams |
| `D_8008FDBC` | `gMatchFlags` | flags of the rule record that the game reads; 0 in the story |
| `D_8008FDC0` | `gMatchHudFlags` | flags that select the displays of the match |
| `D_800AB754` | `gMatchOptionMasks` | options that each rule record offers |
| `D_800AB77C` | `gMatchHudFlagTable` | gMatchHudFlags of each rule record |
| `D_800AB790` | `gMatchFlagTable` | gMatchFlags of each rule record |
| `D_800AB68C` | `gMatchRules` | the 13 rule sets |
| `D_800AB57C` | `gMenuCharacterTable` | model, appearance and scale of the 22 playable characters |
| `D_800AB940` | `gMenuCharacterPositions` | places of the four characters on the join screen |
| `D_800AB62C` | `gTeamColors` | red, green and blue of each team colour |
| `D_800AB804` | `gSubChapterCounts` | scenes in each of the nine chapters |
| `D_8008FE9C` | `gMenuPageRuleCounts` | rule sets on each page of the match menu |
| `D_8008FEA4` | `gMatchCharacterMasks` | characters that a rule set without teams allows |
| `D_8008FEC4` | `gMatchDefaultCharacters` | first character of each player for these rule sets |
| `D_800E0B90` | `gMenuCharacterChoices` | character that each joined player chose |
| `D_800E0B8C` | `gMenuCharactersShown` | the rule set lets the players choose characters |
| `D_800E0BA0` | `gMenuCharacters` | actors on the join screen |
| `D_800E0BB0` | `gTeamCount` | teams of the match |
| `D_800E0BB1` | `gTeamSize` | players of the largest team |
| `D_800E0BC8` | `gTeamColorIndices` | colour of each team, an index into gTeamColors |
| `D_800E0BB8` | `gPlayerLastAttackers` | player who hit this one last, with 0x80 while it is new |
| `D_800E0AA0` | `gTeamScoresShown` | team scores that the results show |
| `D_800E0AA8` | `gTeamsWithPlayersMask` | bit for each team that has a player who is not a bot |
| `D_800E0AA9` | `gNextPlaceOut` | place that the next one without lives gets |
| `D_800E0AAA` | `gMatchWinner` | team that reached the score, -1 for none |
| `D_800E0AB0` | `gMatchPlacesOut` | place of those who ran out of lives, -1 while in play |
| `D_800E0AC0` | `gMatchPlaces` | place of each player or team, from 1 |
| `D_800E0AD0` | `gPlayerDeaths` | deaths of each player in the match |
| `D_800E0C10` | `gRaceBestTimes` | best lap of each player, -1 for none |
| `D_800E0C18` | `gRaceTotalTimes` | time of each player over the whole race, -1 for none |
| `D_800E0C20` | `gMatchOver` | result of match_update_ranking, kept once it is set |
| `D_800E0A86` | `gGameEndArgument` | argument of game_end; 0 leads to the results of a race |
| `D_800E0B88` | `gChapterTexts` | names of the scenes for the chapter menu |
| `D_800E0BD3` | `gMenuTextKind` | menu text that is loaded, 0 for none |
| `D_800E0BD4` | `gMenuTextData` | the loaded menu text |
| `D_8008FDD8` | `gChapterTextData` | the loaded text of the scene names |
| `D_800BEAAB` | `gLanguage` | language of the text and speech files, option 10 |
| `D_800BE3E4` | `gStoryScore` | score of the story that a save keeps and a level gives back to the player |
| `D_800BE3E8` | `gPlaySeconds` | seconds played, saved with the slot |
| `D_800E0A99` | `gPlayTicks` | ticks of the running second |
| `D_800BE3DC` | `gSaveMostTasks` | largest number of done tasks in a save slot; its task bits stay loaded for the chapter menu |
| `D_80082BC0` | `gSaveScanning` | the title menu reads all copies to fill gSaveSlots |
| `D_800BE3D8` | `gSaveCopySlots` | slot that each of the four copies in the EEPROM belongs to |
| `D_800BE3F0` | `gCutsceneCounts` | bits of each level in gCutscenesWatched that a save stores |
| `D_800BE2F0` | `gMatchSettingsBlock` | block of the match settings as the EEPROM stores it |
| `D_80082BBC` | `gMatchSettings` | the ten settings records in that block |
| `D_800D2E43` | `gSavePending` | something worth a save happened |
| `D_800D2E44` | `gSavingDisabled` | a script holds saves back |
| `D_800D2F58` | `gTasksChanged` | a task was marked as done or not done |
| `D_800D2120` | `gRespawnMaskFirstTeam` | respawn points that team 0 may use |
| `D_800D2124` | `gRespawnMaskOtherTeams` | respawn points that the other teams may use |
| `D_800D2128` | `gRespawnPointCount` | entries of gRespawnPoints |
| `D_800D18A8` | `gRespawnAfterDeath` | the level starts or goes on after a death |
| `D_80087264` | `gStartingScore` | score at the start of a match |
| `D_80087268` | `gMatchScoreTarget` | option 4: score that a team needs, drawn as a row of icons |
| `D_8008726C` | `gStartingHealth` | health at the start and after a death |
| `D_800BE930` | `gPlayerPadPressed` | buttons of each player that went down in this frame |
| `D_800BE708` | `gPlayerPadHeld` | buttons of each player at the last reading; gPlayerPadPressed comes from the comparison with it |
| `D_800BE700` | `gControllerHeld` | buttons of each controller at the last reading; gControllerPressed comes from the comparison with it |
| `D_800BE720` | `gPadExtraButtons` | buttons added to the next reading of a controller |
| `D_800BE938` | `gRumbleProbe` | rumble_update looks for rumble paks in this frame |
| `D_800BE93C` | `gRumbleActive` | the motor of a controller shall run |
| `D_800BE940` | `gRumblePreviousActive` | gRumbleActive in the frame before |
| `D_800BE944` | `gRumbleConnected` | the controller has a rumble pak |
| `D_800BE948` | `gRumbleMotorOn` | the motor runs |
| `D_800BE950` | `gRumbleTimer` | position in the on and off period |
| `D_800BE960` | `gRumbleOnTime` | part of the period with the motor on |
| `D_800BE970` | `gRumbleOffTime` | part of the period with the motor off |
| `D_800BE980` | `gRumblePeriod` | sum of both parts |
| `D_800BE760` | `gRumblePaks` | one pak record for each controller |
| `D_800E0A00` | `gRumbleStopRequested` | rumble_update stops all motors |
| `D_800BEAC3` | `gPauseStarted` | the pause began in this frame; stops all motors |
| `D_800BEAC2` | `gPauseEndFrames` | 2 during a pause, then counts down the first frames after it |
| `func_1501C0F0` | `rumble_start` | starts the motor of a player with on and off times |
| `func_1501C010` | `rumble_start_level` | the same from a strength of 0 to 8 |
| `func_1501C17C` | `rumble_stop` | stops the motor of a player |
| `func_151D87E0` | `rumble_views_connected` | tells whether a player of the view mask has a rumble pak |
| `func_151D8868` | `rumble_effect_create` | makes the effect that drives the rumble of its views |
| `func_151D8DE8` | `rumble_effect_destroy_all` | stops all motors and destroys the rumble effects |
| `func_151D8DB4` | `rumble_effect_send_event` | sends one event to the rumble effects |
| `func_151DD8C0` | `demo_read_input` | replaces controller 0 by the recorded input of a demo |
| `D_800E0BD1` | `gDemoEntrance` | entrance of the level for a demo |
| `D_800E0A70` | `gDemoInput` | the recorded input: stick, ticks and buttons of 500 frames |
| `D_800E0A74` | `gDemoFrame` | frame of the record that plays |
| `D_800E0BD2` | `gDemoTicksLeft` | ticks that the next frame lasts longer than this one |
| `D_800BE918` | `gPlayerPadState` | stick and buttons of each player after the dead zone |

## HUD, health display and drawing helpers

| Was | Name | Why |
| --- | --- | --- |
| `func_151E8620` | `hud_draw_screen` | calls the entry of gHudDrawCallbacks for gMenuScreen |
| `D_8008FFC0` | `gHudDrawCallbacks` | first draw function of each menu screen; the game's own display is entry 0 |
| `func_151E86E4` | `hud_draw_texture_rect` | one texture rectangle, scaled by gHudScaleX and gHudScaleY |
| `func_151E89A0` | `hud_draw_match` | scores, icons and carriers of a match with teams |
| `func_151E966C` | `hud_draw_score_icons` | a row of gMatchScoreTarget icons for each team, bright up to its score |
| `func_151E9D18` | `hud_draw_team_scores` | icon and number of the two teams |
| `func_151EA15C` | `hud_draw_result_table` | place, hits, kills and deaths of each player |
| `func_151EB930` | `menu_draw_results` | draws the result table of screen 6 |
| `func_151EB96C` | `menu_draw_credits` | queues the lines of the credits block and fades them |
| `func_151EC178` | `menu_draw_title_intro` | draws the text of screen 1 after 1,500 ticks |
| `func_151EC1F0` | `menu_draw_demo` | draws the logo over a running demo and fades out before its end |
| `func_151DE8E8` | `menu_update_demo` | entry of screen 2, a demo; does nothing |
| `func_151EC3E8` | `menu_draw_title` | draws screen 3: match menu, cheat entry or page picture |
| `func_151ED09C` | `menu_draw_end_picture` | draws the picture of screen 4 with its glow |
| `func_151E4E64` | `menu_update_end_picture` | update of screen 4 after a finished story game; a button or 1,200 ticks lead back to the title |
| `func_151ED1E0` | `menu_draw_fade` | covers the screen with gMenuFade |
| `func_151EE184` | `ui_text_entry_update_and_draw` | the reviewed role of the function: cheat entry with 30 key models |
| `func_151EEBE8` | `menu_draw_save_slot` | picture of the level where the save slot stands |
| `func_151ED29C` | `image_set_tile` | tile commands of a picture that is made of blocks |
| `func_151ED430` | `image_draw_blocks` | draws a picture of several texture blocks with a scale |
| `func_151ED90C` | `ui_model_create` | loads a model with its animation for the display and copies its commands |
| `func_151EDBDC` | `ui_model_draw` | draws such a model at a place of the screen |
| `D_80090028` | `gHudDrawSetup` | display list that every HUD picture starts with |
| `D_80090060` | `gHudImage` | picture record that the menus fill before image_draw_blocks |
| `D_80090058` | `gPauseScoreModel` | model beside the score of the pause menu |
| `D_8009005C` | `gPauseLivesModel` | model beside the lives of the pause menu |
| `D_8009006C` | `gHudDigitColumns` | column of each digit in the HUD picture |
| `D_80090070` | `gHudDigitRows` | row of each group of four digits in the HUD picture |
| `D_800900BC` | `gTitlePageImages` | picture of each page of the title menu |
| `D_800900D8` | `gMatchPageImages` | picture of each page of the match menu |
| `D_800900FC` | `gMatchRuleImages` | pictures of the five rule sets that turn like a wheel |
| `D_80090138` | `gTextEntryKeys` | key models of the cheat entry |
| `D_8009013C` | `gSaveSlotImage` | picture record of menu_draw_save_slot |
| `D_800E0C85` | `gSaveSlotImageLevel` | level number, plus 1, whose picture gSaveSlotImage has |
| `D_800E0C7C` | `gTextEntry` | typed text of the cheat entry, the text before it and the key records |
| `D_800E0C80` | `gTextEntryColumn` | column of the selected key |
| `D_800E0C81` | `gTextEntryRow` | row of the selected key |
| `D_800E0C82` | `gTextEntryKeyDepth` | how far the selected key is pressed in |
| `D_800E0C83` | `gTextEntryLength` | letters typed |
| `D_800E0C84` | `gTextEntryRepeats` | how often the same wrong text was entered in a row |
| `D_8008FEF8` | `gCheatEntryOpen` | the options page shows the cheat entry |
| `D_800E0C88` | `gMenuJoinFades` | opacity of each player's sign on the join screen |
| `D_800E0BCC` | `gCarrierMask` | bit for each player who carries something or stands in a special state; the radar blinks for them |
| `D_800E0C38` | `gHudProjection` | projection matrix of the HUD models |
| `D_800E0C30` | `gHudModelAlpha` | opacity of the HUD models |
| `D_800ABA90` | `gTeamHudColors` | colour of each team in the HUD |
| `D_8008FE1C` | `gHudScaleX` | horizontal scale of the HUD |
| `D_8008FE20` | `gHudScaleY` | vertical scale of the HUD |
| `D_800BE9AC` | `gDisplayTicks` | ticks since the start; displays take their blink and pulse from it |
| `func_1508F060` | `air_bubbles_reset` | makes the six bubbles of the air display free |
| `func_1508F0A4` | `hud_update` | updates health, bubbles and air gauge |
| `func_1508F0D4` | `hud_update_health` | moves the health display in and out and its pieces towards the player's health |
| `func_1508F7BC` | `hud_drop_health_piece` | takes one piece off the display and lets it fall |
| `func_1508F9C4` | `hud_add_health_piece` | adds one piece, which grows from 0 |
| `func_1508F9F4` | `air_bubbles_update` | starts, moves and bursts the bubbles |
| `func_1509093C` | `air_gauge_update` | shape, colour and turn of the gauge from the time under water |
| `func_150911F4` | `air_gauge_draw` | draws the gauge |
| `func_15090630` | `air_bubbles_draw` | draws the bubbles |
| `func_150900F0` | `hud_draw_health` | draws the health pieces; the pause menu calls it with 1 |
| `func_1508FD38` | `hud_draw_in_play` | draws health, air, radar and timer, or the match display |
| `func_150918EC` | `hud_draw_match_players` | lives, weapon, health, scores, laps and map of each view in a match |
| `func_15091534` | `hud_load_icons` | loads the picture with the HUD icons |
| `func_150916B4` | `hud_queue_time` | queues a time in ticks as minutes, seconds and hundredths |
| `D_80087390` | `gMatchHudDrawSetup` | display list that hud_draw_match_players starts with |
| `D_800873C4` | `gLivesDigitColumns` | column of each digit for the number of lives |
| `D_800873C8` | `gLivesDigitRows` | row of each group of four digits for the number of lives |
| `D_800873B4` | `gWeaponIconRows` | texture row of each group of three weapon icons |
| `D_800873BC` | `gWeaponIconHeights` | height of each group of three weapon icons |
| `D_800D2456` | `gHealthPiecesShown` | pieces that the health display has now |
| `D_800D2457` | `gHealthPiecesTarget` | pieces that it shall have |
| `D_800D2410` | `gHealthPieceScales` | size of each piece; a new one grows from 0 to 1 |
| `D_800D2428` | `gHealthDisplayPosition` | place of the health display |
| `D_800D2438` | `gHealthDisplayAngle` | angles by which the display shakes when a piece falls |
| `D_800D2890` | `gHealthDisplaySpin` | speed of these angles |
| `D_800D2444` | `gHealthDisplayTicks` | ticks that the display stays |
| `D_800D245C` | `gFallingHealthPieces` | list of the falling pieces |
| `D_800D2588` | `gHealthPieceModel` | display list of a piece |
| `D_800D2590` | `gHealthPieceMatrices` | matrices of the pieces for both frames |
| `D_8009DC90` | `gHealthPieceOffsets` | place of each piece in the display |
| `D_8009DCB4` | `gHealthDisplayPositions` | hidden and shown place of the display |
| `D_800D2460` | `gAirBubbles` | the six bubbles |
| `D_800D24C0` | `gAirBubbleTicks` | ticks until the next bubble can start |
| `D_800D23D0` | `gHudPerspective` | perspective matrix of the health and air displays |
| `D_800D2454` | `gHudPerspectiveNorm` | its normalisation |
| `D_800D2458` | `gTimerDisplayEnabled` | the timer shows |
| `D_800D2448` | `gTimerDisplayModel` | display list of the timer |
| `D_800D244C` | `gTimerDisplayMatrices` | its matrices for both frames |
| `D_8008CD00` | `gStoryRadarEnabled` | the radar shows in the story; the sight effect sets it |
| `func_1518C900` | `shared_model_load` | returns a model's display list and counts its users |
| `func_1518CA04` | `shared_model_release` | counts a user off and frees the model after the last |
| `D_800DF7D0` | `gSharedModelUsers` | users of each of the 483 models |
| `D_800DF9B8` | `gSharedModelTextures` | texture list of each shared model |
| `D_800E0148` | `gSharedModels` | the loaded shared models |
| `func_15012F90` | `shared_model_reset` | sets all user counts to 0 |
| `func_15094F40` | `sprite_draw_begin` | display list setup before texture_source_load and the sprite rectangles |
| `func_15096934` | `sprite_draw_end` | display list setup after them |
| `func_15095A48` | `sprite_draw` | sprite_draw_scaled with the usual scale 4,096 and no offsets |
| `func_15095A90` | `sprite_draw_scaled` | computes a sprite's screen rectangle for a scale and draws it when it is visible |
| `func_15017640` | `hud_reset` | start state of health display, bubbles, timer and air gauge |
| `func_15043E68` | `matrix_rotate_translate_fixed` | rotation and translation as a fixed-point matrix |
| `func_15043EC8` | `matrix_scale_translate` | scales the rows of a matrix and sets its translation |
| `func_15043FF0` | `matrix_fixed_get_translation` | translation of a fixed-point matrix as floats |

## Sound, music and sequences

| Was | Name | Why |
| --- | --- | --- |
| `func_8000FA64` | `sound_start_dynamic` | adds a sound with a place in the level to gSoundDynamicSounds and starts it |
| `func_8000FC18` | `sound_stop_dynamic_at` | stops the dynamic sounds with this sample, place and distance |
| `func_8000FDF4` | `sound_stop_dynamic_handle` | stops the dynamic sound that has this handle |
| `func_8000FE88` | `sound_stop_dynamic_record` | stops one entry of the list |
| `func_8000FEF0` | `sound_find_dynamic_handle` | index of the entry with this handle, owner and key, -1 for none |
| `func_8000FF90` | `sound_find_dynamic` | index of the entry with this callback, owner and key, -1 for none |
| `func_8001001C` | `sound_set_dynamic_volume_and_pitch` | sets both for the entries with this callback, owner and key |
| `func_800100E0` | `sound_change_dynamic_owner` | gives such entries another callback, owner and key |
| `func_8000F3D0` | `sound_is_playing` | tells whether the sound of a handle still plays |
| `func_8000F85C` | `sound_set_parameter` | sends one parameter (volume, pan, pitch) to the sound of a handle |
| `func_80010154` | `sound_play_at_actor_channel2` | like sound_play_at_actor, on the actor's second channel (key 0x10000, handle8E) |
| `func_800109D0` | `sound_stop_actor_channel2` | stops the sound on the second channel |
| `func_800107F8` | `sound_actor_channel2_is_playing` | tells whether the second channel plays |
| `func_8001091C` | `sound_set_actor_channel2_volume` | volume of the sound on the second channel |
| `func_80010A3C` | `sound_stop_actor` | stops the sound that sound_play_at_actor started |
| `func_80010894` | `sound_actor_is_playing` | tells whether that sound still plays |
| `func_80010630` | `sound_play_at_actor_overlap` | plays at the actor without stopping its other sounds |
| `func_80010558` | `sound_play_at_actor_delayed` | sound_play_at_actor after a number of ticks |
| `func_80011E94` | `sound_set_paused` | sets the request that sound_update_listeners turns into silence; the pause calls it beside music_set_paused |
| `func_8000E7A0` | `music_post_cue` | leaves a cue that the music update of the level reads |
| `func_8000E770` | `music_get_cue` | returns the cue that was left |
| `func_80008180` | `audio_init` | sets up the audio heap, driver, banks, sequence players and sound player |
| `func_800084D8` | `sequence_play` | starts a sequence player that is stopped |
| `func_8000853C` | `sequence_get_state` | state of a sequence player |
| `func_80008660` | `sequence_fade_channel` | moves the volume of one channel in a number of ticks |
| `func_80008790` | `sequence_fade_channels` | the same for each channel of a mask |
| `func_80008744` | `sequence_set_channel_pan` | pan of one channel, 0x40 in the middle |
| `func_80008824` | `sequence_set_channel_volume` | volume of one channel |
| `func_8000886C` | `sequence_set_channels_volume` | the same for each channel of a mask |
| `func_80008CE8` | `sequence_load` | stops the player, reads another sequence from the ROM and gives it to the player |
| `func_80008C04` | `sequence_find_markers` | fills gSequenceMarkers of a player |
| `func_80008EE0` | `sequence_set_volume` | volume of a sequence player |
| `func_80008F24` | `sequence_stop` | stops a sequence player |
| `func_80003ACC` | `framebuffer_fill` | fills both frame buffers with one colour |
| `D_80042760` | `gSoundDynamicCount` | entries of gSoundDynamicSounds |
| `D_80041F60` | `gSoundPaused` | the sounds are silent |
| `D_80041F61` | `gSoundPauseRequested` | what sound_set_paused asks for |
| `D_80041F54` | `gSoundVolume` | volumes of both sound groups, moved to gSoundVolumeTarget |
| `D_80041FDC` | `gSoundVolumeTarget` | volumes that they move to |
| `D_80041F58` | `gSoundVolumeRate` | part of the difference for each frame |
| `D_80041F04` | `gMusicCueFlags` | bits of the cue that music_post_cue left |
| `D_80041F08` | `gMusicCueValue` | value of the cue |
| `D_80041F0C` | `gMusicCueDetail` | second value of the cue: volume and pan, or a count |

## Rumble pak functions of the SDK

These match `src/io/motor.c` of the SDK in what they do, and carry its names.
Conker's versions are older than the file in `lib/ultralib`: they do not test
`__osMotorinitialized`, and `osMotorInit` only looks for a pak that answers
0x80 and sits in an object of its own.

| Was | Name | Why |
| --- | --- | --- |
| `func_800057E0` | `osMotorInit` | src/io/motor.c, an early form that only tests for 0x80 |
| `func_80005570` | `osMotorStop` | src/io/motor.c |
| `func_800056A0` | `osMotorStart` | src/io/motor.c |
| `D_8003BD30` | `_MotorStartData` | src/io/motor.c |
| `D_8003BC30` | `_MotorStopData` | src/io/motor.c |
| `D_8003BE50` | `_motorstartbuf` | src/io/motor.c |
| `D_8003BE30` | `_motorstopbuf` | src/io/motor.c |

## Level loading and reset

| Was | Name | Why |
| --- | --- | --- |
| `func_15007B3C` | `level_load` | frees the last level and loads and initialises gNextLevel |
| `func_15007A70` | `game_start_at_level` | new player state, tasks and cutscene state for a start at a level |
| `func_15008230` | `cutscene_clear_pending` | clears gPendingCutscene and the skip state |
| `func_150082CC` | `cutscene_start_pending` | starts the cutscene in gPendingCutscene |
| `func_15008248` | `cutscene_init_level` | frees both cutscenes and clears their shared state |
| `func_1501D044` | `cutscene_reset_slot` | start values of one cutscene slot |
| `func_150162B0` | `actors_reset` | clears gActors and the state that actor models share |
| `func_15016690` | `respawn_load_points` | loads gRespawnPoints of a level, or makes one from the first spawn record |
| `func_15017300` | `player_state_init` | appearance, health, lives and score of the players at the start |
| `func_150175E0` | `player_reset_health_display` | 3 pieces before the first task is done, 6 after |
| `func_150177F8` | `tasks_init` | initializes [two task bytes](level_and_title_resets_names.md#task-initialization-and-level-loads) and clears the event scripts. `task_reset_all` clears the task bits separately. |
| `func_15017868` | `task_start_level_scripts` | starts the task scripts of the level |
| `func_15172C50` | `level_reset_entrances` | entrance of player 0, and 0 for the others |
| `func_15008870` | `effect_lists_reset` | empties the effect lists of a group |
| `func_15008A60` | `fades_reset` | clears fades, wipes and screen flashes |
| `func_150091D0` | `lights_reset` | empties the light lists and sets the default colours |
| `func_1500C2A0` | `model_resources_reset` | sets the users of each model resource to 0 and empties the list |
| `func_1500E470` | `effects_init_level` | initialises the effect systems for a level |
| `func_1500E738` | `effects_set_detail` | effect detail from the number of views and players |
| `func_15013000` | `zones_run_init` | calls the init function of each zone kind |
| `func_150163D0` | `zones_load_pillars` | loads the pillar sets of a level |
| `func_15005290` | `cameras_init_level` | allocates the cameras and view matrices and places them |
| `func_1501A220` | `views_init` | allocates gViews for the number of views |
| `func_15004FE0` | `target_points_load` | loads gTargetPoints of a level |
| `func_151732E0` | `fog_init_level` | copies the fog of the scene header into gFogPresets and selects a preset |
| `func_15012FE0` | `motion_trail_reset` | turns the motion trail off |
| `func_15012370` | `effects_init_projection` | orthographic matrix of each view for the effects |
| `func_1500BEC0` | `ground_sprites_create` | places ground sprites on the triangles that ask for them |
| `func_15089BB0` | `bots_reset` | forgets gBotTable |
| `func_1501BB20` | `controllers_schedule_read` | timer that sends the controller message to the scheduler |
| `D_800BE9ED` | `gLoadScreenWhite` | the level loads behind a white picture |
| `D_800E0B99` | `gWipeOpenOnLoad` | the wipe opens when the level is loaded |
| `D_800DDE38` | `gWipeOpenControl` | 1, from a script, keeps the wipe closed after the load; 2, from a respawn, opens it |
| `D_800D18B0` | `gZoneSets` | pillar sets of the level's zones |
| `D_800DCA20` | `gEffectViewShift` | halvings of effect counts for the number of views |
| `D_800DCA24` | `gEffectViewScale` | the same as a factor |
| `D_800DCA28` | `gEffectPlayerShift` | halvings of effect counts for the number of players |
| `D_800DCA2C` | `gEffectPlayerScale` | the same as a factor |
| `D_800DCDC4` | `gWeightedZones` | zones that effects pick at random by their area |
| `D_800DCD90` | `gWeightedZoneArea` | area of all these zones |
| `D_8008CC70` | `gFogPresets` | fog colours and distances; entry 0 is the level's own |
| `D_800DC460` | `gModelResourcesHead` | first loaded model resource |
| `D_800DC464` | `gModelResourcesTail` | last loaded model resource |
| `D_800DC63C` | `gModelEffectCount` | model effects in use, at most 301 |
| `D_800B0E58` | `gFlatAssetData` | unpacked data of each flat asset, -1 before the load and 0x80000000 for an empty one |
| `D_800B0E00` | `gLevelDisplayLists` | the four display lists of the level model |

## Effects, collision, hits and display lists

| Was | Name | Why |
| --- | --- | --- |
| `func_15149318` | `timed_effect_release_slots` | marks the resources of the slots at 0x14 for release |
| `func_1514933C` | `timed_effect_free_later` | releases the slots and calls effect_free_later |
| `func_15149368` | `timed_effect_free` | releases the slots and calls effect_free |
| `func_15149394` | `timed_effect_call_free_later` | calls the entry of gTimedEffectFreeLaterCallbacks for the callback set |
| `func_151493E4` | `timed_effect_call_free` | calls the entry of gTimedEffectFreeCallbacks for the callback set |
| `func_15149434` | `timed_effect_call_event` | calls the entry of gTimedEffectEventCallbacks, if there is one |
| `func_15149490` | `timed_effect_call_draw` | calls the draw function that the effect selects |
| `func_151494E0` | `timed_effect_send_event` | sends one event to the timed effects |
| `D_8008A4C0` | `gTimedEffectExpiredCallbacks` | functions for the end of the timer |
| `D_8008A4E8` | `gTimedEffectTickCallbacks` | functions for each update |
| `D_8008A670` | `gTimedEffectDrawCallbacks` | draw functions |
| `D_8008A688` | `gTimedEffectFreeLaterCallbacks` | functions that free the effect later, one for each callback set |
| `D_8008A7B0` | `gTimedEffectFreeCallbacks` | functions that free it now, one for each callback set |
| `D_8008A8D8` | `gTimedEffectEventCallbacks` | event functions, one for each callback set |
| `D_800A5770` | `gTimedEffectTypes` | the two effect types of timed effects |
| `func_15169850` | `effect_follow_owner_event` | destroys the effect when its owner goes, or takes the new owner after a swap |
| `func_15132A4C` | `model_effect_create` | model_effect_create_with_params without extra parameters |
| `func_1513264C` | `model_effect_create_with_params` | creates a model effect and loads its model at the first use |
| `func_151617C4` | `light_effect_free_later` | calls effect_free_later for a light effect |
| `func_151617E4` | `light_effect_free` | calls effect_free for a light effect |
| `func_151616D0` | `light_effect_send_event` | sends one event to the light effects |
| `func_15160A58` | `light_effect_create_at_joint` | light that follows a joint of an actor |
| `func_1513CA48` | `beam_effect_release_slots` | marks the resources of the slots at 0x100 for release |
| `func_1513CA6C` | `beam_effect_free_later` | releases slots and lights and calls effect_free_later |
| `func_1513CAA0` | `beam_effect_free` | releases slots and lights and calls effect_free |
| `func_1513CAD4` | `beam_effect_release_lights` | marks the light lists of each view for release |
| `func_151478D0` | `trail_effect_release_slots` | marks the resources of the slots at 0x84 for release |
| `func_151478F4` | `trail_effect_free_later` | releases slots and lights and calls effect_free_later |
| `func_15147928` | `trail_effect_free` | releases slots and lights and calls effect_free |
| `func_1514795C` | `trail_effect_release_lights` | marks the light lists of each view for release |
| `func_151D5E30` | `effect_release_slots` | marks the up to four resources of a slot record for release |
| `func_1518E3C4` | `joint_emitter_create` | creates a JointEmitterEffect from its spawn record |
| `func_1507BB28` | `actor_find_script_command` | command list for a script key, from the actor's model or the common table |
| `func_1504715C` | `collision_get_actor_ground` | writes the ground triangle that an actor stands on as a hit |
| `func_15046C80` | `collision_find_ground` | tests the known triangle first and then searches |
| `func_1504697C` | `collision_search_ground` | higher ground of the level and the placed objects |
| `func_15047004` | `collision_test_known_triangle` | tests the triangle that a hit record already holds |
| `func_1505D024` | `actor_take_hit` | checks health, immunity and stun of an actor and applies a move to it |
| `func_151254F4` | `camera_enter_aim` | camera state for the first person view of an actor |
| `func_15124AB4` | `camera_update_direction` | direction vector from yaw and pitch |
| `func_1510CE60` | `display_list_load_textures` | replaces the texture numbers in a display list by loaded data and lists them |
| `func_1510D630` | `display_list_release_textures` | counts the textures of such a list down and frees it |
| `func_1510D694` | `flat_asset_release` | counts a user of a flat asset off |
| `func_15168E54` | `display_list_relocate` | adds the load address to the vertex and matrix pointers of a display list |
| `func_15168E34` | `display_list_relocate_pointer` | adds it to one pointer without a segment |

## Checked in the running game

The recompiled game played 15 scripted cases without a window: the seven local
matches, five story parts, the pause menu, the title menus and an idle title
screen. It logged the renamed globals after every frame and every call with its
caller. 171 of the 212 functions ran. Frame numbers count from the
start of a case.

| Names | What happened |
| --- | --- |
| `level_load`, `game_start_at_level` | at a start from the menu both run; at the respawn in Count Batula (11356) and at the load of a match's intro (2617) only `level_load` runs |
| `actors_reset`, `lights_reset`, `fades_reset`, `effects_init_level`, `cameras_init_level`, `views_init` and the other level functions | exactly once for each `level_load`, called by it |
| `gHealthPiecesTarget`, `gHealthPiecesShown`, `hud_drop_health_piece` | Count Batula: a hit at 5249 lowers the target from 6 to 5, the display follows at 5257 when a piece falls |
| `hud_add_health_piece`, `gHealthDisplayTicks` | after the respawn six pieces are added at 11365; the display counts down from 240 by 2 a frame after a hit |
| `respawn_play_cutscene`, `gWipeOpenControl` | the death there loads the level at 11356; the function runs in that frame and the control becomes 2 |
| `gPauseCooldown`, `gHudFade`, `sound_set_paused` | START at 1260 sets the cooldown to 10, which counts down each frame; the HUD fades by 32 a frame from 1268; the sound function runs at each pause and end |
| `match_start_intro`, `match_start` | a match with an intro calls the first at 2617 and the second at 2867; a deathmatch or race only the second, at 2617 |
| `gMatchFreeForAll`, `gPlayersAlive`, `gMatchSlotCount`, `gMatchScoreTarget` | race: 2 players at the start and 1 from 3507; heist: 2 players, 4 slots, target 3 |
| `gCarrierMask` | heist: from 3451 the bit of the third player is on for ten frames and off for six, which is the blink in the code |
| `gEffectPlayerScale`, `gEffectPlayerShift` | 1 and 0 for one player, 0.5 and 1 in the race of two, 0.25 and 2 in the heist of four |
| `gModelEffectCount` | race: up by 11 at 2950, 2954, 3175, 3313 and 3420, then down one by one to 0 |
| `game_end`, `game_quit_to_title`, `menu_update_results`, `hud_draw_result_table` | race: the end at 3546, the title request at 3562, then the result table each frame |
| `player_respawn`, `rumble_effect_create`, `match_record_hit` | race: four respawns and ten rumbles between 2949 and 3419; heist: seven hits, six with a delayed sound at the actor |
| `gOptionCursor`, `gTitleLoadStep`, `menu_update_save_slot` | the cursor moves 8, 10, 12, 10 with the stick; the title steps through 1 to 5 in frames 13 to 17; the save slot screen runs only while it is open |
| `camera_enter_aim` | runs once, at 2094, near the end of the Barry fight |

These 41 functions never ran in the cases, so their names rest on the code
alone: `actor_take_hit`, `air_bubbles_reset`, `audio_init`, `beam_effect_free`, `demo_read_input`, `light_effect_free`, `match_options_store`, `match_settings_request_save`, `match_settings_save`, `match_show_results`, `menu_draw_credits`, `menu_draw_demo`, `menu_draw_end_picture`, `menu_draw_results`, `menu_init`, `menu_return_to_title`, `menu_show_game_over`, `menu_state_reset`, `menu_update_credits`, `menu_update_credits_end`, `menu_update_demo`, `menu_update_end_picture`, `menu_update_match_options`, `menu_update_pulse`, `music_get_cue`, `options_reset`, `osMotorInit`, `osMotorStart`, `osMotorStop`, `rumble_start`, `rumble_start_level`, `save_erase_slot`, `save_request_erase`, `sound_change_dynamic_owner`, `sound_set_actor_channel2_volume`, `sound_set_dynamic_volume_and_pitch`, `sound_stop_dynamic_handle`, `timed_effect_call_free`, `timed_effect_free`, `trail_effect_free`, `ui_text_entry_update_and_draw`.
