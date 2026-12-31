# Joint trail particles and shutdown

[Names and their evidence](README.md)

These US names await review.

[Joint trail creation](../../../src/game/effects/trails/joint_trails.c) requests 0x60 bytes
of state and 0x24 per point. In the [trail tables](../../../src/game/effects/trails/trail_effects.c)
it selects row 3 for particle motion, emission and drawing, with set 4 for
events and release.

The float at particle offset 0x18 is the strip half-width. Both edges
use it times the view yaw sine and cosine with opposite signs. The width
rate also interpolates the widths of several points emitted together.
The end ramps multiply alpha separately from the particle fade countdown.

The timer link's final word has two uses. The restart callback passes it
as the kind to joint_trail_create. The paired-trail watcher increments it
by frame ticks and compares it with 200.

The joint trail view calls its oldest index head and the next write
index tail. These are offsets 0x2D and 0x2E respectively, in the
opposite naming order from TrailEffect.

## Updating the strip

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519D240` | `joint_trail_update_particles` | Walks the ring backwards, damps horizontal velocity, applies vertical acceleration and width growth and retires faded points. |
| `func_1519D9F4` | `joint_trail_draw` | Builds the two strip edges using the view yaw. Applies the end fades, texture 31 and the environment shade. |

## Events and shutdown

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519CFA0` | `joint_trail_stop_emitting` | Clears the second update callback and flag 2, then sets masks 1 and 4 of the private flags. Existing points continue to age. |
| `func_1519E1F4` | `joint_trail_event` | Stops on matching owner or kind events. Event 0x2D exchanges owner addresses and generation bytes. |
| `func_1519CFD0` | `joint_trail_free_later` | Detaches the owner link before trail_effect_free_later. |
| `func_1519D000` | `joint_trail_free` | Detaches the same link before immediate release. |
