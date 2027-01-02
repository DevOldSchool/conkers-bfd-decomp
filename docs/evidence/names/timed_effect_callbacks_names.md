# Timed effect callbacks

[Names and their evidence](README.md)

These US names await review.

The [timer constructors](../../../src/game/effects/timed_effects.c) reserve
0x28 bytes plus the caller's extra space. Flags select effect type
0x23 or 0x5F, and both types have the same timer and draw setup.
[effect_create](../../../src/game/effects/effect_dispatch_and_lifetime.c) gets the event key as
the fifth argument and the group as the second.

The partial views agree with [TimedEffect](../../../include/game_effects.h).

| Offset | Member | Use |
| --- | --- | --- |
| 0x0D | flags | Bit 0 enables countdown. Bit 1 selects type 0x5F. |
| 0x0E | timer | Expiry is tested after the tick callback. |
| 0x10 | expiredCallback | May extend the timer and keep the effect alive. |
| 0x11 | tickCallback | A slot other than -1 selects an update. |
| 0x12 | drawCallback | The handler returns the next display list position. |
| 0x13 | callbackSet | Selects free, deferred free and event handlers. |
| 0x14 | buffers | The constructor clears four pointers and release passes their address to the slot helper. |

The tick, expiry and draw paths skip index -1. The other three tables
use slot zero when the selector is outside the 74 rows.
