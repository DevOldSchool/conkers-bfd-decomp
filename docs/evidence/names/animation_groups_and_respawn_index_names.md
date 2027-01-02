# Actor animation groups and saved respawn index

[Names and their evidence](README.md)

These US names await review.

[Animation lookup](../../../src/game/animation/actor_animation_model.c) reads the actor's model ID. Separately, [respawn selection](../../../src/game/players/respawn_points_and_stats.c) stores a point index at offset 0x11B of the actor extension.

## Animation model lookup

The array suffixes are decimal model representatives. A list may include the representative itself alongside other models. The tables define animation sharing and do not imply that all members use the same mesh.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80087240` | `gAnimationModelGroups` | The outer loop indexes seven list pointers. For a match within a list it returns element zero of that list. A model absent from all lists maps to itself. |
| `D_8009D954` | `gAnimationModelGroupSizes` | The inner loop reads one byte per group. Its seven bounds agree with the individual list lengths. |
| `D_8009D920` | `gAnimationModelsFor0` | Entry 0 points to this list of 21 models. The first element and returned representative is 0. |
| `D_8009D938` | `gAnimationModelsFor90` | Entry 1 points to this list of 5 models. The first element and returned representative is 90. |
| `D_8009D940` | `gAnimationModelsFor58` | Entry 2 points to this list of 2 models. The first element and returned representative is 58. |
| `D_8009D944` | `gAnimationModelsFor80` | Entry 3 points to this list of 3 models. The first element and returned representative is 80. |
| `D_8009D948` | `gAnimationModelsFor16` | Entry 4 points to this list of 2 models. The first element and returned representative is 16. |
| `D_8009D94C` | `gAnimationModelsFor83` | Entry 5 points to this list of 2 models. The first element and returned representative is 83. |
| `D_8009D950` | `gAnimationModelsFor5` | Entry 6 points to this list of 4 models. The first element and returned representative is 5. |

## Respawn point

[The script operations](../../../src/game/events/event_actor.c) access the same byte as the shared ActorExtension view. [Player respawn](../../../src/game/players/player_death_and_respawn.c) passes the saved index to player_place_at_respawn. [Door setup](../../../src/game/placed_objects/placed_object_door_groups.c) compares it to a group. In the chooser, an alternate point can supply the coordinates while the saved index still describes the original point.

The signed byte at 0x1B0 tracks the last team selection separately. [Actor setup](../../../src/game/actors/actor_spawning_and_shots.c) initializes it to -1. The chooser skips that index while scoring the opposing players' distances and stores the chosen candidate after the scan. The three size outputs of actor_get_size match the existing shared height, width and depth fields. The byte from the selected point at 0x15 is stored at extension offset 0x23, the shared doorWalkTimer.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15085410` | `actor_set_respawn_index` | Script case 0x1F passes the low twelve bits. The setter writes the low byte at 0x11B, the same index the point chooser reads for a request of -1. |
| `func_15085420` | `actor_get_respawn_index` | Query 0xA7 reads that byte and adds the 0xD000 tag to the result. The saved index precedes the optional alternate spawn lookup. |
