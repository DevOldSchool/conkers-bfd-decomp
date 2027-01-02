# Collision surface hits

[Names and their evidence](README.md)

These US names await review.

[CollisionSurfaceHit](../../../include/game_collision.h) is the
0x24-byte result shared by the [ground and ceiling searches](../../../src/game/collision/collision_queries_and_triggers.c).
The result describes a surface even when no placed object owns it.

| Offset | Member | Evidence |
| --- | --- | --- |
| 0x00 | height | The selected surface height or the y coordinate of a ray hit. |
| 0x04 | points | Three vertices copied in x, y, z order. The ray and actor copies each move nine halfwords. |
| 0x18 | surfaceFlags | The level triangle's entry in `gCollisionSurfaceFlags`, a placed object's material word, or the surface flags of a ray hit. |
| 0x20 | placedObject | Address of the placement or null. The ray conversion copies `ShotPath.placedObject`. |

The view used by `collision_get_actor_ground` matches [Actor](../../../include/types.h)
at 0x180 (ground height), 0x184 (material), 0x18C (vertices) and 0x1A0
(placement index plus one). With bit 0x200000 set in the word at 0xF8,
the routine constructs a flat triangle around the actor instead of
copying the saved vertices. A nonzero placement ID selects the object
at ID minus one and triggers the [surface mark test](../../../src/game/effects/ground_effects_and_render_helpers.c).
The bytes at 0x1C and 0x1D keep their existing names. This evidence
does not establish the meaning of every flag.
