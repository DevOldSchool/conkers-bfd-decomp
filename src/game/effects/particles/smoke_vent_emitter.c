#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/smoke_vent_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

void muzzle_flash_sprite_create(s32, s32, f32, void *, s32, u8, s32);
void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);
void view_color_flash_create(u8, u8, u8, s32, s16, u8, u8, s32);
f32 random_fraction(void);

typedef struct SmokeVentDropBurst {
    s16 yawBase, yawRange, pitchBase, pitchRange;
    Vec3f position;
    s16 countBase, countRange;
    f32 directionBase, directionRange;
    s16 lifeBase, lifeRange;
    f32 gravityBase, gravityRange;
    u8 alphaBase, alphaRange;
    u8 unk_2E[2];
    f32 sizeBase, sizeRange;
    u8 unk_38, kind;
    u8 unk_3A[2];
    f32 landingChance;
    u8 wobble;
    u8 unk_41[3];
    f32 bounceChance;
} SmokeVentDropBurst;

void smoke_vent_create_initial_burst(void *position, s32 eventKey, s32 group) {
    muzzle_flash_sprite_create((s16)((random_u32() % 5U) + 0xC), ((random_u32() % 56U) + 0xC8) & 0xFF,
                  (random_fraction() * 600.0f) + 1700.0f, position, 0xFF, ((u8 *)&eventKey)[3], group);
    {
        SmokeVentDropBurst packet;

        packet.position = *(Vec3f *)position;
        packet.directionBase = 8.0f;
        packet.countBase = 0xC;
        packet.directionRange = 10.0f;
        packet.countRange = 7;
        packet.yawBase = 0;
        packet.yawRange = 0xFF;
        packet.pitchBase = -0x40;
        packet.pitchRange = 0x3C;
        packet.lifeBase = 0x24;
        packet.lifeRange = 0x3C;
        packet.alphaBase = 0xC8;
        packet.alphaRange = 0x37;
        packet.unk_38 = 0;
        packet.kind = 0xC;
        packet.wobble = 1;
        packet.gravityBase = -1.097f;
        packet.gravityRange = 0.37f;
        packet.sizeBase = 280.0f;
        packet.sizeRange = 390.0f;
        packet.landingChance = 0.6f;
        packet.bounceChance = 1.0f;
        liquid_drop_emit(&packet.yawBase, &packet.position.x, 0, ((u8 *)&eventKey)[3], group);
    }
    muzzle_flash_light_create(position, ((u8 *)&eventKey)[3], group);
    view_color_flash_create(0xFF, 0xFF, 0xFF, ((random_u32() % 51U) + 0x96) & 0xFF,
                  (random_u32() % 5U) + 8, 0, ((u8 *)&eventKey)[3], group);
}

void smoke_vent_create_initial_burst(void *, s32, s32);
void *memcpy(void *, const void *, u32);

void smoke_vent_create(void *position, s16 initialTimer, u8 initialBurst, u8 varyColors, u8 eventKey, s32 group) {
    struct {
        Vec3f position;
        f32 counter;
        u8 varyColors;
    } packet;
    TimedEffect *effect;

    if (initialBurst != 0) {
        smoke_vent_create_initial_burst(position, eventKey, group);
    }
    packet.position = *(Vec3f *)position;
    packet.counter = 0.0f;
    packet.varyColors = varyColors;
    effect = timer_callback_object_create(initialTimer, -1, 0x5B, -1, 1, 0, 0x14, (s32)eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &packet, 0x14U);
    }
}
typedef struct SmokeVentSway {
    u8 phaseX, phaseZ, stepX, stepZ;
    f32 amplitudeX, amplitudeZ, damping;
} SmokeVentSway;
typedef struct SmokeVentState {
    Vec3f position;
    f32 counter;
    u8 varyColors;
} SmokeVentState;

void smoke_vent_update(TimedEffect *effect) {
    SmokeVentState *state;
    SpriteEffectParams packet;

    state = (SmokeVentState *)(effect + 1);
    state->counter += (0.136f + random_fraction() * 0.12100001f) * gFrameTimeStep;
    if (state->counter > 1.0f) {
        SmokeVentSway extension;
        extension.damping = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        extension.phaseX = 0;
        extension.phaseZ = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.fadeTime = 0x28;
        packet.fadeRate = 6;
        packet.flags = 0x80DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x78;
        packet.intensity = 0xFF;
        packet.resizeRate = 1.006579f;
        packet.position = state->position;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        if (state->varyColors == 0) {
            packet.red = 0xEF;
            packet.green = 0xE0;
            packet.blue = 0xCD;
            packet.colorAlpha = 0xFF;
            packet.red2 = 0x30;
            packet.green2 = 0x30;
            packet.blue2 = 0x30;
        }
        do {
            SpriteEffect *result;
            extension.stepX = random_u32() % 5U + 4;
            extension.stepZ = random_u32() % 5U + 4;
            extension.amplitudeX = random_fraction() * 50.0f;
            extension.amplitudeZ = random_fraction() * 50.0f;
            packet.gravity = random_fraction() * 0.15100001f + 0.19100001f;
            packet.flags &= ~0xC0;
            packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
            packet.alpha = random_u32() % 56U + 0xC8;
            packet.timer = random_u32() % 36U + 0x6E;
            packet.halfWidth = packet.halfHeight = random_fraction() * 370.0f + 403.0f;
            if (state->varyColors != 0) {
                const u8 firstColors[3][3] = { { 0xEF, 0xE0, 0xCD }, { 0x9E, 0x9C, 0xA0 }, { 0x9E, 0x9C, 0xA0 } };
                u8 index;
                const u8 secondColors[3][3] = { { 0x30, 0x30, 0x30 }, { 0x9A, 0x69, 0xD2 }, { 0xD5, 0x83, 0x91 } };
                index = random_u32() % 3U;
                packet.red = firstColors[index][0];
                packet.green = firstColors[index][1];
                packet.blue = firstColors[index][2];
                packet.colorAlpha = 0xFF;
                packet.red2 = secondColors[index][0];
                packet.green2 = secondColors[index][1];
                packet.blue2 = secondColors[index][2];
            }
            result = sprite_effect_create_with_ground(&packet, 0, NULL, 0x10, effect->eventKey, effect->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}
