#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1FFF60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void *func_1502B5C8(u32 *, s32, ...);
extern u8 D_800E0950[];
extern s32 D_800E0990[];
extern u16 D_800AB140[];
extern s16 D_800E0968[];

void func_151D2AB0(s32 arg0) {
    u32 sp1C;

    if (++D_800E0950[arg0] < 2) {
        D_800E0990[arg0] = (s32)func_1502B5C8(&sp1C, 2, 9,
            *(u16 *)((u8 *)D_800AB140 + arg0 * 2));
        *(s16 *)((u8 *)D_800E0968 + arg0 * 2) = (s16)(sp1C >> 4);
    }
}
void func_100043B4(void *, s32);
extern u8 D_800E0950[];
extern s32 D_800E0990[];

void func_151D2B4C(s32 arg0) {
    u8 *refcount;

    refcount = &D_800E0950[arg0];
    if (*refcount != 0) {
        if (--*refcount == 0) {
            func_100043B4((void *)D_800E0990[arg0], 4);
        }
    }
}
void *func_10022EC0(void *, const void *, u32);
void func_151D3308(void *);

typedef struct Func151D2BA4TempV0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x4];
} Func151D2BA4TempV0;

typedef struct Func151D2BA4Sp24 {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ Vec3i unk_34;
} Func151D2BA4Sp24;

void *func_151D2BA4(s32 arg0, void *arg1, s32 arg2, u8 arg3, s32 arg4) {
    void *temp_v0;
    void *sp24;

    temp_v0 = func_15167A68(0x3D, arg4, arg2 + 0x48, 1, arg3, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    func_10022EC0(((Func151D2BA4TempV0 *)temp_v0)->unk_10, (void *)arg0, 0x24);
    ((Func151D2BA4Sp24 *)sp24)->unk_34 = *(Vec3i *)arg1;
    func_151D3308(sp24);
    return sp24;
}
typedef struct Game1FFF60MotionSource {
    s32 valid;
    u8 id;
    u8 pad5[0x36];
    u8 owner;
    u8 pad3C[0x38];
    u8 flags;
    u8 pad75[0x15F];
    u8 *frames;
} Game1FFF60MotionSource;

typedef struct Game1FFF60Motion {
    u8 pad0[0x10];
    Game1FFF60MotionSource *source;
    u8 owner;
    u8 pad15[3];
    f32 position[3];
    u8 frame;
    u8 pad25;
    s16 timer;
    u8 flags;
    s8 update_callback;
    s8 end_callback;
    u8 pad2B;
    s32 state;
    u8 pad30[4];
    Vec3i result;
} Game1FFF60Motion;

void func_15143134(f32 *, f32 *, s32);
extern s32 D_800BE9E4;
extern s32 (*D_8008FC40[])(void *, void *);
extern void (*D_8008FC48[])(void *, void *);

void func_151D2C40(Game1FFF60Motion *arg0) {
    s32 frame;
    Vec3i position;
    Game1FFF60MotionSource *source;

    source = arg0->source;
    if ((source->valid == 0) || (source->id == 0xFF) || (source->owner != arg0->owner) ||
        (source->frames == 0) || ((source->flags & 0xF) == 0xF)) {
        func_1516972C(arg0);
        return;
    }
    frame = (s32)(source->frames + (arg0->frame << 6));
    func_15143134(arg0->position, (f32 *)&position, frame);
    if (arg0->flags & 1) {
        arg0->timer = (s16)(arg0->timer - D_800BE9E4);
        if (arg0->timer < 0) {
            if (arg0->end_callback != -1) {
                D_8008FC48[arg0->end_callback](arg0, &position);
            }
            arg0->state = 0;
            func_1516972C(arg0);
            return;
        }
    }
    if ((arg0->update_callback != -1) && (D_8008FC40[arg0->update_callback](arg0, &position) == 0)) {
        func_1516972C(arg0);
        return;
    }
    arg0->result = position;
}
void func_151D3354();

void func_151D2DAC(void *arg0) {
    func_151D3354(arg0);
}

typedef struct Func151D2DCCObj {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} Func151D2DCCObj;

void func_151D2DCC(void *arg0) {
    u8 *obj = arg0;

    func_151D2DAC(obj);
    if (((Func151D2DCCObj *)obj)->unk_2C != 0) {
        func_1516972C((void *)((Func151D2DCCObj *)obj)->unk_2C);
    }
    func_15169804(obj);
}

typedef struct Func151D2E14Obj {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} Func151D2E14Obj;

void func_151D2E14(void *arg0) {
    u8 *obj = arg0;

    func_151D2DAC(obj);
    if (((Func151D2E14Obj *)obj)->unk_2C != 0) {
        func_1516979C((void *)((Func151D2E14Obj *)obj)->unk_2C);
    }
    func_15169824(obj);
}
void func_151D2E5C(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    s32 owner_id;
    s32 message_id;

    if (arg2 == 0) {
        temp_v0 = *(s32 *)((u8 *)arg0 + 0x10);
        temp_v1 = *(s32 *)arg1;
        owner_id = *(u8 *)((u8 *)arg0 + 0x14);
        message_id = *(u8 *)((u8 *)arg1 + 4);
        if ((temp_v0 == temp_v1) || (message_id == owner_id)) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        temp_v0 = *(s32 *)arg1;
        if (temp_v0 == *(s32 *)((u8 *)arg0 + 0x10)) {
            *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)arg0 + 0x14) = *(u8 *)((u8 *)arg1 + 9);
            return;
        }
        if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)arg0 + 0x10)) {
            *(s32 *)((u8 *)arg0 + 0x10) = temp_v0;
            *(u8 *)((u8 *)arg0 + 0x14) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
}
typedef struct Func151D2F00TempV0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x4];
} Func151D2F00TempV0;

