#include "types.h"
#include "game_path.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_83300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

typedef struct Game83300Inner {
    u8 pad0[0x28];
    s32 field_28;
    u8 pad2C[4];
    s32 field_30;
    s32 field_34;
    u8 pad38[9];
    u8 field_41;
    u8 pad42[0x1CF];
    u8 field_211;
} Game83300Inner;

typedef struct Game83300Actor {
    s32 kind;
    u8 modelIndex; /* +0x04: bank-01 model index; not an actor-instance ID. */
    u8 pad5[0xF];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 vertical;
    u8 pad2C[0xE];
    u8 unk_3A;
    u8 unk_3B;
    f32 speed;
    f32 yaw;
    f32 unk_44;
    u8 pad48[0x4];
    f32 unk_4C;
    u8 pad50[0x15];
    u8 unk_65;
    u8 pad66[0x10];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 unk_7C[3];
    u8 unk_7F;
    u8 unk_80;
    u8 unk_81;
    u8 unk_82;
    u8 unk_83;
    u16 field_84;
    u8 pad86[3];
    u8 unk_89;
    u8 unk_8A;
    u8 pad8B[0x1D];
    u8 unk_A8;
    u8 unk_A9;
    s8 unk_AA;
    u8 padAB[0x2];
    u8 unk_AD;
    s8 unk_AE;
    u8 padAF[9];
    f32 unk_B8;
    u8 padBC[4];
    f32 unk_C0;
    u8 padC4[0xC];
    u8 unk_D0;
    u8 padD1;
    s16 unk_D2;
    s16 unk_D4;
    s16 unk_D6;
    s16 unk_D8;
    s16 unk_DA;
    u8 padDC[0x18];
    s32 unk_F4;
    s32 unk_F8;
    s32 unk_FC;
    u8 unk_100;
    u8 pad101[3];
    u8 unk_104;
    u8 unk_105;
    u8 unk_106;
    u8 unk_107;
    u8 unk_108;
    u8 unk_109;
    u8 unk_10A;
    u8 unk_10B;
    s16 unk_10C;
    u8 unk_10E;
    u8 unk_10F;
    u8 unk_110;
    u8 pad111[0x3];
    f32 unk_114;
    f32 unk_118;
    u8 unk_11C[8];
    u8 unk_124;
    u8 unk_125;
    u8 pad126;
    u8 unk_127;
    u8 pad128[0xF];
    u8 unk_137;
    u8 pad138[4];
    u8 unk_13C;
    u8 unk_13D;
    u8 pad13E[0xE];
    f32 scale;
    f32 unk_150;
    u8 pad154[0x10];
    f32 unk_164;
    f32 unk_168;
    u8 pad16C[0x14];
    f32 unk_180;
    s32 unk_184;
    u8 pad188[0x3C];
    s32 unk_1C4;
    u8 unk_1C8[2];
    u8 unk_1CA;
    u8 pad1CB;
    f32 unk_1CC;
    s8 pitch;
    u8 pad1D1[0x47];
    s32 unk_218;
    s16 unk_21C;
    u8 pad21E[5];
    u8 mode;
    u8 pad224[4];
    s8 unk_228;
    u8 pad229[3];
    u16 motion_flags;
    u8 pad22E[4];
    u8 unk_232;
    u8 pad233[6];
    u8 unk_239;
    u8 pad23A;
    u8 unk_23B;
    u8 pad23C[8];
    u16 animation;
    u8 rate_flags;
    u8 pad247[2];
    u8 rate_low;
    u8 pad24A[6];
    u8 strength;
    u8 pad251[0x3];
    u8 unk_254;
    u8 pad255[0x1F];
    u8 unk_274;
    u8 pad275[0x5B];
    Game83300Inner *field_2D0;
    u8 pad2D4[0x18];
    s32 unk_2EC;
    u8 unk_2F0[0x4];
    Vec3f *unk_2F4;
    u8 unk_2F8[0x4];
    u8 unk_2FC;
    u8 pad2FD[2];
    u8 unk_2FF;
    u8 pad300[0x18];
    struct108 *camera;
    struct Game83300ActorState *unk_31C;
    u8 pad320[0xC];
} Game83300Actor;

typedef struct Game83300ZonePillar {
    s16 x;
    s16 z;
    s16 y;
    s16 height;
    u16 radius;
} Game83300ZonePillar;

typedef struct Game83300ZoneSet {
    Game83300ZonePillar *pillars;
    u16 count;
    u16 id;
} Game83300ZoneSet;

extern Game83300ZoneSet *D_800D18B0;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15055E50(Game83300Actor *actor, s32 zone) {
    Game83300ZonePillar *pillars;
    s32 i;
    s32 count;
    s32 outside;
    s32 found;
    f32 bestX;
    f32 bestZ;
    f32 best;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 distSq;
    f32 scale;

    outside = TRUE;
    found = FALSE;
    if (actor->modelIndex == 0x3A) {
        if (actor->unk_14 > 1200.0f) {
            actor->unk_14 = 1200.0f;
        }
        if (actor->unk_14 < -1200.0f) {
            actor->unk_14 = -1200.0f;
        }
        if (actor->unk_1C > 1200.0f) {
            actor->unk_1C = 1200.0f;
        }
        if (actor->unk_1C < -1200.0f) {
            actor->unk_1C = -1200.0f;
        }
    }
    if (zone == 0 || D_800D18B0 == NULL || actor->unk_13D >= 100) {
        return;
    }
    best = 1000000000.0f;
    i = 0;
    while (zone != D_800D18B0[i].id) {
        if (D_800D18B0[i].pillars == NULL) {
            return;
        }
        i++;
    }
    pillars = D_800D18B0[i].pillars;
    count = D_800D18B0[i].count;
    for (i = 0; i < count; i++) {
        if (outside || (pillars[i].radius & 0x8000)) {
            if (pillars[i].y <= actor->unk_18 && actor->unk_18 <= pillars[i].y + pillars[i].height) {
                radius = pillars[i].radius & 0x7FFF;
                dx = actor->unk_14 - pillars[i].x;
                dz = actor->unk_1C - pillars[i].z;
                distSq = dx * dx + dz * dz + 0.1f;
                if (pillars[i].radius & 0x8000) {
                    if (distSq < radius * radius) {
                        scale = 1.0f / sqrtf(distSq);
                        actor->unk_14 = pillars[i].x + dx * scale * radius;
                        actor->unk_1C = pillars[i].z + dz * scale * radius;
                        actor->unk_F4 |= 0x2000;
                    }
                } else {
                    found = TRUE;
                    if (distSq < radius * radius) {
                        outside = FALSE;
                    } else if (sqrtf(distSq) - radius < best) {
                        scale = 1.0f / sqrtf(distSq);
                        best = sqrtf(distSq) - radius;
                        bestX = pillars[i].x + dx * scale * radius;
                        bestZ = pillars[i].z + dz * scale * radius;
                    }
                }
            }
        }
    }
    if (outside && found) {
        // RULE-EXCEPTION: uninitialised read, bestX/bestZ are stored only when a pillar is closer than best (0x150560F4 swc1 $ft0,0x40($sp), 0x150560FC swc1 $ft3,0x3C($sp)) but 0x15056114 lwc1 $ft0,0x40($sp) and 0x15056120 lwc1 $ft2,0x3C($sp) also run when found is set without one; initialising them to 0.0f scores 600
        actor->unk_14 = bestX;
        actor->unk_1C = bestZ;
        actor->unk_F4 |= 0x2000;
    }
}
extern f32 D_80099440;

void func_15056150(void *arg0) {
    u8 *point;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 maxDist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    if (*(s32 *)((u8 *)arg0 + 0x2E8) != 0) {
        point = ((u8 **)D_800D2104)[*(u8 *)((u8 *)arg0 + 0x13F)];
        cx = *(s16 *)(point + 8);
        cz = *(s16 *)(point + 0xC);
        cy = *(s16 *)(point + 0xA);
        maxDist = *(s32 *)((u8 *)arg0 + 0x2E8);
        maxDist *= 8.0f;
        dx = *(f32 *)((u8 *)arg0 + 0x14) - cx;
        dz = *(f32 *)((u8 *)arg0 + 0x1C) - cz;
        dy = *(f32 *)((u8 *)arg0 + 0x18) - cy;
        dist = sqrtf(dx * dx + dz * dz + dy * dy + D_80099440);
        dx *= 1.0f / dist;
        dz *= 1.0f / dist;
        dy *= 1.0f / dist;
        if (maxDist < dist) {
            *(f32 *)((u8 *)arg0 + 0x14) = dx * maxDist + cx;
            *(f32 *)((u8 *)arg0 + 0x1C) = dz * maxDist + cz;
            *(f32 *)((u8 *)arg0 + 0x18) = dy * maxDist + cy;
        }
    }
}
extern f32 D_80099444;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15056258(void *arg) {
    f32 *arg0 = arg;
    f32 cur;
    f32 delta;
    f32 scale;

    cur = arg0[0x118 / 4];
    delta = cur - arg0[0x11C / 4];
    arg0[0x11C / 4] = cur;
    scale = 2.0f * (arg0[0x18 / 4] - ((cur - 60.0f) - 170.0f));
    if (scale < 0.0f) {
        return;
    }
    if (fabsf(delta) > 30.0f) {
        return;
    }
    if (scale > 300.0f) {
        scale = 300.0f;
    }
    arg0[0x18 / 4] += scale * delta * D_80099444;
}
extern u8 D_800CC2D0[];

typedef struct Game83300Rider562FC {
    s32 kind;
    u8 model;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C[0x10];
    f32 speed;
    u8 unk_40[0x1C];
    s32 unk_5C;
    u8 unk_60[5];
    u8 linkSlot;
    u8 unk_66[0x14];
    u16 angle;
    u8 unk_7C[8];
    u16 anim;
    u8 unk_86[0x27];
    u8 unk_AD;
    u8 unk_AE[0x16];
    f32 unk_C4;
    u8 unk_C8[0x39];
    u8 flags;
    u8 unk_102[0xA];
    s16 unk_10C;
    u8 unk_10E;
    u8 unk_10F;
    u8 unk_110[0x15];
    u8 unk_125;
    u8 unk_126[0x17];
    u8 unk_13D;
    u8 unk_13E;
    u8 unk_13F[0x41];
    f32 unk_180;
    u8 unk_184[0x48];
    f32 unk_1CC;
    u8 unk_1D0[4];
    struct Game83300RiderMtx562FC *mtx;
    u8 unk_1D8[0x44];
    u16 timer;
    u8 unk_21E[0x10E];
} Game83300Rider562FC;

typedef struct Game83300RiderMtx562FC {
    u8 unk_0[0x1A];
    s16 transY;
    u8 unk_1C[0x24];
} Game83300RiderMtx562FC;

typedef struct Game83300RiderAnim562FC {
    u16 id;
    u8 rate;
    u8 unk_3;
} Game83300RiderAnim562FC;

typedef struct Game83300RiderRecord562FC {
    u8 unk_0[0xA];
    Game83300RiderAnim562FC variants[3];
    u8 unk_16[2];
} Game83300RiderRecord562FC;


