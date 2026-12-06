#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E4070.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150B6C90
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150B6C90(void);
void func_150B6D34(void);
void func_150B6D78(void);
void func_150B7484(void);
void func_150B7560(void);
void func_150B765C(void);
void func_150B768C(void);
void func_150B77A8(void);
void func_150B791C(void);
extern s8 D_800D9890;

void func_150B6BC0(s32 arg0) {
    switch ((u8)D_800D9890) {
    case 1:
        func_150B6C90();
        return;
    case 2:
        func_150B6D34();
        return;
    case 4:
        func_150B6D78();
        return;
    case 5:
        func_150B7484();
        return;
    case 6:
        func_150B7560();
        return;
    case 7:
        func_150B765C();
        return;
    case 8:
        func_150B77A8();
        return;
    case 9:
        func_150B768C();
        return;
    case 10:
        func_150B791C();
    default:
        return;
    }
}
extern s32 D_800BE9E8;
extern void *D_800D9894;
extern void *D_800D9898;
extern s32 D_800D989C;
extern s32 D_800D98A0;
extern void *D_800D98C0;
extern s8 D_800D9890;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150B6C90 CURRENT (530) */
void func_150B6C90(void) {
    u32 var_v0;
    u32 var_v1;

    if (D_800D9894 != 0) {
        func_1516972C(D_800D9894);
    }
    D_800D9894 = func_151A4FD0(0, 0, 0xFF, 0, 0, D_800BE9E8, 0, 0);
    D_800D9890 = 3;
    var_v0 = (u32)&D_800D98A0;
    D_800D989C = 0;
    var_v1 = (u32)&D_800D98C0;
    D_800D9898 = 0;
clear_words:
        var_v0 += 16;
        *(s32 *)(var_v0 - 12) = 0;
        *(s32 *)(var_v0 - 8) = 0;
        *(s32 *)(var_v0 - 4) = 0;
        *(s32 *)(var_v0 - 16) = 0;
    if (var_v0 != var_v1) {
        goto clear_words;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150B6C90 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_E4070/func_150B6C90.s")
extern void *D_800D9898;
extern void *D_800D98A4;
extern s8 D_800D9890;

typedef struct GameE4070Slots {
    u8 pad0[0x14];
    void *entries[3];
} GameE4070Slots;

void func_150B6D34(void) {
    s32 i;
    void *temp_v0;

    for (i = 0; i < 3; i++) {
        temp_v0 = ((GameE4070Slots *)&D_800D9898)->entries[i];
        if (temp_v0 != 0) {
            *(s32 *)((u8 *)temp_v0 + 0x20) = 1;
        }
    }
    D_800D9890 = 3;
}
extern void *D_800D9894;
extern void *D_800D98C0;
extern s8 D_800D9890;

void func_150B6D78(void) {
    void **var_s0;
    void **var_s1;
    void *temp_a0;

    if (D_800D9894 != 0) {
        func_1516972C(D_800D9894);
        D_800D9894 = 0;
    }
    var_s1 = (var_s0 = &D_800D9898, &D_800D98C0);
    do {
        temp_a0 = *var_s0;
        if (temp_a0 != 0) {
            func_1516972C(temp_a0);
            *var_s0 = 0;
        }
        var_s0 += 1;
    } while (var_s0 != var_s1);
    D_800D9890 = 3;
}
extern s32 D_800BE9E4;

void func_150B6DFC(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x34) = (s16) (*(s16 *)((u8 *)arg0 + 0x34) + (D_800BE9E4 * 0x30));
    if (*(s16 *)((u8 *)arg0 + 0x34) >= 0x801) {
        *(s16 *)((u8 *)arg0 + 0x34) = -0xC00;
    }
}
/* The effect allocator reserves 0x4C bytes and copies its 0x3C-byte payload at +0x10. */
typedef struct {
    u8 unknown00[0x10];
    void *resource;
    u8 unknown14[4];
    s32 target_phase;
    s32 target_y;
    s32 cycles;
    s16 lifetime;
    s16 phase;
    u8 unknown28[4];
    f32 x;
    f32 y;
    u8 unknown34[8];
    s16 width;
    s16 height;
    s8 callback;
    u8 frame_count;
    u8 unknown42[3];
    u8 opacity;
    u8 unknown46[6];
} GameE4070Effect;

extern u8 D_80091918;

void func_150B6E3C(GameE4070Effect *effect) {
    s32 distance;
    s32 opacity;
    // RULE-EXCEPTION: dead store, the compiler deletes this initialiser but it makes dist the first float range so the reference colours |y - target| f0, y f2, target f12 (0x150B6E64 lwc1 $f2,48(a0); 0x150B6E84 sub.s $f0,$f2,$f12); without it y/target take f0/f2 (210); any initial value scores 0
    f32 dist = 0.0f;

    // RULE-EXCEPTION: write-only store, dist is never read but the ternary arms assign it so |y - target| is computed in f0 (0x150B6E64 lwc1 $f2,48(a0); 0x150B6E84 sub.s $f0,$f2,$f12); the arms without the assignments score 210
    if (effect->cycles == 0 || effect->phase != effect->target_phase ||
        (effect->y < (f32)effect->target_y ? (dist = -(effect->y - (f32)effect->target_y)) : (dist = effect->y - (f32)effect->target_y)) > (f32)(D_800BE9E4 * 3)) {
        effect->y -= (f32)(D_800BE9E4 * 3);
        if (effect->y <= 140.0f) {
            effect->phase += 0x100;
            if (effect->phase >= (effect->frame_count << 8)) {
                effect->phase = 0;
            }
            effect->y = 200.0f - (140.0f - effect->y);
        }
        if (effect->y < 170.0f) {
            distance = (s32)-(effect->y - 170.0f);
        } else {
            distance = (s32)(effect->y - 170.0f);
        }
        opacity = 0xFF - distance * 8;
        if (opacity < 0) {
            opacity = 0;
        }
        effect->opacity = opacity;
    } else {
        effect->y = effect->target_y;
        if (effect->target_y == 170) {
            // RULE-EXCEPTION: in-place, the reference loads the opacity straight into its accumulator and adds in place (0x150B6FC4 lbu v1,69(a0); addu v1,v1,t3); the joined form scores 150
            opacity = effect->opacity;
            opacity += D_800BE9E4 * 8;
            if (opacity >= 0x100) {
                effect->cycles++;
                if (effect->cycles == 3) {
                    effect->resource = &D_80091918;
                    effect->callback = 8;
                    effect->opacity = 0xFF;
                    effect->width = 0x80;
                    effect->height = 0x10;
                    effect->phase = 0;
                    effect->target_phase = 0;
                    return;
                }
                opacity = 0;
            }
            effect->opacity = opacity;
        } else {
            if (effect->y < 170.0f) {
                distance = (s32)-(effect->y - 170.0f);
            } else {
                distance = (s32)(effect->y - 170.0f);
            }
            opacity = 0xFF - distance * 9;
            if (opacity < 0) {
                opacity = 0;
            }
            effect->opacity = opacity;
        }
    }
}
void func_150B709C(void *arg0) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = *(s32 *)((u8 *)arg0 + 0x18);
    if (var_v0 == 0x1E) {
        var_v1 = *(u8 *)((u8 *)arg0 + 0x45);
        var_v1 += D_800BE9E4 * 8;
        if (var_v1 >= 0x100) {
            var_v1 = 0;
        }
        *(u8 *)((u8 *)arg0 + 0x45) = (u8) var_v1;
    }
    var_v0 += D_800BE9E4 * 2;
    if (var_v0 >= 0x1F) {
        var_v0 = 0x1E;
    }
    *(s32 *)((u8 *)arg0 + 0x18) = var_v0;
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (((s32) (var_v0 * -0x54) / 30) + 0xE6);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (((s32) (var_v0 * -0x32) / 30) + 0xAA);
}
void func_150B71A8(void *arg0) {
    s32 temp_v0_2;
    s32 limit;

    limit = 0x1000;
    if (limit != *(s16 *)((u8 *)arg0 + 0x38)) {
        *(s16 *)((u8 *)arg0 + 0x38) = (s16) (*(s16 *)((u8 *)arg0 + 0x38) + ((u32)D_800BE9E4 << 8));
        if (*(s16 *)((u8 *)arg0 + 0x38) >= 0x1001) {
            *(s16 *)((u8 *)arg0 + 0x38) = limit;
        }
    } else {
        temp_v0_2 = *(s16 *)((u8 *)arg0 + 0x3A);
        if (limit != temp_v0_2) {
            *(s16 *)((u8 *)arg0 + 0x3A) = (s16) (temp_v0_2 + ((u32)D_800BE9E4 << 8));
            if (*(s16 *)((u8 *)arg0 + 0x3A) >= 0x1001) {
                *(s16 *)((u8 *)arg0 + 0x3A) = limit;
            }
        }
    }
}
typedef struct {
    void *resource;
    void *resource2;
    s32 field08;
    s32 field0C;
    s32 field10;
    s16 position[3];
    u8 pad1A[2];
    f32 scale_x;
    f32 scale_y;
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    u8 field30;
    u8 field31;
    u8 field32;
    u8 field33;
    u8 field34;
    u8 field35;
    u8 field36;
    u8 field37;
    u8 field38;
    u8 field39;
} GameE4070Descriptor;

