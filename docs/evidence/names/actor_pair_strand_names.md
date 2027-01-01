# Actor pair strand anchors

[Names and their evidence](README.md)

These US names await review.

The [creator](../../../src/game/effects/actors/actor_pair_strand.c) selects draw slot 1 and event set 0x15. The [two tables](../../../src/game/effects/timed_effects.c) point to the strand draw and event routines. The creator forwards the event key to the fifth argument of effect_create.

The renderer checks each stored key against its actor's unique_id. Event 0x2D swaps both the actor and its key. The offset and joint index stay with the start or end of the strand. The renderer subtracts start from end and advances by a tenth of that vector for each of ten quads.

## Endpoints of the actor pair strand

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FB80` | `gPairStrandStartJoint` | Index into the first actor's jointMatrices. Starts at 1. |
| `D_8008FB84` | `gPairStrandEndJoint` | Index into the second actor's jointMatrices. It also starts at 1. |
| `D_800AA400` | `gPairStrandStart` | Local point (-3, 11, -4) transformed with the start joint into start. |
| `D_800AA40C` | `gPairStrandEnd` | Local point (0, -5, -7) transformed with the end joint into end. |
