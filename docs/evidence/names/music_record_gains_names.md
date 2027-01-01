# Music records and GAME requests

[Names and their evidence](README.md)

These US names await review.

The linked [music driver](../../../src/main/init_B1B0.c) and the GAME callers use two addresses for each routine. The main definitions are at 0x8000xxxx. The GAME symbol table binds the calls at 0x1000xxxx.

## GAME calls into main

In `SequenceRecordState`, the triples beginning at 0x4C, 0x52 and 0x58 scale the tune volume, its transition and the player mix. `music_apply_volume` multiplies all three gains with shifts of 15 and applies the result to the base volume. Each triple holds a current gain, target and step. `music_step_value` multiplies the step by elapsed ticks. The sixteen bytes at 0x3C hold pending channel volumes for an unassigned record. `music_set_channel_volume` writes the selected channels and player startup applies and clears nonzero entries. The pointer at 0x60 is the queued replacement installed by `music_queue_record`. The two pointers at 8 and 0xC receive the mode and mask tables read by `music_update_beats`.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000E134` | `music_omit_on_skip` | The [cutscene handler](../../../src/game/cutscenes/cutscene_events.c) asks 0x1000E134 before starting music while skipping. It tests modes 1 and 3, matching music_stop_for_skip. |
| `func_8000E75C` | `music_set_rock_solid_door_state` | The [Bronto Cavern door](../../../src/game/placed_objects/placed_object_doors_and_vertices.c) passes a value derived from its open angle to 0x1000E75C. The shifted result supplies the state used by music_update_rock_solid. |
| `func_8000E8C4` | `music_clear_channel_cue` | The [actor update](../../../src/game/players/player_idle.c) posts cue 1 on a rising flag and calls 0x1000E8C4 on its falling edge. Only bit 0 is cleared, the cue checked by the channel 15 callback. |
