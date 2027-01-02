# Tripwire contact and end models

[Names and their evidence](README.md)

These US names await review.

[The zone builder and beam callbacks](../../../src/game/effects/effects_sight.c)
keep a 0xA0-byte payload immediately after the beam. Its
first ten floats control the S coordinates of the four
vertices. The first and last vertices lie at the end point.
Their S uses the first oscillator. The other two lie at the
start and use the other oscillator.

## Beam, flare and contact

Flag 1 cycles the beam, flag 2 is the current on state and
flag 4 checks visibility of either end. Flag 8 animates alpha
and flag 0x10 enables contact. The zone builder inverts the
source bits for the visibility test, end flares and contact.
On and off durations are added to form the period. The active
part ends when the phase reaches the on duration.

The hit choice is independent of the sound. The [hit
routine](../../../src/game/actors/actor_movement_combat_and_animation.c) passes the low
byte to actor_receive_attack or actor_apply_hit. The two
values in the table set none of the upper flags.
The beam uses callback set 6. The [event dispatcher](../../../src/game/effects/quad_and_beam_effects.c)
maps that set to event slot 3. The free tables use 6 directly.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AAC30` | `gTripwireHitTypes` | Zone word at offset 0x18, bit 30. The two choices 23 and 24 go to actor_take_hit as the attack selector. |
| `D_8009097C` | `gTripwireBeamTextureIds` | Texture 89 in the beam descriptor. One 128 by 32 image. Other beams use this image too. |
| `D_800917E8` | `gTripwireFlareTextureIds` | Texture 21 in the two optional end flares. One 64 by 64 image also used by other flares. |

## End model texture bindings

Each end uses three models. Model 54 has no draw callback.
The other two use draw slot 2 and a 20-byte payload. Its
count is two. Each binding has a texture index, a segment
and the word 62. Compare [the model draw code](../../../src/game/effects/model_effects.c)
and [the indexed frame tables](../../../src/game/data/game_data_80090150.c).
The two ends use the same comparison of red and blue.
The beam flips between the last two models when the
accumulator is strictly greater than one and the beam is on.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090A54` | `gTripwireBlue55Segment4Ids` | Slot 135 for model 55 when blue exceeds red. |
| `D_80090A58` | `gTripwireBlue55Segment6Ids` | Slot 136, the second binding of the same model. |
| `D_80090A5C` | `gTripwireBlue56Segment4Ids` | Slot 137 for its alternate, model 56. |
| `D_80090A60` | `gTripwireBlue56Segment6Ids` | Slot 138, the second binding of model 56. |
| `D_80090A64` | `gTripwireDefault55Segment4Ids` | Slot 139 for model 55 when red is at least blue. |
| `D_80090A68` | `gTripwireDefault55Segment6Ids` | Slot 140, the second binding of that model. |
| `D_80090A6C` | `gTripwireDefault56Segment4Ids` | Slot 141 for the corresponding model 56. |
| `D_80090A70` | `gTripwireDefault56Segment6Ids` | Slot 142, the second binding of that model. |
