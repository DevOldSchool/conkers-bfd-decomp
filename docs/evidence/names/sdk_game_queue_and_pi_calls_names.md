# SDK queue, PI and heap calls in GAME

[Names and their evidence](README.md)

These US names await review.

GAME calls the [message API](../../../lib/ultralib/include/PR/os_message.h)
at the runtime addresses of the functions linked in main. It uses
a separate copy of [the PI reader](../../../lib/ultralib/include/PR/os_pi.h)
inside GAME. The target addresses distinguish those cases.

The [audio API](../../../lib/ultralib/include/PR/libaudio.h) declares the
allocator. The voice initializer passes the address of `gAudioHeap`
to GAME. The three calls use the runtime address of the allocator
already used by [main](../../../src/main/init_8180.c).

## Queues and serial events

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10023790` | `osCreateMesgQueue` | [Queue setup](../../../lib/ultralib/src/os/createmesgqueue.c) takes a queue, its message buffer and the capacity. [Music setup](../../../src/game/audio/music_init.c) advances by eight messages on each iteration. The main entry is at 0x80023790. |
| `func_10023440` | `osRecvMesg` | The [receive routine](../../../lib/ultralib/src/os/recvmesg.c) accepts an optional message destination and a blocking flag. [EEPROM polling](../../../src/game/system/eeprom_write_request.c) tests its failure return and [controller input](../../../src/game/system/controller_rumble_and_saves.c) supplies a destination. The main entry is at 0x80023440. |
| `func_100237C0` | `osSetEventMesg` | [Serial setup](../../../src/game/system/controller_init.c) registers event 5 with its new queue and message. It calls the [setter](../../../lib/ultralib/src/os/seteventmesg.c) whose main entry is at 0x800237C0. |

## PI reads

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151EF040` | `osPiReadIo` | [Level loading](../../../src/game/levels/level_geometry.c) calls the [one-word reader](../../../lib/ultralib/src/io/piread.c) directly. [Projectile impact](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c) takes the address of the same GAME copy and calls it through a pointer. |

## Audio heap

| Was | Name | Evidence |
| --- | --- | --- |
| `func_10012844` | `alHeapDBAlloc` | [Playback setup](../../../src/game/audio/mp3_playback_init.c) makes three allocations of one item each. [The heap allocator](../../../lib/ultralib/src/audio/heapalloc.c) receives the heap pointer in the third argument. Its entry in main is 0x80012844. |
