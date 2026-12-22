#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_B21B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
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
    u8 pad19C[0x14];
    s8 unk_1B0;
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
    u8 team;
    u8 pad129[0x3B];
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
    u8 pad320[0xC];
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
typedef struct GameB21B0Spawn {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_6;
    u8 unk_7;
    f32 offX;
    f32 offY;
    f32 offZ;
    u8 unk_14;
    s8 unk_15;
    s8 unk_16;
    u8 unk_17;
} GameB21B0Spawn;

typedef struct GameB21B0Rules {
    u8 unk_0[0x42];
    s8 unk_42;
} GameB21B0Rules;

extern s8 D_8008FD8C;
extern GameB21B0Rules *D_8008FDD4;
extern f32 D_8009D960;
extern f32 D_8009D964;
extern u8 D_800BE616;
extern s32 D_800BE9F0;
extern u8 D_800CC2D0[];
extern s32 D_800D2120;
extern s32 D_800D2124;
extern s32 D_800D2128;
extern GameB21B0Spawn *D_800D212C;
extern u8 D_800D18A8;
extern u8 D_800DDE38;
extern s8 D_800E0BE3;
f32 func_150ADA68(void);
f32 func_15047C00(f32);
f32 func_15047D60(f32);

#define PLAYERS ((GameB21B0Object *)D_800CC2D0)

s32 func_15084D70(s32 arg0, s32 arg1, s32 arg2, s16 *arg3, f32 *arg4, u8 *arg5, u8 *arg6, s32 *arg7, s32 *arg8, s32 arg9, s32 *arg10) {
    s32 update;
    s32 mask;
    f32 dx;
    s32 team;
    s32 best;
    s32 j;
    f32 minDist;
    f32 bestDist;
    GameB21B0Inner *inner;
    s32 spawn;

    update = 1;
    if (D_800BE9F0 == 0x2B) {
        update = 0;
        D_800D18A8 = 0;
    }
    if (D_800BE616 != 0 && D_8008FDD4->unk_42 == 0 && D_800E0BE3 != 0) {
        update = 0;
    }
    if (arg0 != 0xFF) {
        if (arg1 == -1) {
            arg1 = PLAYERS[arg0].inner->field_11B;
        }
        if (update != 0) {
            PLAYERS[arg0].inner->field_11B = 0;
        }
    }
    arg1 &= 0xFFF;
    if (arg1 >= D_800D2128 || arg1 < 0) {
        arg1 = 0;
    }
    if (D_800D212C != NULL) {
        if (D_800BE616 != 0 && D_800D18A8 != 0) {
            s32 count;
            s32 cur;
            s32 player;
            f32 dz;
            f32 r;
            u8 candidates[24];

            team = PLAYERS[arg0].team;
            inner = PLAYERS[arg0].inner;
            count = 0;
            best = 0;
            if (team == 0) {
                mask = D_800D2120;
            } else {
                mask = D_800D2124;
            }
            for (spawn = 0; spawn < D_800D2128; spawn++) {
                if ((1 << spawn) & mask) {
                    candidates[count++] = spawn;
                }
            }
            bestDist = 0.0f;
            cur = inner->unk_1B0;
            for (j = 0; j < count; j++) {
                if (cur != candidates[j]) {
                    minDist = D_8009D960;
                    for (player = 0; player < D_8008FD8C; player++) {
                        if (team != PLAYERS[player].team) {
                            dx = PLAYERS[player].x_position - D_800D212C[candidates[j]].x;
                            dz = PLAYERS[player].z_position - D_800D212C[candidates[j]].z;
                            dx = dx * dx + dz * dz;
                            if (dx < minDist) {
                                minDist = dx;
                            }
                        }
                    }
                    r = func_150ADA68() * 500.0f;
                    minDist += r * r;
                    if (bestDist < minDist) {
                        best = j;
                        bestDist = minDist;
                    }
                }
            }
            inner = PLAYERS[arg0].inner;
            if (D_8008FDD4->unk_42 != 0 || D_800E0BE3 == 0) {
                arg1 = candidates[best];
            }
            inner->unk_1B0 = arg1;
            arg2 = 0;
        }
        spawn = arg1;
        if (arg2 != 0 && D_800D212C[arg1].unk_16 != 0) {
            spawn = D_800D212C[arg1].unk_16;
            if (spawn == -1 || spawn >= D_800D2128) {
                spawn = arg1;
            }
            if (arg10 != NULL) {
                if (D_800D212C[spawn].unk_15 >= 0) {
                    *arg10 = 0;
                } else if (D_800D212C[spawn].unk_15 == -1) {
                    *arg10 = 0;
                } else {
                    *arg10 = 1;
                }
            }
        } else if (arg2 != 0 && D_800D212C[arg1].unk_16 == 0) {
            D_800DDE38 = 2;
        }
        arg4[0] = D_800D212C[spawn].offX;
        arg4[1] = D_800D212C[spawn].offY;
        arg4[2] = D_800D212C[spawn].offZ;
        arg3[0] = D_800D212C[spawn].x;
        arg3[1] = D_800D212C[spawn].y;
        arg3[2] = D_800D212C[spawn].z;
        *arg5 = D_800D212C[spawn].unk_6;
        *arg6 = D_800D212C[spawn].unk_7;
        *arg7 = D_800D212C[spawn].unk_14;
        // RULE-EXCEPTION: constant index, the reference keeps &D_800BE616 in $t1 (lui/addiu at 0x15084DAC, reloaded at 0x150850E4; lbu 0($t1) at 0x15084DB4, 0x15084EB4, 0x150852C0); with arg3[0] below it is rebuilt with lui/lbu at each of the three reads (745; 30 is the relocation-only baseline)
        j = 0;
        *arg8 =D_800D212C[spawn].unk_15;
        if (D_800BE616 != 0 && D_800D18A8 == 0) {
            f32 angle;
            f32 dist;
            f32 offset;

            angle = *arg6 * D_8009D964 * 0.0078125f;
            dist = func_150ADA68() * 80.0f - 40.0f;
            offset = func_15047D60(angle) * dist;
            arg3[j] += offset;
            offset = func_15047C00(angle) * dist;
            arg3[2] += offset;
        }
        if (arg0 != 0xFF && update != 0) {
            PLAYERS[arg0].inner->field_11B = arg1;
        }
        return 0;
    }
    return 1;
}
void func_15085410(GameB21B0Object *arg0, s32 arg1) {
    arg0->inner->field_11B = arg1;
}
u8 func_15085420(GameB21B0Object *arg0) {
    return arg0->inner->field_11B;
}
f32 func_1506AD30(void *, f32, u8);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1505D6F0(u8 *, s32);
void func_15005818(void *, void *, Vec3f *);
void func_15169040(s32, u8);

