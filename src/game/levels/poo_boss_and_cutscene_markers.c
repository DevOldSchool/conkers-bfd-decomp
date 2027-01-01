#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/poo_boss_and_cutscene_markers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

extern void ground_vapor_create_near_camera(void *arg0, f32 arg1, f32 arg2);

void player_ground_vapor_update(s32 arg0) {
    ground_vapor_create_near_camera(&gActors[0], gActors[0].y_position + 300.0f, -10000.0f);
}
/* This unit's complete .data section, four zero words at 0x80088890-0x800888A0.
 * u_bend_and_split_spray also updates them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gLevelTile0ScrollS = 0;
s32 gLevelTile0ScrollT = 0;
s32 gLevelTile1ScrollS = 0;
s32 gLevelTile1ScrollT = 0;

void level_w1_poo_boss_update(s32 arg0) {
    s32 ticks;
    s32 scrollStep;

    ticks = gFrameTicks;
    gLevelTile0ScrollS += ticks * 0x1A;
    scrollStep = ticks * 0x1C;
    gLevelTile0ScrollT -= scrollStep;
    gLevelTile1ScrollS -= scrollStep;
}

typedef struct LevelTileCommand {
    u32 w0;
    u32 w1;
} LevelTileCommand;

LevelTileCommand *level_w1_poo_boss_draw(LevelTileCommand *gdl) {
    { LevelTileCommand *command = gdl++; command->w0 = 0xF2000000 | (((gLevelTile0ScrollS >> 7) & 0xFFF) << 12) | ((gLevelTile0ScrollT >> 7) & 0xFFF); command->w1 = 0x47E47E; }
    { LevelTileCommand *command = gdl++; command->w0 = 0xF2000000 | (((gLevelTile1ScrollS >> 7) & 0xFFF) << 12) | ((gLevelTile1ScrollT >> 7) & 0xFFF); command->w1 = 0x0147E47E; }
    return gdl;
}
void *memcpy(void *, const void *, u32);

void cutscene_create_hopping_marker(s16 lifetime, u8 eventKey, s32 group) {
    ScreenEffectParams params;
    struct {
        u8 flags;
        f32 phase, originX, deltaX;
    } motion;
    ScreenEffect *result;

    motion.flags = 0;
    motion.phase = 0.0f;
    motion.originX = params.x = -300.0f;
    motion.deltaX = 0.0f;
    params.y = 72.0f;
    params.halfWidth = params.halfHeight = 7.5f;
    params.texture = 0xC1;
    params.timer = lifetime;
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
    params.intensity = 0xFF;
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
    result = screen_effect_create(&params, 0xC, 0, 0, 0x10, eventKey, group);
    if (result != NULL) {
        memcpy(result + 1, &motion, sizeof(motion));
    }
}
f32 sinf(f32);
f32 random_fraction(void);

typedef struct CutsceneMarkerPoint {
    f32 x, y;
} CutsceneMarkerPoint;

typedef struct CutsceneMarkerParticleParams {
    CutsceneMarkerPoint position;
    f32 halfWidth, halfHeight;
    s8 texture;
    u8 unk_11;
    s16 timer, flags, fadeTime, fadeRate;
    u8 eventCallback, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, intensity;
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    s8 primMode, envMode;
    u8 unk_42[2];
    s8 view;
    u8 unk_45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} CutsceneMarkerParticleParams;

typedef struct CutsceneMarkerState {
    u8 flags;
    u8 unk_1[3];
    f32 phase, originX, deltaX;
} CutsceneMarkerState;

typedef struct CutsceneMarker {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    CutsceneMarkerPoint position;
    u8 unk_18[0x58];
    CutsceneMarkerState state;
} CutsceneMarker;

s32 cutscene_marker_update(CutsceneMarker *marker) {
    f32 phase;
    CutsceneMarkerParticleParams packet;
    CutsceneMarkerParticleMotion motion;
    CutsceneMarkerState *state;
    ScreenEffect *result;
    s8 remaining;
    u8 flags;
    u32 random;

    state = &marker->state;
    if (state->flags & 1) {
        state->phase += 0.19000001f * gFrameTimeStep;
        phase = state->phase;
        if (phase >= 1.0f) {
            state->phase = 1.0f;
            state->flags &= 0xFFFE;
            remaining = (random_u32() & 3) + 2;
            motion.bounceY = marker->position.y + 15.0f;
            packet.position = marker->position;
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
            packet.intensity = 0xFF;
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
            for (; remaining > 0; remaining--) {
                packet.envAlpha = random_u32() % 101U + 0x9B;
                packet.texture = gLiquidDropTextureCallbacks[2]();
                random = random_u32();
                // RULE-EXCEPTION: int literal, the reference keeps 2.0f live in $f20 (0x150CF9DC lui $at,0x4000; mtc1 $at,$f20); 2.0f scores 2105 with frame 0x100
                math_polar_to_xy((random % 65U) - 0xA0, random_fraction() * 2 + 2.5f, &motion.velocityX,
                                 &motion.velocityY);
                motion.accelerationY = random_fraction() * 0.333f + 0.404f;
                packet.halfWidth = packet.halfHeight = random_fraction() * 1.79f + 1.6999999f;
                packet.timer = random_u32() % 26U + 0x1E;
                flags = (random_u32() & 1) ? 2 : 0;
                // RULE-EXCEPTION: reuse, the reference keeps the raw random and the 4/0 flag in $s0 (0x150CFA38 or s0,v0; 0x150CFAE8 addiu s0,zero,4); a separate u32 local scores 1707 with frame 0x110
                random = (random_u32() & 1) ? 4 : 0;
                // RULE-EXCEPTION: flag spelling, | 0x38 renumbers the temporaries from 0x150CFAF4 (or t9,t4,s1; ori t7,t9,0x38) and scores 60; | 8 | 0x30 and | 0x18 | 0x20 also 60
                packet.flags = random | 1 | flags | 8 | 0x10 | 0x20;
                result = screen_effect_create(&packet, 0xD, 0, 0, 0x10, marker->eventKey, marker->group);
                if (result != NULL) {
                    memcpy(result + 1, &motion, 0x10);
                }
            }
            phase = state->phase;
        }
        marker->position.x = state->originX + phase * state->deltaX;
        marker->position.y = sinf(state->phase * 3.1415927f) * -17.5f + 72.0f;
    }
    return 1;
}
void cutscene_marker_event(ScreenEffect *marker, f32 *targetX, u8 code) {
    CutsceneMarkerState *state;

    state = (CutsceneMarkerState *)(marker + 1);
    if (code == 0x52) {
        state->flags = (u8)(state->flags | 1);
        state->phase = 0.0f;
        state->originX = (f32) marker->x;
        state->deltaX = (f32) (*targetX - marker->x);
    }
}
void cutscene_hop_marker_to_x(f32 targetX) {
    f32 destination;

    destination = targetX;
    screen_effect_send_event(&destination, 0x52);
}
