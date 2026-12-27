#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_109220.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

typedef struct Game109220Data {
    f32 field0;
    u8 field4;
    u8 pad5;
    s16 field6;
    f32 field8;
    u8 fieldC;
    u8 padD;
    s16 fieldE;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    u8 field28;
    u8 field29;
    u8 pad2A[2];
    f32 field2C;
    f32 field30;
    u8 field34;
    u8 pad35;
    s16 field36;
    f32 field38;
    u8 field3C;
    u8 pad3D;
    s16 field3E;
    u8 field40;
    u8 field41;
    u8 field42;
    u8 pad43;
    s32 field44;
    s32 field48;
    s32 field4C;
    s32 field50;
    s32 field54;
    s32 field58;
    s32 field5C;
    u8 field60;
    u8 pad61[3];
    f32 field64;
    f32 field68;
    f32 field6C;
    s16 field70;
    s16 field72;
    f32 field74;
    f32 field78;
    s16 field7C;
    s16 field7E;
    f32 field80;
    s16 field84;
    s16 field86;
    s16 field88;
    u8 pad8A[2];
    f32 field8C;
    void *field90;
    s32 field94;
    s8 field98;
    u8 pad99[3];
    f32 field9C;
    f32 fieldA0;
    f32 fieldA4;
    s16 fieldA8;
    s16 fieldAA;
    f32 fieldAC;
    f32 fieldB0;
    f32 fieldB4;
    f32 fieldB8;
    f32 fieldBC;
    f32 fieldC0;
    s16 fieldC4;
    s16 fieldC6;
    s16 fieldC8;
    u8 fieldCA;
    u8 padCB;
    f32 fieldCC;
    f32 fieldD0;
    f32 fieldD4;
    s16 fieldD8;
    s16 fieldDA;
    f32 fieldDC;
    f32 fieldE0;
    s16 lifetime;
    s16 fieldE6;
    s16 fieldE8;
    s16 fieldEA;
    s16 fieldEC;
    s16 fieldEE;
    f32 fieldF0;
    void *texture;
    s32 fieldF8;
    s8 callback;
    u8 padFD[3];
    f32 field100;
    f32 field104;
    f32 field108;
    f32 field10C;
    f32 field110;
    u8 field114;
    u8 pad115;
    s16 field116;
    s16 field118;
    u8 pad11A[2];
} Game109220Data;

void *memcpy(void *, const void *, u32);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *actor_find_by_id(u8);