extern u8 D_800BE9A0;
extern u8 D_800BE9B4;
extern u8 D_800C3E78;
extern f32 D_80099448;
extern f32 D_8009944C;
extern void *D_800D1588[];
struct Game83300State585F0;
u8 func_150599C8(struct Game83300State585F0 *, u8, u16);
u32 func_1505E7CC(s32, void *);
void func_150649A0(u32, u32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505E650(Game83300Actor *, u16, f32, f32, f32, f32, s32);

#define RIDER_OTHER ((Game83300Rider562FC *)D_800CC2D0)[index]

void func_150562FC(Game83300Rider562FC *self) {
    Game83300RiderRecord562FC **bank;
    Game83300RiderRecord562FC *records;
    Game83300RiderMtx562FC *mtx;
    u32 animIndex;
    f32 offset;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 targetY;
    u8 index;
    f32 lerp;
    s32 variant;
    s32 linked;
    s32 animId;
    f32 rate;
    f32 targetX;
    f32 targetZ;

    index = self->unk_13D - 100;
    linked = 0;
    rate = 5.0f;
    self->unk_125 = 30;
    variant = 0;
    animId = 13;
    self->unk_180 = RIDER_OTHER.unk_180;
    self->unk_1CC = self->y;
    self->unk_24 = 4.5f;
    self->unk_20 = 0.0f;
    if (self->timer < 30) {
        self->timer += D_800BE9A0;
    }
    if (self->model == 0x57) {
        self->unk_5C = 9;
        if (self->timer < 10) {
            return;
        }
        linked = 1;
        if (RIDER_OTHER.anim == 0x114) {
            animId = 0x24;
        }
        if (RIDER_OTHER.anim == 0x116) {
            variant = 1;
        }
        if (RIDER_OTHER.anim == 0x117) {
            variant = 2;
        }
        func_150649A0(index, D_800C3E78);
    } else if (self->model == 0x8C) {
        self->unk_5C = 4;
        if (self->timer < 10) {
            return;
        }
        linked = 1;
        if (RIDER_OTHER.anim == 0x1A6) {
            variant = 1;
        }
        if (RIDER_OTHER.anim == 0x1A7) {
            variant = 2;
        }
        func_150649A0(index, D_800C3E78);
    } else if (self->model == 0xA8 || self->model == 0xA9) {
        self->unk_5C = 9;
        linked = 1;
        if (RIDER_OTHER.anim == 0x1B0) {
            variant = 1;
        }
        if (RIDER_OTHER.anim == 0x1B1) {
            variant = 2;
        }
    } else if (self->model == 0x5E) {
        self->unk_5C = 9;
        rate = 16.0f;
        linked = 1;
        if (RIDER_OTHER.anim == 0x286) {
            variant = 2;
        }
        if (RIDER_OTHER.anim == 0x27E) {
            variant = 1;
        }
    }
    animIndex = func_1505E7CC(animId, self);
    bank = D_800D1588[self->model];
    records = bank[-2];
    if (RIDER_OTHER.kind == 1 && RIDER_OTHER.unk_AD != 0) {
        self->unk_5C = 4;
        if (records[animIndex].variants[1].id != 0) {
            variant = 1;
        }
        linked = 1;
    }
    if (self->timer < 20) {
        lerp = (f32)self->timer / 50.0f;
        if (D_800BE9B4 != 0) {
            lerp = 1.0f;
        }
    } else {
        lerp = D_80099448;
    }
    dx = (f32)self->unk_10F;
    func_150599C8((struct Game83300State585F0 *)self, 16, RIDER_OTHER.angle + (self->unk_13E << 8));
    if (RIDER_OTHER.mtx != NULL) {
        // RULE-EXCEPTION: reread, the reference tests the field in $v1 (0x1505666C lw $v1,0x1D4($t0), 0x15056678 beql $v1) and steps a copy in $a0 (0x150566A8 addiu $a0,$v1,0x240); copying first and testing mtx keeps one register (score 15)
        mtx = RIDER_OTHER.mtx;
        offset = self->unk_10C / 100;
        if (RIDER_OTHER.kind != 0x15) {
            // RULE-EXCEPTION: in-place update, 0x150566A8 addiu $a0,$v1,0x240 is computed before the timer test; mtx = RIDER_OTHER.mtx + 9 scores 485, &mtx[9] also scores 0
            mtx += 9;
            if (self->timer >= 7) {
                self->y = mtx->transY;
                if (self->timer < 14) {
                    offset = (f32)self->timer / 14.0f * offset;
                }
                self->y += offset;
            }
            if (self->model == 0xE) {
                self->unk_C4 = 0.0f;
            } else if (self->model == 0x13) {
                dx = 204.0f;
                self->unk_C4 = 0.0f;
            }
        }
    }
    if (RIDER_OTHER.kind == 0x15) {
        animIndex = func_1505E7CC(0x39, self);
        self->angle = RIDER_OTHER.angle;
        self->y = RIDER_OTHER.y - 10.0f;
        if (self->unk_28 > 100.0f && self->timer >= 21) {
            variant = 1;
        } else {
            rate = 0.0f;
        }
        dx = 0.0f;
        self->unk_C4 += (RIDER_OTHER.unk_C4 - self->unk_C4) * D_8009944C;
        self->speed = 0.0f;
    }
    func_1505A184(RIDER_OTHER.angle, dx, 0.0f, &dx, &dz, &dy);
    targetX = RIDER_OTHER.x + dx;
    // RULE-EXCEPTION: compiler-deleted statement, targetY is never read; its two loads end the block after scale is divided so scale takes $f16 behind targetX/targetZ (0x150568B4 cvt.s.w $ft4,$ft3, 0x150568D4 div.s $ft4,$ft4,$ft2); without it scale takes $f0 (score 80); placing it first or last also scores 0
    targetY = RIDER_OTHER.y + dy;
    targetZ = RIDER_OTHER.z + dz;
    self->x += (targetX - self->x) * lerp;
    self->z += (targetZ - self->z) * lerp;
    {
        f32 scale = records[animIndex].variants[variant].rate;

        // RULE-EXCEPTION: in-place update, the reference divides in the register of scale (0x150568D4 div.s $ft4,$ft4,$ft2); passing scale / 100.0f scores 30
        scale /= 100.0f;
        func_1505E650((Game83300Actor *)self, records[animIndex].variants[variant].id, scale, rate, 0.0f, 0.0f, 0);
    }
    if (linked) {
        self->linkSlot = index + 1;
        self->flags |= 4;
    } else {
        self->linkSlot = 0;
    }
}
extern u8 D_800CC2D0[];

s32 func_1505693C(void *arg0, s32 arg1) {
    f32 radius;
    f32 dx;
    f32 dz;
    u8 *entry;
    u8 *actor;

    entry = ((u8 **)D_800D2104)[*(u8 *)((u8 *)arg0 + 0x13F)];
    if (*(u16 *)(entry + 6) == 0) {
        return 1;
    }
    radius = *(u16 *)(entry + 6) * 8;
    radius = radius * radius;
    actor = D_800CC2D0 + arg1 * 0x32C;
    dx = *(s16 *)(entry + 0) - *(f32 *)(actor + 0x14);
    dz = *(s16 *)(entry + 4) - *(f32 *)(actor + 0x1C);
    if (dx * dx + dz * dz < radius) {
        return 1;
    }
    return 0;
}
extern u8 D_80099A3C[][10];

void func_15056A00(void *arg0, u8 arg1, u8 arg2) {
    u8 index;
    u16 current;
    u8 *entry;

    index = 0;
    if (D_80099A3C[arg2][7] < arg1) {
        index = 5;
    } else if (D_80099A3C[arg2][2] < arg1) {
        index = 2;
    }
    current = *(u16 *)((u8 *)arg0 + 0x76);
    if ((*(u16 *)((u8 *)arg0 + 0x78) - current) & 0x8000) {
        index += 3;
    } else {
        index += 4;
    }
    entry = &D_80099A3C[arg2][index];
    if (*entry != 0xFF) {
        *(s32 *)((u8 *)arg0 + 0x218) -= 5;
        *(s16 *)((u8 *)arg0 + 0x21C) = 0x4E20;
        *(s8 *)((u8 *)arg0 + 0x223) = 0xD;
        *(f32 *)((u8 *)arg0 + 0x44) = 0.0f;
        *(s16 *)((u8 *)arg0 + 0x244) = *entry;
        *(s32 *)((u8 *)arg0 + 0xF4) &= ~0xE;
        *(s32 *)((u8 *)arg0 + 0xF4) |= 4;
        *(u16 *)((u8 *)arg0 + 0x78) = current;
        *(u16 *)((u8 *)arg0 + 0x7A) = current;
        *(s8 *)((u8 *)arg0 + 0x138) = 0;
    }
}
typedef struct Game83300AiTeam {
    u8 unk_0[0x4A];
    s8 unk_4A;
    s8 unk_4B;
} Game83300AiTeam;

typedef struct Game83300AiNode {
    s16 x;
    s16 y;
    s16 z;
    s16 unk_6;
} Game83300AiNode;

typedef struct Game83300AiRoute {
    s16 x;
    s16 y;
    s16 z;
    u16 radius;
    Game83300AiNode nodes[1];
} Game83300AiRoute;

typedef struct Game83300AiInfo {
    u8 unk_0[0x17];
    u8 cone;
    u8 minSpeed;
    u8 maxTurn;
} Game83300AiInfo;

typedef struct Game83300AiActor {
    s32 kind;
    u8 type;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    u8 unk_24[0x4];
    f32 vertical;
    u8 unk_2C[0xE];
    s8 unk_3A;
    u8 unk_3B[0x1];
    f32 speed;
    u8 unk_40[0x4];
    f32 unk_44;
    u8 unk_48[0x2E];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 unk_7C[0x8];
    s16 unk_84;
    u8 unk_86;
    u8 unk_87[0x21];
    s8 unk_A8;
    u8 unk_A9[0xF];
    f32 unk_B8;
    u8 unk_BC[0x38];
    s32 unk_F4;
    s32 unk_F8;
    u8 unk_FC[0x8];
    u8 unk_104;
    u8 unk_105[0x3A];
    u8 unk_13F;
    u8 unk_140[0x10];
    f32 scale;
    u8 unk_154[0x20];
    f32 unk_174;
    f32 unk_178;
    u8 unk_17C[0x28];
    s16 unk_1A4;
    s16 unk_1A6;
    s16 unk_1A8;
    u8 unk_1AA[0x27];
    s8 unk_1D1;
    u8 unk_1D2[0x13];
    u8 unk_1E5;
    u8 unk_1E6;
    u8 unk_1E7;
    u8 unk_1E8[0xC];
    f32 unk_1F4;
    u8 unk_1F8[0x4];
    u8 unk_1FC;
    u8 unk_1FD[0xE];
    u8 unk_20B[4];
    u8 unk_20F[0x9];
    s32 unk_218;
    u16 unk_21C;
    u8 unk_21E;
    u8 unk_21F;
    u8 unk_220;
    s8 unk_221;
    u8 unk_222;
    u8 mode;
    u8 unk_224[0x5];
    u8 unk_229;
    u8 unk_22A;
    u8 unk_22B[0x1];
    u16 unk_22C;
    u16 unk_22E;
    u8 unk_230[0x1];
    u8 unk_231;
    u8 unk_232;
    u8 unk_233;
    u8 unk_234;
    u8 unk_235;
    u8 unk_236;
    u8 unk_237;
    u8 unk_238[0x2];
    u8 unk_23A;
    u8 unk_23B[0x1];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 unk_23F;
    u8 unk_240;
    u8 unk_241;
    u8 unk_242;
    u8 unk_243[0x4];
    u8 unk_247;
    u8 unk_248;
    u8 unk_249[0x1];
    u8 unk_24A;
    u8 unk_24B;
    u8 unk_24C;
    u8 unk_24D[0x2];
    u8 unk_24F;
    u8 unk_250[0x7];
    u8 unk_257;
    u8 unk_258;
    u8 unk_259[0x1];
    u8 unk_25A;
    u8 unk_25B;
    s32 unk_25C;
    u8 unk_260[0x6A];
    s8 unk_2CA;
    u8 unk_2CB[0x19];
    s32 unk_2E4;
    u8 unk_2E8[0x12];
    u8 unk_2FA;
    u8 unk_2FB[0x2];
    u8 unk_2FD;
    u8 unk_2FE[0x1E];
    Game83300AiTeam *team;
    u8 unk_320[0xC];
} Game83300AiActor;

struct Game83300Actor;
struct Game83300State585F0;
s32 func_1507BB28(s32, s32);
s32 func_150229E4(void *);
void func_1507BC14(void *);
void func_1505841C(struct Game83300Actor *, f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_1505A630(f32, f32, s32);
s32 func_15059B54(void *, u16);
u8 func_150599C8(struct Game83300State585F0 *, u8, u16);
void func_1504C9E4(void *, s8, u8);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_15047390(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 func_15049440(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 D_800C3638;
extern s16 D_800CC264;
extern s32 D_800D2108;
extern u8 *D_800D1C90[];
extern u8 D_800BE9A0;
extern void *D_800D154C;
extern u8 D_800C3E78;
extern f32 D_800CC2E4;
extern f32 D_800CC2E8;
extern f32 D_800CC2EC;
extern s32 D_800D1548;
extern s32 D_800BE9F0;

extern f32 D_80099450;
extern f32 D_80099454;
extern f32 D_80099458;
extern f32 D_8009945C;
extern f32 D_80099460;
extern f32 D_80099464;

#define AI_ACTORS ((Game83300AiActor *)D_800CC2D0)

void func_15056B08(Game83300AiActor *arg0) {
    f32 targetX;
    f32 targetZ;
    f32 targetY;
    u8 mode;
    u8 dir;
    f32 rangeSq;
    f32 dist;
    u8 targetIndex;
    u16 timer;
    f32 rate;
    f32 rate2;
    u8 turnResult;
    u16 heading;
    f32 speed;
    u16 turnSpeed;
    u8 accel;
    f32 distance;
    Game83300AiRoute *route;
    f32 arriveDist;
    u8 canAct;
    Game83300AiInfo *info;
    f32 dx;
    f32 dz;
    s32 range;
    f32 followX;
    f32 followZ;
    f32 followY;
    Game83300AiActor *target;
    s32 tolerance;
    s32 allowed;
    s32 useAlt;
    s32 i;
    s32 best;
    f32 bestDist;
    f32 odx;
    f32 odz;
    f32 d;
    s32 cone;
    f32 height;
    u8 found;
    f32 ddx;
    f32 ddz;
    f32 lookDist;
    f32 distSq;

    canAct = 1;
    if (arg0->unk_23A) {
        arg0->unk_218 = func_1507BB28(4, arg0->unk_23A);
        arg0->unk_21C = 0;
        arg0->unk_23A = 0;
    }
    if (D_800C3638 != 0 && func_150229E4(arg0) != 0) {
        return;
    }
    if ((arg0->unk_F4 & 0x1000) && arg0->vertical < D_80099450) {
        arg0->unk_21C = 0;
    }
    func_1507BC14(arg0);
    mode = arg0->mode;
    if (mode == 0xE || mode == 0xF || mode == 0x10) {
        mode = 1;
    }
    if (mode == 0x11) {
        mode = 0;
    }
    if (arg0->unk_104 != 0) {
        return;
    }
    turnSpeed = ((arg0->unk_1E5 << 8) + arg0->unk_1E7) * D_800CC264 / 100;
    accel = arg0->unk_1E6;
    if (*(u8 *)(D_800D2108 + arg0->unk_13F) == 0) {
        arg0->speed = 0.0f;
        func_1505841C((struct Game83300Actor *)arg0, 0.0f);
        return;
    }
    info = (Game83300AiInfo *)D_800D1C90[arg0->type];
    if (arg0->unk_23D == 0xFF) {
        rangeSq = D_80099454;
    } else {
        rangeSq = arg0->unk_23D * 8;
        rangeSq = rangeSq * rangeSq;
    }
    route = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F];
    if (route->radius != 0) {
        targetX = route->x - arg0->x;
        targetZ = route->z - arg0->z;
    }
    if ((arg0->unk_25C & 4) && !(arg0->unk_25C & 1) && (mode == 1 || mode == 3)) {
        arg0->unk_21C = 0;
    }
    if ((arg0->unk_25C & 1) && (mode == 0 || mode == 5)) {
        if (func_1505693C(arg0, arg0->unk_25B) != 0) {
            arg0->unk_218 = func_1507BB28(1, arg0->unk_233);
            arg0->unk_21C = 0;
            arg0->unk_A8 = arg0->unk_25B | 0x80;
            arg0->unk_222 = arg0->unk_25B;
        }
    }
    if (arg0->unk_25A != 0) {
        arg0->unk_44 = arg0->unk_25A;
    }
    if (mode == 1 || mode == 0xC || mode == 2 || mode == 3 || mode == 9 || mode == 0xA ||
        (mode == 6 && !(arg0->unk_22C & 1))) {
        targetIndex = arg0->unk_222;
        target = &AI_ACTORS[targetIndex];
        targetX = target->x;
        targetZ = target->z;
        targetY = target->y;
        if (arg0->mode == 0x10) {
            followZ = func_1505A72C(target, arg0);
            followX = target->speed * (followZ / arg0->unk_231);
            func_1505A184(target->unk_76, followX, 0.0f, &followX, &followZ, &followY);
            targetX += followX;
            targetZ += followZ;
        }
        dx = targetX - arg0->x;
        dz = targetZ - arg0->z;
        dist = sqrtf(dx * dx + dz * dz);
        if (mode == 1 && arg0->unk_44 > 1.0f && sqrtf(rangeSq) < dist * D_80099458) {
            arg0->unk_21C = 0;
        }
        if (arg0->type != 0x16) {
            if (mode == 1 && arg0->unk_234 != 0 && (dist < 370.0f || arg0->type == 0x21) &&
                targetIndex < 4 && (arg0->speed > 15.0f || arg0->type == 0x53)) {
                if (target->team != NULL) {
                    target->team->unk_4A = 0xA;
                }
            }
            if (mode == 2 && dist < 470.0f && targetIndex < 4 &&
                ((arg0->unk_76 - target->unk_76 - 0x4000) & 0x8000)) {
                if (target->team != NULL) {
                    target->team->unk_4B = 6;
                }
            }
        }
        if (mode != 9) {
            if (mode != 0xA && mode != 0xC) {
                canAct = 0;
            }
            if ((arg0->unk_22C & 0x80) &&
                fabsf((arg0->y - arg0->vertical) - (target->y - target->vertical)) > 30.0f) {
                arg0->unk_21C = 0;
            }
            if (arg0->mode != 0xF) {
                if (func_1505693C(arg0, arg0->unk_222) == 0) {
                    arg0->unk_21C = 0;
                }
            }
            if (arg0->unk_22E != 0) {
                lookDist = 0.0f;
            } else if (arg0->unk_236 == 0) {
                lookDist = arg0->unk_23C * 8;
            } else {
                range = arg0->unk_236;
                if (range == 0xFF) {
                    lookDist = D_8009945C;
                } else {
                    lookDist = range * 8;
                }
            }
            if ((mode == 1 || mode == 6 || mode == 0xA) && arg0->unk_234 != 0 && dist < lookDist) {
                allowed = 1;
                if (arg0->type == 8 && lookDist < fabsf(arg0->y - target->y)) {
                    allowed = 0;
                }
                if (arg0->unk_22A != 0) {
                    lookDist = arg0->unk_22A * 8.0f;
                    if (D_800C3E78 != 0 && fabsf(arg0->y - D_800CC2E8) < lookDist) {
                        allowed = 0;
                    }
                }
                if (allowed != 0) {
                    heading = func_1505A630(dx, -dz, 0);
                    if (arg0->unk_237 != 0) {
                        tolerance = arg0->unk_237;
                        if (((((arg0->unk_76 - heading) >> 8) + tolerance / 2) & 0xFF) < tolerance) {
                            arg0->unk_218 = func_1507BB28(2, arg0->unk_234);
                            arg0->unk_21C = 0;
                        }
                    }
                }
            }
        }
    }
    if (canAct != 0) {
        timer = arg0->unk_22E;
        if (arg0->unk_235 != 0) {
            useAlt = 0;
        } else {
            useAlt = 1;
        }
        if (timer != 0) {
            if (D_800BE9A0 >= timer) {
                arg0->unk_22E = 0;
            } else {
                arg0->unk_22E = timer - D_800BE9A0;
            }
        }
        if (arg0->unk_241 != 0) {
            best = 0;
            bestDist = arg0->unk_23F * 8;
            for (i = 0; i < 25; i++) {
                if (AI_ACTORS[i].kind != 0 && arg0->unk_240 == AI_ACTORS[i].type && AI_ACTORS[i].unk_2FA != 0) {
                    odx = AI_ACTORS[i].x - arg0->x;
                    odz = arg0->z - AI_ACTORS[i].z;
                    d = sqrtf(odx * odx + odz * odz);
                    if (d < bestDist) {
                        cone = info->cone * 3;
                        cone /= 2;
                        dir = func_1505A630(odx, odz, 0) >> 8;
                        if ((((arg0->unk_7A >> 8) - dir + cone / 2) & 0xFF) < cone) {
                            best = i + 1;
                            bestDist = d;
                        }
                    }
                }
            }
            if (best != 0) {
                arg0->unk_218 = func_1507BB28(0, arg0->unk_241);
                arg0->unk_21C = 0;
                arg0->unk_222 = best - 1;
                arg0->unk_A8 = best + 0x7F;
                arg0->unk_22E = 5;
                if (arg0->unk_242 != 0) {
                    D_800D154C = AI_ACTORS + best - 1;
                    (AI_ACTORS + best - 1)->unk_218 = func_1507BB28(0, arg0->unk_242);
                    (AI_ACTORS + best - 1)->unk_21C = 0;
                    (AI_ACTORS + best - 1)->unk_222 = D_800C3E78;
                    D_800D154C = arg0;
                }
            }
        }
        if (arg0->unk_22E == 0 && mode != 4 && mode != 7 &&
            ((useAlt == 0 && arg0->unk_235 != 0) ||
             (useAlt == 1 && arg0->unk_233 != 0 && !(arg0->unk_25C & 4)))) {
            if (info->minSpeed <= arg0->speed) {
                if (func_1505693C(arg0, 0) != 0) {
                    found = 0;
                    ddx = D_800CC2E4 - arg0->unk_1A4;
                    ddz = arg0->unk_1A8 - D_800CC2EC;
                    if (arg0->type == 0x9E && arg0->unk_2E4 == 0) {
                        rangeSq = D_80099460;
                    }
                    distSq = ddx * ddx + ddz * ddz;
                    if (distSq < rangeSq && distSq < D_80099464) {
                        if (func_1505693C(arg0, 0) != 0) {
                            if (arg0->unk_229 == 0xFF) {
                                height = sqrtf(rangeSq);
                            } else {
                                height = arg0->unk_229 * 8.0f;
                            }
                            if (D_800C3E78 != 0 &&
                                (!arg0->unk_229 || fabsf(arg0->y - D_800CC2E8) < height)) {
                                if (arg0->type == 0x9E) {
                                    f32 matrix[16];
                                    f32 aimX;
                                    f32 aimZ;
                                    f32 aimY;

                                    func_1505A184(arg0->unk_7A, 9000.0f, arg0->unk_B8, &aimX, &aimZ, &aimY);
                                    aimX += arg0->x;
                                    aimZ += arg0->z;
                                    aimY += arg0->y;
                                    func_15047390(matrix, arg0->x, arg0->y, arg0->z, aimX, aimY, aimZ,
                                                  0.0f, 1.0f, 0.0f);
                                    if (func_15049440(matrix, D_800CC2E4, D_800CC2E8, D_800CC2EC, 80.0f, 80.0f,
                                                      0.0f, 4000.0f, 320.0f, 320.0f) != 0) {
                                        found = 1;
                                    }
                                } else {
                                    s32 cone2;

                                    cone2 = info->cone;
                                    if (useAlt == 0) {
                                        cone2 *= 3;
                                    }
                                    dir = func_1505A630(ddx, ddz, 0) >> 8;
                                    if (((((arg0->unk_7A >> 8) + arg0->unk_2CA) - dir + cone2 / 2) & 0xFF) < cone2) {
                                        found = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (found) {
                        if (useAlt == 0) {
                            arg0->unk_218 = func_1507BB28(3, arg0->unk_235);
                        } else {
                            arg0->unk_218 = func_1507BB28(1, arg0->unk_233);
                        }
                        arg0->unk_21C = 0;
                        arg0->unk_222 = found - 1;
                        arg0->unk_A8 = found + 0x7F;
                    }
                }
            }
        }
        if (mode != 9) {
            if (mode == 6 || mode == 0xC) {
                targetX = AI_ACTORS[arg0->unk_222].x;
                targetZ = AI_ACTORS[arg0->unk_222].z;
                targetY = AI_ACTORS[arg0->unk_222].y;
            } else {
                targetX = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].x;
                targetZ = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].z;
                targetY = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].y;
            }
            if (mode == 5 || mode == 6) {
                f32 offX;
                f32 offZ;
                f32 offY;

                if (mode == 6 && (arg0->unk_22C & 1)) {
                    arg0->unk_86 = AI_ACTORS[arg0->unk_222].unk_7A >> 8;
                }
                arg0->unk_86 += arg0->unk_257;
                offX = arg0->unk_258 * 16.0f;
                func_1505A184(arg0->unk_86 << 8, offX, 0.0f, &offX, &offZ, &offY);
                targetX += offX;
                targetZ += offZ;
            }
        }
    }
    speed = arg0->unk_44;
    if (mode != 7 && mode != 8) {
        targetX -= arg0->x;
        targetZ = arg0->z - targetZ;
        targetY = arg0->y - targetY;
        if (mode == 6 && (arg0->unk_22C & 1) && fabsf(targetX) + fabsf(targetZ) < 100.0f) {
            speed = 0.0f;
            targetX = AI_ACTORS[arg0->unk_222].x - arg0->x;
            targetZ = arg0->z - AI_ACTORS[arg0->unk_222].z;
            arg0->unk_78 = func_1505A630(targetX, targetZ, 0);
        } else if (arg0->unk_44 >= 0.5f && !(arg0->unk_F4 & 0x40)) {
            arg0->unk_78 = func_1505A630(targetX, targetZ, 0);
        }
    }
    rate = arg0->unk_247 / 10.0f;
    distance = targetX * targetX + targetZ * targetZ;
    if (arg0->unk_22C & 8) {
        distance += targetY * targetY;
    }
    distance = sqrtf(distance);
    if (mode != 4 && mode != 7 && mode != 8) {
        u16 angle;
        u16 oldAngle;
        f32 pitch;
        f32 blend;

        oldAngle = arg0->unk_76;
        if (mode == 2) {
            arg0->unk_78 ^= 0x8000;
            if (!(arg0->unk_F4 & 0x4000)) {
                arg0->unk_78 += ((arg0->unk_21C / 100 & 0x20) - 0x10) << 8;
            }
        }
        if (arg0->mode == 0x11) {
            arg0->unk_78 += ((arg0->unk_21C / 100 & 0x10) - 8) << 9;
        }
        if ((arg0->unk_F4 & 0x200) && arg0->unk_1F4 < 3.0f) {
            turnSpeed = 0;
            accel = 0;
        }
        arriveDist = arg0->unk_23E * 8;
        turnResult = func_15059B54(arg0, turnSpeed);
        if (mode != 0xD) {
            if (arg0->unk_24F != 0 && (mode != 0 || arriveDist < distance)) {
                if (D_80099A3C[(u8)(arg0->unk_24F - 1)][0] < turnResult) {
                    arg0->unk_76 = oldAngle;
                    func_15056A00(arg0, turnResult, arg0->unk_24F - 1);
                }
            }
        }
        if (mode == 0xD) {
            turnSpeed = 0;
            accel = 0;
        }
        if (info->maxTurn < turnResult && mode != 2) {
            speed = 0.0f;
            if (arg0->unk_24A && arg0->speed > 15.0f) {
                arg0->unk_218 = func_1507BB28(6, arg0->unk_24A);
                arg0->unk_21C = 0;
                arg0->unk_222 = 0;
            }
        }
        if ((mode == 0 || mode == 0xA) && distance < arriveDist) {
            u8 count;

            count = (*(u8 *)(D_800D2108 + arg0->unk_13F)) - 1;
            if (arg0->unk_21F != 0) {
                count = arg0->unk_21F;
            }
            if (arg0->unk_22C & 4) {
                arg0->x = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].x;
                arg0->z = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].z;
                arg0->unk_1FC |= 8;
                if (arg0->unk_22C & 8) {
                    arg0->y = ((Game83300AiRoute **)D_800D2104)[arg0->unk_13F]->nodes[arg0->unk_21E].y;
                }
            }
            if (!(arg0->unk_F4 & 0x10)) {
                arg0->unk_21C = 0;
            }
            arg0->unk_21E += arg0->unk_221;
            arg0->unk_21E += count;
            arg0->unk_21E %= count;
            if (arg0->unk_21E < arg0->unk_220) {
                arg0->unk_21E = arg0->unk_220;
            }
        }
        angle = arg0->unk_78;
        if (arg0->unk_F4 & 0x20000) {
            angle = func_1505A630(AI_ACTORS[arg0->unk_222].x - arg0->x, arg0->z - AI_ACTORS[arg0->unk_222].z, 0);
        }
        turnResult = func_150599C8((struct Game83300State585F0 *)arg0, accel, angle);
        rate2 = arg0->unk_248 / 10.0f;
        if (arg0->unk_3A != 0 && arg0->vertical == 0.0f && !(arg0->unk_3A & 3 & D_800D1548)) {
            arg0->unk_84 = 0xFF;
            arg0->unk_20 = arg0->unk_3A;
        }
        if (arg0->unk_F4 & 1) {
            speed = 0.0f;
        }
        if ((arg0->unk_22C & 0x10) && arg0->vertical == 0.0f) {
            speed = 0.0f;
            rate = 1.0f;
        }
        if (arg0->kind == 1) {
            arg0->unk_44 = speed;
            return;
        }
        if (arg0->unk_F4 & 0x80000) {
            pitch = targetY + 70.0f;
            if (D_800BE9F0 == 0x26) {
                pitch -= 45.0f * arg0->scale;
            }
            func_1504C9E4(arg0, (s16)func_1505A630(sqrtf(targetX * targetX + targetZ * targetZ), pitch, 0) / 200, 0);
        } else if (arg0->unk_1D1 != 0) {
            func_1504C9E4(arg0, 0, 0);
        }
        if (arg0->unk_F8 & 0x40000) {
            f32 velX;
            f32 velZ;
            f32 velY;

            speed = arg0->unk_44;
            func_1505A184(arg0->unk_78, speed, 0.0f, &velX, &velZ, &velY);
            if (speed < 1.0f || ((oldAngle - arg0->unk_78 + 0x4000) & 0x8000)) {
                blend = rate2;
            } else {
                blend = rate;
            }
            func_1505A250(velX, velZ, blend, &arg0->unk_174, &arg0->unk_178);
            arg0->unk_76 = func_1505A630(arg0->unk_174, -arg0->unk_178, 0);
            arg0->speed = 2.0f * sqrtf(arg0->unk_174 * arg0->unk_174 + arg0->unk_178 * arg0->unk_178);
        } else {
            func_1505A3A8(speed, arg0, rate, rate2, turnResult);
        }
    } else {
        func_150599C8((struct Game83300State585F0 *)arg0, arg0->unk_1E6, arg0->unk_78);
        arg0->unk_76 = arg0->unk_78;
        arg0->speed = speed;
    }
    func_1505841C((struct Game83300Actor *)arg0, rate);
    if ((arg0->unk_22C & 8) && !(arg0->unk_1FC & 8)) {
        f32 angleDeg;
        f32 maxTurn;

        angleDeg = (u32)func_1505A630(sqrtf(targetX * targetX + targetZ * targetZ), targetY, 0) * 0.005493164f;
        if (angleDeg > 180.0f) {
            angleDeg -= 360.0f;
        }
        angleDeg = (angleDeg - arg0->unk_B8) * 0.25f;
        maxTurn = turnSpeed * 0.005493164f;
        if (maxTurn < angleDeg) {
            angleDeg = maxTurn;
        }
        if (angleDeg < -maxTurn) {
            angleDeg = -maxTurn;
        }
        arg0->unk_B8 += angleDeg;
    }
}

extern s32 D_800418B0[][16];
extern u8 D_800419A0;
extern f32 D_80099468;
extern f32 D_8009946C;
extern f32 D_80099470;
extern f32 D_80099474;
// arg1 is u16: the definition stores a1 and reloads it with lhu a3,78(sp) at 0x1505E65C; some caller units declare s32 (see game_79F10)
void func_1505E650(Game83300Actor *, u16, f32, f32, f32, f32, s32);

void func_1505841C(Game83300Actor *arg0, f32 arg1) {
    Game83300Inner *inner;
    f32 speed;
    f32 fade;
    f32 rate;
    f32 scaled_speed;
    s32 flags;

    flags = arg0->rate_flags;
    rate = (f32)(((flags & 0x1F) << 8) + arg0->rate_low) * D_80099468;
    if (!(flags & 0x80)) {
        speed = arg0->speed;
        if ((speed <= 1.0f) || ((arg0->motion_flags & 0x10) && (arg0->vertical == 0.0f))) {
            rate = arg1;
        } else {
            scaled_speed = speed;
            scaled_speed *= 0.5f / arg0->scale;
            rate *= 10.0f;
            rate = scaled_speed / rate + D_8009946C;
            if (!(flags & 0x20)) {
                rate += D_80099470;
            }
        }
    }
    if (arg0->mode == 0xD) {
        rate = (f32)(arg0->strength & 0x7F) * D_80099474;
    }
    if (flags == 0xFF) {
        rate = 0.0f;
    }
    func_1505E650(arg0, arg0->animation, rate,
                 (f32)arg0->pitch, 0.0f, 0.0f, 0);
    if (arg0->rate_flags == 0xFF) {
        fade = (f32)D_800418B0[D_800419A0][0];
        if (fade >= 0.0f) {
            inner = arg0->field_2D0;
            *(f32 *)((u8 *)inner + 8) = (*(f32 *)((u8 *)inner + 0x18) * (32768.0f - fade)) / 32768.0f;
        }
    }
}
typedef struct Game83300Child585F0 {
    u8 pad0[0x7D];
    u8 field7D;
} Game83300Child585F0;

typedef struct Game83300State585F0 {
    s32 kind;
    u8 pad4[0x14];
    f32 height18;
    u8 pad1C[4];
    f32 field20, field24, field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x36];
    u16 angle76, angle78, angle7A;
    u8 pad7C[4];
    u8 field80, field81, pad82, field83;
    u8 pad84[0x24];
    u8 unk_A8;
    u8 unk_A9[4];
    u8 modeAD;
    u8 unk_AE;
    u8 padAF[9];
    f32 fieldB8;
    u8 padBC[0x38];
    s32 flagsF4, flagsF8;
    u8 padFC[8];
    u8 count104;
    u8 pad105[4];
    u8 strength109, pad10A, flags10B;
    s16 timer10C;
    u8 pad10E[0xA];
    f32 ground118;
    u8 pad11C[0xAE];
    u8 field1CA, pad1CB;
    f32 height1CC;
    u8 pad1D0[0x18];
    u8 field1E8, pad1E9;
    u16 field1EA, field1EC;
    u8 pad1EE[0x2E];
    s16 cooldown21C;
    u8 pad21E[0x1A];
    u8 owner238, pad239, backup23A;
    u8 pad23B[0xE1];
    Game83300Child585F0 *child31C;
} Game83300State585F0;

void func_1505A3A8(f32, void *, f32, f32, u8);
u8 func_150599C8(Game83300State585F0 *, u8, u16);
void func_1505E874(s32, void *);
void func_1506B078(void);
extern f32 D_80099478, D_8009947C, D_80099480, D_80099484;
extern u8 D_800BE616, D_800C3E78;
extern s16 D_800CC264;

void func_150585F0(u8 *arg0, f32 arg1) {
    Game83300State585F0 *actor;
    Game83300Child585F0 *child;
    f32 value;
    s32 mode;
    s32 count;
    s32 flags;
    s32 copiedAngle;
    u16 angle;
    s32 owner;

    actor = (void *)arg0;
    arg1 = (f32)(u32)actor->strength109 * D_80099478;
    func_1505A3A8(0.0f, actor, 1.0f, arg1, 0);
    if (actor->height1CC < D_8009947C) {
        actor->height1CC = actor->height18;
    }
    mode = actor->modeAD;
    if (mode != 0 && mode < 10) {
        value = actor->field20;
        actor->field24 = 0.0f;
        if (value < 60.0f) {
            actor->field20 = value * D_80099480;
        }
        if ((actor->ground118 - 60.0f) + 40.0f < actor->height18) {
            actor->field81 = 0;
            actor->field83 = 0;
            actor->modeAD = 0;
            actor->fieldB8 = 0.0f;
            actor->field24 = 4.0f;
        }
    }
    if (D_800BE616 == 0 || actor->kind != 1) {
        actor->cooldown21C = 0;
    }
    count = actor->count104;
    if (count != 255) {
        if (count != 254 && (actor->field1CA != 0 || actor->kind != 1)) {
            actor->count104 = count - 1;
        }
        actor->timer10C -= D_800CC264;
        if (actor->field28 < D_80099484 && (actor->flagsF4 & 0x100)) {
            actor->timer10C = 0;
        }
        if (actor->timer10C <= 0) {
            child = actor->child31C;
            if (child != 0) {
                child->field7D = 0;
            }
            actor->timer10C = 0;
            func_1505E874(D_800C3E78, actor);
        }
        if (actor->count104 == 0) {
            copiedAngle = actor->angle7A;
            actor->field3C = 0.0f;
            actor->field81 = 0;
            actor->angle78 = copiedAngle;
            actor->angle76 = copiedAngle;
            if (actor->modeAD != 0) {
                actor->field20 = 0.0f;
                if (actor->kind == 1) {
                    func_1506B078();
                }
            } else if (actor->kind == 1) {
                actor->field24 = 4.0f;
                actor->flagsF8 &= 0xFFFF7FFF;
            }
            owner = actor->owner238;
            if (owner != 0) {
                actor->backup23A = owner;
            }
        } else {
            flags = actor->flags10B;
            if (!(flags & 2)) {
                angle = actor->angle76;
                if (flags & 4) {
                    angle ^= 0x8000;
                }
                actor->field80 = 10;
                func_150599C8(actor, 12, angle);
            }
        }
    }
}

typedef struct Game83300State58898 {
    s32 kind;
    u8 type;
    u8 unk_5;
    u8 unk_6[0xE];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 prevX;
    f32 prevY;
    f32 prevZ;
    u8 unk_38[0x4];
    f32 speed;
    u8 unk_40[0x36];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 unk_7C[0x78];
    s32 unk_F4;
    s32 flags;
    u8 unk_FC[0x6];
    s8 unk_102;
    u8 unk_103;
    u8 unk_104;
    u8 unk_105[0x13];
    f32 ground;
    u8 unk_11C[0x8];
    u8 unk_124;
    u8 unk_125[0x2];
    u8 unk_127;
    u8 unk_128[0x14];
    u8 unk_13C;
    u8 unk_13D;
    u8 unk_13E[0x42];
    f32 height;
    s32 unk_184;
    s32 unk_188;
    u8 unk_18C[0x16];
    u8 unk_1A2[0x76];
    s32 unk_218;
    s16 unk_21C;
    u8 unk_21E[0x6];
    s16 unk_224;
    u8 unk_226[0xC];
    u8 unk_232;
    u8 unk_233[0x1B];
    u8 unk_24E;
    u8 unk_24F[0x6];
    u8 unk_255;
    u8 unk_256;
    u8 unk_257[0x75];
    s32 sound;
    u8 unk_2D0[0x5C];
} Game83300State58898;

struct Game83300AimActor;
void func_1502178C(void *, s32, s32);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
f32 func_1510F648(f32, f32, f32);
void func_1510E8BC(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32, s32);
s32 func_15044380(f32, f32, f32, void *, s32, s32);
void func_150B9ED0(void *, f32, f32, u8, s32);
s32 func_1505DADC(struct Game83300AimActor *, u16 *, u8, u8, u8);
void func_1506E5FC(void);
extern s8 D_800CBDD3;
extern s32 D_800D1580;

void func_15058898(Game83300State58898 *actor, f32 arg1) {
    f32 height;
    s32 value;
    s32 index;
    s32 slot;

    actor->ground = -10000.0f;
    func_1502178C(actor, 0, -1);
    if (actor->flags & 0x8000) {
        if (actor->unk_5 == 7) {
            actor->unk_28 = 0.0f;
        } else {
            actor->unk_28 = 1.0f;
        }
        return;
    }
    if (actor->flags & 0x200000) {
        actor->height = actor->unk_224;
        return;
    }
    value = actor->flags & 2;
    index = actor->unk_13C;
    slot = index - 100;
    if (index >= 100 && slot == 0) {
        value = ((Game83300State58898 *)D_800CC2D0)[slot].flags;
        value &= 2;
    }
    if (value == 0 || func_150A3FC4(actor->x, actor->z, actor->unk_188, actor->unk_18C, &height) == 0) {
        func_1510E8BC((s32)&actor->unk_188, (s32)actor->unk_18C, (s32)&height,
                      (s32)((actor->flags & 8) ? &actor->ground : NULL), (s32)&actor->unk_184,
                      (s32)actor->unk_1A2, actor->x, actor->y, actor->z, arg1, 0, (s32)actor,
                      -10000.0f, actor->y, actor->flags & 0x4000000);
    } else if (actor->flags & 8) {
        actor->ground = func_1510F648(actor->x, actor->y, actor->z);
    }
    {
        s32 flags = actor->flags;

        if (actor->unk_13C != 0 && actor->type != 0x9A) {
            flags = ((Game83300State58898 *)D_800CC2D0)[actor->unk_13C - 100].flags;
        }
        if ((flags & 4) && actor->unk_13D == 0 &&
            (actor->unk_127 != 0xFF || actor->x != actor->prevX || height != actor->prevY || actor->unk_28 != 0.0f ||
             actor->z != actor->prevZ)) {
            f32 oldX = actor->x;
            f32 oldZ = actor->z;

            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): value holds the flags & 2
            // mask, then actor->type; both are in $v1 (andi at 0x15058928, lbu at 0x15058B28 and 0x15058B70); a
            // separate local scores 296 with frame 0x88, not the ROM's 0x80, and reading the field directly 105.
            value = actor->type;
            if (value == 0x1B || value == 0x7E) {
                D_800CBDD3 = 1;
            }
            func_15044380(actor->prevX, actor->prevY, actor->prevZ, actor, 1, 0);
            value = actor->type;
            if (value == 0x1B || value == 0x7E) {
                D_800CBDD3 = 0;
            }
            if (oldX != actor->x || oldZ != actor->z) {
                actor->unk_F4 |= 0x10000;
                if (actor->unk_24E != 0) {
                    u16 heading;

                    if (actor->type == 0xC) {
                        func_150B9ED0(actor, oldX, oldZ, 0xFF, 0);
                    }
                    actor->unk_232 = actor->unk_24E;
                    actor->unk_24E = 0;
                    actor->unk_218 = 0;
                    heading = actor->unk_76;
                    actor->unk_7A = heading;
                    actor->unk_78 = heading;
                }
                if (actor->flags & 0x1000) {
                    u16 angle;

                    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): index holds the
                    // owner index, then the func_1505A630 angle; the 0x80 frame has no room for another s32 local,
                    // and a separate local scores 215 with frame 0x88. The ROM does not show which local was shared:
                    // value or flags also fits.
                    index = func_1505A630(actor->x - oldX, oldZ - actor->z, 0);
                    actor->unk_76 = index - actor->unk_76 + index + 0x8000;
                    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): index holds the
                    // owner index and the angle, then actor->kind, loaded into the owner index's $a0 at 0x15058C50; a
                    // separate local scores 235 with frame 0x88, and reading the field directly 40 (kind in $v1).
                    index = actor->kind;
                    if (index == 0x21) {
                        actor->speed *= 0.9f;
                    } else if (index == 0x26) {
                        actor->speed *= 0.3f;
                    } else if (index != 4 || actor->unk_103 == 0) {
                        actor->speed *= 0.3f;
                    } else {
                        actor->speed *= 0.9f;
                        actor->unk_7A = actor->unk_76;
                        if (func_1505DADC((struct Game83300AimActor *)actor, &angle, 0, actor->unk_124 - 1, 20) != 0xFF) {
                            actor->unk_76 = angle;
                        }
                    }
                    if (actor->sound != 0 && actor->speed > 5.0f) {
                        D_800D1580 = actor->sound;
                        func_1506E5FC();
                    }
                    if (actor->kind == 4) {
                        actor->unk_102 = 0;
                        actor->unk_24 = 3.0f;
                    }
                }
                if (!(actor->flags & 2) ||
                    func_150A3FC4(actor->x, actor->z, actor->unk_188, actor->unk_18C, &height) == 0) {
                    func_1510E8BC((s32)&actor->unk_188, (s32)actor->unk_18C, (s32)&height, (s32)&actor->ground,
                                  (s32)&actor->unk_184, (s32)actor->unk_1A2, actor->x, actor->y, actor->z, arg1, 0,
                                  (s32)actor, -10000.0f, actor->y, actor->flags & 0x4000000);
                }
            }
        }
    }
    if (actor->unk_255 && actor->unk_104 == 0 && height < actor->height - actor->unk_256 * 8) {
        actor->unk_20 = 0.0f;
        actor->unk_24 = 0.0f;
        actor->speed = 0.0f;
        actor->unk_218 = func_1507BB28(0, actor->unk_255);
        actor->unk_21C = 0;
        actor->unk_255 = 0;
    } else {
        actor->height = height;
    }
}
void func_15058EA4(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x18);
    if (arg1 < temp_fv0) {
        *(f32 *)((u8 *)arg0 + 0x24) = arg2;
    } else if (temp_fv0 < arg3) {
        *(f32 *)((u8 *)arg0 + 0x24) = arg4;
    }
    temp_fv0 = arg5;
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x20);
    if (temp_fv0 < temp_fv1) {
        *(f32 *)((u8 *)arg0 + 0x20) = temp_fv0;
        return;
    }
    temp_fv0 = arg6;
    if (temp_fv1 < temp_fv0) {
        *(f32 *)((u8 *)arg0 + 0x20) = temp_fv0;
    }
}
void func_15058F24(Game83300Actor *arg0, f32 arg1, f32 scale) {
    f32 phase;
    f32 height;
    f32 floor;
    f32 offset;
    f32 velocity;
    f32 limit;
    f32 minimum;

    // RULE-EXCEPTION: parameter reuse, the caller's third float (a2) is overwritten unread; raw has no a2 home store, an unused third parameter adds sw a2,24(sp) at +0x14 (score 460)
    scale = arg1;
    phase = 0.5f - arg1;
    if (arg1 >= 0.5f) {
        arg1 -= 0.5f;
    }
    height = arg0->unk_18;
    floor = arg0->unk_118 + 9.0f;
    if (height < floor || arg0->unk_AD >= 100) {
        if (arg0->unk_AD == 0) {
            arg0->unk_18 = floor;
            arg0->unk_AD = 100;
            arg0->unk_24 = phase * -6.0f;
            arg0->unk_20 *= scale;
        } else {
            if (floor + 100.0f < height) {
                arg0->unk_AD = 0;
            }
            if (phase < 0.0f) {
                arg0->unk_24 = phase * -6.0f;
            } else {
                height = arg0->unk_18;
                offset = height - ((floor + 10.0f) - 120.0f * arg1);
                if (fabsf(offset) < 2.0f && fabsf(arg0->unk_20) < 2.0f) {
                    arg0->unk_18 = height - offset * 0.6f;
                    arg0->unk_20 = 0.0f;
                    arg0->unk_24 = 1.0f;
                } else {
                    velocity = arg0->unk_20;
                    if (offset > 0.0f) {
                        if (velocity > 0.0f) {
                            arg0->unk_24 = phase * 6.0f;
                            arg0->unk_20 = velocity * 0.5f;
                        }
                    } else {
                        limit = phase * 80.0f;
                        if (limit < velocity) {
                            arg0->unk_20 = limit;
                        }
                        arg0->unk_24 = phase * -6.0f;
                    }
                }
            }
        }
        minimum = -100.0f * arg1;
        // RULE-EXCEPTION: reuse, velocity reloads unk_20 for the clamp so both paths share $f0 (lwc1 $fv0,0x20($a0) at 0x150590E0/0x1505910C); comparing the field directly scores 425
        velocity = arg0->unk_20;
        if (velocity < minimum) {
            arg0->unk_20 = minimum;
        }
    }
}
void func_150511E8(u8 *);
void func_15055E50(Game83300Actor *, s32);
void func_15056150(void *);
void func_15056258(void *);
void func_15058898(Game83300State58898 *, f32);
void func_15059444(s32);
void func_15059C84(void *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
void func_1505A770(void *);
void func_1505B5F8(u8 *, f32);
s32 func_1505C7D8(Game83300Actor *, s32);
void func_1505D6F0(u8 *, s32);
extern s32 D_800CC268;
extern u8 D_800C3E78;
extern u8 D_800BE9A0;
extern f32 D_800994A8;
extern f32 D_800994AC;
extern f32 D_800994B0;
extern f32 D_800994B4;

void func_15059140(u8 *arg0) {
    f32 scale;
    s32 flags;
    s32 value;
    s32 step;

    scale = 0.5f;
    D_800CC268 = 0;
    if ((arg0[0x13D] == 0 || *(u16 *)(arg0 + 0x21C) < 16) &&
        arg0[0x223] != 8) {
        func_15059C84(arg0);
        func_1505A770(arg0);
    }
    func_1505D6F0(arg0, D_800C3E78);
    func_15055E50((Game83300Actor *)arg0, arg0[0x1E4]);
    if (arg0[4] == 8) {
        func_15056150(arg0);
    }
    if (arg0[0x13D] < 100) {
        func_15058898((Game83300State58898 *)arg0, *(f32 *)(arg0 + 0x30));
    }
    flags = *(s32 *)(arg0 + 0xF4);
    if ((flags & 0x40000) && ((flags & 0x12000) || D_800CC268 != 0)) {
        *(u16 *)(arg0 + 0x21C) = 0;
    }
    value = *(s8 *)(arg0 + 0xB0);
    if (value != 0) {
        func_15058F24((Game83300Actor *)arg0, (f32)value * D_800994A8, 1.0f);
    }
    if (*(s32 *)(arg0 + 0xF8) & 0x20000) {
        func_15056258(arg0);
    }
    if (arg0[0xAD] != 0) {
        func_15059444((s32)arg0);
    }
    if (arg0[4] == 10) {
        *(f32 *)(arg0 + 0x180) = D_800994AC;
    }
    if (*(s32 *)(arg0 + 0xF8) & 0x180000) {
        func_150511E8(arg0);
    }
    func_1505B5F8(arg0, *(f32 *)(arg0 + 0x180));
    if ((*(s32 *)(arg0 + 0xF4) & 0x1000) &&
        *(f32 *)(arg0 + 0x28) < D_800994B0) {
        func_15056B08((Game83300AiActor *)arg0);
    }
    if (*(s32 *)(arg0 + 0xF8) & 0x80000) {
        scale = D_800994B4;
    }
    func_1505A250(0.0f, 0.0f, scale,
                   (f32 *)(arg0 + 0x164), (f32 *)(arg0 + 0x168));
    if (arg0[0xD0] != 0) {
        func_1505C7D8((Game83300Actor *)arg0, D_800C3E78);
    }
    if (arg0[0x13D] == 0) {
        value = D_800BE9A0;
        step = arg0[0x10F];
        if (value >= step) {
            arg0[0x10F] = 0;
        } else {
            arg0[0x10F] = step - value;
        }
    }
    value = arg0[0x107];
    if (value != 0) {
        arg0[0x107] = value - 1;
    }
    step = arg0[0x125];
    if (step != 255) {
        value = D_800BE9A0;
        if (value >= step) {
            arg0[0x125] = 0;
        } else {
            arg0[0x125] = step - value;
        }
    }
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_150593C4(s32 arg0, u16 arg1, f32 arg2, f32 arg3) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;

    func_1505A184(arg1, arg2, 0.0, &sp2C, &sp28, &sp24);
    *(f32 *)((u8 *)arg0 + 0x16C) += (sp2C - *(f32 *)((u8 *)arg0 + 0x16C)) * arg3;
    *(f32 *)((u8 *)arg0 + 0x170) += (sp28 - *(f32 *)((u8 *)arg0 + 0x170)) * arg3;
}
void func_150593C4(s32, u16, f32, f32);
s32 func_15083E0C(s32);
s32 func_150A29C8(u32, u32);
void func_150611E8(u8 *, s32);
extern s32 D_800BE9F0;
extern u8 D_800C3E78;

void func_15059444(s32 arg0) {
    s32 sp1C;

    sp1C = -1;
    switch (D_800BE9F0) {
    case 4:
        func_150593C4(arg0, 0x4000U, 50.0f, 0.06f);
        break;
    case 6:
        sp1C = func_15083E0C(0x1C);
        break;
    case 0x29: {
        s32 var_v0;

        if (func_150A29C8(D_800C3E78, 0x4028) == 0) {
            var_v0 = 0xC;
        } else if (func_150A29C8(D_800C3E78, 0x400E) == 0) {
            var_v0 = 0xA;
        } else if (func_150A29C8(D_800C3E78, 0x400D) == 0) {
            var_v0 = 9;
        } else {
            var_v0 = 6;
        }
        sp1C = func_15083E0C(var_v0 & 0xFF);
    }
        break;
    case 0x2B:
        sp1C = func_15083E0C(0x12);
        break;
    case 0x41: {
        s32 var_v0;

        if (func_150A29C8(D_800C3E78, 0x401F) == 0) {
            var_v0 = 0x1B;
        } else {
            var_v0 = 0x1A;
        }
        sp1C = func_15083E0C(var_v0 & 0xFF);
    }
        break;
    }
    if (sp1C != -1) {
        func_150611E8((u8 *)arg0, sp1C);
    }
}
typedef struct Game83300AnimationPhase {
    u16 duration;
    u8 speed;
    u8 flags;
} Game83300AnimationPhase;

typedef struct Game83300AnimationRecord {
    u8 kind;
    u8 pad1[3];
    s32 sound;
    u8 unk_8;
    u8 pad9;
    Game83300AnimationPhase phases[3];
    u8 pad16[2];
} Game83300AnimationRecord;

/*
 * This unit's .data from 0x800860C0 to 0x80086100: three six-entry tables func_1505959C
 * indexes by its selection (the animation and rate passed to func_1505E650 and the value
 * passed to func_1505E7CC), then the four morph offsets of func_15061B4C, defined below.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 D_800860C0[6] = { 0xD5, 0x114, 0x17, 0x288, 0x34, 0x1FA };
f32 D_800860CC[6] = { 3.0f, 1.0f, 1.0f, 1.0f, 1.5f, 1.0f };
u16 D_800860E4[6] = { 0xD, 0xD, 0x39, 0xD, 0xD, 0xD };
extern void *D_800D1588[];
s32 func_1505A630(f32, f32, s32);
u32 func_1505E7CC(s32, void *);
void func_1505E874(s32, void *);

void func_1505959C(void *arg0, s32 arg1, void *arg2) {
    Game83300Actor *other;
    Game83300AnimationRecord *animations;
    s32 selection;

    *(u32 *)((u8 *)arg0 + 0xF8) &= 0xFF7FFFFF;
    *((u8 *)arg0 + 0x13D) = arg1 + 0x64;
    *(u16 *)((u8 *)arg0 + 0x21C) = 0;
    other = (Game83300Actor *)((u8 *)&D_800CC2D0 + arg1 * 0x32C);
    *(f32 *)((u8 *)arg0 + 0x24) = 4.0f;
    *(u32 *)((u8 *)arg0 + 0x25C) &= ~8;
    other->unk_83 = 0xFF;
    other->unk_89 = 0xFF;
    arg2 = (void *)(u32)*((u8 *)arg0 + 4);
    selection = 0;
    if ((u32)arg2 == 0x57) selection = 1;
    if (other->modelIndex == 0x9B) selection = 2;
    if ((u32)arg2 == 0x5E) selection = 3;
    if ((u32)arg2 == 0x3C) {
        other->unk_13C = 0;
        selection = 4;
        *(u16 *)((u8 *)other + 0x76) = func_1505A630(
            *(f32 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)other + 0x14),
            *(f32 *)((u8 *)other + 0x1C) - *(f32 *)((u8 *)arg0 + 0x1C), 0);
    }
    arg2 = (void *)(u32)*((u8 *)arg0 + 4);
    if ((u32)arg2 == 0x89) selection = 5;
    func_1505E650(other, D_800860C0[selection], D_800860CC[selection],
        0.0f, 0.0f, 0.0f, 0);
    *((u8 *)arg0 + 0x104) = 0xFE;
    *((u8 *)arg0 + 0x105) = 0;
    *((u8 *)arg0 + 0x106) = func_1505E7CC(D_800860E4[selection], arg0);
    *(u16 *)((u8 *)arg0 + 0x84) = 0xFFFF;
    func_1505E874(D_800C3E78, arg0);
    if (D_800D1588[*((u8 *)arg0 + 4)] != 0) {
        animations = *(Game83300AnimationRecord **)((u8 *)D_800D1588[*((u8 *)arg0 + 4)] - 8);
        if (animations != 0 && (animations[*((u8 *)arg0 + 0x106)].phases[2].flags & 2)) {
            *(u16 *)((u8 *)arg0 + 0x7A) = *(u16 *)((u8 *)other + 0x7A);
        }
        if (animations == 0 || !(animations[*((u8 *)arg0 + 0x106)].phases[2].flags & 1)) {
            *((u8 *)arg0 + 0x13E) = (s32)(*(u16 *)((u8 *)arg0 + 0x7A) -
                *(u16 *)((u8 *)other + 0x7A)) >> 8;
            return;
        }
        *((u8 *)arg0 + 0x13E) = 0;
        return;
    }
    *((u8 *)arg0 + 0x13E) = (s32)(*(u16 *)((u8 *)arg0 + 0x7A) -
        *(u16 *)((u8 *)other + 0x7A)) >> 8;
}
typedef struct Game83300InteractionState {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0xD];
    u8 unk27;
    u8 pad28[0x173];
    u8 unk19B;
} Game83300InteractionState;

typedef struct Game83300InteractionActor {
    s32 unk0;
    u8 unk4;
    u8 pad5[0x23];
    f32 unk28;
    u8 pad2C[0x10];
    f32 unk3C;
    u8 pad40[0x49];
    u8 unk89;
    u8 pad8A[0x7A];
    u8 unk104;
    u8 pad105[0x22];
    u8 unk127;
    u8 unk128;
    u8 pad129[0x13];
    u8 unk13C;
    u8 unk13D;
    u8 pad13E[0x8C];
    u8 unk1CA;
    u8 pad1CB[0x91];
    s32 unk25C;
    u8 pad260[0xBC];
    Game83300InteractionState *unk31C;
    u8 pad320[0xC];
} Game83300InteractionActor;

extern s8 D_8008FD8C;
extern s32 D_800CC268;
void func_1505959C(void *, s32, void *);

void func_150597FC(struct127 *arg0)
{
  s32 i;
  struct126 *temp_a2;
  struct127 *new_var;
  s32 new_var2;
  struct127 *temp;
  u8 temp_v1;
  s32 one;
  one = 1;
  new_var2 = D_800CC268;
  for (i = 0; i < D_8008FD8C; i++)
  {
    temp = (struct127 *)((u8 *)&D_800CC2D0 + i * 0x32C);
    if (((((((1 << i) & new_var2) && (temp->unk13C == 0)) && (temp->disable_run == 0)) && (temp->interaction_state == one)) && (temp->stunned == 0)) && (temp->unk127 != 0xFF))
    {
      break;
    }
  }

  if (i != D_8008FD8C)
  {
    temp = (struct127 *)((u8 *)&D_800CC2D0 + i * 0x32C);
    if (temp->unk13C == 0)
    {
      temp_a2 = temp->unk31C;
      if ((((((((((temp_a2->unk27 == 0) && (temp->health != 0)) && (arg0->unk13D == (one * 0))) && (((arg0->stunned != 0) || (arg0->unk25C & 0x1000)) || (arg0->id == 0x57))) && (arg0->unk28 == 0.0f)) && (temp->unk28 == 0.0f)) && (arg0->unk25C & 8)) && (temp_a2->unk19B == 0)) && (((temp_v1 = arg0->id, temp_v1 != 0xA9)) || ((*((u8 *) (&temp->pad128))) == 0))) && ((temp_v1 != 0xA8) || ((*((u8 *) (&temp->pad128))) != 0)))
      {
        if (temp_v1)
        {
        }
        (new_var = temp)->unk13C = D_800C3E78 + 0x64;
        new_var->xz_velocity = 0.0f;
        *((s16 *) (((u8 *) temp_a2) + 0x18)) = 0;
        func_1505959C(arg0, i, temp_a2);
      }
    }
  }
}
extern s16 D_800CC264;

u8 func_150599C8(Game83300State585F0 *arg0, u8 arg1, u16 arg2) {
    s32 limit;
    s16 diff;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    limit = ((arg1 << 8) + arg0->field1E8) * D_800CC264 / 100;
    diff = arg2 - arg0->angle7A;
    if (arg0->field1EA != 0) {
        range = arg0->field1EA * D_800CC264 / 100;
        hi = arg0->field1EC + range;
        lo = arg0->field1EC - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < limit) {
        limit = diff;
    }
    if (!(arg0->flagsF4 & 1) && arg0->field80 != 0) {
        if (sign < 0) {
            arg0->angle7A = arg0->angle7A - limit;
        } else {
            arg0->angle7A = arg0->angle7A + limit;
        }
    }
    return diff >> 8;
}

extern s16 D_800CC264;

s32 func_15059B54(void *arg0, u16 arg1) {
    s16 diff;
    s16 mag;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    diff = *(u16 *)((u8 *)arg0 + 0x78) - *(u16 *)((u8 *)arg0 + 0x76);
    mag = diff;
    if (diff < 0) {
        mag = diff ^ 0xFFFF;
    }
    if (*(u16 *)((u8 *)arg0 + 0x1EA) != 0) {
        range = *(u16 *)((u8 *)arg0 + 0x1EA) * D_800CC264 / 100;
        hi = *(u16 *)((u8 *)arg0 + 0x1EC) + range;
        lo = *(u16 *)((u8 *)arg0 + 0x1EC) - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < arg1) {
        arg1 = diff;
    }
    if (!(*(s32 *)((u8 *)arg0 + 0xF4) & 1)) {
        if (sign < 0) {
            *(u16 *)((u8 *)arg0 + 0x76) = *(u16 *)((u8 *)arg0 + 0x76) - arg1;
            *(u16 *)((u8 *)arg0 + 0x1EC) = -arg1;
        } else {
            *(u16 *)((u8 *)arg0 + 0x76) = *(u16 *)((u8 *)arg0 + 0x76) + arg1;
            *(u16 *)((u8 *)arg0 + 0x1EC) = arg1;
        }
    }
    return (mag >> 8) & 0xFF;
}
typedef struct Game83300Point {
    f32 values[3];
} Game83300Point;

typedef struct Game83300Triangle {
    Game83300Point vertices[3];
} Game83300Triangle;

void func_15049350(Game83300Triangle);
extern s32 D_800D1548;
extern f32 D_800CC210;
extern f32 D_800CC214;
extern f32 D_800CC218;
extern f32 D_800D1550;

void func_15059C84(void *arg0) {
    f32 x;
    f32 z;
    f32 y;
    f32 vertical;
    u16 angle;
    Game83300Triangle triangle;
    f32 speed;
    s32 i;
    f32 length;
    f32 scale;

    speed = *(f32 *)((u8 *)arg0 + 0x3C);
    angle = *(u16 *)((u8 *)arg0 + 0x76);
    if (D_800D1548 == 1) {
        return;
    }
    if (*((u8 *)arg0 + 0x1FC) & 8) {
        *((u8 *)arg0 + 0x1FC) &= ~8;
        return;
    }
    if (*((u8 *)arg0 + 0x127) != 0xFF) {
        if (*(s16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x46) > 0) {
            angle += *(u16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x10);
            *(u16 *)((u8 *)arg0 + 0x7A) = angle;
        }
    }
    if (*(f32 *)((u8 *)arg0 + 0x3C) < 1.0f && *(f32 *)((u8 *)arg0 + 0x3C) >= 0.0f &&
        !(*((u8 *)arg0 + 0x1FC) & 1)) {
        if (*((u8 *)arg0 + 0x7E) < 0xFA) {
            *((u8 *)arg0 + 0x7E) += 1;
        }
        if (*(f32 *)((u8 *)arg0 + 0x164) == 0.0f && *(f32 *)((u8 *)arg0 + 0x168) == 0.0f &&
            *(f32 *)((u8 *)arg0 + 0x16C) == 0.0f && *(f32 *)((u8 *)arg0 + 0x170) == 0.0f) {
            *(f32 *)((u8 *)arg0 + 0x1F4) = 0.0f;
            return;
        }
    } else {
        *((u8 *)arg0 + 0x7E) = 0;
    }
    if ((*((u8 *)arg0 + 0xAD) != 0 && (*(u8 **)((u8 *)arg0 + 0x31C) == NULL ||
                                        *(*(u8 **)((u8 *)arg0 + 0x31C) + 0x21) == 0)) ||
        (*(u16 *)((u8 *)arg0 + 0x22C) & 8)) {
        x = *(f32 *)((u8 *)arg0 + 0xB8);
        if (x > 90.0f) {
            x = 90.0f;
        } else if (x < -90.0f) {
            x = -90.0f;
        }
    } else {
        x = 0.0f;
    }
    if (*((u8 *)arg0 + 0x1FC) & 1) {
        *((u8 *)arg0 + 0x1FC) &= ~1;
        if (D_800D1550) {
            speed = 2.0f * (*(f32 *)((u8 *)arg0 + 0x14C) * *(f32 *)((u8 *)arg0 + 0x1F4) / D_800D1550);
        }
        *(f32 *)((u8 *)arg0 + 0x1F4) = *(f32 *)((u8 *)arg0 + 0x3C);
        angle = *(u16 *)((u8 *)arg0 + 0x7A);
    }
    *(f32 *)((u8 *)arg0 + 0x1F4) = speed;
    func_1505A184(angle, speed, x, &x, &z, &y);
    x += *(f32 *)((u8 *)arg0 + 0x164) + *(f32 *)((u8 *)arg0 + 0x16C);
    z += *(f32 *)((u8 *)arg0 + 0x168) + *(f32 *)((u8 *)arg0 + 0x170);
    if (*((u8 *)arg0 + 0xAD) == 0xA) {
        y = 0.0f;
    }
    if ((*(s32 *)arg0 != 1 || *(*(u8 **)((u8 *)arg0 + 0x31C) + 0x4F) == 0) &&
        *(f32 *)((u8 *)arg0 + 0x28) <= 0.0f && *((u8 *)arg0 + 0xAD) == 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x22C) & 8)) {
        for (i = 0; i < 3; i++) {
            triangle.vertices[i].values[0] = *(s16 *)((u8 *)arg0 + 0x18C + i * 6);
            triangle.vertices[i].values[1] = *(s16 *)((u8 *)arg0 + 0x18E + i * 6);
            triangle.vertices[i].values[2] = *(s16 *)((u8 *)arg0 + 0x190 + i * 6);
        }
        func_15049350(triangle);
        if (D_800CC214 != 0.0f) {
            vertical = (-D_800CC210 * x - D_800CC218 * z) / D_800CC214;
            if (vertical > 4.0f || *(s32 *)arg0 != 1 ||
                *(*(u8 **)((u8 *)arg0 + 0x31C) + 0x4E) != 2) {
                length = sqrtf(x * x + z * z + vertical * vertical);
                if (length != 0.0f) {
                    scale = sqrtf(x * x + z * z);
                    x = x * scale / length;
                    y = vertical * scale / length;
                    z = z * scale / length;
                }
            }
        }
    }
    x *= D_800D1550;
    z *= D_800D1550;
    y *= D_800D1550;
    *(f32 *)((u8 *)arg0 + 0x14) += x;
    *(f32 *)((u8 *)arg0 + 0x1C) += z;
    *(f32 *)((u8 *)arg0 + 0x18) += y;
}
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
extern f32 D_800994B8;
extern f32 D_800994BC;

void func_1505A184(u16 arg0, register f32 arg1, f32 arg2, f32 *arg3,
    f32 *arg4, f32 *arg5) {
    f32 sine;
    f32 cosine;
    f32 height;
    register f32 angle;

    arg1 *= 0.5f;
    arg2 *= D_800994B8;
    height = func_150AD78C(arg2) * -arg1;
    *arg5 = height;
    arg1 = func_150AD780(arg2) * arg1;
    angle = (f32)arg0 * D_800994BC;
    sine = func_150AD780(angle);
    cosine = -func_150AD78C(angle);
    *arg3 = sine * arg1;
    *arg4 = cosine * arg1;
}
extern f32 D_800D1550;

void func_1505A250(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4) {
    f32 dx;
    f32 dy;
    f32 length;
    f32 stepX;
    f32 stepY;

    dx = arg0 - *arg3;
    dy = arg1 - *arg4;
    if ((dx != 0.0f) || (dy != 0.0f)) {
        length = sqrtf((dx * dx) + (dy * dy));
        arg2 *= D_800D1550;
        stepX = fabsf((dx / length) * arg2);
        stepY = fabsf((dy / length) * arg2);
        if (dx >= 0.0f) {
            *arg3 += stepX;
            if (arg0 < *arg3) {
                *arg3 = arg0;
            }
        } else {
            *arg3 -= stepX;
            if (*arg3 < arg0) {
                *arg3 = arg0;
            }
        }
        if (dy >= 0.0f) {
            *arg4 += stepY;
            if (arg1 < *arg4) {
                *arg4 = arg1;
            }
        } else {
            *arg4 -= stepY;
            if (*arg4 < arg1) {
                *arg4 = arg1;
            }
        }
    }
}
extern f32 D_800994C0;
extern f32 D_800994C4;
extern f32 D_800994C8;
extern f32 D_800994CC;
extern f32 D_800994D0;
extern u8 D_800CC27C;

void func_1505A3A8(f32 arg0, void *arg1, f32 arg2, f32 arg3, u8 arg4) {
    Game83300State585F0 *actor = arg1;
    u8 temp_v0;
    // RULE-EXCEPTION: once-used copy, the reference scales arg2 in $f20 (0x1505A3C8 mul.s $f20) before arg3 in $f14 (0x1505A3D0 mul.s $f14); scaling both in place scores 165 (20 with arg3 first), an unused decel 165, copying arg2 instead 165
    f32 decel = arg3;

    arg2 *= D_800D1550;
    arg3 = decel * D_800D1550;
    if ((D_800CC27C != 0) && (actor->field28 < 5.0f) && (actor->kind != 0x1E)) {
        arg2 = 0.0f;
    }
    if (actor->kind == 1) {
        if (actor->modeAD != 0) {
            arg3 *= D_800994C0;
            arg2 = 2.0f;
        }
        if (actor->unk_A8 != 0) {
            arg3 *= 0.25f;
        }
        temp_v0 = actor->field81;
        if (temp_v0 != 0) {
            if (temp_v0 & 0x40) {
                if (temp_v0 & 0x20) {
                    arg3 = 0.0f;
                } else {
                    arg3 = D_800994C4;
                }
            } else {
                arg3 *= D_800994C8;
                if ((s32) arg4 >= 0x2E) {
                    arg2 *= 0.5f;
                }
                if ((s32) arg4 >= 0x5B) {
                    arg0 *= 0.5f;
                }
            }
        }
        if (actor->unk_AE != 0) {
            arg3 *= D_800994CC;
        }
    }
    if (arg0 < 0.0f) {
        if (actor->field3C > 0.0f) {
            arg3 += arg2;
        } else {
            arg3 = arg2;
        }
    } else if (actor->field3C < 0.0f) {
        arg2 += arg3;
    }
    if (arg0 < actor->field3C) {
        actor->field3C -= arg3;
        if (actor->field3C < arg0) {
            actor->field3C = arg0;
        }
    } else {
        if ((arg0 - 1.0f) < actor->field3C) {
            arg2 *= D_800994D0;
        }
        actor->field3C += arg2;
        if (arg0 < actor->field3C) {
            actor->field3C = arg0;
        }
    }
}
extern f32 D_800994D4;

f32 func_1505A5CC(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 result;

    temp_fv1 = (f32) *(s8 *)((u8 *)arg0 + 2);
    temp_fa0 = (f32) *(s8 *)((u8 *)arg0 + 3);
    /* The result-to-clamp handoff keeps IDO's scale and clamp FP registers. */
    result = sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) * D_800994D4;
    temp_fv1 = result;
    if (temp_fv1 > 35.0f) {
        temp_fv1 = 35.0f;
    }
    return temp_fv1;
}
f32 func_150484A0(f32, f32);
extern f32 D_800994D8;

