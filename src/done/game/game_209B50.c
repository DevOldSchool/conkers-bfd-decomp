#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_209B50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

typedef struct Game209B50Vector {
    f32 values[3];
} Game209B50Vector;

void func_15103254(s32, s32, f32, void *, s32, u8, s32);
void func_15150178(s16 *, f32 *, s32, u8, s32);
void func_15182670(u8, u8, u8, s32, s16, u8, u8, s32);
f32 func_150ADA68(void);

typedef struct Game209B50Secondary {
    s16 field00, field02, field04, field06;
    Game209B50Vector position;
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
    func_15103254((s16)((func_150ADA20() % 5U) + 0xC), ((func_150ADA20() % 56U) + 0xC8) & 0xFF,
                  (func_150ADA68() * 600.0f) + 1700.0f, arg0, 0xFF, ((u8 *)&arg1)[3], group);
    {
        Game209B50Secondary packet;

        packet.position = *(Game209B50Vector *)arg0;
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
        func_15150178(&packet.field00, packet.position.values, 0, ((u8 *)&arg1)[3], group);
    }
    func_151D3F14(arg0, ((u8 *)&arg1)[3], group);
    func_15182670(0xFF, 0xFF, 0xFF, ((func_150ADA20() % 51U) + 0x96) & 0xFF,
                  (func_150ADA20() % 5U) + 8, 0, ((u8 *)&arg1)[3], group);
}

void func_151DC6A0(void *, s32, s32);
void *func_10022EC0(void *, const void *, u32);

void func_151DC8BC(void *arg0, s16 initialTimer, u8 arg2, u8 arg3, u8 arg4, s32 group) {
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
    temp_v0 = func_15149130(initialTimer, -1, 0x5B, -1, 1, 0, 0x14, (s32)arg4, group);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 1, &packet, 0x14U);
    }
}
typedef struct Game209B50SpawnPacket {
    u32 geometrySet, geometryClear;
    s16 modes, timer;
    u32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Game209B50Vector position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    u32 flags;
    u8 pad5C[4];
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 pad66[0xA];
} Game209B50SpawnPacket;
typedef struct Game209B50SpawnExtension {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} Game209B50SpawnExtension;
typedef struct Game209B50SpawnState {
    Game209B50Vector position;
    f32 counter;
    u8 useTable;
} Game209B50SpawnState;

void func_151DC97C(TimedEffect *arg0) {
    Game209B50SpawnState *state;
    Game209B50SpawnPacket packet;

    state = (Game209B50SpawnState *)(arg0 + 1);
    state->counter += (0.136f + func_150ADA68() * 0.12100001f) * D_800BE9A4;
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
        packet.field60 = 8;
        packet.field61 = 6;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x78;
        packet.intensity = 0xFF;
        packet.field24 = 1.006579f;
        packet.position = state->position;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.velocityX = 0.0f;
        packet.velocityY = 0.0f;
        packet.velocityZ = 0.0f;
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
            extension.field2 = func_150ADA20() % 5U + 4;
            extension.field3 = func_150ADA20() % 5U + 4;
            extension.x = func_150ADA68() * 50.0f;
            extension.y = func_150ADA68() * 50.0f;
            packet.gravity = func_150ADA68() * 0.15100001f + 0.19100001f;
            packet.flags &= ~0xC0;
            packet.flags |= (func_150ADA20() & 1 ? 0x40 : 0) | (func_150ADA20() & 1 ? 0x80 : 0);
            packet.alpha = func_150ADA20() % 56U + 0xC8;
            packet.timer = func_150ADA20() % 36U + 0x6E;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 370.0f + 403.0f;
            if (state->useTable != 0) {
                const u8 tableA[3][3] = { { 0xEF, 0xE0, 0xCD }, { 0x9E, 0x9C, 0xA0 }, { 0x9E, 0x9C, 0xA0 } };
                u8 index;
                const u8 tableB[3][3] = { { 0x30, 0x30, 0x30 }, { 0x9A, 0x69, 0xD2 }, { 0xD5, 0x83, 0x91 } };
                index = func_150ADA20() % 3U;
                packet.red = tableA[index][0];
                packet.green = tableA[index][1];
                packet.blue = tableA[index][2];
                packet.colorAlpha = 0xFF;
                packet.red2 = tableB[index][0];
                packet.green2 = tableB[index][1];
                packet.blue2 = tableB[index][2];
            }
            result = func_15130280(&packet, 0, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                func_10022EC0(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}
