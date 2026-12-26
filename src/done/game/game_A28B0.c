#include "types.h"
#include "PR/os_cont.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_A28B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * Every source-unit function has a C body.
 */

/* The default actor script, five commands of an opcode and four argument bytes, which func_1507BB28 returns and D_80086A88 names.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_8009A120[25] = {
    0x67, 0x14, 0x0F, 0x19, 0x00,
    0x31, 0x80, 0x00, 0x00, 0x00,
    0x33, 0xFF, 0x00, 0x00, 0x00,
    0x01, 0x14, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00,
};

typedef struct GameA28B0NestedState {
    u8 unk_00[8];
    s16 unk_08;
    u8 unk_0A[0xC];
    u8 unk_16;
    u8 unk_17[0x5E];
    u8 field_75;
    u8 unk_76[2];
    u8 unk_78;
    u8 unk_79[4];
    u8 unk_7D;
} GameA28B0NestedState;

void func_15075548(void);
void func_15075650(void);
void func_150836CC(void *arg0, s32 arg1);

void func_15075400(s32 arg0) {
    u8 count;
    u8 temp;

    if (arg0 < 0xF7) {
        D_800D154C->scriptCommand += arg0;
        return;
    }
    for (count = 0; count < 100; count++) {
        if (D_800D154C->scriptCommand->unk0 < 0xF7) {
            D_800D154C->scriptCommand += 1;
        } else {
            temp = *(u8 *)D_800D154C->scriptCommand;
            *(u8 **)&D_800D154C->scriptCommand += 1;
            if (arg0 == temp) {
                D_800D154C->scriptCommand -= 1;
                return;
            }
        }
    }
}

void func_15075498(void) {
    u32 value;

    value = D_800D1893;
    if ((value &= 0x7F) != 0x7F) {
        D_800D154C->wantedAnimation = value;
    }
    D_800D154C->movementControl = (s32) (D_800D154C->movementControl & ~0x143E);
    if (D_800D1890 == 0xFA) {
        D_800D154C->movementControl = (s32) (D_800D154C->movementControl | 0x22);
    } else if (D_800D1890 == 0xFB) {
        D_800D154C->movementControl = (s32) (D_800D154C->movementControl | 4);
    }
    if (D_800D1893 & 0x80) {
        D_800D154C->movementControl = (s32) (D_800D154C->movementControl | 0x10);
    }
}

void func_15075548(void) {
    D_800D154C->unk223 = 0;
    D_800D154C->unk21C = (s16) (D_800D1890 * 0x64);
    if (D_800D1892 != 0xFF) {
        D_800D154C->stickSpeed = (f32) (u32) D_800D1892;
        if (D_800D154C->stickSpeed == 1.0f) {
            D_800D154C->stickSpeed = 0.5f;
        }
        if ((D_800BE616 != 0) && (D_800D154C->id == 0x28) && (D_800D154C->extension->unk128 & 1)) {
            D_800D154C->stickSpeed = (f32) (D_800D154C->stickSpeed * 1.4f);
        }
    }
    func_15075498();
}


void func_15075650(void) {
    u8 count;
    u8 limit;
    u8 previous;
    u8 override;
    u8 selected;

    limit = D_800D2108[D_800D154C->spawnIndex] - 1;
    override = D_800D154C->pathPointLimit;
    if (override != 0) {
        limit = override;
    }
    count = limit - D_800D154C->firstPathPoint;
    if (D_800D1891 == 0xFF) {
        if (D_800D154C->unk223 != 13) {
            D_800D154C->pathPointIndex = D_800D154C->firstPathPoint + func_150ADA20() % count;
        }
    } else if (D_800D1891 == 0xFE) {
        if (D_800D154C->unk223 != 13) {
            s32 current = D_800D154C->pathPointIndex;

            previous = current - 1;
            if (current <= D_800D154C->firstPathPoint) {
                previous = limit - 1;
            }
            selected = D_800D154C->firstPathPoint + func_150ADA20() % count;
            if (selected != previous) {
                D_800D154C->pathPointIndex = selected;
            }
        }
    } else if (D_800D1891 == 0xFF) {
        D_800D154C->pathPointIndex = limit - 1;
    } else {
        selected = D_800D1891;
        D_800D154C->pathPointIndex = selected;
    }
    D_800D154C->unk223 = 0;
    D_800D154C->unk21C = D_800D1890 * 100;
    if (D_800D1892 != 0xFF) {
        D_800D154C->stickSpeed = D_800D1892;
        if (D_800D154C->stickSpeed == 1.0f) {
            D_800D154C->stickSpeed = 0.5f;
        }
    }
    if (D_800D154C->pathPointIndex < D_800D154C->firstPathPoint) {
        D_800D154C->pathPointIndex = D_800D154C->firstPathPoint;
    }
    func_15075498();
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15075884(void) {
    f32 x;
    f32 z;
    f32 distance;
    GameSpatialPoint *point;

    func_15075548();
    point = &D_800D2104[D_800D154C->spawnIndex][D_800D154C->pathPointIndex];
    x = (f32) point[1].x - D_800D154C->x_position;
    z = (f32) point[1].z - D_800D154C->z_position;
    distance = sqrtf(x * x + z * z);
    x = (f32) (u32) D_800D1891;
    D_800D154C->stickSpeed = 2.0f * (distance / x);
}
void func_15075938(void) {
    s32 position;
    s32 desired;
    s32 matched;

    matched = 0;
    position = D_800D154C->pathPointIndex - D_800D154C->unk221;
    if (position < 0) {
        position += D_800D2108[D_800D154C->spawnIndex] - 1;
    } else if (position >= D_800D2108[D_800D154C->spawnIndex] - 1) {
        position -= D_800D2108[D_800D154C->spawnIndex] - 1;
    }
    desired = D_800D1891 == 0xFF ? D_800D2108[D_800D154C->spawnIndex] - 2 : D_800D1891;
    if (D_800D1892 == 0) {
        if (desired == position) {
            matched = 1;
        }
    } else if (D_800D1892 == 1) {
        if (desired != position) {
            matched = 1;
        }
    } else if (D_800D1892 == 2) {
        if (desired < position) {
            matched = 1;
        }
    } else if (position < desired) {
        matched = 1;
    }
    if (matched != 0) {
        func_15075400(D_800D1890);
    }
}


void func_15075A50(void) {
    u8 pathPointIndex;

    pathPointIndex = D_800D154C->pathPointIndex;
    if (((D_800D1892 == 0) && (D_800D1891 == pathPointIndex)) || ((D_800D1892 == 1) && (D_800D1891 != pathPointIndex))) {
        func_15075400((s32) D_800D1890);
    }
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_15075AAC(void) {
    f32 absolute_x;
    f32 x;
    f32 z;
    GameSpatialPoint *point;

    func_15075548();
    point = &D_800D2104[D_800D154C->spawnIndex][D_800D1891];
    x = (f32) point->x - D_800D154C->x_position;
    z = (f32) point->z - D_800D154C->z_position;
    absolute_x = fabsf(x);
    if (fabsf(z) + absolute_x < 40.0f) {
        D_800D154C->unk21C = 0;
        D_800D154C->xz_velocity = 0.0f;
    }
}
void func_15075B60(void) {
    func_15075548();
    D_800D154C->unk223 = 0xA;
}
void func_15075B8C(void) {
    func_15075650();
    D_800D154C->unk223 = 0xA;
}
void func_15075BB8(void) {
    func_15075548();
    D_800D154C->unk22C =
        (u16) (D_800D154C->unk22C | 2);
}

void func_15075BE8(void) {
    if (D_800D1893 != 0) {
        D_800D154C->unk22C = (u16) (D_800D154C->unk22C | 0x80);
    }
    D_800D154C->sightScriptKey = D_800D1890;
}
void func_15075C24(void) {
    if (D_800D1893 != 1) {
        D_800D154C->y_velocity = (f32) (s16) ((D_800D1892 << 8) | D_800D1890);
    }
    if (D_800D1893 != 2) {
        D_800D154C->gravity = (f32) (s8) D_800D1891;
    }
}
void func_15075CA0(void) {
    func_15075548();
    D_800D154C->unk223 = 1;
}
void func_15075CCC(void) {
    func_15075548();
    D_800D154C->unk223 = 0x10;
    D_800D154C->interceptSpeed = D_800D1891;
}
void func_15075D0C(void) {
    func_15075548();
    D_800D154C->unk223 = 0xF;
}
void func_15075D38(void) {
    func_15075CA0();
    D_800D154C->unk223 = 0xE;
}
void func_15075D64(void) {
    func_15075548();
    D_800D154C->unk223 = 0xC;
    D_800D154C->unk222 = 0;
}
void func_15075D9C(void) {
    func_15075548();
    D_800D154C->unk223 = 9;
}
void func_15075DC8(void) {
    func_15075CA0();
}
s32 func_1507BB28(s32, s32);

void func_15075DE8(void) {
    if (D_800D1891 == 0) {
        D_800D1891 = D_800D154C->scriptKey;
    }
    if (D_800D1893 != 0) {
        D_800D154C->scriptKey = D_800D1893;
    }
    D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D1891);
    D_800D154C->scriptCommand -= 1;
}
void func_15075E6C(void) {
    func_15075548();
    D_800D154C->unk223 = 2;
}
void func_15075E98(void) {
    D_800D154C->wideSightScriptKey = D_800D1890;
}

void func_15075EB4(void) {
    if ((u32) (func_150ADA20() % 100U) < (u8) D_800D1892) {
        func_15075400((s32) D_800D1890);
    }
}


void func_15075F00(void) {
    D_800D154C->nearScriptKey = D_800D1890;
    D_800D154C->nearRange = D_800D1891;
    D_800D154C->nearAngle = D_800D1892;
}
void func_15075F40(void) {
    func_15075548();
    D_800D154C->unk223 = 3;
}
void func_15075F6C(void) {
    if (D_800D1890 != 0) {
        if (D_800D1892 == 0) {
            D_800D154C->y_velocity = (f32)(u32)D_800D1890;
        } else {
            D_800D154C->y_velocity = (f32)-(s32)D_800D1890;
        }
    }
    if (D_800D1891 != 0) {
        D_800D154C->gravity = (f32)(u32)D_800D1891;
    }
    D_800D154C->hopVelocity = D_800D1893;
}
/* Call context: func_15075548: unique active declaration in the allowed source */
void func_15075548(void);

