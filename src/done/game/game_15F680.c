#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15F680.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct Game15F680HitObject {
    u8 unk_00[0x4F];
    u8 unk_4F;
} Game15F680HitObject;

typedef struct Game15F680TransformState {
    u8 pad0[0x10];
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    u8 pad44[0xC];
    f32 field50;
    f32 field54;
    f32 field58;
    u8 pad5C[4];
    s32 flags60;
    s16 lifetime64;
    u8 pad66[6];
    s32 field6C;
    u8 alpha70;
    u8 update71;
    u8 secondary72;
    u8 collide73;
    u8 pad74[2];
    u8 cleanup76;
    u8 special77;
    u8 field78;
    s8 drawMode79;
    u8 field7A;
    u8 pad7B;
    u8 *field7C;
    u8 field80;
    u8 pad81;
    s16 threshold82;
    s16 rate84;
    u8 pad86[6];
    s32 **displayList8C;
    u8 matrices90[2][0x40];
    f32 hitHeight110;
    u8 hitSurface114[0x14];
    s32 field128;
    u8 pad12C[4];
    struct Game15F680HitObject *hitObject130;
    f32 origin[3];
    u8 pad140[4];
    f32 field144;
    u8 flags148;
    u8 phase149;
    s8 angle14A;
    u8 pad14B;
    u8 field14C[4];
} Game15F680TransformState;

void func_15142838(s32, f32, f32, f32, f32, f32, f32, f32, f32);

typedef s32 (*Game15F680Update)(Game15F680TransformState *);
typedef void (*Game15F680Cleanup)(Game15F680TransformState *);
extern Game15F680Update D_800898B0[];
extern Game15F680Update D_80089914[];
extern Game15F680Update D_80089988[];
extern Game15F680Cleanup D_8008997C[];
extern s32 D_800BE9E4;
s32 func_1514672C(f32 *);

void func_151321D0(Game15F680TransformState *arg0) {
    s32 result;
    u8 dead;
    s16 remaining;

    dead = 0;
    arg0->flags60 &= ~0x200000;
    if ((arg0->flags60 & 0x10) && (arg0->flags148 & 0x18)) {
        result = D_80089988[arg0->special77](arg0);
        if (result == 0) {
            dead = 1;
        }
    } else if (arg0->update71 != 0) {
        result = D_800898B0[arg0->update71](arg0);
        if (result == 0) {
            dead = 1;
        }
    }
    if (arg0->secondary72 != 0 && !dead) {
        result = D_80089914[arg0->secondary72](arg0);
        if (result == 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x80) && !dead) {
        arg0->lifetime64 -= D_800BE9E4;
        if (arg0->lifetime64 < 0) {
            dead = 1;
        }
    }
    if ((arg0->flags60 & 0x2000) && !dead) {
        remaining = arg0->lifetime64;
        if (remaining < arg0->threshold82) {
            // RULE-EXCEPTION: reuse, result holds the fade alpha after the handler calls (0x15132324 mflo $v0 shares the handler-result register); with no result variable (handler calls inline, separate alpha) 30, result plus a separate alpha 64
            result = remaining * arg0->rate84;
            if (result < arg0->alpha70) {
                arg0->alpha70 = result;
            }
        }
    }
    if (!dead && !(arg0->flags60 & 0x80000)) {
        dead = !func_1514672C(&arg0->field38);
    }
    if (dead) {
        if (arg0->cleanup76 != 0) {
            D_8008997C[arg0->cleanup76](arg0);
        }
        func_1516972C(arg0);
    }
}
extern void (*D_800899B0[])(void);

void func_151323AC(void *arg0) {
    u8 var_v0;

    if (*(s32 *)((u8 *)arg0 + 0x60) & 0x100) {
        var_v0 = *(u8 *)((u8 *)arg0 + 0x68);
    } else {
        var_v0 = 0;
    }
    D_800899B0[var_v0]();
}
extern void (*D_800899D4[])(void);

void func_151323F8(void *arg0) {
    u8 var_v0;

    if (*(s32 *)((u8 *)arg0 + 0x60) & 0x100) {
        var_v0 = *(u8 *)((u8 *)arg0 + 0x68);
    } else {
        var_v0 = 0;
    }
    D_800899D4[var_v0]();
}
typedef struct Game15F680ListNode {
    void *resource;
    struct Game15F680ListNode *next;
    struct Game15F680ListNode *prev;
    u16 index;
    u8 active;
} Game15F680ListNode;

typedef struct {
    u8 pad0[0x66];
    u16 index;
    u8 pad68[0x24];
    Game15F680ListNode *node;
} Game15F680Owner;

void func_100043B4(void *, s32);
void func_151325C8(void *);
extern struct Game15F680ListNode *D_800DC460;
extern struct Game15F680ListNode *D_800DC464;
extern s16 D_800DC468[233];
extern s32 D_800DC63C;
extern u8 D_800DC640[];

