# Bot target selection and fire timing

[Names and their evidence](README.md)

These US names await review.

The [match commands](../../../src/game/events/event_match_and_spring.c) call the
[bot and item updates](../../../src/game/levels/path_racing_and_bots.c). See
[BotTable](../../../include/types.h) for the per-player arrays.

## Target choice

The current player at 0x04 selects the team from 0xE64.
The count at 0x10 bounds the player loops. At 0x14, the
active mask gates the regular update and the sight query.
The separate seenInactiveMask also admits one last update
for an inactive player.

Both bot_choose_target and the team assignment write the
cost and player index at 0x45C and 0x49C. The latter gives
modes 2 and 3 first choice. It looks for each teammate in
the candidate enemy's row, skipping enemies without health.
The existing targetActors array is separate.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15089F9C` | `bot_choose_visible_player` | Query 6 scores active players in the upper half of the sight mask by horizontal range. Skips group 3 and returns the best index or -1. |
| `func_1508BF14` | `bot_assign_team_targets` | Command 7 scans enemy ranking rows for the current player's team. Each prior assignment doubles that enemy's cost for the next team member. |
| `D_800872B0` | `gBotPlayerCostScales` | Five values indexed by skill. Table setup copies one to playerCostScale. |
| `D_800872F8` | `gBotAimRates` | Table setup seeds aimRate with the selected value. A change in aiming state restores the same rate. |

## Firing and items

The aim tick array at 0x21C counts gFrameTicks. The firing
timer at 0x29C crosses zero after the first delay and can
restart when it exceeds the interval limit. The two clocks
also have different reset paths. Check bot_table_update,
bot_aim_at_target and bot_update_fire together.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800872C4` | `gBotNodeAimThresholds` | When the aim tick count reaches this value, the caller requests node coordinates. A value of -1 disables the request and two related sight checks. |
| `D_800872D0` | `gBotFireIntervalLimits` | The update restarts the interval when fireTimers exceeds the skill entry. |
| `D_800872D8` | `gBotFireHoldLimits` | In mode 1 the aim helper releases button 0x2000 above the selected timer limit. |
| `D_800872E0` | `gBotFirstShotDelays` | With no target and table ID other than 0xB8, the update sets the firing timer to the negative of this delay. |
| `D_80087340` | `sMatchItemAttachmentCursor` | The item update checks the attachments of the player at this index, then advances by one and wraps at player count. |

## Script input

The [dispatcher](../../../src/game/events/task_scripts.c) uses
descriptor bits 12 through 15 minus one. The [table](../../../src/game/data/game_data_80088420.c)
maps 2 to [event_command_actor](../../../src/game/events/event_actor.c).
This handler resolves a spawn index before interpreting the
command. Check extension offsets 0x8C and 0x8F against
ActorExtension. See the [three-parameter call](../../../src/game/players/player_death_and_respawn.c)
before race placement.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC40F` | `gActorFirstSpawnIndex` | Alias of gActors[0].spawnIndex at 0x13F. The wrappers add one actor stride per player and pass the byte as the descriptor index. |
| `func_1508EBF8` | `player_set_script_key_command` | Actor command 0x14 sets the script key and looks up the command pointer. The bot requests key 4. |
| `func_1508EC5C` | `player_set_pressed_buttons_command` | Actor command 0x61 writes the pressed button mask. The bot requests 0x8000. |
| `func_1507D158` | `player_run_script_command_three` | Like player_run_script_command with three parameters after the command. Race placement passes 0x78 and three zeroes. |
