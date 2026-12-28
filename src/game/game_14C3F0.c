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

void placed_object_follow_camera_arc(PlacedObject *object) {
    Actor *player;
    f32 x, y, z, angle;
    Game11EF40Motion *motion;
    Camera *actor;
    f32 dx;

    if (object->unk_7C.p == NULL) {
        motion = object->unk_7C.p = (Game11EF40Motion *)memory_alloc(0x24, 1, 0, 0);
        bzero(motion, 0x24);
    } else {
        motion = object->unk_7C.p;
    }
    if (motion->timer > 0) {
        motion->timer -= gFrameTicks;
        if (motion->timer <= 0) {
            actor = &gCameras[object->unk_84.w];
            camera_restore_mode(actor, CAMERA_SLOT_CUTSCENE);
        }
    }
    if (object->unk_80.w == 1) {
        player = &gActors[object->unk_84.w];
        object->x = (s32)player->x_position;
        object->y = (s16)player->y_position + 100;
        object->z = (s32)player->z_position;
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
        object->unk_80.w = 2;
        return;
    }
    if (object->unk_80.w == 2) {
        if (gViewLastIndex >= object->unk_84.w) {
            actor = &gCameras[object->unk_84.w];
            if (actor->movementMode != 0x400000) {
                camera_save_mode(actor, 0x400000, 0, actor->angleOffsetPreset, CAMERA_SLOT_CUTSCENE);
            }
            actor->lookAt.x = object->x;
            actor->lookAt.y = object->y;
            actor->lookAt.z = object->z;
            actor->focus = actor->lookAt;
            actor->position.x = 0.0f;
            actor->position.z = 0.0f;
            actor->position.y = 300.0f;
            motion->timer = 60;
        }
        angle = (motion->angle * 3.1415927f) / 180.0f;
        object->y = (s32)(cosf(angle) * motion->radius + motion->y);
        dx = sinf(angle);
        object->x = (s32)(motion->x + motion->dx * dx);
        object->z = (s32)(motion->z + motion->dz * dx);
        motion->angle += (f32)gFrameTicks;
        if (motion->angle > 90.0f) {
            motion->angle = 90.0f;
            object->unk_80.w = 0;
            object->disabled = 1;
            if (gViewLastIndex >= object->unk_84.w) camera_restore_mode(actor, CAMERA_SLOT_CUTSCENE);
        }
    }
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform();

void placed_object_follow_transformed_point(PlacedObject *placedObject) {
    u8 transform[0x48];
    f32 x;
    f32 y;
    f32 z;
    PlacedObject *object;
    u16 type;

    type = placedObject->settings.h[1];
    if ((placedObject->modelIndex == 0x8005) && (gLevel == LEVEL_W1_POO_BOSS)) {
        object = placed_object_find_by_id(type);
        if (object != 0) {
            placed_object_build_transform(transform, object);
            matrix_transform_point(transform, -3.0f, 223.0f, 549.0f, &x, &y, &z);
            placedObject->x = (s16)(s32)x;
            placedObject->y = (s16)(s32)y;
            placedObject->z = (s16)(s32)z;
        }
    }
}

void placed_object_delayed_fade_out(PlacedObject *object) {
    s32 fadeTime;
    s32 delay;

    if (object->unk_7C.w == 0) {
        fadeTime = object->settings.w;
        object->unk_80.w = (s32) (((fadeTime >> 0x10) & 0xFFFF) * 0x3C);
        object->unk_7C.w = 1;
    }
    fadeTime = object->settings.w;
    delay = object->unk_80.w;
    fadeTime = (fadeTime & 0xFFFF) * 0x3C;
    if (delay != 0) {
        if (gFrameTicks < delay) {
            object->unk_80.w = (s32) (delay - gFrameTicks);
            return;
        }
        object->unk_80.w = 0;
        object->unk_84.w = fadeTime;
        return;
    }
    if (gFrameTicks < object->unk_84.w) {
        object->unk_84.w -= gFrameTicks;
        object->alpha = ((object->unk_84.w * 0xFF) / fadeTime);
        return;
    }
    object->disabled = 1;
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

void placed_object_update_four_panel_door(Game14C3F0Entry *object) {
    s32 state;
    s32 scale;
    s32 low;
    s32 high;
    s32 temp;
    s32 reversed;
    s32 offset;
    s32 base[2];

    state = object->unk_73 & 3;
    reversed = object->unk_73 & 4;
    if (reversed == 4) {
        if (state == 2) {
            state = 0;
        } else if (state == 1) {
            state = 3;
        }
    }
    scale = object->unk_3C;
    scale *= object->unk_30;
    low = object->unk_84 & 0xFFFF;
    high = (object->unk_84 >> 16) & 0xFFFF;
    if (object->unk_7C == 0) {
        object->unk_7C = (object->unk_10 & 0xFFFF) | ((object->unk_12 & 0xFFFF) << 16);
        if (state == 3) {
            low = 13;
            high = 13;
        } else {
            high = 0;
            low = 0;
        }
    }
    base[0] = (s16)(object->unk_7C & 0xFFFF);
    base[1] = (s16)((object->unk_7C >> 16) & 0xFFFF);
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
    object[0].unk_12 = base[1] + low * scale / 13;
    object[1].unk_12 = base[1] - (scale + 1) * low / 13;
    offset = high * scale / 13;
    object[2].unk_10 = base[0] - offset;
    object[3].unk_10 = base[0] + offset;
    object->unk_84 = (low & 0xFFFF) | ((high & 0xFFFF) << 16);
    object->unk_73 &= ~3;
    object->unk_73 |= state;
}

void placed_object_contact_start_sink(PlacedObject *object, Actor *actor) {
    if (object->unk_80.w == 0) {
        object->unk_80.w = 1;
    }
}
f32 cosf(f32);

void placed_object_bob_and_sink(PlacedObject *object) {
    s32 state;
    f32 bob;
    s32 limit;
    f32 angle;
    s16 base;

    base = (s16)(s32)((f32)object->y + object->yOffset);
    limit = object->settings.w;
    limit = limit * 60 / 60;
    if (gLevelStartKind != 0) {
        object->unk_7C.w = random_u32() & 0xFFFF;
    }
    angle = (f32)object->unk_7C.w * 0.005493164f;
    bob = cosf(angle) * 25.0f;
    object->yOffset = bob;
    object->unk_7C.w += gFrameTicks * 10;
    state = object->unk_80.w;
    if (state == 1) {
        object->unk_84.w += gFrameTicks;
        if (limit < object->unk_84.w) {
            object->unk_80.w = 2;
        }
    } else if (state == 2) {
        object->y -= gFrameTicks;
        if (object->y < -10000) {
            object->disabled = 1;
        }
    }
    object->velocityY = (s32)(((f32)object->y + object->yOffset) - (f32)base);
}
/* Call context: placed_object_find_by_id: unique active project prototype */

void placed_object_copy_position_by_id(PlacedObject *object) {
    PlacedObject *source;

    source = placed_object_find_by_id(object->settings.b[3]);
    if (source != 0) {
        object->x = source->x;
        object->y = source->y;
        object->z = source->z;
    }
}