void func_15132444(u8 *arg0) {
    Game15F680Owner *owner;
    Game15F680ListNode *node;

    owner = (Game15F680Owner *) arg0;
    D_800DC63C--;
    D_800DC468[owner->index]--;
    if (D_800DC468[owner->index] == 0) {
        if (owner->node->active != 0) {
            D_800DC468[owner->index] = 1;
        } else {
            func_1510D630(*(struct Game13AAE0ValueList **) (D_800DC640 + (owner->index * 4)));
            node = owner->node;
            if (node->prev == 0) {
                D_800DC460 = node->next;
                if (D_800DC460 != 0) {
                    D_800DC460->prev = 0;
                } else {
                    D_800DC464 = 0;
                }
            } else {
                node->prev->next = node->next;
                node = owner->node;
                if (node->next != 0) {
                    node->next->prev = node->prev;
                } else {
                    D_800DC464 = node->prev;
                }
            }
            func_100043B4(owner->node->resource, 4);
            func_100043B4(owner->node, 4);
        }
    }
    func_151325C8(owner);
}
void func_15132444(u8 *arg0);

void func_15132570(void *arg0) {
    func_15132444(arg0);
    func_15169804(arg0);
}
void func_1513259C(void *arg0) {
    func_15132444(arg0);
    func_15169824(arg0);
}
void func_100043B4(void *, s32);
extern s32 D_80082FA0;

void func_151325C8(void *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (((s32 *)((u8 *)arg0 + 0x154))[i] != 0) {
            func_100043B4((void *)((s32 *)((u8 *)arg0 + 0x154))[i], 4);
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x164) != 0) {
        func_100043B4((void *)*(s32 *)((u8 *)arg0 + 0x164), 4);
    }
}
typedef struct {
    u8 pad0[0x34];
    Vec3f velocity;
    u8 pad40[0x10];
    s32 flags;
    u8 pad54[2];
    u16 index;
} Game15F680Source;

typedef struct {
    f32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    s8 unk1C;
    s8 unk1D;
    u8 pad1E[2];
    s32 unk20;
} Game15F680Params;

typedef struct {
    u8 pad0[0x10];
    u8 copy[0x50];
    s32 flags;
    u8 pad64[0x28];
    Game15F680ListNode *node;
    u8 pad90[0x80];
    Game15F680Params params;
    f32 unk134;
    f32 unk138;
    f32 unk13C;
    f32 speed;
    f32 unk144;
    s8 unk148;
    s8 unk149;
    u8 pad14A[2];
    s32 unk14C;
    s8 unk150;
    u8 pad151[3];
    void *resources[4];
    void *unk164;
    s32 unk168;
} Game15F680Instance;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_800A3868;
extern u8 D_800BE616;
extern s32 D_800BE9F0;
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(void *);
void *func_10022EC0(void *, const void *, u32);
s32 func_151336A8(s32, Game15F680ListNode *, void *);
void *func_1515D480(s32);
void func_15168A9C(void *);

void *func_1513264C(Game15F680Source *src, s32 arg1, s32 arg2, Game15F680Params *arg3, s32 arg4, u8 arg5,
                    s32 arg6) {
    Game15F680Instance *obj;
    Game15F680ListNode *node;
    s32 i;

    if (D_800DC63C >= 0x12D) {
        return NULL;
    }
    obj = func_15167A68((src->flags & 0x4000) ? 0x48 : 0x19, arg6, arg4 + 0x170, 1, arg5, (src->flags & 0x400000) ? 2 : 1);
    if (obj == NULL) {
        return NULL;
    }
    if (D_800DC468[src->index] == 0) {
        node = func_10003C40(0x10, 1, 2, (src->flags & 0x400000) ? 2 : 1);
        if (node == NULL) {
            func_15168A9C(obj);
            func_10004074(obj);
            return NULL;
        }
        if (func_151336A8(src->index, node, obj) != 0) {
            node->next = D_800DC460;
            if (node->next != NULL) {
                node->next->prev = node;
            } else {
                D_800DC464 = node;
            }
            D_800DC460 = node;
            node->prev = NULL;
            node->index = src->index;
            if (src->flags & 0x100000) {
                if (D_800BE9F0 == 0x3B || D_800BE9F0 == 6 || D_800BE9F0 == 0x13 || D_800BE616 != 0 ||
                    D_800BE9F0 == 2) {
                    node->active = 0;
                } else {
                    node->active = 1;
                }
            } else {
                node->active = 0;
            }
        } else {
            func_15168A9C(obj);
            func_10004074(obj);
            func_10004074(node);
            return NULL;
        }
    } else {
        s32 count;

        node = D_800DC460;
        count = 100;
        while (node->index != src->index) {
            count--;
            node = node->next;
            if (count <= 0) {
                break;
            }
        }
        if (count <= 0) {
            func_15168A9C(obj);
            func_10004074(obj);
            return NULL;
        }
    }
    D_800DC468[src->index]++;
    obj->node = node;
    func_10022EC0(obj->copy, src, 0x7C);
    obj->unk149 = 0;
    obj->unk134 = 0.0f;
    obj->unk138 = 0.0f;
    obj->unk13C = 0.0f;
    obj->speed = sqrtf(src->velocity.x * src->velocity.x + src->velocity.y * src->velocity.y + src->velocity.z * src->velocity.z);
    obj->unk148 = 0;
    obj->unk144 = 1.0f;
    if (arg3 != NULL) {
        obj->params = *arg3;
    } else {
        obj->params.unk0 = D_800A3868;
        obj->params.unk20 = 0;
        obj->params.unk1D = 0;
        obj->params.unk1C = 0;
        obj->params.unk18 = 0;
    }
    D_800DC63C++;
    obj->unk150 = 0;
    obj->unk14C = arg1;
    obj->unk168 = arg2;
    for (i = 0; i < 4; i++) {
        obj->resources[i] = NULL;
    }
    obj->unk164 = NULL;
    if (arg1 != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            obj->resources[i] = func_1515D480(arg1);
        }
        obj->unk164 = func_1515D440();
    }
    obj->flags &= ~0x200000;
    return obj;
}
void *func_1513264C(Game15F680Source *, s32, s32, Game15F680Params *, s32, u8, s32);

