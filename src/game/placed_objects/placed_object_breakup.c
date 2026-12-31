#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_breakup.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

/* Offset and velocity directions of the six fragments.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gObjectFragmentOffsets[6][3] = {
    { 37.2f, -15.0f, -46.8f },
    { -19.6f, 49.8f, -47.1f },
    { 13.8f, 59.7f, 30.0f },
    { 27.8f, -30.3f, 44.0f },
    { -37.4f, -47.6f, -32.9f },
    { -48.2f, -16.0f, 30.4f },
};

typedef struct ObjectFragmentTransform {
    u16 modelId;
    u16 unk_2;
    f32 position[3];
    f32 rotation[3];
} ObjectFragmentTransform;

/* Model, position and rotation of each fragment. */
static const ObjectFragmentTransform sObjectFragmentTransforms[6] = {
    { 338, 0, { -6.0f, 84.0f, 89.0f }, { -40.0f, 0.0f, 0.0f } },
    { 338, 0, { 89.0f, 75.0f, -57.0f }, { -40.0f, 120.0f, 0.0f } },
    { 338, 0, { -79.0f, 59.0f, -57.0f }, { -40.0f, 240.0f, 0.0f } },
    { 338, 0, { 92.0f, -60.0f, -59.0f }, { 30.0f, 60.0f, 0.0f } },
    { 338, 0, { 19.0f, -59.0f, -89.0f }, { 37.0f, 180.0f, 0.0f } },
    { 338, 0, { -92.0f, -66.0f, 55.0f }, { 36.0f, 300.0f, 0.0f } },
};

typedef struct ModelFragmentParams {
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    f32 spin[3];
    f32 scale[3];
    s32 life;
    s32 model;
    u32 unk_44;
    f32 damping[3];
    u8 settings[10];
    u8 unk_5E[2];
} ModelFragmentParams;

s32 shared_model_load(s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void particle_sprite_emit_horizontal_ring(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);

void placed_object_emit_fragments(s32 object, s32 firstModel, s32 impactKind, s32 selectionFlags, u8 eventKey,
                                  s32 group) {
    f32 originX;
    ModelFragmentParams packet;
    f32 originY;
    f32 originZ;
    s32 index;
    s32 model;
    s32 modelId;
    f32 x;

    originX = *(s16 *)(object + 0x10);
    originY = *(s16 *)(object + 0x12);
    originZ = *(s16 *)(object + 0x14);
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.life = 60;
    packet.damping[0] = 0.3f;
    packet.damping[1] = -0.7f;
    packet.settings[0] = 2;
    packet.damping[2] = -0.2f;
    packet.settings[1] = 255;
    packet.settings[2] = 0;
    packet.settings[3] = 0;
    packet.settings[4] = 0;
    packet.settings[5] = 60;
    packet.settings[7] = impactKind;
    packet.settings[8] = 0;
    packet.settings[9] = 0;
    index = 0;
    do {
        if (selectionFlags & 2) {
            const u8 kinds[6] = { 7, 2, 3, 8, 9, 10 };
            modelId = kinds[index];
        } else if (selectionFlags & 1) {
            modelId = firstModel + index;
        } else {
            modelId = firstModel;
        }
        model = shared_model_load(modelId);
        x = gObjectFragmentOffsets[index][0];
        packet.position[0] = x + originX;
        packet.position[1] = gObjectFragmentOffsets[index][1] + originY;
        packet.position[2] = gObjectFragmentOffsets[index][2] + originZ;
        packet.settings[6] = modelId;
        packet.velocity[0] = x * 0.08f;
        packet.velocity[1] = fabsf(gObjectFragmentOffsets[index][1]) * 0.08f + 7;
        packet.velocity[2] = gObjectFragmentOffsets[index][2] * 0.08f;
        packet.velocity[0] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.velocity[1] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.velocity[2] += (f32)((s32)random_u32() >> 16) * 0.00006103515625f;
        packet.spin[0] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.spin[1] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.spin[2] = (f32)((s32)random_u32() >> 16) * 0.0000762939453125f;
        packet.model = model;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, eventKey, group);
        index++;
    } while (index != 6);
    particle_sprite_emit_horizontal_ring(originX, originY - 80.0f, originZ, 70.0f, 500,
                  0.00457763671875f, 0, 10, eventKey, group);
    *(s8 *)(object + 0x6E) = 1;
}


void placed_object_emit_fragments(s32, s32, s32, s32, u8, s32);

void placed_object_break_for_level(s32 object, u8 eventKey, s32 group) {
    switch (gLevel) {
    case LEVEL_W1_BRONTO_CAVERN:
        placed_object_emit_fragments(object, 1, 1, 1, (s32)eventKey, group);
        return;
    case LEVEL_W1_BARN_ARENA:
        placed_object_emit_fragments(object, 0xA9, 8, 0, (s32)eventKey, group);
        return;
    }
}

s32 shared_model_load(s32);
f32 random_fraction(void);
f32 fabsf(f32);