s32 func_1505A630(f32 arg0, f32 arg1, s32 arg2) {
    return ((u16)(u32)(func_150484A0(-arg0, arg1) * D_800994D8) + 0x4000) & 0xFFFF;
}
f32 func_1505A6F8(void *arg0, void *arg1) {
    f32 temp_fa0;
    f32 temp_fv1;

    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)arg1 + 0x14);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x1C) - *(f32 *)((u8 *)arg1 + 0x1C);
    temp_fv1 *= temp_fv1;
    temp_fa0 *= temp_fa0;
    return sqrtf(temp_fv1 + temp_fa0);
}
f32 func_1505A72C(void *arg0, void *arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;

    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)arg1 + 0x14);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x1C) - *(f32 *)((u8 *)arg1 + 0x1C);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x18) - *(f32 *)((u8 *)arg1 + 0x18);
    temp_fv1 *= temp_fv1;
    temp_fa0 *= temp_fa0;
    temp_fa1 *= temp_fa1;
    return sqrtf(temp_fv1 + temp_fa0 + temp_fa1);
}
extern f32 D_800994DC;
extern f32 D_800994E0;
extern f32 D_800994E4;

void func_1505A770(void *arg0) {
    f32 velocity;
    f32 decrement;
    s32 count;
    s32 i;

    if ((*(f32 *)((u8 *)arg0 + 0x28) != 0.0f) ||
        (velocity = *(f32 *)((u8 *)arg0 + 0x20), velocity > 0.0f)) {
        decrement = *(f32 *)((u8 *)arg0 + 0x24) * 0.1f;
        count = (s32)(D_800D1550 / 0.1f);
        for (i = 0; i < count; i++) {
            *(f32 *)((u8 *)arg0 + 0x20) -= decrement;
            *(f32 *)((u8 *)arg0 + 0x18) +=
                *(f32 *)((u8 *)arg0 + 0x20) * 0.05f;
        }
        if (*(f32 *)((u8 *)arg0 + 0x20) < -500.0f) {
            *(f32 *)((u8 *)arg0 + 0x20) = -500.0f;
        }
    } else {
        *(f32 *)((u8 *)arg0 + 0x20) = velocity -
            (*(f32 *)((u8 *)arg0 + 0x24) * D_800D1550);
        velocity = *(f32 *)((u8 *)arg0 + 0x20); *(f32 *)((u8 *)arg0 + 0x18) += velocity * D_800D1550 * 0.5f;
        if (velocity < -500.0f) {
            *(f32 *)((u8 *)arg0 + 0x20) = -500.0f;
        }
    }
}

typedef struct Game83300ActorState {
    u8 pad0[0x8];
    s16 unk_8;
    u8 padA[0xD];
    u8 unk_17;
    u8 pad18[0x2];
    u8 unk_1A;
    u8 pad1B[0x6];
    u8 unk_21;
    s8 unk_22;
    u8 pad23[0x3];
    s8 unk_26;
    u8 pad27[0x9];
    s8 unk_30;
    u8 unk_31;
    u8 pad32[0x4];
    u8 unk_36;
    u8 pad37[0x5];
    s8 unk_3C;
    u8 pad3D[0x9];
    s16 unk_46;
    u8 pad48[0x4];
    u16 unk_4C;
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50;
    u8 unk_51;
    u8 pad52;
    u8 unk_53;
    u8 unk_54;
    s8 unk_55;
    u8 pad56;
    u8 unk_57;
    s8 unk_58;
    u8 pad59[0xF];
    u16 unk_68;
    u8 pad6A;
    u8 unk_6B;
    u8 pad6C[0xC];
    u8 unk_78;
    u8 pad79[0x2];
    u8 unk_7B;
    u8 pad7C[0x8];
    u8 unk_84;
    u8 unk_85[0x10];
    u8 unk_95;
    u8 pad96;
    s8 unk_97;
    u8 unk_98;
    u8 pad99[0x7B];
    s16 unk_114;
    u8 pad116[0x4];
    u8 unk_11A;
    u8 pad11B[5];
    u8 unk_120;
    u8 pad121[0x76];
    u8 unk_197;
    u8 pad198[0x14];
    s8 unk_1AC;
} Game83300ActorState;

typedef struct {
    u8 pad_0[0x318];
    void *field_318;
} Game83300DispatchState;

void func_15055C88(u8 *);
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1507CD64(void *, s32);
void func_15060B70(u16, s32);
void func_15060A9C(s32, Game83300DispatchState *);
void func_1513783C(void *, u8, s32);
extern u8 D_800CC27C;