void *func_15132A4C(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    return func_1513264C(arg0, arg1, arg2, 0, arg3, arg4, arg5);
}
typedef s32 (*Game15F680Callback)(void *, void *);
extern Game15F680Callback D_8008998C[];
extern u8 D_800BE9C0;

void func_15132A88(Game15F680TransformState *arg0) {
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;

    arg0->flags60 &= ~0x200000;
    if (!(arg0->flags60 & 0x20000) && (!(arg0->flags60 & 0x400) || ((temp_a0 = arg0->field6C) == 0) || func_151464B8((s16 *)temp_a0) == 0)) {
        temp_v0 = *(u32 *)&arg0->flags60;
        if (temp_v0 & 0x80000) {
            arg0->flags60 = temp_v0 | 0x200000;
            return;
        }
        temp_v0_2 = D_8008998C[arg0->field78]((u8 *)arg0 + (D_800BE9C0 << 6) + 0x90, arg0);
        if (temp_v0_2 == -1) {
            func_1516972C(arg0);
            return;
        }
        if (temp_v0_2 == 0) {
            arg0->flags60 &= 0xFFFBFFFF;
            return;
        }
        arg0->flags60 |= 0x240000;
    }
}

s32 *func_15142B7C(s32 *, s32, s32);
void *func_15142C10(void *, s32, s32, s32, s32, u8 *);
s32 func_151462C8(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);
typedef s32 *(*Game15F680Draw)(s32 *, Game15F680TransformState *, s32);
extern Game15F680Draw D_800899A4[];
extern u8 D_80083740[];
extern u8 D_800838C0[];

typedef struct Game15F680Command {
    u32 w0;
    u32 w1;
} Game15F680Command;

