#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_loading.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct ObjectPlacementRecord {
    s16 x;
    s16 y;
    s16 z;
    s16 angleX;
    s16 angleY;
    s16 angleZ;
    s32 commands;
    s32 type;
    union {
        u32 id;
        void *function;
    } callback;
    s32 settings;
    u8 unk_1C[0x4];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 hasShadow;
    u8 shadowSize;
    u16 width;
    u16 depth;
    u8 flags;
    u8 unk_33;
    u8 disabled;
    u8 unk_35[0x3];
    s32 material;
    u8 flags70;
    u8 unk_3D;
    u16 effectFlags;
    u16 range;
    u8 unk_42[0x2];
} ObjectPlacementRecord;

void *memory_alloc(s32, s32, s32, s32);
s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);
s32 asset_load_path(s32 *, s32, ...);
s32 display_list_load_textures(s8 *, s32, s32, s32, s16 **);
void placed_object_fit_radius(PlacedObject *, s32);
s32 placed_object_choose_id(s32);
void display_list_relocate_lights(s8 *, s32);


void placed_objects_load(s32 level, s32 arg1) {
    s32 index;
    s32 other;
    s32 type;
    s32 status;
    PlacedObject *object;
    ObjectPlacementRecord *entries;
    ObjectPlacementRecord *extraEntries;
    LevelModel *model;
    ObjectPlacementRecord *list;
    s32 match;
    s32 size;
    s8 flagged;
    u8 id;
    s32 special;
    LevelModel *sharedModel;
    u32 callbackId;

    gPlacedObjectMeshIndex = 0xFF;
    entries = NULL;
    extraEntries = NULL;
    flagged = 0;
    gPlacedObjectUndersizeCount = gPlacedObjectAutoSizeCount = gPlacedObjectSizeFitCount = 0;
    size = asset_load_path((s32 *)&entries, 2, 0xB, level);
    gPlacedObjectLevelCount = size / sizeof(ObjectPlacementRecord);
    gPlacedObjectCount = gPlacedObjectLevelCount;
    gPlacedObjectExtraCount = (u32)asset_load_path((s32 *)&extraEntries, 3, 0xC, level,
        2) / sizeof(ObjectPlacementRecord);
    gPlacedObjectCount += gPlacedObjectExtraCount;
    gPlacedObjects = memory_alloc(gPlacedObjectCount * sizeof(PlacedObject), 1, 2, 0);
    if (gPlacedObjects == NULL) {
        gPlacedObjectCount = 0;
        gPlacedObjectExtraCount = 0;
        gPlacedObjectLevelCount = 0;
        return;
    }
    list = entries;
    for (index = 0; index < gPlacedObjectCount; index++) {
        if (index == gPlacedObjectLevelCount) {
            list = &extraEntries[-index];
        }
        match = 0;
        special = 0;
        object = &gPlacedObjects[index];
        object->x = list[index].x;
        object->y = list[index].y;
        object->z = list[index].z;
        object->angleX = list[index].angleX;
        object->angleY = list[index].angleY;
        object->angleZ = list[index].angleZ;
        object->scaleX = list[index].scaleX;
        object->scaleY = list[index].scaleY;
        object->scaleZ = list[index].scaleZ;
        object->commands = (Gfx *)list[index].commands;
        object->flags70 = list[index].flags70 & 0xFFF7;
        object->fadeRange = 0;
        object->disabled = list[index].disabled;
        object->settings.w = list[index].settings;
        // RULE-EXCEPTION: compiler-deleted statement, this read numbers the list[index].type load before the
        // (s16)0.0f conversion so the conversion spills to 0x54(sp) (+0x184, +0x310, +0x324); 22 without it
        type = list[index].type;
        callbackId = list[index].callback.id;
        if (callbackId < 0xFFFF) {
            if (callbackId == 0x28 || callbackId == 0x42) {
                object->flags70 |= 4;
                flagged = 1;
            }
            callbackId = list[index].callback.id;
            object->update = gPlacedObjectBehaviors[callbackId].update;
            object->contact = gPlacedObjectBehaviors[list[index].callback.id].contact;
            object->contactForAllActors = gPlacedObjectBehaviors[list[index].callback.id].contactForAllActors;
            if (list[index].callback.id == 0x16) {
                special = 1;
            }
        } else {
            object->update = (void (*)(PlacedObject *))list[index].callback.id;
            object->contact = NULL;
        }
        object->material = list[index].material;
        object->unk_7C.w = 0;
        object->unk_80.w = 0;
        object->unk_84.w = 0;
        object->sound = 0;
        object->transformSource = 0;
        object->effectFlags = 0;
        object->state = 4;
        object->spinX = object->spinY = object->spinZ = 0;
        object->velocityX = object->velocityY = object->velocityZ = object->yOffset = 0.0f;
        object->alpha = 0xFF;
        object->viewAlpha[0] = object->viewAlpha[1] = object->viewAlpha[2] = object->viewAlpha[3] = 0xFF;
        object->index = index;
        object->shadow = NULL;
        object->unk_98 = 0;
        if (object->commands == NULL) {
            type = list[index].type;
            for (other = gPlacedObjectLevelCount; other < index; other++) {
                if (list[other].commands != list[index].commands || list[other].type != list[index].type ||
                    gPlacedObjects[other].commands == NULL) {
                    continue;
                }
                match = other + 1;
                break;
            }
            if (match == 0) {
                model = (LevelModel *)asset_load_relocated((u32 *)&status, 0, NULL, 2, 3, type);
                object->model = model;
            }
            if (match != 0) {
                object->sourceVertices = gPlacedObjects[match - 1].sourceVertices;
                object->commands = gPlacedObjects[match - 1].commands;
                object->unk_9C = gPlacedObjects[match - 1].unk_9C;
                object->vertexCount = gPlacedObjects[match - 1].vertexCount;
                object->materials = gPlacedObjects[match - 1].materials;
            } else {
                object->sourceVertices = model->vertices;
                object->commands = model->commands;
                object->unk_9C = model->unk_08;
                object->vertexCount = ((s32)object->commands - (s32)object->sourceVertices) >> 4;
                object->materials = model->materials;
            }
            if (index >= gPlacedObjectLevelCount) {
                object->hasShadow = gPlacedObjectTypeDefaults[type].hasShadow;
                object->shadowSize = gPlacedObjectTypeDefaults[type].shadowSize;
                object->width = gPlacedObjectTypeDefaults[type].width;
                object->depth = gPlacedObjectTypeDefaults[type].depth;
                object->flags = gPlacedObjectTypeDefaults[type].flags;
                object->flags70 = gPlacedObjectTypeDefaults[type].flags70 & ~8;
                object->effectFlags = gPlacedObjectTypeDefaults[type].effectFlags;
                if (flagged) {
                    object->flags70 |= 4;
                }
                object->range = gPlacedObjectTypeDefaults[type].range;
                object->objectId = list[index].unk_33;
            } else {
                object->width = list[index].width;
                object->depth = list[index].depth;
                object->flags = list[index].flags;
                object->hasShadow = list[index].hasShadow;
                object->shadowSize = list[index].shadowSize;
                object->range = list[index].range;
                id = list[index].unk_33;
                if (id != 0) {
                    object->objectId = id;
                } else {
                    object->objectId = placed_object_choose_id(1);
                }
            }
            if (type == 0x71) {
                object->material = 0xE;
            }
            if (object->update != NULL || special) {
                if (object->disabled == 0) {
                    object->viewMask = 0xF;
                } else {
                    object->viewMask = 0;
                }
            } else {
                object->viewMask = 0x80;
            }
            object->modelIndex = type;
        } else {
            object->modelIndex = list[index].type | 0x8000;
            // RULE-EXCEPTION: interchangeable construct, the unsigned compare keeps this constant 1 apart from the
            // signed 1 of the second loop, which the reference holds in s1 (+0x858, +0x884, +0x88c); 625 without it
            if ((u32)object->commands == 1 || (u32)object->commands == 2) {
                for (other = 0; other < index; other++) {
                    if (list[other].commands == list[index].commands && list[other].type == list[index].type &&
                        gPlacedObjects[other].commands != NULL) {
                        match = other + 1;
                        break;
                    }
                }
                if (match == 0) {
                    type = list[index].type;
                    sharedModel = gLevelModels[type].model;
                    object->vertexCount = ((u32)sharedModel->commands - (u32)sharedModel->vertices) >> 4;
                    object->sourceVertices = sharedModel->vertices;
                    object->materials = sharedModel->materials;
                    object->unk_9C = sharedModel->unk_08;
                } else {
                    object->vertexCount = gPlacedObjects[match - 1].vertexCount;
                    object->sourceVertices = gPlacedObjects[match - 1].sourceVertices;
                    object->materials = gPlacedObjects[match - 1].materials;
                    object->unk_9C = gPlacedObjects[match - 1].unk_9C;
                }
                if ((s32)object->commands == 2) {
                    object->viewMask = 0;
                } else {
                    object->viewMask = 0x80;
                }
                if (match == 0) {
                    object->commands = sharedModel->commands;
                } else {
                    object->commands = gPlacedObjects[match - 1].commands;
                }
                object->effectFlags = list[index].effectFlags;
                object->model = NULL;
            }
            object->width = list[index].width;
            object->depth = list[index].depth;
            object->flags = list[index].flags;
            object->hasShadow = list[index].hasShadow;
            object->shadowSize = list[index].shadowSize;
            object->range = list[index].range;
            id = list[index].unk_33;
            if (id != 0) {
                object->objectId = id;
            } else {
                object->objectId = placed_object_choose_id(1);
            }
        }
        placed_object_fit_radius(object, (s32)&list[index]);
        if (object->update == NULL && !special) {
            object->viewMask |= 0x20;
        }
        if (match == 0) {
            display_list_load_textures((s8 *)object->commands, 0, 1, 0x3F, NULL);
            display_list_relocate_lights((s8 *)object->commands, (s32)model);
        }
    }
    for (index = 0; index < gPlacedObjectCount; index++) {
        object = &gPlacedObjects[index];
        if (object->sourceVertices == NULL) {
            continue;
        }
        if ((object->flags70 & 1) == 1) {
            object->vertices[0] = memory_alloc(object->vertexCount * sizeof(Vtx), 1, 2, 0);
            object->vertices[1] = memory_alloc(object->vertexCount * sizeof(Vtx), 1, 2, 0);
        } else {
            object->vertices[0] = object->vertices[1] = object->sourceVertices;
        }
        if (object->vertices[0] != object->sourceVertices) {
            for (other = 0; other < object->vertexCount; other++) {
                object->vertices[0][other] = object->sourceVertices[other];
            }
            if (object->vertices[0] != object->vertices[1]) {
                for (other = 0; other < object->vertexCount; other++) {
                    object->vertices[1][other] = object->sourceVertices[other];
                }
            }
        }
    }
    gPlacedObjectMatrixBuffer0 = memory_alloc(gPlacedObjectCount * 0x40, 1, 2, 0);
    gPlacedObjectMatrixBuffer1 = memory_alloc(gPlacedObjectCount * 0x40, 1, 2, 0);
    gPlacedObjectVertices = memory_alloc(gPlacedObjectCount * 4, 1, 0, 0);
    gPlacedObjectVertexFreeDelay = memory_alloc(gPlacedObjectCount, 1, 0, 0);
    for (index = 0; index < 4; index++) {
        gPlacedObjectDrawLists[index] = memory_alloc(gPlacedObjectCount * 4, 1, 0, 0);
    }
    gPlacedObjectContactMasks = memory_alloc(gPlacedObjectCount * 4, 1, 0, 0);
    for (index = 0; index < gPlacedObjectCount; index++) {
        gPlacedObjectContactMasks[index] = 0;
    }
    for (index = gPlacedObjectLevelCount; index < gPlacedObjectCount; index++) {
        if (gPlacedObjects[index].objectId == 0) {
            gPlacedObjects[index].objectId = placed_object_choose_id(0);
        }
    }
}

