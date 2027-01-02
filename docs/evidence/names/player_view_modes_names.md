# Match slots and player view modes

[Names and their evidence](README.md)

These US names await review.

[Match setup](../../../src/game/ui/menu_and_match_flow.c) counts occupied slots, prepares the player mask and requests change 6. [level_request_change](../../../src/game/levels/level_change_request.c) saves both values. The [entry point](../../../src/game/entrypoint.c) also initializes them to mode zero and mask one.

## View mode lookup and the active player mask

[game_start_at_level](../../../src/game/levels/level_start.c) passes the mode and mask to [player_state_init](../../../src/game/players/player_and_scene_setup.c). The first word of PlayerState then selects the view count through gViewCountsByPlayerState. The mode is an index. For example, modes 1 and 2 both select two views. The mask selects up to sixteen players and is stored at offset 0x208.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FF38` | `gMatchViewModes` | The four bytes 0, 2, 3 and 4 select one through four views for the corresponding number of occupied slots. |
| `D_8008FF37` | `gMatchViewModesOneBased` | match_start indexes this address one byte earlier by a count starting at 1. The first read is at gMatchViewModes. |
| `D_800BEA04` | `gNextViewMode` | Level changes 4 and 6 store the fourth parameter. The game loop reads its low halfword into the first parameter of game_start_at_level. |
| `D_800BEA00` | `gNextPlayerMask` | The next argument follows the same path into player_state_init and selects the records to initialize. |
