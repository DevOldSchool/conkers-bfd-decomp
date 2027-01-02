# Debris collision and tracking for actor model 0x0D

[Names and their evidence](README.md)

These US names await review.

[The actor death path](../../../src/game/effects/actors/model_0d_death_burst.c)
for model 0x0D requests model effect index 0 with ground and
wall slots set to 1. Follow those slots in the
[model effect tables](../../../src/game/effects/model_effects.c).
The names use the actor's model index. The flying debris uses
a different index into the effect resources.

## Debris motion

[The collision records](../../../src/game/effects/actors/model_0d_debris_hits.c) overlay
[ModelEffect](../../../include/game_effects.h). The word
at 0x140 holds the magnitude of velocity. The ground callback
receives the previous XYZ, height and triangle. The wall one
receives the resolved probe and previous XYZ. Its threshold
uses the difference between the full speed and the absolute vertical
component.

The final ground stage transforms a point 200 units ahead
of the model and adds its position. From then on the three
floats at 0x20 supply the target. The [tracking update](../../../src/game/effects/beam_quad_and_debris_callbacks.c)
compares squared distance with the squared ground offset plus
2500. A speed above 15 and a random bit allow a new launch.
The launch clears the target and switches back to matrix slot 0.

Slot 1 forwards the three integer words at 0x18, 0x1C and 0x2C
as float bits. The [matrix builder](../../../src/game/effects/ground_effects_and_render_helpers.c)
subtracts the position from the target, normalises the difference
and scales the rows. The caller and definition keep their
different declarations.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B89E0` | `model_0d_debris_hit_ground` | Ground callback 1. Breaks up above speed 30, bounces above 15 and otherwise sets a look target and selects the tracking callbacks. |
| `func_150B8F44` | `model_0d_debris_hit_wall` | Wall callback 1. Tests speed minus absolute vertical velocity against 6. Either breaks up or stops horizontal motion at the resolved position. |
| `func_150B963C` | `model_0d_debris_track_conker` | Second update 1. Steers the target toward actor 1. At close range either restarts flight or emits trails and ends the effect. |
| `func_150B9D14` | `model_effect_matrix_look_at_point` | Matrix callback 1 passes the two scale factors, three scale components, position and target to matrix_build_look_along. |
| `D_80088724` | `gDebrisLookTarget` | Tracks the position of gConkerActor with 50 added to Y. Each model closes a fifth of the gap to this point. |
| `D_80088730` | `gDebrisContactActor` | Cached actor with unique ID 1 used for distance and launch velocity. Refreshed separately from gConkerActor. |

## Sounds

[Scene setup](../../../src/game/effects/debris_and_fade_reset.c) resets the
target and finds actor 1. The collision sounds sit beside
the two actor pointers and target in [the shared data](../../../src/game/data/game_data_80088720.c).
Sound 105 is stored with the tracking code.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088734` | `gDebrisBreakSounds` | Both collision callbacks choose between sounds 156 and 157 on the path returning zero. |
| `D_8008873C` | `gDebrisBounceSound` | Sound 161 follows the ground bounce or a wall contact that leaves the model active. |
| `D_80088740` | `gDebrisContactSound` | Sound 105 after the trail burst on close contact with actor 1. |

## Beam and quad callbacks

Check the [beam and quad tables](../../../src/game/effects/quad_and_beam_effects.c).
The timer is at 0x1C in both effects. The short fade record
uses signed bytes at the offsets of the two unsigned alphas.

The growing marks created on contact use beam update 24.
The constructor reserves 0x18 bytes after the 0x110-byte beam
for the ground axes. The growth rate follows at 0x128.
The three creation paths copy eight bytes starting at a
four-byte local growth rate. Only the first float is needed
by beam_effect_grow. The second word has no assigned meaning here.
The standalone drip routine sends the same half width on both axes
to a flat quad with update 2 and a height two above the saved value.
No direct caller is known.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B9560` | `beam_effect_fall_and_stretch` | Beam update 3 grows both dimensions at timer 115 and above. Below 80 it accelerates downward and below 65 it extends the height. |
| `func_150B95FC` | `beam_effect_fade_last_32_ticks` | Second beam update 1 writes eight times the timer to the alpha byte if below 32. |
| `func_150B961C` | `quad_effect_fade_last_64_ticks` | Quad update 2 writes four times the timer to the alpha byte if below 64. |
| `func_150B9D8C` | `drip_sprite_place_quad_on_frame_minus_one` | When the upright sprite frame is -1 this requests a flat texture 4 quad at the sprite X and Z. |