void func_1507602C(void) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 var_fa1;
    GameSpatialPoint *temp_v1;

    func_15075548();
    D_800D154C->pathPointIndex = D_800D1891;
    temp_v1 = &D_800D2104[D_800D154C->spawnIndex][D_800D1891];
    temp_fv1 = (f32) temp_v1[1].x - D_800D154C->x_position;
    temp_fa0 = (f32) temp_v1[1].z - D_800D154C->z_position;
    var_fa1 = 2.0f * (sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) / D_800D154C->stickSpeed);
    if (var_fa1 < 12.0f) {
        D_800D154C->stickSpeed *= var_fa1 * 0.083333f;
        var_fa1 = 12.0f;
    }
    D_800D154C->unk21C = (s16) (u32) (var_fa1 * 100.0f);
    D_800D154C->y_velocity = (f32) (D_800D154C->gravity * var_fa1 * 0.5f);
    D_800D154C->unk223 = 4;
}
void func_150761C8(void) {
    func_15075650();
    D_800D154C->unk223 = 5;
}
void func_150761F4(void) {
    D_800D154C->unk223 = 6;
    D_800D154C->unk22C = (u16) (D_800D154C->unk22C & 0xFFFE);
}
void func_15076220(void) {
    func_150761F4();
    D_800D154C->unk22C = (u16) (D_800D154C->unk22C | 1);
}
void func_15060778(s32, struct127 *, u16, s32, s32, s32, s32);

void func_15076250(void) {
    s32 id;

    id = (D_800D1890 << 8) | D_800D1891;
    func_15060778(id, D_800D154C, 0x7D00, -100, 500, 2500, D_800D1892);
}
extern void func_1000CBA8(u8);

void func_150762B0(void) {
    func_1000CBA8(D_800D1890);
}

void func_150762D4(void) {
    func_151669A0((s32)D_800D154C->x_position,
                  (s32)(D_800D154C->y_position + 100.0f),
                  (s32)D_800D154C->z_position, 0.45f, 0xFF, 0);
}
void func_15076340(void) {
    if (D_800D154C->hasHit == 0) {
        func_15075400((s32) D_800D1890);
    }
    if (D_800D1891 != 0) {
        D_800D154C->hasHit = 0;
    }
}
void func_15076394(void) {
    D_800D154C->nearRange = D_800D1890;
}
void func_150763B0(void) {
    if (D_800D1890 == 0x80) {
        D_800D154C->moveTurnStep = D_800D154C->spawnRecord->moveTurnStep;
    } else {
        D_800D154C->moveTurnStep = D_800D1890;
    }
    D_800D154C->moveTurnStepLow = 0;
    if (D_800D1892 != 0) {
        D_800D154C->moveTurnStep += func_150ADA20() % (u8) D_800D1892;
    }
    if (D_800D1893 == 1) {
        D_800D154C->faceTurnStep = 0;
        D_800D154C->faceTurnStepLow = 0;
        return;
    }
    if (D_800D1893 == 2) {
        D_800D154C->faceTurnStep = D_800D1891;
        D_800D154C->faceTurnStepLow = 0;
        return;
    }
    if (D_800D1891 == 0) {
        D_800D154C->faceTurnStep = D_800D154C->moveTurnStep;
        D_800D154C->faceTurnStepLow = 0;
    }
}
void func_150764C8(void) {
    D_800D154C->unk238 = D_800D1890;
}
void func_150764E4(void) {
    D_800D154C->hitRuleSet = D_800D1890;
}

void func_15076500(void) {
    D_800D154C->sightDelay = (s16) ((D_800D1890 << 8) | D_800D1891);
}

void func_1507652C(void) {
    if (D_800D1891 != 0) {
        D_800CC3F5[D_800D154C->owner * 0x32C] = D_800D1890;
        return;
    }
    D_800D154C->immune = D_800D1890;
}
void func_1507659C(void) {
    D_800D154C->y_position = (f32) (D_800D154C->y_position + (f32) (D_800D1890 * 0x64));
    if (D_800D1893 != 0) {
        D_800D154C->y_position = 1800.0f;
    }
}
void func_15076600(void) {

}
void func_15076608(void) {
    D_800D154C->sharpTurnScriptKey = D_800D1890;
}
void func_15076624(void) {
    s32 mask = (D_800D1890 << 24) | (D_800D1891 << 16) | (D_800D1892 << 8) | D_800D1893;

    D_800D154C->noShoveFlags |= mask;
}
void func_15076678(void) {
    s32 mask = (D_800D1890 << 24) | (D_800D1891 << 16) | (D_800D1892 << 8) | D_800D1893;

    D_800D154C->noShoveFlags &= ~mask;
}
void func_150766D0(void) {
    f32 heightAboveGround;

    heightAboveGround = D_800D154C->heightAboveGround;
    if (((heightAboveGround > 0.0f) && (D_800D1890 == 0)) || (((f32) (D_800D1890 * 0x32) < heightAboveGround) && (D_800D1890 != 0))) {
        D_800D154C->unk21C = 0x63;
        D_800D154C->scriptCommand -= 1;
    }
}
void func_15076760(void) {

}

void func_1504715C(void *, struct127 *);
void func_1514B364(f32 *, void *, u8, s32);
void func_15197A7C();
void func_15076768(void) {
    f32 pos[3];
    f32 sp20[9];

    switch (D_800D1890) {
    case 0:
        func_15197A7C(D_800D154C);
        break;
    case 1: {
        struct127 *a1 = D_800D154C;
        pos[0] = a1->x_position;
        pos[1] = -390.0f;
        pos[2] = a1->z_position;
        dummy_label_222019: ;
        func_1504715C(sp20, a1);
        func_1514B364(pos, sp20, 0xFF, 0);
        break;
    }
    }
}
u16 func_1505A630(f32, f32, s32);

void func_150767F4(void) {
    struct127 *other;
    s32 angle;

    other = &gActors[D_800D154C->unk222];
    angle = func_1505A630(other->x_position - D_800D154C->x_position,
                        D_800D154C->z_position - other->z_position, 0);
    if (((((u16) angle >> 8) -
           (*(u16 *)((u8 *)&D_800CC34A + D_800D154C->unk222 * 0x32C) >> 8) +
          D_800D1891) & 0xFF) < D_800D1891 * 2) {
        func_15075400(D_800D1890);
    }
}

void func_150768DC(void) {
    f32 distance;
    f32 nearest;
    struct127 *selected;
    s32 index;
    s32 current_index;
    s32 width;
    u8 direction;
    ModelDescriptor *record;

    nearest = D_800D1890 * 8;
    D_800D154C->unkA8 = 0;
    current_index = D_800D154C - gActors;
    for (index = 0; index < 25; index++) {
        if ((gActors[index].interaction_state != 0) && (gActors[index].health != 0) &&
            (gActors[index].noShoveFlags & 0x20) && (index != current_index) &&
            ((D_800D1891 != 0) || (gActors[index].id != D_800D154C->id))) {
            if (fabsf(D_800D154C->y_position - gActors[index].y_position) > 50.0f) {
                continue;
            }
            distance = func_1505A72C(D_800D154C, &gActors[index]);
            if (distance < nearest) {
                record = gModelDescriptors[D_800D154C->id];
                width = record->cone;
                direction = func_1505A630(gActors[index].x_position - D_800D154C->x_position,
                    D_800D154C->z_position - gActors[index].z_position, 0) >> 8;
                if ((((D_800D154C->moveAngle >> 8) + D_800D154C->lookYaw -
                    direction + width / 2) & 0xFF) < width) {
                    D_800D154C->unkA8 = index + 0x80;
                    nearest = distance;
                }
            }
        }
    }
    if (D_800D154C->unkA8 != 0) {
        D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D1893);
        D_800D154C->scriptCommand -= 1;
        if (D_800D1892 != 0) {
            s32 slot = D_800D154C->unkA8 & 0x7F;

            selected = &gActors[slot];
            selected->scriptCommand = NULL;
            selected->scriptKey = D_800D1892;
            selected->unk222 = current_index;
        }
    }
}
void func_15076B5C(void) {
    D_800D154C->unk222 = D_800D154C->unkA8 & 0x7F;
}
void func_15076B78(void) {
    D_800D154C->drawType = D_800D1890;
}

void func_15076B94(void) {
    s32 i;

    i = D_800D154C - gActors;
    if (D_800D1891 != 0) {
        i = 25;
    }
    for (; i != 0; i--) {
        if ((D_800D1890 == gActors[i - 1].id) && (gActors[i - 1].health != 0)) {
                func_15075548();
                D_800D154C->unk223 = 9;
                D_800D154C->unk222 = i - 1;
                D_800D154C->unk21C = 1000;
                return;
        }
    }
}
void func_1506160C(struct127 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void func_15076C7C(void) {
    func_1506160C(D_800D154C, 1, D_800D1890, 0, 0);
}
void func_15076CB4(void) {
    D_800D154C->moveAngle = D_800D154C->targetAngle;
}
/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);

void func_15076CCC(void) {
    D_800D154C->unk21C = 0x2710;
    func_15060F28((u8 *) D_800D154C, 1);
}
void func_15076D04(void) {
    D_800D154C->xz_velocity = (f32)(u32)D_800D1890;
}

void func_15076D3C(void) {
    f32 scale = 0.01f;
    s16 x = D_800D1890 | (D_800D1891 << 8);
    s16 y = D_800D1892 | (D_800D1893 << 8);

    D_800D154C->xz_scale = (f32) x * scale;
    D_800D154C->y_scale = (f32) y * scale;
    D_800D154C->targetXzScale = D_800D154C->xz_scale;
    D_800D154C->targetYScale = D_800D154C->y_scale;
    func_15062BDC(D_800D154C, D_800D154C->xz_scale, D_800D154C->y_scale);
}
void func_15076DF4(void) {
    D_800D154C->interaction_state = D_800D1890;
}
void func_15076E10(void) {
    D_800D154C->unk1D0 = D_800D1890;
    D_800D154C->unk22C = (u16) (D_800D154C->unk22C | D_800D1891);
}
void func_15076E48(void) {
}
/* Call context: func_15075548: unique active project prototype */

