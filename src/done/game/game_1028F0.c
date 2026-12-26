#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1028F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct Game1028F0FragmentKinds {
    s32 kinds[3];
} Game1028F0FragmentKinds;

/* The three model ids of the fragments that func_150D5A6C spawns, one of each.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1028F0FragmentKinds D_800A0A30 = { { 108, 109, 110 } };

void *memcpy(void *, const void *, u32);
typedef struct Game1028F0D5440Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1028F0D5440Packet;

void func_150D5440(struct127 *owner, u8 arg1, s32 group) {
    Game1028F0D5440Packet packet;
    TimedEffect *temp_v0;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x38, -1, 0, 0x28, 0xC, (s32)arg1, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0xC);
    }
}
typedef struct Game1028F0Effect {
    u8 unk_00;
    u8 group;
    u8 unk_02[0xA];
    u8 unk_0C;
    u8 unk_0D;
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1028F0D5440Packet state;
} Game1028F0Effect;

typedef struct Game1028F0Particle {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 lifetime;
    s32 frame;
    s32 frameSpeed;
    u8 colors[10];
    s16 fadeTime;
    s16 fadeRate;
    s16 unk_22;
    f32 scale;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    u32 flags;
    s32 visibility;
    s8 bytes[6];
    u8 viewMask;
    u8 unk_67;
    s16 minSize;
    u8 unk_6A[2];
    f32 maxSize;
} Game1028F0Particle;

f32 func_150ADA68(void);
#define RAND_RANGE(min, range) ((min) + func_150ADA68() * (range))
void func_1514373C(f32, f32, f32 *, f32 *);

void func_150D54C8(Game1028F0Effect *arg0) {
    Game1028F0D5440Packet *state;
    struct127 *owner;
    Game1028F0Particle particle;
    f32 cosA;
    f32 sinA;
    f32 px;
    f32 pz;
    const Vec3f *wind;
    u8 side;
    f32 t;
    f32 dir;
    f32 speed;
    s32 flags2;
    s32 flags1;

    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->interaction_state == 0 || owner->unique_id != state->type) {
        arg0->unk_0E = -1;
        return;
    }
    if (owner->heightAboveGround < 8.0f && (owner->groundMaterial & 0x1F) == 0xE) {
        state->value += RAND_RANGE(3.0000002f, 1) * gFrameTimeStep;
        if (state->value > 1.0f) {
            if (func_1515C0F8((struct Game1890A0State *)owner, (u8 **)&wind) == 0) {
                wind = &gVectorZero;
            }
            func_1514373C(owner->yaw * 0.017453292f, 1.0f, &sinA, &cosA);
            px = cosA;
            pz = -sinA;
            particle.colors[9] = 0x28;
            particle.modes = 0x2203;
            particle.geometrySet = 0x200005;
            particle.colors[0] = 0xFF;
            particle.colors[1] = 0xFF;
            particle.colors[2] = 0xFF;
            particle.colors[3] = 0xFF;
            particle.colors[4] = 0xFF;
            particle.colors[5] = 0xFF;
            particle.colors[6] = 0xFF;
            particle.geometryClear = 0;
            particle.frame = 0;
            particle.frameSpeed = 0;
            particle.colors[8] = 0xFF;
            particle.fadeTime = 5;
            particle.fadeRate = 0x33;
            particle.unk_22 = 1;
            particle.flags = 0x84C207;
            particle.bytes[0] = 6;
            particle.bytes[1] = 8;
            particle.bytes[2] = -1;
            particle.bytes[3] = -1;
            particle.bytes[4] = -1;
            particle.bytes[5] = 0;
            particle.visibility = 0;
            particle.viewMask = 0xFF;
            particle.scale = 1.0f;
            particle.offset.x = 0.0f;
            particle.offset.y = 0.0f;
            particle.offset.z = 0.0f;
            for (;;) {
                side = func_150ADA20() & 1;
                t = func_150ADA68();
                speed = RAND_RANGE(6.0000005f, 2.907f);
                if (side) {
                    dir = 35.0f;
                } else {
                    dir = -35.0f;
                }
                particle.position.x = owner->x_position + px * dir - sinA * 180.0f * 0.5f + sinA * 180.0f * t;
                particle.position.y = owner->groundY;
                particle.position.z = owner->z_position + pz * dir - cosA * 180.0f * 0.5f + cosA * 180.0f * t;
                particle.velocity.x = (side ? speed : -speed) * px - wind->x * 0.564f;
                particle.velocity.y = 3.1560001f * speed;
                particle.velocity.z = (side ? speed : -speed) * pz - wind->z * 0.564f;
                particle.lifetime = func_150ADA20() % 10U + 0x1F;
                particle.colors[7] = func_150ADA20() % 76U + 0xB4;
                particle.halfWidth = particle.halfHeight = RAND_RANGE(111.0f, 364.0f);
                particle.gravity = RAND_RANGE(-2.111f, 0.157f);
                particle.flags &= ~0xC0;
                flags2 = (func_150ADA20() & 1) ? 0x80 : 0;
                flags1 = (func_150ADA20() & 1) ? 0x40 : 0;
                particle.flags |= flags1 | flags2;
                func_15130280(&particle, 1, NULL, 0, arg0->unk_0C, arg0->group);
                state->value -= 1.0f;
                if (!(state->value > 1.0f)) {
                    break;
                }
            }
        }
    }
}
void func_150D596C(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game1028F0D5440Packet *state;
    struct127 *other;

    state = (Game1028F0D5440Packet *)(arg0 + 1);
    if ((arg2 == 0) || (arg2 == 0x2F) || (arg2 == 3)) {
        other = arg1->subject.actor;
        if ((other == state->owner) || (arg1->unk_04.key == state->type)) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (state->owner == arg1->subject.actor) {
            state->owner = arg1->unk_04.actor;
            state->type = arg1->unk_09;
        } else if (state->owner == arg1->unk_04.actor) {
            state->owner = arg1->subject.actor;
            state->type = arg1->unk_08;
        }
    }
}
void func_150D5A2C(void *arg0) {
    func_1514933C(arg0);
}
void func_150D5A4C(void *arg0) {
    func_15149368(arg0);
}
typedef struct Game1028F0HitInfo {
    s16 unk_00;
    u8 unk_02[0x11];
    u8 hit;
} Game1028F0HitInfo;

typedef struct Game1028F0Fragment {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 unk_56;
    u8 callbackSet;
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 unk_64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 unk_67;
    u8 matrixCallback;
    u8 drawCallback;
    u8 unk_6A;
    u8 unk_6B;
    void *owner;
    u8 actorKey;
    s16 fadeTime;
    s16 fadeRate;
    s32 soundHandle;
} Game1028F0Fragment;

s32 actor_get_fragment_effect_profile_index(void *);
void func_10010630(u16, void *, s32, s32, s32);
void func_15145A50(u8 *);
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);
s32 func_15144E80(void *, void *, void *, void *);
s32 func_15146078(f32 *, Vec3f *, Vec3f *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_151C0360(s32, s32, u8, s32);
void func_150D6388(f32 *, u8, s32);
void func_150D6434(s32, u8, s32);
void func_150D65F0(s32, s32, u8, s32);
void func_150D66A4(u8, u8, s32);

void func_150D5A6C(struct127 *owner, u8 arg1, s32 group) {
    Vec3f pos;
    Vec3f delta;
    Vec3f hitPos;
    Game1028F0HitInfo info;
    f32 magnitude;
    f32 inverse;
    s32 surface;
    s32 kind;
    f32 dist;
    Vec3f normal;
    Vec3f axisA;
    Vec3f axisB;
    s32 found;
    Game1028F0Fragment spawn;
    f32 magnitudeA;
    f32 inverseA;
    f32 magnitudeB;
    f32 inverseB;
    f32 magnitudeN;
    f32 inverseN;
    Game1028F0FragmentKinds types;

    info.hit = 0;
    pos.x = owner->x_position;
    pos.y = owner->y_position + 50.0f;
    pos.z = owner->z_position;
    delta.x = owner->x_position - owner->old_x_position;
    delta.y = owner->y_position - owner->old_y_position;
    delta.z = owner->z_position - owner->old_z_position;
    kind = actor_get_fragment_effect_profile_index(owner);
    if (kind == 0x63) {
        return;
    }
    if ((owner->groundMaterial & 0x1F) == 0xE) {
        func_10010630(0x434, owner, 0x7D00, 0x2BC, 0x7D0);
    } else {
        func_10010630(0x4C8, owner, -0x7D00, 0x2BC, 0x7D0);
    }
    func_10010630((func_150ADA20() & 1) + 0x2B6, owner, 0x7D00, 0x3E8, 0xBB8);
    func_10010630((func_150ADA20() & 3) + 0x2B1, owner, 0x7D00, 0x2BC, 0x7D0);
    func_151C05A4(&pos.x, arg1, group);
    func_151C05F0(&pos.x, arg1, group);
    func_15145A50((u8 *)owner);
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    found = vector_normalize(&delta, &delta, &magnitude, &inverse) ? 1 : 0;
    if (found != 0) {
        // RULE-EXCEPTION: block, declaring func_150AC9C0 here opens a -g3 block that keeps mtc1 $zero,$f20 at 0x150D5C34 ahead of the call; the file-scope prototype scores 589
        s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

        if (func_150AC9C0(owner->old_x_position, owner->old_y_position, owner->old_z_position,
                          delta.x, delta.y, delta.z, NULL, &info.unk_00, &hitPos.x, &hitPos.y,
                          &hitPos.z, &dist, NULL, &surface, 0.0f) != 0 && dist < 397.0f) {
            info.hit = 1;
        }
    }
    // RULE-EXCEPTION: block, fallback is block-scoped from here; a function-scope fallback scores 815 (0x150D5C30 mtc1 $zero,$f20 becomes lbu $t4,0x19B($sp))
    {
        s32 fallback;

        fallback = 1;
        if (info.hit != 0) {
            fallback = 0;
            if (func_15144E80(&info, &axisA, &axisB, &normal) != 0) {
                // RULE-EXCEPTION: block, declaring func_15144A74 here closes a -g3 block after the negation, leaving the nop in the delay slot of b at 0x150D5D68; the file-scope prototype scores 265
                f32 func_15144A74(Vec3f *, Vec3f *);

                vector_normalize(&axisA, &axisA, &magnitudeA, &inverseA);
                vector_normalize(&axisB, &axisB, &magnitudeB, &inverseB);
                vector_normalize(&normal, &normal, &magnitudeN, &inverseN);
                if (func_15144A74(&normal, &delta) > 0.0f) {
                    normal.x = -normal.x;
                    normal.y = -normal.y;
                    normal.z = -normal.z;
                }
            } else {
                fallback = 1;
            }
        }
        if (fallback != 0) {
            if (found != 0) {
                normal.x = -delta.x;
                normal.y = -delta.y;
                normal.z = -delta.z;
                func_15146078(&normal.x, &axisA, &axisB);
            } else {
                normal.x = 0.0f;
                normal.z = 0.0f;
                axisA.y = 0.0f;
                axisA.z = 0.0f;
                axisB.x = 0.0f;
                axisB.y = 0.0f;
                normal.y = 1.0f;
                axisA.x = 1.0f;
                axisB.z = 1.0f;
            }
        }
        spawn.unk_00 = 1.0f;
        spawn.unk_04 = 1.0f;
        normal.x *= 1000.0f;
        normal.y *= 1000.0f;
        normal.z *= 1000.0f;
        spawn.unk_08 = owner->xz_scale;
        spawn.unk_0C = owner->y_scale;
        spawn.scale.x = 1.0f;
        spawn.scale.y = 1.0f;
        spawn.scale.z = 1.0f;
        spawn.position = pos;
        spawn.flags = 0x21E8;
        spawn.callbackSet = 0;
        spawn.visibility = 0;
        spawn.alpha = 0xFF;
        spawn.updateCallback = 8;
        spawn.updateCallback2 = 0;
        spawn.groundCallback = 0;
        spawn.unk_64 = 0;
        spawn.wallCallback = 0;
        spawn.expiredCallback = 0;
        spawn.unk_67 = 0;
        spawn.matrixCallback = 2;
        spawn.unk_6A = 1;
        spawn.owner = owner;
        spawn.actorKey = owner->unique_id;
        spawn.soundHandle = 0;
        spawn.rotationSpeedY = 0.0f;
        // RULE-EXCEPTION: block, the loop locals' block starts at the types copy so lui $t5,%hi(D_800A0A30) stays after sb $t8,0x140($sp) at 0x150D5EC8; one block from fallback = 1 scores 120, starting it at spawn.fadeTime or the first loop scores 180/300
        {
            f32 second;
            f32 first;
            s32 j;
            f32 speed;
            f32 second2;
            f32 first2;
            s32 i;
            types = D_800A0A30;
            spawn.fadeTime = 12;
            spawn.fadeRate = 21;
            for (j = 0; j < 3; j++) {
                speed = func_150ADA68() * 0.0132f + 0.0298f;
                math_polar_to_xy(func_150ADA20() & 0xFF, func_150ADA68() * 759.0f, &first, &second);
                spawn.velocity.x = (axisA.x * first + axisB.x * second + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first + axisB.y * second + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first + axisB.z * second + normal.z) * speed;
                spawn.angles.x = func_150ADA68() * 360.0f;
                spawn.angles.y = func_150ADA68() * 360.0f;
                spawn.angles.z = func_150ADA68() * 360.0f;
                spawn.rotationSpeedX = func_150ADA68() * 38.444f + -19.222f;
                spawn.rotationSpeedZ = func_150ADA68() * 38.444f + -19.222f;
                spawn.gravity = func_150ADA68() * 0.648f + -1.3970001f;
                spawn.timer = func_150ADA20() % 21 + 30;
                spawn.unk_56 = types.kinds[j];
                func_15132A4C(&spawn, 0, 0, 0, arg1, group);
            }
            spawn.fadeTime = 12;
            spawn.fadeRate = 21;
            for (i = 2; i < D_800A3F14[kind]; i++) {
                speed = func_150ADA68() * 0.02f + 0.0052f;
                math_polar_to_xy(func_150ADA20() & 0xFF, func_150ADA68() * 723.0f, &first2, &second2);
                spawn.velocity.x = (axisA.x * first2 + axisB.x * second2 + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first2 + axisB.y * second2 + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first2 + axisB.z * second2 + normal.z) * speed;
                spawn.angles.x = func_150ADA68() * 360.0f;
                spawn.angles.y = func_150ADA68() * 360.0f;
                spawn.angles.z = func_150ADA68() * 360.0f;
                spawn.rotationSpeedX = func_150ADA68() * 40.45f + -20.225f;
                spawn.rotationSpeedZ = func_150ADA68() * 40.45f + -20.225f;
                spawn.gravity = func_150ADA68() * 0.62600005f + -1.0890001f;
                spawn.timer = func_150ADA20() % 41 + 40;
                spawn.unk_56 = D_80089A20[kind][i];
                func_15132A4C(&spawn, 0, 0, 0, arg1, group);
            }
            if (owner->camera != NULL && gViewLastIndex <= 0) {
                func_150D66A4(owner->camera->viewIndex, arg1, group);
            }
            if (info.hit != 0 && owner->camera != NULL) {
                if ((surface & 0x1F) == 0xE) {
                    func_150D65F0((s32)&info, (s32)&hitPos, arg1, group);
                } else {
                    func_151C0360((s32)&info, (s32)&hitPos, arg1, group);
                }
            }
            func_150D6434((s32)&pos, arg1, group);
            func_150D6388(&pos.x, arg1, group);
        }
    }
}
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
f32 func_150ADA68();

void func_150D6388(f32 *arg0, u8 arg1, s32 group) {
    struct {
        f32 value;
        u32 random;
    } locals;

    locals.value = func_150ADA68();
    locals.random = func_150ADA20();
    func_151541B8(arg0, (locals.value * 4.0f) + 15.0f, 1.37457f,
                 (f32)((locals.random % 56U) + 0xC8), 0.0f, arg1, group);
}
void *func_15154884(void *, f32, f32, f32, u8, s32);

void func_150D6434(s32 arg0, u8 arg1, s32 group) {
    f32 rand3;
    f32 rand2;
    f32 rand1;

    rand1 = func_150ADA68();
    rand2 = func_150ADA68();
    rand3 = func_150ADA68();
    func_15154884((void *)arg0, (rand1 * 3.0f) + 8.0f,
                  (rand2 * 0.40300003f) + 1.3050001f,
                  (rand3 * 50.0f) + 100.0f, arg1, group);
}

void func_150D64E8(ParticleSpreadConfig *arg0, f32 *arg1) {
    arg0->streamCountBase = 6;
    arg0->streamCountRange = 3;
    *arg1 = 1263.0f;
    arg0->speedBase = (f32) 0.089999996f;
    arg0->speedRange = (f32) 0.030299999f;
    arg0->sizeBase = 150.0f;
    arg0->sizeRange = 105.0f;
    arg0->growthBase = 396.0f;
    arg0->growthRange = 612.0f;
    arg0->countBase = 4;
    arg0->countRange = 3;
    arg0->scatterRadius = 25.0f;
    arg0->damping = (f32) 0.81200004f;
    arg0->gravityBase = -2.0f;
    arg0->gravityRange = (f32) 1.618f;
    arg0->lifeBase = 0x14;
    arg0->lifeRange = 0x1E;
    arg0->alphaBase = 0x64;
    arg0->alphaRange = 0x64;
    arg0->fadeSteps = 0xC;
    arg0->trackSteps = 0x14;
    if ((gViewLastIndex >= 2) || (D_8008FD8C >= 8)) {
        arg0->callbackIndex = -1;
        return;
    }
    arg0->callbackIndex = 0;
}
void *func_151A5D58(f32, u8, s32, f32 *, s16, u8, u8, u8, s32);

void func_150D65F0(s32 arg0, s32 arg1, u8 arg2, s32 group) {
    struct {
        f32 value;
        u32 random_value;
        u32 final_random;
    } locals;

    locals.value = func_150ADA68();
    locals.random_value = func_150ADA20();
    locals.final_random = func_150ADA20();
    func_151A5D58((locals.value * 100.0f) + 150.0f,
                  (locals.random_value % 71U) + 0x82,
                  arg0, (f32 *)arg1, (locals.final_random % 31U) + 0x32,
                  0, 1, (u32)arg2, group);
}
void func_15182670(u8, u8, u8, s32, s16, u8, u8, s32);

void func_150D66A4(u8 arg0, u8 arg1, s32 group) {
    u32 time;
    u32 value;

    value = func_150ADA20();
    time = func_150ADA20();
    func_15182670(0xFF, 0xFF, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 6U) + 0x19, (s32) arg0, (s32) arg1, group);
}
