#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_209B50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

void muzzle_flash_sprite_create(s32, s32, f32, void *, s32, u8, s32);
void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);
void view_color_flash_create(u8, u8, u8, s32, s16, u8, u8, s32);
f32 random_fraction(void);

typedef struct Game209B50Secondary {
    s16 field00, field02, field04, field06;
    Vec3f position;
    s16 field14, field16;
    f32 field18, field1C;
    s16 field20, field22;
    f32 field24, field28;
    u8 field2C, field2D;
    u8 pad2E[2];
    f32 field30, field34;
    u8 field38, field39;
    u8 pad3A[2];
    f32 field3C;
    u8 field40;
    u8 pad41[3];
    f32 field44;
} Game209B50Secondary;

void func_151DC6A0(void *arg0, s32 arg1, s32 group) {
    muzzle_flash_sprite_create((s16)((random_u32() % 5U) + 0xC), ((random_u32() % 56U) + 0xC8) & 0xFF,
                  (random_fraction() * 600.0f) + 1700.0f, arg0, 0xFF, ((u8 *)&arg1)[3], group);
    {
        Game209B50Secondary packet;

        packet.position = *(Vec3f *)arg0;
        packet.field18 = 8.0f;
        packet.field14 = 0xC;
        packet.field1C = 10.0f;
        packet.field16 = 7;
        packet.field00 = 0;
        packet.field02 = 0xFF;
        packet.field04 = -0x40;
        packet.field06 = 0x3C;
        packet.field20 = 0x24;
        packet.field22 = 0x3C;
        packet.field2C = 0xC8;
        packet.field2D = 0x37;
        packet.field38 = 0;
        packet.field39 = 0xC;
        packet.field40 = 1;
        packet.field24 = -1.097f;
        packet.field28 = 0.37f;
        packet.field30 = 280.0f;
        packet.field34 = 390.0f;
        packet.field3C = 0.6f;
        packet.field44 = 1.0f;
        liquid_drop_emit(&packet.field00, &packet.position.x, 0, ((u8 *)&arg1)[3], group);
    }
    muzzle_flash_light_create(arg0, ((u8 *)&arg1)[3], group);
    view_color_flash_create(0xFF, 0xFF, 0xFF, ((random_u32() % 51U) + 0x96) & 0xFF,
                  (random_u32() % 5U) + 8, 0, ((u8 *)&arg1)[3], group);
}

void func_151DC6A0(void *, s32, s32);
void *memcpy(void *, const void *, u32);

void smoke_vent_create(void *arg0, s16 initialTimer, u8 arg2, u8 arg3, u8 arg4, s32 group) {
    struct {
        Vec3f header;
        f32 value;
        u8 byte;
    } packet;
    TimedEffect *temp_v0;

    if (arg2 != 0) {
        func_151DC6A0(arg0, arg4, group);
    }
    packet.header = *(Vec3f *)arg0;
    packet.value = 0.0f;
    packet.byte = arg3;
    temp_v0 = timer_callback_object_create(initialTimer, -1, 0x5B, -1, 1, 0, 0x14, (s32)arg4, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x14U);
    }
}
typedef struct Game209B50SpawnExtension {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} Game209B50SpawnExtension;
typedef struct Game209B50SpawnState {
    Vec3f position;
    f32 counter;
    u8 useTable;
} Game209B50SpawnState;

void smoke_vent_update(TimedEffect *arg0) {
    Game209B50SpawnState *state;
    SpriteEffectParams packet;

    state = (Game209B50SpawnState *)(arg0 + 1);
    state->counter += (0.136f + random_fraction() * 0.12100001f) * gFrameTimeStep;
    if (state->counter > 1.0f) {
        Game209B50SpawnExtension extension;
        extension.z = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        extension.field0 = 0;
        extension.field1 = 0;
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
        if (state->useTable == 0) {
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
            extension.field2 = random_u32() % 5U + 4;
            extension.field3 = random_u32() % 5U + 4;
            extension.x = random_fraction() * 50.0f;
            extension.y = random_fraction() * 50.0f;
            packet.gravity = random_fraction() * 0.15100001f + 0.19100001f;
            packet.flags &= ~0xC0;
            packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
            packet.alpha = random_u32() % 56U + 0xC8;
            packet.timer = random_u32() % 36U + 0x6E;
            packet.halfWidth = packet.halfHeight = random_fraction() * 370.0f + 403.0f;
            if (state->useTable != 0) {
                const u8 tableA[3][3] = { { 0xEF, 0xE0, 0xCD }, { 0x9E, 0x9C, 0xA0 }, { 0x9E, 0x9C, 0xA0 } };
                u8 index;
                const u8 tableB[3][3] = { { 0x30, 0x30, 0x30 }, { 0x9A, 0x69, 0xD2 }, { 0xD5, 0x83, 0x91 } };
                index = random_u32() % 3U;
                packet.red = tableA[index][0];
                packet.green = tableA[index][1];
                packet.blue = tableA[index][2];
                packet.colorAlpha = 0xFF;
                packet.red2 = tableB[index][0];
                packet.green2 = tableB[index][1];
                packet.blue2 = tableB[index][2];
            }
            result = sprite_effect_create_with_ground(&packet, 0, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}
