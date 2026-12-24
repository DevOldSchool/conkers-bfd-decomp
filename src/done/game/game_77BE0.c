#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_77BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* Per-ground-material table of func_1504BA38, three values for each of 20 materials: root offset, speed factor in tenths and speed in percent. Then the strafe angle of each direction-button combination, 0xFFFF for none, read by game_79F10, and six sound ids that game_80B80 picks from.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s8 D_80099140[60] = {
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    45, -5, 50,
    0, 0, 0,
    0, 0, 0,
    -6, 0, 90,
    -6, 0, 90,
    44, -6, 40,
    0, 0, 0,
    -100, 0, 0,
    44, -4, 80,
    0, 0, 0,
    0, 0, 0,
    44, -4, 80,
    -100, 0, 30,
};
const u16 D_8009917C[16] = {
    0x0000, 0xC000, 0x4000, 0xFFFF, 0x8000, 0xA000, 0x6000, 0x8000,
    0x0000, 0xE000, 0x2000, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};
const u16 D_8009919C[6] = { 689, 693, 694, 695, 701, 702 };

typedef struct Game77BE0AttachmentActor {
    u8 pad0[0x14];
    f32 position[3];
    u8 pad20[0x70];
    s16 height;
    u16 attachment;
} Game77BE0AttachmentActor;

typedef struct Game77BE0Inner {
    u8 unk_0[0x1C];
    f32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    u8 unk_23[0x33];
    u8 unk_56;
    u8 unk_57;
    u8 unk_58[0x10];
    s16 unk_68;
    u8 unk_6A[0x2B];
    u8 unk_95;
    u8 unk_96[0x8A];
    u8 unk_120;
    u8 unk_121[0x74];
    s8 unk_195;
    u8 unk_196[2];
    u8 unk_198;
} Game77BE0Inner;

void func_100226F0(void *, s32);
s32 func_1504C8BC(void *);
void func_1504AF10(Game77BE0AttachmentActor *, s32, s32);
void func_15060F28(u8 *, s32);
void func_15061B4C(void);
void func_1507D4F8(s32);
void func_1507E73C(struct127 *);
void func_15080C64(void);
void func_1508295C(s32, s32, s32);
void func_15085710(s16, s16, s32);
void func_150A11C4(void *);
void func_150A278C(void *);

void func_1504A730(void) {
    s32 i;
    struct127 *p;
    s32 result;
    OSContPad sp5C;
    f32 limit;

    D_800BE9EC = 0;
    D_800D1548++;
    D_800CC250 += D_800BE9A0;
    D_800C3E78 = 0;
    D_800CC2BC = 0;
    func_1508295C(D_800BE9F0, 0, 0);
    D_800CC2B8 ^= 1;
    for (i = 0; i < 25; i++) {
        p = &D_800CC2D0[i];
        if (p->interaction_state == 0) {
            continue;
        }
        p->platformIndexPlusOne = 0;
        p->moved = 0;
        p->unkF4 &= 0xFFEE5FFF;
        D_800C3E78 = i;
        if (p->y_position <= p->removeBelowY) {
            if (p->playerIndex == 0xFF) {
                func_15060F28((u8 *)p, 0);
                continue;
            }
            if (D_800BE616 == 0) {
                func_1507D4F8(i);
                continue;
            }
        }
        if (p->visibleFlags == 0) {
            continue;
        }
        D_800D154C = p;
        p->unk12 += 1;
        D_800D35DC = i + 1;
        D_800CC2BA = 0;
        result = 0;
        if (D_800BE616 != 0) {
            result = func_1504C8BC(p);
            if (result == 0) {
                continue;
            }
        }
        limit = 2.0f;
        if (i < D_8008FD8C) {
            ((Game77BE0Inner *)p->extension)->unk_195 -= D_800BE9E4;
            if (((Game77BE0Inner *)p->extension)->unk_195 < 0) {
                ((Game77BE0Inner *)p->extension)->unk_195 = 0;
            }
            p->extension->unk57 = 0;
            if (i < 4) {
                D_800CC284 = D_800BE728[i];
            } else {
                func_100226F0(&sp5C, sizeof(OSContPad));
                D_800CC284 = &sp5C;
            }
        }
        if (p->camera != NULL) {
            if (p->camera->controlYaw == 999.0f) {
                D_800CC280 = p->camera->yaw * 182.04445f;
            } else {
                D_800CC280 = p->camera->controlYaw * 182.04445f;
            }
        } else {
            D_800CC280 = 0;
        }
        if (p->playerIndex != 0xFF) {
            func_150A11C4(p);
        } else if (p->unkF8 & 0x400000) {
            func_150A278C(p);
        }
        p->old_x_position = p->x_position;
        p->old_y_position = p->y_position;
        p->old_z_position = p->z_position;
        D_800CC27C = (p->groundMaterial >> 28) & 7;
        {
            f32 speed = D_800BE9A4;

            if (D_800BE616 != 0 && (D_8008FDBC & 0x100)) {
                limit = 5.0f;
            }
            if (limit < speed) {
                speed = limit;
            }
            D_800D1550 = p->timeScale * speed;
            D_800CC264 = D_800D1550 * 100.0f;
        }
        if (D_800CC27C >= 6) {
            D_800CC27C = 0;
        }
        if (D_800B0DF0->actorPreUpdateCallback != 0) {
            D_80086004[D_800B0DF0->actorPreUpdateCallback](p);
        }
        if (!(p->unk25C & 0x200)) {
            if (D_80086014[p->interaction_state] != NULL) {
                D_80086014[p->interaction_state](p);
            }
        }
        if (p->interaction_state != 0) {
            func_1507E73C(p);
            func_1504AF10((Game77BE0AttachmentActor *)p, 0, 0);
            if (i < D_8008FD8C && D_800D18A8 == 0) {
                func_15085710(p->playerIndex, 5, p->health);
            }
        }
        p->hasUpdated = 1;
        if (result == 2) {
            D_800BE9E4 = (u16)D_800CC2BA;
            D_800BE9A4 = D_800BE9E4 * 0.5f;
            if (D_800BE9A4 != 0.0f) {
                D_800BE9A8 = 1.0f / D_800BE9A4;
            } else {
                D_800BE9A8 = 0.0f;
            }
        }
        if (p->old_x_position != p->x_position || p->old_y_position != p->y_position ||
            p->old_z_position != p->z_position) {
            p->moved = 1;
        }
        if (D_800B0DF0->actorPostUpdateCallback != 0) {
            D_8008600C[D_800B0DF0->actorPostUpdateCallback](p);
        }
    }
    {
        s32 j;

        for (j = 0; j < D_8008FD8C; j++) {
            p = &D_800CC2D0[j];
            if (p->interaction_state == 0) {
                continue;
            }
            if (p->extension == NULL) {
                continue;
            }
            if (p->unk137 != 0) {
                if (D_800CBDA0[j] != 0) {
                    D_800DBEF4[D_800CBDA0[j] - 1].flags |= 0x84;
                    D_800DBF94[D_800CBDA0[j] - 1] |= 1 << j;
                }
                ((Game77BE0Inner *)p->extension)->unk_56 = 5;
            } else if (((Game77BE0Inner *)p->extension)->unk_56 != 0) {
                ((Game77BE0Inner *)p->extension)->unk_56--;
            }
        }
    }
    func_15061B4C();
    func_15080C64();
    D_800D154C = D_800CC2D0;
    D_800C3E78 = 0;
    D_800D35DC = 0;
}
void func_100226F0(void *, s32);
void func_150ED578(void *);

