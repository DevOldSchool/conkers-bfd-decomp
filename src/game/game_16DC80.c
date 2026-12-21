#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_16DC80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151408A4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game16DC80Descriptor {
    u8 field0;
    u8 field1;
    u8 pad2[0x3E];
    u32 flags40;
} Game16DC80Descriptor;

typedef struct Game16DC80Light {
    u8 pad0[0x30];
    u8 alpha;
} Game16DC80Light;

typedef struct Game16DC80Inner {
    f32 width_near;
    f32 height_near;
    f32 width_far;
    f32 height_far;
    f32 offset_near;
    f32 offset_far;
    f32 tint_near;
    f32 tint_far;
    f32 falloff;
    s32 x[4];
    s32 y[4];
    Game16DC80Light *field_44;
    f32 size;
    u16 value[4];
    u8 alpha[4];
    u8 pad58;
    s8 field59;
} Game16DC80Inner;

typedef struct Game16DC80Object {
    u8 pad0[8];
    struct Game16DC80Object *next;
    u8 padC[0x1F];
    u8 unk2B;
    u8 pad2C[8];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0xC];
    s32 flags;
    u8 unk5C;
    u8 pad5D[0x63];
    Vtx quad[4];
    Vtx *buffers[4];
    Game16DC80Inner inner;
} Game16DC80Object;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D524();
extern s32 D_800DC9F0;

