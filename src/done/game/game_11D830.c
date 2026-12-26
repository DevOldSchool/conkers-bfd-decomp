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
typedef struct Game11D830Motion {
    u32 seed;
    f32 values[2];
} Game11D830Motion;

f32 func_150ADA68(void);
void func_15145EA4(f32 **, f32 **, s32, s32);
void *func_15102B38(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 func_150F03F8(struct127 *arg0, u8 arg1, u8 arg2, s32 group) {
    s32 result;
    Vec3f position;
    Vec3f direction;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    if (arg0->jointMatrices == NULL) {
        return 0;
    }
    if (arg0->unk2EC < 90) {
        return 0;
    }
    {
        f32 *inputs[2];
        f32 *outputs[2];

        inputs[0] = &D_800A1640[arg1].x;
        inputs[1] = &D_800A1658[arg1].x;
        outputs[0] = &position.x;
        outputs[1] = &direction.x;
        func_15145EA4(inputs, outputs, (s32)&arg0->jointMatrices[D_800A1670[arg1]], 2);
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
                                    255, -1, 0, arg2, group);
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
            light_effect_create(&light, lightPosition, func_150ADA20() % 51U + 80,
                          255, 255, 255, 255, 0, 0, arg2, group);
            values[1] = (func_150ADA68() * 1906.0f + 969.0f) * 0.001f;
            values[0] = (func_150ADA68() * 911.0f + 628.0f) * 0.1f;
            func_15102B38((s32)arg0, D_800A1670[arg1], &D_800A1640[arg1], &D_800A1658[arg1], values,
                          func_150ADA20() % 3U + 8, func_150ADA20() % 1U + 0xFF,
                          func_150ADA68() * 2000.0f + 2000.0f,
                          (s32)&position, 255, 0, -1, arg2, group);
        }
    }
    return result;
}

/* Call context: effect_destroy: unique active declaration in the allowed source */