void func_1504ADD0(void) {
    s32 i;
    u8 *p;
    OSContPad sp48;

    if (D_800C35EA[0] != 1) {
        for (i = 0; i < 25; i++) {
            p = (u8 *)&D_800CC2D0[i];
            if (*(s32 *)p == 0) {
                continue;
            }
            D_800C3E78 = i;
            D_800D154C = (struct127 *)p;
            if (i < D_8008FD8C) {
                if (i < 4) {
                    D_800CC284 = D_800BE728[i];
                } else {
                    func_100226F0(&sp48, sizeof(OSContPad));
                    D_800CC284 = &sp48;
                }
            }
            switch (p[4]) {
            case 0x28:
            case 0x77:
                func_150ED578(p);
                break;
            }
        }
    }
}
s32 func_1504AEF4(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        return 0;
    }
    return 0;
}

void func_1504AF10(Game77BE0AttachmentActor *arg0, s32 arg1, s32 arg2) {
    s32 selected;
    s32 index;
    s32 type;

    if (arg0->attachment && ((arg1 != 0) || ((arg0->attachment >> 15) == 0))) {
        selected = arg0->attachment & 0x7FFF;
        type = (arg0->attachment >> 12) & 7;
        if (type == 0) {
            type = func_1504AEF4(selected, (s32)&index);
            if (type != 0) {
                arg0->attachment = (type << 12) | index;
            }
        }
        index = arg0->attachment & 0xFFF;
        if (type == 3) {
            if (arg2 != 0) {
                D_800DBEF4[index].transformSource = 0;
                arg0->attachment = 0;
                return;
            }
            D_800DBEF4[index].transformSource =
                ((struct127 *)arg0 - D_800CC2D0) + 0x64;
            if (arg1 != 0) {
                D_800DBEF4[index].transformSource = 0;
                return;
            }
            D_800DBEF4[index].flags &= 0xFF9F;
            D_800DBEF4[index].flags |= 0x20;
            D_800DBEF4[index].x = (s32)arg0->position[0];
            D_800DBEF4[index].y = (s32)(arg0->position[1] + arg0->height);
            D_800DBEF4[index].z = (s32)arg0->position[2];
        }
    }
}
void func_15052408(void *);
void func_15059444(s32);
void func_15060A30(s32, void *);
void func_1507CD64(void *, s32);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)


