# Effect cleanup callbacks and the cutscene text option

[Names and their evidence](README.md)

These US names await review.

These three addresses are views into existing US arrays. The symbols label
the columns or element used by the caller. They do not reserve new storage
or change the public types.

## Effect cleanup

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008B4D0` | `gEffectDestroyCallbacks` | At `gEffectTypes + 0x28`, [effect_destroy](../../../src/game/effects/effect_dispatch_and_lifetime.c) reads `EffectClass.destroy` at intervals of 0x34 bytes. For types 2 and up it calls the handler or falls back to `effect_free_later`. One entry points to `electric_arc_free_later`. |
| `D_8008B4D4` | `gEffectReleaseCallbacks` | At `gEffectTypes + 0x2C`, [effect_free_now](../../../src/game/effects/effect_dispatch_and_lifetime.c) uses `EffectClass.release` at the same stride, falling back to `effect_free`. The corresponding electric arc entry calls `electric_arc_free`. |

## Cutscene text

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800E0BF4` | `gCutsceneTextEnabled` | Byte 20 of [gOptions](../../../src/game/ui/menu_and_match_flow.c). A nonzero byte enables the [control event](../../../src/game/cutscenes/cutscene_events.c) path that filters five kinds by language, acquires a text slot and creates or advances a text box. |
