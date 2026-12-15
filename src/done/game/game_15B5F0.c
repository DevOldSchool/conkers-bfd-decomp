#include "types.h"

/*
 * Reviewed source unit: src/game/game_15B5F0.c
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
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ u8 pad30[0x84 - 0x30];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[0x23C - 0x88];
    /* 0x23C */ u8 unk23C;
    /* 0x23D */ u8 pad23D[0x25C - 0x23D];
    /* 0x25C */ f32 unk25C;
    /* 0x260 */ u8 pad260[0x2FC - 0x260];
    /* 0x2FC */ f32 unk2FC;
    /* 0x300 */ u8 pad300[0x344 - 0x300];
    /* 0x344 */ f32 unk344;
    /* 0x348 */ f32 unk348;
    /* 0x34C */ u8 pad34C[0x354 - 0x34C];
    /* 0x354 */ f32 unk354;
    /* 0x358 */ u8 pad358[0x360 - 0x358];
    /* 0x360 */ f32 unk360;
    /* 0x364 */ u8 pad364[0x36C - 0x364];
    /* 0x36C */ u16 *unk36C;
    /* 0x370 */ u8 pad370[0x3B4 - 0x370];
    /* 0x3B4 */ f32 unk3B4;
    /* 0x3B8 */ f32 unk3B8;
    /* 0x3BC */ u8 pad3BC[0x3D0 - 0x3BC];
    /* 0x3D0 */ Unk1512E140Target *unk3D0;
    /* 0x3D4 */ Unk1512E140Target *unk3D4;
    /* 0x3D8 */ u8 pad3D8[0x5F0 - 0x3D8];
    /* 0x5F0 */ s32 unk5F0;
    /* 0x5F4 */ u8 pad5F4[0x6F0 - 0x5F4];
    /* 0x6F0 */ f32 unk6F0;
    /* 0x6F4 */ f32 unk6F4;
    /* 0x6F8 */ u8 pad6F8[0x73C - 0x6F8];
    /* 0x73C */ s16 unk73C;
    /* 0x73E */ u8 pad73E[0x7B4 - 0x73E];
    /* 0x7B4 */ f32 unk7B4;
    /* 0x7B8 */ u8 pad7B8[0x7F4 - 0x7B8];
    /* 0x7F4 */ u16 unk7F4;
    /* 0x7F6 */ u8 pad7F6[0x920 - 0x7F6];
    /* 0x920 */ u16 unk920;
    /* 0x922 */ u8 pad922[0x92C - 0x922];
    /* 0x92C */ u8 unk92C;
} Unk1512E140Actor;

extern u8 D_800C3671;
extern f32 D_800A3720;
extern f32 D_800DC004;
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);

void func_1512E140(Unk1512E140Actor *actor) {
    f32 limit;
    f32 height;
    // RULE-EXCEPTION: uninitialised flag kept as in the ROM (user ruling 2026-12-15):
    // the branches at 1512E1FC and 1512E21C skip every store to sp+0x44, and
    // 1512E3BC/1512E3C0 load it and branch on it.
    s32 clipped;
    f32 maxY;

    if (D_800C3671 != 0) {
        return;
    }
    if (!(actor->unk2C & 0x100) && actor->unk92C != 0 && !(actor->unk920 & 8)) {
        return;
    }
    height = actor->unk2FC - actor->unk354;
    limit = ((actor->unk5F0 & 0x10) && (*actor->unk36C & 0x10)) ? 95.0f : actor->unk348;
    if (actor->unk5F0 & 0x400) {
        limit *= 1.5f;
    }
    if (!(actor->unk84 & 0x10)) {
        if (actor->unk3D0->floorY < actor->unk3D0->ceilingY) {
            maxY = actor->unk3D0->ceilingY - 40.0f;
            if (maxY < actor->unk354 + limit && actor->unk354 < actor->unk3D0->ceilingY - 40.0f) {
                limit = maxY - actor->unk354;
                clipped = TRUE;
            } else {
                clipped = FALSE;
            }
        }
    }
    if (actor->unk6F0 != 0 && actor->unk6F4 != 0) {
        limit = (limit < actor->unk6F0) ? actor->unk6F0 : (actor->unk6F4 < limit) ? actor->unk6F4 : limit;
    }
    if (actor->unk7F4 != 0) {
        limit = D_800DC004;
    }
    if (actor->unk23C != 0) {
        actor->unk25C = 0.0f;
        height = limit;
    } else {
        if (((actor->unk5F0 & 0x40) && actor->unk2C != 0x100) || (actor->unk2C & 0x01000000)) {
            limit = 0.0f;
        } else if ((600.0f < actor->unk3D0->y - actor->unk3D0->floorY) && !(actor->unk5F0 & 0x400) &&
                   !actor->unk3D0->inWater && !actor->unk3D0->unk102 && !actor->unk3D4->unk9C &&
                   !actor->unk3D4->unk95 && !actor->unk3D0->unk137 && actor->unk3D0->unk84 != 0x194 &&
                   !(actor->unk5F0 & 0x80)) {
            return;
        }
        if ((actor->unk2C & 0x100) || clipped) {
            func_150495B0(&height, limit, &actor->unk25C, 5.0f, 9.0f, actor->unk7B4);
        } else {
            func_150495B0(&height, limit, &actor->unk25C, actor->unk3B4, actor->unk3B8, actor->unk7B4);
        }
    }
    actor->unk2FC = actor->unk354 + height;
    actor->unk344 = actor->unk2FC - actor->unk354;
    if (actor->unk3D0->inWater == 1 && actor->unk73C != 0 && D_800A3720 != actor->unk360 &&
        actor->unk2FC < actor->unk360 + 5.0f) {
        actor->unk2FC = actor->unk360 + 5.0f;
        actor->unk344 = 5.0f;
    }
}