s32 *func_15132B80(s32 *arg0, Game15F680TransformState *arg1, s16 arg2) {
    Game15F680TransformState *state = arg1;
    u8 enabled;

    if (!(state->flags60 & 0x200000)) {
        return arg0;
    }
    if (state->flags60 & 0x20000) {
        return arg0;
    }
    if (!(state->flags60 & 0x40000)) {
        return arg0;
    }
    enabled = 1;
    if (state->alpha70 < 0xFF) {
        { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += 2; command->w0 = 0xDB060020; command->w1 = (u32)&D_80083740; }
    } else {
        { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += 2; command->w0 = 0xDB060020; command->w1 = (u32)&D_800838C0; }
    }
    if (state->flags60 & 0x10000) {
        if (state->drawMode79 != -1) {
            arg0 = D_800899A4[state->drawMode79](arg0, state, arg2);
        }
    }
    arg0 = func_15142C10(arg0, 0, 0, 0, state->alpha70, &enabled);
    arg0 = func_15142B7C(arg0,
        ((state->flags60 & 0x800) ? 0x20000 : 0) | ((state->flags60 & 0x1000) ? 0x400000 : 0) | 1 | 4 | 0x200000,
        ((state->flags60 & 0x800) ? 0 : 0x20000) | ((state->flags60 & 0x1000) ? 0 : 0x400000) | 0x600 | 0x10000 | 0x40000 | 0x80000);
    if (state->flags60 & 0x800) {
        arg0 = (s32 *)func_151462C8((s32)arg0, state->field14C, state->field7A, state->field7C, state->field80, arg2,
                                    &state->field38, (state->flags60 & 0x1000) ? 1 : 0, state->field128);
    }
    { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += 2; command->w0 = 0xDA380003; command->w1 = (u32)state->matrices90[D_800BE9C0]; }
    { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += 2; command->w0 = 0xDE000000; command->w1 = **state->displayList8C; }
    return arg0;
}
void *func_10022EC0(void *, const void *, u32);
s32 func_15046C80(f32 *, u16, f32, void *);
f32 func_150484A0(f32, f32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
extern f32 D_800BE9A4;
extern f32 D_800A386C;
extern f32 D_800A3870;
extern s32 (*D_80089934[])(void *, f32, f32, f32, f32, void *);
extern s32 (*D_80089970[])(void *, f32, f32, f32, f32);
extern s32 (*D_80089974[])(void *, void *, f32, f32, f32);

typedef struct {
    s16 v[9];
} Game15F680Surface;

typedef struct {
    s32 type;
    u8 pad04[0x10];
    Vec3f pos;
    u8 pad20[8];
    f32 scale28;
    u8 pad2C[0xB8];
    s16 heightE4;
    s16 heightE6;
    u8 padE8[0x10];
    s32 fieldF8;
    u8 padFC[0x50];
    f32 scale14C;
    f32 scale150;
    u8 pad154[0x2C];
    f32 floor180;
    u8 pad184[4];
    s32 field188;
    Game15F680Surface surface;
    u8 pad19E[0x192];
} Game15F680Probe;

s32 func_15132DDC(Game15F680TransformState *arg0) {
    Vec3f prior;
    Vec3f test;
    Game15F680Probe probe;
    f32 speed;

    if (arg0->flags60 & 7) {
        func_10022EC0(&prior, &arg0->field38, 0xC);
    }
    if (arg0->flags60 & 8) {
        *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * D_800BE9A4;
    }
    if (arg0->flags60 & 0x20) {
        arg0->field38 += *(f32 *)((u8 *)arg0 + 0x44) * D_800BE9A4;
        arg0->field3C += *(f32 *)((u8 *)arg0 + 0x48) * D_800BE9A4;
        arg0->field40 += *(f32 *)((u8 *)arg0 + 0x4C) * D_800BE9A4;
    }
    if (arg0->flags60 & 0x40) {
        arg0->field20 += arg0->field50 * D_800BE9A4;
        arg0->field24 += arg0->field54 * D_800BE9A4;
        arg0->field28 += arg0->field58 * D_800BE9A4;
    }
    if (arg0->flags60 & 7) {
        test.x = arg0->field38;
        test.y = prior.y;
        test.z = arg0->field40;
        if (func_15046C80(&test.x, 0, arg0->field3C - arg0->field10, (u8 *)arg0 + 0x110) != 0) {
            if (((u8 *)arg0)[0x12D] == 1 || (((u8 *)arg0)[0x12D] == 2 && (((u8 *)arg0)[0x12C] & 1))) {
                arg0->flags148 |= 1;
                if (arg0->flags60 & 0x10) {
                    speed = sqrtf(*(f32 *)((u8 *)arg0 + 0x4C) * *(f32 *)((u8 *)arg0 + 0x4C) + (*(f32 *)((u8 *)arg0 + 0x48) * *(f32 *)((u8 *)arg0 + 0x48) + *(f32 *)((u8 *)arg0 + 0x44) * *(f32 *)((u8 *)arg0 + 0x44)));
                    if (speed > 1.0f) {
                        arg0->flags148 |= 8;
                        *(f32 *)((u8 *)arg0 + 0x140) = speed;
                        arg0->field144 = 1.0f / speed;
                    }
                }
                if (((u8 *)arg0)[0x73] != 0 &&
                    D_80089934[((u8 *)arg0)[0x73]](arg0, prior.x, prior.y, prior.z,
                                                   *(f32 *)((u8 *)arg0 + 0x110), (u8 *)arg0 + 0x114) == 0) {
                    return 0;
                }
                if (arg0->flags60 & 0x10) {
                    func_10022EC0((u8 *)arg0 + 0x134, &arg0->field38, 0xC);
                }
            }
            if (((u8 *)arg0)[0x12D] == 3) {
                arg0->flags148 |= 2;
                if (((u8 *)arg0)[0x74] != 0 &&
                    D_80089970[((u8 *)arg0)[0x74]](arg0, prior.x, prior.y, prior.z,
                                                   *(f32 *)((u8 *)arg0 + 0x110)) == 0) {
                    return 0;
                }
            }
        }
        if (arg0->flags60 & 4) {
            probe.type = 4;
            probe.pos.x = arg0->field38;
            probe.pos.y = arg0->field3C;
            probe.pos.z = arg0->field40;
            probe.field188 = 0;
            probe.surface = *(Game15F680Surface *)((u8 *)arg0 + 0x114);
            probe.scale28 = 1.0f;
            probe.scale14C = 1.0f;
            probe.heightE4 = arg0->field10;
            probe.scale150 = 1.0f;
            probe.heightE6 = arg0->field10;
            if (((u8 *)arg0)[0x12C] & 2) {
                probe.floor180 = *(f32 *)((u8 *)arg0 + 0x110);
            } else {
                probe.floor180 = D_800A386C;
            }
            probe.fieldF8 = 0;
            if (func_15044380(prior.x, prior.y, prior.z, &probe, 0, 0) != 0) {
                arg0->flags148 |= 4;
                if (arg0->flags60 & 0x10) {
                    speed = sqrtf(*(f32 *)((u8 *)arg0 + 0x4C) * *(f32 *)((u8 *)arg0 + 0x4C) + (*(f32 *)((u8 *)arg0 + 0x48) * *(f32 *)((u8 *)arg0 + 0x48) + *(f32 *)((u8 *)arg0 + 0x44) * *(f32 *)((u8 *)arg0 + 0x44)));
                    if (speed > 1.0f) {
                        arg0->flags148 |= 0x10;
                        *(f32 *)((u8 *)arg0 + 0x140) = speed;
                        arg0->field144 = 1.0f / speed;
                        arg0->angle14A = func_150484A0(probe.pos.x - arg0->field38, probe.pos.z - arg0->field40) * D_800A3870;
                    }
                }
                if (((u8 *)arg0)[0x75] != 0 &&
                    D_80089974[((u8 *)arg0)[0x75]](arg0, &probe, prior.x, prior.y, prior.z) == 0) {
                    return 0;
                }
                if (arg0->flags60 & 0x10) {
                    func_10022EC0((u8 *)arg0 + 0x134, &arg0->field38, 0xC);
                }
            }
        }
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

s32 func_151332DC(Game15F680TransformState *arg0) {
    s32 unused;
    f32 amplitude;
    f32 cosine;
    f32 sine;

    arg0->field2C = 1.0f;
    arg0->field30 = 1.0f;
    arg0->field34 = 1.0f;
    if (arg0->flags60 & 0x40) {
        arg0->field20 += arg0->field50 * D_800BE9A4;
        arg0->field24 += arg0->field54 * D_800BE9A4;
        arg0->field28 += arg0->field58 * D_800BE9A4;
    }
    arg0->phase149 += (s32)(576.0f * arg0->field144) * D_800BE9E4;
    if (arg0->phase149 < 0x80) {
        amplitude = func_151423D8((u8)(arg0->phase149 - 0x40));
        amplitude = (1.0f - arg0->field14) * (1.0f - arg0->field144) * amplitude;
        if (arg0->flags148 & 8) {
            arg0->field2C *= 1.0f + amplitude;
            arg0->field30 *= 1.0f - amplitude;
            arg0->field34 *= 1.0f + amplitude;
            arg0->field3C = arg0->origin[1] - amplitude * arg0->field10;
        }
        if (arg0->flags148 & 0x10) {
            cosine = func_151423D8((u8)(arg0->angle14A - 0x40));
            sine = func_151423D8((u8)arg0->angle14A);
            arg0->field2C *= 1.0f - amplitude;
            arg0->field30 *= 1.0f + amplitude;
            arg0->field34 *= 1.0f - amplitude;
            arg0->field38 = arg0->origin[0] - (amplitude * arg0->field10) * sine;
            arg0->field40 = arg0->origin[2] + (amplitude * arg0->field10) * cosine;
return_active:
            return 1;
        }
    } else {
        func_10022EC0(&arg0->field38, arg0->origin, 0xC);
        arg0->phase149 = 0;
        arg0->flags148 &= 0xFFE7;
    }
    return 1;
}

s32 func_15133510(void *arg0, Game15F680TransformState *arg1) {
    func_151424F4(arg0, arg1->field18, arg1->field1C, arg1->field20,
        arg1->field24, arg1->field28, arg1->field2C, arg1->field30,
        arg1->field34, arg1->field38, arg1->field3C, arg1->field40);
    return 1;
}
void func_151B9660(void *);
typedef void (*Game15F680EventCallback)(void *, void *, u8);
extern Game15F680EventCallback D_800899F8[];

void func_15133588(void *arg0, void *arg1, u8 arg2) {
    Game15F680EventCallback callback;
    s32 index;

    if (arg2 == 0x1B && *(u16 *)((u8 *)arg0 + 0x66) == 0x22) {
        func_151B9660(arg0);
    }
    if (arg2 == 0x2D) {
        s32 *ids = (s32 *)arg1;
        s32 cur = ids[0];

        if (cur == *(s32 *)((u8 *)arg0 + 0x7C)) {
            *(s32 *)((u8 *)arg0 + 0x7C) = ids[1];
            *(u8 *)((u8 *)arg0 + 0x80) = ((u8 *)ids)[9];
        } else if (ids[1] == *(s32 *)((u8 *)arg0 + 0x7C)) {
            *(s32 *)((u8 *)arg0 + 0x7C) = cur;
            *(u8 *)((u8 *)arg0 + 0x80) = ((u8 *)ids)[8];
        }
    } else if (arg2 == 0) {
        s32 cur = *(s32 *)arg1;

        if (cur == *(s32 *)((u8 *)arg0 + 0x7C) ||
            *(u8 *)((u8 *)arg0 + 0x80) == *(u8 *)((u8 *)arg1 + 4)) {
            *(s32 *)((u8 *)arg0 + 0x7C) = 0;
            *(u8 *)((u8 *)arg0 + 0x80) = 0;
        }
    }
    index = (*(s32 *)((u8 *)arg0 + 0x60) & 0x100) ? *(u8 *)((u8 *)arg0 + 0x68) : 0;
    callback = D_800899F8[index];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
s32 *func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(s32, s32, s32, s32, void *);
void func_15168E54(s8 *, s32);
extern s32 D_800A3880[];
extern u8 D_800DC640[];

/*
 * Descriptive role: model_resource_load_by_lookup_selector.
 * Maps arg0 through D_800A3880 to bank09, loads and relocates the model
 * resource, writes its base through arg1, and prepares its first display
 * list. Returns zero for a null load, otherwise one; downstream allocation
 * success is not checked here. No local selector bounds check is performed.
 */
s32 func_151336A8(s32 arg0, Game15F680ListNode *arg1, void *arg2) {
    u32 sp2C;
    s32 sp28;

    arg1->resource = func_1502B6BC(&sp2C, 0, &sp28, 2, 9, D_800A3880[arg0]);
    if (arg1->resource == NULL) {
        return 0;
    }
    func_1510CE60(*(s32 *)arg1->resource, 0, 1, 0x3E, D_800DC640 + arg0 * 4);
    func_15168E54(*(s8 **)arg1->resource, (s32)arg1->resource);
    return 1;
}

s32 func_15133760(s32 arg0, Game15F680TransformState *arg1) {
    func_15142838(arg0, arg1->field18, arg1->field1C, arg1->field20,
                  arg1->field24, arg1->field28, arg1->field38,
                  arg1->field3C, arg1->field40);
    return 1;
}
extern f32 D_800BE9A4;

s32 func_151337C0(void *arg0) {
    f32 *rate = &D_800BE9A4;

    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x44) * *rate;
    *(f32 *)((u8 *)arg0 + 0x3C) += (*(f32 *)((u8 *)arg0 + 0x48) * *rate) + (*(f32 *)((u8 *)arg0 + 0x5C) * *rate * *rate * 0.5f);
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x4C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x5C) * *rate;
    *(f32 *)((u8 *)arg0 + 0x20) += *(f32 *)((u8 *)arg0 + 0x50) * *rate;
    *(f32 *)((u8 *)arg0 + 0x24) += *(f32 *)((u8 *)arg0 + 0x54) * *rate;
    *(f32 *)((u8 *)arg0 + 0x28) += *(f32 *)((u8 *)arg0 + 0x58) * *rate;
    return 1;
}
s32 func_151337C0(void *);
s32 func_15046C80(f32 *, u16, f32, void *);
typedef s32 (*Game15F680MotionCallback)(void *, f32, f32, f32, f32, void *);
extern s32 (*D_80089934[])(void *, f32, f32, f32, f32, void *);

s8 func_15133894(Game15F680TransformState *state) {
    s8 result;
    Vec3f prior;
    Vec3f test;
    s32 blocked;
    Game15F680HitObject *object;

    result = 1;
    prior = *(Vec3f *)&state->field38;
    func_151337C0(state);
    if ((state->flags60 & 1) && state->collide73 && (state->field3C < prior.y)) {
        test.x = state->field38;
        test.y = state->field10 + prior.y;
        test.z = state->field40;
        if (func_15046C80(&test.x, 0, state->field3C - state->field10, &state->hitHeight110) != 0) {
            blocked = 0;
            if (state->hitObject130 != NULL) {
                object = state->hitObject130;
                if ((object->unk_4F & 0x60) == 0x40) {
                    blocked = 1;
                }
            }
            if (blocked == 0) {
                result = D_80089934[state->collide73](state, prior.x, prior.y, prior.z,
                                                      state->hitHeight110, state->hitSurface114);
            }
        }
    }
    return result;
}
s32 func_151339D4(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;

    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) (*(f32 *)((u8 *)arg0 + 0x10) + arg4);
    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) * temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x48) = (f32) (*(f32 *)((u8 *)arg0 + 0x48) * -temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x4C) = (f32) (*(f32 *)((u8 *)arg0 + 0x4C) * temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x50) = (f32) (*(f32 *)((u8 *)arg0 + 0x50) * temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x54) = (f32) (*(f32 *)((u8 *)arg0 + 0x54) * temp_fv0);
    *(f32 *)((u8 *)arg0 + 0x58) = (f32) (*(f32 *)((u8 *)arg0 + 0x58) * temp_fv0);
    return 1;
}
s32 func_15133A50(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    *(f32 *)((u8 *)arg0 + 0x3C) = *(f32 *)((u8 *)arg0 + 0x10) + arg4;
    *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x50) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x54) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
    return 1;
}
void func_150A7790(void *, s32);
extern u8 D_800C3E90;