f32 func_1504B0FC(struct127 *arg0, f32 arg1) {
    s8 boost;
    // RULE-EXCEPTION: uninitialised read, target is stored only in the in_water == 1 branch (0x1504B2B4-0x1504B2D4 swc1 0x70($sp)) but 0x1504B80C lwc1 $ft5,0x70($sp) reads it on the other path too; target = 0.0f scores 6147
    f32 target;
    f32 depth;
    f32 result;
    s8 stick;
    f32 step;
    f32 excess;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 x;
    f32 pitch;

    result = 0.0f;
    ((Game77BE0Inner *)arg0->extension)->unk_68 = 0;
    arg0->unk_110 = 0;
    if (arg0->stunned == 0 && arg0->health != 0 && arg0->extension->unk198 == 0) {
        stick = D_800CC284->stick_x;
        boost = D_800CC284->stick_y;
    } else {
        stick = 0;
        boost = 0;
    }
    if (((Game77BE0Inner *)arg0->extension)->unk_22 > 100) {
        boost = 80;
    }
    depth = (arg0->y_position - ((arg0->waterY - 60.0f) - 170.0f)) * 2.0f;
    if ((((Game77BE0Inner *)arg0->extension)->unk_20 & 1) || ((Game77BE0Inner *)arg0->extension)->unk_21 != 0) {
        arg0->unkB2 = 0;
        if (depth < 400.0f) {
            step = 8.0f * D_800D1550;
            if (boost > 10) {
                boost = 10;
            }
            if (depth + step > 400.0f) {
                step = 400.0f - depth;
            }
            arg0->y_position += step;
        }
    }
    // RULE-EXCEPTION: constant spelling, 1U keeps the constant in $v1 across the in_water tests (0x1504B22C li $v1,1); plain 1 scores 2735
    if (arg0->in_water == 1U) {
        arg0->fallStartY = arg0->y_position;
        if (arg0->waterY == -10000.0f) {
            func_15052408(arg0);
            return 0.0f;
        }
        if (boost != 0 || ((arg0->waterY - 60.0f) - 175.0f) < arg0->y_position) {
            target = boost * 2.25f;
        } else {
            target = arg0->pitch;
        }
        if (((Game77BE0Inner *)arg0->extension)->unk_21 != 0) {
            target = 0.0f;
        }
        func_15059444((s32)arg0);
        if ((arg0->stunned != 0 && (arg0->health != 0 || arg0->y_velocity >= 60.0f)) ||
            arg0->animationId.uh == 0x262) {
            return 0.0f;
        }
        if (depth > 0.0f && arg0->animationId.uh != 0x22) {
            if (depth > 300.0f) {
                depth = 300.0f;
            }
            arg0->y_position += depth * arg1 * 0.002997f;
        }
    } else if ((arg0->gravity < 0.0f && arg0->y_velocity > 0.0f) ||
               (arg0->gravity > 0.0f && arg0->y_velocity < 0.0f)) {
        arg0->gravity = 0.0f;
        arg0->y_velocity = 0.0f;
    }
    if (arg0->in_water != 1U || arg0->heightAboveGround >= 10.0f ||
        arg0->y_position < (arg0->waterY - 60.0f) + 20.0f) {
        if (arg0->in_water == 1U) {
            if ((((arg0->waterY - 50.0f) < arg0->unk1A6) || (((Game77BE0Inner *)arg0->extension)->unk_20 & 1)) &&
                arg0->health != 0) {
                if (arg0->unkB2 > 30) {
                    if (arg0->unkB2 > 1500) {
                        func_15060A30(0x1A7, arg0);
                    } else if (arg0->unkB2 > 720) {
                        func_15060A30(0x168, arg0);
                    }
                }
                arg0->unkB2 = 0;
            } else {
                arg0->unkB2 += D_800BE9E4;
                if (arg0->unkB2 > 1560 || (arg0->health == 0 && arg0->extension->deathStage == 0)) {
                    arg0->unkB2 -= 60;
                    if (arg0->health >= 2) {
                        if (arg0->health == 4) {
                            func_15060A30(0x499, arg0);
                        }
                        arg0->health--;
                    } else {
                        arg0->health = 0;
                        if (arg0->stunned != 0) {
                            arg0->gravity = 0.0f;
                            func_1507CD64(arg0, 4);
                        } else {
                            func_1507CD64(arg0, 3);
                        }
                    }
                } else if (arg0->unkB2 > 1440 && arg0->unkB2 < 1500) {
                    arg0->unkB2 += 120;
                    if (arg0->health < 4) {
                        func_15060A30(0x499, arg0);
                    }
                }
            }
            if ((arg0->y_velocity != 0.0f || arg0->gravity != 0.0f) && arg0->gravity < 0.0f &&
                arg0->y_velocity > 0.0f) {
                arg0->gravity = 0.0f;
                arg0->y_velocity = 0.0f;
            }
            if (((arg0->waterY - 60.0f) - 175.0f) < arg0->y_position && arg0->animationId.uh != 0x28) {
                if (((Game77BE0Inner *)arg0->extension)->unk_1C < 2.5f) {
                    ((Game77BE0Inner *)arg0->extension)->unk_1C += 0.05f;
                }
            } else {
                ((Game77BE0Inner *)arg0->extension)->unk_1C = 0.0f;
            }
            arg0->y_position += ((Game77BE0Inner *)arg0->extension)->unk_1C * D_800D1550;
            excess = arg0->y_position - ((arg0->waterY - 60.0f) + 14.0f);
            if (excess > 0.0f) {
                excess *= 0.65f;
                arg0->y_position -= excess;
                ((Game77BE0Inner *)arg0->extension)->unk_1C = 0.0f;
            }
            if (((arg0->waterY - 60.0f) - 75.0f) < arg0->y_position) {
                target -= 30.0f;
            }
        }
        if (arg0->animationId.uh == 0x22 && target < -20.0f) {
            target = -20.0f;
        }
        if (arg0->heightAboveGround < 40.0f) {
            func_1510F820(arg0->groundTriangle, (u8 *)&arg0->unk18C, &normalX, &normalZ, &length, &x, &pitch);
            // RULE-EXCEPTION: dead store, the reference stores the result to x's home (0x1504B7F0 swc1 $fv0,0x4C($sp))
            x = func_1505210C(arg0, x, pitch, &pitch, 180.0f);
            if (pitch < arg0->pitch) {
                arg0->pitch += (pitch - arg0->pitch) * 0.2f;
            }
        }
        arg0->unk_BC = target - arg0->pitch;
        if (fabsf(arg0->unk_BC) < 2.7f * D_800D1550) {
            arg0->pitch = target;
        } else {
            if (arg0->unk_BC > 2.7f) {
                arg0->unk_BC = 2.7f;
            }
            if (arg0->unk_BC < -2.7f) {
                arg0->unk_BC = -2.7f;
            }
            arg0->pitch += arg0->unk_BC * D_800D1550;
        }
        if (arg0->pitch < -90.0f) {
            arg0->pitch = -90.0f;
        }
        if (arg0->pitch > 90.0f) {
            arg0->pitch = 90.0f;
        }
        if (((Game77BE0Inner *)arg0->extension)->unk_21 == 0) {
            if ((stick + 8) / 18 != 0) {
                arg0->moveAngle -= ((stick + 8) / 18 * D_800CC264 << 8) / 100;
                arg0->unk7E = 23;
            }
            result = arg0->target_speed;
        }
        // RULE-EXCEPTION: value-neutral (s8) cast, it gives this 1 its own register (0x1504B910 li $t8,1; 0x1504B974 sb $t8,0x80($s0)) and leaves $v1 to the 1U of the in_water tests; without it those tests load 1 into $at (38 instruction diff lines)
        *(s8 *)&arg0->unk80 = 1;
    } else {
        func_15052408(arg0);
        if (arg0->xz_velocity > 16.0f) {
            arg0->xz_velocity = 16.0f;
        }
        result = arg0->xz_velocity;
    }
    if (((Game77BE0Inner *)arg0->extension)->unk_95 != 0) {
        arg0->y_position = arg0->old_y_position;
        if ((arg0->waterY != -10000.0f && arg0->y_position < arg0->waterY - 60.0f) == 0) {
            arg0->in_water = 0;
        }
    }
    return result;
}

