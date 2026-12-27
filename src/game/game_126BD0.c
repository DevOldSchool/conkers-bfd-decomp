#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_126BD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game126BD0Message {
    s32 value;
    u8 selector;
} Game126BD0Message;


void func_150F9720(u8 arg0) {
    Game126BD0Message message;

    message.value = 0;
    message.selector = D_800A1C40[arg0].first;
    timed_effect_send_event((void *)(s32)&message, 0x42);
    message.selector = D_800A1C40[arg0].second;
    timed_effect_send_event((void *)(s32)&message, 0x42);
}
void func_150F9788(u8 *arg0) {

}

void damage_stages_free_later(void *arg0) {
    func_150F9788(arg0);
    timed_effect_free_later(arg0);
}

void damage_stages_free(void *arg0) {
    func_150F9788(arg0);
    timed_effect_free(arg0);
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void matrix_transform_offsets(s32 *, s32 *, s32, s32);
f32 random_fraction(void);

#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void func_150F97EC(Actor *actor, u8 arg1, s32 group) {
    s32 position[3];
    s32 matrix;
    f32 dimensions[2];
    const Vec3f *source;
    s32 *target;

    if (actor->jointMatrices == 0) {
        return;
    }
    source = &D_800A1C48;
    target = position;
    matrix = (s32)actor->jointMatrices[D_80088B50];
    matrix_transform_offsets((s32 *)&source, (s32 *)&target, matrix, 1);
    dimensions[1] = RAND_RANGE(2.0f, 1);
    dimensions[0] = RAND_RANGE(28.0f, 14.0f);
    muzzle_flash_create((s32)actor, D_80088B50, (s32)&D_800A1C48, (s32)&D_800A1C54,
                   dimensions, (random_u32() % 3U) + 4,
                   (random_u32() % 156U) + 0x64,
                   RAND_RANGE(400.0f, 300.0f),
                   (s32)position, 0xFF, 0, -1, arg1, group);
}
typedef struct Game126BD0Workspace {
    f32 vectors[5][3];
    u8 unused[0x3C];
} Game126BD0Workspace;

s32 func_150FF288(void *);
void func_150FF474(void *, void *, u8, s32);
s32 func_150FF6E0(void *, void *, void *, void *, void *, void *, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);

void func_150F9950(Actor *owner, u8 arg1, s32 group) {
    Game126BD0Workspace workspace;
    u8 *lookup;

    lookup = (u8 *)func_150FF288(owner);
    if (lookup != 0) {
        if (func_150FF6E0(workspace.vectors[4], workspace.vectors[3],
                          workspace.vectors[2], workspace.vectors[1],
                          workspace.vectors[0], owner, (s32)lookup) != 0) {
            muzzle_flash_light_create((Vec3f *)workspace.vectors[3], arg1, group);
            shell_casing_create(workspace.vectors[2], workspace.vectors[1],
                          (s32)owner->jointMatrices[lookup[2]], owner,
                          1.0f, arg1, group);
            func_150FF474(workspace.vectors[3], workspace.vectors[4], arg1,
                          group);
        }
    }
}

/*
 * This unit's complete .data section, 0x80088B50 plus end-of-object padding to 0x80088B60.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088B50 = 23;
