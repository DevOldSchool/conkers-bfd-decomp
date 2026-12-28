#include "types.h"
#define F3DEX_GBI_2
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6A3D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

/* Five lists of model numbers that share one route, which func_1503D510 and func_1503D5F0 reach through
 * D_80084410, and the length of each list.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_80098860[20] = { 0, 1, 2, 3, 4, 59, 130, 136, 144, 150, 152, 156, 157, 159, 160, 176, 177, 178, 117, 180 };
const u8 D_80098874[3] = { 21, 24, 30 };
const u8 D_80098878[2] = { 58, 61 };
const u8 D_8009887C[5] = { 90, 116, 116, 95, 141 };
const u8 D_80098884[4] = { 5, 173, 174, 175 };
const u8 D_80098888[5] = { 20, 3, 2, 5, 4 };

s32 *asset_load_relocated(u32 *, s32, s32, s32, ...);
void func_1503D368(s8 *, s32);
s32 model_build_vertex_batches(s32);
s32 model_load_descriptor_flat_textures(s32);
void display_list_load_textures(s32, s32, s32, s32, void *);
void func_1503D984(s32);
s32 func_1503D804(s32);
s32 model_load_bank11_defaults(s32, void *);
s32 func_1503D660(s32, s32);
void memory_free(s32);
void func_1503DD1C(s32);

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
    Game6A3D0StreamHeader *header;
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
    header = (Game6A3D0StreamHeader *)asset_load_relocated(&size, 7, 0, 2, 1, model);
    if (header == NULL) {
        return 1;
    }
    gModelVertices[model] = (Vtx *)(header + 1);
    D_800C4020[model] = header->vertices;
    gModelDisplayLists[model] = header->displayLists;
    gModelAltDisplayLists[model] = header->altDisplayLists;
    gModelJoints[model] = header->joints;
    gModelTextures[model] = header->textures;
    D_800C5048[model] = header->normals;
    D_800C4310[model] = header->vertexSize >> 2;
    // RULE-EXCEPTION: reuse, count holds the data end then the alt list count; both share home 0x68(sp) (sw 0x1503D09C, sw 0x1503D140); a separate local scores 1927
    count = D_800C4020[model] != NULL ? (u32)D_800C4020[model] : (u32)gModelDisplayLists[model];
    D_800C57A0[model] = (count - (u32)header - 0x38) >> 4;
    gModelDisplayListCounts[model] = header->displayListSize >> 2;
    for (i = 0; i < gModelDisplayListCounts[model]; i++) {
        asset_relocate_untagged_offset((s32 *)&gModelDisplayLists[model][i], (s32)header);
        func_1503D368((s8 *)gModelDisplayLists[model][i], (s32)header);
    }
    count = header->altDisplayListSize >> 2;
    for (i = 0; i < count; i++) {
        asset_relocate_untagged_offset((s32 *)&gModelAltDisplayLists[model][i], (s32)header);
        func_1503D368((s8 *)gModelAltDisplayLists[model][i], (s32)header);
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
        func_1503D984(model);
        result |= func_1503D804(model);
    }
    if (result == 0 && ((arg2 != NULL && (((Game6A3D0Node *)arg2)->flags & 0x4000)) || (arg4 & 1))) {
        if (model_build_vertex_batches(model) != 0) {
            result |= 8;
        }
    }
    if (result == 0) {
        result |= model_load_bank11_defaults(model, NULL);
        if (result == 0) {
            result |= func_1503D660(model, 0);
        }
    }
    if (result != 0) {
        // RULE-EXCEPTION: value-neutral cast, the reference loads, tests and passes one copy in $a0 (0x1503D2B0-0x1503D2BC); without it a move $a0,$v0 is added
        if ((s32)D_800C6360[model] != 0) {
            memory_free((s32)D_800C6360[model]);
        }
        func_1503DD1C(model);
        if (gModelVertexBatches[model] != 0) {
            memory_free((s32)gModelVertexBatches[model]);
            gModelVertexBatches[model] = 0;
        }
        if (D_800C6070[model] != 0) {
            memory_free((s32)D_800C6070[model]);
            D_800C6070[model] = 0;
        }
        if (gModelVertices[model] != 0) {
            memory_free((s32)((Game6A3D0StreamHeader *)gModelVertices[model] - 1));
            gModelVertices[model] = 0;
        }
    }
    return result;
}

void func_1503D368(s8 *arg0, s32 baseAddress) {
    s32 i;
    s8 *entry;

    if (arg0 != NULL) {
        for (i = 0; arg0[i << 3] != -0x21; i++) {
            entry = &arg0[i << 3];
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
void func_1503D45C(s32 *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = *arg0;
    if (var_v0 != 0) {
        do {
            *arg0 = var_v0 + arg1;
            var_v0 = arg0[2];
            arg0 = arg0 + 2;
        } while (var_v0 != 0);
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
    D_800C5A90[modelIndex] = (s16)(routeRecord - routeBase);
}

void func_1503D510(s32 arg0) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < D_80098888[i]; j++) {
            if (arg0 == D_80084410[i][j]) {
                for (k = 0; k < D_80098888[i]; k++) {
                    gModelAnimationRoutes[D_80084410[i][k]] = gModelAnimationRoutes[arg0];
                    D_800C5A90[D_80084410[i][k]] = D_800C5A90[arg0];
                }
                return;
            }
        }
    }
}

s32 func_1503D5F0(s32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < D_80098888[i]; j++) {
            if (arg0 == D_80084410[i][j]) {
                return *D_80084410[i];
            }
        }
    }
    return arg0;
}
typedef struct Game6A3D0Resource {
    u8 *field0;
    u8 *field4;
    u8 *field8;
    u8 padC[4];
} Game6A3D0Resource;

Game6A3D0Resource *asset_load(u32 *, s32, ...);
void func_1503D45C(s32 *, s32);
void animation_routes_relocate_event_offsets(AnimationRoute *, s32);
void func_1503D510(s32);

s32 func_1503D660(s32 modelIndex, s32 arg1) {
    u32 size;
    void ***slot;
    void **data;

    slot = (void ***)&gModelAnimationRoutes[modelIndex];
    if (*slot != 0) {
        return 0;
    }
    data = (void **)func_1503D5F0(modelIndex);
    data = (void **)asset_load(&size, 2, 0xF, data);
    if (data == 0) {
        *slot = 0;
        D_800C5A90[modelIndex] = 0;
        func_1503D510(modelIndex);
        return 4;
    }
    *slot = data;
    if ((*slot)[0] != 0) {
        (*slot)[0] = (u8 *)*slot + (s32)(*slot)[0];
        func_1503D45C((*slot)[0], (u8 *)*slot + 0x10);
    }
    if ((*slot)[1] != 0) {
        (*slot)[1] = (u8 *)*slot + (s32)(*slot)[1];
    }
    if ((*slot)[2] != 0) {
        (*slot)[2] = (u8 *)*slot + (s32)(*slot)[2];
    }
    *slot = (void **)((u8 *)*slot + 0x10);
    animation_routes_relocate_event_offsets((AnimationRoute *)*slot, modelIndex);
    func_1503D510(modelIndex);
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

s32 func_1503D804(s32 arg0) {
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
    if (D_800C6360[arg0] != 0) {
        return 0;
    }
    source = gModelVertices[arg0];
    if (selected != -1) {
        source += *(s32 *)((u8 *)D_800C4020[arg0] + selected * 4);
    }
    if ((D_800C6360[arg0] = memory_alloc(count * sizeof(s16 [2]), 1, 0, 2)) == 0) {
        return 1;
    }
    destination = D_800C6360[arg0];
    for (arg0 = 0; arg0 < count; arg0++) {
        destination[arg0][0] = source[arg0].v.tc[0];
        destination[arg0][1] = source[arg0].v.tc[1];
    }
    return 0;
}

/* Display-list layers per model; the binary keeps this loop (a1 steps by 4 to 4). */
#define GAME6A3D0_DL_LAYERS 1

