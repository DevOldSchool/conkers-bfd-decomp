#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A20A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_debris_family.md
 */

typedef struct Game17725CEntry {
    u8 *model;
    u8 pad[0x10];
} Game17725CEntry;
extern Game17725CEntry D_800DDE88[];
typedef struct Game174BF0Actor {
    u8 kind;
    u8 pad1[0xF];
    s32 matrices[2][16];
    u8 group, phase;
    s16 flags;
    u8 *model;
    f32 x, y, z;
    s16 timer, enabled;
    f32 pitch, yaw, roll, velocity, yawStep, fieldBC, scale;
    u8 padC4[4];
    f32 baseHeight;
    u8 padCC[4];
    s16 homeX, homeY, homeZ, range, minRange, heightRange, turnTimer, climbTimer;
    f32 targetYaw, targetHeight;
    u32 surfaceFlags;
    u8 brightness;
    u8 modelIndex;
    u16 sound;
    u8 opacity;
    u8 fieldF1;
} Game174BF0Actor;
u16 func_10010E78(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1510F8D8(s32, s32, s32, s32 *);
extern s32 D_800DBE3C, D_800DBE5C;
extern u8 *D_800DBFF0;
extern u8 D_800A7170[];

void func_15174BF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, s32 arg8) {
    f32 height;
    s32 baseAngle;
    s32 pitch;
    s32 x, z;
    s32 angle;
    s32 modelIndex;
    s32 index;
    s32 range;
    u32 flags;
    f32 delta[3];
    Game174BF0Actor *actor;
    s32 surface;

    height = (f32)arg3;
    delta[0] = (f32)arg2 - *(f32 *)(D_800DBFF0 + 0x2f8 + arg5 * 0x9A0);
    delta[1] = height - *(f32 *)(D_800DBFF0 + 0x2fc + arg5 * 0x9A0);
    delta[2] = (f32)arg4 - *(f32 *)(D_800DBFF0 + 0x300 + arg5 * 0x9A0);
    baseAngle = (s32)func_15048FC8(delta);
    index = 0;
    if (arg0 > 0) {
        do {
            actor = func_15167A68(0xA, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            x = (s32)(func_150ADA20() & 0x7F) + arg2 - 0x3F;
            z = (s32)(func_150ADA20() & 0x7F) + arg4 - 0x3F;
            actor->group = arg1;
            actor->flags = 3;
            actor->y = height;
            actor->x = (f32)x;
            actor->z = (f32)z;
            actor->timer = func_150ADA20() % 15U + 0xA;
            actor->enabled = 1;
            angle = (s32)(func_150ADA20() & 0x1F) + baseAngle - 0xF;
            if (angle < 0) angle += 0x168;
            else if (angle >= 0x168) angle -= 0x168;
            pitch = (s32)(func_150ADA20() & 0x1F) - 0xF;
            actor->roll = 0.0f;
            actor->velocity = -1.0f;
            actor->pitch = (f32)pitch;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(func_150ADA20() & 0xFF) - 0x80) * 0.01f;
            actor->fieldBC = 0.0f;
            actor->scale = (f32)(s32)(func_150ADA20() & 0xFFFF) * 0.000030517578125f * arg7 + arg6;
            modelIndex = func_150ADA20() & 1;
            actor->model = D_800DDE88[modelIndex].model;
            actor->modelIndex = modelIndex;
            if (index == 0) actor->sound = func_10010E78(0, 0xA2, 0x7D00, 0, 0, 0, x, arg3, z, 0x3E8, 0xFA0);
            else actor->sound = 0;
            actor->surfaceFlags = 0;
            if (arg8 & 1) {
                actor->flags |= 0x80;
                actor->baseHeight = (f32)func_1510F8D8(x, arg3, z, &surface);
                if (surface != 0) {
                    range = (surface - D_800DBE3C) / 12;
                    flags = ((u32 *)D_800DBE5C)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = D_800A7170[(flags >> 5) & 3];
            } else actor->brightness = 0;
            actor->opacity = 0;
            actor->fieldF1 = 0;
            index++;
        } while (index != arg0);
    }
}
typedef struct Game174FA4Surface {
    s32 height;
    u8 pad04[0xC];
} Game174FA4Surface;

s32 func_150A3A70(s32, s32);
void func_1510F800(s32);
extern Game174FA4Surface D_800D3300[];
extern s32 D_800DDF14;

void func_15174FA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   f32 arg8, f32 arg9) {
    f32 height;
    s32 initialX;
    s32 initialHeight;
    s32 x;
    s32 z;
    s32 radius;
    s32 minimum;
    s32 count;
    s32 i;
    s32 index;
    Game174BF0Actor *actor;

    initialX = arg2;
    initialHeight = arg3;
    if (arg7 == 0) func_1510F800(0);
    index = 0;
    if (arg0 > 0) {
        do {
            actor = func_15167A68(0x13, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            radius = arg5 >> 1;
            height = (f32)initialHeight;
            x = (func_150ADA20() % (u32)arg5) + initialX - radius;
            z = (func_150ADA20() % (u32)arg5) + arg4 - radius;
            actor->group = arg1;
            actor->x = (f32)x;
            actor->y = height;
            actor->z = (f32)z;
            actor->timer = func_150ADA20() % 3U + 4;
            actor->enabled = 0;
            actor->pitch = (f32)((s32)(func_150ADA20() & 0x1F) - 0xF);
            actor->yaw = (f32)(func_150ADA20() % 360U);
            actor->roll = (f32)((s32)(func_150ADA20() & 0x1F) - 0xF);
            actor->velocity = 0.0f;
            actor->fieldBC = 0.0f;
            actor->yawStep = 3.0f;
            actor->scale = (f32)(s32)(func_150ADA20() & 0xFFFF) * 0.000030517578125f * arg9 + arg8;
            actor->model = (u8 *)D_800DDF14;
            actor->modelIndex = 7;
            count = func_150A3A70(x, z);
            if (count == 0) {
                func_1516979C(actor);
            } else {
                minimum = D_800D3300[0].height;
                for (i = 1; i < count; i++) {
                    if (D_800D3300[i].height < minimum) {
                        minimum = D_800D3300[i].height;
                    }
                }
                minimum >>= 8;
                actor->baseHeight = (f32)minimum;
                if (arg7 == 0) {
                    actor->phase = 0;
                    actor->y = (f32)(minimum + 10);
                    actor->flags = 1;
                } else {
                    actor->phase = 2;
                    actor->flags = 4;
                    *(f32 *)((u8 *)actor + 0xE4) = (f32)((s32)(func_150ADA20() & 0x7F) + minimum + 300);
                    actor->y = (f32)((s32)(func_150ADA20() & 0x7F) + minimum + 300);
                }
                *(f32 *)((u8 *)actor + 0xCC) = 0;
                *(s16 *)((u8 *)actor + 0xD0) = initialX;
                *(s16 *)((u8 *)actor + 0xD4) = arg4;
                *(s16 *)((u8 *)actor + 0xD6) = radius;
                *(f32 *)((u8 *)actor + 0xE0) = 0;
                *(s16 *)((u8 *)actor + 0xDC) = 0;
                actor->surfaceFlags = 0;
                actor->brightness = 0;
                actor->opacity = 0;
                actor->fieldF1 = 0;
            }
            index++;
        } while (index != arg0);
    }
}
extern f32 D_800A7178;
void func_15175390(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10, u32 arg11, s32 arg12, s32 arg13, s32 arg14,
                   f32 arg15, f32 arg16, s32 arg17) {
    s32 x;
    s32 y;
    s32 z;
    s32 index;
    Game174BF0Actor *actor;
    s32 angle;
    s32 baseAngle;
    s32 range;
    u32 flags;
    f32 delta[3];
    u32 slot;
    s32 surface;

    if (!(arg9 & 0x40) || arg7 > 0) {
        if (arg9 & 0x10000) {
            delta[0] = (f32)arg2 - *(f32 *)((u8 *)D_800DBFF0 + arg6 * 0x9A0 + 0x2F8);
            delta[1] = (f32)arg3 - *(f32 *)((u8 *)D_800DBFF0 + arg6 * 0x9A0 + 0x2FC);
            delta[2] = (f32)arg4 - *(f32 *)((u8 *)D_800DBFF0 + arg6 * 0x9A0 + 0x300);
            baseAngle = (s32)func_15048FC8(delta);
        }
        for (index = 0; index < arg0; index++) {
            if (arg11 != 0) {
                slot = func_150ADA20() % arg11;
            } else {
                slot = 0;
            }
            actor = func_15167A68(arg10 + slot, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            range = arg5 - arg8;
            x = (s32)func_150ADA20() % range;
            y = arg3;
            x = (x < 0) ? x - arg8 : x + arg8;
            x += arg2;
            z = (s32)func_150ADA20() % range;
            z = (z < 0) ? z - arg8 : z + arg8;
            z += arg4;
            if (arg14 == 0 || (arg17 & 1)) {
                actor->baseHeight = (f32)func_1510F8D8(x, arg3, z, &surface);
            }
            if (arg14 == 0) {
                y = (s32)actor->baseHeight;
            } else if (arg7 != 0) {
                y += func_150ADA20() % (u32)arg7;
            }
            actor->group = arg1;
            actor->flags = arg9;
            actor->phase = arg14;
            actor->x = (f32)x;
            actor->y = (f32)y;
            actor->z = (f32)z;
            actor->timer = func_150ADA20() % 15U + 0xA;
            actor->enabled = 0;
            if (arg9 & 0x10000) {
                angle = (s32)(func_150ADA20() & 0x1F) + baseAngle - 0xF;
                if (angle < 0) angle += 0x168;
                else if (angle >= 0x168) angle -= 0x168;
            } else {
                angle = func_150ADA20() % 360U;
            }
            if (arg9 & 0x20000) {
                actor->pitch = (f32)((s32)(func_150ADA20() & 0x1F) - 0xF);
                actor->velocity = -1.0f;
            } else {
                actor->pitch = 0.0f;
                actor->velocity = 0.0f;
            }
            actor->roll = 0.0f;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(func_150ADA20() & 0xFF) - 0x80) * D_800A7178;
            actor->fieldBC = 0.0f;
            actor->scale = (f32)(s32)(func_150ADA20() & 0xFFFF) * 0.000030517578125f * arg16 + arg15;
            if (arg13 != -1) {
                if (arg13 != 0) slot = func_150ADA20() & arg13;
                else slot = 0;
            }
            slot += arg12;
            actor->model = D_800DDE88[slot].model;
            actor->modelIndex = slot;
            *(s16 *)((u8 *)actor + 0xD0) = arg2;
            *(s16 *)((u8 *)actor + 0xD2) = arg3;
            *(s16 *)((u8 *)actor + 0xD4) = arg4;
            *(s16 *)((u8 *)actor + 0xD6) = arg5;
            *(s16 *)((u8 *)actor + 0xD8) = arg8;
            *(s16 *)((u8 *)actor + 0xDA) = arg7;
            *(s16 *)((u8 *)actor + 0xDC) = 0;
            *(s16 *)((u8 *)actor + 0xDE) = 0;
            actor->surfaceFlags = 0;
            *(f32 *)((u8 *)actor + 0xE0) = 0;
            if (index == 0) {
                if (arg10 == 0xA) {
                    actor->sound = func_10010E78(0, 0xA2, 0x7D00, 0, 0, 0, x, y, z, 0x3E8, 0xFA0);
                }
            } else {
                actor->sound = 0;
            }
            if (arg17 & 1) {
                actor->flags |= 0x80;
                if (surface != 0) {
                    range = (surface - D_800DBE3C) / 12;
                    flags = ((u32 *)D_800DBE5C)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = D_800A7170[(flags >> 5) & 3];
            } else {
                actor->brightness = 0;
            }
            actor->opacity = 0;
            actor->fieldF1 = 0;
        }
    }
}
typedef struct Game17725CState {
    u8 maxSpeed, minSpeed, turnTime, turnDelay;
    f32 rollLimit, pitchLimit;
    u8 pad0C[4];
    f32 yawStepLimit;
    u8 pad14[4];
    f32 scale;
    f32 increment;
    f32 flapLimit;
    f32 angle;
    f32 magnitude;
    u8 pad2C[4];
    f32 firstRadius;
    f32 secondRadius;
} Game17725CState;
typedef struct Game175958Models {
    s32 enabled;
    u8 *upModel;
    u8 *downModel;
    u8 pad0C[8];
} Game175958Models;

s32 func_1000F3D0(u16);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_150484A0(f32, f32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
s32 func_150AD960(s32, s32, s32, s32);
s32 func_1510AEE0(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern Game17725CState D_8008D0B0[];
extern u8 D_800DDE80[], D_800DDF5C[], D_800DDF60[];
extern s8 D_800DDF68[];
extern s32 D_800BE9E4, D_800DDF78[];
extern s32 D_800BE9F0, D_800C35B0, D_800D2138;
extern u8 D_800C35E8, D_800C35EA;
extern f32 D_800D35E0, D_800D35E4, D_800D9B1C, D_800D9B20;
extern u8 D_800D9C10[], D_800D9C50[];

void func_15175958(Game174BF0Actor *actor) {
    s32 speed;
    f32 dir[3];
    f32 angles[3];
    f32 sine;
    f32 sinYaw;
    f32 cosPitch;
    f32 cosine;
    s32 range;
    f32 limit;
    u32 flags;
    f32 cosYaw;
    u32 model;
    f32 step;
    f32 delta[3];
    s32 surface;
    Game17725CState *state;
    Game175958Models *models;
    s32 alpha;
    f32 dx;
    f32 dz;
    u16 sound;

    if (*(s32 *)(D_800DDE80 + actor->modelIndex * 0x14) == 0 || D_800DDF78[actor->modelIndex] == 0) {
        func_1516972C(actor);
        return;
    }
    alpha = actor->opacity;
    model = actor->modelIndex;
    if ((model == 8 || model == 9) && D_800BE9F0 == 6 && D_800C35EA != 0 && D_800C35E8 == 0xF) {
        actor->flags &= ~8;
        if (D_800C35EA == 0 || D_800C35E8 != 0xF) {
            func_1516972C(actor);
            return;
        }
        if (D_800C35B0 >= 0x3C && !(actor->flags & 0x200)) {
            actor->flags = (actor->flags & ~0x4C) | 0x200;
            dx = actor->x - -3478.0f;
            dz = actor->z - 3858.0f;
            actor->velocity = 1.5707964f - func_150484A0(dx, dz);
            actor->yawStep = 0.0115f;
            actor->fieldBC = sqrtf(dx * dx + dz * dz);
        }
    }
    if (actor->fieldF1 == 0) {
        if ((actor->flags & 8) && D_800DDF5C[actor->group] == 0) {
            actor->fieldF1 = 1;
        } else if (alpha != 0xFF) {
            alpha += D_800BE9E4 * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            actor->opacity = alpha;
        }
    } else {
        if (alpha == 0) {
            func_1516972C(actor);
            return;
        }
        alpha -= D_800BE9E4 * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        actor->opacity = alpha;
    }
    models = (Game175958Models *)(D_800DDE80 + actor->modelIndex * 0x14);
    state = &D_8008D0B0[actor->modelIndex];
    D_800DDF68[actor->modelIndex] = 1;
    sound = actor->sound;
    if (sound != 0) {
        if (func_1000F3D0(sound) != 0) {
            func_1000F91C(actor->sound, 0x7D00, 0, 0, 0, actor->x, actor->y, actor->z, 1000, 4000);
        } else {
            actor->sound = 0;
        }
    }
    if (actor->flags & 4) {
        s32 flee;
        s32 dist;
        s32 angle;

        dist = func_150AD960(actor->x, actor->z, actor->homeX, actor->homeZ);
        if ((actor->flags & 0x10) && dist < actor->minRange) {
            flee = 1;
        } else {
            flee = 0;
        }
        if (actor->range < dist || flee) {
            delta[0] = actor->homeX - actor->x;
            delta[2] = actor->z - actor->homeZ;
            angle = func_150490A8(delta);
            if (flee) {
                angle += 0x80;
            }
            if (angle >= 0x100) {
                angle -= 0x100;
            }
            actor->targetYaw = angle * 1.40625f;
            actor->turnTimer = state->turnDelay;
            actor->phase = 3;
        }
        if (actor->phase == 3) {
            step = D_800BE9E4 * 0.5f;
            if (actor->targetYaw < actor->yaw) {
                step = -step;
            }
            if (fabsf(actor->targetYaw - actor->yaw) >= 180.0f) {
                step = -step;
            }
            if ((step > 0.0f && actor->yawStep < 0.0f) || (step < 0.0f && actor->yawStep > 0.0f)) {
                actor->phase = 2;
            } else {
                actor->yawStep += step;
            }
        }
        if (actor->phase == 2) {
            if (actor->yawStep != 0.0f) {
                if (actor->yawStep > 0.0f) {
                    actor->yawStep -= D_800BE9E4 * 0.5f;
                    if (actor->yawStep < 0.0f) {
                        actor->yawStep = 0.0f;
                    }
                } else {
                    actor->yawStep += D_800BE9E4 * 0.5f;
                    if (actor->yawStep > 0.0f) {
                        actor->yawStep = 0.0f;
                    }
                }
            }
            actor->turnTimer -= D_800BE9E4;
            if (actor->turnTimer <= 0) {
                actor->targetYaw = func_150ADA20() % 360U;
                actor->turnTimer = state->turnTime;
                actor->phase = 3;
            }
        }
        if (state->yawStepLimit < fabsf(actor->yawStep)) {
            if (actor->yawStep > 0.0f) {
                actor->yawStep = state->yawStepLimit;
            } else {
                actor->yawStep = -state->yawStepLimit;
            }
        }
    }
    if (actor->flags & 0x80) {
        actor->baseHeight = func_1510F8D8(actor->x, actor->y, actor->z, &surface);
        if (surface != 0) {
            range = (surface - D_800DBE3C) / 12;
            flags = ((u32 *)D_800DBE5C)[range];
        } else {
            flags = 0;
        }
        actor->surfaceFlags = flags;
    }
    if (actor->flags & 0x40) {
        if (actor->climbTimer >= 0) {
            actor->climbTimer -= D_800BE9E4;
            if (actor->climbTimer <= 0) {
                actor->climbTimer = -1;
                actor->targetHeight = (f32)(func_150ADA20() % (u32)actor->heightRange) + actor->homeY;
                if (actor->y < actor->targetHeight) {
                    actor->velocity = -1.0f;
                } else {
                    actor->velocity = 1.0f;
                }
            } else if (actor->pitch > 0.0f) {
                actor->velocity = -1.0f;
            } else if (actor->pitch < 0.0f) {
                actor->velocity = 1.0f;
            }
        } else if ((actor->velocity > 0.0f && actor->y < actor->targetHeight) ||
                   (actor->velocity < 0.0f && actor->targetHeight < actor->y)) {
            actor->climbTimer = 0x78;
            actor->velocity = -actor->velocity;
        }
    }
    if (!(actor->flags & 0x200)) {
        actor->pitch += actor->velocity;
        actor->pitch = (actor->pitch < -state->pitchLimit) ? -state->pitchLimit : (state->pitchLimit < actor->pitch) ? state->pitchLimit : actor->pitch;
        if (0.2f < fabsf(actor->yawStep)) {
            actor->yaw += actor->yawStep;
            if (actor->yaw < 0.0f) {
                actor->yaw += 360.0f;
            } else if (actor->yaw >= 360.0f) {
                actor->yaw -= 360.0f;
            }
            if (!(actor->flags & 0x20)) {
                actor->fieldBC = -actor->yawStep;
                actor->roll += actor->fieldBC;
                actor->roll = (actor->roll < -state->rollLimit) ? -state->rollLimit : (state->rollLimit < actor->roll) ? state->rollLimit : actor->roll;
            }
        } else {
            // RULE-EXCEPTION: int zeros, both roll tests use the mtc1 $zero,$f14 at 0x151761C0; 0.0f in both scores 1955
            if (actor->roll > 0) {
                actor->fieldBC = -1.0f;
            } else if (actor->roll < 0) {
                actor->fieldBC = 1.0f;
            }
            actor->roll += actor->fieldBC;
            if (fabsf(actor->roll) < 0.2f) {
                // RULE-EXCEPTION: int zero, the reference stores that $f14 zero (swc1 $f14 at 0x15176374); 0.0f scores 2460
                actor->roll = 0;
            }
        }
        actor->timer += actor->enabled;
        actor->timer = (actor->timer < state->minSpeed) ? state->minSpeed : (state->maxSpeed < actor->timer) ? state->maxSpeed : actor->timer;
    }
    if (!(actor->flags & 1)) {
        // RULE-EXCEPTION: int zero, the reference tests pitch against the mtc1 $zero,$f14 at 0x151761C0 shared with the roll tests; 0.0f here scores 1015
        if (actor->pitch >= 0) {
            // RULE-EXCEPTION: frame, limit fills its reference home at sp+0x94; reading state->flapLimit directly moves the alpha/dx/dz homes (sw v1,104(sp) at 0x15175A88) and scores 412, an unused declaration also 412
            limit = state->flapLimit;
            if (actor->model == models->upModel && state->scale < limit && -limit < state->scale) {
                actor->model = models->downModel;
            }
        } else {
            limit = state->flapLimit;
            if (actor->model == models->downModel && state->scale < limit && -limit < state->scale) {
                actor->model = models->upModel;
            }
        }
    } else {
        // RULE-EXCEPTION: empty else, the reference ends the flap block with a branch-to-next at 0x15176490 (andi v1,v0,0x200 in both predecessors); without it 3590
    }
    if (actor->flags & 0x200) {
        f32 frames;

        frames = D_800BE9E4;
        actor->velocity += actor->yawStep * frames;
        actor->yawStep += 0.00519f;
        if (0.14999999f < actor->yawStep) {
            actor->yawStep = 0.14999999f;
        }
        actor->fieldBC -= 3.2f * frames;
        if (actor->fieldBC < 60.0f) {
            actor->fieldBC = 60.0f;
        }
        sine = func_150AD78C(actor->velocity);
        cosine = func_150AD780(actor->velocity);
        actor->x = actor->fieldBC * cosine + -3478.0f;
        actor->z = actor->fieldBC * sine + 3858.0f;
        actor->y -= 100.0f / ((actor->fieldBC - 60.0f) + 4.0f);
        if (actor->y < -3100.0f || D_800C35EA == 0 || D_800C35E8 != 0xF) {
            func_1516972C(actor);
            return;
        }
    } else {
        angles[0] = actor->pitch * 0.017453292f;
        angles[1] = actor->yaw * 0.017453292f;
        angles[2] = actor->roll * 0.017453292f;
        sine = func_150AD78C(angles[0]);
        sinYaw = func_150AD78C(angles[1]);
        cosPitch = func_150AD780(angles[0]);
        cosYaw = func_150AD780(angles[1]);
        dir[0] = cosPitch * sinYaw;
        dir[1] = -sine;
        dir[2] = cosPitch * cosYaw;
        speed = actor->timer * D_800BE9E4;
        actor->x += dir[0] * speed;
        actor->y += dir[1] * speed;
        actor->z += dir[2] * speed;
    }
    if (actor->kind == 0x13 && D_800DDF60[actor->group] == 0) {
        func_10010F88(0x10, 0x7FFF, (s16)(func_150ADA20() & 0x7F), 0, 0, actor->x, actor->y, actor->z, 500, 4000);
        D_800DDF60[actor->group] = (func_150ADA20() & 0x3F) + 0x1E;
    }
    if ((actor->flags & 2) &&
        func_1510AEE0((f32 *)D_800D9C10, actor->x, actor->y, actor->z, D_800D9B20, D_800D9B1C, D_800D35E0, D_800D35E4, NULL, NULL) != 0 &&
        (D_800D2138 != 1 ||
         func_1510AEE0((f32 *)D_800D9C50, actor->x, actor->y, actor->z, D_800D9B20, D_800D9B1C, D_800D35E0, D_800D35E4, NULL, NULL) != 0)) {
        func_1516972C(actor);
    }
}

typedef struct {
    u8 pad0[0x90];
    u8 group, phase;
    s16 flags;
    u8 pad94[4];
    f32 x, y, z;
    u8 padA4[4];
    f32 angle, yaw;
    u8 padB0[4];
    f32 velocity, yawStep;
    u8 padBC[0xC];
    f32 baseHeight, angleStep;
    u8 padD0[0x14];
    f32 targetHeight;
    u8 padE8[5];
    u8 model;
} Game17685CActor;
typedef struct {
    u8 pad0[0x14];
    f32 x, y, z;
} Game17685CPosition;
extern Game17685CPosition D_800CC2D0;
extern u8 D_800DDF5C[];
extern s8 D_800DDF68[];
s32 func_150AD960(s32, s32, s32, s32);

void func_1517685C(Game17685CActor *arg0) {
    if (D_800DDF5C[arg0->group] != 0) {
        D_800DDF68[arg0->model] = 1;
        switch (arg0->phase) {
        case 0: {
            s32 dist;

            dist = func_150AD960((s32)D_800CC2D0.x, (s32)D_800CC2D0.z, (s32)arg0->x, (s32)arg0->z);
            if (dist < 400) {
                arg0->phase = 1;
                arg0->velocity = -1 - (s32)(func_150ADA20() & 3);
                arg0->angle = -8.0f;
            } else {
                s32 chance;

                if (0.0f != arg0->angleStep) {
                    arg0->angle += arg0->angleStep;
                    if (arg0->angleStep < 0.0f) {
                        arg0->yaw += arg0->yawStep;
                    }
                    if (arg0->angle > 45.0f) {
                        arg0->angleStep = -5.0f;
                    // RULE-EXCEPTION: mixed zero spelling, the reference materialises a separate zero here (0x151769AC mtc1 $zero,$ft1); 0.0f reuses $fv1 and scores 455
                    } else if ((arg0->angleStep < 0) && (arg0->angle > 25.0f)) {
                        chance = func_150ADA20() & 0xFF;
                        if (chance < 51) {
                            arg0->angleStep = 5.0f;
                        }
                    }
                    if (arg0->angle <= 10.0f) {
                        arg0->angleStep = 0.0f;
                    }
                } else {
                    s32 rand;

                    rand = func_150ADA20() & 0xFF;
                    if (rand < 25) {
                        arg0->angleStep = 5.0f;
                        if (rand < 13) {
                            arg0->yawStep = (s32)(func_150ADA20() % 6U) - 3;
                        } else {
                            arg0->yawStep = 0.0f;
                        }
                    }
                }
            }
            break;
        }
        case 1:
            if (arg0->y >= 300.0f + arg0->baseHeight) {
                arg0->phase = 2;
                arg0->flags &= 0xFFFE;
                arg0->flags |= 4;
                arg0->targetHeight = (f32)(s32)(func_150ADA20() & 0x7F) + (300.0f + arg0->baseHeight);
            }
            func_15175958((Game174BF0Actor *)arg0);
            return;
        // RULE-EXCEPTION: redundant case labels, the reference tests 2 and 3 before the default branch (0x151768AC beq $v0,$at; 0x151768B4 beql $v0,$at); default alone scores 1275
        case 2:
        case 3:
        default:
            if (arg0->y < arg0->targetHeight) {
                arg0->velocity = -1.5f;
            // RULE-EXCEPTION: mixed zero spelling, the reference loads this zero after the join (0x15176B34 mtc1 $zero,$ft4); 0.0f moves it into both predecessors and scores 420
            } else if (arg0->angle < 0) {
                arg0->velocity = 1.5f;
            }
            func_15175958((Game174BF0Actor *)arg0);
            return;
        }
    } else {
        func_1516972C(arg0);
    }
}
typedef struct Game176B84Actor {
    u8 pad0[0x90];
    u8 group, phase;
    u8 pad92[2];
    u8 *model;
    f32 x, y, z;
    u8 padA4[0x24];
    f32 floor;
    u8 padCC[6];
    s16 delayBase;
    u8 padD4[6];
    s16 delayRange;
    u8 padDC[8];
    f32 delay;
    u8 padE8[5];
    u8 slot;
    u8 padEE[2];
    u8 alpha;
    u8 fading;
} Game176B84Actor;

extern u8 D_800DDE80[], D_800DDE84[];
extern s32 D_800BE9E4, D_800DDF78[];

void func_15176B84(Game176B84Actor *arg0) {
    s32 alpha;

    if (*(s32 *)(D_800DDE80 + arg0->slot * 0x14) == 0 || D_800DDF78[arg0->slot] == 0) {
        func_1516972C(arg0);
        return;
    }
    alpha = arg0->alpha;
    if (arg0->fading == 0) {
        if (D_800DDF5C[arg0->group] == 0) {
            arg0->fading = 1;
        } else if (alpha != 0xFF) {
            alpha += D_800BE9E4 * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            arg0->alpha = alpha;
        }
    } else {
        if (alpha == 0) {
            func_1516972C(arg0);
            return;
        }
        alpha -= D_800BE9E4 * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        arg0->alpha = alpha;
    }
    D_800DDF68[arg0->slot] = 1;
    switch (arg0->phase) {
    case 0:
        if (func_150AD960(D_800CC2D0.x, D_800CC2D0.z, arg0->x, arg0->z) < 0xC8) {
            arg0->phase = 2;
            arg0->delay = (f32)(func_150ADA20() % arg0->delayRange) + arg0->delayBase;
            arg0->model = D_800DDE88[arg0->slot].model;
        } else {
            arg0->model = *(u8 **)(D_800DDE84 + arg0->slot * 0x14);
        }
        break;
    case 4:
        if (arg0->y < arg0->floor) {
            func_1516972C(arg0);
            return;
        }
    default:
    case 2:
    case 3:
        func_15175958((Game174BF0Actor *)arg0);
        break;
    }
}
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void *func_15142FBC(void *, s32, s32, u8 *);
extern u8 D_800BE9C0, D_800DDE80[], D_800A7170[];
extern s32 D_800BE9E4, D_800DDF78[];
extern u32 D_800DDE8C[];

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
void *func_15176DF0(u32 *gdl, Game174BF0Actor *state, s16 arg2) {
    s32 model;
    f32 second[4][4];
    f32 first[4][4];
    s32 color[3];
    s32 brightness;
    s32 target;

    model = state->modelIndex;
    if (*(s32 *)(D_800DDE80 + model * 0x14) == 0 || D_800DDF78[model] == 0) {
        return gdl;
    }
    func_150A8050(first, 0.0f, state->yaw, 0.0f);
    func_150A8050(second, state->pitch, 0.0f, state->roll);
    func_150A7A48(second, first, first);
    first[3][0] = state->x;
    first[3][1] = state->y;
    first[3][2] = state->z;
    first[0][0] *= state->scale;
    first[0][1] *= state->scale;
    first[0][2] *= state->scale;
    first[1][0] *= state->scale;
    first[1][1] *= state->scale;
    first[1][2] *= state->scale;
    first[2][0] *= state->scale;
    first[2][1] *= state->scale;
    first[2][2] *= state->scale;
    func_150A7790(first, (s32)state->matrices[D_800BE9C0]);
    { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)state->matrices[D_800BE9C0]; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = (u32)state->model; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xE7000000; g[1] = 0; }
    brightness = state->brightness;
    target = D_800A7170[(state->surfaceFlags >> 5) & 3];
    if (brightness != target) {
        if (brightness < target) {
            brightness += D_800BE9E4 * 4;
            if (target < brightness) {
                brightness = target;
            }
        } else {
            brightness -= D_800BE9E4 * 4;
            if (brightness < 0) {
                brightness = 0;
            }
        }
        state->brightness = brightness;
    }
    color[0] = color[1] = color[2] = brightness;
    {
        u8 loaded;

        loaded = 0;
        gdl = func_15142FBC(gdl, 0x82CA0, 0x504A50, &loaded);
    }
    { u32 *g = gdl; gdl += 2; g[0] = 0xFB000000; g[1] = _SHIFTL(color[0], 24, 8) | _SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(state->opacity, 0, 8); }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = *(u32 *)((u8 *)D_800DDE8C + state->modelIndex * 0x14); }
    return gdl;
}
typedef struct Game1770C8Packet {
    f32 m[4][4];
} Game1770C8Packet;

void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
s32 func_1510AEE0(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
void *func_15176DF0(u32 *, Game174BF0Actor *, s16);
extern u8 D_800BE9C0;
extern f32 D_800D35E0, D_800D35E4;
extern f32 D_800D9B20;
extern u8 D_800D9C10[];
extern u8 D_800DDE80[];

void *func_151770C8(u32 *gdl, u8 *arg1, s16 arg2) {
    Game1770C8Packet packet;
    s32 culled;

    culled = func_1510AEE0((f32 *)(D_800D9C10 + (arg2 << 6)),
                      *(f32 *)(arg1 + 0x98), *(f32 *)(arg1 + 0x9C), *(f32 *)(arg1 + 0xA0),
                      D_800D9B20, 4000.0f, D_800D35E0, D_800D35E4, 0, 0);
    if (culled == 0) {
        switch (arg1[0x91]) {
        case 0:
            func_150A8050(&packet, *(f32 *)(arg1 + 0xA8), *(f32 *)(arg1 + 0xAC), *(f32 *)(arg1 + 0xB0));
            packet.m[3][0] = *(f32 *)(arg1 + 0x98);
            packet.m[3][1] = *(f32 *)(arg1 + 0x9C);
            packet.m[3][2] = *(f32 *)(arg1 + 0xA0);
            func_150A7790(&packet, (s32)((arg1 + 0x10) + (D_800BE9C0 << 6)));
            { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)((arg1 + 0x10) + (D_800BE9C0 << 6)); }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = *(u32 *)(D_800DDE80 + 0xCC); }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = *(u32 *)(D_800DDE80 + 0xD4); }
            break;
        case 1:
        case 2:
        case 3:
        default:
            gdl = func_15176DF0(gdl, (Game174BF0Actor *)arg1, arg2);
            break;
        }
    }
    return gdl;
}



