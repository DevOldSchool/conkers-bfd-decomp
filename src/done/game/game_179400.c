#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_179400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_1514BF50(BeamEffect *arg0) {
    arg0->unk_40.x = arg0->position.x;
    arg0->unk_40.y = (arg0->position.y + 100.0f);
    arg0->unk_40.z = arg0->position.z;
}
void func_1514BF7C(u8 *arg0) {
    func_1514BC08(arg0, arg0 + 0x110);
}
void func_1514BF9C(u8 *arg0);
void func_1514BE20(s32 arg0);

void func_1514BF9C(u8 *arg0) {
    u8 *extension;
    Vec3f previous;
    u32 ticks;

    previous = *(Vec3f *)(arg0 + 0x148);
    extension = arg0 + 0x110;
    for (ticks = (u32)D_800BE9E4; ticks != 0; ticks--) {
        *(f32 *)(extension + 0x38) *= *(f32 *)(extension + 0x48);
        *(f32 *)(extension + 0x3C) *= *(f32 *)(extension + 0x48);
        *(f32 *)(extension + 0x40) *= *(f32 *)(extension + 0x48);
    }
    {
        f32 delta_x;
        f32 delta_y;
        f32 delta_z;

        *(f32 *)(extension + 0x3C) += *(f32 *)(extension + 0x44) * D_800BE9A4;
        delta_x = (*(f32 *)(extension + 0x38) - previous.x) * D_800BE9A8;
        delta_y = (*(f32 *)(extension + 0x3C) - previous.y) * D_800BE9A8;
        delta_z = (*(f32 *)(extension + 0x40) - previous.z) * D_800BE9A8;
        *(f32 *)(arg0 + 0x34) +=
            (previous.x + ((0.5f * delta_x) * D_800BE9A4)) * D_800BE9A4;
        *(f32 *)(arg0 + 0x38) +=
            (previous.y + ((0.5f * delta_y) * D_800BE9A4)) * D_800BE9A4;
        *(f32 *)(arg0 + 0x3C) +=
            (previous.z + ((0.5f * delta_z) * D_800BE9A4)) * D_800BE9A4;
    }
}
s32 func_1514C258(s32 arg0) {
    func_1514BF9C((u8 *)arg0);
    func_1514BE20(arg0);
    return 1;
}
s32 func_1514C288(s32 arg0) {
    func_1514BF9C((u8 *)arg0);
    func_1514BF50((void *)arg0);
    return 1;
}
typedef struct Game179400Payload {
    u8 unk_00[0x44];
    f32 unk_44;
    u8 unk_48[8];
    f32 unk_50;
    s16 unk_54;
} Game179400Payload;

s32 func_1514C2B8(BeamEffect *arg0) {
    arg0->expiredCallback = 0;
    arg0->updateCallback2 = 0x24;
    arg0->timer = ((Game179400Payload *)(arg0 + 1))->unk_54;
    arg0->flags = (arg0->flags | 0x08000000);
    ((Game179400Payload *)(arg0 + 1))->unk_44 = ((Game179400Payload *)(arg0 + 1))->unk_50;
    return 1;
}
