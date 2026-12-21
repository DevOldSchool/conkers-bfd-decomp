#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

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
    s16 fieldE4;
    s16 fieldE6;
    s16 fieldE8;
    s16 fieldEA;
    s16 fieldEC;
    s16 fieldEE;
    f32 fieldF0;
    void *fieldF4;
    s32 fieldF8;
    s8 fieldFC;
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

typedef struct Game109220Spawn {
    struct {
        f32 x;
        f32 y;
        f32 z;
    } position;
    s16 lifetime;
    u16 flags;
    s32 kind;
    u8 pad14;
    u8 type;
    u8 pad16[2];
    u8 unknown18[4];
} Game109220Spawn;

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *func_15083E90(u8);
extern u8 D_800903C8[];
extern u8 D_80090414[];

void *func_150DBD70(u8 arg0) {
    Game109220Spawn spawn;
    Game109220Data data;
    void *result;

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
        spawn.type = 0x19;
        spawn.lifetime = 0x85;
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
        data.field90 = D_800903C8;
        data.field94 = 0;
        data.fieldA0 = 0.0f;
        data.fieldCA = 0xC;
        data.fieldD0 = 0.0f;
        data.fieldD8 = -0x3E;
        data.fieldDA = 7;
        data.fieldE4 = 0x38;
        data.fieldE6 = -0x39;
        data.fieldE8 = 0x15;
        data.fieldEA = 7;
        data.fieldEC = 3;
        data.fieldEE = 0x135;
        data.fieldF4 = D_800903C8;
        data.fieldF8 = 0;
        data.fieldFC = -1;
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
        void *actor = func_15083E90(6);

        if (actor == 0) {
            return 0;
        }
        if (*(u16 *)((u8 *)actor + 0x84) == 6) {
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
        spawn.type = 0x1E;
        data.fieldB4 = 15.0f;
        spawn.lifetime = 0xA0;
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
        data.field90 = D_80090414;
        data.fieldA0 = 0.0f;
        data.fieldD0 = 0.0f;
        data.fieldD8 = -0x38;
        data.fieldDA = 0xA;
        data.fieldE4 = 0x258;
        data.fieldE6 = -0xDF;
        data.fieldE8 = 0x40;
        data.fieldEA = 6;
        data.fieldEC = 4;
        data.fieldEE = 0x514;
        data.fieldF4 = D_80090414;
        data.fieldF8 = 0xAB;
        data.fieldFC = 0xC;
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
    spawn.kind = 5;
    data.field116 = 0x1B8;
    result = func_15147A80(&spawn, (void *)0x120, 0x18, 4, 4, 4, 0, 0, 0, 0xFF, 1);
    if (result != 0) {
        func_10022EC0(*(void **)((u8 *)result + 0x98), &data, sizeof(data));
    }
    return result;
}
typedef struct Game109220Emission {
    void *texture;
    char pad4[8];
    s16 frame;
    s16 frame_rate;
    s16 position[3];
    s16 velocity_x;
    s16 velocity_z;
    char pad1A[2];
    u8 fraction_x;
    u8 fraction_y;
    u8 fraction_z;
    s8 callback;
    s16 velocity_y;
    s16 acceleration;
    s16 width;
    s16 height;
    s16 lifetime;
    s8 fade;
    char pad2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 environment[3];
    char pad33;
    u16 flags;
    char pad36[2];
} Game109220Emission;

typedef struct Game109220Packet {
    s32 flags;
    s16 duration;
    u8 type, mode;
    s32 field8, fieldC;
    u8 selector, alpha, red, green, blue, flag15, flag16, flag17;
    s32 field18, field1C;
    u8 field20;
    s16 field22, field24;
} Game109220Packet;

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
    u8 field1;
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

void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_10010F30(s32, s32, s32, s32, s32);
f32 func_150ADA68(void);
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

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
        record->speed += state->field18 * D_800BE9A4;
        record->position.y += record->speed * D_800BE9A4;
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

                speed = func_150ADA68() * state->fieldB0 + state->fieldAC;
                angle = func_150ADA20();
                sine1 = func_151423D8(angle);
                cosine1 = func_151423D8((u8)(angle - 0x40));
                angle2 = (func_150ADA20() % (u32)(state->fieldAA + 1)) + state->fieldA8;
                sine2 = func_151423D8(angle2);
                cosine2 = func_151423D8((u8)(angle2 - 0x40));
                radius = func_150ADA68() * state->fieldA4;
                horizontal = speed * sine2;
                position[0] = record->position.x + radius * cosine1;
                position[1] = state->field24;
                position[2] = record->position.z + radius * sine1;
                velocity[0] = horizontal * cosine1;
                velocity[1] = -speed * cosine2;
                velocity[2] = horizontal * sine1;
                func_151DA6F8(position, velocity, func_150ADA68() * state->fieldC0 + state->fieldBC, state->fieldC4,
                              (state->field41 == 0x18) ? 0x7D : 0xFF,
                              func_150ADA68() * state->fieldB8 + state->fieldB4,
                              func_150ADA20() % (u32)(state->fieldC8 + 1) + state->fieldC6, 1, 1.7f, 1.7f, 1,
                              (state->field41 == 0x18) ? 7 : 2, 0, 0x10, 0xF, 0, arg0->fieldC, arg0->field1);
                state->fieldA0 -= 1.0f;
            }
            state->fieldD0 += state->fieldCC;
            if (state->fieldD0 > 1.0f) {
                Game109220Emission particle;
                f32 speed;
                u8 angle;
                u8 angle2;
                f32 sine1;
                f32 cosine1;
                f32 sine2;
                f32 cosine2;
                f32 radius;
                s32 ok;

                particle.fraction_x = 0;
                particle.fraction_z = 0;
                particle.fraction_y = 0;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.environment[0] = 0;
                particle.environment[1] = 0;
                particle.environment[2] = 0;
                particle.alpha = 0xFF;
                particle.callback = state->fieldFC;
                particle.flags = 0x12;
                particle.frame = 0;
                ok = 1;
                particle.frame_rate = state->fieldF8;
                particle.texture = state->fieldF4;
                particle.position[1] = (s16)state->field24;
                particle.lifetime = state->fieldE4;
                do {
                    speed = func_150ADA68() * state->fieldE0 + state->fieldDC;
                    angle = func_150ADA20();
                    sine1 = func_151423D8(angle);
                    cosine1 = func_151423D8((u8)(angle - 0x40));
                    angle2 = (func_150ADA20() % (u32)(state->fieldDA + 1)) + state->fieldD8;
                    sine2 = func_151423D8(angle2);
                    cosine2 = func_151423D8((u8)(angle2 - 0x40));
                    radius = func_150ADA68() * state->fieldD4;
                    particle.position[0] = (s16)(record->position.x + radius * cosine1);
                    particle.position[2] = (s16)(record->position.z + radius * sine1);
                    particle.velocity_x = (s16)(speed * sine2 * cosine1);
                    particle.velocity_y = (s16)(-speed * cosine2);
                    particle.velocity_z = (s16)(speed * sine2 * sine1);
                    particle.acceleration = (func_150ADA20() % (u32)(state->fieldE8 + 1)) + state->fieldE6;
                    particle.fade = (func_150ADA20() % (u32)(state->fieldEC + 1)) + state->fieldEA;
                    particle.width = particle.height = (s32)(func_150ADA68() * state->fieldF0 + state->fieldEE);
                    if (func_15167D84(&particle, 0, 0, -1, arg0->fieldC, arg0->field1) == NULL) {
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
                Game109220Packet packet;
                s32 ok;

                ok = 1;
                packet.field8 = 0;
                packet.fieldC = 0;
                packet.flags = 1;
                packet.duration = 0x64;
                packet.selector = 0xFF;
                packet.alpha = 0xFF;
                packet.red = 0;
                packet.green = 0;
                packet.blue = 0;
                packet.flag15 = 0xFF;
                packet.field18 = 0x30001;
                do {
                    size = func_150ADA68() * state->field110 + state->field10C;
                    switch (func_150ADA20() & 1) {
                    case 0:
                        packet.type = 0x1D;
                        break;
                    case 1:
                        packet.type = 0x1E;
                        break;
                    }
                    if (func_1513C5B0(&packet, 0, 5, 0, record->position.x, state->field100, record->position.z,
                                      size, size, func_150ADA20() & 0xFF, (func_150ADA20() & 1) + (func_150ADA20() & 1), 0, 0xFF, 0) == NULL) {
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
        timer -= D_800BE9E4;
        if (timer <= 0) {
            func_10010F30((func_150ADA20() % 10U) + state->field116, 0x7FFF, 0x40, 0, 0);
            timer = func_150ADA20() & 0xC;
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