void func_1503D984(s32 model) {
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
    D_800C5918[model] = count;
}

s32 func_1503DA3C(s32 arg0, s32 arg1) {
    Vtx *temp_v0;
    s32 temp_v0_2;
    u8 var_v1;
    Game6A3D0StreamHeader *temp_v1;

    temp_v0 = gModelVertices[arg0];
    temp_v1 = (Game6A3D0StreamHeader *)temp_v0 - 1;
    if (temp_v0 == 0) {
        return 0xFF;
    }
    if (temp_v1->length < ((u32)arg1 + 1U)) {
        return 0xFF;
    }
    temp_v0_2 = temp_v1->data_address;
    if (temp_v0_2 != 0) {
        var_v1 = *((u8 *)temp_v0_2 + arg1);
    } else {
        var_v1 = 0xFF;
    }
    return var_v1;
}
s32 model_load_bank01_resources(s32, s32, void *, s32, s32);
s32 model_build_vertex_batches(s32);
s32 model_load_descriptor_flat_textures(s32);
s32 func_15084044(void *, s32);
void display_list_load_textures(s32, s32, s32, s32, void *);

s32 func_1503DA9C(Actor *arg0, s32 model, s32 arg2, s32 arg3) {
    u8 *node;
    s32 i;
    s32 result;
    Gfx *dl;

    node = (u8 *)arg0->spawnRecord;
    if (gModelVertices[model] == 0) {
        result = model_load_bank01_resources(model, 0, node, arg3, arg0->unk_AC);
    } else {
        result = 0;
        if (((node != 0 && (((SpawnRecord *)node)->flags & 0x4000)) || (arg0->unk_AC & 1)) && gModelVertexBatches[model] == 0) {
            model_build_vertex_batches(model);
        }
        if (arg3 != 0 && gModelTextureCounts[model] != 0 && gModelTextures[model]->address < 0x10000000U) {
            result = model_load_descriptor_flat_textures(model);
            for (i = 0; i < gModelDisplayListCounts[model]; i++) {
                dl = gModelDisplayLists[model][i];
                display_list_load_textures((s32)dl, 0, 0, 0x3E, 0);
            }
        }
    }
    if (result == 0) {
        result = func_15084044(arg0, arg2);
    }
    return result;
}
extern s32 flat_asset_load(s32, s32 *, s32, s32);
extern void func_1510D7AC(s32 arg0);

