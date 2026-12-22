#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_18A8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

typedef struct Game18A8F0Node {
    u8 pad0[0xC];
    struct Game18A8F0Node *next;
} Game18A8F0Node;

typedef struct Game18A8F0ListNode {
    struct Game18A8F0ListNode *next;
} Game18A8F0ListNode;

typedef struct Game18A8F0ValueNode {
    s32 value;
    f32 field_4;
    f32 field_8;
    s32 field_C;
} Game18A8F0ValueNode;

extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_100226F0(void *arg0, s32 arg1);
extern void *D_800DCD78;

void *func_1515D440(void) {
    void *temp_v0;

    temp_v0 = func_10003C40(0x10, 1, 2, 0);
    func_100226F0(temp_v0, 0x10);
    return temp_v0;
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);

void *func_1515D480(s32 arg0) {
    void *allocation;

    allocation = func_10003C40((arg0 * 0x60), 1, 2, 0);
    func_100226F0(allocation, (arg0 * 0x60));
    return allocation;
}
extern u8 D_800DCD20[];
extern u8 D_800DCD27;
extern s32 D_800DCD7C;

void func_1515D4D4(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    if (arg3 >= D_800DCD27) {
        D_800DCD20[0] = arg0;
        D_800DCD20[1] = arg1;
        D_800DCD20[2] = arg2;
        D_800DCD7C = 1;
        D_800DCD27 = arg3;
    }
}
void *func_1515D520(void) {
    s32 *node;
    s32 *cursor;

    node = (s32 *)func_10003C40(0x34, 1, 2, 2);
    if (node != 0) {
        func_100226F0(node, 0x34);
        if (D_800DCD78 != 0) {
            cursor = D_800DCD78;
            while (*cursor != 0) {
                cursor = (s32 *)*cursor;
            }
            *cursor = (s32)node;
        } else {
            D_800DCD78 = node;
        }
        *node = 0;
    }
    return node;
}
void *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void *func_1515D5AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, u8 arg9) {
    return func_1515D5F8(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, (u8) (s32) arg9);
}
void *func_1515D520();                              /* extern */

void *func_1515D5F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, u8 arg9) {
    void *temp_v0;

    temp_v0 = func_1515D520();
    if (temp_v0 != 0) {
        *(s8 *)((u8 *)temp_v0 + 4) = 0;
        *(s8 *)((u8 *)temp_v0 + 5) = (s8) arg4;
        *(s8 *)((u8 *)temp_v0 + 6) = (s8) arg5;
        *(s8 *)((u8 *)temp_v0 + 7) = (s8) arg6;
        *(s8 *)((u8 *)temp_v0 + 8) = (s8) arg7;
        *(s8 *)((u8 *)temp_v0 + 9) = (s8) arg8;
        *(u8 *)((u8 *)temp_v0 + 0xB) = arg9;
        *(s8 *)((u8 *)temp_v0 + 0xA) = 0;
        *(s16 *)((u8 *)temp_v0 + 0xE) = (s16) arg0;
        *(s16 *)((u8 *)temp_v0 + 0x10) = (s16) arg1;
        *(s16 *)((u8 *)temp_v0 + 0x12) = (s16) arg2;
        *(s8 *)((u8 *)temp_v0 + 0x2F) = (s8) arg3;
        *(s8 *)((u8 *)temp_v0 + 0x2C) = 0x7F;
        *(s8 *)((u8 *)temp_v0 + 0x2D) = 0;
        *(s8 *)((u8 *)temp_v0 + 0x2E) = 0;
    }
    return temp_v0;
}
void func_1515D69C(void) {
    void *var_v0;

    var_v0 = D_800DCD78;
    if (var_v0 != 0) {
        do {
            *(s8 *)((u8 *)var_v0 + 0xC) = 0;
            *(s8 *)((u8 *)var_v0 + 0x30) = 0;
            var_v0 = *(void **)((u8 *)var_v0 + 0);
        } while (var_v0 != 0);
    }
}
void func_1515D6C8(void) {

}
extern u8 D_800BE9C0;
extern s32 D_800DCD10[];
void func_1515EF74(s32);

typedef struct Game18A8F0Command {
    u32 w0;
    u32 w1;
} Game18A8F0Command;

