#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_14C3F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_complete_11ef40.md
 */

typedef struct {
    f32 x, y, z, radius, angle, dx, dz;
    s16 timer;
    u8 pad1E[6];
} Game11EF40Motion;

s32 memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
f32 cosf(f32);
f32 sinf(f32);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1511EF40(PlacedObject *arg0) {
    Actor *player;
    f32 x, y, z, angle;
    Game11EF40Motion *motion;
    Camera *actor;
    f32 dx;

    if (arg0->unk_7C.p == NULL) {
        motion = arg0->unk_7C.p = (Game11EF40Motion *)memory_alloc(0x24, 1, 0, 0);
        bzero(motion, 0x24);
    } else {
        motion = arg0->unk_7C.p;
    }
    if (motion->timer > 0) {
        motion->timer -= gFrameTicks;
        if (motion->timer <= 0) {
            actor = &gCameras[arg0->unk_84.w];
            camera_restore_mode(actor, CAMERA_SLOT_CUTSCENE);
        }
    }
    if (arg0->unk_80.w == 1) {
        player = &gActors[arg0->unk_84.w];
        arg0->x = (s32)player->x_position;
        arg0->y = (s16)player->y_position + 100;
        arg0->z = (s32)player->z_position;
        path_node_get_position(path_node_find_index_by_id(0x28), &x, &y, &z);
        motion->dx = (x - player->x_position) * 0.5f;
        dx = motion->dx;
        motion->dz = (z - player->z_position) * 0.5f;
        angle = motion->dz;
        motion->x = player->x_position + dx;
        motion->y = player->y_position + 100.0f;
        motion->z = player->z_position + angle;
        motion->radius = sqrtf(dx * dx + angle * angle);
        motion->angle = -90.0f;
        arg0->unk_80.w = 2;
        return;
    }
    if (arg0->unk_80.w == 2) {
        if (gViewLastIndex >= arg0->unk_84.w) {
            actor = &gCameras[arg0->unk_84.w];
            if (actor->movementMode != 0x400000) {
                camera_save_mode(actor, 0x400000, 0, actor->angleOffsetPreset, CAMERA_SLOT_CUTSCENE);
            }
            actor->lookAt.x = arg0->x;
            actor->lookAt.y = arg0->y;
            actor->lookAt.z = arg0->z;
            actor->focus = actor->lookAt;
            actor->position.x = 0.0f;
            actor->position.z = 0.0f;
            actor->position.y = 300.0f;
            motion->timer = 60;
        }
        angle = (motion->angle * 3.1415927f) / 180.0f;
        arg0->y = (s32)(cosf(angle) * motion->radius + motion->y);
        dx = sinf(angle);
        arg0->x = (s32)(motion->x + motion->dx * dx);
        arg0->z = (s32)(motion->z + motion->dz * dx);
        motion->angle += (f32)gFrameTicks;
        if (motion->angle > 90.0f) {
            motion->angle = 90.0f;
            arg0->unk_80.w = 0;
            arg0->disabled = 1;
            if (gViewLastIndex >= arg0->unk_84.w) camera_restore_mode(actor, CAMERA_SLOT_CUTSCENE);
        }
    }
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform();

void func_1511F31C(PlacedObject *arg0) {
    u8 transform[0x48];
    f32 x;
    f32 y;
    f32 z;
    PlacedObject *object;
    u16 type;

    type = arg0->settings.h[1];
    if ((arg0->modelIndex == 0x8005) && (gLevel == LEVEL_W1_POO_BOSS)) {
        object = placed_object_find_by_id(type);
        if (object != 0) {
            placed_object_build_transform(transform, object);
            matrix_transform_point(transform, -3.0f, 223.0f, 549.0f, &x, &y, &z);
            arg0->x = (s16)(s32)x;
            arg0->y = (s16)(s32)y;
            arg0->z = (s16)(s32)z;
        }
    }
}

void func_1511F3E8(PlacedObject *arg0) {
    s32 temp_t2;
    s32 temp_v1;

    if (arg0->unk_7C.w == 0) {
        temp_t2 = arg0->settings.w;
        arg0->unk_80.w = (s32) (((temp_t2 >> 0x10) & 0xFFFF) * 0x3C);
        arg0->unk_7C.w = 1;
    }
    temp_t2 = arg0->settings.w;
    temp_v1 = arg0->unk_80.w;
    temp_t2 = (temp_t2 & 0xFFFF) * 0x3C;
    if (temp_v1 != 0) {
        if (gFrameTicks < temp_v1) {
            arg0->unk_80.w = (s32) (temp_v1 - gFrameTicks);
            return;
        }
        arg0->unk_80.w = 0;
        arg0->unk_84.w = temp_t2;
        return;
    }
    if (gFrameTicks < arg0->unk_84.w) {
        arg0->unk_84.w -= gFrameTicks;
        arg0->alpha = ((arg0->unk_84.w * 0xFF) / temp_t2);
        return;
    }
    arg0->disabled = 1;
}
typedef struct Game14C3F0Entry {
    u8 unk_00[0x10];
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x1C];
    f32 unk_30;
    u8 unk_34[8];
    s32 unk_3C;
    u8 unk_40[0x33];
    u8 unk_73;
    u8 unk_74[8];
    s32 unk_7C;
    s32 unk_80;
    s32 unk_84;
    u8 unk_88[0x18];
} Game14C3F0Entry;

