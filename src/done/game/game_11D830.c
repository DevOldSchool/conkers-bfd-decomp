#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11D830.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

typedef struct Game11D830Inner {
    u8 pad0[0x138];
    s32 field_138;
} Game11D830Inner;

typedef struct Game11D830Object {
    u8 pad0[0x178];
    Game11D830Inner *inner;
} Game11D830Object;

typedef struct Game11D830AltInner {
    u8 pad0[0x13C];
    s32 field_13C;
} Game11D830AltInner;

typedef struct Game11D830AltObject {
    LightEffect light;
    Game11D830AltInner *inner;
} Game11D830AltObject;

Game11D830Inner *func_150F0380(Game11D830Object *arg0) {
    Game11D830Inner *inner = arg0->inner;

    inner->field_138 = 0;
    return inner;
}
Game11D830AltInner *func_150F03E8(Game11D830AltObject *arg0);

void func_150F0390(LightEffect *arg0) {
    func_150F03E8((Game11D830AltObject *)arg0);
    func_151617C4(arg0);
}
void func_150F03BC(LightEffect *arg0) {
    func_150F03E8((Game11D830AltObject *)arg0);
    func_151617E4(arg0);
}
Game11D830AltInner *func_150F03E8(Game11D830AltObject *arg0) {
    Game11D830AltInner *inner = arg0->inner;

    inner->field_13C = 0;
    return inner;
}
typedef struct Game11D830BurstActor {
    u8 unk_00[4];
    u8 unk_04;
    u8 unk_05[0x8F];
    s32 unk_94;
    u8 unk_98[0x13C];
    u8 *matrices;
    u8 pad1D8[0x114];
    s32 age;
} Game11D830BurstActor;

typedef struct Game11D830Motion {
    u32 seed;
    f32 values[2];
} Game11D830Motion;

