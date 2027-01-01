# Lightning bolt shape and actor joint callbacks

[Names and their evidence](README.md)

These US names await review.

The [bolt unit](../../../src/game/effects/beams/lightning_bolts.c) stores
one descriptor at 0x10. It copies 80 bytes and allocates
24 bytes per point plus caller data. Each point has three
subdivision coordinates followed by three world coordinates.
The renderer reads the second triple.

The countdown at 0x68 triggers subdivision when it goes below
zero. It resets to a base interval plus a random fraction of
the range. Subdivision displaces the first two midpoint
coordinates by up to the configured amplitude. The caller's
third coordinate interpolates between the two ends. Flag 2
enables the world transform using the cross product scaled
by the reciprocal length, a perpendicular and the full delta.

## Joint to surface

A lifetime of -1 stores 300 and disables the countdown. Both arms of the
constructor's selector switch store mode 1. The optional
second callback is skipped for index -1. The null entry at
index zero is not a no-op function. No call to the constructor
has been identified in the US build, so these names describe
its body and dispatch records without assuming a live caller.

The ray is retried until a hit passes placed_object_allows_surface_mark.
Thereafter the endpoint stays fixed even if the joint moves.
A zero length or absent joint matrices clears the drawing flag.
A stale owner key, inactive actor or model byte 255 ends the
effect. The event hook uses the same key at payload offset 4.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A8624` | `lightning_bolt_create_at_joint` | Creates nine points with update mode 1, callback set 2 and a 40-byte payload holding the actor key, joint, local point and ray offset. |
| `func_151A87F8` | `lightning_bolt_update_at_joint` | Update slot 1 transforms the point at the selected joint, casts away from the offset actor position and remembers an accepted endpoint. |
| `func_151A8A78` | `lightning_bolt_joint_event` | Event entry 2 checks the owner or key for destruction and follows both directions of actor exchange. |
| `D_8008F948` | `gLightningBoltSecondaryCallbacks` | The type byte selects an optional second call after the mode update succeeds. The one stored entry is null. |
