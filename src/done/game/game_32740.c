#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_32740.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

s32 func_10003C40(s32 size, s32 pool, s32 flags, s32 alignment);
s32 func_1502B5C8(u32 *size, s32 count, ...);
void func_150054C4(struct108 *view, u32 index, s16 resource, s32 mode);
void func_1512ABF8(void);
void func_1512D238(void);

extern CameraPoint *D_800DC020;
extern struct Game15AA10Queue *D_800DC2B0;

void func_15005290(s32 resource, s32 mode) {
    u32 index;
    u32 resource_size;
    s32 count;
    s32 matrix_bytes;

    D_800DC020 = (CameraPoint *)func_1502B5C8(&resource_size, 3, 0xC, resource, 8);
    D_80089550 = resource_size / 24U;
    count = D_80082FA0 + 1;
    D_800DBFF0 = (struct108 *)func_10003C40(count * 0x9A0, 1, 1, 0);
    matrix_bytes = count << 6;
    D_800DC2B0 = (struct Game15AA10Queue *)func_10003C40(count * 0xB0, 1, 0, 0);
    D_800DC2A0[0] = (u8 *)func_10003C40(matrix_bytes, 1, 1, 0);
    D_800DC2A0[1] = (u8 *)func_10003C40(matrix_bytes, 1, 1, 0);
    for (index = 0; index <= (u32)D_80082FA0; index++) {
        struct108 *view = &D_800DBFF0[index];

        D_800BE2B0[index] = (u16 *)func_10003C40(D_800BE620 * 2, 1, 2, 0);
        func_150054C4(view, index, resource, mode);
        D_800DBFF4[index] = 0;
    }
    func_1512ABF8();
    func_1512D238();
    D_800894B0 = 0;
    D_800DC010 = (struct108 *)func_10003C40(D_80082FA0 * 0x9A0 + 0x9A0, 1, 2, 0);
}

void func_100226F0(void *, s32);
void func_15005A60(void *, s16);
void func_15085430(void *, s32, s32);
void func_15124AB4(void *);
void func_15124B18(struct108 *);
void func_15125394(void *);
void func_15125924(struct108 *);
void func_1512D66C(void *);
void func_1512D6F0(struct108 *);
void func_151298C0(struct108 *, s32, void *);
extern SceneHeader *D_800B0DF0;

void func_150054C4(struct108 *view, u32 index, s16 resource, s32 mode) {
    struct108 *state = view;
    u16 i;
    s32 actorIndex;
    struct127 *actor;

    func_100226F0(view, 0x9A0);
    state->unk23C = 1;
    state->unk23D = index;
    for (i = 0; i < 0x15; i++) {
        func_151239CC(view, i);
        state->unk1B6[i] = 0x3E7;
    }
    state->unk5D4 = ((f32)D_800BE624 * 60.0f) / 216.0f;
    state->unk5D8 = ((f32)D_800BE624 * 40.0f) / 216.0f;
    actorIndex = state->unk23D;
    actor = &D_800CC2D0[actorIndex];
    state->unk2C = 1;
    state->unkDC = 0;
    state->unk3D0 = actor;
    state->unk24C = 1.0f;
    state->unk250 = 1.0f;
    state->unk3CC = actorIndex;
    actor->camera = view;
    state->unk134 = 1;
    state->unk84 = 0xE;
    state->unk240 = 0;
    state->unk1E0 = 0xD;
    state->unk1B4 = 3;
    state->unk5CC = 1.0f;
    state->unk3A8 = 0.0f;
    func_15124B18(view);
    state->unk272 = -1;
    state->unk5FA = 1;
    state->unk3E8 = 1;
    state->unk67C = (f32)(u32)D_800B0DF0->unk_2;
    state->unk2B0.x = state->unk2A4.x;
    state->unk2B0.y = state->unk2A4.y;
    state->unk2B0.z = state->unk2A4.z;
    state->unk384 = 999.0f;
    state->unk5F0 |= 0x80000000;
    func_15124AB4(view);
    func_15125394(view);
    state->unk5FC = 0xA;
    state->unk26C = 1.0;
    func_1512D66C(view);
    actorIndex = state->unk23D;
    state->unk238 = -1;
    state->unk3CC = actorIndex;
    state->unk368 = actorIndex;
    actor = &D_800CC2D0[actorIndex];
    state->unk3D0 = actor;
    state->unk3D4 = actor->unk31C;
    func_151298C0(view, resource, actor);
    state->unk7CC = 2;
    state->unk3F4 = -1.0f;
    state->unk3F8 = -1.0f;
    state->unk7BC = 999.0f;
    state->unk3E0 = state->unk3A0;
    state->unk3D4->unk_18C = 999.0f;
    func_1512D6F0(view);
    func_15125924(view);
    state->unk674 = 1.0f;
    func_15085430(state->unk3D0, mode, 0);
    func_15005A60(view, resource);
    state->unk364 = -10000.0f;
    state->unk2E0 = state->unk2BC;
    state->unk2EC = state->position;
    state->unk7E8 = 50.0f;
    state->unk86C = 999.0f;
    state->unk8BC = D_800BE2B0[state->unk23D];
    D_80089520 = 0;
    D_800C3671 = 0;
    D_80089524[state->unk23D] = 0;
    D_80089534[state->unk23D] = 0;
    state->unk5FE = 0x3C;
    state->unk23C = 1;
}


f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1512523C(void *);
void func_15125330(void *);
void func_1512D560(void *, s32, void *);
void func_15124B18(struct108 *);
extern CameraPacket D_800C3600;

void func_15005818(struct108 *view, struct127 *actor, Vec3f *position) {
    f32 distance;

    view->unk23C = 1;
    view->position.x = position->x;
    view->position.y = position->y;
    view->position.z = position->z;
    view->unk_27C = view->position;
    view->unk304 = view->position;
    func_1510E7A4((s32)&view->unk_644, (s32)&view->unk_648, &view->unk354, (s32)&view->unk_360,
                  (s32)&view->unk_640, 0, view->position.x, view->position.y, view->position.z,
                  view->position.y, 0, 0, -10000.0f, view->position.y);
    view->unk358 = view->unk354;
    view->unk35C = view->unk354;
    view->unk2A4.x = actor->x_position;
    view->unk2A4.y = actor->y_position;
    view->unk2A4.z = actor->z_position;
    view->unk2BC = view->unk2A4;
    view->unk2B0 = view->unk2A4;
    distance = sqrtf((view->unk2A4.x - view->position.x) * (view->unk2A4.x - view->position.x) +
                     (view->unk2A4.z - view->position.z) * (view->unk2A4.z - view->position.z));
    view->unk34C = view->position.y - view->unk354;
    view->unk348 = view->position.y - view->unk354;
    view->unk374 = distance;
    view->unk2E0 = view->unk2BC;
    view->unk2EC = view->position;
    func_15124B18(view);
    func_15125330(view);
    func_1512523C(view);
    func_15123070(view);
    view->unk5F0 |= 4;
    if (D_800BE9F0 != 0x21 && D_800C35EA[0] != 1) {
        func_1512D560(view, 5, NULL);
        D_800C3600.unk_C = view->unk37C;
        func_1512D560(view, 8, &D_800C3600);
        func_1512D560(view, 6, NULL);
    }
}