extern void *D_800D154C;
extern u8 D_800C3E78;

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

    func_15084D70(arg0->unk_127, arg1, D_800D18A8, position, &spawn.x, &yaw, &facing, &kind, &group, arg2, NULL);
    previous = D_800D154C;
    previousIndex = D_800C3E78;
    D_800D154C = arg0;
    D_800C3E78 = arg0 - PLAYERS;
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
    // RULE-EXCEPTION: compiler-deleted store, the reference stores +0x40 once (swc1 at 0x15085588) and afterwards keeps y in $f0 and 0.0 in $f2 (lwc1 at 0x15085600, mtc1 at 0x150855FC); the single-expression form (f32)(s16)(arg0->unk_7A + 0x4000) * 0.0054931640625f swaps the two registers (probe 1270)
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
            func_1505D6F0((u8 *)arg0, arg0 - PLAYERS);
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

/* The seven model groups in this unit's .rodata; D_8009D954 holds their sizes. */
extern u8 D_8009D920[], D_8009D938[], D_8009D940[], D_8009D944[], D_8009D948[], D_8009D94C[], D_8009D950[];

/*
 * This unit's .data from 0x80087240 (partial): the group table func_15084D00
 * scans, 0x80087240-0x8008725C plus end-of-object padding to 0x80087260.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 *D_80087240[] = {
    D_8009D920, D_8009D938, D_8009D940, D_8009D944, D_8009D948, D_8009D94C, D_8009D950,
};
