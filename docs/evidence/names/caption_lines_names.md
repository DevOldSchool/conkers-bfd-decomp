# Caption lines and style state

[Names and their evidence](README.md)

These US names await review.

## Creating a caption

The [constructor](../../../src/game/ui/captions.c) copies a 0x28-byte
initializer just after the [timed effect](../../../include/game_effects.h).
The caption ID at the start of that block is compared with the first
payload byte of event 0x51. The separate event key is passed to
[timer_callback_object_create](../../../src/game/effects/timed_effects.c).
A draw callback returning zero sets the timer at effect offset 0x0E
to -1.

The cursor at payload offset 0x10 points to the line delimiter 0xBD
or the final zero. The line length is a byte count from the start at
0x0C to the cursor. Each buffer has room for the longest line plus a
terminator. Changing lines toggles the page and copies into that buffer.
The old page remains available for the fade.

## Style state

The state pointer at payload offset 0x20 is at offset 0x48 in the whole
effect. It points just past the initializer. The state size determines
where the first line buffer begins. The subtitle and white styles copy
one byte to this area. Their draw routines start a fade of eight or
twenty ticks when the page changes. The typed caption copies eight
bytes and advances the visible length as the fractional accumulator
passes one.

The draw and event indices select different tables. The
[money display](../../../src/game/players/sway_pickup_and_money_effects.c) requests draw index 3
and event index 1. Its [two callbacks](../../../src/game/ui/money_display.c)
use the same state pointer. The names describe the selection and
storage, leaving the callback casts and argument lists unchanged.