void func_1505A9AC(Game83300Actor *actor, f32 floor) {
    f32 drop;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x70 that no instruction touches; without this local the frame is 0x70 not 0x78 (score 238)
    f32 groundOffset = 34.0f;
    u8 landing = 0;
    u8 resetFlags = 1;

    drop = actor->unk_18 - floor;
    if (actor->unk_31C->unk_4F != 0) {
        if (drop < 0.0f) {
            actor->unk_1CC = floor;
            drop = 0.0f;
        }
        actor->vertical = drop;
        // RULE-EXCEPTION: reuse, drop holds the second height above ground too (sub.s $fv1 at 0x1505AA28 as at 0x1505A9E0); a separate local scores 215
        drop = actor->unk_18 - (actor->unk_118 - groundOffset);
        if (drop < 70.0f && actor->unk_20 < 18.0f) {
            if (actor->unk_20 > -25.0f) {
                actor->unk_31C->unk_4F = 2;
            }
            if (drop < 0.0f) {
                if (actor->unk_20 < -12.0f) {
                    actor->unk_81 = 0;
                    if (actor->unk_20 < -25.0f) {
                        actor->speed *= 0.4f;
                        actor->unk_20 = -30.0f;
                    }
                    actor->unk_20 *= 0.85f;
                }
                actor->unk_24 = -1.9f;
                return;
            }
            if (actor->unk_20 > 10.0f && actor->unk_20 < 25.0f) {
                actor->unk_20 = 10.0f;
            }
            actor->unk_24 = 2.2f;
        }
        return;
    }
    if (actor->unk_65 != 0) {
        if (drop < 0.0f) {
            actor->unk_1CC = floor;
            drop = 0.0f;
            actor->unk_18 = floor;
        }
        actor->vertical = drop;
    } else {
        if (drop < 0.0f) {
            f32 fallLimit;
            f32 minFall = 600.0f;
            u8 recoil;
            u8 turn;

            recoil = 0;
            if (actor->unk_AD == 0) {
                actor->unk_137 = 0;
                actor->unk_24 = 5.0f;
            }
            if (actor->unk_AD == 0) {
                actor->unk_31C->unk_55 = 4;
            }
            if (actor->vertical > 0.0f) {
                actor->unk_31C->unk_51 = 1;
                actor->unk_31C->unk_31 = 0;
            }
            actor->unk_100 &= 0xFD;
            if ((((u32)actor->unk_184 >> 12) & 0xF) == 1) {
                if (D_800BE9F0 == 0x14) {
                    func_1513783C(actor, 0xFF, 1);
                    func_1507CD64(actor, 8);
                    return;
                }
                func_15055C88((u8 *)actor);
                return;
            }
            // RULE-EXCEPTION: interchangeable, this switch and those on unk_A9 and type emit the same code as if/else but add uopt blocks,
            // which orders the 0.0f and -25.0f registers ($fa1/$fa0 at 0x1505A9EC and 0x1505AA58); any one of them as an if scores 240
            switch (D_800BE9F0) {
                case 0x43:
                    fallLimit = 1000.0f;
                    break;
                default:
                    fallLimit = minFall * 3.0f;
                    break;
            }
            if (actor->unk_1CC - actor->unk_18 > minFall) {
                if (actor->unk_31C->unk_120 == 0 && actor->unk_31C->unk_78 != 1) {
                    s32 landed;
                    s32 animation;
                    s32 kind;
                    f32 rate;
                    s32 retry;

                    rate = 1.3f;
                    actor->unk_31C->unk_95 = 0;
                    actor->unk_31C->unk_51 = 2;
                    landed = 0;
                    kind = 0;
                    retry = 0;
                    animation = 0x30;
                    if (D_800BE9F0 != 0x29) {
                        // RULE-EXCEPTION: mask, the reference masks the comparison result (xori, sltiu, andi 0x1F at 0x1505AD24)
                        if ((((u32)actor->unk_184 >> 12) & 0xF) == 2 || ((actor->unk_184 == 0x13) & 0x1F)) {
                            animation = 0xC8;
                            func_15060B70(0x1B8, (s32)actor);
                            rate = 1.0f;
                        } else {
                            if (actor->unk_1CA != 0) {
                                if (actor->unk_31C->unk_78 == 0x21) {
                                    kind = 1;
                                }
                                if (actor->modelIndex == 0x75) {
                                    kind |= 2;
                                }
                            }
                            if (actor->unk_1CC < 90000.0f && fallLimit < actor->unk_1CC - actor->unk_18) {
                                if (!(kind & 2)) {
                                    actor->unk_1CA = 0;
                                    if ((actor->unk_184 & 0x1F) != 0xE) {
                                        func_1513783C(actor, 0xFF, 1);
                                        landed = 1;
                                    }
                                } else {
                                    retry = 1;
                                    if (actor->unk_1CA != 0) {
                                        actor->unk_1CA = actor->unk_1CA - 1;
                                    }
                                }
                            }
                            if (kind == 0) {
                                actor->unk_104 = 8;
                                if (actor->unk_1CA != 0) {
                                    actor->unk_1CA = actor->unk_1CA - 1;
                                }
                            }
                            if (kind & 1) {
                                rate = 1.0f;
                                animation = 0x19D;
                            } else if (kind & 2) {
                                if (retry) {
                                    animation = 0x27;
                                } else {
                                    animation = 9;
                                }
                            } else if (actor->unk_1CA != 0) {
                                animation = 0x27;
                            }
                            if (animation == 0x27 && actor->unk_31C->unk_78 == 0x25) {
                                animation = 0x1AA;
                            }
                        }
                    }
                    if (!landed) {
                        func_1505E650(actor, animation, rate, 2.0f, 6.0f, 0.0f, 0);
                    }
                    actor->unk_104 = 0;
                    actor->unk_83 = 0xFF;
                    actor->unk_89 = 0xFE;
                    if (kind != 0) {
                        actor->unk_228 = 10;
                    } else {
                        actor->unk_228 = 30;
                    }
                    actor->vertical = 0.0f;
                    actor->unk_76 = actor->unk_7A;
                    actor->unk_100 &= 0x8B;
                    actor->unk_18 = floor;
                    actor->unk_A9 = 0;
                    actor->unk_20 = -4.0f;
                    actor->unk_1CC = floor;
                    if (!landed) {
                        func_15174690(D_800C3E78, 0, 0x1F, 0, 0x199, 4, 0xAA, 0xFF, 0);
                        return;
                    }
                    func_1507CD64(actor, 8);
                    return;
                }
            }
            actor->unk_1CC = floor;
            if (actor->unk_AD != 0) {
                actor->unk_18 = floor;
                actor->vertical = 0.0f;
                return;
            }
            if (actor->unk_104 == 0) {
                if (actor->unk_7F == 0 && actor->speed < 9.0f) {
                    actor->unk_76 = actor->unk_7A;
                }
                turn = (actor->unk_76 - actor->unk_7A) >> 8;
                if (turn > 0x80) {
                    turn = -turn;
                }
                if (actor->unk_7F == 0 && turn < 0x50) {
                    actor->unk_7F = 10;
                }
                switch (actor->unk_A9) {
                    case 2: {
                        u8 woken;
                        Game83300AiActor *partner;

                        woken = 0;
                        if (actor->unk_274 != 0) {
                            partner = &AI_ACTORS[actor->unk_274 - 1];
                            if (partner->unk_24C != 0) {
                                woken = 1;
                                partner->unk_218 = 0;
                                partner->unk_232 = partner->unk_24C;
                            }
                        }
                        actor->speed = 0.0f;
                        actor->unk_83 = 0xFF;
                        recoil = 0xFF;
                        func_1505E650(actor, 0x4B, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                        if (D_800C3E78 < 4) {
                            actor->unk_31C->unk_57 = 1;
                        }
                        if (!woken) {
                            func_15060A9C(0x19, (Game83300DispatchState *)actor);
                        }
                    } break;
                    default: {
                        u32 type;
                        s32 animation;

                        animation = 0;
                        if ((s32)actor->vertical > 0) {
                            if (actor->unk_31C->unk_11A != 1 && actor->unk_31C->unk_11A != 3 && actor->unk_31C->unk_4E == 0 &&
                                ((actor->unk_100 & 0x10) ||
                                 (!(actor->unk_100 & 8) &&
                                  ((actor->unk_44 == 0.0f && actor->unk_A8 == 0) || (actor->unk_100 & 4))))) {
                                if (actor->unk_100 & 0x10) {
                                    actor->unk_83 = 8;
                                    if (!(actor->unk_100 & 0x40)) {
                                        actor->speed = 0.0f;
                                        actor->unk_83 = 0xD;
                                        recoil = 5;
                                    }
                                } else if (actor->unk_100 & 4) {
                                    actor->speed *= 0.7f;
                                    actor->unk_83 = 0x14;
                                } else {
                                    actor->speed = 0.0f;
                                    actor->unk_83 = 0x10;
                                }
                                if (actor->unk_31C->unk_78 == 0x21) {
                                    animation = 0x19D;
                                } else if (actor->unk_31C->unk_78 == 0x25) {
                                    animation = 0xD8;
                                } else {
                                    animation = 0x36;
                                }
                            }
                        }
                        if (actor->field_84 == 0x3B || actor->field_84 == 0x3C) {
                            type = actor->unk_184 & 0x1F;
                            recoil = 0xFE;
                            resetFlags = 0;
                            actor->unk_83 = 0xFF;
                            if (type == 0xA || type == 0xB || type == 0xC || type == 0xF || type == 0x13) {
                                animation = 0xC8;
                                func_15060B70(0x1B8, (s32)actor);
                            } else {
                                switch (type) {
                                    case 1:
                                    case 2:
                                    case 7:
                                    case 0x11:
                                        animation = 0xC8;
                                        func_15060B70(0xA7, (s32)actor);
                                        break;
                                    default:
                                        animation = 0x27;
                                        func_15060B70(0xA7, (s32)actor);
                                        break;
                                }
                            }
                        }
                        if (animation != 0 && !(actor->unk_100 & 0x20)) {
                            func_1505E650(actor, animation, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                        }
                        if (!(actor->unk_100 & 0x80)) {
                            actor->unk_100 = 1;
                        }
                        if (!resetFlags) {
                            actor->unk_100 = 0x90;
                        }
                    } break;
                }
                if (actor->vertical > 0.0f && !(actor->unk_100 & 8)) {
                    if (D_800CC27C != 0) {
                        if (actor->speed > 20.0f) {
                            actor->speed = 20.0f;
                        }
                    } else if (actor->unk_110 == 0) {
                        actor->unk_164 = 0.0f;
                        actor->unk_168 = 0.0f;
                    }
                    actor->unk_89 = recoil;
                    if (actor->unk_31C->unk_4E == 1 && actor->unk_20 < -10.0f) {
                        landing = 2;
                    }
                }
                actor->unk_A9 = 0;
            }
            if (!(actor->unk_100 & 8)) {
                drop = 0.0f;
            } else {
                drop = 0.1f;
            }
            actor->unk_18 = floor;
            if (actor->unk_104 == 0 && !(landing & 2)) {
                actor->unk_20 = -4.0f;
            } else {
                if (actor->unk_F4 & 0x80) {
                    actor->unk_20 = -20.0f;
                } else if (actor->unk_20 > -10.0f) {
                    actor->unk_20 = 0.0f;
                } else {
                    actor->unk_20 *= -0.5f;
                    if (actor->unk_20 > 28.0f) {
                        actor->unk_20 = 28.0f;
                    }
                }
                if (actor->unk_109 != 0) {
                    actor->speed *= 0.6f;
                }
            }
            actor->unk_81 = 0;
            if (actor->unk_7F < 250) {
                actor->unk_7F = actor->unk_7F + 1;
            }
            actor->unk_100 &= 0x9F;
        } else if (drop < 1.0f && actor->vertical > 0.0f) {
            drop = 1.0f;
        }
        if (drop > 20.0f) {
            actor->unk_7F = 0;
        }
        if (actor->unk_AD != 0) {
            actor->unk_1CC = actor->unk_18;
        }
        actor->vertical = drop;
    }
}

void func_1506E5FC(void);
extern f32 D_8009950C;
extern f32 D_80099510;
extern f32 D_80099514;
extern void *D_800B0DF0;
extern s32 D_800D1580;

void func_1505B5F8(u8 *arg0, f32 arg1) {
    f32 previousSpeed;
    f32 height;
    f32 factor;
    f32 speed;
    s32 count;
    s32 remaining;
    s32 step;
    s32 sound;
    u8 *owner;

    previousSpeed = *(f32 *)(arg0 + 0x28);
    if (!(*(s32 *)(arg0 + 0xF8) & 0x8000)) {
        if (arg0[0x252] != 0 && (f32)(arg0[0x253] * 8) < *(f32 *)(arg0 + 0x1CC) - *(f32 *)(arg0 + 0x18) &&
            arg0[0x104] == 0) {
            count = arg0[0x252];
            arg0[0x104] = 0xFE;
            arg0[0x105] = 0;
            arg0[0x106] = func_1505E7CC(count, arg0);
            *(s16 *)(arg0 + 0x84) = 0xFF;
            func_1505E874(D_800C3E78, arg0);
            *(f32 *)(arg0 + 0x18) = *(f32 *)(arg0 + 0x30);
        }
        height = *(f32 *)(arg0 + 0x18);
        *(f32 *)(arg0 + 0x28) = height - arg1;
        if (height <= arg1) {
            *(s32 *)(arg0 + 0xF4) |= 0x8000;
            step = ((u8 *)D_800B0DF0)[0x13];
            if (step != 0 && previousSpeed != 0.0f) {
                func_15174690(D_800C3E78, 0, 0x1000 / step, 0, 0x199, 4, 0xAA, 0xFF, 0);
            }
            *(f32 *)(arg0 + 0x18) = arg1;
            *(f32 *)(arg0 + 0x28) = 0.0f;
            if (arg0[0x104] != 0 || !(*(s32 *)(arg0 + 0xF8) & 0x10000)) {
                if (*(s32 *)arg0 == 1) {
                    if (*(f32 *)(arg0 + 0x20) < -6.0f) {
                        *(f32 *)(arg0 + 0x20) = -6.0f;
                    }
                } else {
                    if (*(f32 *)(arg0 + 0x1CC) - *(f32 *)(arg0 + 0x18) > 450.0f) {
                        remaining = arg0[0x1CA];
                        if (remaining > 0) {
                            owner = *(u8 **)(arg0 + 0x144);
                            if (owner != NULL && !(owner[0xE] & 0x80)) {
                                arg0[0x1CA] = remaining - 1;
                            }
                        }
                    }
                    *(f32 *)(arg0 + 0x1CC) = arg1;
                    if (arg0[0x104] == 0 && (speed = *(f32 *)(arg0 + 0x24)) > 0.5f) {
                        if ((*(s32 *)(arg0 + 0xF8) & 0x800) && previousSpeed != 0.0f &&
                            *(f32 *)(arg0 + 0x20) < -4.0f * speed * D_800D1550) {
                            sound = *(s32 *)(arg0 + 0x2CC);
                            factor = (f32)(s8)arg0[0x2CB] * D_8009950C;
                            *(f32 *)(arg0 + 0x20) = (0.0f - *(f32 *)(arg0 + 0x20)) * factor;
                            if (sound != 0 && *(f32 *)(arg0 + 0x20) > 5.0f) {
                                D_800D1580 = sound;
                                func_1506E5FC();
                            }
                        } else if (*(s32 *)arg0 != 7) {
                            *(f32 *)(arg0 + 0x20) = -4.0f * D_800D1550;
                        }
                    } else {
                        if (*(s32 *)(arg0 + 0xF4) & 0x80) {
                            *(f32 *)(arg0 + 0x20) = -4.0f;
                        } else if (previousSpeed == 0.0f ||
                                   -1.5f * *(f32 *)(arg0 + 0x24) * D_800D1550 < *(f32 *)(arg0 + 0x20)) {
                            *(f32 *)(arg0 + 0x20) = 0.0f;
                        } else {
                            factor = (f32)(s8)arg0[0x2CB] * D_80099510;
                            *(f32 *)(arg0 + 0x20) = (0.0f - *(f32 *)(arg0 + 0x20)) * factor;
                        }
                        *(f32 *)(arg0 + 0x3C) *= D_80099514;
                    }
                }
            }
        }
    }
}
void func_10010630(u16, Game83300DispatchState *, s32, s32, s32);
typedef struct {
    u8 action;
    u8 pad1[3];
    s32 sound;
    u8 handler;
    u8 length;
    u8 width;
    u8 padB;
    s16 height;
    u8 reach;
    u8 flags;
    u8 angle;
    u8 pad11[3];
    f32 forward;
    f32 lift;
    f32 side;
    u8 field_20;
    u8 pad21;
    u8 field_22;
    u8 pad23;
    u16 traits;
    u8 pad26[2];
} Game83300Move;

typedef struct {
    void *actor;
    u8 team;
} Game83300TeamNotice;

f32 func_1506AD30(void *, f32, u8);
void func_151AE264(void *);
void func_151E5FF4(void *, void *, s32);
void func_15169070(s32, s32, s32, u8);
s32 func_1506E46C(void *, s32 *, s32);
extern void *D_800D154C;
extern void (*D_80086694[])(void *, void *, u8 *);
extern f32 D_80099518;
extern f32 D_800CC270;
extern f32 D_800CC274;
extern f32 D_800CC278;
extern u16 D_800D1582;

void func_1505B9C4(Game83300Actor *arg0, Game83300Actor *arg1, Game83300Move *arg2, Game83300Move *arg3, u8 arg4, s32 arg5, u8 arg6) {
    u8 action;
    u8 handler;
    s32 index;

    if (arg3[arg4].action & 0x80) {
        action = arg3[arg4].action & 0x7F;
    } else {
        action = arg2[arg4].action & 0x7F;
    }
    arg1->unk_10B = 0;
    if ((arg2[arg4].traits & 1) && arg1->unk_104 != 0) {
        arg6 = 0;
    }
    if (!(arg3[arg4].flags & 0x40)) {
        arg1->unk_76 = arg0->unk_76 + (arg3[arg4].angle << 8);
        if (arg2[arg4].traits & 0x10) {
            arg1->unk_76 = func_1505A630(arg1->unk_14 - arg0->unk_14,
                                                  arg0->unk_1C - arg1->unk_1C, 0);
        }
        if (arg0->modelIndex == 0x44) {
            arg1->unk_76 = 0;
        }
    }
    if ((arg2[arg4].flags | arg3[arg4].flags) & 0x20) {
        arg1->unk_10B |= 2;
    }
    arg1->unk_3A = 0;
    arg1->unk_109 = arg3[arg4].field_20;
    arg1->unk_20 = arg3[arg4].lift;
    arg1->speed = arg3[arg4].forward;
    arg1->unk_24 = arg3[arg4].side;
    arg1->unk_100 &= 0xD6;
    if ((arg3[arg4].flags & arg6) < arg1->unk_1CA) {
        arg1->unk_1CA -= arg3[arg4].flags & arg6;
    } else {
        arg1->unk_1CA = 0;
    }
    if (arg1->kind == 1) {
        void *savedActor;
        s32 savedIndex;

        savedActor = D_800D154C;
        savedIndex = D_800C3E78;
        D_800D154C = arg1;
        D_800C3E78 = arg1 - (Game83300Actor *)D_800CC2D0;
        if (((Game83300Actor *)D_800CC2D0)[D_800C3E78].unk_31C->unk_4E != 2) {
            ((Game83300Actor *)D_800CC2D0)[D_800C3E78].unk_31C->unk_4E = 0;
        }
        func_1506AD30(arg1, 800.0f, 1);
        D_800D154C = savedActor;
        D_800C3E78 = savedIndex;
        arg1->unk_F8 &= 0xFEFF7FFF;
        arg1->unk_31C->unk_95 = 0;
        arg1->unk_31C->unk_6B = 0;
        if (arg1->unk_31C->unk_98 != 0) {
            func_151AE264(arg1);
        }
        arg1->unk_31C->unk_54 = 0;
        arg1->unk_137 = 0;
        if (arg1->unk_65 != 0) {
            u8 id;
            Game83300Actor *other;
            s8 mode;

            id = arg1->unk_65 - 1;
            other = &((Game83300Actor *)D_800CC2D0)[id];
            if ((other->modelIndex != 0x8A && other->modelIndex != 0x23) || arg1->unk_1CA == 0 ||
                (D_800BE616 != 0 && arg1->unk_20 > 30.0f)) {
                mode = 0;
                if (other->modelIndex == 0x8A) {
                    mode = 1;
                }
                if (other->modelIndex == 0x23) {
                    mode = 0xA;
                }
                if (other->modelIndex == 0xC) {
                    mode = 0xF;
                }
                if (mode != 0) {
                    other->unk_232 = mode;
                    other->unk_218 = 0;
                }
                other->unk_2FC = 0;
                other->unk_13C = 0;
                arg1->unk_239 = 0;
                arg1->unk_65 = 0;
            }
        }
    }
    handler = arg3[arg4].handler;
    if (handler == 0) {
        handler = arg2[arg4].handler;
    }
    if (action != 0x27) {
        D_80086694[handler](arg0, arg1, &action);
    }
    if (D_800BE616 != 0) {
        Game83300Actor *owner;

        if (arg0->unk_124 != 0) {
            owner = &((Game83300Actor *)D_800CC2D0)[arg0->unk_124 - 1];
        } else {
            owner = arg0;
        }
        func_151E5FF4(owner, arg1, action);
    }
    {
        Game83300TeamNotice notice;

        notice.actor = arg0;
        notice.team = arg0->unk_3B;
        func_15169070(0, 0x68, (s32)&notice, 2);
        notice.actor = arg1;
        notice.team = arg1->unk_3B;
        func_15169070(0, 0x68, (s32)&notice, 2);
    }
    if (arg2[arg4].sound != 0) {
        D_800D1580 = arg2[arg4].sound;
        if (func_1506E46C(arg1, &D_800D1580, 0) != 0) {
            func_10010630(D_800D1582, (Game83300DispatchState *)arg1, 0x6D60, 0x12C, 0x708);
        }
    } else if (arg3[arg4].sound != 0) {
        D_800D1580 = arg3[arg4].sound;
        if (func_1506E46C(arg1, &D_800D1580, 0) != 0) {
            func_10010630(D_800D1582, (Game83300DispatchState *)arg1, 0x6D60, 0x12C, 0x708);
        }
    }
    arg0->unk_107 = 0x3C;
    if (D_800BE616 == 0 || arg1->kind != 1) {
        arg1->unk_21C = 0;
        if (arg2[arg4].traits & 0x100) {
            arg1->unk_218 = 0;
        }
    }
    index = arg5 - 1;
    arg1->unk_D0 = 0;
    if (arg0->unk_124 != 0) {
        arg1->unk_10A = arg0->unk_124 + 0x7F;
    } else {
        arg1->unk_10A = D_800C3E78 | 0x80;
    }
    arg0->unk_108 = index | 0x80;
    if (action != 0x27) {
        if ((arg2[arg4].traits & 0x40) && arg1->kind == 1) {
            ((Game83300Actor *)D_800CC2D0)[index].unk_31C->unk_46 = 0x1F40;
        } else {
            if (arg1->unk_23B != 0) {
                action = arg1->unk_23B;
            }
            arg1->unk_104 = 0xFE;
            arg1->unk_105 = 0;
            arg1->unk_106 = func_1505E7CC(action, arg1);
            arg1->field_84 = 0xFFFF;
            func_1505E874(index, arg1);
            if (arg2[arg4].traits & 0x200) {
                arg1->unk_10B |= 0x20;
            }
            if (arg1->unk_20 > 0.0f) {
                arg1->vertical += D_80099518;
            }
            if (arg2[arg4].traits & 8) {
                arg1->unk_10B |= 0x40;
                D_800CC270 = arg0->unk_14;
                D_800CC274 = arg0->unk_1C;
                D_800CC278 = arg0->unk_18;
            }
        }
        if (arg2[arg4].traits & 2) {
            arg1->unk_10B |= 0x80;
        }
    }
    if ((arg2[arg4].traits & 0x400) || (arg3[arg4].traits & 0x400)) {
        arg1->unk_10B |= 4;
    }
    if (arg2[arg4].field_22 & 0x80) {
        arg1->unk_125 = arg2[arg4].field_22 & 0x3F;
    }
}
typedef struct {
    u8 pad_0[0x14];
    f32 field_14;
    u8 pad_18[4];
    f32 field_1C;
    u8 pad_20[0x5A];
    u16 field_7A;
} Game83300Position;

s32 func_1505A630(f32, f32, s32);

s32 func_1505C140(Game83300Position *arg0, Game83300Position *arg1) {
    s16 temp_v1;
    s32 var_v1;

    temp_v1 = func_1505A630(arg0->field_14 - arg1->field_14,
                           arg1->field_1C - arg0->field_1C, 0);
    temp_v1 = temp_v1 - arg1->field_7A;
    var_v1 = temp_v1;
    if (temp_v1 < 0) {
        temp_v1 = (s16)-temp_v1;
        var_v1 = temp_v1;
    }
    return var_v1;
}
extern s32 D_8009A9F8;
extern void *D_800D1588[];

void *func_1505C1A4(void *arg0) {
    void *result;
    void **header;
    u8 index;

    index = *(u8 *)((u8 *)arg0 + 4);
    if ((index != 0xFF) && (D_800D1588[index] != 0)) {
        header = (void **)((u8 *)D_800D1588[index] - 0xC);
        result = *header;
    } else {
        result = &D_8009A9F8;
    }
    return result;
}
typedef struct {
    u8 kind;
    u8 id;
    u8 action;
    u8 param;
} Game83300Rule;

extern u8 D_8009A6A0[];
extern Game83300Rule *D_80086AA0[];
extern Game83300Move D_8009A6D8[];
void func_15060B04(s32, Game83300DispatchState *, s32);

s32 func_1505C1E4(Game83300Actor *arg0, Game83300Actor *arg1, Game83300Move *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    u8 done;
    u8 id;
    u8 count;
    Game83300Move *next;
    s32 angle;

    done = 0;
    id = arg2[arg3].action & 0x7F;
    next = arg2;
    if (arg1->unk_239 & 0x7F) {
        Game83300Rule *rules;

        count = D_8009A6A0[arg1->unk_239 & 0x7F];
        rules = D_80086AA0[arg1->unk_239 & 0x7F];
        for (i = 0; i < count; i++) {
            if ((!(rules[i].action & 0x80) && id == rules[i].id) || ((rules[i].action & 0x80) && id != rules[i].id)) {
                u8 action = rules[i].action & 0x7F;

                if (rules[i].kind == 1 && func_1505C140((Game83300Position *)arg0, (Game83300Position *)arg1) > 0x4000) {
                    action = 0xFF;
                }
                if (rules[i].kind == 2 && func_1505C140((Game83300Position *)arg0, (Game83300Position *)arg1) < 0x4000) {
                    action = 0xFF;
                }
                if (rules[i].kind == 3 && arg1->unk_104 == 0) {
                    action = 0xFF;
                }
                if (rules[i].kind == 4 && arg1->unk_104 != 0) {
                    action = 0xFF;
                }
                if (action < 2) {
                    angle = func_1505A630(arg0->unk_14 - arg1->unk_14, arg1->unk_1C - arg0->unk_1C, 0) - arg1->unk_7A + 0x4000;
                    if ((angle >> 15 & 0xFFFF) == action) {
                        arg3 = rules[i].param;
                    }
                    break;
                } else if (action == 2) {
                    arg3 = rules[i].param;
                    break;
                } else if (action == 3) {
                    done = 1;
                    break;
                } else if (action == 4) {
                    if (rules[i].param != 0xFF) {
                        arg3 = rules[i].param;
                    }
                    arg6 = 0;
                    break;
                } else if (action == 5) {
                    u8 param = rules[i].param;

                    next = &D_8009A6D8[param - arg3];
                    break;
                } else if (action == 6) {
                    u8 param = rules[i].param;

                    arg6 = 0;
                    next = &D_8009A6D8[param - arg3];
                    break;
                } else if (action == 7) {
                    if ((arg2[arg3].flags & arg6) >= arg1->unk_1CA) {
                        u8 param = rules[i].param;

                        next = &D_8009A6D8[param - arg3];
                        arg1->unk_1CA = 0;
                        break;
                    }
                } else if (action == 8) {
                    done = 1;
                    arg1->unk_F4 &= 0xFFFBFFBF;
                    arg5 |= 1 << (arg4 + 0x1F);
                    arg0->unk_108 = arg4 + 0x7F;
                    arg0->unk_107 = 0x3C;
                    arg1->unk_1C4 = 0;
                    arg1->unk_232 = rules[i].param;
                    arg1->unk_218 = 0;
                    arg1->unk_89 = 1;
                    arg1->unk_D0 = 0;
                    if ((D_800D1580 = arg2[arg3].sound) != 0) {
                        func_1506E5FC();
                    }
                    if (arg1->kind == 1) {
                        if (arg1->unk_31C->unk_4E == 2 && arg1->unk_31C->unk_84 == 0) {
                            arg1->unk_31C->unk_50 = 0x1E;
                            arg1->unk_81 = 0;
                            arg1->unk_20 = 50.0f;
                            arg1->unk_24 = 2.0f;
                        }
                    }
                    break;
                } else if (action == 9) {
                    break;
                } else if (action == 10) {
                    if (arg1->field_84 == 0x283) {
                        arg1->unk_76 = arg0->unk_7A;
                        arg1->speed = 25.0f;
                        D_800D1580 = 0xFF0102E2;
                        func_1506E5FC();
                        arg0->unk_D0 = 0;
                        arg0->unk_232 = 0xD;
                        arg0->unk_218 = 0;
                        done = 1;
                    }
                    break;
                } else if (action == 11) {
                    if (arg1->vertical > 8.0f) {
                        done = 1;
                    }
                    break;
                } else if (action == 12) {
                    if (arg1->vertical == 0.0f) {
                        arg0->unk_2EC = 0x64;
                        arg0->unk_D0 = 0;
                    }
                    done = 1;
                    break;
                } else if (action == 13) {
                    u8 out[4];
                    u8 handler;
                    s32 target;

                    handler = arg2[arg3].handler;
                    if ((D_800D1580 = arg2[arg3].sound) != 0) {
                        func_1506E5FC();
                    }
                    D_80086694[handler](arg0, arg1, out);
                    if (arg1->unk_FC != 0) {
                        target = arg1->unk_FC;
                        if (func_1506E46C(arg0, &target, 1) != 0) {
                            func_15060B04(target, (Game83300DispatchState *)arg1, 0x5DC0);
                        }
                    }
                    arg5 |= 1 << (arg4 + 0x1F);
                    done = 1;
                    break;
                }
            }
        }
    }
    if (done) {
        return arg5;
    }
    func_1505B9C4(arg0, arg1, arg2, next, arg3, arg4, arg6);
    arg5 |= 1 << (arg4 + 0x1F);
    return arg5;
}
f32 func_1505D34C(f32, f32, f32, f32, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void *func_1505C1A4(void *);
typedef struct Game83300PlayerSlot {
    s32 mode;
    u8 pad4[0x328];
} Game83300PlayerSlot;
extern Game83300PlayerSlot D_800B2CD0[];
extern f32 D_8009951C;
extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;
extern f32 D_800D1550;
extern u8 D_800C35EA;
s32 func_1505C7D8(Game83300Actor *actor, s32 attacker) {
    Game83300Actor *other;
    s32 count;
    Game83300Move *moves;
    s32 index;
    s32 i;
    s32 result;
    f32 dz;
    f32 dx;
    f32 x;
    f32 y;
    f32 z;
    f32 range;
    f32 dist;
    f32 limit;
    f32 dy;
    // RULE-EXCEPTION: frame, the ROM frame is 0x180 with named homes from 0x17C down to eyeHeight at 0xBA, most of them
    // never touched. ratio, eye, state, depth, rest and blocked only fill such homes; without them the frame is 0x168
    // (score 1046). The ROM does not show which locals fill them.
    f32 radius;
    f32 ratio;
    Vec3f *eye;
    Game83300ActorState *state;

    attacker = (attacker & 0x7F) + 1;
    result = 0;
    if (actor->unk_114 < 254.0f) {
        actor->unk_114 -= D_800D1550;
    }
    if (actor->unk_114 < 0.0f) {
        actor->unk_D0 = 0;
        return 0;
    }
    if (D_800C35EA == 1) {
        return 0;
    }
    index = actor->unk_D0 - 1;
    moves = func_1505C1A4(actor);
    if (moves[index].traits & 0x80) {
        y = actor->unk_18;
    } else {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the reach width, then the
        // height offset and the squared distance below; all are in $fs3 (0x1505C8E8, 0x1505C9E0, 0x1505CD68). A separate
        // local for the width scores 40.
        dist = moves[index].width;
        dist *= actor->scale / 0.125f;
        func_1505A184((moves[index].length << 8) + actor->unk_7A, dist, 0.0f, &x, &z, &y);
        x += actor->unk_14;
        y += actor->unk_18;
        z += actor->unk_1C;
        // RULE-EXCEPTION: in-place update, the ROM stores the converted reach (0x1505C998 swc1 $ft0,0x150($sp)) and reloads
        // it (0x1505C9A8); one expression scores 2140
        range = moves[index].reach;
        range = actor->scale * 4.0f * range;
    }
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the height offset, converted into
    // the width's $fs3 at 0x1505C9E0; a separate local scores 20.
    dist = moves[index].height;
    y += dist * (actor->unk_150 / 0.25f);
    if (actor->unk_F8 & 0x100) {
        count = 4;
    } else {
        count = 26;
    }
    for (i = 1; i < count; i++) {
        other = &((Game83300Actor *)D_800CC2D0)[i - 1];
        if (other->kind == 0 || i == attacker || other->unk_1CA == 0 || other->unk_125 != 0) {
            continue;
        }
        if (i == actor->unk_124 && !(moves[index].traits & 0x1000)) {
            continue;
        }
        if (moves[index].traits & 0x80) {
            f32 sine;
            f32 cosine;
            f32 forward;
            f32 side;
            f32 length;
            f32 width;
            f32 height;
            s16 offset;
            f32 offsetZ;

            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): from here dist holds the distance
            // compared with limit, in the same $fs3 (0x1505CAA8 here, 0x1505CD68 in the other arm).
            dist = 2.0f;
            limit = 1.0f;
            dx = other->unk_14 - actor->unk_14;
            side = other->unk_1C - actor->unk_1C;
            if (other->unk_D8 != 0 || other->unk_DA != 0) {
                dx += func_1505D34C(other->yaw, other->unk_DA, other->unk_D8, 1.0f, &offsetZ);
                side += offsetZ;
            }
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): forward holds the angle, then the
            // rotated distance; both are in $ft5 (0x1505CB1C mul.s, 0x1505CB6C add.s). A separate angle local scores 20.
            forward = (actor->yaw - 90.0f) * D_8009951C;
            sine = func_150AD780(-forward);
            cosine = func_150AD78C(-forward);
            forward = dx * sine + side * cosine;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): side holds the Z difference, then the
            // rotated side distance; both are in $fs1 (0x1505CAB8 sub.s, 0x1505CB88 add.s). dz or a separate local for the
            // Z difference scores 5294.
            side = -dx * cosine + side * sine;
            // RULE-EXCEPTION: in-place update, length and width are each converted and scaled in one register (length: 0x1505CB80
            // cvt.s.w $fa1, 0x1505CBC8 mul.s $fa1,$fa1,$fa0); one expression each scores 2305
            length = moves[index].length * 5;
            width = moves[index].width * 5;
            offset = (s8)moves[index].reach * 5;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dy holds the scaled offset, then the
            // height difference; both are in $fv1 (0x1505CBC0 mul.s, 0x1505CBE0 sub.s). A separate local scores 7139.
            dy = offset * actor->scale;
            length *= actor->scale;
            width *= actor->scale;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dx holds the X difference, then the
            // rotated distance less the offset; both are in $fs0 (0x1505CAB0 sub.s, 0x1505CBD8 sub.s). A separate X difference
            // local scores 2509, a separate local for this value 1740.
            dx = forward - dy;
            dy = y - (other->unk_18 + other->unk_D6);
            length += other->unk_D2;
            width += other->unk_D2;
            // RULE-EXCEPTION: in-place update, 0x1505CBE8 cvt.s.w $fa0 and 0x1505CBF0 add.s $fa0,$fa0,$ft1 share the register;
            // one expression scores 545
            height = other->unk_D4;
            height += 25.0f;
            if (-height < dy && dy < height && -length < dx && dx < length && -width < side && side < width) {
                dist = 0.0f;
            }
        } else {
            f32 height;
            f32 depth;
            f32 factor;
            f32 rest;
            f32 offsetZ;

            dx = x - other->unk_14;
            dz = z - other->unk_1C;
            if (other->unk_D8 != 0 || other->unk_DA != 0) {
                dx -= func_1505D34C(other->yaw, other->unk_DA, other->unk_D8, 1.0f, &offsetZ);
                dz -= offsetZ;
            }
            dy = y - (other->unk_18 + other->unk_D6);
            radius = other->unk_D2;
            height = other->unk_D4;
            if (height != 0.0f) {
                f32 k;
                f32 sum;

                depth = range + height;
                k = height / depth;
                sum = radius + range;
                limit = sum * sum;
                ratio = radius / height;
                rest = 1.0f - k;
                factor = ratio * k + rest;
                dy *= factor;
                dist = dx * dx + dy * dy + dz * dz;
            } else {
                continue;
            }
        }
        if (dist < limit) {
            if ((moves[index].traits & 0x2000) && i != actor->unk_13D) {
                Vec3f from;
                Vec3f hit;
                Vec3f dir;
                s32 blocked;
                f32 t;
                f32 targetX;
                f32 targetY;
                f32 targetZ;
                s16 eyeHeight;

                eye = actor->unk_2F4;
                if (eye != NULL) {
                    from = *eye;
                } else {
                    func_1507C3E0(actor, &eyeHeight, NULL, NULL);
                    from.x = actor->unk_14;
                    from.y = actor->unk_18 + (eyeHeight >> 1);
                    from.z = actor->unk_1C;
                }
                targetX = other->unk_14;
                state = other->unk_31C;
                targetY = (state != NULL ? state->unk_114 * 0.5f : 20.0f) + other->unk_18;
                targetZ = other->unk_1C;
                dir.x = targetX - from.x;
                dir.y = targetY - from.y;
                dir.z = targetZ - from.z;
                blocked = func_150AC9C0(from.x, from.y, from.z, dir.x, dir.y, dir.z, NULL, NULL, &hit.x, &hit.y,
                                        &hit.z, &t, NULL, NULL, 0.0f);
                if (blocked != 0 && t < func_15143E64(&dir)) {
                    continue;
                }
            }
            // RULE-EXCEPTION: uninitialised read, x and z are not set when traits & 0x80 (0x1505C8D0 branches past
            // func_1505A184), but the ROM still reads them (0x1505CEE4 lwc1 $ft1,0x15C($sp), 0x1505CEF8 lwc1 $ft3,0x154($sp));
            // initialising them to 0.0f scores 2160
            D_800CC2C0 = x;
            D_800CC2C4 = y;
            D_800CC2C8 = z;
            result = func_1505C1E4(actor, other, moves, index, i, result, 0xF);
            index = actor->unk_D0 - 1;
        }
    }
    if (result != 0) {
        if (D_800B2CD0[actor->unk_108].mode == 1) {
            if (actor->unk_254 != 0) {
                actor->unk_232 = actor->unk_254;
                actor->unk_218 = 0;
            }
        }
        if (!(moves[index].traits & 4)) {
            actor->unk_21C = 0;
        }
        if (!(moves[index].traits & 0x800)) {
            actor->unk_D0 = 0;
        }
    }
    return result;
}
void func_1505B9C4(Game83300Actor *arg0, Game83300Actor *arg1, Game83300Move *arg2, Game83300Move *arg3, u8 arg4, s32 arg5, u8 arg6);
void *func_1505C1A4(void *);
extern u8 D_800C35EA;
extern s32 D_800D121C;
extern u16 D_800D1292;
extern u16 D_800D1296;
extern s8 D_800D1340;
extern void *D_800D154C;

