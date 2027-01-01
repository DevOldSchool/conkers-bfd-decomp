#include "types.h"
#define F3DEX_GBI_2
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/model_resources.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

/* Each group shares one animation route table. The first entry selects the asset.
 * gModelRouteGroupSizes gives the list lengths in gModelRouteGroups order.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gModelRouteGroup0[20] = { 0, 1, 2, 3, 4, 59, 130, 136, 144, 150, 152, 156, 157, 159, 160, 176, 177, 178,
    117, 180 };
const u8 gModelRouteGroup1[3] = { 21, 24, 30 };
const u8 gModelRouteGroup2[2] = { 58, 61 };
const u8 gModelRouteGroup3[5] = { 90, 116, 116, 95, 141 };
const u8 gModelRouteGroup4[4] = { 5, 173, 174, 175 };
const u8 gModelRouteGroupSizes[5] = { 20, 3, 2, 5, 4 };

s32 *asset_load_relocated(u32 *, s32, s32, s32, ...);
void model_relocate_display_list(s8 *, s32);
s32 model_build_vertex_batches(s32);
s32 model_load_descriptor_flat_textures(s32);
void display_list_load_textures(s32, s32, s32, s32, void *);
void model_count_display_list_triangles(s32);
s32 model_save_texture_coordinates(s32);
s32 model_load_bank11_defaults(s32, void *);
s32 model_load_animation_routes(s32, s32);
void memory_free(s32);
void model_release_flat_textures(s32);

/* Only the flags word of the caller's render node is read here. */
typedef struct Game6A3D0Node {
    u8 unk_0[0x18];
    s32 flags;
} Game6A3D0Node;

void asset_relocate_untagged_offset(s32 *, s32);