void func_15076E50(void) {
    func_15075548();
    D_800D154C->y_velocity = (f32) ((f32) (func_150ADA20() % 20U) + 55.0f);
    D_800D154C->gravity = 2.0f;
    D_800D154C->targetAngle = (u16) (func_150ADA20(&D_800D154C) % 65535U);
    D_800D154C->xz_velocity = (f32) ((func_150ADA20(&D_800D154C) % 20U) + 0xF);
    D_800D154C->stickSpeed = (f32) D_800D154C->xz_velocity;
    D_800D154C->unk223 = 7;
}
/* Call context: func_15060F28: unique active project prototype */

void func_15076F40(void) {
    D_800D154C->unk21C = 0x3E8;
    func_15060F28((u8 *) D_800D154C, 1);
}
void func_15076F78(void) {
    s32 value;

    value = *(s8 *)&D_800D1890;
    D_800D154C->rootOffsetY = value;
    value = *(s8 *)&D_800D1891;
    D_800D154C->targetRootOffsetY = value;
}
void func_15076FA8(void) {
    f32 *actor;

    if (D_800D1893 == 0) {
        s16 offset;

        offset = (func_150ADA20() % D_800D1890) - ((s32)D_800D1890 / 2);
        actor = (f32 *)D_800D154C;
        actor[5] += (f32)offset * 3.0f;
        offset = (func_150ADA20() % D_800D1891) - ((s32)D_800D1891 / 2);
        actor = (f32 *)D_800D154C;
        actor[7] += (f32)offset * 3.0f;
    } else {
        f32 minimum;

        actor = (f32 *)D_800D154C;
        minimum = (f32)(u32)D_800D1893;
        if (actor[0xF] < minimum) {
            actor[0xF] = minimum;
        }
    }
}

void func_150770E4(void) {
    if (*(f32 *)((u8 *) &D_800CC30C + (D_800D154C->unk222 * 0x32C)) < (f32)(u32)D_800D1892) {
        func_15075400((s32) D_800D1893);
    }
}
void func_15077174(void) {
    D_800D154C->unk10E = D_800D1890;
}
void func_10010630(u16, struct127 *, s32, s32, s32);

void func_15077190(void) {
    s32 value;
    s32 shiftedByte;

    value = (D_800D1890 << 8) | D_800D1891;
    if (value != 0) {
        shiftedByte = D_800D1892 << 7;
        func_10010630(value, D_800D154C, shiftedByte, 0x1F4, 0x9C4);
    }
}
/* Call context: func_1502EA60: unique active project prototype */
/* Call context: func_1502EA7C: unique active project prototype */
/* Call context: func_1506160C: unique active project prototype */
void func_1502EA60(struct127 *, s32);
void func_1502EA7C(struct127 *, s32);

void func_150771F0(void) {
    u8 first;
    u8 second;
    u8 mode;

    if (D_800D1893 == 0) {
        first = D_800D1890;
        second = D_800D1891;
        if (D_800D1892 != 0) {
            mode = 1;
        } else {
            mode = 2;
        }
        func_1506160C(D_800D154C, mode, first, second, 0U);
        return;
    }
    if (D_800D1892 == 0) {
        func_1502EA60(D_800D154C, (s32) D_800D1890);
        return;
    }
    func_1502EA7C(D_800D154C, (s32) D_800D1890);
}
void func_15077294(void) {
    switch (D_800D1891) {                           /* irregular */
    case 0:
        D_800D154C->health = D_800D1890;
        return;
    case 1:
        D_800D154C->health -= 1;
        return;
    }
}
void func_150772E8(void) {
    func_1503DE70(D_800D154C, (s32) D_800D1890, -1);
}
void func_15077318(void) {
    if (D_800D1890 != 0) {
        D_800D154C->unk101 |= 1;
        return;
    }
    D_800D154C->unk101 &= 0xFFFE;
}
void func_1507735C(void) {
}
void func_15077364(void) {
    if (D_800D1893 != 0) {
        D_800D1890 += func_150ADA20() % (u8) D_800D1893;
    }
    D_800D154C->animationRateControl = D_800D1890;
    D_800D154C->animationRateControlLow = 0;
    D_800D154C->acceleration = D_800D1891;
    D_800D154C->deceleration = D_800D1892;
}

void func_15077404(void) {
    if (D_800D1893 != 0) {
        s16 var_v0;
        s16 delta;

        var_v0 = ((D_800D154C->animationRateControl & 0x1F) << 8) + D_800D154C->animationRateControlLow;
        delta = (D_800D1891 << 8) + D_800D1892;
        var_v0 += delta * gFrameTicks;
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        D_800D154C->animationRateControl = (var_v0 >> 8) | 0x80;
        D_800D154C->animationRateControlLow = (u8) var_v0;
    } else {
        D_800D154C->animationRateControl = D_800D1890;
    }
}
void func_150774B4(void) {
    u8 goalPathNode;

    goalPathNode = D_800D154C->goalPathNode;
    if ((D_800D154C->pathNode == goalPathNode) || (goalPathNode == 0xFF)) {
        D_800D154C->taskAttributes |= 0x800;
        func_15075400((s32) D_800D1890);
    }
}
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 func_150ADA68(void);

/* Script command: pick the next path node for the current actor and store its position in the actor's grid. */
void func_15077508(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 first_flag;
    s8 second_flag;
    s32 index;
    s32 choice;
    PathNode *node;
    PathNode *previous;
    f32 random;
    f32 distance;
    f32 best;
    f32 dirX;
    f32 dirZ;

    target = 0xFF;
    if (D_800D1890 != 1) {
        if (D_800D154C->pathNode == D_800D154C->goalPathNode) {
            D_800D154C->goalPathDistance = 0;
            D_800D154C->taskAttributes |= 0x800;
            return;
        }
        if (D_800D154C->goalPathNode == 0xFF) {
            D_800D154C->goalPathDistance = 0;
        }
    }
    D_800D154C->taskAttributes &= ~0x800;
    if (D_800D2108[D_800D154C->spawnIndex] - 1 > 0) {
        second_flag = 0;
        first_flag = 0;
        if (D_800D154C->goalPathNode != 0xFF) {
            first_flag = 1;
        }
        if (D_800D154C->unk212[0] != 0xFF) {
            second_flag = 1;
        }
        if (D_800D154C->pathNode == 0xFF) {
            if (D_800D1890 == 1) {
                second_flag = 0;
                first_flag = 0;
                target = D_800D154C->previousPathNode;
            }
            if (target == 0xFF) {
                target = func_15086098(D_800D154C->x_position, D_800D154C->y_position, D_800D154C->z_position,
                    first_flag, second_flag, &D_800D154C->goalPathNode, &D_800D154C->unk212[0]);
            }
        } else if (D_800D154C->pathNode != 0xFF) {
            if (D_800D1890 == 1) {
                choice = 0xFF;
                node = &D_800D2350[D_800D154C->pathNode];
                // RULE-EXCEPTION: compiler-deleted body (maintainer ruling 2026-12-22, MATCH-PENDING): this direction from the
                // previous node is never read. The ROM keeps the outer test (0x15077674 lbu, 0x15077684 beq to the next
                // instruction) and skips seven temporaries ($t9 at 0x15077664, then $t7 at 0x150776A8), which fits one index
                // shift and two lh, lh, subu deltas. It shows nothing of the sqrtf, the divisions or the zero-length guard, so
                // their wording is a guess: `if (distance == 0.0f) distance = 1.0f;` and a `> 0.0f` test give the same bytes.
                // Without the body the empty test scores 5773; without the guard it scores 5388. The rules checker flags
                // this form only through this note.
                if (D_800D154C->previousPathNode != 0xFF) {
                    previous = &D_800D2350[D_800D154C->previousPathNode];
                    dirX = node->pos[0] - previous->pos[0];
                    dirZ = node->pos[2] - previous->pos[2];
                    distance = sqrtf(dirX * dirX + dirZ * dirZ);
                    if (distance != 0.0f) {
                        dirX /= distance;
                        dirZ /= distance;
                    } else {
                        dirX = 0.0f;
                        dirZ = 0.0f;
                    }
                }
                best = 10.0f;
                for (index = 0; index < 5; index++) {
                    if (node->links[index] != 0xFF && D_800D154C->previousPathNode != node->links[index]) {
                        random = func_150ADA68();
                        if (random < best) {
                            best = random;
                            choice = node->links[index];
                        }
                    }
                }
                target = choice;
                if (choice == 0xFF) {
                    D_800D154C->taskAttributes |= 0x800;
                    target = D_800D154C->previousPathNode;
                }
            } else {
                target = func_15086364(D_800D154C->pathNode, first_flag, second_flag, &D_800D154C->goalPathNode,
                    &D_800D154C->unk212[0]);
            }
        }
        if (target != 0xFF) {
            D_800D154C->pathPointIndex = 0;
            if (func_15086CBC(target, &x, &y, &z) != 0) {
                D_800D154C->goalPathDistance = D_800D2354;
                D_800D154C->previousPathNode = D_800D154C->pathNode;
                D_800D154C->pathNode = target;
                // RULE-EXCEPTION: bare block scope (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM keeps the node
                // index shift after the pathNode store (0x15077798 sll) and leaves the bc1f delay slot empty (0x15077800
                // nop); without the block, function-scope locals score 700.
                {
                    f32 width = D_800D2350[target].radius * 2.0f;
                    f32 dx = x - D_800D154C->x_position;
                    f32 dz = z - D_800D154C->z_position;
                    f32 length = sqrtf(dx * dx + dz * dz);

                    if (length > 1.0f) {
                        length = func_150ADA68() * width / length;
                        x -= dz * length;
                        z += dx * length;
                    }
                }
                D_800D2104[D_800D154C->spawnIndex][1].x = x;
                D_800D2104[D_800D154C->spawnIndex][1].y = y;
                D_800D2104[D_800D154C->spawnIndex][1].z = z;
            }
        }
    }
}
void func_150778F0(void) {
    u8 limit;
    u8 override;
    u8 minimum;

    limit = D_800D2108[D_800D154C->spawnIndex] - 1;
    override = D_800D154C->pathPointLimit;
    if (override != 0) {
        limit = override;
    }
    D_800D154C->pathPointIndex += D_800D154C->unk221;
    D_800D154C->pathPointIndex += limit;
    D_800D154C->pathPointIndex %= limit;
    minimum = D_800D154C->firstPathPoint;
    if (D_800D154C->pathPointIndex < minimum) {
        D_800D154C->pathPointIndex = minimum;
    }
}
void func_150779A8(void) {
    func_15075650();
    D_800D154C->unk223 = 0xB;
}

