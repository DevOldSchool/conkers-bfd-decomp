#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/blood.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_blood.md
 */

typedef struct {
    s32 value[3];
} Blood38424Ids3;

typedef struct {
    s32 value[4];
} Blood38424Ids4;

typedef struct {
    s32 value[2];
} Blood38424Ids2;

typedef struct BloodA24CLookup {
    u16 values[4];
} BloodA24CLookup;

/* Tables of the fragment and burst effects. The ROM has them in two runs, with the two strings of
 * func_15135670 and then the 20 fragment profiles at D_800A3FD8 between them. The compiler writes
 * tables and string literals in source order, so the second run is defined after func_15135670.
 * Only the profiles are not defined here.
 *
 * First run, indexed by the profile number func_15134070 gives an actor's model (0 to 19): D_80089A20
 * points to the 20 lists of fragment model ids, D_800A3F14 gives their lengths and D_800A3F64 the
 * variant passed on with each; D_800A3C30 holds the fragment scales, all 1.0 (func_15136C3C,
 * func_1513783C; game_1028F0 reads the lists and lengths as well).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A3C30[15] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
const s32 D_800A3C6C[10] = { 2, 3, 58, 59, 59, 61, 61, 62, 60, 60 };
const s32 D_800A3C94[8] = { 2, 3, 48, 146, 146, 145, 49, 49 };
const s32 D_800A3CB4[8] = { 2, 3, 68, 70, 70, 71, 69, 69 };
const s32 D_800A3CD4[8] = { 2, 3, 73, 73, 75, 76, 74, 74 };
const s32 D_800A3CF4[8] = { 2, 3, 129, 128, 127, 127, 126, 126 };
const s32 D_800A3D14[8] = { 2, 3, 178, 160, 160, 161, 159, 159 };
const s32 D_800A3D34[8] = { 2, 3, 178, 157, 157, 158, 156, 156 };
const s32 D_800A3D54[10] = { 2, 3, 58, 142, 142, 61, 61, 143, 144, 144 };
const s32 D_800A3D7C[8] = { 2, 3, 187, 172, 172, 174, 173, 173 };
const s32 D_800A3D9C[8] = { 2, 3, 188, 175, 175, 177, 176, 176 };
const s32 D_800A3DBC[12] = { 149, 149, 150, 151, 149, 149, 45, 46, 45, 46, 149, 149 };
const s32 D_800A3DEC[8] = { 2, 3, 152, 153, 153, 155, 154, 154 };
const s32 D_800A3E0C[8] = { 2, 3, 192, 192, 194, 195, 193, 193 };
const s32 D_800A3E2C[7] = { 231, 231, 216, 216, 231, 215, 215 };
const s32 D_800A3E48[10] = { 2, 3, 220, 220, 219, 219, 219, 218, 217, 217 };
const s32 D_800A3E70[8] = { 2, 3, 222, 222, 232, 68, 221, 221 };
const s32 D_800A3E90[9] = { 226, 226, 225, 225, 223, 227, 229, 224, 224 };
const s32 D_800A3EB4[8] = { 226, 226, 213, 213, 211, 214, 212, 212 };
const s32 D_800A3ED4[7] = { 14, 14, 14, 14, 14, 14, 14 };
const s32 D_800A3EF0[9] = { 2, 3, 50, 23, 23, 51, 51, 26, 26 };
const s32 D_800A3F14[20] = { 10, 8, 8, 8, 8, 8, 8, 10, 8, 8, 12, 8, 8, 7, 10, 8, 9, 8, 7, 9 };
const s32 D_800A3F64[20] = { 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 12, 11, 11, 13, 11, 11, 11, 11, 10, 11 };

typedef struct BloodState {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0xA];
    u8 unk28;
    u8 pad29[0x14];
    u8 field3D;
    u8 pad3E[0x6];
    u16 field44;
    u8 pad46[0xA];
    u8 field50;
    u8 pad51[0xF];
    s32 flags60;
    u8 pad64[0x10C];
    s32 unk170;
} BloodState;

void func_151BC5A4(BloodState *arg0, s32 arg1, u8 arg2);
void func_1513A5E0(s32 arg0, u8 arg1, s32 arg2);

enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_WEASEL_GUARD_TALL_VARIANT = 17,
    MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT = 20,
    MODEL_UGA_BUGA_BLUE_HEADGEAR = 22,
    MODEL_TNT_IMP = 52,
    MODEL_ROCKMAN_BOW_TIE = 56,
    MODEL_WISE_GUY = 59,
    MODEL_ROBO_SPIDER = 71,
    MODEL_SHC_SOLDIER = 88,
    MODEL_TEDIZ = 90,
    MODEL_RODENT = 91,
    MODEL_TEDIZ_AMMUNITION_BELT = 95,
    MODEL_GREGG_THE_GRIM_REAPER_SCYTHE = 112,
    MODEL_TEDIZ_VARIANT_1 = 116,
    MODEL_TEDIZ_VARIANT_2 = 117,
    MODEL_TEDIZ_VARIANT_3 = 122,
    MODEL_SHC_SOLDIER_VARIANT = 128,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM = 135,
    MODEL_UGA_BUGA = 136,
    MODEL_SURF_PUNK_SUNGLASSES = 144,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM = 152,
    MODEL_VILLAGER_BROWN_HAT = 156,
    MODEL_VILLAGER_STRIPED_BONNET = 157,
    MODEL_ZOMBIE_DARK_SUIT = 159,
    MODEL_ZOMBIE_PURPLE_DRESS = 160,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT = 176,
    MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT = 177,
    MODEL_GREGG_THE_GRIM_REAPER_HOODED = 178,
    MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE = 180
};

/*
 * Descriptive role: actor_get_fragment_effect_profile_index.
 * Actor model byte +0x04 selects a shared 20-entry descriptor/fragment
 * profile, or 99 when unsupported. The profile indexes D_800A3FD8,
 * D_80089A20 and D_800A3F14; it is not a bank or model ID.
 */
