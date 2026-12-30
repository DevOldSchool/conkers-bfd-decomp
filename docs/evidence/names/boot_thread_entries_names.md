# Boot thread entries

[Names and their evidence](README.md)

These US names await review.

The US macros in [init_1050.c](../../../src/main/init_1050.c) select the stack bounds and thread storage. Check the same two stack ranges in the [debugger](../../../src/debugger/debugger_0000.c). The stack pointers passed to thread creation are the upper bounds. The entry addresses are 0x70000000 below the corresponding function definitions. The bootstrap takes the address of its byte declarations and the scheduler uses function declarations. Both pass code addresses.

## Bootstrap and stack ranges

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80001050` | `boot_start_idle_thread` | Clears the main BSS and sets up the processor, creates thread 1 at priority 5 with entry 0x100010F8 and starts it. |
| `func_800014A0` | `boot_stop_main_thread` | Passes the thread 3 storage to osStopThread. |
| `D_8002D4B0` | `gIdleThreadStack` | The idle thread starts with its stack pointer just beyond these 0x400 bytes. The boot clear also begins here. |
| `D_8002D8B0` | `gMainThreadStack` | The 0x4000 bytes between this address and the idle thread object end at the initial stack pointer of thread 3. |
| `D_800318B0` | `gIdleThread` | Thread 1 is created and started with this object. idle_thread later lowers its priority to zero. |

## Thread entry points

| Was | Name | Evidence |
| --- | --- | --- |
| `D_100010F8` | `idle_thread_runtime` | Entry for thread 1 at the runtime address of idle_thread. |
| `D_10001194` | `main_thread_runtime` | Entry for thread 3 at the runtime address of main_thread. |
| `D_100049E0` | `scheduler_thread_runtime` | [scheduler_init](../../../src/main/init_50A0.c) registers this runtime address of scheduler_thread with thread id 20. |
| `D_100052A0` | `reset_thread_runtime` | reset_init registers this runtime address of reset_thread with thread id 21. |