void func_150779D4(void) {
    struct127 *temp_a1;
    u8 var_v0;
    f32 distance;
    f32 threshold;

    var_v0 = 0;
    if (D_800D1892 != 0) {
        var_v0 = D_800D154C->unk222;
    }
    if ((var_v0 != *(u8 *) &gDebugActorIndex) && ((temp_a1 = &gActors[var_v0], (temp_a1->interaction_state != 1)) || (temp_a1->parentIndexPlusOne == 0)) && ((distance = func_1505A6F8(D_800D154C, temp_a1)) < (threshold = (f32) (D_800D1893 * 8)))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15077AA0(void) {
    D_800D154C->hitRuleSet = D_800D1890;
}
void func_15077ABC(void) {
    D_800D154C->orbitRadius = (u8) D_800D1890;
    D_800D154C->orbitStep = D_800D1891;
    D_800D154C->unk86 = (u8) (func_150ADA20() % 255U);
}
void func_15077B14(void) {
    D_800D154C->landedOnScriptKey = D_800D1890;
    D_800D154C->unk24D = D_800D1891;
}
void func_15060A30();

void func_15077B44(void) {
    func_15060A30((D_800D1890 << 8) + D_800D1891, D_800D154C);
}
void func_15077B80(void) {
    s32 mask;

    mask = (D_800D1890 << 8) + D_800D1891;
    D_800D154C->taskAttributes |= mask;
}
struct127 *func_1505F0AC(s32);

void func_15077BB4(void) {
    struct127 *temp_v0;

    temp_v0 = func_1505F0AC(D_800D1891);
    temp_v0->scriptCommand = 0;
    temp_v0->scriptKey = (u8) D_800D1890;
}
void func_15077BE4(void) {
    s32 mask;

    mask = (D_800D1890 << 8) + D_800D1891;
    mask = ~mask;
    D_800D154C->taskAttributes &= mask;
}
void func_15077C1C(void) {
    D_800D154C->sightRange = D_800D1890;
}

void func_15077C38(void) {
    f32 distance;
    f32 best;
    struct127 *entry;
    s32 i;

    best = 9999999.0f;
    D_800D154C->unk222 = 0;
    for (i = 0, entry = gActors; i != 25; i++, entry++) {
        if (entry->interaction_state != 0 && entry->health != 0 &&
            (entry->immune == 0 || entry->immune == 0xFF) &&
            (entry->parentIndexPlusOne == 0 || D_800D1892 != 0) &&
            (entry->id == D_800D1890 ||
             (entry->interaction_state == D_800D1891 && entry->stunned == 0))) {
            if (D_800D1893 == 0) {
                D_800D154C->unk222 = i;
                return;
            }
            distance = func_1505A72C(D_800D154C, entry);
            if (distance < best) {
                best = distance;
                D_800D154C->unk222 = i;
            }
        }
    }
}
void func_15077DA0(void) {
    D_800D154C->pathPointIndex = D_800D1890;
}
void func_15077DBC(void) {
    if (D_800D1890 != 0xFA) {
        D_800D154C->pathPointIndex = D_800D1890;
    }
    D_800D154C->x_position = D_800D2104[D_800D154C->spawnIndex][D_800D154C->pathPointIndex + 1].x;
    D_800D154C->y_position = D_800D2104[D_800D154C->spawnIndex][D_800D154C->pathPointIndex + 1].y;
    D_800D154C->z_position = D_800D2104[D_800D154C->spawnIndex][D_800D154C->pathPointIndex + 1].z;
}
/* Call context: func_10012718: unique active project prototype */
void func_10012718(u16, u8 *, s32, s16, s32);

void func_15077E9C(void) {
    s32 id = (D_800D1890 << 8) + D_800D1891;

    func_10012718(id, (u8 *) D_800D154C, 0x5DC0, 0x1F4, 0x9C4);
}
void func_15077EEC(void) {
    D_800D154C->hitPlayerScriptKey = D_800D1890;
}
void func_15077F08(void) {
    D_800D154C->maxTurnStepChange = (s16) ((D_800D1890 << 8) | D_800D1891);
}
void func_15077F34(void) {
    D_800D154C->turnAnimationSet = D_800D1890;
    D_800D154C->turnAnimationRate = D_800D1891;
}
void func_15056A00(struct127 *, u8, u8);

void func_15077F64(void) {
    s32 pad[2];
    u8 angle;
    u8 mode;
    GameSpatialPoint *point;
    f32 x;
    f32 z;

    mode = D_800D1890 - 1;
    point = &D_800D2104[D_800D154C->spawnIndex][D_800D154C->pathPointIndex];
    x = (f32)point[1].x - D_800D154C->x_position;
    z = D_800D154C->z_position - (f32)point[1].z;
    D_800D154C->targetAngle = func_1505A630(x, z, 0);
    angle = (D_800D154C->targetAngle - D_800D154C->moveAngle) >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if (D_80099A3C[mode][0] < angle) {
        D_800D154C->turnAnimationRate = D_800D1891;
        func_15056A00(D_800D154C, angle, mode);
    }
}

void func_15078074(void) {
    f32 temp_fs0;
    s32 var_s0;
    struct127 *var_s1;

    temp_fs0 = (f32) (D_800D1893 * 8);
    for (var_s0 = 0, var_s1 = gActors; var_s0 < 0x19; var_s0++, var_s1 = (var_s1 + 1)) {
        if ((var_s1->interaction_state != 0) && (var_s0 != gDebugActorIndex) && (func_1505A6F8(D_800D154C, var_s1) < temp_fs0)) {
            func_15075400((s32) D_800D1890);
            return;
        }
    }
}
void func_1507813C(void) {
    s32 index = D_800D154C->unk222;

    if (gActors[index].interaction_state == 0) {
        func_15075400((s32) D_800D1890);
    }
}
void func_150781A4(void) {
    D_800D154C->soughtRange = D_800D1891;
    D_800D154C->soughtId = D_800D1892;
    D_800D154C->foundScriptKey = D_800D1890;
    D_800D154C->foundActorScriptKey = D_800D1893;
}
void func_150781F4(void) {
    f32 x;
    f32 z;
    f32 distance;
    GameSpatialPoint *point;
    s32 index;

    index = D_800D1891 + 1;
    point = &D_800D2104[D_800D154C->spawnIndex][index];
    x = (f32)point->x - D_800D154C->x_position;
    z = (f32)point->z - D_800D154C->z_position;
    distance = sqrtf(x * x + z * z);
    x = (f32)(D_800D1893 * 8);
    if (((D_800D1892 == 0) && (distance < x)) ||
        ((D_800D1892 != 0) && (x < distance))) {
        func_15075400(D_800D1890);
    }
}
void func_150782CC(void) {
    D_800D154C->arrivalDistance = D_800D1890;
}
void func_150782E8(void) {
    if (((D_800D1892 == 0) && (D_800D154C->unique_id == D_800D1891)) || ((D_800D1892 == 1) && (D_800D154C->unique_id != D_800D1891))) {
        func_15075400((s32) D_800D1890);
    }
}

void func_15078358(void) {
    s32 temp_v0;

    temp_v0 = func_15083FB0(D_800D1890);
    D_800D154C->unk222 = temp_v0;
    if (temp_v0 == -1) {
        D_800D154C->unk222 = 0;
    }
}

void func_1507839C(void) {
    f32 var_fv0;
    f32 var_fv1;

    if (D_800D1892 == 0) {
        var_fv0 = func_1505A6F8(D_800D154C, &gActors[D_800D154C->unk222]);
    } else if (D_800D1892 == 1) {
        var_fv0 = func_1505A72C(D_800D154C, &gActors[D_800D154C->unk222]);
    } else {
        var_fv0 = fabsf(D_800D154C->y_position - *(f32 *)((u8 *)&D_800CC2E8 + D_800D154C->unk222 * 0x32C));
    }
    var_fv1 = (f32) (D_800D1893 * 8);
    if (D_800D1893 == 0xFF) {
        var_fv1 = (f32) (D_800D154C->sightRange * 8);
    }
    if (((D_800D1891 == 0) && (var_fv0 < var_fv1)) || ((D_800D1891 == 1) && (var_fv1 < var_fv0))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15078520(void) {
    func_15075400((s32) D_800D1890);
}
f32 func_15047D60(f32);
f32 math_atan2(f32, f32);
f32 func_15047C00(f32);

void func_15078544(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 offset_x;
    f32 offset_z;
    f32 cosine;
    f32 sine;
    f32 radians;
    u8 angle;
    s32 mode;
    s32 command;

    command = D_800D1890;
    mode = command >> 6;
    D_800D1890 = command & 0x3F;
    y = gActors[D_800D154C->unk222].y_position;
    x = gActors[D_800D154C->unk222].x_position;
    z = gActors[D_800D154C->unk222].z_position;
    offset_x = (((s8)D_800D1891 * 16) | (D_800D1893 >> 4)) * 8;
    offset_z = (((s8)D_800D1892 * 16) | (D_800D1893 & 15)) * 8;
    if (mode == 0) {
        angle = (u8)(gActors[D_800D154C->unk222].facingAngle >> 8) - 0x40;
        cosine = math_sin_byte(angle);
        sine = math_cos_byte(angle);
    } else if (mode == 1) {
        cosine = 0.0f;
        sine = 1.0f;
    } else {
        radians = math_atan2(D_800D154C->x_position - x, D_800D154C->z_position - z);
        cosine = func_15047D60(radians);
        sine = func_15047C00(radians);
    }
    x += offset_x * sine + offset_z * cosine;
    z += offset_z * sine - offset_x * cosine;
    D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].x = (s32)x;
    D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].y = (s32)y;
    D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].z = (s32)z;
}

void func_1507879C(void) {
    f32 animationTime;
    struct197 *state;

    state = *(struct197 **)((u8 *)&D_800CC5A0 + D_800D154C->unk222 * 0x32C);
    animationTime = state->animationTime;
    if (((D_800D1892 == 0) && (animationTime < (f32)(u32)D_800D1891)) ||
        ((D_800D1892 == 1) && ((f32)(u32)D_800D1891 < animationTime))) {
        func_15075400(D_800D1890);
    }
}
void func_15078874(void) {
    D_800D154C->unk251 = D_800D1890;
}
void func_15078890(void) {
    u32 mode = D_800D1892;

    if (((mode == 0) && (D_800D154C->unk251 == D_800D1891)) || ((mode == 1) && (D_800D154C->unk251 != D_800D1891))) {
        func_15075400((s32) D_800D1890);
    }
}

void func_15078900(void) {
    if (D_800D1893 != 0) {
        if (D_800D154C->unk222 == 0) {
            func_15075400((s32) D_800D1890);
        }
    } else if (((D_800D1892 == 0) && (D_800D1891 == *(&D_800CC521 + (D_800D154C->unk222 * 0x32C)))) || ((D_800D1892 == 1) && (D_800D1891 != *(&D_800CC521 + (D_800D154C->unk222 * 0x32C))))) {
        func_15075400((s32) D_800D1890);
    }
}

void func_15078A08(void) {
    struct197 *temp_a0;
    struct197 *animation;

    animation = D_800D154C->animation;
    temp_a0 = *(struct197 **)((u8 *)&D_800CC5A0 + (D_800D154C->unk222 * 0x32C));
    animation->animationTime = temp_a0->animationTime;
    animation->previousAnimationTime = temp_a0->previousAnimationTime;
}

s32 func_15078A60(s32 arg0) {
    s32 value;

    // RULE-EXCEPTION: uninitialised read, an out-of-range D_800D1892 skips the switch (0x15078A74 beqz $at,.L15078F58) and the comparison still loads value's home (0x15078F60 lw $a2,0x24($sp)), which only the cases store; value = 0 scores 7381 and a default case 7750
    switch (D_800D1892) {
    case 0:
        value = gActors[arg0].xz_velocity;
        break;
    case 1:
        value = gActors[arg0].unk2E4.w;
        break;
    case 2:
        value = gActors[arg0].unk2E8;
        break;
    case 3:
        value = gActors[arg0].unk2EC;
        break;
    case 4:
        value = gActors[arg0].y_position;
        break;
    case 5:
        value = gActors[arg0].stickSpeed;
        break;
    case 6: {
        f32 dx;
        f32 dz;
        u8 heading;
        struct127 *other;
        s32 difference;

        other = &gActors[arg0];
        // RULE-EXCEPTION: in-place update, heading -= 0x40 as its own statement; (facingAngle >> 8) - 0x40 in one expression scores 2420 against the 170 relocation-only baseline (0x15078AC4 mfc1 $a2 becomes $a1)
        heading = other->facingAngle >> 8;
        heading -= 0x40;
        dx = other->x_position - D_800D154C->x_position;
        dz = other->z_position - D_800D154C->z_position;
        difference = ((u8)(math_atan2(dx, dz) * 40.743664f) - heading) & 0xFF;
        value = difference;
        if (difference > 128) {
            value = 256 - difference;
        }
        break;
    }
    case 7:
        value = gActors[arg0].carriedActor;
        break;
    case 8:
        value = gActors[arg0].stunned;
        break;
    case 9: {
        GameA28B0NestedState *nested;

        nested = (GameA28B0NestedState *)gActors[arg0].extension;
        value = 0;
        if (nested->unk_08 != 0 && nested->unk_16 != 0) {
            value = 2;
        }
        break;
    }
    case 10:
        value = gActors[arg0].heightAboveGround;
        break;
    case 11:
        value = gActors[0].extension->currentAction;
        break;
    case 12:
        value = gActors[0].extension->matrix_physics;
        break;
    case 13:
        value = gActors[0].unk102;
        break;
    case 14:
        value = D_800BE9EC;
        break;
    case 15:
        value = gActors[D_800D154C->unk222].id;
        break;
    case 16:
        value = gActors[arg0].health;
        break;
    case 17:
        value = gActors[D_800D154C->unk222].scriptKey;
        break;
    case 18:
        value = gActors[arg0].disable_run;
        break;
    }
    if (((D_800D1891 == 0) && (value == D_800D1893)) ||
        ((D_800D1891 == 1) && (value != D_800D1893)) ||
        ((D_800D1891 == 2) && (value < D_800D1893)) ||
        ((D_800D1891 == 3) && (D_800D1893 < value)) ||
        ((D_800D1891 == 4) && (D_800D1893 >= value)) ||
        ((D_800D1891 == 5) && (value >= D_800D1893))) {
        return 1;
    }
    return 0;
}
s32 func_15078A60(s32);

void func_1507900C(void) {
    if (func_15078A60(0U) != 0) {
        func_15075400((s32) D_800D1890);
    }
}
s32 func_15078A60(s32);                              /* extern */
s32 func_1507BB28(s32, s32);                         /* extern */

void func_1507903C(void) {
    if (func_15078A60(0U) != 0) {
        D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D1890);
        D_800D154C->scriptCommand -= 1;
    }
}