extern u8 D_80091924;
extern s32 D_800BE638;

void func_150B7220(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GameE4070Descriptor descriptor;
    s32 y;
    s32 extent;
    s32 width;

    // RULE-EXCEPTION: copy, y holds arg1 in callee-saved $s2 (move $s2,$a1 at 0x150B7230); arg1 throughout gives frame 0x70 not 0x80 (score 4018)
    y = arg1;
    descriptor.resource = &D_80091924;
    descriptor.field08 = (arg0 << 16) | (y & 0xFFFF);
    descriptor.field28 = 0x1000;
    descriptor.field2A = 0x1000;
    descriptor.field0C = arg2;
    descriptor.position[0] = arg2;
    descriptor.position[2] = 0;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field2C = 0x10;
    descriptor.field2E = 0x10;
    descriptor.field30 = 7;
    descriptor.field31 = 2;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field36 = 7;
    descriptor.field37 = 0x11;
    width = D_800BE638;
    if (arg0 < (width >> 1)) {
        extent = width - arg0;
    } else {
        extent = arg0;
    }
    descriptor.field10 = (arg0 << 16) | ((y - extent) & 0xFFFF);
    descriptor.field39 = 0;
    descriptor.position[1] = 0;
    descriptor.scale_x = arg0;
    descriptor.scale_y = y - extent;
    func_15169900(&descriptor, arg3);
    descriptor.field10 = (arg0 << 16) | ((y + extent) & 0xFFFF);
    descriptor.field39 = 8;
    descriptor.scale_y = y + extent;
    func_15169900(&descriptor, arg3);
    descriptor.scale_x = arg0 - extent;
    // RULE-EXCEPTION: interchangeable, arg1 read beside its copy y lowers y's priority so extent takes $s1 (sw $s2,0x20($sp) at 0x150B7224); y here swaps $s1/$s2 (score 73); arg1 in the next field10 also scores 0
    descriptor.field10 = ((arg0 - extent) << 16) | (arg1 & 0xFFFF);
    descriptor.field39 = 4;
    descriptor.position[1] = 0x100;
    descriptor.scale_y = y;
    func_15169900(&descriptor, arg3);
    descriptor.field10 = ((arg0 + extent) << 16) | (y & 0xFFFF);
    descriptor.field39 = 0;
    descriptor.scale_x = arg0 + extent;
    func_15169900(&descriptor, arg3);
}
void func_150B73F0(void *arg0) {
    s16 target_y;
    s16 target_x;
    s16 scale;
    s16 start_y;
    s32 divisor;
    s16 start_x;
    s32 temp_lo;

    start_x = *(s16 *)((u8 *)arg0 + 0x18);
    start_y = *(s16 *)((u8 *)arg0 + 0x1A);
    target_x = *(s16 *)((u8 *)arg0 + 0x20);
    target_y = *(s16 *)((u8 *)arg0 + 0x22);
    divisor = *(s32 *)((u8 *)arg0 + 0x1C);
    scale = *(s16 *)((u8 *)arg0 + 0x24);
    temp_lo = (scale * 0x10000) / divisor;
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (((s32) ((target_x - start_x) * temp_lo) >> 0x10) + start_x);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (((s32) ((target_y - start_y) * temp_lo) >> 0x10) + start_y);
}