/* Semantic role: model_load_bank01_resources.
 * Install model-indexed geometry/draw/texture tables; this is a shared loader.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 model_load_bank01_resources(s32 model, s32 arg1, void *arg2, s32 arg3, s32 arg4) {
    ModelStreamHeader *header;
    s32 i;
    u32 size;
    u32 count;
    s32 result;

    if (model == 0xFF) {
        return 0;
    }
    if (model >= 0xBB) {
        return 0;
    }
    result = 0;
    if (gModelVertices[model] != 0) {
        return 0;
    }
    header = (ModelStreamHeader *)asset_load_relocated(&size, 7, 0, 2, 1, model);
    if (header == NULL) {
        return 1;
    }
    gModelVertices[model] = (Vtx *)(header + 1);
    gModelVertexOffsets[model] = header->vertices;
    gModelDisplayLists[model] = header->displayLists;
    gModelAltDisplayLists[model] = header->altDisplayLists;
    gModelJoints[model] = header->joints;
    gModelTextures[model] = header->textures;
    gModelNormals[model] = header->normals;
    gModelVertexOffsetCounts[model] = header->vertexSize >> 2;
    // RULE-EXCEPTION: reuse, count holds the data end then the alt list count; both share home 0x68(sp) (sw 0x1503D09C, sw 0x1503D140); a separate local scores 1927
    count = gModelVertexOffsets[model] != NULL ? (u32)gModelVertexOffsets[model] : (u32)gModelDisplayLists[model];
    gModelVertexCounts[model] = (count - (u32)header - 0x38) >> 4;
    gModelDisplayListCounts[model] = header->displayListSize >> 2;
    for (i = 0; i < gModelDisplayListCounts[model]; i++) {
        asset_relocate_untagged_offset((s32 *)&gModelDisplayLists[model][i], (s32)header);
        model_relocate_display_list((s8 *)gModelDisplayLists[model][i], (s32)header);
    }
    count = header->altDisplayListSize >> 2;
    for (i = 0; i < count; i++) {
        asset_relocate_untagged_offset((s32 *)&gModelAltDisplayLists[model][i], (s32)header);
        model_relocate_display_list((s8 *)gModelAltDisplayLists[model][i], (s32)header);
    }
    gModelTextureCounts[model] = header->textureSize / sizeof(ModelTexture);
    gModelJointCounts[model] = header->jointSize >> 4;
    if (arg3 != 0) {
        result |= model_load_descriptor_flat_textures(model);
        if (result == 0) {
            for (i = 0; i < gModelDisplayListCounts[model]; i++) {
                display_list_load_textures((s32)gModelDisplayLists[model][i], 0, 0, 0x3E, NULL);
            }
        }
    }
    if (result == 0) {
        model_count_display_list_triangles(model);
        result |= model_save_texture_coordinates(model);
    }
    if (result == 0 && ((arg2 != NULL && (((Game6A3D0Node *)arg2)->flags & 0x4000)) || (arg4 & 1))) {
        if (model_build_vertex_batches(model) != 0) {
            result |= 8;
        }
    }
    if (result == 0) {
        result |= model_load_bank11_defaults(model, NULL);
        if (result == 0) {
            result |= model_load_animation_routes(model, 0);
        }
    }
    if (result != 0) {
        // RULE-EXCEPTION: value-neutral cast, the reference loads, tests and passes one copy in $a0 (0x1503D2B0-0x1503D2BC); without it a move $a0,$v0 is added
        if ((s32)gModelSavedTextureCoords[model] != 0) {
            memory_free((s32)gModelSavedTextureCoords[model]);
        }
        model_release_flat_textures(model);
        if (gModelVertexBatches[model] != 0) {
            memory_free((s32)gModelVertexBatches[model]);
            gModelVertexBatches[model] = 0;
        }
        if (gModelTriangleOffsets[model] != 0) {
            memory_free((s32)gModelTriangleOffsets[model]);
            gModelTriangleOffsets[model] = 0;
        }
        if (gModelVertices[model] != 0) {
            memory_free((s32)((ModelStreamHeader *)gModelVertices[model] - 1));
            gModelVertices[model] = 0;
        }
    }
    return result;
}

void model_relocate_display_list(s8 *commands, s32 baseAddress) {
    s32 i;
    s8 *entry;

    if (commands != NULL) {
        for (i = 0; commands[i << 3] != -0x21; i++) {
            entry = &commands[i << 3];
            switch (entry[0]) {
            case 1:
                asset_relocate_untagged_offset((s32 *)&entry[4], baseAddress);
                break;
            case -0x24:
                if ((u8)entry[3] == 0xE) {
                    asset_relocate_untagged_offset((s32 *)&entry[4], baseAddress);
                }
                break;
            }
        }
    }
}
/* Semantic role: asset_relocate_untagged_offset (shared with display lists).
 * Only nonzero values with (value & 0x0F000000) == 0 receive the base address.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void asset_relocate_untagged_offset(s32 *offsetSlot, s32 baseAddress) {
    s32 offset;

    offset = *offsetSlot;
    if ((offset != 0) && !(offset & 0x0F000000)) {
        *offsetSlot = offset + baseAddress;
    }
}
void animation_routes_relocate_pairs(s32 *pair, s32 baseAddress) {
    s32 offset;

    offset = *pair;
    if (offset != 0) {
        do {
            *pair = offset + baseAddress;
            offset = pair[2];
            pair = pair + 2;
        } while (offset != 0);
    }
}

/* Semantic role: animation_routes_relocate_event_offsets.
 * Eight-byte routes end at descriptor 999; optional event offsets at +4 are
 * relative to the route-record base. Store the route count by model index.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void animation_routes_relocate_event_offsets(AnimationRoute *routeRecord, s32 modelIndex) {
    AnimationRoute *routeBase;

    routeBase = routeRecord;
    if (routeRecord->descriptor != 0x3E7) {
        do {
            if (routeRecord->events != 0) {
                asset_relocate_untagged_offset(&routeRecord->events, (s32)routeBase);
            }
            routeRecord++;
        } while (routeRecord->descriptor != 0x3E7);
    }
    gModelAnimationRouteCounts[modelIndex] = (s16)(routeRecord - routeBase);
}

void model_share_animation_routes(s32 modelIndex) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < gModelRouteGroupSizes[i]; j++) {
            if (modelIndex == gModelRouteGroups[i][j]) {
                for (k = 0; k < gModelRouteGroupSizes[i]; k++) {
                    gModelAnimationRoutes[gModelRouteGroups[i][k]] = gModelAnimationRoutes[modelIndex];
                    gModelAnimationRouteCounts[gModelRouteGroups[i][k]] = gModelAnimationRouteCounts[modelIndex];
                }
                return;
            }
        }
    }
}

s32 model_get_animation_route_source(s32 modelIndex) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < gModelRouteGroupSizes[i]; j++) {
            if (modelIndex == gModelRouteGroups[i][j]) {
                return *gModelRouteGroups[i];
            }
        }
    }
    return modelIndex;
}
typedef struct Game6A3D0Resource {
    u8 *field0;
    u8 *field4;
    u8 *field8;
    u8 padC[4];
} Game6A3D0Resource;

Game6A3D0Resource *asset_load(u32 *, s32, ...);
void animation_routes_relocate_pairs(s32 *, s32);
void animation_routes_relocate_event_offsets(AnimationRoute *, s32);
void model_share_animation_routes(s32);

s32 model_load_animation_routes(s32 modelIndex, s32 arg1) {
    u32 size;
    void ***slot;
    void **data;

    slot = (void ***)&gModelAnimationRoutes[modelIndex];
    if (*slot != 0) {
        return 0;
    }
    data = (void **)model_get_animation_route_source(modelIndex);
    data = (void **)asset_load(&size, 2, 0xF, data);
    if (data == 0) {
        *slot = 0;
        gModelAnimationRouteCounts[modelIndex] = 0;
        model_share_animation_routes(modelIndex);
        return 4;
    }
    *slot = data;
    if ((*slot)[0] != 0) {
        (*slot)[0] = (u8 *)*slot + (s32)(*slot)[0];
        animation_routes_relocate_pairs((*slot)[0], (u8 *)*slot + 0x10);
    }
    if ((*slot)[1] != 0) {
        (*slot)[1] = (u8 *)*slot + (s32)(*slot)[1];
    }
    if ((*slot)[2] != 0) {
        (*slot)[2] = (u8 *)*slot + (s32)(*slot)[2];
    }
    *slot = (void **)((u8 *)*slot + 0x10);
    animation_routes_relocate_event_offsets((AnimationRoute *)*slot, modelIndex);
    model_share_animation_routes(modelIndex);
    return 0;
}
s32 *asset_load_relocated(u32 *, s32, s32, s32, ...);

/* Semantic role: model_load_bank11_defaults.
 * The first relocated descriptor pointer becomes gModelDescriptors[modelIndex].
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 model_load_bank11_defaults(s32 arg0, void *arg1) {
    u32 sp2C;
    ModelDescriptor **v;

    if (gModelDescriptors[arg0] != NULL) {
        return 0;
    }
    v = (ModelDescriptor **)asset_load_relocated(&sp2C, 2, 0, 2, 0x11, arg0);
    if (v == NULL) {
        gModelDescriptors[arg0] = NULL;
        return 2;
    } else {
        gModelDescriptors[arg0] = (ModelDescriptor *)v;
        gModelDescriptors[arg0] = *v;
    }
    return 0;
}
void *memory_alloc(s32, s32, s32, s32);

s32 model_save_texture_coordinates(s32 arg0) {
    s32 count;
    s32 selected = -1;
    Vtx *source;
    s16 (*destination)[2];

    if (arg0 == 0x24) {
        count = 0x5E;
        selected = 0;
    } else {
        count = 0;
    }
    if (count == 0) {
        return 0;
    }
    if (gModelSavedTextureCoords[arg0] != 0) {
        return 0;
    }
    source = gModelVertices[arg0];
    if (selected != -1) {
        source += *(s32 *)((u8 *)gModelVertexOffsets[arg0] + selected * 4);
    }
    if ((gModelSavedTextureCoords[arg0] = memory_alloc(count * sizeof(s16 [2]), 1, 0, 2)) == 0) {
        return 1;
    }
    destination = gModelSavedTextureCoords[arg0];
    for (arg0 = 0; arg0 < count; arg0++) {
        destination[arg0][0] = source[arg0].v.tc[0];
        destination[arg0][1] = source[arg0].v.tc[1];
    }
    return 0;
}

/* Display-list layers per model; the binary keeps this loop (a1 steps by 4 to 4). */
#define GAME6A3D0_DL_LAYERS 1

