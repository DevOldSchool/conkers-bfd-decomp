#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A8060.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */


typedef struct {
    f32 blend;
    f32 rate;
    u8 prev;
    u8 cur;
    u8 hold;
} Game1A8060Blend;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void osWritebackDCache(void *, s32);
s32 asset_load(u32 *, s32, ...);

void memory_free(s32);

void func_1517ABB0(void) {
    s32 group;

    for (group = 0; group != 2; group++) {
        const Game1A8060Config *config = &D_800A7230[group];
        if (D_800DD460[group] != NULL) {
            s32 set;
            s32 setCount = gModelVertexOffsetCounts[config->set];
            // RULE-EXCEPTION: refreshed bound copy, reference reloads the set count at the set-loop tail (lhu v0 at 0x1517ACAC) and keeps the group index (move s6,zero at 0x1517ABF4); testing gModelVertexOffsetCounts[config->set] directly scores 1040
            for (set = 0; set < setCount; set++, setCount = gModelVertexOffsetCounts[config->set]) {
                s32 slot;
                s32 slotCount = config->slots;
                // RULE-EXCEPTION: refreshed bound copy, reference reloads config->slots only after a store or call (lbu a1,1(s3) at 0x1517AC6C and 0x1517AC8C); testing config->slots directly scores 2370
                for (slot = 0; slot < slotCount; slot++, slotCount = config->slots) {
                    if (D_800DD460[group][set][slot].resource != 0) {
                        if (D_800DD460[group][set][slot].timer != 0) {
                            D_800DD460[group][set][slot].timer--;
                        } else {
                            memory_free(D_800DD460[group][set][slot].resource);
                            D_800DD460[group][set][slot].resource = 0;
                        }
                    }
                }
            }
        }
    }
}
s32 func_1517AD00(s32 arg0, s32 arg1, s32 arg2) {
    Game1A8060Blend *blend;
    const Game1A8060Config *config;
    s32 type;
    u32 size;
    s32 kind;
    s32 index;
    s32 i;
    s32 j;
    Vtx *vtx;
    s32 group;
    s16 (*a)[3];
    s16 (*b)[3];
    Vtx *vtxBase;

    type = gActors[arg2].id;
    kind = actor_get_override_or_base_representation_model(&gActors[arg2]);
    index = gActors[arg2].representationIndex;
    config = NULL;
    for (i = 0; i < 2; i++) {
        if (kind == D_800A7230[i].set) {
            config = &D_800A7230[i];
            group = i;
            break;
        }
    }
    if (config == NULL) {
        return -1;
    }
    blend = gActors[arg2].morphBlend;
    if (index != 0) {
        index = 0;
        type = kind;
        if (gActors[arg2].representationVertices[index][gFrameBufferIndex] == 0 || gModelVertices[type] == 0) {
            if (arg0 == blend->cur) {
                if (gPaused == 0) {
                    blend->blend += blend->rate * gFrameTicks;
                }
                if (blend->blend > 1.0f) {
                    blend->blend = 1.0f;
                }
            } else {
                if (blend->cur != 0xFF) {
                    blend->prev = blend->cur;
                }
                blend->cur = arg0;
                blend->blend = 0.0f;
                if (arg1 <= 0) {
                    arg1 = 1;
                }
                blend->rate = 1.0f / arg1;
            }
            blend->hold = 3;
            return -1;
        }
    }
    if (gModelVertices[type] == 0) {
        return -1;
    }
    if (gActors[arg2].representationVertices[index][gFrameBufferIndex] == 0) {
        return -1;
    }
    if (arg0 == blend->cur && blend->hold == 0) {
        blend->prev = blend->cur;
        return 0;
    }
    if (arg0 != blend->cur) {
        if (blend->cur != 0xFF) {
            blend->prev = blend->cur;
        }
        blend->cur = arg0;
        blend->blend = 0.0f;
        if (arg1 <= 0) {
            arg1 = 1;
        }
        blend->hold = 3;
        blend->rate = 1.0f / arg1;
    }
    if (D_800DD460[group] == NULL) {
        s32 failed;

        D_800DD460[group] = memory_alloc(gModelVertexOffsetCounts[config->set] * 4, 1, 0, 2);
        if (D_800DD460[group] == NULL) {
            return -1;
        }
        failed = 0;
        for (i = 0; i < gModelVertexOffsetCounts[config->set]; i++) {
            D_800DD460[group][i] = memory_alloc(config->slots * sizeof(BlendResource), 1, 0, 2);
            if (D_800DD460[group][i] != NULL) {
                bzero(D_800DD460[group][i], config->slots * sizeof(BlendResource));
            } else {
                failed = 1;
            }
        }
        if (failed) {
            for (i = 0; i < gModelVertexOffsetCounts[config->set]; i++) {
                if (D_800DD460[group][i] != NULL) {
                    memory_free((s32)D_800DD460[group][i]);
                }
            }
            return -1;
        }
    }
    if (gPaused == 0) {
        blend->blend += blend->rate * gFrameTicks;
    }
    if (blend->blend > 1.0f) {
        blend->blend = 1.0f;
    }
    vtxBase = gActors[arg2].representationVertices[index][gFrameBufferIndex];
    for (j = 0; j < gModelVertexOffsetCounts[config->set]; j++) {
        if (D_800DD460[group][j][blend->cur].resource == 0) {
            D_800DD460[group][j][blend->cur].resource = asset_load(&size, 4, 0x13, group, j, blend->cur);
            if (D_800DD460[group][j][blend->cur].resource == 0) {
                return -1;
            }
        }
        if (D_800DD460[group][j][blend->prev].resource == 0) {
            D_800DD460[group][j][blend->prev].resource = asset_load(&size, 4, 0x13, group, j, blend->prev);
            if (D_800DD460[group][j][blend->prev].resource == 0) {
                memory_free(D_800DD460[group][j][blend->cur].resource);
                D_800DD460[group][j][blend->cur].resource = 0;
                return -1;
            }
        }
        D_800DD460[group][j][blend->cur].timer = 3;
        D_800DD460[group][j][blend->prev].timer = 3;
        a = (s16 (*)[3])D_800DD460[group][j][blend->prev].resource;
        b = (s16 (*)[3])D_800DD460[group][j][blend->cur].resource;
        vtx = &vtxBase[gModelVertexOffsets[type][j]];
        for (i = 0; i < config->vertexCounts[j]; i++) {
            vtx[i].v.ob[0] = a[i][0] + ((f32)b[i][0] - a[i][0]) * blend->blend;
            vtx[i].v.ob[1] = a[i][1] + ((f32)b[i][1] - a[i][1]) * blend->blend;
            vtx[i].v.ob[2] = a[i][2] + ((f32)b[i][2] - a[i][2]) * blend->blend;
        }
        osWritebackDCache(vtx, config->vertexCounts[j] * 0x10);
    }
    if (blend->blend == 1.0f) {
        blend->hold--;
    } else {
        blend->hold = 3;
    }
    return 0;
}
