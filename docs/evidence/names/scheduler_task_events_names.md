# Scheduler task events

[Names and their evidence](README.md)

These US names await review.

[scheduler_init](../../../src/main/init_50A0.c) routes retrace to message 0 and SDK events 9 and 4 to messages 1 and 2. The [SDK event numbers](../../../lib/ultralib/include/PR/os_message.h) identify these as DP full sync and SP completion. The [scheduler loop](../../../src/main/init_49E0.c) can receive them in either order. The retrace names describe the comparisons without assuming what sets a nonzero countdown.

## Scheduler events

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800051E8` | `scheduler_notify_game` | Sends the same message and queue as the start of a graphics task. GAME calls it through 0x100051E8 just before game_run_level. |
| `D_8003B230` | `gSchedulerGameQueue` | scheduler_init stores its queue argument. [game_main](../../../src/game/entrypoint.c) passes the address of gGameQueue. |
| `D_8003B240` | `gSchedulerRetraceMessage` | The scheduler sets the type halfword to 1 and sends this address to each client on retrace and to the game on graphics task start. |
| `D_8003A588` | `gSchedulerAudioTimer` | osSetTimer posts message 3 to gSchedulerQueue through this timer. The handler yields graphics or starts the audio task. |

## Graphics completion

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AC58` | `gLastStartedGraphicsTask` | Each call that starts a graphics task saves the current task pointer here. |
| `D_8003A580` | `gGraphicsTaskResumed` | Cleared at graphics task start and set when the scheduler restarts the yielded graphics task after audio. |
| `D_8003A583` | `gGraphicsSpBusy` | Set on submission and cleared on SP completion. Message 3 requests a yield only when this flag is set. |
| `D_8003A584` | `gGraphicsDpDone` | Cleared on submission. The DP interrupt sets it and the SP completion path tests it before attempting to finish. |
| `D_8003B239` | `gSchedulerRetraceTarget` | Retains a retrace count used as the threshold for a queued graphics task during the countdown. |
| `D_8003B23A` | `gSchedulerRetraceCountdown` | Decremented on retrace while nonzero. Zero bypasses the threshold test in scheduler_start_next_graphics_task. |
