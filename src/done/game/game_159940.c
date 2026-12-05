#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_159940.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

typedef struct Game159940Object {
    u8 pad0[0x84D];
    u8 field_84D;
    u8 field_84E;
    u8 pad84F;
    s32 field_850;
} Game159940Object;

typedef struct Game159940Resource Game159940Resource;

extern s32 D_800BE9E4;
extern Game159940Resource *D_800DC280[];
extern u32 D_800DC290[];

typedef struct Game159940Target {
    u8 unk_0[0x120];
    u8 unk_120;
    u8 unk_121[0xF];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8 unk_154[0x43];
    u8 unk_197;
} Game159940Target;

typedef struct Game159940Owner {
    u8 unk_0[0xC4];
    f32 unk_C4;
    u8 unk_C8[0x3A];
    u8 unk_102;
} Game159940Owner;

typedef struct Game159940Motion {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x15C];
    f32 unk_18C;
    f32 unk_190;
    f32 unk_194;
    f32 unk_198;
    u8 unk_19C[0xA0];
    u8 direct;
    u8 matrixIndex;
    u8 unk_23E;
    u8 unk_23F[0x25];
    f32 unk_264;
    u8 unk_268[0x30];
    s16 variant;
    u8 pad29A[0xA];
    Vec3f unk_2A4;
    u8 unk_2B0[0xC];
    Vec3f unk_2BC;
    u8 unk_2C8[0x18];
    Vec3f unk_2E0;
    Vec3f unk_2EC;
    Vec3f unk_2F8;
    u8 unk_304[0x84];
    f32 unk_388;
    f32 unk_38C;
    u8 unk_390[8];
    f32 unk_398;
    u8 unk_39C[4];
    f32 unk_3A0;
    u8 unk_3A4[4];
    f32 unk_3A8;
    u8 unk_3AC[0x24];
    Game159940Owner *owner;
    Game159940Target *target;
    u8 unk_3D8[0x1F8];
    f32 unk_5D0;
    u8 unk_5D4[0x14];
    f32 unk_5E8;
    f32 unk_5EC;
    s32 flags;
    u8 pad5F4[0x158];
    f32 unk_74C;
    u8 unk_750[4];
    f32 unk_754;
    u8 unk_758[0x58];
    f32 angle;
    f32 rate;
    u8 pad7B8[0x18];
    f32 unk_7D0;
    f32 unk_7D4;
    f32 velocity;
    f32 amplitude;
    u8 unk_7E0[0x6D];
    u8 unk_84D;
    u8 unk_84E;
    u8 unk_84F;
    s32 unk_850;
    f32 unk_854;
    f32 unk_858;
    f32 unk_85C;
    f32 unk_860;
    f32 unk_864;
    f32 unk_868;
} Game159940Motion;

struct Game159940Resource {
    Vec3f rotation;
    Vec3f position;
};

