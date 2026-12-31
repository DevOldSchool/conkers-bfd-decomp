# SDK interrupts, events and controller reads

[Names and their evidence](README.md)

These US names await review.

The [interrupt declarations](../../../lib/ultralib/include/PR/os_internal_reg.h),
[message API](../../../lib/ultralib/include/PR/os_message.h) and
[controller API](../../../lib/ultralib/include/PR/os_cont.h) agree with
the entry points linked in main. The interrupt pair passes a saved
enable bit between the two calls.

## Critical sections

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80022DC0` | `__osDisableInt` | The [interrupt code](../../../lib/ultralib/src/os/interrupt.s) clears the CPU interrupt enable bit and returns its old value. The [VI manager](../../../src/main/init_34E0.c) saves that result while it updates the manager state. |
| `func_80022DE0` | `__osRestoreInt` | The same assembly takes the saved bit in its first argument. Both exits in [the sound handle check](../../../src/main/init_EB00.c) pass the value that the disable call returned. |

## Event delivery

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800237C0` | `osSetEventMesg` | The [event setter](../../../lib/ultralib/src/os/seteventmesg.c) records a queue and a message for an event. [The scheduler](../../../src/main/init_50A0.c) installs distinct messages for the SP, DP and reset events. |
| `func_80024BC0` | `osContStartReadData` | The [scheduler thread](../../../src/main/init_49E0.c) passes the serial queue to [the controller read starter](../../../lib/ultralib/src/io/contreaddata.c). This is the main copy. |