s32 func_1505D024(void *arg0, s32 arg1, u16 arg2, s32 arg3) {
    s32 index;
    s32 result;
    s32 mask;
    void *record;

    record = &D_8009A9F8;
    if (D_800C35EA == 1) {
        return 0;
    }
    if (arg1 & 0x20000) {
        if (((u8 *)arg0)[0x125]) {
            return 0;
        }
    }
    if (arg1 & 0x40000) {
        if (((u8 *)arg0)[0x104]) {
            return 0;
        }
    }
    if (!(arg1 & 0x100000)) {
        if (!((u8 *)arg0)[0x1CA]) {
            return 0;
        }
    }
    if (arg3 == -1) {
        D_800D1340 = 0;
    } else {
        D_800D1340 = arg3 + 1;
    }
    D_800D1292 = arg2;
    D_800D1296 = arg2;
    if (arg1 & 0x10000) {
        record = func_1505C1A4(D_800D154C);
    }
    index = ((u8 *)arg0 - D_800CC2D0) / 812;
    mask = 1 << index;
    result = mask;
    if (arg1 & 0x80000) {
        result = func_1505C1E4(&D_800D121C, arg0, record, arg1 & 0xFF, index + 1, 0, 7);
    } else {
        func_1505B9C4((Game83300Actor *)&D_800D121C, arg0, record, record, arg1 & 0xFF, index + 1, 7);
    }
    return result;
}
void func_1505F188(u8 *);
s32 func_1505C7D8(Game83300Actor *, s32);
extern u8 D_800C3E78;
extern s32 D_800D121C;
extern f32 D_800D1230;
extern f32 D_800D1234;
extern f32 D_800D1238;
extern u16 D_800D1292;
extern s8 D_800D12EC;
extern f32 D_800D1330;
extern s8 D_800D1340;
extern s8 D_800D1359;
extern f32 D_800D1368;
extern f32 D_800D136C;
extern s32 D_800D1510;

void func_1505D1C4(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, u16 arg5, s32 arg6, s32 arg7) {
    s32 *obj = &D_800D121C;
    s32 saved_state;

    saved_state = D_800C3E78;
    func_1505F188((u8 *)obj);
    D_800D1230 = arg0;
    D_800D1234 = arg1;
    D_800D1238 = arg2;
    D_800D1340 = arg4 + 1;
    D_800D1359 = arg6;
    D_800D1292 = arg5;
    D_800C3E78 = 0x19;
    D_800D1510 = arg7;
    D_800D1330 = 100.0f;
    D_800D12EC = (arg3 & 0xFF) + 1;
    D_800D1368 = 0.5f;
    D_800D136C = 0.5f;
    func_1505C7D8((Game83300Actor *)obj, 0x19);
    D_800C3E78 = saved_state;
}
u32 func_1505E7CC(s32, void *);
void func_1505E874(s32, void *);
extern u8 D_800C3E78;

void func_1505D2B8(void *arg0, u8 arg1) {
    void *temp_v0;

    temp_v0 = (u8 *)D_8009A6D8 + (arg1 * 0x28);
    *(f32 *)((u8 *)arg0 + 0x20) = *(f32 *)((u8 *)temp_v0 + 0x18);
    *(f32 *)((u8 *)arg0 + 0x3C) = *(f32 *)((u8 *)temp_v0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)temp_v0 + 0x1C);
    *(u8 *)((u8 *)arg0 + 0x104) = 0xFE;
    *(u8 *)((u8 *)arg0 + 0x105) = 0;
    *(u8 *)((u8 *)arg0 + 0x106) = func_1505E7CC((*(u8 *)((u8 *)arg0 + 0x10E) & 0x7F), arg0);
    *(u8 *)((u8 *)arg0 + 0x10E) = 0xFF;
    func_1505E874(D_800C3E78, arg0);
}
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_80099520;

f32 func_1505D34C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4) {
    struct {
        f32 output;
        f32 cosine;
        f32 sine;
    } rotation;
    f32 angle;

    if (arg3 != 1.0f) {
        arg1 *= arg3;
        arg2 *= arg3;
    }
    angle = (arg0 - 90.0f) * D_80099520;
    rotation.sine = func_150AD780(angle);
    rotation.cosine = func_150AD78C(angle);
    rotation.output = (-arg1 * rotation.cosine) + (arg2 * rotation.sine);
    *arg4 = rotation.output;
    return (arg1 * rotation.sine) + (arg2 * rotation.cosine);
}
extern f32 D_80099524;
extern f32 D_80099528;
extern f32 D_8009952C;
extern s32 D_800CC268;
extern u8 D_800CC26C;
extern u8 D_800CC26D;

void func_1505D408(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7) {
    f32 scale;
    f32 dist;
    f32 inv;
    u8 rankA;
    u8 rankB;

    scale = D_80099524;
    rankA = 0;
    rankB = 0;
    if (arg5 < 1.0f) {
        arg5 = D_80099528;
    }
    if ((arg2 == 0.0f) && (arg4 == 0.0f)) {
        arg2 = 1.0f;
    }
    D_800CC268 |= 1 << arg7;
    if (*(s32 *)((u8 *)arg1 + 0xF8) & 0x10) {
        D_800CC26C = arg7;
        scale = D_8009952C;
        if ((*(u8 *)((u8 *)arg1 + 4) == 0x61) && (*(s32 *)arg0 == 1)) {
            return;
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0xF8) & 1) {
        rankA = 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0xF8) & 0x200) {
        rankA |= 2;
    }
    if (*(s32 *)((u8 *)arg1 + 0xF8) & 1) {
        rankB = 1;
    }
    if (*(s32 *)((u8 *)arg1 + 0xF8) & 0x200) {
        rankB |= 2;
    }
    if (rankB < rankA) {
        return;
    }
    if ((*(s32 *)((u8 *)arg1 + 0xF8) & 0x400) && (*(f32 *)((u8 *)arg1 + 0x28) == 0.0f)) {
        D_800CC26D = arg7 + 0x64;
    }
    dist = sqrtf(arg5);
    inv = 1.0f / dist;
    arg2 *= inv;
    arg3 *= inv;
    arg4 *= inv;
    arg6 -= dist;
    arg6 *= scale;
    *(f32 *)((u8 *)arg0 + 0x14) += arg6 * arg2;
    *(f32 *)((u8 *)arg0 + 0x1C) += arg6 * arg4;
    *(f32 *)((u8 *)arg0 + 0x18) += arg6 * arg3;
}
void func_1505D5D0(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12) {
    extern void func_1505D408(void *, void *, f32, f32, f32, f32, f32, s32);
    f32 offset;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 range;

    offset = func_1505D34C(*(f32 *)((u8 *)arg1 + 0x40), arg11, arg12, *(f32 *)((u8 *)arg1 + 0x14C), &arg12);
    arg8 *= *(f32 *)((u8 *)arg1 + 0x14C);
    scale = *(f32 *)((u8 *)arg1 + 0x150);
    arg9 *= scale;
    dx = arg2 - (*(f32 *)((u8 *)arg1 + 0x14) + offset);
    dz = arg4 - (*(f32 *)((u8 *)arg1 + 0x1C) + arg12);
    dy = arg3 - (*(f32 *)((u8 *)arg1 + 0x18) + (arg10 * scale));
    dy *= (arg5 + (arg8 / arg9)) * 0.5f;
    dist = (dx * dx) + (dy * dy) + (dz * dz);
    range = arg6 + arg8;
    if (dist < (range * range)) {
        func_1505D408(arg0, arg1, dx, dy, dz, dist, range, arg7);
    }
}
typedef struct Game83300ContactActor {
    s32 state;
    u8 kind;
    u8 pad05[0xF];
    f32 x, y, z;
    u8 pad20[0x45];
    u8 owner;
    u8 pad66[0x7E];
    s16 radius;
    u8 padE6[2];
    s16 height;
    u8 padEA[2];
    f32 scale;
    u8 padF0[8];
    s32 flags;
    u8 padFC[0x2B];
    u8 mode, team;
    u8 pad129[0x14];
    u8 cooldown;
    u8 pad13E[0x113];
    u8 subtype;
    u8 pad252[0xA8];
    u8 enabled;
    u8 pad2FB[0x21];
    u8 *detail;
    u8 pad320[0xC];
} Game83300ContactActor;

extern f32 D_80099530;
extern u8 D_800CC5EC[];
void func_1505D408(void *, void *, f32, f32, f32, f32, f32, s32);
void func_1505D5D0(void *, void *, f32, f32, f32, f32, f32, s32,
                   f32, f32, f32, f32, f32);

void func_1505D6F0(u8 *arg0, s32 arg1) {
    f32 dx, dz;
    f32 radius;
    f32 scale;
    f32 x, y, z;
    f32 distance;
    f32 otherRadius;
    f32 combinedRadius;
    f32 dy;
    Game83300ContactActor *other;
    s32 flags;
    s32 otherFlags;
    s32 index;
    s32 count;
    u8 *initialDetail;
    u8 *detail;
    Game83300ContactActor *self;

    self = (Game83300ContactActor *)arg0;
    D_800CC268 = 0;
    D_800CC26C = 0;
    D_800CC26D = 0;
    count = 25;
    if (self->state == 1) {
        initialDetail = *(u8 **)(D_800CC5EC + arg1 * 0x32C);
        if (initialDetail[0x4E] != 0 || initialDetail[0x27] != 0) {
            return;
        }
    }
    if (self->cooldown >= 100 || self->radius == 0 || self->owner != 0) {
        return;
    }
    flags = self->flags;
    if ((flags & 0x01000000) || (flags & 0x4000)) {
        return;
    }
    radius = (f32)self->radius;
    scale = self->scale;
    x = self->x;
    y = self->y + self->height;
    z = self->z;
    if (flags & 0x02000000) {
        count = 1;
    }
    index = 0;
    if (count <= 0) {
        return;
    }
    other = (Game83300ContactActor *)&D_800CC2D0;
    do {
        if (other->state != 0 && other->radius >= 2) {
            otherFlags = other->flags;
            if ((!(otherFlags & 0x02000000) || self->mode != 0xFF) && !(otherFlags & 0x01000000) &&
                index != arg1 && arg1 + 1 != other->owner && other->cooldown < 100 && other->enabled != 0) {
                otherRadius = (f32)other->radius;
                combinedRadius = radius + otherRadius;
                dx = x - other->x;
                dz = z - other->z;
                dy = y - (other->y + other->height);
                dy *= (scale + other->scale) * 0.5f;
                if (D_800BE616 != 0 && dx * dx + dy * dy + dz * dz < D_80099530 &&
                    self->state == 1 && other->state == 1 && self->team != other->team) {
                    detail = self->detail;
                    if (detail[0x78] == 0 && other->detail[0x78] != 0) {
                        detail[0x4A] = 0x14;
                    }
                }
                distance = dx * dx + dy * dy + dz * dz;
                if (distance < combinedRadius * combinedRadius) {
                    func_1505D408(self, other, dx, dy, dz, distance, combinedRadius, index);
                }
                if (other->kind == 0x34) {
                    if (other->subtype == 2) {
                        func_1505D5D0(self, other, x, y, z, scale, radius, index,
                                       120.0f, 250.0f, 120.0f, -130.0f, 0.0f);
                    } else {
                        func_1505D5D0(self, other, x, y, z, scale, radius, index,
                                       130.0f, 140.0f, 250.0f, -50.0f, 0.0f);
                    }
                }
            }
        }
        index++;
        other++;
    } while (index != count);
}

typedef struct Game83300AimActor {
    s32 state;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x5A];
    u16 heading;
    u8 pad7C[0x7C];
    s32 flags;
    u8 padFC[8];
    u8 priority;
    u8 pad105[0xC5];
    u8 active;
    u8 pad1CB[0x12F];
    u8 enabled;
    u8 pad2FB[0x31];
} Game83300AimActor;