void *func_150DBD70(u8 arg0) {
    TrailEffectParams spawn;
    Game109220Data data;
    TrailEffect *result;

    data.field20 = 0.0f;
    data.field40 = 0;
    spawn.flags = 0;
    data.field34 = 0;
    switch (arg0) {
    case 0:
    case 5:
        switch (arg0) {
        case 0:
            spawn.position.x = 5.0f;
            spawn.position.y = 115.0f;
            spawn.position.z = -1938.0f;
            data.field24 = 40.4f;
            break;
        case 5:
            spawn.position.x = -693.79346f;
            spawn.position.y = 205.64001f;
            spawn.position.z = -1944.8138f;
            data.field24 = 90.0f;
            break;
        }
        data.field10 = spawn.position.x;
        data.field14 = spawn.position.z;
        data.field18 = -1.6f;
        data.field1C = 1.67f;
        data.field2C = 14.0f;
        data.field30 = 4.0f;
        data.field8 = 3.6f;
        data.field6C = 45.19f;
        data.field74 = 40.0f;
        data.field80 = -185.0f;
        data.field8C = 385.0f;
        data.field9C = 0.225f;
        data.fieldAC = 5.95f;
        data.fieldB0 = 5.63f;
        data.fieldB4 = 5.0f;
        data.fieldBC = 1.1f;
        spawn.capacity = 0x19;
        spawn.timer = 0x85;
        data.field118 = 0x78;
        data.field28 = 0xFF;
        data.field29 = 0xFF;
        data.field36 = 0xC;
        data.field3C = 2;
        data.field3E = 2;
        data.fieldC0 = 0.42f;
        data.field6 = 10;
        data.fieldE = 5;
        spawn.flags |= 1;
        data.field41 = 0x18;
        data.field42 = 0x51;
        data.field44 = 8;
        data.field58 = 5;
        data.field60 = 1;
        data.field70 = 0x3F;
        data.field7C = 0x38;
        data.fieldCC = 1.48f;
        data.field7E = -0x80;
        data.field84 = 8;
        data.field86 = 10;
        data.field88 = 0x181;
        data.field98 = -1;
        data.fieldA8 = -0x3F;
        data.fieldAA = 0x2B;
        data.fieldC4 = 0x56;
        data.fieldC6 = 3;
        data.fieldC8 = 3;
        data.field38 = 0.0f;
        data.field4 = 0;
        data.fieldC = 0;
        data.field48 = 0;
        data.field4C = 0;
        data.field50 = 0;
        data.field54 = 0;
        data.field5C = 0;
        data.field64 = 0.0f;
        data.field68 = 0.0f;
        data.field72 = 0;
        data.field90 = &D_800903C8;
        data.field94 = 0;
        data.fieldA0 = 0.0f;
        data.fieldCA = 0xC;
        data.fieldD0 = 0.0f;
        data.fieldD8 = -0x3E;
        data.fieldDA = 7;
        data.lifetime = 0x38;
        data.fieldE6 = -0x39;
        data.fieldE8 = 0x15;
        data.fieldEA = 7;
        data.fieldEC = 3;
        data.fieldEE = 0x135;
        data.texture = &D_800903C8;
        data.fieldF8 = 0;
        data.callback = -1;
        data.field104 = 0.0f;
        data.field108 = 0.0f;
        data.field0 = 6.0f;
        data.fieldB8 = 6.0f;
        data.field10C = 100.0f;
        data.field110 = 100.0f;
        data.field78 = 25.0f;
        data.fieldA4 = 25.0f;
        data.fieldD4 = 17.19f;
        data.fieldDC = 270.0f;
        data.fieldE0 = 154.0f;
        data.fieldF0 = 173.0f;
        data.field100 = 60.0f;
        break;
    case 1:
    case 2:
    case 3:
    case 4: {
        Actor *actor = actor_find_by_id(6);

        if (actor == 0) {
            return 0;
        }
        if (actor->animationId.uh == 6) {
            data.field24 = 498.0f;
        } else {
            data.field24 = -37.0f;
        }
        spawn.position.y = 736.0f;
        switch (arg0) {
        case 1:
            spawn.position.x = 650.0f;
            spawn.position.z = -650.0f;
            break;
        case 2:
            spawn.position.x = -650.0f;
            spawn.position.z = -650.0f;
            break;
        case 3:
            spawn.position.z = 650.0f;
            spawn.position.x = -650.0f;
            break;
        case 4:
            spawn.position.x = 650.0f;
            spawn.position.z = 650.0f;
            break;
        }
        data.field10 = spawn.position.x;
        data.field14 = spawn.position.z;
        data.field18 = -2.0f;
        data.field1C = 1.26f;
        data.field2C = 132.0f;
        data.field30 = 17.6f;
        data.field38 = -9.1f;
        data.field64 = 0.32f;
        data.field6C = 114.9f;
        data.field74 = 1039.0f;
        data.field78 = 769.0f;
        data.field80 = -51.0f;
        data.field9C = 0.31f;
        data.fieldA4 = 139.53f;
        data.fieldAC = 18.8f;
        spawn.capacity = 0x1E;
        data.fieldB4 = 15.0f;
        spawn.timer = 0xA0;
        data.fieldB8 = 12.0f;
        data.fieldBC = 2.75f;
        data.field118 = 0x6E;
        data.field28 = 0xFF;
        data.field29 = 0xFF;
        data.field36 = 0xC;
        data.field3C = 1;
        data.field3E = 3;
        data.field6 = 6;
        data.fieldE = 6;
        spawn.flags |= 1;
        data.fieldC0 = 1.19f;
        data.field41 = 0x19;
        data.field42 = 0x51;
        data.field44 = 8;
        data.field4C = 6;
        data.field60 = 2;
        data.field70 = 0x24;
        data.field72 = 0x1A;
        data.field7C = 0x258;
        data.field7E = -0x48;
        data.field84 = 6;
        data.fieldCC = 0.72f;
        data.field86 = 3;
        data.field88 = 0x514;
        data.field94 = 0xAB;
        data.field98 = 0xC;
        data.fieldA8 = -0x3A;
        data.fieldAA = 0xB;
        data.fieldC4 = 0x46;
        data.fieldC6 = 4;
        data.fieldC8 = 2;
        data.fieldCA = 9;
        data.field4 = 0;
        data.fieldC = 0;
        data.field48 = 0;
        data.field50 = 0;
        data.field54 = 0;
        data.field58 = 0;
        data.field5C = 0;
        data.field68 = 0.0f;
        data.field90 = &D_80090414;
        data.fieldA0 = 0.0f;
        data.fieldD0 = 0.0f;
        data.fieldD8 = -0x38;
        data.fieldDA = 0xA;
        data.lifetime = 0x258;
        data.fieldE6 = -0xDF;
        data.fieldE8 = 0x40;
        data.fieldEA = 6;
        data.fieldEC = 4;
        data.fieldEE = 0x514;
        data.texture = &D_80090414;
        data.fieldF8 = 0xAB;
        data.callback = 0xC;
        data.field108 = 0.0f;
        data.field0 = 22.0f;
        data.field8 = 22.0f;
        data.field10C = 100.0f;
        data.field110 = 100.0f;
        data.field8C = 500.0f;
        data.fieldF0 = 500.0f;
        data.fieldB0 = 25.0f;
        data.fieldD4 = 131.0f;
        data.fieldDC = 2366.0f;
        data.fieldE0 = 1231.0f;
        data.field100 = 3.0f;
        data.field104 = 0.078f;
    } break;
    default:
        return 0;
    }
    spawn.callbackSet = 5;
    data.field116 = 0x1B8;
    result = trail_effect_create(&spawn, (void *)0x120, 0x18, 4, 4, 4, 0, 0, 0, 0xFF, 1);
    if (result != 0) {
        memcpy(result->data, &data, sizeof(data));
    }
    return result;
}
typedef struct Game109220Record {
    Vec3f position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 color;
    u8 pad17;
} Game109220Record;

