#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FC9E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

extern void ground_vapor_create_near_camera(void *arg0, f32 arg1, f32 arg2);

void player_ground_vapor_update(s32 arg0) {
    ground_vapor_create_near_camera(&gActors[0], gActors[0].y_position + 300.0f, -10000.0f);
}
/* This unit's complete .data section, four zero words at 0x80088890-0x800888A0.
 * game_FE340 also updates them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088890 = 0;
s32 D_80088894 = 0;
s32 D_80088898 = 0;
s32 D_8008889C = 0;

void level_w1_poo_boss_update(s32 arg0) {
    s32 count;
    s32 temp_v1;

    count = gFrameTicks;
    D_80088890 += count * 0x1A;
    temp_v1 = count * 0x1C;
    D_80088894 -= temp_v1;
    D_80088898 -= temp_v1;
}

typedef struct GameFC9E0Command {
    u32 w0;
    u32 w1;
} GameFC9E0Command;

GameFC9E0Command *level_w1_poo_boss_draw(GameFC9E0Command *arg0) {
    { GameFC9E0Command *command = arg0++; command->w0 = 0xF2000000 | (((D_80088890 >> 7) & 0xFFF) << 12) | ((D_80088894 >> 7) & 0xFFF); command->w1 = 0x47E47E; }
    { GameFC9E0Command *command = arg0++; command->w0 = 0xF2000000 | (((D_80088898 >> 7) & 0xFFF) << 12) | ((D_8008889C >> 7) & 0xFFF); command->w1 = 0x0147E47E; }
    return arg0;
}
void *memcpy(void *, const void *, u32);

void func_150CF680(s16 arg0, u8 arg1, s32 group) {
    ScreenEffectParams params;
    struct {
        u8 mode;
        f32 x, y, z;
    } motion;
    ScreenEffect *result;

    motion.mode = 0;
    motion.x = 0.0f;
    motion.y = params.x = -300.0f;
    motion.z = 0.0f;
    params.y = 72.0f;
    params.halfWidth = params.halfHeight = 7.5f;
    params.texture = 0xC1;
    params.timer = arg0;
    params.flags = 0x31;
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    params.eventCallback = 8;
    params.env[0] = 0xFF;
    params.env[1] = 0xFF;
    params.env[2] = 0xFF;
    params.env[3] = 0xFF;
    params.prim[0] = 0xFF;
    params.prim[1] = 0xFF;
    params.prim[2] = 0xFF;
    params.prim[3] = 0xFF;
    params.unk_23 = 0xFF;
    params.renderFlags = 0;
    params.geometrySet = 0x200004;
    params.geometryClear = 0x9F0601;
    params.primMode = 0;
    params.envMode = 0xA;
    params.renderMode = 0x17;
    params.combineMode = 0x44;
    params.renderFlags2 = 0x80;
    params.renderFlags3 = 0x20;
    params.view = gViewLastIndex;
    params.scaleS = params.scaleT = 1.0f;
    params.offsetS = params.offsetT = 0.0f;
    result = screen_effect_create(&params, 0xC, 0, 0, 0x10, arg1, group);
    if (result != NULL) {
        memcpy(result + 1, &motion, sizeof(motion));
    }
}
f32 sinf(f32);
f32 random_fraction(void);

typedef struct GameFC9E0Position2 {
    f32 x, y;
} GameFC9E0Position2;

typedef struct GameFC9E0SpawnPacket {
    GameFC9E0Position2 position;
    f32 halfWidth, halfHeight;
    s8 texture;
    u8 unk_11;
    s16 timer, flags, fadeTime, fadeRate;
    u8 eventCallback, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, unk_23;
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    s8 primMode, envMode;
    u8 unk_42[2];
    s8 view;
    u8 unk_45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} GameFC9E0SpawnPacket;

typedef struct GameFC9E0State {
    u8 flags;
    u8 pad01[3];
    f32 phase, originX, deltaX;
} GameFC9E0State;

typedef struct GameFC9E0Actor {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[3];
    GameFC9E0Position2 position;
    u8 unk_18[0x58];
    GameFC9E0State state;
} GameFC9E0Actor;

s32 func_150CF800(GameFC9E0Actor *arg0) {
    f32 phase;
    GameFC9E0SpawnPacket packet;
    GameFC9E0Motion motion;
    GameFC9E0State *state;
    ScreenEffect *result;
    s8 i;
    u8 flags;
    u32 random;

    state = &arg0->state;
    if (state->flags & 1) {
        state->phase += 0.19000001f * gFrameTimeStep;
        phase = state->phase;
        if (phase >= 1.0f) {
            state->phase = 1.0f;
            state->flags &= 0xFFFE;
            i = (random_u32() & 3) + 2;
            motion.height = arg0->position.y + 15.0f;
            packet.position = arg0->position;
            packet.fadeTime = 0xC;
            packet.fadeRate = 0x15;
            packet.eventCallback = 0;
            packet.envRed = 0xFF;
            packet.envGreen = 0xFF;
            packet.envBlue = 0xFF;
            packet.primRed = 0xFF;
            packet.primGreen = 0xFF;
            packet.primBlue = 0xFF;
            packet.primAlpha = 0xFF;
            packet.unk_23 = 0xFF;
            packet.renderFlags = 0;
            packet.geometrySet = 0x200004;
            packet.geometryClear = 0x9F0601;
            packet.primMode = 0;
            packet.envMode = 0xA;
            packet.renderMode = 0x17;
            packet.combineMode = 0x44;
            packet.renderFlags2 = 0x80;
            packet.renderFlags3 = 0x20;
            packet.scaleS = 1.0f;
            packet.scaleT = 1.0f;
            packet.offsetT = 0.0f;
            packet.offsetS = 0.0f;
            packet.view = gViewLastIndex;
            for (; i > 0; i--) {
                packet.envAlpha = random_u32() % 101U + 0x9B;
                packet.texture = gLiquidDropTextureCallbacks[2]();
                random = random_u32();
                // RULE-EXCEPTION: int literal, the reference keeps 2.0f live in $f20 (0x150CF9DC lui $at,0x4000; mtc1 $at,$f20); 2.0f scores 2105 with frame 0x100
                math_polar_to_xy((random % 65U) - 0xA0, random_fraction() * 2 + 2.5f, &motion.x, &motion.y);
                motion.z = random_fraction() * 0.333f + 0.404f;
                packet.halfWidth = packet.halfHeight = random_fraction() * 1.79f + 1.6999999f;
                packet.timer = random_u32() % 26U + 0x1E;
                flags = (random_u32() & 1) ? 2 : 0;
                // RULE-EXCEPTION: reuse, the reference keeps the raw random and the 4/0 flag in $s0 (0x150CFA38 or s0,v0; 0x150CFAE8 addiu s0,zero,4); a separate u32 local scores 1707 with frame 0x110
                random = (random_u32() & 1) ? 4 : 0;
                // RULE-EXCEPTION: flag spelling, | 0x38 renumbers the temporaries from 0x150CFAF4 (or t9,t4,s1; ori t7,t9,0x38) and scores 60; | 8 | 0x30 and | 0x18 | 0x20 also 60
                packet.flags = random | 1 | flags | 8 | 0x10 | 0x20;
                result = screen_effect_create(&packet, 0xD, 0, 0, 0x10, arg0->unk_C, arg0->group);
                if (result != NULL) {
                    memcpy(result + 1, &motion, 0x10);
                }
            }
            phase = state->phase;
        }
        arg0->position.x = state->originX + phase * state->deltaX;
        arg0->position.y = sinf(state->phase * 3.1415927f) * -17.5f + 72.0f;
    }
    return 1;
}
void func_150CFBEC(ScreenEffect *arg0, f32 *arg1, u8 arg2) {
    GameFC9E0State *temp_v0;

    temp_v0 = (GameFC9E0State *)(arg0 + 1);
    if (arg2 == 0x52) {
        temp_v0->flags = (u8)(temp_v0->flags | 1);
        temp_v0->phase = 0.0f;
        temp_v0->originX = (f32) arg0->x;
        temp_v0->deltaX = (f32) (*arg1 - arg0->x);
    }
}
void func_150CFC38(f32 arg0) {
    f32 sp1C;

    sp1C = arg0;
    screen_effect_send_event(&sp1C, 0x52);
}
