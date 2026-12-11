#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_13F9D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15114A1C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* This unit's .data from 0x80089230 (maintainer ruling 2026-12-12, one end fixed).
 * The two half-words at 0x80089230 are not referenced by native code; the
 * definition only reproduces the bytes. */
s16 D_80089230[2] = { 27, 0 };

f32 func_150484A0(f32, f32);
f32 func_15048A70(f32, f32);
void func_10010F30(s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern u8 D_800CC2D0;
extern f32 D_800DBEC0;

typedef struct {
    u8 transform[0x30];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad_3C[4];
} Game13F9D0Transform;

typedef struct Game13F9D0AttachedActor {
    u8 pad0[0x14];
    f32 xyz[3];
    u8 pad20[0x70];
    s16 field90;
    u8 pad92[0x95];
    u8 unk_127;
    u8 pad128[0xAC];
    Game13F9D0Transform *transform1D4;
    u8 pad1D8[0x154];
} Game13F9D0AttachedActor;

typedef struct Game13F9D0CameraParams {
    f32 nearSpeed;
    f32 farSpeed;
    f32 maxTurn;
    f32 yawMax;
    f32 yawMin;
    f32 yawMargin;
    f32 pitchMax;
    f32 pitchMin;
    f32 pitchMargin;
    f32 yaw;
    f32 pitch;
    f32 range;
    u16 sound;
    u16 delay;
} Game13F9D0CameraParams;

typedef struct Game13F9D0Camera {
    f32 pitch;
    f32 yaw;
    u8 unk_08[8];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x26];
    Game13F9D0CameraParams *params;
} Game13F9D0Camera;

void func_15112520(Game13F9D0Camera *arg0) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 yaw;
    f32 pitch;
    f32 diff;
    f32 turn;
    f32 speed;
    Game13F9D0CameraParams *params;
    s32 volume;
    static s16 D_80089234 = 0;

    params = arg0->params;
    dx = ((Game13F9D0AttachedActor *)&D_800CC2D0)->xyz[0] - (f32)arg0->x;
    dy = (((Game13F9D0AttachedActor *)&D_800CC2D0)->xyz[1] + 65.0f) - (f32)arg0->y;
    dz = ((Game13F9D0AttachedActor *)&D_800CC2D0)->xyz[2] - (f32)arg0->z;
    D_800DBEC0 = dx * dx + dy * dy + dz * dz;
    if (params->range * params->range < D_800DBEC0) {
        pitch = params->pitch;
        yaw = params->yaw;
        if (pitch < 0.0f) pitch += 360.0f;
        speed = params->farSpeed;
    } else {
        yaw = func_150484A0(dx, dz);
        pitch = func_150484A0(dy, sqrtf(dx * dx + dz * dz));
        yaw *= 57.295776f;
        pitch *= 57.295776f;
        if (pitch < 0.0f) {
            pitch += 360.0f;
        } else if (pitch >= 360.0f) {
            pitch -= 360.0f;
        }
        if (yaw < 0.0f) {
            yaw += 360.0f;
        } else if (yaw >= 360.0f) {
            yaw -= 360.0f;
        }
        diff = func_15048A70(params->yaw, yaw);
        if (pitch > 180.0f) pitch -= 360.0f;
        if (params->yawMax + params->yawMargin < diff || diff < params->yawMin - params->yawMargin) {
            yaw = params->yaw;
            pitch = params->pitch;
            speed = params->farSpeed;
        } else {
            speed = params->nearSpeed;
            turn = (diff < params->yawMin) ? params->yawMin : ((params->yawMax < diff) ? params->yawMax : diff);
            yaw = params->yaw + turn;
            if (yaw < 0.0f) {
                yaw += 360.0f;
            } else if (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            if (params->pitchMax + params->pitchMargin < pitch || pitch < params->pitchMin - params->pitchMargin) {
                pitch = 0.0f;
            } else {
                pitch = (pitch < params->pitchMin) ? params->pitchMin : ((params->pitchMax < pitch) ? params->pitchMax : pitch);
            }
        }
        if (pitch < 0.0f) pitch += 360.0f;
    }
    turn = func_15048A70(arg0->yaw, yaw);
    // RULE-EXCEPTION: reuse, diff holds |turn| here; a separate local moves the spill homes down 4 (0x151125EC swc1 $f8,64(sp) becomes 60(sp)) and scores 68; reusing dx or dz instead also scores 0 (interchangeable)
    diff = fabsf(turn);
    if (params->maxTurn < diff) {
        turn = ((turn < 0.0f) ? -1.0f : 1.0f) * params->maxTurn;
    }
    arg0->yaw += turn * speed;
    if (D_80089234 == 0 && diff > 4.0f) D_80089234 = -1;
    if (arg0->yaw < 0.0f) {
        arg0->yaw += 360.0f;
    } else if (arg0->yaw >= 360.0f) {
        arg0->yaw -= 360.0f;
    }
    // RULE-EXCEPTION: reuse, turn holds the pitch turn here; a separate local moves the spill homes down 4 (0x151125EC swc1 $f8,64(sp) becomes 60(sp)) and scores 68 (both separate: frame 0x68, 122); reusing diff or yaw instead also scores 0 (interchangeable)
    turn = func_15048A70(arg0->pitch, 360.0f - pitch);
    arg0->pitch += turn * speed;
    if (D_80089234 == 0 && fabsf(turn) > 4.0f) D_80089234 = -1;
    if (arg0->pitch < 0.0f) {
        arg0->pitch += 360.0f;
    } else if (arg0->pitch >= 360.0f) {
        arg0->pitch -= 360.0f;
    }
    if (D_80089234 == -1 && params->delay != 0) {
        D_80089234 = params->delay;
        volume = 32000.0f - D_800DBEC0 * 0.1f;
        if (volume > 0) {
            func_10010F30(params->sound, 0x7D00, 0x40, 0, 0);
        }
    } else if (D_80089234 > 0) {
        D_80089234--;
    }
}