/* Semantic role: model_load_descriptor_flat_textures.
 * Twelve-byte descriptors supply flat IDs at +4 and receive loaded bases at +0.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 model_load_descriptor_flat_textures(s32 arg0) {
    ModelTexture *entry;
    u16 *count;
    ModelTexture **table;
    s32 flags;
    s32 i;

    count = &gModelTextureCounts[arg0];
    flags = 0;
    i = 0;
    if (*count > 0) {
        table = &gModelTextures[arg0];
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

void func_1503DD1C(s32 arg0) {
    ModelTexture *entry;
    s32 key;
    s32 i;

    for (i = 0; i < gModelTextureCounts[arg0]; i++) {
        entry = &gModelTextures[arg0][i];
        if (entry->address != (s32)0x80000000) {
            if (entry->textureId != entry->address) {
                key = entry->textureId;
                func_1510D7AC(key);
            }
        }
    }
}

/*
 * This unit's .data section, 0x80084410-0x80084424 plus end-of-object padding to 0x80084430:
 * the five model groups func_1503D510 and func_1503D5F0 scan, each a byte list in this
 * unit's .rodata whose length is the matching entry of D_80098888.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const u8 *D_80084410[] = { D_80098860, D_80098874, D_80098878, D_8009887C, D_80098884 };
