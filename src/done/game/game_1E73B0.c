#include "types.h"
#include "game_functions.h"
#include "globals.h"

/* Positions, velocities, angles and scales of the attachment effects in
 * func_151BA518's order.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800AA590 = { 0.0f, 131.0f, 0.0f };
const Vec3f D_800AA59C = { 0.0f, 210.0f, 0.0f };
const Vec3f D_800AA5A8 = { 0.0f, 116.0f, 200.0f };
const Vec3f D_800AA5B4[2] = {
    { 90.0f, 189.0f, 201.0f },
    { -75.0f, 192.0f, 183.0f },
};
const Vec3f D_800AA5CC[4] = {
    { 128.0f, -29.0f, -67.0f },
    { -128.0f, -29.0f, -67.0f },
    { -128.0f, -29.0f, 62.0f },
    { 128.0f, -29.0f, 62.0f },
};
const Vec3f D_800AA5FC[4] = {
    { 223.0f, 24.0f, -93.0f },
    { -223.0f, 24.0f, -93.0f },
    { -205.0f, 8.0f, 119.0f },
    { 205.0f, 8.0f, 119.0f },
};
const f32 D_800AA62C[4] = { 0.6f, 0.6f, 0.5f, 0.5f };
const Vec3f D_800AA63C = { 0.0f, 132.0f, 0.0f };
const Vec3f D_800AA648[2] = {
    { 95.0f, 125.0f, 32.0f },
    { -95.0f, 125.0f, 32.0f },
};
const Vec3f D_800AA660[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 180.0f, 0.0f },
};
const Vec3f D_800AA678[4] = {
    { 114.0f, -17.0f, 45.0f },
    { -114.0f, -17.0f, 45.0f },
    { 114.0f, -17.0f, -58.0f },
    { -114.0f, -17.0f, -58.0f },
};
const Vec3f D_800AA6A8[4] = {
    { 198.0f, 20.0f, 104.0f },
    { -198.0f, 20.0f, 104.0f },
    { 189.0f, 50.0f, -108.0f },
    { -189.0f, 50.0f, -108.0f },
};
const Vec3f D_800AA6D8[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -21.0f, 179.0f, 0.0f },
    { -21.0f, 179.0f, 0.0f },
};
const f32 D_800AA708[4] = { 0.48900002f, 0.48900002f, 0.62f, 0.62f };

/*
 * Reviewed source unit: src/game/game_1E73B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 */

s32 func_15160CDC(s32 arg0, u8 arg1, void *arg2, void *arg3, f32 arg4, u8 arg5, s16 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, s32 arg15);

