# Liquid drop, splat and hit textures

[Names and their evidence](README.md)

These US names await review.

[The liquid routines](../../../src/game/effects/liquids/liquid_effects.c) use
thirteen kinds. For each kind the drop and splat tables hold
callbacks. The hit table holds the source index itself.
The numbers in the names below are indices into
[gTextureSources](../../../src/game/data/game_data_80090150.c).
Each table lists uses found on these three paths. Other effects
can use the same indices.

The [sprite update](../../../src/game/effects/sprite_effects.c) takes a copy
of the previous position. Slot 33 uses it to test for a descent
after applying the wobble. Slot 34 only updates the wobble.
The two size multipliers in the drop payload select ground
marks and water effects. On a bounce the drop can settle
once the reflected vertical speed falls below 0.326.

## Drop selections

liquid_drop_create and liquid_splash_sprite_create call
gLiquidDropTextureCallbacks. Kinds 7 and 8 share one function.
Drop textures 64 and 103 use 70 percent of the requested size.
The drop uses bit 0x10000 to request the lighting lookup.
The [sprite draw path](../../../src/game/effects/sprite_effects.c) tests
that bit before calling light_tint_color_at.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80091538` | `gLiquidTexture17Ids` | Source 17 for drop kind 3, splat kind 3. |
| `D_80090884` | `gLiquidTexture45Ids` | Source 45 for drop kind 5, hit kind 5. |
| `D_80090888` | `gLiquidDropTexture46Ids` | Source 46 for drop kind 5. |
| `D_80090890` | `gLiquidDropTexture48Ids` | Source 48 for drop kind 5. |
| `D_8009089C` | `gLiquidTexture51Ids` | Source 51 for drop kind 5, splat kind 5. |
| `D_800908A0` | `gLiquidDropTexture52Ids` | Source 52 for drop kind 5. |
| `D_80090980` | `gLiquidDropTexture90Ids` | Source 90 for drop kind 4. |
| `D_80090984` | `gLiquidTexture91Ids` | Source 91 for drop kind 4, hit kind 4. |
| `D_800909C4` | `gLiquidDropTexture102Ids` | Source 102 for drop kind 6. 5 frames. |
| `D_800909D8` | `gLiquidTexture103Ids` | Source 103 for drop kind 6, hit kind 6. 5 frames. |
| `D_80090A18` | `gLiquidDropTexture117Ids` | Source 117 for drop kinds 1 and 11. |
| `D_80090A78` | `gLiquidTexture147Ids` | Source 147 for drop kind 3, hit kind 3. |
| `D_80090A80` | `gLiquidTexture149Ids` | Source 149 for drop kinds 7 and 8, hit kind 7. |
| `D_80090A9C` | `gLiquidTexture159Ids` | Source 159 for drop kind 9, hit kind 9. |
| `D_80090AEC` | `gLiquidTexture179Ids` | Source 179 for drop kind 10, splat kind 10, hit kind 10. |

## Splat selections

liquid_splat_create and liquid_splash_create_flat call
gLiquidSplatTextureCallbacks. The selected byte is the low
byte of a word, at offset 3. This includes the fixed value
179 for kind 10, also used by the drop and hit paths.

The optional drip stores position, size, alpha, lighting choice
and kind behind a timed effect. Callback 0x4A reuses the
position as the origin of the next liquid_drop_create call.
Flat splashes reserve 0x18 bytes before the 0x1C bytes of
oscillation state. Their caller passes an event key and
group but the beam creation uses 0xFF and zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090744` | `gLiquidSplatTexture0Ids` | Source 0 for splat kind 0. |
| `D_80090748` | `gLiquidSplatTexture1Ids` | Source 1 for splat kind 0. |
| `D_8009074C` | `gLiquidSplatTexture2Ids` | Source 2 for splat kind 0. |
| `D_800907A4` | `gLiquidSplatTexture8Ids` | Source 8 for splat kind 4. |
| `D_800907A8` | `gLiquidSplatTexture9Ids` | Source 9 for splat kind 4. |
| `D_80090820` | `gLiquidSplatTexture13Ids` | Source 13 for splat kind 5. |
| `D_80090824` | `gLiquidSplatTexture14Ids` | Source 14 for splat kind 5. |
| `D_80091530` | `gLiquidSplatTexture15Ids` | Source 15 for splat kind 3. |
| `D_80091534` | `gLiquidSplatTexture16Ids` | Source 16 for splat kind 3. |
| `D_80090894` | `gLiquidSplatTexture49Ids` | Source 49 for splat kind 5. |
| `D_80090898` | `gLiquidSplatTexture50Ids` | Source 50 for splat kind 5. |
| `D_80090750` | `gLiquidSplatTexture143Ids` | Source 143 for splat kind 1. |
| `D_80090754` | `gLiquidSplatTexture144Ids` | Source 144 for splat kind 1. |
| `D_80090758` | `gLiquidSplatTexture145Ids` | Source 145 for splat kind 1. |
| `D_80090A84` | `gLiquidSplatTexture150Ids` | Source 150 for splat kind 6. |
| `D_80090A88` | `gLiquidSplatTexture151Ids` | Source 151 for splat kind 6. |
| `D_80090A8C` | `gLiquidSplatTexture152Ids` | Source 152 for splat kind 6. |
| `D_80090AA0` | `gLiquidSplatTexture160Ids` | Source 160 for splat kind 9. |
| `D_80090AA4` | `gLiquidSplatTexture161Ids` | Source 161 for splat kind 9. |
| `D_80090AA8` | `gLiquidSplatTexture162Ids` | Source 162 for splat kind 9. |
| `D_80090B08` | `gLiquidSplatTexture185Ids` | Source 185 for splat kind 11. |
| `D_80090B0C` | `gLiquidSplatTexture186Ids` | Source 186 for splat kind 11. |
| `D_80090B10` | `gLiquidSplatTexture187Ids` | Source 187 for splat kind 11. |

## Hit selections

liquid_hit_sprite_create reads gLiquidHitTextures directly.
The separate gLiquidTrailTextures table is for
[motion trails](../../../src/game/effects/trails/trail_motion.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090A1C` | `gLiquidHitTexture118Ids` | Source 118 for hit kinds 1 and 11. |
| `D_80090A20` | `gLiquidHitTexture119Ids` | Source 119 for hit kinds 0 and 8. |