f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern Game17725CState D_8008D0B0[];

void func_1517725C(u8 arg0) {
    s16 x;
    s16 y;
    f32 trig;
    Game17725CState *state;
    f32 radians;
    u8 *model;
    f32 cs;

    state = &D_8008D0B0[arg0];
    model = D_800DDE88[arg0].model;
    radians = state->angle * 0.017453292f;
    state->scale = func_150AD78C(radians) * state->magnitude;
    radians = state->scale * 0.017453292f;
    trig = func_150AD78C(radians);
    cs = func_150AD780(radians);
    x = state->firstRadius * cs;
    y = state->firstRadius * trig;
    *(s16 *)(model + 0xA0) = -x;
    *(s16 *)(model + 0xB0) = -x;
    *(s16 *)(model + 0x110) = x;
    *(s16 *)(model + 0x120) = x;
    *(s16 *)(model + 0x112) = y;
    *(s16 *)(model + 0x122) = y;
    *(s16 *)(model + 0xA2) = y;
    *(s16 *)(model + 0xB2) = y;
    radians = (state->angle - 30.0f) * 0.017453292f;
    state->scale = func_150AD78C(radians) * state->magnitude;
    radians = state->scale * 0.017453292f;
    trig = func_150AD78C(radians);
    cs = func_150AD780(radians);
    x = state->secondRadius * cs;
    y = state->secondRadius * trig;
    *(s16 *)(model + 0xE0) = -x;
    *(s16 *)(model + 0x130) = x;
    *(s16 *)(model + 0xE2) = y;
    *(s16 *)(model + 0x132) = y;
    state->angle += state->increment;
    if (state->angle >= 360.0f) {
        state->angle -= 360.0f;
    }
}
