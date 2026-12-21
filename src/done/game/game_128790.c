#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_128790.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */


s32 func_150FB2E0(void *arg0) {
    func_150FB240((u8 *) arg0 + 0x2E, *(s16 *)((u8 *) arg0 + 0x22), *(s16 *)((u8 *) arg0 + 0x70), *(s16 *)((u8 *) arg0 + 0x26), *(s16 *)((u8 *) arg0 + 0x28));
    return 1;
}

void func_15145EA4(f32 **, f32 **, s32, s32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_150FEC28(void *, s32, void *, void *, void *, s32, s32);
extern Vec3f D_800A1D30;
extern Vec3f D_800A1D3C;
extern Vec3f D_800A1D48;
extern Vec3f D_800A1D54;

typedef struct Game128790Actor {
    u8 unk_000[0x1D4];
    s32 unk_1D4;
} Game128790Actor;

void func_150FB324(Game128790Actor *arg0, s32 arg1, s32 arg2) {
    Vec3f result94;
    Vec3f result88;
    Vec3f result7C;
    s32 matrix;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x74 that no instruction touches; without this local the frame is 0x98 not 0xa0 (score 280)
    Vec3f *delta = &result7C;
    Vec3f vec68 = D_800A1D30;
    Vec3f vec5C = D_800A1D3C;
    Vec3f vec50 = D_800A1D48;
    Vec3f vec44 = D_800A1D54;

    if (arg0->unk_1D4 == 0) {
        return;
    }
    {
        f32 *inputs[3];
        f32 *outputs[3];

        inputs[0] = &vec68.x;
        inputs[1] = &vec50.x;
        inputs[2] = &vec44.x;
        outputs[0] = &result94.x;
        outputs[1] = &result88.x;
        outputs[2] = &result7C.x;
        matrix = arg0->unk_1D4 + 0x380;
        func_15145EA4(inputs, outputs, matrix, 3);
        delta->x -= result88.x;
        delta->y -= result88.y;
        delta->z -= result88.z;
    }
    // RULE-EXCEPTION: byte read of the homed arg1, the reference reloads lbu 0xA7($sp) for each call; (u8)arg1 scores 690
    func_150FEC28(arg0, 0xE, &vec68, &vec5C, &result94, ((u8 *)&arg1)[3], arg2);
    func_151D4408(&result88, delta, matrix, arg0, 1.0f, ((u8 *)&arg1)[3], arg2);
}
