# Camera water transitions and bubble motion

[Names and their evidence](README.md)

These US names await review.

[camera_update_special_flags](../../../src/game/camera/camera_camera.c)
saves the previous low bit, compares the camera height with waterY
and excludes movement mode 0x100. A snap chooses one of the
immediate hooks. A crossing uses the immediate hooks if flag 4
or movement bit 0x40000 is set. The dry hook names describe
only the call sites.

## Water transitions

[The ordinary exit](../../../src/game/camera/camera_water_effects.c) requests ten
screen splats and reapplies the distance preset. Both entry hooks
send event 0xB. The splat stores its view as the first halfword of
its payload and compares that with the event data before destruction.
[Screen update 2 and event 1](../../../src/game/effects/screen/screen_effects.c)
dispatch the two handlers.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515BA10` | `camera_water_stay_dry` | Final dry branch with no snap and no transition from water. Takes the view index and returns without changing state. |
| `func_1515BA48` | `camera_water_snap_dry` | Called for a dry snap and an immediate exit from water. The caller clears stretchPhase afterwards. This hook is empty. |

## Bubble emission

The stay-underwater path rolls a one-in-sixteen gate.
underwater_bubble_emitter_create requests callback 12 with
a 24-byte packet. The upper hit supplies the height limit.
An absent lower hit gives a start 250 units below the camera.

[Sprite update 4](../../../src/game/effects/sprite_effects.c) dispatches
[bubble_update](../../../src/game/effects/liquids/actor_water_state_and_bubbles.c).
The first two oscillations change the half dimensions.
The other two offset X and Z as the bubble rises.
The speed is capped at 1.2 for camera bubbles and bit 0x2000
ends them strictly above the limit. The local speed bytes in
the camera packet are unsigned. The consumer reads signed
width and height steps. The camera writes values from 4 to 8.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1515B21C` | `underwater_bubble_emitter_update` | Timed callback 12. Consumes whole units above one and emits sprite texture 47 with update slot 4. |