s32 func_15133A94(void *arg0, void *arg1) {
    f32 matrix[18];
    u8 *temp_v1;
    u8 *temp_v0;

    temp_v0 = *(u8 **)((u8 *)arg1 + 0x7C);
    if ((temp_v0 == 0) || (*(s32 *)temp_v0 == 0) ||
        (*(u8 *)(temp_v0 + 4) == 0xFF) ||
        (*(u8 *)((u8 *)arg1 + 0x80) != *(u8 *)(temp_v0 + 0x3B))) {
        return -1;
    }
    temp_v1 = *(u8 **)(temp_v0 + 0x1D4);
    if (temp_v1 == 0) {
        return 0;
    }
    if ((*(u8 *)(temp_v0 + 0x74) & 0xF) == 0xF) {
        return 0;
    }
    if (D_800C3E90 != 0) {
        func_10022EC0(arg0,
                      ((u8 (*)[0x40])temp_v1)[*(u8 *)((u8 *)arg1 + 0x170)],
                      0x40);
    } else {
        func_10022EC0(matrix,
                      ((u8 (*)[0x40])temp_v1)[*(u8 *)((u8 *)arg1 + 0x170)],
                      0x40);
        matrix[3] = 0.0f;
        matrix[7] = 0.0f;
        matrix[11] = 0.0f;
        matrix[15] = 1.0f;
        func_150A7790(matrix, (s32)arg0);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_15133B98(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 temp_ft1;
    f32 temp_ft5;

    temp_ft5 = *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) (*(f32 *)((u8 *)arg0 + 0x10) + arg4);
    *(f32 *)((u8 *)arg0 + 0x44) = (f32) (*(f32 *)((u8 *)arg0 + 0x44) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x48) = (f32) (*(f32 *)((u8 *)arg0 + 0x48) * -temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x4C) = (f32) (*(f32 *)((u8 *)arg0 + 0x4C) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x50) = (f32) (*(f32 *)((u8 *)arg0 + 0x50) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x54) = (f32) (*(f32 *)((u8 *)arg0 + 0x54) * temp_ft5);
    *(f32 *)((u8 *)arg0 + 0x58) = (f32) (*(f32 *)((u8 *)arg0 + 0x58) * temp_ft5);
    temp_ft1 = fabsf(*(f32 *)((u8 *)arg0 + 0x48));
    if (temp_ft1 < 4.0f) {
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(s32 *)((u8 *)arg0 + 0x60) = (s32) (*(s32 *)((u8 *)arg0 + 0x60) & ~0x69);
        *(f32 *)((u8 *)arg0 + 0x48) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x4C) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x50) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x54) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x5C) = 0.0f;
    }
    return 1;
}
s32 func_15133B98(void *, f32, f32, f32, f32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_15133C58(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    func_15133B98(arg0, arg1, arg2, arg3, arg4, arg5);
    if (func_150ADA20() & 1) {
        func_10010F88((func_150ADA20() % 9U) + 0x2DE, 0x2EE0U, 0, 0, 0,
                      arg1, arg2, arg3, 0x1F4, 0x3E8);
    }
    return 1;
}
s32 func_15133D20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    func_15133B98(arg0, arg1, arg2, arg3, arg4, arg5);
    if (func_150ADA20() & 1) {
        func_10010F88((func_150ADA20() % 10U) + 0x1B8, 0x5DC0U, 0, 0, 0,
                      (s32)arg1, (s32)arg2, (s32)arg3, 0x1F4, 0x3E8);
    }
    return 1;
}
void func_15133DE8(void *arg0, s32 *arg1, u8 arg2) {
    s32 temp_v0;

    if (arg2 == 0) {
        temp_v0 = *arg1;
        if ((temp_v0 == *(s32 *)((u8 *)arg0 + 0x7C)) ||
            (*((u8 *)arg1 + 4) == *(u8 *)((u8 *)arg0 + 0x80))) {
            func_1516972C(arg0);
        }
    }
}
void func_15169260(void *, s32, s32, u8);
typedef struct {
    s32 field0;
    s32 field4;
} Func15133E3CData;
extern Func15133E3CData D_800A3860;

