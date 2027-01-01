# Task completion, count samples and unused strings

[Names and their evidence](README.md)

These US names await review.

[task_command and event_query_task](../../../src/game/events/event_task.c) address the same byte with task ID divided by eight and select the same bit with the low three bits. Query 26 returns that bit. An ordinary command 1 sets it and both change flags before falling through to the purge path. The early return on byte 1 skips all three writes and the purge. The names describe what the code stores. No writer that arms the guard or reader of the two count samples is known.

The [dispatch arrays](../../../src/game/data/game_data_80088420.c) select these two handlers. The two literals are named from their contents alone. Neither name attributes the string to a specific routine.

## Task commands

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087410` | `gTaskCompletionGuard` | Command 1 checks byte 1 before touching the done bits. A nonzero value suppresses that call and is consumed. The other three bytes have no established role. |
| `D_800D3000` | `gTaskLastOsCount` | Command 12 stores its latest osGetCount result here, including the second of two reads on a nonnegative operand. |
| `D_800D3004` | `gTaskOsCountSnapshot` | The same command copies its single sample here when operand 2 is negative. The nonnegative path leaves this copy alone. |

## Literal text

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087414` | `gTaskNameUnsetText` | [The string next to the guard](../../../src/game/data/game_data_80087410.c) reads `<NO TASK NAME SET!>`. No reference to it is known. |
| `D_80088530` | `gUnusedDecimalLineFormat` | [Four bytes](../../../src/game/data/game_data_80088530.c) hold `%d\n` and its terminator. Its owner is unknown. |
