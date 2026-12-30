# Thread creation at boot and device startup

[Names and their evidence](README.md)

These US names await review.

[The SDK header](../../../lib/ultralib/include/PR/os_thread.h) gives
the entry type `void (*)(void *)` followed by the argument, stack
pointer and priority. The [boot code](../../../src/main/init_1050.c)
uses the runtime entry addresses of the idle and main threads.
The PI and VI managers, reset and scheduler threads and audio thread
use the same convention.

## Constructor

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800037F0` | `osCreateThread` | [The US body](../../../src/main/init_37F0.c) saves the thread ID, priority, entry PC and argument in `a0`. It reserves 16 bytes below the supplied stack, installs the cleanup return address and links the stopped thread into `__osActiveQueue` with interrupts masked. These operations agree with [the SDK implementation](../../../lib/ultralib/src/os/createthread.c). |
