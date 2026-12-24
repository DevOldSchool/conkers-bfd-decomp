#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1C0840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct {
    u8 pad00[0x86];
    s16 field86;
    u8 pad88[4];
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    s16 field98;
    u8 pad9A[6];
    s8 fieldA0;
    u8 padA1;
    s8 fieldA2;
    u8 fieldA3;
    u8 fieldA4;
    u8 padA5[3];
} Game1C0840Packet;

void func_100226F0(void *, s32);
void func_1516865C(void *, u8, u8, u8, u8);

/* The payload of the timed effect whose end func_15193390 handles. */
typedef struct Game1C0840Place {
    s16 x;
    s16 y;
    s16 z;
    s16 height;             // -10000 for none
    u8 unk_08;
} Game1C0840Place;

void func_15193390(TimedEffect *arg0) {
    Game1C0840Place *pos = (Game1C0840Place *)(arg0 + 1);
    s16 height;
    Game1C0840Packet packet;

    func_100226F0(&packet, 0xA8);
    height = pos->height;
    if (-10000.0f != (f32)height) {
        packet.field96 = height;
    } else {
        packet.field96 = (s16)((f32)pos->y - 200.0f);
        pos->unk_08 = 0;
    }
    packet.field8C = pos->x;
    packet.field8E = pos->y;
    packet.field90 = pos->z;
    packet.field92 = 0;
    packet.field94 = 0;
    packet.fieldA2 = 0xF;
    packet.fieldA0 = 0x45;
    packet.field86 = 0xA;
    packet.fieldA3 = pos->unk_08;
    packet.field98 = 0x4880;
    packet.fieldA4 = 0x80;
    func_1516865C(&packet, 0xFF, 0xFF, 0xFF, 0x80);
    func_15168800(&packet, arg0->unk_0C, arg0->link.group);
    arg0->timer = (func_150ADA20() & 0x7F) + 0x64;
}
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);

void func_151934B4(u8 *actor) {
    s32 quarter;
    f32 position[3];
    s16 timer;

    if (*(s16 *)(actor + 0xA4) < *(s16 *)(actor + 0x96)) {
        timer = *(s16 *)(actor + 0xAA);
        quarter = timer >> 2;
        *(s16 *)(actor + 0xA4) = (quarter * 0x18) / 3;
        *(s16 *)(actor + 0xA2) = (quarter * 6) / 3;
        *(s16 *)(actor + 0xAA) = (s32)((u32)(s32)timer + (u32)D_800BE9E4);
        return;
    }

    *(s16 *)(actor + 0x94) += 1;
    if (*(s16 *)(actor + 0x94) >= 0x15) {
        *(s16 *)(actor + 0x94) = 0x14;
    }
    *(s16 *)(actor + 0x9E) = (s32)((u32)(s32)*(s16 *)(actor + 0x9E) - (u32)((s32)((u32)(s32)*(s16 *)(actor + 0x94) * (u32)D_800BE9E4) >> 1));
    if (*(s16 *)(actor + 0x9E) < *(s16 *)(actor + 0xA6)) {
        if (*(s8 *)(actor + 0xB3) == 1) {
            position[0] = *(s16 *)(actor + 0x9C);
            position[1] = *(s16 *)(actor + 0xA6);
            position[2] = *(s16 *)(actor + 0xA0);
            func_151DBCBC(5, 30.0f, 0xFF, 0, position, actor[0xC], actor[1]);
        }
        *(s16 *)(actor + 0x98) = -1;
    }
}