extern f32 D_80099534;
extern f32 D_80099538;
f32 func_1505DF10(void *, u8, s16 *, f32 *, f32 *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                   f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 func_1505DADC(Game83300AimActor *self, u16 *angleOut, u8 pitch, u8 excluded, u8 range) {
    u8 index;
    u8 priority;
    u16 angle;
    Game83300AimActor *other;
    f32 bestDistance;
    u8 result;

    bestDistance = D_80099534;
    priority = 0;
    result = 0xFF;
    if (excluded == 0xFE) {
        bestDistance = D_80099538;
    }
    for (index = 0; index < 25; index++) {
        other = (Game83300AimActor *)D_800CC2D0 + index;
        if (other->state != 0 && other->active != 0 &&
            index != (u8)(self - (Game83300AimActor *)D_800CC2D0) &&
            (other->flags & 0x40) && index != excluded && other->enabled != 0) {
            f32 horizontalSquared;
            f32 vertical;
            f32 distance;

            // RULE-EXCEPTION: value-neutral cast, angle is read with lhu (0x1505DC24); s16 angle scores 600 and func_1505DF10 takes s16 *
            distance = func_1505DF10(self, index, (s16 *)&angle, &horizontalSquared, &vertical, 0);
            if (distance < bestDistance || (other->priority == 0 && priority != 0)) {
                if ((u8)(((s32)(angle - self->heading) >> 8) + range) < range * 2) {
                    if ((u8)(((func_1505A630(sqrtf(horizontalSquared), -vertical, 0) >> 8) & 0xFF) - pitch + 0x10) < 0x20) {
                        s32 hit;
                        s16 vertices[9];
                        f32 hitX;
                        f32 hitY;
                        f32 hitZ;
                        f32 hitDistance;

                        if (func_150AC9C0(self->x, self->y + 80.0f, self->z, other->x - self->x,
                                          other->y - self->y, other->z - self->z, &hit, vertices,
                                          &hitX, &hitY, &hitZ, &hitDistance, 0, 0, 0.0f) == 0 ||
                            // RULE-EXCEPTION: in-place update, the squared hit distance is stored back to its home (0x1505DD2C swc1 $f0,0xAC($sp)); a plain product scores 675
                            !((hitDistance *= hitDistance) < distance)) {
                            priority = other->priority;
                            result = index;
                            bestDistance = distance;
                            *angleOut = angle;
                        }
                    }
                }
            }
        }
    }
    return result;
}
extern s32 D_80082FA0;
extern u8 D_800CC2D0[];

f32 func_1505DF10(void *, u8, s16 *, f32 *, f32 *, s32);

s8 func_1505DDA8(void *arg0, s32 arg1, u16 arg2, f32 arg3) {
    s16 i;
    s16 angle;
    f32 horizontal;
    f32 vertical;
    f32 range;

    for (i = 0; i <= D_80082FA0; i = (u8)(i + 1)) {
        if (*(s32 *)((u8 *)&D_800CC2D0 + i * 0x32C) == 0) {
            continue;
        }
        range = *(f32 *)((u8 *)arg0 + 0x3C) * arg3 * 0.5f;
        if (func_1505DF10(arg0, i, &angle, &horizontal, &vertical, 0) < range * range
            && ((*(u16 *)((u8 *)arg0 + 0x76) - (u16)angle + arg2 / 2) & 0xFFFF) < arg2) {
            return i;
        }
    }
    return -1;
}

/* Call context: func_1505A630: unique active project prototype */
extern u8 D_800CC2D0[];

f32 func_1505DF10(void *arg0, u8 arg1, s16 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    u8 *target;
    f32 x;
    f32 y;
    f32 z;

    target = (u8 *)&D_800CC2D0 + arg1 * 0x32C;
    x = *(f32 *)(target + 0x14) - *(f32 *)((u8 *)arg0 + 0x14);
    y = *(f32 *)((u8 *)arg0 + 0x18) - *(f32 *)(target + 0x18);
    z = *(f32 *)((u8 *)arg0 + 0x1C) - *(f32 *)(target + 0x1C);
    *arg4 = y;
    *arg2 = func_1505A630(x, z, 0);
    x *= x;
    y *= y;
    z *= z;
    *arg3 = x + z;
    return x + y + z;
}

void func_100226F0(void *, s32);
extern u16 D_800C4ED0[];

void func_1505DFDC(Game83300Actor *arg0) {
    s32 sp1C;
    Game83300Inner *sp18;
    u16 *temp_v1;

    sp18 = arg0->field_2D0;
    arg0->field_84 = 0xFFFF;
    if (sp18 != 0) {
        sp1C = arg0->modelIndex;
        sp18->field_28 = 0;
        func_100226F0((u8 *)sp18 + 0x40, 0x3A0);
        temp_v1 = &D_800C4ED0[sp1C];
        sp18->field_41 = *temp_v1 + 1;
        sp18->field_211 = (u8)(*temp_v1 + 1);
        sp18->field_30 = 0;
        sp18->field_34 = 0;
    }
}
/* Call context: func_10023A10: unique active project prototype */
void func_10023A10(void *, void *, s32);

void func_1505E060(u8 *arg0) {
    *(u16 *)((u8 *)arg0 + 6) = (u16) *(u16 *)((u8 *)arg0 + 4);
    *(f32 *)((u8 *)arg0 + 0xC) = (f32) *(f32 *)((u8 *)arg0 + 8);
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) *(f32 *)((u8 *)arg0 + 0x10);
    *(f32 *)((u8 *)arg0 + 0x24) = (f32) *(f32 *)((u8 *)arg0 + 0x20);
    *(f32 *)((u8 *)arg0 + 0x1C) = (f32) *(f32 *)((u8 *)arg0 + 0x18);
    *(s8 *)((u8 *)arg0 + 0x39) = (s8) *(s8 *)((u8 *)arg0 + 0x38);
    *(s32 *)((u8 *)arg0 + 0x2C) = (s32) *(s32 *)((u8 *)arg0 + 0x28);
    func_10023A10(arg0 + 0x40, arg0 + 0x210, 0x1D0);
}
s32 func_1502AF04(u8 *, s32, s32, s32);
s32 func_1502B110(u8 *, s32, s32, u32, ...);
void func_1000480C(s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
void func_150627D4(void *);
extern void (*D_8008630C[])(void);
extern u16 D_800993F8[];
extern f32 D_8009953C;
extern s8 D_8008FD8C;
extern u8 D_800C35EA;

void func_1505E0C4(Game83300Actor *arg0, u16 *arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, s32 arg11) {
    s32 index;
    s32 flag;
    s32 sp8C;
    s32 t1;
    s32 sp84;
    s32 sp80;
    s32 *v0;
    s16 cur;
    s32 mask;
    u8 sp48[0x2C];

    flag = 0;
    if (arg4 != 0) {
        flag = 1;
        arg8 = 0.0f;
    } else if (arg5 != (*(u16 *)(arg2 + 4) & 0xFFFF7FFF)) {
        flag = 1;
    } else if (arg0 != NULL && (arg5 != *(u16 *)((u8 *)arg0 + 0x84) || *(u16 *)((u8 *)arg0 + 0x84) == 0xFFFF || *((u8 *)arg0 + 0x103) != 0)) {
        flag = 1;
    }
    if (flag != 0) {
        if (arg0 != NULL) {
            index = ((s32)arg0 - (s32)&D_800CC2D0) / 812;
            t1 = 2;
            arg6 = *((u8 *)arg0 + 6);
        } else {
            t1 = 10;
        }
        if (arg1 != NULL) {
            sp8C = arg1[0];
        } else {
            sp8C = arg5 * 2;
        }
        if (arg0 != NULL) {
            *(u16 *)((u8 *)arg0 + 0x84) = arg5;
            *(f32 *)((u8 *)arg0 + 0x4C) = arg7;
            *(s32 *)((u8 *)arg0 + 0x1C4) = *(s32 *)(arg1 + 2);
            *(s8 *)((u8 *)arg0 + 0x138) = 0;
            *((u8 *)arg0 + 0x103) = 0;
            *(f32 *)((u8 *)arg0 + 0xB4) = 0.0f;
            if (index < D_8008FD8C) {
                u8 *p = (u8 *)&D_800CC2D0 + index * 0x32C;
                *(s8 *)(*(u8 **)(p + 0x31C) + 0x58) = 0;
                *(s16 *)(*(u8 **)(p + 0x31C) + 0x5A) = 0;
                *(s8 *)(*(u8 **)(p + 0x31C) + 0x59) = 0;
            }
        }
        if (*(s32 *)(arg2 + 0x28) != 0) {
            cur = *(s16 *)(arg2 + 0x3C);
            if (arg8 >= 1.0f) {
                *(s16 *)(arg2 + 0x3A) = 500 / (s16)arg8;
                if (*(s16 *)(arg2 + 0x3C) > 0 && arg5 == (*(u16 *)(arg2 + 6) & 0xFFFF7FFF)) {
                    *(s16 *)(arg2 + 0x3C) = 0x3FF - *(s16 *)(arg2 + 0x3C);
                    cur = 0;
                } else if (cur < 600) {
                    *(s16 *)(arg2 + 0x3C) = 0x3FF;
                }
            } else {
                *(s16 *)(arg2 + 0x3C) = 0;
            }
            if (cur < 600) {
                *(u16 *)(arg2 + 6) = *(u16 *)(arg2 + 4);
                *(f32 *)(arg2 + 0xC) = *(f32 *)(arg2 + 8);
                *(f32 *)(arg2 + 0x14) = *(f32 *)(arg2 + 0x10);
                *(f32 *)(arg2 + 0x24) = *(f32 *)(arg2 + 0x20);
                *(f32 *)(arg2 + 0x1C) = *(f32 *)(arg2 + 0x18);
                *(s8 *)(arg2 + 0x39) = *(s8 *)(arg2 + 0x38);
                *(s32 *)(arg2 + 0x2C) = *(s32 *)(arg2 + 0x28);
                func_10023A10(arg2 + 0x40, arg2 + 0x210, 0x1D0);
            }
        }
        *(u16 *)(arg2 + 4) = arg5;
        if (arg11 != 0) {
            *(u16 *)(arg2 + 4) |= 0x8000;
        }
        *(f32 *)(arg2 + 8) = arg9;
        *(f32 *)(arg2 + 0x10) = arg7;
        *(f32 *)(arg2 + 0x20) = arg10;
        if (arg1 != NULL) {
            *(s32 *)arg2 = (s32)D_8008630C[arg1[1]];
        } else {
            *(s32 *)arg2 = 0;
        }
        if (arg0 != NULL && *(u8 **)((u8 *)arg0 + 0x58) != NULL) {
            v0 = (s32 *)func_1502AF04(*(u8 **)((u8 *)arg0 + 0x58), (s32)sp48, sp8C, 2);
        } else {
            v0 = (s32 *)func_1502B110(NULL, 2, (s32)sp48, 3, t1, arg6, sp8C);
        }
        if (v0 != NULL) {
            sp84 = v0[1];
            sp80 = v0[0];
            *(s32 *)(arg2 + 0x28) = v0[2];
        }
        {
            s32 size = (sp84 + 0xF) & ~0xF;
            if (sp84 == 0) {
                func_1505DFDC(arg0);
                return;
            }
            if (size < 200) {
                func_1000480C(sp80, (s32)(arg2 + 0x40), size);
            } else {
                func_10004514(sp80, (s32)(arg2 + 0x40), size, 1);
            }
        }
        *(f32 *)(arg2 + 0x18) = (u32)arg2[0x43];
        if (arg2[0x43] == 0xFF && arg0 != NULL) {
            switch (*((u8 *)arg0 + 4)) {
            case 0x92:
                *(f32 *)(arg2 + 0x18) = (u32)D_800993F8[*(u16 *)((u8 *)arg0 + 0x84)];
                break;
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *(f32 *)(arg2 + 0x18) = D_8009953C;
                break;
            }
        }
        mask = 0x303;
        if (arg0 != NULL) {
            *((u8 *)arg0 + 0x24E) = 0;
            *((u8 *)arg0 + 0x1FC) |= 2;
            *((u8 *)arg0 + 0x1FC) &= ~1;
            if (*((u8 *)arg0 + 0x104) == 0) {
                mask = 0x30B;
            }
            *(s32 *)((u8 *)arg0 + 0xF4) &= ~mask;
            if (*(s32 *)((u8 *)arg0 + 0xF4) & 0x20) {
                *(s32 *)((u8 *)arg0 + 0xF4) |= 2;
                *(s32 *)((u8 *)arg0 + 0xF4) &= ~0x20;
            }
            if (arg2[0x47] & 0x20) {
                *((u8 *)arg0 + 0x1FD) = arg2[0x4B];
            } else {
                *((u8 *)arg0 + 0x1FD) = 0;
            }
        }
        if (arg2[0x45] == 0) {
            *(s32 *)(arg2 + 0x28) = 1;
        }
    } else {
        if (arg0 != NULL) {
            *(f32 *)((u8 *)arg0 + 0x4C) = arg7;
        }
        *(f32 *)(arg2 + 0x10) = arg7;
        if (arg11 != 0) {
            *(u16 *)(arg2 + 4) |= 0x8000;
        } else {
            *(u16 *)(arg2 + 4) &= 0xFFFF7FFF;
        }
        if (D_800C35EA == 1 && (*(u16 *)(arg2 + 4) & 0x8000)) {
            *(f32 *)(arg2 + 8) = arg9;
        }
    }
    if (arg0 != NULL && flag != 0) {
        func_150627D4(arg0);
    }
}
typedef struct Game83300AnimationEntry {
    u16 unk_0;
    u16 unk_2;
    s32 unk_4;
} Game83300AnimationEntry;

s32 func_150229E4(void *);
extern u8 D_800C3638;
extern u8 D_800C3654;
extern u16 D_800C5A90[];

void func_1505E650(Game83300Actor *arg0, u16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    Game83300AnimationEntry *record;
    s32 index;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x3C that no instruction touches; without this local field_2D0 spills to 0x3C not 0x38 (score 8)
    s32 count;

    index = arg0->modelIndex;
    if (D_800C3638 != 0) {
        if (D_800C3654 == 0) {
            return;
        }
        if (func_150229E4(arg0) != 0) {
            return;
        }
    }
    // RULE-EXCEPTION: reread, the reference reloads modelIndex (lbu $v1,0x4($a0) at 0x1505E67C/0x1505E6B4) instead of using index; index here scores 2316
    if (arg0->modelIndex != 0xFF && (count = D_800C5A90[arg0->modelIndex]) != 0) {
        // RULE-EXCEPTION: redundant test, the reference tests count again (beqz $v0 at 0x1505E6E8); without it scores 570
        if (arg0->field_2D0 != NULL && count != 0 && arg1 < count) {
            if (D_800D1588[index] == NULL) {
                func_1505DFDC(arg0);
            } else if (arg1 < D_800C5A90[index]) {
                // RULE-EXCEPTION: reuse, record holds the table base and then the entry (addu $a1,$v0,$t7 at 0x1505E748 reuses the base register); a separate base pointer scores 20
                record = D_800D1588[index];
                if (record->unk_0 != 0x3E7) {
                    record += arg1;
                    if (record->unk_0 != 0x3E7) {
                        if (record->unk_0 >= 0x7530) {
                            func_1505DFDC(arg0);
                        } else {
                            if (arg0->unk_2FF == 0) {
                                arg3 = 0.0f;
                            }
                            func_1505E0C4(arg0, &record->unk_0, (u8 *)arg0->field_2D0, 0, 0, arg1, 0, arg2, arg3, arg4, arg5, arg6);
                        }
                    }
                }
            }
        }
    }
}
u32 func_1505E7CC(s32 arg0, void *arg1) {
    u32 temp_v0_2;
    u32 var_v1;
    u8 *temp_a0;
    u8 *var_a1;
    u8 temp_v0;
    void *temp_v1;

    temp_v0 = *(u8 *)((u8 *)arg1 + 4);
    if (temp_v0 == 0xFF) {
        return 0U;
    }
    temp_v1 = D_800D1588[temp_v0];
    if (temp_v1 == 0) {
        return 0U;
    }
    temp_v0_2 = *(u32 *)((u8 *)temp_v1 + -4);
    if (temp_v0_2 == 0) {
        return 0U;
    }
    temp_v0_2 /= 24U;
    temp_a0 = *(u8 **)((u8 *)temp_v1 + -8);
    if (temp_a0 == 0) {
        return 0U;
    }
    var_v1 = 0;
    if (temp_v0_2 != 0) {
        var_a1 = temp_a0;
        do {
            if (arg0 == *var_a1) {
                return var_v1;
            }
            var_v1 += 1;
            var_a1 += 0x18;
        } while (var_v1 < temp_v0_2);
    }
    return 0U;
}
void func_15060A30(s32, Game83300DispatchState *);
void func_15060B04(s32, Game83300DispatchState *, s32);
void func_1517F488(s32, s32, s32, s32, s32, s32);
void func_1506E8D8(void);

void func_1505E874(s32 arg0, void *arg1) {
    Game83300Actor *actor;
    Game83300AnimationRecord *records;
    f32 rate;
    f32 blend;
    Game83300AnimationRecord **model;
    u16 animation;
    s32 sound;

    actor = arg1;
    blend = 6.0f;
    if (actor->modelIndex == 0xFF) {
        return;
    }
    animation = actor->unk_106;
    model = D_800D1588[actor->modelIndex];
    records = model[-2];
    if (records == NULL) {
        return;
    }
    if (actor->unk_105 == 0) {
        actor->unk_10F = records[(s32)animation].unk_8;
        actor->unk_8A = 0;
        if (actor->unk_31C != NULL) {
            actor->unk_31C->unk_26 = 0;
        }
        if (actor->modelIndex == 0x5E && actor->unk_13D != 0) {
            blend = 0.0f;
        }
        if (records[(s32)animation].sound != 0) {
            sound = records[(s32)animation].sound;
            if (func_1506E46C(actor, &sound, 1) != 0) {
                if (sound != 0x33) {
                    func_15060A30(sound, (Game83300DispatchState *)actor);
                } else {
                    func_15060B04(sound, (Game83300DispatchState *)actor, 0x5DC0);
                }
            }
        }
    }
    actor->unk_F4 &= 0xFFF3FEB1;
    if (actor->unk_105 < 3) {
        u8 flags;
        u8 kind;
        Game83300ActorState *state;
        s32 next;
        struct108 *camera;

        flags = records[animation].phases[actor->unk_105].flags & 0xFE;
        actor->unk_10B &= ~1;
        actor->unk_10B |= records[animation].phases[actor->unk_105].flags & 1;
        if (actor->unk_127 != 0xFF && actor->unk_105 == 0) {
            state = actor->unk_31C;
            if (state != NULL) {
                camera = actor->camera;
                if (camera != NULL && state->unk_197 != 0) {
                    func_1517F488(0xFF, 0, 0, 0xB4, 0x14, camera->unk23D);
                }
            }
        }
        if (actor->unk_127 != 0xFF && actor->unk_1CA == 0) {
            s32 count;

            count = actor->unk_105;
            while (records[animation].phases[count].duration != 0) {
                count++;
            }
            if (count < 2) {
                count = 2;
            }
            if (count == actor->unk_105 + 1) {
                kind = records[animation].kind;
                if (actor->modelIndex == 0x9A) {
                    next = 0xE;
                } else if (actor->modelIndex == 0x53) {
                    next = 0xA;
                } else if (actor->unk_AD != 0) {
                    next = 4;
                } else if (((actor->unk_184 & 0x1F) == 0xE || (actor->unk_184 & 0x1F) == 0x13) &&
                           D_800BE9F0 != 0x34) {
                    next = 0xD;
                } else {
                    switch (kind) {
                    case 0x20:
                    case 0x21:
                    case 0x25:
                    case 0x26:
                    case 0x33:
                    case 0x34:
                    case 0x48:
                        next = 0;
                        break;
                    case 0x2D:
                    case 0x2E:
                    case 0x2F:
                        next = 7;
                        break;
                    case 0x2C:
                        next = 8;
                        break;
                    case 0x42:
                        next = 0xC;
                        break;
                    case 0x43:
                        next = 0xB;
                        break;
                    case 0xE:
                    case 0xF:
                        next = 0x10;
                        break;
                    case 0x10:
                        actor->unk_31C->unk_1AC = 1;
                        D_800D1580 = 0xFF010434;
                        next = 0;
                        func_1506E5FC();
                        D_800D1580 = 0xFF070169;
                        func_1506E8D8();
                        break;
                    default:
                        next = 1;
                        break;
                    }
                }
                func_1507CD64(actor, next);
                actor->unk_105 = 3;
                return;
            }
        }
        if (flags == 0xC8) {
            actor->unk_F4 |= 8;
            actor->unk_10B |= 1;
        }
        actor->unk_10C = flags * 100;
        rate = records[animation].phases[actor->unk_105].speed;
        rate /= 100.0f;
        animation = records[animation].phases[actor->unk_105].duration;
        if (animation != 0) {
            actor->unk_105++;
        }
        if (rate == 0.0f) {
            rate = 1.0f;
        }
    } else {
        actor->unk_10C = 20000;
        rate = 1.0f;
        animation = 0;
    }
    if (animation == 0) {
        actor->unk_F4 &= ~8;
        actor->unk_104 = 0;
        actor->unk_10B = 0;
        actor->unk_10F = 0;
        if (actor->kind == 1) {
            actor->unk_31C->unk_58 = 0;
            actor->unk_F8 &= 0xFEFFFDFF;
        }
    } else {
        func_1505E650(actor, animation, rate, blend, 0.0f, 0.0f, 0);
    }
}
void func_15060F28(u8 *, s32);
extern u8 D_800CC2D0[];

u8 *func_1505ED34(void) {
    s32 i;
    struct127 *tmp;

    for (i = 0, tmp = (struct127 *)&D_800CC2D0; i < 25 && tmp->interaction_state != 0; i++) {
        tmp++;
    }
    if (i == 25) {
        tmp = (struct127 *)&D_800CC2D0;
        for (i = 0; i < 25 && (tmp->interaction_state != 0x27 || tmp->unk1D4 != NULL); i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            func_15060F28((u8 *)tmp, 0);
        }
    }
    if (i == 25) {
        tmp = (struct127 *)&D_800CC2D0;
        for (i = 0; i < 25 && tmp->interaction_state != 0x27; i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            func_15060F28((u8 *)tmp, 0);
        }
    }
    if (i == 25 && tmp->interaction_state != 0) {
        func_15060F28((u8 *)tmp, 0);
    }
    func_1505F188((u8 *)tmp);
    return (u8 *)tmp;
}
extern u8 D_800CC2D0[];

struct127 *func_1505EEB0(s32 arg0, s32 *arg1) {
    struct127 *tmp = (struct127 *)&D_800CC2D0;
    s32 i = 0;

    while (i < 25 && arg0 != tmp->interaction_state) {
        i++;
        tmp++;
    }
    *arg1 = i;
    return tmp;
}
extern u8 D_800CC40F;
extern s32 D_800CC5FC;

struct127 *func_1505EEF4(s32 arg0) {
    struct127 *tmp = (struct127 *)&D_800CC2D0;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->unk13F)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
extern u8 D_800CC3F7;

struct127 *func_1505EFD0(s32 arg0) {
    struct127 *tmp = (struct127 *)&D_800CC2D0;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->unk127)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
extern u8 D_800CC2D4;

struct127 *func_1505F0AC(s32 arg0) {
    struct127 *tmp = (struct127 *)&D_800CC2D0;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->id)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
void func_150615DC(void *);

void func_1505F188(u8 *arg0) {
    s32 *p;
    f32 one;
    f32 initial;

    for (p = (s32 *)arg0; p < (s32 *)(arg0 + 0x32C); p++) {
        *p = 0;
    }
    one = 1.0f;
    initial = -10000.0f;
    *(s8 *)((u8 *)arg0 + 0x2FD) = 2;
    *(s16 *)((u8 *)arg0 + 0x38) = -0x2710;
    *(f32 *)((u8 *)arg0 + 0x14C) = one;
    *(f32 *)((u8 *)arg0 + 0x150) = one;
    *(f32 *)((u8 *)arg0 + 0x118) = initial;
    *(f32 *)((u8 *)arg0 + 0x180) = initial;
    *(f32 *)((u8 *)arg0 + 0x24) = 3.3f;
    *(u8 *)((u8 *)arg0 + 0x1DC) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0x127) = 0xFF;
    *(u16 *)((u8 *)arg0 + 0x84) = 0xFFFF;
    *(u8 *)((u8 *)arg0 + 0x13F) = 0xFF;
    *(s32 *)((u8 *)arg0 + 0x2C4) = (s32) (arg0 + 4);
    *(s8 *)((u8 *)arg0 + 0x2C8) = 1;
    *(s8 *)((u8 *)arg0 + 0x2C9) = 1;
    *(u8 *)((u8 *)arg0 + 4) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0x2CB) = 0x32;
    *(f32 *)((u8 *)arg0 + 0x48) = one;
    *(s8 *)((u8 *)arg0 + 0x6E) = (s8) ((func_150ADA20() % 50U) + 0x32);
    func_150615DC((void *) arg0);
    *(u8 *)((u8 *)arg0 + 0x1DD) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0x1DE) = 0xFF;
    *(u8 *)((u8 *)arg0 + 0x1DF) = 0xFF;
    *(s16 *)((u8 *)arg0 + 0x18C) = 0;
    *(s16 *)((u8 *)arg0 + 0x18E) = 0;
    *(s16 *)((u8 *)arg0 + 0x190) = 0;
    *(s16 *)((u8 *)arg0 + 0x192) = 0;
    *(s16 *)((u8 *)arg0 + 0x194) = 0;
    *(s16 *)((u8 *)arg0 + 0x196) = 0xA;
    *(s16 *)((u8 *)arg0 + 0x198) = 0xA;
    *(s16 *)((u8 *)arg0 + 0x19A) = 0;
    *(s16 *)((u8 *)arg0 + 0x19C) = 0;
}
typedef struct Game83300Input {
    u16 buttons;
    u8 pad2;
    s8 stickY;
} Game83300Input;

void func_15052408(void *);
void func_1506045C(void *, s32, s32, f32, s32);
void func_15052F58(s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_1506AF74(void);
void func_100109D0(s32);
void func_151C6EA0(void *, u8, s32);
extern s32 D_800CC288;
extern u8 D_800CC27C;
extern u8 D_800BE9A0;
extern u8 D_800BE616;
extern u8 D_1000EFB4[];
extern u8 D_80099428[];
extern u8 D_800CBFA8[];

void func_1505F298(Game83300Actor *arg0, Game83300Input *input) {
    s32 anim;
    s32 sound;
    f32 rate;
    f32 blend;
    f32 speed;
    s32 model;
    u8 sp77;
    f32 height;
    s32 stick;
    s32 buttons;
    f32 prevSpeed;
    s32 kind;
    s32 linked;
    u8 started;
    u8 mode;

    sp77 = arg0->unk_31C->unk_31;
    sound = 0;
    rate = 1.0f;
    speed = 0.0f;
    if (arg0->unk_104 != 0 || arg0->unk_1CA == 0) {
        arg0->unk_C0 = 0.0f;
        return;
    }
    if (arg0->unk_31C->unk_46 > 0 || arg0->unk_31C->unk_36 >= 100 || arg0->unk_31C->unk_6B != 0) {
        return;
    }
    height = arg0->vertical;
    if (arg0->unk_31C->unk_4E == 2) {
        height = arg0->vertical - 150.0f;
    } else if (arg0->unk_31C->unk_4F == 2) {
        height = 0.0f;
    } else if (arg0->unk_20 > 0.0f) {
        height += 50.0f;
    }
    if (arg0->unk_110 != 0) {
        buttons = input->buttons & ~0x2000;
    } else {
        buttons = input->buttons;
    }
    if (arg0->unk_AD != 0 && arg0->unk_31C->unk_95 == 0 && arg0->field_84 != 0x262) {
        if (arg0->unk_AD == 1) {
            speed = 2.0f;
            anim = 0;
            if ((D_800CC288 & 0x8000) && (D_800BE9F0 != 0x29 || arg0->unk_31C->unk_8 <= 0) &&
                arg0->unk_118 - 60.0f - 30.0f < arg0->unk_18) {
                func_15052408(arg0);
                arg0->unk_31C->unk_31 = 0;
                if (arg0->unk_31C->unk_7B != 7 && arg0->unk_31C->unk_7B != 8) {
                    arg0->unk_31C->unk_31 = 1;
                }
                arg0->unk_76 = arg0->unk_7A = arg0->unk_78 = arg0->unk_31C->unk_4C;
                if (arg0->unk_31C->unk_68 != 0 && ((arg0->unk_76 - arg0->unk_31C->unk_68 + 0x4000) & 0x8000)) {
                    arg0->speed = 0.0f;
                    arg0->unk_89 = 0xFF;
                }
                arg0->unk_AE = 0xC;
                arg0->unk_20 = 46.0f;
                arg0->unk_24 = 3.3f;
                arg0->unk_81 = 2;
                arg0->unk_83 = 0;
                anim = 0x32;
                speed = 0.0f;
            }
            arg0->unk_C0 = 0.0f;
            if ((D_800CC288 & 0x4000) && !(input->buttons & 0x10) && arg0->unk_31C->unk_22 < 105) {
                arg0->unk_31C->unk_22 = 15;
            }
            if (((arg0->speed > 2.0f && arg0->unk_31C->unk_21 != 0) ||
                 (arg0->unk_31C->unk_21 == 0 &&
                  (arg0->unk_31C->unk_22 > 0 || (!(input->buttons & 0x10) && (input->buttons & 0x4000))))) &&
                anim != 0x32) {
                speed = 9.0f;
                arg0->unk_83 = 0;
                if (arg0->unk_118 - 60.0f < arg0->unk_18) {
                    rate = 1.2f;
                    anim = 0x22;
                    arg0->unk_C0 = 15.0f;
                } else {
                    rate = 1.2f;
                    anim = 0xCE;
                    arg0->unk_C0 = 23.0f;
                }
            }
        }
        // RULE-EXCEPTION: uninitialised read, the ROM loads anim from 0x8C($sp) at 0x1505F61C with no store on the
        // path where unk_AD is neither 0 nor 1. Setting anim = 0 before the unk_AD test adds a store (score 2880).
        if (anim == 0) {
            speed = 10.0f;
            rate = 1.2f;
            anim = 0xD1;
            if (arg0->unk_118 - arg0->unk_18 < 70.0f) {
                anim = 0xCC;
                rate = 0.9f;
            }
            arg0->unk_C0 -= 0.2f;
            if (arg0->unk_C0 < 0.0f) {
                arg0->unk_C0 = 0.0f;
            }
        }
        if (arg0->unk_AD != 0 && arg0->unk_13C != 0) {
            speed = 7.0f;
            anim = 0xCB;
        }
        if (arg0->unk_31C->unk_11A != 0 || (arg0->unk_31C->unk_78 != 0 && arg0->unk_31C->unk_78 != 0x27)) {
            func_1506045C(arg0, 0, 0, height, 1);
        }
        if (anim != 0) {
            func_1505E650(arg0, anim, rate, speed, 0.0f, 0.0f, 0);
        }
        return;
    }
    if (arg0->unk_137 == 1) {
        anim = 0;
        if (arg0->unk_31C->unk_53 == 0) {
            stick = input->stickY;
            if (stick > 50) {
                rate = 2.2f;
                arg0->unk_31C->unk_54 = 0xC;
                anim = 0xEA;
                arg0->unk_137 = 0;
                arg0->unk_89 = 0x10;
                arg0->unk_81 = 1;
                arg0->unk_24 = 5.0f;
                arg0->unk_20 = 48.0f;
            } else if (stick < -50) {
                anim = 0x38;
                arg0->unk_137 = 0;
                arg0->unk_24 = 3.5f;
            }
        }
        if ((D_800CC288 & 0x8000) || arg0->unk_31C->unk_84 != 0) {
            arg0->unk_137 = 2;
            anim = 0x40;
            rate = 3.0f;
        }
        if (anim != 0) {
            func_1505E650(arg0, anim, rate, 4.0f, 0.0f, 0.0f, 0);
            return;
        }
    }
    kind = 0;
    linked = 0;
    anim = 0;
    if (arg0->unk_65 != 0) {
        model = D_800CBFA8[arg0->unk_65 * 0x32C];
        if ((model == 0x28 && D_800BE9F0 != 0x23) || model == 0x8A || model == 0x23) {
            kind = model + 1;
            linked = 1;
        }
    }
    if (kind != 0 || height <= 0.0f || arg0->unk_31C->unk_55 != 0) {
        arg0->unk_137 = 0;
        started = 0;
        blend = 0.0f;
        if ((D_800CC288 & 0x8000) && arg0->unk_31C->unk_11A != 1 && arg0->unk_31C->unk_11A != 3 &&
            (kind != 0 || (arg0->unk_13C < 100 && arg0->unk_8A == 0 && arg0->unk_89 != 0xFF))) {
            started = 1;
            blend = 15.0f;
            arg0->unk_100 &= 0xFE;
            if (linked != 0) {
                func_1506160C((u8 *)arg0, 1, 0xFF, 0, 0);
            }
            if (arg0->unk_31C->unk_17 != 0) {
                blend = 0.0f;
                anim = 0x279;
                rate = 1.25f;
                arg0->field_84 = 0;
                arg0->unk_8A = 10;
                arg0->unk_89 = 0xFF;
                arg0->unk_83 = 0xFF;
            } else if (arg0->unk_31C->unk_8 != 0) {
                arg0->unk_83 = 0xFF;
                arg0->unk_89 = 0xFF;
                started = 0;
                func_1505E650(arg0, 0x43, 1.3f, 2.0f, 0.0f, 0.0f, 0);
            } else {
                if (arg0->unk_31C->unk_1A != 0) {
                    anim = 0x32;
                    blend = 0.0f;
                    arg0->unk_89 = 0xFF;
                    arg0->unk_81 = 1;
                    arg0->unk_20 = 47.0f;
                    arg0->unk_24 = 6.0f;
                } else if (!(buttons & 0x2000) || arg0->unk_31C->unk_7B == 7 || arg0->unk_31C->unk_7B == 8) {
                    if (arg0->unk_89 != 0) {
                        arg0->unk_89 = 0;
                        arg0->unk_7A = arg0->unk_76 = arg0->unk_31C->unk_4C;
                    }
                    anim = 0x32;
                    if (arg0->speed < 9.0f) {
                        blend = 0.0f;
                        arg0->unk_31C->unk_31 = 1;
                    } else {
                        rate = 0.8f;
                        arg0->unk_31C->unk_31 = 2;
                        anim = 0x37;
                        if (arg0->unk_31C->unk_78 == 0x21) {
                            anim = 0x19E;
                            rate = 1.4f;
                        }
                    }
                    if (arg0->unk_31C->unk_7B == 7 || arg0->unk_31C->unk_7B == 8) {
                        arg0->unk_31C->unk_31 = 0;
                    }
                    if (arg0->unk_31C->unk_4E == 1) {
                        arg0->unk_20 = 40.0f;
                    } else {
                        arg0->unk_20 = 59.0f;
                    }
                    if (arg0->unk_31C->unk_4E == 2) {
                        arg0->unk_20 = 80.0f;
                        sound = 0x7E2;
                    }
                    arg0->unk_24 = 4.0f;
                    if ((arg0->unk_184 & 0x1F) == 0xC) {
                        arg0->unk_20 *= 0.7f;
                    }
                    if ((arg0->unk_184 & 0x1F) == 0x13) {
                        anim = 0x32;
                        arg0->unk_20 *= 0.55f;
                    }
                    if (D_800CC27C != 0) {
                        mode = 0x82;
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
                        // test here, so its wording and position are a guess; `started` is always 1 at this point.
                        // `mode = 2; if (started) { mode = 0x82; }` and `started ? 0x82 : 2` give the same bytes.
                        // Without it 0x1505FC10 li $v0,0x82 loads $t9 instead and the scratch registers after
                        // it shift (score 1195).
                        if (started) {
                        } else {
                            mode = 2;
                        }
                        arg0->unk_81 = mode;
                    } else {
                        arg0->unk_81 = 2;
                    }
                } else {
                    // RULE-EXCEPTION: self-restore, the ROM loads speed at 0x1505FC38 and stores it back at 0x1505FC84 (without it
                    // score 490).
                    prevSpeed = arg0->speed;
                    if (D_800CC27C == 0) {
                        arg0->unk_81 = 1;
                    } else {
                        arg0->unk_81 = 0x81;
                    }
                    blend = 0.0f;
                    rate = 1.08f;
                    arg0->unk_89 = 0x17;
                    arg0->unk_83 = 0x64;
                    anim = 0xEB;
                    if (D_800CC27C != 0) {
                        arg0->speed = prevSpeed;
                        arg0->unk_20 *= 1.4f;
                        arg0->unk_24 = 3.8f;
                    }
                }
            }
        }
        if (started) {
            if (sound != 0 && func_1506E46C(arg0, &sound, 1) != 0) {
                func_15060A30(sound, (Game83300DispatchState *)arg0);
            }
            sp77 = 0;
            if (kind != 0) {
                arg0->speed = 20.0f;
                if (kind == 0x29) {
                    func_15052F58(arg0->unk_65 - 1, 0xE);
                } else if (kind == 0x8B) {
                    func_15052F58(arg0->unk_65 - 1, 5);
                    arg0->speed = 30.0f;
                    if (D_800BE616 != 0) {
                        arg0->unk_7A = 0x3000;
                        if (arg0->unk_1C > 0.0f) {
                            arg0->unk_7A = 0xB000;
                        }
                    }
                } else if (kind == 0x24) {
                    func_15052F58(arg0->unk_65 - 1, 0xE);
                    arg0->speed = 27.0f;
                }
                arg0->unk_31C->unk_30 = 0;
                arg0->unk_125 = 0x14;
                arg0->unk_76 = arg0->unk_7A + 0x1200;
                arg0->unk_65 = 0;
                arg0->unk_89 = 0xFF;
                arg0->unk_20 = 30.0f;
                arg0->unk_31C->unk_31 = 0;
            }
            sound = 0;
            arg0->unk_31C->unk_55 = 0;
            if (arg0->unk_31C->unk_4E != 0) {
                arg0->unk_A9 = 5;
            }
            if (anim != 0xEB && anim != 0x279) {
                arg0->unk_83 = 0;
                arg0->vertical = 80.0f;
            }
            if (arg0->unk_31C->unk_4E != 2) {
                func_1505E650(arg0, anim, rate, 2.0f, blend, 0.0f, 0);
            }
            height = 25.0f;
            arg0->unk_B8 = 0.0f;
            arg0->unk_110 = 0;
            arg0->unk_100 &= 0x53;
        }
        anim = 0;
    }
    func_1506045C(arg0, buttons, D_800CC288, height, 0);
    {
        Game83300ActorState *state;
        u8 count;

        speed = 2.0f;
        if ((arg0->unk_31C->unk_98 != 0 || arg0->unk_31C->unk_95 != 0) && arg0->unk_8A == 0 && (D_800CC288 & 0x8000)) {
            arg0->unk_76 = arg0->unk_7A = arg0->unk_31C->unk_4C;
            arg0->unk_31C->unk_31 = 1;
            arg0->unk_80 = 10;
            arg0->unk_83 = 0;
            arg0->unk_100 |= 8;
            arg0->unk_89 = 0;
            arg0->unk_100 &= 0xDE;
            anim = 0x37;
            rate = 1.3f;
            if (arg0->unk_AD == 0) {
                arg0->unk_20 = 40.0f;
                arg0->unk_24 = 3.2f;
            }
            arg0->speed = arg0->unk_44 * 0.6f + 15.0f;
            if (arg0->unk_44 < 4.0f) {
                arg0->unk_76 = arg0->unk_7A = arg0->unk_76 + 0x8000;
            }
            arg0->unk_31C->unk_95 = 0;
            arg0->unk_31C->unk_97 = 0;
            if (arg0->unk_31C->unk_98 != 0) {
                func_151AE264(arg0);
            }
            arg0->unk_31C->unk_54 = 0;
        } else if ((D_800CC288 & 0x8000) && arg0->unk_31C->unk_4E == 0 && arg0->field_84 != 0x3B &&
                   arg0->field_84 != 0x3C && arg0->unk_137 == 0 && arg0->unk_13C == 0 &&
                   arg0->unk_31C->unk_95 == 0 && arg0->unk_31C->unk_31 == 0 && height > 55.0f &&
                   arg0->unk_118 != -10000.0f && arg0->unk_118 - arg0->unk_180 > 100.0f) {
            arg0->unk_24 = 6.0f;
            arg0->unk_81 = 1;
            arg0->unk_89 = 0x78;
            arg0->unk_137 = 0;
            anim = 0x3B;
            arg0->unk_1CC = arg0->unk_18;
        }
        if (D_800BE616 == 0 && sp77 != 0 && arg0->unk_AD == 0 && arg0->unk_13C < 101 && arg0->modelIndex != 0x96) {
            state = arg0->unk_31C;
            // RULE-EXCEPTION: copy, the ROM keeps a second copy of unk_31 (or $v0,$a0,$zero at 0x1506016C); reading the
            // member directly drops it (score 280).
            count = state->unk_31;
            if (count != 0 && state->unk_4E == 0) {
                if (state->unk_31 < 3) {
                    if ((D_800CC288 & 0x8000) && arg0->vertical > 1.0f) {
                        arg0->speed *= 0.3f;
                        state->unk_31 = 3;
                        speed = 6.0f;
                        anim = 0xE9;
                        arg0->unk_20 = 0.0f;
                        arg0->unk_81 = 1;
                        arg0->unk_1CC = arg0->unk_18;
                        arg0->unk_24 = 1.0f;
                        if (arg0->field_84 != 0xE9) {
                            func_100109D0((s32)arg0);
                            func_1000FA64(0x61E, arg0->unk_14, arg0->unk_18, arg0->unk_1C, 0x7FFF, 500, 200, D_1000EFB4,
                                          (s32)arg0, (s32)D_80099428, 0, 0);
                            func_151C6EA0((u8 *)arg0, 0xFF, 1);
                        }
                    }
                } else {
                    state->unk_31 += D_800BE9A0;
                    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
                    // test here, so its wording and position are a guess; `anim != 0`, or a deleted store guarded by
                    // the test, gives the same bytes. Without it 0x150602AC addu $t6,$v0,$t5 adds
                    // $a1 instead (score 10).
                    if (anim == 0) {
                    }
                    if (arg0->unk_31C->unk_31 < 13) {
                        arg0->unk_20 = 8.0f;
                    }
                    if (arg0->unk_31C->unk_31 < 17) {
                        arg0->unk_4C += 0.25f;
                    } else {
                        arg0->unk_4C += (0.6f - arg0->unk_4C) * 0.1f;
                    }
                    anim = 0xE9;
                    rate = arg0->unk_4C;
                    arg0->unk_31C->unk_3C = 6;
                    if ((!(input->buttons & 0x8000) && arg0->unk_31C->unk_31 >= 19) || arg0->unk_31C->unk_31 >= 62) {
                        arg0->unk_89 = 0xFF;
                        arg0->unk_100 = 0x55;
                        arg0->unk_31C->unk_31 = 0;
                        arg0->unk_24 = 4.5f;
                        func_1506AF74();
                        anim = 0;
                    } else {
                        arg0->unk_80 = 1;
                        arg0->unk_AA = 0x4B;
                        arg0->unk_83 = 1;
                        if (arg0->unk_20 < -8.0f) {
                            arg0->unk_20 = -8.0f;
                        }
                    }
                }
            }
        }
    }
    if (anim != 0) {
        func_1505E650(arg0, anim, rate, speed, 0.0f, 0.0f, 0);
    }
    if (sound != 0) {
        func_15060A30(sound, (Game83300DispatchState *)arg0);
    }
    if ((arg0->unk_81 & 7) == 2 && !(input->buttons & 0x8000)) {
        arg0->unk_81--;
        arg0->unk_24 = 6.2f;
    }
}

extern s32 D_800BE9E4;
extern u16 *D_800CC284;
s32 func_15080738(s32);
s32 func_15065A5C(void *, s32, s32, f32, s32, s32, s32, s32, s32);
void func_150642AC(void *, s32, f32, s32, s32);

void func_1506045C(void *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4) {
    s32 flag;
    s32 desired;
    s32 expired;
    s32 special;
    s32 result = 0;
    s32 saved;

    if (D_800C35EA != 1) {
        special = 0;
        flag = 0;
        expired = 0;
        if (*(u16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x72) != 0 && arg4 == 0) {
            if (D_800BE9E4 < *(u16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x72)) {
                *(u16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x72) -= D_800BE9E4;
            } else {
                expired = 1;
                *(u16 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x72) = 0;
            }
        }
        desired = (*(u8 **)((u8 *)arg0 + 0x31C))[0x75];
        desired &= ~0x80;
        if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x7C] != 0 && desired == 0) {
            desired = (*(u8 **)((u8 *)arg0 + 0x31C))[0x7C];
        }
        if (D_800BE9F0 != 0x29 && D_800BE9F0 != 0x2E &&
            (*(u8 **)((u8 *)arg0 + 0x31C))[0x78] == 0 && (*D_800CC284 & 0x20)) {
            if (func_15080738(desired)) {
                desired = 0x1A;
            }
        }
        if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x78] == 0x1A) {
            desired = 0x1A;
        }
        if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x78] == 0x2A) {
            desired = 0x2A;
        }
        if (((u8 *)arg0)[0x13C] != 0 || ((u8 *)arg0)[0x137] != 0) {
            if (arg4 == 0) {
                desired = 0;
            } else {
                special = 1;
            }
        }
        if (((u8 *)arg0)[0x65] != 0 && arg4 == 0) {
            switch (D_800CBFA8[((u8 *)arg0)[0x65] * 0x32C]) {
            case 0x23:
            case 0x8A: desired = 0x1B; break;
            case 0xC: desired = 8; break;
            case 0x28: desired = 0; break;
            default: desired = 0xE; break;
            }
        }
        if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x17] != 0) {
            desired = 0x3C;
        }
        if (arg4 == 0 && *(u8 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x78) &&
            desired != ((*(u8 **)((u8 *)arg0 + 0x31C))[0x78] & ~0x80)) {
            saved = (*(u8 **)((u8 *)arg0 + 0x31C))[0x75];
            (*(u8 **)((u8 *)arg0 + 0x31C))[0x75] = (*(u8 **)((u8 *)arg0 + 0x31C))[0x78];
            func_1506045C(arg0, arg1, arg2, arg3, 1);
            (*(u8 **)((u8 *)arg0 + 0x31C))[0x75] = saved;
            (*(u8 **)((u8 *)arg0 + 0x31C))[0x78] = 0;
        }
        if (((u8 *)arg0)[0x104] != 0) {
            flag = 1;
            arg2 = 0;
            arg1 = 0;
        }
        if (desired != 0 && (*(u8 **)((u8 *)arg0 + 0x31C))[0x4E] == 0) {
            result = func_15065A5C(arg0, arg1, arg2, arg3, arg4, desired, flag, expired, special);
        }
        if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x7B] != 0 || (arg2 & 0x4000)) {
            func_150642AC(arg0, arg2, arg3, special, result);
        }
    }
}

