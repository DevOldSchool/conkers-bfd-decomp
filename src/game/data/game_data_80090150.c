#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80090150-0x80091954 (6,148 bytes, placed
 * with the twelve zero bytes up to 0x80091960).
 * Texture numbers and texture records of the whole game, 404 objects: lists of
 * texture ids, single TextureSource records with their frame tables, the table
 * gTextureSources of 207 records that the effect code indexes with a texture
 * number, and four ResolvedTexture records.
 * Original file unknown. The block stands directly after the placed .data of
 * menu_and_hud_draw, whose last object ends at 0x80090148 and is followed by two
 * zero words, and before the 16 zero bytes at 0x80091960, which are where the
 * .data of controller.o falls in link order. Two readings fit:
 * - It is the rest of menu_and_hud_draw's .data. Then the two zero words at
 *   0x80090148 are variables that nothing reads, not padding.
 * - It is one or several objects that hold only data. Such an object can
 *   begin at any 16-byte address inside the block at which an object starts
 *   (97 of the 404 do), outside gSharedTextureIds, gLevelSegmentTextureIds and gTextureSources.
 * The bytes do not decide, and nothing shows a boundary inside the block: no
 * zero byte in it is padding between objects. The file is one file because the range is one
 * run, not because one object is proven.
 * Read by: 74 units, named in the comments below (73 name a symbol of the
 * block; placed_object_texture_animation reaches it through a pointer of its own table). menu_and_hud_draw takes the
 * addresses of six records (gBootTopImage to gEndPictureIntensityImage) and reads nothing else
 * of the block; an address taken that way looks the same for a global of the
 * same file and for one of another.
 * Limits of the evidence:
 * - 420 bytes have their type from a reader and their count only by fit up to
 *   the next object ("count by fit" below): gPlacedObjectTexturePairs, gCutsceneBoneTextureIds, the
 *   five three-frame tables gMuzzleFlashTextureStart, gRocketSprite96Start, gRocketSprite97Start, gRocketSprite98Start
 *   and gRocketSprite99Start, gTextureSources[189] to [206] with their frame tables
 *   gYellowFlameEyesTextureIds to gDollarSignTextureIds, gTrailMotionTextureIds and gGroundShadowTextureIds.
 * - 156 bytes are read by no code ("not read" below) and are defined because
 *   they lie inside the run: gUnusedHalfClosedEyeTexture, gUnusedSlantedEyeTexture, five words of
 *   gSharedTextureIds, gUnusedBrownSurfaceTexture, gUnusedAirBubbleTexture, gUnusedChestnutTexture,
 *   gUnusedLiquidDropTexture102Ids to gUnusedLiquidTexture103,
 *   gUnusedLavaTextureIds and the last eight bytes of gEffectMode3Texture.
 * - A word that code reads by its own address mostly compiles the same as a
 *   variable and as an array element with a constant index, so the id words
 *   and lists up to gEffectBrownFragmentBurstTextureIds are split where the readers name them. The
 *   code decides three cases: gSharedTextureIds and gLevelSegmentTextureIds are one object each
 *   (units load their address and read at offsets), and the five words that
 *   air_gauge_update reads in gAirGaugeBelow960Texture to gAirGaugeAtLeast480Texture are variables (see the
 *   comment there).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Texture ids of four scene asset lists, each ended by a 0 word. gLevelAssetLists, the pointer table of
 * level_model_and_collision, names them as its entries 4, 1, 2 and 3, and level_load_model passes each id of the scene's list
 * to flat_asset_load until it meets the 0. */
s32 gLevelAssetList4[7] = { 0x1134, 0x1132, 0x1136, 0x5C1, 0x721, 0x71F, 0 };
s32 gLevelAssetList1[6] = { 0x923, 0x924, 0x925, 0x926, 0xBA6, 0 };
s32 gLevelAssetList2[16] = {
    0x923, 0x924, 0x925, 0x926, 0xBA6, 0x125E, 0x1260, 0x1262, 0x1264, 0x1266,
    0x1259, 0x125A, 0x125B, 0x125C, 0x125D, 0,
};
s32 gLevelAssetList3[11] = {
    0x125E, 0x1260, 0x1262, 0x1264, 0x1266, 0x1259, 0x125A, 0x125B, 0x125C, 0x125D,
    0,
};

/* The frame table of gTextureSources[113]. A record whose image word is an address has such a table, one texture
 * id for each frame: texture_source_resolve of sprite_drawing reads table[frame >> 8]. Every u32 array of this file is a
 * frame table. One that a gTextureSources entry points at has the entry's index beside it; the others stand
 * before their records. */
u32 gFlameTexture113Ids[5] = { 0x909, 0x90B, 0x90C, 0x90D, 0x90E };

/* In canyon_rocket_and_objects, placed_object_bind_rotating_texture_pairs uses state->kind to select a row
 * and passes both IDs to flat_asset_load. Two rows fit up to gCutsceneBoneTextureIds. The index is unchecked. */
s32 gPlacedObjectTexturePairs[2][2] = { { 0x692, 0x693 }, { 0x694, 0x695 } };

/* Texture ids that cutscene_handle_control_event of cutscene_events indexes with a byte of its record and stores in a bone's
 * textures. Count by fit: five words reach gAttachment8DBelow100Texture, and the index comes from data. */
s32 gCutsceneBoneTextureIds[5] = { 0x1063, 0x1065, 0x1064, 0x1066, 0x1C0C };

/* Two texture ids that attachment_apply_actor_effects of actor_attachments stores in textures[0]. */
s32 gAttachment8DBelow100Texture = 0x1C0D;
s32 gAttachment8DAtLeast100Texture = 0x1C0E;

/* Both gDinoArenaTextureTables and gVolcanoRaceTextureTables point at these two lists.
 * The readers in dino_arena_texture_swings and multiplayer_volcano_race use indices 0 to 4. */
s32 gArenaRaceTextureFrames0[5] = { 0x125E, 0x1260, 0x1262, 0x1264, 0x1266 };
s32 gArenaRaceTextureFrames1[5] = { 0x1259, 0x125A, 0x125B, 0x125C, 0x125D };

/* Seven texture ids, a variable each. air_gauge_update of hud_gauges_timer_and_radar loads the low halves of five of them into
 * the u16 resource numbers of gAirGauge. Read as elements of one array the function compiles to other code
 * than the ROM's; read as variables it gives the ROM's bytes.
 * gUnusedHalfClosedEyeTexture and gUnusedSlantedEyeTexture have no known reader. They follow the same
 * split as the five others. A larger neighboring object would also fit the bytes. */
s32 gAirGaugeBelow960Texture = 0x791;
s32 gUnusedHalfClosedEyeTexture = 0x793; /* not read */
s32 gAirGaugeAtLeast1200Texture = 0x79A;
s32 gAirGauge960To1199Texture = 0x796;
s32 gUnusedSlantedEyeTexture = 0x797; /* not read */
s32 gAirGaugeBelow480Texture = 0xE41;
s32 gAirGaugeAtLeast480Texture = 0xE49;

/* The texture ids of nine frames: attachment_update_texture_frame of attachment_tiles_smoke_and_beam indexes them with a frame it computes as 0 to
 * 8. */
s32 gAttachmentTextureFrames[9] = { 0xCB2, 0xCB3, 0xCB4, 0xCB5, 0xCB6, 0xCB7, 0xCB8, 0xCB9, 0xCBA };

/* One object of 29 texture ids. level_init_poo_cabin, boiler_room_and_attachment_tiles and fades_flashes_and_wipes load its address and read at offsets
 * up to 0x70. level_init_bronto_cavern, level_init_bronto_throat, bronto_cavern_and_impact_debris, actor_attachments, placed_object_mesh_and_sway, level_init_dino_arena, level_init_volcano_race,
 * level_init_beach_and_volcano_race, level_effect_defaults and level_init_poo_boss_and_u_bend read single elements. Elements 0, 18, 22, 23 and 24 are not read. */
s32 gSharedTextureIds[29] = {
    0xF59, 0x7B0, 0x1141, 0x113E, 0x113F, 0x1140, 0x548, 0x547, 0x102D, 0xA54,
    0xA55, 0xA56, 0x7A4, 0x7A5, 0xECF, 0xED0, 0x730, 0x14B, 0x14C, 0x154,
    0x1FA, 0xFDD, 0x101C, 0x10A1, 0x10A0, 0x609, 0x60A, 0x1C23, 0xCB1,
};

/* Not read: one texture id between the last element of gSharedTextureIds and gHauntedHouseObjectScrollTexture. */
s32 gUnusedBrownSurfaceTexture = 0xD07;

/* The scroll setup in level_init_haunted_house, level_init_haunted_outhouse and level_effect_defaults passes these IDs
 * to texture_scroll_add or texture_scroll_add_to_object. */
s32 gHauntedHouseObjectScrollTexture = 0x3FC;
s32 gHauntedHouseMainScrollTexture = 0x1A8;
s32 gHauntedOuthouseVerticalTexture = 0x182;
s32 gHauntedOuthouseHorizontalTexture = 0x127;
s32 gBeeCavernScrollTexture = 0xB09;

/* One object of 13 texture ids. level_wmp_heist_draw of multiplayer_heist reads elements 0 to 4 and level_w2_harbour_draw of
 * harbour_draw_and_yaw elements 8 to 12, both from the object's address. Elements 5 to 7 are a list of
 * gPlacedObjectTextureSequences,
 * the table placed_object_texture_animation reads. */
s32 gLevelSegmentTextureIds[13] = {
    0x60B, 0x60C, 0x60D, 0x16C, 0xC7D, 0x102, 0x103, 0x104, 0x766, 0x767,
    0x768, 0x769, 0x76A,
};

