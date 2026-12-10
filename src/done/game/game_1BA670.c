#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BA670.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

typedef struct Game1BA670Matrix {
    f32 m[4][4];
} Game1BA670Matrix;

typedef struct Game1BA670Owner {
    s32 active;
    u8 unk_04[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 group;
    u8 unk_3C[0x38];
    u8 flags74;
    u8 unk_75[0xF];
    u16 unk_84;
    u8 unk_86[0x142];
    u8 unk_1C8;
    u8 unk_1C9;
    u8 flag1CA;
    u8 unk_1CB[9];
    Game1BA670Matrix *bones;
} Game1BA670Owner;

typedef struct Game1BA670Node {
    u8 pad0[8];
    struct Game1BA670Node *next;
    u8 padC[0xC];
    Game1BA670Owner *owner;
    u8 group;
} Game1BA670Node;

typedef struct Game1BA670Spawn {
    Game1BA670Owner *owner;
    u8 group;
    s16 duration;
    u8 enabled;
    s8 direction;
    u8 mode;
} Game1BA670Spawn;

extern Game1BA670Node *D_800DCE50[][104];
extern s8 D_800DD190;
extern Game1BA670Node *D_800DD198[];
void *func_1518E3C4(void **arg0, u8 arg1);

void *func_1518D1C0(Game1BA670Owner *arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, s32 arg5, void *arg6) {
    Game1BA670Spawn spawn;
    s32 row;

    if (arg0 == NULL) {
        return NULL;
    }
    if (arg3) {
        for (row = 0; row < 2; row++) {
            Game1BA670Node *node = D_800DCE50[row][0x21];
            D_800DD190++;
            while (node != NULL) {
                D_800DD198[D_800DD190] = node->next;
                if (node->owner == arg0 || node->group == arg0->group) {
                    func_1516972C(node);
                }
                node = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        }
    }
    spawn.owner = arg0;
    spawn.group = arg0->group;
    switch (arg1) {
    case 10:
        spawn.duration = 0x4B;
        spawn.enabled = arg0->flag1CA ? 1 : 0;
        spawn.direction = 1;
        spawn.mode = 7;
        return func_1518E3C4((void **)&spawn, arg4);
    case 11:
        spawn.duration = 0x4B;
        spawn.enabled = arg0->flag1CA ? 1 : 0;
        spawn.direction = 0;
        spawn.mode = 1;
        return func_1518E3C4((void **)&spawn, arg4);
    case 12:
        spawn.duration = 0x4B;
        spawn.enabled = arg0->flag1CA ? 1 : 0;
        spawn.direction = 1;
        spawn.mode = 7;
        return func_1518E3C4((void **)&spawn, arg4);
    case 1:
        spawn.duration = 0x1F4;
        spawn.enabled = 1;
        spawn.direction = 0;
        spawn.mode = 1;
        return func_1518E3C4((void **)&spawn, arg4);
    case 2:
        spawn.duration = 0xBB8;
        spawn.enabled = 1;
        spawn.direction = 1;
        spawn.mode = 7;
        return func_1518E3C4((void **)&spawn, arg4);
    case 3:
        spawn.duration = 0xC8;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 8;
        return func_1518E3C4((void **)&spawn, arg4);
    case 4:
        spawn.duration = 0xC8;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 9;
        return func_1518E3C4((void **)&spawn, arg4);
    case 5:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 2;
        return func_1518E3C4((void **)&spawn, arg4);
    case 6:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 3;
        return func_1518E3C4((void **)&spawn, arg4);
    case 7:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 4;
        return func_1518E3C4((void **)&spawn, arg4);
    case 8:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 5;
        return func_1518E3C4((void **)&spawn, arg4);
    case 9:
        spawn.duration = 0xBB8;
        spawn.enabled = 0;
        spawn.direction = -1;
        spawn.mode = 6;
        return func_1518E3C4((void **)&spawn, arg4);
    case 13:
        spawn.duration = arg2;
        spawn.enabled = (arg2 == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 10;
        return func_1518E3C4((void **)&spawn, arg4);
    case 14:
        spawn.duration = arg2;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 11;
        return func_1518E3C4((void **)&spawn, arg4);
    case 15:
        spawn.duration = arg2;
        spawn.enabled = (arg2 == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 12;
        return func_1518E3C4((void **)&spawn, arg4);
    case 16:
        spawn.duration = arg2;
        spawn.enabled = (arg2 == 999) ? 0 : 1;
        spawn.direction = -1;
        spawn.mode = 13;
        return func_1518E3C4((void **)&spawn, arg4);
    case 17:
        spawn.duration = 0x12C;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 14;
        return func_1518E3C4((void **)&spawn, arg4);
    case 18:
        spawn.duration = arg2;
        spawn.enabled = 1;
        spawn.direction = -1;
        spawn.mode = 15;
        return func_1518E3C4((void **)&spawn, arg4);
    }
    return NULL;
}
typedef struct Game1BA670Def {
    f32 maxA;
    f32 minA;
    f32 maxB;
    f32 minB;
    f32 alternateB;
    f32 maxC;
    f32 minC;
    Vec3f unk_1C;
    s16 unk_28;
    s16 unk_2A;
    f32 unk_2C;
    f32 unk_30;
    s16 lifeMin;
    s16 lifeRange;
    u8 kind;
    u8 subKind;
    u8 layer;
    u8 color[4];
    u8 spawner;
} Game1BA670Def;

typedef struct Game1BA670Motion {
    f32 maxA;
    f32 minA;
    f32 targetA;
    f32 maxB;
    f32 minB;
    f32 alternateB;
    f32 targetB;
    s16 timerA;
    s16 timerB;
    f32 maxC;
    f32 minC;
    u8 unk_28[4];
    s16 timerC;
    u8 unk_2E[2];
    Vec3f velocity;
    Vec3f unk_3C;
    s16 unk_48;
    s16 unk_4A;
    f32 unk_4C;
    f32 unk_50;
    Game1BA670Def *def;
} Game1BA670Motion;

typedef struct Game1BA670Effect {
    u8 unk_0[0x1C];
    s16 unk_1C;
    u8 unk_1E[0x16];
    Vec3f position;
    Vec3f previous;
    u8 unk_4C[0xC];
    s32 flags;
    u8 unk_5C[0xB4];
    Game1BA670Motion motion;
} Game1BA670Effect;

typedef struct Game1BA670Packet {
    s8 kind;
    u8 unk_1;
    s16 flags;
    s16 life;
    u8 unk_6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 range[2];
    Vec3f position;
    Vec3f direction;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 unk_46[2];
    s32 region;
    u8 unk_4C[0xC];
} Game1BA670Packet;

typedef struct Game1BA670Point {
    Vec3f offset;
    s16 bone;
    u8 unk_E[2];
} Game1BA670Point;

typedef struct Game1BA670Emitter {
    Game1BA670Def *def;
    s32 count;
    Game1BA670Point *points;
    f32 rate;
    s32 max;
    s16 lifeMin;
    s16 lifeRange;
    u8 shape;
    u8 mode;
    u8 unk_1A[2];
    f32 radius;
    f32 height;
    f32 offsetY;
    Vec3f local;
    u8 bone;
} Game1BA670Emitter;

typedef struct Game1BA670Group {
    s16 count;
    u8 unk_2[2];
    u8 *ids;
} Game1BA670Group;
/*
 * A 12-byte record in another unit's .data: the code reads +0, +4 and +8.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef struct Game1BA670Record {
    Game1BA670Emitter **unk_0;
    s16 unk_4;
    s16 unk_6;
    Game1BA670Group *unk_8;
} Game1BA670Record;

typedef struct Game1BA670Slot {
    Game1BA670Effect *effect;
    s32 timer;
    Vec3f offset;
    struct Game1BA670Slot *next;
} Game1BA670Slot;

typedef struct Game1BA670Link {
    u8 unk_0[0x18];
    f32 *unk_18;
} Game1BA670Link;

typedef struct Game1BA670State {
    u8 unk_0[0x10];
    s32 flags;
    u8 unk_14[4];
    Game1BA670Owner *owner;
    u8 group;
    u8 unk_1D;
    s16 timer;
    u8 timerFlags;
    s8 callback;
    u8 table;
    u8 unk_23;
    f32 field_24;
    s32 field_28;
    u8 mode;
    u8 emitterMode;
    u8 unk_2E[2];
    Game1BA670Link *link;
    f32 scale;
    Vec3f position;
    u8 unk_44[4];
    Game1BA670Slot slots[100];
} Game1BA670State;

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
void func_15143134(f32 *, f32 *, s32);
f32 func_150ADA68(void);
void *func_10022EC0(void *, const void *, u32);
extern s32 D_80082FA4;
typedef void (*Game1BA670Callback)(s8 *, u8 *, s8 *, s8 *, s8 *, u8 *, s16 *);
typedef s32 (*Game1BA670StateCallback)(struct Game1BB950State *);
extern Game1BA670Record *D_8008D5E0[];
extern Game1BA670Callback D_8008D620[];
extern Game1BA670StateCallback D_8008D628[];
extern f32 D_800A7B5C;
extern f32 D_800BE9A8;
extern s32 D_800BE9E4;
void func_1518D6E0(void *arg0) {
    Game1BA670State *state = arg0;
    s8 kill;

    kill = 0;
    if (!(state->flags & 1)) {
        if (state->field_28 != 0) {
            func_1518E308(state);
            state->mode = 1;
        }
        return;
    }
    if (state->owner != NULL && state->owner->active != 0 && state->owner->group == state->group) {
        u8 mode;
        s32 count;
        Game1BA670Record *table;
        Game1BA670Emitter **row;
        Game1BA670Emitter *emitter;
        s32 found;
        u8 reset;
        s16 i;
        Game1BA670Slot *slot;
        Game1BA670Slot *prev;
        Game1BA670Slot *first;
        s32 index;
        s32 free;
        u8 isFree;

        if (state->link != NULL) {
            state->scale = *state->link->unk_18 * D_800A7B5C;
        }
        if (state->timerFlags & 1) {
            state->timer -= D_800BE9E4;
            if (state->timer < 0) {
                if (state->callback != -1) {
                    kill = D_8008D628[state->callback]((struct Game1BB950State *)state);
                } else {
                    kill = 1;
                }
            }
        }
        prev = NULL;
        if (state->owner->flags74 & (1 << D_80082FA4)) {
            if (!(state->mode & 1)) {
                func_1518E308(state);
                state->mode |= 1;
            }
        } else {
            reset = 0;
            free = 0;
            first = NULL;
            table = D_8008D5E0[state->table];
            if (state->owner->bones != NULL && (state->owner->flags74 & 0xF) != 0xF) {
                mode = 4;
                count = table->unk_4;
                row = table->unk_0 + state->owner->unk_1C8 * (count + 2);
                emitter = row[count];
                i = 0;
                found = 0;
                while (!found && i < table->unk_4) {
                    s16 j;

                    for (j = 0; !found && j < table->unk_8[i].count; j++) {
                        if (state->owner->unk_84 == table->unk_8[i].ids[j]) {
                            found = 1;
                            emitter = row[i];
                        }
                    }
                    i++;
                }
            } else {
                emitter = (table->unk_0 + state->owner->unk_1C8 * (table->unk_4 + 2))[table->unk_4 + 1];
                mode = 2;
            }
            if (!(state->mode & 8) && (state->mode != mode || emitter->mode != state->emitterMode)) {
                func_1518E308(state);
                reset = 1;
                state->field_24 = emitter->max;
            }
            if (mode == 2) {
                state->position.x = state->owner->position.x;
                state->position.y = state->owner->position.y + emitter->offsetY;
                state->position.z = state->owner->position.z;
            } else if (emitter->mode == 2) {
                func_150A7960(&state->owner->bones[emitter->bone], emitter->local.x, emitter->local.y,
                              emitter->local.z, &state->position.x, &state->position.y, &state->position.z);
            }
            slot = state->slots;
            for (index = 0; index < emitter->count; index++, slot++) {
                isFree = 1;
                if (slot->effect) {
                    slot->effect->previous = slot->effect->position;
                    if (emitter->mode == 2 || mode == 2) {
                        slot->effect->position.x = state->position.x + slot->offset.x;
                        slot->effect->position.y = state->position.y + slot->offset.y;
                        slot->effect->position.z = state->position.z + slot->offset.z;
                    } else {
                        func_15143134(&emitter->points[index].offset.x,
                                      &slot->effect->position.x,
                                      (s32)&state->owner->bones[emitter->points[index].bone]);
                    }
                    slot->timer -= D_800BE9E4;
                    if (slot->timer < 0) {
                        Game1BA670Motion *active = &slot->effect->motion;

                        active->velocity.x = (slot->effect->position.x -
                                              slot->effect->previous.x) * D_800BE9A8;
                        if (active->velocity.x > 10.0f) {
                            active->velocity.x = 10.0f;
                        } else if (active->velocity.x < -10.0f) {
                            active->velocity.x = -10.0f;
                        }
                        active->velocity.z = (slot->effect->position.z -
                                              slot->effect->previous.z) * D_800BE9A8;
                        if (active->velocity.z > 10.0f) {
                            active->velocity.z = 10.0f;
                        } else if (active->velocity.z < -10.0f) {
                            active->velocity.z = -10.0f;
                        }
                        active->velocity.y = 0.0f;
                        func_1513F680(slot->effect, active->def->color[0], active->def->color[1],
                                      active->def->color[2], active->def->color[3]);
                        slot->effect->unk_1C =
                            func_150ADA20() % (active->def->lifeRange + 1) + active->def->lifeMin;
                        slot->effect->flags |= 1;
                        slot->effect = NULL;
                        state->field_28--;
                    } else {
                        isFree = 0;
                    }
                }
                if (isFree) {
                    free++;
                    if (first == NULL) {
                        first = slot;
                    }
                    slot->next = prev;
                    prev = slot;
                }
            }
            if (free != 0) {
                state->field_24 += emitter->rate;
                if (state->field_24 > 1.0f) {
                    Game1BA670Packet packet;
                    Game1BA670Motion motion;
                    Game1BA670Def *def;
                    u8 ok;
                    u8 layer;

                    def = emitter->def;
                    ok = 1;
                    first->next = prev;
                    packet.field8 = 0;
                    motion.maxC = def->maxC;
                    motion.minC = def->minC;
                    motion.timerC = 0;
                    packet.fieldC = (def->maxC + def->minC) * 0.5f;
                    motion.unk_3C.x = def->unk_1C.x;
                    motion.unk_3C.y = def->unk_1C.y;
                    motion.unk_3C.z = def->unk_1C.z;
                    motion.unk_4C = def->unk_2C;
                    motion.unk_50 = def->unk_30;
                    motion.unk_48 = def->unk_28;
                    motion.unk_4A = def->unk_2A;
                    motion.maxA = def->maxA * state->scale;
                    motion.minA = def->minA * state->scale;
                    motion.timerA = 0;
                    motion.targetA = packet.range[0] = reset ? (motion.maxA + motion.minA) * 0.5f : 0.0f;
                    motion.maxB = def->maxB * state->scale;
                    motion.minB = def->minB * state->scale;
                    motion.alternateB = def->alternateB * state->scale;
                    motion.timerB = 0;
                    motion.targetB = packet.range[1] = reset ? (motion.maxB + motion.minB) * 0.5f : 0.0f;
                    motion.def = def;
                    packet.scale.x = 1.0f;
                    packet.scale.y = 0.0f;
                    packet.scale.z = 1.0f;
                    packet.mode = 0x40000000;
                    packet.field44 = 0xFF;
                    packet.field45 = 0xFF;
                    while (ok && free != 0 && !(state->field_24 < 1.0f) && state->field_28 < emitter->max) {
                        u32 skip = func_150ADA20() % (free + 1);

                        while (skip--) {
                            first = prev;
                            prev = prev->next;
                        }
                        D_8008D620[def->spawner](&packet.kind, &layer, (s8 *)&packet.color[0], (s8 *)&packet.color[1],
                                                 (s8 *)&packet.color[2], &packet.color[3], &packet.flags);
                        prev->effect = func_1513D524(&packet, def->kind, def->subKind, 0, def->layer, layer,
                                                     0x58, 0xFF, 0);
                        if (prev->effect != NULL) {
                            func_10022EC0(&prev->effect->motion, &motion, 0x58);
                            prev->effect->flags |= 0x40000000;
                            if (emitter->mode == 2 || mode == 2) {
                                switch (emitter->shape) {
                                case 1: {
                                    u8 yaw;
                                    u8 pitch;
                                    f32 radius;
                                    f32 sinPitch;
                                    f32 cosPitch;
                                    f32 sinYaw;
                                    f32 cosYaw;

                                    yaw = func_150ADA20() & 0xFF;
                                    pitch = func_150ADA20() & 0xFF;
                                    radius = func_150ADA68() * emitter->radius;
                                    sinPitch = func_151423D8(pitch - 0x40);
                                    cosPitch = func_151423D8(pitch);
                                    sinYaw = func_151423D8(yaw - 0x40);
                                    cosYaw = func_151423D8(yaw);
                                    prev->offset.x = radius * cosPitch * sinYaw;
                                    prev->offset.y = -radius * sinPitch;
                                    prev->offset.z = radius * cosPitch * cosYaw;
                                } break;
                                case 2: {
                                    u8 angle;
                                    f32 radius;

                                    angle = func_150ADA20() & 0xFF;
                                    radius = func_150ADA68() * emitter->radius;
                                    prev->offset.x = func_151423D8(angle) * radius;
                                    prev->offset.y = func_150ADA68() * emitter->height;
                                    prev->offset.z = -func_151423D8(angle - 0x40) * radius;
                                } break;
                                }
                                prev->effect->position.x = state->position.x + prev->offset.x;
                                prev->effect->position.y = state->position.y + prev->offset.y;
                                prev->effect->position.z = state->position.z + prev->offset.z;
                            } else {
                                func_15143134(&emitter->points[prev - state->slots].offset.x, &prev->effect->position.x,
                                              (s32)&state->owner->bones[emitter->points[prev - state->slots].bone]);
                            }
                            prev->effect->previous = prev->effect->position;
                            prev->timer = func_150ADA20() % (emitter->lifeRange + 1) + emitter->lifeMin;
                            prev = prev->next;
                            first->next = prev;
                            state->field_28++;
                        } else {
                            ok = 0;
                        }
                        free--;
                        state->field_24 -= 1.0f;
                    }
                    while (state->field_24 > 1.0f) {
                        state->field_24 -= 1.0f;
                    }
                }
            }
            state->mode = mode;
            state->emitterMode = emitter->mode;
        }
    } else {
        kill = 1;
    }
    if (kill) {
        func_1516972C(state);
    }
}
s32 func_1518E298(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x1C);
    if ((temp_v1 != 0) && (*(s32 *)((u8 *)temp_v1 + 0) != 0)) {
        *(s16 *)((u8 *)arg0 + 2) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x14);
        *(s16 *)((u8 *)arg0 + 4) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x18);
        *(s16 *)((u8 *)arg0 + 6) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x1C);
        return 0;
    }
    return 1;
}

void func_100226F0(void *, s32);

void func_1518E308(Game1BA670State *arg0) {
    Game1BA670Slot *slot;
    s32 i;

    slot = arg0->slots;
    arg0->field_28 = 0;
    arg0->field_24 = 0.0f;
    for (i = 0; i < 100; i++, slot++) {
        if (slot->effect != 0) {
            func_1516972C(slot->effect);
        }
    }
    func_100226F0(arg0->slots, sizeof(arg0->slots));
}

void func_1518E37C(void *arg0, u8 arg1) {
    if (arg1 != *(u8 *)((u8 *)arg0 + 0x22)) {
        func_1518E308(arg0);
        *(u8 *)((u8 *)arg0 + 0x22) = arg1;
    }
}

void *func_1518E3C4(void **arg0, u8 arg1) {
    u8 *result;

    if (*(u8 *)((u8 *)*arg0 + 4) == 0x96) {
        return 0;
    }
    result = func_15167A68(0x21, 1, 0x9EC, 1, arg1, 1);
    if (result == 0) {
        return 0;
    }
    func_10022EC0(result + 0x18, arg0, 0xC);
    *(s32 *)(result + 0x28) = 0;
    *(s8 *)(result + 0x2C) = 8;
    *(s8 *)(result + 0x2D) = 4;
    *(s32 *)(result + 0x30) = 0;
    *(s32 *)(result + 0x10) = 1;
    *(s32 *)(result + 0x14) = 0;
    *(f32 *)(result + 0x24) = 0.0f;
    *(f32 *)(result + 0x38) = 0.0f;
    *(f32 *)(result + 0x3C) = 0.0f;
    *(f32 *)(result + 0x40) = 0.0f;
    *(f32 *)(result + 0x34) = 1.0f;
    func_100226F0(result + 0x48, 0x960);
    return result;
}


extern Game1BA670Record D_8008F780, D_8008F78C, D_8008F798, D_8008F7A4, D_8008F7B0, D_8008F7BC, D_8008F7C8, D_8008F7D4;
extern Game1BA670Record D_8008F7E0, D_8008F7EC, D_8008F7F8, D_8008F804, D_8008F810, D_8008F81C, D_8008F828, D_8008F834;


/*
 * This unit's complete .data section, 0x8008D5E0-0x8008D630.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1BA670Record *D_8008D5E0[] = {
    &D_8008F780, &D_8008F78C, &D_8008F7A4, &D_8008F7B0,
    &D_8008F7D4, &D_8008F7BC, &D_8008F7C8, &D_8008F798,
    &D_8008F7E0, &D_8008F7EC, &D_8008F7F8, &D_8008F804,
    &D_8008F810, &D_8008F81C, &D_8008F828, &D_8008F834,
};
Game1BA670Callback D_8008D620[] = {
    func_1518E524,
    (Game1BA670Callback)func_1518E5D8,
};
Game1BA670StateCallback D_8008D628[] = { func_1518E66C, func_1518E6D4 };