typedef struct Game159940Pose {
    u8 unk_0[0x54];
    Vec3f offset;
    f32 height;
    u8 unk_64[4];
} Game159940Pose;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15047B80(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
void func_150491EC(void *, void *, void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_150A7D00(void *, f32, f32, f32);
void func_150A7DF0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);
void func_1512523C(void *);
void func_15125594(void *);
void func_1512D070(Game159940Motion *);
void func_1512D2F8(Game159940Object *);
void func_1512D368(s32);
void func_151F00E0(void *, void *, void *);
void func_151F0140(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern u8 D_800BE9C0;
extern u8 *D_800DC2A0[];
extern LookAt D_800D9B90[];
extern Game159940Pose D_800DC2C0[];
extern Game159940Resource D_800DCDE0[];

void func_1512C490(Game159940Motion *arg0) {
    f32 matrix[16];
    f32 offsetMatrix[16];
    f32 value;
    f32 radius;
    f32 height;
    f32 offsetX;
    f32 offsetZ;
    s32 mode;
    Game159940Resource *frames;
    f32 sinValue;
    Vec3f eye;
    Vec3f at;
    Vec3f savedEye;
    Vec3f savedAt;
    f32 scale;
    Vec3f direction;
    f32 cosValue;
    f32 pitch;
    f32 outZ;
    f32 outY;
    f32 outX;
    f32 rotation[16];
    f32 yaw;
    f32 dist;
    f32 minRate;
    f32 maxRate;
    Game159940Resource *frame;


    // RULE-EXCEPTION: in-place update, the reference stores scale's home twice (swc1 $f4,0xC4($sp) at 0x1512C4C8, swc1 $f10,0xC4($sp) at 0x1512C4E4); one expression scores 2090
    scale = D_800BE628[arg0->matrixIndex].field84;
    scale = (1.0f - scale) * 0.5f + scale;
    if (arg0->target->unk_120 != 0) {
        arg0->unk_198 = 0.0f;
        arg0->unk_190 = 0.0f;
        arg0->unk_74C = 0.0f;
        arg0->unk_754 = 0.0f;
    }
    if (arg0->direct != 0) {
        arg0->unk_7D0 = 0.0f;
        arg0->unk_7D4 = 0.0f;
        arg0->unk_194 = arg0->unk_198;
        arg0->unk_18C = arg0->unk_190;
    } else if (arg0->mode == 0x100 || arg0->unk_23E != 0) {
        func_150495B0(&arg0->unk_194, arg0->unk_198, &arg0->unk_7D0, 4.0f, 6.0f, arg0->rate);
        func_150495B0(&arg0->unk_18C, arg0->unk_190, &arg0->unk_7D4, 4.0f, 6.0f, arg0->rate);
    } else {
        func_150495B0(&arg0->unk_194, arg0->unk_198, &arg0->unk_7D0, 0.75f, 1.1f, arg0->rate);
        func_150495B0(&arg0->unk_18C, arg0->unk_190, &arg0->unk_7D4, 0.75f, 1.1f, arg0->rate);
    }
    arg0->unk_2E0 = arg0->unk_2BC;
    arg0->unk_2EC = arg0->unk_2F8;
    mode = arg0->mode;
    if ((mode & 0x40000) || (mode & 0x20)) {
        eye = arg0->unk_2F8;
        at = arg0->unk_2A4;
    } else if (arg0->target->unk_197 != 0) {
        eye = arg0->unk_2F8;
        at = arg0->unk_2BC;
        func_1512523C(arg0);
        func_15125594(arg0);
    } else {
        radius = arg0->unk_194;
        height = arg0->unk_18C;
        offsetX = arg0->unk_74C;
        offsetZ = arg0->unk_754;
        sinValue = func_15047D60(arg0->unk_3A0 - 1.5707964f) * radius;
        cosValue = func_15047C00(arg0->unk_3A0 - 1.5707964f) * radius;
        eye.x = arg0->unk_2F8.x + offsetX + sinValue;
        eye.y = arg0->unk_2F8.y + height;
        eye.z = arg0->unk_2F8.z + offsetZ + cosValue;
        at.x = arg0->unk_2BC.x + offsetX + sinValue;
        at.y = arg0->unk_2BC.y + height;
        at.z = arg0->unk_2BC.z + offsetZ + cosValue;
        savedEye = arg0->unk_2F8;
        savedAt = arg0->unk_2BC;
        arg0->unk_2F8 = eye;
        arg0->unk_2BC = at;
        func_1512523C(arg0);
        func_15125594(arg0);
    }
    func_150491EC(&eye, &at, &direction);
    arg0->target->unk_148 = at;
    arg0->target->unk_13C = eye;
    arg0->target->unk_130 = direction;
    // RULE-EXCEPTION: block, its start keeps the look-at call setup apart from the target copies (0x1512C8C4 lbu $v0 before lbu $t6, lwc1 0xE0/0xE4/0xE8($sp) in order, swc1 $ft3,0x1C($sp) in the jal delay slot); without it scores 422, starting it before the copies scores 350; an unused block local instead of roll scores 510 (frame 0x1A0)
    {
        // RULE-EXCEPTION: field copy, roll is the lowest named home 0x4C($sp) that the decays store and reload (0x1512CAC8 swc1 $ft1,0x4C($sp); 0x1512CB44); `-=` on the field scores 26 (spill words 0x48/0x44 move to 0x4C/0x48)
        f32 roll;

        func_15047B80((s32)(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6)), (s32)&D_800D9B90[D_800BE9C0],
                      eye.x, eye.y, eye.z, at.x, at.y, at.z, 0.0f, 1.0f, 0.0f);
        mode = arg0->mode;
        if (mode & 0x80000) {
            func_1512D070(arg0);
            func_1512D368((s32)arg0);
            return;
        }
        if (mode == 0x40000) {
            func_150A7DF0(matrix, 0.0f, 0.0f, arg0->unk_5EC);
            func_151F00E0(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6), matrix,
                          D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6));
            func_1512D070(arg0);
            return;
        }
        if (arg0->target->unk_197 != 0) {
            if (arg0->unk_84D == 2) {
                // RULE-EXCEPTION: block, declaration-only: its end keeps the last rotation store out of the delay slot (0x1512CA64 b, nop at 0x1512CA68); without it scores 270, and frame or frames declared here takes a home below roll (26 / 226)
                void func_1512D2F8(Game159940Object *);

                frames = D_800DC280[arg0->unk_850];
                frame = &frames[arg0->unk_84E];
                arg0->unk_854 += frame->position.x;
                arg0->unk_858 += frame->position.y;
                arg0->unk_85C += frame->position.z;
                arg0->unk_860 += frame->rotation.x;
                arg0->unk_864 += frame->rotation.y;
                arg0->unk_868 += frame->rotation.z;
            } else {
                arg0->unk_854 -= arg0->unk_854 * 0.08f;
                arg0->unk_858 -= arg0->unk_858 * 0.08f;
                arg0->unk_85C -= arg0->unk_85C * 0.08f;
                arg0->unk_860 -= arg0->unk_860 * 0.08f;
                arg0->unk_864 -= arg0->unk_864 * 0.08f;
                roll = arg0->unk_868;
                arg0->unk_868 = roll - roll * 0.08f;
            }
            func_1512D2F8((Game159940Object *)arg0);
        } else {
            arg0->unk_854 -= arg0->unk_854 * 0.08f;
            arg0->unk_858 -= arg0->unk_858 * 0.08f;
            arg0->unk_85C -= arg0->unk_85C * 0.08f;
            arg0->unk_860 -= arg0->unk_860 * 0.08f;
            arg0->unk_864 -= arg0->unk_864 * 0.08f;
            roll = arg0->unk_868;
            arg0->unk_868 = roll - roll * 0.08f;
        }
        arg0->unk_5EC += arg0->unk_854 * scale;
        func_150A7DF0(matrix, -arg0->unk_858 * scale, arg0->unk_85C * scale, arg0->unk_854 * scale);
        func_151F00E0(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6), matrix,
                      D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6));
        if (arg0->target != NULL) {
            yaw = func_15048FC8(&arg0->target->unk_130.x) - 180.0f;
            dist = sqrtf(arg0->target->unk_130.x * arg0->target->unk_130.x +
                       arg0->target->unk_130.z * arg0->target->unk_130.z);
            pitch = -func_150484A0(arg0->target->unk_130.y, dist) * 57.295776f;
            func_150A8050(rotation, pitch - arg0->unk_858 * scale, yaw - arg0->unk_85C * scale, 0.0f);
            func_151F0140(rotation, 0.0f, 0.0f, 1.0f, &outX, &outY, &outZ);
            arg0->target->unk_130.x = outX;
            arg0->target->unk_130.y = outY;
            arg0->target->unk_130.z = outZ;
        }
        if (arg0->target->unk_197 != 0) {
            func_150A7DF0(matrix, D_800DCDE0[arg0->matrixIndex].position.x, D_800DCDE0[arg0->matrixIndex].position.y,
                          D_800DCDE0[arg0->matrixIndex].position.z);
            func_150A7D00(offsetMatrix, D_800DCDE0[arg0->matrixIndex].rotation.x, D_800DCDE0[arg0->matrixIndex].rotation.y,
                          D_800DCDE0[arg0->matrixIndex].rotation.z);
            func_151F00E0(matrix, offsetMatrix, matrix);
            func_151F00E0(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6), matrix,
                          D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6));
            return;
        }
        mode = arg0->mode;
        if (((mode & 0x80) || arg0->owner->unk_102 != 0) && arg0->variant != 0) {
            value = arg0->owner->unk_C4 * 0.25f;
        } else if ((arg0->flags & 0x80) && mode != 0x40) {
            value = arg0->owner->unk_C4 * 0.5f;
        } else {
            value = 0.0f;
        }
        if (!(mode & 0x40000)) {
            if ((arg0->flags & 0x80) || arg0->owner->unk_102 != 0) {
                minRate = 2.0f;
                maxRate = 4.0f;
            } else {
                minRate = 4.0f;
                maxRate = 8.0f;
            }
            func_150495B0(&arg0->unk_5EC, value, &arg0->unk_264, minRate, maxRate, arg0->rate);
        }
        func_1512D368((s32)arg0);
        mode = arg0->mode;
        if (mode != 0x8000) {
            if (mode == 1) {
                arg0->unk_388 -= arg0->unk_5D0;
                arg0->unk_398 = arg0->unk_388 * 0.017453292f;
            }
            func_150A7DF0(matrix,
                          D_800DCDE0[arg0->matrixIndex].position.x + (arg0->unk_5D0 + arg0->unk_3A8 + arg0->unk_38C),
                          D_800DCDE0[arg0->matrixIndex].position.y + arg0->unk_5E8,
                          (arg0->unk_5EC + D_800DC2C0[arg0->matrixIndex].height * 0.5f) + D_800DCDE0[arg0->matrixIndex].position.z);
            if (arg0->mode == 0x40000) {
                func_150A7DF0(matrix, 0.0f, 0.0f, arg0->unk_5EC);
            }
        }
        func_151F00E0(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6), matrix,
                      D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6));
        func_1512D070(arg0);
        if (!(arg0->mode & 0x40000)) {
            func_150A7D00(offsetMatrix,
                          D_800DC2C0[arg0->matrixIndex].offset.x + D_800DCDE0[arg0->matrixIndex].rotation.x,
                          D_800DC2C0[arg0->matrixIndex].offset.y + D_800DCDE0[arg0->matrixIndex].rotation.y,
                          D_800DC2C0[arg0->matrixIndex].offset.z + D_800DCDE0[arg0->matrixIndex].rotation.z);
            func_151F00E0(D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6), offsetMatrix,
                          D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6));
        }
    }
}