void func_15133E3C(s32 arg0, u8 arg1) {
    Func15133E3CData sp18;

    sp18 = D_800A3860;
    func_15169260(&sp18, 2, arg0, arg1);
}
/* Call context: func_15133EEC: unique active project prototype */
s32 func_15133EEC(s32, u16, u8, s32);

void func_15133E84(s32 arg0, void *arg1, s32 arg2) {
    func_15133EEC(arg0, *(u16 *)((u8 *)arg1 + 0x170), *(u8 *)((u8 *)arg1 + 0x172), *(s32 *)((u8 *)arg1 + 0x174));
}
/* Call context: func_15133EEC: unique active project prototype */

void func_15133EB8(s32 arg0, void *arg1, s32 arg2) {
    func_15133EEC(arg0, *(u16 *)((u8 *)arg1 + 0x174), *(u8 *)((u8 *)arg1 + 0x176), *(s32 *)((u8 *)arg1 + 0x178));
}
typedef struct Game15F680TextureCommand {
    s32 *source;
    u8 pad4[6];
    u8 mode;
    u8 count;
} Game15F680TextureCommand;

typedef struct Game15F680TextureLocals {
    s32 offset;
    u8 pad4[6];
    u8 count;
    u8 mode;
} Game15F680TextureLocals;

