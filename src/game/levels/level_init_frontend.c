#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/levels/level_init_frontend.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

typedef struct Game3EFB0Object {
    u8 pad0[0x28];
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s8 field_30;
} Game3EFB0Object;


void frontend_drip_emitter_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game3EFB0Object *temp_v0;
    s32 temp_t3;

    temp_v0 = timer_callback_object_create_without_draw_callback((s16)((random_u32() & 0x7F) + 0xA), 1, -1, 1, 0, 0xA, 0xFF, 0);
    if (temp_v0 != 0) {
        temp_v0->field_28 = (s16)arg0;
        temp_v0->field_2A = (s16)arg1;
        temp_v0->field_2C = (s16)arg2;
        temp_v0->field_2E = (s16)arg3;
        temp_v0->field_30 = 1;
    }
}
void frontend_drip_emitter_create(s32, s32, s32, s32);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

void level_frontend_init(void) {
    frontend_drip_emitter_create(0x4E9, 0x152, -0xBAC, -0x16F);
    frontend_drip_emitter_create(0x76D, 0x152, -0xAC1, -0x16F);
    point_light_set_group_disabled(1, 0);
    point_light_set_group_disabled(2, 1);
    sound_start_dynamic(0x4D, 0x2FD, 0x37, -0x59, 0x2EE0, 0x258, 0x12C,
                  sound_callback_stop_when_silent_runtime, 0, 0, 8, 0);
}
