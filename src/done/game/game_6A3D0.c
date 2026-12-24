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

s32 *func_1502B6BC(u32 *, s32, s32, s32, ...);
void func_1503D368(s8 *, s32);
s32 func_150028BC(s32);
s32 func_1503DC3C(s32);
void func_1510CE60(s32, s32, s32, s32, void *);
void func_1503D984(s32);
s32 func_1503D804(s32);
s32 func_1503D774(s32, void *);
s32 func_1503D660(s32, s32);
void func_10004074(s32);
void func_1503DD1C(s32);

/* Bank-01 model header: seven relocated offset/size regions, data follows. */
typedef struct Game6A3D0StreamHeader {
    void *vertices;
    u32 vertexSize;
    Gfx **displayLists;
    u32 displayListSize;
    s32 joints;
    u32 jointSize;
    ModelTexture *textures;
    u32 textureSize;
    s32 normals;
    u32 normalSize;
    Gfx **altDisplayLists;
    u32 altDisplayListSize;
    s32 data_address;
    u32 length;
} Game6A3D0StreamHeader;

/* Only the flags word of the caller's render node is read here. */
typedef struct Game6A3D0Node {
    u8 unk_0[0x18];
    s32 flags;
} Game6A3D0Node;

void func_1503D438(s32 *, s32);