void placed_object_cache_mesh_pointers(void) {
    if (gPlacedObjectMeshIndex != 0xFF) {
        gPlacedObjectCachedCommands = (s32)gPlacedObjects[gPlacedObjectMeshIndex].commands;
        gPlacedObjectCachedSourceVertices = (s32)gPlacedObjects[gPlacedObjectMeshIndex].sourceVertices;
    }
}

void placed_object_loader_noop(void) {
}
void bcopy(void *, void *, s32);
void placed_object_reset_vertex_cache_slots(void);
void placed_object_build_vertices(s32, void *, s32);
void matrix_to_fixed(void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_identity(void *);
void placed_object_build_transform(void *, void *);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void collision_select_layer(s32);
void placed_object_update_marker(PlacedObject *);
void texture_scroll_update_vertices(PlacedObject *);
void placed_object_start_texture_scroll(PlacedObject *);

void placed_objects_init(s32 level) {
    s32 index;
    PlacedObject *object;
    f32 matrix[16];
    s32 vertexIndex;
    s32 flags;
    f32 height;
    s32 hit;
    f32 x, y, z;
    s32 other;

    placed_object_reset_vertex_cache_slots();
    matrix_identity(gPlacedObjectSharedMatrix0);
    matrix_identity(gPlacedObjectSharedMatrix1);
    for (index = 0; index < gPlacedObjectCount; index++) {
        object = &gPlacedObjects[index];
        if (object->update == NULL ||
            object->update == texture_scroll_update_vertices ||
            object->update == placed_object_start_texture_scroll) {
            object->transformSource = 3;
        }
        if (!(object->flags70 & 1)) {
            placed_object_build_transform(matrix, object);
            matrix_to_fixed(matrix, (s32)(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] + (index << 6)));
            other = gFrameBufferIndex == 0;
            bcopy(*gPlacedObjectMatrixBufferRefs[gFrameBufferIndex] + (index << 6),
                         *gPlacedObjectMatrixBufferRefs[other] + (index << 6), 0x40);
        }
        if (object->update == placed_object_update_marker) {
            object->update = NULL;
        }
        if ((object->flags70 & 1) == 1) {
            placed_object_build_transform(matrix, object);
            for (vertexIndex = 0; vertexIndex < object->vertexCount; vertexIndex++) {
                matrix_transform_point(matrix, object->sourceVertices[vertexIndex].v.ob[0],
                              object->sourceVertices[vertexIndex].v.ob[1],
                              object->sourceVertices[vertexIndex].v.ob[2], &x, &y, &z);
                object->vertices[0][vertexIndex].v.ob[0] = x;
                object->vertices[0][vertexIndex].v.ob[1] = y;
                object->vertices[0][vertexIndex].v.ob[2] = z;
            }
            bcopy(object->vertices[0], object->vertices[1],
                          object->vertexCount * sizeof(Vtx));
        }
        collision_select_layer(2);
        if ((object->viewMask & 0x80) == 0x80 && (object->flags & 0x60) != 0x20) {
            gCollisionFirstObjectList[0] = index;
            placed_object_build_vertices(1, gCollisionFirstObjectList, 1);
        }
    }
    for (index = 0; index < gPlacedObjectCount; index++) {
        object = &gPlacedObjects[index];
        if (object->disabled == 1) {
            continue;
        }
        if ((object->viewMask & 0x20) == 0x20) {
            collision_query_ground_in_range((s32)&hit, 0, &height, 0, (s32)&flags, 0,
                          object->x, object->y, object->z, object->y,
                          index + 1, 0, -10000.0f, 20000.0f);
            object->unk_80.w = hit;
            object->unk_84.f = height;
        }
    }
}


