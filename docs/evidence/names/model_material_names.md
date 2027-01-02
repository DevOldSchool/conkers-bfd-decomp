# Model materials, texture bindings and projection callbacks

[Names and their evidence](README.md)

These US names await review.

The [model effect draw](../../../src/game/effects/model_effects.c) indexes
gModelEffectDrawCallbacks after setting segment 8. All three
callbacks read a 16-bit texture number, an 8-bit segment and a word
at offset four. The word raises the minimum gFlatAssetUsers value
in [flat_asset_load](../../../src/game/system/flat_asset_cache_and_tint.c). The image is
always table entry zero. The count in a list is independent of the
minimum passed to the loader.

For G_IM_FMT_CI the next segment points into the same unpacked asset.
The final 512 bytes hold a palette when size is G_IM_SIZ_8b, otherwise
the code takes the final 32 bytes. See the [SDK constants](../../../lib/libultrare/include/PR/gbi.h).

## Binding a model texture

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15133EEC` | `model_effect_bind_texture` | Loads the first image of the requested texture row, sets its RSP segment and follows a color index image with a palette segment. |
| `func_15133E84` | `model_effect_bind_payload_texture` | Draw slot 0. One binding starts immediately after ModelEffect. |
| `func_15133EB8` | `model_effect_bind_offset_texture` | Draw slot 1. One binding starts four bytes into the payload. |
| `func_15133FD8` | `model_effect_bind_texture_list` | Draw slot 2. The first byte counts bindings at payload offset four. Each result supplies the next display list cursor. |

## Animated model draw hooks

[Animated models](../../../src/game/effects/model_animation_effects.c) select pre-draw
and post-draw callbacks separately. The [pair hook](../../../src/game/ui/money_display.c)
uses the alpha byte at 0x43. The [combined hook](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c)
calls both helpers in sequence. Its existing void declaration and the
two void single-binding callbacks stay as found even though the
callback tables use a cursor result. The [projection initializer](../../../src/game/effects/projection_footsteps_and_sparks.c)
uses half the viewport width and height as its orthographic limits.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D710C` | `animated_model_bind_texture_pair` | Pre-draw slot 1. Sets segment 8 from alpha, binds texture 0xC3 to segments 6 and 7 and allows drawing to proceed. |
| `func_150FB1E8` | `animated_model_bind_ortho_pair` | Pre-draw slot 2 passes the cursor from the texture pair to the orthographic setup. |
| `func_15157F80` | `animated_model_load_ortho` | Pre-draw slot 3. Loads the identity model view and the viewport's orthographic projection and sets the proceed byte. |
| `func_15157FE8` | `animated_model_restore_view` | Post-draw slot 0. Reloads the current projection and multiplies in the current view matrix. |
| `D_8008ADCC` | `gAnimatedModelEffectPostDrawCallbacks` | The postCallback byte selects a hook after the model draw. Its only entry restores the view. |
| `D_800DCC10` | `gEffectOrthoMatrices` | effects_init_projection fills one Mtx per viewport with guOrtho. Pre-draw slot 3 indexes by viewport. |

## Segment 8 render lists

Each [render table](../../../src/game/data/game_data_80082FA0.c) contains
24 pairs of SetOtherMode and EndDisplayList. The names identify the
CPU selection paths. A full alpha table can still contain entries with
depth writes disabled. In [actor_draw_model](../../../src/game/actors/actor_draw_and_pose.c)
modes 3 and 5 take precedence. Mode 3 draws into the
[shadow texture](../../../src/game/rendering/projected_shadows.c). All 24 entries of
that shared table clear Z_CMP and Z_UPD. Some of the bit 0x40 animated
model entries still compare depth.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082FC0` | `gActorFadedRenderLists` | Actor, attachment and reflected attachment draws use this table for alpha below 255. |
| `D_80083140` | `gActorFullAlphaRenderLists` | The same three draws choose this table at full alpha. |
| `D_800832C0` | `gActorNoDepthRenderLists` | Actor modes 3 and 5 bypass the alpha test. Every entry disables both depth comparison and depth update. |
| `D_80083440` | `gAirGaugeFadedRenderLists` | air_gauge_draw selects this table if gAirGauge.alpha is below 255. |
| `D_800835C0` | `gAirGaugeFullAlphaRenderLists` | air_gauge_draw selects this table at full alpha. |
| `D_80083740` | `gModelEffectFadedRenderLists` | Model effect alpha below 255. Also selected by animated models without bit 0x40 if either color has reduced alpha. |
| `D_800838C0` | `gModelEffectFullAlphaRenderLists` | The corresponding full alpha branch. Animated models check both colors. |
| `D_80083A40` | `gAnimatedModelFadedRenderLists` | Animated model bit 0x40 and either alpha below 255. |
| `D_80083BC0` | `gAnimatedModelFullAlphaRenderLists` | Animated model bit 0x40 and both alphas at 255. |
| `D_80083D40` | `gPlacedObjectFadedRenderLists` | placed_object_draw selects this table for alpha below 255. |
| `D_80083EC0` | `gPlacedObjectFullAlphaRenderLists` | placed_object_draw selects this table at full alpha. |
