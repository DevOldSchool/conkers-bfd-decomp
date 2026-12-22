#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1104D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

typedef struct Game1104D0Blob {
    s16 value[9];
} Game1104D0Blob;

typedef struct Game1104D0Anchor {
    s32 active;
    u8 pad4[0x10];
    Vec3f position;
} Game1104D0Anchor;

typedef struct Game1104D0Slot {
    EffectLink link;
    u8 unk_0C;
    u8 pad0D[3];
    f32 x;
    f32 y;
    f32 z;
    f32 target[3];
    f32 direction[3];
    f32 speed;
    f32 initialY;
    struct Game1104D0Anchor *flags;
    s32 owner;
    s32 zero44;
    u8 index;
    u8 pad49;
    s16 sound;
    f32 motion[3];
    Game1104D0Blob blob;
    u8 pad6A[2];
    s32 zero6C;
    u8 zero70;
    u8 zero71;
    u8 pad72[2];
    s32 zero74;
    Vec3f *reference;
    s16 kind;
} Game1104D0Slot;

extern struct Game1104D0Slot *D_800D99D0[8];

void *func_150E3020(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, f32 arg7, s32 arg8,
                   f32 arg9, f32 arg10, f32 arg11, s32 arg12, s16 arg13) {
    Game1104D0Slot *object;
    f32 y;
    s32 i;

    object = func_15167A68(0x27, 0, 0x80, 1, 0xFF, 1);
    if (object == NULL) {
        return NULL;
    }
    object->motion[0] = 0.0f;
    object->motion[1] = 0.0f;
    object->motion[2] = -10000.0f;
    object->zero6C = 0;
    object->zero70 = 0;
    object->zero71 = 0;
    object->zero74 = 0;
    object->kind = arg13;
    object->reference = (Vec3f *)arg12;
    object->x = arg0;
    object->y = y = arg1;
    object->z = arg2;
    object->target[0] = arg3;
    object->target[1] = arg4;
    object->target[2] = arg5;
    object->direction[0] = arg9;
    object->direction[1] = arg10;
    object->direction[2] = arg11;
    object->speed = arg7;
    object->initialY = y;
    object->flags = (Game1104D0Anchor *)arg8;
    object->owner = arg6;
    object->zero44 = 0;
    object->sound = 0;
    for (i = 0; i < 8; i++) {
        if (D_800D99D0[i] == NULL) {
            D_800D99D0[i] = object;
            object->index = i;
            return object;
        }
    }
    object->index = 0;
    return object;
}
/* Call context: func_150AD9A0: unique active project prototype */
s32 func_150AD9A0(s32, s32, s32);
void *func_150E3020(s32, s32, s32, s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s16); /* extern */

s32 func_150E3208(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    void *temp_v0;

    temp_v0 = func_150E3020(arg0, arg1, arg2, arg3, arg4, arg5, arg6, (f32) func_150AD9A0(arg0 - arg3, arg1 - arg4, arg2 - arg5) / (f32) arg7, 0, 0.0f, 0.0f, 0.0f, 0, -0x63);
    if (temp_v0 != 0) {
        return *(u8 *)((u8 *)temp_v0 + 0x48) + 1;
    }
    return 0;
}
/* Call context: func_150E3020: unique active project prototype */
void * func_150E3020(s32, s32, s32, s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s16);

s32 func_150E32D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    void *temp_v0;

    temp_v0 = func_150E3020(arg0, arg1, arg2, 0, 0, 0, arg4, arg5, arg3, 0.0f, 0.0f, 0.0f, 0, -0x63);
    if (temp_v0 != 0) {
        return *(u8 *)((u8 *)temp_v0 + 0x48) + 1;
    }
    return 0;
}
/* Call context: func_150E3020: unique active project prototype */

void func_150E3340(void *arg0, void *arg1, s32 arg2, s16 arg3) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;

    temp_a0 = *(s32 *)((u8 *)arg1 + 0);
    temp_a1 = *(s32 *)((u8 *)arg1 + 4);
    temp_a2 = *(s32 *)((u8 *)arg1 + 8);
    func_150E3020(temp_a0, temp_a1, temp_a2, temp_a0, temp_a1, temp_a2, 0x1A, 10.0f, 0, *(f32 *)((u8 *)arg0 + 0), *(f32 *)((u8 *)arg0 + 4), *(f32 *)((u8 *)arg0 + 8), arg2, (s32) arg3);
}
void func_1000E7A0(s32, s32);

