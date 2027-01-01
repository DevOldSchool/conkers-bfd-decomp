#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/camera/windmill_smoke_and_barn_camera.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

s32 event_script_query(s32, s32, s32, ...);

void level_w1_windmill_exploded_camera_update(Camera *arg0) {
    Actor *state;

    if (event_script_query(1, 0x4054, 6, 0x9000) != 0) {
        arg0->availableModes |= 0x10000;
    } else {
        arg0->availableModes &= 0xFFFEFFFF;
    }
    if (event_script_query(1, 0x405C, 6, 0x9000) == 0 &&
        event_script_query(1, 0x405B, 6, 0x2000) != 0 &&
        arg0->movementMode != 0x40) {
        state = arg0->actor;
        state->ceilingY = state->groundY + 10.0f;
    }
}
typedef struct GameDF2D0Packet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    f32 field_C;
} GameDF2D0Packet;

void *memcpy(void *, const void *, u32);

void scatter_effect_emit_smoke_vent(ScatterEffect *arg0, GameDF2D0Packet *arg1, s32 arg2, s32 arg3) {
    GameDF2D0Packet packet;
    s16 temp_a0;
    TimedEffect *temp_v0;

    *(Vec3f *)&packet = *(Vec3f *)arg1;
    packet.field_C = 0.0f;
    temp_a0 = (random_u32() % 133U) + 0x45;
    temp_v0 = timer_callback_object_create(temp_a0, -1, 0x49, -1, 1, 0, 0x10,
        arg0->timed.eventKey, arg0->timed.link.group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x10);
    }
}

typedef struct GameDF2D0Extension {
    s8 field0, field1, field2, field3;
    f32 field4, field8, fieldC;
} GameDF2D0Extension;

f32 random_fraction(void);

void scatter_smoke_vent_update(TimedEffect *arg0) {
    GameDF2D0Packet *state;
    SpriteEffectParams packet;

    state = (GameDF2D0Packet *)(arg0 + 1);
    state->field_C += (0.0786f + random_fraction() * 0.0346f) * gFrameTimeStep;
    if (state->field_C > 1.0f) {
        GameDF2D0Extension extension;
        extension.fieldC = 0.979401f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x50;
        packet.fadeRate = 3;
        packet.flags = 0x90DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x16;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x50;
        packet.red = 0x67;
        packet.green = 0x6C;
        packet.blue = 0x6C;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x16;
        packet.green2 = 0xB;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.resizeRate = 1.016479f;
        packet.position = *(Vec3f *)state;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        do {
            SpriteEffect *result;
            extension.field2 = random_u32() % 5U + 4;
            extension.field3 = random_u32() % 5U + 4;
            extension.field4 = random_fraction() * 27.0f;
            extension.field8 = random_fraction() * 27.0f;
            packet.gravity = random_fraction() * 0.209f + 0.135f;
            packet.flags &= ~0xC0;
            packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
            packet.alpha = random_u32() % 101U + 0x64;
            packet.timer = random_u32() % 78U + 0x7E;
            packet.halfWidth = packet.halfHeight = random_fraction() * 503 + 405;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x10, arg0->eventKey, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->field_C -= 1.0f;
        } while (state->field_C > 1.0f);
    }
}

void level_w1_barn_arena_camera_update(Camera *arg0) {
    s32 sp24;
    s32 sp20;
    s32 first;
    Camera *state;

    state = arg0;
    first = event_script_query(0, 0x2007, 0xB7);
    sp24 = event_script_query(0, first | 0x2000, 0xBC);
    sp20 = event_script_query(0, 0x2000, 0xBB);
    if (event_script_query(0, 0x5000 | TASK_TERMINATOR_HAYSTACK_2, 0x1A) != 0) {
        if (event_script_query(0, 0x5000 | TASK_SNOBBY_CATFISH, 0x1A) != 0) {
            state->availableModes |= 0x4000;
        }
        state->availableModes |= 0x400000;
        state->targetVerticalOffset = 0.0f;
    } else if (event_script_query(1, 0x4030, 6, 0x2000) != 0) {
        state->targetVerticalOffset = 235.0f;
    } else {
        state->targetHeight = 114.0f;
        state->defaultHeight = 114.0f;
        state->targetDistance = 384.0f;
        state->targetVerticalOffset = 60.0f;
    }
    if ((sp24 != 0) && (sp20 != -1)) {
        state->specialFlags |= 0x100;
    } else {
        state->specialFlags &= ~0x100;
    }
}