void func_15079090(void) {
    if (func_15078A60(gDebugActorIndex) != 0) {
        func_15075400((s32) D_800D1890);
    }
}
s32 func_1507BB28(s32, s32);

void func_150790C4(void) {
    if (func_15078A60(gDebugActorIndex) != 0) {
        D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D1890);
        D_800D154C->scriptCommand -= 1;
    }
}
void func_1507911C(void) {
    s16 threshold;
    s16 coordinate;
    u8 index;

    threshold = (D_800D1891 << 8) | D_800D1892;
    index = D_800D1893 & 1;
    if (index) {
        index = gDebugActorIndex;
    }
    coordinate = (s32)gActors[index].y_position;
    if (D_800D1893 & 2) {
        coordinate = (s32)gActors[index].x_position;
    }
    if (coordinate < threshold) {
        func_15075400(D_800D1890);
    }
}
/* Semantic role: actor_script_set_representation_override.
 * Script operand D_800D1890 is stored at actor +1C9, or 0xFF if it exceeds
 * total count +2C9. Zero is stored unchanged; this handler does not apply it.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_script_set_representation_override(void) {
    if ((s32) D_800D154C->representationCount < (s32) D_800D1890) {
        D_800D154C->representationOverride = 0xFF;
        return;
    }
    D_800D154C->representationOverride = D_800D1890;
}
/* Call context: func_1505A630: unique active project prototype */
/* Call context: func_1505D024: unique active project prototype */
u16 func_1505A630(f32, f32, s32);
s32 func_1505D024();

void func_15079228(void) {
    f32 f0;
    f32 f2;
    s32 temp_v1;
    s32 a2;

    f0 = gZones[D_800D154C->unk251].x;
    f2 = gZones[D_800D154C->unk251].z;
    temp_v1 = func_1505A630(D_800D154C->x_position - f0, f2 - D_800D154C->z_position, 0);
    a2 = temp_v1 & 0xFFFF;
    if (temp_v1 == 0) {
        a2 = 1;
    }
    func_1505D024(D_800D154C, D_800D1890, a2, -1);
    D_800D154C->scriptCommand -= 1;
    D_800D154C->unk21C = 1;
}
void func_150792E0(void) {
    D_800D154C->scriptKey = D_800D1890;
}
void func_150792FC(void) {
    D_800D154C->unk2F8 = (u16) (D_800D154C->unk2F8 & 0xFFF8);
    D_800D154C->unk2F8 = (u16) (D_800D154C->unk2F8 | D_800D1890);
}
void func_15079334(void) {
    struct127 *temp_v1;
    u32 temp_v0;

    temp_v0 = D_800D154C->unkA8;
    if (temp_v0 != 0) {
        temp_v1 = &gActors[temp_v0 & 0x7F];
        temp_v1->scriptCommand = 0;
        temp_v1->scriptKey = (u8) D_800D1890;
    }
}
/* Raw callee sign-extends arg1 to 16 bits and returns its result in v0. */
extern s32 func_1514D3B0(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void func_15079390(void) {
    s32 temp_v0;
    s32 second;
    s32 third;

    temp_v0 = D_800D1890;
    second = D_800D1891;
    third = D_800D1892;
    func_1514D3B0(D_800D154C, temp_v0, second, third);
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_150793D8(void) {
    f32 offset_x;
    f32 offset_z;
    f32 offset_y;
    u32 random;
    u16 angle;
    s16 x;
    s16 z;

    x = (s32)gActors[0].x_position;
    z = (s32)gActors[0].z_position;
    if ((x < -1180) || (x > 1180) || (z < -1180) || (z > 1180)) {
        x = 0;
        z = 0;
    }
    random = func_150ADA20();
    angle = random;
    func_1505A184(angle, 550.0f, 0.0f, &offset_x, &offset_z, &offset_y);
    x = (s32)(x + offset_x);
    z = (s32)(z + offset_z);
    if (x < -1200) {
        x = -1200;
    }
    if (x > 1200) {
        x = 1200;
    }
    if (z < -1200) {
        z = -1200;
    }
    if (z > 1200) {
        z = 1200;
    }
    D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].x = x;
    D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].z = z;
}

void func_15079570(void) {
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = func_1505A6F8(D_800D154C, &gActors[D_800D154C->unk222]);
    D_800D154C->stickSpeed = (f32) D_800D154C->xz_velocity;
    temp_fv1 = 2.0f * (temp_fv0 / D_800D154C->stickSpeed);
    D_800D154C->y_velocity = (f32) (D_800D154C->gravity * temp_fv1 * 0.5f);
    D_800D154C->y_velocity += 2.0f * ((*(f32 *) ((u8 *) &D_800CC2E8 + D_800D154C->unk222 * 0x32C) - D_800D154C->y_position) / temp_fv1);
}
void func_1507965C(void) {
    s32 index;
    struct127 *state;

    index = func_15083FB0(D_800D1890);
    if (index != -1) {
        state = &gActors[index];
        state->scriptKey = D_800D1891;
        state->scriptCommand = 0;
        state->unk23A = 0;
    }
}

void func_150796CC(void) {
    s32 index;

    index = func_15083FB0(D_800D1890);
    if (D_800D1892 != 0) {
        if (index != -1) {
            D_800CC3F5[index * 0x32C] = D_800D1891;
        }
    } else if (index != -1 && (&D_800CC3D4)[index * 0x32C] != 0) {
        func_15075400(D_800D1891);
    }
}
void func_15079790(void) {
    s16 x;
    s16 z;

    if (D_800D1892 != 0) {
        D_800D154C->id = 0xFF;
        return;
    }
    D_800D154C->id = 0x3A;
    x = (func_150ADA20() % 500U) - 250;
    z = (func_150ADA20() % 500U) - 250;
    D_800D154C->x_position = (f32) (D_800D2104[D_800D154C->spawnIndex]->x + x);
    D_800D154C->z_position = (f32) (D_800D2104[D_800D154C->spawnIndex]->z + z);
}
/* Call context: func_15075548: unique active project prototype */