s32 func_150E33CC(s32 arg0, s32 arg1, void **arg2, s32 arg3) {
    if (*arg2 == NULL) {
        return 1;
    }
    func_1000E7A0(2, (s32)*arg2);
    return 0;
}
s32 func_150E33CC(s32, s32, void **, s32);

s32 func_150E3414(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8) {
    void *temp_v0;

    temp_v0 = func_150E3020(arg3, arg4, arg5, 0, 0, 0, arg7, arg8, arg6,
                            (f32) arg0, (f32) arg1, (f32) arg2, 0, -0x63);
    if (temp_v0 != 0) {
        *(s16 *)((u8 *)temp_v0 + 0x4A) = func_1000FA64(
            0x2D0, (s16) arg0, (s16) arg1, (s16) arg2,
            0x5DC0, 0x1770, 0x3E8, (void *)func_150E33CC, 0, 0, 0, 0);
        return *(u8 *)((u8 *)temp_v0 + 0x48) + 1;
    }
    return 0;
}

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);

void func_150E3514(u8 *arg0) {
    Game1104D0Slot **slot;
    u16 handle;
    u8 index;

    index = arg0[0x48];
    if ((s32) index >= 0) {
        slot = &D_800D99D0[index];
        if (arg0 == (u8 *) *slot) {
            *slot = 0;
        }
    }
    handle = *(u16 *) (arg0 + 0x4A);
    if (handle != 0) {
        func_100111C8(handle);
        *(u16 *) (arg0 + 0x4A) = 0;
        func_10010F88(0x2D7, 0x5DC0, 0, 0, 0,
                      (s32) *(f32 *) (arg0 + 0x28),
                      (s32) *(f32 *) (arg0 + 0x2C),
                      (s32) *(f32 *) (arg0 + 0x30),
                      0x3E8, 0x1770);
    }
    func_1516972C(arg0);
}
extern EffectLink *D_800DCE50[2][104];
extern EffectLink *D_800DD198[6];

void func_150E35DC(s32 arg0) {
    EffectLink *(*block)[104];
    EffectLink *(*end)[104];

    arg0 -= 1;
    for (block = D_800DCE50, end = D_800DCE50 + 2; block != end; block++) {
        Game1104D0Slot *node = (Game1104D0Slot *)(*block)[39];

        D_800DD190 += 1;
        while (node != 0) {
            D_800DD198[D_800DD190] = node->link.next;
            if ((arg0 == -1) || (arg0 == node->index)) {
                func_150E3514((u8 *)node);
            }
            node = (Game1104D0Slot *)D_800DD198[D_800DD190];
        }
        D_800DD190 -= 1;
    }
}

