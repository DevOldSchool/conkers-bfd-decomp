#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_height.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Unk1512E140Target {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 y;
    /* 0x01C */ u8 pad1C[0x84 - 0x1C];
    /* 0x084 */ u16 unk84;
    /* 0x086 */ u8 pad86[0x95 - 0x86];
    /* 0x095 */ u8 unk95;
    /* 0x096 */ u8 pad96[0x9C - 0x96];
    /* 0x09C */ s32 unk9C;
    /* 0x0A0 */ u8 padA0[0xAD - 0xA0];
    /* 0x0AD */ u8 inWater;
    /* 0x0AE */ u8 padAE[0x102 - 0xAE];
    /* 0x102 */ u8 unk102;
    /* 0x103 */ u8 pad103[0x137 - 0x103];
    /* 0x137 */ u8 unk137;
    /* 0x138 */ u8 pad138[0x17C - 0x138];
    /* 0x17C */ f32 ceilingY;
    /* 0x180 */ f32 floorY;
} Unk1512E140Target;

typedef struct Unk1512E140Actor {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ s32 movementMode;
    /* 0x030 */ u8 pad30[0x84 - 0x30];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[0x23C - 0x88];
    /* 0x23C */ u8 snapUpdates;
    /* 0x23D */ u8 pad23D[0x25C - 0x23D];
    /* 0x25C */ f32 heightVelocity;
    /* 0x260 */ u8 pad260[0x2FC - 0x260];
    /* 0x2FC */ f32 positionY;
    /* 0x300 */ u8 pad300[0x344 - 0x300];
    /* 0x344 */ f32 height;
    /* 0x348 */ f32 targetHeight;
    /* 0x34C */ u8 pad34C[0x354 - 0x34C];
    /* 0x354 */ f32 baseY;
    /* 0x358 */ u8 pad358[0x360 - 0x358];
    /* 0x360 */ f32 waterY;
    /* 0x364 */ u8 pad364[0x36C - 0x364];
    /* 0x36C */ u16 *controller;
    /* 0x370 */ u8 pad370[0x3B4 - 0x370];
    /* 0x3B4 */ f32 followRate;
    /* 0x3B8 */ f32 followResponse;
    /* 0x3BC */ u8 pad3BC[0x3D0 - 0x3BC];
    /* 0x3D0 */ Unk1512E140Target *actor;
    /* 0x3D4 */ Unk1512E140Target *unk3D4;
    /* 0x3D8 */ u8 pad3D8[0x5F0 - 0x3D8];
    /* 0x5F0 */ s32 unk5F0;
    /* 0x5F4 */ u8 pad5F4[0x6F0 - 0x5F4];
    /* 0x6F0 */ f32 minHeight;
    /* 0x6F4 */ f32 maxHeight;
    /* 0x6F8 */ u8 pad6F8[0x73C - 0x6F8];
    /* 0x73C */ s16 unk73C;
    /* 0x73E */ u8 pad73E[0x7B4 - 0x73E];
    /* 0x7B4 */ f32 timeStep;
    /* 0x7B8 */ u8 pad7B8[0x7F4 - 0x7B8];
    /* 0x7F4 */ u16 blend;
    /* 0x7F6 */ u8 pad7F6[0x920 - 0x7F6];
    /* 0x920 */ u16 pathFlags;
    /* 0x922 */ u8 pad922[0x92C - 0x922];
    /* 0x92C */ u8 pathActive;
} Unk1512E140Actor;

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);

void camera_update_height(Unk1512E140Actor *actor) {
    f32 limit;
    f32 height;
    // RULE-EXCEPTION: uninitialised flag kept as in the ROM (user ruling 2026-12-15):
    // the branches at 1512E1FC and 1512E21C skip every store to sp+0x44, and
    // 1512E3BC/1512E3C0 load it and branch on it.
    s32 clipped;
    f32 maxY;

    if (gCutsceneIsGeneric != 0) {
        return;
    }
    if (!(actor->movementMode & 0x100) && actor->pathActive != 0 && !(actor->pathFlags & 8)) {
        return;
    }
    height = actor->positionY - actor->baseY;
    limit = ((actor->unk5F0 & 0x10) && (*actor->controller & 0x10)) ? 95.0f : actor->targetHeight;
    if (actor->unk5F0 & 0x400) {
        limit *= 1.5f;
    }
    if (!(actor->unk84 & 0x10)) {
        if (actor->actor->floorY < actor->actor->ceilingY) {
            maxY = actor->actor->ceilingY - 40.0f;
            if (maxY < actor->baseY + limit && actor->baseY < actor->actor->ceilingY - 40.0f) {
                limit = maxY - actor->baseY;
                clipped = TRUE;
            } else {
                clipped = FALSE;
            }
        }
    }
    if (actor->minHeight != 0 && actor->maxHeight != 0) {
        limit = (limit < actor->minHeight) ? actor->minHeight : (actor->maxHeight < limit) ? actor->maxHeight : limit;
    }
    if (actor->blend != 0) {
        limit = gCameraBlendHeight;
    }
    if (actor->snapUpdates != 0) {
        actor->heightVelocity = 0.0f;
        height = limit;
    } else {
        if (((actor->unk5F0 & 0x40) && actor->movementMode != 0x100) || (actor->movementMode & 0x01000000)) {
            limit = 0.0f;
        } else if ((600.0f < actor->actor->y - actor->actor->floorY) && !(actor->unk5F0 & 0x400) &&
                   !actor->actor->inWater && !actor->actor->unk102 && !actor->unk3D4->unk9C &&
                   !actor->unk3D4->unk95 && !actor->actor->unk137 && actor->actor->unk84 != 0x194 &&
                   !(actor->unk5F0 & 0x80)) {
            return;
        }
        if ((actor->movementMode & 0x100) || clipped) {
            math_spring_to_target(&height, limit, &actor->heightVelocity, 5.0f, 9.0f, actor->timeStep);
        } else {
            math_spring_to_target(&height, limit, &actor->heightVelocity, actor->followRate, actor->followResponse, actor->timeStep);
        }
    }
    actor->positionY = actor->baseY + height;
    actor->height = actor->positionY - actor->baseY;
    if (actor->actor->inWater == 1 && actor->unk73C != 0 && actor->waterY != -10000.0f &&
        actor->positionY < actor->waterY + 5.0f) {
        actor->positionY = actor->waterY + 5.0f;
        actor->height = 5.0f;
    }
}