extern u8 D_800918DC;

void func_150B7484(void) {
    GameE4070Descriptor descriptor;

    descriptor.field31 = 1;
    descriptor.field2C = 0x58;
    descriptor.scale_x = 60.0f;
    descriptor.scale_y = 60.0f;
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.position[2] = 0;
    descriptor.field2E = 0x58;
    descriptor.field30 = 6;
    descriptor.resource = &D_800918DC;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field39 = 0;
    descriptor.field36 = 7;
    descriptor.field37 = 0x15;
    descriptor.field38 = 1;
    descriptor.field28 = 0x51;
    descriptor.field2A = 0x51;
    if (D_800D9898 != 0) {
        func_1516972C(D_800D9898);
    }
    D_800D9898 = func_15169968(&descriptor);
    D_800D9890 = 3;
}
void func_150B7560(void) {
    GameE4070Descriptor descriptor;

    if (D_800D9898 != 0) {
        func_1516972C(D_800D9898);
        D_800D9898 = 0;
    }
    descriptor.position[2] = 0x4D;
    descriptor.field31 = 0xF;
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.field2C = 0x58;
    descriptor.field2E = 0x58;
    descriptor.field30 = 0;
    descriptor.resource = &D_800918DC;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field36 = 7;
    descriptor.field37 = 0x11;
    descriptor.field38 = 1;
    descriptor.field39 = 0;
    descriptor.field28 = 0x1000;
    descriptor.field2A = 0x1000;
    descriptor.scale_x = 60.0f;
    descriptor.scale_y = 60.0f;
    if (D_800D98A4 != 0) {
        func_1516972C(D_800D98A4);
    }
    D_800D98A4 = func_15169968(&descriptor);
    D_800D9890 = 3;
}
void func_150B76BC(s32 arg0, s32 arg1);
extern s8 D_800D9890;

