#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/cog_land_gears.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void placed_object_update_spinner(void *, s32, s32, f32);

void placed_object_update_cog_drive(PlacedObject *object) {
    if (!(gTaskDoneBits[TASK_TURN_THE_COGS >> 3] & (1 << (TASK_TURN_THE_COGS & 7)))) {
        if (!(gPlacedObjects->state & 4)) {
            placed_object_update_spinner(object, 1, 0x353, 1000.0f);
            return;
        }
        placed_object_update_spinner(object, 1, 0x43, 400.0f);
    }
}

void placed_object_counterrotate_cog(PlacedObject *object) {
    PlacedObject *state;

    if (!(object->state & 4)) {
        state = gPlacedObjects;
        state += 3;
        object->settings.w = (s32) (-(state->settings.w & 0xFFFF0000) & 0xFFFF0000);
        placed_object_spin_z(object);
    }
}

void placed_object_rotate_cog(PlacedObject *object) {
    PlacedObject *driver;

    driver = gPlacedObjects;
    driver += 3;
    object->settings.w = driver->settings.w & 0xFFFF0000;
    placed_object_spin_z(object);
}
void placed_object_start_texture_scroll(PlacedObject *);

void placed_object_scroll_with_cog_speed(PlacedObject *object) {
    PlacedObject *driver;
    CharacterFlamethrowerPanel *scroll;
    s32 value;

    placed_object_start_texture_scroll(object);
    if (!(object->state & 4)) {
        driver = gPlacedObjects;
        driver += 3;
        scroll = object->unk_7C.p;
        value = driver->settings.h[0] >> 4;
        if (scroll != 0) {
            scroll->control13 = value;
        }
    }
}
void music_change(s32, s32, s32);
void music_stop(s32, s32);
void tumbling_strip_create(u8, s16, s16, s16, s8, u16, u16, u8, u8, u8, s32);
/* This unit's complete .data section, 0x800887F0-0x800887F8 plus end-of-object
 * padding to 0x80088800.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Unreferenced by native code: one zero word before the state flag. */
u32 D_800887F0[1] = { 0 };
s32 gCogLandUpperMusicActive = 0;

void level_w1_cog_land_update(s32 view) {
    s32 x;
    s32 z;
    s32 dy;
    s32 distance;
    s32 textureFrame;
    u8 angle;

    x = (s32)gCameras[view].position.x + 0x972;
    dy = (s32)gCameras[view].position.y - 0x9C4;
    z = (s32)gCameras[view].position.z - 0x6EF;
    if (dy >= -0xC7 && x * x + z * z < 0x15F900) {
        if (gCogLandUpperMusicActive == 0) {
            music_change(0x5F, 0xF, 6);
            music_stop(0x10, 4);
            gCogLandUpperMusicActive = 1;
        }
    } else if (gCogLandUpperMusicActive != 0) {
        music_change(0xF, 0x5F, 4);
        music_change(0x10, 0, 3);
        gCogLandUpperMusicActive = 0;
    }
    // RULE-EXCEPTION: reuse, dy holds the height above 0x62F after 0x150C7A78 (addiu $v1,$a1,-0x62F shares dy's $v1); a separate local scores 53 (45 block-scoped)
    dy = (s32)gCameras[view].position.y - 0x62F;
    if (dy < 0 && x * x + z * z < 0xC5C10 && (random_u32() & 0xFFFF) < 0x2000) {
        distance = random_u32() % 900U;
        angle = random_u32();
        // RULE-EXCEPTION: reuse, x and z hold the spawn position after 0x150C7BB4/0x150C7BD8 (mfc1 $s0,$ft2 / mfc1 $s1,$ft0 overwrite the offset registers); separate spawn locals score 5179
        x = math_cos_byte(angle) * (f32)distance + -2418.0f;
        z = math_sin_byte(angle) * (f32)distance + 1775.0f;
        textureFrame = (random_u32() & 0xFFFF) * 2 * (1.0f / 65536.0f);
        tumbling_strip_create(textureFrame, x, 0x62F, z, 7, 0x4B0, 0x25, 0xA, 0x1E, 3, 8);
    }
}

typedef struct TileScrollCommand {
    union {
        s8 marker;
        s32 bits;
    } head;
    u8 unk_4[4];
} TileScrollCommand;

typedef struct LinkedTileScroll {
    u8 unk_0[0x1C];
    TileScrollCommand *commands;
    u8 unk_20[0x1C];
    s32 settings;
    u8 unk_40[0x3C];
    s32 tileSizeIndex;
} LinkedTileScroll;

typedef struct ScrollHeightSource {
    u8 unk_0[0x12];
    s16 y;
} ScrollHeightSource;

void placed_object_update_linked_angle_bits(LinkedTileScroll *object) {
    s32 tileT;
    TileScrollCommand *entry;
    s32 index;
    s32 current;

    current = object->tileSizeIndex;
    if (current == 0) {
        // RULE-EXCEPTION: pointer local reused for array base then selected element, 150C7CA8 lw a1,0x1C(a2) scan base and 150C7CEC addu a1,t0,t1 element share one variable
        entry = object->commands;
        index = 0;
        while ((entry + index)->head.marker != -14) {
            index++;
        }
        object->tileSizeIndex = index;
        current = index;
    }
    entry = &object->commands[current];
    tileT = -0x29D - ((ScrollHeightSource *)placed_object_find_by_id(object->settings & 0xFF))->y;
    if (object->settings & 0x8000) {
        tileT = 0x344 - tileT;
    }
    while (tileT < 0) {
        tileT += 0x400;
    }
    while (tileT >= 0x400) {
        tileT -= 0x400;
    }
    entry->head.bits &= ~0xFFF;
    entry->head.bits |= tileT;
}
/* Call context: actor_find_by_id: unique active project prototype */
void * actor_find_by_id(u8);

void placed_object_follow_actor_12(PlacedObject *object) {
    Actor *actor;

    actor = actor_find_by_id(0xCU);
    object->x = (s16)(s32)(actor->x_position - 30.0f);
    object->y = (s16)(s32)(actor->y_position + 50.0f);
    object->z = (s16)(s32)(actor->z_position + 30.0f);
}