/* Single texture records, each after its frame table if its image is a table. gEffectTextureSources, the pointer table
 * of effect_dispatch_and_lifetime, names 50 of the records from here to gEffectBlueArcSpriteTexture
 * and 13 more from gEffectRedCrosshairTexture; the comments say who reads the others. */
u32 gEffectBrownFragmentBurstTextureIds[12] = {
    0xCFD, 0xCFE, 0xCFF, 0xD00, 0xD01, 0xD02, 0xCF7, 0xCF8, 0xCF9, 0xCFA,
    0xCFB, 0xCFC,
};
TextureSource gEffectBrownFragmentBurstTexture = { { (u32)gEffectBrownFragmentBurstTextureIds }, 12, 0, 44, 44, 0, 2 };

/* Not read: two records that no instruction and no data word names. The first has the same bytes as
 * gAirBubbleTexture. */
TextureSource gUnusedAirBubbleTexture = { { 0x4B2 }, 1, 0, 32, 32, 5, 2 };
TextureSource gUnusedChestnutTexture = { { 0x619 }, 1, 0, 32, 32, 0, 2 };

/* A resolved texture that flare_draw_sprites of flare_sprites passes to texture_load_resolved. */
ResolvedTexture gLensFlareTexture = { 0xBB5, 64, 64, 4, 1, 0, 0 };

/* Drawn by slingshot_draw_bands of slingshot_bands. */
u32 gSlingshotBandTextureIds[1] = { 0x50D };
TextureSource gSlingshotBandTexture = { { (u32)gSlingshotBandTextureIds }, 1, 0, 32, 16, 0, 2 };

/* gEffectTextureSources includes both. liquid_stream_create selects gPullStreamDropTexture for the pull targets.
 * air_bubbles_draw uses gAirBubbleTexture. */
TextureSource gPullStreamDropTexture = { { 0x714 }, 1, 0, 16, 16, 3, 1 };
TextureSource gAirBubbleTexture = { { 0x4B2 }, 1, 0, 32, 32, 5, 2 };

/* expanding_quad_draw_setup selects gExpandingQuadTexture.
 * The boiler lift streams use gBoilerStreamDropTexture. */
u32 gExpandingQuadTextureIds[5] = { 0x910, 0x911, 0x912, 0x913, 0x914 };
TextureSource gExpandingQuadTexture = { { (u32)gExpandingQuadTextureIds }, 5, 0, 32, 32, 0, 3 };
u32 gBoilerStreamDropTextureIds[5] = { 0xFD3, 0xFD4, 0xFD5, 0xFD6, 0xFD7 };
TextureSource gBoilerStreamDropTexture = { { (u32)gBoilerStreamDropTextureIds }, 5, 0, 32, 32, 0, 3 };

/* The flame jet and character flamethrower share gFlameJetParticleTexture. The shot impact path uses
 * gShotImpactKind8Texture. moving_effect_draw tests the source pointer against gPuffTexture. */