typedef struct Func151D2F00Sp24 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[0x7];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22[0x2];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
} Func151D2F00Sp24;

void *func_151D2F00(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void *temp_v0;
    void *sp24;

    temp_v0 = func_15167A68(0x3E, arg3, arg1 + 0x30, 1, arg2, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    func_10022EC0(((Func151D2F00TempV0 *)temp_v0)->unk_10, arg0, 0x10);
    ((Func151D2F00Sp24 *)sp24)->unk_20 = 0;
    ((Func151D2F00Sp24 *)sp24)->unk_24 = 0;
    ((Func151D2F00Sp24 *)sp24)->unk_28 = 0;
    ((Func151D2F00Sp24 *)sp24)->unk_18 = (u8)(((Func151D2F00Sp24 *)sp24)->unk_18 & 0xFFFD);
    return (void *)sp24;
}
extern s32 (*D_8008FC4C[])(void *);
extern void (*D_8008FC50[])(void *);
extern void (*D_8008FC54[])(void *);
extern void (*D_8008FC58[])(void *);
extern s32 D_800BE9E4;

typedef struct Func151D2F90Actor {
    /* 0x000 */ u8 unk_00[0x1D4];
    /* 0x1D4 */ s32 unk_1D4;
} Func151D2F90Actor;

typedef struct Func151D2F90Arg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 unk_14[0x2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x1];
    /* 0x19 */ s8 unk_19;
    /* 0x1A */ s8 unk_1A;
    /* 0x1B */ s8 unk_1B;
    /* 0x1C */ s8 unk_1C;
} Func151D2F90Arg0;

