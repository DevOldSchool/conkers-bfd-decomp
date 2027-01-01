# Dust emission and trail rendering

[Names and their evidence](README.md)

These US names await review.

The [feet and side dust creators](../../../src/game/effects/ground/actor_feet_and_side_dust.c)
copy 12 bytes after the 0x28-byte `TimedEffect`. The first word is an
actor pointer and byte four is `Actor.unique_id`. The [event handlers](../../../src/game/effects/ground/actor_dust_events.c)
read these together as an `EffectOwner`. The last float starts at zero.
Both updates add a randomized increment scaled by the frame step and
deduct one per particle.

The [tick and event tables](../../../src/game/effects/timed_effects.c) use
different indices. Feet dust selects tick 0x14 and event 0x10. Side dust
selects tick 0x18 and event 0x16. Compare the two emitters' values at
offsets 0x22, 0x24, 0x60 and 0x61 with [SpriteEffectParams](../../../include/game_effects.h).
They hold the resize timer, resize factor and two colour modes. The
local feet dust struct describes only the first 0x64 bytes.

## Trail drawing

[The renderer](../../../src/game/effects/trails/trail_motion.c) reserves vertex pairs
for `capacity - 1` points. Each `gSPVertex` uses four vertices. The local
vertex has the position, flag, texture coordinates and RGBA bytes of
the SDK vertex. The two sets of four signed halfwords receive the
primitive and environment colours. The functions that set the colours
read them back in channel order.

The motion update tables receive the trail. The ground and water
callbacks take the trail, the previous XYZ coordinates of the tail
point, ground height and a pointer. The handler that stops movement
ignores the coordinates. It changes the update index to 4, which
selects `trail_motion_shrink`. Its existing cast and formal integer
parameters are unchanged.
