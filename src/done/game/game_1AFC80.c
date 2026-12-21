#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1AFC80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

typedef struct Game362B0Sample {
    f32 component0;
    f32 component1;
    f32 component2;
} Game362B0Sample;

typedef struct Game1AFC80Preset {
    f32 force00;
    f32 damping04;
    f32 scale08;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
    s16 initial14;
    s8 unknown16;
    u8 state17;
} Game1AFC80Preset;

typedef struct Game1AFC80Actor {
    s32 active00;
    u8 unknown04[0x10];
    f32 x14;
    f32 y18;
    f32 z1C;
    u8 unknown20[0x8];
    f32 unk_28;
    u8 unknown2C[0x58];
    u16 kind84;
    u8 unknown86[0x2A6];
} Game1AFC80Actor;

extern u8 D_800DDE50;
extern u8 D_800DDE54[];
extern Game362B0Sample *D_800DDE60[];
extern Game1AFC80Preset D_8008D050[];
extern Game1AFC80Actor D_800CC2D0[];
extern s32 D_800BE9E4;
s32 func_15182FDC(Game1AFC80Actor *, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151827D0(void) {
    s32 bank;
    s32 sample;
    s32 actorIndex;
    s32 contribution;
    s32 lastActor;
    s32 moving;
    s32 pass;
    s32 left;
    s32 right;
    s32 contributions[39];
    f32 force;
    f32 damping;

    for (bank = 0; bank < (u8)D_800DDE50; bank++) {
        lastActor = 0;
        moving = 0;
        force = D_8008D050[D_800DDE54[bank]].force00;
        damping = D_8008D050[D_800DDE54[bank]].damping04;
        for (sample = 1; sample < 39; sample++) {
            contributions[sample] = 0;
            for (actorIndex = 0; actorIndex < 4; actorIndex++) {
                if (D_800CC2D0[actorIndex].active00 != 0) {
                    contribution = func_15182FDC(&D_800CC2D0[actorIndex], sample, bank);
                    if (D_800CC2D0[actorIndex].kind84 == 75) {
                        contribution *= 2;
                    }
                    contributions[sample] += contribution;
                    if (contribution != 0) {
                        lastActor = actorIndex + 1;
                    }
                }
            }
        }
        for (pass = 0; pass < 3; pass++) {
            for (sample = 1; sample < 39; sample++) {
                left = (s32)(D_800DDE60[bank][sample - 1].component2 -
                             D_800DDE60[bank][sample].component2);
                right = (s32)(D_800DDE60[bank][sample + 1].component2 -
                              D_800DDE60[bank][sample].component2);
                D_800DDE60[bank][sample].component0 = (f32)(left + right) + force;
                D_800DDE60[bank][sample].component0 += (f32)contributions[sample];
                D_800DDE60[bank][sample].component1 += D_800DDE60[bank][sample].component0;
                D_800DDE60[bank][sample].component1 *= damping;
                if (fabsf(D_800DDE60[bank][sample].component1) < 1.0f) {
                    D_800DDE60[bank][sample].component1 = 0.0f;
                }
            }
            for (sample = 1; sample < 39; sample++) {
                D_800DDE60[bank][sample].component2 += D_800DDE60[bank][sample].component1;
                if (lastActor != 0 && D_800DDE60[bank][sample].component1 < -30.0f) {
                    moving = 1;
                }
            }
            if (lastActor == 0) {
                D_8008D050[D_800DDE54[bank]].state17 = 0;
            }
            if (moving != 0 && D_8008D050[D_800DDE54[bank]].state17 == 0) {
                D_8008D050[D_800DDE54[bank]].state17 = (func_150ADA20() & 0x3F) + 180;
                if (D_800DDE54[bank] == 2 || D_800DDE54[bank] == 3) {
                    func_10010F88((func_150ADA20() & 8) + 0x507, 0x5DC0U, 0, 0, 0,
                                  D_800CC2D0[lastActor - 1].x14, D_800CC2D0[lastActor - 1].y18, D_800CC2D0[lastActor - 1].z1C, 300, 800);
                } else {
                    func_10010F88(15, 0x5DC0U, 0, 0, 0,
                                  D_800CC2D0[lastActor - 1].x14, D_800CC2D0[lastActor - 1].y18, D_800CC2D0[lastActor - 1].z1C, 300, 800);
                }
            } else if (moving == 0) {
                if (D_8008D050[D_800DDE54[bank]].state17 != 0) {
                    if (D_8008D050[D_800DDE54[bank]].state17 != 0) {
                        D_8008D050[D_800DDE54[bank]].state17 -= D_800BE9E4;
                    }
                }
            }
        }
    }
}
void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_15182F58(s32, s32);

typedef struct {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 vertexCount;
    u8 pad18[0x88];
} Game1AFC80Placement;

typedef struct {
    u8 unk00[0x10];
    s16 x, y, z;
    u8 unk16[0xA];
    Vtx *vertices[2];
    Vtx *source;
    u8 unk2C[0x10];
    s32 bank;
} Game1AFC80Water;

extern u8 D_800BE9C0;
extern s32 D_800DBEF4;

void func_15182C5C(Game1AFC80Water *water) {
    s32 bank, i, sample, next;
    f32 weighted[2];
    f32 position, fraction;
    f32 matrix[16];
    f32 x, y, z;
    s32 height;
    Vtx *vertices;

    bank = water->bank;
    vertices = water->vertices[D_800BE9C0];
    func_150A8050(matrix, 0.0f, -D_8008D050[D_800DDE54[bank]].unk_10, 0.0f);
    for (i = 0; i < ((Game1AFC80Placement *)D_800DBEF4)[D_8008D050[D_800DDE54[bank]].unk_12].vertexCount; i++) {
        position = func_15182F58(water->source[i].v.ob[2], bank);
        sample = position;
        next = sample + 1;
        if (next >= 40) {
            next = 39;
        }
        fraction = position - sample;
        weighted[0] = D_800DDE60[bank][sample].component2 * (1.0f - fraction);
        weighted[1] = D_800DDE60[bank][next].component2 * fraction;
        height = weighted[0] + weighted[1];
        height >>= 4;
        func_150A7960(matrix, water->source[i].v.ob[0], water->source[i].v.ob[1] + height,
                      water->source[i].v.ob[2], &x, &y, &z);
        vertices[i].v.ob[0] = water->x + x;
        vertices[i].v.ob[1] = water->y + y;
        vertices[i].v.ob[2] = water->z + z;
    }
}

f32 func_15182F58(s32 arg0, s32 arg1) {
    f32 var_fv1;

    var_fv1 = D_8008D050[D_800DDE54[arg1]].scale08 * (f32)(arg0 * 0x28);
    if (var_fv1 < 0.0f) {
        var_fv1 = 0.0f;
    } else if (var_fv1 > 39.0f) {
        var_fv1 = 39.0f;
    }
    return var_fv1;
}
typedef struct {
    s8 value;
    u8 pad01[0x17];
} Game1AFC80Contribution;

extern Game1AFC80Contribution D_8008D066[];
extern s32 D_800DBEF4;
void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

s32 func_15182FDC(Game1AFC80Actor *actor, s32 arg1, s32 arg2) {
    f32 deltaX;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xa8 that no instruction touches; without this local the frame is 0xa8 not 0xb0 (score 163)
    f32 position;
    f32 deltaZ;
    f32 localX;
    f32 localY;
    f32 localZ;
    f32 originX;
    f32 originY;
    f32 originZ;
    f32 matrix[4][4];
    s32 index;
    s32 sample;
    s32 contribution;

    if (actor->unk_28 > 3.0f) {
        return 0;
    }
    index = D_8008D050[D_800DDE54[arg2]].unk_12;
    originX = ((Game1AFC80Placement *)D_800DBEF4)[index].x;
    originY = ((Game1AFC80Placement *)D_800DBEF4)[index].y;
    originZ = ((Game1AFC80Placement *)D_800DBEF4)[index].z;
    if (actor->y18 < D_800DDE60[arg2][arg1].component2 * 0.0625f + originY - 300.0f || D_800DDE60[arg2][arg1].component2 * 0.0625f + originY + 300.0f < actor->y18) {
        return 0;
    }
    deltaX = actor->x14 - originX;
    deltaZ = actor->z1C - originZ;
    func_150A8050(matrix, 0.0f, D_8008D050[D_800DDE54[arg2]].unk_10, 0.0f);
    func_150A7960(matrix, deltaX, 0.0f, deltaZ, &localX, &localY, &localZ);
    if (localZ > 0.0f || localZ < D_8008D050[D_800DDE54[arg2]].unk_0C || localX < 0.0f || D_8008D050[D_800DDE54[arg2]].unk_0E < localX) {
        return 0;
    }
    position = func_15182F58(localZ, arg2);
    sample = position;
    contribution = D_8008D066[D_800DDE54[arg2]].value;
    if (arg1 == sample) {
        return contribution;
    }
    if (sample == arg1 - 1 || sample == arg1 + 1) {
        return contribution * 4 / 7;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008D050-0x8008D0B0: four presets.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_362B0 reads the presets and keeps its extern; D_8008D066 is the byte at 0x16 of the first.
 */
Game1AFC80Preset D_8008D050[] = {
    { -5.0f, 0.92f, -0.0014880953f, -672, 209, 29, 0, 3136, -50, 0 },
    { -5.0f, 0.92f, -0.0014880953f, -672, 209, 118, 1, 3136, -50, 0 },
    { -23.7f, 0.97f, -0.0004222973f, -2368, 375, 270, 0, 0, -64, 0 },
    { -23.7f, 0.97f, -0.0004222973f, -2368, 375, 270, 1, 0, -64, 0 },
};
