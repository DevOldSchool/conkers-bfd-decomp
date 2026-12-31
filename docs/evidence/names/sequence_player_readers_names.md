# Sequence player readers

[Names and their evidence](README.md)

These US names await review.

Both calls use the [SDK player view](../../../lib/ultralib/include/PR/libaudio.h).
The state reader loads one word at 0x2C. The tempo reader loads the
target at 0x18 and the tick duration at 0x24. These are the two
[matched library members](../libraries/libultra_us_audio_object_bounds.md).

This only establishes the fields those readers use. The game allocates
0x90 bytes for each player. Its channel records have a 0x3C stride,
so the [other sequence operations](../../../src/main/init_8180.c)
keep their own views.

## SDK sequence queries

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80017A80` | `alCSPGetState` | [The SDK reader](../../../lib/ultralib/src/audio/cspgetstate.c) returns the state at offset 0x2C. The play and load paths check this word, and [sequence_get_state](../../../src/main/init_8180.c) returns it directly. |
| `func_80017EC0` | `alCSPGetTempo` | [The tempo reader](../../../lib/ultralib/src/audio/cspgettempo.c) returns zero for a null target. Otherwise it divides the player's microseconds per tick by the target's quarter notes per tick. The sequence tempo query returns this result. |
