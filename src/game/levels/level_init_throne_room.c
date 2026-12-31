#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_throne_room.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_3E890.md
 */

typedef struct {
    f32 values[9];
    s32 handles[8];
    s32 count;
    f32 scale;
    s16 angles[4];
    u8 colors[4];
    u8 mode;
} Game3E890SceneParameters;
typedef struct { f32 values[7]; } Game3E890SceneExtra;

void *memcpy(void *, const void *, u32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *,
                  u8, u8, u8, u8, s8, u8, s32);

void level_w5_throne_room_init(void) {
    Game3E890SceneParameters parameters;
    BeamEffectParams descriptor;
    Game3E890SceneExtra extra;
    s32 result;

    extra.values[0] = 1.042f;
    extra.values[1] = 0.901f;
    extra.values[2] = 1.201f;
    extra.values[4] = 0.0f;
    extra.values[5] = 7.0f;
    extra.values[6] = 0.7023f;
    descriptor.position.z = 2337.0f;
    descriptor.unk_28.z = 2220.0f;
    parameters.values[4] = 0.41f;
    descriptor.texture = 3;
    descriptor.modes = 0x3403;
    descriptor.timer = 0x12C;
    descriptor.red = 0xE6;
    extra.values[3] = 1.0f;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.green = 0x64;
    descriptor.blue = 0;
    descriptor.colorAlpha = 0xFF;
    descriptor.width = 100.0f;
    descriptor.height = 100.0f;
    descriptor.position.x = 520.0f;
    descriptor.position.y = 72.0f;
    descriptor.unk_28.x = 520.0f;
    descriptor.unk_28.y = 72.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.flags = 0xD2012;
    descriptor.intensity = 0xFF;
    descriptor.alpha = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    parameters.values[1] = 175.5f;
    parameters.values[0] = 175.5f;
    parameters.values[3] = 115.4f;
    parameters.values[2] = 115.4f;
    parameters.colors[0] = 0;
    parameters.colors[1] = 0;
    parameters.colors[2] = 0;
    parameters.colors[3] = 0;
    parameters.scale = 1.0f;
    parameters.mode = 0;
    parameters.values[5] = 0.2f;
    parameters.values[6] = 0.35f;
    parameters.values[7] = 0.35f;
    parameters.values[8] = 0.000001f;
    result = flare_beam_effect_create(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        memcpy((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position.x = -520.0f;
    descriptor.unk_28.x = -520.0f;
    descriptor.position.y = 72.0f;
    descriptor.unk_28.y = 72.0f;
    descriptor.position.z = 2337.0f;
    descriptor.unk_28.z = 2220.0f;
    result = flare_beam_effect_create(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        memcpy((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position.y = 70.0f;
    descriptor.unk_28.y = 70.0f;
    descriptor.position.z = 926.0f;
    descriptor.unk_28.z = 926.0f;
    descriptor.position.x = -710.0f;
    descriptor.unk_28.x = -584.0f;
    result = flare_beam_effect_create(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        memcpy((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position.x = 506.0f;
    descriptor.unk_28.x = 506.0f;
    descriptor.position.y = 47.0f;
    descriptor.unk_28.y = 47.0f;
    descriptor.position.z = -339.0f;
    descriptor.unk_28.z = -208.0f;
    result = flare_beam_effect_create(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        memcpy((void *)(result + 0x170), &extra, 0x1CU);
    }
}
typedef struct UndersideBeamMotion {
    void *owner;
    u8 id;
    f32 widthBase, heightBase, widthRange, shortHeightRange, targetWidth, targetHeight, longHeightRange;
    f32 widthTimer, heightTimer, alphaBase, alphaRange, targetAlpha, alphaTimer, alpha;
    f32 widthScale, lengthScale, targetWidthScale, targetLengthScale;
    void *controller;
    f32 ownerScale;
    s8 flags;
} UndersideBeamMotion;

typedef struct UndersideBeamController {
    u8 unk_00[0x28];
    UndersideBeamState controller;
} UndersideBeamController;

void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void actor_create_underside_beam(Actor *owner, u8 eventKey, s32 group) {
    UndersideBeamController *created;
    UndersideBeamState controller;
    UndersideBeamState *state;

    controller.owner = owner;
    controller.id = owner->unique_id;
    controller.effect = NULL;
    controller.light = 0;
    created = timer_callback_object_create(0x12C, -1, 0x54, -1, 0, 0x34, 0x10, eventKey, group);
    state = &created->controller;
    if (created != NULL) {
        memcpy(state, &controller, 0x10);
        {
            UndersideBeamMotion motion;
            BeamEffectParams effect;
            struct {
                LightSettings settings;
                s32 position[3];
            } light;
            s32 mode;

            motion.flags = 0;
            motion.ownerScale = (owner->xz_scale + owner->y_scale) * 0.5f;
            motion.owner = owner;
            motion.id = owner->unique_id;
            motion.widthBase = 15.045272f;
            motion.widthRange = 5.8676558f;
            motion.targetWidth = 12.111444f;
            motion.heightBase = 0.396174f;
            motion.widthTimer = 0.0f;
            motion.heightTimer = 0.0f;
            motion.alphaTimer = 0.0f;
            effect.width = 0.0f;
            effect.height = 0.0f;
            motion.alpha = 0.0f;
            motion.targetWidthScale = 1.0f;
            motion.widthScale = 1.0f;
            motion.targetLengthScale = 1.0f;
            motion.lengthScale = 1.0f;
            motion.controller = created;
            effect.texture = 0x5F;
            effect.callbackSet = 9;
            effect.modes = 0x2203;
            effect.timer = 0x12C;
            effect.frame = 0;
            effect.frameSpeed = 0;
            effect.red = 0xFF;
            effect.green = 0xFF;
            effect.blue = 0xFF;
            effect.colorAlpha = 0xFF;
            motion.shortHeightRange = 0.1042563f;
            motion.longHeightRange = 0.5197371f;
            motion.targetHeight = 0.34404588f;
            motion.alphaBase = 160.0f;
            motion.alphaRange = 95.0f;
            motion.targetAlpha = 207.5f;
            effect.position = gVectorZero;
            effect.unk_28 = gVectorZero;
            effect.unk_34.x = 1.0f;
            effect.unk_34.y = 1.0f;
            effect.unk_34.z = 1.0f;
            effect.flags = 0x40EC0000;
            effect.alpha = 0;
            effect.intensity = 0xFF;
            effect.unk_46 = 0;
            effect.unk_47 = 7;
            effect.visibility = 0;
            mode = (random_u32() & 1) ? 2 : 0;
            state->effect = beam_effect_create_with_colors(&effect, &gBeamDefaultColors, 0, 0x25, 0,
                                    0x1D, mode + 1, 0, 0, 0x5C, eventKey, group);
            if (state->effect != NULL) {
                memcpy(state->effect + 1, &motion, sizeof(motion));
            }
            light.settings.flags = 2;
            light.settings.updateCallback = -1;
            light.settings.timer = 0x12C;
            light.settings.callbackSet = 0;
            light.position[0] = 0;
            light.position[1] = 0;
            light.position[2] = 0;
            state->light = light_effect_create(&light.settings, light.position, 0x28, 0xFF, 0xFF,
                                        0xFF, 0xFF, 1, 0, eventKey, group);
        }
    }
}
void *memcpy(void *, const void *, u32);

typedef struct Game3E890Packet {
    void *owner;
    u8 type;
    u8 pad5;
    s16 field6;
} Game3E890Packet;

void actor_create_joint_arcs(Actor *owner, u8 arg1, s32 group) {
    Game3E890Packet packet;
    u8 *temp_v0;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.field6 = 0;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x55, -1, 0, 0x42, 8, (s32)arg1, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 8);
    }
}