void func_1511F4D0(Game14C3F0Entry *arg0) {
    s32 state;
    s32 scale;
    s32 low;
    s32 high;
    s32 temp;
    s32 reversed;
    s32 offset;
    s32 base[2];

    state = arg0->unk_73 & 3;
    reversed = arg0->unk_73 & 4;
    if (reversed == 4) {
        if (state == 2) {
            state = 0;
        } else if (state == 1) {
            state = 3;
        }
    }
    scale = arg0->unk_3C;
    scale *= arg0->unk_30;
    low = arg0->unk_84 & 0xFFFF;
    high = (arg0->unk_84 >> 16) & 0xFFFF;
    if (arg0->unk_7C == 0) {
        arg0->unk_7C = (arg0->unk_10 & 0xFFFF) | ((arg0->unk_12 & 0xFFFF) << 16);
        if (state == 3) {
            low = 13;
            high = 13;
        } else {
            high = 0;
            low = 0;
        }
    }
    base[0] = (s16)(arg0->unk_7C & 0xFFFF);
    base[1] = (s16)((arg0->unk_7C >> 16) & 0xFFFF);
    if (state == 2) {
        temp = low + gFrameTicks;
        if (temp < 13) {
            low = temp;
        } else {
            low = 13;
        }
        if (low >= 9) {
            temp = high + gFrameTicks;
            if (temp < 13) {
                high = temp;
            } else {
                high = 13;
                state = 3;
            }
        }
    } else if (state == 1) {
        temp = high - gFrameTicks;
        if (temp > 0) {
            high = temp;
        } else {
            high = 0;
        }
        if (high < 4) {
            temp = low - gFrameTicks;
            if (temp > 0) {
                low = temp;
            } else {
                low = 0;
                state = 0;
            }
        }
    }
    arg0[0].unk_12 = base[1] + low * scale / 13;
    arg0[1].unk_12 = base[1] - (scale + 1) * low / 13;
    offset = high * scale / 13;
    arg0[2].unk_10 = base[0] - offset;
    arg0[3].unk_10 = base[0] + offset;
    arg0->unk_84 = (low & 0xFFFF) | ((high & 0xFFFF) << 16);
    arg0->unk_73 &= ~3;
    arg0->unk_73 |= state;
}

void func_1511F768(PlacedObject *arg0, Actor *arg1) {
    if (arg0->unk_80.w == 0) {
        arg0->unk_80.w = 1;
    }
}
f32 cosf(f32);

void func_1511F788(PlacedObject *arg0) {
    s32 state;
    f32 bob;
    s32 limit;
    f32 angle;
    s16 base;

    base = (s16)(s32)((f32)arg0->y + arg0->yOffset);
    limit = arg0->settings.w;
    limit = limit * 60 / 60;
    if (gLevelStartKind != 0) {
        arg0->unk_7C.w = random_u32() & 0xFFFF;
    }
    angle = (f32)arg0->unk_7C.w * 0.005493164f;
    bob = cosf(angle) * 25.0f;
    arg0->yOffset = bob;
    arg0->unk_7C.w += gFrameTicks * 10;
    state = arg0->unk_80.w;
    if (state == 1) {
        arg0->unk_84.w += gFrameTicks;
        if (limit < arg0->unk_84.w) {
            arg0->unk_80.w = 2;
        }
    } else if (state == 2) {
        arg0->y -= gFrameTicks;
        if (arg0->y < -10000) {
            arg0->disabled = 1;
        }
    }
    arg0->velocityY = (s32)(((f32)arg0->y + arg0->yOffset) - (f32)base);
}
/* Call context: placed_object_find_by_id: unique active project prototype */

void func_1511F92C(PlacedObject *arg0) {
    PlacedObject *temp_v0;

    temp_v0 = placed_object_find_by_id(arg0->settings.b[3]);
    if (temp_v0 != 0) {
        arg0->x = temp_v0->x;
        arg0->y = temp_v0->y;
        arg0->z = temp_v0->z;
    }
}