struct Game168A90SpawnParams;
void *func_1513B5E0(struct Game168A90SpawnParams *, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

typedef struct Game1E73B0Head {
    void *source;
    u8 code;
} Game1E73B0Head;
typedef struct Game1E73B0Body {
    s8 kind;
    s8 negative;
    s8 count;
    u8 pad03;
    s16 duration;
    u8 pad06[2];
    s32 one;
    s32 mask;
    s32 flags;
    s32 another_one;
    s32 value36;
    s32 value80;
    s32 value20;
    u8 zero1;
    u8 zero2;
    u8 pad26[0xA];
    s32 value9;
    s32 value1AD;
    s8 extra;
    u8 variant;
    u8 pad3A[2];
} Game1E73B0Body;
typedef struct Game1E73B0Result {
    u8 pad00[0x50];
    s32 offset;
} Game1E73B0Result;
void *func_151B9F00(void *arg0, u8 arg1, s32 arg2) {
    Game1E73B0Result *result;
    Game1E73B0Body request;
    Game1E73B0Head head;

    if (arg0 == 0) {
        return 0;
    }
    head.source = arg0;
    head.code = *(u8 *)((u8 *)arg0 + 0x3B);
    request.kind = 2;
    request.negative = -1;
    request.count = 3;
    request.duration = 0x12C;
    request.value9 = 9;
    request.value1AD = 0x1AD;
    request.variant = 0xFF;
    {
        s32 actor_index = (struct127 *)arg0 - D_800CC2D0;

        if (actor_index < 2 && D_800E0BCE[actor_index] != 0) {
            if (D_8008FD90 == 2) {
                request.variant = 0xFD;
            } else if (D_8008FD90 == 4) {
                if (actor_index == 0) {
                    request.variant = 0xFB;
                } else {
                    request.variant = 0xF7;
                }
            }
        }
    }
    request.one = 1;
    request.mask = 0x200205;
    request.flags = 0x60600;
    request.zero1 = 0;
    request.zero2 = 0;
    request.another_one = 1;
    request.value36 = 0x36;
    request.value80 = 0x80;
    request.value20 = 0x20;
    request.extra = 2;
    result = func_1513B5E0((struct Game168A90SpawnParams *)&request.kind, 1, 8, arg1, arg2);
    if (result != 0) {
        func_10022EC0((u8 *)result + result->offset + 0xF8,
                      &head, 8);
    }
    return result;
}
void func_150A7790(void *, s32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

typedef struct Game1E73B0Point {
    s16 x;
    s16 y;
    s16 z;
    s16 pad06;
    s16 u;
    s16 v;
    u8 pad0C[4];
} Game1E73B0Point;
typedef struct Game1E73B0Mtx {
    s32 m[4][4];
} Game1E73B0Mtx;
typedef struct Game1E73B0Actor {
    u8 pad00[0x50];
    s32 offset;
    u8 pad54[4];
    Game1E73B0Point *points[2][4];
    f32 mtx[2][4][4];
} Game1E73B0Actor;

s32 func_151BA084(Game1E73B0Actor *actor, s16 viewport) {
    Game1E73B0Head *head;
    struct127 *source;
    Game1E73B0Mtx *transforms;
    f32 matrix[4][4];
    s32 i;
    f32 camera[4][4];

    head = (Game1E73B0Head *)((s32)actor + actor->offset + 0xF8);
    source = head->source;
    if (source->interaction_state == 0 || source->unique_id != head->code) {
        func_1516972C(actor);
    }
    transforms = (Game1E73B0Mtx *)source->jointMatrices;
    if (transforms == NULL) {
        return 0;
    }
    if ((source->hiddenViews & 0xF) == 0xF) {
        return 0;
    }
    if (D_800BE616 != 0) {
        if (source->camera != NULL && source->extension != NULL && source->extension->firstPersonView != 0 &&
            viewport == source->camera->viewIndex) {
            return 0;
        }
    } else {
        struct127 *player = D_800CC2D0;

        if (player->camera != NULL && player->extension != NULL && player->extension->firstPersonView != 0 &&
            viewport == player->camera->viewIndex) {
            return 0;
        }
    }
    if (D_800C3E90 != 0) {
        func_151EFEB8(matrix, (s32)&transforms[1]);
    } else {
        func_10022EC0(matrix, &transforms[1], sizeof(matrix));
    }
    matrix[0][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][3] = 1.0f;
    func_150A7790(matrix, (s32)actor->mtx[D_800BE9C0]);
    func_10022EC0(camera, D_800D9D10[viewport], sizeof(camera));
    camera[0][3] = 0.0f;
    camera[1][3] = 0.0f;
    camera[2][3] = 0.0f;
    camera[3][3] = 1.0f;
    {
        f32 originX;
        Vec3f view;
        Vec3f world;
        f32 originY;

        func_150A7960(matrix, 0.0f, 67.0f, 159.0f, &world.x, &world.y, &world.z);
        func_150A7960(camera, world.x, world.y, world.z, &view.x, &view.y, &view.z);
        view.x *= 2.002f;
        view.y *= 2.002f;
        originX = (s32)(view.x / 1024.0f) * 1024.0f;
        originY = (s32)(view.y / 1024.0f) * 1024.0f;
        {
            f32 x;
            f32 y;
            f32 z;

            for (i = 0; i != 20; i++) {
                Vec3f in;
                Vec3f out;
                Game1E73B0Point *point;

                point = &actor->points[D_800BE9C0][viewport][i];
                x = point->x;
                y = point->y;
                z = point->z;
                func_150A7960(matrix, x, y, z, &in.x, &in.y, &in.z);
                func_150A7960(camera, in.x, in.y, in.z, &out.x, &out.y, &out.z);
                out.x *= 2.002f;
                out.y *= 2.002f;
                point->u = out.x - originX;
                point->v = out.y - originY;
            }
        }
    }
    return 1;
}

void func_151BA468(void *arg0, u8 *arg1, u8 arg2) {
    u8 *slot;
    void *owner;

    slot = arg0;
    slot += *(s32 *)((u8 *)arg0 + 0x50);
    slot += 0xF8;
    owner = *(void **)slot;
    if (arg2 == 0) {
        if ((owner == *(void **)arg1) ||
            (*(u8 *)((u8 *)owner + 0x3B) == arg1[4])) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        void *first = *(void **)arg1;

        if (first == *(void **)slot) {
            *(void **)slot = *(void **)(arg1 + 4);
            slot[4] = arg1[9];
            return;
        }
        if (*(void **)(arg1 + 4) == *(void **)slot) {
            *(void **)slot = first;
            slot[4] = arg1[8];
        }
    }
}
typedef struct Game1E73B0Effect {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    s32 field08;
    s32 field0C;
    Vec3f position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
    u8 pad59[3];
} Game1E73B0Effect;
typedef struct Game1E73B0Particle {
    f32 field00, field04, field08, field0C;
    Vec3f angles, scale, position, velocity, field40;
    f32 field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58, pad59[3];
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    void *owner;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    s32 field78;
    s32 field7C;
} Game1E73B0Particle;

void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1504715C(void *, void *);
f32 func_150ADA68(void);
void func_15143134(f32 *, f32 *, s32);
void func_1514FCE8(s16 *, u8, s32);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);

void func_151BA518(struct127 *arg0, u8 arg1, s32 arg2) {
    Game1E73B0Effect effect;
    Game71820Hit hit;
    Vec3f rotation;
    Game1E73B0Particle packet;
    Vec3f origin;
    Vec3f size;
    s32 shift;
    s32 reduce;
    s32 transform;

    effect.field00 = 0;
    effect.field02 = 0xFF;
    effect.field04 = -0x3F;
    effect.field06 = 0x34;
    effect.field08 = 6;
    if (D_80082FA0 >= 2) {
        shift = 1;
    } else {
        shift = 0;
    }
    effect.field0C = 5 >> shift;
    effect.position.x = arg0->x_position;
    effect.position.y = arg0->y_position + 25.0f;
    effect.position.z = arg0->z_position;
    effect.field34 = 6;
    effect.field1C = 50.0f;
    effect.field20 = 42.0f;
    effect.field24 = 98.0f;
    effect.field28 = 68.0f;
    effect.field2C = 609.0f;
    effect.field30 = 271.0f;
    if (D_80082FA0 >= 2 || D_8008FD8C >= 8) {
        reduce = 1;
    } else {
        reduce = 0;
    }
    effect.field38 = 3 >> reduce;
    effect.field4C = 0x19;
    effect.field4E = 0xF;
    effect.field50 = 0x64;
    effect.field52 = 0x64;
    effect.field54 = 0xC;
    effect.field56 = 0x14;
    effect.field3C = 18.0f;
    effect.field40 = 0.76900005f;
    effect.field44 = -0.16900001f;
    effect.field48 = 0;
    if (D_80082FA0 >= 2 || D_8008FD8C >= 8) {
        effect.field58 = -1;
    } else {
        effect.field58 = 0;
    }
    func_1514FCE8(&effect.field00, arg1, arg2);
    if (arg0->jointMatrices != NULL && (arg0->hiddenViews & 0xF) != 0xF) {
        func_1504715C(&hit, arg0);
        transform = (s32)arg0->jointMatrices + 0x40;
        {
            f32 unit;

            func_1503F404(transform, (s32)&origin.x, (s32)&origin.y, (s32)&origin.z,
                          (s32)&rotation.x, (s32)&rotation.y, (s32)&rotation.z,
                          (s32)&size.x, (s32)&size.y, (s32)&size.z);
            {
                f32 speed;
                f32 gravity;

                packet.field00 = 1.0f;
                packet.field04 = 0.7f;
                packet.scale.x = 1.0f;
                packet.scale.y = 1.0f;
                packet.scale.z = 1.0f;
                packet.field40.y = 0.0f;
                packet.field50 = 0x39E9;
                packet.field58 = 0;
                packet.field5C = 0;
                packet.field60 = 0xFF;
                packet.field61 = 0xD;
                packet.field62 = 0;
                packet.field63 = 0xC;
                packet.field64 = 0;
                packet.field65 = 0;
                packet.field66 = 0;
                packet.field67 = 0;
                packet.field68 = 2;
                packet.field6A = 0;
                packet.owner = arg0;
                packet.field70 = arg0->unique_id;
                packet.field72 = 0xC;
                packet.field74 = 0x15;
                {
                    s32 i;
                    s32 j;
                    s32 k;

                    // Each particle block sets unit again. The reference keeps -488.0f * unit in one
                    // named float (saved register $f28, one more named stack word, one fewer spill
                    // slot); the compiler only does that when unit is assigned after gravity is.
                    unit = 0.001f;
                    speed = ((func_150ADA68() * 200.0f) + 83.0f) * unit;
                    packet.field54 = (func_150ADA20() % 36) + 30;
                    packet.field56 = 0x27;
                    packet.field08 = packet.field0C = 0.75f;
                    func_150ADA68();
                    gravity = -488.0f * unit;
                    packet.field4C = gravity;
                    func_15143134((f32 *)&D_800AA590.x, &packet.position.x, transform);
                    func_15143134((f32 *)&D_800AA59C.x, &packet.velocity.x, transform);
                    packet.velocity.x -= packet.position.x;
                    packet.velocity.y -= packet.position.y;
                    packet.velocity.z -= packet.position.z;
                    packet.velocity.x *= speed;
                    packet.velocity.y *= speed;
                    packet.velocity.z *= speed;
                    packet.angles = rotation;
                    packet.angles.x += 109.0f;
                    packet.field40.x = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                    packet.field40.z = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                    func_1513264C(&packet, 3, 0xFF, &hit, 0, arg1, arg2);

                    unit = 0.001f;

                    speed = ((func_150ADA68() * 200.0f) + 83.0f) * unit;
                    packet.field54 = (func_150ADA20() % 36) + 30;
                    packet.field56 = 0x28;
                    packet.field08 = packet.field0C = 0.5f;
                    func_150ADA68();
                    packet.field4C = gravity;
                    func_15143134((f32 *)&D_800AA5A8.x, &packet.position.x, transform);
                    func_15143134((f32 *)&D_800AA5B4[func_150ADA20() & 1].x, &packet.velocity.x, transform);
                    packet.velocity.x -= packet.position.x;
                    packet.velocity.y -= packet.position.y;
                    packet.velocity.z -= packet.position.z;
                    packet.velocity.x *= speed;
                    packet.velocity.y *= speed;
                    packet.velocity.z *= speed;
                    packet.angles = rotation;
                    packet.field40.x = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                    packet.field40.z = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                    func_1513264C(&packet, 3, 0xFF, &hit, 0, arg1, arg2);

                    packet.field56 = 0x29;
                    for (i = 0; i != 4; i++) {
                        if (func_150ADA20() & 1) {
                            unit = 0.001f;
                            speed = ((func_150ADA68() * 200.0f) + 83.0f) * unit;
                            packet.field54 = (func_150ADA20() % 36) + 30;
                            packet.field08 = packet.field0C = D_800AA62C[i];
                            func_150ADA68();
                            packet.field4C = gravity;
                            func_15143134((f32 *)&D_800AA5CC[i].x, &packet.position.x, transform);
                            func_15143134((f32 *)&D_800AA5FC[i].x, &packet.velocity.x, transform);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.angles = rotation;
                            packet.field40.x = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            packet.field40.z = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            func_1513264C(&packet, 3, 0xFF, &hit, 0, arg1, arg2);
                        }
                    }

                    packet.field56 = 0x2B;
                    func_15143134((f32 *)&D_800AA63C.x, &packet.position.x, transform);
                    packet.field08 = packet.field0C = 0.551f;
                    for (j = 0; j != 2; j++) {
                        if (func_150ADA20() & 1) {
                            unit = 0.001f;
                            speed = ((func_150ADA68() * 200.0f) + 83.0f) * unit;
                            packet.field54 = (func_150ADA20() % 36) + 30;
                            func_150ADA68();
                            packet.field4C = gravity;
                            func_15143134((f32 *)&D_800AA648[j].x, &packet.velocity.x, transform);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.angles = rotation;
                            packet.angles.x += D_800AA660[j].x;
                            packet.angles.y += D_800AA660[j].y;
                            packet.angles.z += D_800AA660[j].z;
                            packet.field40.x = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            packet.field40.z = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            func_1513264C(&packet, 3, 0xFF, &hit, 0, arg1, arg2);
                        }
                    }

                    packet.field56 = 0x2C;
                    for (k = 0; k != 4; k++) {
                        if (func_150ADA20() & 1) {
                            unit = 0.001f;
                            speed = ((func_150ADA68() * 200.0f) + 83.0f) * unit;
                            packet.field54 = (func_150ADA20() % 36) + 30;
                            packet.field08 = packet.field0C = D_800AA708[k];
                            func_150ADA68();
                            packet.field4C = gravity;
                            func_15143134((f32 *)&D_800AA678[k].x, &packet.position.x, transform);
                            func_15143134((f32 *)&D_800AA6A8[k].x, &packet.velocity.x, transform);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.angles = rotation;
                            packet.angles.x += D_800AA6D8[k].x;
                            packet.angles.y += D_800AA6D8[k].y;
                            packet.angles.z += D_800AA6D8[k].z;
                            packet.field40.x = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            packet.field40.z = ((func_150ADA68() * 28864.0f) + -14432.0f) * unit;
                            func_1513264C(&packet, 3, 0xFF, &hit, 0, arg1, arg2);
                        }
                    }
                }
            }
        }
    }
}
typedef struct Game1E73B0SoundRecord {
    /* 0x00 */ u16 sound;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 z;
    /* 0x08 */ u8 pad08[8];
    /* 0x10 */ u32 flags;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ struct127 *owner;
    /* 0x1C */ u32 key;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ u16 handle;
} Game1E73B0SoundRecord;

s32 func_151BB0E0(Game1E73B0SoundRecord *record, s32 *active, u32 *volume,
                  s32 *pan, s32 *cents, s32 *mix, u16 *sound);

void func_151BB044(struct127 *arg0) {
    func_1000FA64(0x4A7,
                  (s16)(s32)arg0->x_position,
                  (s16)(s32)arg0->y_position,
                  (s16)(s32)arg0->z_position,
                  0x2000, 0x320, 0xC8, (void *)&func_151BB0E0,
                  (s32)arg0, 0, 8, 0);
}
s32 func_1000F568(s32, s32);
s32 func_10010154(u16, struct127 *, s32, s16, u16);
s32 func_10010894(struct127 *);
void func_100111C8(u16);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_151BB0E0(Game1E73B0SoundRecord *record, s32 *active, u32 *volume,
                  s32 *pan, s32 *cents, s32 *mix, u16 *sound) {
    struct127 *owner = record->owner;
    s32 state;
    s32 prev;
    s32 next;
    s32 loudness;
    s32 level;
    s32 timer;
    s32 rising;

    if ((owner != NULL) && (owner->health != 0)) {
        s32 changed;

        state = 0;
        next = 0;
        level = (record->key >> 8) & 0xFF;
        timer = (record->key >> 16) & 0xFFF;
        rising = (record->key >> 7) & 1;
        prev = record->key & 0x7F;
        record->x = owner->x_position;
        record->y = owner->y_position;
        record->z = owner->z_position;
        if (((owner->xz_velocity > 1.0f) && (owner->unk44 > 0.0f)) ||
            ((owner->xz_velocity < -1.0f) && (owner->unk44 < 0.0f))) {
            state = 1;
        } else if (((owner->xz_velocity > 5.0f) && (owner->unk44 <= 0.0f)) ||
                   ((owner->xz_velocity < -5.0f) && (owner->unk44 >= 0.0f))) {
            state = 2;
        }
        changed = (state ^ prev) & 0x7F;
        if (changed != 0) {
            if ((changed & 2) && (state & 2)) {
                next = 0x4A5;
            } else {
                next = func_1000F568(0x4A3, 4);
            }
            if (func_10010894(owner) == 0) {
                func_10010154(next, owner, 0x6D60, 0x12C, 0x708);
            }
            next = 0;
        }
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
        // so the wording and position of these four are a guess; four of `state != 0`, or the same four placed before the
        // func_10010894 call above, give the same bytes, and state never holds 3. Without them 0x151BB120
        // or $v1,$zero,$zero writes $t0 instead, and state and next swap $v1 and $t0 throughout (score 182).
        if (state == 0) {
        }
        if (state == 1) {
        }
        if (state == 2) {
        }
        if (state == 3) {
        }
        if ((state != 0) && (*sound == 0x4A7)) {
            next = 0x4A8;
            loudness = 0x2EE0;
        } else if ((state == 0) && ((*sound == 0x4A9) || (*sound == 0x4A8))) {
            next = 0x4A7;
            if (*sound == 0x4A9) {
                return 1;
            }
            loudness = 0x2000;
        }
        if (next != 0) {
            func_1000FA64(next, owner->x_position, owner->y_position,
                          owner->z_position, loudness, 0x320, 0xC8,
                          (void *)&func_151BB0E0, (s32) owner,
                          state | 0x012CFF00, 8, 0);
            return 1;
        }
        if (*sound != 0x4A7) {
            if (timer == 0) {
                *volume = (*volume * level) >> 8;
                if (rising) {
                    level += 8;
                    if (level >= 0x100) {
                        level = 0xFF;
                        timer = (func_150ADA20() & 0x200) + 0x12C;
                        rising = 0;
                    }
                } else {
                    level -= 8;
                    if (level <= 0) {
                        return 1;
                    }
                }
            } else {
                timer -= D_800BE9E4;
                if (timer <= 0) {
                    timer = 0;
                    if (*sound == 0x4A8) {
                        func_1000FA64(0x4A9, owner->x_position,
                                      owner->y_position, owner->z_position,
                                      0x2EE0, 0x320, 0xC8,
                                      (void *)&func_151BB0E0, (s32) owner,
                                      state | 0x880, 8, 0);
                        timer = (func_150ADA20() & 0x200) + 0x384;
                    }
                }
            }
            *cents = fabsf(owner->xz_velocity) * owner->pitch * 0.5f;
        }
        record->key = (rising << 7) | state | (level << 8) | (timer << 16);
        if ((*volume == 0) || (record->flags & 0x80)) {
            if (record->handle != 0) {
                func_100111C8(record->handle);
                record->handle = 0;
            }
            *sound = 0;
            record->flags &= ~0x80;
            *volume = 0;
        }
        return 0;
    }
    return 1;
}
typedef struct Game1E73B0Spray {
    s32 field00;
    s32 field04;
    Vec3f position;
    Vec3f direction;
    ParticleTriangle surface;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    s16 field48;
    s16 field4A;
    f32 field4C;
    f32 field50;
    f32 field54;
} Game1E73B0Spray;

s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_15145C90(s32);
void func_1514FBFC(ParticleSurfaceEmitter *, u8, s32);
void func_15151D6C(void *, void *, void *, u32, u8, s32);
void func_15055A2C(s32, f32, f32, f32, s32);
s32 func_15144E80(void *, void *, void *, void *);
void func_151BBEE4(void *, u8, s32);
void func_151BBFBC(s32, s32, u8, s32);
void func_151C0644(void *, u8, s32);

void func_151BB61C(s32 arg0, f32 *arg1, f32 *arg2, u8 arg3, s32 arg4) {
    ParticleTriangle surface;
    Vec3f hit;
    Vec3f delta;
    s32 id;
    Vec3f normal;
    Vec3f tangent;
    Vec3f facing;
    ParticleSurfaceEmitter burst;

    if (arg0 != 0) {
        func_15055A2C(0, arg1[0], arg1[1], arg1[2], 0);
        delta.x = arg2[0] - arg1[0];
        delta.y = arg2[1] - arg1[1];
        delta.z = arg2[2] - arg1[2];
        func_151C05A4(arg1, arg3, arg4);
        func_151C05F0(arg1, arg3, arg4);
        func_151C04F8(arg1, arg3, arg4);
        func_151BBEE4(arg1, arg3, arg4);
        if (func_150AC9C0(arg1[0], arg1[1], arg1[2], delta.x, delta.y, delta.z, NULL, surface.values,
                          &hit.x, &hit.y, &hit.z, NULL, &id, NULL, 0.0f) != 0) {
            if (func_15145C90(id) != 0) {
                func_151BBFBC((s32)&surface, (s32)&hit, arg3, arg4);
            }
            if (func_15144E80(&surface, &normal, &tangent, &facing) != 0 && facing.y < 0.0f) {
                func_151C0644(&hit, arg3, arg4);
            }
            burst.axis.x = -delta.x;
            burst.axis.y = -delta.y;
            burst.axis.z = -delta.z;
            burst.triangle = surface;
            burst.spread = 494.0f;
            burst.config.position = hit;
            burst.config.streamCountBase = 3;
            burst.config.streamCountRange = 4;
            burst.config.countBase = 7;
            burst.config.countRange = 3;
            burst.config.lifeBase = 0x19;
            burst.config.lifeRange = 0xF;
            burst.config.alphaBase = 0x64;
            burst.config.alphaRange = 0x64;
            burst.config.fadeSteps = 0xC;
            burst.config.trackSteps = 0x14;
            burst.config.callbackIndex = 0;
            burst.config.speedBase = 0.0609f;
            burst.config.speedRange = 0.0252f;
            burst.config.sizeBase = 45.0f;
            burst.config.sizeRange = 53.0f;
            burst.config.growthBase = 203.0f;
            burst.config.growthRange = 414.0f;
            burst.config.scatterRadius = 15.0f;
            burst.config.damping = 0.88000005f;
            burst.config.gravityBase = -0.39800003f;
            burst.config.gravityRange = 0.39100003f;
            func_1514FBFC(&burst, arg3, arg4);
            {
            const s32 indices[9] = { 4, 4, 7, 8, 24, 25, 29, 30, 32 };
            const f32 factors[9] = { 1.0f, 1.0f, 0.15f, 0.15f, 1.0f, 1.0f, 0.097f, 1.0f, 0.2f };
            Game1E73B0Spray spray;

            spray.field00 = 6;
            spray.field04 = 6;
            spray.position = hit;
            spray.direction.x = -delta.x;
            spray.direction.y = -delta.y;
            spray.direction.z = -delta.z;
            spray.surface = surface;
            spray.field34 = 456.0f;
            spray.field38 = 0.020000001f;
            spray.field3C = 0.020000001f;
            spray.field40 = -1.71f;
            spray.field44 = 0.448f;
            spray.field48 = 0x32;
            spray.field4A = 0x14;
            spray.field4C = 0.499f;
            spray.field50 = 0.70100003f;
            spray.field54 = 21.502f;
            func_15151D6C(&spray, (void *)indices, (void *)factors, 9, arg3, arg4);
            }
        }
    }
}

typedef struct Game1E73B0Config {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, durationBase, durationRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, jitter;
} Game1E73B0Config;

void func_15055A2C(s32, f32, f32, f32, s32);
s32 func_15144E80(void *, void *, void *, void *);
void func_1514FCE8(s16 *, u8, s32);
void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
void func_151BBEE4(void *, u8, s32);
void func_151BBFBC(s32, s32, u8, s32);
void func_151C0644(void *, u8, s32);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_1504715C(void *, void *);

void func_151BBA9C(s32 arg0, f32 *arg1, f32 *arg2, u8 arg3, s32 arg4) {
    Vec3f center;
    Game1E73B0Effect effect;
    f32 contact[8];
    f32 ground;
    Vec3f probe;
    Vec3f hit;
    Vec3f normal;
    Vec3f tangent;
    Vec3f facing;

    if (arg0 != 0) {
        center.x = (arg2[0] + arg1[0]) * 0.5f;
        center.y = (arg2[1] + arg1[1]) * 0.5f;
        center.z = (arg2[2] + arg1[2]) * 0.5f;
        func_151C04F8(&center.x, arg3, arg4);
        func_151C05A4(&center.x, arg3, arg4);
        func_151C05F0(&center.x, arg3, arg4);
        func_15055A2C(1, center.x, center.y, center.z, 0);
        func_151BBEE4(&center, arg3, arg4);
        effect.field00 = 0;
        effect.field02 = 0xFF;
        effect.field04 = -0x40;
        effect.field06 = 0x47;
        effect.field08 = 6;
        effect.field0C = 4 >> ((D_80082FA0 >= 2) ? 1 : 0);
        effect.position = center;
        effect.field34 = 7;
        effect.field1C = 23.0f;
        effect.field20 = 30.0f;
        effect.field24 = 45.0f;
        effect.field28 = 53.0f;
        effect.field2C = 203.0f;
        effect.field30 = 414.0f;
        effect.field38 = 3 >> ((D_80082FA0 >= 2 || D_8008FD8C >= 8) ? 1 : 0);
        effect.field4C = 0x19;
        effect.field4E = 0xF;
        effect.field50 = 0x64;
        effect.field52 = 0x64;
        effect.field54 = 0xC;
        effect.field56 = 0x14;
        effect.field3C = 15.0f;
        effect.field40 = 0.87200004f;
        effect.field44 = -0.39800003f;
        effect.field48 = 0.36400002f;
        if (D_80082FA0 >= 2 || D_8008FD8C >= 8) {
            effect.field58 = -1;
        } else {
            effect.field58 = 0;
        }
        func_1514FCE8(&effect.field00, arg3, arg4);
        func_1504715C(&ground, (void *)arg0);
        probe.x = center.x;
        probe.y = center.y + 100.0f;
        probe.z = center.z;
        if (func_15046C80(&probe.x, 0, center.y - 1000.0f, &ground) != 0) {
            hit.x = probe.x;
            hit.y = ground;
            hit.z = probe.z;
            func_151BBFBC((s32)contact, (s32)&hit, arg3, arg4);
            if (func_15144E80(contact, &normal, &tangent, &facing) != 0 && facing.y < 0.0f) {
                func_151C0644(&hit, arg3, arg4);
            }
        }
        {
            Game1E73B0Config config;
            s32 first[3] = { 45, 46, 42 };
            f32 second[3] = { 1.0f, 1.0f, 1.0f };

            config.countBase = 4;
            config.countRange = 8;
            config.position = center;
            config.speedBase = 12.0f;
            config.speedRange = 6.0f;
            config.yawBase = 0;
            config.yawRange = 0xFF;
            config.pitchBase = -0x3F;
            config.pitchRange = 0x57;
            config.lifeBase = 0x32;
            config.lifeRange = 0xA;
            config.durationBase = -1.4380001f;
            config.durationRange = 0.44900003f;
            config.sizeBase = 0.24800001f;
            config.sizeRange = 0.09900001f;
            config.jitter = 22.859001f;
            func_15152190(&config, first, second, 3, 0.0f, 1, arg3, arg4);
        }
    }
}
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* End points that func_151BC074 passes to func_15160CDC, four end points that func_151BDD8C of
 * game_1E9A30 reads, and four choices that func_151BE6CC of game_1EB6C0 copies.
 * They precede this unit's literals, so this object defines them.
 */
const Vec3f D_800AA760 = { 0.0f, 100.0f, 80.0f };
const Vec3f D_800AA76C = { 0.0f, -90.0f, 450.0f };
const Vec3f D_800AA778 = { 37.0f, -58.0f, -241.0f };
const Vec3f D_800AA784 = { -37.0f, -58.0f, -241.0f };
const Vec3f D_800AA790 = { 45.0f, -58.0f, -300.0f };
const Vec3f D_800AA79C = { -45.0f, -58.0f, -300.0f };
typedef struct Game1EB6C0Choices {
    s32 values[4];
} Game1EB6C0Choices;

const Game1EB6C0Choices D_800AA7A8 = { { 96, 97, 98, 99 } };

typedef struct {
    u8 type;
    s8 neg_one;
    s16 lifetime;
    s8 zero;
} Game1E73B0Descriptor;

void func_151BBEE4(void *arg0, u8 arg1, s32 arg2) {
    Game1E73B0Descriptor descriptor;
    s32 position[3];

    descriptor.type = 3;
    descriptor.neg_one = -1;
    descriptor.lifetime = (func_150ADA20() & 0xF) + 5;
    descriptor.zero = 0;
    position[0] = (s32)*(f32 *)arg0;
    position[1] = (s32)*(f32 *)((u8 *)arg0 + 4);
    position[2] = (s32)*(f32 *)((u8 *)arg0 + 8);
    func_151602C0((u8 *)&descriptor, position,
                  (func_150ADA20() % 21U) + 0x1E,
                  0xFF, 0x61, 0x36, 0xFF, 0, 0, arg1, arg2);
}

f32 func_150ADA68(void);
void *func_150E7FEC(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);

void func_151BBFBC(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    struct {
        s32 pad0;
        f32 scale;
        u32 random_value;
        s32 pad1;
    } locals;

    locals.scale = func_150ADA68();
    locals.random_value = func_150ADA20();
    func_150E7FEC((locals.scale * 75.0f) + 75.0f,
                  ((locals.random_value % 56U) + 0xC8) & 0xFF,
                  arg0, arg1,
                  (func_150ADA20() % 205U) + 0x12B,
                  1, 1, 0, 0, 0, (s32)arg2, 0);
}
void func_151BC074(s32 arg0) {
    if (arg0 != 0) {
        func_15160CDC(arg0, 1, (void *)&D_800AA760, (void *)&D_800AA76C, 0.017699f, 2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
    }
}
typedef struct Game1E73B0Owner {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x1B];
    u8 id;
} Game1E73B0Owner;

typedef struct Game1E73B0Spark {
    f32 *x, *y, *z;
    f32 size;
    f32 scale;
    s16 duration;
    s8 field16, field17, field18, field19;
    u8 pad1A[2];
} Game1E73B0Spark;

typedef struct Game1E73B0Link {
    Game1E73B0Owner *owner;
    u8 id;
    u8 pad5[3];
} Game1E73B0Link;

typedef struct Game1E73B0Spawn {
    Vec3f position;
    s16 duration;
    u16 flags;
    s32 mode;
    u8 pad14;
    u8 field15;
    u8 pad16[2];
} Game1E73B0Spawn;

typedef struct Game1E73B0Track {
    Game1E73B0Owner *owner;
    u8 id;
    u8 pad5[3];
    Vec3f position;
    f32 field14, field18, field1C, field20;
} Game1E73B0Track;

typedef struct Game1E73B0Glow {
    u8 kind;
    s8 mode;
    s16 duration;
    s8 field4;
    u8 pad5[7];
} Game1E73B0Glow;

void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 func_15163414(u8 *, f32 *, f32 *, f32 *, s8, u8, u8, u8, u8, u8, u8, u8, s32, u8, s32);

void func_151BC104(Game1E73B0Owner *arg0, u8 arg1, s32 arg2) {
    if (D_80082FA0 < 2 && D_8008FD8C < 5) {
        void *spark_result;
        Game1E73B0Spark spark;
        Game1E73B0Link sparkLink;

        spark.x = &arg0->x;
        spark.y = &arg0->y;
        spark.z = &arg0->z;
        spark.duration = 0x12C;
        spark.size = 15.0f;
        spark.scale = 0.30339998f * D_800DCA24;
        spark.field16 = 4;
        spark.field17 = 4;
        spark.field18 = 1;
        spark.field19 = 0;
        sparkLink.owner = arg0;
        sparkLink.id = arg0->id;
        spark_result = func_15134908(&spark, 8, arg1, arg2);
        if (spark_result != NULL) {
            func_10022EC0((u8 *)spark_result + 0x40, &sparkLink, 8);
        }
    }
    {
        void *track_result;
        Game1E73B0Spawn spawn;
        s32 glow_result;
        Game1E73B0Track track;
        Game1E73B0Link glowLink;
        Game1E73B0Glow glow;

        spawn.field15 = 0x28;
        spawn.position.x = arg0->x;
        spawn.position.y = arg0->y;
        spawn.position.z = arg0->z;
        spawn.duration = 0x12C;
        spawn.flags = 6;
        spawn.mode = 0xC;
        track.owner = arg0;
        track.id = arg0->id;
        track.position = spawn.position;
        track.field14 = 0.0f;
        track.field18 = 0.0f;
        track.field20 = -16384.0f;
        track.field1C = -16384.0f;
        track_result = func_15147A80(&spawn, (void *)0x28, 0x14, 0xA, 0xA, 0xA, 0, 0, 0, arg1, arg2);
        if (track_result != NULL) {
            func_10022EC0(*(void **)((u8 *)track_result + 0x98), &track, 0x24);
        }
        glowLink.owner = arg0;
        glowLink.id = arg0->id;
        glow.kind = 2;
        glow.mode = 0xE;
        glow.duration = 0x12C;
        glow.field4 = 0x1F;
        glow_result = func_15163414(&glow.kind, &arg0->x, &arg0->y, &arg0->z, 0, 0, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, 8, arg1, arg2);
        if (glow_result != 0) {
            func_10022EC0((u8 *)glow_result + 0x28, &glowLink, 8);
        }
    }
}