extern u8 *D_800DBED0;
extern u8 *D_800DBED4;
extern u8 *D_800DBED8;
extern u8 *D_800DBEDC;
extern u8 *D_800DBEE0;
extern u8 *D_800DBEE4;

/* Not referenced by native code; the definition only reproduces the bytes. */
s32 D_80089238[2] = { 0, 0 };

/* Per-view draw-list pointers and the two per-frame matrix pointers. */
u8 **D_80089240[4] = { &D_800DBED0, &D_800DBED4, &D_800DBED8, &D_800DBEDC };
u8 **D_80089250[2] = { &D_800DBEE0, &D_800DBEE4 };
typedef struct Game13F9D0VisibleEntry {
    u8 unk_0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[2];
    f32 yOffset;
    u8 unk_1C[0x33];
    u8 flags4F;
    u16 sizeX;
    u16 sizeY;
    u8 unk_54[0x18];
    u16 flags6C;
    u8 kind6E;
    u8 viewMask;
    u8 flags70;
    u8 unk_71[0x17];
    u16 fadeRange;
    u8 enabled8A;
    u8 alpha[5];
    u16 range;
    u8 unk_92[6];
    u8 bounds[8];
} Game13F9D0VisibleEntry;

typedef struct Game13F9D0DrawEntry {
    u16 index;
    u16 value;
} Game13F9D0DrawEntry;

s32 func_15022B08(s32, s32);
s32 func_1503F800(void *, s16, s16, s32, s32);
s32 func_150859AC(s16, s16);
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern s32 D_800BE9E4;
extern f32 D_800D9B1C;
extern s32 D_80082FA0;
extern u8 D_800C35EA;
extern u8 D_800C3658;
extern u8 D_800D9C10[];
extern s32 D_800DBEF0;
extern u8 *D_800DBEF4;
extern u16 D_800DBEE8[];

void func_15112A80(s32 arg0) {
    s32 clear;
    u16 *drawCount;
    Game13F9D0VisibleEntry *entry;
    s32 slot;
    s32 distances[16];
    s32 view;
    s32 mask;
    s32 end;
    s32 start;
    s32 index;
    s32 range;
    s32 alpha;
    s32 count;

    for (view = 0; view <= D_80082FA0; view++) {
        GameRenderView *record;

        drawCount = &D_800DBEE8[view];
        record = &D_800BE628[view];
        if (func_150859AC(view, 0) == 0) {
            continue;
        }
        // RULE-EXCEPTION: pointer local aliasing a global, the count is cleared through D_800DBEE8[view] while drawCount reads it below; clearing through *drawCount scores 180 (0x15113000 lw t0,0(s8) moves after the count store)
        D_800DBEE8[view] = 0;
        for (index = 0; index < D_800DBEF0;) {
            count = ((Game13F9D0VisibleEntry *)D_800DBEF4)[index].flags70 >> 4;
            end = index + count;
            // RULE-EXCEPTION: named complement mask, a loop invariant that only sizes the frame (reference slot 0xec unused); the inline ~(1 << view) without this local scores 149 (frame 0xe8 vs 0xf0)
            clear = ~(1 << view);
            mask = 0;
            start = index;
            for (; index <= end; index++) {
                entry = (Game13F9D0VisibleEntry *)(D_800DBEF4 + index * 0xA0);
                entry->viewMask &= clear;
                if (entry->kind6E == 1 || (entry->flags70 & 8) || !(entry->flags4F & 1) || entry->enabled8A == 0) {
                    continue;
                }
                if ((&D_800C3658)[arg0] == 0 && (&D_800C35EA)[arg0] == 1 && func_15022B08(index, arg0) == 0) {
                    continue;
                }
                if ((&D_800C35EA)[arg0] != 1 || func_15022B08(index, arg0) == 0) {
                    if ((entry->flags6C & 0x100) && func_1503F800(entry->bounds, entry->x, entry->z, view, 0) != 0) {
                        continue;
                    }
                }
                slot = index - start;
                if (D_800DBFF0[view].unk3D4->unk197 != 0) {
                    range = D_800D9B1C;
                } else if (entry->range == 0) {
                    range = D_800D9B1C;
                } else if (entry->range == 1) {
                    range = 40000;
                } else {
                    range = entry->range;
                }
                distances[slot] = func_150A6360(record, &D_800D9C10[view << 6], entry->x, entry->y + entry->yOffset,
                                                         entry->z, entry->sizeX, entry->sizeY, range);
                if (distances[slot] < 0) {
                    distances[slot] = -distances[slot];
                }
                if (distances[slot] == 0) {
                    entry->alpha[view] = 0;
                    continue;
                }
                if (range < distances[slot]) {
                    entry->alpha[view] = 0;
                    continue;
                }
                if (distances[slot] < range - 200) {
                    s32 step = D_800BE9E4 * 10;
                    if (entry->fadeRange != 0) {
                        if (distances[slot] < entry->fadeRange) {
                            if (step < entry->alpha[view]) {
                                entry->alpha[view] -= step;
                            } else {
                                entry->alpha[view] = 0;
                            }
                        } else if (entry->alpha[view] < 255 - step) {
                            entry->alpha[view] += step;
                        } else {
                            entry->alpha[view] = 255;
                        }
                        if (entry->alpha[view] == 0) {
                            continue;
                        }
                    } else {
                        entry->alpha[view] = 255;
                    }
                } else {
                    alpha = (range - distances[slot]) * 255 / 200;
                    if (alpha > 255) {
                        alpha = 255;
                    }
                    entry->alpha[view] = alpha;
                }
                mask |= 1 << view;
            }
            if (mask != 0) {
                for (index = start; index <= end; index++) {
                    slot = index - start;
                    ((Game13F9D0VisibleEntry *)D_800DBEF4)[index].viewMask |= 1 << view;
                    ((Game13F9D0DrawEntry *)*D_80089240[view])[*drawCount].index = index;
                    ((Game13F9D0DrawEntry *)*D_80089240[view])[*drawCount].value = distances[slot];
                    (*drawCount)++;
                }
            }
        }
    }
}
extern s32 D_800DBEF0;
extern u8 *D_800DBEF4;