void func_15079880(void) {
    s32 var_v0;

    var_v0 = (s32) (*(f32 *)&D_800CC30C + (f32) (s8) D_800D1892);
    if (var_v0 < (s32) D_800D1891) {
        var_v0 = (s32) D_800D1891;
    } else if (var_v0 >= 0xFB) {
        var_v0 = 0xFA;
    }
    D_800D1892 = (u8) var_v0;
    func_15075548();
}
void func_150781F4(void);

void func_150798F8(void) {
    D_800D1891 = D_800D154C->pathPointIndex;
    func_150781F4();
}
void func_1507E7E4(struct127 *, u8, u8, s32, s32);

void func_15079928(void) {
    s32 value;

    value = (D_800D1891 << 16) + D_800D1892;
    if ((value &= 0xFFFF) == 0) {
        value = 0xFFFF;
    }
    func_1507E7E4(D_800D154C, D_800D1890, D_800D1893, value, 0);
}
/* Call context: func_1507EB4C: unique active project prototype */
void func_1507EB4C(struct127 *, s32);

void func_15079988(void) {
    func_1507EB4C(D_800D154C, (s32) D_800D1890);
}
void func_150799B4(void) {
    s32 var_a0;

    var_a0 = (D_800D1890 << 8) + D_800D1891;
    if (D_800D1892 != 0) {
        var_a0 += func_150ADA20(var_a0) % (u8) D_800D1892;
    }
    func_15060A30(var_a0, D_800D154C);
}
void func_15079A28(void) {
    D_800D154C->fallAction = D_800D1890;
    D_800D154C->fallActionHeight = D_800D1891;
}

void func_15079A58(void) {
    D_800D2110[D_800D154C->spawnIndex] = (D_800D1890 << 8) + D_800D1891;
}

/* Call context: func_1505A630: unique active declaration in the allowed source */
u16 func_1505A630(f32, f32, s32);

s32 func_15079A98(s32 arg0) {
    GameSpatialPoint *temp_v0;
    struct127 *temp_v1;

    temp_v0 = D_800D2104[D_800D154C->spawnIndex];
    temp_v1 = &gActors[arg0];
    return func_1505A630((f32)temp_v0->x - temp_v1->x_position,
                  temp_v1->z_position - (f32)temp_v0->z,
                  0);
}

void func_15079B30(void) {
    s32 index;
    s32 *counter;

    switch (D_800D1891) {
    case 0:
    case 1:
        index = gDebugActorIndex;
        break;
    default:
        index = func_15083FB0(D_800D1891 - 2);
        if (index == -1) {
            return;
        }
        break;
    }
    switch (D_800D1892) {
    case 1:
        counter = &gActors[index].unk2E4.w;
        break;
    case 2:
        counter = &gActors[index].unk2E8;
        break;
    case 3:
        counter = &gActors[index].unk2EC;
        break;
    case 4:
    case 5: {
        struct127 *saved_state;
        s32 saved_index;

        saved_state = D_800D154C;
        saved_index = gDebugActorIndex;
        D_800D154C = &gActors[index];
        gDebugActorIndex = index;
        if (D_800D154C->scriptKey != D_800D1890) {
            D_800D154C->scriptKey = D_800D1890;
            D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D154C->scriptKey);
            D_800D154C->unk21C = 0;
        }
        gDebugActorIndex = saved_index;
        D_800D154C = saved_state;
        return;
    }
    case 6:
        gActors[index].modelOffsetY = (u32)D_800D1890;
        return;
    case 7:
        gActors[index].pitch = 0.0f;
        return;
    case 8: {
        u16 angle;

        angle = func_15079A98(D_800D154C->unk222);
        if ((func_15079A98(gDebugActorIndex) - angle) & 0x8000) {
            D_800D154C->unk221 = D_800D1890;
        }
        return;
    }
    case 9: {
        u16 value;

        value = (D_800D1893 << 8) | D_800D1890;
        D_800D154C->wantedAnimation = value;
        return;
    }
    case 10:
        D_800D154C->nearRange = D_800D154C->sightRange + (s8)D_800D1890;
        return;
    case 11:
        D_800D154C->nearBlockedHeight = D_800D1890;
        return;
    }
    switch (D_800D1893) {
    case 0:
        *counter = D_800D1890;
        break;
    case 1:
        *counter -= 1;
        break;
    case 2:
        *counter += gFrameTicks;
        break;
    case 3:
        *counter += 1;
        break;
    case 4:
        *counter -= gFrameTicks;
        break;
    case 5:
        *counter -= D_800CC264;
        break;
    case 6:
        *counter += D_800CC264;
        break;
    }
}

void func_15079F24(void) {
    D_800D154C->timeScale = D_800D1898[D_800D1890];
}
void func_15079F50(void) {
    D_800D154C->hitActionOverride = D_800D1890;
}
void func_15079F6C(void) {
    unsigned tmp0 = D_800D1890;
    unsigned tmp1 = D_800D1891 & 0xFFu;

    D_800D154C->unk224 = (tmp0 << 8) | tmp1;
    D_800D154C->unk22B = D_800D1892;
    D_800D154C->unk226 = D_800D1893;
}

void func_15079FBC(void) {
    s16 speed;

    if ((gActors[0].parentIndexPlusOne == 0) ||
        (gActors[0].stickSpeed < 5.0f)) {
        D_800D154C->scriptKey = D_800D1891;
        D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D154C->scriptKey);
        D_800D154C->scriptCommand -= 1;
        return;
    }
    D_800D154C->targetAngle = gActors[0].extension->wantedHeading;
    if (gActors[0].extension->chased != 0) {
        speed = (s32)gActors[0].stickSpeed;
    } else {
        speed = (s32)(gActors[0].stickSpeed * 0.7f);
    }
    if (speed < 17) {
        D_800D1893++;
        D_800D1890 = 8;
    }
    D_800D1892 = speed;
    func_15075F40();
    D_800D154C->movementControl |= 0x40;
}
void func_1507A100(void) {
    s32 value;

    value = ((s8)D_800D1892 << 8) | D_800D1893;
    (&D_800D2104[D_800D154C->spawnIndex][D_800D1890 + 1].x)[D_800D1891] =
        value;
}

void func_1507A164(void) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = (s32) (*(f32 *) &D_800CC30C + (f32) (s8) D_800D1892);
    var_v1 = D_800D1891;
    if (var_v0 < var_v1) {
        var_v0 = var_v1;
    } else {
        var_v1 = D_800D1890;
        if (var_v1 < var_v0) {
            var_v0 = var_v1;
        }
    }
    D_800D154C->stickSpeed = (f32) var_v0;
    if (D_800D154C->stickSpeed == 1.0f) {
        D_800D154C->stickSpeed = 0.5f;
    }
}
void func_1507A210(void) {
    D_800D154C->unk223 = 0;
    D_800D154C->unk21C = (s16) (D_800D1890 * 0x64);
    D_800D154C->unk22C = (u16) (D_800D154C->unk22C & 0xFD);
    func_15075498();
}
void func_1507A270(void) {
    func_1503DE70(D_800D154C, (s32) D_800D1890, (s32) (s8) D_800D1891);
}
/* Call context: func_15075CA0: unique active project prototype */

void func_1507A2A4(void) {
    D_800D1893 = (func_150ADA20() % (u8) D_800D1891) + D_800D1893;
    func_15075CA0();
}
void func_1507A2F8(void) {
    s32 index;
    u32 count;
    u8 candidates[25];
    u8 *state;

    count = 0;
    for (index = 0, state = (u8 *) gActors; index < 25; index++) {
        if (*(s32 *) state != 0 && D_800D1890 == state[4]) {
            candidates[count++] = index;
        }
        state += 0x32C;
    }
    if (count != 0) {
        index = func_150ADA20() % count;
        D_800D154C->unkA8 = D_800D154C->unk222;
        D_800D154C->unk222 = candidates[index];
    }
}
void func_1507A3B4(void) {
    D_800D154C->unk222 = D_800D154C->unkA8;
}
void func_1507A3CC(void) {
    D_800D154C->sightHeight = D_800D1890;
}

