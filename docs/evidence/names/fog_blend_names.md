# Fog presets, screen color and clip planes

[Names and their evidence](README.md)

These US names await review.

[Level setup](../../../src/game/rendering/level_fog.c)
copies the header to slot zero of nine. The scene preset
selects a fixed slot when present. The per-frame update can
switch to slot six when the header contains -1. A selector
of 0x7C becomes slot one, 0x7D and 0x7F become slot two,
and 0x7E takes the scene preset directly.

## Selection and interpolation

The two signed plane distances at offsets 0xC and 0xE
use the corresponding header value if an endpoint is -1.
The two other halfwords from header offsets 0x3C and 0x40
also pass through interpolation. Their eventual use is unclear.
The preset and fraction flags are named from their writers.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151733E4` | `fog_blend_presets` | Resolves two input indices and interpolates color and six halfwords with 4096 as the denominator. Output -1 selects the live globals. |
| `func_15173994` | `fog_get_scene_preset` | Returns the signed preset byte at offset 0x46 of the scene header. Input selector 0x7E uses it. |
| `func_151738C4` | `fog_update_sky_color` | Without a fixed scene preset, the low camera flag selects preset 6 and its color. Otherwise it restores preset 0 and the scene background. |
| `D_800DD2E0` | `gFogUsesPreset` | Set to 1 for a scene preset other than -1, cleared when the level uses the header copy. |
| `D_800DD2F0` | `gFogBlendFraction` | Receives the interpolation weight even when the result goes into a preset. |

## Live results

[Actor fog](../../../src/game/actors/actor_draw_and_pose.c)
maps both endpoints onto the interval from reciprocal near
to reciprocal far in thousandths. With increasing fog distances
and positive W, the reciprocal of W falls as distance increases.
The start maps to the larger reciprocal. Between the two
endpoints the returned alpha decreases linearly in reciprocal W.

[View setup](../../../src/game/rendering/view_projection.c)
copies the near and far clip values separately. The fog commands
in [actor rendering](../../../src/game/actors/actor_attachments.c)
use the RGB bytes with a separately computed alpha.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DD2E4` | `gFogColor` | The blend writes four bytes. The fog color commands and the camera override use the first three. |
| `D_800DD2EC` | `gFogStart` | Receives the blend of the two fogStart halfwords. Objects at the corresponding reciprocal depth still have full alpha. |
| `D_800DD2E8` | `gFogEnd` | Receives the blend of the two fogEnd halfwords. Alpha reaches zero at this endpoint for the ordinary ordered range. |
| `D_800DD2F2` | `gFogNearPlane` | The blended near distance, converted to float by views_set_clip_planes. |
| `D_800DD2F4` | `gFogFarPlane` | The blended far distance, converted to float by views_set_clip_planes. |
