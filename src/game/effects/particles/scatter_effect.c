#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/scatter_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 */

void *memcpy(void *, const void *, u32);
f32 zone_get_area(Zone *);
void collision_select_layer(s32);
void *spatial_tree_find_leaf(s32, s32);

void *scatter_effect_create(void *params, s16 lifetime, s32 extraBytes, u8 eventKey, s32 group) {
    ScatterEffect *result;
    ScatterState packet;

    memcpy(&packet, params, 0x28);
    packet.groundObject = 0;
    packet.groundFlags = 0;
    packet.groundActive = 0;
    packet.groundPlacedObject = 0;
    packet.accumulator = 0.0f;
    packet.groundY = 99999.9f;
    result = timer_callback_object_create(lifetime == -1 ? 0x12C : lifetime, -1, 0x25, -1,
                           lifetime == -1 ? 0 : 1, 0x22,
                           extraBytes + 0x58, eventKey, group);
    if (result != 0) {
        ScatterState *payload;

        payload = &result->scatter;
        memcpy(payload, &packet, 0x58);
        if (payload->flags & 4) {
            f32 z;
            f32 x;

            if ((payload->flags & 2) && (payload->owner != 0)) {
                x = payload->owner->x;
                z = payload->owner->z;
            } else {
                x = payload->x;
                z = payload->z;
            }
            collision_select_layer(0);
            payload->node = spatial_tree_find_leaf((s32)x, (s32)z);
        } else {
            payload->node = 0;
        }
        if ((payload->flags & 2) && (payload->owner != 0)) {
            payload->area = zone_get_area(payload->owner);
        } else {
            payload->area = payload->radius * payload->radius * 3.1415927f;
        }
    }
    return result;
}
f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);
void scatter_effect_random_zone_point(ScatterEffect *, f32 *, f32 *, f32 *);
void scatter_effect_random_circle_point(ScatterEffect *, f32 *, f32 *, f32 *);

void scatter_effect_update(ScatterEffect *effect) {
    ScatterState *payload = &effect->scatter;
    void (*generate)(ScatterEffect *, f32 *, f32 *, f32 *);
    f32 position[3];
    f32 lower;
    f32 upper;
    u8 unavailable;

    if (payload->testCallback != -1 && gScatterEffectTestCallbacks[payload->testCallback](effect) == 0) {
        effect->timed.timer = -1;
        return;
    }
    if ((payload->flags & 4) && payload->node != 0 && view_mask_is_hidden(payload->node) != 0) {
        return;
    }
    if (!(payload->flags & 1)) {
        return;
    }
    payload->accumulator += (payload->rate + random_fraction() * payload->randomRate) *
                     gFrameTimeStep * payload->area;
    if (payload->accumulator > 1.0f) {
        generate = ((payload->flags & 2) && payload->owner != 0) ?
                   scatter_effect_random_zone_point : scatter_effect_random_circle_point;
        do {
            generate(effect, position, &upper, &lower);
            if (payload->flags & 8) {
                unavailable = 1;
                position[1] = lower;
            } else if (collision_find_ground(position, 0, lower, &payload->groundY) != 0) {
                position[1] = payload->groundY;
            } else {
                position[1] = lower;
                unavailable = 1;
            }
            if (payload->emitCallback != -1) {
                gScatterEffectEmitCallbacks[payload->emitCallback](effect, position, upper, unavailable);
            }
            payload->accumulator -= 1.0f;
        } while (payload->accumulator > 1.0f);
    }
}
void zone_random_ground_point(s32, f32 *, f32 *, f32 *, f32 *);

void scatter_effect_random_zone_point(ScatterEffect *effect, f32 *position, f32 *upperY, f32 *lowerY) {
    zone_random_ground_point((s32)effect->scatter.owner, position, position + 2, upperY, lowerY);
    position[1] = *upperY;
}
f32 random_fraction(void);

void scatter_effect_random_circle_point(ScatterEffect *effect, f32 *position, f32 *upperY, f32 *lowerY) {
    ScatterState *state;

    state = &effect->scatter;
    math_polar_to_xy((s16)(random_u32() & 0xFF), state->radius * random_fraction(),
                  position, position + 2);
    position[0] += state->x;
    position[2] += state->z;
    position[1] = state->y;
    *upperY = state->y;
    *lowerY = state->lowerY;
}

void scatter_set_enabled_by_key(void *, u8 *, u8);

void scatter_effect_event(ScatterEffect *effect, s32 event, u8 code) {
    if (effect->scatter.eventMode != 1) {
        return;
    }
    scatter_set_enabled_by_key(effect, (u8 *)event, code);
}

/*
 * This unit's .data from 0x8008F970 to 0x8008F980 (maintainer ruling 2026-12-12,
 * one end fixed): the emit callback table indexed by the payload's emit byte.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gScatterEffectEmitCallbacks[])(ScatterEffect *, f32 *, f32, u8) = {
    (void (*)(ScatterEffect *, f32 *, f32, u8))scatter_emit_ground_quad,
    (void (*)(ScatterEffect *, f32 *, f32, u8))scatter_emit_rising_beam,
    (void (*)(ScatterEffect *, f32 *, f32, u8))scatter_effect_emit_smoke_source,
    (void (*)(ScatterEffect *, f32 *, f32, u8))scatter_effect_emit_smoke_vent,
};
