#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_128D70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150FB8C0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game128D70Player {
    u8 pad0[0x23D];
    u8 index;
} Game128D70Player;

typedef struct Game128D70State {
    u8 pad0[0x130];
    Vec3f direction;
    Vec3f origin;
    u8 pad148[0x4F];
    u8 carrying;
} Game128D70State;

typedef struct Game128D70Body {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x6F];
    u8 flags;
    u8 pad75[0x15F];
    s32 matrices;
} Game128D70Body;

typedef struct Game128D70Holder {
    u8 pad0[0x318];
    Game128D70Player *player;
    Game128D70State *state;
} Game128D70Holder;

typedef struct Game128D70Burst {
    u8 kind;
    s8 tint;
    s16 count;
    u8 flag;
} Game128D70Burst;

typedef struct Game128D70Glow {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s16 size;
    s16 life;
    s16 flags;
    s16 mode;
    s16 rate;
    u8 zero1A;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 endRed;
    u8 endGreen;
    u8 endBlue;
    u8 endAlpha;
    u8 endExtra;
    u8 zero24;
    u8 pad25[3];
    s32 texture;
    s32 code;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 player;
} Game128D70Glow;

typedef struct Game128D70Link {
    u8 side;
    Game128D70Player *player;
} Game128D70Link;

