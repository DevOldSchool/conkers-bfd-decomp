#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CB1C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

s32 func_1509DD10(s32 arg0) {
    return 1;
}
s32 func_1509DD20(s32 arg0) {
    return 1;
}
s32 func_1509DD30(s32 arg0) {
    return 1;
}
s32 func_1509DD40(s32 arg0) {
    return 1;
}

typedef struct GameCB1C0Record {
    u8 pad0[7];
    u8 field_7;
    u8 pad8[3];
    u8 field_B;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
} GameCB1C0Record;

void func_15177F90(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32,
                   s32);

s32 func_1509DD50(s32 arg0, GameCB1C0Record *arg1) {
    func_15177F90(arg1->field_7, 0, arg1->field_B, arg1->field_C,
                  arg1->field_10, arg1->field_14, arg1->field_18, 0x7FFF,
                  0xFF, arg1->field_1C, 0);
    return 1;
}
void func_15178E14(u8 arg0);

s32 func_1509DDC4(s32 arg0, u16 arg1) {
    arg1 = arg0;
    func_15178E14(arg1);
    return 0;
}
void swarm_follow_target(u8, void *, s16);
void swarm_move_to(u8, s32, s32, s32, s16);
s32 func_15084000(s32);

typedef struct GameCB1C0WordPair { s16 unk0; s16 unk2; } GameCB1C0WordPair;
typedef struct struct215 { u8 pad0[8]; s32 unk8; union { GameCB1C0WordPair s; struct { s32 unk0; } i; } unkC; s32 unk10; s32 unk14; } struct215;

s32 func_1509DDFC(s32 arg0, s32 arg1, struct215 *arg2) {
    switch (arg1) {
    case 0: {
        s32 mask = ~0x2000;
        swarm_follow_target(arg0 & 0xFF, &gActors[func_15084000(arg2->unk8 & mask)].x_position, arg2->unkC.s.unk2);
        return 1;
    }
    case 1:
        swarm_move_to(arg0 & 0xFF, arg2->unk8, arg2->unkC.i.unk0, arg2->unk10, arg2->unk14);
        return 1;
    }
    return 0;
}
s32 func_15178C9C(u8, s32);                         /* extern */

s32 func_1509DEC4(s32 arg0, s32 arg1, struct215 *arg2) {
    if (arg1 == 0) {
        s32 mask = ~0x2000;
        return func_15178C9C(arg0 & 0xFF, func_15084000(arg2->unk8 & mask));
    }
    return 0;
}