void func_1504BA38(struct127 *arg0) {
    u8 i;
    s8 *entry;

    if (arg0->heightAboveGround > 10.0f) {
        arg0->targetRootOffsetY = 0;
        return;
    }
    i = arg0->groundMaterial & 0x1F;
    entry = &D_80099140[i * 3];
    if (entry[2] != 0 && arg0->speedPercent == 0) {
        arg0->speedPercent = entry[2];
    }
    if (entry[1] == 0) {
        arg0->targetRootOffsetY = entry[0];
        return;
    }
    arg0->targetRootOffsetY = (entry[0] - arg0->xz_velocity) * (entry[1] * 0.1f);
}
void func_1506EBC0(void);
void func_1507490C(void);

void func_1504BAF0(struct127 *arg0) {
    s16 temp_v0;
    u8 temp_v0_2;
    u8 *temp_v1;

    temp_v0 = (s16)(arg0->carriedActor - 0x64);
    if (temp_v0 >= 0) {
        temp_v1 = (u8 *)&D_800CC2D0[temp_v0];
        if ((*(u8 *)(temp_v1 + 0x13D) >= 0x64) &&
            ((temp_v0_2 = *(u8 *)(temp_v1 + 4), temp_v0_2 == 0xA8) || (temp_v0_2 == 0xA9))) {
            D_800D1580 = 3;
            func_1507490C();
        }
    }
    func_1506EBC0();
}
extern void func_1504BAF0(struct127 *arg0);
extern void func_1505E650(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void func_1504BB88(struct127 *arg0) {
    s32 var_v0;

    var_v0 = arg0->unk25C;
    if (var_v0 & 0x10) {
        arg0->unk83 = 0xFF;
        arg0->disable_run = 0xFF;
        if (arg0->interaction_state == 1) {
            func_1505E650((u8 *)arg0, 0xD6, 1.15f, 3.0f, 0.0f, 0.0f, 0);
        }
        var_v0 = (arg0->unk25C &= ~0x10);
    }
    if (var_v0 & 2) {
        if (arg0->carriedActor != 0) {
            func_1504BAF0(arg0);
            var_v0 = arg0->unk25C;
        }
        arg0->unk25C = var_v0 & ~2;
    }
}
typedef struct {
    u8 pad0[8];
    s16 unk_8;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C[2];
    u16 unk_E;
    s16 unk_10;
    u8 unk_12[2];
    u16 unk_14;
    u8 unk_16;
    u8 unk_17[0x25];
    u8 unk_3C;
    u8 unk_3D[7];
    s8 field44;
    u8 pad45[5];
    s8 field4A;
    s8 field4B;
    u8 pad4C[6];
    u8 field52;
    u8 pad53;
    s8 field54;
    s8 field55;
    u8 pad56[0x34];
    s16 field_8A;
    u16 field_8C;
    s8 field_8E;
    s8 field_8F;
    u8 pad90[0x10E];
    u16 field19E;
    u16 field1A0;
} Game77BE0TimerState;

typedef struct Game77BE0State {
    u8 pad0[0x54];
    f32 unk_54;
    u8 unk_58[0x2C];
    u16 unk_84;
    u8 unk_86[3];
    u8 field89;
    u8 field8A;
    u8 pad8B[0x1F];
    u8 unk_AA;
    u8 unk_AB[3];
    u8 fieldAE;
    u8 padAF[0x58];
    u8 field107;
    u8 pad108[0x1D];
    u8 field125;
    u8 pad126[0xAA];
    s8 field1D0;
    u8 pad1D1[0x57];
    u8 field228;
    u8 pad229[0x4D];
    u8 unk_276;
    u8 unk_277[0xB];
    s16 unk_282;
    u8 unk_284[0x98];
    Game77BE0TimerState *field_31C;
} Game77BE0State;

void func_1504BC38(Game77BE0State *arg0) {

    if (arg0->field89 != 0 && arg0->field89 < 250) {
        if (D_800BE9A0 >= arg0->field89) arg0->field89 = 0;
        else arg0->field89 = arg0->field89 - D_800BE9A0;
    }
    if (arg0->field228 != 0) {
        s32 timer = arg0->field228;
        if (D_800BE9A0 >= arg0->field228) arg0->field228 = 0;
        else arg0->field228 = timer - D_800BE9A0;
    }
    if (arg0->fieldAE != 0) arg0->fieldAE = arg0->fieldAE - 1;
    if (arg0->field8A != 255) {
        if (D_800BE9A0 >= arg0->field8A) arg0->field8A = 0;
        else arg0->field8A = arg0->field8A - D_800BE9A0;
    }
    if (arg0->field125 != 255) {
        if (D_800BE9A0 >= arg0->field125) arg0->field125 = 0;
        else arg0->field125 = arg0->field125 - D_800BE9A0;
    }
    if (arg0->field_31C->field4A > 0) arg0->field_31C->field4A = arg0->field_31C->field4A - D_800BE9A0;
    if (arg0->field_31C->field4B > 0) arg0->field_31C->field4B = arg0->field_31C->field4B - D_800BE9A0;
    if (arg0->field_31C->field44 > 0) arg0->field_31C->field44 = arg0->field_31C->field44 - D_800BE9A0;
    if (arg0->field107 != 0) arg0->field107 = arg0->field107 - 1;
    if (arg0->field1D0 > 0) arg0->field1D0 = arg0->field1D0 - D_800BE9A0;
    if (arg0->field_31C->field54 > 0) arg0->field_31C->field54 = arg0->field_31C->field54 - D_800BE9A0;
    if (arg0->field_31C->field55 != 0) arg0->field_31C->field55 = arg0->field_31C->field55 - 1;
    arg0->field_31C->field52 >>= 1;
    if (arg0->field_31C->field19E != 0) {
        if (D_800BE9E4 < arg0->field_31C->field19E) arg0->field_31C->field19E = arg0->field_31C->field19E - D_800BE9E4;
        else arg0->field_31C->field19E = 0;
    }
    if (arg0->field_31C->field1A0 != 0) {
        if (D_800BE9E4 < arg0->field_31C->field1A0) {
            arg0->field_31C->field1A0 = arg0->field_31C->field1A0 - D_800BE9E4;
            return;
        }
        arg0->field_31C->field1A0 = 0;
    }
}

f32 func_150AD78C(f32);

void func_1504BE2C(Game77BE0State *arg0, u16 *arg1, f32 *arg2, s8 *arg3) {
    // RULE-EXCEPTION: constant-only local; see the compiler-deleted test on it below
    s32 swayHeading = FALSE;
    f32 sway;
    f32 phase;

    phase = arg0->field_31C->unk_B * 0.024543693f;
    D_800CC2B4 = 16.0f;
    if (arg0->field_31C->unk_16 != 0) {
        if (arg0->field_31C->unk_16 == 0) {
            func_1507EB2C((struct127 *)arg0);
            arg0->field_31C->unk_8 = 0;
        }
    }
    if (arg0->field_31C->unk_E == 0) {
        arg0->field_31C->unk_E = 0xA6;
    }
    arg0->field_31C->unk_3C = 5;
    if (*arg2 > 4.0f && arg0->unk_84 == 0xAA) {
        arg0->field_31C->unk_3C = 1;
        arg0->field_31C->unk_10 = *arg1;
    }
    sway = func_150AD78C(phase);
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test or heading
    // write here, so the flag, the block's wording and its position are a guess; without it arg1 is saved at entry and the
    // sw $a1, 0x2C($sp) at 0x1504BE98 and in the delay slot at 0x1504BF2C go. The second is never reloaded, so arg1 was
    // still live after this call, whose result the ROM discards. `./conker rules` flags this form (a switched-off
    // block behind a constant flag) only through this note.
    if (swayHeading) {
        *arg1 += sway;
    }
    arg0->field_31C->unk_B += 2;
    if (arg0->field_31C->unk_16 != 0) {
        arg0->unk_AA = 0x19;
    } else if (arg0->unk_84 == 0xA7) {
        arg0->unk_AA = 0x32;
    } else {
        arg0->unk_AA = 0x20;
    }
    arg0->unk_54 *= 0.5f;
    if (arg0->unk_84 == 0x2C || arg0->unk_84 == 0xE0) {
        *arg3 = D_800CC284->stick_y >> 1;
    } else {
        if (!(func_150ADA20() & 0x3F)) {
            arg0->field_31C->unk_14 = func_150ADA20() % 25000U - 0x30D4;
        }
        D_800CC2B2 = arg0->field_31C->unk_14;
        if (arg0->field_31C->unk_16 != 0) {
            D_800CC2B2 /= 3;
        }
    }
    if (D_800C35EA[0] == 0 && arg0->field_31C->unk_16 == 0) {
        arg0->unk_282 = 0x1E;
        arg0->unk_276 = 0;
    }
}

void func_1507F640(void);

s32 func_1504C078(void) {
    void *temp_v0;

    temp_v0 = (void *)D_800D154C->extension;
    if (*(u8 *)((u8 *)temp_v0 + 0x58) != 1) {
        *(s8 *)((u8 *)temp_v0 + 0x59) = 0;
        func_1507F640();
    }
    return 0x3E7;
}

s32 func_1504C0B8(void) {
    if ((D_800BE9F0 == 0x1B) || (D_800BE9F0 == 0x1E)) {
        return 0x18B;
    }
    return 0x1B;
}
void func_15064A14(void *);
s32 func_15064B94(u8 *, f32, f32, s32, f32);

void func_1504C0E8(u8 *arg0, s32 arg1, f32 arg2) {
    f32 blend;
    f32 start;
    f32 vel;
    s32 pressed;
    f32 speed;
    s32 anim;
    u8 *st;

    f32 diff;

    if ((s16)D_800CC2B2 == 0 && (st = *(u8 **)(arg0 + 0x31C), *(s16 *)(st + 0x12) >= -29) && *(s16 *)(st + 0x12) < 30) {
        *(s16 *)(st + 0x12) = 0;
    } else {
        st = *(u8 **)(arg0 + 0x31C);
        diff = (s16)D_800CC2B2 - *(s16 *)(st + 0x12);
        diff = (D_800D1550 / D_800CC2B4) * diff;
        *(s16 *)(st + 0x12) += (s16)(s32)diff;
    }
    st = *(u8 **)(arg0 + 0x31C);
    if (*(st + 0x6B) != 0) {
        return;
    }
    anim = 999;
    if (arg0[0x65] != 0 && arg0[0x104] == 0) {
        func_15064A14(arg0);
        return;
    }
    if (arg0[0x81] == 0 && arg0[0x104] == 0 && arg0[0xAD] == 0) {
        if (arg0[0x83] == 0 && *(st + 0x11A) != 3) {
            arg0[0x80] = 1;
            arg0[0x100] &= 0xF3;
            D_800CC2BC |= 0x80;
            speed = 1.0f;
            start = 0.0f;
            blend = 4.0f;
            vel = *(f32 *)(arg0 + 0x3C) * 0.4f + arg2 * 0.6f;
            st = *(u8 **)(arg0 + 0x31C);
            if (*(s16 *)(st + 0x46) > 0 || *(st + 0x4E) != 0 || arg0[0x13C] >= 100 || arg1 != 0 ||
                (*(u16 *)(st + 0x32) & 3) || *(st + 0x78) != 0 || *(st + 0x1A) != 0 ||
                *(s16 *)(st + 8) > 0 || *(st + 0x17) != 0) {
                if (func_15064B94(arg0, vel, vel, arg1, arg2) != 0) {
                    return;
                }
                st = *(u8 **)(arg0 + 0x31C);
            }
            pressed = D_800CC284->button & 0x2000;
            if (pressed == 0 || D_800CC2B1 != 0 || *(st + 0x78) != 0 || (*(st + 0x4E) & 0xF) == 1) {
                if (*(f32 *)(arg0 + 0x3C) > 4.0f) {
                    *(st + 0x37) = 0;
                    st = *(u8 **)(arg0 + 0x31C);
                }
                pressed = *(st + 0x4E);
                if ((*(st + 0x4E) == 1 || pressed == 0x81) && vel > 1.0f) {
                    arg2 = 10.0f;
                    anim = 0x302;
                    speed = *(f32 *)(arg0 + 0x3C) / 7.0f + 0.2f;
                    if (*(f32 *)(arg0 + 0x3C) > 23.0f) {
                        anim = 0x303;
                        speed = *(f32 *)(arg0 + 0x3C) / 23.0f + 0.3f;
                    }
                } else if (*(s8 *)(st + 0x4A) > 0 && vel >= 5.0f) {
                    anim = 0x2B;
                    speed = vel / 12.0f;
                } else if (*(s8 *)(st + 0x4B) > 0 && vel >= 5.0f) {
                    anim = 0xDF;
                    speed = vel / 12.0f;
                } else if (*(f32 *)(arg0 + 0x118) != -10000.0f && *(f32 *)(arg0 + 0x18) < *(f32 *)(arg0 + 0x118) &&
                           *(f32 *)(arg0 + 0x3C) >= 1.0f && *(st + 0x4E) == 0) {
                    speed = vel / 18.0f + 0.2f;
                    anim = 0x8B;
                    arg0[0xAA] = 0x4B;
                } else if (vel > 14.0f) {
                    anim = (D_800BE9F0 != 4) ? 2 : 0x1B2;
                    speed = vel / 23.0f + 0.8f;
                } else if (vel > 6.0f || (arg2 < 1.0f && *(f32 *)(arg0 + 0x3C) > 1.0f)) {
                    anim = 1;
                    speed = vel * 0.125f + 0.3f;
                } else if (vel > 1.0f) {
                    blend = 15.0f;
                    anim = (arg0[4] == 0x80) ? 1 : 0;
                    speed = vel * 0.125f + 0.1f;
                } else {
                    anim = func_1504C078();
                }
                if (*(f32 *)(arg0 + 0x28) > 60.0f && *(*(u8 **)(arg0 + 0x31C) + 0x4E) == 0) {
                    speed = 0.5f;
                    anim = 0x38;
                    arg0[0x100] |= 0x10;
                }
                if (*(f32 *)(arg0 + 0x3C) > 18.0f && *(*(u8 **)(arg0 + 0x31C) + 0x11A) != 1 && *(*(u8 **)(arg0 + 0x31C) + 0x11A) != 3 && arg2 == 0.0f &&
                    *(f32 *)(arg0 + 0x28) == 0.0f && D_800CC27C == 0) {
                    speed = 0.5f;
                    anim = 0x21;
                    blend = 3.0f;
                    arg0[0x89] = 8;
                    arg0[0x83] = 0x11;
                }
            } else if (pressed != 0) {
                if (*(f32 *)(arg0 + 0x3C) < 3.0f) {
                    *(st + 0x37) = 1;
                }
                if (*(f32 *)(arg0 + 0x44) > 2.6f && *((st = *(u8 **)(arg0 + 0x31C)) + 0x37) != 0) {
                    *(s32 *)(st + 4) = 1;
                    arg0[0xAA] = 0x28;
                    blend = 5.0f;
                    speed = *(f32 *)(arg0 + 0x44) / 15.0f + 0.5f;
                    anim = func_1504C0B8();
                } else {
                    blend = 6.0f;
                    speed = 1.5f;
                    anim = 0x16;
                }
            }
        }
        if (anim != 999) {
            func_1505E650(arg0, anim & 0xFFFF, speed, blend, start, 0.0f, 0);
        }
    } else if (*(u16 *)(arg0 + 0x84) == 0x21 && D_800CC2B1 == 0 && *(f32 *)(arg0 + 0x44) == 0.0f &&
               (D_800CC284->button & 0x2000)) {
        func_1505E650(arg0, 0x16, 1.5f, 6.0f, 0.0f, 0.0f, 0);
    }
}

void func_1504C854(Game77BE0State *arg0) {
    s8 temp_v1;
    s8 temp_v1_2;
    Game77BE0TimerState *temp_v0;
    Game77BE0TimerState *temp_v0_2;

    D_800CC288 = arg0->field_31C->field_8C;
    temp_v0 = arg0->field_31C;
    temp_v1 = temp_v0->field_8E;
    if (temp_v1 > 0) {
        temp_v0->field_8E = temp_v1 - D_800BE9A0;
    } else {
        temp_v0->field_8A = 0;
    }
    temp_v0_2 = arg0->field_31C;
    temp_v1_2 = temp_v0_2->field_8F;
    if (temp_v1_2 > 0) {
        temp_v0_2->field_8F = temp_v1_2 - D_800BE9A0;
        return;
    }
    temp_v0_2->field_8C = 0;
}

s32 func_1504C8BC(void *arg0) {
    void *temp_v1;

    temp_v1 = ((Game77BE0State *)arg0)->field_31C;
    if (temp_v1 == 0) {
        return 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) != 0 || D_800BE9F0 == 0x33 || *(s32 *)arg0 == 0x25) {
        *((u8 *)temp_v1 + 0x1A8) = 0;
        return 1;
    }
    if (D_800CC2B8 == (*((u8 *)arg0 + 0x127) & 1)) {
        if (*((u8 *)temp_v1 + 0x1A8) != 0) {
            D_800CC2BA = (s16)D_800BE9E4;
            D_800BE9E4 += (u32)*((u8 *)((Game77BE0State *)arg0)->field_31C + 0x1A8);
            D_800BE9A4 = (f32)D_800BE9E4 * 0.5f;
            if (D_800BE9A4 != 0.0f) {
                D_800BE9A8 = 1.0f / D_800BE9A4;
            } else {
                D_800BE9A8 = 0.0f;
            }
            *((u8 *)((Game77BE0State *)arg0)->field_31C + 0x1A8) = 0;
            return 2;
        }
        return 1;
    }
    *((u8 *)temp_v1 + 0x1A8) += (u32)D_800BE9E4;
    return 0;
}
void func_1504C9E4(struct127 *arg0, s8 arg1, u8 arg2) {
    s32 diff;
    s32 old;
    s32 step;

    diff = ((arg0->aimPitch - arg1) & 0xFF);
    if (diff != 0) {
        step = 3;
        if (arg2 == 0x10) {
            step = 6;
        }
        old = diff;
        if (diff >= 0x80) {
            arg0->aimPitch += step;
        } else {
            arg0->aimPitch -= step;
        }
        diff = (arg0->aimPitch - arg1) & 0xFF;
        if ((old ^ diff) & 0x80) {
            arg0->aimPitch = arg1;
        }
    }
}