typedef struct Game30E90DlCommand {
    s8 cmd;
    u8 unk_1[2];
    u8 unk_3;
    s32 unk_4;
} Game30E90DlCommand;

#define GAME30E90_DL_COMMAND(dl, i) ((Game30E90DlCommand *)((dl) + ((i) << 3)))

void level_relocate_display_list(s8 *arg0, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; GAME30E90_DL_COMMAND(arg0, i)->cmd != -0x21; i++) {
        switch (GAME30E90_DL_COMMAND(arg0, i)->cmd) {
        case 0xDE:
            GAME30E90_DL_COMMAND(arg0, i)->unk_4 += arg1;
            break;
        case 1:
            GAME30E90_DL_COMMAND(arg0, i)->unk_4 += arg1;
            break;
        case -0x24:
            if (GAME30E90_DL_COMMAND(arg0, i)->unk_3 == 0xE) {
                GAME30E90_DL_COMMAND(arg0, i)->unk_4 += arg2;
            }
            break;
        }
    }
}

/* Semantic role: placed_object_reset_vertex_cache_slots.
 * Clear per-object cache-pointer/countdown slots without freeing payloads.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void placed_object_reset_vertex_cache_slots(void) {
    s32 objectIndex;

    for (objectIndex = 0; objectIndex < gPlacedObjectCount; objectIndex++) {
        gPlacedObjectVertices[objectIndex] = 0;
        gPlacedObjectVertexFreeDelay[objectIndex] = 0;
    }
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void placed_object_fit_radius(PlacedObject *object, s32 arg1) {
    s32 i;
    s32 maxSquared;
    s32 squared;

    maxSquared = 0;
    for (i = 0; i < object->vertexCount; i++) {
        squared = (object->sourceVertices[i].v.ob[0] * object->scaleX) * (object->sourceVertices[i].v.ob[0] * object->scaleX) +
                   (object->sourceVertices[i].v.ob[1] * object->scaleY) * (object->sourceVertices[i].v.ob[1] * object->scaleY) +
                   (object->sourceVertices[i].v.ob[2] * object->scaleZ) * (object->sourceVertices[i].v.ob[2] * object->scaleZ);
        if (maxSquared < squared) {
            maxSquared = squared;
        }
    }
    if (maxSquared != 0) {
        s32 radius = sqrtf(maxSquared);

        if (object->width == 0) {
            object->width = radius;
            object->depth = radius;
            gPlacedObjectAutoSizeCount++;
        } else if (object->width < radius || object->depth < radius) {
            gPlacedObjectUndersizeCount++;
        } else {
            gPlacedObjectSizeFitCount++;
        }
    }
}

/* Semantic role: placed_object_choose_id.
 * Exhaustion returns 255 in ascending mode or the starting ID in descending
 * mode; uniqueness is not guaranteed. arg0 is reused as start/fallback.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 placed_object_choose_id(s32 arg0) {
    s32 objectIndex;
    s32 candidateObjectId;

    if (arg0 == 0) {
        candidateObjectId = 1;
        for (objectIndex = (arg0 = gPlacedObjectLevelCount); objectIndex < gPlacedObjectCount; objectIndex++) {
            if (candidateObjectId == gPlacedObjects[objectIndex].objectId) {
                candidateObjectId++;
                objectIndex = arg0 - 1;
            }
            if (candidateObjectId >= 0x100) {
                candidateObjectId = 0xFF;
                break;
            }
        }
    } else {
        arg0 = 0xFF - gPlacedObjectLevelCount;
        candidateObjectId = arg0;
        for (objectIndex = 0; objectIndex < gPlacedObjectCount; objectIndex++) {
            if (candidateObjectId == gPlacedObjects[objectIndex].objectId) {
                candidateObjectId--;
                objectIndex = -1;
            }
            if (candidateObjectId <= 0) {
                candidateObjectId = arg0;
                break;
            }
        }
    }
    return candidateObjectId;
}
void display_list_relocate_lights(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *entry;

    for (i = 0; arg0[i << 3] != -0x21; i++) {
        entry = &arg0[i << 3];
        if (entry[0] == -0x24 && (u8)entry[3] == 0xE) {
            if (*(u32 *)&entry[4] < 0x80000000U) {
                *(u32 *)&entry[4] += arg1;
            }
        }
    }
}
