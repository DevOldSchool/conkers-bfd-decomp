#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80082FA0-0x80084040 (4,256 bytes).
 * Original file unknown. Two words, five floats and eleven tables stand
 * between the .data of game_45B80 and the .data of game_48B10 (0x80084040).
 * The zero word at 0x80082FBC is the alignment of the first table, so the
 * three parts fit one object.
 * Candidates: game_476D0 and game_487D0, linked between those two units
 * without .data of their own; game_45B80, whose own static stands 16 bytes
 * before and which stores the second word; or an object of its own.
 * Read by: gViewLastIndex and gViewCurrent by many units (59 and 20 at the last
 * count; game_476D0 stores the first, game_45B80 and game_70200 the second);
 * gViewLayoutBaseScaleX by game_476D0 (view_layout). Of the tables no code reads an
 * entry: game_58F80 (actor_draw_model), game_5D2C0
 * (attachment_draw), game_623D0 (attachment_draw_reflections), game_BC510 (air_gauge_draw),
 * game_13F9D0 (placed_object_draw), game_15F680 (model_effect_draw), game_1844C0
 * (animated_model_effect_draw) and game_204310 (animated_model_bind_texture_pair) load a table's address into
 * segment 8 for the model display lists.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Two words of state that start as zero. Five functions pass the second to the s16 parameter of
 * view_set_scissor, which reads its low half. */
s32 gViewLastIndex = 0;
s32 gViewCurrent = 0;

/* A base for each of five views; view_layout indexes it like gViewLayoutWidths and gViewLayoutHeights. */
f32 gViewLayoutBaseScaleX[5] = { 1.66f, 0.83f, 1.68f, 1.68f, 1.66f };

/* Eleven tables of 24 two-command display lists, each a render mode and an end. */
Gfx gActorFadedRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D049D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D04DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D049D8), gsSPEndDisplayList() },
};

Gfx gActorFullAlphaRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D12278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D13078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12278), gsSPEndDisplayList() },
};

Gfx gActorNoDepthRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x07C27008), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x07C24000), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x07C24000), gsSPEndDisplayList() },
};

Gfx gAirGaugeFadedRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D041C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D041C8), gsSPEndDisplayList() },
};

Gfx gAirGaugeFullAlphaRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x04D12248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x04D12248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x04D12248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x04D12248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x04D12248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D13048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x04D12248), gsSPEndDisplayList() },
};

Gfx gModelEffectFadedRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1849D8), gsSPEndDisplayList() },
};

Gfx gModelEffectFullAlphaRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182CAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192278), gsSPEndDisplayList() },
};

Gfx gAnimatedModelFadedRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1841C8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C1841C8), gsSPEndDisplayList() },
};

Gfx gAnimatedModelFullAlphaRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182CAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182CAF, 0x0C192248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ACAF, 0x0C192248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18ECAF, 0x0C192248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192CAF, 0x0C192248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ACAF, 0x0C192248), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C193048), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19ECAF, 0x0C192248), gsSPEndDisplayList() },
};

Gfx gPlacedObjectFadedRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C1849D8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C184DD8), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C1849D8), gsSPEndDisplayList() },
};

Gfx gPlacedObjectFullAlphaRenderLists[24][2] = {
    { gsDPSetOtherMode(0x182C3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x182C3F, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18AC3F, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x18EC3F, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x192C3F, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19AC3F, 0x0C192278), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C192078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C193078), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C192D58), gsSPEndDisplayList() },
    { gsDPSetOtherMode(0x19EC3F, 0x0C192278), gsSPEndDisplayList() },
};
