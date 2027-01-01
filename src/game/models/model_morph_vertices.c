#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/model_morph_vertices.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */


typedef struct {
    f32 blend;
    f32 rate;
    u8 prev;
    u8 cur;
    u8 hold;
} ActorMorphBlend;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void osWritebackDCache(void *, s32);
s32 asset_load(u32 *, s32, ...);

void memory_free(s32);

void model_tick_morph_cache(void) {
    s32 group;

    for (group = 0; group != 2; group++) {
        const ModelMorphConfig *config = &gModelMorphConfigs[group];
        if (gModelMorphCache[group] != NULL) {
            s32 set;
            s32 setCount = gModelVertexOffsetCounts[config->set];
            // RULE-EXCEPTION: refreshed bound copy, reference reloads the set count at the set-loop tail (lhu v0 at 0x1517ACAC) and keeps the group index (move s6,zero at 0x1517ABF4); testing gModelVertexOffsetCounts[config->set] directly scores 1040
            for (set = 0; set < setCount; set++, setCount = gModelVertexOffsetCounts[config->set]) {
                s32 slot;
                s32 slotCount = config->slots;
                // RULE-EXCEPTION: refreshed bound copy, reference reloads config->slots only after a store or call (lbu a1,1(s3) at 0x1517AC6C and 0x1517AC8C); testing config->slots directly scores 2370
                for (slot = 0; slot < slotCount; slot++, slotCount = config->slots) {
                    if (gModelMorphCache[group][set][slot].resource != 0) {
                        if (gModelMorphCache[group][set][slot].timer != 0) {
                            gModelMorphCache[group][set][slot].timer--;
                        } else {
                            memory_free(gModelMorphCache[group][set][slot].resource);
                            gModelMorphCache[group][set][slot].resource = 0;
                        }
                    }
                }
            }
        }
    }
}
s32 actor_blend_morph_vertices(s32 morph, s32 duration, s32 actorIndex) {
    ActorMorphBlend *blend;
    const ModelMorphConfig *config;
    s32 type;
    u32 size;
    s32 kind;
    s32 index;
    s32 i;
    s32 j;
    Vtx *vtx;
    s32 group;
    s16 (*previousCoords)[3];
    s16 (*currentCoords)[3];
    Vtx *vtxBase;

    type = gActors[actorIndex].id;
    kind = actor_get_override_or_base_representation_model(&gActors[actorIndex]);
    index = gActors[actorIndex].representationIndex;
    config = NULL;
    for (i = 0; i < 2; i++) {
        if (kind == gModelMorphConfigs[i].set) {
            config = &gModelMorphConfigs[i];
            group = i;
            break;
        }
    }
    if (config == NULL) {
        return -1;
    }
    blend = gActors[actorIndex].morphBlend;
    if (index != 0) {
        index = 0;
        type = kind;
        if (gActors[actorIndex].representationVertices[index][gFrameBufferIndex] == 0 || gModelVertices[type] == 0) {
            if (morph == blend->cur) {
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
                blend->cur = morph;
                blend->blend = 0.0f;
                if (duration <= 0) {
                    duration = 1;
                }
                blend->rate = 1.0f / duration;
            }
            blend->hold = 3;
            return -1;
        }
    }
    if (gModelVertices[type] == 0) {
        return -1;
    }
    if (gActors[actorIndex].representationVertices[index][gFrameBufferIndex] == 0) {
        return -1;
    }
    if (morph == blend->cur && blend->hold == 0) {
        blend->prev = blend->cur;
        return 0;
    }
    if (morph != blend->cur) {
        if (blend->cur != 0xFF) {
            blend->prev = blend->cur;
        }
        blend->cur = morph;
        blend->blend = 0.0f;
        if (duration <= 0) {
            duration = 1;
        }
        blend->hold = 3;
        blend->rate = 1.0f / duration;
    }
    if (gModelMorphCache[group] == NULL) {
        s32 failed;

        gModelMorphCache[group] = memory_alloc(gModelVertexOffsetCounts[config->set] * 4, 1, 0, 2);
        if (gModelMorphCache[group] == NULL) {
            return -1;
        }
        failed = 0;
        for (i = 0; i < gModelVertexOffsetCounts[config->set]; i++) {
            gModelMorphCache[group][i] = memory_alloc(config->slots * sizeof(BlendResource), 1, 0, 2);
            if (gModelMorphCache[group][i] != NULL) {
                bzero(gModelMorphCache[group][i], config->slots * sizeof(BlendResource));
            } else {
                failed = 1;
            }
        }
        if (failed) {
            for (i = 0; i < gModelVertexOffsetCounts[config->set]; i++) {
                if (gModelMorphCache[group][i] != NULL) {
                    memory_free((s32)gModelMorphCache[group][i]);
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
    vtxBase = gActors[actorIndex].representationVertices[index][gFrameBufferIndex];
    for (j = 0; j < gModelVertexOffsetCounts[config->set]; j++) {
        if (gModelMorphCache[group][j][blend->cur].resource == 0) {
            gModelMorphCache[group][j][blend->cur].resource = asset_load(&size, 4, 0x13, group, j, blend->cur);
            if (gModelMorphCache[group][j][blend->cur].resource == 0) {
                return -1;
            }
        }
        if (gModelMorphCache[group][j][blend->prev].resource == 0) {
            gModelMorphCache[group][j][blend->prev].resource = asset_load(&size, 4, 0x13, group, j, blend->prev);
            if (gModelMorphCache[group][j][blend->prev].resource == 0) {
                memory_free(gModelMorphCache[group][j][blend->cur].resource);
                gModelMorphCache[group][j][blend->cur].resource = 0;
                return -1;
            }
        }
        gModelMorphCache[group][j][blend->cur].timer = 3;
        gModelMorphCache[group][j][blend->prev].timer = 3;
        previousCoords = (s16 (*)[3])gModelMorphCache[group][j][blend->prev].resource;
        currentCoords = (s16 (*)[3])gModelMorphCache[group][j][blend->cur].resource;
        vtx = &vtxBase[gModelVertexOffsets[type][j]];
        for (i = 0; i < config->vertexCounts[j]; i++) {
            vtx[i].v.ob[0] = previousCoords[i][0] + ((f32)currentCoords[i][0] - previousCoords[i][0]) * blend->blend;
            vtx[i].v.ob[1] = previousCoords[i][1] + ((f32)currentCoords[i][1] - previousCoords[i][1]) * blend->blend;
            vtx[i].v.ob[2] = previousCoords[i][2] + ((f32)currentCoords[i][2] - previousCoords[i][2]) * blend->blend;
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
