#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_623D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 */

extern u8 D_800C3F00;

void func_15034F20(void) {
    D_800C3F00 = 0;
}
void func_10023A10(void *, void *, s32);
void func_150A7A48(void *, void *, void *);
void func_151EFD00(void *, void *);
void func_151EFEB8(void *, void *);
void func_15034728(void *);
void func_150A7BC0(void *);
void func_150A8050(void *, f32, f32, f32);
s32 func_150AD960(s32, s32, s32, s32);

void func_15034F30(u8 *arg0, u8 *arg1, s32 arg2, f32 (*arg3)[4][4], f32 (*arg4)[4][4], s32 arg5,
                   f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12,
                   f32 arg13, f32 arg14, f32 arg15, f32 arg16, s32 arg17, s32 arg18) {
    f32 flip[4][4];
    f32 rotA[4][4];
    f32 rotB[4][4];
    s32 i;
    f32 (*src)[4];
    f32 dist;
    f32 temp[4][4];
    void *saved;

    func_150A7BC0(flip);
    if (arg2 == 1 || arg2 == 0) {
        flip[1][1] = -1.0f;
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                func_151EFEB8(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            func_150A7A48(src, flip, arg4[i]);
            arg4[i][3][1] = src[3][1] - 2.0f * (src[3][1] - arg7);
            if (arg18 != 0) {
                func_10023A10((i << 6) + (u8 *)arg4, temp, 0x40);
                func_151EFD00(temp, (i << 6) + (u8 *)arg4);
            }
        }
        dist = arg12 - arg7;
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            if (arg2 == 0) {
                if (dist < 10.0f) {
                    arg1[4] = arg16 / 10.0f * dist;
                } else {
                    arg1[4] = arg16;
                }
            } else {
                arg1[4] = arg16;
            }
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else if (arg2 == 2) {
        flip[0][0] = -1.0f;
        func_150A8050(rotA, 0.0f, -arg10, 0.0f);
        func_150A8050(rotB, 0.0f, arg10, 0.0f);
        for (i = 0; i < arg5; i++) {
            if (arg17 != 0) {
                func_151EFEB8(temp, (i << 6) + (u8 *)arg3);
                src = temp;
            } else {
                arg3[i][0][3] = 0.0f;
                arg3[i][1][3] = 0.0f;
                arg3[i][2][3] = 0.0f;
                arg3[i][3][3] = 1.0f;
                src = (void *)((i << 6) + (u8 *)arg3);
            }
            func_10023A10(src, arg4[i], 0x40);
            arg4[i][3][0] -= arg6;
            arg4[i][3][1] -= arg7;
            arg4[i][3][2] -= arg8;
            func_150A7A48(arg4[i], rotA, arg4[i]);
            func_150A7A48(arg4[i], flip, arg4[i]);
            func_150A7A48(arg4[i], rotB, arg4[i]);
            arg4[i][3][0] += arg6;
            arg4[i][3][1] += arg7;
            arg4[i][3][2] += arg8;
            if (arg18 != 0) {
                func_10023A10((i << 6) + (u8 *)arg4, temp, 0x40);
                func_151EFD00(temp, (i << 6) + (u8 *)arg4);
            }
        }
        dist = func_150AD960(arg6, arg8, arg11, arg13);
        if (arg15 < dist) {
            arg1[4] = 0;
        } else if (dist < arg14) {
            arg1[4] = arg16;
        } else {
            dist -= arg14;
            dist = arg16 * dist / (arg15 - arg14);
            dist = arg16 - dist;
            arg1[4] = dist;
        }
    } else {
        return;
    }
    if (arg0 != NULL && *(s32 *)(arg0 + 0x9C) != 0) {
        saved = *(void **)(arg0 + 0x1D4);
        *(void **)(arg0 + 0x1D4) = arg4;
        func_15034728(arg0);
        *(void **)(arg0 + 0x1D4) = saved;
    }
}
extern u8 D_800C3F08[];

void *func_150356C8(void) {
    u8 count;

    count = D_800C3F00;
    if (count == 0xF) return 0;
    D_800C3F00 = count + 1;
    return ((u8)D_800C3F00 * 0xC) - 0xC + D_800C3F08;
}
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern s32 D_800BE628;
extern void *D_800D1C90[];
extern u8 D_800D9C10;

s32 func_15035714(s32 arg0, u8 *arg1, u8 *arg2, f32 arg3) {
    f32 temp_fa0;
    f32 temp_ft4;
    f32 temp_ft5;
    f32 var_fv0;
    f32 var_fv1;
    s32 sp28;
    u8 *temp_v0;
    s32 index;
    f32 delta;

    sp28 = D_800BE628;
    index = arg1[4];
    temp_v0 = D_800D1C90[index];
    var_fv0 = (f32)(u32)*(u16 *)(temp_v0 + 0xE);
    temp_ft4 = var_fv0;
    temp_ft5 = var_fv0;
    temp_ft4 *= *(f32 *)(arg1 + 0x14C);
    temp_ft5 *= *(f32 *)(arg1 + 0x150);
    temp_fa0 = *(f32 *)(arg1 + 0x150) * (f32)*(s16 *)(temp_v0 + 0x10);
    if ((arg0 == 1) || (arg0 == 0)) {
        delta = (*(f32 *)(arg1 + 0x18) + temp_fa0) - arg3;
        var_fv1 = arg3 - delta;
    } else {
        var_fv1 = *(f32 *)(arg1 + 0x18) + temp_fa0;
    }
    if (func_150A6360((void *)sp28, &D_800D9C10,
                      *(f32 *)(arg2 + 0x30), var_fv1,
                      *(f32 *)(arg2 + 0x38), temp_ft4, temp_ft5,
                      20000.0f) == 0) {
        return 1;
    }
    return 0;
}

typedef struct Game623D0Entry {
    s32 word;
    u8 field4; /* alpha */
    u8 field5; /* RGB */
    u8 field6;
    u8 field7;
    u8 field8; /* actor index */
    u8 actorId;
    u8 attachmentId;
    u8 fieldB; /* set for attachments */
} Game623D0Entry;

typedef struct Game623D0Actor {
    s32 active;
    u8 model;
    u8 kind;
    u8 unk_6;
    u8 opacity;
    u8 unk_8[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[8];
    f32 speed;
    u8 unk_2C[0xF];
    u8 id;
    u8 unk_3C[0x38];
    u8 flags;
    u8 unk_75[0xA3];
    f32 surface;
    u8 unk_11C[0x64];
    f32 floor;
    u8 unk_184[0x50];
    f32 (*matrices)[4][4];
    u8 unk_1D8[0x154];
} Game623D0Actor;

typedef struct Game623D0Model {
    u8 unk_0[0x3F4];
    u8 boneCount;
} Game623D0Model;

typedef struct Game623D0Attachment {
    u8 actorId;
    u8 unk_1[2];
    u8 opacity;
    u8 unk_4[2];
    u8 id;
    u8 unk_7[0x2D];
    s32 matrix;
    u8 unk_38[0x10];
    Game623D0Model *model;
    f32 (*reflections[2])[4][4];
    struct Game623D0Attachment *next;
} Game623D0Attachment;

void func_1502D54C(s32, void *);
s32 func_15031070(void *, void *, s32 *, s32 *);
s32 func_150AD9A0(s32, s32, s32);
s32 func_10003C40(s32, s32, s32, s32);
extern u8 D_800BE9C0;
extern u8 D_800C35EA;
extern u16 D_800C3E7A, D_800C3E7C;
extern f32 (*D_800C3E88)[4][4];
extern s32 D_800C3E8C;
extern void *D_800C3EE0;
extern u8 D_800CC2D0[];
extern u8 *D_800DBFF0;

#define GAME623D0_ACTOR(i) ((Game623D0Actor *)D_800CC2D0 + (i))

/* Queue reflected matrices and colour for an actor and its attachments. */
void func_15035808(s32 mode, s32 index, f32 x, f32 y, f32 z, f32 pitch, f32 yaw,
                   f32 nearDist, f32 farDist, f32 alpha) {
    Game623D0Actor *actor;
    Game623D0Entry *entry;
    s32 color[3];
    s32 matrix;
    s32 bones;
    Game623D0Attachment *part;
    Game623D0Attachment *next;
    s32 parentMatrix;
    s32 limit;
    s32 fade;
    f32 distance;
    s32 opacity;
    s32 partAlpha;
    s32 fixed;
    f32 fadeStart;
    s32 partBones;
    f32 (*dest)[4][4];

    limit = 1400;
    if (D_800C3F00 == 15) {
        return;
    }
    if (mode == 0 && GAME623D0_ACTOR(index)->active != 1) {
        return;
    }
    actor = GAME623D0_ACTOR(index);
    if (actor->matrices == NULL || (actor->flags & 15) == 15) {
        return;
    }

    opacity = actor->opacity;
    if (opacity == 0) {
        return;
    }
    bones = func_1502DB20(actor->model);
    if ((u32)(D_800C3E7C << 6) < (u32)(D_800C3E88 + bones) - D_800C3E8C) {
        return;
    }

    limit = (D_800C35EA == 1) ? 10000 : limit;
    distance = func_150AD9A0(((struct108 *)D_800DBFF0)->unk2F8 - actor->x,
                              ((struct108 *)D_800DBFF0)->unk2FC - actor->y,
                              ((struct108 *)D_800DBFF0)->unk300 - actor->z);
    if (distance > limit) {
        return;
    }
    fadeStart = limit - 200;
    if (distance > fadeStart) {
        fade = ((limit - distance) * 256.0f) / fadeStart;
    } else {
        fade = 256;
    }
    if (opacity != 255) {
        fade = (fade * opacity) >> 8;
    }

    entry = func_150356C8();
    if (entry == NULL) {
        return;
    }
    entry->word = (s32)D_800C3E88;
    func_1502D54C(index, color);
    entry->field5 = color[0];
    entry->field6 = color[1];
    entry->field7 = color[2];
    entry->field8 = index;
    entry->fieldB = 0;
    /* Read the ID from the table for both the actor and its attachments. */
    entry->actorId = GAME623D0_ACTOR(index)->id;
    matrix = (s32)actor->matrices;
    dest = (void *)entry->word;
    func_15034F30((u8 *)actor, (u8 *)entry, mode, (void *)matrix, dest,
                  bones, x, y, z, pitch, yaw,
                  actor->x, actor->y, actor->z,
                  nearDist, farDist, alpha, 0, 0);
    entry->field4 = (entry->field4 * fade) >> 8;
    if (func_15035714(mode, (u8 *)actor, (u8 *)matrix, y)) {
        D_800C3F00--;
        return;
    }
    /* Reserve four rows per bone only if the reflection passed culling. */
    D_800C3E88 = (void *)((f32 (*)[4])D_800C3E88 + bones * 4);
    D_800C3E7A += bones;

    part = D_800C3EE0;
    while (part != NULL) {
        next = part->next;
        if (GAME623D0_ACTOR(index)->id != part->actorId || part->opacity == 0) {
            part = next;
            continue;
        }
        entry = func_150356C8();
        if (entry == NULL) {
            return;
        }
        entry->field5 = color[0];
        entry->field6 = color[1];
        entry->field7 = color[2];
        entry->field8 = index;
        entry->fieldB = 1;
        entry->actorId = GAME623D0_ACTOR(index)->id;
        entry->attachmentId = part->id;
        if (!func_15031070(part, actor, &matrix, &parentMatrix)) {
            part = next;
            continue;
        }

        partBones = 1;
        if (part->model != NULL) {
            partBones = part->model->boneCount;
        }
        if (part->reflections[D_800BE9C0] == NULL) {
            part->reflections[D_800BE9C0] = (void *)func_10003C40(partBones << 6, 1, 2, 0);
        }
        entry->word = (s32)part->reflections[D_800BE9C0];
        dest = (void *)entry->word;
        partAlpha = ((s32)alpha * part->opacity) >> 8;
        fixed = (part->matrix == 0 && part->model == NULL) ? 0 : 1;
        func_15034F30(NULL, (u8 *)entry, mode, (void *)matrix, dest,
                      partBones, x, y, z, pitch, yaw,
                      actor->x, actor->y, actor->z,
                      nearDist, farDist, partAlpha, fixed, 1);
        entry->field4 = (entry->field4 * fade) >> 8;
        part = next;
    }
}

#undef GAME623D0_ACTOR

typedef struct Game35D6CCommand { u32 word0, word1; } Game35D6CCommand;
extern u8 D_80082FC0[], D_80083140[];

Gfx *func_15035D6C(Gfx *gdl, u8 *arg1, s32 r, s32 g, s32 b) {
    u8 *entry;
    s32 alpha;
    s32 i;
    s32 j;

    if ((u8)D_800C3F00 == 0) {
        return gdl;
    }
    gSPSetGeometryMode(gdl++, 0x200);
    for (i = 0; i < (u8)D_800C3F00; i++) {
        entry = &D_800C3F08[i * 12];
        if (entry[11] != 1) {
            continue;
        }
        if (arg1[0] != entry[9]) {
            continue;
        }
        if (arg1[6] != entry[10]) {
            continue;
        }
        alpha = (arg1[3] * entry[4]) >> 8;
        gDPPipeSync(gdl++);
        gSPSegment(gdl++, 3, *(u32 *)entry);
        gDPSetEnvColor(gdl++, r, g, b, alpha);
        if (alpha < 255) {
            gSPSegment(gdl++, 8, D_80082FC0);
        } else {
            gSPSegment(gdl++, 8, D_80083140);
        }
        for (j = 0; j < arg1[0x14]; j++) {
            if (!(arg1[0x13] & (1 << j))) {
                gSPDisplayList(gdl++, (*(Gfx ***)(arg1 + 0x24))[j]);
            }
        }
    }
    gSPClearGeometryMode(gdl++, 0x200);
    return gdl;
}

void *func_1502CCFC(void *, s32, void *, s32, s32, s32 *, s32, s32);

void *func_15035FE8(Game35D6CCommand *gfx, void *arg1) {
    Game623D0Entry *entry;
    s32 colors[4];
    s32 i;

    if ((u8)D_800C3F00 == 0) {
        return gfx;
    }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9FFFFFF; g->word1 = 0x200004; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xD9EEFFFF; g->word1 = 0; }
    { Game35D6CCommand *g = gfx++; g->word0 = 0xE2001E01; g->word1 = 0; }
    for (i = 0; i < (u8)D_800C3F00; i++) {
        entry = &((Game623D0Entry *)D_800C3F08)[i];
        if (entry->fieldB != 0) {
            continue;
        }
        colors[0] = entry->field5;
        colors[1] = entry->field6;
        colors[2] = entry->field7;
        colors[3] = 0xFF;
        gfx = func_1502CCFC(gfx, entry->field8, arg1, entry->word, entry->field4, colors, 0, 1);
    }
    return gfx;
}
void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

void func_15036148(void) {
    Game623D0Actor *actor;
    s16 height;
    s16 output1;
    s16 output2;
    s32 index;

    if (!(*(s32 *)(D_800DBFF0 + 0x5F0) & 1)) {
        for (index = 0; index != 25; index++) {
            actor = (Game623D0Actor *)(D_800CC2D0 + index * 0x32C);
            if (actor->active != 0 && (actor->kind == 0 || actor->kind == 1)) {
                if (actor->surface != -10000.0f && actor->surface < actor->y &&
                    actor->floor < actor->surface && actor->speed > 5.0f) {
                    func_1507C3E0(actor, &height, &output1, &output2);
                    if ((f32)height < actor->surface - actor->floor) {
                        func_15035808(1, index, actor->x, actor->surface,
                                       actor->z, 0.0f, 0.0f, 100.0f,
                                       150.0f, 127.0f);
                    }
                }
            }
        }
    }
}
