# Fixed and scaled effect presets

[Names and their evidence](README.md)

These US names await review.

The [three wrappers](../../../src/game/effects/particles/sparks_and_particle_streams.c) pass 28 words
to an empty function. The names describe the arguments they prepare.
The receiver never starts an effect. No caller of the wrappers is known.

The effect prefix follows the [source unit](../boundaries/game/families/game_raw_call_connected_beta_groups.md).
The next function, `spark_emit_outward`, starts immediately after
the receiver at 0x151A11E4. The [debug and ECTS builds](../../beta-evidence.md)
have the same five routines in sequence. The first two each occupy
232 bytes, followed by 444, 24 and 1,400 bytes. The names make no
assumption about which emitter would have used the arguments.

## Preset calls

The [argument study](../matching/game_setup_wrapper_contract.md)
locates the stack words at offsets 0x10 through 0x6C. Tests at the
receiver's return compared all 28 words for both fixed calls and the
scaled call. The incoming pair at 0x88 and 0x8C in the scaled wrapper
is still modelled as a single `EffectPresetScale`. Whether its original
caller passed two floats separately remains unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A0E40` | `effect_forward_fixed_preset` | Passes the first three arguments, 23 constants and the last two arguments. Slots 4, 5, 11 and 18 hold 163.0 and three copies of 2.019. The direct call is at 0x151A0F10. |
| `func_151A0F28` | `effect_forward_fixed_preset_copy` | A separate copy of the first call. Only the load at offset 8 differs. The two addresses, 0x800A8D20 and 0x800A8D24, hold the same float. No different role is known. |
| `func_151A1010` | `effect_forward_scaled_preset` | Computes slot 4 as 250 times the first scale. The second scale sets the values in slots 6, 7, 12 and 13. It supplies the byte and final word in the same positions as both fixed calls. |
| `func_151A11CC` | `effect_preset_noop` | Saves the four incoming registers in their argument slots and returns. The other 24 words are already on the stack. No part of this function consumes the preset. |
