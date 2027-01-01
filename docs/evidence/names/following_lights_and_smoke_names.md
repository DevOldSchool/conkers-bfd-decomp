# Lights and smoke that follow moving objects

[Names and their evidence](README.md)

These US names await review.

The [swinging lamp constructor](../../../src/game/effects/scenery/swinging_beam_lamp.c)
makes a model, a light on the existing point light and a
flare. Model update 9 stores the swing angle in the first
word after the model. [Matrix slot 4 and light update 7](../../../src/game/effects/scenery/swinging_beam_lamp_matrix.c)
read that same word for rotation around Z.

## Swinging lamp

The light transforms local Y -150 with the same scaled
basis. The flare starts 65 scaled units along that direction
and extends another 500. The reciprocal removes the site
scale from the extension.

The model parameters here span 0x78 bytes. As in other
shorter views, [model_effect_create_with_params](../../../src/game/effects/model_effects.c)
copies 0x7C. The caller also leaves the draw callback
byte unassigned. These original behaviors are unchanged.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AA4E0` | `gSwingingBeamLampPositions` | Six model origins. Zone light slots 17 and 18 choose positions 0 and 1. Slots 51 to 54 use the other four. |
| `D_800AA528` | `gSwingingBeamLampScales` | Scale 1 for the first two sites and 2 for the rest. Sets both model scale factors and the flare dimensions. The light stores the reciprocal. |
| `func_151B9310` | `swinging_beam_lamp_build_matrix` | Writes translation, applies the XZ and Y scales to the rotated basis, then calls matrix_to_fixed with the supplied destination. |

## Projectile light

[The projectile](../../../src/game/weapons/vehicle_and_projectile_effects.c)
passes its three coordinates to light_effect_create_at_pointers.
[Light update 14](../../../src/game/effects/light.c) follows
those pointers and calls the update selected at offset 12
of the payload. The event slot at offset 13 is zero and
its table entry is null.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BD2BC` | `lit_projectile_light_check_owner` | Pointer light update 0 requires an active actor with a matching unique ID. The owner and key follow three position pointers and the callback bytes. |

## Smoke

[The mirrored smoke pair](../../../src/game/weapons/projectile_trails_and_twin_jets.c)
passes the address of the actor key, four bytes into the
local, to blood_spray_create. The two X coordinates
change sign between calls. Each spray uses joint 1,
cycle and shape 4 and power 3. A halfword after each
spray counts ticks for the power calculation.

The emitted sprite stores drag followed by four unused
bytes and an owner record. [The event handler](../../../src/game/weapons/twin_jet_sparks_and_glow.c)
reads the same owner at payload offset 8. The position
test uses the actor ID, while the event uses the saved
unique ID.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BD79C` | `blood_spray_smoke_follow_actor` | Sprite update 19. Copies the owner's position into the offset while interaction is active and the actor ID differs from 255. Always calls sprite_effect_damp. |
| `func_151BE558` | `blood_spray_smoke_event` | Sprite set 7 handles exchanges in both directions on 0x2D. Event zero destroys the sprite on a matching actor pointer or key. |
