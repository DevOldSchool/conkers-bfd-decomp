#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_B21B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15084D70
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct GameB21B0Inner {
    u8 pad0[0x23];
    u8 unk_23;
    u8 pad24[0x54];
    u8 unk_78;
    u8 pad79[0x9B];
    s16 unk_114;
    s16 unk_116;
    s16 unk_118;
    u8 pad11A;
    u8 field_11B;
    u8 pad11C[0x7F];
    u8 unk_19B;
} GameB21B0Inner;

typedef struct GameB21B0Object {
    u8 pad0[4];
    u8 modelIndex;
    u8 pad5[0xF];
    f32 x_position;
    f32 y_position;
    f32 z_position;
    u8 pad20[8];
    f32 unk_28;
    f32 old_x_position;
    f32 old_y_position;
    f32 old_z_position;
    u8 pad38[3];
    u8 unique_id;
    u8 pad3C[4];
    f32 unk_40;
    u8 pad44[0x32];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 pad7C[7];
    u8 unk_83;
    u8 pad84[0x34];
    f32 unk_B8;
    u8 padBC[0x6B];
    u8 unk_127;
    u8 pad128[0x3C];
    f32 unk_164;
    f32 unk_168;
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0xC];
    f32 unk_180;
    u8 pad184[0x48];
    f32 unk_1CC;
    u8 pad1D0[0x5C];
    u16 unk_22C;
    u8 pad22E[0xCA];
    u16 unk_2F8;
    u8 pad2FA[0x1E];
    void *camera;
    GameB21B0Inner *inner;
} GameB21B0Object;

extern u8 *D_80087240[];
extern u8 D_8009D954[];

/* Semantic role: actor_get_animation_model_representative.
 * Scans seven model-sharing groups, returning the first member of the first
 * matching group or the current model byte unchanged. Model assignment stores
 * this bank-02 animation-resource model index separately at actor +6.
 * See docs/evidence/assets/naming/actor_animation_model_group_semantics.md.
 */
s32 func_15084D00(GameB21B0Object *arg0) {
    s32 i;
    s32 j;
    s32 value;

    value = arg0->modelIndex;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < D_8009D954[i]; j++) {
            if (value == D_80087240[i][j]) {
                return D_80087240[i][0];
            }
        }
    }
    return value;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_B21B0/func_15084D70.s")
void func_15085410(GameB21B0Object *arg0, s32 arg1) {
    arg0->inner->field_11B = arg1;
}
u8 func_15085420(GameB21B0Object *arg0) {
    return arg0->inner->field_11B;
}
void func_15084D70(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);
f32 func_1506AD30(void *, f32, u8);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1505D6F0(u8 *, s32);
void func_15005818(void *, void *, Vec3f *);
void func_15169040(s32, u8);

extern u8 D_800CC2D0[];
extern u8 D_800D18A8;
extern void *D_800D154C;
extern u8 D_800C3E78;
extern u8 D_800BE616;

void func_15085430(GameB21B0Object *arg0, s32 arg1, s32 arg2) {
    s16 position[3];
    Vec3f spawn;
    u8 yaw;
    u8 facing;
    s32 group;
    s32 kind;
    void *previous;
    s32 previousIndex;
    struct {
        GameB21B0Object *object;
        u8 kind;
    } descriptor;

    func_15084D70(arg0->unk_127, arg1, D_800D18A8, position, &spawn, &yaw, &facing, &kind, &group, arg2, NULL);
    previous = D_800D154C;
    previousIndex = D_800C3E78;
    D_800D154C = arg0;
    D_800C3E78 = ((u8 *)arg0 - D_800CC2D0) / 812;
    func_1506AD30(arg0, 800.0f, 1);
    D_800D154C = previous;
    D_800C3E78 = previousIndex;
    arg0->x_position = position[0];
    arg0->y_position = position[1];
    arg0->z_position = position[2];
    arg0->old_x_position = arg0->x_position;
    arg0->old_y_position = arg0->y_position;
    arg0->old_z_position = arg0->z_position;
    arg0->unk_76 = arg0->unk_78 = arg0->unk_7A = facing << 8;
    arg0->unk_40 = (s16)(arg0->unk_7A + 0x4000);
    arg0->unk_40 *= 0.0054931640625f;
    arg0->unk_B8 = (yaw * 360) >> 8;
    while (arg0->unk_B8 > 180.0f) {
        arg0->unk_B8 -= 360.0f;
    }
    arg0->unk_28 = 0.0f;
    arg0->unk_180 = arg0->y_position;
    if (arg0->inner != NULL) {
        func_1507C3E0(arg0, &arg0->inner->unk_114, &arg0->inner->unk_116, &arg0->inner->unk_118);
    }
    arg0->unk_1CC = arg0->y_position;
    arg0->unk_2F8 &= ~0x10;
    arg0->unk_22C |= 0x200;
    arg0->unk_164 = 0.0f;
    arg0->unk_168 = 0.0f;
    arg0->unk_16C = 0.0f;
    arg0->unk_170 = 0.0f;
    if (arg0->unk_127 != 0xFF) {
        arg0->inner->unk_23 = group;
        if (D_800BE616 != 0 && D_800D18A8 != 0) {
            func_1505D6F0((u8 *)arg0, ((u8 *)arg0 - D_800CC2D0) / 812);
        }
        if (arg0->inner->unk_78 == 0 && arg0->inner->unk_19B != 4 && arg0->inner->unk_19B != 7) {
            arg0->unk_83 = 0;
        }
    } else {
        arg0->unk_83 = 0;
    }
    if (arg0->camera != NULL) {
        func_15005818(arg0->camera, arg0, &spawn);
    }
    descriptor.object = arg0;
    descriptor.kind = arg0->unique_id;
    func_15169040((s32)&descriptor, 4);
}
/* Fields recovered from the shared 0x1C-byte player records. */
typedef struct GameB21B0PlayerRecord {
    s32 field_0;
    s32 field_4;
    s8 field_8;
    s8 field_9;
    u8 field_A;
    u8 padB;
    s32 field_C;
    u8 pad10[0xC];
} GameB21B0PlayerRecord;

