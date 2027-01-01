# Controller reads and rumble

[Names and their evidence](README.md)

These US names await review.

[Serial and controller initialization](../../../src/game/system/controller_init.c) supplies the queue, status and pad storage. The [read and rumble paths](../../../src/game/system/controller_rumble_and_saves.c) distinguish the player index from the channel selected by `gPlayerPads`. The two arguments to `rumble_start` go to the on and off timers. The SDK [event numbers](../../../lib/ultralib/include/PR/os_message.h) identify event 5 as the serial interrupt.

## Serial reads

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE2D0` | `gSerialMessages` | serial_init passes this address and capacity 8 to the serial queue constructor. |
| `D_800BE9E0` | `gSerialEventMessage` | Registration for OS_EVENT_SI uses this value with gSerialQueue. |
| `D_800BE6E0` | `gControllerReadTimer` | controllers_schedule_read converts 25 microseconds to ticks and schedules message 6. The scheduler receives it and starts the read. |
| `D_80084068` | `gEepromProbeResult` | Starts at 3 and receives osEepromProbe's result. The save path checks for [EEPROM_TYPE_16K](../../../lib/ultralib/include/PR/os_eeprom.h), value 2. |

## Pad slots

The [SDK controller header](../../../lib/ultralib/include/PR/os_cont.h) defines the status fields, error bit 8 and six-byte pad record. The extra pad symbols are aliases within `gControllerPads` for channels 1 to 3, using zero-based indexing.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE2C0` | `gControllerStatus` | osContInit writes the four OSContStatus records. The loop checks each channel's errno, type and status. |
| `D_800BE72C` | `gControllerCount` | Incremented once per present channel without CONT_NO_RESPONSE_ERROR, independently of the motor probe. |
| `D_800BE730` | `gControllerPadPointers` | serial_init sets four pointers, one per pad. controller_read returns this array. |
| `D_800BE74E` | `gControllerPadChannel1` | The second pointer is six bytes beyond gControllerPads. |
| `D_800BE754` | `gControllerPadChannel2` | The third pointer is twelve bytes beyond gControllerPads. |
| `D_800BE75A` | `gControllerPadChannel3` | The fourth pointer is eighteen bytes beyond gControllerPads. |
