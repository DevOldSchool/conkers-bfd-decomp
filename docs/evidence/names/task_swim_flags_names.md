# Task-controlled swimming flags

[Names and their evidence](README.md)

These US names await review.

[Task command 9](../../../src/game/events/event_task.c) changes the known actions and requests an update. [Event dispatch](../../../src/game/events/task_scripts.c) runs it on the next script update and also calls it directly when running task scripts.

## Swim override

Descriptor 0x2000 selects slot 1 of [the command table](../../../src/game/data/game_data_80088420.c). [Actor command 0x36](../../../src/game/events/event_actor.c) applies the mask at offset 0x20 in the actor extension. The two trailing arguments select set or clear and supply the mask.

In [player_update_swimming](../../../src/game/actors/actor_and_player_updates.c), bit zero clears airUsedTicks and can raise the player toward the surface. [cutscene_restore_player](../../../src/game/cutscenes/cutscene_tracks.c) also checks it when resetting the air counter and bubbles. The name swimFlags describes these observed uses. Other bits have no assigned meaning here. The same restoration path clears the byte at 0x23, doorWalkTimer in ActorExtension.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509C228` | `task_update_swim_override` | Sends actor command 0x36 to spawn index zero with mask 1. It clears the bit if known action 67 or TASK_LEAVE_POO_CABIN is set and sets it otherwise. |
| `D_800D2E69` | `gSwimOverrideUpdatePending` | Task command 9 sets this byte. event_scripts_update calls the helper when it is nonzero and clears it after the call. |