void func_150B765C(void) {
    func_150B76BC(0x3C, 1);
    D_800D9890 = 3;
}
void func_150B768C(void) {
    func_150B76BC(0xE6, 2);
    D_800D9890 = 3;
}
extern u8 D_800918E8;

void func_150B76BC(s32 arg0, s32 arg1) {
    GameE4070Descriptor descriptor;

    descriptor.scale_x = arg0;
    descriptor.scale_y = 170.0f;
    descriptor.field31 = 1;
    descriptor.field2C = 0x58;
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.position[2] = 0;
    descriptor.field2E = 0x40;
    descriptor.field30 = 6;
    descriptor.resource = &D_800918E8;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field39 = 0;
    descriptor.field36 = 7;
    descriptor.field37 = 0x15;
    descriptor.field38 = 1;
    descriptor.field28 = 0x51;
    descriptor.field2A = 0x51;
    if ((&D_800D9898)[arg1] != 0) {
        func_1516972C((&D_800D9898)[arg1]);
    }
    (&D_800D9898)[arg1] = func_15169968(&descriptor);
}
extern u8 D_800918F4;
extern u8 D_80091900;

void func_150B77A8(void) {
    GameE4070Descriptor descriptor;

    if ((&D_800D9898)[1] != 0) {
        func_1516972C((&D_800D9898)[1]);
        (&D_800D9898)[1] = 0;
    }
    descriptor.scale_x = 60.0f;
    descriptor.scale_y = 170.0f;
    descriptor.field2C = 0x40;
    descriptor.field2E = 0x40;
    descriptor.field30 = 4;
    descriptor.resource = &D_800918F4;
    descriptor.resource2 = &D_80091900;
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.position[2] = 0;
    descriptor.field31 = 0;
    descriptor.field24 = -0x800;
    descriptor.field26 = 9;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0xFF;
    descriptor.field36 = 0xD;
    descriptor.field37 = 0x12;
    descriptor.field38 = 2;
    descriptor.field39 = 3;
    descriptor.field28 = 0x1000;
    descriptor.field2A = 0x1000;
    if ((&D_800D9898)[4] != 0) {
        func_1516972C((&D_800D9898)[4]);
    }
    (&D_800D9898)[4] = func_15169968(&descriptor);
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.field2C = 0x58;
    descriptor.field2E = 0x40;
    descriptor.field30 = 0;
    descriptor.field36 = 7;
    descriptor.field37 = 0x11;
    descriptor.resource = &D_800918E8;
    descriptor.field38 = 1;
    if ((&D_800D9898)[8] != 0) {
        func_1516972C((&D_800D9898)[8]);
    }
    (&D_800D9898)[8] = func_15169968(&descriptor);
    D_800D9890 = 3;
}
extern u8 D_8009190C;

