# Sprite colour selection, size and cutscene flashes

[Names and their evidence](README.md)

These US names await review.

[Sprite creation](../../../src/game/effects/sprite_effects.c) copies 0x70
bytes from the [parameter record](../../../include/game_effects.h)
to offset 0x10. The mode bytes at 0x60 and 0x61 arrive at 0x70
and 0x71. Both the update and draw records agree on the sizes,
position, texture index and frame.

## Colour selection

Follow the arguments from sprite_effect_draw to
[the colour setters](../../../src/game/effects/ground_effects_and_render_helpers.c). With flag
0x10000 set the primitive choice still applies. The environment
RGB comes from light_tint_color_at and its alpha from the sprite.
Mode 6 in both selectors gives zero primitive colour and the
second RGB triple with the sprite alpha as environment colour.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1513137C` | `sprite_effect_get_prim_color` | Returns the four halfwords passed to render_set_prim_color. Selects by the byte at 0x70. |
| `func_15131514` | `sprite_effect_get_env_color` | Selects environment colour by the byte at 0x71. Several cases replicate intensity across all three channels. |
| `func_1513164C` | `sprite_effect_get_colors` | Fills environment colour first and primitive colour second. The caller passes the primitive outputs first. |
| `func_15131814` | `sprite_effect_skip_draw` | Draw slot 3 always returns zero. With flag 0x8000 this returns the display list unchanged. |

## Size and fade

With flag 0x400 the timer must fall below resizeTime before
the size change applies. Flag 0x800 chooses multiplication once
per tick. Otherwise resizeRate times the number of ticks is added.
Flags 0x80000 and 0x100000 restrict which dimensions change.

Slot 38 and [the other pulse](../../../src/game/effects/liquids/actor_liquid_stream.c)
share the phase helper. Their first eight payload bytes have
different layouts. Both subtract a quarter turn before taking
the cosine and use separate horizontal and vertical amplitudes.

[The cutscene commands](../../../src/game/cutscenes/cutscene_events.c) use
two offsets from the first matrix in case 18 and a choice of
eight joints in case 19. The fade reads the old elapsed time
for the size and alpha, increments it by the frame step and
stops only when it exceeds the duration.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15131C84` | `sprite_advance_size_pulse` | Advances two byte phases by signed steps times elapsed ticks before calculating the half sizes. |
| `func_15131D9C` | `sprite_effect_pulse_size` | Update slot 38 takes the two phases and two steps before the base half size and the two amplitudes. |
| `func_15131DEC` | `sprite_effect_update_cutscene_flash` | Update slot 39 scales both half sizes by the square root of elapsed time and subtracts a quadratic term from alpha. |
| `func_15131EE4` | `sprite_effect_create_cutscene_flash` | Cutscene cases 18 and 19 request a white sprite of texture 105 with update slot 39. |
