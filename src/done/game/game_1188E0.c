#include "types.h"
#include "game_functions.h"
#include "globals.h"

/* Two effect positions, then four particle positions and textures.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1490 = { -304.75f, 304.5f, 6214.25f };
const Vec3f D_800A149C = { -304.75f, 250.0f, 6214.25f };
const Vec3f D_800A14A8[4] = {
    { -309.0f, 335.0f, 6247.0f },
    { -312.0f, 266.0f, 6251.0f },
    { -299.0f, 269.0f, 6178.0f },
    { -299.0f, 348.0f, 6181.0f },
};
const u8 D_800A14D8[4] = { 0xA8, 0xA9, 0xAA, 0xAB };

/*
 * Reviewed source unit: src/game/game_1188E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 */

s32 func_150EB484(Vec3f *, f32 *, void *);

s32 func_150EB430(Vec3f *arg0, Vec3f *arg1, void *arg2) {
    f32 sp1C[3];
    Vec3f *temp_a3 = arg1;

    sp1C[0] = arg0->x + temp_a3->x;
    sp1C[1] = arg0->y + temp_a3->y;
    sp1C[2] = arg0->z + temp_a3->z;
    return func_150EB484(arg0, sp1C, arg2);
}
void func_150A2864(u32, s32);
void *func_15083E90(u8);
s32 func_150A34B0();
void func_150EBC80(void *, u8, s32);
/* This unit's complete .data section, two id tables at 0x80088AA0-0x80088AD0.
 * 0x80088AD0 is only the loop bound of D_80088AB0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088AA0[] = { 1, 2, 4, 3 };
s32 D_80088AB0[] = { 45, 46, 47, 48, 49, 50, 51, 52 };

s32 func_150EB484(Vec3f *arg0, f32 *arg1, void *arg2) {
    s32 i;
    s32 id;
    struct127 *spawned = func_15083E90(9);

    if (spawned != 0) {
        for (i = 0; i < 4; i++) {
            id = D_80088AA0[i];
            if (func_150A34B0(&D_800D3098[id], arg0, arg1, arg2) != 0) {
                func_150A2864(id, 1);
                spawned->unk2E8 = i + 1;
                func_150EBC80(&D_800D3098[id], 0xFF, 1);
                return 1;
            }
        }
        for (i = 0; i < 8; i++) {
            if (func_150A34B0(&D_800D3098[D_80088AB0[i]], arg0, arg1, arg2) != 0) {
                return 1;
            }
        }
        return 0;
    }
    if (func_150A34B0(&D_800D3098[76], arg0, arg1, arg2) != 0) {
        D_800D3098[76].unk_18.w = 1;
    }
    return 0;
}
typedef struct Game1188E0StateB614 {
    f32 angle;
    u8 pad4[0xC];
    s16 x, y, z;
    u8 pad16[0x26];
    s32 packedTarget;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x23];
    u8 mode;
    u8 pad74[8];
    f32 damping, acceleration, velocity;
} Game1188E0StateB614;

f32 func_15048A70(f32, f32);
void func_15117770(f32 *);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void func_150EB614(f32 *arg0) {
    f32 velocity;
    f32 dx;
    f32 target;
    f32 dy;
    f32 damping;
    f32 acceleration;
    f32 dz;
    f32 angle;
    f32 before;
    Game1188E0StateB614 *state;
    f32 distance, delta, magnitude;
    s32 flags;

    state = (void *)arg0;
    flags = state->mode;
    if ((flags & 3) != 3) {
        if ((flags & 3) != 2) {
            if (state->flags & 4) {
                if (D_800CC2D0[0].extension->unk57 != 0) {
                    state->mode = flags & 0xFFFC;
                    state->mode |= 2;
                    state->packedTarget = 0;
                    state->damping = 0.5f;
                    state->acceleration = 0.3f;
                    state->velocity = 0.0f;
                }
                dz = (f32)state->z - D_800CC2D0[0].z_position;
                dx = (f32)state->x - D_800CC2D0[0].x_position;
                dy = (f32)state->y - D_800CC2D0[0].y_position;
                distance = sqrtf(dz * dz + (dx * dx + dy * dy));
                if (distance > 740.0f) {
                    distance = 740.0f;
                }
                target = distance * 0.010810811f + -40.0f;
            } else {
                target = -40.0f;
            }
            angle = state->angle;
            damping = state->damping;
            acceleration = state->acceleration;
            velocity = state->velocity;
            if (angle != target || velocity != 0.0f) {
                angle += velocity * (f32)D_800BE9E4;
                delta = func_15048A70(angle, target);
                magnitude = fabsf(delta);
                if (delta > 0.0f) {
                    velocity += magnitude * acceleration;
                } else {
                    velocity -= magnitude * acceleration;
                }
                velocity *= damping;
                if (fabsf(delta) < 0.01f && fabsf(velocity) < 0.01f) {
                    velocity = 0.0f;
                    angle = target;
                } else if (angle < 0.0f) {
                    angle += 360.0f;
                } else if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                state->velocity = velocity;
            }
            state->angle = angle;
            return;
        }
        before = state->angle;
        func_15117770(arg0);
        if (before == state->angle) {
            state->mode &= 0xFFFC;
            state->mode |= 3;
            state->angle = 0.0f;
        }
    }
}
/* The constructor copies the full 0x7C-byte descriptor. */
typedef struct Game1188E0Particle {
    f32 field0, field4, field8, fieldC;
    Vec3f angles, scale, position, velocity, field40;
    f32 field4C;
    s32 field50;
    s16 field54, field56;
    u8 field58, pad59[3];
    s32 field5C;
    u8 field60, field61, field62, field63;
    u8 field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    s32 field78;
} Game1188E0Particle;

