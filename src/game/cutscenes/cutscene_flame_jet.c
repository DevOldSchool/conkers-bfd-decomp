#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_flame_jet.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_narrow_effect_record_cores.md
 */

typedef struct JetTrailEmission {
    f32 x;
    f32 y;
    f32 z;
    f32 widthBase;
    f32 widthRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    s16 countBase;
    s16 countRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s16 capacityBase;
    s16 capacityRange;
    s16 lifeBase;
    s16 lifeRange;
    s8 texture;
    s8 motionFlags;
    u8 unk_3A[2];
    s32 update;
    s32 callback;
    s32 endCallback;
    s32 hitCallback;
    s32 waterHitCallback;
    s32 unk_50;
    u8 intensity;
    u8 alpha;
} JetTrailEmission;

typedef struct JetParticleEmission {
    f32 x;
    f32 y;
    f32 z;
    s16 countBase;
    s16 countRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 gravityBase;
    s16 gravityRange;
    s8 callback;
    s8 flags;
    s16 fadeBase;
    s16 fadeRange;
    s16 frameStep;
    s16 scaleXBase;
    s16 scaleXRange;
    s16 scaleYBase;
    s16 scaleYRange;
    void *source;
    u8 intensity;
    u8 alpha;
} JetParticleEmission;

void motion_trail_emit(void *, u8);
void moving_effect_emit(JetParticleEmission *, u8, s32);
void *flame_jet_create(void *, s32, u8, s32);

void cutscene_create_flame_jet(void *owner, s32 mode, u8 eventKey) {
    JetTrailEmission packet;
    JetParticleEmission config;

    if (owner != NULL) {
        switch (mode) {
        case 0:
            flame_jet_create(owner, 1, eventKey, 0);
            packet.x = 177.90175f;
            packet.countBase = 8;
            packet.countRange = 8;
            packet.yawBase = -0x4B;
            packet.pitchBase = -0x26;
            packet.yawRange = 0x16;
            packet.pitchRange = 0x23;
            packet.capacityBase = 3;
            packet.capacityRange = 2;
            packet.lifeBase = 0x29;
            packet.lifeRange = 0;
            packet.texture = 0xA;
            packet.motionFlags = 0x28;
            packet.update = 1;
            packet.callback = 0;
            packet.endCallback = 0;
            packet.hitCallback = 0;
            packet.waterHitCallback = 0;
            packet.unk_50 = 0;
            packet.intensity = 0xFF;
            packet.alpha = 0xFF;
            packet.widthBase = 3.0f;
            packet.widthRange = 3.0f;
            packet.y = -13.388248f;
            packet.z = -1708.0238f;
            packet.speedBase = 9.0f;
            packet.speedRange = 8.0f;
            packet.gravityBase = 0.32f;
            packet.gravityRange = 0.0f;
            motion_trail_emit(&packet, eventKey);
            timer_callback_object_create_without_draw_callback(0x1E, -1, 0, 1, 0, 0, eventKey, 0);
            config.countBase = 6;
            config.countRange = 3;
            config.yawBase = -0x4A;
            config.pitchBase = -0x26;
            config.yawRange = 0x15;
            config.pitchRange = 0x23;
            config.x = 177.90175f;
            config.y = -13.388248f;
            config.z = -1708.0238f;
            config.speedBase = 1285.0f;
            config.speedRange = 1149.0f;
            config.lifeBase = 0xE;
            config.lifeRange = 0xE;
            config.gravityBase = -0x3D;
            config.gravityRange = 0x1C;
            config.callback = -1;
            config.flags = 0x12;
            config.fadeBase = 6;
            config.fadeRange = 6;
            config.frameStep = 0;
            config.scaleXBase = 0xAE;
            config.scaleXRange = 0x73;
            config.scaleYBase = 0x73;
            config.scaleYRange = 0x87;
            config.source = &gFlameJetParticleTexture;
            config.intensity = 0xFF;
            config.alpha = 0xFF;
            moving_effect_emit(&config, eventKey, 1);
            break;
        case 1:
            flame_jet_create(owner, 2, eventKey, 0);
            break;
        }
    }
}


void cutscene_flame_jet_emit_trails(TimedEffect *timer) {
    JetTrailEmission packet;

    packet.x = 177.90175f;
    packet.countBase = 1;
    packet.countRange = 2;
    packet.yawBase = -0x4B;
    packet.pitchBase = -0x26;
    packet.yawRange = 0x16;
    packet.pitchRange = 0x23;
    packet.capacityBase = 3;
    packet.capacityRange = 2;
    packet.lifeBase = 0x29;
    packet.lifeRange = 0;
    packet.widthBase = 2.0f;
    packet.widthRange = 2.0f;
    packet.texture = 0xA;
    packet.motionFlags = 0x28;
    packet.update = 1;
    packet.callback = 0;
    packet.endCallback = 0;
    packet.hitCallback = 0;
    packet.waterHitCallback = 0;
    packet.unk_50 = 0;
    packet.intensity = 0xFF;
    packet.alpha = 0xFF;
    packet.y = -13.388248f;
    packet.z = -1708.0238f;
    packet.speedBase = 7.0f;
    packet.speedRange = 5.0f;
    packet.gravityBase = 0.32f;
    packet.gravityRange = 0.0f;
    motion_trail_emit(&packet, timer->eventKey);
}