void func_150B791C(void) {
    GameE4070Descriptor descriptor;

    if ((&D_800D9898)[2] != 0) {
        func_1516972C((&D_800D9898)[2]);
        (&D_800D9898)[2] = 0;
    }
    descriptor.scale_x = 230.0f;
    descriptor.field31 = 3;
    descriptor.field2C = 0x40;
    descriptor.field2E = 0x10;
    descriptor.field30 = 5;
    descriptor.field24 = 0;
    descriptor.field26 = 0;
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.position[2] = 0;
    descriptor.resource = &D_8009190C;
    descriptor.scale_y = 150.0f;
    descriptor.field0C = (s32)descriptor.scale_y;
    descriptor.resource2 = 0;
    descriptor.field08 = 0;
    descriptor.field10 = 0;
    descriptor.field32 = 0xFF;
    descriptor.field33 = 0;
    descriptor.field34 = 0;
    descriptor.field35 = 0x80;
    descriptor.field36 = 7;
    descriptor.field37 = 0x11;
    descriptor.field38 = 1;
    descriptor.field39 = 0;
    descriptor.field28 = 0x1000;
    descriptor.field2A = 0x1000;
    if ((&D_800D9898)[5] != 0) {
        func_1516972C((&D_800D9898)[5]);
    }
    (&D_800D9898)[5] = func_15169968(&descriptor);
    descriptor.position[1] = 0x100;
    descriptor.field08 = 0x100;
    descriptor.scale_y = 170.0f;
    descriptor.field0C = (s32)descriptor.scale_y;
    descriptor.field35 = 0xFF;
    if ((&D_800D9898)[6] != 0) {
        func_1516972C((&D_800D9898)[5]);
    }
    (&D_800D9898)[6] = func_15169968(&descriptor);
    descriptor.position[1] = 0x200;
    descriptor.field08 = 0x200;
    descriptor.scale_y = 190.0f;
    descriptor.field0C = (s32)descriptor.scale_y;
    descriptor.field35 = 0x80;
    if ((&D_800D9898)[7] != 0) {
        func_1516972C((&D_800D9898)[5]);
    }
    (&D_800D9898)[7] = func_15169968(&descriptor);
    descriptor.position[0] = 0;
    descriptor.position[1] = 0;
    descriptor.position[2] = 0;
    descriptor.field31 = 0;
    descriptor.field2C = 0x58;
    descriptor.field2E = 0x40;
    descriptor.field35 = 0xFF;
    descriptor.field30 = 0;
    descriptor.resource = &D_800918E8;
    descriptor.scale_x = 230.0f;
    descriptor.scale_y = 170.0f;
    if ((&D_800D9898)[9] != 0) {
        func_1516972C((&D_800D9898)[9]);
    }
    (&D_800D9898)[9] = func_15169968(&descriptor);
    D_800D9890 = 3;
}
