#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/drip_sprites.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void bzero(void *, s32);
void upright_sprite_init_vertices(void *, u8, u8, u8, u8);

/* The payload of the timed effect whose end drip_emitter_expire handles. */
typedef struct DripEmitterParams {
    s16 x;
    s16 y;
    s16 z;
    s16 impactY;             // -10000 for none
    u8 rippleMode;
} DripEmitterParams;

void drip_emitter_expire(TimedEffect *emitter) {
    DripEmitterParams *pos = (DripEmitterParams *)(emitter + 1);
    s16 impactY;
    UprightSpritePacket packet;

    bzero(&packet, 0xA8);
    impactY = pos->impactY;
    if (-10000.0f != (f32)impactY) {
        packet.unk_96 = impactY;
    } else {
        packet.unk_96 = (s16)((f32)pos->y - 200.0f);
        pos->rippleMode = 0;
    }
    packet.x = pos->x;
    packet.y = pos->y;
    packet.z = pos->z;
    packet.halfWidth = 0;
    packet.halfHeight = 0;
    packet.callback = 0xF;
    packet.texture = 0x45;
    packet.unk_86 = 0xA;
    packet.unk_A3 = pos->rippleMode;
    packet.flags = 0x4880;
    packet.alpha = 0x80;
    upright_sprite_init_vertices(&packet, 0xFF, 0xFF, 0xFF, 0x80);
    upright_sprite_create(&packet, emitter->eventKey, emitter->link.group);
    emitter->timer = (random_u32() & 0x7F) + 0x64;
}
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);

void drip_sprite_update(u8 *drop) {
    s32 quarter;
    f32 position[3];
    s16 timer;

    if (((DripSpriteEffect *)drop)->packet.halfHeight < ((DripSpriteEffect *)drop)->packet.unk_86) {
        timer = ((DripSpriteEffect *)drop)->packet.unk_9A;
        quarter = timer >> 2;
        ((DripSpriteEffect *)drop)->packet.halfHeight = (quarter * 0x18) / 3;
        ((DripSpriteEffect *)drop)->packet.halfWidth = (quarter * 6) / 3;
        ((DripSpriteEffect *)drop)->packet.unk_9A = (s32)((u32)(s32)timer + (u32)gFrameTicks);
        return;
    }

    ((DripSpriteEffect *)drop)->packet.unk_84 += 1;
    if (((DripSpriteEffect *)drop)->packet.unk_84 >= 0x15) {
        ((DripSpriteEffect *)drop)->packet.unk_84 = 0x14;
    }
    ((DripSpriteEffect *)drop)->packet.y = (s32)((u32)(s32)((DripSpriteEffect *)drop)->packet.y - (u32)((s32)((u32)(s32)((DripSpriteEffect *)drop)->packet.unk_84 * (u32)gFrameTicks) >> 1));
    if (((DripSpriteEffect *)drop)->packet.y < ((DripSpriteEffect *)drop)->packet.unk_96) {
        if (((DripSpriteEffect *)drop)->packet.unk_A3 == 1) {
            position[0] = ((DripSpriteEffect *)drop)->packet.x;
            position[1] = ((DripSpriteEffect *)drop)->packet.unk_96;
            position[2] = ((DripSpriteEffect *)drop)->packet.z;
            liquid_ripple_create(5, 30.0f, 0xFF, 0, position, ((DripSpriteEffect *)drop)->eventKey,
                                 ((DripSpriteEffect *)drop)->link.group);
        }
        ((DripSpriteEffect *)drop)->packet.frame = -1;
    }
}