#define GAME18A8F0_FIX_INT(x) ((x) >> 16)
#define GAME18A8F0_FIX_FRAC(x) ((x) & 0xFFFF)
#define GAME18A8F0_PACK16(hi, lo) (((hi) << 16) | ((lo) & 0xFFFF))
Game18A8F0Command *func_1515D6D0(Game18A8F0Command *arg0, s32 arg1) {
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB020000; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    func_1515EF74((s32)&D_800BE628[arg1].matrices[D_800BE9C0]);
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100000; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(D_800DCD10[0]), GAME18A8F0_FIX_INT(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100008; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(D_800DCD10[0]), GAME18A8F0_FIX_INT(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100004; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10000C; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100010; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(D_800DCD10[0]), GAME18A8F0_FIX_FRAC(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100018; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(D_800DCD10[0]), GAME18A8F0_FIX_FRAC(D_800DCD10[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100014; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10001C; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(D_800DCD10[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100020; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100024; command->w1 = GAME18A8F0_PACK16(D_800DCD10[3], 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100028; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10002C; command->w1 = GAME18A8F0_PACK16(D_800DCD10[3], 0); }
    return arg0;
}
typedef struct Game18A8F0Light {
    struct Game18A8F0Light *next;
    u8 unk_4;
    u8 color[3];
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C;
    u8 unk_D;
    s16 position[3];
    s16 cache[4][3];
    u8 unk_2C[0x3];
    u8 unk_2F;
    u8 cacheMask;
} Game18A8F0Light;

typedef struct Game18A8F0LightOutput {
    u8 color[3];
    u8 unk_3;
    u8 colorCopy[3];
    u8 unk_7;
    s8 direction[3];
    u8 unk_B;
    u8 unk_C;
    u8 unk_D[0x13];
    s16 position[3];
    u8 unk_26[0x2];
    s16 positionCopy[3];
    u8 unk_2E[0x2];
} Game18A8F0LightOutput; /* 0x30 */

void func_1515E278(s32, s32, s32, s32, u8 *, u32, s32);
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
void func_1515EC78(Game18A8F0Light *, s32, Game18A8F0LightOutput *, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
typedef struct Game18A8F0Camera {
    u8 pad0[0x2BC];
    Vec3f eye;
    u8 pad2C8[0x30];
    Vec3f position;
    u8 pad304[0x69C];
} Game18A8F0Camera; /* 0x9A0 */
extern Game18A8F0Camera *D_800DBFF0;
extern s8 D_800DCD30[][3];
extern u8 D_800DCD40[];
extern u8 D_800BE9C0;

Game18A8F0Command *func_1515D914(Game18A8F0Command *gdl, s32 viewport, s32 x, s32 y, s32 z, u32 arg5,
                                 Game18A8F0LightOutput *lights, s32 maxLights, u8 *ambient, s8 *countOut,
                                 s32 mask, u8 *history, s32 flags, Game18A8F0Light **listOut) {
    s32 i;
    s32 k;
    s32 count;
    s32 extra;
    s32 viewMask;
    s16 pos[3];
    u8 col[3];
    u8 col2[3];
    Game18A8F0Light *node;
    Game18A8F0Light *nodes[11];
    s32 dist[11];
    s32 d;
    u8 colB[3];
    u8 colC[3];
    u8 scaleB;
    u8 scaleC;
    f32 len;
    f32 dir[3];
    s32 lp[3];
    f32 *src;

    func_1515E278(x, y, z, mask, col, arg5, flags);
    // RULE-EXCEPTION: named mask (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM computes 1 << viewport again before
    // each light loop (0x1515DC78, 0x1515E0BC) and does not show this local; writing the shift out moves the stack
    // slots (score 316).
    viewMask = 1 << viewport;
    if (flags & 2) {
        func_1515E43C(x, y, z, mask, colB, colC, &scaleB, &scaleC);
        for (i = 0; i < 3; i++) {
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): level holds the colour raised
            // by scaleB, then the same colour raised by scaleC. The ROM puts both in $v0 (0x1515D9EC, 0x1515DA14), which does not
            // prove one shared local; two separate locals score 235.
            u8 level;

            level = (((0xFF - col[i]) * scaleB) >> 8) + col[i];
            col2[i] = (colB[i] * level) >> 8;
            level = (((0xFF - col[i]) * scaleC) >> 8) + col[i];
            col[i] = (colC[i] * level) >> 8;
        }
    }
    for (i = 0; i < 3; i++) {
        if (history != NULL) {
            if (!(flags & 8)) {
                col[i] = (col[i] + history[i] * 3) >> 2;
            }
            history[i] = col[i];
        }
        ambient[i] = ambient[i + 4] = col[i];
    }
    for (i = 0; i < maxLights; i++) {
        dist[i] = 0x7FFFFFFF;
    }
    if (!(flags & 1)) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    } else {
        dir[0] = D_800DBFF0[viewport].eye.x - D_800DBFF0[viewport].position.x;
        dir[1] = D_800DBFF0[viewport].eye.y - D_800DBFF0[viewport].position.y;
        dir[2] = D_800DBFF0[viewport].eye.z - D_800DBFF0[viewport].position.z;
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (len != 0.0f) {
            pos[0] = dir[0] * (1000.0f / len) + x;
            pos[1] = dir[1] * (1000.0f / len) + y;
            pos[2] = dir[2] * (1000.0f / len) + z;
        } else {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
        }
    }
    count = 0;
    for (node = D_800DCD78; node != NULL; node = node->next) {
        if (((node->unk_C & viewMask) || (flags & 0x20) || !(node->unk_8 & 1)) && (node->unk_8 & mask) &&
            node->unk_9 == 0 && !(node->unk_A & viewMask)) {
            if (node->unk_4 == 0) {
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess. The ROM computes maxLights - 1 at 0x1515DCF0, before
                // flags & 4 at 0x1515DCF8; without this test the two swap places and gdl and flags trade $s3 and $s2
                // (score 600).
                if (maxLights - 1 > 0) {
                }
                lp[0] = node->position[0];
                if (lp[0] != -0x8000) {
                    lp[1] = node->position[1];
                    lp[2] = node->position[2];
                } else {
                    src = (f32 *)((node->position[1] << 16) | (node->position[2] & 0xFFFF));
                    lp[0] = src[0];
                    lp[1] = src[1];
                    lp[2] = src[2];
                }
                d = (pos[0] - lp[0]) * (pos[0] - lp[0]) + (pos[1] - lp[1]) * (pos[1] - lp[1]) + (pos[2] - lp[2]) * (pos[2] - lp[2]);
                if (!(flags & 4) && (node->unk_2F << 17) < d) {
                    d = 0x7FFFFFFF;
                }
            }
            // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
            // here, so its wording and position are a guess. The ROM computes flags & 4 at 0x1515DCF8, in the delay slot of
            // the unk_4 test, so also for nodes that never use it; without this test it is computed only
            // inside the unk_4 == 0 block (score 650).
            if (flags & 4) {
            }
            for (i = 0; i < maxLights - 1; i++) {
                if (d < dist[i]) {
                    for (k = maxLights - 2; k > i; k--) {
                        dist[k] = dist[k - 1];
                        nodes[k] = nodes[k - 1];
                    }
                    dist[i] = d;
                    nodes[i] = node;
                    if (count != maxLights - 1) {
                        count++;
                    }
                    break;
                }
            }
        }
    }
    if (maxLights != 0) {
        if (count & 1) {
            extra = 1;
            if (listOut != NULL) {
                listOut[count] = NULL;
            }
        } else {
            extra = 0;
        }
        if (countOut != NULL) {
            if (extra != 0) {
                *countOut = (count + extra + 1) | 0x80;
            } else {
                *countOut = count + extra + 1;
            }
        }
        { Game18A8F0Command *command = gdl++; command->w0 = 0xDB020000; command->w1 = (count + extra) * 0x30 + 0x30; }
    } else {
        if (countOut != NULL) {
            *countOut = count;
        }
        { Game18A8F0Command *command = gdl++; command->w0 = 0xDB020000; command->w1 = count * 0x30; }
    }
    if (maxLights != 0) {
        Game18A8F0LightOutput *light = &lights[D_800BE9C0 * maxLights + count];

        light->direction[0] = D_800DCD30[viewport][0];
        light->direction[1] = D_800DCD30[viewport][1];
        light->direction[2] = D_800DCD30[viewport][2];
        if (flags & 2) {
            light->color[0] = light->colorCopy[0] = col2[0];
            light->color[1] = light->colorCopy[1] = col2[1];
            light->color[2] = light->colorCopy[2] = col2[2];
        } else {
            light->color[0] = light->colorCopy[0] = 0;
            light->color[1] = light->colorCopy[1] = 0;
            light->color[2] = light->colorCopy[2] = 0;
        }
        light -= count;
        for (i = 0; i < count; i++) {
            node = nodes[i];
            if (listOut != NULL) {
                listOut[i] = node;
            }
            if (flags & 0x20) {
                node->unk_C |= viewMask;
            }
            // RULE-EXCEPTION: single-case switch (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows one test of
            // unk_4 against 0, at 0x1515E0C8, which a plain if also gives; with the plain if gdl and flags trade $s3 and $s2 (score 595).
            switch (node->unk_4) {
                case 0:
                    func_1515EC78(node, viewport, light, x, y, z, flags);
                    break;
            }
            { Game18A8F0Command *command = gdl++; command->w0 = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command->w1 = (u32)light; }
            light++;
        }
        if (extra != 0) {
            { Game18A8F0Command *command = gdl++; command->w0 = ((((u32)(i * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command->w1 = (u32)D_800DCD40; }
        }
        { Game18A8F0Command *command = gdl++; command->w0 = ((((u32)((i + extra + 1) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command->w1 = (u32)&lights[D_800BE9C0 * maxLights + i]; }
        { Game18A8F0Command *command = gdl++; command->w0 = ((((u32)((i + extra + 2) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command->w1 = (u32)ambient; }
    }
    return gdl;
}
struct Game18A8F0SearchNode;
typedef struct {
    u8 pad0[0x18];
    u32 field_18;
    u32 field_1C;
} Game18A8F0ColorResult;

Game18A8F0ColorResult *func_1515EB84(s32, s32, s32, s32,
                                     struct Game18A8F0SearchNode *);
void func_1515E43C(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
extern u8 D_800DCD23;
extern struct Game18A8F0SearchNode *D_800DCD80;

void func_1515E278(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u32 arg5, s32 arg6) {
    Game18A8F0ColorResult *result;
    s32 i;
    s32 value;
    u8 tint[3];
    u8 colorA[3];
    u8 colorB[3];
    u8 amountA;
    u8 amountB;
    u8 *out;
    s32 scale;
    u8 level;

    result = func_1515EB84(arg0, arg1, arg2, arg3, D_800DCD80);
    if (result != NULL) {
        arg4[0] = result->field_18 & 0xFF;
        arg4[1] = (result->field_18 >> 8) & 0xFF;
        arg4[2] = (result->field_18 >> 16) & 0xFF;
    } else {
        scale = 0x100 - (((arg5 >> 5) & 3) << 6);
        out = arg4;
        for (i = 0; i < 3; i++) {
            *out++ = (D_800DCD20[i] * scale) >> 8;
        }
    }
    if (arg6 & 0x10) {
        func_1515E43C(arg0, arg1, arg2, arg3, colorA, colorB, &amountA, &amountB);
        out = arg4;
        for (i = 0; i < 3; i++) {
            level = (((0xFF - *out) * amountA) >> 8) + *out;
            tint[i] = (colorA[i] * level) >> 8;
            level = (((0xFF - *out) * amountB) >> 8) + *out;
            *out = (colorB[i] * level) >> 8;
            value = *out + ((tint[i] * 7) >> 3);
            if (value >= 0x100) {
                value = 0xFF;
            }
            *out = value;
            out++;
        }
    }
}
extern u8 D_800DCD24[];
extern u8 D_800DCD28[];
extern u8 D_800DCD3C;
extern u8 D_800DCD3D;
extern struct Game18A8F0SearchNode *D_800DCD84;

void func_1515E43C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4,
                   u8 *arg5, u8 *arg6, u8 *arg7) {
    Game18A8F0ColorResult *temp_v0;

    temp_v0 = func_1515EB84(arg0, arg1, arg2, 0, D_800DCD84);
    if (temp_v0 != 0) {
        arg4[0] = temp_v0->field_18 & 0xFF;
        arg4[1] = (temp_v0->field_18 >> 8) & 0xFF;
        arg4[2] = (temp_v0->field_18 >> 16) & 0xFF;
        arg5[0] = temp_v0->field_1C & 0xFF;
        arg5[1] = (temp_v0->field_1C >> 8) & 0xFF;
        arg5[2] = (temp_v0->field_1C >> 16) & 0xFF;
        *arg6 = (temp_v0->field_1C >> 24) & 0xFF;
        *arg7 = (temp_v0->field_18 >> 24) & 0xFF;
    } else {
        arg4[0] = D_800DCD24[0];
        arg4[1] = D_800DCD24[1];
        arg4[2] = D_800DCD24[2];
        arg5[0] = D_800DCD28[0];
        arg5[1] = D_800DCD28[1];
        arg5[2] = D_800DCD28[2];
        *arg6 = D_800DCD3C;
        *arg7 = D_800DCD3D;
    }
}
extern u8 D_800DCD40[];

u32 *func_1515E544(u32 *arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    s32 count;
    s32 special;
    s32 index;

    count = arg3 & 0x7F;
    if (count != arg3) {
        special = 1;
    } else {
        special = 0;
    }
    { u32 *command = arg0; arg0 += 2; command[0] = 0xDB020000; command[1] = count * 0x30; }
    for (index = 0; index < count - special - 1; index++) {
        u32 *command = arg0; arg0 += 2; command[0] = ((((u32)(index * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((D_800BE9C0 * arg2 + index) * 0x30) + arg1;
    }
    if (special != 0) {
        u32 *command = arg0; arg0 += 2; command[0] = ((((u32)(index * 0x30 + 0x60) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = (u32)D_800DCD40;
    }
    { u32 *command = arg0; arg0 += 2; command[0] = ((((u32)((index + special + 1) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = ((D_800BE9C0 * arg2 + index) * 0x30) + arg1; }
    { u32 *command = arg0; arg0 += 2; command[0] = ((((u32)((index + special + 2) * 0x30U + 0x30) >> 3) & 0xFF) << 8) | 0xDC280000 | 0xA; command[1] = arg4; }
    return arg0;
}

void func_1515E278(s32, s32, s32, s32, u8 *, u32, s32);
extern u8 D_800D9E21;


extern Game18A8F0Light *D_800D9E28[];

void func_1515E888(s32 arg0, s32 x, s32 y, s32 z, s32 mode,
                   u8 *color, u32 flags, s32 options) {
    Vec3f *pos;
    Vec3f *rgb;
    Vec3f position;
    Vec3f channels;
    f32 intensity, dist, amount;
    s32 count, index, value;
    s32 lights;
    Game18A8F0Light **slot;
    Game18A8F0Light *light;

    func_1515E278(x, y, z, mode, color, flags, options);
    channels.x = color[0];
    channels.y = color[1];
    channels.z = color[2];
    index = 0;
    lights = D_800D9E21 & 0x7F;
    count = lights - 1;
    pos = &position;
    rgb = &channels;
    if (count > 0) for (slot = D_800D9E28;;) {
        light = *slot;
        index++;
        if (light != 0) {
            position.x = light->position[0];
            position.y = light->position[1];
            position.z = light->position[2];
            intensity = light->unk_2F * 2048.0f;
            dist = (pos->z - (f32)z) * (pos->z - (f32)z) +
                   ((pos->x - (f32)x) * (pos->x - (f32)x) +
                    (pos->y - (f32)y) * (pos->y - (f32)y));
            amount = intensity / dist;
            if (amount > 1.0f) amount = 1.0f;
            rgb->x += amount * light->color[0];
            rgb->y += amount * light->color[1];
            rgb->z += amount * light->color[2];
        }
        slot++;
        if (index == count) break;
    }
    value = channels.x;
    if (value >= 256) value = 255;
    color[0] = value;
    value = channels.y;
    if (value >= 256) value = 255;
    color[1] = value;
    value = channels.z;
    if (value >= 256) value = 255;
    color[2] = value;
}

typedef struct Game18A8F0SearchActor {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    u8 pad38[0x148];
    f32 field_180;
    u8 pad184[0x1A8];
} Game18A8F0SearchActor;

typedef struct Game18A8F0SearchEntry {
    u8 pad0[0x14];
    u8 field_14;
    u8 field_15;
    u8 pad16[2];
    u32 flags_18;
} Game18A8F0SearchEntry;

typedef struct Game18A8F0SearchNode {
    struct Game18A8F0SearchNode *next;
    Game18A8F0SearchEntry *entry;
} Game18A8F0SearchNode;

s32 func_150A1DA0(Game18A8F0SearchActor *, Game18A8F0SearchEntry *, s32);

Game18A8F0ColorResult *func_1515EB84(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                                     Game18A8F0SearchNode *arg4) {
    Game18A8F0SearchActor actor;
    Game18A8F0SearchEntry *entry;

    actor.x = (f32)arg0;
    actor.y = (f32)arg1;
    actor.field_180 = (f32)arg1;
    actor.field_30 = (f32)arg1;
    actor.field_2C = (f32)arg0;
    actor.z = (f32)arg2;
    actor.field_34 = (f32)arg2;
    if (arg4 != 0) {
        do {
            entry = arg4->entry;
            if ((entry->field_14 == 0) &&
                ((arg3 == 0) || (((entry->flags_18 >> 24) & arg3) != 0)) &&
                (((entry->field_15 >> 2) == 0x18) ||
                 ((entry->flags_18 >> 31) == 0)) &&
                (func_150A1DA0(&actor, entry, 0) == 0)) {
                return (Game18A8F0ColorResult *)arg4->entry;
            }
            arg4 = arg4->next;
        } while (arg4 != 0);
    }
    return 0;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
extern u8 D_800D9C10[];


void func_1515EC78(Game18A8F0Light *light, s32 slot, Game18A8F0LightOutput *output, s32 x, s32 y,
                   s32 z, s32 flags) {
    s32 i;
    f32 transformed[3];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    s32 normal[3];
    s32 position[3];
    f32 *source;

    position[0] = light->position[0];
    if (position[0] != -0x8000) {
        position[1] = light->position[1];
        position[2] = light->position[2];
    } else {
        source = (f32 *)((light->position[1] << 16) | (light->position[2] & 0xFFFF));
        position[0] = source[0];
        position[1] = source[1];
        position[2] = source[2];
    }
    if (flags & 2) {
        dx = position[0] - x;
        dy = position[1] - y;
        dz = position[2] - z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance) {
            // RULE-EXCEPTION: reuse, distance becomes the scale; the reference has exactly four words (0x6C..0x60) between transformed (0x70) and normal (0x54), a separate scale local grows the frame to 0x88 (scores 2341)
            distance = 127.0f / distance;
            dx *= distance;
            dy *= distance;
            dz *= distance;
        } else {
            dx = 127.0f;
            dy = 0.0f;
            dz = 0.0f;
        }
        normal[0] = dx;
        normal[1] = dy;
        normal[2] = dz;
    } else {
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 127;
    }
    if (light->cacheMask & (1 << slot)) {
        position[0] = light->cache[slot][0];
        position[1] = light->cache[slot][1];
        position[2] = light->cache[slot][2];
    } else {
        func_150A7960(D_800D9C10 + (slot << 6),
                     position[0], position[1], position[2],
                     &transformed[0], &transformed[1], &transformed[2]);
        position[0] = transformed[0];
        position[1] = transformed[1];
        position[2] = transformed[2];
        light->cache[slot][0] = position[0];
        light->cache[slot][1] = position[1];
        light->cache[slot][2] = position[2];
        light->cacheMask |= (1 << slot);
    }
    for (i = 0; i < 3; i++) {
        output->color[i] = light->color[i];
        output->colorCopy[i] = light->color[i];
        output->direction[i] = normal[i];
        output->position[i] = position[i];
        output->positionCopy[i] = position[i];
    }
    output->unk_C = light->unk_2F;
}

f32 func_1515F008(s32, s32);
void func_1515F040(f32, s32);
void func_1515F0AC(f32, s32);
void func_1515EF74(s32 arg0) {
    func_1515F040(1.0f / func_1515F008(arg0, 0), 0);
    func_1515F040(1.0f / func_1515F008(arg0, 5), 1);
    func_1515F040(1.0f / func_1515F008(arg0, 0xA), 2);
    func_1515F0AC(-func_1515F008(arg0, 0xE), 3);
}
f32 func_1515F008(s32 arg0, s32 arg1) {
    s32 value;
    s16 *temp_v1;

    temp_v1 = (s16 *)arg0 + arg1;
    value = *temp_v1;
    temp_v1 = (s16 *)((u8 *)temp_v1 + 0x20);
    value = *(u16 *)temp_v1 | (value * 0x10000);
    return (f32)value * 0.000015258789f;
}
extern s32 D_800DCD10[];

void func_1515F040(f32 arg0, s32 arg1) {
    f32 var_fv0;

    var_fv0 = 32767.0f;
    if (var_fv0 <= arg0) {
        arg0 = var_fv0;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    arg0 *= 65536.0f;
    D_800DCD10[arg1] = (s32) arg0;
}
extern s32 D_800DCD10[];

void func_1515F0AC(f32 arg0, s32 arg1) {
    f32 var_fv0;

    var_fv0 = 32767.0f;
    if (arg0 >= var_fv0) {
        arg0 = var_fv0;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    D_800DCD10[arg1] = (s32) arg0;
}
void func_10004074(s32);

void func_1515F10C(Game18A8F0ListNode *arg0) {
    Game18A8F0ListNode *var_a1;
    Game18A8F0ListNode *var_v0;

    var_a1 = D_800DCD78;
    var_v0 = 0;
    if (var_a1 != arg0) {
        do {
            var_v0 = var_a1;
            var_a1 = var_a1->next;
        } while (var_a1 != arg0);
    }
    if (var_v0 != 0) {
        var_v0->next = var_a1->next;
    } else {
        D_800DCD78 = var_a1->next;
    }
    func_10004074((s32)var_a1);
}
void func_1515F170(s32 arg0, u8 arg1) {
    void *var_v0;

    var_v0 = D_800DCD78;
    if (var_v0 != 0) {
        do {
            if (arg0 == *(u8 *)((u8 *)var_v0 + 0xB)) {
                *(s8 *)((u8 *)var_v0 + 9) = (s8) (arg1 & 0xFF);
            }
            var_v0 = *(void **)((u8 *)var_v0 + 0);
        } while (var_v0 != 0);
    }
}
f32 func_15144598(void *);
extern Game18A8F0ValueNode *func_10003C6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

Game18A8F0ValueNode *func_1515F1B0(s32 arg0) {
    Game18A8F0ValueNode *var_v1;

    var_v1 = func_10003C6C(0x10, 1, 2, 0, 1);
    if (var_v1 == 0) {
        return 0;
    }
    var_v1->value = arg0;
    if (arg0 != 0) {
        var_v1->field_4 = func_1514462C((void *) arg0);
    } else {
        var_v1->field_4 = 0.0f;
    }
    if (arg0 != 0) {
        var_v1->field_8 = func_15144598((void *) arg0);
    } else {
        var_v1->field_8 = 0.0f;
    }
    var_v1->field_C = 0;
    return var_v1;
}
void func_1515F25C(Game18A8F0Node **arg0, Game18A8F0Node *arg1) {
    arg1->next = *arg0;
    *arg0 = arg1;
}
extern void (*D_8008B090[])(void *, void *);

void func_1515F270(void *arg0, void *arg1) {
    void (*temp_v1)(void *, void *);
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)arg1 + 0x18);
    if ((temp_v0 >= 0) && (temp_v0 < 0xC)) {
        temp_v1 = D_8008B090[temp_v0];
        if (temp_v1 != 0) {
            temp_v1(arg0, arg1);
        }
    }
}
s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_1515F2B8(void *arg0, s32 arg1) {
    func_1505D024(arg0, 0x6001D, *(u16 *)((u8 *)arg0 + 0x7A), -1);
}
typedef struct {
    u8 pad_0[0x3B];
    u8 field_3B;
} Game18A8F0State;

typedef struct {
    u8 pad_0[0x1C];
    s32 field_1C;
} Game18A8F0Selection;

extern void (*D_8008B0C0[])(void);

void func_1515F2E8(Game18A8F0State *arg0, Game18A8F0Selection *arg1) {
    s32 temp_v0;

    if (arg0->field_3B == 1) {
        temp_v0 = arg1->field_1C;
        if ((temp_v0 >= 0) && (temp_v0 < 3)) {
            D_8008B0C0[temp_v0]();
        }
    }
}
extern f32 D_800DCD94;
extern f32 D_800DCD98;
extern f32 D_800DCD9C;

void func_1515F338(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = ((u8 *)D_800DCD20)[0];
    g = ((u8 *)D_800DCD20)[1];
    b = ((u8 *)D_800DCD20)[2];
    if (D_800DCD94 != 97.0f) {
        D_800DCD94 += (97.0f - D_800DCD94) * 0.5f;
        r = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 96.0f) {
        D_800DCD98 += (96.0f - D_800DCD98) * 0.5f;
        g = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 98.0f) {
        D_800DCD9C += (98.0f - D_800DCD9C) * 0.5f;
        b = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(r, g, b, 0);
}
void func_1515F5C4(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = ((u8 *)D_800DCD20)[0];
    g = ((u8 *)D_800DCD20)[1];
    b = ((u8 *)D_800DCD20)[2];
    if (D_800DCD94 != 229.0f) {
        D_800DCD94 += (229.0f - D_800DCD94) * 0.5f;
        r = (u8)(u32)D_800DCD94;
    }
    if (D_800DCD98 != 253.0f) {
        D_800DCD98 += (253.0f - D_800DCD98) * 0.5f;
        g = (u8)(u32)D_800DCD98;
    }
    if (D_800DCD9C != 160.0f) {
        D_800DCD9C += (160.0f - D_800DCD9C) * 0.5f;
        b = (u8)(u32)D_800DCD9C;
    }
    func_1515D4D4(r, g, b, 0);
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                        /* extern */
extern f32 D_800A6530;
extern f32 D_800BE9A4;
extern f32 D_800DCDA0;

void func_1515F850(s32 arg0, s32 arg1) {
    f32 temp_fv0;
    f32 temp_fa1;
    f32 temp_ft4;
    f32 temp_ft5;
    u8 color[3];

    color[0] = *(u8 *)((u8 *)D_800DCD20 + 0);
    color[1] = *(u8 *)((u8 *)D_800DCD20 + 1);
    color[2] = *(u8 *)((u8 *)D_800DCD20 + 2);
    temp_fv0 = func_15047D60(D_800DCDA0);
    temp_fa1 = (temp_fv0 * 29.5f) + 127.5f;
    temp_ft4 = (temp_fv0 * 71.0f) + 109.0f;
    temp_ft5 = (temp_fv0 * 26.0f) + 26.0f;
    D_800DCDA0 += D_800A6530 * D_800BE9A4;
    D_800DCDA0 = func_15144B68(D_800DCDA0);
    if (temp_fa1 != D_800DCD94) {
        D_800DCD94 += (temp_fa1 - D_800DCD94) * 0.5f;
        color[0] = (u8) (u32) D_800DCD94;
    }
    if (temp_ft4 != D_800DCD98) {
        D_800DCD98 += (temp_ft4 - D_800DCD98) * 0.5f;
        color[1] = (u8) (u32) D_800DCD98;
    }
    if (temp_ft5 != D_800DCD9C) {
        D_800DCD9C += (temp_ft5 - D_800DCD9C) * 0.5f;
        color[2] = (u8) (u32) D_800DCD9C;
    }
    func_1515D4D4((s32) color[0], (s32) color[1], (s32) color[2], 0);
}
void func_1515FB70(Game18A8F0State *arg0, Game18A8F0Selection *arg1) {
    s32 index;

    if (arg0->field_3B == 1) {
        index = arg1->field_1C;
        // RULE-EXCEPTION: empty test, the reference loads and tests the selection (0x1515FB80 lw v0,0x1C(a1); 0x1515FB84 bltz v0) with nothing guarded; a lone `index >= 0` test or no test loses both (score 725); other upper bounds also score 0, `< 3` follows func_1515F2E8
        if ((index >= 0) && (index < 3)) {
        }
    }
}
void func_1515FB94(void *arg0, s32 arg1) {
    func_1505D024(arg0, 0x6002D, *(u16 *)((u8 *)arg0 + 0x7A), -1);
}
typedef struct Game18A8F0Actor {
    u8 pad0[0x7A];
    u16 field_7A;
    u8 pad7C[0x2B0];
} Game18A8F0Actor;

typedef struct Game18A8F0LookupResult {
    u8 pad0[0x98];
    Game18A8F0Actor *actor_98;
} Game18A8F0LookupResult;

Game18A8F0LookupResult *func_15105C24(s32);
extern Game18A8F0Actor D_800CC2D0[];

void func_1515FBC4(Game18A8F0Actor *arg0, s32 arg1) {
    Game18A8F0LookupResult *result;
    Game18A8F0Actor *actor = 0;
    s32 actor_index;

    result = func_15105C24(arg1);
    if (result != 0) {
        actor = result->actor_98;
    }
    if (actor != 0) {
        actor_index = actor - D_800CC2D0;
    } else {
        actor_index = -1;
    }
    func_1505D024(arg0, 0x6002E, arg0->field_7A, actor_index);
}
s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_1515FC34(s32 arg0, s32 arg1) {
    func_1505D024((void *)arg0, 0x33, 0xC000, -1);
}
struct Blood36C3CActor;
void func_15136C3C(struct Blood36C3CActor *, u8, u8, u8, u8, u8, u8, s32);
void func_15145A50(u8 *);
void func_1507CD64(u8 *, s32);
s32 func_150AD960(s16, s16, s32, s32);
extern f32 D_800A6534;

void func_1515FC60(u8 *arg0, u8 *arg1) {
    s32 distance;
    f32 limit;
    f32 scaled;

    if (*(u8 **)(arg0 + 0x31C) != 0 && (*(u8 **)(arg0 + 0x31C))[0x120] == 0) {
        if (*(u32 *)(arg1 + 0x1C) != 0) {
            scaled = (f32)*(u32 *)(arg1 + 0x1C) * D_800A6534;
            distance = func_150AD960(*(s16 *)arg1, *(s16 *)(arg1 + 4),
                                     (s32)*(f32 *)(arg0 + 0x14),
                                     (s32)*(f32 *)(arg0 + 0x1C));
            limit = (f32)*(s16 *)(arg1 + 6) * scaled - (f32)*(s16 *)(arg0 + 0xE4);
            if ((f32)distance < limit) {
                return;
            }
        }
        func_1505D024(arg0, 0x2F, 0, -1);
        func_15136C3C((struct Blood36C3CActor *)arg0, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg0);
        func_1507CD64(arg0, 6);
    }
}

/*
 * This unit's complete .data section, 0x8008B090-0x8008B0CC plus end-of-object padding to 0x8008B0D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008B090[])(void *, void *) = {
    (void (*)(void *, void *))func_1515F2B8,
    (void (*)(void *, void *))func_1515F2E8,
    (void (*)(void *, void *))func_1515FB70,
    func_150AF2E0,
    (void (*)(void *, void *))func_151A6B68,
    (void (*)(void *, void *))func_1515FB94,
    (void (*)(void *, void *))func_1515FC60,
    (void (*)(void *, void *))func_1515FC34,
    (void (*)(void *, void *))func_1515FBC4,
    (void (*)(void *, void *))func_150F884C,
    NULL,
    (void (*)(void *, void *))func_150F51A0,
};
void (*D_8008B0C0[])(void) = {
    (void (*)(void))func_1515F338,
    (void (*)(void))func_1515F5C4,
    (void (*)(void))func_1515F850,
};