s32 func_1507A3E8(void) {
    return (((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF));
}
void func_1507A428(void) {
    s32 tmp = ((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF);
    D_800D154C->hiddenParts = ~(tmp | 1);
}
void func_1507A47C(void)
{
  struct127 *new_var;
  s32 tmp = ((((D_800D1890 << 16) << 8) | (((((((((((D_800D1891 & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) << 0x10)) | ((D_800D1892 << 3) << 5)) | (D_800D1893 & 0xFFu);
  new_var = (0, D_800D154C);
  new_var->hiddenParts &= ~tmp;
}
void func_1507A4D4(void) {
    s32 tmp = ((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF);
    D_800D154C->hiddenParts |= tmp;
}
void func_1507A528(void) {
    s32 var_a1;
    s8 temp_v1;
    s32 var_a0;

    if (D_800D1890 == 0) {
        D_800D154C->unk221 = D_800D1891;
        return;
    }
    if (D_800D1890 == 1) {
        D_800D154C->unk221 = (u8) -D_800D154C->unk221;
        return;
    }
    if (D_800D1890 == 2) {
        var_a0 = D_800D1892 ? D_800D1892 : D_800D2108[D_800D154C->spawnIndex] - 1;
        D_800D154C->unk221 = -D_800D154C->unk221;
        temp_v1 = D_800D154C->unk221;
        var_a1 = D_800D154C->pathPointIndex + temp_v1;
        if (temp_v1 > 0) {
            var_a1 += D_800D1893;
        } else {
            var_a1 -= D_800D1893;
        }
        if (var_a1 >= (s32) var_a0) {
            var_a1 -= var_a0;
        } else if (var_a1 < 0) {
            var_a1 += var_a0;
        }
        D_800D154C->pathPointIndex = (u8) var_a1;
    }
}
/* Call context: func_1505A630: unique active declaration in the allowed source */

void func_1507A620(void) {
    struct127 *other;
    struct127 *state;
    u16 angle;

    state = D_800D154C;
    angle = state->unk222;
    if (D_800D1891 != 0) {
        angle = state->targetAngle >> 8;
    } else {
        other = &gActors[angle];
        angle = (D_800D154C->facingAngle - func_1505A630(other->x_position - state->x_position,
                           state->z_position - other->z_position, 0)) >> 8;
    }
    if (((angle - D_800D1892) & 0xFF) < ((D_800D1893 - D_800D1892) & 0xFF)) {
        func_15075400(D_800D1890);
    }
}

u16 func_1507A6FC(s32 arg0) {
    return gControllerPads[arg0].button;
}
void func_1507A71C(void) {
    s32 flags;
    u16 mask;

    flags = func_1507A6FC(D_800D1890);
    mask = (D_800D1891 << 8) | D_800D1892;
    if (((flags & 0xFFFF) & mask) == mask) {
        func_15075400(D_800D1893);
    }
}

void func_1507A774(void) {
    u16 value;

    value = (D_800D1891 << 8) | D_800D1892;
    if (value == gLevel) {
        func_15075400((s32)D_800D1890);
    }
}
void func_1507A7C0(void) {
    D_800D154C->disable_run = D_800D1890;
}
void func_1507A7DC(void) {
    func_150836CC(D_800D154C, D_800D1890);
}
void func_1507A808(void) {
    D_800D154C->unk22C = (u16) ((D_800D154C->unk22C & D_800D1890) | D_800D1891);
}
void func_1507A838(void) {
    if (D_800D154C->health == D_800D1891) {
        func_15075400((s32) D_800D1890);
    }
}
void func_1512D748(struct108 *arg0, s32 arg1, s32 arg2);

void func_1507A878(void) {
    func_1512D748(0, (s32) D_800D1890, (s32) D_800D1891);
}

void func_1507A8A8(void) {
    if ((D_800CC335 != 0) || (D_800BE616 != 0)) {
        func_15075400((s32) D_800D1890);
    }
}

void func_1507A8EC(void) {
    if (D_800D1891 == *(&D_800CC2D4 + (D_800D154C->unk222 * 0x32C))) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
void *actor_find_by_id(u8);

void func_1507A984(void) {
    void *temp_v0;

    if (D_800D1890 != 0) {
        temp_v0 = actor_find_by_id(D_800D1890);
        if (temp_v0 != 0) {
            if (D_800D1892 == 0) {
                D_800D154C->unk101 |= 4;
            }
            if (D_800D1893 != 0) {
                D_800D154C->unk101 |= 0x40;
            }
            D_800D154C->parentIndexPlusOne = ((s32) ((struct127 *)temp_v0 - gActors)) + 1;
            D_800D154C->parentJoint = (s32) D_800D1891;
        }
    } else {
        D_800D154C->parentIndexPlusOne = 0;
    }
}

void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameSpatialPoint *points;

    angle = (D_800D1890 << 8) | D_800D1891;
    switch (D_800D1892) {
    case 0:
        D_800D154C->targetAngle = D_800D154C->moveAngle + angle;
        break;
    case 1:
        D_800D154C->targetAngle = D_800D154C->moveAngle - angle;
        break;
    case 2:
        D_800D154C->targetAngle = angle;
        break;
    case 3:
        D_800D154C->moveAngle = D_800D154C->targetAngle;
        D_800D154C->facingAngle = D_800D154C->targetAngle;
    // RULE-EXCEPTION: mid-switch default, case 3 falls into it; without it case 4's f32->u16 conversion loses the hoisted 0x1507AB7C lui $at,0x4F00 and 0x1507ABA0 beql $t0,$zero (case 3 with break scores 620, default after any other case scores 620)
    default:
        break;
    case 4:
        points = D_800D2104[D_800D154C->spawnIndex];
        rotation = (u16)(math_atan2(points[D_800D1891 + 1].x - points[D_800D1890 + 1].x, points[D_800D1891 + 1].z - points[D_800D1890 + 1].z) * 10430.378f) + (D_800D1893 << 8);
        D_800D154C->targetAngle = rotation + 0x4000;
        break;
    case 5:
        D_800D154C->targetAngle = func_150ADA20();
        break;
    case 6:
        D_800D154C->targetAngle = D_800D154C->moveAngle;
        break;
    case 7:
        D_800D154C->moveAngle = *(u16 *)((u8 *)&D_800CC34A + D_800D154C->unk222 * 0x32C) + angle;
        break;
    case 8:
        D_800D154C->moveAngle = D_800D154C->facingAngle;
        break;
    }
}
void func_1507ACB0(void) {
    D_800D154C->firstPathPoint = D_800D1890;
    D_800D154C->pathPointLimit = D_800D1891;
}
void func_1507ACE0(void) {
    D_800D154C->moveTurnStep = D_800D1890;
    D_800D154C->faceTurnStep = D_800D1890;
    D_800D154C->moveTurnStepLow = D_800D1891;
    D_800D154C->faceTurnStepLow = D_800D1891;
}
void func_1507AD30(void) {
    D_800D154C->dropScriptKey = D_800D1890;
    D_800D154C->dropHeight = D_800D1891;
}
void func_1507AD60(void) {
    D_800D154C->zoneSetId = D_800D1890;
}
s32 func_1507A3E8(void);
void func_1507AD7C(void) {
    s32 mask;

    mask = func_1507A3E8();
    D_800D154C->movementControl |= mask;
}
void func_1507ADAC(void) {
    s32 mask;

    mask = ~func_1507A3E8();
    D_800D154C->movementControl = (s32) (D_800D154C->movementControl & mask);
}
void func_1507ADE0(void) {
    s32 previous;
    s32 current;
    s32 var_a1;
    s32 temp_lo;

    previous = D_800D154C->facingAngle;
    current = D_800D154C->targetAngle;
    var_a1 = current - previous;
    if (var_a1 < 0) {
        var_a1 = -var_a1;
    }
    if (var_a1 >= 0x8001) {
        var_a1 += 0xFFFF0000;
    }
    if (var_a1 < 0) {
        var_a1 = -var_a1;
    }
    temp_lo = var_a1 / (s32) D_800D1890;
    D_800D154C->faceTurnStep = (u8) (temp_lo >> 8);
    D_800D154C->faceTurnStepLow = temp_lo & 0xFF;
}
void func_1507AE78(void) {
    D_800D154C->sightHeight = D_800D1890;
}
void func_1507AE94(void) {
    D_800D154C->hitRadius = (s16) ((D_800D1890 << 8) | D_800D1891);
    D_800D154C->hitHalfHeight = (s16) ((D_800D1892 << 8) | D_800D1893);
    D_800D154C->hitRadius = (s16) (s32) ((f32) D_800D154C->hitRadius * D_800D154C->xz_scale);
    D_800D154C->hitHalfHeight = (s16) (s32) ((f32) D_800D154C->hitHalfHeight * D_800D154C->y_scale);
}
void func_1507AF3C(void) {
    D_800D154C->hitCenterY = (s16) ((D_800D1890 << 8) | D_800D1891);
    D_800D154C->hitCenterY = (s16) (s32) ((f32) D_800D154C->hitCenterY * D_800D154C->y_scale);
}
void func_1507AF98(void) {
    D_800D154C->hitSideOffset = (s16) ((D_800D1890 << 8) | D_800D1891);
    D_800D154C->hitForwardOffset = (s16) ((D_800D1892 << 8) | D_800D1893);
    D_800D154C->hitSideOffset = (s16) (s32) ((f32) D_800D154C->hitSideOffset * D_800D154C->xz_scale);
    D_800D154C->hitForwardOffset = (s16) (s32) ((f32) D_800D154C->hitForwardOffset * D_800D154C->xz_scale);
}
void func_1507B040(void) {
    D_800D154C->moveAngle = D_800D154C->facingAngle;
}
void *func_15072208(void *, s32);
void func_1506160C(struct127 *, u8, u8, u8, u8);
s32 func_1507BB28(s32, s32);

void func_1507B058(void) {
    struct127 *sp24;
    s32 sp20;

    sp24 = D_800D154C;
    sp20 = (s32) gDebugActorIndex;
    D_800D154C = func_15072208(D_800D154C, 0);
    gDebugActorIndex = (u8) ((s32) ((u8 *) D_800D154C - (u8 *) gActors) / 812);
    if (D_800D154C != 0) {
        switch (D_800D1890) {
        case 0:
            func_1506160C(D_800D154C, 1, (s32) D_800D1891, 0, 0U);
            break;
        case 1:
            D_800D154C->scriptKey = D_800D1891;
        case 2:
            D_800D154C->scriptCommand = (struct216 *)func_1507BB28(0, D_800D1891);
            D_800D154C->unk21C = 0;
            break;
        }
    }
    gDebugActorIndex = (u8) sp20;
    D_800D154C = sp24;
}
void func_1507B15C(void) {
    D_800D154C->disable_jump = D_800D1890;
}
/* Call context: func_15062B1C: unique active project prototype */
/* Call context: func_15062B50: unique active project prototype */
void func_15062B1C(void *, f32);
void func_15062B50(void *, f32);

void func_1507B178(void) {
    s16 temp_v1;

    temp_v1 = (D_800D1891 << 8) | D_800D1890;
    if (D_800D1893 == 2) {
        D_800D154C->collisionCenterY = (s16) (s32) ((f32) temp_v1 * D_800D154C->y_scale);
        return;
    }
    if (D_800D1893 == 1) {
        func_15062B50(D_800D154C, (f32) temp_v1);
        return;
    }
    func_15062B1C(D_800D154C, (f32) temp_v1);
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BAD8(s32, s32);
s32 func_1506E46C(struct127 *, s32 *, s32);
s32 func_1507A3E8(void);

void func_1507B234(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B280(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BA4C(s32, s32);

void func_1507B2CC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0x708);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B318(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B364(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3B0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3FC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B448(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B494(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0xBE, 0x514);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B4E0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B52C(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x64, 0x320);
    }
}
void func_1507B578(void) {
    D_800D154C->attackMoveIndexPlusOne = D_800D1890;
    D_800D154C->attackMoveTimeLeft = (f32)(u32)D_800D1891;
}
void func_1507B5C4(void) {
    if (D_800D154C->extension->availableAction == D_800D1891) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32)D_800D1890);
    }
}
void func_1507B630(void) {
    GameA28B0NestedState *extension;

    if ((D_800D154C->disable_run == 0) && (D_800D154C->heightAboveGround == 0.0f)) {
        if (D_800D154C->extension->currentAction != 0) {
            D_800D1890 ^= 1;
        }
        if (D_800D1890 != 0) {
            extension = (GameA28B0NestedState *)D_800D154C->extension;
            ((struct126 *)extension)->pressedButtons = (u16) (((struct126 *)extension)->pressedButtons | 0x4000);
            D_800D154C->extension->pressedButtonsTicks = 0;
        }
    } else {
        D_800D154C->scriptCommand -= 1;
    }
    D_800D154C->unk21C = 0x64;
}
void func_1507B6E0(void) {
    if ((D_800D154C->disable_run != 0) || (D_800D154C->heightAboveGround > 5.0f)) {
        D_800D154C->scriptCommand -= 1;
        D_800D154C->unk21C = 0x64;
    }
}
void func_1507B734(void) {
    s32 temp_t9;

    temp_t9 = ((D_800D1890 << 8) | D_800D1891) & 0xFFFF;
    if (D_800D1893 != 0) {
        D_800D154C->extension->pressedButtons = temp_t9;
        D_800D154C->extension->pressedButtonsTicks = D_800D1892;
        return;
    }
    D_800D154C->extension->heldButtons = temp_t9;
    D_800D154C->extension->heldButtonsTicks = D_800D1892;
}
void func_1507B7BC(void) {
    func_15075548();
    D_800D154C->unk223 = 0x11;
}
void func_1507B7E8(void) {
    struct127 *temp_v0;

    temp_v0 = &gActors[D_800D154C->unk222];
    if ((temp_v0->stunned != 0) || (temp_v0->health == 0)) {
        D_800D1891 ^= 1;
    }
    if (D_800D1891 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
typedef void (*GameA28B0Callback)(s32);

void func_1507B884(void) {
    struct127 *saved_state;
    s32 saved_index;
    u8 selector;
    GameA28B0Callback callback;

    selector = D_800D1890;
    callback = D_80086150[selector];
    if (callback != 0) {
        saved_state = D_800D154C;
        saved_index = gDebugActorIndex;
        callback(selector);
        D_800D154C = saved_state;
        gDebugActorIndex = saved_index;
    }
}
void func_1507B8F4(void) {
    struct126 *extension;

    if ((D_800BE616 != 0) && ((D_800D1891 != 0) || ((extension = D_800D154C->extension, (extension != 0)) && (extension->computerControlled != 0)))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_1507B958(void) {
    D_800D154C->floatWeight = D_800D1890;
}
void func_1507B974(void) {
    struct127 *var_v1;
    s32 parentIndexPlusOne;

    parentIndexPlusOne = D_800D154C->parentIndexPlusOne;
    var_v1 = D_800D154C;
    if (parentIndexPlusOne != 0) {
        var_v1 = (struct127 *) ((parentIndexPlusOne * 0x32C - 0x32C) + (u8 *)gActors);
    }
    if (D_800D1891 == D_800D2104[var_v1->spawnIndex][var_v1->pathPointIndex + D_800D1893].unk_6) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15060A9C();

void func_1507BA48(void) {
    u16 value;

    value = (D_800D1892 << 8) | D_800D1893;
    if (D_800D1890 != 0) {
        value += func_150ADA20() % D_800D1890;
    }
    func_15060A9C(value, D_800D154C);
}
s32 func_1507A3E8();                                /* extern */

void func_1507BAD0(void) {
    D_800D154C->unkFC = func_1507A3E8();
}
void func_1507BAF8(void) {
    D_800D154C->impactSound = func_1507A3E8();
}
void func_1507BB20(void) {
}
typedef struct GameA28B0ScriptEntry {
    u8 *value;
    u8 key;
    u8 pad5[3];
} GameA28B0ScriptEntry;

extern GameA28B0ScriptEntry D_80086A88[];

s32 func_1507BB28(s32 arg0, s32 arg1) {
    AnimationRoute *data;
    GameA28B0ScriptEntry *entries;
    s32 index;

    data = D_800D1588[D_800D154C->id];
    if (data == NULL) {
        return (s32)D_8009A120;
    }
    entries = ((GameA28B0RouteHeader *)data - 1)->entries;
    if (entries == NULL) {
        return (s32)D_8009A120;
    }
    for (index = 0; arg1 != entries[index].key; index++) {
        if (entries[index].value == 0) {
            index = 0;
            entries = D_80086A88;
            while (arg1 != entries[index].key) {
                if (entries[index].value == 0) {
                    for (;;) {
                    }
                }
                index++;
            }
            return (s32)entries[index].value;
        }
    }
    return (s32)entries[index].value;
}

typedef struct GameA28B0ScriptState {
    u8 pad0[0xF4];
    s32 flags;
    u8 padF8[0x120];
    u8 *command;
    u16 timer;
    u8 pad21E[0x14];
    u8 script;
} GameA28B0ScriptState;

void func_1507BC14(GameA28B0ScriptState *state) {
    if ((state->timer != 0) && (state->command != 0)) {
        if (state->timer != 25500) {
            state->timer -= D_800CC264;
        }
        if ((state->timer >= 50000) || (state->timer == 0)) {
            state->timer = 0;
            if (state->flags & 0x400) {
                state->timer = 20000;
                state->flags &= ~0x400;
                state->flags |= 4;
            }
        } else {
            return;
        }
    }
    if (state->command == 0) {
        state->command = (u8 *)func_1507BB28(0, state->script);
        state->timer = 0;
    }
    while (state->timer == 0) {
        if (*state->command >= 0xF7) {
            state->command++;
        } else {
            D_800D1890 = state->command[1];
            D_800D1891 = state->command[2];
            D_800D1892 = state->command[3];
            D_800D1893 = state->command[4];
            D_80086730[*state->command]();
            state->command += 5;
        }
    }
}

void func_15077508(void);
void func_15079B30(void);

/*
 * This unit's .data from 0x80086730 (partial), in address order: the script
 * command handlers func_1507BC14 dispatches by opcode, and the default script
 * table func_1507BB28 searches.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_80086730[])(void) = {
    func_1507735C, func_15075548, func_15075BE8, func_1507A774,
    func_1507A71C, func_1507A7C0, func_15075C24, func_15075CA0,
    func_15075DE8, func_15075E6C, func_15075E98, func_15075EB4,
    func_15075F00, func_15075F40, func_1507BA48, func_15075F6C,
    func_1507602C, func_150761C8, func_1507BAD0, func_150761F4,
    func_1507AE94, func_1507A7DC, func_1507A838, func_1507A878,
    func_15076250, func_150762B0, func_1507A8A8, func_1507AA48,
    func_1507ACB0, func_1507ACE0, func_1507A620, func_1507AF3C,
    func_15076220, func_15076340, func_15077404, func_15075CCC,
    func_15075BB8, NULL, func_15075DC8, func_150762D4,
    func_1507AD30, func_1507AD60, func_1507A8EC, func_1507ADE0,
    func_15076394, func_150764C8, func_1507AE78, func_150764E4,
    func_15076500, func_150763B0, func_1507AF98, func_1507652C,
    func_1507B040, func_1507B058, func_1507659C, func_1507911C,
    func_1507B15C, func_1507B234, func_1507B280, func_1507B2CC,
    func_1507B318, func_15076600, func_1507B364, func_1507B3B0,
    func_1507B3FC, func_15076624, func_1507B178, func_15076608,
    func_1507B974, func_150766D0, func_15076760, func_15076768,
    func_1507B578, func_1507BAF8, func_150767F4, func_150768DC,
    func_15076B5C, func_15076B78, func_15075548, func_15076C7C,
    func_15076CB4, func_15076B94, func_1507AD7C, func_1507ADAC,
    func_15076CCC, func_15076D04, func_15076D3C, func_1507B7BC,
    func_15076DF4, func_1507B448, func_1507B494, func_1507B4E0,
    func_15075548, func_1507B52C, func_15075B8C, func_1507B7E8,
    func_15075548, func_1507B8F4, func_150771F0, func_150772E8,
    func_15076678, func_1507A808, func_15075650, func_15077364,
    func_150778F0, func_150779A8, func_150779D4, func_15075D64,
    func_1507BB20, func_15075AAC, func_15077190, func_15075B60,
    func_15076E10, func_15076E48, func_1507B5C4, func_1507B630,
    func_1507B6E0, func_15076E50, func_1507B734, func_15076F40,
    func_15076F78, func_15076FA8, func_15077BE4, func_150770E4,
    func_15077174, func_1507B958, func_15075D9C, func_15077294,
    func_15079570, func_1507965C, func_150796CC, func_1507735C,
    func_1507A2F8, func_1507A3B4, func_1507A528, func_1507735C,
    func_1507735C, func_1507735C, func_15077AA0, func_1507735C,
    func_15077ABC, func_15077B14, func_15077B44, func_15077C1C,
    func_15075938, func_15075884, func_15077C38, func_15075A50,
    func_15077B80, func_15077BB4, func_15077DA0, NULL,
    func_15077E9C, func_15077DBC, func_15077EEC, func_15077F08,
    func_15077F34, func_15077F64, func_15078074, func_1507813C,
    func_150781A4, func_150781F4, func_150782CC, NULL,
    func_150782E8, func_15078358, func_1507839C, func_15078520,
    func_15078544, func_1507879C, func_15078874, func_15078890,
    func_15078900, func_15078A08, func_1507900C, func_15079228,
    func_150792E0, func_150792FC, func_15079390, func_1507903C,
    func_150793D8, func_15079880, func_150798F8, func_15079928,
    func_15079988, func_15079090, func_150799B4, func_15079790,
    func_15079334, actor_script_set_representation_override, func_15079A28, func_15079A58,
    func_15079B30, func_15079F24, func_15079F50, func_15079F6C,
    func_15079FBC, func_1507A100, func_1507A164, func_1507A210,
    func_150790C4, func_15075D38, func_1507A270, func_15075D0C,
    func_1507A2A4, func_1507A3CC, func_1507A428, func_1507A47C,
    func_1507A4D4, func_1507A984, func_15077508, func_150774B4,
    func_15077318, func_1507B884,
};
/* Key 1 and 0xFA both select the script D_8009A120; a NULL value ends the table. */
GameA28B0ScriptEntry D_80086A88[] = {
    { (u8 *)D_8009A120, 1 },
    { (u8 *)D_8009A120, 0xFA },
    { NULL, 0 },
};