s32 func_1510D0EC(s32, s32 *, s32, s32);
extern Game15F680TextureCommand D_80090B60[];

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 func_15133EEC(s32 arg0, u16 arg1, u8 arg2, s32 arg3) {
    s32 source;
    u8 mode;
    u8 count;
    s32 result;
    s32 offset;

    source = *D_80090B60[arg1].source;
    mode = D_80090B60[arg1].mode;
    count = D_80090B60[arg1].count;
    result = func_1510D0EC(source, &offset, arg3, 0);
    { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(arg2 * 4, 0, 16); command->w1 = result; }
    if (mode == 2) {
        { Game15F680Command *command = (Game15F680Command *)arg0; arg0 += sizeof(Game15F680Command); command->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL((arg2 + 1) * 4, 0, 16); command->w1 = result + offset - (count == 1 ? 0x200 : 0x20); }
    }
    return arg0;
}
s32 func_15133EEC(s32, u16, u8, s32);               /* extern */

s32 func_15133FD8(s32 arg0, u8 *arg1, s32 arg2) {
    s32 var_s0;
    u8 *temp_v0;
    u8 *records;
    u8 *count_ptr;
    s32 next_result;

    records = arg1 + 0x170;
    count_ptr = records;
    var_s0 = 0;
    if (*records > 0) {
        do {
            temp_v0 = (u8 *)((s32)records + (var_s0 * 8));
            next_result = func_15133EEC(arg0, *(u16 *)((u8 *)temp_v0 + 4), *(u8 *)((u8 *)temp_v0 + 6), *(s32 *)((u8 *)temp_v0 + 8));
            var_s0 = (u8)(var_s0 + 1);
            arg0 = next_result;
        } while (var_s0 < *count_ptr);
    }
    return arg0;
}

typedef s32 (*Game15F680ProbeCallback)(void *, f32, f32, f32, f32);
typedef s32 (*Game15F680Sweep)(void *, void *, f32, f32, f32);
typedef void (*Game15F680Hook)(void);

s32 func_150CBE88(void *);
s32 func_150CCCB4(void *);
s32 func_150CB008(void *);
void func_151B5E94(void *);
void func_151B6254(u8 *);
s32 func_150CA07C(void *);
s32 func_151B9214(u8 *);
s32 func_151C1180(void *);
s32 func_151D3D50(u8 *);
s32 func_151B8B40(void *);
s32 func_1515452C(u8 *);
s32 func_150F23E0(u8 *);
s32 func_150E971C(void *);
s32 func_15154A88(u8 *);
s32 func_150F78B4(void *);
s32 func_150F81BC(void *);
s32 func_1519ED24(void *);
s32 func_150F48D0(void *);
s32 func_151C7038(void *);
s32 func_150C5310(void *);
s32 func_150B963C(void *);
s32 func_1518AD20(void *);
s32 func_1518B1AC(void *);
s32 func_1518B1D8(void *);
s32 func_151A73EC(void *);
s32 func_150C7670(void *);
s32 func_150F4A38(void *);
s32 func_150B89E0(void *, f32, f32, f32, f32, s32);
s32 func_150BCFB8(void *, s32, s32, s32, f32);
s32 func_150E5810(void *, s32, s32, s32, f32, void *);
s32 func_151A743C(void *, f32, s32, f32, f32);
s32 func_150B36AC(void *, s32, s32, s32, f32);
s32 func_151389A8(void *, s32, s32, s32, f32, s32);
s32 func_15139578(void *, s32, s32, s32, f32, s32);
s32 func_150C01DC(void *, s32, s32, s32, f32);
s32 func_150C0648(void *, f32, f32, f32, f32, s32);
s32 func_150B8F44(void *, void *, f32, f32, f32);
void func_151A7908(void *);
void func_151B5FCC(void *);
s32 func_150B9D14(void *, void *);
s32 func_150C773C(void *, s32);
s32 func_151B9310(s32, void *);
void func_151C15FC(void *);
void func_150B02F0(void *);
void func_151C1628(void *);
void func_150B031C(void *);
void func_151C1814(u8 *, u8 *, u8);
void func_1513B0B8(void *, s32, u8);
void func_150F4CFC(void *, u8, u8);
s32 func_150AE2A0(Game15F680TransformState *);

