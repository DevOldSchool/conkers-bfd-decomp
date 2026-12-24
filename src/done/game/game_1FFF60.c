#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FFF60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    s32 value;
} Game1FFF60DispatchDescriptor;

/* The resource id of the point set of each of 20 character models, which func_151D2AB0 loads from bank 9 by
 * the model number (the count is the highest number that reaches it, 19, and the space up to the next object:
 * game_1BC650 passes the model member of a fire record, 0 to 5 and 7 to 19 in the 19 records, and game_E2880 6),
 * and one effect kind, which func_151D343C copies to a local and passes as a list of length 1.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 D_800AB140[20] = {
    432, 434, 435, 436, 437, 438, 439, 440, 441, 442, 443, 444,
    446, 445, 448, 449, 450, 451, 452, 433,
};
const Game1FFF60DispatchDescriptor D_800AB168 = { 62 };

void *func_1502B5C8(u32 *, s32, ...);

void func_151D2AB0(s32 arg0) {
    u32 sp1C;

    if (++D_800E0950[arg0] < 2) {
        D_800E0990[arg0] = (s32)func_1502B5C8(&sp1C, 2, 9,
            *(u16 *)((u8 *)D_800AB140 + arg0 * 2));
        *(s16 *)((u8 *)D_800E0968 + arg0 * 2) = (s16)(sp1C >> 4);
    }
}
void func_100043B4(void *, s32);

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
void func_151D3308(ListedParticleEffect *);

void *func_151D2BA4(s32 arg0, void *arg1, s32 arg2, u8 arg3, s32 arg4) {
    ListedParticleEffect *temp_v0;
    ListedParticleEffect *sp24;

    temp_v0 = func_15167A68(0x3D, arg4, arg2 + 0x48, 1, arg3, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    func_10022EC0(&temp_v0->actor, (void *)arg0, 0x24);
    *(Vec3i *)&sp24->position = *(Vec3i *)arg1;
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

void func_15143134(const f32 *, f32 *, s32);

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

void func_151D2DCC(ListedParticleEffect *arg0) {
    ListedParticleEffect *obj = arg0;

    func_151D2DAC(obj);
    if ((s32)obj->effect != 0) {
        func_1516972C((void *)(s32)obj->effect);
    }
    func_15169804(obj);
}

void func_151D2E14(ListedParticleEffect *arg0) {
    ListedParticleEffect *obj = arg0;

    func_151D2DAC(obj);
    if ((s32)obj->effect != 0) {
        func_1516979C((void *)(s32)obj->effect);
    }
    func_15169824(obj);
}
void func_151D2E5C(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v0;
    s32 temp_v1;
    s32 owner_id;
    s32 message_id;

    if (arg2 == 0) {
        temp_v0 = (s32)((ListedParticleEffect *)arg0)->actor;
        temp_v1 = ((EffectEvent *)arg1)->subject.address;
        owner_id = ((ListedParticleEffect *)arg0)->actorKey;
        message_id = ((EffectEvent *)arg1)->unk_04.key;
        if ((temp_v0 == temp_v1) || (message_id == owner_id)) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        temp_v0 = ((EffectEvent *)arg1)->subject.address;
        if (temp_v0 == (s32)((ListedParticleEffect *)arg0)->actor) {
            ((ListedParticleEffect *)arg0)->actor = ((EffectEvent *)arg1)->unk_04.actor;
            ((ListedParticleEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_09;
            return;
        }
        if ((s32)((ListedParticleEffect *)arg0)->actor == ((EffectEvent *)arg1)->unk_04.address) {
            ((ListedParticleEffect *)arg0)->actor = (struct127 *)temp_v0;
            ((ListedParticleEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    }
}
void *func_151D2F00(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    ParticleListEffect *temp_v0;
    ParticleListEffect *sp24;

    temp_v0 = func_15167A68(0x3E, arg3, arg1 + 0x30, 1, arg2, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    func_10022EC0(&temp_v0->actor, arg0, 0x10);
    sp24->count = 0;
    sp24->head = 0;
    sp24->tail = 0;
    sp24->flags = (u8)(sp24->flags & 0xFFFD);
    return (void *)sp24;
}

void func_151D2F90(ParticleListEffect *arg0) {
    struct127 *actor;
    s32 flags;
    u8 previousMode;
    u8 currentMode;
    s8 callback;

    actor = arg0->actor;
    flags = arg0->flags;
    previousMode = flags & 2;
    if (actor->interaction_state == 0 || actor->id == 0xFF || actor->unique_id != arg0->actorKey) {
        func_1516972C(arg0);
        return;
    }
    if (actor->jointMatrices != 0 && (actor->hiddenViews & 0xF) != 0xF) {
        flags |= 2;
        arg0->flags = flags;
    } else {
        flags &= ~2;
        arg0->flags = flags;
    }
    if (arg0->flags & 1) {
        arg0->timer -= D_800BE9E4;
        if (arg0->timer < 0) {
            callback = arg0->expiredCallback;
            if (callback != -1) {
                D_8008FC58[callback](arg0);
            }
            func_1516972C(arg0);
            return;
        }
    }
    currentMode = arg0->flags & 2;
    if (previousMode != currentMode) {
        if (currentMode != 0) {
            D_8008FC50[arg0->shownCallback](arg0);
        } else {
            D_8008FC54[arg0->hiddenCallback](arg0);
        }
    }
    callback = arg0->updateCallback;
    if (callback != -1 && D_8008FC4C[callback](arg0) == 0) {
        func_1516972C(arg0);
    }
}

void func_151D3130(ParticleListEffect *arg0) {
    ListedParticleEffect *node;
    void (*fn)(s32);

    fn = D_8008FC5C[arg0->callbackSet];
    if (fn != 0) {
        fn((s32)arg0);
    }
    node = arg0->head;
    while (node != 0) {
        ListedParticleEffect *next = node->next;
        if (node->endCallback != -1) {
            D_8008FC48[node->endCallback](node, &node->position);
        }
        node->effect = 0;
        func_1516972C(node);
        node = next;
    }
    func_1514EDF0(arg0, arg0->actor);
}
void func_151D3130(ParticleListEffect *arg0);

void func_151D31F4(void *arg0) {
    func_151D3130(arg0);
    func_15169804(arg0);
}
void func_151D3220(void *arg0) {
    func_151D3130(arg0);
    func_15169824(arg0);
}
void func_151D33FC(struct ParticleListEffect *, struct EffectEvent *);

void func_151D324C(void *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);

    if (arg2 == 0) {
        void *self = arg0;

        func_151D33FC(self, arg1);
    } else if (arg2 == 0x2D) {
        if (((ParticleListEffect *)arg0)->actor == ((EffectEvent *)arg1)->subject.actor) {
            ((ParticleListEffect *)arg0)->actor = ((EffectEvent *)arg1)->unk_04.actor;
            ((ParticleListEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_09;
        } else if (((ParticleListEffect *)arg0)->actor == ((EffectEvent *)arg1)->unk_04.actor) {
            ((ParticleListEffect *)arg0)->actor = ((EffectEvent *)arg1)->subject.actor;
            ((ParticleListEffect *)arg0)->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    }
    callback = D_8008FC64[((ParticleListEffect *)arg0)->callbackSet];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
void func_151D3308(ListedParticleEffect *arg0) {
    ParticleListEffect *temp_v0;
    ListedParticleEffect *temp_v1;

    temp_v0 = arg0->list;
    if (temp_v0 != 0) {
        arg0->next = temp_v0->head;
        temp_v1 = temp_v0->head;
        if (temp_v1 != 0) {
            temp_v1->prev = arg0;
        } else {
            temp_v0->tail = arg0;
        }
        arg0->prev = 0;
        temp_v0->head = arg0;
        temp_v0->count = temp_v0->count + 1;
        arg0->list = temp_v0;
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

void func_151D33B8(ParticleListEffect *arg0) {
    if (arg0->count > 0) {
        do {
            func_1516972C(arg0->head);
        } while (arg0->count > 0);
    }
}

void func_151D33FC(ParticleListEffect *arg0, EffectEvent *arg1) {
    s32 temp_v0;
    s32 temp_v1;
    u8 temp_a2;
    u8 temp_a3;

    temp_v0 = (s32)arg0->actor;
    temp_v1 = arg1->subject.address;
    temp_a2 = arg0->actorKey;
    temp_a3 = arg1->unk_04.key;
    if ((temp_v0 == temp_v1) || (temp_a2 == temp_a3)) {
        func_1516972C(arg0);
    }
}
extern void func_15169260(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);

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
void func_151D33B8(ParticleListEffect *);
void func_1518F858(void *);
void func_151904BC(void *);
void func_15190550(void *, void *, u8);

s32 (*D_8008FC40[])(void *, void *) = { func_1518FC04, func_1518FC44 };
void (*D_8008FC48[])(void *, void *) = { (void (*)(void *, void *))func_1518FC84 };
s32 (*D_8008FC4C[])(void *) = { func_1518F7C4 };
void (*D_8008FC50[])(void *) = { func_1518F89C };
void (*D_8008FC54[])(void *) = { (void ( *)(void*))func_151D33B8 };
void (*D_8008FC58[])(void *) = { func_1518F858 };
void (*D_8008FC5C[])(s32) = { NULL, (void (*)(s32))func_151904BC };
void (*D_8008FC64[])(void *, void *, u8) = { NULL, func_15190550 };
