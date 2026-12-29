#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_203E20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

/* The initial text is copied as one word. caption_draw_money formats the amount separately.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gMoneyCaptionText[4] = "500";
const u8 gMoneyCaptionFormat[5] = "$ %d";

extern void func_150D6730(s32 arg0, u8 arg1, s32 arg2);

void func_151D6970(s32 owner, s32 arg1) {
    if ((gLevel == LEVEL_W1_VOLCANO_RACE) || (gLevel == LEVEL_WMP_VOLCANO_RACE)) {
        func_150D6730(owner, 0xFF, 1);
    }
}
typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    u8 field2C;
    s8 field2D;
    u8 pad2E[2];
    f32 field30;
    f32 field34;
    s8 field38;
    s8 field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} Game203E20Secondary;

void collision_get_actor_ground(void *, void *);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
void liquid_drop_emit(s16 *, f32 *, void *, u8, s32);

void placed_object_emit_health_pickup_effects(PlacedObject *object, Actor *actor) {
    struct { u32 words[9]; } hit;
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    collision_get_actor_ground(&hit, actor);
    config.position.x = (f32)object->x;
    config.position.y = (f32)object->y;
    config.position.z = (f32)object->z;
    config.widthBase = 2.49f;
    config.countBase = 3;
    config.countRange = 3;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x2B;
    angles.pitchRange = 0x20;
    angles.yawBase = 0;
    config.capacityBase = 3;
    config.capacityRange = 2;
    config.lifeBase = 0x28;
    config.lifeRange = 0x14;
    config.alphaBase = 0x9B;
    config.alphaRange = 0x64;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.kind = 9;
    config.widthRange = 2.03f;
    config.gravityBase = 0.60800004f;
    config.gravityRange = 0.257f;
    config.speedBase = 17.0f;
    config.speedRange = 3.5f;
    config.chance = 0.4f;
    liquid_trail_emit(&angles, &config, &hit, 0xFF, 1);
    {
        Game203E20Secondary secondary;

        secondary.position[0] = (f32)object->x;
        secondary.position[1] = (f32)object->y;
        secondary.position[2] = (f32)object->z;
        secondary.field14 = 0xF;
        secondary.field16 = 6;
        secondary.field00 = 0;
        secondary.field02 = 0xFF;
        secondary.field04 = -0x40;
        secondary.field06 = 0xC;
        secondary.field20 = 0x3C;
        secondary.field22 = 0x2D;
        secondary.field2C = 0xC8;
        secondary.field2D = 0x37;
        secondary.field38 = 1;
        secondary.field39 = 9;
        secondary.field3C = 1.0f;
        secondary.field40 = 0;
        secondary.field44 = secondary.field3C;
        secondary.field18 = 10.0f;
        secondary.field1C = 6.0f;
        secondary.field24 = -1.506f;
        secondary.field28 = 0.814f;
        secondary.field30 = 44.0f;
        secondary.field34 = 88.0f;
        liquid_drop_emit(&secondary.field00, &secondary.position[0], &hit, 0xFFU, 1);
    }
}
typedef struct {
    s8 flags, updateCallback, updateCallback2, preCallback, postCallback, unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear, presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode, unk_2E[2];
    u8 colors[8];
    u8 unk_38, unk_39[3];
    void *actor;
    u8 actorKey, attachmentMode, unk_42[2];
    Vec3f position;
    u8 unk_50[4];
    s16 fadeTime, fadeRate;
} MoneyModelParams;
typedef struct {
    void *actor;
    u8 actorKey, unk_5[3];
    s32 amount;
    s16 fadeTime, fadeRate;
} MoneyCaptionParams;
typedef struct {
    s32 initialText;
    MoneyCaptionParams payload;
} MoneyCaptionInit;

void *memcpy(void *, const void *, u32);
s32 player_get_stat(s16, s16);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);
void *task_get_script_bss(s32);
void *caption_create(u8, u8 *, s16, s32, s8, u8, u8, s32);

void actor_create_money_display(Actor *owner, u8 eventKey, s32 group) {
    MoneyModelParams packet;
    void *raceState;

    packet.flags = 0x27;
    packet.updateCallback = -1;
    packet.updateCallback2 = 3;
    packet.preCallback = 1;
    packet.postCallback = -1;
    packet.timer = 0x96;
    packet.modelId = 0xA5;
    packet.animationSet = 0x17;
    packet.geometrySet = 0x220405;
    packet.geometryClear = 0x40200;
    packet.envColorMode = 8;
    packet.presetIndex = 1;
    packet.combineWord = 0x38;
    packet.modeBits1 = 0x80;
    packet.unk_38 = 0;
    packet.state = 0;
    packet.primColorMode = 0;
    packet.modeBits2 = 0x20;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0xFF;
    packet.colors[5] = 0xFF;
    packet.colors[6] = 0xFF;
    packet.colors[7] = 0xFF;
    packet.actor = owner;
    packet.actorKey = owner->unique_id;
    packet.attachmentMode = 1;
    packet.position = gVectorZero;
    packet.fadeTime = 8;
    packet.fadeRate = 0x1F;
    animated_model_effect_create((s32)&packet, 0, 1.0f, 0, 0, 0, eventKey, group);
    {
        MoneyCaptionInit work;
        void *caption;
        s32 nextStage;

        work.payload.actor = owner;
        work.initialText = *(s32 *)gMoneyCaptionText;
        work.payload.actorKey = owner->unique_id;
        work.payload.fadeTime = 8;
        work.payload.fadeRate = 0x1F;
        work.payload.amount = player_get_stat(0, 6);
        raceState = task_get_script_bss(0x83);
        if (raceState != 0) {
            nextStage = ((s32 *)raceState)[25] + 1;
            if (nextStage == 0xFF) {
                work.payload.amount += 100;
            } else if (nextStage == 0) {
                work.payload.amount = 0;
            } else if (nextStage < 3) {
                s32 scaled = work.payload.amount * nextStage;

                work.payload.amount = scaled / 3;
            }
        } else {
            work.payload.amount = 0;
        }
        caption = caption_create(0x63, (u8 *)&work, 0x96, 0x10, 3, 1, eventKey, group);
        if (caption != 0) {
            memcpy(((GameFD1D0TextCursor *)((TimedEffect *)caption + 1))->state, &work.payload, 0x10);
        }
    }
}