s32 func_151407D0(void *arg0, u32 arg1, Game16DC80Descriptor *arg2,
    u8 arg3, u8 arg4, u8 arg5, u8 arg6, s8 arg7, u8 arg8, s32 arg9) {
    s32 result;
    s32 unused;
    Game16DC80Inner *inner;

    arg2->field1 = 3;
    arg2->flags40 |= 0x40400000;
    result = (s32) func_1513D524(arg2, arg3, arg4, arg5, 1, arg6, arg1, arg8, arg9);
    inner = (Game16DC80Inner *)(result + 0x110);
    if (result != 0) {
        func_10022EC0(inner, arg0, arg1);
        inner->field59 = arg7;
        inner->field_44 = 0;
copy_done:
        ;
    } else {
        return 0;
    }
    if (result) {
        D_800DC9F0 = D_800DC9F0 + 1;
    }
    return result;
}
typedef struct Game16DC80DepthEncoding {
    s32 shift;
    s32 base;
} Game16DC80DepthEncoding;
s32 func_15144B34(s32);
s32 func_15144CEC(f32 *, f32 *, f32 *, f32 *, f32 *, s32);
void func_151D5D60(Vtx **, s16, s32, Vtx **, u8 *);
extern s32 (*D_80089F90[])(void *, s16);
extern Game16DC80DepthEncoding D_80089630[];
extern f32 D_800A51F8;
extern f32 D_800A51FC;
extern u8 D_800BE9C0;
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151408A4 CURRENT (10574) */
Vtx *func_151408A4(Game16DC80Object *arg0, s16 arg1) {
    Vtx *vtx;
    Vtx *result;
    Game16DC80Inner *inner;
    Vec3f toTarget;
    f32 dirZ;
    f32 dirX;
    f32 dirY;
    f32 cx;
    f32 centerY;
    f32 cz;
    Vec3f *target;
    f32 dot;
    f32 dist;
    f32 width;
    f32 height;
    f32 horiz;
    f32 fade;
    f32 invDist;
    f32 offset;
    f32 sy;
    f32 upX;
    f32 sideX;
    f32 upY;
    f32 upZ;
    f32 sideZ;
    f32 invHoriz;
    f32 tint;
    f32 scaleX;
    f32 screen[2];
    f32 depth;
    f32 unused90;
    f32 scale;
    s32 visible;
    u8 fresh;

    inner = &arg0->inner;
    if (inner->field59 != -1 && D_80089F90[inner->field59](arg0, arg1) == 0) {
        return NULL;
    }
    inner->y[arg1] = -1;
    inner->x[arg1] = -1;
    if (arg0->flags & 2) {
        visible = func_15144CEC(&arg0->start.x, screen, &depth, &unused90, &scale, arg1);
        if (visible == 0 || screen[0] < D_800BE628[arg1].left || D_800BE628[arg1].right < screen[0] ||
            screen[1] < D_800BE628[arg1].top || D_800BE628[arg1].bottom < screen[1]) {
            return NULL;
        }
        target = (Vec3f *)func_15144B34(arg1);
        func_151D5D60(arg0->buffers, arg1, 0x40, &vtx, &fresh);
        result = vtx;
        if (vtx != NULL) {
            if (fresh) {
                func_10022EC0(arg0->buffers[arg1], arg0->quad, sizeof(arg0->quad));
                func_10022EC0(arg0->buffers[arg1] + 4, arg0->quad, sizeof(arg0->quad));
            }
        } else {
            return NULL;
        }
        if (!(arg0->flags & 4)) {
            f32 dz;
            f32 dy;
            f32 dx;
            f32 lengthSq;
            f32 factor;

            dx = arg0->end.x - arg0->start.x;
            dy = arg0->end.y - arg0->start.y;
            dz = arg0->end.z - arg0->start.z;
            lengthSq = dx * dx + dy * dy + dz * dz;
            if (lengthSq == 0.0f) {
                arg0->end.z = arg0->start.z + 500.0f;
            } else {
                factor = 500.0f / sqrtf(lengthSq);
                arg0->end.x = arg0->start.x + dx * factor;
                arg0->end.y = arg0->start.y + dy * factor;
                arg0->end.z = arg0->start.z + dz * factor;
            }
            arg0->flags |= 4;
        }
        toTarget.x = target->x - arg0->start.x;
        toTarget.y = target->y - arg0->start.y;
        toTarget.z = target->z - arg0->start.z;
        dirX = arg0->end.x - arg0->start.x;
        dirY = arg0->end.y - arg0->start.y;
        dirZ = arg0->end.z - arg0->start.z;
        dot = dirX * toTarget.x + dirY * toTarget.y + dirZ * toTarget.z;
        if (dot < 0.0f) {
            dot = 0.0f;
        }
        if (dot == 0.0f && !(arg0->flags & 0x10000)) {
            return NULL;
        }
        if (D_800A51F8 < fabsf(toTarget.x) || D_800A51F8 < fabsf(toTarget.z)) {
            dist = sqrtf(toTarget.x * toTarget.x + toTarget.y * toTarget.y + toTarget.z * toTarget.z);
            fade = 1.0f - inner->falloff * dist;
            if (fade > 0.0f) {
                    Game16DC80DepthEncoding *entry;
                    u32 limit;
                    s32 ok;
                    s32 delta;
                    s16 z;
                    u16 packed;

                    packed = inner->value[arg1];
                    entry = &D_80089630[packed >> 13];
                    limit = (u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3;
                    ok = 1;
                    if (arg0->flags & 0x10) {
                        if (visible) {
                            inner->x[arg1] = screen[0];
                            inner->y[arg1] = screen[1];
                            z = (D_800BE628[arg1].viewports[D_800BE9C0].vp.vtrans[2] +
                                 depth * scale * D_800BE628[arg1].viewports[D_800BE9C0].vp.vscale[2]) * 32.0f;
                        } else {
                            inner->x[arg1] = -1;
                            inner->y[arg1] = -1;
                            ok = 0;
                        }
                        delta = z - limit;
                        if (delta >= 0x1F) {
                            ok = 0;
                        }
                        if (ok) {
                            inner->alpha[arg1] += (0xFF - inner->alpha[arg1]) >> 3;
                        } else {
                            inner->alpha[arg1] -= inner->alpha[arg1] >> 3;
                        }
                    } else {
                        inner->alpha[arg1] = 0xFF;
                    }
                    invDist = 1.0f / dist;
                    horiz = sqrtf(toTarget.z * toTarget.z + toTarget.x * toTarget.x);
                    dot *= fade * invDist * D_800A51FC;
                    offset = inner->offset_far + (inner->offset_near - inner->offset_far) * dot;
                    cx = arg0->start.x + offset * toTarget.x;
                    centerY = arg0->start.y + offset * toTarget.y;
                    cz = arg0->start.z + offset * toTarget.z;
                    width = (inner->width_far + (inner->width_near - inner->width_far) * dot) * inner->size;
                    height = (inner->height_far + (inner->height_near - inner->height_far) * dot) * inner->size;
                    invHoriz = 1.0f / horiz;
                    scaleX = width * invHoriz;
                    sy = height * invHoriz * invDist;
                    upY = height * horiz * invDist;
                    upX = -toTarget.x * toTarget.y * sy;
                    sideX = -toTarget.z * scaleX;
                    vtx->v.ob[0] = upX + sideX + cx;
                    vtx->v.ob[1] = upY + centerY;
                    upZ = -toTarget.z * toTarget.y * sy;
                    sideZ = -toTarget.x * scaleX;
                    vtx->v.ob[2] = upZ - sideZ + cz;
                    vtx->v.flag = 0;
                    vtx++;
                    vtx->v.ob[0] = upX - sideX + cx;
                    vtx->v.ob[1] = upY + centerY;
                    vtx->v.ob[2] = upZ + sideZ + cz;
                    vtx->v.flag = 0;
                    vtx++;
                    vtx->v.ob[0] = -upX - sideX + cx;
                    vtx->v.ob[1] = centerY - upY;
                    vtx->v.ob[2] = -upZ + sideZ + cz;
                    vtx->v.flag = 0;
                    vtx++;
                    vtx->v.ob[0] = -upX + sideX + cx;
                    vtx->v.ob[1] = centerY - upY;
                    vtx->v.ob[2] = -upZ - sideZ + cz;
                    vtx->v.flag = 0;
                    tint = inner->tint_far + (inner->tint_near - inner->tint_far) * dot;
                    arg0->unk5C = (inner->alpha[arg1] * (s16)(tint * 255.0f)) >> 8;
                    if (inner->field_44 != NULL) {
                        inner->field_44->alpha = (arg0->unk5C * arg0->unk2B) >> 8;
                    }
                return result;
            }
        }
    }
    return NULL;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151408A4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_16DC80/func_151408A4.s")
void func_151411A4(void *arg0) {
    func_1513CA6C(arg0);
}
void func_151411C4(void *arg0) {
    func_1513CAA0(arg0);
}
typedef struct Game1411E4State {
    u8 pad_0[0x154];
    void *field_154;
    u8 pad_158[0x10];
    u8 field_168;
} Game1411E4State;

void func_1517E134(void *);
typedef void (*Game16DC80Release)(Game1411E4State *);
extern Game16DC80Release D_80089F9C[];
extern s32 D_800DC9F0;

void func_151411E4(Game1411E4State *arg0) {
    void **attached = &arg0->field_154;

    if (arg0->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    D_80089F9C[arg0->field_168](arg0);
}
extern Game16DC80Release D_80089FE4[];

void func_15141250(Game1411E4State *arg0) {
    void **attached = &arg0->field_154;

    if (arg0->field_154 != 0) {
        func_1517E134(*attached);
    }
    D_800DC9F0 -= 1;
    D_80089FE4[arg0->field_168](arg0);
}
extern s32 D_80082FA0;
extern s32 D_800A5168[];
extern s32 D_800BE620;
extern s32 D_800BE624;
extern u16 *D_800BE9C4;
extern Game16DC80Object *D_800DCE50[2][0x68];

void func_151412BC(void) {
    Game16DC80Object *current;
    s32 group;
    u8 object_index;
    Game16DC80Object *object;
    s32 flags;
    u8 index;
    Game16DC80Inner *inner;

    for (group = 0; group < 2; group++) {
        for (object_index = 0; object_index < 4; object_index++) {
            object = D_800DCE50[group][D_800A5168[object_index]];
            while (object != 0) {
                flags = object->flags;
                if (flags & 0x2000) {
                    object->inner.value[3] = 0;
                    object->inner.value[2] = 0;
                    // RULE-EXCEPTION: pointer copy, the reference keeps &object->inner in $a3 (addiu at 0x15141360) and the D_800BE620 value in $a2 (lw at 0x15141380); taking the last two stores and inner straight from object swaps the two registers (65; 10 is the relocation-only baseline, D_800DD190 = D_800DCE50 + 0x340)
                    current = object;
                    current->inner.value[1] = 0;
                    current->inner.value[0] = 0;
                    if (flags & 0x10) {
                        index = 0;
                        inner = &current->inner;
                        while (index <= D_80082FA0) {
                            if (inner->x[index] >= 0 && inner->x[index] < D_800BE620 &&
                                inner->y[index] >= 0 && inner->y[index] < D_800BE624) {
                                inner->value[index] = D_800BE9C4[inner->x[index] + inner->y[index] * D_800BE620];
                            } else {
                                inner->value[index] = 0x7FFF;
                            }
                            index++;
                        }
                    }
                }
                object = object->next;
            }
        }
    }
}
void func_1514143C(void *arg0) {
    typedef struct {
        f32 unk0;
        f32 unk4;
        f32 unk8;
    } Vec;
    typedef struct {
        u8 pad[0x44];
        Vec *unk44;
    } Mid;
    typedef struct {
        u8 pad0[0x34];
        f32 unk34;
        f32 unk38;
        f32 unk3C;
        u8 pad40[0xD0];
        Mid unk110;
    } Local;
    Local *a = arg0;
    Mid *m;

    if (a->unk110.unk44 != 0) {
    def_:
        m = &a->unk110;
    use:
        m->unk44->unk0 = a->unk34;
        m->unk44->unk4 = a->unk38;
        m->unk44->unk8 = a->unk3C;
    }
}
f32 func_150ADA68();                                /* extern */
extern f32 D_800BE9A4;

s32 func_15141478(u8 *arg0) {
    struct Range { f32 base, low, high, target, timer, period, rate; };
    struct Output { u8 pad[0x48]; f32 value; };
    struct Output *out = (struct Output *)(arg0 + 0x110);
    struct Range *range = (struct Range *)(arg0 + 0x170);

    range->timer -= D_800BE9A4;
    if (range->timer < 0.0f) {
        range->timer = func_150ADA68() * range->period;
        if (func_150ADA20() & 3) {
            range->target = func_150ADA68() * (range->base - range->low) + range->low;
        } else {
            range->target = func_150ADA68() * (range->high - range->base) + range->base;
        }
    }
    out->value = out->value + (range->target - out->value) * range->rate;
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                             /* extern */
extern f32 D_800BE9A4;

s32 func_15141564(u8 *arg0) {
    typedef struct {
        f32 base;
        f32 scale;
        f32 value;
        f32 velocity;
    } Motion;
    void *sp18;
    Motion *temp_v1;
    f32 factor;

    temp_v1 = (Motion *)(arg0 + 0x170);
    factor = func_15047D60(temp_v1->value);
    *(f32 *)((u8 *)arg0 + 0x158) =
        temp_v1->base + temp_v1->scale * factor;
    temp_v1->value = temp_v1->value + temp_v1->velocity * D_800BE9A4;
    sp18 = temp_v1;
    temp_v1->value = func_15144B68(temp_v1->value);
    return 1;
}
s32 func_151415D4(void *arg0) {
    typedef struct {
        f32 unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    } Mid;
    typedef struct {
        u8 pad[0x158];
        f32 unk158;
        u8 pad15C[0x14];
        Mid unk170;
    } Local;
    Local *a = arg0;
    Mid *m = &a->unk170;
    f32 d;
    if (m->unkC < m->unk10) {
        a->unk158 = m->unk4;
    } else if (m->unkC < m->unk14) {
        f32 s;
        s = (m->unkC - m->unk10) * m->unk20;
        a->unk158 = m->unk4 + (m->unk8 * s);
    } else if (m->unkC < m->unk18) {
        a->unk158 = m->unk0;
    } else {
        d = 1.0f - ((m->unkC - m->unk18) * m->unk20);
        a->unk158 = m->unk4 + (m->unk8 * d);

    }
    m->unkC = m->unkC + D_800BE9A4;

    while (m->unk1C < m->unkC) {
        m->unkC = m->unkC - m->unk1C;
    }
    return 1;
}
typedef void (*Game16DC80Callback)(u8 *, u8 *, u8);
extern Game16DC80Callback D_8008A02C[];

void func_151416E8(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *selector;
    s8 *state;

    selector = arg0 + 0x168;
    if (D_8008A02C[*selector] != 0) {
        D_8008A02C[*selector](arg0, arg1, arg2);
    }
    state = (s8 *)arg0 + 0x110;
    if ((arg2 == 0x22) || (arg2 == 0x24) || (arg2 == 0x25)) {
        if (*arg1 == (u8)state[0x58]) {
            switch (arg2) {
                case 0x22:
                    func_1516972C(arg0);
                    return;
                case 0x24:
                    state[0x59] = -1;
                    return;
                case 0x25:
                    state[0x59] = 2;
                    break;
            }
        }
    }
}
typedef struct {
    s32 field_0;
    s32 field_4;
} Game16DC80Pair;

void func_15169260(s32 *, s32, u8 *, u8);
extern Game16DC80Pair D_8008A074;

void func_151417C4(u8 arg0, u8 arg1) {
    u8 payload[1];
    /* Keep a real two-element array: casting a pair to s32 * does not make
     * its scalar members an array for the callee's indexed ID reads. */
    union { Game16DC80Pair pair; s32 ids[2]; } message;

    message.pair = D_8008A074;
    payload[0] = arg0;
    func_15169260(message.ids, 2, payload, arg1);
}
s32 func_15141818(s32 arg0, s32 arg1) {
    return 0;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

void func_1514182C(u8 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 dx, dy, dz;
    f32 matrix[4][4];

    func_150A8050(matrix, arg4, 0.0f, arg5);
    matrix[3][0] = arg1[0];
    matrix[3][1] = arg1[1];
    matrix[3][2] = arg1[2];
    func_150A7960(matrix, 0.0f, arg2, 0.0f, (f32 *)(arg0 + 0x34), (f32 *)(arg0 + 0x38), (f32 *)(arg0 + 0x3C));
    dx = (*(f32 *)(arg0 + 0x34) - arg1[0]) * arg3;
    dy = (*(f32 *)(arg0 + 0x38) - arg1[1]) * arg3;
    dz = (*(f32 *)(arg0 + 0x3C) - arg1[2]) * arg3;
    *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x34) + (dx * 500.0f);
    *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x38) + (dy * 500.0f);
    *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x3C) + (dz * 500.0f);
}
void func_1514182C(u8 *, f32 *, f32, f32, f32, f32);

s32 func_15141928(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x178);
    func_1514182C(arg0,
                  (f32 *)((u8 *)arg0 + 0x17C),
                  *(f32 *)((u8 *)arg0 + 0x170),
                  *(f32 *)((u8 *)arg0 + 0x174),
                  *(f32 *)((u8 *)temp_v0 + 0),
                  *(f32 *)((u8 *)temp_v0 + 8));
    return 1;
}

typedef s32 (*Game16DC80Spawn)(void *, s16);

s32 func_151028AC(void *, s16);
s32 func_151C96DC(void *, s32);
void func_151012D8(u8 *);
void func_150F0328(void *);
void func_151BE7F8(void *);
void func_150F6484(void *);
void func_15101300(u8 *);
void func_150F0354(void *);
void func_151BE824(void *);
void func_150F64B0(void *);
void func_150F088C(void *, u8 *, u8);
void func_1518A360(u8 *, u8 *, u8);
void func_150D7420(void *, u8 *, u8);
void func_150D74DC(void *, u8 *, u8);
void func_150D758C(void *, u8 *, u8);
void func_151BE788(s32, s32, u8);
void func_150FADC8(void *, s32, u8);

/*
 * This unit's complete .data section, 0x80089F90-0x8008A07C plus end-of-object
 * padding to 0x8008A080: the spawn, release and event callback tables and one
 * message id pair.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game16DC80Spawn D_80089F90[] = {
    (Game16DC80Spawn)func_151028AC,
    (Game16DC80Spawn)func_151C96DC,
    (Game16DC80Spawn)func_15141818,
};
Game16DC80Release D_80089F9C[] = {
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151012D8,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_150F0328,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151411A4,
    (Game16DC80Release)func_151BE7F8,
    (Game16DC80Release)func_150F6484,
    (Game16DC80Release)func_151411A4,
};
Game16DC80Release D_80089FE4[] = {
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_15101300,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_150F0354,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151411C4,
    (Game16DC80Release)func_151BE824,
    (Game16DC80Release)func_150F64B0,
    (Game16DC80Release)func_151411C4,
};
Game16DC80Callback D_8008A02C[] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (Game16DC80Callback)func_150F088C,
    (Game16DC80Callback)func_1518A360,
    (Game16DC80Callback)func_150D7420,
    (Game16DC80Callback)func_150D74DC,
    (Game16DC80Callback)func_150D758C,
    (Game16DC80Callback)func_151BE788,
    (Game16DC80Callback)func_151BE788,
    (Game16DC80Callback)func_150FADC8,
};
Game16DC80Pair D_8008A074 = { 0x1C, 0x56 };
