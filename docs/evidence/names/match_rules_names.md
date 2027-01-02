# Match rules and cutscene selection

[Names and their evidence](README.md)

These US names await review.

The thirteen rules in [the menu source](../../../src/game/ui/menu_and_match_flow.c) each occupy ten bytes. The first halfword supplies a HUD label and the second the level passed to level_request_change. The signed settings index selects saved settings, option masks and match flags. The appearance byte initializes player appearances before team overrides.

## Teams and character selection

Nonnegative team values index the five team modes. A negative value selects free-for-all and gives menu_update_bots its limit row selector. The final byte in MatchRule remains unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FEE4` | `gBotLimitRows` | A negative team mode selects the character limit row by its negated index minus one. Joined players select a column. |
| `D_8008FF34` | `gTeamLabelOffsets` | The team screen copies four initial offsets of -12, adds them to label X positions and reverses the sign after use. |

## Match scenes and menu input

Offsets 6 and 7 select different tables. A negative intro index skips straight to match_start. Negative results indices bypass the usual result scene and -2 has a separate screen path. For both tables [cutscene_start](../../../src/game/cutscenes/cutscene_tracks.c) receives the first halfword as the level and one signed byte as the scene index.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AB7A4` | `gMatchIntroScenes` | match_start_intro indexes six level and scene records and chooses the scene according to slot zero's team. |
| `D_800AB7BC` | `gMatchResultScenes` | menu_update_results uses the results index and picks one of two scenes by placing. |
| `D_800BE91A` | `gFirstPadStickX` | This signed byte aliases stick_x at gPlayerPadState plus 2. Crossing the horizontal thresholds toggles the results choice. |
| `D_800BE91B` | `gFirstPadStickY` | At gPlayerPadState plus 3 the signed stick_y byte drives chapter list navigation. |
| `D_8008FF3C` | `sResultsPrevStickX` | The results screen compares the new X value against this saved sample at -30 and 31 before replacing it. |
