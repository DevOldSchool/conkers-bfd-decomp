#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FB600.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_buffer_stream_families.md
 */

/* The point in the object's own space that func_150CE200 projects to place the screen warp.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A07F0[3] = { 0.0f, -49.0f, -2.0f };

void *func_10022EC0(void *, const void *, u32);

typedef struct ColourFramebufferPayload {
    u8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03[5];
} ColourFramebufferPayload;

typedef struct ColourFramebufferEffect {
    EffectLink link;
    u8 padC[2];
    ColourFramebufferPayload payload;
    u8 pad16[2];
} ColourFramebufferEffect;

ColourFramebufferEffect *func_1515FF74(void *, s32, u8, s32);

typedef struct GameFB600LinkedObject {
    s32 active;
    u8 pad4[0x37];
    u8 generation;
    u8 pad3C[0x198];
    s32 transform;
} GameFB600LinkedObject;

void *func_150CE150(GameFB600LinkedObject *arg0, s16 arg1, u8 arg2, s32 arg3) {
    struct {
        s8 field0;
        s8 field1;
        s8 field2;
        u8 pad3;
        s16 time;
        s8 mode;
    } descriptor;
    struct {
        void *owner;
        u8 type;
        u8 pad5[3];
        f32 scale[2];
        s32 timer;
        s8 state;
        u8 pad15[0x8F0 - 0x15];
    } payload;
    ColourFramebufferEffect *effect;

    if (arg0 == NULL) {
        return NULL;
    }
    payload.scale[0] = 30000.0f;
    payload.scale[1] = 30000.0f;
    descriptor.field0 = 1;
    descriptor.field1 = 1;
    descriptor.field2 = 0;
    descriptor.time = arg1;
    descriptor.mode = 2;
    payload.timer = 10000;
    payload.state = 0;
    payload.owner = arg0;
    payload.type = arg0->generation;
    effect = func_1515FF74(&descriptor, 0x8F0, arg2, arg3);
    if (effect != NULL) {
        return func_10022EC0(effect + 1, &payload, 0x8F0);
    }
    // RULE-EXCEPTION: falling off the end, the effect == NULL path (beqz $v0 at 0x150CE1D8) reaches jr $ra with no move to $v0; `effect = func_10022EC0(...); return effect;` scores 410 and a plain appended `return effect;` scores 615
}

typedef struct GameFB600Remap {
    GameFB600LinkedObject *object;
    u8 generation;
    u8 pad5[3];
    f32 width;
    f32 height;
    s32 step;
    u8 flags;
    u8 pad15[3];
    u32 left;
    u32 top;
    u32 right;
    u32 bottom;
    f32 center[2];
    s16 columns[0x280];
    s16 rows[0x280];
} GameFB600Remap;

typedef struct GameFB600Actor {
    u8 pad0[0x18];
    GameFB600Remap remap;
} GameFB600Actor;

void func_15143134(const f32 *, f32 *, s32);
s32 func_15144CEC(f32 *, f32 *, f32 *, f32 *, f32 *, u8);

s32 func_150CE200(GameFB600Actor *arg0) {
    GameFB600Remap *remap;
    f32 transformed[3];
    f32 projectedZ;
    f32 projectedW;
    f32 scale;

    remap = &arg0->remap;
    if (arg0->remap.object->active == 0) {
        return 0;
    }
    if (remap->object->generation != remap->generation) {
        return 0;
    }
    if (remap->object->transform == 0) {
        remap->flags &= 0xFFFE;
    } else {
        func_15143134(D_800A07F0, transformed, remap->object->transform + 0xD00);
        if (func_15144CEC(transformed, remap->center, &projectedZ, &projectedW, &scale, D_80082FA4)) {
            f32 width = remap->width * scale;
            f32 height = remap->height * scale;

            remap->left = (s32)(remap->center[0] - width);
            remap->top = (s32)(remap->center[1] - height);
            remap->right = (s32)(remap->center[0] + width);
            remap->bottom = (s32)(remap->center[1] + height);
            if (291.0f < (f32)(s32)remap->left ||
                (f32)(s32)remap->right < 0.0f ||
                (f32)(s32)remap->top > 215.0f ||
                (f32)(s32)remap->bottom < 0.0f) {
                remap->flags &= 0xFFFE;
            } else {
                if ((f32)(s32)remap->left < 0.0f) {
                    remap->left = 0;
                }
                if ((f32)(s32)remap->top < 0.0f) {
                    remap->top = 0;
                }
                if (291.0f < (f32)(s32)remap->right) {
                    remap->right = 0x123;
                }
                if ((f32)(s32)remap->bottom > 215.0f) {
                    remap->bottom = 0xD7;
                }
                remap->flags |= 1;
            }
        } else {
            remap->flags &= 0xFFFE;
        }
    }
    return 1;
}

void *func_10022EC0(void *, const void *, u32);

void func_150CE450(GameFB600Actor *arg0, s32 pixels) {
    s16 *columnCursor;
    s16 *rowCursor;
    s16 *pixelCursor;
    s32 sourceAddress;
    s32 byteOffset;
    s32 row;
    u32 firstColumn;
    u32 start;
    s32 firstRow;
    u32 end;
    u32 columnSource;
    u32 rowSource;
    u32 accumulator;
    u32 columnIndex;
    u32 rowIndex;
    s32 pixelIndex;
    s16 *rowMapping;
    GameFB600Remap *remap;

    remap = &arg0->remap;
    if (remap->flags & 1) {
        accumulator = 0;
        columnSource = remap->left;
        columnIndex = remap->left;
        if (columnIndex <= remap->right) {
          columnCursor = &remap->columns[columnIndex];
          do {
            *columnCursor = columnSource;
            accumulator += remap->step;
            if (accumulator >= 0x10000U) {
                columnSource = columnIndex;
                accumulator -= 0x10000;
            }
            columnIndex++;
            columnCursor++;
          } while (columnIndex <= remap->right);
        }
        accumulator = 0;
        firstRow = remap->top;
        rowSource = firstRow;
        rowCursor = remap->rows;
        for (rowIndex = firstRow; rowIndex <= remap->bottom; rowIndex++) {
            rowCursor[rowIndex] = rowSource;
            accumulator += remap->step;
            if (accumulator >= 0x10000U) {
                rowSource = rowIndex;
                accumulator -= 0x10000;
            }
        }
        for (row = remap->bottom; row >= (s32)remap->top; row--) {
            start = remap->left;
            end = remap->right;
            rowMapping = &remap->rows[row];
            if (row != remap->bottom &&
                (rowMapping[1] == rowMapping[0])) {
                func_10022EC0((void *)(pixels + ((row * D_800BE620 + start) * 2)),
                    (void *)(pixels + (((row + 1) * D_800BE620 + start) * 2)), (end - start) * 2 + 2);
            } else {
                pixelIndex = end;
                if ((s32)end >= (s32)start) {
                    rowMapping = &remap->rows[row];
                    pixelCursor = remap->columns;
                    do {
                        *(u16 *)(pixels + row * D_800BE620 * 2 + pixelIndex * 2) =
                            ((u16 *)((u8 *)pixels + pixelCursor[pixelIndex] * 2))[*rowMapping * D_800BE620];
                        pixelIndex--;
                    } while ((s32)pixelIndex >= (s32)remap->left);
                }
            }
        }
    }
}

void func_150CE694(void *arg0, void *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)((ColourFramebufferEffect *)arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->subject.address) {
            temp_v0->actor = (struct127 *)((EffectEvent *)arg1)->unk_04.address;
            temp_v0->actorKey = ((EffectEvent *)arg1)->unk_09;
        } else if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct127 *)((EffectEvent *)arg1)->subject.address;
            dst->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = ((EffectEvent *)arg1)->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (((EffectEvent *)arg1)->unk_04.key == temp_v0->actorKey)) {
            func_1516972C((u8 *)arg0);
        }
    }
}
