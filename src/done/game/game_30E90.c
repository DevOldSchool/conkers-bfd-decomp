#include "types.h"

/*
 * Reviewed source unit: src/game/game_30E90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct Game30E90Vertex {
    s16 x;
    s16 y;
    s16 z;
    s16 unk_06;
    s32 unk_08;
    s32 unk_0C;
} Game30E90Vertex;

typedef union Game30E90Height {
    f32 value;
    s32 raw;
} Game30E90Height;

typedef struct Game30E90Object {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    void *model;
    s16 x;
    s16 y;
    s16 z;
    u16 vertexCount;
    f32 unk_18;
    s32 commands;
    Game30E90Vertex *vertices;
    Game30E90Vertex *verticesCopy;
    Game30E90Vertex *sourceVertices;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    void *callback;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    u8 unk_48[0x4];
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E;
    u8 unk_4F;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 unk_56[0x4];
    s16 unk_5A;
    s16 unk_5C;
    s16 unk_5E;
    f32 unk_60;
    f32 unk_64;
    f32 unk_68;
    u16 unk_6C;
    u8 unk_6E;
    u8 unk_6F;
    u8 unk_70;
    u8 unk_71;
    u8 unk_72;
    u8 unk_73;
    s16 unk_74;
    u8 unk_76[0x2];
    s32 unk_78;
    s32 unk_7C;
    s32 hit;
    Game30E90Height height;
    s16 unk_88;
    u8 unk_8A;
    u8 unk_8B;
    u8 unk_8C;
    u8 unk_8D;
    u8 unk_8E;
    u8 unk_8F;
    u16 unk_90;
    u8 unk_92;
    u8 unk_93;
    s32 unk_94;
    s32 unk_98;
    s32 unk_9C;
} Game30E90Object;

typedef struct Game30E90Entry {
    s16 x;
    s16 y;
    s16 z;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s32 unk_0C;
    s32 type;
    union {
        u32 id;
        void *function;
    } callback;
    s32 unk_18;
    u8 unk_1C[0x4];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C;
    u8 unk_2D;
    u16 unk_2E;
    u16 unk_30;
    u8 unk_32;
    u8 unk_33;
    u8 unk_34;
    u8 unk_35[0x3];
    s32 unk_38;
    u8 unk_3C;
    u8 unk_3D;
    u16 unk_3E;
    u16 unk_40;
    u8 unk_42[0x2];
} Game30E90Entry;

typedef struct Game30E90Model {
    s32 commands;
    u8 unk_04[0x4];
    s32 unk_08;
    u8 unk_0C[0x4];
    s32 unk_10;
    u8 unk_14[0x14];
    Game30E90Vertex vertices[1];
} Game30E90Model;

typedef struct Game30E90Callback {
    void *callback;
    s32 unk_04;
    s32 unk_08;
} Game30E90Callback;

typedef struct Game30E90Type {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    u16 unk_06;
    u8 unk_08;
    u8 unk_09;
    u16 unk_0A;
} Game30E90Type;

typedef struct Game30E90ModelEntry {
    Game30E90Model *model;
    s32 present;
} Game30E90ModelEntry;

extern u8 D_800DBF88;
extern u16 D_800BE2A0;
extern u16 D_800BE2A2;
extern u16 D_800BE2A4;
extern u8 D_800DBF00;
extern s32 D_800DBEF0;
extern s32 D_800DBEF4;
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;
extern u32 D_800DBF98;
extern s32 D_800DBED0[4];
extern s32 D_800DBEE0;
extern s32 D_800DBEE4;
extern s32 *D_800DBF94;
extern Game30E90Callback D_80088C90[];
extern Game30E90Type D_800A26C0[];
extern Game30E90ModelEntry *D_800B0E50;
s32 func_10003C40(s32, s32, s32, s32);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1502B7F0(s32 *, s32, ...);
s32 func_1510CE60(s8 *, s32, s32, s32, s16 **);
void func_15004AAC(void *, s32);
s32 func_15004BF0(s32);
void func_15004CE0(s8 *, s32);


void func_150039E0(s32 arg0, s32 arg1) {
    s32 index;
    s32 other;
    s32 type;
    s32 status;
    Game30E90Object *object;
    Game30E90Entry *entries;
    Game30E90Entry *extraEntries;
    Game30E90Model *model;
    Game30E90Entry *list;
    s32 match;
    s32 size;
    s8 flagged;
    u8 id;
    s32 special;
    Game30E90Model *sharedModel;
    u32 callbackId;

    D_800DBF88 = 0xFF;
    entries = NULL;
    extraEntries = NULL;
    flagged = 0;
    D_800BE2A0 = D_800BE2A2 = D_800BE2A4 = 0;
    size = func_1502B7F0((s32 *)&entries, 2, 0xB, arg0);
    D_800DBF00 = size / sizeof(Game30E90Entry);
    D_800DBEF0 = D_800DBF00;
    D_800DBF98 = (u32)func_1502B7F0((s32 *)&extraEntries, 3, 0xC, arg0, 2) / sizeof(Game30E90Entry);
    D_800DBEF0 += D_800DBF98;
    D_800DBEF4 = func_10003C40(D_800DBEF0 * sizeof(Game30E90Object), 1, 2, 0);
    if (D_800DBEF4 == 0) {
        D_800DBEF0 = 0;
        D_800DBF98 = 0;
        D_800DBF00 = 0;
        return;
    }
    list = entries;
    for (index = 0; index < D_800DBEF0; index++) {
        if (index == D_800DBF00) {
            list = &extraEntries[-index];
        }
        match = 0;
        special = 0;
        object = (Game30E90Object *)(index * sizeof(Game30E90Object) + D_800DBEF4);
        object->x = list[index].x;
        object->y = list[index].y;
        object->z = list[index].z;
        object->unk_00 = list[index].unk_06;
        object->unk_04 = list[index].unk_08;
        object->unk_08 = list[index].unk_0A;
        object->unk_2C = list[index].unk_20;
        object->unk_30 = list[index].unk_24;
        object->unk_34 = list[index].unk_28;
        object->commands = list[index].unk_0C;
        object->unk_70 = list[index].unk_3C & 0xFFF7;
        object->unk_88 = 0;
        object->unk_6E = list[index].unk_34;
        object->unk_3C = list[index].unk_18;
        // RULE-EXCEPTION: compiler-deleted statement, this read numbers the list[index].type load before the
        // (s16)0.0f conversion so the conversion spills to 0x54(sp) (+0x184, +0x310, +0x324); 22 without it
        type = list[index].type;
        callbackId = list[index].callback.id;
        if (callbackId < 0xFFFF) {
            if (callbackId == 0x28 || callbackId == 0x42) {
                object->unk_70 |= 4;
                flagged = 1;
            }
            callbackId = list[index].callback.id;
            object->callback = D_80088C90[callbackId].callback;
            object->unk_78 = D_80088C90[list[index].callback.id].unk_04;
            object->unk_92 = D_80088C90[list[index].callback.id].unk_08;
            if (list[index].callback.id == 0x16) {
                special = 1;
            }
        } else {
            object->callback = (void *)list[index].callback.id;
            object->unk_78 = 0;
        }
        object->unk_40 = list[index].unk_38;
        object->unk_7C = 0;
        object->hit = 0;
        object->height.raw = 0;
        object->unk_74 = 0;
        object->unk_4E = 0;
        object->unk_6C = 0;
        object->unk_73 = 4;
        object->unk_60 = object->unk_64 = object->unk_68 = 0;
        object->unk_5A = object->unk_5C = object->unk_5E = object->unk_18 = 0.0f;
        object->unk_8A = 0xFF;
        object->unk_8B = object->unk_8C = object->unk_8D = object->unk_8E = 0xFF;
        object->unk_71 = index;
        object->unk_94 = 0;
        object->unk_98 = 0;
        if (object->commands == 0) {
            type = list[index].type;
            for (other = D_800DBF00; other < index; other++) {
                if (list[other].unk_0C != list[index].unk_0C || list[other].type != list[index].type ||
                    ((Game30E90Object *)D_800DBEF4)[other].commands == 0) {
                    continue;
                }
                match = other + 1;
                break;
            }
            if (match == 0) {
                model = (Game30E90Model *)func_1502B6BC((u32 *)&status, 0, NULL, 2, 3, type);
                object->model = model;
            }
            if (match != 0) {
                object->sourceVertices = ((Game30E90Object *)D_800DBEF4)[match - 1].sourceVertices;
                object->commands = ((Game30E90Object *)D_800DBEF4)[match - 1].commands;
                object->unk_9C = ((Game30E90Object *)D_800DBEF4)[match - 1].unk_9C;
                object->vertexCount = ((Game30E90Object *)D_800DBEF4)[match - 1].vertexCount;
                object->unk_44 = ((Game30E90Object *)D_800DBEF4)[match - 1].unk_44;
            } else {
                object->sourceVertices = model->vertices;
                object->commands = model->commands;
                object->unk_9C = model->unk_08;
                object->vertexCount = (object->commands - (s32)object->sourceVertices) >> 4;
                object->unk_44 = model->unk_10;
            }
            if (index >= D_800DBF00) {
                object->unk_4C = D_800A26C0[type].unk_00;
                object->unk_4D = D_800A26C0[type].unk_01;
                object->unk_50 = D_800A26C0[type].unk_04;
                object->unk_52 = D_800A26C0[type].unk_02;
                object->unk_4F = D_800A26C0[type].unk_08;
                object->unk_70 = D_800A26C0[type].unk_09 & ~8;
                object->unk_6C = D_800A26C0[type].unk_0A;
                if (flagged) {
                    object->unk_70 |= 4;
                }
                object->unk_90 = D_800A26C0[type].unk_06;
                object->unk_72 = list[index].unk_33;
            } else {
                object->unk_50 = list[index].unk_2E;
                object->unk_52 = list[index].unk_30;
                object->unk_4F = list[index].unk_32;
                object->unk_4C = list[index].unk_2C;
                object->unk_4D = list[index].unk_2D;
                object->unk_90 = list[index].unk_40;
                id = list[index].unk_33;
                if (id != 0) {
                    object->unk_72 = id;
                } else {
                    object->unk_72 = func_15004BF0(1);
                }
            }
            if (type == 0x71) {
                object->unk_40 = 0xE;
            }
            if (object->callback != NULL || special) {
                if (object->unk_6E == 0) {
                    object->unk_6F = 0xF;
                } else {
                    object->unk_6F = 0;
                }
            } else {
                object->unk_6F = 0x80;
            }
            object->unk_54 = type;
        } else {
            object->unk_54 = list[index].type | 0x8000;
            // RULE-EXCEPTION: interchangeable construct, the unsigned compare keeps this constant 1 apart from the
            // signed 1 of the second loop, which the reference holds in s1 (+0x858, +0x884, +0x88c); 625 without it
            if ((u32)object->commands == 1 || (u32)object->commands == 2) {
                for (other = 0; other < index; other++) {
                    if (list[other].unk_0C == list[index].unk_0C && list[other].type == list[index].type &&
                        ((Game30E90Object *)D_800DBEF4)[other].commands != 0) {
                        match = other + 1;
                        break;
                    }
                }
                if (match == 0) {
                    type = list[index].type;
                    sharedModel = D_800B0E50[type].model;
                    object->vertexCount = ((u32)sharedModel->commands - (u32)sharedModel->vertices) >> 4;
                    object->sourceVertices = sharedModel->vertices;
                    object->unk_44 = sharedModel->unk_10;
                    object->unk_9C = sharedModel->unk_08;
                } else {
                    object->vertexCount = ((Game30E90Object *)D_800DBEF4)[match - 1].vertexCount;
                    object->sourceVertices = ((Game30E90Object *)D_800DBEF4)[match - 1].sourceVertices;
                    object->unk_44 = ((Game30E90Object *)D_800DBEF4)[match - 1].unk_44;
                    object->unk_9C = ((Game30E90Object *)D_800DBEF4)[match - 1].unk_9C;
                }
                if (object->commands == 2) {
                    object->unk_6F = 0;
                } else {
                    object->unk_6F = 0x80;
                }
                if (match == 0) {
                    object->commands = sharedModel->commands;
                } else {
                    object->commands = ((Game30E90Object *)D_800DBEF4)[match - 1].commands;
                }
                object->unk_6C = list[index].unk_3E;
                object->model = NULL;
            }
            object->unk_50 = list[index].unk_2E;
            object->unk_52 = list[index].unk_30;
            object->unk_4F = list[index].unk_32;
            object->unk_4C = list[index].unk_2C;
            object->unk_4D = list[index].unk_2D;
            object->unk_90 = list[index].unk_40;
            id = list[index].unk_33;
            if (id != 0) {
                object->unk_72 = id;
            } else {
                object->unk_72 = func_15004BF0(1);
            }
        }
        func_15004AAC(object, (s32)&list[index]);
        if (object->callback == NULL && !special) {
            object->unk_6F |= 0x20;
        }
        if (match == 0) {
            func_1510CE60((s8 *)object->commands, 0, 1, 0x3F, NULL);
            func_15004CE0((s8 *)object->commands, (s32)model);
        }
    }
    for (index = 0; index < D_800DBEF0; index++) {
        object = (Game30E90Object *)(index * sizeof(Game30E90Object) + D_800DBEF4);
        if (object->sourceVertices == NULL) {
            continue;
        }
        if ((object->unk_70 & 1) == 1) {
            object->vertices = (Game30E90Vertex *)func_10003C40(object->vertexCount * sizeof(Game30E90Vertex), 1, 2, 0);
            object->verticesCopy = (Game30E90Vertex *)func_10003C40(object->vertexCount * sizeof(Game30E90Vertex), 1, 2, 0);
        } else {
            object->vertices = object->verticesCopy = object->sourceVertices;
        }
        if (object->vertices != object->sourceVertices) {
            for (other = 0; other < object->vertexCount; other++) {
                object->vertices[other] = object->sourceVertices[other];
            }
            if (object->verticesCopy != object->vertices) {
                for (other = 0; other < object->vertexCount; other++) {
                    object->verticesCopy[other] = object->sourceVertices[other];
                }
            }
        }
    }
    D_800DBEE0 = func_10003C40(D_800DBEF0 * 0x40, 1, 2, 0);
    D_800DBEE4 = func_10003C40(D_800DBEF0 * 0x40, 1, 2, 0);
    D_800DBEF8 = func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    D_800DBEFC = func_10003C40(D_800DBEF0, 1, 0, 0);
    for (index = 0; index < 4; index++) {
        D_800DBED0[index] = func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    }
    D_800DBF94 = (s32 *)func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    for (index = 0; index < D_800DBEF0; index++) {
        D_800DBF94[index] = 0;
    }
    for (index = D_800DBF00; index < D_800DBEF0; index++) {
        if (((Game30E90Object *)D_800DBEF4)[index].unk_72 == 0) {
            ((Game30E90Object *)D_800DBEF4)[index].unk_72 = func_15004BF0(0);
        }
    }
}
extern s32 D_800DBEF4;
extern u8 D_800DBF88;
extern s32 D_800DBF8C;
extern s32 D_800DBF90;

void func_15004574(void) {
    void *temp_v1;

    if (D_800DBF88 != 0xFF) {
        temp_v1 = (u8 *)D_800DBEF4 + (D_800DBF88 * 0xA0);
        D_800DBF8C = *(s32 *)((u8 *)temp_v1 + 0x1C);
        D_800DBF90 = *(s32 *)((u8 *)temp_v1 + 0x28);
    }
}

void func_150045BC(void) {
}
void func_10023A10(void *, void *, s32);
void func_15004A4C(void);
void func_150A44F0(s32, void *, s32);
void func_150A7790(void *, s32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7BC0(void *);
void func_1511490C(void *, void *);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1510F800(s32);
void func_151150B0(s32);
void func_15116058(void *);
void func_15116110(void *);
extern u8 **D_80089250[];
extern f32 D_800959D0, D_800959D4;
extern u8 D_800BE9C0;
extern u16 D_800D37E0;
extern u8 D_800DBF08[], D_800DBF48[];
extern s32 D_800DBEF0;

void func_150045C4(s32 arg0) {
    s32 index;
    Game30E90Object *object;
    f32 matrix[16];
    s32 vertexIndex;
    s32 flags;
    f32 height;
    s32 hit;
    f32 x, y, z;
    s32 other;

    func_15004A4C();
    func_150A7BC0(D_800DBF08);
    func_150A7BC0(D_800DBF48);
    for (index = 0; index < D_800DBEF0; index++) {
        object = (Game30E90Object *)(index * 0xA0 + D_800DBEF4);
        if (object->callback == NULL ||
            object->callback == (void *)func_15116058 ||
            object->callback == (void *)func_15116110) {
            object->unk_4E = 3;
        }
        if (!(object->unk_70 & 1)) {
            func_1511490C(matrix, object);
            func_150A7790(matrix, (s32)(*D_80089250[D_800BE9C0] + (index << 6)));
            other = D_800BE9C0 == 0;
            func_10023A10(*D_80089250[D_800BE9C0] + (index << 6),
                         *D_80089250[other] + (index << 6), 0x40);
        }
        if (object->callback == (void *)func_151150B0) {
            object->callback = NULL;
        }
        if ((object->unk_70 & 1) == 1) {
            func_1511490C(matrix, object);
            for (vertexIndex = 0; vertexIndex < object->vertexCount; vertexIndex++) {
                func_150A7960(matrix, object->sourceVertices[vertexIndex].x,
                              object->sourceVertices[vertexIndex].y,
                              object->sourceVertices[vertexIndex].z, &x, &y, &z);
                object->vertices[vertexIndex].x = x;
                object->vertices[vertexIndex].y = y;
                object->vertices[vertexIndex].z = z;
            }
            func_10023A10(object->vertices, object->verticesCopy,
                          object->vertexCount * sizeof(Game30E90Vertex));
        }
        func_1510F800(2);
        if ((object->unk_6F & 0x80) == 0x80 && (object->unk_4F & 0x60) != 0x20) {
            D_800D37E0 = index;
            func_150A44F0(1, &D_800D37E0, 1);
        }
    }
    for (index = 0; index < D_800DBEF0; index++) {
        object = (Game30E90Object *)(index * 0xA0 + D_800DBEF4);
        if (object->unk_6E == 1) {
            continue;
        }
        if ((object->unk_6F & 0x20) == 0x20) {
            func_1510E7A4((s32)&hit, 0, &height, 0, (s32)&flags, 0,
                          object->x, object->y, object->z, object->y,
                          index + 1, 0, -10000.0f, 20000.0f);
            object->hit = hit;
            object->height.value = height;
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

void func_150049A4(s8 *arg0, s32 arg1, s32 arg2) {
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
extern s32 D_800DBEF0;
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;

/* Semantic role: placed_object_reset_vertex_cache_slots.
 * Clear per-object cache-pointer/countdown slots without freeing payloads.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_15004A4C(void) {
    s32 objectIndex;
    s32 cacheSlotOffset;

    objectIndex = 0;
    cacheSlotOffset = 0;
    if (D_800DBEF0 > 0) {
        do {
            *(s32 *)(D_800DBEF8 + cacheSlotOffset) = 0;
            cacheSlotOffset += 4;
            *(u8 *)(D_800DBEFC + objectIndex) = 0;
            objectIndex += 1;
        } while (objectIndex < D_800DBEF0);
    }
}
extern u16 D_800BE2A0;
extern u16 D_800BE2A2;
extern u16 D_800BE2A4;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15004AAC(void *arg0, s32 arg1) {
    f32 sz;
    f32 sx;
    f32 sy;
    f32 x;
    f32 y;
    f32 z;
    f32 root;
    f32 new_var;
    s32 maxv = 0;
    s32 off;
    s32 len;
    s32 val;
    s16 *p;
    u16 new_var2;
    u16 cur;
    u16 count;

    count = *((u16 *)(((s8 *)arg0) + 0x16));
    new_var2 = count;
    if (0 < ((s32)new_var2)) {
        if ((arg0 && arg0) && arg0) {
        }
        off = 0;
        p = *((s16 **)(((s8 *)arg0) + 0x28));
        sz = *((f32 *)(((s8 *)arg0) + 0x34));
        z = ((f32)p[2]) * sz;
        sx = *((f32 *)(((s8 *)arg0) + 0x2C));
        x = ((f32)p[0]) * sx;
        sy = *((f32 *)(((s8 *)arg0) + 0x30));
        if (!arg0) {
        }
        len = ((s32)new_var2) * 0x10;
        do {
            off += 0x10;
            z = ((f32)p[2]) * sz;
            x = ((f32)p[0]) * sx;
            new_var = sy;
            y = ((f32)p[1]) * new_var;
            val = (s32)((z * z) + ((x * x) + (y * y)));
            if (maxv < val) {
                maxv = val;
            }
            p = p + 8;
        } while (off < len);
    }
    if (maxv != 0) {
        cur = *((u16 *)(((s8 *)arg0) + 0x50));
        root = sqrtf((f32)maxv);
        if ((*((u16 *)(((s8 *)arg0) + 0x50))) == 0) {
            val = (s32)root;
            *((u16 *)(((s8 *)arg0) + 0x50)) = (u16)val;
            *((u16 *)(((s8 *)arg0) + 0x52)) = (u16)val;
            D_800BE2A2 += 1;
            return;
        }
        val = (s32)root;
        if ((((s32)cur) < val) || (((s32)(*((u16 *)(((s8 *)arg0) + 0x52)))) < val)) {
            D_800BE2A0 += 1;
            return;
        }
        D_800BE2A4 += 1;
    }
}
extern s32 D_800DBEF0;
extern u8 D_800DBF00;

/* Semantic role: placed_object_choose_id.
 * Exhaustion returns 255 in ascending mode or the starting ID in descending
 * mode; uniqueness is not guaranteed. arg0 is reused as start/fallback.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 func_15004BF0(s32 arg0) {
    typedef struct { u8 before[0x72]; u8 objectId; u8 after[0x2D]; } Entry;
    s32 objectIndex;
    s32 candidateObjectId;

    if (arg0 == 0) {
        candidateObjectId = 1;
        for (objectIndex = (arg0 = D_800DBF00); objectIndex < D_800DBEF0; objectIndex++) {
            if (candidateObjectId == ((Entry *)D_800DBEF4)[objectIndex].objectId) {
                candidateObjectId++;
                objectIndex = arg0 - 1;
            }
            if (candidateObjectId >= 0x100) {
                candidateObjectId = 0xFF;
                break;
            }
        }
    } else {
        arg0 = 0xFF - D_800DBF00;
        candidateObjectId = arg0;
        for (objectIndex = 0; objectIndex < D_800DBEF0; objectIndex++) {
            if (candidateObjectId == ((Entry *)D_800DBEF4)[objectIndex].objectId) {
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
void func_15004CE0(s8 *arg0, s32 arg1) {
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
