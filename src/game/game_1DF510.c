#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1DF510.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Offsets of the paired links; the last two are also the ends of a single line.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800AA320 = { 77.0f, 20.0f, 67.0f };
const Vec3f D_800AA32C = { -77.0f, 20.0f, 67.0f };
const Vec3f D_800AA338 = { -6.0f, 0.0f, 0.0f };
const Vec3f D_800AA344 = { 6.0f, 0.0f, 0.0f };
const Vec3f D_800AA350 = { -12.0f, 0.0f, 0.0f };
const Vec3f D_800AA35C = { 12.0f, 0.0f, 0.0f };
const Vec3f D_800AA368 = { 27.0f, 42.0f, 0.0f };
const Vec3f D_800AA374 = { -27.0f, 42.0f, 0.0f };

void reins_destroy_ropes();

void bzero(void *, s32);
void *memcpy(void *, const void *, u32);
s32 actor_find_by_id(u8, void *);

void reins_create(Actor *actor) {
    s32 id;
    Game1DF510Grip packet;
    u8 *object;

    if (actor != 0) {
        packet.actor = actor;
        packet.actorKey = actor->unique_id;
        id = actor_find_by_id(1, actor);
        packet.other = (Actor *)id;
        packet.otherKey = 1;
        packet.state = 0;
        bzero(packet.effects, 0xC);
        packet.line = 0;
        object = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x16, 0, 0x12, 0x20, 0xFF, 1);
        if (object != 0) {
            memcpy(object + 0x28, &packet, 0x20);
        }
    }
}
s32 reins_get_state();
void reins_create_held_ropes();
void reins_create_loose_ropes();

void reins_update(void *owner) {
    Game1DF510Grip *temp_v1;
    Actor *temp_a1;
    Actor *actor;
    u8 previous_state;
    s16 state;

    actor = ((Game1DF510Grip *)((TimedEffect *)owner + 1))->actor;
    temp_a1 = ((Game1DF510Grip *)((TimedEffect *)owner + 1))->other;
    temp_v1 = (Game1DF510Grip *)((TimedEffect *)owner + 1);
    if ((actor->interaction_state == 0) || (actor->id == 0xFF) ||
        (actor->unique_id != temp_v1->actorKey) || (temp_a1->interaction_state == 0) ||
        (temp_a1->id == 0xFF) || (temp_a1->unique_id != temp_v1->otherKey)) {
        ((TimedEffect *)owner)->timer = -1;
        return;
    }
    previous_state = temp_v1->state;
    temp_v1->state = reins_get_state(owner);
    if (temp_v1->state != previous_state) {
        reins_destroy_ropes(owner);
        state = temp_v1->state;
        if (state == 1) {
            reins_create_held_ropes(owner);
            state = temp_v1->state;
        }
        if ((state == 2) || (state == 0)) {
            reins_create_loose_ropes(owner);
        }
    }
}
void reins_destroy() {
    reins_destroy_ropes();
}
void reins_destroy_ropes(TimedEffect *arg0) {
    u8 i = 0;
    Game1DF510Grip *slots = (Game1DF510Grip *)(arg0 + 1);
    void *effect;

    do {
        effect = slots->effects[i];
        if (effect != 0) {
            effect_destroy(effect);
        }
        i++;
    } while (i < 3);

    effect = slots->line;
    if (effect != 0) {
        effect_destroy(effect);
    }
}

void reins_free_later(void *arg0) {
    reins_destroy(arg0);
    timed_effect_free_later(arg0);
}
void reins_free(void *arg0) {
    reins_destroy(arg0);
    timed_effect_free(arg0);
}
s32 reins_get_state(TimedEffect *arg0) {
    Actor *owner;
    Actor *entry;

    owner = ((Game1DF510Grip *)(arg0 + 1))->actor;
    entry = ((Game1DF510Grip *)(arg0 + 1))->other;
    if ((entry->parentIndexPlusOne == ((owner - gActors) + 1)) && (entry->parentJoint == 1)) {
        return 1;
    }
    return 2;
}

typedef struct Game1DF510Line {
    Game1DF510Anchor anchor;
    Vec3f end;
    f32 radius;
    TimedEffect *owner;
} Game1DF510Line;

typedef struct Game1DF510Request {
    u8 flags;
    u8 pad1;
    s16 timer;
    Vec3f start;
    Vec3f end;
    s8 firstIndex;
    s8 secondIndex;
    s8 drawIndex;
    u8 pad1F;
    f32 radius;
    s8 callback;
    u8 pad25[3];
    f32 angle;
    f32 field2C;
    f32 field30;
    u8 state;
    u8 pad35[3];
} Game1DF510Request;