f32 func_150ADA68(void);
void func_150E83AC(void *, s16, u8, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void func_151D5514(void *, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void func_15143794(s16, s16, f32, void *);

void func_150EB8C4(void) {
    func_15164F0C(2, D_800BE9EB, NULL, 255, 1);
    func_150E83AC((Vec3f *)&D_800A149C, (s16)(func_150ADA20() % 62U + 120), 255, 1);
    func_151D5514((Vec3f *)&D_800A1490, 255, 1);
    func_151D3FF4((f32 *)&D_800A1490.x, 255, 1);
    func_151541B8((Vec3f *)&D_800A1490, func_150ADA68() * 4.0f + 12.0f, 1.6409999f,
                 (f32)(func_150ADA20() % 56U + 200), 0.0f, 255, 1);
    {
        Game1188E0Particle packet;
        u8 index;

        packet.fieldC = 1.0f;
        packet.field8 = 1.0f;
        packet.field0 = 9.0f;
        packet.field4 = 0.43500003f;
        packet.angles = D_800A5480;
        packet.field40.y = 0.0f;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.field50 = 0x29E9;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 255;
        packet.field61 = 13;
        packet.field62 = 0;
        packet.field63 = 12;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field68 = 2;
        packet.field6A = 2;
        packet.field6C = 0;
        packet.field70 = 0;
        packet.field72 = 25;
        packet.field74 = 10;
        packet.field78 = 0;
        for (index = 0; index < 4; index++) {
            packet.position = D_800A14A8[index];
            func_15143794((s16)(func_150ADA20() % 26U + 45), (s16)((func_150ADA20() & 15) - 25),
                         func_150ADA68() * 30.0f + 15.0f, &packet.velocity);
            packet.field40.x = func_150ADA68() * 15.108001f + -7.5540004f;
            packet.field40.z = func_150ADA68() * 15.108001f + -7.5540004f;
            packet.field4C = func_150ADA68() * 0.61700004f + -1.621f;
            packet.field54 = func_150ADA20() % 51U + 50;
            packet.field56 = D_800A14D8[index];
            func_1513264C(&packet, 3, 255, 0, 0, 255, 1);
        }
    }
}

typedef struct Game1188E0Event {
    u8 type;
    u8 pad1;
    s16 duration;
    u8 field4;
    u8 field5;
    s8 field6;
    u8 pad7;
} Game1188E0Event;

void *func_151D8868(void *, s32, u8, s32);

void func_150EBC80(void *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    f32 random;
    f32 step;
    Game1188E0Event event;
    f32 scale;
    u8 index;

    position.x = ((s16 *)arg0)[0];
    position.y = ((s16 *)arg0)[1];
    position.z = ((s16 *)arg0)[2];
    step = ((s16 *)arg0)[4] * 0.5f;
    func_150E83AC(&position, (s16)((func_150ADA20() % 101U) + 0x12C),
                  arg1, arg2);
    event.type = 1;
    event.duration = (func_150ADA20() % 21U) + 0xF;
    event.field4 = 0;
    event.field6 = -1;
    event.field5 = 1;
    func_151D8868(&event, 0, arg1, arg2);
    func_15164F0C(0, 0, 0, arg1, arg2);
    scale = 1.6409999f;
    index = 0;
    do {
        func_151D3FF4(&position, arg1, arg2);
        func_151D5514(&position, arg1, arg2);
        random = func_150ADA68();
        func_151541B8(&position, random * 4.0f + 12.0f, scale,
                     (f32)((func_150ADA20() % 56U) + 0xC8), 0.0f, arg1, arg2);
        index++;
        position.y += step;
    } while (index < 2);
}