/*
 * This unit's .data section, 0x80086000-0x800860C0 (maintainer ruling 2026-12-12, one end fixed: only its
 * start is fixed by a reference; the end is game_83300's first read at 0x800860C0). func_1504A730 calls the level's
 * callbacks before and after each actor's update, and between them the callback of the actor's interaction
 * state; game_43760 clears the first word, and game_49D30 calls entries 4 and 27 of the state table.
 * The state table has 43 entries: func_15053430 of game_808E0 stores state 0x2A, so entry 42 is used, and the
 * table ends exactly at game_83300's data. States 0x2C to 0x2E, which game_71820 and game_A9820 test, would
 * index past it, so they cannot reach this dispatch.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef void (*Game77BE0StateCallback)(struct127 *);
struct GameFE850State;

void func_1504CB98(struct127 *);
void func_15052458(s32);
void func_15052464(u8 *);
void func_150528C8(struct127 *);
void func_15052EF0(struct127 *);
void func_150536E8(struct127 *);
void func_1505371C(struct127 *);
void func_15053894(u8 *);
void func_150538CC(struct127 *);
void func_150548D8(s32);
void func_150548E4(struct127 *);
void func_15054A0C(struct127 *);
void func_15054A94(struct127 *);
void func_1505528C(struct127 *);
void func_15055B64(struct127 *);
void func_15055BF8(struct127 *);
void func_15055D48(struct127 *);
void func_150B10F0(struct127 *);
void func_150B12FC(struct127 *);
void func_150B1484(u8 *);
void func_150B17DC(u8 *);
void func_150B19E0(struct127 *);
void func_150BDB70(struct127 *);
void func_150C3230(struct127 *);
void func_150C3574(u8 *);
void func_150C3994(u8 *);
void func_150CE740(struct127 *);
void func_150D13A0(struct GameFE850State *);
void func_150D1410(s32);
void func_150D146C(s32);
void func_150D7928(struct127 *);
void func_150E0BE0(struct127 *);
void func_150ED748(struct127 *);
void func_150EEC84(struct127 *);
void func_150EEDA8(struct127 *);
void func_150F34F4(struct127 *);

s32 D_80086000 = 0;
void (*D_80086004[2])(void *) = { NULL, (void (*)(void *))func_150D1410 };
void (*D_8008600C[2])(void *) = { NULL, (void (*)(void *))func_150D146C };
Game77BE0StateCallback D_80086014[43] = {
    NULL, func_1504CB98, func_15052590, (Game77BE0StateCallback)func_15053894,
    func_150538CC, (Game77BE0StateCallback)func_150548D8, (Game77BE0StateCallback)func_15052458, func_150B12FC,
    func_1505371C, (Game77BE0StateCallback)func_150B1484, func_150B19E0, (Game77BE0StateCallback)func_150B17DC,
    func_150528C8, func_150536E8, NULL, func_15052EF0,
    func_150B10F0, func_15052590, func_150548E4, (Game77BE0StateCallback)func_150C3994,
    (Game77BE0StateCallback)func_150C3994, func_150F34F4, NULL, NULL,
    (Game77BE0StateCallback)func_150C3574, (Game77BE0StateCallback)func_15052464, func_150E0BE0, func_15054A0C,
    func_15054A94, NULL, func_150ED748, func_150CE740,
    func_150D7928, func_1505528C, NULL, func_150EEDA8,
    func_150BDB70, func_150EEC84, func_150C3230, func_15055B64,
    (Game77BE0StateCallback)func_150D13A0, func_15055D48, func_15055BF8,
};
