# Music channel updates

[Names and their evidence](README.md)

These US names await review.

The [sequence wrappers](../../../src/main/init_8180.c) select a player. The [music driver](../../../src/main/init_B1B0.c) selects a record by tune id and stores state across calls. The callback addresses in `gMusicTuneInfo` point into the same code at its 0x10000000 mapping. The table has 16-byte entries with a callback word at offset 8. The names below refer to the main definitions.

## Channel messages and control

The linked labels at 0x80017B04 and 0x80017E4C agree with [n_cspchan.c](../../../lib/libultrare/src/libultrare/audio/n_cspchan.c) and [n_cspsetfxmix.c](../../../lib/libultrare/src/libultrare/audio/n_cspsetfxmix.c). [n_csplayer.c](../../../lib/libultrare/src/libultrare/audio/n_csplayer.c) checks the notification bits and uses the upper bits in the messages. The effect of controller 0x5C remains open.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800085B8` | `sequence_set_channel_notifications` | Selects a player and forwards channel and flags to 0x80017B04. The player uses bits 0 and 1 to send messages on note on and note off. |
| `func_80008A94` | `sequence_send_control_5c` | Walks the sixteen mask bits and calls 0x80017E4C for each selected channel. That helper posts a control change with controller 0x5C and the supplied value. |
| `func_8000E704` | `music_send_control_5c` | Looks up the tune and passes its nonnegative player index, the mask and the value to the sequence helper. Returns zero for a missing or unassigned record. |

## Tune updates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000B638` | `music_update_cue_and_cavern` | Entry 1 switches channel 15 and its notifications on cue flag 1. The other state bit tracks the filter and control change on entering and leaving Bee Cavern. |
| `func_8000BA18` | `music_update_near_cue_channels` | Entry 0x4D caches the high byte of listener volume, sends changes to mask 0x6000 and updates the cue channels in the low 24 bits of state. |
| `func_8000BAFC` | `music_update_far_cue_channels` | Entry 0x93 uses 0x7FFF minus listener volume for the same mask and preserves the result of the cue update below the high byte. |
| `func_8000BBE8` | `music_init_channel_control` | Entry 0x14 sends control 0x5C with value 1 to all channels on its first update and returns a set latch. |
| `func_8000C350` | `music_update_frontend_cue` | Entry 0x23 picks initial levels by cutscene, changes the channel fades on front-end cue changes and stops its player outside LEVEL_FRONTEND. |

## Player state

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800417BC` | `gMusicPlayerRecordsEnd` | The three record searches compare the next slot address against this label. It lies three pointers after the base, matching the reset loop. |
| `D_80041880` | `gMusicBeatTimeCopy` | The message handler stores the same shifted time here and in gMusicBeatTime for the selected player. Reset clears all three copies. |
| `D_8002B070` | `gMusicRockSolidState` | The Rock Solid callback substitutes 1 for zero and returns this state outside the club. The door update supplies its input through 0x1000E75C. |
