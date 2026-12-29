#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_19E040.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

/* Offset and velocity directions of the six fragments.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A6E90[6][3] = {
    { 37.2f, -15.0f, -46.8f },
    { -19.6f, 49.8f, -47.1f },
    { 13.8f, 59.7f, 30.0f },
    { 27.8f, -30.3f, 44.0f },
    { -37.4f, -47.6f, -32.9f },
    { -48.2f, -16.0f, 30.4f },
};

typedef struct Game70F4CEntry {
    u16 kind;
    u16 pad2;
    f32 position[3];
    f32 rotation[3];
} Game70F4CEntry;

/* Model, position and rotation of each fragment. */
static const Game70F4CEntry D_800A6ED8[6] = {
    { 338, 0, { -6.0f, 84.0f, 89.0f }, { -40.0f, 0.0f, 0.0f } },
    { 338, 0, { 89.0f, 75.0f, -57.0f }, { -40.0f, 120.0f, 0.0f } },
    { 338, 0, { -79.0f, 59.0f, -57.0f }, { -40.0f, 240.0f, 0.0f } },
    { 338, 0, { 92.0f, -60.0f, -59.0f }, { 30.0f, 60.0f, 0.0f } },
    { 338, 0, { 19.0f, -59.0f, -89.0f }, { 37.0f, 180.0f, 0.0f } },
    { 338, 0, { -92.0f, -66.0f, 55.0f }, { 36.0f, 300.0f, 0.0f } },
};

typedef struct Game70F4CPacket {
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    f32 random[3];
    f32 scale[3];
    s32 life;
    s32 texture;
    u32 pad44;
    f32 color[3];
    u8 flags[10];
    u8 pad5E[2];
} Game70F4CPacket;

s32 shared_model_load(s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_151718F0(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);

void func_15170B90(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 group) {
    f32 originX;
    Game70F4CPacket packet;
    f32 originY;
    f32 originZ;
    s32 index;
    s32 texture;
    s32 kind;
    f32 x;

    originX = *(s16 *)(arg0 + 0x10);
    originY = *(s16 *)(arg0 + 0x12);
    originZ = *(s16 *)(arg0 + 0x14);
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.life = 60;
    packet.color[0] = 0.3f;
    packet.color[1] = -0.7f;
    packet.flags[0] = 2;
    packet.color[2] = -0.2f;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.flags[5] = 60;
    packet.flags[7] = arg2;
    packet.flags[8] = 0;
    packet.flags[9] = 0;
    index = 0;
    do {
        if (arg3 & 2) {
            const u8 kinds[6] = { 7, 2, 3, 8, 9, 10 };
            kind = kinds[index];
        } else if (arg3 & 1) {
            kind = arg1 + index;
        } else {
            kind = arg1;
        }
        texture = shared_model_load(kind);
        x = D_800A6E90[index][0];
        packet.position[0] = x + originX;
        packet.position[1] = D_800A6E90[index][1] + originY;
        packet.position[2] = D_800A6E90[index][2] + originZ;
        packet.flags[6] = kind;
        packet.velocity[0] = x * 0.08f;
        packet.velocity[1] = fabsf(D_800A6E90[index][1]) * 0.08f + 7;
        packet.velocity[2] = D_800A6E90[index][2] * 0.08f;
        packet.velocity[0] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.velocity[1] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.velocity[2] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.random[0] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.random[1] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.random[2] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.texture = texture;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, arg4, group);
        index++;
    } while (index != 6);
    func_151718F0(originX, originY - 80.0f, originZ, 70.0f, 500,
                  0.00457763671875f, 0, 10, arg4, group);
    *(s8 *)(arg0 + 0x6E) = 1;
}


void func_15170B90(s32, s32, s32, s32, u8, s32);

void func_15170EC4(s32 arg0, u8 arg1, s32 group) {
    switch (gLevel) {
    case LEVEL_W1_BRONTO_CAVERN:
        func_15170B90(arg0, 1, 1, 1, (s32)arg1, group);
        return;
    case LEVEL_W1_BARN_ARENA:
        func_15170B90(arg0, 0xA9, 8, 0, (s32)arg1, group);
        return;
    }
}

s32 shared_model_load(s32);
f32 random_fraction(void);
f32 fabsf(f32);