void func_15113180(void) {
    s32 index;
    s32 offset;
    s32 flags;
    u8 *entry;

    index = 0;
    offset = 0;
    if (D_800DBEF0 > 0) {
        do {
            entry = (u8 *)D_800DBEF4 + offset;
            entry[0x6F] = (u8) (entry[0x6F] & ~0x40);
            entry = (u8 *)D_800DBEF4 + offset;
            flags = entry[0x6F];
            if (((flags & 0xF) || ((entry[0x70] & 4) == 4)) && (*(s32 *)(entry + 0x38) != 0)) {
                entry[0x6F] = (u8) (flags | 0x40);
            }
            index += 1;
            offset += 0xA0;
        } while (index < D_800DBEF0);
    }
}
typedef struct {
    f32 rotationXDegrees;
    f32 rotationYDegrees;
    f32 rotationZDegrees;
} Game13F9D0TransformArgs;

typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    u32 field_38;
    f32 field_3C;
} Game13F9D0Matrix;

typedef struct {
    u8 pad_0[0x10];
    s16 positionX;
    s16 positionY;
    s16 positionZ;
    u8 pad_16[2];
    f32 verticalOffset;
    u8 pad_1C[0x10];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 pad_38[0x16];
    u8 kind4E;
    u8 pad_4F[0x21];
    u8 flags70;
} Game13F9D0MotionArgs;

void *func_151733D8(void *, s32);
struct Game13F9D0Model;
s32 func_151137D4(s32, struct Game13F9D0Model *, s32, s32, s32, s32);
s32 func_1515E544(s32, s32, u8, u8, void *);
extern u8 D_80089470;
extern u8 D_800BE9C0;
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20;
extern u8 D_800D9E21;
extern u16 D_800DBEE8[];

s32 func_150859AC(s16, s16);
void func_150A7790(void *, s32);
void func_150A7B80(void *);
void func_150A7CB0(Game13F9D0Matrix *, f32, f32, f32);
void func_150442C0(f32 [4][4], f32, f32, f32);
void func_1511490C(Game13F9D0Transform *, Game13F9D0MotionArgs *);
extern s32 D_80082FA0;
extern u8 D_800CC2D0;
extern u8 D_800DBF08[];

void func_15113218(void) {
    s32 i;
    s32 index;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xCC that no instruction touches; without this local the frame is 0xD0 not 0xD8 (score 107)
    s32 visible;
    Game13F9D0Transform matrix;
    Game13F9D0MotionArgs *motion;
    s32 view;
    Game13F9D0AttachedActor *actor;
    Game13F9D0Transform *parent;
    f32 translation[3];

    for (view = 0; view <= D_80082FA0; view++) {
        visible = func_150859AC(view, 0);
        if (visible == 0) {
            continue;
        }
        for (i = 0; i < D_800DBEE8[view]; i++) {
            index = ((Game13F9D0DrawEntry *)*D_80089240[view])[i].index;
            motion = (Game13F9D0MotionArgs *)(index * 0xA0 + D_800DBEF4);
            if ((motion->flags70 & 1) == 1) {
                func_150A7B80(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)*D_80089240[view])[i].index << 6));
                continue;
            }
            if (motion->kind4E == 3) {
                continue;
            }
            if (motion->kind4E < 3) {
                // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                s32 dest;

                func_1511490C(&matrix, motion);
                dest = (s32)(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)*D_80089240[view])[i].index << 6));
                func_150A7790(&matrix, dest);
            } else if (motion->kind4E >= 0x65 && motion->kind4E < 0x7D) {
                actor = &((Game13F9D0AttachedActor *)&D_800CC2D0)[motion->kind4E - 100];
                if (actor->transform1D4 == NULL) {
                    // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                    s32 dest;

                    func_150A7CB0((Game13F9D0Matrix *)&matrix, motion->scaleX, motion->scaleY, motion->scaleZ);
                    matrix.position_x = actor->xyz[0];
                    matrix.position_y = actor->xyz[1];
                    matrix.position_z = actor->xyz[2];
                    dest = (s32)(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)*D_80089240[view])[i].index << 6));
                    func_150A7790(&matrix, dest);
                } else {
                    // RULE-EXCEPTION: frame, the reference reserves three homes 0x64..0x6C below translation that no instruction touches; without this block local the frame is 0xD0 not 0xD8 (score 199), one function-scope dest scores 291
                    s32 dest;

                    translation[0] = translation[2] = 0.0f;
                    translation[1] = actor->field90;
                    parent = actor->transform1D4;
                    func_150A7CB0((Game13F9D0Matrix *)&matrix, motion->scaleX, motion->scaleY, motion->scaleZ);
                    matrix.position_x = parent->position_x;
                    matrix.position_y = parent->position_y;
                    matrix.position_z = parent->position_z;
                    func_150442C0((f32 (*)[4])&matrix, translation[0], translation[1], translation[2]);
                    motion->positionX = matrix.position_x;
                    motion->positionY = matrix.position_y;
                    motion->positionZ = matrix.position_z;
                    dest = (s32)(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)*D_80089240[view])[i].index << 6));
                    func_150A7790(&matrix, dest);
                }
            } else {
                func_150A7790(&D_800DBF08[D_800BE9C0 << 6], (s32)(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)*D_80089240[view])[i].index << 6)));
            }
        }
    }
}