void func_1000F85C(u16, s32, s32);
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
u16 func_10010E78(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
u16 func_10010BE8(u16, s32, s32, s32, s32, s32, s32);
s32 func_1001147C(u16);

void func_15060778(s32 arg0, Game83300DispatchState *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 channel;
    u32 handle;
    u16 *slot;

    handle = 0;
    slot = 0;
    if (arg6 & 8) {
        channel = 0;
    } else {
        channel = (*(u32 *)&arg1->pad_0[0x184] >> 3) & 0x30;
    }
    switch (arg6 & 3) {
    case 1:
        slot = (u16 *)&arg1->pad_0[0x8C];
        handle = *(u16 *)&arg1->pad_0[0x8C];
        break;
    case 2:
    case 3:
        slot = (u16 *)&arg1->pad_0[0x8E];
        handle = *(u16 *)&arg1->pad_0[0x8E];
        if ((arg6 & 3) == 2) {
            break;
        }
        if ((func_1001147C(handle) == arg0) & 0x7FFF) {
            if (arg6 & 4) {
                func_1000F91C(handle, (u16)(arg2 + channel * 50),
                              (s16)(arg1->pad_0[0x13F] * 10 + arg3), channel & 0xFF, 0,
                              (s32)*(f32 *)&arg1->pad_0[0x14],
                              (s32)*(f32 *)&arg1->pad_0[0x18],
                              (s32)*(f32 *)&arg1->pad_0[0x1C], arg4, arg5);
            } else {
                func_1000F85C(handle, 0x10, arg3);
                func_1000F85C(handle, 8, arg2 + channel * 50);
            }
            return;
        }
        arg0 |= 0x8000;
        break;
    }
    if (arg6 & 4) {
        handle = func_10010E78(handle, arg0, (u16)(arg2 + channel * 50),
                              (s16)arg3, channel, 0,
                              (s32)*(f32 *)&arg1->pad_0[0x14],
                              (s32)*(f32 *)&arg1->pad_0[0x18],
                              (s32)*(f32 *)&arg1->pad_0[0x1C], arg4, arg5);
    } else {
        handle = func_10010BE8(handle, arg0, (u16)(arg2 + channel * 50),
                              0x40, arg3, channel, 1);
    }
    if (slot != 0) {
        *slot = handle;
    }
}

/* Call context: func_10010344: unique active project prototype */
s32 func_10010344(s32, s32, u32, s16, s32);
void func_10010630(u16, Game83300DispatchState *, s32, s32, s32);
void func_15060778(s32, Game83300DispatchState *, u16, s32, s32, s32, s32);

void func_15060A30(s32 arg0, Game83300DispatchState *arg1) {
    if (arg1->field_318 == 0) {
        func_10010344((u16)arg0, (s32)arg1, 0x6D60U, 0x1F4, 0x9C4);
        return;
    }
    func_15060778(arg0, arg1, 0x5DC0, 0, 0x1F4, 0x9C4, 1);
}

void func_15060A9C(s32 arg0, Game83300DispatchState *arg1) {
    if (arg1->field_318 == 0) {
        func_10010630((u16)arg0, arg1, 0x5DC0, 0x1F4, 0x9C4);
        return;
    }
    func_15060778(arg0, arg1, 0x5DC0, 0, 0x1F4, 0x9C4, 0);
}
void func_15060B04(s32 arg0, Game83300DispatchState *arg1, s32 arg2) {
    if (arg1->field_318 == 0) {
        func_10010630((u16)arg0, arg1, arg2, 0x1F4, 0x9C4);
        return;
    }
    func_15060778(arg0, arg1, (u16)arg2, 0, 0x1F4, 0x9C4, 0);
}
void func_10010154(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15060B70(u16 arg0, s32 arg1) {
    func_10010154(arg0, arg1, 0x6D60, 0x1F4, 0x9C4);
}
s32 func_15060BA4(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0x1CA);
    if (temp_v0 == 6) {
        return 0;
    }
    *(u8 *)((u8 *)arg0 + 0x1CA) = temp_v0 + arg1;
    if (*(u8 *)((u8 *)arg0 + 0x1CA) >= 7) {
        *(u8 *)((u8 *)arg0 + 0x1CA) = 6U;
    }
    return 1;
}
typedef struct Game83300Motion {
    u8 pad0[0x10];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    u8 pad1C[0x14];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 pad3C[4];
} Game83300Motion;

typedef struct Game83300MotionInfo {
    u8 pad0[0x14];
    s16 scale;
    u8 pad16[0x11];
    u8 motionIndex;
} Game83300MotionInfo;

typedef struct Game83300MotionOwner {
    u8 pad0[4];
    u8 index;
    u8 pad5[0xF];
    f32 fallbackX;
    f32 fallbackY;
    f32 fallbackZ;
    u8 pad20[0x130];
    f32 scale;
    u8 pad154[0x68];
    s16 resultX;
    s16 resultY;
    s16 resultZ;
    u8 pad1C2[0x12];
    Game83300Motion *motions;
} Game83300MotionOwner;

extern u8 D_800C3E90;
extern u8 *D_800D1C90[];

void func_15060BE0(struct127 *arg0) {
    f32 pad0;
    f32 pad1;
    f32 pad2;
    f32 pad3;
    f32 sp4;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f16;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f18;
    f32 var_f2;
    s32 var_v0;
    struct124 *temp_v0;
    u8 *temp_a2;

    var_v0 = 0;
    if (arg0->id != 0xFF) {
        if ((arg0->unk1D4 != 0) && (D_800C3E90 == 0)) {
            temp_v0 = (struct124 *)D_800D1C90[arg0->id];
            temp_a2 = (u8 *)arg0->unk1D4;
            temp_a2 += *(u8 *)((u8 *)temp_v0 + 0x27) << 6;
            temp_f2 = (f32) *(s16 *)((u8 *)temp_v0 + 0x14) * arg0->y_scale;
            if (temp_f2) {
                temp_f12 = *(f32 *)(temp_a2 + 0x10);
                temp_f14 = *(f32 *)(temp_a2 + 0x14);
                temp_f16 = *(f32 *)(temp_a2 + 0x18);
                temp_f0 = sqrtf((temp_f12 * temp_f12) + (temp_f14 * temp_f14) + (temp_f16 * temp_f16));
                var_f18 = temp_f0;
                if (temp_f0) {
                    var_f18 = temp_f2 / temp_f0;
                }
                var_f2 = temp_f12 * var_f18;
                var_f0 = temp_f14 * var_f18;
                sp4 = temp_f16 * var_f18;
            } else {
                var_f0 = (sp4 = 0.0f);
                var_f2 = var_f0;
            }
            var_v0 = 1;
            *(s16 *)((u8 *)arg0 + 0x1BC) = (s16) (s32) (*(f32 *)(temp_a2 + 0x30) + var_f2);
            *(s16 *)((u8 *)arg0 + 0x1BE) = (s16) (s32) (*(f32 *)(temp_a2 + 0x34) + var_f0);
            *(s16 *)((u8 *)arg0 + 0x1C0) = (s16) (s32) (*(f32 *)(temp_a2 + 0x38) + sp4);
        }
    }
    if (var_v0 == 0) {
        *(s16 *)((u8 *)arg0 + 0x1BC) = (s16) (s32) arg0->x_position;
        *(s16 *)((u8 *)arg0 + 0x1BE) = (s16) (s32) arg0->y_position;
        *(s16 *)((u8 *)arg0 + 0x1C0) = (s16) (s32) arg0->z_position;
    }
}
typedef struct Game83300ActorLink {
    s32 active;
    u8 pad4[0x61];
    u8 owner_index;
    u8 pad66[0x2C6];
} Game83300ActorLink;

void func_15060D54(Game83300ActorLink *arg0) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((((Game83300ActorLink *)&D_800CC2D0)[i].active != 0) &&
            ((arg0 - (Game83300ActorLink *)&D_800CC2D0) + 1 == ((Game83300ActorLink *)&D_800CC2D0)[i].owner_index)) {
            ((Game83300ActorLink *)&D_800CC2D0)[i].owner_index = 0;
        }
    }
}

typedef struct Game83300CleanupHeader {
    u16 flags;
    u8 released;
} Game83300CleanupHeader;
typedef struct Game83300CleanupChild {
    u8 pad0[0x11C];
    s32 allocation;
} Game83300CleanupChild;
typedef struct Game83300CleanupActor {
    u8 pad0[5], kind, pad6[0x139], slot, pad140[4];
    Game83300CleanupHeader *header;
    u8 pad148[0x90];
    s32 allocation1D8;
    u8 pad1DC[0x84];
    s32 allocation260;
    // RULE-EXCEPTION: value-neutral cast, pointer member converted at the call (move a0,v0 at +0x214); s32 members score 405/645
    void *allocations[3];
    u8 pad270[0x60];
    s32 allocation2D0;
    u8 *effect;
    u8 pad2D8[0x2C];
    s32 viewAllocations[4];
    void *allocation314;
    u8 pad318[4];
    Game83300CleanupChild *child;
    u8 pad320[4];
    s32 allocation324;
} Game83300CleanupActor;

s32 func_1514D310(void *);
void func_151695F0(void *, u8);
void func_15084558(void *);
void func_150626EC(s32, s32);
void func_1504AF10(void *, s32, s32);
void func_1503E260(s32);
void func_10004074(s32);
void func_100043B4(s32, s32);
void func_10010AA8(u8 *);
s32 func_150303E4(void *);
void func_15060D54(Game83300ActorLink *);
void func_15188AD0(s32);
extern u8 *D_800D210C;

void func_15060F28(u8 *arg0, s32 arg1) {
    u8 i;

    func_1514D310(arg0);
    func_151695F0(arg0, 0);
    if (((Game83300CleanupActor *)arg0)->kind != 2 && ((Game83300CleanupActor *)arg0)->kind != 3) {
        func_15084558(arg0);
        func_150626EC((s32)arg0, arg1);
    }
    if (arg1 == 1) {
        func_1504AF10(arg0, 1, 0);
        func_1503E260((arg0 - (u8 *)&D_800CC2D0) / 0x32C);
    }
    if (((Game83300CleanupActor *)arg0)->slot != 0xFF) {
        if (arg1 != 2) {
            if (((Game83300CleanupActor *)arg0)->header != NULL) {
                Game83300CleanupHeader *header;

                // RULE-EXCEPTION: once-used copy, header is re-read into a second register (move v1,v0 at +0xBC); a single read scores 610
                header = ((Game83300CleanupActor *)arg0)->header;
                if (header->flags & 0x20) {
                    header->released = 1;
                    D_800D210C[((Game83300CleanupActor *)arg0)->slot] = 0;
                } else if (header->flags & 1) {
                    D_800D210C[((Game83300CleanupActor *)arg0)->slot] = 0;
                } else {
                    header->released = 1;
                    D_800D210C[((Game83300CleanupActor *)arg0)->slot] &= 0x80;
                }
            } else {
                D_800D210C[((Game83300CleanupActor *)arg0)->slot] &= 0x80;
            }
        } else {
            D_800D210C[((Game83300CleanupActor *)arg0)->slot] = 0;
        }
    }
    if (((Game83300CleanupActor *)arg0)->allocation260 != 0) {
        func_10004074(((Game83300CleanupActor *)arg0)->allocation260);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[0] != 0) {
        func_10004074((s32)((Game83300CleanupActor *)arg0)->allocations[0]);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[1] != 0) {
        func_10004074((s32)((Game83300CleanupActor *)arg0)->allocations[1]);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[2] != 0) {
        func_10004074((s32)((Game83300CleanupActor *)arg0)->allocations[2]);
    }
    if (((Game83300CleanupActor *)arg0)->allocation1D8 != 0) {
        func_10004074(((Game83300CleanupActor *)arg0)->allocation1D8);
    }
    if (((Game83300CleanupActor *)arg0)->effect != 0) {
        func_1516972C(((Game83300CleanupActor *)arg0)->effect);
    }
    if (((Game83300CleanupActor *)arg0)->viewAllocations[0] != 0) {
        for (i = 0; i <= D_80082FA0; i++) {
            func_100043B4(((Game83300CleanupActor *)arg0)->viewAllocations[i], 4);
        }
    }
    if (((Game83300CleanupActor *)arg0)->allocation314 != 0) {
        func_100043B4((s32)((Game83300CleanupActor *)arg0)->allocation314, 4);
    }
    if (((Game83300CleanupActor *)arg0)->allocation2D0 != 0) {
        func_10004074(((Game83300CleanupActor *)arg0)->allocation2D0);
    }
    if (((Game83300CleanupActor *)arg0)->allocation324 != 0) {
        func_10004074(((Game83300CleanupActor *)arg0)->allocation324);
    }
    if (((Game83300CleanupActor *)arg0)->child != NULL && ((Game83300CleanupActor *)arg0)->child->allocation != 0) {
        func_10004074(((Game83300CleanupActor *)arg0)->child->allocation);
    }
    func_10010AA8(arg0);
    func_150303E4(arg0);
    func_15060D54((Game83300ActorLink *)arg0);
    func_15188AD0((s32)arg0);
    if (((Game83300CleanupActor *)arg0)->child != NULL) {
        func_10004074((s32)((Game83300CleanupActor *)arg0)->child);
    }
    func_1505F188(arg0);
}

/* Call context: func_1505A630: unique active declaration in the allowed source */
extern s32 D_800D2108;

typedef struct Game83300PathRider {
    u8 unk_0[0x68];
    s16 angle;
} Game83300PathRider;

typedef struct Game83300PathActor {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x2FC];
    Game83300PathRider *rider;
} Game83300PathActor;

void func_150611E8(u8 *arg0, s32 arg1) {
    s32 count;
    // RULE-EXCEPTION: uninitialised read, the reference loads best's home before any store (0x1506127C lw $t4,0x30($sp) ahead of the loop; 0x15061444 lw $t4,0x30($sp) on the blez path); initialising it scores 1085
    s32 best;
    s32 i;
    s32 bestDist;
    s16 x;
    s16 z;
    s32 angle;
    f32 speed;
    f32 scale;
    s32 dx;
    s32 dz;
    // RULE-EXCEPTION: once-used copy, the u16 argument is narrowed before the rider test (0x150615A0 andi $a1,$v0,0xFFFF in the beqz delay slot) while the rider store ors the raw result (0x150615AC ori $t9,$v0,0x1); passing angle directly scores 400
    u16 heading;

    count = ((u8 *)D_800D2108)[arg1];
    if (count >= 3) {
        x = ((Game83300PathActor *)arg0)->x;
        z = ((Game83300PathActor *)arg0)->z;
        bestDist = 0x7FFFFFFF;
        for (i = 0; i < count; i++) {
            dx = x - D_800D2104[arg1][i].x;
            dz = z - D_800D2104[arg1][i].z;
            if (dx * dx + dz * dz < bestDist) {
                best = i;
                bestDist = dx * dx + dz * dz;
            }
        }
        if (best != 0 && best != count - 1) {
            if (bestDist > 0x6D60) {
                s32 nextDist;

                dx = x - D_800D2104[arg1][best + 1].x;
                dz = z - D_800D2104[arg1][best + 1].z;
                nextDist = dx * dx + dz * dz;
                dx = x - D_800D2104[arg1][best - 1].x;
                dz = z - D_800D2104[arg1][best - 1].z;
                if (dx * dx + dz * dz < nextDist) {
                    best--;
                }
            }
            if (D_800D2104[arg1][best + 1].unk_6 == 0) {
                speed = 8.0f;
            } else {
                speed = D_800D2104[arg1][best + 1].unk_6;
            }
            scale = speed * 0.0025f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            angle = func_1505A630(D_800D2104[arg1][best + 1].x - D_800D2104[arg1][best].x,
                                  D_800D2104[arg1][best].z - D_800D2104[arg1][best + 1].z, 0);
            heading = angle;
            if (((Game83300PathActor *)arg0)->rider != NULL && speed > 20.0f) {
                ((Game83300PathActor *)arg0)->rider->angle = angle | 1;
            }
            func_150593C4((s32)arg0, heading, speed, scale);
        }
    }
}
void func_150615DC(void *arg0) {
    u8 *p = arg0;

    p[7] = 0xFF;
    p[8] = 0xFF;
    p[0xF] = p[0xA] = p[9] = 0;
    p[0xE] = 0xFF;
    p[0xD] = 0xFF;
    p[0xC] = 0xFF;
    p[0xB] = 0xFF;
}
extern s32 D_800DBFF4;

void func_1506160C(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    s32 temp_a3;
    s32 var_v1;
    s32 var_a2;

    if (arg1 >= 8) {
        if (arg1 != 0xA) {
            if (arg1 == 8) {
                var_v1 = 1 << arg4;
                *(u8 *)((u8 *)arg0 + 0xF) = (u8) (*(u8 *)((u8 *)arg0 + 0xF) | var_v1);
                var_a2 = 0;
            } else {
                var_v1 = 1 << arg4;
                *(u8 *)((u8 *)arg0 + 0xF) = (u8) (*(u8 *)((u8 *)arg0 + 0xF) & ~var_v1);
                var_a2 = 0xFF;
            }
            temp_a3 = var_v1 * 0x10;
            if (*(u8 *)((u8 *)arg0 + 0xF) & temp_a3) {
                *(s8 *)((u8 *)(arg0 + arg4) + 0xB) = var_a2;
            }
            *(u8 *)((u8 *)arg0 + 0xF) = (u8) (*(u8 *)((u8 *)arg0 + 0xF) & ~temp_a3);
        } else {
            *(u8 *)((u8 *)arg0 + 0xF) = (u8) (*(u8 *)((u8 *)arg0 + 0xF) | ((1 << arg4) * 0x10));
            var_a2 = 0;
        }
        if ((*(u8 *)((u8 *)arg0 + 0x2FD) != 0) || (*((u8 *)&D_800DBFF4 + arg4) != 0)) {
            *(s8 *)((u8 *)(arg0 + arg4) + 0xB) = var_a2;
        }
    } else if (arg1 >= (s32) *(u8 *)((u8 *)arg0 + 0xA)) {
        if (arg1 == 4) {
            *(u8 *)((u8 *)arg0 + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)arg0 + 7) = 0U;
            *(u8 *)((u8 *)arg0 + 8) = 0xFFU;
            *(s8 *)((u8 *)arg0 + 9) = 0x20;
        } else if (arg1 == 5) {
            *(u8 *)((u8 *)arg0 + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)arg0 + 8) = 0U;
            *(s8 *)((u8 *)arg0 + 9) = 0x20;
        } else if (arg1 == 6) {
            *(u8 *)((u8 *)arg0 + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)arg0 + 8) = 0U;
            *(s8 *)((u8 *)arg0 + 9) = 8;
        } else if (arg1 == 2) {
            *(u8 *)((u8 *)arg0 + 0xA) = (u8) arg1;
            *(u8 *)((u8 *)arg0 + 8) = arg2;
            *(s8 *)((u8 *)arg0 + 9) = arg3;
        } else if (arg1 == 1) {
            *(u8 *)((u8 *)arg0 + 0xA) = 0U;
            *(u8 *)((u8 *)arg0 + 7) = arg2;
            *(u8 *)((u8 *)arg0 + 8) = arg2;
        }
        if (D_800DBFF4 != 0) {
            *(u8 *)((u8 *)arg0 + 7) = (u8) *(u8 *)((u8 *)arg0 + 8);
        }
    }
}
/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);
extern s32 D_80082FA0;