/*
 * This unit's complete .data section, the particle callback tables at
 * 0x800898B0-0x80089A1C plus end-of-object padding to 0x80089A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game15F680Update D_800898B0[] = {
    NULL,
    (Game15F680Update)func_15132DDC,
    (Game15F680Update)func_150CBE88,
    (Game15F680Update)func_150CCCB4,
    (Game15F680Update)func_150CB008,
    (Game15F680Update)func_151B5E94,
    (Game15F680Update)func_151B6254,
    (Game15F680Update)func_150CA07C,
    (Game15F680Update)func_151337C0,
    (Game15F680Update)func_151B9214,
    (Game15F680Update)func_151C1180,
    (Game15F680Update)func_150AE2A0,
    (Game15F680Update)func_151D3D50,
    (Game15F680Update)func_15133894,
    (Game15F680Update)func_151B8B40,
    (Game15F680Update)func_1515452C,
    (Game15F680Update)func_150F23E0,
    (Game15F680Update)func_150E971C,
    (Game15F680Update)func_15154A88,
    (Game15F680Update)func_150F78B4,
    (Game15F680Update)func_150F81BC,
    (Game15F680Update)func_1519ED24,
    (Game15F680Update)func_150F48D0,
    (Game15F680Update)func_151C7038,
    (Game15F680Update)func_150C5310,
};
Game15F680Update D_80089914[] = {
    NULL,
    (Game15F680Update)func_150B963C,
    (Game15F680Update)func_1518AD20,
    (Game15F680Update)func_1518B1AC,
    (Game15F680Update)func_1518B1D8,
    (Game15F680Update)func_151A73EC,
    (Game15F680Update)func_150C7670,
    (Game15F680Update)func_150F4A38,
};
Game15F680MotionCallback D_80089934[] = {
    NULL,
    (Game15F680MotionCallback)func_150B89E0,
    (Game15F680MotionCallback)func_150BCFB8,
    (Game15F680MotionCallback)func_150E5810,
    (Game15F680MotionCallback)func_151A743C,
    (Game15F680MotionCallback)func_150B36AC,
    (Game15F680MotionCallback)func_151339D4,
    (Game15F680MotionCallback)func_15133A50,
    (Game15F680MotionCallback)func_151389A8,
    (Game15F680MotionCallback)func_15139578,
    (Game15F680MotionCallback)func_15133B98,
    (Game15F680MotionCallback)func_15133D20,
    (Game15F680MotionCallback)func_15133C58,
    (Game15F680MotionCallback)func_150C01DC,
    (Game15F680MotionCallback)func_150C0648,
};
Game15F680ProbeCallback D_80089970[] = {
    NULL,
};
Game15F680Sweep D_80089974[] = {
    NULL,
    (Game15F680Sweep)func_150B8F44,
};
Game15F680Cleanup D_8008997C[] = {
    NULL,
    (Game15F680Cleanup)func_151A7908,
    (Game15F680Cleanup)func_151B5FCC,
};
Game15F680Update D_80089988[] = {
    (Game15F680Update)func_151332DC,
};
Game15F680Callback D_8008998C[] = {
    (Game15F680Callback)func_15133510,
    (Game15F680Callback)func_150B9D14,
    (Game15F680Callback)func_15133760,
    (Game15F680Callback)func_150C773C,
    (Game15F680Callback)func_151B9310,
    (Game15F680Callback)func_15133A94,
};
Game15F680Draw D_800899A4[] = {
    (Game15F680Draw)func_15133E84,
    (Game15F680Draw)func_15133EB8,
    (Game15F680Draw)func_15133FD8,
};
Game15F680Hook D_800899B0[] = {
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_151C15FC,
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_15132570,
    (Game15F680Hook)func_150B02F0,
    (Game15F680Hook)func_15132570,
};
Game15F680Hook D_800899D4[] = {
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_151C1628,
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_1513259C,
    (Game15F680Hook)func_150B031C,
    (Game15F680Hook)func_1513259C,
};
Game15F680EventCallback D_800899F8[] = {
    NULL,
    (Game15F680EventCallback)func_151C1814,
    NULL,
    NULL,
    NULL,
    (Game15F680EventCallback)func_15133DE8,
    (Game15F680EventCallback)func_1513B0B8,
    NULL,
    (Game15F680EventCallback)func_150F4CFC,
};