typedef struct Game13F9D0Command {
    u32 word0;
    u32 word1;
} Game13F9D0Command;

Game13F9D0Command *func_151135C4(Game13F9D0Command *arg0, s32 arg1, s16 arg2) {
    s32 viewOffset;
    s32 flags;
    s32 index;
    u8 ***table;

    if (arg1 == 0) {
        flags = 0;
    } else {
        flags = 0x10;
    }
    arg0 = func_151733D8(arg0, 0);
    { Game13F9D0Command *command = arg0++; command->word0 = 0xD9A3FFFF; command->word1 = 0; }
    { Game13F9D0Command *command = arg0++; command->word0 = 0xD9FFFFFF; command->word1 = 0x20000; }
    viewOffset = arg2 * 4;
    table = (u8 ***)((u8 *)D_80089240 + viewOffset);
    arg0 = (Game13F9D0Command *)func_1515E544((s32)arg0, *(s32 *)((u8 *)D_800D9E10 + viewOffset), D_800D9E20, D_800D9E21, D_800D9BD0 + arg2 * 0x10 + D_800BE9C0 * 8);
    for (index = 0; index < D_800DBEE8[arg2]; index++) {
        arg0 = (Game13F9D0Command *)func_151137D4((s32)arg0, ((Game13F9D0DrawEntry *)(**table + index * 4))->index * 0xA0 + D_800DBEF4, (s32)(*D_80089250[D_800BE9C0] + (((Game13F9D0DrawEntry *)(**table + index * 4))->index << 6)), arg2, ((Game13F9D0DrawEntry *)(**table + index * 4))->value, flags);
    }
    { Game13F9D0Command *command = arg0++; command->word0 = 0xDA380003; command->word1 = (u32)&D_80089470; }
    { Game13F9D0Command *command = arg0++; command->word0 = 0xD9AFFDFF; command->word1 = 0; }
    { Game13F9D0Command *command = arg0++; command->word0 = 0xD9FFFFFF; command->word1 = 0x20000; }
    return arg0;
}
typedef struct Game13F9D0Model {
    u8 pad0[4];
    f32 scale;
    u8 pad8[8];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[2];
    f32 yOffset;
    s32 displayList;
    s32 matrices[2];
    u8 pad28[0x27];
    u8 renderFlags;
    u8 pad50[0x1C];
    u16 effectFlags;
    u8 pad6E[2];
    u8 displayFlags;
    u8 pad71[0xB];
    s32 effectScale;
    u8 pad80[0xA];
    u8 alpha;
    u8 alphas[1];
} Game13F9D0Model;

s32 func_1511FC2C(s32, f32, f32, f32, f32, s32);
s32 func_1511FC44(s32, f32, f32, f32, s32);
s32 func_1510CDB8(s32, s32, s32, s32);
s32 func_1510D8C0(s32, Game13F9D0Model *);
s32 func_150CF5E8(s32);
s32 func_150A50C0(s32, s32, u8 *, s32, s32, s32);
extern u8 D_80083D40[];
extern u8 D_80083EC0[];
extern s32 D_800BE9C8[];
extern s32 D_800BEBA4;
extern u8 D_800D9C10[];