f32 func_150ADA68(void);
void func_15145EA4(f32 **, f32 **, s32, s32);
void *func_15102B38(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 func_150F03F8(Game11D830BurstActor *arg0, u8 arg1, u8 arg2, s32 arg3) {
    s32 result;
    Vec3f position;
    Vec3f direction;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    if (arg0->matrices == NULL) {
        return 0;
    }
    if (arg0->age < 90) {
        return 0;
    }
    {
        f32 *inputs[2];
        f32 *outputs[2];

        inputs[0] = &D_800A1640[arg1].x;
        inputs[1] = &D_800A1658[arg1].x;
        outputs[0] = &position.x;
        outputs[1] = &direction.x;
        func_15145EA4(inputs, outputs, (s32)(arg0->matrices + (D_800A1670[arg1] << 6)), 2);
    }
    direction.x -= position.x;
    direction.y -= position.y;
    direction.z -= position.z;
    {
        LightSettings light;

        result = (s32)func_151C229C(&position, &direction, 0, NULL, 0, 0,
                                    150.0f, 0.006666667f, func_150ADA68() * 19.0f + 38.0f,
                                    func_150ADA68() * 363.0f + 149.0f, 50.0f,
                                    func_150ADA20() % 1U + 0xFF,
                                    (u8 *)arg0, 1, 1, 0, 8, 0, 1, 0, 0xA0038, 0.0f,
                                    255, -1, 0, arg2, arg3);
        {
            s32 lightPosition[3];
            f32 values[2];

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = func_150ADA20() % 5U + 4;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            func_151602C0(&light, lightPosition, func_150ADA20() % 51U + 80,
                          255, 255, 255, 255, 0, 0, arg2, arg3);
            values[1] = (func_150ADA68() * 1906.0f + 969.0f) * 0.001f;
            values[0] = (func_150ADA68() * 911.0f + 628.0f) * 0.1f;
            func_15102B38((s32)arg0, D_800A1670[arg1], &D_800A1640[arg1], &D_800A1658[arg1], values,
                          func_150ADA20() % 3U + 8, func_150ADA20() % 1U + 0xFF,
                          func_150ADA68() * 2000.0f + 2000.0f,
                          (s32)&position, 255, 0, -1, arg2, arg3);
        }
    }
    return result;
}

/* Call context: func_1516972C: unique active declaration in the allowed source */

void func_150F07E4(Game11C2B0PartHandle *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_a0;
    s32 temp_v1;
    EffectOwner *temp_v0;

    temp_v0 = arg0->unk_60;
    if (arg2 == 0) {
        temp_v1 = arg1->subject.address;
        if ((temp_v1 == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        temp_a0 = arg1->subject.address;
        if (temp_a0 == (s32)temp_v0->actor) {
            temp_v0->actor = arg1->unk_04.actor;
            temp_v0->actorKey = arg1->unk_09;
            return;
        }
        if ((s32)temp_v0->actor == arg1->unk_04.address) {
            temp_v0->actor = (struct127 *)temp_a0;
            temp_v0->actorKey = arg1->unk_08;
        }
    }
}
/* Call context: func_1516972C: unique active declaration in the allowed source */

void func_150F088C(FlareBeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_v0;
    s32 first;

    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0) {
        first = arg1->subject.address;
        if ((first == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            temp_v0->actor = (struct127 *)arg1->subject.address;
            temp_v0->actorKey = arg1->unk_08;
        }
    }
}
void func_150F0938(struct127 *arg0) {
    func_15160A58(arg0, 0x25, &D_800A1674, 2, 0x12C, 4, 0, 0xFF,
                  0, 0xFF, 0, -1, 0, 0, 0xFF, 1);
    func_15160A58(arg0, 2, &D_800A1680, 2, 0x12C, 0xD, 0xFF, 0xFF,
                  0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

typedef struct Game11D830EffectPacket {
    s32 field_0;
    s32 field_4;
    Vec3f position;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
    s16 field_32;
    s32 field_34;
    s32 field_38;
    s16 field_3C;
    s16 field_3E;
    s16 field_40;
    u8 bytes_42[0x17];
    u8 pad59[3];
    s32 field_5C;
    s32 field_60;
    s16 field_64;
    s16 field_66;
    s16 field_68;
    s8 field_6A;
    u8 pad6B;
    f32 field_6C;
    s8 field_70;
    s8 field_71;
    s8 field_72;
    s8 field_73;
} Game11D830EffectPacket;

void func_15152B38(void *, u8, s32, void *);

void func_150F0A24(void *arg0) {
    Game11D830EffectPacket packet;

    packet.field_0 = 9;
    packet.field_4 = 6;
    packet.position = *(Vec3f *)arg0;
    packet.field_14 = 14.88f;
    packet.field_18 = 14.88f;
    packet.field_1C = -1.353f;
    packet.field_20 = 0.71800005f;
    packet.field_24 = 39.0f;
    packet.field_28 = 35.0f;
    packet.field_2C = 0;
    packet.field_2E = 0xFF;
    packet.field_30 = -0x1F;
    packet.field_32 = 0x50;
    packet.field_34 = 3;
    packet.field_38 = 4;
    packet.field_3C = 0x14;
    packet.field_3E = 0x1E;
    packet.field_40 = 1;
    packet.bytes_42[0] = 4;
    packet.bytes_42[1] = 2;
    packet.bytes_42[2] = 3;
    packet.bytes_42[3] = 0xFF;
    packet.bytes_42[4] = 0xFF;
    packet.bytes_42[5] = 0xFF;
    packet.bytes_42[6] = 0xFF;
    packet.bytes_42[7] = 0;
    packet.bytes_42[8] = 0;
    packet.bytes_42[9] = 0;
    packet.bytes_42[0xA] = 0;
    packet.bytes_42[0xB] = 0xFF;
    packet.bytes_42[0xC] = 0xFF;
    packet.bytes_42[0xD] = 0xFF;
    packet.bytes_42[0xE] = 0xFF;
    packet.bytes_42[0xF] = 0;
    packet.bytes_42[0x10] = 0;
    packet.bytes_42[0x11] = 0;
    packet.bytes_42[0x12] = 0;
    packet.bytes_42[0x13] = 0xFF;
    packet.bytes_42[0x14] = 0;
    packet.bytes_42[0x15] = 3;
    packet.bytes_42[0x16] = 0x24;
    packet.field_5C = 0x200005;
    packet.field_60 = 0x60600;
    packet.field_64 = 8;
    packet.field_66 = 0x1F;
    packet.field_68 = 1;
    packet.field_6A = 0;
    packet.field_6C = 1.0f;
    packet.field_70 = -1;
    packet.field_71 = 0;
    packet.field_72 = -1;
    packet.field_73 = -1;
    func_15152B38(&packet, 0xFF, 1, arg0);
}
typedef struct Game11D830EffectInitPacket {
    s32 config;
    s32 mode;
    s16 kind;
    s16 lifetime;
    s32 field_C;
    s32 field_10;
    u8 colors[10];
    s16 field_1E;
    s16 field_20;
    s16 field_22;
    f32 scale;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f vector1;
    Vec3f vector2;
    f32 field_54;
    s32 flags;
    s32 field_5C;
    s8 bytes[6];
    u8 field_66;
    u8 pad67;
    s16 field_68;
    u8 pad6A[2];
    f32 field_6C;
} Game11D830EffectInitPacket;

/* Payload of the sprites that func_150F0BEC makes; it begins like an EffectOwner. */
typedef struct Game11D830SpawnTail {
    struct127 *actor;
    u8 actorKey;
    u8 pad5[3];
    f32 x;
    f32 y;
    f32 z;
} Game11D830SpawnTail;

f32 func_150ADA68(void);
void *func_10022EC0(void *, const void *, u32);

void func_150F0BEC(struct127 *arg0) {
    Game11D830EffectInitPacket packet;
    Game11D830SpawnTail tail;
    SpriteEffect *result;
    s32 flags2;
    s32 flags1;

    packet.colors[9] = 0x2B;
    packet.kind = 0x4403;
    packet.config = 0x200005;
    packet.mode = 0x70600;
    packet.lifetime = 0x12C;
    packet.field_C = 0;
    packet.field_10 = 0;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0xFF;
    packet.colors[5] = 0xD9;
    packet.colors[6] = 0xA0;
    packet.colors[7] = 0xFF;
    packet.colors[8] = 0xFF;
    packet.height = 250.0f;
    packet.width = 250.0f;
    packet.position.x = arg0->x_position;
    packet.position.y = arg0->y_position;
    packet.position.z = arg0->z_position;
    packet.vector1 = D_800A5480;
    packet.vector2 = D_800A5480;
    packet.field_1E = 1;
    packet.field_20 = 0xFF;
    packet.field_22 = 1;
    packet.field_54 = 0.0f;
    packet.scale = 1.0f;
    if (func_150ADA20() & 1) {
        flags1 = 0x40;
    } else {
        flags1 = 0;
    }
    if (func_150ADA20() & 1) {
        flags2 = 0x80;
    } else {
        flags2 = 0;
    }
    packet.flags = flags2 | flags1 | 0x8000 | 0x4000 | 0x40000;
    packet.bytes[0] = 6;
    packet.bytes[1] = 6;
    packet.bytes[2] = 0x25;
    packet.bytes[3] = -1;
    packet.bytes[4] = -1;
    packet.bytes[5] = 0xA;
    packet.field_5C = 0;
    packet.field_66 = 0xFF;
    packet.field_68 = 0;
    tail.actor = arg0;
    packet.field_6C = 10000.0f;
    tail.actorKey = arg0->unique_id;
    tail.x = 2.0f * func_150ADA68() * 3.1415927f;
    tail.y = 2.0f * func_150ADA68() * 3.1415927f;
    tail.z = 2.0f * func_150ADA68() * 3.1415927f;
    result = func_15130280(&packet, 1, 0, 0x14, 0xFF, 1);
    if (result != 0) {
        func_10022EC0(result + 1, &tail, 0x14);
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                             /* extern */

s32 func_150F0E48(SpriteEffect *arg0, s32 arg1) {
    Game11D830SpawnTail *tail = (Game11D830SpawnTail *)(arg0 + 1);
    struct127 *actor = tail->actor;

    if (actor->unique_id != tail->actorKey) {
        return 0;
    }
    arg0->position.x = actor->x_position;
    arg0->position.y = actor->y_position;
    arg0->position.z = actor->z_position;
    tail->x += 0.263f * D_800BE9A4;
    tail->y += 0.303f * D_800BE9A4;
    tail->z += 0.25f * D_800BE9A4;
    tail->x = func_15144B68(tail->x);
    tail->y = func_15144B68(tail->y);
    tail->z = func_15144B68(tail->z);
    arg0->halfWidth = func_15047D60(tail->x) * 243.0f + 780.0f;
    arg0->halfHeight = func_15047D60(tail->y) * 243.0f + 780.0f;
    arg0->alpha = func_15047D60(tail->z) * 50.0f + 200.0f;
    return 1;
}

void func_150F1020(SpriteEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    Game11D830SpawnTail *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (Game11D830SpawnTail *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            Game11D830SpawnTail *dst = temp_v0;

            dst->actor = (struct127 *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if ((temp_t6 == 0) || (temp_t6 == 0x43)) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            func_1516972C(arg0);
        }
    }
}
void *func_10022EC0(void *, const void *, u32);

/* Payload of the timed effect that func_150F10D4 makes. */
typedef struct Game11D830SpawnPacket {
    struct127 *actor;
    u8 actorKey;
    u8 pad5[3];
    f32 field_8;            // sprites due but not made yet
    Vec3f position;         // the actor's, as of the last update
} Game11D830SpawnPacket;

void func_150F10D4(struct127 *arg0) {
    Game11D830SpawnPacket packet;
    TimedEffect *temp_v0;

    packet.actor = arg0;
    packet.actorKey = arg0->unique_id;
    packet.field_8 = 0.0f;
    packet.position.x = arg0->x_position;
    packet.position.y = arg0->y_position;
    packet.position.z = arg0->z_position;
    temp_v0 = func_15149130(0x12C, -1, 0x4C, -1, 0, 0x3A, 0x18, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 1, &packet, 0x18);
    }
}

typedef struct Game11D830SparkTail {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    f32 field_4;
    f32 field_8;
    f32 field_C;
} Game11D830SparkTail;

void func_150F1170(TimedEffect *arg0) {
    Game11D830SpawnPacket *state;
    struct127 *target;
    Vec3f old;
    f32 dx;
    f32 dy;
    f32 dz;
    Game11D830EffectInitPacket packet;

    target = ((Game11D830SpawnPacket *)(arg0 + 1))->actor;
    old = ((Game11D830SpawnPacket *)(arg0 + 1))->position;
    state = (Game11D830SpawnPacket *)(arg0 + 1);
    if (target->interaction_state == 0 || target->unique_id != state->actorKey) {
        arg0->timer = -1;
        return;
    }
    state->position.x = target->x_position;
    state->position.y = target->y_position;
    state->position.z = target->z_position;
    dx = state->position.x - old.x;
    dy = state->position.y - old.y;
    dz = state->position.z - old.z;
    state->field_8 += (0.109000005f + func_150ADA68() * 0.284f) * D_800BE9A4;
    if (state->field_8 > 1.0f) {
        Game11D830SparkTail tail;
        s32 flags2;
        s32 flags1;

        tail.field_C = 0.986372f;
        packet.colors[9] = 0x6C;
        packet.kind = 0x5103;
        packet.config = 0x200005;
        packet.field_1E = 0x23;
        packet.field_20 = 7;
        packet.flags = 0x90DE07;
        packet.bytes[0] = 8;
        packet.bytes[1] = 6;
        packet.bytes[2] = 0x20;
        packet.bytes[3] = -1;
        packet.mode = 0;
        packet.field_C = 0;
        packet.field_10 = 0;
        packet.bytes[4] = -1;
        packet.bytes[5] = 0;
        packet.field_22 = 0x23;
        packet.colors[0] = 0xDD;
        packet.colors[1] = 0xD3;
        packet.colors[2] = 0xCD;
        packet.colors[3] = 0xFF;
        packet.colors[4] = 0x57;
        packet.colors[5] = 0x55;
        packet.colors[6] = 0x5A;
        packet.colors[8] = 0xFF;
        packet.vector1.x = 0.0f;
        packet.vector1.y = 0.0f;
        packet.vector1.z = 0.0f;
        packet.scale = 1.029834f;
        do {
            f32 t;
            SpriteEffect *result;

            t = func_150ADA68();
            {
                Vec3f *pos = &packet.position;
                pos->x = dx * t + old.x;
                pos->y = dy * t + old.y;
                pos->z = dz * t + old.z;
            }
            packet.vector2.x = dx * D_800BE9A8 * 0.333f;
            packet.vector2.y = dy * D_800BE9A8 * 0.333f;
            packet.vector2.z = dz * D_800BE9A8 * 0.333f;
            tail.field_0 = func_150ADA20() & 0xFF;
            tail.field_1 = (u8)(func_150ADA20() & 0xFF);
            tail.field_2 = func_150ADA20() % 5 + 4;
            tail.field_3 = func_150ADA20() % 5 + 4;
            tail.field_4 = func_150ADA68() * 39.0f;
            tail.field_8 = func_150ADA68() * 39.0f;
            packet.field_54 = func_150ADA68() * 0.514f + 0.656f;
            packet.flags &= ~0xC0;
            if (func_150ADA20() & 1) {
                flags2 = 0x80;
            } else {
                flags2 = 0;
            }
            if (func_150ADA20() & 1) {
                flags1 = 0x40;
            } else {
                flags1 = 0;
            }
            packet.flags = packet.flags | (u32)(flags1 | flags2);
            packet.colors[7] = func_150ADA20() % 71 + 0x50;
            packet.lifetime = func_150ADA20() % 31 + 0x3C;
            packet.width = packet.height = func_150ADA68() * 514.0f + 404.0f;
            result = func_15130280(&packet, 1, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                func_10022EC0(result + 1, &tail, 0x10);
            }
            state->field_8 -= 1.0f;
        } while (state->field_8 > 1.0f);
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_150F15F8(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_a2;
    s32 word;

    temp_a2 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x43) {
        if ((word = arg1->subject.address) == (s32)temp_a2->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == temp_a2->actorKey) {
        hit:
            func_1516972C(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) temp_a2, (s32) &temp_a2->actorKey, (s32) arg0);
    }
}
/* The start of the payload with callbackSet 0x15, compared as a number. */
typedef struct Game11D830LightOwner {
    s32 subject;
    u8 key;
} Game11D830LightOwner;

void func_150F1684(LightEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 word;
    Game11D830LightOwner *temp_v1;

    temp_v1 = (Game11D830LightOwner *)(arg0 + 1);
    if ((arg2 == 0x43) && (((word = arg1->subject.address) == temp_v1->subject) || (arg1->unk_04.key == temp_v1->key))) {
        func_1516972C(arg0);
    }
}
void *func_15102B38(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150F16DC(Game11D830BurstActor *arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    f32 position[3];
    u8 variant;

    if (arg0 == NULL) {
        return;
    }
    if (arg2 >= 4) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (arg0->unk_04 == 0x23) {
        variant = 1;
    } else {
        Game11D830Flags flags = D_800A1810;

        if (arg0->unk_94 & flags.bytes[arg1]) {
            return;
        }
        variant = 0;
    }
    if (arg0->matrices == NULL) {
        return;
    }
    {
        f32 *inputs[1];
        f32 *outputs[1];

        inputs[0] = &D_800A168C[variant][arg2][arg1].x;
        outputs[0] = position;
        func_15145EA4(inputs, outputs, (s32)(arg0->matrices + (D_800A180C[variant][arg1] << 6)), 1);
    }
    {
        LightSettings light;
        s32 lightPosition[3];
        Game11D830Motion motion;
        f32 angle;
        u32 random;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = func_150ADA20() % 5U + 4;
        light.callbackSet = 0;
        lightPosition[0] = position[0];
        lightPosition[1] = position[1];
        lightPosition[2] = position[2];
        // RULE-EXCEPTION: reuse, random holds the light radius before the lifetime roll; an inline radius call or a separate radius local moves the spills at 0x150F17E8 (sw v1,0x48(sp) / sw v0,0x4C(sp)) one word down (16-41)
        random = func_150ADA20() % 51U + 0x50;
        func_151602C0(&light, lightPosition, random,
                      255, 255, 255, 255, 0, 0, arg3, arg4);

        motion.values[1] = (func_150ADA68() * 701.0f + 1925.0f) * 0.001f;
        motion.values[0] = (func_150ADA68() * 1155.0f + 1526.0f) * 0.1f;
        random = func_150ADA20();
        motion.seed = func_150ADA20();
        angle = func_150ADA68();
        func_15102B38((s32)arg0, D_800A180C[variant][arg1], &D_800A168C[variant][arg2][arg1],
                      &D_800A174C[variant][arg2][arg1],
                      motion.values, random % 6U + 8, 255,
                      angle * 1877.0f + 2414.0f,
                      (s32)position, 255, 0, -1, arg3, arg4);
    }
}
typedef struct Game11D830Weights {
    u16 value[3];
} Game11D830Weights;

f32 func_15047C00(f32);
/* This unit's .data section, 0x80088B00-0x80088B06 plus end-of-object padding
 * to 0x80088B10 (partial: the byte at 0x80088B10 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game11D830Weights D_80088B00 = { { 720, 2000, 3000 } };

/* The three kinds and their scales that func_150F1D10 gives to func_1515080C, then the two kinds and
 * their scales it gives to func_15152190.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800A18C0[3] = { 189, 190, 191 };
const f32 D_800A18CC[3] = { 1.0f, 1.0f, 1.0f };
const s32 D_800A18D8[2] = { 45, 46 };
const f32 D_800A18E0[2] = { 1.0f, 1.0f };

void func_150F1A00(struct127 *arg0) {
    s32 i;
    Game11D830Weights weights;
    s32 j;
    s32 index;
    s32 flags;
    f32 *row;
    f32 (*base)[4][4];
    f32 scale;
    s16 *angle;
    s32 weight;

    weights = D_80088B00;
    index = 0;
    flags = arg0->unk2E4.w;
    if ((flags & 3) == 3) {
        index = 1;
    }
    if ((flags & 0xC) == 0xC) {
        index = 2;
    }
    angle = &D_800CC298.scaleAngle;
    weight = weights.value[index];
    *angle += weight * D_800BE9E4;
    scale = ((func_15047C00((f32)*angle * 0.0000958738f) + 1.0f)
             * 0.5f * 0.35000002f) + 0.9f;
    base = (f32 (*)[4][4])arg0->jointMatrices;
    for (i = 0, row = base[0x3E][0]; i != 3; i++, row += 4) {
        for (j = 0; j != 3; j++) {
            row[j] *= scale;
        }
    }
}

GameCommand *func_150F1B48(GameCommand *arg0, s32 arg1) {
    s32 matched;
    s32 increment;
    s32 value;
    s32 i;

    if (*(u16 *)((u8 *)&D_800CC354 + arg1 * 0x32C) == 0x21) {
        matched = 1;
    } else {
        matched = 0;
    }
    increment = D_800BE9E4 * 0x222;
    if (matched != 0) {
        value = D_800CC298.unk_12 - increment;
        if ((f32)value > -6553.6f) {
            D_800CC298.unk_12 = value;
        } else {
            D_800CC298.unk_12 = -0x1999;
        }
    } else {
        value = D_800CC298.unk_12 + increment;
        if ((f32)value < 5461.3335f) {
            D_800CC298.unk_12 = value;
        } else {
            D_800CC298.unk_12 = 0x1555;
        }
    }
    for (i = 0; i < 6; i++) {
        arg0->opcode = i * 6 + 0xB2;
        arg0->value = D_800CC298.unk_12;
        arg0++;
    }
    return arg0;
}
void func_150F1CB0(struct127 *arg0) {
    if (arg0->animationId.uh == 0x14) {
        arg0->textureIndex[0] = 0x1B;
    } else {
        arg0->textureIndex[0] = 0xC;
    }
    arg0->textureIndex[1] = 0x13;
    if ((arg0->unk2E4.w & 3) == 3) {
        arg0->textureIndex[1] = 0x14;
    }
    if ((arg0->unk2E4.w & 0xC) == 0xC) {
        arg0->textureIndex[1] = 0x17;
    }
}
typedef struct GameF1D10Burst {
    s32 count, countRange;
    Vec3f position;
    s16 yaw, yawRange, pitch, pitchRange;
    f32 field1C, field20, field24, field28;
    s16 lifetime, lifetimeRange;
    f32 field30, field34, field38;
} GameF1D10Burst;

typedef struct GameF1D10ExtendedBurst {
    GameF1D10Burst base;
    f32 field3C;
    u8 field40;
    u8 pad41[3];
} GameF1D10ExtendedBurst;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);
void func_1515080C(void *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(void *, u8, s32);

typedef struct GameF1D10Actor {
    u8 unk_0[0x14];
    Vec3f position;
    u8 unk_20[0x12C];
    f32 unk_14C;
    f32 unk_150;
} GameF1D10Actor;

void func_150F1D10(GameF1D10Actor *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    f32 scale;

    if (arg0 != NULL) {
        position.x = arg0->position.x;
        position.y = arg0->position.y + 20.0f;
        position.z = arg0->position.z;
        scale = (arg0->unk_14C + arg0->unk_150) * 0.5f;
        func_151D5404(&position, 506.0f, 1013.0f, 0.0009871669f, 15, 20, arg1, arg2);
        func_151D5334(&position, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, arg2);
        func_151D5514(&position, arg1, arg2);
        func_10010F88((func_150ADA20() & 8) + 0x2B6, 0x7FFF, 0, 0, 0,
                     (s32)position.x, (s32)position.y, (s32)position.z, 4000, 6000);
        func_151D3FF4(&position.x, arg1, arg2);
        func_151541B8(&position, func_150ADA68() * 4.0f + 12.0f, 1.6409999f,
                     (f32)(func_150ADA20() % 56U + 200), 0.0f, arg1, arg2);
        {
            GameF1D10ExtendedBurst first;

            first.base.count = 3;
            first.base.countRange = 0;
            first.base.position = position;
            first.base.field1C = 30.0f;
            first.base.field20 = 20.0f;
            first.base.field24 = -1.8550001f;
            first.base.field28 = 0.698f;
            first.base.yaw = 0;
            first.base.yawRange = 255;
            first.base.pitch = -0x40;
            first.base.pitchRange = 0x2C;
            first.base.lifetime = 60;
            first.base.lifetimeRange = 20;
            // RULE-EXCEPTION: * 1, the reference multiplies by 1.0 (0x150F1F4C lui $at,0x3F80; 0x150F1F5C mul.s $ft5,$ft4,$fv1); 1.0f * scale folds away and scores 1863
            first.base.field30 = 1 * scale;
            // RULE-EXCEPTION: * 0, the reference multiplies by zero (0x150F1F58 mtc1 $zero,$ft0; 0x150F1F68 mul.s $ft1,$ft0,$fv1); 0.0f * scale folds away and scores 1492
            first.base.field34 = 0 * scale;
            first.field3C = 0.0f;
            first.field40 = 12;
            first.base.field38 = 8.990001f;
            func_1515080C(&first, D_800A18C0, D_800A18CC, 3, NULL, 0, 0, 1, -1, NULL, 0.0f, 0, 0, arg1, arg2);
        }
        {
            GameF1D10Burst second;

            second.count = 5;
            second.countRange = 3;
            second.position = position;
            second.field1C = 25.0f;
            second.field20 = 15.0f;
            second.yaw = 0;
            second.yawRange = 255;
            second.pitch = -0x40;
            second.pitchRange = 30;
            second.lifetime = 70;
            second.lifetimeRange = 20;
            second.field24 = -1.2390001f;
            second.field28 = 0.37600002f;
            second.field30 = 0.503f;
            second.field34 = 0.256f;
            second.field38 = 13.933001f;
            func_15152190(&second, D_800A18D8, D_800A18E0, 2, 0.0f, 0, arg1, arg2);
        }
    }
}