void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_150A7BC0(void *);
void func_150A7790(void *, s32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
void func_151F00E0(void *, void *, void *);
extern f32 D_800A36C0;
extern f32 D_800A36C4;
extern f32 D_800A36C8;
extern f32 D_800A36CC;
extern f32 D_800A36D0;
extern f32 D_800A36D4;
extern f32 D_800A36D8;
extern u8 D_800BE9C0;
extern u8 *D_800DC2A0[];

void func_1512D070(Game159940Motion *arg0) {
    u32 fixedMatrix[16];
    f32 matrix[16];
    f32 amplitude;
    void *destination;

    if (arg0->mode & 0x80000) {
        amplitude = D_800A36C0;
    } else if (arg0->variant != 0) {
        amplitude = D_800A36C4;
    } else {
        amplitude = D_800A36C8;
    }
    if ((arg0->mode & 0x80000) || (arg0->flags & 1) ||
        (arg0->mode != 0x40000 && (arg0->flags & 8))) {
        arg0->angle += D_800A36CC * (f32)D_800BE9E4;
        if (D_800A36D0 < arg0->angle) {
            arg0->angle -= D_800A36D4;
        }
    } else {
        amplitude = 0.0f;
    }
    if (arg0->direct != 0 || (arg0->flags & 4)) {
        arg0->amplitude = amplitude;
    } else {
        func_150495B0(&arg0->amplitude, amplitude, &arg0->velocity,
                      0.2f, D_800A36D8, arg0->rate);
    }
    func_150A7BC0(matrix);
    matrix[0] = 2.0f * (func_150AD78C(arg0->angle) * arg0->amplitude) +
                (arg0->amplitude + arg0->amplitude) + 1.0f;
    matrix[5] = func_150AD780(arg0->angle) * arg0->amplitude +
                arg0->amplitude + 1.0f;
    func_150A7790(matrix, (s32)fixedMatrix);
    destination = D_800DC2A0[D_800BE9C0] + (arg0->matrixIndex << 6);
    func_151F00E0(destination, fixedMatrix, destination);
}
Game159940Resource *func_1502B5C8(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_1512D238(void) {
    u32 size;
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800DC280[i] = func_1502B5C8(&size, 2, 0x1B, i);
        D_800DC290[i] = size / 24;
    }
}
void func_1512D2E4(Game159940Object *arg0, s32 arg1) {
    arg0->field_850 = arg1;
    arg0->field_84D = 1;
}
void func_1512D2F8(Game159940Object *arg0) {
    u8 state;
    u8 value;

    state = arg0->field_84D;
    switch (state) {
    case 1:
        arg0->field_84E = 0;
        arg0->field_84D = 2;
        return;
    case 2:
        value = arg0->field_84E + D_800BE9E4;
        arg0->field_84E = value;
        if ((value & 0xFF) >= (s32)D_800DC290[arg0->field_850]) {
            arg0->field_84D = 0;
        }
        return;
    }
}
void func_1512D368(s32 arg0) {

}
