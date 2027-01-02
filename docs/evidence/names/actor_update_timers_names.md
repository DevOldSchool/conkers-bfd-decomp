# Actor updates and stored input

[Names and their evidence](README.md)

These US names await review.

Read the early update loop and its helpers in
[actor_and_player_updates.c](../../../src/game/actors/actor_and_player_updates.c). The callback
indices are in the [scene header](../../../include/types.h).
The update flags name describes the writes. Their use outside
this path is unclear.

## Actor scheduling

The parity check is bypassed without an extension. Drawing
matrices, Volcano Race or interaction state 0x25 clear the
deferred count and allow a normal update. Otherwise a skipped
turn adds `gFrameTicks` to the byte at extension offset 0x1A8
(`deferredTicks`). On a matching turn, the combined tick
count gives a time step half that value. Both the helper and
the caller guard the reciprocal against zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504C8BC` | `actor_prepare_update_ticks` | Returns 0 to defer the update, 1 to run normally or 2 to run with accumulated ticks. The caller restores the clock after result 2. |
| `D_800CC2B8` | `gActorUpdateParity` | Toggled by the actor loop. Compared with the low bit of the player index when joint matrices are absent. |
| `D_800CC2BA` | `gSavedActorFrameTicks` | Holds the previous frame count before adding ticks from the extension. |
| `D_80086004` | `gActorPreUpdateCallbacks` | Indexed by the scene's actorPreUpdateCallback. Slot one runs the Raptor Nest pre-update. |
| `D_8008600C` | `gActorPostUpdateCallbacks` | Corresponding table after the actor update. The first slot in each is null. |
| `D_800CC2BC` | `gPlayerUpdateFlags` | The actor loop clears this word. Player update records successive branches as bits, including bit 7 in the movement animation path. |

## Timers and stored input

The local timer views preserve the accesses used here.
Compare the fields with [Actor and ActorExtension](../../../include/types.h).
At actor offsets 0x89 and 0x8A the two disable timers count
down with different exceptions. Values from 250 up hold the
run timer, while only 255 holds the jump timer. Attack delay
at extension offset 0x19E uses ticks. Strafe updates at 0x52
shift right by one.

In the extension, offsets 0x8A and 0x8C hold button masks and
0x8E and 0x8F are their signed step timers. A positive timer
that reaches zero retains the mask until the next call.
Read the copy to the global before either expiry check.
The byte at actor offset 0xAE (`coastUpdates`) is set to 12
alongside vertical velocity 46. The player skips a horizontal
speed reduction of 2 while that count is nonzero. The timer
update subtracts one per call. The two bytes at extension
offset 0x14 have a separate use here. The signed yaw target is
written and read as a single halfword in the drunk movement
routine. The sway phase at 0x0B advances by two per update.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504BC38` | `player_update_timers` | Handles a mix of per-update, step and tick counters, including input blocking, immunity and attack delay. |
| `func_1504C854` | `player_update_stored_buttons` | Copies the stored press mask to gActorButtonsPressed and advances the separate hold and press timers. |

## Animation blend

The [command table](../../../src/game/actors/actor_script_commands.c) supplies
the handler at index 112. The signed byte `wantedBlendTime`
at actor offset 0x1D0 starts at 2 in
[actor setup](../../../src/game/actors/actor_spawning_and_shots.c). It counts down
in player updates. In [actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c),
`actor_update_wanted_animation` supplies it to argument four
of `actor_play_animation`. Follow that value to `animation_start`.
For values at least one the blend step is 500 divided by the
integer part of that value.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15076E10` | `actor_script_set_blend_and_move_flags` | Command 0x70 stores the first argument as the requested blend and ORs the second into moveFlags. |
