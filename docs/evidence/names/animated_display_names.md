# Animated model movement, the money caption and the million display

[Names and their evidence](README.md)

These US names await review.

The [animated effect creator](../../../src/game/effects/model_animation_effects.c)
chooses type 0x36, 0x4C for flag 0x10 or 0x5B for flag 0x80.
The latter takes priority. It copies the 0x58-byte descriptor
to 0x10. Offsets 0x13 and 0x14 select pre-draw and post-draw
callbacks. The mask at 0x60 controls visibility when bit 8 is set.

The [attached model](../../../src/game/models/attached_models.c) returns
display lists, the part count and a vertex address at 0x6C, 0x70
and 0x74. [Model loading](../../../src/game/actors/actor_attachments.c) also
supplies header word 4 to the field at 0x78. Its role remains
open. The draw code sends the vertices to segment 1 and reads
the matrix address for segment 3 from the attached model.

## Animated model matrices

[Motion emission](../../../src/game/effects/particle_spread_and_emission.c) selects
primary slot 0 and secondary slot 1. The motion payload starts
at 0x120. It holds three angles and scale, velocity at 0x10,
spin at 0x1C, vertical acceleration at 0x28 and horizontal
damping at 0x2C. The creator copies 0x38 bytes. The movement
code only needs the prefix through the flag byte at 0x30.
The separate transform for secondary slot 5 has a Y scale
at offset 0x10 instead of velocity.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15157860` | `animated_model_set_identity` | Secondary update 0 passes the active buffer at 0x7C plus 64 times the frame index to matrix_identity. |
| `func_15157918` | `animated_model_build_motion_matrix` | Secondary update 1 reads three rotation angles and one uniform scale from the motion payload and takes the position from the effect. |
| `func_15157DEC` | `animated_model_build_matrix` | Builds the rotation, sets the translation and scales the X and Z axes together and the Y axis separately. |
| `func_15157DC8` | `animated_model_build_payload_matrix` | Secondary update 5 passes the transform immediately after AnimatedModelEffect to the matrix builder. |

## Money above an actor

The [actor command](../../../src/game/events/event_actor.c) starts
the [money model and caption](../../../src/game/players/sway_pickup_and_money_effects.c)
together. The caption reads player zero stat 6. Compare the
[HUD](../../../src/game/ui/menu_and_hud_draw.c) for the race stage at
script 0x83 offset 0x64. The caption uses stage plus one.
A missing script state or a result of zero clears the amount.
One or two selects that many thirds. 255 adds 100.

[Caption creation](../../../src/game/ui/captions.c) selects
draw slot 3 and event slot 1. The [draw handler](../../../src/game/ui/money_display.c)
reads a 16-byte payload through the pointer at 0x48. The actor
key is a byte at payload offset four, followed by the amount
at eight and two fade halfwords. The handler's existing fall
through after queuing the text stays in place.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D6BFC` | `actor_create_money_display` | Command 0x78 subcommand 4 creates model 0xA5 and a timed caption with player zero's score adjusted for race progress. |
| `func_151D6E60` | `animated_model_build_money_matrix` | Secondary update 3 follows the actor 120 units above its position. Uses view zero yaw plus 25 and a uniform scale of 0.551. |
| `func_151D7000` | `caption_draw_money` | Caption draw slot 3 validates the actor key and interaction state. Draws the stored amount with a green tint and a timer fade. |
| `D_800AB250` | `gMoneyCaptionText` | The four bytes for the initial string 500 are copied as a word before caption_create sizes the line buffers. |
| `D_800AB254` | `gMoneyCaptionFormat` | Format string with a dollar sign and a signed decimal amount passed to hud_queue_layout_at_current_position. |

## Million display

[Cutscene case 23](../../../src/game/cutscenes/cutscene_events.c) uses
[model 0xA5 and animation set 0x17](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c)
with the same segment pair as the actor display. The digit indices
follow the [lives counter](../../../src/game/players/life_pickup_and_lives_display.c).
The leading texture 206 sits outside the ten digit entries.
The name only depends on the following seven digits.

Each allocation receives a copy of the initial timer after its
fixed fields. The [model](../../../src/game/effects/animated_model_fade.c) and
[screen](../../../src/game/effects/screen/screen_fade_and_joint_fire.c) callbacks use that
value for fade-in. The [screen update](../../../src/game/effects/screen/screen_effects.c)
and animated model update limit the result again near expiry.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FAE18` | `cutscene_create_million_display` | Case 23 creates the same money model and eight screen sprites. The last seven textures give digit 1 and six zeros. |
| `func_150FB188` | `animated_model_build_million_matrix` | Secondary update 4 sets position to (-95, -80, 0), zero rotation and scale 0.3 on each axis. |
| `func_150FB240` | `effect_fade_in_alpha` | While the remaining timer exceeds duration minus fade time, writes elapsed ticks times fade rate to a byte. Otherwise writes 255. |
| `func_150FB29C` | `animated_model_fade_in` | Update slot 3 reads the initial duration from the first payload halfword and fades the model's first alpha. |
| `func_150FB2E0` | `screen_effect_fade_in` | Update slot 14 applies the same fade to the environment alpha of a screen sprite. |