void func_150F07E4(Game11C2B0PartHandle *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_a0;
    s32 temp_v1;
    EffectOwner *temp_v0;

    temp_v0 = arg0->unk_60;
    if (arg2 == 0) {
        temp_v1 = arg1->subject.address;
        if ((temp_v1 == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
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
/* Call context: effect_destroy: unique active declaration in the allowed source */

void func_150F088C(FlareBeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_v0;
    s32 first;

    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0) {
        first = arg1->subject.address;
        if ((first == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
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
void func_150F0938(struct127 *actor) {
    func_15160A58(actor, 0x25, &D_800A1674, 2, 0x12C, 4, 0, 0xFF,
                  0, 0xFF, 0, -1, 0, 0, 0xFF, 1);
    func_15160A58(actor, 2, &D_800A1680, 2, 0x12C, 0xD, 0xFF, 0xFF,
                  0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

typedef struct Game11D830EffectPacket {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 kind;
    u8 bytes_42[0x17];
    u8 pad59[3];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    s8 field_6A;
    u8 pad6B;
    f32 scale;
    s8 field_70;
    s8 field_71;
    s8 field_72;
    s8 field_73;
} Game11D830EffectPacket;

void func_15152B38(void *, u8, s32, void *);

void func_150F0A24(void *arg0) {
    Game11D830EffectPacket packet;

    packet.countBase = 9;
    packet.countRange = 6;
    packet.position = *(Vec3f *)arg0;
    packet.sizeBase = 14.88f;
    packet.sizeRange = 14.88f;
    packet.spreadBase = -1.353f;
    packet.spreadRange = 0.71800005f;
    packet.speedBase = 39.0f;
    packet.speedRange = 35.0f;
    packet.yawBase = 0;
    packet.yawRange = 0xFF;
    packet.pitchBase = -0x1F;
    packet.pitchRange = 0x50;
    packet.burstBase = 3;
    packet.burstRange = 4;
    packet.lifeBase = 0x14;
    packet.lifeRange = 0x1E;
    packet.kind = 1;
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
    packet.flags = 0x200005;
    packet.mode = 0x60600;
    packet.duration = 8;
    packet.period = 0x1F;
    packet.repeat = 1;
    packet.field_6A = 0;
    packet.scale = 1.0f;
    packet.field_70 = -1;
    packet.field_71 = 0;
    packet.field_72 = -1;
    packet.field_73 = -1;
    func_15152B38(&packet, 0xFF, 1, arg0);
}
typedef struct Game11D830EffectInitPacket {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 lifetime;
    s32 frame;
    s32 frameSpeed;
    u8 colors[10];
    s16 fadeTime;
    s16 fadeRate;
    s16 field_22;
    f32 scale;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 bytes[6];
    u8 viewMask;
    u8 pad67;
    s16 minSize;
    u8 pad6A[2];
    f32 maxSize;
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
void *memcpy(void *, const void *, u32);

void func_150F0BEC(struct127 *actor) {
    Game11D830EffectInitPacket packet;
    Game11D830SpawnTail tail;
    SpriteEffect *result;
    s32 flags2;
    s32 flags1;

    packet.colors[9] = 0x2B;
    packet.modes = 0x4403;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0x70600;
    packet.lifetime = 0x12C;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0xFF;
    packet.colors[5] = 0xD9;
    packet.colors[6] = 0xA0;
    packet.colors[7] = 0xFF;
    packet.colors[8] = 0xFF;
    packet.halfHeight = 250.0f;
    packet.halfWidth = 250.0f;
    packet.position.x = actor->x_position;
    packet.position.y = actor->y_position;
    packet.position.z = actor->z_position;
    packet.offset = gVectorZero;
    packet.velocity = gVectorZero;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.field_22 = 1;
    packet.gravity = 0.0f;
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
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0;
    tail.actor = actor;
    packet.maxSize = 10000.0f;
    tail.actorKey = actor->unique_id;
    tail.x = 2.0f * func_150ADA68() * 3.1415927f;
    tail.y = 2.0f * func_150ADA68() * 3.1415927f;
    tail.z = 2.0f * func_150ADA68() * 3.1415927f;
    result = func_15130280(&packet, 1, 0, 0x14, 0xFF, 1);
    if (result != 0) {
        memcpy(result + 1, &tail, 0x14);
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_150F0E48(SpriteEffect *arg0, s32 arg1) {
    Game11D830SpawnTail *tail = (Game11D830SpawnTail *)(arg0 + 1);
    struct127 *actor = tail->actor;

    if (actor->unique_id != tail->actorKey) {
        return 0;
    }
    arg0->position.x = actor->x_position;
    arg0->position.y = actor->y_position;
    arg0->position.z = actor->z_position;
    tail->x += 0.263f * gFrameTimeStep;
    tail->y += 0.303f * gFrameTimeStep;
    tail->z += 0.25f * gFrameTimeStep;
    tail->x = math_wrap_two_pi(tail->x);
    tail->y = math_wrap_two_pi(tail->y);
    tail->z = math_wrap_two_pi(tail->z);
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
            effect_destroy(arg0);
        }
    }
}
void *memcpy(void *, const void *, u32);

/* Payload of the timed effect that func_150F10D4 makes. */
typedef struct Game11D830SpawnPacket {
    struct127 *actor;
    u8 actorKey;
    u8 pad5[3];
    f32 field_8;            // sprites due but not made yet
    Vec3f position;         // the actor's, as of the last update
} Game11D830SpawnPacket;

void func_150F10D4(struct127 *actor) {
    Game11D830SpawnPacket packet;
    TimedEffect *temp_v0;

    packet.actor = actor;
    packet.actorKey = actor->unique_id;
    packet.field_8 = 0.0f;
    packet.position.x = actor->x_position;
    packet.position.y = actor->y_position;
    packet.position.z = actor->z_position;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x4C, -1, 0, 0x3A, 0x18, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x18);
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
    state->field_8 += (0.109000005f + func_150ADA68() * 0.284f) * gFrameTimeStep;
    if (state->field_8 > 1.0f) {
        Game11D830SparkTail tail;
        s32 flags2;
        s32 flags1;

        tail.field_C = 0.986372f;
        packet.colors[9] = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x23;
        packet.fadeRate = 7;
        packet.flags = 0x90DE07;
        packet.bytes[0] = 8;
        packet.bytes[1] = 6;
        packet.bytes[2] = 0x20;
        packet.bytes[3] = -1;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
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
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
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
            packet.velocity.x = dx * gFrameTimeStepInverse * 0.333f;
            packet.velocity.y = dy * gFrameTimeStepInverse * 0.333f;
            packet.velocity.z = dz * gFrameTimeStepInverse * 0.333f;
            tail.field_0 = func_150ADA20() & 0xFF;
            tail.field_1 = (u8)(func_150ADA20() & 0xFF);
            tail.field_2 = func_150ADA20() % 5 + 4;
            tail.field_3 = func_150ADA20() % 5 + 4;
            tail.field_4 = func_150ADA68() * 39.0f;
            tail.field_8 = func_150ADA68() * 39.0f;
            packet.gravity = func_150ADA68() * 0.514f + 0.656f;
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
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 514.0f + 404.0f;
            result = func_15130280(&packet, 1, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &tail, 0x10);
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
            effect_destroy(arg0);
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
        effect_destroy(arg0);
    }
}
void *func_15102B38(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150F16DC(struct127 *actor, u8 arg1, u8 arg2, u8 arg3, s32 group) {
    f32 position[3];
    u8 variant;

    if (actor == NULL) {
        return;
    }
    if (arg2 >= 4) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (actor->id == 0x23) {
        variant = 1;
    } else {
        Game11D830Flags flags = D_800A1810;

        if (actor->hiddenParts & flags.bytes[arg1]) {
            return;
        }
        variant = 0;
    }
    if (actor->jointMatrices == NULL) {
        return;
    }
    {
        f32 *inputs[1];
        f32 *outputs[1];

        inputs[0] = &D_800A168C[variant][arg2][arg1].x;
        outputs[0] = position;
        func_15145EA4(inputs, outputs, (s32)&actor->jointMatrices[D_800A180C[variant][arg1]], 1);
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
        light_effect_create(&light, lightPosition, random,
                      255, 255, 255, 255, 0, 0, arg3, group);

        motion.values[1] = (func_150ADA68() * 701.0f + 1925.0f) * 0.001f;
        motion.values[0] = (func_150ADA68() * 1155.0f + 1526.0f) * 0.1f;
        random = func_150ADA20();
        motion.seed = func_150ADA20();
        angle = func_150ADA68();
        func_15102B38((s32)actor, D_800A180C[variant][arg1], &D_800A168C[variant][arg2][arg1],
                      &D_800A174C[variant][arg2][arg1],
                      motion.values, random % 6U + 8, 255,
                      angle * 1877.0f + 2414.0f,
                      (s32)position, 255, 0, -1, arg3, group);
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
    *angle += weight * gFrameTicks;
    scale = ((func_15047C00((f32)*angle * 0.0000958738f) + 1.0f)
             * 0.5f * 0.35000002f) + 0.9f;
    base = arg0->jointMatrices;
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
    increment = gFrameTicks * 0x222;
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
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifetime, lifetimeRange;
    f32 sizeBase, sizeRange, spinRange;
} GameF1D10Burst;

typedef struct GameF1D10ExtendedBurst {
    GameF1D10Burst base;
    f32 chance;
    u8 field40;
    u8 pad41[3];
} GameF1D10ExtendedBurst;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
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

void func_150F1D10(GameF1D10Actor *arg0, u8 arg1, s32 group) {
    Vec3f position;
    f32 scale;

    if (arg0 != NULL) {
        position.x = arg0->position.x;
        position.y = arg0->position.y + 20.0f;
        position.z = arg0->position.z;
        scale = (arg0->unk_14C + arg0->unk_150) * 0.5f;
        func_151D5404(&position, 506.0f, 1013.0f, 0.0009871669f, 15, 20, arg1, group);
        func_151D5334(&position, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, group);
        func_151D5514(&position, arg1, group);
        sound_play((func_150ADA20() & 8) + 0x2B6, 0x7FFF, 0, 0, 0,
                     (s32)position.x, (s32)position.y, (s32)position.z, 4000, 6000);
        func_151D3FF4(&position.x, arg1, group);
        func_151541B8(&position, func_150ADA68() * 4.0f + 12.0f, 1.6409999f,
                     (f32)(func_150ADA20() % 56U + 200), 0.0f, arg1, group);
        {
            GameF1D10ExtendedBurst first;

            first.base.countBase = 3;
            first.base.countRange = 0;
            first.base.position = position;
            first.base.speedBase = 30.0f;
            first.base.speedRange = 20.0f;
            first.base.gravityBase = -1.8550001f;
            first.base.gravityRange = 0.698f;
            first.base.yawBase = 0;
            first.base.yawRange = 255;
            first.base.pitchBase = -0x40;
            first.base.pitchRange = 0x2C;
            first.base.lifetime = 60;
            first.base.lifetimeRange = 20;
            // RULE-EXCEPTION: * 1, the reference multiplies by 1.0 (0x150F1F4C lui $at,0x3F80; 0x150F1F5C mul.s $ft5,$ft4,$fv1); 1.0f * scale folds away and scores 1863
            first.base.sizeBase = 1 * scale;
            // RULE-EXCEPTION: * 0, the reference multiplies by zero (0x150F1F58 mtc1 $zero,$ft0; 0x150F1F68 mul.s $ft1,$ft0,$fv1); 0.0f * scale folds away and scores 1492
            first.base.sizeRange = 0 * scale;
            first.chance = 0.0f;
            first.field40 = 12;
            first.base.spinRange = 8.990001f;
            func_1515080C(&first, D_800A18C0, D_800A18CC, 3, NULL, 0, 0, 1, -1, NULL, 0.0f, 0, 0, arg1, group);
        }
        {
            GameF1D10Burst second;

            second.countBase = 5;
            second.countRange = 3;
            second.position = position;
            second.speedBase = 25.0f;
            second.speedRange = 15.0f;
            second.yawBase = 0;
            second.yawRange = 255;
            second.pitchBase = -0x40;
            second.pitchRange = 30;
            second.lifetime = 70;
            second.lifetimeRange = 20;
            second.gravityBase = -1.2390001f;
            second.gravityRange = 0.37600002f;
            second.sizeBase = 0.503f;
            second.sizeRange = 0.256f;
            second.spinRange = 13.933001f;
            func_15152190(&second, D_800A18D8, D_800A18E0, 2, 0.0f, 0, arg1, group);
        }
    }
}
