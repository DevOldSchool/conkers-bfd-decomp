#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/screen/actor_mosaic.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_buffer_stream_families.md
 */

/* The point in the object's own space that actor_mosaic_project projects to place the screen warp.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gActorMosaicJointOffset[3] = { 0.0f, -49.0f, -2.0f };

void *memcpy(void *, const void *, u32);

typedef struct ColourFramebufferPayload {
    u8 flags;
    s8 updateCallback;
    s8 applyCallback;
    u8 unk_03[5];
} ColourFramebufferPayload;

typedef struct ColourFramebufferEffect {
    EffectLink link;
    u8 unk_C[2];
    ColourFramebufferPayload payload;
    u8 unk_16[2];
} ColourFramebufferEffect;

ColourFramebufferEffect *colour_framebuffer_create(void *, s32, u8, s32);

void *actor_create_mosaic_filter(Actor *actor, s16 lifetime, u8 eventKey, s32 group) {
    struct {
        s8 flags;
        s8 updateCallback;
        s8 applyCallback;
        u8 unk_3;
        s16 timer;
        s8 eventCallback;
    } descriptor;
    struct {
        void *actor;
        u8 actorKey;
        u8 unk_5[3];
        f32 halfSize[2];
        s32 sampleStep;
        s8 flags;
        u8 unk_15[0x8F0 - 0x15];
    } payload;
    ColourFramebufferEffect *effect;

    if (actor == NULL) {
        return NULL;
    }
    payload.halfSize[0] = 30000.0f;
    payload.halfSize[1] = 30000.0f;
    descriptor.flags = 1;
    descriptor.updateCallback = 1;
    descriptor.applyCallback = 0;
    descriptor.timer = lifetime;
    descriptor.eventCallback = 2;
    payload.sampleStep = 10000;
    payload.flags = 0;
    payload.actor = actor;
    payload.actorKey = actor->unique_id;
    effect = colour_framebuffer_create(&descriptor, 0x8F0, eventKey, group);
    if (effect != NULL) {
        return memcpy(effect + 1, &payload, 0x8F0);
    }
    // RULE-EXCEPTION: falling off the end, the effect == NULL path (beqz $v0 at 0x150CE1D8) reaches jr $ra with no move to $v0; `effect = memcpy(...); return effect;` scores 410 and a plain appended `return effect;` scores 615
}

typedef struct ActorMosaicState {
    Actor *actor;
    u8 actorKey;
    u8 unk_5[3];
    f32 halfWidth;
    f32 halfHeight;
    s32 sampleStep;
    u8 flags;
    u8 unk_15[3];
    u32 left;
    u32 top;
    u32 right;
    u32 bottom;
    f32 center[2];
    s16 columns[0x280];
    /* The 0x8F0 allocation covers 480 of these rows. The update clips Y to 0 through 215. */
    s16 rows[0x280];
} ActorMosaicState;

typedef struct ActorMosaicEffect {
    u8 unk_0[0x18];
    ActorMosaicState remap;
} ActorMosaicEffect;

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 view_project_point(f32 *, f32 *, f32 *, f32 *, f32 *, u8);

s32 actor_mosaic_project(ActorMosaicEffect *effect) {
    ActorMosaicState *remap;
    f32 transformed[3];
    f32 projectedZ;
    f32 projectedW;
    f32 scale;

    remap = &effect->remap;
    if (effect->remap.actor->interaction_state == 0) {
        return 0;
    }
    if (remap->actor->unique_id != remap->actorKey) {
        return 0;
    }
    if (remap->actor->jointMatrices == NULL) {
        remap->flags &= 0xFFFE;
    } else {
        matrix_transform_offset(gActorMosaicJointOffset, transformed, (s32)&remap->actor->jointMatrices[52]);
        if (view_project_point(transformed, remap->center, &projectedZ, &projectedW, &scale, gViewCurrent)) {
            f32 width = remap->halfWidth * scale;
            f32 height = remap->halfHeight * scale;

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

void *memcpy(void *, const void *, u32);

void actor_mosaic_apply(ActorMosaicEffect *effect, s32 pixels) {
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
    ActorMosaicState *remap;

    remap = &effect->remap;
    if (remap->flags & 1) {
        accumulator = 0;
        columnSource = remap->left;
        columnIndex = remap->left;
        if (columnIndex <= remap->right) {
          columnCursor = &remap->columns[columnIndex];
          do {
            *columnCursor = columnSource;
            accumulator += remap->sampleStep;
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
            accumulator += remap->sampleStep;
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
                memcpy((void *)(pixels + ((row * gScreenWidth + start) * 2)),
                    (void *)(pixels + (((row + 1) * gScreenWidth + start) * 2)), (end - start) * 2 + 2);
            } else {
                pixelIndex = end;
                if ((s32)end >= (s32)start) {
                    rowMapping = &remap->rows[row];
                    pixelCursor = remap->columns;
                    do {
                        *(u16 *)(pixels + row * gScreenWidth * 2 + pixelIndex * 2) =
                            ((u16 *)((u8 *)pixels + pixelCursor[pixelIndex] * 2))[*rowMapping * gScreenWidth];
                        pixelIndex--;
                    } while ((s32)pixelIndex >= (s32)remap->left);
                }
            }
        }
    }
}

void actor_mosaic_event(void *effect, void *event, u8 code) {
    s32 eventCode;
    EffectOwner *owner;

    eventCode = code;
    owner = (EffectOwner *)((ColourFramebufferEffect *)effect + 1);
    if (eventCode == 0x2D) {
        if ((s32)owner->actor == ((EffectEvent *)event)->subject.address) {
            owner->actor = (Actor *)((EffectEvent *)event)->unk_04.address;
            owner->actorKey = ((EffectEvent *)event)->unk_09;
        } else if ((s32)owner->actor == ((EffectEvent *)event)->unk_04.address) {
            EffectOwner *target = owner;

            target->actor = (Actor *)((EffectEvent *)event)->subject.address;
            target->actorKey = ((EffectEvent *)event)->unk_08;
        }
    } else if (eventCode == 0) {
        s32 actorAddress = ((EffectEvent *)event)->subject.address;

        if ((actorAddress == (s32)owner->actor) ||
            (((EffectEvent *)event)->unk_04.key == owner->actorKey)) {
            effect_destroy((u8 *)effect);
        }
    }
}