/* Semantic role: model_load_bank01_resources.
 * Install model-indexed geometry/draw/texture tables; this is a shared loader.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 func_1503CF20(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4) {
    Game6A3D0StreamHeader *header;
    s32 i;
    u32 size;
    u32 count;
    s32 result;

    if (arg0 == 0xFF) {
        return 0;
    }
    if (arg0 >= 0xBB) {
        return 0;
    }
    result = 0;
    if (D_800D19A0[arg0] != 0) {
        return 0;
    }
    header = (Game6A3D0StreamHeader *)func_1502B6BC(&size, 7, 0, 2, 1, arg0);
    if (header == NULL) {
        return 1;
    }
    D_800D19A0[arg0] = (Vtx *)(header + 1);
    D_800C4020[arg0] = header->vertices;
    D_800C4488[arg0] = header->displayLists;
    D_800C48F0[arg0] = header->altDisplayLists;
    D_800C4BE0[arg0] = header->joints;
    D_800C5338[arg0] = header->textures;
    D_800C5048[arg0] = header->normals;
    D_800C4310[arg0] = header->vertexSize >> 2;
    // RULE-EXCEPTION: reuse, count holds the data end then the alt list count; both share home 0x68(sp) (sw 0x1503D09C, sw 0x1503D140); a separate local scores 1927
    count = D_800C4020[arg0] != NULL ? (u32)D_800C4020[arg0] : (u32)D_800C4488[arg0];
    D_800C57A0[arg0] = (count - (u32)header - 0x38) >> 4;
    D_800C4778[arg0] = header->displayListSize >> 2;
    for (i = 0; i < D_800C4778[arg0]; i++) {
        func_1503D438((s32 *)&D_800C4488[arg0][i], (s32)header);
        func_1503D368((s8 *)D_800C4488[arg0][i], (s32)header);
    }
    count = header->altDisplayListSize >> 2;
    for (i = 0; i < count; i++) {
        func_1503D438((s32 *)&D_800C48F0[arg0][i], (s32)header);
        func_1503D368((s8 *)D_800C48F0[arg0][i], (s32)header);
    }
    D_800C5628[arg0] = header->textureSize / sizeof(ModelTexture);
    D_800C4ED0[arg0] = header->jointSize >> 4;
    if (arg3 != 0) {
        result |= func_1503DC3C(arg0);
        if (result == 0) {
            for (i = 0; i < D_800C4778[arg0]; i++) {
                func_1510CE60((s32)D_800C4488[arg0][i], 0, 0, 0x3E, NULL);
            }
        }
    }
    if (result == 0) {
        func_1503D984(arg0);
        result |= func_1503D804(arg0);
    }
    if (result == 0 && ((arg2 != NULL && (((Game6A3D0Node *)arg2)->flags & 0x4000)) || (arg4 & 1))) {
        if (func_150028BC(arg0) != 0) {
            result |= 8;
        }
    }
    if (result == 0) {
        result |= func_1503D774(arg0, NULL);
        if (result == 0) {
            result |= func_1503D660(arg0, 0);
        }
    }
    if (result != 0) {
        // RULE-EXCEPTION: value-neutral cast, the reference loads, tests and passes one copy in $a0 (0x1503D2B0-0x1503D2BC); without it a move $a0,$v0 is added
        if ((s32)D_800C6360[arg0] != 0) {
            func_10004074((s32)D_800C6360[arg0]);
        }
        func_1503DD1C(arg0);
        if (D_800C5C08[arg0] != 0) {
            func_10004074((s32)D_800C5C08[arg0]);
            D_800C5C08[arg0] = 0;
        }
        if (D_800C6070[arg0] != 0) {
            func_10004074((s32)D_800C6070[arg0]);
            D_800C6070[arg0] = 0;
        }
        if (D_800D19A0[arg0] != 0) {
            func_10004074((s32)((Game6A3D0StreamHeader *)D_800D19A0[arg0] - 1));
            D_800D19A0[arg0] = 0;
        }
    }
    return result;
}

void func_1503D368(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *entry;

    if (arg0 != NULL) {
        for (i = 0; arg0[i << 3] != -0x21; i++) {
            entry = &arg0[i << 3];
            switch (entry[0]) {
            case 1:
                func_1503D438((s32 *)&entry[4], arg1);
                break;
            case -0x24:
                if ((u8)entry[3] == 0xE) {
                    func_1503D438((s32 *)&entry[4], arg1);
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
void func_1503D438(s32 *offsetSlot, s32 baseAddress) {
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
            var_v0 = *(s32 *)((u8 *)arg0 + 8);
            arg0 = (s32 *)((u8 *)arg0 + 8);
        } while (var_v0 != 0);
    }
}

/* Semantic role: animation_routes_relocate_event_offsets.
 * Eight-byte routes end at descriptor 999; optional event offsets at +4 are
 * relative to the route-record base. Store the route count by model index.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void func_1503D484(AnimationRoute *routeRecord, s32 modelIndex) {
    AnimationRoute *routeBase;

    routeBase = routeRecord;
    if (routeRecord->descriptor != 0x3E7) {
        do {
            if (routeRecord->events != 0) {
                func_1503D438(&routeRecord->events, (s32)routeBase);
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
                    D_800D1588[D_80084410[i][k]] = D_800D1588[arg0];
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

Game6A3D0Resource *func_1502B5C8(u32 *, s32, ...);
void func_1503D45C(s32 *, s32);
void func_1503D484(AnimationRoute *, s32);
void func_1503D510(s32);

s32 func_1503D660(s32 arg0, s32 arg1) {
    u32 size;
    void ***slot;
    void **data;

    slot = (void ***)&D_800D1588[arg0];
    if (*slot != 0) {
        return 0;
    }
    data = (void **)func_1503D5F0(arg0);
    data = (void **)func_1502B5C8(&size, 2, 0xF, data);
    if (data == 0) {
        *slot = 0;
        D_800C5A90[arg0] = 0;
        func_1503D510(arg0);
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
    func_1503D484((AnimationRoute *)*slot, arg0);
    func_1503D510(arg0);
    return 0;
}
s32 *func_1502B6BC(u32 *, s32, s32, s32, ...);

/* Semantic role: model_load_bank11_defaults.
 * The first relocated descriptor pointer becomes D_800D1C90[modelIndex].
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 func_1503D774(s32 arg0, void *arg1) {
    u32 sp2C;
    ModelDescriptor **v;

    if (D_800D1C90[arg0] != NULL) {
        return 0;
    }
    v = (ModelDescriptor **)func_1502B6BC(&sp2C, 2, 0, 2, 0x11, arg0);
    if (v == NULL) {
        D_800D1C90[arg0] = NULL;
        return 2;
    } else {
        D_800D1C90[arg0] = (ModelDescriptor *)v;
        D_800D1C90[arg0] = *v;
    }
    return 0;
}
void *func_10003C40(s32, s32, s32, s32);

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
    source = D_800D19A0[arg0];
    if (selected != -1) {
        source += *(s32 *)((u8 *)D_800C4020[arg0] + selected * 4);
    }
    if ((D_800C6360[arg0] = func_10003C40(count * sizeof(s16 [2]), 1, 0, 2)) == 0) {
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
        dl = D_800C4488[model][i];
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

    temp_v0 = D_800D19A0[arg0];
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
s32 func_1503CF20(s32, s32, void *, s32, s32);
s32 func_150028BC(s32);
s32 func_1503DC3C(s32);
s32 func_15084044(void *, s32);
void func_1510CE60(s32, s32, s32, s32, void *);

s32 func_1503DA9C(struct127 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *node;
    s32 i;
    s32 result;
    Gfx *dl;

    node = (u8 *)arg0->spawnRecord;
    if (D_800D19A0[arg1] == 0) {
        result = func_1503CF20(arg1, 0, node, arg3, arg0->unk_AC);
    } else {
        result = 0;
        if (((node != 0 && (*(s32 *)(node + 0x18) & 0x4000)) || (arg0->unk_AC & 1)) && D_800C5C08[arg1] == 0) {
            func_150028BC(arg1);
        }
        if (arg3 != 0 && D_800C5628[arg1] != 0 && D_800C5338[arg1]->address < 0x10000000U) {
            result = func_1503DC3C(arg1);
            for (i = 0; i < D_800C4778[arg1]; i++) {
                dl = D_800C4488[arg1][i];
                func_1510CE60((s32)dl, 0, 0, 0x3E, 0);
            }
        }
    }
    if (result == 0) {
        result = func_15084044(arg0, arg2);
    }
    return result;
}
extern s32 func_1510D0EC(s32, s32 *, s32, s32);
extern void func_1510D7AC(s32 arg0);

/* Semantic role: model_load_descriptor_flat_textures.
 * Twelve-byte descriptors supply flat IDs at +4 and receive loaded bases at +0.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
s32 func_1503DC3C(s32 arg0) {
    ModelTexture *entry;
    u16 *count;
    ModelTexture **table;
    s32 flags;
    s32 i;

    count = &D_800C5628[arg0];
    flags = 0;
    i = 0;
    if (*count > 0) {
        table = &D_800C5338[arg0];
        entry = *table;
        do {
            (*table)[i].address = func_1510D0EC(entry->textureId, 0, 0x3E, 1);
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

    for (i = 0; i < D_800C5628[arg0]; i++) {
        entry = &D_800C5338[arg0][i];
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
