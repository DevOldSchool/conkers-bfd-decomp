#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1C0840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void bzero(void *, s32);
void upright_sprite_init_vertices(void *, u8, u8, u8, u8);

/* The payload of the timed effect whose end drip_emitter_expire handles. */
typedef struct Game1C0840Place {
    s16 x;
    s16 y;
    s16 z;
    s16 height;             // -10000 for none
    u8 unk_08;
} Game1C0840Place;

void drip_emitter_expire(TimedEffect *arg0) {
    Game1C0840Place *pos = (Game1C0840Place *)(arg0 + 1);
    s16 height;
    UprightSpritePacket packet;

    bzero(&packet, 0xA8);
    height = pos->height;
    if (-10000.0f != (f32)height) {
        packet.unk_96 = height;
    } else {
        packet.unk_96 = (s16)((f32)pos->y - 200.0f);
        pos->unk_08 = 0;
    }
    packet.x = pos->x;
    packet.y = pos->y;
    packet.z = pos->z;
    packet.halfWidth = 0;
    packet.halfHeight = 0;
    packet.callback = 0xF;
    packet.texture = 0x45;
    packet.unk_86 = 0xA;
    packet.unk_A3 = pos->unk_08;
    packet.flags = 0x4880;
    packet.alpha = 0x80;
    upright_sprite_init_vertices(&packet, 0xFF, 0xFF, 0xFF, 0x80);
    upright_sprite_create(&packet, arg0->unk_0C, arg0->link.group);
    arg0->timer = (random_u32() & 0x7F) + 0x64;
}
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);

void func_151934B4(u8 *actor) {
    s32 quarter;
    f32 position[3];
    s16 timer;

    if (((Game1C0840Effect *)actor)->packet.halfHeight < ((Game1C0840Effect *)actor)->packet.unk_86) {
        timer = ((Game1C0840Effect *)actor)->packet.unk_9A;
        quarter = timer >> 2;
        ((Game1C0840Effect *)actor)->packet.halfHeight = (quarter * 0x18) / 3;
        ((Game1C0840Effect *)actor)->packet.halfWidth = (quarter * 6) / 3;
        ((Game1C0840Effect *)actor)->packet.unk_9A = (s32)((u32)(s32)timer + (u32)gFrameTicks);
        return;
    }

    ((Game1C0840Effect *)actor)->packet.unk_84 += 1;
    if (((Game1C0840Effect *)actor)->packet.unk_84 >= 0x15) {
        ((Game1C0840Effect *)actor)->packet.unk_84 = 0x14;
    }
    ((Game1C0840Effect *)actor)->packet.y = (s32)((u32)(s32)((Game1C0840Effect *)actor)->packet.y - (u32)((s32)((u32)(s32)((Game1C0840Effect *)actor)->packet.unk_84 * (u32)gFrameTicks) >> 1));
    if (((Game1C0840Effect *)actor)->packet.y < ((Game1C0840Effect *)actor)->packet.unk_96) {
        if (((Game1C0840Effect *)actor)->packet.unk_A3 == 1) {
            position[0] = ((Game1C0840Effect *)actor)->packet.x;
            position[1] = ((Game1C0840Effect *)actor)->packet.unk_96;
            position[2] = ((Game1C0840Effect *)actor)->packet.z;
            liquid_ripple_create(5, 30.0f, 0xFF, 0, position, ((Game1C0840Effect *)actor)->unk_0C, ((Game1C0840Effect *)actor)->link.group);
        }
        ((Game1C0840Effect *)actor)->packet.frame = -1;
    }
}