extern GameB21B0PlayerRecord D_800D213C[];
extern u16 D_800D2340;

/* D_800D2138: 0x20C-byte player state block (cleared as one unit elsewhere). */
typedef struct GameB21B0PlayerState {
    s32 field_0;
    GameB21B0PlayerRecord records[18];
    u8 pad1FC[0xC];
    u16 field_208;
    u8 pad20A[2];
} GameB21B0PlayerState;

extern GameB21B0PlayerState D_800D2138;
extern u16 D_8008FDBC;
extern s8 D_800E0C20;

/* Takes s16 player and selector and a full-word value: the prologue narrows a0/a1
 * (sll/sra at 0x15085714..0x15085724) but never a2, which cases 0/1/9 store as a word
 * (0x15085768, 0x15085784, 0x15085920) and cases 10/11 add or subtract as a word. */
void func_15085710(s16 arg0, s16 arg1, s32 arg2) {
    GameB21B0PlayerRecord *record = &D_800D2138.records[arg0];

    if (arg0 >= 0xFF) {
        return;
    }
    switch (arg1) {
    case 0:
        record->field_0 = arg2;
        break;
    case 1:
        record->field_4 = arg2;
        break;
    case 2:
        if (D_8008FDBC & 1) {
            arg2 = 6;
        }
        record->field_8 = arg2;
        break;
    case 3:
        record->field_8 += arg2;
        record->field_8 = (record->field_8 > 100) ? 100 : record->field_8;
        break;
    case 4:
        if (!(D_8008FDBC & 1)) {
            record->field_8 -= arg2;
        }
        break;
    case 5:
        record->field_9 = arg2;
        break;
    case 6:
        record->field_9 += arg2;
        record->field_9 = (record->field_9 > 99) ? 99 : record->field_9;
        break;
    case 7:
        record->field_9 -= arg2;
        record->field_9 = (record->field_9 < 0) ? 0 : record->field_9;
        break;
    case 8:
        record->field_A = arg2;
        break;
    case 9:
        record->field_C = arg2;
        break;
    case 10:
        if (D_800BE616 == 0 || D_800E0C20 == 0) {
            // RULE-EXCEPTION: block, its end keeps sw $t9,0xC($v0) out of the jr delay slot the reference leaves as nop (0x15085960, 0x15085968); record->field_C += arg2 without the block scores 320 (60 is the relocation-only baseline)
            s32 *score = &record->field_C;

            *score += arg2;
        }
        break;
    case 11:
        record->field_C -= arg2;
        record->field_C = (record->field_C < 0) ? 0 : record->field_C;
        break;
    }
}

s32 func_150859AC(s16 arg0, s16 arg1) {
    if (arg0 >= 0xFF) {
        return 0;
    }
    switch (arg1) {
    case 0:
        return D_800D2340 & (1 << arg0);
    case 1:
        return D_800D213C[arg0].field_0;
    case 2:
        return D_800D213C[arg0].field_4;
    case 3:
        return D_800D213C[arg0].field_8;
    case 4:
        return D_800D213C[arg0].field_9;
    case 5:
        return D_800D213C[arg0].field_A;
    case 6:
        return D_800D213C[arg0].field_C;
    }
}


void func_15085ABC(s16 arg0) {
    s32 i;

    if (D_800D18A8 != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if ((1 << i) & arg0) {
            func_15085710(i, 5, ((u8 (*)[0x32C])&D_800CC2D0)[i][0x1CA]);
        }
    }
}