void func_151D2F90(u8 *arg0) {
    u8 *actor;
    s32 flags;
    u8 previousMode;
    u8 currentMode;
    s8 callback;

    actor = ((Func151D2F90Arg0 *)arg0)->unk_10;
    flags = arg0[0x18];
    previousMode = flags & 2;
    if (*(s32 *)actor == 0 || actor[4] == 0xFF || arg0[0x14] != actor[0x3B]) {
        func_1516972C(arg0);
        return;
    }
    if (((Func151D2F90Actor *)actor)->unk_1D4 != 0 && (actor[0x74] & 0xF) != 0xF) {
        flags |= 2;
        arg0[0x18] = flags;
    } else {
        flags &= ~2;
        arg0[0x18] = flags;
    }
    if (arg0[0x18] & 1) {
        ((Func151D2F90Arg0 *)arg0)->unk_16 -= D_800BE9E4;
        if (((Func151D2F90Arg0 *)arg0)->unk_16 < 0) {
            callback = ((Func151D2F90Arg0 *)arg0)->unk_1C;
            if (callback != -1) {
                D_8008FC58[callback](arg0);
            }
            func_1516972C(arg0);
            return;
        }
    }
    currentMode = arg0[0x18] & 2;
    if (previousMode != currentMode) {
        if (currentMode != 0) {
            D_8008FC50[((Func151D2F90Arg0 *)arg0)->unk_1A](arg0);
        } else {
            D_8008FC54[((Func151D2F90Arg0 *)arg0)->unk_1B](arg0);
        }
    }
    callback = ((Func151D2F90Arg0 *)arg0)->unk_19;
    if (callback != -1 && D_8008FC4C[callback](arg0) == 0) {
        func_1516972C(arg0);
    }
}
extern void (*D_8008FC48[])(void *, void *);
extern void (*D_8008FC5C[])(s32);

typedef struct Func151D3130Arg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 unk_14[0x9];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[0x6];
    /* 0x24 */ u8 *unk_24;
} Func151D3130Arg0;

typedef struct Func151D3130Node {
    /* 0x00 */ u8 unk_00[0x2A];
    /* 0x2A */ s8 unk_2A;
    /* 0x2B */ u8 unk_2B[0x1];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ u8 *unk_40;
} Func151D3130Node;

void func_151D3130(u8 *arg0) {
    u8 *node;
    void (*fn)(s32);

    fn = D_8008FC5C[((Func151D3130Arg0 *)arg0)->unk_1D];
    if (fn != 0) {
        fn((s32)arg0);
    }
    node = ((Func151D3130Arg0 *)arg0)->unk_24;
    while (node != 0) {
        u8 *next = ((Func151D3130Node *)node)->unk_40;
        if (((Func151D3130Node *)node)->unk_2A != -1) {
            D_8008FC48[((Func151D3130Node *)node)->unk_2A](node, node + 0x34);
        }
        ((Func151D3130Node *)node)->unk_2C = 0;
        func_1516972C(node);
        node = next;
    }
    func_1514EDF0(arg0, ((Func151D3130Arg0 *)arg0)->unk_10);
}
void func_151D3130(u8 *arg0);

void func_151D31F4(void *arg0) {
    func_151D3130(arg0);
    func_15169804(arg0);
}
void func_151D3220(void *arg0) {
    func_151D3130(arg0);
    func_15169824(arg0);
}
extern void (*D_8008FC64[])(void *, void *, u8);
void func_151D33FC(void *, void *);

void func_151D324C(void *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);

    if (arg2 == 0) {
        void *self = arg0;

        func_151D33FC(self, arg1);
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)((u8 *)arg0 + 0x10)) {
            *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)arg0 + 0x14) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)arg0 + 0x10)) {
            *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)arg1;
            *(u8 *)((u8 *)arg0 + 0x14) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
    callback = D_8008FC64[*(u8 *)((u8 *)arg0 + 0x1D)];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
typedef struct Func151D3308Arg0 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ u8 unk_34[0xC];
    /* 0x40 */ void *unk_40;
    /* 0x44 */ s32 unk_44;
} Func151D3308Arg0;

typedef struct Func151D3308TempV0 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22[0x2];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ void *unk_28;
} Func151D3308TempV0;

typedef struct Func151D3308TempV1 {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ void *unk_44;
} Func151D3308TempV1;

void func_151D3308(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = ((Func151D3308Arg0 *)arg0)->unk_30;
    if (temp_v0 != 0) {
        ((Func151D3308Arg0 *)arg0)->unk_40 = (void *) ((Func151D3308TempV0 *)temp_v0)->unk_24;
        temp_v1 = ((Func151D3308TempV0 *)temp_v0)->unk_24;
        if (temp_v1 != 0) {
            ((Func151D3308TempV1 *)temp_v1)->unk_44 = arg0;
        } else {
            ((Func151D3308TempV0 *)temp_v0)->unk_28 = arg0;
        }
        ((Func151D3308Arg0 *)arg0)->unk_44 = 0;
        ((Func151D3308TempV0 *)temp_v0)->unk_24 = arg0;
        ((Func151D3308TempV0 *)temp_v0)->unk_20 = (s16) (((Func151D3308TempV0 *)temp_v0)->unk_20 + 1);
        ((Func151D3308Arg0 *)arg0)->unk_30 = temp_v0;
    }
}
typedef struct Game1FFF60Node Game1FFF60Node;