s32 func_15134070(void *arg0) {
    switch (*((u8 *)arg0 + 4)) {
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        return 0xE;
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        return 0xF;
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        return 0x10;
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        return 0x11;
    case 0xAB:
        return 0x12;
    case MODEL_ROCKMAN:
    case MODEL_ROCKMAN_BOW_TIE:
    case MODEL_ROCKWOMAN:
        return 0xD;
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
        return 0xC;
    case MODEL_TNT_IMP:
        return 0xB;
    case MODEL_ROBO_SPIDER:
        return 0xA;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_WISE_GUY:
        return 1;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
        return 2;
    case MODEL_SHC_SOLDIER:
    case MODEL_RODENT:
    case MODEL_SHC_SOLDIER_VARIANT:
        return 3;
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
        return 4;
    case MODEL_VILLAGER_BROWN_HAT:
        return 5;
    case MODEL_VILLAGER_STRIPED_BONNET:
        return 6;
    case MODEL_CONKER_BLACK_OUTFIT:
        return 7;
    case MODEL_ZOMBIE_PURPLE_DRESS:
        return 8;
    case MODEL_ZOMBIE_DARK_SUIT:
        return 9;
    case 0x9A:
        return 0x13;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        return 0;
    default:
        return 0x63;
    }
}
s32 func_1513416C(QuadEffect *arg0) {
    short temp_v0;

    temp_v0 = arg0->timer;
    if (temp_v0 < 0x20) {
        arg0->alpha = (char)(temp_v0 * 8);
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void func_15143134(const f32 *, f32 *, s32);

void *func_1513418C(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void *temp_v0;
    void *sp24;
    u8 *temp_v1;
    u8 temp_a0;
    void *temp_v0_2;
    f32 one;
    f32 denominator;
    f32 zero;

    temp_v0 = func_15167A68(0x28, arg3, arg1 + 0x58, 1, (s32)arg2, 1);
    if (temp_v0 == (void *)0) {
        return (void *)0;
    }
    sp24 = temp_v0;
    func_10022EC0((u8 *)sp24 + 0x10, arg0, 0x30);
    temp_a0 = *(u8 *)((u8 *)sp24 + 0x3A);
    if (temp_a0 & 2) {
        temp_v0_2 = *(void **)((u8 *)sp24 + 0x1C);
        if ((*(s32 *)temp_v0_2 == 0) ||
            (*(u8 *)((u8 *)sp24 + 0x18) != *(u8 *)((u8 *)temp_v0_2 + 0x3B))) {
            func_1516972C(sp24);
            return (void *)0;
        }
        temp_v1 = *(u8 **)((u8 *)temp_v0_2 + 0x1D4);
        if ((temp_v1 != 0) && ((*(u8 *)((u8 *)temp_v0_2 + 0x74) & 0xF) != 0xF)) {
            func_15143134((f32 *)((u8 *)sp24 + 0x24),
                          (f32 *)((u8 *)sp24 + 0x40),
                          (s32)((u8 (*)[0x40])temp_v1)[*(u8 *)((u8 *)sp24 + 0x20)]);
        } else {
            *(u8 *)((u8 *)sp24 + 0x3A) = temp_a0 | 8;
        }
    } else {
        *(u8 *)((u8 *)sp24 + 0x3A) = temp_a0 | 0x18;
    }
    *(f32 *)((u8 *)sp24 + 0x4C) = 1.0f / (*(f32 *)((u8 *)sp24 + 0x30) + *(f32 *)((u8 *)sp24 + 0x30));
    *(f32 *)((u8 *)sp24 + 0x50) = 0.0f;
    return sp24;
}
typedef struct BloodDrip {
    u8 pad0[0x10];
    s32 target[2];
    u8 field18;
    u8 pad19[3];
    void *field1C;
    u8 field20;
    u8 pad21[3];
    f32 offset[3];
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;
    s8 callback;
    u8 pad3D[3];
    Vec3f previous;
    f32 inverseDiameter;
    f32 accumulator;
} BloodDrip;

f32 func_150ADA68(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_151342BC(BloodDrip *drip) {
    f32 *source;
    u8 dead;
    u8 flags;
    f32 position[3];
    s32 target;
    u8 *bones;
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;
    s32 index;
    f32 scale;
    f32 distance;

    dead = 0;
    if (drip->flags & 4) {
        drip->lifetime -= D_800BE9E4;
        if (drip->lifetime < 0) {
            dead = 1;
        }
    }
    flags = drip->flags;
    source = (flags & 8) ? position : &drip->previous.x;
    if (flags & 1) {
        position[0] = *(f32 *)((u8 *)drip->field1C + 0x14);
        position[1] = *(f32 *)((u8 *)drip->field1C + 0x18);
        position[2] = *(f32 *)((u8 *)drip->field1C + 0x1C);
    } else {
        if (flags & 2) {
            if ((*(s32 *)drip->field1C == 0) || (*(s32 *)drip->field1C == 8) || (drip->field18 != *((u8 *)drip->field1C + 0x3B))) {
                func_1516972C(drip);
                return;
            }
            bones = *(u8 **)((u8 *)drip->field1C + 0x1D4);
            if ((bones == NULL) || ((*((u8 *)drip->field1C + 0x74) & 0xF) == 0xF)) {
                drip->flags = flags | 8;
                return;
            }
            target = (s32)((u8 (*)[0x40])bones)[drip->field20];
        } else if (!(flags & 0x10)) {
            index = D_800BE9C0 ? 0 : 1;
            target = drip->target[index];
        } else {
            return;
        }
        func_15143134(drip->offset, position, target);
    }
    deltaX = source[0] - position[0];
    deltaY = source[1] - position[1];
    deltaZ = source[2] - position[2];
    distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
    scale = drip->inverseDiameter * distance + 1.0f;
    drip->accumulator += scale * D_800BE9A4 * drip->rate;
    if (drip->accumulator > 7.0f) {
        drip->accumulator = 7.0f;
    }
    if ((drip->flags & 0x20) && (D_800C35EA[0] == 1)) {
        while (drip->accumulator > 1.0f) {
            drip->accumulator -= 1.0f;
        }
    } else {
        while (drip->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = drip->radius + drip->radius;
            fraction = func_150ADA68();
            if (D_80089A70[drip->emitter] != NULL) {
                randomX = func_150ADA68();
                randomY = func_150ADA68();
                D_80089A70[drip->emitter](
                    (position[0] + deltaX * fraction + drip->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + drip->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + drip->radius) - func_150ADA68() * diameter,
                    deltaX, deltaY, deltaZ, drip);
            }
            drip->accumulator -= 1.0f;
        }
    }
    drip->previous = *(Vec3f *)position;
    drip->flags &= ~8;
    if (!dead) {
        if ((drip->callback != -1) && (D_80089AA0[drip->callback](drip) == 0)) {
            dead = 1;
        }
    }
    if (dead) {
        func_1516972C(drip);
    }
}
s32 func_151346D0(s32 arg0, void *arg1, s32 arg2) {
    *((unsigned char *)arg1 + 0x3A) =
        (unsigned char)(*((unsigned char *)arg1 + 0x3A) & 0xFFEF);
    return arg0;
}
void func_151346EC(void *arg0) {
    func_15169804(arg0);
}
void func_1513470C(void *arg0) {
    func_15169824(arg0);
}

void func_1513472C(BloodState *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field3D;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    }
    if (temp_v0 >= 0xA) {
        temp_v0 = 0;
    }
    D_80089AAC[temp_v0]();
}

void func_1513477C(BloodState *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field3D;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    }
    if (temp_v0 >= 0xA) {
        temp_v0 = 0;
    }
    D_80089AD4[temp_v0]();
}
typedef struct Blood347CCState {
    u8 pad00[0x18];
    u8 field18;
    u8 pad19[3];
    s32 field1C;
    u8 pad20[0x1D];
    u8 field3D;
} Blood347CCState;

typedef struct Blood347CCEvent {
    s32 field00;
    union {
        s32 word;
        u8 bytes[4];
    } field04;
    u8 field08;
    u8 field09;
} Blood347CCEvent;

void func_151347CC(Blood347CCState *arg0, Blood347CCEvent *arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = arg2;
    if ((arg2 == 0) || (arg2 == 3)) {
        if ((arg1->field00 == arg0->field1C) ||
            (arg0->field18 == arg1->field04.bytes[0])) {
            func_1516972C(arg0);
        }
    } else if (temp_v0 == 0x11) {
        if ((arg0->field3D == 5) &&
            ((arg1->field00 == arg0->field1C) ||
             (arg0->field18 == arg1->field04.bytes[0]))) {
            func_1516972C(arg0);
        }
    } else if (temp_v0 == 0x16) {
        if ((s32)arg1 == arg0->field1C) {
            func_1516972C(arg0);
        }
    } else if (temp_v0 == 0x2D) {
        temp_v0 = arg1->field00;
        if (temp_v0 == arg0->field1C) {
            arg0->field1C = arg1->field04.word;
            arg0->field18 = arg1->field09;
            return;
        }
        if (arg0->field1C != arg1->field04.word) {
            return;
        }
        arg0->field1C = temp_v0;
        arg0->field18 = arg1->field08;
    }
}
void func_151348F0(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}

void *func_15134908(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void *v0;
    f32 **pp;
    f32 f0;
    f32 f18;

    v0 = func_15167A68(0x2A, arg3, arg1 + 0x40, 1, arg2, 1);
    if (v0 == 0) {
        return 0;
    }
    *((u8 *)(((s32)arg0) + 0x16)) |= 2;
    func_10022EC0(((u8 *)v0) + 0x10, arg0, 0x1C);
    f0 = *((f32 *)(((u8 *)v0) + 0x1C));
    pp = (f32 **)(((u8 *)v0) + 0x10);
    f18 = 1.0f / (f0 + f0);
    *((f32 *)(((u8 *)v0) + 0x2C)) = *pp[0];
    *((f32 *)(((u8 *)v0) + 0x30)) = *pp[1];
    *((f32 *)(((u8 *)v0) + 0x34)) = *pp[2];
    *((f32 *)(((u8 *)v0) + 0x38)) = f18;
    *((f32 *)(((u8 *)v0) + 0x3C)) = 0.0f;
    return v0;
}

typedef struct BloodTrail {
    u8 pad0[0x10];
    f32 *x;
    f32 *y;
    f32 *z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;
    u8 field28;
    s8 callback;
    u8 pad2A[2];
    Vec3f previous;
    f32 inverseDiameter;
    f32 accumulator;
} BloodTrail;

f32 func_150ADA68(void);
f32 sqrtf(f32);
void func_151349D0(BloodTrail *trail) {
    u8 flags;
    f32 position[3];
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;

    position[0] = *trail->x;
    position[1] = *trail->y;
    position[2] = *trail->z;
    if (trail->flags & 4) {
        if ((trail->callback != -1) && (D_80089B18[trail->callback](trail) == 0)) {
            func_1516972C(trail);
            return;
        }
    }
    flags = trail->flags;
    if (flags & 2) {
        trail->flags = flags & ~2;
    } else {
        f32 scale;
        f32 distance;

        deltaX = trail->previous.x - position[0];
        deltaY = trail->previous.y - position[1];
        deltaZ = trail->previous.z - position[2];
        distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
        scale = trail->inverseDiameter * distance + 1.0f;
        trail->accumulator += scale * D_800BE9A4 * trail->rate;
        if (trail->accumulator > 7.0f) {
            trail->accumulator = 7.0f;
        }
        while (trail->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = trail->radius + trail->radius;
            fraction = func_150ADA68();
            if (D_80089AFC[trail->emitter] != NULL) {
                randomX = func_150ADA68();
                randomY = func_150ADA68();
                D_80089AFC[trail->emitter](
                    (position[0] + deltaX * fraction + trail->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + trail->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + trail->radius) - func_150ADA68() * diameter,
                    deltaX, deltaY, deltaZ, trail);
            }
            trail->accumulator -= 1.0f;
        }
    }
    trail->previous = *(Vec3f *)position;
    if (trail->flags & 1) {
        trail->lifetime -= D_800BE9E4;
        if (trail->lifetime < 0) {
            func_1516972C(trail);
        }
    }
}
void func_15134C98(BloodState *arg0, s32 arg1, u8 arg2) {
    if (arg0->unk28 == 1) {
        func_151BC5A4(arg0, arg1, arg2);
    }
}
void func_15134CD4(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}

s32 func_15134CEC(void *arg0) {
    s32 temp_v1;

    temp_v1 = *(u8 *)((u8 *)arg0 + 0x2E);
    *(f32 *)((u8 *)arg0 + 0x70) = (f32) (*(f32 *)((u8 *)arg0 + 0x70) + (0.125f * D_800BE9A4));
    *(f32 *)((u8 *)arg0 + 0x74) = (f32) (*(f32 *)((u8 *)arg0 + 0x74) + (0.08f * D_800BE9A4));
    *(f32 *)((u8 *)arg0 + 0x14) += *(f32 *)((u8 *)arg0 + 0x70) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x1C) += *(f32 *)((u8 *)arg0 + 0x74) * D_800BE9A4;
    if (*(f32 *)((u8 *)arg0 + 0x14) > 130.0f) {
        return 0;
    }
    temp_v1 -= D_800BE9E4 * 2;
    if (temp_v1 < 0) {
        return 0;
    }
    *(u8 *)((u8 *)arg0 + 0x2E) = (u8) temp_v1;
    return 1;
}
/* Call context: func_10022EC0: unique active declaration in the allowed source */
/* Call context: func_15167A68: unique active declaration in the allowed source */
void *func_15134DAC(void *arg0, s32 arg1) {
    void *v1;
    void *v0;
    void *t8;
    s16 t9;
    f32 f0;

    v1 = func_15167A68(0x29, 0, arg1 + 0x80, 1, 0xFF, 1);
    if (v1 == 0) {
        return 0;
    }
    func_10022EC0((void *)((s32)v1 + 0x18), arg0, 0x3C);
    t8 = arg0;
    v0 = v1;
    f0 = 0.0f;
    t9 = ((((((((((*((s16 *)(((s32)t8) + 0x28))) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF);
    *((s16 *)(((s32)v0) + 0x54)) = -t9;
    *((s32 *)(((s32)v0) + 0x10)) = 1;
    *((s32 *)(((s32)v0) + 0x14)) = 0;
    *((f32 *)(((s32)v0) + 0x70)) = f0;
    *((f32 *)(((s32)v0) + 0x74)) = f0;
    *((f32 *)(((s32)v0) + 0x78)) = f0;
    return v0;
}
typedef struct BloodSprayOwner {
    s32 unk0;
    u8 unk_4[0x37];
    u8 unk3B;
    u8 unk_3C[0x38];
    u8 unk74;
    u8 unk_75[0x15F];
    u8 *unk1D4;
} BloodSprayOwner;

typedef struct BloodSpray {
    u8 unk_0[0x10];
    s32 flags;
    u8 unk_14[4];
    u8 unk18;
    u8 unk_19[3];
    BloodSprayOwner *owner;
    u8 unk20;
    u8 unk_21[3];
    Vec3f unk24;
    Vec3f unk30;
    u8 unk3C;
    u8 unk_3D;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    u8 unk_44[2];
    s8 unk46;
    s8 unk47;
    s8 unk48;
    u8 unk_49[3];
    f32 unk4C;
    u8 unk_50;
    s8 unk51;
    u8 unk_52[2];
    s16 unk54;
    u8 unk_56[2];
    Vec3f unk58;
    Vec3f unk64;
    f32 unk70;
    f32 unk74;
    f32 unk78;
} BloodSpray;

extern s32 (*D_80089B1C[])(BloodSpray *);
extern void (*D_80089B38[])(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, BloodSpray *);
extern f32 (*D_80089B5C[])(BloodSpray *);
extern s32 (*D_80089B6C[])(BloodSpray *);
void func_15135424(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15134E48(void *arg0) {
    BloodSpray *spray = arg0;
    u8 remove;
    u8 *bone;

    remove = 0;
    if ((spray->owner->unk0 == 0) || (spray->owner->unk3B != spray->unk18)) {
        remove = 1;
    }
    if (spray->flags & 1) {
        if (remove == 0) {
            if ((spray->owner->unk1D4 != NULL) && ((spray->owner->unk74 & 0xF) != 0xF)) {
                bone = spray->owner->unk1D4 + (spray->unk20 << 6);
                spray->unk54 -= D_800BE9E4;
                if (spray->unk54 < -spray->unk40) {
                    spray->unk54 = spray->unk3E;
                    func_15135424((s32)bone, (s32)&spray->unk24, (s32)&spray->unk30, (s32)&spray->unk58, (s32)&spray->unk64);
                    if ((spray->unk46 != -1) && (D_80089B1C[spray->unk46](spray) == 0)) {
                        remove = 1;
                        spray->unk54 = -1;
                    }
                }
                if (spray->unk54 > 0) {
                    if (spray->unk48 != -1) {
                        spray->unk74 = D_80089B5C[spray->unk48](spray);
                    }
                    spray->unk70 += spray->unk4C * D_800BE9A4;
                    if (spray->unk70 > 1.0f) {
                        Vec3f target1;
                        Vec3f target2;
                        Vec3f scale1;
                        Vec3f scale2;
                        f32 inv;
                        f32 progress;
                        f32 step;
                        Vec3f pos1;
                        Vec3f pos2;
                        f32 dz;
                        f32 dy;
                        f32 dx;
                        f32 ez;
                        f32 ey;
                        f32 ex;
                        f32 stepX;
                        f32 stepY;
                        f32 stepZ;
                        f32 stepEX;
                        f32 stepEY;
                        f32 stepEZ;

                        inv = 1.0f / spray->unk70;
                        progress = spray->unk78 + D_800BE9A4;
                        step = progress * inv;
                        pos1 = spray->unk58;
                        pos2 = spray->unk64;
                        func_15135424((s32)bone, (s32)&spray->unk24, (s32)&spray->unk30, (s32)&target1, (s32)&target2);
                        dx = target1.x - spray->unk58.x;
                        dy = target1.y - spray->unk58.y;
                        dz = target1.z - spray->unk58.z;
                        ex = target2.x - spray->unk64.x;
                        ey = target2.y - spray->unk64.y;
                        ez = target2.z - spray->unk64.z;
                        stepX = dx * inv;
                        stepY = dy * inv;
                        stepZ = dz * inv;
                        stepEX = ex * inv;
                        stepEY = ey * inv;
                        stepEZ = ez * inv;
                        scale1.x = dx * D_800BE9A8;
                        scale1.y = dy * D_800BE9A8;
                        scale1.z = dz * D_800BE9A8;
                        scale2.x = ex * D_800BE9A8;
                        scale2.y = ey * D_800BE9A8;
                        scale2.z = ez * D_800BE9A8;
                        do {
                            if (spray->unk47 != -1) {
                                D_80089B38[spray->unk47](&pos1, &pos2, &scale1, &scale2, progress, spray);
                            }
                            pos1.x += stepX;
                            pos1.y += stepY;
                            pos1.z += stepZ;
                            pos2.x += stepEX;
                            pos2.y += stepEY;
                            pos2.z += stepEZ;
                            progress -= step;
                            spray->unk70 -= 1.0f;
                        } while (spray->unk70 > 1.0f);
                        spray->unk58 = pos1;
                        spray->unk64 = pos2;
                        spray->unk78 = progress;
                    }
                }
            }
        }
        if ((spray->unk51 != -1) && (D_80089B6C[spray->unk51](spray) == 0)) {
            remove = 1;
        }
        if (spray->unk3C & 2) {
            spray->unk42 -= D_800BE9E4;
            if (spray->unk42 < 0) {
                remove = 1;
            }
        }
    }
    if (remove != 0) {
        func_1516972C(spray);
    }
}
void func_151352EC(void *arg0) {
    func_15169804(arg0);
}
void func_1513530C(void *arg0) {
    func_15169824(arg0);
}
/* extern */
extern void (*D_80089B70[])(BloodState *);

void func_100111C8(u16 arg0);
void func_1513532C(struct102 *arg0) {
    void (**tbl)(struct102 *) = (void (**)(struct102 *))D_80089B70;
    s32 idx = *(u8 *)((s32)arg0 + 0x50);
    u16 tmp;

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    tmp = *(u16 *)((s32)arg0 + 0x44);
    if (tmp != 0) {
        func_100111C8(tmp);
        *(u16 *)((s32)arg0 + 0x44) = 0;
    }
    tbl[idx](arg0);
}
extern void (*D_80089B88[])(BloodState *);

void func_151353A8(struct102 *arg0) {
    void (**tbl)(struct102 *) = (void (**)(struct102 *))D_80089B88;
    s32 idx = *(u8 *)((s32)arg0 + 0x50);
    u16 tmp;

    if (idx < 0) {
        idx = 0;
    } else if (idx >= 6) {
        idx = 0;
    }
    tmp = *(u16 *)((s32)arg0 + 0x44);
    if (tmp != 0) {
        func_100111C8(tmp);
        *(u16 *)((s32)arg0 + 0x44) = 0;
    }
    tbl[idx](arg0);
}
void func_15145EA4(s32 *, s32 *, s32, s32);

void func_15135424(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp20[2];
    s32 sp18[2];

    sp20[0] = arg1;
    sp20[1] = arg2;
    sp18[0] = arg3;
    sp18[1] = arg4;
    func_15145EA4(sp20, sp18, arg0, 2);
}
void func_1513555C(void *, void *, u8);
void func_151355B8(struct102 *, s32 *, u8);

/* The first five bytes of a Blood347CCEvent, as event 0 reads them below. */
typedef struct BloodRemoved {
    s32 node;
    u8 side;
} BloodRemoved;

typedef struct BloodTarget {
    u8 unk_0[0x18];
    u8 field18;
    u8 unk_19[3];
    s32 field1C;
    u8 unk_20[0x30];
    u8 field50;
} BloodTarget;

void func_15135480(void *arg0, s32 *arg1, u8 arg2) {
    BloodTarget *target = arg0;
    Blood347CCEvent *message = (Blood347CCEvent *)arg1;
    BloodRemoved *removed = (BloodRemoved *)arg1;

    if (arg2 == 0x2D) {
        if (target->field1C == message->field00) {
            target->field1C = message->field04.word;
            target->field18 = message->field09;
        } else if (target->field1C == message->field04.word) {
            target->field1C = message->field00;
            target->field18 = message->field08;
        }
    }
    switch (target->field50) {
    case 1:
        func_151355B8(arg0, arg1, arg2);
        break;
    case 2:
        func_1513555C(arg0, arg1, arg2);
        break;
    default:
        if (arg2 == 0) {
            if ((target->field1C == removed->node) || (target->field18 == removed->side)) {
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
                // test here, so its wording and position are a guess; without it 0x151354A0 lw $v1,0x0($a1) loads to
                // $v0 instead, and 0x15135524 lw $v0,0x1C($a0) moves behind the node load into $t2 (score 85)
                if (target->field1C == 0) {
                }
                func_1516972C(arg0);
            }
        }
        break;
    }
}

void func_1513555C(void *arg0, void *arg1, u8 arg2) {
    if (((arg2 == 0) || (arg2 == 0x12)) &&
        ((*(void **)arg1 == *(void **)((u8 *)arg0 + 0x1C)) ||
         (*(u8 *)((u8 *)arg1 + 4) == *(u8 *)((u8 *)arg0 + 0x18)))) {
        func_1516972C(arg0);
    }
}
/* Call context: func_1516972C: unique active declaration in the allowed source */

void func_151355B8(struct102 *arg0, s32 *arg1, u8 arg2) {
    switch (arg2) {
    case 0:
        if ((arg1[0] == *(s32 *)((s32)arg0 + 0x1C)) ||
            (*(u8 *)((s32)arg1 + 4) == *(u8 *)((s32)arg0 + 0x18))) {
            func_1516972C(arg0);
        }
        break;
    case 3:
        if ((arg1[0] == *(s32 *)((s32)arg0 + 0x1C)) ||
            (*(u8 *)((s32)arg1 + 4) == *(u8 *)((s32)arg0 + 0x18))) {
            s32 *p = (s32 *)((s32)arg0 + 0x10);
            s32 t;
            *p &= ~1;
            t = *p;
            *p = t;
        }
        break;
    }
}
s32 func_15135658(f32 *arg0) {
    arg0[0x1D] = 1.0f;
    return 1;
}

f32 func_15135670(s32 arg0) {
    return (f32)func_151422DC(0, "power", 0, 0x7D0, 0x3E8,
                             "../Effects/Blood/blood.c", 0xB7A) * 0.001f;
}

/* The 20 fragment profiles; func_15134070 maps an actor's model to one of them.
 * Eight elements also have a name of their own (D_800A3FF8 and the others in include/globals.h): declarations
 * without a definition, which the link places at the address in the name, the start of the element noted here.
 * They stay because the ROM loads the address of each compared element on its own; written &D_800A3FD8[n], the
 * compiler keeps the table's address in a register and func_15136C3C compiles to other code. A form to replace
 * if a natural one is found: docs/evidence/data-layout/game_blood_fragment_profiles.md. */
const FragmentProfile D_800A3FD8[20] = {
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 0 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 1 */
    { { 0.0f, 30.0f, 8.0f }, 68, 1 },  /* [2], also named D_800A3FF8 */
    { { 0.0f, 30.0f, 8.0f }, 75, 0 },  /* 3 */
    { { 0.0f, 30.0f, 8.0f }, 129, 0 },  /* [4], also named D_800A4018 */
    { { 0.0f, 30.0f, 8.0f }, 178, 0 },  /* [5], also named D_800A4028 */
    { { 0.0f, 30.0f, 8.0f }, 178, 0 },  /* [6], also named D_800A4038 */
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 7 */
    { { 0.0f, 30.0f, 8.0f }, 187, 0 },  /* [8], also named D_800A4058 */
    { { 0.0f, 30.0f, 8.0f }, 188, 0 },  /* [9], also named D_800A4068 */
    { { 0.0f, 30.0f, 8.0f }, 188, 1 },  /* 10 */
    { { 0.0f, 30.0f, 8.0f }, 152, 0 },  /* 11 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 12 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 13 */
    { { 0.0f, 20.0f, 30.0f }, 218, 0 },  /* 14 */
    { { 0.0f, 20.0f, 30.0f }, 68, 1 },  /* [15], also named D_800A40C8 */
    { { 0.0f, 20.0f, 30.0f }, 227, 2 },  /* 16 */
    { { 0.0f, 20.0f, 30.0f }, 211, 2 },  /* 17 */
    { { 0.0f, 20.0f, 30.0f }, 211, 1 },  /* [18], also named D_800A40F8 */
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 19 */
};

/* Second run of tables. In the ROM it stands after the strings of func_15135670 and the fragment
 * profiles; where after that function it stood in the source is not known.
 *
 * In the order of the functions that read it: model ids and part masks of func_15138424,
 * then for each of func_15138E98, func_15139768, func_15139D74, func_1513A6E0, func_1513ABB8 and
 * func_1513B0F8 the masks of the parts that stay on, the model ids of both sets of parts and the
 * joint-space points the parts start from; between them the sound lookup of func_1513A24C and the
 * ids and scales that func_1513A48C and func_1513A5E0 pass on.
 */
const Blood38424Ids3 D_800A4118 = { { 118, 119, 120 } };
const Blood38424Ids3 D_800A4124 = { { 132, 131, 130 } };
const Blood38424Ids4 D_800A4130 = { { 2, 8, 16, 32 } };
const Blood38424Ids4 D_800A4140 = { { 135, 136, 137, 138 } };
const Blood38424Ids2 D_800A4150 = { { 2, 8 } };
const Blood38424Ids2 D_800A4158 = { { 141, 139 } };
const u8 D_800A4160[6] = { 8, 12, 10, 14, 13, 0 };
const s32 D_800A4168[4] = { 89, 90, 91, 92 };
const s32 D_800A4178[4] = { 78, 79, 80, 81 };
const Vec3f D_800A4188[4] = {
    { -7.2473803f, 40.4506f, 6.7134f },
    { 10.305f, 37.725998f, 5.6588f },
    { -18.678f, 15.5406f, 0.3136f },
    { 4.6474f, 13.705f, 17.1138f },
};
const Vec3f D_800A41B8 = { -0.2532f, 47.663998f, -2.545f };
const u8 D_800A41C4[4] = { 8, 12, 10, 0 };
const s32 D_800A41C8[4] = { 97, 98, 99, 100 };
const s32 D_800A41D8[4] = { 93, 94, 95, 96 };
const Vec3f D_800A41E8[4] = {
    { -15.082999f, 50.3348f, 3.2628f },
    { 14.2554f, 52.1254f, 4.4064f },
    { -14.681799f, 17.8482f, -1.3326f },
    { 9.2282f, 23.578999f, 8.4736f },
};
const u8 D_800A4218[3] = { 0, 4, 0 };
const s32 D_800A421C[3] = { 105, 106, 107 };
const s32 D_800A4228[3] = { 102, 103, 104 };
const Vec3f D_800A4234[3] = {
    { 0.06725f, 14.119f, 66.579254f },
    { 4.36975f, 22.8435f, 17.31975f },
    { -2.76875f, 8.011f, 10.78625f },
};
const BloodA24CLookup D_800A4258 = { { 131, 129, 130, 132 } };
const s32 D_800A4260[1] = { 57 };
const f32 D_800A4264[1] = { 1.0f };
const s32 D_800A4268[2] = { 57, 101 };
const f32 D_800A4270[2] = { 1.0f, 4.0f };
const u8 D_800A4278[6] = { 4, 12, 6, 7, 13, 0 };
const s32 D_800A4280[4] = { 122, 123, 124, 125 };
const s32 D_800A4290[4] = { 118, 119, 120, 121 };
const Vec3f D_800A42A0[4] = {
    { 14.159599f, 51.866f, 11.1582f },
    { -16.682f, 45.5596f, 13.6838f },
    { -8.215199f, 13.5648f, 26.177399f },
    { 16.7724f, 15.549001f, 19.3364f },
};
const u8 D_800A42D0[3] = { 0, 1, 2 };
const s32 D_800A42D4[2][2] = { { 179, 180 }, { 183, 184 } };
const s32 D_800A42E4[2][2] = { { 181, 182 }, { 185, 186 } };
const Vec3f D_800A42F4[2][2] = {
    { { 12.4256f, 18.9344f, 17.148f }, { -17.1182f, 32.8964f, 4.2846003f } },
    { { 11.5694f, 18.168f, 18.0524f }, { -13.6272f, 34.7778f, 7.015f } },
};
const u8 D_800A4324[3] = { 0, 1, 2 };
const s32 D_800A4328[2] = { 227, 229 };
const s32 D_800A4330[2] = { 228, 230 };
const f32 D_800A4338[2][3] = { { -15.369999f, 15.095f, 13.3182f }, { -0.0834f, -19.5498f, 23.541f } };

typedef struct {
    f32 x, y;
} Blood356D4Position;

typedef struct {
    Blood356D4Position position;
    f32 width, height;
    u8 texture;
    u8 pad11;
    s16 lifetime;
    u16 flags;
    s16 duration, period;
    u8 mode, red, green, blue, alpha, maximum;
    u8 endRed, endGreen, endBlue, endAlpha;
    s32 zero24, zero28, zero2C;
    s32 field30, field34, field38, field3C;
    u8 field40, field41;
    u8 pad42[0x16];
} Blood356D4Particle;

typedef struct {
    s16 owner;
    f32 growth, velocityX, velocityY, field10, field14;
} Blood356D4Motion;

typedef struct {
    u8 value[2];
} Blood356D4Kinds;

extern Blood356D4Kinds D_80089BA0;
extern Blood356D4Kinds D_80089BA8;

void *func_151356D4(Blood356D4Position *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, u8 arg10, s32 arg11) {
    ScreenEffect *result;
    Blood356D4Particle particle;
    Blood356D4Motion motion;
    Blood356D4Kinds kinds;
    s32 data;
    f32 scale;
    f32 count;
    Blood356D4Particle spark;
    Blood356D4Kinds sparkKinds;
    s32 flip;

    kinds = D_80089BA0;
    data = D_80089BA4;
    motion.owner = arg6;
    motion.growth = (func_150ADA68() * 100.0f + 100.0f) * arg1 * 0.001f;
    motion.velocityX = func_150ADA68() * 6.0f * arg0->x * 0.001f;
    motion.velocityY = func_150ADA68() * 6.0f * arg0->y * 0.001f;
    motion.field10 = arg2;
    motion.field14 = arg3;
    particle.position = *arg0;
    particle.width = arg1;
    particle.height = arg1;
    particle.texture = kinds.value[func_150ADA20() & 1];
    particle.lifetime = arg7;
    flip = (func_150ADA20() & 1) ? 2 : 0;
    particle.flags = ((particle.texture == 0x3A) ? ((func_150ADA20() & 1) ? 4 : 0) : 0) | 9 | flip;
    particle.duration = arg8;
    particle.period = arg9;
    particle.mode = 2;
    particle.red = 0xFF;
    particle.green = 0xFF;
    particle.blue = 0xFF;
    particle.maximum = 0xFF;
    particle.endRed = 0xFF;
    particle.endGreen = 0xFF;
    particle.endBlue = 0xFF;
    particle.zero24 = 0;
    particle.zero28 = 0;
    particle.zero2C = 0;
    particle.field40 = 0;
    particle.field41 = 9;
    particle.field30 = 7;
    particle.field34 = 0x3C;
    particle.field38 = 0x80;
    particle.field3C = 0x20;
    particle.alpha = arg4;
    particle.endAlpha = arg5;
    result = func_1515548C(&particle, 3, (s32)&data, 1, 0x18, arg10, arg11);
    if (result != NULL) {
        func_10022EC0(result + 1, &motion, 0x18);
        scale = (particle.width + particle.height) * 0.5f;
        count = (func_150ADA68() * 300.0f + 100.0f) * arg1 * 0.001f;
        spark.lifetime = 0x32;
        spark.flags = 9;
        spark.duration = 0x10;
        spark.period = 0xF;
        spark.mode = 3;
        spark.red = 0xFF;
        spark.green = 0xFF;
        spark.blue = 0xFF;
        spark.alpha = arg4;
        spark.maximum = 0xFF;
        spark.endRed = 0xFF;
        spark.endGreen = 0xFF;
        spark.endBlue = 0xFF;
        spark.endAlpha = arg5;
        spark.zero24 = 0;
        spark.zero28 = 0;
        spark.zero2C = 0;
        spark.field40 = 0;
        spark.field41 = 9;
        spark.field30 = 7;
        spark.field34 = 0x3C;
        spark.field38 = 0x40;
        spark.field3C = 0;
        spark.width = (func_150ADA68() * 120.0f + 80.0f) * (arg1 * scale) * 0.0001f;
        spark.height = (func_150ADA68() * 120.0f + 80.0f) * (arg1 * scale) * 0.0001f;
        while (count > 1.0f) {
            sparkKinds = D_80089BA8;
            {
                s16 angle;
                f32 cosine;
                f32 sine;
                f32 distance;

                angle = func_150ADA20() & 0xFF;
                cosine = func_151423D8(angle - 0x40);
                sine = func_151423D8(angle);
                distance = (func_150ADA68() * 300.0f + 1300.0f) * scale * 0.001f;
                spark.position.x = arg0->x + distance * sine;
                spark.position.y = arg0->y + distance * cosine;
            }
            spark.texture = sparkKinds.value[func_150ADA20() & 1];
            spark.flags &= ~6;
            if (func_150ADA20() & 1) {
                spark.flags |= 2;
            }
            if (func_150ADA20() & 1) {
                spark.flags |= 4;
            }
            func_1515548C(&spark, 0, 0, 0, 0, arg10, arg11);
            count -= 1.0f;
        }
    }
    return result;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct {
    f32 x;
    f32 y;
} Blood135BF8Vec2;

typedef struct {
    s16 timer;
    f32 spin;
    Blood135BF8Vec2 velocity;
    f32 gravity;
    f32 spinScale;
} Blood135BF8Motion;

s32 func_15135BF8(ScreenEffect *arg0) {
    s32 inBounds = 1;
    Blood135BF8Motion *motion;

    motion = (Blood135BF8Motion *)(arg0 + 1);
    if (motion->timer > 0) {
        motion->timer -= D_800BE9E4;
        arg0->x += motion->velocity.x * D_800BE9A4;
        arg0->y += motion->velocity.y * D_800BE9A4;
        arg0->halfWidth += motion->spin * D_800BE9A4;
        arg0->halfHeight += motion->spin * D_800BE9A4;
    } else {
        Blood135BF8Vec2 average;

        average = motion->velocity;
        arg0->y += motion->velocity.y * D_800BE9A4 +
                                 motion->gravity * D_800BE9A4 * D_800BE9A4 * 0.5f;
        motion->velocity.y += motion->gravity * D_800BE9A4;
        average.x += motion->velocity.x;
        average.y += motion->velocity.y;
        average.x *= 0.5f;
        average.y *= 0.5f;
        {
            f32 spin = fabsf(average.x) * motion->spinScale;

            arg0->halfWidth += spin * D_800BE9A4;
            arg0->halfHeight += spin * D_800BE9A4;
        }
    }
    if (arg0->x > 200.0f || arg0->x < -200.0f ||
        arg0->y > 200.0f || arg0->y < -200.0f) {
        inBounds = 0;
    }
    return inBounds;
}
s32 func_15046460(Vec3f *, u16, f32, Game71820Hit *);
void func_15143794(s16, s16, f32, void *);
void *func_151DB5D0(u8, void *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);
f32 func_150ADA68(void);

void func_15135DD0(f32 *arg0, f32 *arg1, f32 arg2, u8 arg3, s32 arg4) {
    Vec3f direction;
    s32 drops;
    Vec3f position;
    Game71820Hit hit;
    s32 count;
    Vec3f velocity;
    f32 speed;
    s16 life;
    u32 angle;

    hit.object = 0;
    hit.flags = 0;
    hit.active = 0;
    hit.field20 = 0;
    hit.height = -10000.0f;
    direction.x = arg1[0] - arg0[0];
    direction.y = arg1[1] - arg0[1];
    direction.z = arg1[2] - arg0[2];
    position.x = arg0[0];
    position.y = 10000.0f;
    position.z = arg0[2];
    if (func_15046460(&position, 0, arg0[1], &hit) != 0 && hit.active == 3) {
        drops = (func_150ADA20() % 11) + 10;
        for (; drops > 0; drops--) {
            speed = ((func_150ADA68() * 67.0f) + 86.0f) * 0.001f;
            velocity.x = direction.x * speed;
            velocity.y = direction.y * speed;
            velocity.z = direction.z * speed;
            life = (func_150ADA20() % 52) + 0x63;
            func_151DB5D0(0, arg0, &velocity.x, (func_150ADA68() * 50.0f) + 30.0f, (func_150ADA68() * 0) + 1.01f,
                          1.0f, func_150ADA68() * 0.041f, life, (func_150ADA20() % 156) + 0x64, life,
                          0xFF / life, 1, arg3, arg4);
        }
    } else {
        {
            Vec3f offset;

            count = (func_150ADA20() % 5) + 3;
            for (; count > 0; count--) {
                {
                    f32 offsetSpeed;
                    u32 offsetAngle;

                    offsetSpeed = ((func_150ADA68() * 618.0f) + 201.0f) * 0.001f;
                    offsetAngle = func_150ADA20();
                    func_15143794(offsetAngle & 0xFF, (func_150ADA20() & 0x7F) - 0x3F, arg2, &offset);
                    offset.x += direction.x * offsetSpeed;
                    offset.y += direction.y * offsetSpeed;
                    offset.z += direction.z * offsetSpeed;
                }
                func_151DA6F8(arg0, &offset.x, func_150ADA68() * 1.013f, (func_150ADA20() % 21) + 0x14,
                              (func_150ADA20() % 101) + 0x64, (func_150ADA68() * 4.2000003f) + 1.9f,
                              (func_150ADA20() % 3) + 3, 0, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg3, arg4);
            }
        }
        {
            Vec3f spread;

            count = (func_150ADA20() % 11) + 10;
            for (; count > 0; count--) {
                {
                    f32 spreadSpeed;

                    spreadSpeed = func_150ADA68() * 200.0f * 0.001f;
                    angle = func_150ADA20();
                    func_15143794(angle & 0xFF, (func_150ADA20() & 0x7F) - 0x3F, arg2, &spread);
                    spread.x += direction.x * spreadSpeed;
                    spread.y += direction.y * spreadSpeed;
                    spread.z += direction.z * spreadSpeed;
                }
                func_151D9014(arg0, &spread.x, 0, (func_150ADA68() * 0.147f) + -0.30200002f,
                              (func_150ADA20() % 52) + 0x1F, (func_150ADA20() % 101) + 0x9B,
                              (func_150ADA68() * 50.0f) + 50.0f, 0, 1.0f, 1.0f, 0, 0, 1, 0, arg3, arg4);
            }
        }
    }
}


typedef struct Blood364Actor {
    u8 unknown0[0x14];
    Vec3f position;
} Blood364Actor;

typedef struct Blood364Hit {
    f32 height;
    s16 vertices[9];
    u8 unknown16[2];
    s32 handle;
    u8 flags;
    u8 type;
    u8 unknown1E[2];
    void *surface;
} Blood364Hit;

void func_1504715C(void *, void *);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);
s32 func_15046C80(f32 *, u16, f32, void *);
f32 func_150ADA68(void);

void func_15136404(Blood364Actor *actor, f32 radius, u8 kind, s32 mode) {
    f32 scale;
    f32 count;
    Blood364Hit hit;
    Vec3f probe;
    Vec3f output;

    if (actor != NULL) {
        scale = 3.1415927f * radius * radius;
        count = ((func_150ADA68() * 305.0f) + 108.0f) * 0.000001f * scale;
        func_1504715C(&hit, actor);
        while (count > 1.0f) {
            func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * radius, &probe.x, &probe.z);
            probe.x += actor->position.x;
            probe.z += actor->position.z;
            probe.y = actor->position.y + 500.0f;
            if ((func_15046C80(&probe.x, 0, actor->position.y - 5000.0f, &hit) != 0) && (hit.type != 3)) {
                output.x = probe.x;
                output.y = hit.height;
                output.z = probe.z;
                func_151D9B8C(0, func_150ADA68() * 20.0f + 10.0f, (func_150ADA20() % 101U) + 100,
                              hit.vertices, &output.x, (func_150ADA20() % 201U) + 400,
                              1, 1, 0, kind, mode);
            }
            count -= 1.0f;
        }
    }
}

typedef struct {
    s32 values[4];
} Blood36698Kinds;

typedef struct {
    u8 kind;
    u8 pad01;
    s16 mode;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 scale14;
    f32 scale18;
    Vec3f position;
    Vec3f velocity;
    Vec3f scale;
    s32 flags;
    u8 field44;
    u8 field45;
    u8 unknown46[0x12];
} Blood36698Descriptor;

extern Blood36698Kinds D_80089BAC;
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32,
                    s32, s32, s32, s32, u8, s32, u8, s32);

void *func_15136698(f32 arg0, f32 arg1, u8 arg2, u8 arg3, s16 arg4, s32 arg5, void *arg6, u8 arg7, u8 arg8, u8 arg9, s32 arg10) {
    u8 *result;
    Blood36698Descriptor descriptor;
    f32 rate;
    Blood36698Kinds kinds;
    s32 option;
    s32 intensity;
    s32 mode;
    u32 random1;
    u32 random0;

    kinds = D_80089BAC;
    rate = arg1;
    descriptor.kind = kinds.values[func_150ADA20() & 3];
    if (arg7 != 0) {
        mode = 2;
    } else {
        mode = 1;
    }
    descriptor.mode = mode + 0x300;
    descriptor.field08 = 0;
    descriptor.field0C = 0;
    descriptor.color[0] = 0;
    descriptor.color[1] = 0;
    descriptor.color[2] = 0;
    descriptor.color[3] = 0xFF;
    descriptor.scale18 = arg0;
    descriptor.scale14 = arg0;
    descriptor.position = *(Vec3f *)arg6;
    descriptor.flags = 0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    if (arg4 == -1) {
        descriptor.lifetime = 0x12C;
    } else {
        descriptor.lifetime = arg4 + 0x20;
        descriptor.flags = 1;
    }
    descriptor.field44 = arg2;
    descriptor.field45 = arg3;
    if (arg8 != 0) {
        option = 3;
        intensity = 0xFF;
    } else {
        option = 0;
        intensity = 0;
    }
    random0 = func_150ADA20();
    random1 = func_150ADA20();
    result = func_1513D594((s32)&descriptor, 0, 0, 0x1A, 0,
                          (random1 & 1) + (random0 & 1),
                          func_150ADA20() & 0xFF, 500.0f, 500.0f, 0,
                          arg5, option, intensity, 0, 4, arg9, arg10);
    if (result != 0) {
        func_10022EC0(result + 0x128, &rate, 4);
    }
    return result;
}

s32 func_151368A8(struct102 *arg0) {
    s16 tmp = *(s16 *)((s32)arg0 + 0x1C);
    f32 *ptr = (f32 *)((s32)arg0 + 0x128);

    if (tmp < 0x20) {
        s32 value = tmp * 8;
        if (value < *(u8 *)((s32)arg0 + 0x5C)) {
            *(u8 *)((s32)arg0 + 0x5C) = value;
        }
    }
    *(f32 *)((s32)arg0 + 0x2C) += *ptr * D_800BE9A4;
    *(f32 *)((s32)arg0 + 0x30) += *ptr * D_800BE9A4;
    return 1;
}
typedef struct {
    s32 field00;
    s16 field04;
    s8 field06;
    u8 pad07;
    s32 field08;
    s32 field0C;
    u8 bytes10[8];
    s32 field18;
    u8 tailPad[0xC];
} Blood6918Packet;


void func_15136918(f32 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4,
                   void *arg5, f32 *arg6, u8 arg7, s32 arg8) {
    Blood6918Packet packet;
    f32 *position;
    f32 scale;

    position = arg6;
    scale = arg0;
    packet.field06 = 0x55;
    packet.field00 = 0x300;
    packet.field08 = 0;
    packet.field0C = 0;
    packet.bytes10[0] = arg1;
    packet.bytes10[1] = arg2;
    packet.bytes10[2] = 0;
    packet.bytes10[3] = 0;
    packet.bytes10[4] = 0;
    packet.bytes10[5] = 0;
    packet.field18 = 0x280001;
    packet.bytes10[6] = 1;
    packet.bytes10[7] = 1;
    if (arg3 == -1) {
        packet.field04 = 0x12C;
    } else {
        packet.field00 = 0x301;
        packet.field04 = arg3 + 0x20;
    }
    func_1513C73C((s32) &packet.field00, 0xD, 0, (s32) arg5, position[0], position[1],
                  position[2], scale, scale, arg4, 0, 0, arg7, arg8);
}
s32 func_15136A1C(BloodState *arg0) {
    s16 temp_v0 = arg0->unk1C;

    if (temp_v0 < 0x20) {
        s32 temp_v1 = temp_v0 * 8;
        if (temp_v1 < arg0->unk28) {
            arg0->unk28 = temp_v1;
        }
    }
    return 1;
}

void func_15136A50(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 arg5) {
    struct {
        s32 x;
        s32 y;
        s32 z;
        f32 scale;
        f32 speed;
        s16 amount;
        s8 kind;
        s8 count;
        s8 mode;
        s8 sentinel;
    } packet;

    packet.x = arg0;
    packet.y = arg1;
    packet.z = arg2;
    packet.scale = 10.3f;
    packet.speed = 0.5009f;
    packet.amount = arg3;
    packet.kind = 5;
    packet.count = 5;
    packet.mode = 2;
    packet.sentinel = -1;

    func_15134908(&packet.x, 0, arg4, arg5);
}
f32 func_150ADA68(void);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);

void func_15136AE4(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, void *arg6) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 temp_fv1;
    f32 random_float;
    u32 sp54;
    u32 sp50;
    f32 sp4C;

    sp6C[0] = arg0;
    sp6C[1] = arg1;
    sp6C[2] = arg2;
    temp_fv1 = ((func_150ADA68() * 112.0f) + 247.0f) * 0.001f;
    sp60[0] = -arg3 * temp_fv1;
    sp60[1] = -arg4 * temp_fv1;
    sp60[2] = -arg5 * temp_fv1;
    sp4C = func_150ADA68();
    sp50 = func_150ADA20();
    sp54 = func_150ADA20();
    random_float = func_150ADA68();
    func_151D9014(sp6C, sp60, 0, (sp4C * 0.27f) + -0.31f,
                   (sp50 & 0xF) + 0x19, (sp54 % 101U) + 0x9B,
                   (random_float * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, *(u8 *)((u8 *)arg6 + 0xC),
                   *(u8 *)((u8 *)arg6 + 1));
}
typedef struct Blood36C3CActor {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[0x147];
    f32 unk14C;
    f32 unk150;
} Blood36C3CActor;

typedef struct Blood36C3CHit {
    f32 height;
    u8 geometry[0x20];
} Blood36C3CHit;

typedef struct Blood36C3CSpray {
    s32 countBase;
    s32 countRange;
    Vec3f origin;
    s16 angleBase;
    s16 angleRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 maxDistance;
    f32 sizeBase;
    f32 sizeRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 kind;
} Blood36C3CSpray;

s32 func_15134070();
void func_1513A24C(Vec3f *, const s32 *, const f32 *, s32, f32, u8, u8, u8 *, void *,
                   u8, s32);
void func_15150D1C(Blood36C3CSpray *, u8, s32);
void func_151A9834(Vec3f *, f32, f32, void *, s32, u8, s8 *, u8, s32);
void func_151C61A0(s32, s32, u8, s32);
void func_1513A48C(Vec3i *, u8, s32);

void func_15136C3C(struct127 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4,
                   u8 arg5, u8 arg6, s32 arg7) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 halfHeight;
    Blood36C3CHit hit;
    s32 kind;
    Blood36C3CSpray spray;
    s8 heavy;

    if (arg0 == NULL) {
        return;
    }
    halfHeight = (arg0->xz_scale + arg0->y_scale) * 0.5f;
    func_1515C244(arg0, &position, &unused0, &unused1);
    kind = func_15134070(arg0);
    if (kind == 0x63) {
        return;
    }
    func_1504715C(&hit, arg0);
    if (arg3 != 0) {
        func_1513A24C(&position, D_80089A20[kind], D_800A3C30,
                      ((arg5 != 0) || ((kind == 4) && (arg0->id != 0x16)))
                          ? D_800A3F14[kind] - 2
                          : D_800A3F14[kind],
                      halfHeight, kind, D_800A3F64[kind], (u8 *)arg0, &hit, arg6,
                      arg7);
    }
    if (D_800A3FD8[kind].variant == 2) {
        return;
    }
    if (arg1 != 0) {
        spray.countBase = 0xC;
        spray.countRange = 3;
        spray.origin = position;
        spray.angleBase = 0;
        spray.angleRange = 0xFF;
        spray.pitchBase = -0x40;
        spray.pitchRange = 0x45;
        spray.lifeBase = 0x96;
        spray.lifeRange = 0x64;
        spray.maxDistance = 998.0f;
        spray.sizeBase = 25.0f;
        spray.sizeRange = 10.0f;
        if ((&D_800A3FF8 == &D_800A3FD8[kind]) || (&D_800A40C8 == &D_800A3FD8[kind]) ||
            (&D_800A40F8 == &D_800A3FD8[kind])) {
            spray.kind = 1;
        } else {
            spray.kind = 0;
        }
        func_15150D1C(&spray, arg6, arg7);
    }
    if (arg2 != 0) {
        if ((&D_800A3FF8 == &D_800A3FD8[kind]) || (&D_800A40C8 == &D_800A3FD8[kind]) ||
            (&D_800A40F8 == &D_800A3FD8[kind])) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        func_151A9834(&position, position.y - 300.0f, 300.0f, &hit,
                      (func_150ADA20() % 6U) + 0x12, 0, &heavy, arg6, arg7);
    }
    if (arg4 != 0) {
        if ((&D_800A3FF8 == &D_800A3FD8[kind]) || (&D_800A40C8 == &D_800A3FD8[kind])) {
            func_151C61A0((s32)&position, (s32)&hit, arg6, arg7);
        } else {
            func_1513A48C((Vec3i *)&position, arg6, arg7);
        }
    }
}
s32 func_15137C64(Vec3f *, Vec3f *, Vec3f *, s32, s32, Vec3f *, Vec3f *, Vec3f *);
void func_151DC034(Vec3f *, f32, u8, s16, u8, u8, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_15145C90(s32);

void func_15136F50(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, u8 arg3, u8 arg4, s32 arg5) {
    Vec3f start;
    Vec3f end;
    Vec3f dir;
    Vec3f side;
    Vec3f up;
    u8 kind;
    u8 splat;
    u8 drip;
    s32 count;

    kind = arg3;
    splat = 1;
    drip = 1;
    switch (func_15137C64(&start, &end, &dir, (s32)&side, (s32)&up, arg0, arg1, arg2)) {
    case 0:
        return;
    case 2:
        splat = 0;
        drip = 0;
        break;
    }
    func_151DC034(&start, (func_150ADA68() * 192) + 192, (func_150ADA20() % 101U) + 0x9B,
                  (func_150ADA20() & 7) + 0xF, kind, arg4, arg5);
    {
        f32 sprayZ;
        f32 sprayX;
        Vec3f sprayVelocity;
        f32 sprayScale;
        f32 spraySpeed;

        for (count = (func_150ADA20() & 3) + 4; count > 0; count--) {
            sprayScale = (func_150ADA68() * 0.0929f) + 0.0643f;
            func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * 50, &sprayX, &sprayZ);
            sprayVelocity.x = ((dir.x * 100) + (side.x * sprayX) + (up.x * sprayZ)) * sprayScale;
            sprayVelocity.y = ((dir.y * 100) + (side.y * sprayX) + (up.y * sprayZ)) * sprayScale;
            sprayVelocity.z = ((dir.z * 100) + (side.z * sprayX) + (up.z * sprayZ)) * sprayScale;
            spraySpeed = func_150ADA68();
            func_151DB5D0(kind, &end, &sprayVelocity.x, (spraySpeed * 80) + 120, 1.033618f, 0.959544f,
                          func_150ADA68() * 0, (func_150ADA20() % 31U) + 0x1E, (func_150ADA20() % 156U) + 0x64,
                          0x2E, 5, 0, arg4, arg5);
        }
    }
    if (splat != 0) {
        f32 dropZ;
        f32 dropX;
        Vec3f dropVelocity;
        s16 i;
        u32 dropAngle;
        u32 dropSize;
        f32 dropScale;

        i = (func_150ADA20() & 3) + 4;
        for (; i != 0; i--) {
            dropAngle = func_150ADA20();
            func_15143874(dropAngle & 0xFF, (func_150ADA68() * 2) + 6, &dropX, &dropZ);
            dropVelocity.x = (side.x * dropX) + (up.x * dropZ);
            dropVelocity.y = (side.y * dropX) + (up.y * dropZ);
            dropVelocity.z = (side.z * dropX) + (up.z * dropZ);
            dropSize = func_150ADA20();
            dropScale = func_150ADA68();
            func_151DA6F8(&start.x, &dropVelocity.x, 0.0f, (dropSize % 6U) + 8, 0xFF,
                          (dropScale * 1.3000001f) + 1.9f, (func_150ADA20() % 3U) + 4, 0,
                          1.0f, 1.0f, 1, kind, 0, 0x10, 0xF, 0, arg4, arg5);
        }
    }
    if ((drip != 0) && (D_800BE616 != 0)) {
        f32 splatZ;
        f32 splatX;
        s16 vertices[10];
        Vec3f position;
        f32 height;
        s32 surface;

        for (count = (func_150ADA20() & 3) + 3; count != 0; count--) {
            func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * 140, &splatX, &splatZ);
            if ((func_150AC9C0(end.x, end.y, end.z,
                               (dir.x * 100) + (side.x * splatX) + (up.x * splatZ),
                               (dir.y * 100) + (side.y * splatX) + (up.y * splatZ),
                               (dir.z * 100) + (side.z * splatX) + (up.z * splatZ),
                               NULL, vertices, &position.x, &position.y, &position.z, &height, &surface, NULL, 0.0f) != 0) &&
                (func_15145C90(surface) != 0) && (height < 1999.0f)) {
                func_151D9B8C(kind, (func_150ADA68() * 16) + 25, (func_150ADA20() % 156U) + 0x64,
                              vertices, &position.x, (func_150ADA20() % 101U) + 0x64, 1, 1, 1, arg4, arg5);
            }
        }
    }
}

typedef struct BloodImpactActor {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x6F];
    u8 flags74;
    u8 pad75[0x8F];
    u8 state104;
    u8 pad105[0x20];
    u8 state125;
    u8 pad126[0xA4];
    u8 count;
    u8 pad1CB[9];
    void *transforms;
} BloodImpactActor;

void func_15136F50(Vec3f *, Vec3f *, Vec3f *, u8, u8, s32);
void func_151C329C(void *, u8, s32);
void func_151C577C(Vec3f *, Vec3f *, Vec3f *, u8, u8, u8, u8, s32);

void func_15137610(BloodImpactActor *arg0, Vec3f *arg1, Vec3f *arg2,
                   Vec3f *arg3, u8 arg4, s32 arg5) {
    s32 mode;

    if (arg0 != 0) {
        if (arg0->transforms == 0 || (arg0->flags74 & 0xF) == 0xF ||
            (s32)arg0->count <= 0) {
            return;
        }
        mode = arg0->kind;
        switch (mode) {
            case 5:
            case 0xAD:
            case 0xAE:
            case 0xAF:
                mode = 3;
                break;
            case 0x5B:
            case 0x70:
            case 0xA6:
            case 0xB2:
            case 0xB4:
                func_151036B4(arg1, arg4, arg5);
                mode = 2;
                break;
            case 0x28:
            case 0x77:
            case 0x8A:
            case 0x8C:
                if ((func_150ADA20() & 1) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x42:
                if ((func_150ADA20() & 3) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x5A:
            case 0x5F:
            case 0x74:
            case 0x75:
            case 0x7A:
            case 0x8D:
            case 0xB1:
                mode = arg0->state125;
                if (mode == 0xFF) {
                    if ((func_150ADA20() & 0x1F) == 0) {
                        mode = 1;
                        break;
                    }
                } else if (mode == 0 && arg0->state104 == 0) {
                    mode = 1;
                    break;
                }
                return;
            default:
                if (arg0->state125 == 0 && arg0->state104 == 0) {
                    mode = 0;
                } else {
                    return;
                }
                break;
        }
    } else {
        mode = 0;
    }
    switch (mode) {
        case 1:
            func_151C577C(arg1, arg2, arg3, 1, 1, 1, arg4, arg5);
            return;
        case 2:
            func_151C329C(arg1, arg4, arg5);
            return;
        case 3:
            func_15136F50(arg1, arg2, arg3, 1, arg4, arg5);
            return;
        default:
        case 0:
            func_15136F50(arg1, arg2, arg3, 0, arg4, arg5);
            return;
    }
}
typedef struct Blood3783CHit {
    f32 height;
    u8 geometry[0x18];
    u8 flags;
    u8 pad1D[7];
} Blood3783CHit;

typedef void *(*Blood3783CSpawn)(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32,
                                 s32, s32, s32, f32, s32, s32, s32, s32);

s32 func_1514672C(f32 *);
void func_15145A50(void *);
void *func_151B5BF0(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);
void *func_151B6010(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);

void func_1513783C(Blood36C3CActor *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 halfHeight;
    Vec3f probe;
    Blood3783CHit hit;
    s32 kind;
    u8 heavy;
    Vec3f origin;
    Vec3f velocity;
    Vec3f rotation;
    Vec3f spin;
    Blood3783CSpawn spawn;

    if (arg0 == NULL) {
        return;
    }
    kind = func_15134070(arg0);
    if (kind == 0x63) {
        return;
    }
    halfHeight = (arg0->unk14C + arg0->unk150) * 0.5f;
    func_1515C244(arg0, &position, &unused0, &unused1);
    func_1504715C(&hit, arg0);
    probe.x = position.x;
    probe.y = position.y + 100.0f;
    probe.z = position.z;
    if (func_1514672C(&probe.x) == 0) {
        return;
    }
    if (func_15046C80(&probe.x, 0, probe.y - 500.0f, &hit) != 0) {
        if (hit.flags & 1) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        probe.y = hit.height;
    } else {
        heavy = 0;
        probe = position;
    }
    func_1513A24C(&position, D_80089A20[kind] + 2, D_800A3C30,
                  D_800A3F14[kind] - 2, halfHeight, kind, D_800A3F64[kind],
                  (u8 *)arg0, &hit, arg1, arg2);
    if (D_800A3FD8[kind].variant != 2) {
        func_1513A48C((Vec3i *)&position, arg1, arg2);
        if (heavy != 0) {
            func_15136698(((func_150ADA68() * 25.0f) + 75.0f) * 0.001f,
                          ((func_150ADA68() * 106.0f) + 75.0f) * 0.00001f,
                          (func_150ADA20() % 101U) + 0x9B,
                          (func_150ADA20() % 101U) + 0x64,
                          (func_150ADA20() % 56U) + 0xCB, (s32)hit.geometry,
                          &probe, 1, 1, arg1, arg2);
            if (func_150ADA20() & 1) {
                spawn = func_151B5BF0;
            } else {
                spawn = func_151B6010;
            }
            origin.x = probe.x;
            velocity.x = 0.0f;
            origin.y = probe.y + 10.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
            origin.z = probe.z;
            rotation.x = func_150ADA68() * 360.0f;
            rotation.y = func_150ADA68() * 360.0f;
            rotation.z = func_150ADA68() * 360.0f;
            spin.x = 0.0f;
            spin.y = 0.0f;
            spin.z = 0.0f;
            spawn(&origin, &velocity,
                  ((func_150ADA68() * 101.0f) + 600.0f) * 0.001f, &rotation,
                  &spin, 0.0f, 1000, 0xFF, 0xFF, 1.0f, 3, 0, arg1, arg2);
        }
    }
    func_15145A50(arg0);
}
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);
s32 func_15146078(void *, void *, void *);

s32 func_15137C64(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2,
                    s32 arg3, s32 arg4, Vec3f *arg5,
                    Vec3f *arg6, Vec3f *arg7) {
    f32 sp2C;
    f32 sp28;

    if (arg5 != 0 && arg6 != 0) {
        *arg0 = *arg5;
        *arg1 = *arg6;
    } else if (arg5 != 0) {
        *arg0 = *arg5;
        *arg1 = *arg5;
    } else if (arg6 != 0) {
        *arg0 = *arg6;
        *arg1 = *arg6;
    } else {
        return 0;
    }
    if (arg7 == 0) {
        arg2->x = arg1->x - arg0->x;
        arg2->y = arg1->y - arg0->y;
        arg2->z = arg1->z - arg0->z;
        if (func_15145128(arg2, arg2, &sp2C, &sp28) == 0) {
            return 0;
        }
    } else {
        *arg2 = *arg7;
    }
    if (func_15146078(arg2, (void *)arg3, (void *)arg4) == 0) {
        return 2;
    }
    return 1;
}
f32 func_150ADA68();                                /* extern */

s32 func_15137E10(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x74) = (f32) (((func_150ADA68() * 50.0f) + 580.0f) * 0.001f);
    return 1;
}
typedef struct BloodStruct259 { u8 pad0[0x74]; f32 unk74; } struct259;
void func_15137F30(f32 *, f32 *, f32 *, f32 *, f32, struct259 *, f32 *, f32 *,
                   f32 *, f32 *, s16 *, u8 *, f32 *);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);

void func_15137E60(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4,
                   u8 *arg5) {
    f32 position[3];
    f32 direction[3];
    f32 vector[3];
    f32 value;
    s16 count;
    s8 alpha;
    f32 scale;

    func_15137F30(arg0, arg1, arg2, arg3, arg4, (struct259 *)arg5, position, direction,
                   vector, &value, &count, (u8 *)&alpha, &scale);
    func_151D9014(position, vector, 0, value, count, (u8)alpha, scale, 0,
                   1.0f, 1.0f, 1, 0, 1, 0, arg5[0xC], arg5[1]);
}

void func_15137F30(
    f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3,
    f32 arg4, struct259 *arg5,
    f32 *arg6, f32 *arg7, f32 *arg8,
    f32 *arg9, s16 *argA, u8 *argB, f32 *argC)

{
    arg6[0] = (arg2[0] * arg4) + arg0[0];
    arg6[1] = (arg2[1] * arg4) + arg0[1];
    arg6[2] = (arg2[2] * arg4) + arg0[2];
    arg7[0] = (arg3[0] * arg4) + arg1[0];
    arg7[1] = (arg3[1] * arg4) + arg1[1];
    arg7[2] = (arg3[2] * arg4) + arg1[2];
    arg8[0] = (arg7[0] - arg6[0]) * arg5->unk74;
    arg8[1] = (arg7[1] - arg6[1]) * arg5->unk74;
    arg8[2] = (arg7[2] - arg6[2]) * arg5->unk74;

    *arg9 = ((func_150ADA68() * 217.0f) + (-456.0f)) * 0.001f;
    *argA = (func_150ADA20() % 31U) + 0x1E;
    *argB = (func_150ADA20() % 156U) + 0x64;
    *argC = (func_150ADA68() * 35.0f) + 40.0f;
}
typedef struct {
    u8 pad_0[0x3B];
    u8 field_3B;
    u8 pad_3C[0x38];
    u8 field_74;
    u8 pad_75[0xD7];
    f32 field_14C;
    f32 field_150;
    u8 pad_154[0x80];
    u8 *field_1D4;
} Blood1380B4State;

void func_15143134(const f32 *, f32 *, s32);

/*
 * Descriptive role: actor_transform_effect_profile_offset.
 * Transforms the profile's first three floats through actorMatrices +0x300.
 * Returns zero without writing outPosition when actor +0x1D4 is null or
 * (+0x74 & 0xF) is 0xF; otherwise returns one. The descriptor's fourth word
 * contains packed selector/variant data, not another offset component.
 */
s32 func_151380B4(Blood1380B4State *actor, s32 effectProfileIndex, f32 *outPosition) {
    u8 *actorMatrices;

    actorMatrices = actor->field_1D4;
    if (actorMatrices == 0) {
        return 0;
    }
    if ((actor->field_74 & 0xF) == 0xF) {
        return 0;
    }
    func_15143134(D_800A3FD8[effectProfileIndex].offset, outPosition, (s32)(actorMatrices + 0x300));
    return 1;
}
void *func_15134DAC(void *, s32);

void func_15138120(Blood1380B4State *arg0, s32 arg1, u8 arg2) {
    struct {
        u8 color;
        u8 pad01[3];
        Blood1380B4State *owner;
        s8 type;
        u8 pad09[3];
        f32 values[6];
        s8 mode;
        u8 pad25;
        s16 width;
        s16 height;
        s16 alpha;
        s16 sound;
        s8 count;
        s8 amount;
        s8 loop;
        u8 pad31[3];
        f32 scale;
        s8 byte38;
        s8 byte39;
    } packet;

    if (D_800A3FD8[arg1].variant == 2) {
        return;
    }
    packet.color = arg0->pad_0[0x3B];
    packet.owner = arg0;
    if (arg2) {
        packet.type = 0xC;
    } else {
        packet.type = 1;
    }
    packet.mode = 2;
    packet.width = 0x28;
    packet.height = 0x10;
    packet.values[0] = 0.0f;
    packet.values[1] = 0.0f;
    packet.values[2] = 0.0f;
    packet.values[3] = 0.0f;
    packet.values[5] = 0.0f;
    packet.values[4] = 20.0f;
    if (&D_800A4058 == &D_800A3FD8[arg1] || &D_800A4068 == &D_800A3FD8[arg1]) {
        packet.alpha = (*(s32 *)((u8 *)arg0 + 0x94) & 0xE) ? 0x78 : 0xF0;
    } else {
        packet.alpha = 0x258;
    }
    packet.count = 5;
    if (D_800A3FD8[arg1].variant == 0) {
        packet.amount = 5;
    } else {
        packet.amount = 6;
    }
    packet.loop = -1;
    packet.byte38 = 0;
    packet.byte39 = -1;
    packet.scale = 1.0f;
    packet.sound = (s16)func_1000FA64(0x4FE,
        (s16)(s32)*(f32 *)((u8 *)arg0 + 0x14),
        (s16)(s32)*(f32 *)((u8 *)arg0 + 0x18),
        (s16)(s32)*(f32 *)((u8 *)arg0 + 0x1C),
        0x5DC0, 0x258, 0x12C, &D_1000EBC4, 0x78, 0, 0, 0);
    func_15134DAC(&packet.color, 0);
}

typedef struct Blood382E0Packet {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    Vec3i position;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
    s16 field_32;
    s16 field_34;
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    u8 field_3C;
    u8 pad_3D[3];
    f32 field_40;
    s16 field_44;
    s16 field_46;
    s32 field_48;
} Blood382E0Packet;

void func_15153F18(s16 *, void *, void *, u8, s32);

void func_151382E0(f32 *arg0, s32 arg1, void *arg2, u8 arg3, s32 arg4) {
    Blood382E0Packet packet;
    s32 kind;

    kind = D_800A3FD8[arg1].variant;
    if (kind != 2) {
        packet.position = *(Vec3i *)arg0;
        packet.field_14 = 1.9799999f;
        packet.field_2C = 0x12;
        packet.field_2E = 7;
        packet.field_02 = 0xFF;
        packet.field_00 = 0;
        packet.field_04 = -0x3F;
        packet.field_06 = 0x4E;
        packet.field_30 = 3;
        packet.field_32 = 3;
        packet.field_34 = 0x14;
        packet.field_36 = 0x1E;
        packet.field_38 = 0x9B;
        packet.field_3A = 0x64;
        packet.field_44 = 0x10;
        packet.field_46 = 0xF;
        packet.field_48 = 0;
        packet.field_18 = 2.01f;
        packet.field_1C = 0.202f;
        packet.field_20 = 0.646f;
        packet.field_24 = 4.0f;
        packet.field_28 = 9.0f;
        packet.field_40 = 0.3f;
        if (kind == 1) {
            packet.field_3C = 1;
        } else {
            packet.field_3C = 0;
        }
        func_15153F18(&packet.field_00, &packet.position, arg2,
                       arg3, arg4);
    }
}
typedef struct {
    f32 first, second, width, height;
    Vec3f angles, scale, position, velocity;
    f32 field40, field44, field48, field4C;
    s32 flags;
    s16 life;
    u16 kind;
    u8 byte58, pad59[3];
    s32 word5C;
    u8 colors[9], pad69, variant, pad6B;
    Blood1380B4State *parent;
    u8 parentKind, pad71;
    s16 value72, value74;
    u8 pad76[6];
} Blood38424Burst;
void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15143794(s16, s16, f32, void *);
void *func_1503195C(void *, s32, s32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_15138424(Blood1380B4State *arg0, f32 *arg1, s32 arg2, void *arg3, u8 arg4, s32 arg5) {
    Vec3f angles;
    Blood38424Burst burst;
    Vec3f first;
    Vec3f second;

    func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first.x, (s32)&first.y, (s32)&first.z,
                  (s32)&angles.x, (s32)&angles.y, (s32)&angles.z, (s32)&second.x,
                  (s32)&second.y, (s32)&second.z);
    burst.scale.x = 1.0f;
    burst.first = 20.0f;
    burst.second = 0.56100005f;
    if (D_800A3FD8[arg2].variant == 1) {
        burst.scale.y = 1.0f;
    } else {
        burst.scale.y = 0.0f;
    }
    if (D_800A3FD8[arg2].variant == 2) {
        burst.scale.y = 2.0f;
    }
    burst.scale.z = 1.0f;
    burst.flags = 0x39E9;
    burst.field44 = 0.0f;
    burst.life = (func_150ADA20() % 51U) + 0xFA;
    burst.kind = D_800A3FD8[arg2].kind;
    burst.height = ((*(f32 *)((u8 *)arg0 + 0x14C) + *(f32 *)((u8 *)arg0 + 0x150)) * 0.5f) *
                   ((&D_800A40C8 == &D_800A3FD8[arg2]) ? 0.6f : 1.0f);
    burst.width = burst.height;
    burst.field4C = ((func_150ADA68() * 292.0f) + -1099.0f) * 0.001f;
    burst.position = *(Vec3f *)arg1;
    func_15143794(func_150ADA20() & 0xFF, (func_150ADA20() % 21U) - 0x53,
                  (func_150ADA68() * 8.0f) + 9.0f, &burst.velocity);
    burst.angles = angles;
    burst.field40 = ((func_150ADA68() * 24496.0f) + -12248.0f) * 0.001f;
    burst.field48 = ((func_150ADA68() * 24496.0f) + -12248.0f) * 0.001f;
    burst.byte58 = 0;
    burst.word5C = 0;
    burst.colors[0] = 0xFF;
    burst.colors[1] = 0xD;
    burst.colors[2] = 0;
    burst.colors[3] = 8;
    burst.colors[4] = 0;
    burst.colors[5] = 0;
    burst.colors[6] = 0;
    burst.colors[7] = 0;
    burst.colors[8] = 2;
    burst.variant = 1;
    burst.parent = arg0;
    burst.parentKind = arg0->pad_0[0x3B];
    burst.value72 = 0xC;
    burst.value74 = 0x15;
    func_1513264C(&burst, 3, 0xFF, (s32)arg3, 0, arg4, arg5);
    if (&D_800A4018 == &D_800A3FD8[arg2]) {
        Blood38424Ids3 checks = D_800A4118;
        u8 i;
        u8 found;

        i = 0;
        found = 0;
        while (i < 3 && found == 0) {
            if (func_1503195C(arg0, checks.value[i], 0) != NULL) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found) {
            Blood38424Ids3 sounds = D_800A4124;

            burst.kind = sounds.value[i];
            func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
        }
    } else if (&D_800A4028 == &D_800A3FD8[arg2]) {
        Blood38424Ids4 masks = D_800A4130;
        u8 i;
        Blood38424Ids4 kinds = D_800A4140;

        for (i = 0; i < 4; i++) {
            if (!(*(s32 *)((u8 *)arg0 + 0x94) & masks.value[i])) {
                burst.kind = kinds.value[i];
                func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
            }
        }
    } else if (&D_800A4038 == &D_800A3FD8[arg2]) {
        Blood38424Ids2 masks = D_800A4150;
        u8 i;
        Blood38424Ids2 kinds = D_800A4158;

        for (i = 0; i < 2; i++) {
            if (!(*(s32 *)((u8 *)arg0 + 0x94) & masks.value[i])) {
                burst.kind = kinds.value[i];
                func_15132A4C(&burst, 3, 0xFF, 0, arg4, arg5);
            }
        }
    }
}
typedef struct Blood39578Particle {
    u8 pad0;
    u8 color;
    u8 pad2[0xA];
    u8 kind;
    u8 padD[3];
    f32 height;
    f32 bounce;
    f32 size0;
    f32 size1;
    u8 pad20[0x10];
    f32 mode;
    u8 pad34[4];
    Vec3f position;
    Vec3f velocity;
    Vec3f rotation;
    f32 acceleration;
    s32 flags;
} Blood39578Particle;

void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

s32 func_151389A8(Blood39578Particle *arg0, s32 arg1, s32 arg2,
                  s32 arg3, f32 arg4, s32 arg5) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = arg0->bounce;
    arg0->position.y = arg0->height + arg4;
    arg0->velocity.x *= bounce;
    arg0->velocity.y *= -bounce;
    arg0->velocity.z *= bounce;
    arg0->rotation.x *= bounce;
    arg0->rotation.y *= bounce;
    arg0->rotation.z *= bounce;
    if (fabsf(arg0->velocity.y) < 4.0f) {
        arg0->velocity.x = 0.0f;
        arg0->flags &= ~0x69;
        arg0->velocity.y = 0.0f;
        arg0->velocity.z = 0.0f;
        arg0->rotation.x = 0.0f;
        arg0->rotation.y = 0.0f;
        arg0->rotation.z = 0.0f;
        arg0->acceleration = 0.0f;
    }
    if (arg0->mode != 2.0f) {
        position.x = arg0->position.x;
        position.y = arg4;
        position.z = arg0->position.z;
        if (arg0->mode) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = func_150ADA68();
        random = func_150ADA20();
        func_151D9B8C((u8)mode,
            ((randomScale * 25.4f) + 39.8f) *
                ((arg0->size0 + arg0->size1) * 0.5f),
            (random % 101U) + 0x64, (void *)arg5, &position.x,
            (func_150ADA20() % 101U) + 0x50, 1, 1, 0,
            arg0->kind, arg0->color);
        *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
    }
    return 1;
}
s32 func_15134070(void *);
void func_15138120(Blood1380B4State *, s32, u8);
void func_151382E0(f32 *, s32, void *, u8, s32);
void func_15138424(Blood1380B4State *, f32 *, s32, void *, u8, s32);

void func_15138BC0(s32 arg0, u8 arg1, s32 arg2) {
    s32 sp50[4];
    u8 sp28[0x20];
    s32 temp_v0;
    u8 *a1p = &arg1;
    temp_v0 = func_15134070((void *)arg0);
    if (temp_v0 != 0x63) {
        sp28[0x1F] = func_151380B4((Blood1380B4State *)arg0, temp_v0, (f32 *)sp50);
        func_15138120((Blood1380B4State *)arg0, temp_v0, 1);
        if (sp28[0x1F] != 0) {
            func_1504715C(sp28 - 8, (void *)arg0);
            func_151382E0((f32 *)sp50, temp_v0, (void *)(sp28 - 8), *a1p, arg2);
            func_15138424((Blood1380B4State *)arg0, (f32 *)sp50, temp_v0, sp28 - 8, *a1p, arg2);
        }
    }
}
typedef struct {
    f32 height;
    u8 geometry[0x20];
} BloodHitRecord;

void func_1504715C(void *, void *);
void func_151382E0(f32 *, s32, void *, u8, s32);
void func_15138E98(Blood1380B4State *, f32 *, u8, void *, u8, s32);
void func_15139768(Blood1380B4State *, f32 *, f32, void *, u8, s32);
void func_15139D74(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513A6E0(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513ABB8(Blood1380B4State *, f32 *, u8, void *, u8, s32);
void func_1513B0F8(Blood1380B4State *, f32 *, void *, u8, s32);
void func_1513A594(Blood1380B4State *, f32 *, void *, u8, s32);

void func_15138C80(Blood1380B4State *arg0, u8 arg1, s32 arg2) {
    s32 kind;
    Vec3f position;
    u8 valid;
    BloodHitRecord hit;

    kind = func_15134070(arg0);
    if (kind != 0x63) {
        valid = func_151380B4(arg0, kind, &position.x);
        func_15138120(arg0, kind, 1);
        if (valid != 0) {
            func_1504715C(&hit, arg0);
            func_151382E0(&position.x, kind, &hit, arg1, arg2);
            switch (kind) {
            case 16:
                func_1513B0F8(arg0, &position.x, &hit, arg1, arg2);
                return;
            case 17:
                func_151036B4(&position.x, arg1, arg2);
                return;
            case 0:
            case 7:
                func_1513A6E0(arg0, &position.x, &hit, arg1, arg2);
                return;
            case 3:
                func_15138E98(arg0, &position.x, 1, &hit, arg1, arg2);
                return;
            case 5:
            case 6:
                func_15138E98(arg0, &position.x, 0, &hit, arg1, arg2);
                return;
            case 15:
                func_15139768(arg0, &position.x, 0.6f, &hit, arg1, arg2);
                return;
            case 2:
                func_15139768(arg0, &position.x, 1.0f, &hit, arg1, arg2);
                return;
            case 4:
                func_1513A594(arg0, &position.x, &hit, arg1, arg2);
                return;
            case 8:
            case 9:
                func_1513ABB8(arg0, &position.x, kind == 9, &hit, arg1, arg2);
                return;
            case 10:
            case 11:
            case 14:
            case 18:
            case 19:
                return;
            case 1:
            case 12:
            case 13:
            default:
                func_15139D74(arg0, &position.x, &hit, arg1, arg2);
                break;
            }
        }
    }
}
typedef struct BloodParticlePacket {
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
    void *owner;
    u8 field70, pad71;
    s16 field72, field74;
    u8 pad76[2];
    s32 field78;
} BloodParticlePacket;

void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);

void func_15138E98(Blood1380B4State *arg0, f32 *arg1, u8 arg2, void *arg3, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f position;

    index = func_150ADA20() % 6U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 100;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = arg0;
        burst.field70 = arg0->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(D_800A4160[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A4168[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
            if (result != NULL) {
                func_10022EC0((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)arg1, arg4, arg5);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u8 j;
        u8 bit;
        BloodParticlePacket spray;
        u32 yaw;
        u32 pitch;

        func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        packet.angles = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.field70 = arg0->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A4160[index] & bit)) {
                packet.field56 = D_800A4178[j];
                func_15143134(&D_800A4188[j].x, &packet.position.x, (s32)(arg0->field_1D4 + 0x300));
                yaw = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794((u8)yaw, (s16)(pitch % 35U - 0x54), func_150ADA68() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field40.z = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field4C = func_150ADA68() * 0.208f + -0.708f;
                packet.field54 = func_150ADA20() % 101U + 60;
                func_1513264C(&packet, 3, 0xFF, (s32)arg3, 0, arg4, arg5);
            }
        }
        if (arg2 == 0) {
            return;
        }
        spray.field0 = 1.0f;
        spray.field4 = 0.64900005f;
        spray.field8 = spray.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        spray.angles = position;
        spray.scale.x = 1.0f;
        spray.scale.y = 1.0f;
        spray.scale.z = 1.0f;
        spray.field40.y = 0.0f;
        spray.field58 = 0;
        spray.field5C = 0;
        spray.field60 = 0xFF;
        spray.field62 = 0;
        spray.field64 = 0;
        spray.field65 = 0;
        spray.field66 = 0;
        spray.field67 = 0;
        spray.field6A = 1;
        spray.owner = arg0;
        spray.field70 = arg0->field_3B;
        spray.field72 = 0xC;
        spray.field74 = 0x15;
        spray.field50 = 0x1039E9;
        spray.field61 = 0xD;
        spray.field68 = 2;
        spray.field63 = 0xB;
        spray.field56 = 0x48;
        func_15143134(&D_800A41B8.x, &spray.position.x, (s32)(arg0->field_1D4 + 0x300));
        yaw = func_150ADA20();
        pitch = func_150ADA20();
        func_15143794((u8)yaw, (s16)(pitch % 16U - 0x3C), func_150ADA68() * 7.1499996f + 10.889999f,
                      &spray.velocity);
        spray.field40.x = func_150ADA68() * 48.158f + -24.079f;
        spray.field40.z = func_150ADA68() * 48.158f + -24.079f;
        spray.field4C = func_150ADA68() * 0.323f + -1.4210001f;
        spray.field54 = func_150ADA20() % 61U + 100;
        func_1513264C(&spray, 3, 0xFF, (s32)arg3, 0, arg4, arg5);
    }
}

s32 func_15139578(Blood39578Particle *arg0, s32 arg1, s32 arg2,
                   s32 arg3, f32 arg4, s32 arg5) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = arg0->bounce;
    arg0->position.y = arg0->height + arg4;
    arg0->velocity.x *= bounce;
    arg0->velocity.y *= -bounce;
    arg0->velocity.z *= bounce;
    arg0->rotation.x *= bounce;
    arg0->rotation.y *= bounce;
    arg0->rotation.z *= bounce;
    if (fabsf(arg0->velocity.y) < 4.0f) {
        arg0->velocity.x = 0.0f;
        arg0->flags &= ~0x69;
        arg0->velocity.y = 0.0f;
        arg0->velocity.z = 0.0f;
        arg0->rotation.x = 0.0f;
        arg0->rotation.y = 0.0f;
        arg0->rotation.z = 0.0f;
        arg0->acceleration = 0.0f;
    }
    if (arg0->mode != 2.0f) {
        position.x = arg0->position.x;
        position.y = arg4;
        position.z = arg0->position.z;
        if (arg0->mode) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = func_150ADA68();
        random = func_150ADA20();
        func_151D9B8C((u8)mode,
            ((randomScale * 27.6f) + 19.7f) *
                ((arg0->size0 + arg0->size1) * 0.5f),
            (random % 101U) + 100, (void *)arg5, &position.x,
            (func_150ADA20() % 144U) + 80, 1, 1, 0, arg0->kind, arg0->color);
    }
    return 1;
}

s32 func_151C5F44(f32 *, Vec3f *, f32, f32, u8, s16, f32, u8, void *, u8, s32);

void func_15139768(Blood1380B4State *arg0, f32 *arg1, f32 arg2, void *arg3, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f position;

    index = func_150ADA20() & 3;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f * arg2;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = arg0;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.field70 = arg0->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (D_800A41C4[index] & mask) {
                burst.field56 = D_800A41C8[i];
                result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
                if (result != NULL) {
                    func_10022EC0((u8 *)(result + 1), tag, 1);
                }
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    {
        s32 count;

        count = (func_150ADA20() & 3) + 5;
        while (count > 0) {
            Vec3f direction;

            func_15143794(func_150ADA20() & 0xFF, func_150ADA20() % 71U - 0x3C, func_150ADA68() * 6.0f + 6.0f,
                          &direction);
            func_151C5F44(arg1, &direction, func_150ADA68() * 0.117000006f + -0.19700001f, 0.950865f,
                          func_150ADA20() % 66U + 0xBE, func_150ADA20() % 45U + 0x2C, func_150ADA68() * 20.0f + 50.0f,
                          0, arg3, arg4, arg5);
            count--;
        }
    }
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u8 j;
        u8 bit;

        func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f * arg2;
        packet.angles = position;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.field70 = arg0->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A41C4[index] & bit)) {
                packet.field56 = D_800A41D8[j];
                func_15143134(&D_800A41E8[j].x, &packet.position.x, (s32)(arg0->field_1D4 + 0x300));
                func_15143794(func_150ADA20() & 0xFF, func_150ADA20() % 35U - 0x54, func_150ADA68() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field40.z = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field4C = func_150ADA68() * 0.208f + -0.708f;
                packet.field54 = func_150ADA20() % 101U + 60;
                func_1513264C(&packet, 3, 0xFF, (s32)arg3, 0, arg4, arg5);
            }
        }
    }
}

