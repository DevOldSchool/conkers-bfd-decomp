# Scheduler and reset threads

[Names and their evidence](README.md)

These US names await review.

The [scheduler unit](../../../src/main/init_50A0.c) owns the two threads, their stacks and the queue storage. The [private BSS layout](../boundaries/main/main_unassigned_code_owners.md) and [linker section](../../../config/main/us-sched-bss.ld) place these file-local objects at 0x8003B260 through 0x8003BC1F, followed by the reset timestamp. SDK event 14 is OS_EVENT_PRENMI in [os_message.h](../../../lib/ultralib/include/PR/os_message.h).

## Scheduler and reset threads

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8003B260` | `sSchedulerStack` | The stack of thread 20. scheduler_init writes a guard word and passes the address beyond 128 u64 elements as the initial stack pointer. |
| `D_8003B660` | `sGraphicsTaskMessages` | Storage for three messages passed to osCreateMesgQueue for gGraphicsTaskQueue. |
| `D_8003B670` | `sAudioTaskMessages` | The audio task queue uses one message slot in this four-word allocation. |
| `D_8003B680` | `sSchedulerMessages` | Eight message slots for gSchedulerQueue. |
| `D_8003B6A0` | `sSchedulerThread` | The first member is passed to thread creation with id 20, entry 0x100049E0 and priority 13. |
| `D_8003B8D0` | `sResetStack` | Thread 21 receives the address beyond 32 u64 elements. |
| `D_8003B9D0` | `sResetQueue` | Registered for event 14 and read by reset_thread unless shutdown has already begun. |
| `D_8003B9E8` | `sResetMessages` | Two message slots passed to the reset queue constructor. |
| `D_8003B9F0` | `sResetThread` | Thread 21 starts at 0x100052A0 with priority 250. |
| `D_80031AE0` | `gMainThread` | [The idle thread](../../../src/main/init_1050.c) creates thread 3 with this storage and entry 0x10001194. The reset path stops it. |

## Shutdown and controllers

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AAE4` | `gControllersInitialized` | [controller_init](../../../src/game/system/controller_init.c) sets the flag after controller and motor setup. The reset thread checks it before stopping rumble. |
| `D_80084064` | `gControllerReadReady` | Starts at 1. The [read scheduler](../../../src/game/system/controller_rumble_and_saves.c) clears the flag on scheduling. Reading the pads restores it. Reset waits for the serial queue if it is clear. |
| `D_800BE990` | `gControllerReadMessage` | The regular read and reset paths both receive the pending gSerialQueue message here. |