void func_150E36BC(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    Game1104D0Slot *slot;

    arg0--;
    if ((arg0 >= 0) && (arg0 < 8)) {
        slot = D_800D99D0[arg0];
        if ((slot != 0) && (slot->link.type == 0x27)) {
            *arg1 = (s32) slot->x;
            *arg2 = (s32) slot->y;
            *arg3 = (s32) slot->z;
        }
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_150ADA68(void);
s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *,
                    u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
void func_15103254(s32, s32, f32, Vec3f *, s32, s32, s32);


typedef struct Game1104D0Particle {
    s32 zero;
    f32 length;
    Vec3f position0;
    Vec3f position1;
    Vec3f position2;
    Vec3f start;
    Vec3f direction;
    Game1104D0Blob blob;
    s16 zero56;
    u8 zero58;
    u8 one59;
    u8 zero5A;
    u8 pad5B;
    s32 extra;
    s32 flags;
    s32 unused64;
    s32 unused68;
} Game1104D0Particle;

void func_150E3738(void *arg0) {
    Game1104D0Slot *slot = arg0;
    Vec3f origin;
    Vec3f next;
    Vec3f delta;
    Vec3f step;
    f32 distance;
    f32 speed;
    f32 t;
    u32 r2;
    Vec3f spawn;
    Vec3f ground;
    s32 spawned;
    Vec3f start;
    Vec3f direction;
    f32 length;

    spawned = 0;
    if (slot->kind != -0x63) {
        slot->kind -= D_800BE9E4;
        if (slot->kind < 0) {
            func_150E3514((u8 *)slot);
        }
    }
    origin = *(Vec3f *)&slot->x;
    if (slot->flags != NULL) {
        if (slot->flags->active == 0) {
            func_150E3514((u8 *)slot);
            return;
        }
        slot->target[0] = slot->flags->position.x;
        slot->target[1] = slot->flags->position.y;
        slot->target[2] = slot->flags->position.z;
    } else if (slot->reference != NULL) {
        slot->target[0] = slot->reference->x;
        slot->target[1] = slot->reference->y;
        slot->target[2] = slot->reference->z;
    }
    delta.x = slot->target[0] - slot->x;
    delta.y = slot->target[1] - slot->y;
    delta.z = slot->target[2] - slot->z;
    distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    speed = slot->speed * D_800BE9E4;
    if (slot->reference == 0) {
        if (slot->zero44 == 0) {
            if (distance <= speed) {
                if (slot->flags != 0) {
                    slot->zero44 = 0x1E;
                    slot->flags = NULL;
                    slot->target[0] += delta.x * 500.0f;
                    slot->target[1] += delta.y * 500.0f;
                    slot->target[2] += delta.z * 500.0f;
                } else {
                    func_150E3514((u8 *)slot);
                    return;
                }
            }
        } else {
            slot->zero44 -= D_800BE9E4;
            if (slot->zero44 <= 0) {
                func_150E3514((u8 *)slot);
                return;
            }
        }
    }
    if (distance != 0.0f) {
        f32 ratio = speed / distance;

        step.x = ratio * delta.x;
        step.y = ratio * delta.y;
        step.z = ratio * delta.z;
        next.x = origin.x + step.x;
        next.y = origin.y + step.y;
        next.z = origin.z + step.z;
    } else {
        next = *(Vec3f *)slot->target;
        step = delta;
    }
    *(Vec3f *)&slot->x = next;
    slot->motion[0] += (526.0f + func_150ADA68() * 1228.0f) * 0.001f * D_800BE9A4;
    while (slot->motion[0] > 1.0f) {
        start = *(Vec3f *)slot->direction;
        {
            f32 offsetZ;
            f32 offsetX;

            t = func_150ADA68();
            func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * 129.0f, &offsetX, &offsetZ);
            spawn.x = t * step.x + origin.x + offsetX;
            spawn.y = t * step.y + origin.y + 200.0f;
            spawn.z = t * step.z + origin.z + offsetZ;
        }
        ground = spawn;
        if (func_15046C80(&spawn, 0, spawn.y - 1000.0f, (Game71820Hit *)&slot->motion[2]) != 0) {
            ground.y = slot->motion[2];
        }
        direction.x = ground.x - start.x;
        direction.y = ground.y - start.y;
        direction.z = ground.z - start.z;
        {
            f32 inverse;
            Game1104D0Particle particle;
            f32 rnd;
            f32 u;

            if (func_15145128(&direction, &direction, &length, &inverse) != 0) {
                rnd = func_150ADA68() * D_800BE9A4;
                start.x += direction.x * (190.0f * rnd);
                start.y += direction.y * (190.0f * rnd);
                start.z += direction.z * (190.0f * rnd);
                length -= 190.0f * rnd;
            }
            particle.zero = 0;
            particle.length = length;
            particle.position0 = ground;
            particle.position1 = ground;
            particle.position2 = ground;
            particle.start = start;
            particle.direction = direction;
            particle.blob = slot->blob;
            particle.zero56 = 0;
            particle.zero58 = 0;
            particle.one59 = 1;
            particle.zero5A = 0;
            if (slot->zero71 == 2 || slot->zero71 == 3) {
                particle.extra = slot->zero74;
            } else {
                particle.extra = 0;
            }
            particle.flags = slot->zero6C;
            u = func_150ADA68();
            t = func_150ADA68();
            r2 = func_150ADA20();
            if (func_151C229C(&start, NULL, 0, NULL, 0, &particle, 190.0f, 1.0f / 190.0f, u * 50.0f + 10.0f,
                              t * 191.0f + 160.0f, 80.0f, r2 % 176 + 80, 0, 0, 0, 0, 0, 0, 1, (spawned != 0 || slot->reference != 0) ? 2 : 1,
                              slot->owner, 0.0f, 0xFF, -1, 0, slot->unk_0C, slot->link.group) != 0) {
                spawned = 1;
            }
        }
        slot->motion[0] -= 1.0f;
    }
    if (slot->reference == 0) {
        slot->motion[1] += (56.0f + func_150ADA68() * 235.0f) * 0.001f * D_800BE9A4;
        while (slot->motion[1] > 1.0f) {
            r2 = func_150ADA20();
            func_15103254((s16)((r2 & 3) + 6), (u8)(func_150ADA20() % 156 + 100), func_150ADA68() * 1548.0f + 1093.0f,
                          (Vec3f *)slot->direction, 0xFF, slot->unk_0C, slot->link.group);
            slot->motion[1] -= 1.0f;
        }
    }
}
