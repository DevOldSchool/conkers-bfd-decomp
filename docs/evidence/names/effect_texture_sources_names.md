# Effect texture sources and air bubble burst

[Names and their evidence](README.md)

These US names await review.

[upright_sprite_init_vertices](../../../src/game/effects/effect_dispatch_and_lifetime.c) gets the
width and height from `gEffectTextureSources[packet->texture]`.
That table holds pointers, including repeat entries and five null slots.
For a concrete load, follow the indexed descriptor in
[ground_decals.c](../../../src/game/effects/ground/ground_decals.c) to
[texture_source_resolve](../../../src/game/rendering/sprite_drawing.c).
An image below 0x10000000 is a resource ID. Otherwise the word points
to a table and the frame selects an ID. The
[records](../../../src/game/data/game_data_80090150.c) and
[TextureSource](../../../include/types.h) give the dimensions, frame
count and format.

The visual names describe the decoded source before any vertex color
or other tint. To check the images, use the runtime resource ID in
[the US texture catalog](../../../scripts/texture_catalog.py).
It maps runtime IDs to the ordinals of nonempty entries. For example,
0x103D is resource 4157 and occupies ordinal 4155. Other resources
such as 0x4B5 have the same number in both systems. The slot numbers
below refer to the effect pointer table. The inline `gTextureSources`
array has a separate numbering scheme.

