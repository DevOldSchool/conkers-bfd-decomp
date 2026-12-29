#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1F3780.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 */

/* Matrix offset and attachment points of the left and right side. No code
 * reads D_800AAB80.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AAB00[2] = { 576, 256 };
const Vec3f D_800AAB08[2] = {
    { 3.0f, -117.0f, 27.0f },
    { -4.0f, -117.0f, 27.0f },
};
const Vec3f D_800AAB20[2] = {
    { 3.0f, -200.0f, 27.0f },
    { -4.0f, -200.0f, 27.0f },
};
const Vec3f D_800AAB38[2] = {
    { -6.0f, -38.0f, 32.0f },
    { 6.0f, -38.0f, 32.0f },
};
const Vec3f D_800AAB50[2] = {
    { -31.0f, -38.0f, 56.0f },
    { 31.0f, -38.0f, 57.0f },
};
const Vec3f D_800AAB68[2] = {
    { 3.0f, 11.0f, 27.0f },
    { -4.0f, 11.0f, 27.0f },
};
const Vec3f D_800AAB80[10] = {
    { 37.780003f, -50.954f, 33.052002f },
    { -37.780003f, -50.954f, 33.052002f },
    { 37.780003f, -80.0f, 33.052002f },
    { -37.780003f, -80.0f, 33.052002f },
    { 45.1012f, 20.005f, 36.368f },
    { -45.1012f, 20.005f, 36.368f },
    { 85.101204f, 20.005f, 36.368f },
    { -85.101204f, 20.005f, 36.368f },
    { 37.780003f, 44.479797f, 33.052002f },
    { -37.780003f, 44.479797f, 33.052002f },
};

f32 random_fraction(void);
s32 actor_animation_is_blending(void *);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 attachment_transform_points(void *, void *, s32, f32 **, f32 **, s32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void twin_gun_muzzle_flash_create(s32, u8, s32, s16, u8, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void gun_project_view_aim(void *, void *, void *, void *, void *, void *, void *, void **, void **, void *);
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *,
                    u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void *twin_gun_fire(Actor *owner, u8 arg1, u8 arg2, void *arg3, s16 part, u8 arg5, s32 group) {
    Vec3f position;
    Vec3f direction;
    Vec3f start;
    Vec3f second;
    Vec3f third;
    Vec3f side;
    Vec3f first;
    Vec3f delta;
    s32 transform;
    s32 matrix;
    void *outA;
    void *outB;
    Vec3f up;

    if (owner == NULL) {
        return NULL;
    }
    if (arg1 >= 2) {
        return NULL;
    }
    if (actor_animation_is_blending(owner) != 0) {
        return NULL;
    }
    actor_use_round(owner);
    if (!arg2) {
        actor_get_aim_vectors(owner, &direction, &side, &up, 0.81100005f);
    }
    matrix = (s32)owner->jointMatrices;
    if (matrix != 0) {
        Vec3f *inputs[5];
        Vec3f *outputs[5];

        transform = D_800AAB00[arg1] + matrix;
        outputs[0] = &position;
        outputs[1] = &first;
        outputs[2] = &delta;
        outputs[3] = &start;
        outputs[4] = &direction;
        inputs[0] = (Vec3f *)&D_800AAB08[arg1];
        inputs[1] = (Vec3f *)&D_800AAB38[arg1];
        inputs[2] = (Vec3f *)&D_800AAB50[arg1];
        inputs[3] = (Vec3f *)&D_800AAB68[arg1];
        inputs[4] = (Vec3f *)D_800AAB20 + arg1;
        if (arg3 != NULL) {
            if (attachment_transform_points(owner, arg3, 0, (f32 **)inputs, (f32 **)outputs, arg2 ? 5 : 4) == 0) {
                return NULL;
            }
        } else {
            matrix_transform_offsets((f32 **)inputs, (f32 **)outputs, transform, arg2 ? 5 : 4);
        }
        delta.x -= first.x;
        delta.y -= first.y;
        delta.z -= first.z;
        if (arg2) {
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
        }
    } else {
        f32 scale;
        f32 sinv;
        f32 cosv;

        if (arg2) {
            return NULL;
        }
        if ((fabsf(direction.x) > 0.0001f) || (fabsf(direction.z) > 0.0001f)) {
            f32 inv = 1.0f / sqrtf((direction.x * direction.x) + (direction.z * direction.z));

            cosv = direction.z * inv;
            sinv = -direction.x * inv;
        } else {
            cosv = 1.0f;
            sinv = 0.0f;
        }
        if (arg1) {
            scale = 34.0f;
        } else {
            scale = -34.0f;
        }
        position.x = owner->x_position + (scale * sinv);
        position.y = owner->y_position + 49.0f;
        position.z = owner->z_position + (scale * cosv);
        start = position;
    }
    gun_project_view_aim(owner, &position, &direction, &side, &up, &second, &third, &outA, &outB, &start);
    if (owner->camera != NULL) {
        Game205C90EffectParams packet;

        packet.flags = 1;
        packet.timer = (random_u32() % 11U) + 11;
        packet.viewMask = 1 << owner->camera->viewIndex;
        packet.strength = (random_u32() % 1U) + 8;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
    if ((owner->jointMatrices != NULL) && ((owner->hiddenViews & 0xF) != 0xF)) {
        s32 mask;
        u32 i;

        if (arg2 || ((gViewLastIndex < 2) && (random_u32() & 1))) {
            muzzle_flash_light_create(&position, arg5, group);
        }
        if ((arg2 || (gViewLastIndex < 2)) && (random_u32() & 1)) {
            shell_casing_create(&first, &delta, transform, owner, 1.0f, arg5, group);
        }
        mask = 1;
        for (i = gEffectViewShift; i > 0; i--) {
            mask |= 1 << i;
        }
        if (arg2 || ((random_u32() & mask) == 0)) {
            twin_gun_muzzle_flash_create((s32)owner, arg1, (s32)&position, part, arg5, group);
        }
    }
    return bullet_create(&start, &direction, (s32)outA, outB, 1, 0, 300.0f, 0.0033333334f,
                         (random_fraction() * 10.0f) + 25.0f, (random_fraction() * 150.0f) + 400.0f, 50.0f,
                         (random_u32() % 156U) + 100, (u8 *)owner, arg2 ? 0 : 1, arg2 ? 0 : 1,
                         arg2 ? 0 : 1, 8, arg2 ? 0 : 1, 1, 0, 0x1A, 0.0f, 0xFF, -1, 0,
                         arg5, group);
}
void func_151C69CC();

void gun_smoke_get_left_hand_position(Actor *arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 0, arg2);
}
void gun_smoke_get_right_hand_position(Actor *arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 1, arg2);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_151C69CC(arg0, arg1, arg2)
Actor *arg0;
s32 arg1;
u8 arg2;
{
    s32 matrixAddress;

    matrixAddress = (s32)arg0->jointMatrices + D_800AAB00[arg2];
    matrix_transform_offset((f32 *)((u8 *)D_800AAB08 + (arg2 * 0xC)), (f32 *)arg1,
                   matrixAddress);
}

typedef struct Game1F3780EffectPacket {
    u8 pad0[8];
    Vec3f position;
    u8 pad14[0x18];
    Vec3f end;
    u8 pad38[0x21];
    u8 count;
    u8 pad5A[0xA];
} Game1F3780EffectPacket;

void slow_bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, u8 *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);
s32 attached_effect_find(void *, s16, void **);

typedef struct Game1F3780EffectState {
    u8 unk_00[0x10];
    Game1F3780EffectPacket packet;
    u8 unk_74;
} Game1F3780EffectState;

typedef struct Game1F3780EffectObject {
    u8 unk_00[0x28];
    Game1F3780EffectState state;
} Game1F3780EffectObject;

typedef struct Game1F3780EffectEntry {
    u8 unk_00[0x10];
    Game1F3780EffectObject *object;
} Game1F3780EffectEntry;


void twin_gun_fire_slow_bullet(Actor *arg0, u8 arg1, u8 arg2, s32 group) {
    Vec3f first;
    Vec3f second;
    Vec3f third;
    s32 transform;

    if (arg0 == NULL) {
        goto end;
    }
    if (arg1 >= 2) {
        goto end;
    }
    if (actor_animation_is_blending(arg0) != 0) {
        goto end;
    }
    actor_use_round(arg0);
    {
        Vec3f *inputs[3];
        Vec3f *outputs[3];
        s32 matrix;

        matrix = (s32)arg0->jointMatrices;
        if (matrix == 0) {
            goto end;
        }
        transform = D_800AAB00[arg1] + matrix;
        inputs[0] = (Vec3f *)&D_800AAB08[arg1];
        inputs[1] = (Vec3f *)&D_800AAB38[arg1];
        inputs[2] = (Vec3f *)&D_800AAB50[arg1];
        outputs[0] = &first;
        outputs[1] = &second;
        outputs[2] = &third;
        matrix_transform_offsets((f32 **)inputs, (f32 **)outputs, transform, 3);
        third.x -= second.x;
        third.y -= second.y;
        third.z -= second.z;
    }
    muzzle_flash_light_create(&first, arg2, group);
    shell_casing_create(&second, &third, transform, arg0, 1.0f, arg2, group);
    twin_gun_muzzle_flash_create((s32)arg0, arg1, (s32)&first, -1, arg2, group);
    {
        Vec3f position;
        Game1F3780EffectEntry *entry;
        Game1F3780EffectState *state;
        Game1F3780EffectPacket *original;

        if (attached_effect_find(arg0->attachedEffects, 0x1B, (void **)&entry) == 0) {
            goto end;
        }
        if (!(entry->object->state.unk_74 & 1)) {
            goto end;
        }
        state = &entry->object->state;
        original = &state->packet;
        if (original->count == 0) {
            goto end;
        }
        if (original->count >= 2) {
            f32 deltaX = original->position.x - first.x;
            f32 deltaY = original->position.y - first.y;
            f32 deltaZ = original->position.z - first.z;

            position.x = deltaX * 1.1f + first.x;
            position.y = deltaY * 1.1f + first.y;
            position.z = deltaZ * 1.1f + first.z;
        } else {
            position = original->position;
        }
        {
            Game1F3780EffectPacket packet;

            packet = *original;
            packet.end = position;
            slow_bullet_create(&first, NULL, 0, 0, 0, (s32)&packet,
                           54.000004f, 0.018518517f, 500.0f, (u8 *)arg0,
                           0, (original->count >= 2) ? 0 : 1, 1, 0, 0x1A, -1, 0, 1, arg2, group);
        }
    }
end:
    return;
}

void twin_gun_muzzle_flash_create(s32 actor, u8 arg1, s32 arg2, s16 part, u8 arg4,
                   s32 group) {
    f32 values[2];
    f32 angle;
    u32 random1;
    u32 random0;

    values[1] = (random_fraction() * 1.001f) + 0.60400003f;
    values[0] = (random_fraction() * 5.9f) + 14.1f;
    random0 = random_u32();
    /* Range form shared with the other muzzle_flash_create callers; here lo == hi == 0xFF. */
    random1 = random_u32();
    angle = random_fraction();
    muzzle_flash_create(actor, (u32)D_800AAB00[arg1] >> 6,
                  (s32)((u8 *)D_800AAB08 + arg1 * 0xC), (s32)((u8 *)D_800AAB20 + arg1 * 0xC), values,
                  (random0 % 4U) + 6,
                  (random1 % 1U) + 0xFF, (angle * 270.0f) + 359.0f,
                  arg2, 0xFF, 0, part, arg4, group);
}