void model_count_display_list_triangles(s32 model) {
    s32 count;
    s32 i;
    s32 j;
    Gfx *dl;
    s8 cmd;

    count = 0;
    for (i = 0; i < GAME6A3D0_DL_LAYERS; i++) {
        dl = gModelDisplayLists[model][i];
        for (j = 0; (cmd = dl[j].words.w0 >> 24) != -0x21; j++) {
            if (cmd == 5) {
                count += 1;
            } else if (cmd == 6) {
                count += 2;
            } else if ((cmd >> 4) == 1) {
                count += 4;
            }
        }
    }
    gModelTriangleCounts[model] = count;
}

s32 model_get_data_byte(s32 modelIndex, s32 byteIndex) {
    Vtx *vertices;
    s32 dataAddress;
    u8 value;
    ModelStreamHeader *header;

    vertices = gModelVertices[modelIndex];
    header = (ModelStreamHeader *)vertices - 1;
    if (vertices == 0) {
        return 0xFF;
    }
    if (header->length < ((u32)byteIndex + 1U)) {
        return 0xFF;
    }
    dataAddress = header->data_address;
    if (dataAddress != 0) {
        value = *((u8 *)dataAddress + byteIndex);
    } else {
        value = 0xFF;
    }
    return value;
}
s32 model_load_bank01_resources(s32, s32, void *, s32, s32);
s32 model_build_vertex_batches(s32);
s32 model_load_descriptor_flat_textures(s32);
s32 actor_prepare_representation_vertices(void *, s32);
void display_list_load_textures(s32, s32, s32, s32, void *);

