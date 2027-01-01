# Event script stack and native dispatch

[Names and their evidence](README.md)

These US names await review.

The [event interpreter](../../../src/game/events/event_script_interpreter.s) reads the operation from
bits 0 through 5. Operation 25 with first operand mode 6 uses a zero-based
native number. Native functions 3 through 6 select a handler by subtracting
one from the class in bits 12 through 15 of the descriptor. A native
number, a handler class and a command within the class are distinct.

The [class tables](../../../src/game/data/game_data_80088420.c) identify the
roles of the empty handlers below. These labels say what the US callbacks
do when selected. They do not assign a missing class or a purpose to
discarded arguments. The maintained assembly keeps its address labels.

In isolated US instruction tests, native slots 0, 1, 2 and 13 each
returned one with zero, one and three literal words and with a constant
address. The arguments appeared last pushed first. Separate tests
intercepted all 39 non-null class targets and checked the descriptor,
argument pointer, command where applicable and returned word. Those
checks cover dispatch, not the behavior of the intercepted functions.

The [four return-one stubs](../../../src/game/events/event_swarm.c) have
distinct addresses even though their instructions agree. The
[stored event programs](../data-layout/us_event_reconstruction.md)
pass strings to slots 1 and 2. There is no evidence of printing in
the US routines. The maintained assembly keeps the address labels.
The [data comparison](../../objdiff.md#linked-game-data-image) checks
the four external words at offsets 0xE4, 0xE8, 0xEC and 0x118 against
the registered entry addresses.

## Interpreter state

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087358` | `gEventOperandCountsPlusOne` | The interpreter reads one byte per operation from [this table](../../../src/game/levels/path_racing_and_bots.c). One skips operand decoding, two decodes one operand and three decodes two. Four is the three-operand path. |
| `D_800D3844` | `gEventPushedWordCount` | PUSH increments this word. CALL copies it to gEventArgumentCount and clears it. Both return paths also clear it. |
| `D_800D3848` | `gEventCallResult` | Native CALL stores $v0 here. A script return with a value sets the same word. Operand mode 5 selects this cell. |
| `D_800D384C` | `gEventCallResultAddress` | The mode 5 handlers and the return path write the address of gEventCallResult here. No further use is established. |
| `D_800D3858` | `gEventInterpreterFrame` | The interpreter saves its own stack pointer on entry. event_script_abandon uses it to return through the saved frame. The [event update](../../../src/game/events/task_scripts.c) can clear it. |
| `D_800D3860` | `gEventScriptStack` | The script stack and frame start at this base plus 0x17FC and grow down. RETURN compares the restored script stack pointer with the same top. |

## Native dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800886A4` | `gEventNativeFunctions` | The mode 6 CALL path scales the native index by four and loads a function pointer from this 14-entry array. The native receives a pointer to the pushed words. |
| `func_1509DD10` | `event_native_0_return_one` | Slot 0 at 0x800886A4. Returns one without reading the pushed words. |
| `func_1509DD20` | `event_native_1_string_stub` | Slot 1 at 0x800886A8 receives a string pointer in the argument list and returns one. |
| `func_1509DD30` | `event_native_2_string_stub` | Slot 2 at 0x800886AC has the same argument evidence and its own return-one stub. |
| `func_1509DD40` | `event_native_13_return_one` | Last slot at 0x800886D8. The body returns one without reading the argument list. |
| `D_80088420` | `gEventNative3Handlers` | Native 3 calls the selected two-argument handler with the class removed. Entries include actor spawn, sound playback and spring initialization. |
| `D_8008845C` | `gEventNative4Handlers` | Native 4 uses the same calling convention. Entries include actor removal, sound stop and swarm destruction. |

## Class handlers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509F800` | `event_query_class_12_stub` | Class 12 of gEventQueryHandlers always returns zero. Its [partner](../../../src/game/events/event_class_12.c) occupies the same slot of gEventCommandHandlers. |
| `func_1509F818` | `event_command_class_12_syscall` | The command calls the [system-call instruction](../../../src/game/system/game_raise_syscall.s) before returning zero. |
| `func_1509DFB4` | `event_native_4_class_15_noop` | Slot 14 of gEventNative4Handlers. The [empty handler](../../../src/game/events/event_match_and_spring.c) does not set a result register despite the function pointer cast at the call table. |
| `func_1508C194` | `event_match_command_8_stub` | Command 8 of event_command_match_and_spring passes the first argument to this [zero-returning handler](../../../src/game/levels/path_racing_and_bots.c). |
