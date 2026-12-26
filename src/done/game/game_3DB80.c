#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_3DB80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

/* The raw copy spans four consecutive words at sp+0x38..sp+0x47. */
typedef struct Game3DB80Payload {
    struct178 *object;
    f32 field4;
    s32 field8;
    f32 fieldC;
} Game3DB80Payload;

void *memcpy(void *, const void *, u32);
void func_1510F800(s32);
s32 func_1510FD20(s32, s32);
f32 func_15144598(struct178 *);

s32 func_150106D0(struct178 *arg0) {
    Game3DB80Payload payload;
    s32 temp_v0;
    TimedEffect *temp_v0_2;

    payload.object = arg0;
    payload.field4 = func_15144598(arg0);
    payload.fieldC = 0.0f;
    func_1510F800(0);
    temp_v0 = func_1510FD20(arg0->x, arg0->z);
    payload.field8 = temp_v0;
    if (temp_v0 == 0) {
        return 1;
    }
    temp_v0_2 = timer_callback_object_create(0x12C, -1, 0x59, -1, 0, 0, 0x10, 0xFF, 0);
    if (temp_v0_2 != 0) {
        memcpy(temp_v0_2 + 1, &payload, sizeof(payload));
    }
    return 1;
}
