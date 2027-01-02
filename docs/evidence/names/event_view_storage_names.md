# Event counters and game storage

[Names and their evidence](README.md)

These US names await review.

The two sets of ten records have different owners. A script chooses the counter index, while the [match options menu](../../../src/game/ui/menu_and_match_flow.c) indexes the records inside the saved settings block. The game queue and camera initialization paths identify their own storage directly.

## Event commands and saved settings

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D3010` | `gEventCounters` | The [counter handlers](../../../src/game/events/event_counters.c) walk ten EventCounter records. Creation selects the interval and modulus by kind. Commands 0 and 1 start and stop counting, command 2 sets the value and query 3 reads it. |
| `D_800BE2F2` | `gMatchSettingsRecords` | The [initializer and reset loop](../../../src/game/system/save_slots_and_settings.c) point gMatchSettings two bytes into gMatchSettingsBlock, past the sum. The loop fills ten MatchSettings. The options menu reads and writes the same records by mode. |

## Game and camera setup

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BEA28` | `gGameQueueMessages` | [game_main](../../../src/game/entrypoint.c) passes this buffer and capacity 16 to the 0x10023790 alias of osCreateMesgQueue with &gGameQueue, then passes that queue to scheduler_init. |
| `D_800BE2B0` | `gCameraRowDepths` | [cameras_init_level](../../../src/game/camera/camera_setup.c) allocates one row of gScreenWidth halfwords per view. camera_init assigns the pointer selected by viewIndex to rowDepths. |
