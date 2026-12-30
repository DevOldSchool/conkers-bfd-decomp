# US video mode records

[Names and their evidence](README.md)

These US names await review.

The region test uses the constants in `PR/os_system.h`. The type byte in each record independently agrees with the mode IDs in `PR/os_vi.h`. Both records use the game's configured width. These names describe the custom records in the US executable.

## Display timing

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AB90` | `gVideoModeNtsc` | [video_init](../../../src/main/init_39C0.c) passes this record to osViSetMode for the default path. Its type is OS_VI_NTSC_LPN1 (0). Width 0x124 and origin 0x248 describe 292 pixels at two bytes each. |
| `D_8002ABE0` | `gVideoModeMpal` | Selected only for OS_TV_MPAL (2). Its type OS_VI_MPAL_LPN1 (28) and its burst, hSync and leap distinguish it from the default record. Both fields have the same origin and vertical timing. |
