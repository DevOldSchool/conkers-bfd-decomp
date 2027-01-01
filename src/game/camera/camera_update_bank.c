#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_bank.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

/* The two ends of the line that level_w5_bank_camera_update projects the actor's position on.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gBankCameraProjectionStart[3] = { 0.0f, 98.0f, -5530.0f };
const f32 gBankCameraProjectionEnd[3] = { 0.0f, 98.0f, 1198.0f };

typedef struct {
    u8 pad0[0x1CA];
    u8 enabled;
} Game123FB0Child;

typedef struct {
    u8 pad0[0x84];
    u32 flags;
    u8 pad88[0x21C];
    f32 position[3];
    u8 pad2B0[0xC4];
    f32 speed;
    u8 pad378[4];
    f32 angle;
    u8 pad380[0x1C];
    f32 scaledAngle;
    u8 pad3A0[0x30];
    Game123FB0Child *child;
    u8 pad3D4[0x3E0];
    f32 turnRate;
    u8 pad7B8[0x10];
    f32 turnState;
} Game123FB0Actor;

void vector_normalize_or_zero(void *, void *);
void math_spring_angle_to_target(void *, f32, void *, f32, f32, f32);
f32 vector_dot(f32 *, f32 *);
f32 vector_magnitude(void *);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);

#define LERP(a, b, t) (((b) - (a)) * (t) + (a))
void level_w5_bank_camera_update(Game123FB0Actor *actor) {
    f32 vertical;
    f32 normalized[3];
    f32 offset[3];
    f32 direction[3];
    f32 blend;
    f32 inverseLength;
    f32 lateral;
    f32 projection;
    f32 clamped;

    if (event_script_query(1, 0x4003, 6, 0x2000) && actor->child->enabled) {
        actor->flags |= 0xC0001000;
        vector_subtract(gBankCameraProjectionStart, actor->position, offset);
        vector_subtract(gBankCameraProjectionStart, gBankCameraProjectionEnd, direction);
        inverseLength = 1.0f / vector_magnitude(direction);
        vector_normalize_or_zero(direction, normalized);
        projection = vector_dot(normalized, offset) * inverseLength * 0.75f;
        if (projection < 0.0f) {
            blend = 0.0f;
        } else {
            clamped = (projection > 1.0f) ? 1.0f : projection;
            blend = clamped;
        }
        if (event_script_query(4, 0x2000, 0xAC, 0x4040, 0x4041, 0x4042, 0x4043)) {
            lateral = LERP(-900.0f, -900.0f, blend);
            actor->speed = 220.0f;
        } else if (event_script_query(4, 0x2000, 0xAC, 0x4047, 0x4046, 0x4045, 0x4044)) {
            lateral = LERP(900.0f, 900.0f, blend);
            actor->speed = 220.0f;
        } else {
            actor->speed = 294.0f;
            lateral = LERP(0.0f, 0.0f, blend);
        }
        vertical = -20.0f;
        event_script_command(3, 0x4003, 3, (s32) lateral, (s32) vertical,
                      (s32) (6728.0f * blend + -5530.0f));
        math_spring_angle_to_target(&actor->angle, vector_get_yaw_degrees(gAimMarkerRayDirection) - 180.0f,
                      &actor->turnState, 8.0f, 10.0f, actor->turnRate);
        actor->scaledAngle = actor->angle * 0.017453292f;
        return;
    }
    actor->flags &= 0x3FFFEFFF;
}