s32 func_151137D4(s32 arg0, Game13F9D0Model *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 alpha;
    s32 start;
    s32 overflow;
    u16 flags;

    start = arg0;
    if (arg1->alphas[arg3] == 0xFF && arg1->alpha == 0xFF) {
        alpha = 0xFF;
    } else {
        alpha = (arg1->alphas[arg3] * arg1->alpha) / 255;
        if (alpha == 0) {
            return arg0;
        }
    }
    if (alpha == 0xFF) {
        if (arg5 == (arg1->renderFlags & 0x10)) {
            return arg0;
        }
    } else if (arg5 != 0) {
        return arg0;
    }
    flags = arg1->effectFlags;
    if (arg1->effectFlags != 0) {
        if (flags & 1) {
            arg0 = func_1511FC2C(arg0, arg1->x, arg1->y + arg1->yOffset, arg1->z, arg1->scale, arg3);
        } else if (flags & 0x10) {
            arg0 = func_1511FC2C(arg0, arg1->x, arg1->y + arg1->yOffset, arg1->z, arg1->effectScale, arg3);
        } else if (flags & 0x20) {
            arg0 = func_1511FC44(arg0, arg1->x, arg1->y + arg1->yOffset, arg1->z, arg3);
        }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xE7000000; command->word1 = 0; }
    if (alpha < 0xFF) {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xDB060020; command->word1 = (u32)D_80083D40; }
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xDB060020; command->word1 = (u32)D_80083EC0; }
    }
    if ((arg1->renderFlags & 2) == 2) {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x400000; }
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9BFFFFF; command->word1 = 0; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x20000; }
    arg0 = func_1510D8C0(func_1510CDB8(arg0, 0xFF, alpha, arg3), arg1);
    if (arg5 == 0) {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9FFFFFF; command->word1 = 0x110000; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xDB060004; command->word1 = arg1->matrices[D_800BE9C0]; }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xDA380003; command->word1 = arg2; }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9F7FFFF; command->word1 = 0; }
    if (arg1->effectFlags & 0x200) {
        arg0 = func_150CF5E8(arg0);
    }
    if ((arg1->displayFlags & 2) == 2) {
        arg0 = func_150A50C0(arg1->displayList, arg0, D_800D9C10 + (arg3 << 6), 0, 0, arg1->matrices[D_800BE9C0] + 0xFF000000);
    } else {
        { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xDE000000; command->word1 = arg1->displayList; }
    }
    { Game13F9D0Command *command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xD9EEFFFF; command->word1 = 0;
      command = (Game13F9D0Command *)arg0; arg0 += 8; command->word0 = 0xE7000000; command->word1 = 0; }
    overflow = (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (overflow != 0) {
        return start;
    }
    return arg0;
}
s32 func_15022B08(s32, s32);
s32 func_150859AC(s16, s16);
void *func_1510D970(s32, s32, s32, s32, s32);
extern s32 D_80082FA0;
extern u8 D_800C35EA;
extern u8 D_800C3658;

typedef struct Game13F9D0ActiveEntry {
    u8 pad0[0x4C];
    u8 enabled;
    u8 pad4D[2];
    u8 flags;
    u8 pad50[0x1E];
    u8 unk6E;
    u8 pad6F;
    u8 state;
    u8 pad71[0x1A];
    u8 players[9];
    u8 *callback;
    u8 pad98[8];
} Game13F9D0ActiveEntry;

void func_15113C88(void) {
    s32 player;
    s32 blocked;
    s32 index;
    s32 active;
    u8 *callback;
    Game13F9D0ActiveEntry *entry;

    for (index = 0; index < D_800DBEF0; index++) {
        blocked = 0;
        entry = (Game13F9D0ActiveEntry *)(index * 0xA0 + D_800DBEF4);
        for (player = 0; player < D_80082FA0; player++) {
            if ((func_150859AC((s16)player, 0) == 0) || (entry->players[player] != 0)) {
                continue;
            }
            blocked = 1;
            break;
        }
        if ((entry->state & 8) || (entry->enabled == 0) || ((entry->flags & 0x10) == 0x10) ||
            (blocked != 0) ||
            ((D_800C3658 == 0) && (D_800C35EA == 1) && (func_15022B08(index, 0) == 0)) ||
            !(entry->flags & 1)) {
            active = 0;
        } else {
            active = 1;
        }
        if (active != 0) {
            if (entry->callback == 0) {
                entry->callback = func_1510D970(1, (s32)entry, 0, 1, 0);
            }
        } else {
            callback = entry->callback;
            if (callback != 0) {
                func_1516972C(callback);
                entry->callback = 0;
            }
        }
    }
}
extern s32 D_80087380;
extern s32 D_800DBF98;
extern void *D_800D23C0;

typedef struct Game13F9D0Group {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} Game13F9D0Group;

void func_15113E54(s32 arg0) {
    s16 x;
    s16 y;
    s16 z;
    s32 count;
    s32 w;
    s32 i;
    s32 j;
    s32 value;
    u8 *actor;

    x = 0;
    y = 0;
    count = D_800DBEF0 - D_800DBF98;
    z = 0;
    w = 0;
    for (i = 0; i < count; i++) {
        actor = D_800DBEF4 + i * 0xA0;
        if (((actor[0x6F] & 0x40) == 0x40) && (actor[0x6E] == 0)) {
            (*(void (**)(u8 *))(actor + 0x38))(actor);
        }
    }
    for (i = 0; i < D_80087380; i++) {
        if ((((Game13F9D0Group *)D_800D23C0)[i].entries[0] >> 12) == 2) {
            for (j = 0; j < ((Game13F9D0Group *)D_800D23C0)[i].count; j++) {
                value = ((Game13F9D0Group *)D_800D23C0)[i].entries[j];
                if ((value >> 12) == 2) {
                    actor = D_800DBEF4 + (value & 0xFFF) * 0xA0;
                    if (((actor[0x6F] & 0x40) == 0x40) && (actor[0x6E] == 0)) {
                        if (j != 0) {
                            *(s16 *)(actor + 0x5A) = x;
                            *(s16 *)(actor + 0x5C) = y;
                            *(s16 *)(actor + 0x5E) = z;
                            *(s32 *)(actor + 0x80) = w;
                        }
                        (*(void (**)(u8 *))(actor + 0x38))(actor);
                    }
                    if (j == 0) {
                        x = *(s16 *)(actor + 0x5A);
                        y = *(s16 *)(actor + 0x5C);
                        z = *(s16 *)(actor + 0x5E);
                        w = *(s32 *)(actor + 0x80);
                    }
                }
            }
        }
    }
}

typedef struct Game13F9D0Entry {
    u8 pad0[0x4F];
    u8 flags;
    u8 pad50[0x28];
    void (*unk_78)(u8 *, Game13F9D0AttachedActor *);
    u8 pad7C[0x16];
    u8 unk_92;
    u8 pad93[0xD];
} Game13F9D0Entry;