typedef struct Game109220Actor {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x18];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    Vec3f position;
    u8 pad60[0x34];
    Game109220Record *records;
    Game109220Data *state;
} Game109220Actor;

void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
f32 random_fraction(void);

s32 func_150DC558(Game109220Actor *arg0) {
    Game109220Data *state;
    Game109220Record *records;
    // RULE-EXCEPTION: compiler-deleted, the dead initialiser takes &records so uopt keeps records in its
    // stack home (0x190, reloaded at every use) and record live across the loop calls: the tail record
    // then shares s5 with the loop record as at 0x150DCD64-0x150DCDA0; without it the tail record is v0 (score 45)
    Game109220Record *record = (Game109220Record *)&records;
    f32 position[3];
    f32 velocity[3];
    s32 index;

    state = arg0->state;
    records = arg0->records;
    index = arg0->tail;
    while (index != arg0->head) {
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        record = records;
        record += index;
        record->speed += state->field18 * gFrameTimeStep;
        record->position.y += record->speed * gFrameTimeStep;
        if (record->position.y < state->field24) {
            state->fieldA0 += state->field9C;
            while (state->fieldA0 > 1.0f) {
                f32 speed;
                u8 angle;
                u8 angle2;
                f32 sine1;
                f32 cosine1;
                f32 sine2;
                f32 cosine2;
                f32 radius;
                f32 horizontal;

                speed = random_fraction() * state->fieldB0 + state->fieldAC;
                angle = random_u32();
                sine1 = effect_cos_byte(angle);
                cosine1 = effect_cos_byte((u8)(angle - 0x40));
                angle2 = (random_u32() % (u32)(state->fieldAA + 1)) + state->fieldA8;
                sine2 = effect_cos_byte(angle2);
                cosine2 = effect_cos_byte((u8)(angle2 - 0x40));
                radius = random_fraction() * state->fieldA4;
                horizontal = speed * sine2;
                position[0] = record->position.x + radius * cosine1;
                position[1] = state->field24;
                position[2] = record->position.z + radius * sine1;
                velocity[0] = horizontal * cosine1;
                velocity[1] = -speed * cosine2;
                velocity[2] = horizontal * sine1;
                liquid_trail_create(position, velocity, random_fraction() * state->fieldC0 + state->fieldBC, state->fieldC4,
                              (state->field41 == 0x18) ? 0x7D : 0xFF,
                              random_fraction() * state->fieldB8 + state->fieldB4,
                              random_u32() % (u32)(state->fieldC8 + 1) + state->fieldC6, 1, 1.7f, 1.7f, 1,
                              (state->field41 == 0x18) ? 7 : 2, 0, 0x10, 0xF, 0, arg0->fieldC, arg0->group);
                state->fieldA0 -= 1.0f;
            }
            state->fieldD0 += state->fieldCC;
            if (state->fieldD0 > 1.0f) {
                Game1944C0MovingEffectParams particle;
                f32 speed;
                u8 angle;
                u8 angle2;
                f32 sine1;
                f32 cosine1;
                f32 sine2;
                f32 cosine2;
                f32 radius;
                s32 ok;

                particle.fx = 0;
                particle.fy = 0;
                particle.fz = 0;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.env0 = 0;
                particle.env1 = 0;
                particle.env2 = 0;
                particle.alpha = 0xFF;
                particle.callback = state->callback;
                particle.flags = 0x12;
                particle.frame = 0;
                ok = 1;
                particle.step = state->fieldF8;
                particle.source = state->texture;
                particle.y = (s16)state->field24;
                particle.lifetime = state->lifetime;
                do {
                    speed = random_fraction() * state->fieldE0 + state->fieldDC;
                    angle = random_u32();
                    sine1 = effect_cos_byte(angle);
                    cosine1 = effect_cos_byte((u8)(angle - 0x40));
                    angle2 = (random_u32() % (u32)(state->fieldDA + 1)) + state->fieldD8;
                    sine2 = effect_cos_byte(angle2);
                    cosine2 = effect_cos_byte((u8)(angle2 - 0x40));
                    radius = random_fraction() * state->fieldD4;
                    particle.x = (s16)(record->position.x + radius * cosine1);
                    particle.z = (s16)(record->position.z + radius * sine1);
                    particle.vx = (s16)(speed * sine2 * cosine1);
                    particle.vy = (s16)(-speed * cosine2);
                    particle.vz = (s16)(speed * sine2 * sine1);
                    particle.gravity = (random_u32() % (u32)(state->fieldE8 + 1)) + state->fieldE6;
                    particle.fade = (random_u32() % (u32)(state->fieldEC + 1)) + state->fieldEA;
                    particle.scaleX = particle.scaleY = (s32)(random_fraction() * state->fieldF0 + state->fieldEE);
                    if (moving_effect_create(&particle, 0, 0, -1, arg0->fieldC, arg0->group) == NULL) {
                        ok = 0;
                    }
                    state->fieldD0 -= 1.0f;
                } while (state->fieldD0 > 1.0f && ok != 0);
                while (state->fieldD0 > 1.0f) {
                    state->fieldD0 -= 1.0f;
                }
            }
            state->field108 += state->field104;
            if (state->field108 > 1.0f) {
                f32 size;
                QuadEffectParams packet;
                s32 ok;

                ok = 1;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.flags = 1;
                packet.timer = 0x64;
                packet.alpha = 0xFF;
                packet.intensity = 0xFF;
                packet.red = 0;
                packet.green = 0;
                packet.blue = 0;
                packet.colorAlpha = 0xFF;
                packet.unk_18 = 0x30001;
                do {
                    size = random_fraction() * state->field110 + state->field10C;
                    switch (random_u32() & 1) {
                    case 0:
                        packet.texture = 0x1D;
                        break;
                    case 1:
                        packet.texture = 0x1E;
                        break;
                    }
                    if (quad_effect_create_flat(&packet, 0, 5, 0, record->position.x, state->field100, record->position.z,
                                      size, size, random_u32() & 0xFF, (random_u32() & 1) + (random_u32() & 1), 0, 0xFF, 0) == NULL) {
                        ok = 0;
                    }
                    state->field108 -= 1.0f;
                } while (state->field108 > 1.0f && ok != 0);
                while (state->field108 > 1.0f) {
                    state->field108 -= 1.0f;
                }
            }
            while (index != arg0->head) {
                arg0->head++;
                if (arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count--;
            }
            records[arg0->head].position.y = state->field24;
        }
    }
    index = arg0->head;
    records[index].alpha = 0;
    index++;
    if (index == arg0->capacity) {
        index = 0;
    }
    record = records;
    record += index;
    index++;
    record->alpha = 0x3F;
    record++;
    if (index == arg0->capacity) {
        index = 0;
        record = records;
    }
    record->alpha = 0x7F;
    index++;
    record++;
    if (index == arg0->capacity) {
        record = records;
    }
    record->alpha = 0xBE;
    if (state->field116 != 0) {
        s32 timer;

        timer = state->field114;
        timer -= gFrameTicks;
        if (timer <= 0) {
            sound_play_with_pan((random_u32() % 10U) + state->field116, 0x7FFF, 0x40, 0, 0);
            timer = random_u32() & 0xC;
        }
        state->field114 = timer;
    }
    if (arg0->count > 0) {
        arg0->position = records[arg0->head].position;
    } else {
        arg0->position.x = 0.0f;
        arg0->position.y = 0.0f;
        arg0->position.z = 0.0f;
    }
    return 1;
}