s32 actor_prepare_representation_model(Actor *actor, s32 model, s32 representation, s32 loadTextures) {
    u8 *node;
    s32 i;
    s32 result;
    Gfx *dl;

    node = (u8 *)actor->spawnRecord;
    if (gModelVertices[model] == 0) {
        result = model_load_bank01_resources(model, 0, node, loadTextures, actor->unk_AC);
    } else {
        result = 0;
        if (((node != 0 && (((SpawnRecord *)node)->flags & 0x4000)) || (actor->unk_AC & 1)) &&
            gModelVertexBatches[model] == 0) {
            model_build_vertex_batches(model);
        }
        if (loadTextures != 0 && gModelTextureCounts[model] != 0 && gModelTextures[model]->address < 0x10000000U) {
            result = model_load_descriptor_flat_textures(model);
            for (i = 0; i < gModelDisplayListCounts[model]; i++) {
                dl = gModelDisplayLists[model][i];
                display_list_load_textures((s32)dl, 0, 0, 0x3E, 0);
            }
        }
    }
    if (result == 0) {
        result = actor_prepare_representation_vertices(actor, representation);
    }
    return result;
}
extern s32 flat_asset_load(s32, s32 *, s32, s32);
extern void flat_asset_release_immediate(s32 arg0);

/* Semantic role: model_load_descriptor_flat_textures.
 * Twelve-byte descriptors supply flat IDs at +4 and receive loaded bases at +0.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 model_load_descriptor_flat_textures(s32 modelIndex) {
    ModelTexture *entry;
    u16 *count;
    ModelTexture **table;
    s32 flags;
    s32 i;

    count = &gModelTextureCounts[modelIndex];
    flags = 0;
    i = 0;
    if (*count > 0) {
        table = &gModelTextures[modelIndex];
        entry = *table;
        do {
            (*table)[i].address = flat_asset_load(entry->textureId, 0, 0x3E, 1);
            entry = &(*table)[i];
            if (entry->address == (s32)0x80000000) {
                flags |= 0x10;
            }
            i++;
            entry++;
        } while (i < *count);
    }
    return flags;
}

void model_release_flat_textures(s32 modelIndex) {
    ModelTexture *entry;
    s32 key;
    s32 i;

    for (i = 0; i < gModelTextureCounts[modelIndex]; i++) {
        entry = &gModelTextures[modelIndex][i];
        if (entry->address != (s32)0x80000000) {
            if (entry->textureId != entry->address) {
                key = entry->textureId;
                flat_asset_release_immediate(key);
            }
        }
    }
}

/*
 * This unit's .data section, 0x80084410-0x80084424 plus end-of-object padding to 0x80084430:
 * the five model groups model_share_animation_routes and model_get_animation_route_source scan,
     each a byte list in this
 * unit's .rodata whose length is the matching entry of gModelRouteGroupSizes.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const u8 *gModelRouteGroups[] = { gModelRouteGroup0, gModelRouteGroup1, gModelRouteGroup2, gModelRouteGroup3,
    gModelRouteGroup4 };