TextureSource gEffectWhiteSparkleTexture = { { 0x52F }, 1, 0, 16, 16, 3, 1 };
TextureSource gEffectGoldDropsTexture = { { 0xB05 }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectGoldDropPairTexture = { { 0xB06 }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectGoldDropStreaksTexture = { { 0xB07 }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectOrangeBeamTexture = { { 0x11FC }, 1, 0, 64, 16, 0, 3 };
TextureSource gEffectRedBeamTexture = { { 0x11FE }, 1, 0, 64, 16, 0, 3 };
TextureSource gEffectBlueBeamTexture = { { 0x11FD }, 1, 0, 64, 16, 0, 3 };
TextureSource gDripSpriteTexture = { { 0x105D }, 1, 0, 16, 64, 0, 3 };
u32 gEffectGoldSplashTextureIds[5] = { 0xB0B, 0xB0C, 0xB0D, 0xB0E, 0xB0F };
TextureSource gEffectGoldSplashTexture = { { (u32)gEffectGoldSplashTextureIds }, 5, 0, 32, 32, 0, 3 };
u32 gEffectPaleSplash38TextureIds[5] = { 0xE4C, 0xE4D, 0xE4E, 0xE4F, 0xE50 };
TextureSource gEffectPaleSplash38Texture = { { (u32)gEffectPaleSplash38TextureIds }, 5, 0, 32, 32, 0, 3 };
TextureSource gEffectGoldVerticalDropTexture = { { 0xB0A }, 1, 0, 16, 64, 0, 3 };
TextureSource gEffectOrangeHorizontalDropTexture = { { 0xABE }, 1, 0, 32, 16, 0, 3 };
TextureSource gEffectImpactSparksTexture = { { 0x681 }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectGreenSpeckleTexture = { { 0xA9E }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectBrownSpeckleTexture = { { 0x4AC }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectWhiteGlintTexture = { { 0x1043 }, 1, 0, 32, 32, 3, 1 };
TextureSource gEffectMulticolorPuffTexture = { { 0x1E30 }, 1, 0, 32, 32, 0, 3 };
TextureSource gFlameJetParticleTexture = { { 0xBA6 }, 1, 0, 16, 16, 0, 3 };
TextureSource gShotImpactKind8Texture = { { 0x1C2B }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectBrownChipTexture = { { 0x4BD }, 1, 0, 16, 16, 5, 2 };
u32 gPuffTextureIds[1] = { 0x721 };
TextureSource gPuffTexture = { { (u32)gPuffTextureIds }, 1, 0, 32, 32, 3, 1 };

/* gTripleStripTexture is the record triple_strip_draw_setup of triple_strips selects. The five after it are drawn by text_boxes,
 * which also reads the width and height of gSpeechBubbleTextures and gSpeechTailTexture. gSpeechBubbleTextures is a table of one: six of
 * the 13 reads of its width and height give the ROM's code only as elements of an array, and the other
 * seven do so as well. gSpeechTailTexture gives the ROM's code only as a single record. */
u32 gTripleStripTextureIds[1] = { 0x10B3 };
TextureSource gTripleStripTexture = { { (u32)gTripleStripTextureIds }, 1, 0, 64, 32, 4, 1 };
u32 gSpeechBubbleTextureIds[1] = { 0x1047 };
TextureSource gSpeechBubbleTextures[1] = { { { (u32)gSpeechBubbleTextureIds }, 1, 0, 64, 64, 3, 1 } };
u32 gThoughtBubbleTextureIds[1] = { 0x1048 };
TextureSource gThoughtBubbleTexture = { { (u32)gThoughtBubbleTextureIds }, 1, 0, 64, 64, 3, 1 };
u32 gSpeechTailTextureIds[1] = { 0x1049 };
TextureSource gSpeechTailTexture = { { (u32)gSpeechTailTextureIds }, 1, 0, 16, 16, 3, 1 };
u32 gThoughtDotTextureIds[1] = { 0x104A };
TextureSource gThoughtDotTexture = { { (u32)gThoughtDotTextureIds }, 1, 0, 16, 16, 3, 1 };
u32 gTallSpeechTailTextureIds[1] = { 0x4B4 };
TextureSource gTallSpeechTailTexture = { { (u32)gTallSpeechTailTextureIds }, 1, 0, 16, 32, 3, 1 };

/* Named by gEffectTextureSources. */
TextureSource gEffectAmberOrbTexture = { { 0xF85 }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectLightBlueOrbTexture = { { 0x103E }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectDarkBlueDropTexture = { { 0x1C62 }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectBrownOrbTexture = { { 0xD0C }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectAmberRingTexture = { { 0xFDE }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectYellowOrbTexture = { { 0xF81 }, 1, 0, 16, 16, 0, 3 };
TextureSource gEffectBlackSpriteMaskTexture = { { 0x3F4 }, 1, 0, 64, 64, 3, 1 };
u32 gEffectChestnutSpriteTextureIds[1] = { 0x619 };
TextureSource gEffectChestnutSpriteTexture = { { (u32)gEffectChestnutSpriteTextureIds }, 1, 0, 32, 32, 0, 2 };

/* Drawn by tumbling_strip_load_frame of tumbling_strips. */
u32 gTumblingStripTextureIds[2] = { 0xBAE, 0xBAC };
TextureSource gTumblingStripTexture = { { (u32)gTumblingStripTextureIds }, 2, 0, 32, 44, 2, 1 };

/* Named by gEffectTextureSources. The four tables at gSwarmLargeProjectionIds stand before their four records. */
u32 gEffectSpinningStarSpriteTextureIds[5] = { 0x1090, 0x1091, 0x1092, 0x1093, 0x1094 };
TextureSource gEffectSpinningStarSpriteTexture = { { (u32)gEffectSpinningStarSpriteTextureIds }, 5, 0, 16, 16, 0, 2 };
u32 gSwarmLargeProjectionIds[2] = { 0x3B4, 0x3B3 };
u32 gSwarmMediumProjectionIds[2] = { 0x3AC, 0x3AB };
u32 gSwarmNonnegativeSideIds[2] = { 0x3B2, 0x3B1 };
u32 gSwarmNegativeSideIds[2] = { 0x3AE, 0x3AD };
TextureSource gSwarmMediumProjectionTexture = { { (u32)gSwarmMediumProjectionIds }, 2, 0, 32, 32, 2, 0 };
TextureSource gSwarmLargeProjectionTexture = { { (u32)gSwarmLargeProjectionIds }, 2, 0, 32, 32, 2, 0 };
TextureSource gSwarmNonnegativeSideTexture = { { (u32)gSwarmNonnegativeSideIds }, 2, 0, 32, 32, 2, 0 };
TextureSource gSwarmNegativeSideTexture = { { (u32)gSwarmNegativeSideIds }, 2, 0, 32, 32, 2, 0 };
TextureSource gRainDropTexture = { { 0x1C28 }, 1, 0, 16, 64, 0, 3 };
u32 gSplashSpriteTextureIds[10] = { 0xE5E, 0xE64, 0xE65, 0xE66, 0xE67, 0xE5F, 0xE60, 0xE61, 0xE62, 0xE63 };
TextureSource gSplashSpriteTexture = { { (u32)gSplashSpriteTextureIds }, 10, 0, 16, 16, 4, 1 };
u32 gRadialSpriteDecalTextureIds[10] = { 0xED9, 0xEDF, 0xEE0, 0xEE1, 0xEE2, 0xEDA, 0xEDB, 0xEDC, 0xEDD, 0xEDE };
TextureSource gRadialSpriteDecalTexture = { { (u32)gRadialSpriteDecalTextureIds }, 10, 0, 64, 64, 4, 1 };
TextureSource gDeathDripBurstTexture = { { 0x1C03 }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectYellowVerticalDropTexture = { { 0x1C02 }, 1, 0, 16, 64, 0, 3 };
u32 gEffectSilverRedSplashTextureIds[5] = { 0x79E, 0x79F, 0x7A0, 0x7A1, 0x7A2 };
TextureSource gEffectSilverRedSplashTexture = { { (u32)gEffectSilverRedSplashTextureIds }, 5, 0, 32, 32, 0, 3 };

/* Frame tables of eight gTextureSources entries. */
u32 gDebrisGroundTexture4Ids[1] = { 0x79B }; /* [4] */
u32 gWhiteShardTextureIds[1] = { 0x79C }; /* [5] */
u32 gLiquidSplatTexture0Ids[1] = { 0x3FE }; /* [0] */
u32 gLiquidSplatTexture1Ids[1] = { 0x3FF }; /* [1] */
u32 gLiquidSplatTexture2Ids[1] = { 0x400 }; /* [2] */
u32 gLiquidSplatTexture143Ids[1] = { 0xE51 }; /* [143] */
u32 gLiquidSplatTexture144Ids[1] = { 0xE52 }; /* [144] */
u32 gLiquidSplatTexture145Ids[1] = { 0xE53 }; /* [145] */

/* Named by gEffectTextureSources. gEffectSilverDrops48Texture and gEffectSilverDrops49Texture share one frame table. */
TextureSource gEffectRedVerticalDropTexture = { { 0x401 }, 1, 0, 16, 64, 0, 3 };
u32 gEffectPaleSplash46TextureIds[5] = { 0xE4C, 0xE4D, 0xE4E, 0xE4F, 0xE50 };
TextureSource gEffectPaleSplash46Texture = { { (u32)gEffectPaleSplash46TextureIds }, 5, 0, 32, 32, 0, 3 };
u32 gEffectSilverDropsTextureIds[1] = { 0x1C27 };
TextureSource gEffectSilverDrops48Texture = { { (u32)gEffectSilverDropsTextureIds }, 1, 0, 32, 32, 0, 3 };
TextureSource gEffectSilverDrops49Texture = { { (u32)gEffectSilverDropsTextureIds }, 1, 0, 32, 32, 0, 3 };

/* Frame tables of two gTextureSources entries. */
u32 gLiquidSplatTexture8Ids[1] = { 0x544 }; /* [8] */
u32 gLiquidSplatTexture9Ids[1] = { 0x545 }; /* [9] */

/* Not read: two records of five frames with their frame tables. No instruction and no data word names the
 * records. The same ten ids are the frame tables of gTextureSources[102] and [103]. */
u32 gUnusedLiquidDropTexture102Ids[5] = { 0x102F, 0x1030, 0x1031, 0x1032, 0x1033 };
u32 gUnusedLiquidTexture103Ids[5] = { 0x1034, 0x1035, 0x1036, 0x1037, 0x1038 };
TextureSource gUnusedLiquidDropTexture102 = { { (u32)gUnusedLiquidDropTexture102Ids }, 5, 0, 32, 32, 0, 3 };
TextureSource gUnusedLiquidTexture103 = { { (u32)gUnusedLiquidTexture103Ids }, 5, 0, 32, 32, 0, 3 };

/* Named by gEffectTextureSources; moving_effect_draw compares a source with gBlueEnvMovingTexture. */
TextureSource gEffectGreenVerticalDropTexture = { { 0x102E }, 1, 0, 16, 64, 0, 3 };
u32 gBlueEnvMovingTextureIds[1] = { 0x103C };
TextureSource gBlueEnvMovingTexture = { { (u32)gBlueEnvMovingTextureIds }, 1, 0, 32, 32, 4, 1 };
u32 gEffectBlueArcSpriteTextureIds[1] = { 0x103D };
TextureSource gEffectBlueArcSpriteTexture = { { (u32)gEffectBlueArcSpriteTextureIds }, 1, 0, 16, 16, 5, 2 };

/* Frame tables of gTextureSources entries, with the entry's index beside each. */
u32 gBlastDustTextureIds[1] = { 0x721 }; /* [22] */
u32 gGoldSpeckledBeadTextureIds[1] = { 0xD93 }; /* [37] */
u32 gLiquidSplatTexture13Ids[1] = { 0x1C26 }; /* [13] */
u32 gLiquidSplatTexture14Ids[1] = { 0x1C27 }; /* [14] */
u32 gGoldBeadTextureIds[1] = { 0xF80 }; /* [10] */
u32 gBrownOrbTextureIds[1] = { 0xD0C }; /* [11] */
u32 gAmberRingTextureIds[1] = { 0xFDE }; /* [12] */
u32 gPullStreamRibbonTextureIds[1] = { 0x4A9 }; /* [24] */
u32 gBoilerStreamRibbonTextureIds[1] = { 0xFDB }; /* [25] */
u32 gLiquidColumnTextureIds1[1] = { 0xE36 }; /* [26] */
u32 gEmptySlot32TextureIds[1] = { 0x4B8 }; /* [32] */
u32 gBranchingCrackTextureIds[1] = { 0x4B9 }; /* [33] */
u32 gThreeWayCrackTextureIds[1] = { 0x4BA }; /* [34] */
u32 gRadialCracksTextureIds[1] = { 0x4BB }; /* [35] */
u32 gConcentricCracksTextureIds[1] = { 0x4BC }; /* [36] */
u32 gImpactRingSpriteTextureIds[1] = { 0x4C0 }; /* [38] */
u32 gYellowSplatTextureIds[1] = { 0x1C03 }; /* [18] */
u32 gFlameColumnParticleTextureIds[1] = { 0xBA6 }; /* [40] */
u32 gGroundDustTextureIds[1] = { 0x721 }; /* [41] */
u32 gGunSmokeTextureIds[1] = { 0x71F }; /* [108] */
u32 gHeavyFootstepTextureIds[3] = { 0x931, 0x932, 0x933 }; /* [42] */
u32 gSparkingWallSpriteTextureIds[1] = { 0x1042 }; /* [43] */
u32 gElectricArcTextureIds[1] = { 0x753 }; /* [44] */
u32 gLinkedTrailTextureIds[1] = { 0xB39 }; /* [120] */
u32 gParticleRampTextureIds[1] = { 0x78A }; /* [39] */
u32 gLiquidTexture45Ids[1] = { 0x1C2B }; /* [45] */
u32 gLiquidDropTexture46Ids[1] = { 0x1C2D }; /* [46] */
u32 gBubbleSpriteTextureIds[1] = { 0x4B3 }; /* [47] */
u32 gLiquidDropTexture48Ids[1] = { 0x185 }; /* [48] */
u32 gLiquidSplatTexture49Ids[1] = { 0x187 }; /* [49] */
u32 gLiquidSplatTexture50Ids[1] = { 0x188 }; /* [50] */
u32 gLiquidTexture51Ids[1] = { 0x189 }; /* [51] */
u32 gLiquidDropTexture52Ids[1] = { 0x18A }; /* [52] */
u32 gWhiteHorizontalStreakTextureIds[1] = { 0x183 }; /* [53] */
u32 gRopeLineTextureIds[1] = { 0x184 }; /* [54] */
u32 gGroundGlowTextureIds[20] = {
    0xED9, 0xED9, 0xEDF, 0xEDF, 0xEE0, 0xEE0, 0xEE1, 0xEE1, 0xEE2, 0xEE2,
    0xEDA, 0xEDA, 0xEDB, 0xEDB, 0xEDC, 0xEDC, 0xEDD, 0xEDD, 0xEDE, 0xEDE,
}; /* [56] */
u32 gTrailStripTextureIds[1] = { 0x1C2C }; /* [57] */
u32 gBloodSplatTexture58Ids[1] = { 0xFAE }; /* [58] */
u32 gBloodSplatTexture59Ids[1] = { 0xFAF }; /* [59] */
u32 gBloodSplatTexture60Ids[1] = { 0xFB0 }; /* [60] */
u32 gBloodSplatTexture61Ids[1] = { 0xFB1 }; /* [61] */
u32 gJointSprayTexture62Ids[1] = { 0x40A }; /* [62] */
u32 gLongRedDropTextureIds[1] = { 0x403 }; /* [63] */
u32 gZoneDarkSpriteSmallTextureIds[1] = { 0x408 }; /* [64] */
u32 gBulletBeamTextureIds[1] = { 0x11FE }; /* [65] */
u32 gColoredTrailTextureIds[1] = { 0x1041 }; /* [66] */
u32 gImpactRingTextureIds[1] = { 0xDC5 }; /* [67] */
u32 gConcentricCracks68TextureIds[1] = { 0xA68 }; /* [68] */
u32 gForkedCrack69TextureIds[1] = { 0xA66 }; /* [69] */
u32 gForkedCrack70TextureIds[1] = { 0xA67 }; /* [70], [71] */
u32 gForkedCrack72TextureIds[1] = { 0xA63 }; /* [72] */
u32 gForkedCrack73TextureIds[1] = { 0xA64 }; /* [73] */
u32 gForkedCrack74TextureIds[1] = { 0xA65 }; /* [74] */
u32 gBugaGroundTexture75Ids[1] = { 0x1272 }; /* [75] */
u32 gBugaGroundTexture76Ids[1] = { 0x1271 }; /* [76] */
u32 gGroundImpactTexture77Ids[1] = { 0x126F }; /* [77] */
u32 gGroundImpactTexture78Ids[1] = { 0x1270 }; /* [78] */
u32 gScorchMarkTextureIds[1] = { 0x4E5 }; /* [79] */
u32 gDinosaurGroundTextureIds[1] = { 0x6B9 }; /* [80] */
u32 gStompQuadTexture81Ids[1] = { 0x126A }; /* [81] */
u32 gStompQuadTexture82Ids[1] = { 0x126B }; /* [82] */
u32 gStompQuadTexture83Ids[1] = { 0x126C }; /* [83] */
u32 gStompQuadTexture84Ids[1] = { 0x126D }; /* [84] */
u32 gBloodGroundQuadTextureIds[1] = { 0xB30 }; /* [85] */
u32 gActorPairStrandTextureIds[1] = { 0xAD0 }; /* [86] */
u32 gJointStrandTextureIds[1] = { 0xE27 }; /* [127] */
u32 gFadingBeamTextureIds[1] = { 0x617 }; /* [87] */
u32 gZoneDarkSpriteLargeTextureIds[1] = { 0x407 }; /* [88] */
u32 gTripwireBeamTextureIds[1] = { 0xB97 }; /* [89] */
u32 gLiquidDropTexture90Ids[1] = { 0x542 }; /* [90] */
u32 gLiquidTexture91Ids[1] = { 0x543 }; /* [91] */
u32 gBulletHoleTextureIds[1] = { 0xA5A }; /* [92] */
u32 gSightCorner93TextureIds[1] = { 0xFEE }; /* [93] */
u32 gSightCorner101TextureIds[1] = { 0xFF0 }; /* [101] */
u32 gSightZoomMarkerTextureIds[1] = { 0xFF2 }; /* [153] */
u32 gSightYawScaleTextureIds[1] = { 0xFF3 }; /* [154] */
u32 gSightPitchScaleTextureIds[1] = { 0xFF4 }; /* [155] */

/* gTextureSources[95] through [99] each have three frames. The five tables start at gMuzzleFlashTextureStart
 * and at gRocketSprite96Start through gRocketSprite99Start, four or eight bytes apart. They overlap each other and
 * the words that entries 128, 100 and 114 point at. The nine words before gSightCorner115TextureIds are split
 * at each referenced address. The one-word array lengths for those five tables are by fit. */
u32 gMuzzleFlashTextureStart[1] = { 0x3CF }; /* [95] */
u32 gGunfireScreenTextureIds[1] = { 0x3D0 }; /* [128] */
u32 gRocketSprite96Start[1] = { 0x923 }; /* [96] */
u32 gRocketSprite97Start[1] = { 0x924 }; /* [97] */
u32 gRocketSprite98Start[1] = { 0x925 }; /* [98] */
u32 gRocketSprite99Start[1] = { 0x926 }; /* [99] */
u32 gSightDotTextureIds[1] = { 0x1013 }; /* [100] */
u32 gSightCorner114TextureIds[1] = { 0xD1A }; /* [114] */
u32 gSightCorner115TextureIds[1] = { 0xD1B }; /* [115] */

/* Frame tables of gTextureSources entries, continued. */
u32 gLiquidDropTexture102Ids[5] = { 0x102F, 0x1030, 0x1031, 0x1032, 0x1033 }; /* [102] */
u32 gLiquidTexture103Ids[5] = { 0x1034, 0x1035, 0x1036, 0x1037, 0x1038 }; /* [103] */
u32 gZoneFlareTexture104Ids[1] = { 0x11F }; /* [104] */
u32 gExpressionFlareTextureIds[1] = { 0x173 }; /* [105] */
u32 gGroundBeamTextureIds[1] = { 0xFD8 }; /* [106] */
u32 gFlameColumnTextureIds[1] = { 0x916 }; /* [107] */
u32 gGoldPointedMarkTextureIds[1] = { 0x4C2 }; /* [109] */
u32 gBrownPointedMarkTextureIds[1] = { 0x4BF }; /* [110] */
u32 gGoldRoundMarkTextureIds[1] = { 0x4C1 }; /* [111] */
u32 gBrownRoundMarkTextureIds[1] = { 0x4BE }; /* [112] */
u32 gRedArcPairTextureIds[3] = { 0x1DF, 0x1DD, 0x1DE }; /* [116] */
u32 gLiquidDropTexture117Ids[1] = { 0xE4A }; /* [117] */
u32 gLiquidHitTexture118Ids[1] = { 0xE4B }; /* [118] */
u32 gLiquidHitTexture119Ids[1] = { 0x406 }; /* [119] */
u32 gTargetRingTextureIds[1] = { 0xDD0 }; /* [121] */
u32 gSlowBulletBeamTextureIds[1] = { 0xC80 }; /* [122] */
u32 gSightSideReadyTextureIds[1] = { 0x3D1 }; /* [123] */
u32 gSightSideShotTextureIds[1] = { 0x3D2 }; /* [124] */
u32 gGrayGradientTextureIds[1] = { 0x11D6 }; /* [125] */
u32 gZoneFlareTexture126Ids[1] = { 0x235 }; /* [126] */
u32 gBlueStripedConeTextureIds[1] = { 0x1C47 }; /* [129] */
u32 gGreenStripedConeTextureIds[1] = { 0x1C48 }; /* [130] */
u32 gRedStripedConeTextureIds[1] = { 0x1C49 }; /* [131] */
u32 gYellowStripedConeTextureIds[1] = { 0x1C4A }; /* [132] */
u32 gBankBulletHoleTextureIds[1] = { 0xC82 }; /* [133] */
u32 gDamageSmokeTextureIds[1] = { 0xDD4 }; /* [134] */
u32 gTripwireBlue55Segment4Ids[1] = { 0xB98 }; /* [135] */
u32 gTripwireBlue55Segment6Ids[1] = { 0xB99 }; /* [136] */
u32 gTripwireBlue56Segment4Ids[1] = { 0xB9A }; /* [137] */
u32 gTripwireBlue56Segment6Ids[1] = { 0xB9B }; /* [138] */
u32 gTripwireDefault55Segment4Ids[1] = { 0xBA1 }; /* [139] */
u32 gTripwireDefault55Segment6Ids[1] = { 0xBA2 }; /* [140] */
u32 gTripwireDefault56Segment4Ids[1] = { 0xBA3 }; /* [141] */
u32 gTripwireDefault56Segment6Ids[1] = { 0xBA4 }; /* [142] */
u32 gAimedStreamTextureIds[1] = { 0x1C3D }; /* [146] */
u32 gLiquidTexture147Ids[1] = { 0x1C60 }; /* [147] */
u32 gLightningBeamTextureIds[1] = { 0x1BF7 }; /* [148] */
u32 gLiquidTexture149Ids[1] = { 0x3B5 }; /* [149] */
u32 gLiquidSplatTexture150Ids[1] = { 0x1039 }; /* [150] */
u32 gLiquidSplatTexture151Ids[1] = { 0x103A }; /* [151] */
u32 gLiquidSplatTexture152Ids[1] = { 0x103B }; /* [152] */
u32 gSightVerticalMarkTextureIds[1] = { 0x1197 }; /* [156] */
u32 gSightHorizontalMarkTextureIds[1] = { 0x1198 }; /* [157] */
u32 gSightDiagonalMarkTextureIds[1] = { 0x1127 }; /* [158] */
u32 gLiquidTexture159Ids[1] = { 0x538 }; /* [159] */
u32 gLiquidSplatTexture160Ids[1] = { 0x539 }; /* [160] */
u32 gLiquidSplatTexture161Ids[1] = { 0x53A }; /* [161] */
u32 gLiquidSplatTexture162Ids[1] = { 0x53B }; /* [162] */
u32 gBrownVerticalDropTextureIds[1] = { 0x53C }; /* [163] */
u32 gDripBeamTexture164Ids[1] = { 0x1C02 }; /* [164] */
u32 gWhiteVerticalDropTextureIds[1] = { 0x7A3 }; /* [165] */
u32 gRedVerticalDropTextureIds[1] = { 0x401 }; /* [166] */
u32 gBlueVerticalDropTextureIds[1] = { 0x105D }; /* [167] */
u32 gDripBeamTexture168Ids[1] = { 0xE40 }; /* [168] */
u32 gDripBeamTexture169Ids[1] = { 0x1C5F }; /* [169] */
u32 gDripBeamTexture170Ids[1] = { 0xD3B }; /* [170] */
u32 gViewDropTextureIds[1] = { 0xB0A }; /* [171] */
u32 gDripBeamTexture172Ids[1] = { 0xFD8 }; /* [172] */
u32 gDripBeamTexture173Ids[1] = { 0xBA7 }; /* [173] */
u32 gDripBeamTexture174Ids[1] = { 0x102E }; /* [174] */
u32 gDripBeamTexture175Ids[1] = { 0x4AA }; /* [175] */
u32 gDripBeamTexture176Ids[1] = { 0x403 }; /* [176] */
u32 gDripBeamTexture177Ids[1] = { 0x53C }; /* [177] */
u32 gDripBeamTexture178Ids[1] = { 0xE34 }; /* [178] */
u32 gLiquidTexture179Ids[1] = { 0xE35 }; /* [179] */
u32 gSightSingleSpriteTextureIds[1] = { 0xD0E }; /* [180] */
u32 gSightPanelTexture181Ids[1] = { 0xAFA }; /* [181] */
u32 gSightPanelTexture182Ids[1] = { 0xAFB }; /* [182] */
u32 gSightPanelTexture183Ids[1] = { 0xAFC }; /* [183] */
u32 gSightPanelTexture184Ids[1] = { 0xAFD }; /* [184] */
u32 gMissileSmokeTextureIds[1] = { 0x549 }; /* [31] */
u32 gLiquidSplatTexture185Ids[1] = { 0xB05 }; /* [185] */
u32 gLiquidSplatTexture186Ids[1] = { 0xB06 }; /* [186] */
u32 gLiquidSplatTexture187Ids[1] = { 0xB07 }; /* [187] */
u32 gGroundTrackTextureIds[1] = { 0x6C5 }; /* [188] */

/* Frame tables of gTextureSources[189] to [206]. Those entries are in the table by fit only, and so are these. */
u32 gYellowFlameEyesTextureIds[1] = { 0x10DF }; /* [189] */
u32 gCanyonBeamTextureIds[1] = { 0x4FC }; /* [190] */
u32 gCanyonSlowBeamTextureIds[1] = { 0x4FD }; /* [191] */
u32 gLiquidColumnTextureIds2[1] = { 0x405 }; /* [192] */
u32 gCutsceneMarkerTextureIds[1] = { 0xE28 }; /* [193] */
u32 gAngledEyePairTextureIds[1] = { 0x506 }; /* [194] */
u32 gRoundEyePairTextureIds[1] = { 0x508 }; /* [195] */
u32 gHudDigit0FrameIds[1] = { 0x8B2 }; /* [196] */
u32 gHudDigit1FrameIds[1] = { 0x890 }; /* [197] */
u32 gHudDigit2FrameIds[1] = { 0x8AB }; /* [198] */
u32 gHudDigit3FrameIds[1] = { 0x8A8 }; /* [199] */
u32 gHudDigit4FrameIds[1] = { 0x882 }; /* [200] */
u32 gHudDigit5FrameIds[1] = { 0x881 }; /* [201] */
u32 gHudDigit6FrameIds[1] = { 0x8A2 }; /* [202] */
u32 gHudDigit7FrameIds[1] = { 0x8A1 }; /* [203] */
u32 gHudDigit8FrameIds[1] = { 0x880 }; /* [204] */
u32 gHudDigit9FrameIds[1] = { 0x88F }; /* [205] */
u32 gDollarSignTextureIds[1] = { 0x7F6 }; /* [206] */

/* Frame tables that stand after gTextureSources, which points at them: declared here, defined below. */
extern u32 gSmallSplatTexture27Ids[1];
extern u32 gSmallSplatTexture28Ids[1];
extern u32 gLargeSplatTexture29Ids[1];
extern u32 gLargeSplatTexture30Ids[1];
extern u32 gLiquidSplatTexture15Ids[1];
extern u32 gLiquidSplatTexture16Ids[1];
extern u32 gLiquidTexture17Ids[1];
extern u32 gFlameTexture19Ids[5];
extern u32 gFlameTexture20Ids[5];
extern u32 gCutsceneRingTextureIds[5];
extern u32 gRubbleMarkTextureIds[1];
extern u32 gPaleRubbleMarkTextureIds[1];
extern u32 gJointFlareTextureIds[1];
extern u32 gTripwireFlareTextureIds[1];

/* Texture records by texture number. liquid_stream_draw, sprite_effects, model_effects, quad_and_beam_effects, ground_effects_and_render_helpers,
 * screen_effects, flat_quad_and_actor_velocity, sparks_and_particle_streams, climb_rope_and_rider and liquid_column index the table with a number from
 * their data; joint_trails, missile_smoke_and_exhaust, projectile_and_linked_trails, projectile_trails_and_twin_jets, follow_trails, electric_arcs, lightning_bolts,
 * tether_lines, rein_line_draw_and_events, effects/holtenrope, wake_trails, colored_trails, impact_ring_and_stomp, actor_pair_strand,
 * effects/characterflamethrower, attachment_trail, joint_strands_and_ground_tracks, pipe_stream, aimed_stream and ground_track_strips take one
 * entry with a constant number, 188 at most. Count by fit: 207 records reach gEffectMode3Texture, and entries 189 to
 * 206 are reached by no constant number. Entry 55 holds a texture id in place of a table; entry 94 has no
 * image and 22 frames. */
TextureSource gTextureSources[207] = {
    /*   0 */ { { (u32)gLiquidSplatTexture0Ids }, 1, 0, 32, 32, 0, 3 },
    /*   1 */ { { (u32)gLiquidSplatTexture1Ids }, 1, 0, 32, 32, 0, 3 },
    /*   2 */ { { (u32)gLiquidSplatTexture2Ids }, 1, 0, 32, 32, 0, 3 },
    /*   3 */ { { (u32)gJointFlareTextureIds }, 1, 0, 64, 64, 4, 1 },
    /*   4 */ { { (u32)gDebrisGroundTexture4Ids }, 1, 0, 32, 32, 0, 3 },
    /*   5 */ { { (u32)gWhiteShardTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*   6 */ { { (u32)gRubbleMarkTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*   7 */ { { (u32)gPaleRubbleMarkTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*   8 */ { { (u32)gLiquidSplatTexture8Ids }, 1, 0, 32, 32, 0, 3 },
    /*   9 */ { { (u32)gLiquidSplatTexture9Ids }, 1, 0, 32, 32, 0, 3 },
    /*  10 */ { { (u32)gGoldBeadTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  11 */ { { (u32)gBrownOrbTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  12 */ { { (u32)gAmberRingTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  13 */ { { (u32)gLiquidSplatTexture13Ids }, 1, 0, 32, 32, 0, 3 },
    /*  14 */ { { (u32)gLiquidSplatTexture14Ids }, 1, 0, 32, 32, 0, 3 },
    /*  15 */ { { (u32)gLiquidSplatTexture15Ids }, 1, 0, 32, 32, 0, 3 },
    /*  16 */ { { (u32)gLiquidSplatTexture16Ids }, 1, 0, 32, 32, 0, 3 },
    /*  17 */ { { (u32)gLiquidTexture17Ids }, 1, 0, 32, 32, 0, 3 },
    /*  18 */ { { (u32)gYellowSplatTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  19 */ { { (u32)gFlameTexture19Ids }, 5, 0, 16, 32, 0, 3 },
    /*  20 */ { { (u32)gFlameTexture20Ids }, 5, 0, 16, 32, 0, 3 },
    /*  21 */ { { (u32)gTripwireFlareTextureIds }, 1, 0, 64, 64, 4, 1 },
    /*  22 */ { { (u32)gBlastDustTextureIds }, 1, 0, 32, 32, 3, 1 },
    /*  23 */ { { (u32)gCutsceneRingTextureIds }, 5, 0, 64, 64, 4, 1 },
    /*  24 */ { { (u32)gPullStreamRibbonTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  25 */ { { (u32)gBoilerStreamRibbonTextureIds }, 1, 0, 32, 64, 0, 2 },
    /*  26 */ { { (u32)gLiquidColumnTextureIds1 }, 1, 0, 32, 64, 0, 2 },
    /*  27 */ { { (u32)gSmallSplatTexture27Ids }, 1, 0, 32, 32, 0, 3 },
    /*  28 */ { { (u32)gSmallSplatTexture28Ids }, 1, 0, 32, 32, 0, 3 },
    /*  29 */ { { (u32)gLargeSplatTexture29Ids }, 1, 0, 32, 32, 0, 3 },
    /*  30 */ { { (u32)gLargeSplatTexture30Ids }, 1, 0, 32, 32, 0, 3 },
    /*  31 */ { { (u32)gMissileSmokeTextureIds }, 1, 0, 32, 32, 3, 1 },
    /*  32 */ { { (u32)gEmptySlot32TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  33 */ { { (u32)gBranchingCrackTextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  34 */ { { (u32)gThreeWayCrackTextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  35 */ { { (u32)gRadialCracksTextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  36 */ { { (u32)gConcentricCracksTextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  37 */ { { (u32)gGoldSpeckledBeadTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  38 */ { { (u32)gImpactRingSpriteTextureIds }, 1, 0, 16, 16, 5, 2 },
    /*  39 */ { { (u32)gParticleRampTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  40 */ { { (u32)gFlameColumnParticleTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  41 */ { { (u32)gGroundDustTextureIds }, 1, 0, 32, 32, 3, 1 },
    /*  42 */ { { (u32)gHeavyFootstepTextureIds }, 3, 0, 64, 64, 4, 0 },
    /*  43 */ { { (u32)gSparkingWallSpriteTextureIds }, 1, 0, 16, 16, 3, 2 },
    /*  44 */ { { (u32)gElectricArcTextureIds }, 1, 0, 16, 16, 3, 2 },
    /*  45 */ { { (u32)gLiquidTexture45Ids }, 1, 0, 16, 16, 0, 3 },
    /*  46 */ { { (u32)gLiquidDropTexture46Ids }, 1, 0, 16, 16, 0, 3 },
    /*  47 */ { { (u32)gBubbleSpriteTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  48 */ { { (u32)gLiquidDropTexture48Ids }, 1, 0, 16, 16, 0, 3 },
    /*  49 */ { { (u32)gLiquidSplatTexture49Ids }, 1, 0, 32, 32, 0, 3 },
    /*  50 */ { { (u32)gLiquidSplatTexture50Ids }, 1, 0, 32, 32, 0, 3 },
    /*  51 */ { { (u32)gLiquidTexture51Ids }, 1, 0, 32, 32, 0, 3 },
    /*  52 */ { { (u32)gLiquidDropTexture52Ids }, 1, 0, 16, 16, 0, 3 },
    /*  53 */ { { (u32)gWhiteHorizontalStreakTextureIds }, 1, 0, 64, 16, 0, 3 },
    /*  54 */ { { (u32)gRopeLineTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  55 */ { { 0x734 }, 1, 0, 32, 64, 2, 1 },
    /*  56 */ { { (u32)gGroundGlowTextureIds }, 20, 0, 64, 64, 4, 1 },
    /*  57 */ { { (u32)gTrailStripTextureIds }, 1, 0, 32, 16, 3, 2 },
    /*  58 */ { { (u32)gBloodSplatTexture58Ids }, 1, 0, 32, 32, 0, 3 },
    /*  59 */ { { (u32)gBloodSplatTexture59Ids }, 1, 0, 32, 32, 0, 3 },
    /*  60 */ { { (u32)gBloodSplatTexture60Ids }, 1, 0, 16, 16, 0, 3 },
    /*  61 */ { { (u32)gBloodSplatTexture61Ids }, 1, 0, 16, 16, 0, 3 },
    /*  62 */ { { (u32)gJointSprayTexture62Ids }, 1, 0, 16, 16, 0, 3 },
    /*  63 */ { { (u32)gLongRedDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /*  64 */ { { (u32)gZoneDarkSpriteSmallTextureIds }, 1, 0, 16, 16, 0, 3 },
    /*  65 */ { { (u32)gBulletBeamTextureIds }, 1, 0, 64, 16, 0, 3 },
    /*  66 */ { { (u32)gColoredTrailTextureIds }, 1, 0, 32, 16, 4, 1 },
    /*  67 */ { { (u32)gImpactRingTextureIds }, 1, 0, 32, 64, 2, 1 },
    /*  68 */ { { (u32)gConcentricCracks68TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  69 */ { { (u32)gForkedCrack69TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  70 */ { { (u32)gForkedCrack70TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  71 */ { { (u32)gForkedCrack70TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  72 */ { { (u32)gForkedCrack72TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  73 */ { { (u32)gForkedCrack73TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  74 */ { { (u32)gForkedCrack74TextureIds }, 1, 0, 64, 64, 3, 1 },
    /*  75 */ { { (u32)gBugaGroundTexture75Ids }, 1, 0, 32, 32, 0, 3 },
    /*  76 */ { { (u32)gBugaGroundTexture76Ids }, 1, 0, 32, 32, 0, 3 },
    /*  77 */ { { (u32)gGroundImpactTexture77Ids }, 1, 0, 32, 32, 0, 3 },
    /*  78 */ { { (u32)gGroundImpactTexture78Ids }, 1, 0, 32, 32, 0, 3 },
    /*  79 */ { { (u32)gScorchMarkTextureIds }, 1, 0, 32, 32, 4, 0 },
    /*  80 */ { { (u32)gDinosaurGroundTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  81 */ { { (u32)gStompQuadTexture81Ids }, 1, 0, 32, 32, 0, 3 },
    /*  82 */ { { (u32)gStompQuadTexture82Ids }, 1, 0, 32, 32, 0, 3 },
    /*  83 */ { { (u32)gStompQuadTexture83Ids }, 1, 0, 32, 32, 0, 3 },
    /*  84 */ { { (u32)gStompQuadTexture84Ids }, 1, 0, 32, 32, 0, 3 },
    /*  85 */ { { (u32)gBloodGroundQuadTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  86 */ { { (u32)gActorPairStrandTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  87 */ { { (u32)gFadingBeamTextureIds }, 1, 0, 16, 16, 3, 1 },
    /*  88 */ { { (u32)gZoneDarkSpriteLargeTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  89 */ { { (u32)gTripwireBeamTextureIds }, 1, 0, 128, 32, 4, 1 },
    /*  90 */ { { (u32)gLiquidDropTexture90Ids }, 1, 0, 32, 32, 0, 3 },
    /*  91 */ { { (u32)gLiquidTexture91Ids }, 1, 0, 32, 32, 0, 3 },
    /*  92 */ { { (u32)gBulletHoleTextureIds }, 1, 0, 32, 32, 0, 3 },
    /*  93 */ { { (u32)gSightCorner93TextureIds }, 1, 0, 64, 64, 4, 1 },
    /*  94 */ { { 0 }, 22, 0, 32, 32, 0, 3 },
    /*  95 */ { { (u32)gMuzzleFlashTextureStart }, 3, 0, 32, 32, 0, 3 },
    /*  96 */ { { (u32)gRocketSprite96Start }, 3, 0, 32, 32, 0, 3 },
    /*  97 */ { { (u32)gRocketSprite97Start }, 3, 0, 32, 32, 0, 3 },
    /*  98 */ { { (u32)gRocketSprite98Start }, 3, 0, 32, 32, 0, 3 },
    /*  99 */ { { (u32)gRocketSprite99Start }, 3, 0, 32, 32, 0, 3 },
    /* 100 */ { { (u32)gSightDotTextureIds }, 1, 0, 32, 32, 4, 1 },
    /* 101 */ { { (u32)gSightCorner101TextureIds }, 1, 0, 64, 64, 4, 1 },
    /* 102 */ { { (u32)gLiquidDropTexture102Ids }, 5, 0, 32, 32, 0, 3 },
    /* 103 */ { { (u32)gLiquidTexture103Ids }, 5, 0, 32, 32, 0, 3 },
    /* 104 */ { { (u32)gZoneFlareTexture104Ids }, 1, 0, 32, 32, 0, 3 },
    /* 105 */ { { (u32)gExpressionFlareTextureIds }, 1, 0, 64, 64, 4, 1 },
    /* 106 */ { { (u32)gGroundBeamTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 107 */ { { (u32)gFlameColumnTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 108 */ { { (u32)gGunSmokeTextureIds }, 1, 0, 32, 32, 4, 1 },
    /* 109 */ { { (u32)gGoldPointedMarkTextureIds }, 1, 0, 16, 32, 5, 2 },
    /* 110 */ { { (u32)gBrownPointedMarkTextureIds }, 1, 0, 16, 32, 5, 2 },
    /* 111 */ { { (u32)gGoldRoundMarkTextureIds }, 1, 0, 16, 16, 5, 2 },
    /* 112 */ { { (u32)gBrownRoundMarkTextureIds }, 1, 0, 16, 16, 5, 2 },
    /* 113 */ { { (u32)gFlameTexture113Ids }, 5, 0, 16, 32, 0, 3 },
    /* 114 */ { { (u32)gSightCorner114TextureIds }, 1, 0, 32, 32, 4, 1 },
    /* 115 */ { { (u32)gSightCorner115TextureIds }, 1, 0, 32, 32, 4, 1 },
    /* 116 */ { { (u32)gRedArcPairTextureIds }, 3, 0, 64, 32, 0, 2 },
    /* 117 */ { { (u32)gLiquidDropTexture117Ids }, 1, 0, 32, 32, 0, 3 },
    /* 118 */ { { (u32)gLiquidHitTexture118Ids }, 1, 0, 32, 32, 0, 3 },
    /* 119 */ { { (u32)gLiquidHitTexture119Ids }, 1, 0, 32, 32, 0, 3 },
    /* 120 */ { { (u32)gLinkedTrailTextureIds }, 1, 0, 256, 1, 4, 1 },
    /* 121 */ { { (u32)gTargetRingTextureIds }, 1, 0, 64, 64, 4, 1 },
    /* 122 */ { { (u32)gSlowBulletBeamTextureIds }, 1, 0, 32, 32, 4, 1 },
    /* 123 */ { { (u32)gSightSideReadyTextureIds }, 1, 0, 64, 32, 3, 2 },
    /* 124 */ { { (u32)gSightSideShotTextureIds }, 1, 0, 64, 32, 3, 2 },
    /* 125 */ { { (u32)gGrayGradientTextureIds }, 1, 0, 16, 16, 0, 3 },
    /* 126 */ { { (u32)gZoneFlareTexture126Ids }, 1, 0, 64, 64, 4, 1 },
    /* 127 */ { { (u32)gJointStrandTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 128 */ { { (u32)gGunfireScreenTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 129 */ { { (u32)gBlueStripedConeTextureIds }, 1, 0, 32, 32, 2, 1 },
    /* 130 */ { { (u32)gGreenStripedConeTextureIds }, 1, 0, 32, 32, 2, 1 },
    /* 131 */ { { (u32)gRedStripedConeTextureIds }, 1, 0, 32, 32, 2, 1 },
    /* 132 */ { { (u32)gYellowStripedConeTextureIds }, 1, 0, 32, 32, 2, 1 },
    /* 133 */ { { (u32)gBankBulletHoleTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 134 */ { { (u32)gDamageSmokeTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 135 */ { { (u32)gTripwireBlue55Segment4Ids }, 1, 0, 32, 64, 2, 1 },
    /* 136 */ { { (u32)gTripwireBlue55Segment6Ids }, 1, 0, 32, 64, 2, 1 },
    /* 137 */ { { (u32)gTripwireBlue56Segment4Ids }, 1, 0, 32, 64, 2, 1 },
    /* 138 */ { { (u32)gTripwireBlue56Segment6Ids }, 1, 0, 32, 64, 2, 1 },
    /* 139 */ { { (u32)gTripwireDefault55Segment4Ids }, 1, 0, 32, 64, 2, 1 },
    /* 140 */ { { (u32)gTripwireDefault55Segment6Ids }, 1, 0, 32, 64, 2, 1 },
    /* 141 */ { { (u32)gTripwireDefault56Segment4Ids }, 1, 0, 32, 64, 2, 1 },
    /* 142 */ { { (u32)gTripwireDefault56Segment6Ids }, 1, 0, 32, 64, 2, 1 },
    /* 143 */ { { (u32)gLiquidSplatTexture143Ids }, 1, 0, 32, 32, 0, 3 },
    /* 144 */ { { (u32)gLiquidSplatTexture144Ids }, 1, 0, 32, 32, 0, 3 },
    /* 145 */ { { (u32)gLiquidSplatTexture145Ids }, 1, 0, 32, 32, 0, 3 },
    /* 146 */ { { (u32)gAimedStreamTextureIds }, 1, 0, 64, 16, 0, 3 },
    /* 147 */ { { (u32)gLiquidTexture147Ids }, 1, 0, 16, 16, 0, 3 },
    /* 148 */ { { (u32)gLightningBeamTextureIds }, 1, 0, 32, 4, 0, 3 },
    /* 149 */ { { (u32)gLiquidTexture149Ids }, 1, 0, 16, 16, 0, 3 },
    /* 150 */ { { (u32)gLiquidSplatTexture150Ids }, 1, 0, 32, 32, 0, 3 },
    /* 151 */ { { (u32)gLiquidSplatTexture151Ids }, 1, 0, 32, 32, 0, 3 },
    /* 152 */ { { (u32)gLiquidSplatTexture152Ids }, 1, 0, 32, 32, 0, 3 },
    /* 153 */ { { (u32)gSightZoomMarkerTextureIds }, 1, 0, 8, 8, 4, 1 },
    /* 154 */ { { (u32)gSightYawScaleTextureIds }, 1, 0, 16, 8, 4, 1 },
    /* 155 */ { { (u32)gSightPitchScaleTextureIds }, 1, 0, 8, 16, 4, 1 },
    /* 156 */ { { (u32)gSightVerticalMarkTextureIds }, 1, 0, 16, 16, 4, 0 },
    /* 157 */ { { (u32)gSightHorizontalMarkTextureIds }, 1, 0, 16, 16, 4, 0 },
    /* 158 */ { { (u32)gSightDiagonalMarkTextureIds }, 1, 0, 16, 16, 4, 1 },
    /* 159 */ { { (u32)gLiquidTexture159Ids }, 1, 0, 16, 16, 0, 3 },
    /* 160 */ { { (u32)gLiquidSplatTexture160Ids }, 1, 0, 32, 32, 0, 3 },
    /* 161 */ { { (u32)gLiquidSplatTexture161Ids }, 1, 0, 32, 32, 0, 3 },
    /* 162 */ { { (u32)gLiquidSplatTexture162Ids }, 1, 0, 32, 32, 0, 3 },
    /* 163 */ { { (u32)gBrownVerticalDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 164 */ { { (u32)gDripBeamTexture164Ids }, 1, 0, 16, 64, 0, 3 },
    /* 165 */ { { (u32)gWhiteVerticalDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 166 */ { { (u32)gRedVerticalDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 167 */ { { (u32)gBlueVerticalDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 168 */ { { (u32)gDripBeamTexture168Ids }, 1, 0, 16, 64, 0, 3 },
    /* 169 */ { { (u32)gDripBeamTexture169Ids }, 1, 0, 16, 64, 0, 3 },
    /* 170 */ { { (u32)gDripBeamTexture170Ids }, 1, 0, 16, 64, 0, 3 },
    /* 171 */ { { (u32)gViewDropTextureIds }, 1, 0, 16, 64, 0, 3 },
    /* 172 */ { { (u32)gDripBeamTexture172Ids }, 1, 0, 16, 64, 0, 3 },
    /* 173 */ { { (u32)gDripBeamTexture173Ids }, 1, 0, 16, 64, 0, 3 },
    /* 174 */ { { (u32)gDripBeamTexture174Ids }, 1, 0, 16, 64, 0, 3 },
    /* 175 */ { { (u32)gDripBeamTexture175Ids }, 1, 0, 16, 64, 0, 3 },
    /* 176 */ { { (u32)gDripBeamTexture176Ids }, 1, 0, 16, 64, 0, 3 },
    /* 177 */ { { (u32)gDripBeamTexture177Ids }, 1, 0, 16, 64, 0, 3 },
    /* 178 */ { { (u32)gDripBeamTexture178Ids }, 1, 0, 16, 64, 0, 3 },
    /* 179 */ { { (u32)gLiquidTexture179Ids }, 1, 0, 16, 16, 0, 3 },
    /* 180 */ { { (u32)gSightSingleSpriteTextureIds }, 1, 0, 64, 64, 4, 1 },
    /* 181 */ { { (u32)gSightPanelTexture181Ids }, 1, 0, 32, 32, 0, 3 },
    /* 182 */ { { (u32)gSightPanelTexture182Ids }, 1, 0, 32, 32, 0, 3 },
    /* 183 */ { { (u32)gSightPanelTexture183Ids }, 1, 0, 32, 32, 0, 3 },
    /* 184 */ { { (u32)gSightPanelTexture184Ids }, 1, 0, 32, 32, 0, 3 },
    /* 185 */ { { (u32)gLiquidSplatTexture185Ids }, 1, 0, 32, 32, 0, 3 },
    /* 186 */ { { (u32)gLiquidSplatTexture186Ids }, 1, 0, 32, 32, 0, 3 },
    /* 187 */ { { (u32)gLiquidSplatTexture187Ids }, 1, 0, 32, 32, 0, 3 },
    /* 188 */ { { (u32)gGroundTrackTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 189 */ { { (u32)gYellowFlameEyesTextureIds }, 1, 0, 16, 16, 0, 3 },
    /* 190 */ { { (u32)gCanyonBeamTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 191 */ { { (u32)gCanyonSlowBeamTextureIds }, 1, 0, 32, 32, 0, 3 },
    /* 192 */ { { (u32)gLiquidColumnTextureIds2 }, 1, 0, 32, 64, 0, 2 },
    /* 193 */ { { (u32)gCutsceneMarkerTextureIds }, 1, 0, 16, 16, 0, 3 },
    /* 194 */ { { (u32)gAngledEyePairTextureIds }, 1, 0, 16, 16, 0, 2 },
    /* 195 */ { { (u32)gRoundEyePairTextureIds }, 1, 0, 16, 16, 0, 2 },
    /* 196 */ { { (u32)gHudDigit0FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 197 */ { { (u32)gHudDigit1FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 198 */ { { (u32)gHudDigit2FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 199 */ { { (u32)gHudDigit3FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 200 */ { { (u32)gHudDigit4FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 201 */ { { (u32)gHudDigit5FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 202 */ { { (u32)gHudDigit6FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 203 */ { { (u32)gHudDigit7FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 204 */ { { (u32)gHudDigit8FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 205 */ { { (u32)gHudDigit9FrameIds }, 1, 0, 32, 32, 0, 3 },
    /* 206 */ { { (u32)gDollarSignTextureIds }, 1, 0, 32, 32, 0, 3 },
};

/* A resolved texture: texture_get_image of ground_effects_and_render_helpers reads its image word. The eight bytes after that word are
 * not read; they have the form of the two records at gTrailMotionTexture. */
ResolvedTexture gEffectMode3Texture = { 0x1C3D, 64, 16, 0, 3, 1, 0 };

/* Frame tables of nine gTextureSources entries. */
u32 gSmallSplatTexture27Ids[1] = { 0x3B6 }; /* [27] */
u32 gSmallSplatTexture28Ids[1] = { 0x3B7 }; /* [28] */
u32 gLargeSplatTexture29Ids[1] = { 0xFD9 }; /* [29] */
u32 gLargeSplatTexture30Ids[1] = { 0xFDA }; /* [30] */
u32 gLiquidSplatTexture15Ids[1] = { 0x1C5C }; /* [15] */
u32 gLiquidSplatTexture16Ids[1] = { 0x1C5D }; /* [16] */
u32 gLiquidTexture17Ids[1] = { 0x1C5E }; /* [17] */
u32 gFlameTexture19Ids[5] = { 0x8FF, 0x900, 0x901, 0x902, 0x903 }; /* [19] */
u32 gFlameTexture20Ids[5] = { 0x904, 0x905, 0x906, 0x907, 0x908 }; /* [20] */

/* Texture ids that texture_get_image of ground_effects_and_render_helpers and trail_motion_draw of trail_motion index with a number from
 * effect data. Count by fit: 16 words reach gTrailMotionTexture. */
s32 gTrailMotionTextureIds[16] = {
    0x1C02, 0x7A3, 0x401, 0x105D, 0xE40, 0x186, 0x1C5F, 0xD3B, 0xB0A, 0xFD8,
    0xBA7, 0x102E, 0x4AA, 0x403, 0x53C, 0xE34,
};

/* trail_motion_draw copies an ID from gTrailMotionTextureIds into gTrailMotionTexture.
 * flame_jet_draw copies gFlameJetTexture and texture_get_image reads its image word. */
ResolvedTexture gTrailMotionTexture = { 0, 16, 64, 0, 3, 1, 0 };
ResolvedTexture gFlameJetTexture = { 0x916, 32, 32, 0, 3, 1, 0 };

/* Frame tables of three gTextureSources entries. */
u32 gCutsceneRingTextureIds[5] = { 0x101E, 0x101F, 0x1020, 0x1021, 0x1022 }; /* [23] */
u32 gRubbleMarkTextureIds[1] = { 0x364 }; /* [6] */
u32 gPaleRubbleMarkTextureIds[1] = { 0xE11 }; /* [7] */

/* The font icons: 20 records with their frame tables, read by text_draw of text_layout_and_draw. The first nine
 * have a frames member of 0 and are drawn with frame 0. gTextIconB2, gTextIconB4, gTextIconB3 and gTextIconB5
 * say three frames, but the reader asks for frame (gTextIconPhase >> 8) & 3, so their tables have four words. */
u32 gTextIconA8Ids[1] = { 0x874 };
TextureSource gTextIconA8 = { { (u32)gTextIconA8Ids }, 0, 0, 32, 32, 0, 3 };
u32 gTextIconA9Ids[1] = { 0x878 };
TextureSource gTextIconA9 = { { (u32)gTextIconA9Ids }, 0, 0, 32, 32, 0, 3 };
u32 gTextIconAEIds[1] = { 0x1E33 };
TextureSource gTextIconAE = { { (u32)gTextIconAEIds }, 0, 0, 16, 32, 0, 2 };
u32 gTextIconAFIds[1] = { 0xB7D };
TextureSource gTextIconAF = { { (u32)gTextIconAFIds }, 0, 0, 32, 16, 0, 2 };
u32 gTextIconB0Ids[1] = { 0xE54 };
TextureSource gTextIconB0 = { { (u32)gTextIconB0Ids }, 0, 0, 32, 16, 0, 2 };
u32 gTextIconAAIds[1] = { 0xBA9 };
TextureSource gTextIconAA = { { (u32)gTextIconAAIds }, 0, 0, 32, 32, 0, 2 };
u32 gTextIconABIds[1] = { 0xEA0 };
TextureSource gTextIconAB = { { (u32)gTextIconABIds }, 0, 0, 32, 32, 0, 2 };
u32 gTextIconACIds[1] = { 0x1257 };
TextureSource gTextIconAC = { { (u32)gTextIconACIds }, 0, 0, 32, 32, 0, 2 };
u32 gTextIconADIds[1] = { 0x699 };
TextureSource gTextIconAD = { { (u32)gTextIconADIds }, 0, 0, 32, 32, 0, 2 };
u32 gTextIconB1Ids[10] = { 0x7E7, 0x7E8, 0x7E9, 0x7EA, 0x7EB, 0x7EC, 0x7EB, 0x7EA, 0x7E9, 0x7E8 };
TextureSource gTextIconB1 = { { (u32)gTextIconB1Ids }, 10, 0, 32, 32, 0, 3 };
u32 gTextIconB2Ids[4] = { 0x1000, 0x1001, 0x1002, 0x1003 };
TextureSource gTextIconB2 = { { (u32)gTextIconB2Ids }, 3, 0, 16, 16, 0, 2 };
u32 gTextIconB4Ids[4] = { 0x108B, 0x108C, 0x108D, 0x108E };
TextureSource gTextIconB4 = { { (u32)gTextIconB4Ids }, 3, 0, 16, 16, 0, 2 };
u32 gTextIconB3Ids[4] = { 0x10E0, 0x10E1, 0x10E2, 0x10E3 };
TextureSource gTextIconB3 = { { (u32)gTextIconB3Ids }, 3, 0, 16, 16, 0, 2 };
u32 gTextIconB5Ids[4] = { 0xBFD, 0xBFE, 0xBFF, 0xC00 };
TextureSource gTextIconB5 = { { (u32)gTextIconB5Ids }, 3, 0, 16, 16, 0, 2 };
u32 gTextIconB6Ids[1] = { 0x1081 };
TextureSource gTextIconB6 = { { (u32)gTextIconB6Ids }, 1, 0, 16, 16, 0, 2 };
u32 gTextIconB7Ids[1] = { 0xD21 };
TextureSource gTextIconB7 = { { (u32)gTextIconB7Ids }, 1, 0, 16, 16, 0, 2 };
u32 gTextIconB8Ids[1] = { 0xEA2 };
TextureSource gTextIconB8 = { { (u32)gTextIconB8Ids }, 1, 0, 16, 16, 0, 2 };
u32 gTextIconB9Ids[1] = { 0x11B7 };
TextureSource gTextIconB9 = { { (u32)gTextIconB9Ids }, 1, 0, 16, 16, 0, 2 };
u32 gTextIconBAIds[1] = { 0xCED };
TextureSource gTextIconBA = { { (u32)gTextIconBAIds }, 1, 0, 32, 16, 0, 2 };
u32 gTextIconBBIds[2] = { 0x67B, 0x67C };
TextureSource gTextIconBB = { { (u32)gTextIconBBIds }, 2, 0, 16, 16, 0, 2 };

/* Texture ids that ground_shadow_draw of ground_shadows indexes with a byte of its object. Count by fit: three words
 * reach gPlacedObjectBounceTextures. */
s32 gGroundShadowTextureIds[3] = { 0x11A9, 0x1062, 0x443 };

/* A list of 15 texture ids, named by 21 records of gPlacedObjectTextureSequences, the table placed_object_texture_animation reads. */
s32 gPlacedObjectBounceTextures[15] = {
    0x1C14, 0x1C1B, 0x1C1C, 0x1C1D, 0x1C1E, 0x1C1F, 0x1C20, 0x1C21, 0x1C22, 0x1C15,
    0x1C16, 0x1C17, 0x1C18, 0x1C19, 0x1C1A,
};

/* A texture id that level_dino_arena_init_texture_orbit of level_init_dino_arena and level_texture_orbit pass on. */
s32 gDinoArenaOrbitTextureId = 0x14C;

/* Not read: the seven ids that follow gDinoArenaOrbitTextureId in number. */
s32 gUnusedLavaTextureIds[7] = { 0x14D, 0x14E, 0x14F, 0x150, 0x151, 0x152, 0x153 };

/* A list of three texture ids, named by gPlacedObjectTextureSequences[16] and [17]. */
s32 gPlacedObjectLoopTextures[3] = { 0xFF, 0x100, 0x101 };

/* Frame tables of two gTextureSources entries. */
u32 gJointFlareTextureIds[1] = { 0xE20 }; /* [3] */
u32 gTripwireFlareTextureIds[1] = { 0xE21 }; /* [21] */

/* Six records of the score display: menu_draw_boot_logos, menu_draw_demo and menu_draw_end_picture of menu_and_hud_draw pass their
 * addresses to image_draw_blocks. cutscene_frontend_image stores gBootTopImage in an effect descriptor and cutscene_throne_image
 * gBootMainImage. */
TextureSource gBootTopImage = { { 0x6DB }, 1, 0, 32, 32, 0, 3 };
TextureSource gBootMainImage = { { 0x96C }, 1, 0, 32, 32, 0, 3 };
TextureSource gDemoBottomColorImage = { { 0x9FE }, 1, 0, 32, 32, 0, 3 };
TextureSource gDemoBottomIntensityImage = { { 0x9F4 }, 1, 0, 32, 32, 4, 1 };
TextureSource gEndPictureColorImage = { { 0x9CA }, 1, 0, 32, 32, 0, 3 };
TextureSource gEndPictureIntensityImage = { { 0x9B2 }, 1, 0, 32, 32, 4, 1 };

/* Named by gEffectTextureSources, except gAirBubbleBurstTexture, which air_bubbles_draw of hud_gauges_timer_and_radar draws.
 * shot_impact_particles and ground_bits_ring also store gShotImpactKind17Texture and gShotImpactSharedTexture
 * in particle descriptors, and shot_impact_particles gShotImpactDefaultTexture. */
TextureSource gEffectRedCrosshairTexture = { { 0x1101 }, 1, 0, 32, 32, 0, 3 };
TextureSource gAirBubbleBurstTexture = { { 0x4B5 }, 1, 0, 32, 32, 5, 2 };
TextureSource gEffectWideSilhouetteTexture = { { 0x443 }, 1, 0, 64, 64, 4, 1 };
TextureSource gEffectTallSilhouetteTexture = { { 0xEBF }, 1, 0, 64, 64, 4, 0 };
TextureSource gEffectGoldPointedMarkTexture = { { 0x4C2 }, 1, 0, 16, 32, 5, 2 };
TextureSource gEffectGoldRoundMarkTexture = { { 0x4C1 }, 1, 0, 16, 16, 5, 2 };
TextureSource gShotImpactKind17Texture = { { 0x4C0 }, 1, 0, 16, 16, 5, 2 };
TextureSource gEffectBrownPointedMarkTexture = { { 0x4BF }, 1, 0, 16, 32, 5, 2 };
TextureSource gEffectBrownRoundMarkTexture = { { 0x4BE }, 1, 0, 16, 16, 5, 2 };
TextureSource gShotImpactSharedTexture = { { 0x4BD }, 1, 0, 16, 16, 5, 2 };
TextureSource gShotImpactDefaultTexture = { { 0x4C4 }, 1, 0, 16, 16, 5, 2 };
TextureSource gEffectBluePointedMarkTexture = { { 0x4C3 }, 1, 0, 16, 32, 5, 2 };
TextureSource gEffectBrownStarMarkTexture = { { 0x4C5 }, 1, 0, 32, 32, 5, 2 };
TextureSource gEffectSoftDiscTexture = { { 0x11A9 }, 1, 0, 64, 64, 4, 1 };

/* Seven records that barn_overlay stores in effect descriptors. */
TextureSource gBarnOverlayTopImage = { { 0x1154 }, 1, 0, 64, 64, 3, 1 };
TextureSource gBarnOverlayPanelImage = { { 0x1190 }, 1, 0, 64, 64, 3, 1 };
TextureSource gBarnOverlayScrollImage = { { 0x1195 }, 1, 0, 64, 64, 4, 0 };
TextureSource gBarnOverlayScrollStrip = { { 0x1196 }, 1, 0, 64, 1, 4, 0 };
TextureSource gBarnOverlayRowImage = { { 0x1192 }, 1, 0, 64, 16, 4, 0 };
TextureSource gBarnOverlayBannerImage = { { 0x1153 }, 1, 0, 128, 16, 4, 0 };
TextureSource gCutsceneMarkerImage = { { 0x1197 }, 1, 0, 16, 16, 4, 0 };

/* Three records that cutscene_create_throne_image of cutscene_throne_image stores in an effect descriptor. */
TextureSource gThroneImage1 = { { 0x9E2 }, 1, 0, 32, 64, 0, 2 };
TextureSource gThroneImageDefault = { { 0xA08 }, 1, 0, 32, 64, 0, 2 };
TextureSource gThroneImage2 = { { 0xA1A }, 1, 0, 32, 64, 0, 2 };