void func_150617BC(u8 *arg0) {
    s32 i;
    s32 mask;
    s32 value;

    if (*(s32 *)arg0 != 0) {
        mask = 1;
        for (i = 0; i <= D_80082FA0; i++) {
            if (arg0[0xF] & mask) {
                if (arg0[i + 0xB] > 0) {
                    if (((u8 *)&D_800DBFF4)[i] == 0) {
                        value = arg0[i + 0xB] - 50;
                        if (value < 0) {
                            value = 0;
                        }
                    } else {
                        value = 0;
                    }
                    arg0[i + 0xB] = value;
                }
            } else {
                if (arg0[i + 0xB] < 0xFF) {
                    if (((u8 *)&D_800DBFF4)[i] == 0) {
                        value = arg0[i + 0xB] + 50;
                        if (value > 0xFF) {
                            value = 0xFF;
                        }
                    } else {
                        value = 0xFF;
                    }
                    arg0[i + 0xB] = value;
                }
            }
            mask <<= 1;
        }
        if (arg0[0xA] != 0) {
            if (arg0[8] != arg0[7]) {
                if (arg0[7] < arg0[8]) {
                    value = arg0[9] + arg0[7];
                    if (arg0[8] < value) {
                        value = arg0[8];
                    }
                } else {
                    value = arg0[7] - arg0[9];
                    if (value < arg0[8]) {
                        value = arg0[8];
                    }
                }
                arg0[7] = value;
            }
            if (arg0[8] == arg0[7]) {
                if (arg0[0xA] == 6) {
                    func_15060F28(arg0, 1);
                } else if (arg0[0xA] == 5) {
                    func_15060F28(arg0, 2);
                } else {
                    arg0[0xA] = 0;
                }
            }
        }
    }
}
s32 func_1506196C(u8 *arg0, s32 arg1) {
    s32 var_v1;

    var_v1 = *(u8 *)((u8 *)arg0 + 7) * *(u8 *)((u8 *)(arg0 + arg1) + 0xB);
    if (var_v1 == 0xFE01) {
        var_v1 = 0xFF;
    } else {
        var_v1 >>= 8;
    }
    return var_v1;
}
s32 func_150623F4(u8 *);                            /* extern */
void *func_15083E90(u8);                            /* extern */

void func_150619A8(void) {
    s32 count;
    s32 i;
    u8 indices[25];
    s32 j;
    Game83300AiActor *other;

    count = 0;
    for (i = 0; i < 25; i++) {
        Game83300AiActor *actor = &AI_ACTORS[i];

        if (actor->kind == 0) {
            continue;
        }
        if (actor->unk_2FD != 0) {
            actor->unk_2FD--;
        }
        func_150617BC((u8 *)actor);
        if (func_150623F4((u8 *)actor) != 0) {
            actor->unk_2FA |= 1;
        } else {
            actor->unk_2FA &= ~1;
            if (actor->unk_20B[0] != 0 || actor->unk_20B[1] != 0 || actor->unk_20B[2] != 0 || actor->unk_20B[3] != 0) {
                indices[count] = i;
                count++;
            }
        }
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: once-used index copy, without it IDO hoists the 0x32C multiply (li s7,812 + multu replace the sll/subu chain at 0x15061AA0); AI_ACTORS[indices[i]] scores 2325
            s32 index = indices[i];
            Game83300AiActor *target = &AI_ACTORS[index];

            for (j = 0; j < 4; j++) {
                if (target->unk_20B[j] != 0) {
                    other = func_15083E90(target->unk_20B[j]);
                    if (other != NULL && (other->unk_2FA & 1)) {
                        target->unk_2FA |= 1;
                        break;
                    }
                }
            }
        }
    }
}
/* Shared model-specific updates. The 0x15061FA8..0x1506208C branch selects
 * model 75 (Haybot); within that branch +0x69 is its selector phase.
 * Do not name this entire routine or the shared actor field after Haybot.
 */
typedef struct Game83300ModelActor {
    s32 active;
    u8 modelIndex;
    u8 pad5[0x63];
    u8 unk_68[2];
    u8 pad6A[2];
    u8 unk_6C[2];
    u8 pad6E[0x16];
    u16 unk_84;
    u8 pad86[0x14E];
    s32 unk_1D4;
    u8 pad1D8[0x114];
    s32 unk_2EC;
    u8 pad2F0[0xA];
    u8 visible;
    u8 pad2FB[0x31];
} Game83300ModelActor;

typedef struct Game83300ModelState {
    f32 spin;
    f32 tilt;
    s8 jitter;
    s8 pulse;
    s8 pulseStep;
    u8 morph[4];
    u8 timer;
    u8 fade;
} Game83300ModelState;

typedef struct Game83300MorphOffsets {
    u8 values[4];
} Game83300MorphOffsets;

struct Game83300MorphObject;
void func_15062D10(s32, s32, s32, s32, s32, s32);
void func_15062E24(s32, s32, s32, s32, s32, s32, s32);
void func_15062FC0(struct Game83300MorphObject *, s32, s32, s32, s32, s32, s32, s32);
void func_1501B660(void *, f32 *, s32);
void func_150F1CB0(void *);
extern Game83300ModelState D_800CC298;
/* The unit's last .data object, 0x800860F0 (see D_800860C0). */
Game83300MorphOffsets D_800860F0 = { { 4, 6, 4, 5 } };
extern s32 D_8009942C[];
extern f32 D_80099690;
extern s32 *D_800C4020[];

void func_15061B4C(void) {
    Game83300ModelActor *actor;
    s32 kind;
    s32 slot;
    u16 mode;
    u8 done[10];

    func_100226F0(done, sizeof(done));
    for (slot = 0; slot < 25; slot++) {
        actor = &((Game83300ModelActor *)D_800CC2D0)[slot];
        if (actor->active != 0 && actor->visible != 0) {
            kind = actor->modelIndex;
            if (kind == 0x13 && done[0] == 0) {
                func_15062D10(kind, 0x5E, 0, -1, 0, 0);
                func_15062D10(kind, 0x60, 0, -1, 0, 0);
                func_15062D10(kind, 0x62, 0, -1, 0, 0);
                func_15062D10(kind, 0x64, 0, -1, 0, 0);
                done[0] = 1;
            } else if (kind == 0x23 && done[1] == 0) {
                func_15062D10(kind, 0x1E9, 0, -1, 0, 0);
                func_15062D10(kind, 0x1EB, 0, -1, 0, 0);
                func_15062D10(kind, 0x1ED, 0, -1, 0, 0);
                func_15062D10(kind, 0x1EF, 0, -1, 0, 0);
                done[1] = 1;
            } else if (kind == 0x24 && done[2] == 0) {
                if (func_150ADA20() % 1000 < 300) {
                    D_800CC298.jitter = func_150ADA20() % 5 - 2;
                }
                func_15062D10(kind, 4, -4, D_800CC298.jitter, 0, 0);
                if (D_800C4020[kind] != NULL) {
                    func_15062E24(kind, D_800C4020[kind][0], 0x37, 0, D_800CC298.tilt, 2, 1);
                    func_15062E24(kind, D_800C4020[kind][1], 0x27, 0x37, D_800CC298.spin, 1, 0);
                }
                D_800CC298.spin += -4.0f * D_800BE9E4;
                if (D_800CC298.spin <= 0.0f) {
                    D_800CC298.spin += 360.0f;
                }
                D_800CC298.tilt += -0.5f * D_800BE9E4;
                if (D_800CC298.tilt <= 0.0f) {
                    D_800CC298.tilt += 360.0f;
                }
                done[2] = 1;
            } else if (kind == 0x2C && done[3] == 0) {
                if (D_800CC298.pulse > 0x28) {
                    D_800CC298.pulseStep = -1;
                } else if (D_800CC298.pulse <= 0) {
                    D_800CC298.pulseStep = 1;
                }
                D_800CC298.pulse += D_800CC298.pulseStep;
                func_15062D10(kind, 0xAA, D_800CC298.pulse, 0, 0, 1);
                done[3] = 1;
            } else if (kind == 0x3A && done[4] == 0) {
                f32 weights[4];
                s32 i;
                Game83300MorphOffsets offsets;

                offsets = D_800860F0;
                if (actor->unk_1D4 != 0) {
                    for (i = 0; i < 4; i++) {
                        weights[i] = (func_150489B0(D_800CC298.morph[i]) + 1.0f) * 0.5f;
                        D_800CC298.morph[i] += offsets.values[i];
                    }
                    func_1501B660(actor, weights, 1);
                    done[4] = 1;
                }
            } else if (kind == 0x3F && done[5] == 0) {
                func_15062D10(kind, 4, 0, -4, 0, 0);
                done[5] = 1;
            } else if (kind == 0x4B) {
                if (done[6] == 0) {
                    done[6] = 1;
                    func_15062D10(kind, 0x173, -4, 0, 0, 0);
                    func_15062D10(kind, 0x175, -2, 0, 0, 0);
                    func_15062D10(kind, 0x177, -1, 0, 0, 0);
                }
                if (D_800CC298.timer >= 4) {
                    D_800CC298.timer = 0;
                    if (actor->unk_68[1] == 5) {
                        actor->unk_68[1] = 0;
                    } else {
                        actor->unk_68[1]++;
                    }
                    if (actor->unk_68[1] >= 3) {
                        actor->unk_68[0] = 5 - actor->unk_68[1];
                    } else {
                        actor->unk_68[0] = actor->unk_68[1];
                    }
                    actor->unk_68[0] += 0xF;
                } else {
                    D_800CC298.timer += D_800BE9E4;
                }
            } else if (kind == 0x45) {
                s32 level = actor->unk_6C[1];

                if (level >= 10) {
                    level -= 10;
                } else {
                    level = level * 2 + 6;
                }
                actor->unk_68[0] = level;
            } else if (kind == 0x5B) {
                s32 i;
                s32 level;

                for (i = 0; i < 2; i++) {
                    level = actor->unk_6C[i];
                    if (level >= 10) {
                        level -= 10;
                    } else {
                        level = D_8009942C[level];
                    }
                    actor->unk_68[i] = level;
                }
            } else if (kind == 0x54) {
                f32 fade;

                if (actor->unk_2EC != 0) {
                    if (D_800CC298.fade < 0xEB) {
                        D_800CC298.fade += 20;
                    } else {
                        D_800CC298.fade = 0xFF;
                    }
                } else {
                    if (D_800CC298.fade > 20) {
                        D_800CC298.fade -= 20;
                    } else {
                        D_800CC298.fade = 0;
                    }
                }
                fade = (u32)D_800CC298.fade * D_80099690;
                func_1501B660(actor, &fade, 0);
            } else if (kind == 0x8A) {
                if (D_800BE9F0 != 0x30) {
                    if (actor->unk_84 == 1) {
                        func_15062D10(kind, 0x253, 0, 0x10, 0, 0);
                        func_15062D10(kind, 0x255, 0, 8, 0, 0);
                        func_15062D10(kind, 0x257, 0, 4, 0, 0);
                    }
                } else {
                    s32 offsetY;

                    if (actor->unk_84 == 1) {
                        offsetY = D_800BE9E4 * -40;
                    } else {
                        offsetY = 0;
                    }
                    func_15062FC0((struct Game83300MorphObject *)actor, 0, 0, 0x1000, 0x1000, 0xC, 0, offsetY);
                }
            } else if (kind == 0x42) {
                mode = actor->unk_84;
                if (mode == 2 || mode == 1) {
                    if (actor->unk_68[0] == 0xD) {
                        actor->unk_68[0] = 0xC;
                    }
                    if (!(func_150ADA20() & 3)) {
                        if (actor->unk_68[0] == 0x15) {
                            actor->unk_68[0] = 0xC;
                        } else {
                            actor->unk_68[0] = 0x15;
                        }
                    }
                } else {
                    actor->unk_68[0] = 0xD;
                }
            } else if (kind == 0x7B) {
                func_150F1CB0(actor);
            } else if (kind == 0x92 && done[9] == 0) {
                func_15062D10(kind, 4, 0, -2, 0, 0);
                func_15062D10(kind, 0x13B, 0, -2, 0, 0);
                func_15062D10(kind, 0x20D, 0, -2, 0, 0);
                done[9] = 1;
            } else if (kind == 0x43) {
                func_15062D10(kind, 4, 0x14, 8, 0, 0);
            }
        }
    }
}
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
extern s32 D_800BE628;
extern u8 D_800D9C10[];

s32 func_150623F4(u8 *actor) {
    f32 radius;
    f32 height;
    s32 clear;
    s32 i;
    u32 sum;
    u8 type;
    u8 *cursor;

    if (*(u8 **)(actor + 0x144) != 0) {
        radius = (f32)(u32)*(u16 *)(*(u8 **)(actor + 0x144) + 0x2A);
    } else {
        radius = 0.0f;
    }
    if (radius == 0.0f) {
        return 1;
    }
    if (actor[0x127] != 0xFF) {
        return 1;
    }
    if (D_800C3638 != 0 && func_150229E4(actor) != 0) {
        return 1;
    }
    sum = 0;
    cursor = actor;
    if (D_80082FA0 >= 0) {
        do {
            sum += cursor[0xB];
            cursor++;
        } while (cursor <= D_80082FA0 + actor);
    }
    if (sum == 0) {
        return 0;
    }
    if ((actor[0x74] & 0xF) != 0xF) {
        return 1;
    }
    if (((u8 *)D_800D2108)[actor[0x13F]] != 0) {
        clear = 1;
        for (i = 0; i < D_8008FD8C; i++) {
            f32 dx = (f32)*(s16 *)((u8 **)D_800D2104)[actor[0x13F]] - *(f32 *)(D_800CC2D0 + i * 0x32C + 0x14);
            f32 dz = (f32)*(s16 *)(((u8 **)D_800D2104)[actor[0x13F]] + 4) - *(f32 *)(D_800CC2D0 + i * 0x32C + 0x1C);

            if (dx * dx + dz * dz < (f32)(s32)((u32)*(u16 *)(((u8 **)D_800D2104)[actor[0x13F]] + 6) * (u32)*(u16 *)(((u8 **)D_800D2104)[actor[0x13F]] + 6))) {
                clear = 0;
                break;
            }
        }
        if (clear == 0) {
            return 1;
        }
    }
    type = actor[4];
    height = *(f32 *)(actor + 0x150) * (f32)*(s16 *)(D_800D1C90[type] + 0x10);
    for (i = 0; i <= D_80082FA0; i++) {
        clear = 1;
        if (func_150A6360(i * 0x180 + (u8 *)D_800BE628, D_800D9C10 + i * 0x40, *(f32 *)(actor + 0x14), *(f32 *)(actor + 0x18) + height, *(f32 *)(actor + 0x1C), radius, radius, 20000.0f) != 0) {
            clear = 0;
            break;
        }
    }
    if (clear == 0) {
        return 1;
    }
    return 0;
}
extern s32 D_800D121C;

void func_150626EC(s32 arg0, s32 arg1) {
    struct127 *actor;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = &((struct127 *)D_800CC2D0)[i];
        if ((actor->interaction_state != 0) &&
            (actor->unk65 == ((struct127 *)arg0 - (struct127 *)D_800CC2D0) + 1) &&
            (actor->unk127 == 0xFF)) {
            func_15060F28((u8 *)actor, arg1);
        }
    }
}
void func_1503B840(void *arg0);
void func_15039CC8(void *arg0);

void func_150627D4(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0x2FB) = 0;
    func_1503B840(arg0);
    func_15039CC8(arg0);
}
typedef struct Game83300SwapChild {
    u8 pad0[0x197];
    u8 field197;
} Game83300SwapChild;

typedef struct Game83300SwapView {
    u8 pad0[0x3D4];
    Game83300SwapChild *child;
    u8 pad3D8[0x5C8];
} Game83300SwapView;

/* Whole actor copies and bank arithmetic prove strides 0x32C and 0x9A0. */
typedef struct Game83300SwapActor {
    s32 active;
    u8 pad4[0x37];
    u8 generation;
    u8 pad3C[0x29];
    u8 owner;
    u8 pad66[0xC1];
    s8 slot127;
    u8 pad128[0x14];
    u8 link;
    u8 peer;
    u8 pad13E;
    s8 slot13F;
    u8 pad140[4];
    s32 header;
    u8 pad148[0x18C];
    u8 *effect;
    u8 pad2D8[0x40];
    Game83300SwapView *view;
    Game83300SwapChild *child;
    u8 pad320[0xC];
} Game83300SwapActor;

void func_15146508(void *, void *);
void func_15033EC4(s32, s32);
void func_150615DC(void *);
extern Game83300SwapView *D_800DBFF0;

void func_15062800(Game83300SwapActor *arg0, Game83300SwapActor *arg1) {
    s32 header;
    s32 i;
    Game83300SwapActor copy;
    s32 owner;
    s32 firstIndex;
    s32 secondIndex;

    firstIndex = arg0 - (Game83300SwapActor *)D_800CC2D0;
    secondIndex = arg1 - (Game83300SwapActor *)D_800CC2D0;
    func_15146508(arg0, arg1);
    func_10023A10(arg1, &copy, 0x32C);
    func_10023A10(arg0, arg1, 0x32C);
    func_10023A10(&copy, arg0, 0x32C);
    arg1->slot127 = secondIndex;
    arg1->generation = secondIndex + 1;
    arg1->slot13F = secondIndex;
    arg1->view = &D_800DBFF0[secondIndex];
    arg0->slot127 = firstIndex;
    arg0->generation = firstIndex + 1;
    arg0->slot13F = firstIndex;
    arg0->view = NULL;
    header = arg0->header;
    arg0->header = arg1->header;
    arg1->header = header;
    D_800DBFF0[secondIndex].child = arg1->child;
    arg1->child->field197 = 0;
    func_15033EC4(arg1->generation, arg0->generation);
    if (arg1->effect != NULL) {
        func_1516972C(arg1->effect);
        arg1->effect = NULL;
    }
    if (arg0->effect != NULL) {
        func_1516972C(arg0->effect);
        arg0->effect = NULL;
    }
    func_150615DC(arg1);
    for (i = 0; i < 25; i++) {
        if (i == secondIndex || i == firstIndex) {
            continue;
        }
        if (((Game83300SwapActor *)D_800CC2D0)[i].active == 0) {
            continue;
        }
        owner = ((Game83300SwapActor *)D_800CC2D0)[i].owner;
        if (owner == 0) {
            continue;
        }
        // RULE-EXCEPTION: in-place update, the reference decrements owner in its own register (0x15062A38 addiu $v0,$v0,-0x1); comparing owner - 1 instead scores 829
        owner--;
        if (owner == secondIndex) {
            ((Game83300SwapActor *)D_800CC2D0)[i].owner = firstIndex + 1;
        } else if (owner == firstIndex) {
            ((Game83300SwapActor *)D_800CC2D0)[i].owner = secondIndex + 1;
        }
    }
    if (arg1->link >= 100) {
        u8 index = arg1->link - 100;

        ((Game83300SwapActor *)D_800CC2D0)[index].peer = secondIndex + 100;
    }
    func_150627D4(arg1);
}

void func_15062AC4(void *arg0) {
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0xE6);
    if ((temp_v0 != 0) && ((temp_v1 = *(s16 *)((u8 *)arg0 + 0xE4)) != 0)) {
        f32 temp_fv0 = (f32) temp_v1;
        f32 temp_fv1 = (f32) temp_v0;

        *(f32 *)((u8 *)arg0 + 0xEC) = temp_fv0 / temp_fv1;
        *(f32 *)((u8 *)arg0 + 0xF0) = temp_fv1 / temp_fv0;
    } else {
        *(f32 *)((u8 *)arg0 + 0xEC) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0xF0) = 0.0f;
    }
}
void func_15062AC4(void *);
void func_15062B84(void *);

void func_15062B1C(void *arg0, f32 arg1) {
    *(s16 *)((u8 *)arg0 + 0xE4) = (s16) (s32) (*(f32 *)((u8 *)arg0 + 0x14C) * arg1);
    func_15062AC4(arg0);
}
void func_15062B50(void *arg0, f32 arg1) {
    *(s16 *)((u8 *)arg0 + 0xE6) = (s16) (s32) (*(f32 *)((u8 *)arg0 + 0x150) * arg1);
    func_15062AC4(arg0);
}
void func_15062B84(void *arg0) {
    s16 temp_v0;
    s16 temp_v1;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0xD4);
    if ((temp_v0 != 0) && ((temp_v1 = *(s16 *)((u8 *)arg0 + 0xD2)) != 0)) {
        f32 temp_fv0 = (f32) temp_v1;
        f32 temp_fv1 = (f32) temp_v0;

        *(f32 *)((u8 *)arg0 + 0xDC) = temp_fv0 / temp_fv1;
        *(f32 *)((u8 *)arg0 + 0xE0) = temp_fv1 / temp_fv0;
    } else {
        *(f32 *)((u8 *)arg0 + 0xDC) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0xE0) = 0.0f;
    }
}
extern u8 *D_800D1C90[];

void func_15062BDC(u8 *arg0, f32 arg1, f32 arg2) {
    f32 temp_fv0;
    f32 temp_fv1;
    u8 temp_v1;
    u8 *temp_v0;

    temp_v1 = arg0[4];
    *(f32 *)(arg0 + 0x14C) = arg1;
    *(f32 *)(arg0 + 0x150) = arg2;
    if (temp_v1 != 0xFF) {
        temp_v0 = D_800D1C90[temp_v1];
        temp_fv1 = *(f32 *)(arg0 + 0x14C);
        temp_fv0 = *(f32 *)(arg0 + 0x150);
        *(s16 *)(arg0 + 0xD2) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x20) * temp_fv1);
        *(s16 *)(arg0 + 0xD4) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x22) * temp_fv0);
        *(s16 *)(arg0 + 0xD6) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x24) * temp_fv0);
        *(s16 *)(arg0 + 0xE4) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x1A) * temp_fv1);
        *(s16 *)(arg0 + 0xE6) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x1C) * temp_fv0);
        *(s16 *)(arg0 + 0xE8) =
            (s16)(s32)((f32)*(s16 *)(temp_v0 + 0x1E) * temp_fv0);
        func_15062AC4(arg0);
        func_15062B84(arg0);
    }
}
typedef struct Game83300Tile {
    s32 pos;
    s32 size;
} Game83300Tile;

extern Game83300Tile **D_800C4488[];
extern s32 D_800D19A0[];

void func_15062D10(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Game83300Tile *table;
    s32 word;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the index sll v0,a0,2 at 0x15062D1C targets t0 and every register shifts (score 295); any constant also scores 0
    s32 newX = 0;
    s32 newY;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the tile row loads into a0 not a1 at 0x15062D4C (lw a1,0(t1)) (score 230); any constant also scores 0
    s32 width = 0;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the tile row loads into a0 not a1 at 0x15062D4C (lw a1,0(t1)) (score 165); any constant also scores 0
    s32 height = 0;
    s32 temp;

    if (D_800D19A0[arg0] != 0) {
        table = D_800C4488[arg0][arg4];
        word = table[arg1].size;
        width = ((word >> 0xC) & 0xFFF) + 2;
        height = (word & 0xFFF) + 2;
        word = table[arg1].pos;
        if (arg5 != 0) {
            newX = arg2 & 0xFFF;
        } else {
            temp = ((word >> 0xC) & 0xFFF) + arg2;
            newX = temp;
            if (width < temp) {
                newX = temp - width;
            } else if (temp < 0) {
                newX = temp + width;
            }
        }
        if (arg5 != 0) {
            newY = arg3 & 0xFFF;
        } else {
            temp = (word & 0xFFF) + arg3;
            newY = temp;
            if (height < temp) {
                newY = temp - height;
            } else if (temp < 0) {
                newY = temp + height;
            }
        }
        word = (word & 0xFF000000) | (newY & 0xFFF) | ((newX & 0xFFF) << 0xC);
        table[arg1].pos = word;
    }
}
void func_15094AB8(s32, s32, s32, f32, s32, s32);
extern u8 D_800BE9C0;
extern u8 *D_800C5338[];
extern void *D_800C6360[];

typedef struct Game83300Slot62E24 {
    s32 active;
    u8 modelIndex;
    u8 pad5[0x287];
    u8 *buffers[2];
    u8 pad294[0x66];
    u8 visible;
    u8 pad2FB[0x31];
} Game83300Slot62E24;

void func_15062E24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6) {
    u8 *target;
    s32 i;
    s32 width;
    s32 height;

    if (D_800C6360[arg0] != 0) {
        for (i = 0; i != 0x19; i++) {
            if (((Game83300Slot62E24 *)D_800CC2D0)[i].active == 0) {
                continue;
            }
            if (((Game83300Slot62E24 *)D_800CC2D0)[i].modelIndex != arg0) {
                continue;
            }
            if (((Game83300Slot62E24 *)D_800CC2D0)[i].visible == 0) {
                continue;
            }
            width = *(u16 *)(D_800C5338[arg0] + (arg5 * 0xC) + 8);
            height = *(u16 *)(D_800C5338[arg0] + (arg5 * 0xC) + 0xA);
            if (arg6 != 0) {
                width *= 2;
                height *= 2;
            }
            target = ((Game83300Slot62E24 *)D_800CC2D0)[i].buffers[D_800BE9C0];
            if (target != 0) {
                target += arg1 * 0x10;
                func_15094AB8((s32)target, (s32)((s32 *)D_800C6360[arg0] + arg3), arg2,
                              (f32)arg4, height, width);
            }
        }
    }
}
typedef struct Game83300MorphVertex {
    u8 pad0[8];
    s16 x;
    s16 y;
    u8 padC[4];
} Game83300MorphVertex;

typedef struct Game83300MorphObject {
    u8 pad0[4];
    u8 modelIndex;
    u8 pad5[0x1C3];
    u8 channel;
    u8 pad1C9[0xC3];
    Game83300MorphVertex *buffers[4];
} Game83300MorphObject;

extern s32 *D_800C4020[];

void func_15062FC0(Game83300MorphObject *arg0, s32 arg1, s32 arg2,
                   s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u8 *channelBase;
    Game83300MorphVertex *source;
    Game83300MorphVertex *target;
    s32 offset;
    s32 i;

    channelBase = (u8 *)arg0 + (arg0->channel * 8);
    target = ((Game83300MorphVertex **)(channelBase + 0x28C))[D_800BE9C0];
    source = ((Game83300MorphVertex **)(channelBase + 0x28C))[!D_800BE9C0];
    if (target == 0) {
        return;
    }
    if (arg1 != -1) {
        offset = D_800C4020[arg0->modelIndex][arg1] * 0x10;
        target = (Game83300MorphVertex *)((u8 *)target + offset);
        source = (Game83300MorphVertex *)((u8 *)source + offset);
    }
    if (arg6 != 0) {
        if (arg3 < target->x) {
            arg6 -= arg3;
        } else if (target->x < 0) {
            arg6 += arg3;
        }
    }
    if (arg7 != 0) {
        if (arg4 < target->y) {
            arg7 -= arg4;
        } else if (target->y < 0) {
            arg7 += arg4;
        }
    }
    for (i = 0; i < arg5; i++) {
        target[i].x = source[i].x + arg6;
        target[i].y = source[i].y + arg7;
    }
}
typedef struct Game83300Nested63168 {
    u8 pad0[0x1AC];
    u8 active;
} Game83300Nested63168;

typedef struct Game83300Actor63168 {
    u8 pad0[0x31C];
    Game83300Nested63168 *nested;
    u8 pad320[0xC];
} Game83300Actor63168;

void func_15194FF4(Game83300Actor63168 *, Game83300Actor63168 *, u8);
extern s8 D_8008FD8C;

void func_15063168(Game83300Actor63168 *arg0) {
    s32 i;
    Game83300Actor63168 *other;
    Game83300Nested63168 *nested;

    for (i = 0; i < D_8008FD8C; i++) {
        if ((i != ((s32)arg0 - (s32)&D_800CC2D0) / 0x32C) && ((1 << i) & D_800CC268)) {
            other = (Game83300Actor63168 *)((u8 *)&D_800CC2D0 + (i * 0x32C));
            nested = other->nested;
            if ((nested != 0) && (nested->active == 0)) {
                func_15194FF4(arg0, other, 1);
            }
        }
    }
}
s32 func_15082A44(void *, s32, s32, s32, s32);

void func_15063254(struct127 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    struct129 *ptr;
    s32 sp50;
    s32 index;
    struct108 *saved;
    f32 x;
    f32 y;
    f32 z;
    f32 b8;
    f32 f40;
    f32 c4;
    s32 rot;

    sp50 = arg0->unk13F;
    ptr = arg0->unk144;
    ptr->unk4 = arg1;
    ptr->unk3 = arg2;
    ptr->unk20 = arg3;
    ptr->unk24 = arg3;
    ptr->unk2 = 0;
    saved = arg0->camera;
    x = arg0->x_position;
    y = arg0->y_position;
    z = arg0->z_position;
    b8 = arg0->unkB8;
    f40 = arg0->unk40;
    c4 = arg0->unkC4;
    rot = arg0->unk76;
    index = ((s32)arg0 - (s32)&D_800CC2D0) / 812;
    func_15060F28((u8 *)arg0, 0);
    func_15082A44(ptr, sp50, 0, 0, index + 1);
    arg0->camera = saved;
    arg0->x_position = x;
    arg0->y_position = y;
    arg0->z_position = z;
    arg0->unkB8 = b8;
    arg0->unk40 = f40;
    arg0->unkC4 = c4;
    arg0->unk76 = rot;
    arg0->unk7A = rot;
    arg0->old_x_position = x;
    arg0->old_y_position = y;
    arg0->old_z_position = arg0->z_position;
    arg0->unk1CC = arg0->y_position;
    arg0->camera->unk3D4 = (struct127 *)arg0->unk31C;
}