Game128D70Holder *func_1507515C(Game128D70Body *);
f32 func_150ADA68(void);
void func_151450B4(Vec3f *, Vec3f *, Vec3f *);
void func_15145EA4(f32 **, f32 **, s32, s32);
void func_1515572C(Game128D70Link *, u8);
s32 func_151602C0(Game128D70Burst *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15102B38(Game128D70Body *, u8, const f32 *, const f32 *, f32 *, s32, s32, f32, Vec3f *, s32, s32, s32, s32,
                   s32);
void *func_151C229C(Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32, s32, f32, f32, f32, f32, f32, s32, void *, s32, s32,
                    s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32);
extern u8 D_800BE616;
extern s32 D_800BE9F0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150FB8C0 CURRENT (18085) */
void func_150FB8C0(Game128D70Body *arg0, u8 side, f32 arg2, u8 arg3, u8 arg4, s32 arg5) {
    static const u8 D_800A1DD0[2] = { 5, 7 };
    static const f32 D_800A1DD4[2][3] = { { 13.0f, 0.0f, 200.0f }, { -13.0f, 0.0f, 200.0f } };
    static const f32 D_800A1DEC[2][3] = { { 13.0f, 0.0f, 300.0f }, { -13.0f, 0.0f, 300.0f } };
    static const f32 D_800A1E04[2][3] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const f32 D_800A1E1C[2][3] = { { 13.0f, 50.0f, 220.0f }, { -13.0f, 50.0f, 220.0f } };
    static const u8 D_800A1E34[2] = { 3, 2 };
    static const f32 D_800A1E38[2][3] = { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, 200.0f } };
    static const f32 D_800A1E50[2][3] = { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 300.0f } };
    static const f32 D_800A1E68[2][3] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const f32 D_800A1E80[2][3] = { { 0.0f, 50.0f, 220.0f }, { 0.0f, 50.0f, 220.0f } };
    Game128D70Holder *holder;
    u8 carrying;
    Vec3f position;
    Vec3f offset;
    Vec3f projected;
    Vec3f direction;
    Vec3f start;
    Vec3f end;
    f32 *sources[3];
    f32 *targets[3];
    s32 kind;
    Vec3f jitter;
    Vec3f normal;
    s32 transform;
    s32 sign;
    f32 t;
    s32 count;
    Vec3f *origin;
    u8 mask;
    u8 mode;
    Game128D70Burst burst;
    s32 point[3];
    f32 sizes[2];
    u8 mask2;
    s32 joint;
    const f32 *from;
    const f32 *to;
    Game128D70Glow glow;
    Game128D70Link link;

    if (arg0 != NULL && side >= 0 && side < 2) {
        if (arg3) {
            holder = NULL;
            carrying = 0;
        } else {
            holder = func_1507515C(arg0);
            if (holder == NULL || holder->state == NULL) {
                return;
            }
            if (holder->state->carrying != 0) {
                carrying = 1;
            } else {
                carrying = 0;
            }
        }
        if (arg0->matrices == 0) {
            return;
        }
        if (arg0->kind == 0x23) {
            sources[0] = (f32 *)D_800A1E38[side];
            if (carrying) {
                sources[1] = (f32 *)D_800A1E68[side];
            } else {
                sources[1] = (f32 *)D_800A1E50[side];
            }
            sources[2] = (f32 *)D_800A1E80[side];
            transform = (D_800A1E34[side] << 6) + arg0->matrices;
        } else {
            t = func_150ADA68();
            if (side != 0) {
                sign = -1;
            } else {
                sign = 1;
            }
            sources[0] = (f32 *)D_800A1DD4[side];
            jitter.y = D_800A1DEC[side][1];
            jitter.z = D_800A1DEC[side][2];
            jitter.x = sign * (13.0f - (1.0f + t * 6.0f));
            if (carrying) {
                sources[1] = (f32 *)D_800A1E04[side];
            } else {
                sources[1] = &jitter.x;
            }
            sources[2] = (f32 *)D_800A1E1C[side];
            transform = (D_800A1DD0[side] << 6) + arg0->matrices;
        }
        targets[0] = &position.x;
        if (carrying) {
            targets[1] = &start.x;
        } else {
            targets[1] = &offset.x;
        }
        targets[2] = &end.x;
        if (carrying) {
            count = 3;
        } else {
            count = 2;
        }
        func_15145EA4(sources, targets, transform, count);
        if (carrying) {
            start.x -= position.x;
            start.z -= position.z;
            end.x -= position.x;
            start.y -= position.y;
            end.y -= position.y;
            end.z -= position.z;
            origin = &holder->state->origin;
            func_151450B4(&start, &end, &normal);
            t = (normal.x * (position.x - origin->x) + normal.y * (position.y - origin->y) +
                 normal.z * (position.z - origin->z)) /
                (normal.x * holder->state->direction.x + normal.y * holder->state->direction.y +
                 normal.z * holder->state->direction.z);
            projected.x = origin->x + t * holder->state->direction.x;
            projected.y = origin->y + t * holder->state->direction.y;
            projected.z = origin->z + t * holder->state->direction.z;
            direction.x = holder->state->direction.x;
            direction.y = holder->state->direction.y;
            direction.z = holder->state->direction.z;
        } else {
            offset.x -= position.x;
            offset.y -= position.y;
            offset.z -= position.z;
        }
        if (carrying == 0 || holder->player == NULL) {
            mask = 0xFF;
        } else {
            mask = ~(1 << holder->player->index);
        }
        if (D_800BE9F0 == 0x34 || D_800BE9F0 == 0x26) {
            mode = 5;
        } else {
            mode = 4;
        }
        func_151C229C(&position, carrying ? NULL : &offset, carrying ? &projected : NULL, carrying ? &direction : NULL,
                      carrying ? 1 : 0, 0, 252.0f, 0.003968254f, func_150ADA68() * 20.0f + 75.0f,
                      func_150ADA68() * 250.0f + 502.0f, 50.0f, func_150ADA20() % 31U + 0xE1,
                      holder != NULL ? (void *)holder : (void *)arg0, 1, 1, D_800BE616 ? 0 : 1, 0x32, 0, 1, mode,
                      0x2C, arg2, mask, 0, 0, arg4, arg5);
        if ((arg0->flags & 0xF) != 0xF) {
            if (!(func_150ADA20() & 7)) {
                burst.kind = 3;
                burst.tint = -1;
                burst.count = func_150ADA20() % 5U + 4;
                burst.flag = 0;
                point[0] = position.x;
                point[1] = position.y;
                point[2] = position.z;
                func_151602C0(&burst, point, func_150ADA20() % 31U + 0x46, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg4, arg5);
            }
            if (!(func_150ADA20() & 1)) {
                sizes[1] = func_150ADA68() * 2.4350002f + 3.5340002f;
                sizes[0] = func_150ADA68() * 43.4f + 48.4f;
                if (carrying == 0 || holder->player == NULL) {
                    mask2 = 0xFF;
                } else {
                    mask2 = ~(1 << holder->player->index);
                }
                kind = arg0->kind;
                if (kind == 0x23) {
                    joint = D_800A1E34[side];
                } else {
                    joint = D_800A1DD0[side];
                }
                if (kind == 0x23) {
                    from = D_800A1E38[side];
                } else {
                    from = D_800A1DD4[side];
                }
                if (kind == 0x23) {
                    to = D_800A1E50[side];
                } else {
                    to = D_800A1DEC[side];
                }
                func_15102B38(arg0, joint, from, to, sizes,
                              func_150ADA20() % 3U + 4, func_150ADA20() % 101U + 0x9B,
                              func_150ADA68() * 1012.0f + 1497.0f, &position, mask2, 0, -1, arg4, arg5);
            }
        }
        if (carrying && holder->player != NULL) {
            if (side != 0) {
                glow.x = -59.0f;
            } else {
                glow.x = 59.0f;
            }
            glow.y = 68.0f;
            glow.width = func_150ADA68() * 20.0f + 40.0f;
            glow.height = func_150ADA68() * 20.0f + 80.0f;
            glow.size = 0x80;
            glow.life = (func_150ADA20() & 3) + 5;
            glow.flags = (side != 0 ? 2 : 0) | 0x39;
            glow.mode = 3;
            glow.rate = 0x55;
            glow.zero1A = 0;
            glow.red = 0xFF;
            glow.green = 0xFF;
            glow.blue = 0xFF;
            glow.alpha = func_150ADA20() % 56U + 0xC8;
            glow.texture = 0x200004;
            glow.endRed = 0xFF;
            glow.endGreen = 0xFF;
            glow.endBlue = 0xFF;
            glow.endAlpha = 0xFF;
            glow.endExtra = 0xFF;
            glow.zero24 = 0;
            glow.code = 0x1F0601;
            glow.field30 = 3;
            glow.field34 = 0x22;
            glow.field38 = 0x80;
            glow.field3C = 0x20;
            glow.field40 = 0;
            glow.field41 = 7;
            glow.player = holder->player->index;
            func_1515548C(&glow, 0, 0, 0, 0, 0, arg5);
            link.side = side;
            link.player = holder->player;
            func_1515572C(&link, 0x37);
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150FB8C0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_128D70/func_150FB8C0.s")
/* Call context: func_151C3B0C: unique active project prototype */
void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);

void func_150FC368(void *arg0) {
    u8 var_v0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;

    temp_v0 = *(void **)((u8 *)arg0 + 0x1A0);
    if ((temp_v0 == 0) || (*(s32 *)((u8 *)temp_v0 + 0) == 0) || (*(u8 *)((u8 *)temp_v0 + 4) == 0xFF) || (*(u8 *)((u8 *)arg0 + 0x1A4) != *(u8 *)((u8 *)temp_v0 + 0x3B)) || (temp_v1 = *(void **)((u8 *)temp_v0 + 0x31C), (temp_v1 == 0)) || (*(u8 *)((u8 *)temp_v1 + 0x84) != 0) || (*(u8 *)((u8 *)temp_v0 + 0x127) == 0xFF) || (temp_v1_2 = *(void **)((u8 *)temp_v0 + 0x318), (temp_v1_2 == 0))) {
        var_v0 = 0xFF;
    } else {
        var_v0 = ~(1U << *(u8 *)((u8 *)temp_v1_2 + 0x23D)) & 0xFF;
    }
    func_151C3B0C(arg0, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, var_v0);
}

typedef struct Game128D70Actor {
    u8 pad0[0x3B];
    u8 type;
    u8 pad3C[0x2DC];
    Game128D70Player *player;
} Game128D70Actor;

typedef struct Game128D70Owner {
    Game128D70Actor *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
    u8 fieldC;
    u8 mode;
    u8 padE[2];
    void *effect;
    s16 field14;
    s8 player;
    u8 pad17;
    Game128D70Actor *other;
    u8 otherType;
    u8 field1D;
    u8 pad1E[2];
} Game128D70Owner;

typedef struct Game128D70Effect {
    u8 kind;
    s8 field1;
    s8 field2;
    u8 pad3;
    s16 lifetime;
    u8 player;
    u8 pad7;
    f32 field8, fieldC, field10, field14, field18, field1C;
    f32 field20, field24, field28, field2C, field30, field34;
} Game128D70Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_15164780(u8 *, s32, u8, s32);
extern f32 D_800A1EB0, D_800A1EB4, D_800A1EB8;
extern f32 D_800A1EBC, D_800A1EC0, D_800A1EC4;
extern f32 D_800A1EC8, D_800A1ECC, D_800A1ED0;

void func_150FC438(Game128D70Actor *arg0, Game128D70Actor *arg1, u8 arg2, u8 arg3) {
    Game128D70Owner owner;
    u8 *object;
    Game128D70Player *player;
    Game128D70Effect effect;
    Game128D70Owner *result;

    owner.owner = arg0;
    owner.type = arg0->type;
    owner.value = 0.0f;
    owner.fieldC = 0;
    owner.mode = arg2;
    owner.effect = 0;
    owner.field14 = 0;
    owner.field1D = arg3;
    if (arg1 != 0 && (player = arg1->player) != 0) {
        owner.player = player->index;
    } else {
        owner.player = -1;
    }
    owner.other = arg1;
    if (arg1 != 0) {
        owner.otherType = arg1->type;
    } else {
        owner.otherType = 0xFF;
    }
    object = func_15149130(0x12C, -1, 0x27, -1, 0, 0x25, 0x20, 0xFF, 1);
    result = (Game128D70Owner *)((u32)object + 0x28U);
    if (object != 0) {
        func_10022EC0(result, &owner, 0x20);
        if (arg1 != 0 && arg1->player != 0) {
            effect.kind = 4;
            effect.field1 = -1;
            effect.field2 = -1;
            effect.lifetime = 0x12C;
            effect.player = arg1->player->index;
            effect.field8 = 12.0f;
            effect.fieldC = 20.0f;
            effect.field10 = 19.0f;
            effect.field14 = D_800A1EB0;
            effect.field18 = D_800A1EB4;
            effect.field1C = D_800A1EB8;
            effect.field20 = D_800A1EBC;
            effect.field24 = D_800A1EC0;
            effect.field28 = D_800A1EC4;
            effect.field2C = D_800A1EC8;
            effect.field30 = D_800A1ECC;
            effect.field34 = D_800A1ED0;
            result->effect = func_15164780((u8 *)&effect, 0, 0xFF, 1);
        }
    }
}
f32 func_150ADA68(void);
void func_150FB8C0(Game128D70Body *, u8, f32, u8, u8, s32);
void *func_151D8868(s8 *, s32, u8, s32);
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;
extern u8 D_800C35EA;

void func_150FC614(u8 *arg0) {
    u8 *actor;
    Game128D70Owner *owner;
    s8 event[8];
    u8 *state;

    actor = *(u8 **)(arg0 + 0x28);
    if (*(s32 *)actor == 0 ||
        (owner = (Game128D70Owner *)(arg0 + 0x28), actor[4] == 0xFF) ||
        owner->type != actor[0x3B] || D_800C35EA == 1) {
        *(s16 *)(arg0 + 0xE) = -1;
        return;
    }
    if (owner->field1D != *(u16 *)(actor + 0x84)) {
        *(s16 *)(arg0 + 0xE) = -1;
        return;
    }
    owner->value -= D_800BE9A4;
    if (owner->value < 0.0f) {
        do {
            func_150FB8C0(actor, owner->fieldC, -owner->value, owner->mode,
                           arg0[0xC], arg0[1]);
            owner->fieldC ^= 1;
            if (owner->other != 0) {
                state = *(u8 **)((u8 *)owner->other + 0x31C);
                if (state != 0) {
                    *(s16 *)(state + 0x1AA) += 1;
                }
            }
            owner->value += 4.0f + func_150ADA68() * 4.0f;
        } while (owner->value < 0.0f);
    }
    if (owner->player != -1) {
        owner->field14 -= D_800BE9E4;
        if (owner->field14 < 0) {
            event[0] = 1;
            func_150ADA20();
            *(s16 *)&event[2] = 0x1E;
            event[5] = 1 << owner->player;
            event[4] = (func_150ADA20() % 6U) + 3;
            event[6] = -1;
            func_151D8868(event, 0, arg0[0xC], arg0[1]);
            func_150ADA20();
            owner->field14 = 0xFA;
        }
    }
}

void func_150FC818(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *state = arg0 + 0x28;
    s32 current;

    if (arg2 == 0) {
        s32 first;
        s32 subtype;

        first = *(s32 *)arg1;
        current = *(s32 *)state;
        if ((current == first) ||
            ((subtype = arg1[4]) == state[4])) {
            func_1516972C(arg0);
            return;
        }
        current = *(s32 *)(state + 0x18);
        if ((current != 0) &&
            ((first == current) || (subtype == state[0x1C]))) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        s32 first;
        s32 second;

        first = *(s32 *)arg1;
        current = *(s32 *)state;
        if (first == current) {
            *(s32 *)state = *(s32 *)(arg1 + 4);
            state[4] = arg1[9];
            return;
        }
        second = *(s32 *)(arg1 + 4);
        if (second == current) {
            *(s32 *)state = first;
            state[4] = arg1[8];
            return;
        }
        current = *(s32 *)(state + 0x18);
        if (current != 0) {
            if (first == current) {
                *(s32 *)(state + 0x18) = second;
                state[0x1C] = arg1[9];
                return;
            }
            if (second == current) {
                *(s32 *)(state + 0x18) = first;
                state[0x1C] = arg1[8];
            }
        }
    }
}
