#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_142560.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_151150B0(s32 arg0) {

}
extern s32 D_800BE9E4;

typedef struct Game142560Rotation {
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    u8 pad0C[0x30];
    s32 packedSpeed;
    u8 pad40[0x20];
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
} Game142560Rotation;

void func_151150BC(Game142560Rotation *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->deltaZ = ((arg0->packedSpeed >> 16) * D_800BE9E4) * 0.00390625f;
    arg0->angleZ = arg0->angleZ + arg0->deltaZ;
    angle = arg0->angleZ;
    if (angle < 0.0f) {
        arg0->angleZ = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleZ = angle - full_turn;
    }
}

void func_1511515C(Game142560Rotation *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->deltaY = ((arg0->packedSpeed >> 16) * D_800BE9E4) * 0.00390625f;
    arg0->angleY = arg0->angleY + arg0->deltaY;
    angle = arg0->angleY;
    if (angle < 0.0f) {
        arg0->angleY = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleY = angle - full_turn;
    }
}

void func_151151FC(Game142560Rotation *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->deltaX = ((arg0->packedSpeed >> 16) * D_800BE9E4) * 0.00390625f;
    arg0->angleX = arg0->angleX + arg0->deltaX;
    angle = arg0->angleX;
    if (angle < 0.0f) {
        arg0->angleX = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleX = angle - full_turn;
    }
}

void func_1511529C(s32 arg0) {

}
extern f32 D_800A2F8C;

typedef struct Game142560Actor {
    u8 pad00[0x12];
    s16 unk12;
    u8 pad14[0x28];
    s32 unk3C;
    u8 pad40[0xF];
    u8 unk4F;
    u8 pad50[0x2C];
    s32 unk7C;
} Game142560Actor;

void func_151152A8(Game142560Actor *arg0) {
    if (arg0->unk7C == 0) {
        arg0->unk7C = arg0->unk12;
    }
    if (arg0->unk4F & 4) {
        if (arg0->unk7C - arg0->unk12 < (s16)arg0->unk3C) {
            arg0->unk12 -= (s16)(arg0->unk3C >> 16) * D_800BE9E4;
        }
    } else {
        arg0->unk12 += (arg0->unk7C - arg0->unk12) * D_800A2F8C * D_800BE9E4;
    }
}
f32 func_15047D60(f32);
typedef struct Game142560Player {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Game142560Player;

extern Game142560Player D_800CC2D0;

typedef struct Game142560Motion {
    f32 angle_x;
    u8 pad04[4];
    f32 angle_z;
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0x26];
    s32 packed;
    u8 pad40[0xF];
    u8 flags;
    u8 pad50[0x2C];
    s32 saved_y;
    s32 timer;
    s32 returning;
} Game142560Motion;

void func_15115368(Game142560Motion *actor) {
    s32 start;
    s32 delay;
    f32 elapsed;
    // RULE-EXCEPTION: constant-only local twice, the reference multiplies by a materialised 2.0f (lui at,0x4000 at 0x15115438, mul.s at 0x1511544C); the 2.0f literal folds to add.s and scores 1008
    f32 twice = 2.0f;

    start = actor->packed >> 24;
    delay = (s8)(actor->packed >> 8);
    if (actor->flags & 4) {
        actor->timer += D_800BE9E4;
    }
    if (actor->timer <= start) {
        if (!(actor->flags & 4) && actor->timer != 0) {
            actor->timer = start;
        }
    } else if (actor->timer <= start + delay) {
        if (!(actor->flags & 4)) {
            actor->timer = start + delay;
        }
    } else {
        if (!(actor->flags & 4)) {
            actor->timer += D_800BE9E4;
        }
        elapsed = actor->timer - start - delay;
        if (actor->returning == 0) {
            f32 sine;

            sine = func_15047D60(elapsed * 0.628f * twice);
            actor->angle_x = -3.0f * sine;
            // RULE-EXCEPTION: reused local sine, the reference spills the shared phase to 0x1C($sp) (swc1 $fv1,0x1C($sp) at 0x15115454); separate sine_x/sine_z locals move it to 0x18 and score 8
            sine = func_15047D60(elapsed * 0.628f * 3.0f);
            actor->angle_z = twice * sine;
            if (elapsed > 10.0f) {
                if (actor->saved_y == 0) {
                    actor->saved_y = actor->y;
                }
                actor->y -= (s8)(actor->packed >> 16) * D_800BE9E4;
                if ((actor->packed & 0xFF) * 16 < actor->saved_y - actor->y) {
                    actor->flags &= 0xFF9E;
                    actor->flags |= 0x20;
                    actor->returning = 1;
                }
            }
        } else {
            f32 dist;

            {
                f32 dx;
                f32 dz;

                dx = D_800CC2D0.x - actor->x;
                dz = D_800CC2D0.z - actor->z;
                // RULE-EXCEPTION: in-place square, the reference squares into the difference registers (mul.s $fv0,$fv0,$fv0 at 0x15115560); dist = dx * dx + dz * dz scores 230
                dx *= dx;
                dz *= dz;
                dist = dx + dz;
            }
            if (250000.0f < dist) {
                actor->flags &= 0xFF9E;
                actor->flags |= 1;
                actor->y = actor->saved_y;
                actor->saved_y = 0;
                actor->returning = 0;
                actor->timer = 0;
            }
        }
    }
}