void reins_create_held_ropes(void *owner) {
    Actor *actor;
    Actor *other;
    Game1DF510Grip *slots;
    Game1DF510Request request;
    Game1DF510Pair pair;

    actor = ((Game1DF510Grip *)((TimedEffect *)owner + 1))->other;
    other = ((Game1DF510Grip *)((TimedEffect *)owner + 1))->actor;
    pair.owner = owner;
    pair.active = 2;
    pair.first.actor = actor;
    pair.first.generation = actor->unique_id;
    pair.first.mode = 5;
    pair.first.offset = D_800AA350;
    pair.second.actor = actor;
    pair.second.generation = actor->unique_id;
    pair.second.mode = 10;
    pair.second.offset = D_800AA35C;
    request.state = 0;
    request.flags = 0;
    request.timer = 1000;
    request.start.x = actor->x_position;
    request.start.y = actor->y_position;
    request.start.z = actor->z_position;
    request.end.x = actor->x_position;
    request.end.y = actor->y_position;
    request.end.z = actor->z_position;
    request.firstIndex = 1;
    request.secondIndex = 1;
    request.drawIndex = 0;
    request.callback = 3;
    request.radius = 5.0f;
    request.angle = 80.0f;
    request.field2C = -0.02f;
    request.field30 = 0.70000005f;
    slots = (Game1DF510Grip *)((TimedEffect *)owner + 1);
    slots->effects[2] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[2] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[2])->link, &pair, 0x30U);
    }
    pair.active = 1;
    pair.first.actor = other;
    pair.first.generation = other->unique_id;
    pair.first.mode = 5;
    pair.first.offset = D_800AA320;
    pair.second.actor = actor;
    pair.second.generation = actor->unique_id;
    pair.second.mode = 5;
    pair.second.offset = D_800AA338;
    request.start.x = other->x_position;
    request.start.y = other->y_position;
    request.start.z = other->z_position;
    request.end.x = actor->x_position;
    request.end.y = actor->y_position;
    request.end.z = actor->z_position;
    request.drawIndex = 0;
    request.angle = 170.0f;
    slots->effects[1] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[1] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[1])->link, &pair, 0x30U);
    }
    pair.active = 0;
    pair.first.actor = other;
    pair.first.generation = other->unique_id;
    pair.first.mode = 5;
    pair.first.offset = D_800AA32C;
    pair.second.actor = actor;
    pair.second.generation = actor->unique_id;
    pair.second.mode = 10;
    pair.second.offset = D_800AA344;
    request.start.x = other->x_position;
    request.start.y = other->y_position;
    request.start.z = other->z_position;
    request.end.x = actor->x_position;
    request.end.y = actor->y_position;
    request.end.z = actor->z_position;
    request.drawIndex = 0;
    slots->effects[0] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[0] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[0])->link, &pair, 0x30U);
    }
}

void reins_create_loose_ropes(void *owner) {
    Actor *actor;
    Game1DF510Grip *slots;
    Game1DF510Request request;
    Game1DF510Pair pair;
    Game1DF510Line line;

    actor = ((Game1DF510Grip *)((TimedEffect *)owner + 1))->actor;
    pair.owner = owner;
    pair.active = 1;
    pair.first.actor = actor;
    pair.first.generation = actor->unique_id;
    pair.first.mode = 5;
    pair.first.offset = D_800AA320;
    pair.second.actor = actor;
    pair.second.generation = actor->unique_id;
    pair.second.mode = 2;
    pair.second.offset = D_800AA368;
    request.state = 0;
    request.flags = 0;
    request.timer = 100;
    request.start.x = actor->x_position;
    request.start.y = actor->y_position;
    request.start.z = actor->z_position;
    request.end.x = actor->x_position;
    request.end.y = actor->y_position;
    request.end.z = actor->z_position;
    request.firstIndex = 1;
    request.secondIndex = 1;
    request.drawIndex = 1;
    request.callback = 3;
    request.radius = 5.0f;
    request.angle = 180.0f;
    request.field2C = -0.01185f;
    request.field30 = 0.71300006f;
    slots = (Game1DF510Grip *)((TimedEffect *)owner + 1);
    slots->effects[1] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[1] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[1])->link, &pair, 0x30U);
    }
    pair.active = 0;
    pair.first.offset = D_800AA32C;
    pair.second.offset = D_800AA374;
    request.drawIndex = 1;
    slots->effects[0] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[0] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[0])->link, &pair, 0x30U);
    }
    line.anchor.actor = actor;
    line.anchor.generation = actor->unique_id;
    line.anchor.mode = 2;
    line.anchor.offset = D_800AA368;
    line.end = D_800AA374;
    line.radius = 5.0f;
    line.owner = owner;
    slots->line = timer_callback_object_create(0x12C, -1, -1, 0, 0, 0x13, 0x28, 0xFF, 1);
    if (slots->line != NULL) {
        memcpy((TimedEffect *)slots->line + 1, &line, 0x28U);
    }
}
