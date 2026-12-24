#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1C0840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct {
    u8 pad00[0x84];
    s16 field84;
    s16 field86;
    s16 field88;            // what func_15168870 advances, 8.8 frames; -1 at the end
    u8 pad8A[2];
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 field96;
    s16 field98;
    s16 field9A;
    u8 pad9C[4];
    s8 fieldA0;
    u8 padA1;
    s8 fieldA2;
    s8 fieldA3;
    u8 fieldA4;
    u8 padA5[3];
} Game1C0840Packet;

/* Type 0xE: what func_15168800 makes of the packet. */
typedef struct Game1C0840Effect {
    EffectLink link;
    u8 unk_0C;
    u8 unk_0D[3];
    Game1C0840Packet packet;
} Game1C0840Effect;         // size 0xB8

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

    if (((Game1C0840Effect *)actor)->packet.field94 < ((Game1C0840Effect *)actor)->packet.field86) {
        timer = ((Game1C0840Effect *)actor)->packet.field9A;
        quarter = timer >> 2;
        ((Game1C0840Effect *)actor)->packet.field94 = (quarter * 0x18) / 3;
        ((Game1C0840Effect *)actor)->packet.field92 = (quarter * 6) / 3;
        ((Game1C0840Effect *)actor)->packet.field9A = (s32)((u32)(s32)timer + (u32)D_800BE9E4);
        return;
    }

    ((Game1C0840Effect *)actor)->packet.field84 += 1;
    if (((Game1C0840Effect *)actor)->packet.field84 >= 0x15) {
        ((Game1C0840Effect *)actor)->packet.field84 = 0x14;
    }
    ((Game1C0840Effect *)actor)->packet.field8E = (s32)((u32)(s32)((Game1C0840Effect *)actor)->packet.field8E - (u32)((s32)((u32)(s32)((Game1C0840Effect *)actor)->packet.field84 * (u32)D_800BE9E4) >> 1));
    if (((Game1C0840Effect *)actor)->packet.field8E < ((Game1C0840Effect *)actor)->packet.field96) {
        if (((Game1C0840Effect *)actor)->packet.fieldA3 == 1) {
            position[0] = ((Game1C0840Effect *)actor)->packet.field8C;
            position[1] = ((Game1C0840Effect *)actor)->packet.field96;
            position[2] = ((Game1C0840Effect *)actor)->packet.field90;
            func_151DBCBC(5, 30.0f, 0xFF, 0, position, ((Game1C0840Effect *)actor)->unk_0C, ((Game1C0840Effect *)actor)->link.group);
        }
        ((Game1C0840Effect *)actor)->packet.field88 = -1;
    }
}