void placed_object_break_child(u8 *object, u8 eventKey, s32 group) {
    f32 rate;
    ModelFragmentParams packet;
    s32 count;
    f32 originX;
    f32 originY;
    f32 originZ;
    const ObjectFragmentTransform *entry;
    s32 index;
    s32 model;

    packet.settings[8] = 2;
    packet.settings[9] = 1;
    packet.settings[7] = 6;
    packet.settings[5] = 0;
    count = 6;
    entry = sObjectFragmentTransforms;
    index = 0;
    originX = ((PlacedObject *)object)->x;
    originY = ((PlacedObject *)object)->y;
    originZ = ((PlacedObject *)object)->z;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.scale[0] = 2.0f;
    packet.scale[1] = 2.0f;
    packet.scale[2] = 2.0f;
    packet.life = 60;
    packet.settings[0] = 2;
    packet.settings[1] = 255;
    packet.settings[2] = 0;
    packet.settings[3] = 0;
    packet.settings[4] = 0;
    packet.damping[0] = 0.3f;
    packet.damping[1] = -0.7f;
    packet.damping[2] = -0.2f;
    rate = 0.1f;
    do {
        model = shared_model_load(entry->modelId);
        packet.settings[6] = entry->modelId;
        packet.position[0] = entry->position[0] + originX;
        packet.position[1] = entry->position[1] + originY;
        packet.position[2] = entry->position[2] + originZ;
        packet.velocity[0] = entry->position[0] * 0.09f;
        packet.velocity[1] = fabsf(entry->position[1]) * 0.23f;
        packet.velocity[2] = entry->position[2] * 0.09f;
        packet.rotation[0] = entry->rotation[0];
        packet.rotation[1] = entry->rotation[1];
        packet.rotation[2] = entry->rotation[2];
        packet.spin[0] = packet.rotation[0] * rate;
        packet.spin[1] = random_fraction() * 4.0f - 2.0f;
        packet.spin[2] = random_fraction() * 10.0f - 5.0f;
        packet.model = model;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, eventKey, group);
        index++;
        entry++;
    } while (index < count);
    ((PlacedObject *)object)->disabled = 1;
}


void projectile_emit_impact(void);
void actor_remove(u8 *, s32);

void cutscene_remove_track_actor(u8 *actor) {
    if (actor[4] == 0x33) {
        projectile_emit_impact();
    }
    actor_remove(actor, 1);
}
void model_fragment_scatter(s32 count, s32 modelId, f32 x, f32 y, f32 z, f32 liftSpeed, f32 minScale, f32 maxScale,
                   f32 spreadWidth, s32 impactKind, s32 life, f32 bounce, u8 eventKey, s32 group) {
    s32 i;
    ModelFragmentParams packet;
    f32 range;
    s32 model;
    f32 size;
    f32 driftX;
    f32 lift;
    f32 driftZ;
    f32 spread;

    range = maxScale - minScale;
    packet.life = life;
    packet.rotation[0] = 0.0f;
    packet.rotation[1] = 0.0f;
    packet.rotation[2] = 0.0f;
    packet.damping[0] = bounce * -0.75f;
    packet.damping[1] = bounce;
    packet.settings[0] = 2;
    packet.settings[1] = 255;
    packet.settings[2] = 0;
    packet.settings[3] = 0;
    packet.settings[4] = 0;
    packet.settings[6] = modelId;
    packet.settings[7] = impactKind;
    packet.settings[8] = 1;
    packet.settings[9] = 1;
    spreadWidth *= 1.5258789e-05f;
    packet.damping[2] = -0.2f;
    spread = liftSpeed * 6.1035157e-06f;
    liftSpeed *= 0.8f;
    for (i = 0; i < count; i++) {
        packet.position[0] = (f32)((s32)random_u32() >> 16) * spreadWidth + x;
        packet.position[1] = (f32)((s32)random_u32() >> 16) * spreadWidth + y;
        packet.position[2] = (f32)((s32)random_u32() >> 16) * spreadWidth + z;
        model = shared_model_load(modelId);
        packet.model = model;
        driftX = (f32)((s32)random_u32() >> 16) * 0.00022888184f;
        packet.velocity[0] = driftX;
        lift = (f32)(random_u32() & 0xFFFF) * spread + liftSpeed;
        packet.velocity[1] = lift;
        driftZ = (f32)((s32)random_u32() >> 16) * 0.00022888184f;
        packet.velocity[2] = driftZ;
        packet.spin[0] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.spin[1] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.spin[2] = (f32)((s32)random_u32() >> 16) * 0.00015258789f;
        packet.scale[0] = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + minScale;
        packet.scale[1] = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + minScale;
        size = (f32)(random_u32() & 0xFFFF) * 1.5258789e-05f * range + minScale;
        packet.settings[5] = (packet.scale[1] + packet.scale[0] + size) * 6.666667f + 20.0f;
        packet.scale[2] = size;
        animated_effect_create_from_state((struct AnimatedModelCreateState *)&packet, eventKey, group);
    }
}