typedef struct {
    u8 pad_0[0x20];
    s16 count;
    u8 pad_22[2];
    Game1FFF60Node *head;
    Game1FFF60Node *tail;
} Game1FFF60List;

struct Game1FFF60Node {
    u8 pad_0[0x30];
    Game1FFF60List *list;
    u8 pad_34[0xC];
    Game1FFF60Node *next;
    Game1FFF60Node *prev;
};

void func_151D3354(Game1FFF60Node *arg0) {
    Game1FFF60List *list;

    if (arg0->list != NULL) {
        list = arg0->list;
        if (arg0->prev != NULL) {
            arg0->prev->next = arg0->next;
        } else {
            list->head = arg0->next;
        }
        if (arg0->next != NULL) {
            arg0->next->prev = arg0->prev;
        } else {
            list->tail = arg0->prev;
        }
        list->count--;
    }
}

typedef struct Func151D33B8Arg0 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22[0x2];
    /* 0x24 */ void *unk_24;
} Func151D33B8Arg0;

void func_151D33B8(void *arg0) {
    if (((Func151D33B8Arg0 *)arg0)->unk_20 > 0) {
        do {
            func_1516972C(((Func151D33B8Arg0 *)arg0)->unk_24);
        } while (((Func151D33B8Arg0 *)arg0)->unk_20 > 0);
    }
}

typedef struct Func151D33FCArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14;
} Func151D33FCArg0;

typedef struct Func151D33FCArg1 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
} Func151D33FCArg1;

void func_151D33FC(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 temp_v1;
    u8 temp_a2;
    u8 temp_a3;

    temp_v0 = ((Func151D33FCArg0 *)arg0)->unk_10;
    temp_v1 = ((Func151D33FCArg1 *)arg1)->unk_00;
    temp_a2 = ((Func151D33FCArg0 *)arg0)->unk_14;
    temp_a3 = ((Func151D33FCArg1 *)arg1)->unk_04;
    if ((temp_v0 == temp_v1) || (temp_a2 == temp_a3)) {
        func_1516972C(arg0);
    }
}
extern void func_15169260(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} Game1FFF60DispatchDescriptor;
extern Game1FFF60DispatchDescriptor D_800AB168;

void func_151D343C(s32 arg0, u8 arg1) {
    Game1FFF60DispatchDescriptor sp1C;

    sp1C = D_800AB168;
    func_15169260(&sp1C.value, 1, arg0, arg1);
}

/*
 * This unit's complete .data section, 0x8008FC40-0x8008FC6C plus end-of-object padding to 0x8008FC70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 func_1518FC04(void *, void *);
s32 func_1518FC44(void *, void *);
void func_1518FC84(u8 *, f32 *);
s32 func_1518F7C4(void *);
void func_1518F89C(void *);
void func_151D33B8(void *);
void func_1518F858(void *);
void func_151904BC(void *);
void func_15190550(void *, void *, u8);

s32 (*D_8008FC40[])(void *, void *) = { func_1518FC04, func_1518FC44 };
void (*D_8008FC48[])(void *, void *) = { (void (*)(void *, void *))func_1518FC84 };
s32 (*D_8008FC4C[])(void *) = { func_1518F7C4 };
void (*D_8008FC50[])(void *) = { func_1518F89C };
void (*D_8008FC54[])(void *) = { func_151D33B8 };
void (*D_8008FC58[])(void *) = { func_1518F858 };
void (*D_8008FC5C[])(s32) = { NULL, (void (*)(s32))func_151904BC };
void (*D_8008FC64[])(void *, void *, u8) = { NULL, func_15190550 };