void func_15139D74(Blood1380B4State *arg0, f32 *arg1, void *arg2, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f position;

    index = func_150ADA20() % 3U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x190;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = arg0;
        burst.field70 = arg0->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 3; i++, mask <<= 1) {
            if (!(D_800A4218[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A421C[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg3, arg4);
            if (result != NULL) {
                func_10022EC0((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)arg1, arg3, arg4);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        packet.angles = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.field70 = arg0->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 3; j++, bit <<= 1) {
            if (!(D_800A4218[index] & bit)) {
                packet.field56 = D_800A4228[j];
                func_15143134(&D_800A4234[j].x, &packet.position.x, (s32)(arg0->field_1D4 + 0x300));
                yaw = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794((u8)yaw, (s16)(pitch % 35U - 0x54), func_150ADA68() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field40.z = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field4C = func_150ADA68() * 0.208f + -0.708f;
                packet.field54 = func_150ADA20() % 101U + 60;
                func_1513264C(&packet, 3, 0xFF, (s32)arg2, 0, arg3, arg4);
            }
        }
    }
}

typedef struct BloodA24CDescriptor {
    s32 count, countRange;
    Vec3f position;
    s16 angle, angleRange, pitch, pitchRange;
    f32 magnitude, magnitudeRange, field24, field28;
    s16 lifetime, lifetimeRange;
    f32 size, sizeRange, spread, probability;
    u8 variant;
    u8 pad41[3];
} BloodA24CDescriptor;

typedef struct BloodA24CHeader {
    s32 tag;
    u16 value;
    u8 kind, pad7;
    s32 mode;
} BloodA24CHeader;

void func_15133E3C(s32, u8);
void func_1515080C(BloodA24CDescriptor *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32, u8, u8, u8, s32);

void func_1513A24C(Vec3f *arg0, const s32 *arg1, const f32 *arg2, s32 arg3,
                   f32 arg4, u8 arg5, u8 arg6, u8 *arg7, void *arg8,
                   u8 arg9, s32 arg10) {
    BloodA24CDescriptor descriptor;
    BloodA24CHeader header;
    s32 mode;

    descriptor.count = 0x28;
    descriptor.countRange = 0;
    descriptor.position = *arg0;
    descriptor.size = 1 * arg4;
    descriptor.angle = 0;
    descriptor.angleRange = 0xFF;
    descriptor.lifetime = 0x1E0;
    descriptor.lifetimeRange = 0xF0;
    descriptor.variant = arg6;
    descriptor.sizeRange = 0 * arg4;
    header.tag = 4;
    mode = -1;
    descriptor.pitch = -0x40;
    descriptor.pitchRange = 0xC;
    descriptor.magnitudeRange = 5.0f;
    descriptor.probability = 1.0f;
    descriptor.magnitude = 13.0f;
    descriptor.field24 = -1.0070001f;
    descriptor.field28 = 0.252f;
    descriptor.spread = 16.102001f;
    if (arg5 != 1) {
        if (arg5 != 0xD) {
            if (arg5 == 0x13 && D_800BE9F0 == 0x3C) {
                descriptor.probability = 0.0f;
            }
        } else {
            descriptor.pitch = -0x2E;
            descriptor.pitchRange = 0x14;
            descriptor.magnitude = 15.0f;
            descriptor.magnitudeRange = 8.0f;
            descriptor.field24 = -1.2620001f;
            descriptor.field28 = 0.49f;
            descriptor.spread = 12.911f;
        }
    } else {
        BloodA24CLookup lookup;
        u8 index;

        lookup = D_800A4258;
        index = arg7[0x128];
        if (index >= 4) {
            index = 3;
        }
        header.value = lookup.values[index];
        header.kind = 6;
        header.mode = 3;
        mode = 1;
    }
    {
        s32 enabled;

        if (D_800BE616 != 0) {
            enabled = 1;
        } else {
            enabled = 0;
        }
        func_1515080C(&descriptor, arg1, arg2, arg3, &header, 0xC,
                      6, 1, mode, arg8, 5.0f, 1, enabled, arg9, arg10);
    }
    func_15133E3C(0, 0x45);
}

typedef struct {
    s32 field_0;
    s32 field_4;
    Vec3i position;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    f32 field_30;
    f32 field_34;
    f32 field_38;
} BloodA48CConfig;

void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

void func_1513A48C(Vec3i *arg0, u8 arg1, s32 arg2) {
    BloodA48CConfig config;

    config.field_0 = 8;
    config.field_4 = 4;
    config.position = *arg0;
    config.field_14 = 0;
    config.field_16 = 0xFF;
    config.field_18 = -0x37;
    config.field_1A = 0x20;
    config.field_2C = 0x28;
    config.field_2E = 0x14;
    config.field_30 = 0.07f;
    config.field_34 = 0.07f;
    config.field_1C = 10.0f;
    config.field_20 = 9.0f;
    config.field_24 = -1.0040001f;
    config.field_28 = 0.254f;
    config.field_38 = 23.446001f;
    func_15152190(&config, D_800A4260, D_800A4264, 1, 0.0f, 1,
                  (s32)arg1, arg2);
}
void func_1513A594(Blood1380B4State *arg0, f32 *arg1, void *arg2, u8 arg3, s32 arg4) {
    func_1513A5E0((s32)arg1, arg3, arg4);
    // RULE-EXCEPTION: return-only guard, the reference tests field_1D4 at 0x1513A5CC/0x1513A5D0 (lw, beqz) with an empty branch
    if (arg0->field_1D4 == NULL) {
        return;
    }
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its purpose, wording and position are a guess, copied from the twin guard pair in func_15138E98. It changes the
    // argument homing and reloads before 0x1513A5C4; without it 789; `arg0 == NULL` also scores 0.
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
}

typedef struct {
    s32 field_0;
    s32 field_4;
    Vec3i position;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    f32 field_30;
    f32 field_34;
    f32 field_38;
} BloodA5E0Config;

void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

void func_1513A5E0(s32 arg0, u8 arg1, s32 arg2) {
    BloodA5E0Config config;

    config.field_0 = 7;
    config.field_4 = 7;
    config.position = *(Vec3i *)arg0;
    config.field_14 = 0;
    config.field_16 = 0xFF;
    config.field_18 = -0x32;
    config.field_1A = 0x1B;
    config.field_1C = 4.0f;
    config.field_20 = 4.0f;
    config.field_2C = 0x19;
    config.field_2E = 0x28;
    config.field_30 = 0.0201f;
    config.field_34 = 0.0201f;
    config.field_24 = -0.43f;
    config.field_28 = 0.272f;
    config.field_38 = 20.187f;
    func_15152190(&config, D_800A4268, D_800A4270, 2, 0.0f, 1,
                  arg1, arg2);
}

void func_1513A6E0(Blood1380B4State *arg0, f32 *arg1, void *arg2, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f position;

    index = func_150ADA20() % 6U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = arg0;
        burst.field70 = arg0->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(D_800A4278[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A4280[i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg3, arg4);
            if (result != NULL) {
                func_10022EC0((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)arg1, arg3, arg4);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        packet.angles = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.field70 = arg0->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(D_800A4278[index] & bit)) {
                packet.field56 = D_800A4290[j];
                func_15143134(&D_800A42A0[j].x, &packet.position.x, (s32)(arg0->field_1D4 + 0x300));
                yaw = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794((u8)yaw, (s16)(pitch % 35U - 0x54), func_150ADA68() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field40.z = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field4C = func_150ADA68() * 0.208f + -0.708f;
                packet.field54 = func_150ADA20() % 101U + 60;
                func_1513264C(&packet, 3, 0xFF, (s32)arg2, 0, arg3, arg4);
            }
        }
    }
}

void func_1513ABB8(Blood1380B4State *arg0, f32 *arg1, u8 arg2, void *arg3, u8 arg4, s32 arg5) {
    u8 index;
    Vec3f position;

    index = func_150ADA20() % 3U;
    {
        BloodParticlePacket burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.field0 = 1.0f;
        burst.field4 = 1.0f;
        burst.field8 = burst.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        burst.angles.x = 0.0f;
        burst.angles.y = 0.0f;
        burst.angles.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.field40.x = 0.0f;
        burst.field40.y = 0.0f;
        burst.field40.z = 0.0f;
        burst.field4C = 0.0f;
        burst.field50 = 0x101900;
        burst.field54 = 0x64;
        burst.field58 = 5;
        burst.field5C = 0;
        burst.field60 = 0xFF;
        burst.field61 = 0;
        burst.field62 = 0;
        burst.field63 = 0;
        burst.field64 = 0;
        burst.field65 = 0;
        burst.field66 = 0;
        burst.field67 = 0;
        burst.field68 = 5;
        burst.field6A = 1;
        burst.owner = arg0;
        burst.field70 = arg0->field_3B;
        burst.field72 = 0xC;
        burst.field74 = 0x15;
        for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
            if (!(D_800A42D0[index] & mask)) {
                continue;
            }
            burst.field56 = D_800A42D4[arg2][i];
            result = func_15132A4C(&burst, 3, 0xFF, 1, arg4, arg5);
            if (result != NULL) {
                func_10022EC0((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1513A5E0((s32)arg1, arg4, arg5);
    {
        f32 first[3];
        f32 second[3];
        BloodParticlePacket packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.field0 = 1.0f;
        packet.field4 = 0.64900005f;
        packet.field8 = packet.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
        packet.angles = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.field40.y = 0.0f;
        packet.field58 = 0;
        packet.field5C = 0;
        packet.field60 = 0xFF;
        packet.field62 = 0;
        packet.field64 = 0;
        packet.field65 = 0;
        packet.field66 = 0;
        packet.field67 = 0;
        packet.field6A = 1;
        packet.owner = arg0;
        packet.field70 = arg0->field_3B;
        packet.field72 = 0xC;
        packet.field74 = 0x15;
        packet.field50 = 0x1039E9;
        packet.field61 = 0xD;
        packet.field68 = 2;
        packet.field63 = 9;
        for (j = 0, bit = 1; j < 2; j++, bit <<= 1) {
            if (!(D_800A42D0[index] & bit)) {
                packet.field56 = D_800A42E4[arg2][j];
                func_15143134(&D_800A42F4[arg2][j].x, &packet.position.x, (s32)(arg0->field_1D4 + 0x300));
                yaw = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794((u8)yaw, (s16)(pitch % 35U - 0x54), func_150ADA68() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.field40.x = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field40.z = func_150ADA68() * 30.746002f + -15.373001f;
                packet.field4C = func_150ADA68() * 0.208f + -0.708f;
                packet.field54 = func_150ADA20() % 101U + 60;
                func_1513264C(&packet, 3, 0xFF, (s32)arg3, 0, arg4, arg5);
            }
        }
    }
}

void func_1513B0B8(BloodState *arg0, s32 arg1, u8 arg2) {
    s32 *counter = &arg0->unk170;

    if (arg2 == 0x45) {
        if (--*counter < 0) {
            arg0->flags60 |= 0x80;
        }
    }
}

void func_1513B0F8(Blood1380B4State *arg0, f32 *arg1, void *arg2, u8 arg3, s32 arg4) {
    u8 index;
    Vec3f rotation;
    BloodParticlePacket spawn;
    u8 i;
    u8 mask;
    u8 bit;
    u8 tag;
    u32 yaw;
    u32 pitch;
    f32 first[3];
    f32 second[3];
    BloodParticlePacket drop;

    func_151036B4((Vec3i *)arg1, arg3, arg4);
    {
        u32 random = func_150ADA20();

        index = random % 3;
    }
    tag = 0xC;
    spawn.field0 = 1.0f;
    spawn.field4 = 1.0f;
    spawn.field8 = spawn.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
    spawn.angles.x = 0.0f;
    spawn.angles.y = 0.0f;
    spawn.angles.z = 0.0f;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position.x = 0.0f;
    spawn.position.y = 0.0f;
    spawn.position.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.field40.x = 0.0f;
    spawn.field40.y = 0.0f;
    spawn.field40.z = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0x101900;
    spawn.field54 = 100;
    spawn.field58 = 5;
    spawn.field5C = 0;
    spawn.field60 = 0xFF;
    spawn.field61 = 0;
    spawn.field62 = 0;
    spawn.field63 = 0;
    spawn.field64 = 0;
    spawn.field65 = 0;
    spawn.field66 = 0;
    spawn.field67 = 0;
    spawn.field68 = 5;
    spawn.field6A = 1;
    spawn.owner = arg0;
    spawn.field70 = arg0->field_3B;
    spawn.field72 = 0xC;
    spawn.field74 = 0x15;
    for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
        if (D_800A4324[index] & mask) {
            ModelEffect *particle;

            spawn.field56 = D_800A4328[i];
            particle = func_15132A4C(&spawn, 3, 0xFF, 1, arg3, arg4);
            if (particle != NULL) {
                func_10022EC0((u8 *)(particle + 1), &tag, 1);
            }
        }
    }
    if (arg0->field_1D4 == NULL) {
        return;
    }
    if ((arg0->field_74 & 0xF) == 0xF) {
        return;
    }
    func_1503F404((s32)(arg0->field_1D4 + 0x300), (s32)&first[0], (s32)&first[1], (s32)&first[2],
                  (s32)&rotation.x, (s32)&rotation.y, (s32)&rotation.z,
                  (s32)&second[0], (s32)&second[1], (s32)&second[2]);
    drop.field0 = 1.0f;
    drop.field4 = 0.64900005f;
    drop.field8 = drop.fieldC = (arg0->field_14C + arg0->field_150) * 0.5f;
    drop.angles = rotation;
    drop.scale.x = 1.0f;
    drop.scale.y = 2.0f;
    drop.scale.z = 1.0f;
    drop.field40.y = 0.0f;
    drop.field58 = 0;
    drop.field5C = 0;
    drop.field60 = 0xFF;
    drop.field62 = 0;
    drop.field64 = 0;
    drop.field65 = 0;
    drop.field66 = 0;
    drop.field67 = 0;
    drop.field6A = 1;
    drop.owner = arg0;
    drop.field70 = arg0->field_3B;
    drop.field72 = 0xC;
    drop.field74 = 0x15;
    drop.field50 = 0x1039E9;
    drop.field61 = 0xD;
    drop.field68 = 2;
    drop.field63 = 9;
    for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
        if (!(D_800A4324[index] & bit)) {
            u32 random;

            drop.field56 = D_800A4330[i];
            func_15143134(D_800A4338[i], &drop.position.x, (s32)(arg0->field_1D4 + 0x300));
            yaw = func_150ADA20();
            pitch = func_150ADA20();
            func_15143794((u8)yaw, (pitch % 35U) - 0x54, (func_150ADA68() * 6.12f) + 3.0f, &drop.velocity);
            drop.field40.x = (func_150ADA68() * 30.746002f) + -15.373001f;
            drop.field40.z = (func_150ADA68() * 30.746002f) + -15.373001f;
            drop.field4C = (func_150ADA68() * 0.208f) + -0.708f;
            random = func_150ADA20();
            drop.field54 = (random % 101U) + 0x3C;
            func_1513264C(&drop, 3, 0xFF, (s32)arg2, 0, arg3, arg4);
        }
    }
}

typedef void (*BloodEmitter)(f32, f32, f32, f32, f32, f32, void *);
typedef s32 (*BloodDripCallback)(void *);
typedef void (*BloodHook)(void);
typedef s32 (*BloodSprayCallback)(BloodSpray *);
typedef void (*BloodSprayShape)(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, BloodSpray *);
typedef f32 (*BloodSprayScale)(BloodSpray *);
typedef void (*BloodStateHook)(BloodState *);

void func_151A4638(f32, f32, f32, f32, f32, f32, u8 *);
void func_151AA30C(f32, f32, f32, s32, f32, s32, void *);
void func_151AB3A4(f32, f32, f32, f32, f32, f32, void *);
void func_150C60D8(f32, f32, f32, f32, f32, f32, void *);
void func_150C6A08(f32, f32, f32, f32, f32, f32, void *);
void func_151AE890(f32, f32, f32, f32, f32, f32, u8 *);
void func_150EA5CC(f32, f32, f32, f32, f32, f32);
void func_151B4E4C(f32, f32, f32, f32, f32, f32, void *);
void func_151B50A4(f32, f32, f32, f32, f32, f32, void *);
void func_151AF338(f32, f32, f32, f32, f32, f32, void *);
void func_150E03F8(f32, f32, f32, f32, f32, f32, void *);
u8 func_151AB6B8(void *);
s32 func_150C63EC(void *);
s32 func_150C6D1C(void *);
void func_151AB788(void *);
void func_150C6410(u8 *);
void func_150C6D40(u8 *);
void func_151AB7D8(void *);
void func_150C6438(u8 *);
void func_150C6D68(u8 *);
void func_151A7610(f32, f32, f32, f32, f32, f32, u8 *);
void func_15159BB0(f32, f32, f32, s32, s32, s32, void *);
void func_151B86F4(f32, f32, f32, f32, f32, f32, void *);
void func_151BC370(f32, f32, f32, f32, f32, f32, void *);
void func_150C2898(f32, f32, f32, f32, f32, f32, void *);
s32 func_151BC580(void *);
s32 func_151AA5A4(void *);
s32 func_150EA10C(u8 *);
s32 func_151938E4(u8 *);
s32 func_151BD42C(u8 *);
s32 func_150D11B4(void *);
void func_151AA6D8(Vec3f *, Vec3f *, s32, s32, f32, void *);
void func_150C71C0(f32 *, f32 *, s32, s32, s32, u8 *);
void func_150EA11C(Vec3f *, Vec3f *, s32, s32, f32, void *);
void func_151938FC(Vec3f *, Vec3f *, s32, s32, f32, void *);
void func_151BD43C(Vec3f *, Vec3f *, s32, s32, f32, void *);
void func_151C5E74(void *, void *, void *, void *, f32, u8 *);
void func_150D1204(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, void *);
void func_150F695C(void *, void *, void *, void *, f32, u8 *);
f32 func_151AAA4C(u8 *);
f32 func_150EA490(void *);
f32 func_151BD750(void *);
s32 func_151AABA0(void *);
void func_151AAB50(u8 *);
void func_151AAB78(u8 *);

/*
 * This unit's complete .data section, 0x80089A20-0x80089BBC plus end-of-object
 * padding to 0x80089BC0: 20 pointers to id lists in .rodata, the
 * particle callback tables and four kind groups. game_1028F0 also reads
 * D_80089A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const s32 *D_80089A20[] = {
    D_800A3C6C, D_800A3C94, D_800A3CB4, D_800A3CD4,
    D_800A3CF4, D_800A3D14, D_800A3D34, D_800A3D54,
    D_800A3D7C, D_800A3D9C, D_800A3DBC, D_800A3DEC,
    D_800A3E0C, D_800A3E2C, D_800A3E48, D_800A3E70,
    D_800A3E90, D_800A3EB4, D_800A3ED4, D_800A3EF0,
};
void (*D_80089A70[])(f32, f32, f32, f32, f32, f32, void *) = {
    (BloodEmitter)func_151348F0,
    (BloodEmitter)func_151A4638,
    (BloodEmitter)func_151AA30C,
    (BloodEmitter)func_151AB3A4,
    (BloodEmitter)func_150C60D8,
    (BloodEmitter)func_150C6A08,
    (BloodEmitter)func_151AE890,
    (BloodEmitter)func_150EA5CC,
    (BloodEmitter)func_151B4E4C,
    (BloodEmitter)func_151B50A4,
    (BloodEmitter)func_151AF338,
    (BloodEmitter)func_150E03F8,
};
s32 (*D_80089AA0[])(void *) = {
    (BloodDripCallback)func_151AB6B8,
    (BloodDripCallback)func_150C63EC,
    (BloodDripCallback)func_150C6D1C,
};
void (*D_80089AAC[])(void) = {
    (BloodHook)func_151346EC,
    (BloodHook)func_151AB788,
    (BloodHook)func_150C6410,
    (BloodHook)func_150C6D40,
    (BloodHook)func_151346EC,
    (BloodHook)func_151346EC,
    (BloodHook)func_151346EC,
    (BloodHook)func_151346EC,
    (BloodHook)func_151346EC,
    (BloodHook)func_151346EC,
};
void (*D_80089AD4[])(void) = {
    (BloodHook)func_1513470C,
    (BloodHook)func_151AB7D8,
    (BloodHook)func_150C6438,
    (BloodHook)func_150C6D68,
    (BloodHook)func_1513470C,
    (BloodHook)func_1513470C,
    (BloodHook)func_1513470C,
    (BloodHook)func_1513470C,
    (BloodHook)func_1513470C,
    (BloodHook)func_1513470C,
};
void (*D_80089AFC[])(f32, f32, f32, f32, f32, f32, void *) = {
    (BloodEmitter)func_15134CD4,
    (BloodEmitter)func_151A7610,
    (BloodEmitter)func_15159BB0,
    (BloodEmitter)func_151B86F4,
    (BloodEmitter)func_151BC370,
    (BloodEmitter)func_15136AE4,
    (BloodEmitter)func_150C2898,
};
s32 (*D_80089B18[])(void *) = {
    (BloodDripCallback)func_151BC580,
};
BloodSprayCallback D_80089B1C[] = {
    (BloodSprayCallback)func_15135658,
    (BloodSprayCallback)func_151AA5A4,
    (BloodSprayCallback)func_150EA10C,
    (BloodSprayCallback)func_151938E4,
    (BloodSprayCallback)func_151BD42C,
    (BloodSprayCallback)func_15137E10,
    (BloodSprayCallback)func_150D11B4,
};
BloodSprayShape D_80089B38[] = {
    (BloodSprayShape)func_151AA6D8,
    (BloodSprayShape)func_150C71C0,
    (BloodSprayShape)func_150EA11C,
    (BloodSprayShape)func_151938FC,
    (BloodSprayShape)func_151BD43C,
    (BloodSprayShape)func_15137E60,
    (BloodSprayShape)func_151C5E74,
    (BloodSprayShape)func_150D1204,
    (BloodSprayShape)func_150F695C,
};
BloodSprayScale D_80089B5C[] = {
    (BloodSprayScale)func_15135670,
    (BloodSprayScale)func_151AAA4C,
    (BloodSprayScale)func_150EA490,
    (BloodSprayScale)func_151BD750,
};
BloodSprayCallback D_80089B6C[] = {
    (BloodSprayCallback)func_151AABA0,
};
BloodStateHook D_80089B70[] = {
    (BloodStateHook)func_151352EC,
    (BloodStateHook)func_151AAB50,
    (BloodStateHook)func_151352EC,
    (BloodStateHook)func_151352EC,
    (BloodStateHook)func_151352EC,
    (BloodStateHook)func_151352EC,
};
BloodStateHook D_80089B88[] = {
    (BloodStateHook)func_1513530C,
    (BloodStateHook)func_151AAB78,
    (BloodStateHook)func_1513530C,
    (BloodStateHook)func_1513530C,
    (BloodStateHook)func_1513530C,
    (BloodStateHook)func_1513530C,
};
Blood356D4Kinds D_80089BA0 = { { 0x3A, 0x3B } };
s32 D_80089BA4 = 2;
Blood356D4Kinds D_80089BA8 = { { 0x3C, 0x3D } };
Blood36698Kinds D_80089BAC = { { 0x3A, 0x3B, 0x3C, 0x3D } };