void func_15170F4C(u8 *arg0, u8 arg1, s32 group) {
    f32 rate;
    Game70F4CPacket packet;
    s32 count;
    f32 originX;
    f32 originY;
    f32 originZ;
    const Game70F4CEntry *entry;
    s32 index;
    s32 texture;

    packet.flags[8] = 2;
    packet.flags[9] = 1;
    packet.flags[7] = 6;
    packet.flags[5] = 0;
    count = 6;
    entry = D_800A6ED8;
    index = 0;
    originX = ((PlacedObject *)arg0)->x;
    originY = ((PlacedObject *)arg0)->y;
    originZ = ((PlacedObject *)arg0)->z;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 2.0f;
    packet.scale[1] = 2.0f;
    packet.scale[2] = 2.0f;
    packet.life = 60;
    packet.flags[0] = 2;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.color[0] = 0.3f;
    packet.color[1] = -0.7f;
    packet.color[2] = -0.2f;
    rate = 0.1f;
    do {
        texture = shared_model_load(entry->kind);
        packet.flags[6] = entry->kind;
        packet.position[0] = entry->position[0] + originX;
        packet.position[1] = entry->position[1] + originY;
        packet.position[2] = entry->position[2] + originZ;
        packet.velocity[0] = entry->position[0] * 0.09f;
        packet.velocity[1] = fabsf(entry->position[1]) * 0.23f;
        packet.velocity[2] = entry->position[2] * 0.09f;
        packet.rotation[0] = entry->rotation[0];
        packet.rotation[1] = entry->rotation[1];
        packet.rotation[2] = entry->rotation[2];
        packet.random[0] = packet.rotation[0] * rate;
        packet.random[1] = random_fraction() * 4.0f - 2.0f;
        packet.random[2] = random_fraction() * 10.0f - 5.0f;
        packet.texture = texture;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, arg1, group);
        index++;
        entry++;
    } while (index < count);
    ((PlacedObject *)arg0)->disabled = 1;
}


void func_150C3D5C(void);
void actor_remove(u8 *, s32);

void func_151711C4(u8 *arg0) {
    if (arg0[4] == 0x33) {
        func_150C3D5C();
    }
    actor_remove(arg0, 1);
}
void func_15171200(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                   f32 arg8, s32 arg9, s32 life, f32 arg11, u8 arg12, s32 group) {
    s32 i;
    Game70F4CPacket packet;
    f32 range;
    s32 texture;
    f32 size;
    f32 driftX;
    f32 lift;
    f32 driftZ;
    f32 spread;

    range = arg7 - arg6;
    packet.life = life;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.color[0] = arg11 * -0.75f;
    packet.color[1] = arg11;
    packet.flags[0] = 2;
    packet.flags[1] = 255;
    packet.flags[2] = 0;
    packet.flags[3] = 0;
    packet.flags[4] = 0;
    packet.flags[6] = arg1;
    packet.flags[7] = arg9;
    packet.flags[8] = 1;
    packet.flags[9] = 1;
    arg8 *= 1.5258789e-05f;
    packet.color[2] = -0.2f;
    spread = arg5 * 6.1035157e-06f;
    arg5 *= 0.8f;
    for (i = 0; i < arg0; i++) {
        packet.position[0] = (f32)((s32)random_u32() >> 16) * arg8 + arg2;
        packet.position[1] = (f32)((s32)random_u32() >> 16) * arg8 + arg3;
        packet.position[2] = (f32)((s32)random_u32() >> 16) * arg8 + arg4;
        texture = shared_model_load(arg1);
        packet.texture = texture;
        driftX = (f32)((s32)random_u32() >> 16) * 0.00022888184f;
        packet.velocity[0] = driftX;
        lift = (f32)(random_u32() & 0xFFFF) * spread + arg5;
        packet.velocity[1] = lift;
        driftZ = (f32)((s32)random_u32() >> 16) * 0.00022888184f;
        packet.velocity[2] = driftZ;
        packet.random[0] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.random[1] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.random[2] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.scale[0] = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + arg6;
        packet.scale[1] = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + arg6;
        size = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + arg6;
        packet.flags[5] = (packet.scale[1] + packet.scale[0] + size) * 6.666667f + 20.0f;
        packet.scale[2] = size;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, arg12, group);
    }
}
