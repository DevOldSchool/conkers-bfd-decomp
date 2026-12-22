#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_30E90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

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
    Gfx *commands;
    u8 unk_04[0x4];
    s32 unk_08;
    u8 unk_0C[0x4];
    s32 *materials;
    u8 unk_14[0x14];
    Vtx vertices[1];
} Game30E90Model;

typedef struct Game30E90Callback {
    void (*update)(PlacedObject *);
    void (*contact)(PlacedObject *, struct127 *);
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

extern PlacedObject *D_800DBEF4;
extern Game30E90Callback D_80088C90[];
extern Game30E90Type D_800A26C0[];
extern Game30E90ModelEntry *D_800B0E50;
void *func_10003C40(s32, s32, s32, s32);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1502B7F0(s32 *, s32, ...);
s32 func_1510CE60(s8 *, s32, s32, s32, s16 **);
void func_15004AAC(PlacedObject *, s32);
s32 func_15004BF0(s32);
void func_15004CE0(s8 *, s32);


void func_150039E0(s32 arg0, s32 arg1) {
    s32 index;
    s32 other;
    s32 type;
    s32 status;
    PlacedObject *object;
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
    D_800DBEF4 = func_10003C40(D_800DBEF0 * sizeof(PlacedObject), 1, 2, 0);
    if (D_800DBEF4 == NULL) {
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
        object = &D_800DBEF4[index];
        object->x = list[index].x;
        object->y = list[index].y;
        object->z = list[index].z;
        object->angleX = list[index].unk_06;
        object->angleY = list[index].unk_08;
        object->angleZ = list[index].unk_0A;
        object->scaleX = list[index].unk_20;
        object->scaleY = list[index].unk_24;
        object->scaleZ = list[index].unk_28;
        object->commands = (Gfx *)list[index].unk_0C;
        object->flags70 = list[index].unk_3C & 0xFFF7;
        object->fadeRange = 0;
        object->disabled = list[index].unk_34;
        object->settings.w = list[index].unk_18;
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
            object->update = D_80088C90[callbackId].update;
            object->contact = D_80088C90[list[index].callback.id].contact;
            object->unk_92 = D_80088C90[list[index].callback.id].unk_08;
            if (list[index].callback.id == 0x16) {
                special = 1;
            }
        } else {
            object->update = (void (*)(PlacedObject *))list[index].callback.id;
            object->contact = NULL;
        }
        object->material = list[index].unk_38;
        object->unk_7C.w = 0;
        object->unk_80.w = 0;
        object->unk_84.w = 0;
        object->sound = 0;
        object->unk_4E = 0;
        object->effectFlags = 0;
        object->state = 4;
        object->spinX = object->spinY = object->spinZ = 0;
        object->velocityX = object->velocityY = object->velocityZ = object->yOffset = 0.0f;
        object->alpha = 0xFF;
        object->viewAlpha[0] = object->viewAlpha[1] = object->viewAlpha[2] = object->viewAlpha[3] = 0xFF;
        object->index = index;
        object->unk_94 = NULL;
        object->unk_98 = 0;
        if (object->commands == NULL) {
            type = list[index].type;
            for (other = D_800DBF00; other < index; other++) {
                if (list[other].unk_0C != list[index].unk_0C || list[other].type != list[index].type ||
                    D_800DBEF4[other].commands == NULL) {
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
                object->sourceVertices = D_800DBEF4[match - 1].sourceVertices;
                object->commands = D_800DBEF4[match - 1].commands;
                object->unk_9C = D_800DBEF4[match - 1].unk_9C;
                object->vertexCount = D_800DBEF4[match - 1].vertexCount;
                object->materials = D_800DBEF4[match - 1].materials;
            } else {
                object->sourceVertices = model->vertices;
                object->commands = model->commands;
                object->unk_9C = model->unk_08;
                object->vertexCount = ((s32)object->commands - (s32)object->sourceVertices) >> 4;
                object->materials = model->materials;
            }
            if (index >= D_800DBF00) {
                object->unk_4C = D_800A26C0[type].unk_00;
                object->unk_4D = D_800A26C0[type].unk_01;
                object->width = D_800A26C0[type].unk_04;
                object->depth = D_800A26C0[type].unk_02;
                object->flags = D_800A26C0[type].unk_08;
                object->flags70 = D_800A26C0[type].unk_09 & ~8;
                object->effectFlags = D_800A26C0[type].unk_0A;
                if (flagged) {
                    object->flags70 |= 4;
                }
                object->range = D_800A26C0[type].unk_06;
                object->objectId = list[index].unk_33;
            } else {
                object->width = list[index].unk_2E;
                object->depth = list[index].unk_30;
                object->flags = list[index].unk_32;
                object->unk_4C = list[index].unk_2C;
                object->unk_4D = list[index].unk_2D;
                object->range = list[index].unk_40;
                id = list[index].unk_33;
                if (id != 0) {
                    object->objectId = id;
                } else {
                    object->objectId = func_15004BF0(1);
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
                    if (list[other].unk_0C == list[index].unk_0C && list[other].type == list[index].type &&
                        D_800DBEF4[other].commands != NULL) {
                        match = other + 1;
                        break;
                    }
                }
                if (match == 0) {
                    type = list[index].type;
                    sharedModel = D_800B0E50[type].model;
                    object->vertexCount = ((u32)sharedModel->commands - (u32)sharedModel->vertices) >> 4;
                    object->sourceVertices = sharedModel->vertices;
                    object->materials = sharedModel->materials;
                    object->unk_9C = sharedModel->unk_08;
                } else {
                    object->vertexCount = D_800DBEF4[match - 1].vertexCount;
                    object->sourceVertices = D_800DBEF4[match - 1].sourceVertices;
                    object->materials = D_800DBEF4[match - 1].materials;
                    object->unk_9C = D_800DBEF4[match - 1].unk_9C;
                }
                if ((s32)object->commands == 2) {
                    object->viewMask = 0;
                } else {
                    object->viewMask = 0x80;
                }
                if (match == 0) {
                    object->commands = sharedModel->commands;
                } else {
                    object->commands = D_800DBEF4[match - 1].commands;
                }
                object->effectFlags = list[index].unk_3E;
                object->model = NULL;
            }
            object->width = list[index].unk_2E;
            object->depth = list[index].unk_30;
            object->flags = list[index].unk_32;
            object->unk_4C = list[index].unk_2C;
            object->unk_4D = list[index].unk_2D;
            object->range = list[index].unk_40;
            id = list[index].unk_33;
            if (id != 0) {
                object->objectId = id;
            } else {
                object->objectId = func_15004BF0(1);
            }
        }
        func_15004AAC(object, (s32)&list[index]);
        if (object->update == NULL && !special) {
            object->viewMask |= 0x20;
        }
        if (match == 0) {
            func_1510CE60((s8 *)object->commands, 0, 1, 0x3F, NULL);
            func_15004CE0((s8 *)object->commands, (s32)model);
        }
    }
    for (index = 0; index < D_800DBEF0; index++) {
        object = &D_800DBEF4[index];
        if (object->sourceVertices == NULL) {
            continue;
        }
        if ((object->flags70 & 1) == 1) {
            object->vertices[0] = func_10003C40(object->vertexCount * sizeof(Vtx), 1, 2, 0);
            object->vertices[1] = func_10003C40(object->vertexCount * sizeof(Vtx), 1, 2, 0);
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
    D_800DBEE0 = func_10003C40(D_800DBEF0 * 0x40, 1, 2, 0);
    D_800DBEE4 = func_10003C40(D_800DBEF0 * 0x40, 1, 2, 0);
    D_800DBEF8 = func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    D_800DBEFC = func_10003C40(D_800DBEF0, 1, 0, 0);
    for (index = 0; index < 4; index++) {
        D_800DBED0[index] = func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    }
    D_800DBF94 = func_10003C40(D_800DBEF0 * 4, 1, 0, 0);
    for (index = 0; index < D_800DBEF0; index++) {
        D_800DBF94[index] = 0;
    }
    for (index = D_800DBF00; index < D_800DBEF0; index++) {
        if (D_800DBEF4[index].objectId == 0) {
            D_800DBEF4[index].objectId = func_15004BF0(0);
        }
    }
}
extern PlacedObject *D_800DBEF4;

void func_15004574(void) {
    if (D_800DBF88 != 0xFF) {
        D_800DBF8C = (s32)D_800DBEF4[D_800DBF88].commands;
        D_800DBF90 = (s32)D_800DBEF4[D_800DBF88].sourceVertices;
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
void func_15116058(PlacedObject *);
void func_15116110(PlacedObject *);

void func_150045C4(s32 arg0) {
    s32 index;
    PlacedObject *object;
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
        object = &D_800DBEF4[index];
        if (object->update == NULL ||
            object->update == func_15116058 ||
            object->update == func_15116110) {
            object->unk_4E = 3;
        }
        if (!(object->flags70 & 1)) {
            func_1511490C(matrix, object);
            func_150A7790(matrix, (s32)(*D_80089250[D_800BE9C0] + (index << 6)));
            other = D_800BE9C0 == 0;
            func_10023A10(*D_80089250[D_800BE9C0] + (index << 6),
                         *D_80089250[other] + (index << 6), 0x40);
        }
        if (object->update == (void (*)(PlacedObject *))func_151150B0) {
            object->update = NULL;
        }
        if ((object->flags70 & 1) == 1) {
            func_1511490C(matrix, object);
            for (vertexIndex = 0; vertexIndex < object->vertexCount; vertexIndex++) {
                func_150A7960(matrix, object->sourceVertices[vertexIndex].v.ob[0],
                              object->sourceVertices[vertexIndex].v.ob[1],
                              object->sourceVertices[vertexIndex].v.ob[2], &x, &y, &z);
                object->vertices[0][vertexIndex].v.ob[0] = x;
                object->vertices[0][vertexIndex].v.ob[1] = y;
                object->vertices[0][vertexIndex].v.ob[2] = z;
            }
            func_10023A10(object->vertices[0], object->vertices[1],
                          object->vertexCount * sizeof(Vtx));
        }
        func_1510F800(2);
        if ((object->viewMask & 0x80) == 0x80 && (object->flags & 0x60) != 0x20) {
            D_800D37E0[0] = index;
            func_150A44F0(1, D_800D37E0, 1);
        }
    }
    for (index = 0; index < D_800DBEF0; index++) {
        object = &D_800DBEF4[index];
        if (object->disabled == 1) {
            continue;
        }
        if ((object->viewMask & 0x20) == 0x20) {
            func_1510E7A4((s32)&hit, 0, &height, 0, (s32)&flags, 0,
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

/* Semantic role: placed_object_reset_vertex_cache_slots.
 * Clear per-object cache-pointer/countdown slots without freeing payloads.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_15004A4C(void) {
    s32 objectIndex;

    for (objectIndex = 0; objectIndex < D_800DBEF0; objectIndex++) {
        D_800DBEF8[objectIndex] = 0;
        D_800DBEFC[objectIndex] = 0;
    }
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15004AAC(PlacedObject *arg0, s32 arg1) {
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

    count = arg0->vertexCount;
    new_var2 = count;
    if (0 < ((s32)new_var2)) {
        if ((arg0 && arg0) && arg0) {
        }
        off = 0;
        p = (s16 *)arg0->sourceVertices;
        sz = arg0->scaleZ;
        z = ((f32)p[2]) * sz;
        sx = arg0->scaleX;
        x = ((f32)p[0]) * sx;
        sy = arg0->scaleY;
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
        cur = arg0->width;
        root = sqrtf((f32)maxv);
        if (arg0->width == 0) {
            val = (s32)root;
            arg0->width = (u16)val;
            arg0->depth = (u16)val;
            D_800BE2A2 += 1;
            return;
        }
        val = (s32)root;
        if ((((s32)cur) < val) || (((s32)arg0->depth) < val)) {
            D_800BE2A0 += 1;
            return;
        }
        D_800BE2A4 += 1;
    }
}

/* Semantic role: placed_object_choose_id.
 * Exhaustion returns 255 in ascending mode or the starting ID in descending
 * mode; uniqueness is not guaranteed. arg0 is reused as start/fallback.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 func_15004BF0(s32 arg0) {
    s32 objectIndex;
    s32 candidateObjectId;

    if (arg0 == 0) {
        candidateObjectId = 1;
        for (objectIndex = (arg0 = D_800DBF00); objectIndex < D_800DBEF0; objectIndex++) {
            if (candidateObjectId == D_800DBEF4[objectIndex].objectId) {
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
            if (candidateObjectId == D_800DBEF4[objectIndex].objectId) {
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