## Effect table entries

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090358` | `gEffectBrownFragmentBurstTextureIds` | Slot 1. IDs 0xCFD through 0xD02 followed by 0xCF7 through 0xCFC. |
| `D_80090388` | `gEffectBrownFragmentBurstTexture` | Slot 1. Small fragments enlarge across two runs of six frames. |
| `D_800904FC` | `gEffectWhiteGlintTexture` | Slot 2, ID 0x1043. A white shape with a narrow vertical streak and a wider center. |
| `D_8009052C` | `gEffectBrownChipTexture` | Slot 3, ID 0x4BD. Same image as gShotImpactSharedTexture at slot 60. This is a separate record. |
| `D_800905FC` | `gEffectChestnutSpriteTextureIds` | Slot 11. One frame with ID 0x619. |
| `D_80090600` | `gEffectChestnutSpriteTexture` | Slot 11. A brown nut with a pale ridged base. |
| `D_80090620` | `gEffectSpinningStarSpriteTextureIds` | Slot 12. IDs 0x1090 through 0x1094. |
| `D_80090634` | `gEffectSpinningStarSpriteTexture` | Slot 12. Five views of a yellow star turning edge on. |
| `D_80090808` | `gEffectBlueArcSpriteTextureIds` | Slot 15. One frame with ID 0x103D. |
| `D_8009080C` | `gEffectBlueArcSpriteTexture` | Slot 15. The blue arc takes up the top of the frame. |
| `D_800905C0` | `gEffectDarkBlueDropTexture` | Slot 20, ID 0x1C62. Narrow dark blue drop with highlights at the bottom. |
| `D_800905A8` | `gEffectAmberOrbTexture` | Slot 21, ID 0xF85. A rounded amber shape with a highlight near its top. |
| `D_800905B4` | `gEffectLightBlueOrbTexture` | Slot 22, ID 0x103E. Blue outline with a bright center. |
| `D_800905CC` | `gEffectBrownOrbTexture` | Slot 23, ID 0xD0C. A dark brown rounded shape. |
| `D_800905D8` | `gEffectAmberRingTexture` | Slot 24, ID 0xFDE. Amber edge around a dark center. |
| `D_800905E4` | `gEffectYellowOrbTexture` | Slot 25, ID 0xF81. A slanted highlight crosses the yellow shape. |
| `D_800905F0` | `gEffectBlackSpriteMaskTexture` | Slot 26, ID 0x3F4. The intensity is black throughout the nontransparent area. The alpha varies. |
| `D_80090420` | `gEffectWhiteSparkleTexture` | Slot 27, ID 0x52F. Four points extend from the bright center. |
| `D_8009042C` | `gEffectGoldDropsTexture` | Slot 32, ID 0xB05. Three separate round drops. |
| `D_80090438` | `gEffectGoldDropPairTexture` | Slot 33, ID 0xB06. Two of the three drops have joined. |
| `D_80090444` | `gEffectGoldDropStreaksTexture` | Slot 34, ID 0xB07. Two elongated shapes. |
| `D_80090450` | `gEffectOrangeBeamTexture` | Slot 35, ID 0x11FC. A white horizontal line with an orange halo. |
| `D_80090480` | `gEffectGoldSplashTextureIds` | Slot 36. IDs 0xB0B through 0xB0F. |
| `D_80090494` | `gEffectGoldSplashTexture` | Slot 36. A raised center spreads into a splash across five frames. |
| `D_800904C0` | `gEffectGoldVerticalDropTexture` | Slot 37, ID 0xB0A. A round top narrows to a long point below it. |
| `D_800904A0` | `gEffectPaleSplash38TextureIds` | Slot 38. IDs 0xE4C through 0xE50. |
| `D_800904B4` | `gEffectPaleSplash38Texture` | Slot 38. Five frames. Slot 46 has its own table with the same IDs. |
| `D_800904CC` | `gEffectOrangeHorizontalDropTexture` | Slot 39, ID 0xABE. A bright head at the left tapers to the right. |
| `D_8009071C` | `gEffectSilverRedSplashTextureIds` | Slot 40. IDs 0x79E through 0x7A2. |
| `D_80090730` | `gEffectSilverRedSplashTexture` | Slot 40. The liquid spreads out, showing red on its lower edges. |
| `D_8009075C` | `gEffectRedVerticalDropTexture` | Slot 41, ID 0x401. A narrow red streak widens to a bulb at the bottom. |
| `D_800904D8` | `gEffectImpactSparksTexture` | Slot 42, ID 0x681. Short pale rays at the foot of a vertical red streak. |
| `D_800904E4` | `gEffectGreenSpeckleTexture` | Slot 43, ID 0xA9E. Green spots with a soft edge. |
| `D_800904F0` | `gEffectBrownSpeckleTexture` | Slot 44, ID 0x4AC. A brown variant of the pattern in slot 43. |
| `D_80090508` | `gEffectMulticolorPuffTexture` | Slot 45, ID 0x1E30. A cloud with a bright irregular outline and green and orange centers. |
| `D_80090768` | `gEffectPaleSplash46TextureIds` | Slot 46. IDs 0xE4C through 0xE50. |
| `D_8009077C` | `gEffectPaleSplash46Texture` | Slot 46. Five frames. These have the same IDs as slot 38 in the same order. |
| `D_80090788` | `gEffectSilverDropsTextureIds` | Slots 48 and 49. One frame with ID 0x1C27. |
| `D_8009078C` | `gEffectSilverDrops48Texture` | Slot 48. Three silver drops. Slot 49 points to the same ID word. |
| `D_80090798` | `gEffectSilverDrops49Texture` | Slot 49. Separate source record for the image in slot 48. |
| `D_80090710` | `gEffectYellowVerticalDropTexture` | Slot 51, ID 0x1C02. Long yellow drop with a bright tip. |
| `D_800907EC` | `gEffectGreenVerticalDropTexture` | Slot 53, ID 0x102E. Long green drop with highlights at the top. |
| `D_80091834` | `gEffectRedCrosshairTexture` | Slot 54, ID 0x1101. Red circle with four bars and a central dot. |
| `D_80091864` | `gEffectGoldPointedMarkTexture` | Slot 55, ID 0x4C2. Gold ridges coming to a point at the bottom. |
| `D_80091870` | `gEffectGoldRoundMarkTexture` | Slot 56, ID 0x4C1. A circular depression with a bright center. |
| `D_80091888` | `gEffectBrownPointedMarkTexture` | Slot 58, ID 0x4BF. A brown counterpart to slot 55. |
| `D_80091894` | `gEffectBrownRoundMarkTexture` | Slot 59, ID 0x4BE. A dark counterpart to slot 56. |
| `D_800918B8` | `gEffectBluePointedMarkTexture` | Slot 62, ID 0x4C3. A blue variant of the pointed shape. |
| `D_800918C4` | `gEffectBrownStarMarkTexture` | Slot 63, ID 0x4C5. A five-pointed indentation in the round surface. |
| `D_800918D0` | `gEffectSoftDiscTexture` | Slot 64, ID 0x11A9. Intensity decreases from the white center to the black corners. |
| `D_8009184C` | `gEffectWideSilhouetteTexture` | Slot 65, ID 0x443. A broad profile with three horizontal ridges on each side. |
| `D_80091858` | `gEffectTallSilhouetteTexture` | Slot 66, ID 0xEBF. The descriptor specifies 64 by 64. The intensity resource is catalogued as 64 by 128. |
| `D_8009045C` | `gEffectRedBeamTexture` | Slot 67, ID 0x11FE. A red halo around the horizontal line. |
| `D_80090468` | `gEffectBlueBeamTexture` | Slot 68, ID 0x11FD. A blue halo around the horizontal line. |

## Air gauge

In [hud_gauges_timer_and_radar.c](../../../src/game/ui/hud_gauges_timer_and_radar.c) the state 2
countdown sets state 3 and a timer of six. The first loop in
`air_bubbles_draw` preloads this image while drawing states 1 and 2
with `gAirBubbleTexture`. The second loop loads it for state 3 and
randomizes the two flip flags independently.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80091840` | `gAirBubbleBurstTexture` | ID 0x4B5. The final state draws radial strokes in place of the rounded bubble. |

## Unused counterparts

The data unit identifies these records as unread. The comparison
is with the table contents and image layout. It does not establish
a caller for them.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090394` | `gUnusedAirBubbleTexture` | Same twelve bytes as gAirBubbleTexture, including ID 0x4B2. |
| `D_800903A0` | `gUnusedChestnutTexture` | Same 32 by 32 image as slot 11, but ID 0x619 is inline here. |
| `D_800907AC` | `gUnusedLiquidDropTexture102Ids` | Five words equal to the frame IDs at inline source 102, 0x102F through 0x1033. |
| `D_800907C0` | `gUnusedLiquidTexture103Ids` | Five words equal to the frame IDs at inline source 103, 0x1034 through 0x1038. |
| `D_800907D4` | `gUnusedLiquidDropTexture102` | Points to the first unused five-word table. Same dimensions and format as inline source 102. |
| `D_800907E0` | `gUnusedLiquidTexture103` | Points to the second unused table. Same dimensions and format as inline source 103. |