extern u32 *D_800DBF94;

/* Semantic role: placed_object_test_actor_mask.
 * Require flag 0x80; -1 accepts that flag without consulting the actor mask.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 func_15114050(Game13F9D0Entry *placedObject, s32 actorIndexOrAny) {
    if (placedObject->flags & 0x80) {
        if (actorIndexOrAny == -1) {
            return 1;
        }
        if (D_800DBF94[placedObject - (Game13F9D0Entry *)D_800DBEF4] &
            (1 << actorIndexOrAny)) {
            return 1;
        }
    }
    return 0;
}
/* Semantic role: placed_object_first_actor_mask_index.
 * Require flag 0x80 and scan bits 0..31; zero also represents no set bit.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
s32 func_151140C4(u8 *placedObject) {
    s32 actorIndex;
    u32 actorMask;
    u32 actorBit;

    actorIndex = 0;
    if (*(u8 *)((u8 *)placedObject + 0x4F) & 0x80) {
        actorMask = D_800DBF94[(s32) (placedObject - D_800DBEF4) / 160];
        for (; actorIndex < 32; actorIndex++) {
            actorBit = actorMask;
            actorBit &= 1U << actorIndex;
            if (actorBit) {
                return actorIndex;
            }
        }
    }
    return 0;
}
extern u8 D_800CC2D0;
struct Game13F9D0MovingActor;
void func_1511473C(struct Game13F9D0MovingActor *, s32);

void func_15114188(void) {
    s32 index;
    s32 bit;
    Game13F9D0AttachedActor *actor;

    for (index = 0; index < D_800DBEF0; index++) {
        if (D_800DBF94[index] != 0) {
            for (bit = 0; bit < 25 && D_800DBF94[index] != 0; bit++) {
                if (D_800DBF94[index] & (1 << bit)) {
                    D_800DBF94[index] ^= 1 << bit;
                    if (((Game13F9D0Entry *)D_800DBEF4)[index].unk_78 != NULL) {
                        actor = &((Game13F9D0AttachedActor *)&D_800CC2D0)[bit];
                        if (((Game13F9D0Entry *)D_800DBEF4)[index].unk_92 != 0 || actor->unk_127 != 0xFF) {
                            ((Game13F9D0Entry *)D_800DBEF4)[index].unk_78(D_800DBEF4 + index * 0xA0, actor);
                        }
                    }
                    if ((((Game13F9D0Entry *)D_800DBEF4)[index].flags & 4) == 4 &&
                        !(((Game13F9D0Entry *)D_800DBEF4)[index].flags & 8)) {
                        func_1511473C((struct Game13F9D0MovingActor *)&((Game13F9D0AttachedActor *)&D_800CC2D0)[bit], index);
                    }
                }
            }
            ((Game13F9D0Entry *)D_800DBEF4)[index].flags &= ~0x8C;
        }
    }
}
typedef struct Game13F9D0Pivot {
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    u8 padC[4];
    s16 pivot[3];
    u8 pad16[0x44];
    s16 origin[3];
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    u8 pad6C[0x34];
} Game13F9D0Pivot;

void func_15048190(f32 (*)[4], f32, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7A48(void *, void *, void *);

void func_15114348(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 matrix[4][4];
    f32 rotation[4][4];
    f32 axes[3][3];

    axes[0][0] = 1.0f;
    axes[0][1] = 0.0f;
    axes[0][2] = 0.0f;
    axes[1][0] = 0.0f;
    axes[1][1] = 1.0f;
    axes[1][2] = 0.0f;
    axes[2][0] = 0.0f;
    axes[2][1] = 0.0f;
    axes[2][2] = 1.0f;
    dx = *arg1 - ((Game13F9D0Pivot *)D_800DBEF4)[arg0].pivot[0];
    dy = *arg2 - ((Game13F9D0Pivot *)D_800DBEF4)[arg0].pivot[1];
    dz = *arg3 - ((Game13F9D0Pivot *)D_800DBEF4)[arg0].pivot[2];
    if (((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleX != 0.0f) {
        /* Double literals needed: 1.0f/0.0f reuse the axes constants (CURRENT 345). */
        func_15048190(matrix, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleX, 1.0, 0.0, 0.0);
        func_150A7960(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        func_150A7960(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    if (((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleZ != 0.0f) {
        func_15048190(matrix, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleZ, axes[2][0], axes[2][1], axes[2][2]);
        func_150A7960(matrix, axes[1][0], axes[1][1], axes[1][2], &axes[1][0], &axes[1][1], &axes[1][2]);
        func_150A7960(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
    }
    if (((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleY != 0.0f) {
        func_15048190(matrix, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].angleY, axes[1][0], axes[1][1], axes[1][2]);
        func_150A7960(matrix, axes[0][0], axes[0][1], axes[0][2], &axes[0][0], &axes[0][1], &axes[0][2]);
        func_150A7960(matrix, axes[2][0], axes[2][1], axes[2][2], &axes[2][0], &axes[2][1], &axes[2][2]);
    }
    func_15048190(matrix, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].spinX, axes[0][0], axes[0][1], axes[0][2]);
    func_15048190(rotation, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].spinZ, axes[2][0], axes[2][1], axes[2][2]);
    func_150A7A48(matrix, rotation, matrix);
    func_15048190(rotation, ((Game13F9D0Pivot *)D_800DBEF4)[arg0].spinY, axes[1][0], axes[1][1], axes[1][2]);
    func_150A7A48(matrix, rotation, matrix);
    func_150A7960(matrix, dx, dy, dz, &rx, &ry, &rz);
    rx = ((Game13F9D0Pivot *)D_800DBEF4)[arg0].origin[0] + (rx - dx);
    ry = ((Game13F9D0Pivot *)D_800DBEF4)[arg0].origin[1] + (ry - dy);
    rz = ((Game13F9D0Pivot *)D_800DBEF4)[arg0].origin[2] + (rz - dz);
    *arg1 += rx;
    *arg2 += ry;
    *arg3 += rz;
}
typedef struct Game13F9D0MovingActor {
    u8 pad0[0x14];
    f32 xyz[3];
    u8 pad20[0x56];
    u16 angle;
    u8 pad78[2];
    s16 angleCopy;
    u8 pad7C[0xBB];
    u8 active;
} Game13F9D0MovingActor;

void func_15114348(s32, f32 *, f32 *, f32 *);
extern f32 D_800A2F60;
extern u16 D_800CBDA0[];
extern u8 D_800CC2D0;

void func_1511473C(Game13F9D0MovingActor *arg0, s32 arg1) {
    if (arg0 == 0 || arg1 >= D_800DBEF0) {
        return;
    }
    func_15114348(arg1, &arg0->xyz[0], &arg0->xyz[1], &arg0->xyz[2]);
    arg0->angle += *(f32 *)((u8 *)D_800DBEF4 + (arg1 * 0xA0) + 0x64) * D_800A2F60;
    if ((arg0->active != 0) && ((arg1 + 1) == D_800CBDA0[((s32)((u8 *)arg0 - &D_800CC2D0) / 0x32C)])) {
        arg0->angleCopy = arg0->angle;
    }
}


void func_150A7A48(void *, void *, void *);
void func_150A8050(void *, f32, f32, f32);

/* Semantic role: placed_object_build_orientation.
 * Compose placement-derived X/Y/Z rotations, expressed in degrees.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_151148A8(Game13F9D0Transform *orientation, Game13F9D0TransformArgs *rotation) {
    Game13F9D0Transform xzRotation;

    func_150A8050(orientation, 0.0f, rotation->rotationYDegrees, 0.0f);
    func_150A8050(&xzRotation, rotation->rotationXDegrees, 0.0f, rotation->rotationZDegrees);
    func_150A7A48(&xzRotation, orientation, orientation);
}
void func_150A7CB0(Game13F9D0Matrix *, f32, f32, f32);

/* Semantic role: placed_object_build_transform.
 * Add the vertical offset to Y; pass the placement scale floats to the scale matrix.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void func_1511490C(Game13F9D0Transform *transform,
                   Game13F9D0MotionArgs *placedObject) {
    Game13F9D0Matrix scaleMatrix;

    func_151148A8(transform, (Game13F9D0TransformArgs *)placedObject);
    transform->position_x = (f32)placedObject->positionX;
    transform->position_y = (f32)placedObject->positionY + placedObject->verticalOffset;
    transform->position_z = (f32)placedObject->positionZ;
    func_150A7CB0(&scaleMatrix, placedObject->scaleX, placedObject->scaleY, placedObject->scaleZ);
    func_150A7A48(&scaleMatrix, transform, transform);
}
/* Semantic role: placed_object_find_by_id.
 * Return the first matching object address; zero ID or no match returns zero.
 * See docs/evidence/assets/naming/placed_object_helper_semantics.md.
 */
void *func_151149AC(u8 objectId) {
    s32 requestedObjectId;
    s32 objectOffset;
    u8 *objectAddress;
    s32 objectIndex;
    u8 *objectPoolBase;

    requestedObjectId = objectId;
    if (requestedObjectId == 0) {
        return 0;
    }
    objectIndex = 0;
    if (D_800DBEF0 > 0) {
        objectPoolBase = D_800DBEF4;
        objectOffset = 0;
        objectAddress = objectPoolBase;
        do {
            objectIndex += 1;
            if (requestedObjectId == objectAddress[0x72]) {
                return objectOffset + objectPoolBase;
            }
            objectOffset += 0xA0;
            objectAddress += 0xA0;
        } while (objectIndex < D_800DBEF0);
    }
    return 0;
}
/* Call context: func_10004074: unique active project prototype */
void func_10004074(s32);
extern s32 D_800DBEF8;
extern s32 D_800DBEFC;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15114A1C CURRENT (1361) */
void func_15114A1C(void) {
    s32 temp_a1;
    s32 temp_s1;
    s32 var_a0;
    s32 var_s0;
    s32 var_s4;
    u8 *temp_v0_2;
    u8 temp_v1;
    u8 *temp_v0;

    var_a0 = D_800DBEF0;
    var_s0 = 0;
    var_s4 = 0;
    if (var_a0 > 0) {
        do {
            temp_v0 = (void *)(D_800DBEF4 + var_s4);
            if ((*(u8 *)((u8 *)temp_v0 + 0x70) & 1) != 1) {
                temp_s1 = var_s0 * 4;
                temp_a1 = *(s32 *)(D_800DBEF8 + temp_s1);
                if (temp_a1 != 0) {
                    if ((*(u8 *)((u8 *)temp_v0 + 0x4E) != 3) && !(*(u8 *)((u8 *)temp_v0 + 0x6F) & 0x80)) {
                        func_10004074(temp_a1);
                        *(s32 *)(D_800DBEF8 + temp_s1) = 0;
                        var_a0 = D_800DBEF0;
                    } else {
                        temp_v0_2 = (void *)(D_800DBEFC + var_s0);
                        temp_v1 = *temp_v0_2;
                        if (temp_v1 != 0) {
                            *temp_v0_2 = temp_v1 - 1;
                            var_a0 = D_800DBEF0;
                        } else {
                            func_10004074(temp_a1);
                            *(s32 *)(D_800DBEF8 + temp_s1) = 0;
                            var_a0 = D_800DBEF0;
                        }
                    }
                }
            } else if (!(*(u8 *)((u8 *)temp_v0 + 0x6F) & 0x80)) {
                *(s32 *)(D_800DBEF8 + (var_s0 * 4)) = 0;
                var_a0 = D_800DBEF0;
            }
            var_s0 += 1;
            var_s4 += 0xA0;
        } while (var_s0 < var_a0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15114A1C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_13F9D0/func_15114A1C.s")
extern s32 D_800DBF98;

void func_15114B94(u32 arg0) {
    u32 threshold;

    if (arg0 < D_800DBEF0) {
        if (((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].callback != NULL) {
            func_1516972C(((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].callback);
            ((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].callback = NULL;
        }
        ((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].state |= 8;
        ((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].unk6E = 1;
    }
    arg0 = D_800DBEF0 - 1;
    threshold = D_800DBEF0 - D_800DBF98;
    while (D_800DBEF0 != 0 && (((Game13F9D0ActiveEntry *)D_800DBEF4)[arg0].state & 8)) {
        if (arg0 >= threshold && D_800DBF98 != 0) {
            D_800DBF98--;
        } else {
            threshold--;
        }
        D_800DBEF0--;
        arg0--;
    }
}
s32 func_15114CC4(void *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x18);
    if ((temp_v1 != 0) && ((*arg2 != 0) || (*(s32 *)((u8 *)arg0 + 0x1C) == 0))) {
        *(s32 *)((u8 *)arg0 + 0x1C) = 1;
        *(s16 *)((u8 *)arg0 + 2) = (s16) *(s16 *)((u8 *)temp_v1 + 0x10);
        *(s16 *)((u8 *)arg0 + 4) = (s16) *(s16 *)((u8 *)temp_v1 + 0x12);
        *(s16 *)((u8 *)arg0 + 6) = (s16) *(s16 *)((u8 *)temp_v1 + 0x14);
        return 0;
    }
    return 1;
}
typedef struct Game13F9D0SoundEntry {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x5E];
    u16 sound;
} Game13F9D0SoundEntry;

u16 func_10010E78(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);
void func_1001123C(u16);
s32 func_1001147C(u16);

void func_15114D24(Game13F9D0SoundEntry *arg0, s32 arg1, s32 arg2,
                   s16 arg3, s32 arg4, s32 arg5) {
    u16 sound;

    if ((arg5 & 1) && (arg0->sound != 0) && (func_1001147C(arg0->sound) == arg1)) {
        return;
    }
    if (arg1 == -1) {
        if (arg0->sound != 0) {
            func_100111C8(arg0->sound);
            arg0->sound = 0;
        }
        return;
    }
    if (arg5 & 8) {
        sound = 0;
    } else {
        sound = arg0->sound;
    }
    if (arg5 & 4) {
        func_10010E78(sound, arg1, arg2, 0, 0, -1, arg0->x, arg0->y, arg0->z, arg3, (s16)arg4);
        if (!(arg5 & 8)) {
            arg0->sound = 0;
        }
    } else if (arg5 & 2) {
        if (sound != 0) {
            func_1001123C(sound);
            sound = 0;
        }
        arg0->sound = func_10010E78(sound, arg1, arg2, 0, 0, -1, arg0->x, arg0->y, arg0->z, arg3, (s16)arg4);
    } else {
        if (sound != 0) {
            func_1001123C(sound);
        }
        arg0->sound = func_1000FA64(arg1, arg0->x, arg0->y, arg0->z, arg2, (s16)arg4, arg3,
                                    func_15114CC4, (s32)arg0, 0, 0, 0);
    }
}

extern s32 func_1001001C(s32 (*arg0)(void *, s32, s32 *, s32), s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15114F04(s32 arg0, s32 arg1, s32 arg2) {
    func_1001001C(func_15114CC4, arg0, 0, arg1, arg2);
}
/* Call context: func_150AD770: unique active project prototype */
void func_150AD770(void);
extern s32 D_8003C8E0;
extern s32 D_800BE9F0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Game13F9D0PtrTriple;

extern Game13F9D0PtrTriple *D_800DBDD8[];
extern s32 D_800DBE18[];
extern s32 D_800DBF9C;
extern s32 D_800DBFA0;
extern s32 D_800DBFA4;

void func_15114F44(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    Game13F9D0PtrTriple *entries;

    if ((D_800BE9F0 == 0x12) || (D_800BE9F0 == 0x36) || (D_800BE9F0 == 0x13)) {
        for (i = 0; i < 2; i++) {
            entries = D_800DBDD8[i];
            for (j = 0; j < D_800DBE18[i]; j++) {
                if (((entries[j].a & 0xF0000000) != 0x80000000) ||
                    ((entries[j].b & 0xF0000000) != 0x80000000) ||
                    ((entries[j].c & 0xF0000000) != 0x80000000) ||
                    (entries[j].a & 3) || (entries[j].b & 3) || (entries[j].c & 3)) {
                    D_8003C8E0 = 0x0C00005A;
                    func_150AD770();
                }
            }
        }
        D_800DBF9C = arg0;
        D_800DBFA0 = arg1;
        D_800DBFA4 = arg2;
    }
}
