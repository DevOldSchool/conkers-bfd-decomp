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

/* The default actor script, five commands of an opcode and four argument bytes, which actor_find_script_command returns and D_80086A88 names.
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
void actor_remove_attachment_set(void *arg0, s32 arg1);

void actor_script_skip_to(s32 arg0) {
    u8 count;
    u8 temp;

    if (arg0 < 0xF7) {
        gActorCurrent->scriptCommand += arg0;
        return;
    }
    for (count = 0; count < 100; count++) {
        if (gActorCurrent->scriptCommand->unk0 < 0xF7) {
            gActorCurrent->scriptCommand += 1;
        } else {
            temp = *(u8 *)gActorCurrent->scriptCommand;
            *(u8 **)&gActorCurrent->scriptCommand += 1;
            if (arg0 == temp) {
                gActorCurrent->scriptCommand -= 1;
                return;
            }
        }
    }
}

void func_15075498(void) {
    u32 value;

    value = gActorScriptArgument3;
    if ((value &= 0x7F) != 0x7F) {
        gActorCurrent->wantedAnimation = value;
    }
    gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl & ~0x143E);
    if (gActorScriptArgument0 == 0xFA) {
        gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl | 0x22);
    } else if (gActorScriptArgument0 == 0xFB) {
        gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl | 4);
    }
    if (gActorScriptArgument3 & 0x80) {
        gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl | 0x10);
    }
}

void func_15075548(void) {
    gActorCurrent->unk223 = 0;
    gActorCurrent->unk21C = (s16) (gActorScriptArgument0 * 0x64);
    if (gActorScriptArgument2 != 0xFF) {
        gActorCurrent->stickSpeed = (f32) (u32) gActorScriptArgument2;
        if (gActorCurrent->stickSpeed == 1.0f) {
            gActorCurrent->stickSpeed = 0.5f;
        }
        if ((gMultiplayer != 0) && (gActorCurrent->id == 0x28) && (gActorCurrent->extension->unk128 & 1)) {
            gActorCurrent->stickSpeed = (f32) (gActorCurrent->stickSpeed * 1.4f);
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

    limit = gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
    override = gActorCurrent->pathPointLimit;
    if (override != 0) {
        limit = override;
    }
    count = limit - gActorCurrent->firstPathPoint;
    if (gActorScriptArgument1 == 0xFF) {
        if (gActorCurrent->unk223 != 13) {
            gActorCurrent->pathPointIndex = gActorCurrent->firstPathPoint + random_u32() % count;
        }
    } else if (gActorScriptArgument1 == 0xFE) {
        if (gActorCurrent->unk223 != 13) {
            s32 current = gActorCurrent->pathPointIndex;

            previous = current - 1;
            if (current <= gActorCurrent->firstPathPoint) {
                previous = limit - 1;
            }
            selected = gActorCurrent->firstPathPoint + random_u32() % count;
            if (selected != previous) {
                gActorCurrent->pathPointIndex = selected;
            }
        }
    } else if (gActorScriptArgument1 == 0xFF) {
        gActorCurrent->pathPointIndex = limit - 1;
    } else {
        selected = gActorScriptArgument1;
        gActorCurrent->pathPointIndex = selected;
    }
    gActorCurrent->unk223 = 0;
    gActorCurrent->unk21C = gActorScriptArgument0 * 100;
    if (gActorScriptArgument2 != 0xFF) {
        gActorCurrent->stickSpeed = gActorScriptArgument2;
        if (gActorCurrent->stickSpeed == 1.0f) {
            gActorCurrent->stickSpeed = 0.5f;
        }
    }
    if (gActorCurrent->pathPointIndex < gActorCurrent->firstPathPoint) {
        gActorCurrent->pathPointIndex = gActorCurrent->firstPathPoint;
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
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex];
    x = (f32) point[1].x - gActorCurrent->x_position;
    z = (f32) point[1].z - gActorCurrent->z_position;
    distance = sqrtf(x * x + z * z);
    x = (f32) (u32) gActorScriptArgument1;
    gActorCurrent->stickSpeed = 2.0f * (distance / x);
}
void func_15075938(void) {
    s32 position;
    s32 desired;
    s32 matched;

    matched = 0;
    position = gActorCurrent->pathPointIndex - gActorCurrent->unk221;
    if (position < 0) {
        position += gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
    } else if (position >= gSpawnPathLengths[gActorCurrent->spawnIndex] - 1) {
        position -= gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
    }
    desired = gActorScriptArgument1 == 0xFF ? gSpawnPathLengths[gActorCurrent->spawnIndex] - 2 : gActorScriptArgument1;
    if (gActorScriptArgument2 == 0) {
        if (desired == position) {
            matched = 1;
        }
    } else if (gActorScriptArgument2 == 1) {
        if (desired != position) {
            matched = 1;
        }
    } else if (gActorScriptArgument2 == 2) {
        if (desired < position) {
            matched = 1;
        }
    } else if (position < desired) {
        matched = 1;
    }
    if (matched != 0) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}


void func_15075A50(void) {
    u8 pathPointIndex;

    pathPointIndex = gActorCurrent->pathPointIndex;
    if (((gActorScriptArgument2 == 0) && (gActorScriptArgument1 == pathPointIndex)) || ((gActorScriptArgument2 == 1) && (gActorScriptArgument1 != pathPointIndex))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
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
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument1];
    x = (f32) point->x - gActorCurrent->x_position;
    z = (f32) point->z - gActorCurrent->z_position;
    absolute_x = fabsf(x);
    if (fabsf(z) + absolute_x < 40.0f) {
        gActorCurrent->unk21C = 0;
        gActorCurrent->xz_velocity = 0.0f;
    }
}
void func_15075B60(void) {
    func_15075548();
    gActorCurrent->unk223 = 0xA;
}
void func_15075B8C(void) {
    func_15075650();
    gActorCurrent->unk223 = 0xA;
}
void func_15075BB8(void) {
    func_15075548();
    gActorCurrent->unk22C =
        (u16) (gActorCurrent->unk22C | 2);
}

void func_15075BE8(void) {
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->unk22C = (u16) (gActorCurrent->unk22C | 0x80);
    }
    gActorCurrent->sightScriptKey = gActorScriptArgument0;
}
void func_15075C24(void) {
    if (gActorScriptArgument3 != 1) {
        gActorCurrent->y_velocity = (f32) (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument0);
    }
    if (gActorScriptArgument3 != 2) {
        gActorCurrent->gravity = (f32) (s8) gActorScriptArgument1;
    }
}
void func_15075CA0(void) {
    func_15075548();
    gActorCurrent->unk223 = 1;
}
void func_15075CCC(void) {
    func_15075548();
    gActorCurrent->unk223 = 0x10;
    gActorCurrent->interceptSpeed = gActorScriptArgument1;
}
void func_15075D0C(void) {
    func_15075548();
    gActorCurrent->unk223 = 0xF;
}
void func_15075D38(void) {
    func_15075CA0();
    gActorCurrent->unk223 = 0xE;
}
void func_15075D64(void) {
    func_15075548();
    gActorCurrent->unk223 = 0xC;
    gActorCurrent->unk222 = 0;
}
void func_15075D9C(void) {
    func_15075548();
    gActorCurrent->unk223 = 9;
}
void func_15075DC8(void) {
    func_15075CA0();
}
s32 actor_find_script_command(s32, s32);

void func_15075DE8(void) {
    if (gActorScriptArgument1 == 0) {
        gActorScriptArgument1 = gActorCurrent->scriptKey;
    }
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->scriptKey = gActorScriptArgument3;
    }
    gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorScriptArgument1);
    gActorCurrent->scriptCommand -= 1;
}
void func_15075E6C(void) {
    func_15075548();
    gActorCurrent->unk223 = 2;
}
void func_15075E98(void) {
    gActorCurrent->wideSightScriptKey = gActorScriptArgument0;
}

void func_15075EB4(void) {
    if ((u32) (random_u32() % 100U) < (u8) gActorScriptArgument2) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}


void func_15075F00(void) {
    gActorCurrent->nearScriptKey = gActorScriptArgument0;
    gActorCurrent->nearRange = gActorScriptArgument1;
    gActorCurrent->nearAngle = gActorScriptArgument2;
}
void func_15075F40(void) {
    func_15075548();
    gActorCurrent->unk223 = 3;
}
void func_15075F6C(void) {
    if (gActorScriptArgument0 != 0) {
        if (gActorScriptArgument2 == 0) {
            gActorCurrent->y_velocity = (f32)(u32)gActorScriptArgument0;
        } else {
            gActorCurrent->y_velocity = (f32)-(s32)gActorScriptArgument0;
        }
    }
    if (gActorScriptArgument1 != 0) {
        gActorCurrent->gravity = (f32)(u32)gActorScriptArgument1;
    }
    gActorCurrent->hopVelocity = gActorScriptArgument3;
}
/* Call context: func_15075548: unique active declaration in the allowed source */
void func_15075548(void);

void func_1507602C(void) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 var_fa1;
    GameSpatialPoint *temp_v1;

    func_15075548();
    gActorCurrent->pathPointIndex = gActorScriptArgument1;
    temp_v1 = &gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument1];
    temp_fv1 = (f32) temp_v1[1].x - gActorCurrent->x_position;
    temp_fa0 = (f32) temp_v1[1].z - gActorCurrent->z_position;
    var_fa1 = 2.0f * (sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) / gActorCurrent->stickSpeed);
    if (var_fa1 < 12.0f) {
        gActorCurrent->stickSpeed *= var_fa1 * 0.083333f;
        var_fa1 = 12.0f;
    }
    gActorCurrent->unk21C = (s16) (u32) (var_fa1 * 100.0f);
    gActorCurrent->y_velocity = (f32) (gActorCurrent->gravity * var_fa1 * 0.5f);
    gActorCurrent->unk223 = 4;
}
void func_150761C8(void) {
    func_15075650();
    gActorCurrent->unk223 = 5;
}
void func_150761F4(void) {
    gActorCurrent->unk223 = 6;
    gActorCurrent->unk22C = (u16) (gActorCurrent->unk22C & 0xFFFE);
}
void func_15076220(void) {
    func_150761F4();
    gActorCurrent->unk22C = (u16) (gActorCurrent->unk22C | 1);
}
void func_15060778(s32, Actor *, u16, s32, s32, s32, s32);

void func_15076250(void) {
    s32 id;

    id = (gActorScriptArgument0 << 8) | gActorScriptArgument1;
    func_15060778(id, gActorCurrent, 0x7D00, -100, 500, 2500, gActorScriptArgument2);
}
extern void func_1000CBA8(u8);

void func_150762B0(void) {
    func_1000CBA8(gActorScriptArgument0);
}

void func_150762D4(void) {
    func_151669A0((s32)gActorCurrent->x_position,
                  (s32)(gActorCurrent->y_position + 100.0f),
                  (s32)gActorCurrent->z_position, 0.45f, 0xFF, 0);
}
void func_15076340(void) {
    if (gActorCurrent->hasHit == 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
    if (gActorScriptArgument1 != 0) {
        gActorCurrent->hasHit = 0;
    }
}
void func_15076394(void) {
    gActorCurrent->nearRange = gActorScriptArgument0;
}
void func_150763B0(void) {
    if (gActorScriptArgument0 == 0x80) {
        gActorCurrent->moveTurnStep = gActorCurrent->spawnRecord->moveTurnStep;
    } else {
        gActorCurrent->moveTurnStep = gActorScriptArgument0;
    }
    gActorCurrent->moveTurnStepLow = 0;
    if (gActorScriptArgument2 != 0) {
        gActorCurrent->moveTurnStep += random_u32() % (u8) gActorScriptArgument2;
    }
    if (gActorScriptArgument3 == 1) {
        gActorCurrent->faceTurnStep = 0;
        gActorCurrent->faceTurnStepLow = 0;
        return;
    }
    if (gActorScriptArgument3 == 2) {
        gActorCurrent->faceTurnStep = gActorScriptArgument1;
        gActorCurrent->faceTurnStepLow = 0;
        return;
    }
    if (gActorScriptArgument1 == 0) {
        gActorCurrent->faceTurnStep = gActorCurrent->moveTurnStep;
        gActorCurrent->faceTurnStepLow = 0;
    }
}
void func_150764C8(void) {
    gActorCurrent->unk238 = gActorScriptArgument0;
}
void func_150764E4(void) {
    gActorCurrent->hitRuleSet = gActorScriptArgument0;
}

void func_15076500(void) {
    gActorCurrent->sightDelay = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
}

void func_1507652C(void) {
    if (gActorScriptArgument1 != 0) {
        D_800CC3F5[gActorCurrent->owner * 0x32C] = gActorScriptArgument0;
        return;
    }
    gActorCurrent->immune = gActorScriptArgument0;
}
void func_1507659C(void) {
    gActorCurrent->y_position = (f32) (gActorCurrent->y_position + (f32) (gActorScriptArgument0 * 0x64));
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->y_position = 1800.0f;
    }
}
void func_15076600(void) {

}
void func_15076608(void) {
    gActorCurrent->sharpTurnScriptKey = gActorScriptArgument0;
}
void func_15076624(void) {
    s32 mask = (gActorScriptArgument0 << 24) | (gActorScriptArgument1 << 16) | (gActorScriptArgument2 << 8) | gActorScriptArgument3;

    gActorCurrent->noShoveFlags |= mask;
}
void func_15076678(void) {
    s32 mask = (gActorScriptArgument0 << 24) | (gActorScriptArgument1 << 16) | (gActorScriptArgument2 << 8) | gActorScriptArgument3;

    gActorCurrent->noShoveFlags &= ~mask;
}
void func_150766D0(void) {
    f32 heightAboveGround;

    heightAboveGround = gActorCurrent->heightAboveGround;
    if (((heightAboveGround > 0.0f) && (gActorScriptArgument0 == 0)) || (((f32) (gActorScriptArgument0 * 0x32) < heightAboveGround) && (gActorScriptArgument0 != 0))) {
        gActorCurrent->unk21C = 0x63;
        gActorCurrent->scriptCommand -= 1;
    }
}
void func_15076760(void) {

}

void collision_get_actor_ground(void *, Actor *);
void func_1514B364(f32 *, void *, u8, s32);
void func_15197A7C();
void func_15076768(void) {
    f32 pos[3];
    f32 sp20[9];

    switch (gActorScriptArgument0) {
    case 0:
        func_15197A7C(gActorCurrent);
        break;
    case 1: {
        Actor *a1 = gActorCurrent;
        pos[0] = a1->x_position;
        pos[1] = -390.0f;
        pos[2] = a1->z_position;
        dummy_label_222019: ;
        collision_get_actor_ground(sp20, a1);
        func_1514B364(pos, sp20, 0xFF, 0);
        break;
    }
    }
}
u16 math_heading(f32, f32, s32);

void func_150767F4(void) {
    Actor *other;
    s32 angle;

    other = &gActors[gActorCurrent->unk222];
    angle = math_heading(other->x_position - gActorCurrent->x_position,
                        gActorCurrent->z_position - other->z_position, 0);
    if (((((u16) angle >> 8) -
           (*(u16 *)((u8 *)&D_800CC34A + gActorCurrent->unk222 * 0x32C) >> 8) +
          gActorScriptArgument1) & 0xFF) < gActorScriptArgument1 * 2) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}

void func_150768DC(void) {
    f32 distance;
    f32 nearest;
    Actor *selected;
    s32 index;
    s32 current_index;
    s32 width;
    u8 direction;
    ModelDescriptor *record;

    nearest = gActorScriptArgument0 * 8;
    gActorCurrent->unkA8 = 0;
    current_index = gActorCurrent - gActors;
    for (index = 0; index < 25; index++) {
        if ((gActors[index].interaction_state != 0) && (gActors[index].health != 0) &&
            (gActors[index].noShoveFlags & 0x20) && (index != current_index) &&
            ((gActorScriptArgument1 != 0) || (gActors[index].id != gActorCurrent->id))) {
            if (fabsf(gActorCurrent->y_position - gActors[index].y_position) > 50.0f) {
                continue;
            }
            distance = actor_distance(gActorCurrent, &gActors[index]);
            if (distance < nearest) {
                record = gModelDescriptors[gActorCurrent->id];
                width = record->cone;
                direction = math_heading(gActors[index].x_position - gActorCurrent->x_position,
                    gActorCurrent->z_position - gActors[index].z_position, 0) >> 8;
                if ((((gActorCurrent->moveAngle >> 8) + gActorCurrent->lookYaw -
                    direction + width / 2) & 0xFF) < width) {
                    gActorCurrent->unkA8 = index + 0x80;
                    nearest = distance;
                }
            }
        }
    }
    if (gActorCurrent->unkA8 != 0) {
        gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorScriptArgument3);
        gActorCurrent->scriptCommand -= 1;
        if (gActorScriptArgument2 != 0) {
            s32 slot = gActorCurrent->unkA8 & 0x7F;

            selected = &gActors[slot];
            selected->scriptCommand = NULL;
            selected->scriptKey = gActorScriptArgument2;
            selected->unk222 = current_index;
        }
    }
}
void func_15076B5C(void) {
    gActorCurrent->unk222 = gActorCurrent->unkA8 & 0x7F;
}
void func_15076B78(void) {
    gActorCurrent->drawType = gActorScriptArgument0;
}

void func_15076B94(void) {
    s32 i;

    i = gActorCurrent - gActors;
    if (gActorScriptArgument1 != 0) {
        i = 25;
    }
    for (; i != 0; i--) {
        if ((gActorScriptArgument0 == gActors[i - 1].id) && (gActors[i - 1].health != 0)) {
                func_15075548();
                gActorCurrent->unk223 = 9;
                gActorCurrent->unk222 = i - 1;
                gActorCurrent->unk21C = 1000;
                return;
        }
    }
}
void actor_fade(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void func_15076C7C(void) {
    actor_fade(gActorCurrent, 1, gActorScriptArgument0, 0, 0);
}
void func_15076CB4(void) {
    gActorCurrent->moveAngle = gActorCurrent->targetAngle;
}
/* Call context: actor_remove: unique active project prototype */
void actor_remove(u8 *, s32);

void func_15076CCC(void) {
    gActorCurrent->unk21C = 0x2710;
    actor_remove((u8 *) gActorCurrent, 1);
}
void func_15076D04(void) {
    gActorCurrent->xz_velocity = (f32)(u32)gActorScriptArgument0;
}

void func_15076D3C(void) {
    f32 scale = 0.01f;
    s16 x = gActorScriptArgument0 | (gActorScriptArgument1 << 8);
    s16 y = gActorScriptArgument2 | (gActorScriptArgument3 << 8);

    gActorCurrent->xz_scale = (f32) x * scale;
    gActorCurrent->y_scale = (f32) y * scale;
    gActorCurrent->targetXzScale = gActorCurrent->xz_scale;
    gActorCurrent->targetYScale = gActorCurrent->y_scale;
    func_15062BDC(gActorCurrent, gActorCurrent->xz_scale, gActorCurrent->y_scale);
}
void func_15076DF4(void) {
    gActorCurrent->interaction_state = gActorScriptArgument0;
}
void func_15076E10(void) {
    gActorCurrent->unk1D0 = gActorScriptArgument0;
    gActorCurrent->unk22C = (u16) (gActorCurrent->unk22C | gActorScriptArgument1);
}
void func_15076E48(void) {
}
/* Call context: func_15075548: unique active project prototype */

void func_15076E50(void) {
    func_15075548();
    gActorCurrent->y_velocity = (f32) ((f32) (random_u32() % 20U) + 55.0f);
    gActorCurrent->gravity = 2.0f;
    gActorCurrent->targetAngle = (u16) (random_u32(&gActorCurrent) % 65535U);
    gActorCurrent->xz_velocity = (f32) ((random_u32(&gActorCurrent) % 20U) + 0xF);
    gActorCurrent->stickSpeed = (f32) gActorCurrent->xz_velocity;
    gActorCurrent->unk223 = 7;
}
/* Call context: actor_remove: unique active project prototype */

void func_15076F40(void) {
    gActorCurrent->unk21C = 0x3E8;
    actor_remove((u8 *) gActorCurrent, 1);
}
void func_15076F78(void) {
    s32 value;

    value = *(s8 *)&gActorScriptArgument0;
    gActorCurrent->rootOffsetY = value;
    value = *(s8 *)&gActorScriptArgument1;
    gActorCurrent->targetRootOffsetY = value;
}
void func_15076FA8(void) {
    f32 *actor;

    if (gActorScriptArgument3 == 0) {
        s16 offset;

        offset = (random_u32() % gActorScriptArgument0) - ((s32)gActorScriptArgument0 / 2);
        actor = (f32 *)gActorCurrent;
        actor[5] += (f32)offset * 3.0f;
        offset = (random_u32() % gActorScriptArgument1) - ((s32)gActorScriptArgument1 / 2);
        actor = (f32 *)gActorCurrent;
        actor[7] += (f32)offset * 3.0f;
    } else {
        f32 minimum;

        actor = (f32 *)gActorCurrent;
        minimum = (f32)(u32)gActorScriptArgument3;
        if (actor[0xF] < minimum) {
            actor[0xF] = minimum;
        }
    }
}

void func_150770E4(void) {
    if (*(f32 *)((u8 *) &D_800CC30C + (gActorCurrent->unk222 * 0x32C)) < (f32)(u32)gActorScriptArgument2) {
        actor_script_skip_to((s32) gActorScriptArgument3);
    }
}
void func_15077174(void) {
    gActorCurrent->unk10E = gActorScriptArgument0;
}
void sound_play_at_actor_overlap(u16, Actor *, s32, s32, s32);

void func_15077190(void) {
    s32 value;
    s32 shiftedByte;

    value = (gActorScriptArgument0 << 8) | gActorScriptArgument1;
    if (value != 0) {
        shiftedByte = gActorScriptArgument2 << 7;
        sound_play_at_actor_overlap(value, gActorCurrent, shiftedByte, 0x1F4, 0x9C4);
    }
}
/* Call context: func_1502EA60: unique active project prototype */
/* Call context: func_1502EA7C: unique active project prototype */
/* Call context: actor_fade: unique active project prototype */
void func_1502EA60(Actor *, s32);
void func_1502EA7C(Actor *, s32);

void func_150771F0(void) {
    u8 first;
    u8 second;
    u8 mode;

    if (gActorScriptArgument3 == 0) {
        first = gActorScriptArgument0;
        second = gActorScriptArgument1;
        if (gActorScriptArgument2 != 0) {
            mode = 1;
        } else {
            mode = 2;
        }
        actor_fade(gActorCurrent, mode, first, second, 0U);
        return;
    }
    if (gActorScriptArgument2 == 0) {
        func_1502EA60(gActorCurrent, (s32) gActorScriptArgument0);
        return;
    }
    func_1502EA7C(gActorCurrent, (s32) gActorScriptArgument0);
}
void func_15077294(void) {
    switch (gActorScriptArgument1) {                           /* irregular */
    case 0:
        gActorCurrent->health = gActorScriptArgument0;
        return;
    case 1:
        gActorCurrent->health -= 1;
        return;
    }
}
void func_150772E8(void) {
    func_1503DE70(gActorCurrent, (s32) gActorScriptArgument0, -1);
}
void func_15077318(void) {
    if (gActorScriptArgument0 != 0) {
        gActorCurrent->unk101 |= 1;
        return;
    }
    gActorCurrent->unk101 &= 0xFFFE;
}
void func_1507735C(void) {
}
void func_15077364(void) {
    if (gActorScriptArgument3 != 0) {
        gActorScriptArgument0 += random_u32() % (u8) gActorScriptArgument3;
    }
    gActorCurrent->animationRateControl = gActorScriptArgument0;
    gActorCurrent->animationRateControlLow = 0;
    gActorCurrent->acceleration = gActorScriptArgument1;
    gActorCurrent->deceleration = gActorScriptArgument2;
}

void func_15077404(void) {
    if (gActorScriptArgument3 != 0) {
        s16 var_v0;
        s16 delta;

        var_v0 = ((gActorCurrent->animationRateControl & 0x1F) << 8) + gActorCurrent->animationRateControlLow;
        delta = (gActorScriptArgument1 << 8) + gActorScriptArgument2;
        var_v0 += delta * gFrameTicks;
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        gActorCurrent->animationRateControl = (var_v0 >> 8) | 0x80;
        gActorCurrent->animationRateControlLow = (u8) var_v0;
    } else {
        gActorCurrent->animationRateControl = gActorScriptArgument0;
    }
}
void func_150774B4(void) {
    u8 goalPathNode;

    goalPathNode = gActorCurrent->goalPathNode;
    if ((gActorCurrent->pathNode == goalPathNode) || (goalPathNode == 0xFF)) {
        gActorCurrent->taskAttributes |= 0x800;
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 random_fraction(void);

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
    if (gActorScriptArgument0 != 1) {
        if (gActorCurrent->pathNode == gActorCurrent->goalPathNode) {
            gActorCurrent->goalPathDistance = 0;
            gActorCurrent->taskAttributes |= 0x800;
            return;
        }
        if (gActorCurrent->goalPathNode == 0xFF) {
            gActorCurrent->goalPathDistance = 0;
        }
    }
    gActorCurrent->taskAttributes &= ~0x800;
    if (gSpawnPathLengths[gActorCurrent->spawnIndex] - 1 > 0) {
        second_flag = 0;
        first_flag = 0;
        if (gActorCurrent->goalPathNode != 0xFF) {
            first_flag = 1;
        }
        if (gActorCurrent->unk212[0] != 0xFF) {
            second_flag = 1;
        }
        if (gActorCurrent->pathNode == 0xFF) {
            if (gActorScriptArgument0 == 1) {
                second_flag = 0;
                first_flag = 0;
                target = gActorCurrent->previousPathNode;
            }
            if (target == 0xFF) {
                target = func_15086098(gActorCurrent->x_position, gActorCurrent->y_position, gActorCurrent->z_position,
                    first_flag, second_flag, &gActorCurrent->goalPathNode, &gActorCurrent->unk212[0]);
            }
        } else if (gActorCurrent->pathNode != 0xFF) {
            if (gActorScriptArgument0 == 1) {
                choice = 0xFF;
                node = &gPathNodes[gActorCurrent->pathNode];
                // RULE-EXCEPTION: compiler-deleted body (maintainer ruling 2026-12-22, MATCH-PENDING): this direction from the
                // previous node is never read. The ROM keeps the outer test (0x15077674 lbu, 0x15077684 beq to the next
                // instruction) and skips seven temporaries ($t9 at 0x15077664, then $t7 at 0x150776A8), which fits one index
                // shift and two lh, lh, subu deltas. It shows nothing of the sqrtf, the divisions or the zero-length guard, so
                // their wording is a guess: `if (distance == 0.0f) distance = 1.0f;` and a `> 0.0f` test give the same bytes.
                // Without the body the empty test scores 5773; without the guard it scores 5388. The rules checker flags
                // this form only through this note.
                if (gActorCurrent->previousPathNode != 0xFF) {
                    previous = &gPathNodes[gActorCurrent->previousPathNode];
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
                    if (node->links[index] != 0xFF && gActorCurrent->previousPathNode != node->links[index]) {
                        random = random_fraction();
                        if (random < best) {
                            best = random;
                            choice = node->links[index];
                        }
                    }
                }
                target = choice;
                if (choice == 0xFF) {
                    gActorCurrent->taskAttributes |= 0x800;
                    target = gActorCurrent->previousPathNode;
                }
            } else {
                target = func_15086364(gActorCurrent->pathNode, first_flag, second_flag, &gActorCurrent->goalPathNode,
                    &gActorCurrent->unk212[0]);
            }
        }
        if (target != 0xFF) {
            gActorCurrent->pathPointIndex = 0;
            if (path_node_get_position(target, &x, &y, &z) != 0) {
                gActorCurrent->goalPathDistance = D_800D2354;
                gActorCurrent->previousPathNode = gActorCurrent->pathNode;
                gActorCurrent->pathNode = target;
                // RULE-EXCEPTION: bare block scope (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM keeps the node
                // index shift after the pathNode store (0x15077798 sll) and leaves the bc1f delay slot empty (0x15077800
                // nop); without the block, function-scope locals score 700.
                {
                    f32 width = gPathNodes[target].radius * 2.0f;
                    f32 dx = x - gActorCurrent->x_position;
                    f32 dz = z - gActorCurrent->z_position;
                    f32 length = sqrtf(dx * dx + dz * dz);

                    if (length > 1.0f) {
                        length = random_fraction() * width / length;
                        x -= dz * length;
                        z += dx * length;
                    }
                }
                gSpawnPaths[gActorCurrent->spawnIndex][1].x = x;
                gSpawnPaths[gActorCurrent->spawnIndex][1].y = y;
                gSpawnPaths[gActorCurrent->spawnIndex][1].z = z;
            }
        }
    }
}
void func_150778F0(void) {
    u8 limit;
    u8 override;
    u8 minimum;

    limit = gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
    override = gActorCurrent->pathPointLimit;
    if (override != 0) {
        limit = override;
    }
    gActorCurrent->pathPointIndex += gActorCurrent->unk221;
    gActorCurrent->pathPointIndex += limit;
    gActorCurrent->pathPointIndex %= limit;
    minimum = gActorCurrent->firstPathPoint;
    if (gActorCurrent->pathPointIndex < minimum) {
        gActorCurrent->pathPointIndex = minimum;
    }
}
void func_150779A8(void) {
    func_15075650();
    gActorCurrent->unk223 = 0xB;
}

void func_150779D4(void) {
    Actor *temp_a1;
    u8 var_v0;
    f32 distance;
    f32 threshold;

    var_v0 = 0;
    if (gActorScriptArgument2 != 0) {
        var_v0 = gActorCurrent->unk222;
    }
    if ((var_v0 != *(u8 *) &gDebugActorIndex) && ((temp_a1 = &gActors[var_v0], (temp_a1->interaction_state != 1)) || (temp_a1->parentIndexPlusOne == 0)) && ((distance = actor_distance_xz(gActorCurrent, temp_a1)) < (threshold = (f32) (gActorScriptArgument3 * 8)))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void func_15077AA0(void) {
    gActorCurrent->hitRuleSet = gActorScriptArgument0;
}
void func_15077ABC(void) {
    gActorCurrent->orbitRadius = (u8) gActorScriptArgument0;
    gActorCurrent->orbitStep = gActorScriptArgument1;
    gActorCurrent->unk86 = (u8) (random_u32() % 255U);
}
void func_15077B14(void) {
    gActorCurrent->landedOnScriptKey = gActorScriptArgument0;
    gActorCurrent->unk24D = gActorScriptArgument1;
}
void actor_play_sound();

void func_15077B44(void) {
    actor_play_sound((gActorScriptArgument0 << 8) + gActorScriptArgument1, gActorCurrent);
}
void func_15077B80(void) {
    s32 mask;

    mask = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    gActorCurrent->taskAttributes |= mask;
}
Actor *func_1505F0AC(s32);

void func_15077BB4(void) {
    Actor *temp_v0;

    temp_v0 = func_1505F0AC(gActorScriptArgument1);
    temp_v0->scriptCommand = 0;
    temp_v0->scriptKey = (u8) gActorScriptArgument0;
}
void func_15077BE4(void) {
    s32 mask;

    mask = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    mask = ~mask;
    gActorCurrent->taskAttributes &= mask;
}
void func_15077C1C(void) {
    gActorCurrent->sightRange = gActorScriptArgument0;
}

void func_15077C38(void) {
    f32 distance;
    f32 best;
    Actor *entry;
    s32 i;

    best = 9999999.0f;
    gActorCurrent->unk222 = 0;
    for (i = 0, entry = gActors; i != 25; i++, entry++) {
        if (entry->interaction_state != 0 && entry->health != 0 &&
            (entry->immune == 0 || entry->immune == 0xFF) &&
            (entry->parentIndexPlusOne == 0 || gActorScriptArgument2 != 0) &&
            (entry->id == gActorScriptArgument0 ||
             (entry->interaction_state == gActorScriptArgument1 && entry->stunned == 0))) {
            if (gActorScriptArgument3 == 0) {
                gActorCurrent->unk222 = i;
                return;
            }
            distance = actor_distance(gActorCurrent, entry);
            if (distance < best) {
                best = distance;
                gActorCurrent->unk222 = i;
            }
        }
    }
}
void func_15077DA0(void) {
    gActorCurrent->pathPointIndex = gActorScriptArgument0;
}
void func_15077DBC(void) {
    if (gActorScriptArgument0 != 0xFA) {
        gActorCurrent->pathPointIndex = gActorScriptArgument0;
    }
    gActorCurrent->x_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].x;
    gActorCurrent->y_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].y;
    gActorCurrent->z_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].z;
}
/* Call context: func_10012718: unique active project prototype */
void func_10012718(u16, u8 *, s32, s16, s32);

void func_15077E9C(void) {
    s32 id = (gActorScriptArgument0 << 8) + gActorScriptArgument1;

    func_10012718(id, (u8 *) gActorCurrent, 0x5DC0, 0x1F4, 0x9C4);
}
void func_15077EEC(void) {
    gActorCurrent->hitPlayerScriptKey = gActorScriptArgument0;
}
void func_15077F08(void) {
    gActorCurrent->maxTurnStepChange = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
}
void func_15077F34(void) {
    gActorCurrent->turnAnimationSet = gActorScriptArgument0;
    gActorCurrent->turnAnimationRate = gActorScriptArgument1;
}
void func_15056A00(Actor *, u8, u8);

void func_15077F64(void) {
    s32 pad[2];
    u8 angle;
    u8 mode;
    GameSpatialPoint *point;
    f32 x;
    f32 z;

    mode = gActorScriptArgument0 - 1;
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex];
    x = (f32)point[1].x - gActorCurrent->x_position;
    z = gActorCurrent->z_position - (f32)point[1].z;
    gActorCurrent->targetAngle = math_heading(x, z, 0);
    angle = (gActorCurrent->targetAngle - gActorCurrent->moveAngle) >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if (D_80099A3C[mode][0] < angle) {
        gActorCurrent->turnAnimationRate = gActorScriptArgument1;
        func_15056A00(gActorCurrent, angle, mode);
    }
}

void func_15078074(void) {
    f32 temp_fs0;
    s32 var_s0;
    Actor *var_s1;

    temp_fs0 = (f32) (gActorScriptArgument3 * 8);
    for (var_s0 = 0, var_s1 = gActors; var_s0 < 0x19; var_s0++, var_s1 = (var_s1 + 1)) {
        if ((var_s1->interaction_state != 0) && (var_s0 != gDebugActorIndex) && (actor_distance_xz(gActorCurrent, var_s1) < temp_fs0)) {
            actor_script_skip_to((s32) gActorScriptArgument0);
            return;
        }
    }
}
void func_1507813C(void) {
    s32 index = gActorCurrent->unk222;

    if (gActors[index].interaction_state == 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void func_150781A4(void) {
    gActorCurrent->soughtRange = gActorScriptArgument1;
    gActorCurrent->soughtId = gActorScriptArgument2;
    gActorCurrent->foundScriptKey = gActorScriptArgument0;
    gActorCurrent->foundActorScriptKey = gActorScriptArgument3;
}
void func_150781F4(void) {
    f32 x;
    f32 z;
    f32 distance;
    GameSpatialPoint *point;
    s32 index;

    index = gActorScriptArgument1 + 1;
    point = &gSpawnPaths[gActorCurrent->spawnIndex][index];
    x = (f32)point->x - gActorCurrent->x_position;
    z = (f32)point->z - gActorCurrent->z_position;
    distance = sqrtf(x * x + z * z);
    x = (f32)(gActorScriptArgument3 * 8);
    if (((gActorScriptArgument2 == 0) && (distance < x)) ||
        ((gActorScriptArgument2 != 0) && (x < distance))) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}
void func_150782CC(void) {
    gActorCurrent->arrivalDistance = gActorScriptArgument0;
}
void func_150782E8(void) {
    if (((gActorScriptArgument2 == 0) && (gActorCurrent->unique_id == gActorScriptArgument1)) || ((gActorScriptArgument2 == 1) && (gActorCurrent->unique_id != gActorScriptArgument1))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void func_15078358(void) {
    s32 temp_v0;

    temp_v0 = func_15083FB0(gActorScriptArgument0);
    gActorCurrent->unk222 = temp_v0;
    if (temp_v0 == -1) {
        gActorCurrent->unk222 = 0;
    }
}

void func_1507839C(void) {
    f32 var_fv0;
    f32 var_fv1;

    if (gActorScriptArgument2 == 0) {
        var_fv0 = actor_distance_xz(gActorCurrent, &gActors[gActorCurrent->unk222]);
    } else if (gActorScriptArgument2 == 1) {
        var_fv0 = actor_distance(gActorCurrent, &gActors[gActorCurrent->unk222]);
    } else {
        var_fv0 = fabsf(gActorCurrent->y_position - *(f32 *)((u8 *)&D_800CC2E8 + gActorCurrent->unk222 * 0x32C));
    }
    var_fv1 = (f32) (gActorScriptArgument3 * 8);
    if (gActorScriptArgument3 == 0xFF) {
        var_fv1 = (f32) (gActorCurrent->sightRange * 8);
    }
    if (((gActorScriptArgument1 == 0) && (var_fv0 < var_fv1)) || ((gActorScriptArgument1 == 1) && (var_fv1 < var_fv0))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void func_15078520(void) {
    actor_script_skip_to((s32) gActorScriptArgument0);
}
f32 sinf(f32);
f32 math_atan2(f32, f32);
f32 cosf(f32);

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

    command = gActorScriptArgument0;
    mode = command >> 6;
    gActorScriptArgument0 = command & 0x3F;
    y = gActors[gActorCurrent->unk222].y_position;
    x = gActors[gActorCurrent->unk222].x_position;
    z = gActors[gActorCurrent->unk222].z_position;
    offset_x = (((s8)gActorScriptArgument1 * 16) | (gActorScriptArgument3 >> 4)) * 8;
    offset_z = (((s8)gActorScriptArgument2 * 16) | (gActorScriptArgument3 & 15)) * 8;
    if (mode == 0) {
        angle = (u8)(gActors[gActorCurrent->unk222].facingAngle >> 8) - 0x40;
        cosine = math_sin_byte(angle);
        sine = math_cos_byte(angle);
    } else if (mode == 1) {
        cosine = 0.0f;
        sine = 1.0f;
    } else {
        radians = math_atan2(gActorCurrent->x_position - x, gActorCurrent->z_position - z);
        cosine = sinf(radians);
        sine = cosf(radians);
    }
    x += offset_x * sine + offset_z * cosine;
    z += offset_z * sine - offset_x * cosine;
    gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].x = (s32)x;
    gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].y = (s32)y;
    gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].z = (s32)z;
}

void func_1507879C(void) {
    f32 animationTime;
    struct197 *state;

    state = *(struct197 **)((u8 *)&D_800CC5A0 + gActorCurrent->unk222 * 0x32C);
    animationTime = state->animationTime;
    if (((gActorScriptArgument2 == 0) && (animationTime < (f32)(u32)gActorScriptArgument1)) ||
        ((gActorScriptArgument2 == 1) && ((f32)(u32)gActorScriptArgument1 < animationTime))) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}
void func_15078874(void) {
    gActorCurrent->unk251 = gActorScriptArgument0;
}
void func_15078890(void) {
    u32 mode = gActorScriptArgument2;

    if (((mode == 0) && (gActorCurrent->unk251 == gActorScriptArgument1)) || ((mode == 1) && (gActorCurrent->unk251 != gActorScriptArgument1))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void func_15078900(void) {
    if (gActorScriptArgument3 != 0) {
        if (gActorCurrent->unk222 == 0) {
            actor_script_skip_to((s32) gActorScriptArgument0);
        }
    } else if (((gActorScriptArgument2 == 0) && (gActorScriptArgument1 == *(&D_800CC521 + (gActorCurrent->unk222 * 0x32C)))) || ((gActorScriptArgument2 == 1) && (gActorScriptArgument1 != *(&D_800CC521 + (gActorCurrent->unk222 * 0x32C))))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void func_15078A08(void) {
    struct197 *temp_a0;
    struct197 *animation;

    animation = gActorCurrent->animation;
    temp_a0 = *(struct197 **)((u8 *)&D_800CC5A0 + (gActorCurrent->unk222 * 0x32C));
    animation->animationTime = temp_a0->animationTime;
    animation->previousAnimationTime = temp_a0->previousAnimationTime;
}

s32 func_15078A60(s32 arg0) {
    s32 value;

    // RULE-EXCEPTION: uninitialised read, an out-of-range gActorScriptArgument2 skips the switch (0x15078A74 beqz $at,.L15078F58) and the comparison still loads value's home (0x15078F60 lw $a2,0x24($sp)), which only the cases store; value = 0 scores 7381 and a default case 7750
    switch (gActorScriptArgument2) {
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
        Actor *other;
        s32 difference;

        other = &gActors[arg0];
        // RULE-EXCEPTION: in-place update, heading -= 0x40 as its own statement; (facingAngle >> 8) - 0x40 in one expression scores 2420 against the 170 relocation-only baseline (0x15078AC4 mfc1 $a2 becomes $a1)
        heading = other->facingAngle >> 8;
        heading -= 0x40;
        dx = other->x_position - gActorCurrent->x_position;
        dz = other->z_position - gActorCurrent->z_position;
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
        value = gActors[gActorCurrent->unk222].id;
        break;
    case 16:
        value = gActors[arg0].health;
        break;
    case 17:
        value = gActors[gActorCurrent->unk222].scriptKey;
        break;
    case 18:
        value = gActors[arg0].disable_run;
        break;
    }
    if (((gActorScriptArgument1 == 0) && (value == gActorScriptArgument3)) ||
        ((gActorScriptArgument1 == 1) && (value != gActorScriptArgument3)) ||
        ((gActorScriptArgument1 == 2) && (value < gActorScriptArgument3)) ||
        ((gActorScriptArgument1 == 3) && (gActorScriptArgument3 < value)) ||
        ((gActorScriptArgument1 == 4) && (gActorScriptArgument3 >= value)) ||
        ((gActorScriptArgument1 == 5) && (value >= gActorScriptArgument3))) {
        return 1;
    }
    return 0;
}
s32 func_15078A60(s32);

void func_1507900C(void) {
    if (func_15078A60(0U) != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
s32 func_15078A60(s32);                              /* extern */
s32 actor_find_script_command(s32, s32);                         /* extern */

void func_1507903C(void) {
    if (func_15078A60(0U) != 0) {
        gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorScriptArgument0);
        gActorCurrent->scriptCommand -= 1;
    }
}

void func_15079090(void) {
    if (func_15078A60(gDebugActorIndex) != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
s32 actor_find_script_command(s32, s32);

void func_150790C4(void) {
    if (func_15078A60(gDebugActorIndex) != 0) {
        gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorScriptArgument0);
        gActorCurrent->scriptCommand -= 1;
    }
}
void func_1507911C(void) {
    s16 threshold;
    s16 coordinate;
    u8 index;

    threshold = (gActorScriptArgument1 << 8) | gActorScriptArgument2;
    index = gActorScriptArgument3 & 1;
    if (index) {
        index = gDebugActorIndex;
    }
    coordinate = (s32)gActors[index].y_position;
    if (gActorScriptArgument3 & 2) {
        coordinate = (s32)gActors[index].x_position;
    }
    if (coordinate < threshold) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}
/* Semantic role: actor_script_set_representation_override.
 * Script operand gActorScriptArgument0 is stored at actor +1C9, or 0xFF if it exceeds
 * total count +2C9. Zero is stored unchanged; this handler does not apply it.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_script_set_representation_override(void) {
    if ((s32) gActorCurrent->representationCount < (s32) gActorScriptArgument0) {
        gActorCurrent->representationOverride = 0xFF;
        return;
    }
    gActorCurrent->representationOverride = gActorScriptArgument0;
}
/* Call context: math_heading: unique active project prototype */
/* Call context: actor_take_hit: unique active project prototype */
u16 math_heading(f32, f32, s32);
s32 actor_take_hit();

void func_15079228(void) {
    f32 f0;
    f32 f2;
    s32 temp_v1;
    s32 a2;

    f0 = gZones[gActorCurrent->unk251].x;
    f2 = gZones[gActorCurrent->unk251].z;
    temp_v1 = math_heading(gActorCurrent->x_position - f0, f2 - gActorCurrent->z_position, 0);
    a2 = temp_v1 & 0xFFFF;
    if (temp_v1 == 0) {
        a2 = 1;
    }
    actor_take_hit(gActorCurrent, gActorScriptArgument0, a2, -1);
    gActorCurrent->scriptCommand -= 1;
    gActorCurrent->unk21C = 1;
}
void func_150792E0(void) {
    gActorCurrent->scriptKey = gActorScriptArgument0;
}
void func_150792FC(void) {
    gActorCurrent->unk2F8 = (u16) (gActorCurrent->unk2F8 & 0xFFF8);
    gActorCurrent->unk2F8 = (u16) (gActorCurrent->unk2F8 | gActorScriptArgument0);
}
void func_15079334(void) {
    Actor *temp_v1;
    u32 temp_v0;

    temp_v0 = gActorCurrent->unkA8;
    if (temp_v0 != 0) {
        temp_v1 = &gActors[temp_v0 & 0x7F];
        temp_v1->scriptCommand = 0;
        temp_v1->scriptKey = (u8) gActorScriptArgument0;
    }
}
/* Raw callee sign-extends arg1 to 16 bits and returns its result in v0. */
extern s32 func_1514D3B0(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void func_15079390(void) {
    s32 temp_v0;
    s32 second;
    s32 third;

    temp_v0 = gActorScriptArgument0;
    second = gActorScriptArgument1;
    third = gActorScriptArgument2;
    func_1514D3B0(gActorCurrent, temp_v0, second, third);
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
    random = random_u32();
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
    gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].x = x;
    gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].z = z;
}

void func_15079570(void) {
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = actor_distance_xz(gActorCurrent, &gActors[gActorCurrent->unk222]);
    gActorCurrent->stickSpeed = (f32) gActorCurrent->xz_velocity;
    temp_fv1 = 2.0f * (temp_fv0 / gActorCurrent->stickSpeed);
    gActorCurrent->y_velocity = (f32) (gActorCurrent->gravity * temp_fv1 * 0.5f);
    gActorCurrent->y_velocity += 2.0f * ((*(f32 *) ((u8 *) &D_800CC2E8 + gActorCurrent->unk222 * 0x32C) - gActorCurrent->y_position) / temp_fv1);
}
void func_1507965C(void) {
    s32 index;
    Actor *state;

    index = func_15083FB0(gActorScriptArgument0);
    if (index != -1) {
        state = &gActors[index];
        state->scriptKey = gActorScriptArgument1;
        state->scriptCommand = 0;
        state->unk23A = 0;
    }
}

void func_150796CC(void) {
    s32 index;

    index = func_15083FB0(gActorScriptArgument0);
    if (gActorScriptArgument2 != 0) {
        if (index != -1) {
            D_800CC3F5[index * 0x32C] = gActorScriptArgument1;
        }
    } else if (index != -1 && (&D_800CC3D4)[index * 0x32C] != 0) {
        actor_script_skip_to(gActorScriptArgument1);
    }
}
void func_15079790(void) {
    s16 x;
    s16 z;

    if (gActorScriptArgument2 != 0) {
        gActorCurrent->id = 0xFF;
        return;
    }
    gActorCurrent->id = 0x3A;
    x = (random_u32() % 500U) - 250;
    z = (random_u32() % 500U) - 250;
    gActorCurrent->x_position = (f32) (gSpawnPaths[gActorCurrent->spawnIndex]->x + x);
    gActorCurrent->z_position = (f32) (gSpawnPaths[gActorCurrent->spawnIndex]->z + z);
}
/* Call context: func_15075548: unique active project prototype */

void func_15079880(void) {
    s32 var_v0;

    var_v0 = (s32) (*(f32 *)&D_800CC30C + (f32) (s8) gActorScriptArgument2);
    if (var_v0 < (s32) gActorScriptArgument1) {
        var_v0 = (s32) gActorScriptArgument1;
    } else if (var_v0 >= 0xFB) {
        var_v0 = 0xFA;
    }
    gActorScriptArgument2 = (u8) var_v0;
    func_15075548();
}
void func_150781F4(void);

void func_150798F8(void) {
    gActorScriptArgument1 = gActorCurrent->pathPointIndex;
    func_150781F4();
}
void func_1507E7E4(Actor *, u8, u8, s32, s32);

void func_15079928(void) {
    s32 value;

    value = (gActorScriptArgument1 << 16) + gActorScriptArgument2;
    if ((value &= 0xFFFF) == 0) {
        value = 0xFFFF;
    }
    func_1507E7E4(gActorCurrent, gActorScriptArgument0, gActorScriptArgument3, value, 0);
}
/* Call context: func_1507EB4C: unique active project prototype */
void func_1507EB4C(Actor *, s32);

void func_15079988(void) {
    func_1507EB4C(gActorCurrent, (s32) gActorScriptArgument0);
}
void func_150799B4(void) {
    s32 var_a0;

    var_a0 = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    if (gActorScriptArgument2 != 0) {
        var_a0 += random_u32(var_a0) % (u8) gActorScriptArgument2;
    }
    actor_play_sound(var_a0, gActorCurrent);
}
void func_15079A28(void) {
    gActorCurrent->fallAction = gActorScriptArgument0;
    gActorCurrent->fallActionHeight = gActorScriptArgument1;
}

void func_15079A58(void) {
    D_800D2110[gActorCurrent->spawnIndex] = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
}

/* Call context: math_heading: unique active declaration in the allowed source */
u16 math_heading(f32, f32, s32);

s32 func_15079A98(s32 arg0) {
    GameSpatialPoint *temp_v0;
    Actor *temp_v1;

    temp_v0 = gSpawnPaths[gActorCurrent->spawnIndex];
    temp_v1 = &gActors[arg0];
    return math_heading((f32)temp_v0->x - temp_v1->x_position,
                  temp_v1->z_position - (f32)temp_v0->z,
                  0);
}

void func_15079B30(void) {
    s32 index;
    s32 *counter;

    switch (gActorScriptArgument1) {
    case 0:
    case 1:
        index = gDebugActorIndex;
        break;
    default:
        index = func_15083FB0(gActorScriptArgument1 - 2);
        if (index == -1) {
            return;
        }
        break;
    }
    switch (gActorScriptArgument2) {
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
        Actor *saved_state;
        s32 saved_index;

        saved_state = gActorCurrent;
        saved_index = gDebugActorIndex;
        gActorCurrent = &gActors[index];
        gDebugActorIndex = index;
        if (gActorCurrent->scriptKey != gActorScriptArgument0) {
            gActorCurrent->scriptKey = gActorScriptArgument0;
            gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorCurrent->scriptKey);
            gActorCurrent->unk21C = 0;
        }
        gDebugActorIndex = saved_index;
        gActorCurrent = saved_state;
        return;
    }
    case 6:
        gActors[index].modelOffsetY = (u32)gActorScriptArgument0;
        return;
    case 7:
        gActors[index].pitch = 0.0f;
        return;
    case 8: {
        u16 angle;

        angle = func_15079A98(gActorCurrent->unk222);
        if ((func_15079A98(gDebugActorIndex) - angle) & 0x8000) {
            gActorCurrent->unk221 = gActorScriptArgument0;
        }
        return;
    }
    case 9: {
        u16 value;

        value = (gActorScriptArgument3 << 8) | gActorScriptArgument0;
        gActorCurrent->wantedAnimation = value;
        return;
    }
    case 10:
        gActorCurrent->nearRange = gActorCurrent->sightRange + (s8)gActorScriptArgument0;
        return;
    case 11:
        gActorCurrent->nearBlockedHeight = gActorScriptArgument0;
        return;
    }
    switch (gActorScriptArgument3) {
    case 0:
        *counter = gActorScriptArgument0;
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
        *counter -= gActorTimeStepPercent;
        break;
    case 6:
        *counter += gActorTimeStepPercent;
        break;
    }
}

void func_15079F24(void) {
    gActorCurrent->timeScale = D_800D1898[gActorScriptArgument0];
}
void func_15079F50(void) {
    gActorCurrent->hitActionOverride = gActorScriptArgument0;
}
void func_15079F6C(void) {
    unsigned tmp0 = gActorScriptArgument0;
    unsigned tmp1 = gActorScriptArgument1 & 0xFFu;

    gActorCurrent->unk224 = (tmp0 << 8) | tmp1;
    gActorCurrent->unk22B = gActorScriptArgument2;
    gActorCurrent->unk226 = gActorScriptArgument3;
}

void func_15079FBC(void) {
    s16 speed;

    if ((gActors[0].parentIndexPlusOne == 0) ||
        (gActors[0].stickSpeed < 5.0f)) {
        gActorCurrent->scriptKey = gActorScriptArgument1;
        gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorCurrent->scriptKey);
        gActorCurrent->scriptCommand -= 1;
        return;
    }
    gActorCurrent->targetAngle = gActors[0].extension->wantedHeading;
    if (gActors[0].extension->chased != 0) {
        speed = (s32)gActors[0].stickSpeed;
    } else {
        speed = (s32)(gActors[0].stickSpeed * 0.7f);
    }
    if (speed < 17) {
        gActorScriptArgument3++;
        gActorScriptArgument0 = 8;
    }
    gActorScriptArgument2 = speed;
    func_15075F40();
    gActorCurrent->movementControl |= 0x40;
}
void func_1507A100(void) {
    s32 value;

    value = ((s8)gActorScriptArgument2 << 8) | gActorScriptArgument3;
    (&gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].x)[gActorScriptArgument1] =
        value;
}

void func_1507A164(void) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = (s32) (*(f32 *) &D_800CC30C + (f32) (s8) gActorScriptArgument2);
    var_v1 = gActorScriptArgument1;
    if (var_v0 < var_v1) {
        var_v0 = var_v1;
    } else {
        var_v1 = gActorScriptArgument0;
        if (var_v1 < var_v0) {
            var_v0 = var_v1;
        }
    }
    gActorCurrent->stickSpeed = (f32) var_v0;
    if (gActorCurrent->stickSpeed == 1.0f) {
        gActorCurrent->stickSpeed = 0.5f;
    }
}
void func_1507A210(void) {
    gActorCurrent->unk223 = 0;
    gActorCurrent->unk21C = (s16) (gActorScriptArgument0 * 0x64);
    gActorCurrent->unk22C = (u16) (gActorCurrent->unk22C & 0xFD);
    func_15075498();
}
void func_1507A270(void) {
    func_1503DE70(gActorCurrent, (s32) gActorScriptArgument0, (s32) (s8) gActorScriptArgument1);
}
/* Call context: func_15075CA0: unique active project prototype */

void func_1507A2A4(void) {
    gActorScriptArgument3 = (random_u32() % (u8) gActorScriptArgument1) + gActorScriptArgument3;
    func_15075CA0();
}
void func_1507A2F8(void) {
    s32 index;
    u32 count;
    u8 candidates[25];
    u8 *state;

    count = 0;
    for (index = 0, state = (u8 *) gActors; index < 25; index++) {
        if (*(s32 *) state != 0 && gActorScriptArgument0 == state[4]) {
            candidates[count++] = index;
        }
        state += 0x32C;
    }
    if (count != 0) {
        index = random_u32() % count;
        gActorCurrent->unkA8 = gActorCurrent->unk222;
        gActorCurrent->unk222 = candidates[index];
    }
}
void func_1507A3B4(void) {
    gActorCurrent->unk222 = gActorCurrent->unkA8;
}
void func_1507A3CC(void) {
    gActorCurrent->sightHeight = gActorScriptArgument0;
}

s32 actor_script_read_word(void) {
    return (((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF));
}
void func_1507A428(void) {
    s32 tmp = ((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF);
    gActorCurrent->hiddenParts = ~(tmp | 1);
}
void func_1507A47C(void)
{
  Actor *new_var;
  s32 tmp = ((((gActorScriptArgument0 << 16) << 8) | (((((((((((gActorScriptArgument1 & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) << 0x10)) | ((gActorScriptArgument2 << 3) << 5)) | (gActorScriptArgument3 & 0xFFu);
  new_var = (0, gActorCurrent);
  new_var->hiddenParts &= ~tmp;
}
void func_1507A4D4(void) {
    s32 tmp = ((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF);
    gActorCurrent->hiddenParts |= tmp;
}
void func_1507A528(void) {
    s32 var_a1;
    s8 temp_v1;
    s32 var_a0;

    if (gActorScriptArgument0 == 0) {
        gActorCurrent->unk221 = gActorScriptArgument1;
        return;
    }
    if (gActorScriptArgument0 == 1) {
        gActorCurrent->unk221 = (u8) -gActorCurrent->unk221;
        return;
    }
    if (gActorScriptArgument0 == 2) {
        var_a0 = gActorScriptArgument2 ? gActorScriptArgument2 : gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
        gActorCurrent->unk221 = -gActorCurrent->unk221;
        temp_v1 = gActorCurrent->unk221;
        var_a1 = gActorCurrent->pathPointIndex + temp_v1;
        if (temp_v1 > 0) {
            var_a1 += gActorScriptArgument3;
        } else {
            var_a1 -= gActorScriptArgument3;
        }
        if (var_a1 >= (s32) var_a0) {
            var_a1 -= var_a0;
        } else if (var_a1 < 0) {
            var_a1 += var_a0;
        }
        gActorCurrent->pathPointIndex = (u8) var_a1;
    }
}
/* Call context: math_heading: unique active declaration in the allowed source */

void func_1507A620(void) {
    Actor *other;
    Actor *state;
    u16 angle;

    state = gActorCurrent;
    angle = state->unk222;
    if (gActorScriptArgument1 != 0) {
        angle = state->targetAngle >> 8;
    } else {
        other = &gActors[angle];
        angle = (gActorCurrent->facingAngle - math_heading(other->x_position - state->x_position,
                           state->z_position - other->z_position, 0)) >> 8;
    }
    if (((angle - gActorScriptArgument2) & 0xFF) < ((gActorScriptArgument3 - gActorScriptArgument2) & 0xFF)) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}

u16 func_1507A6FC(s32 arg0) {
    return gControllerPads[arg0].button;
}
void func_1507A71C(void) {
    s32 flags;
    u16 mask;

    flags = func_1507A6FC(gActorScriptArgument0);
    mask = (gActorScriptArgument1 << 8) | gActorScriptArgument2;
    if (((flags & 0xFFFF) & mask) == mask) {
        actor_script_skip_to(gActorScriptArgument3);
    }
}

void func_1507A774(void) {
    u16 value;

    value = (gActorScriptArgument1 << 8) | gActorScriptArgument2;
    if (value == gLevel) {
        actor_script_skip_to((s32)gActorScriptArgument0);
    }
}
void func_1507A7C0(void) {
    gActorCurrent->disable_run = gActorScriptArgument0;
}
void func_1507A7DC(void) {
    actor_remove_attachment_set(gActorCurrent, gActorScriptArgument0);
}
void func_1507A808(void) {
    gActorCurrent->unk22C = (u16) ((gActorCurrent->unk22C & gActorScriptArgument0) | gActorScriptArgument1);
}
void func_1507A838(void) {
    if (gActorCurrent->health == gActorScriptArgument1) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void camera_shake(Camera *arg0, s32 arg1, s32 arg2);

void func_1507A878(void) {
    camera_shake(0, (s32) gActorScriptArgument0, (s32) gActorScriptArgument1);
}

void func_1507A8A8(void) {
    if ((D_800CC335 != 0) || (gMultiplayer != 0)) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void func_1507A8EC(void) {
    if (gActorScriptArgument1 == *(&D_800CC2D4 + (gActorCurrent->unk222 * 0x32C))) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void *actor_find_by_id(u8);

void func_1507A984(void) {
    void *temp_v0;

    if (gActorScriptArgument0 != 0) {
        temp_v0 = actor_find_by_id(gActorScriptArgument0);
        if (temp_v0 != 0) {
            if (gActorScriptArgument2 == 0) {
                gActorCurrent->unk101 |= 4;
            }
            if (gActorScriptArgument3 != 0) {
                gActorCurrent->unk101 |= 0x40;
            }
            gActorCurrent->parentIndexPlusOne = ((s32) ((Actor *)temp_v0 - gActors)) + 1;
            gActorCurrent->parentJoint = (s32) gActorScriptArgument1;
        }
    } else {
        gActorCurrent->parentIndexPlusOne = 0;
    }
}

void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameSpatialPoint *points;

    angle = (gActorScriptArgument0 << 8) | gActorScriptArgument1;
    switch (gActorScriptArgument2) {
    case 0:
        gActorCurrent->targetAngle = gActorCurrent->moveAngle + angle;
        break;
    case 1:
        gActorCurrent->targetAngle = gActorCurrent->moveAngle - angle;
        break;
    case 2:
        gActorCurrent->targetAngle = angle;
        break;
    case 3:
        gActorCurrent->moveAngle = gActorCurrent->targetAngle;
        gActorCurrent->facingAngle = gActorCurrent->targetAngle;
    // RULE-EXCEPTION: mid-switch default, case 3 falls into it; without it case 4's f32->u16 conversion loses the hoisted 0x1507AB7C lui $at,0x4F00 and 0x1507ABA0 beql $t0,$zero (case 3 with break scores 620, default after any other case scores 620)
    default:
        break;
    case 4:
        points = gSpawnPaths[gActorCurrent->spawnIndex];
        rotation = (u16)(math_atan2(points[gActorScriptArgument1 + 1].x - points[gActorScriptArgument0 + 1].x, points[gActorScriptArgument1 + 1].z - points[gActorScriptArgument0 + 1].z) * 10430.378f) + (gActorScriptArgument3 << 8);
        gActorCurrent->targetAngle = rotation + 0x4000;
        break;
    case 5:
        gActorCurrent->targetAngle = random_u32();
        break;
    case 6:
        gActorCurrent->targetAngle = gActorCurrent->moveAngle;
        break;
    case 7:
        gActorCurrent->moveAngle = *(u16 *)((u8 *)&D_800CC34A + gActorCurrent->unk222 * 0x32C) + angle;
        break;
    case 8:
        gActorCurrent->moveAngle = gActorCurrent->facingAngle;
        break;
    }
}
void func_1507ACB0(void) {
    gActorCurrent->firstPathPoint = gActorScriptArgument0;
    gActorCurrent->pathPointLimit = gActorScriptArgument1;
}
void func_1507ACE0(void) {
    gActorCurrent->moveTurnStep = gActorScriptArgument0;
    gActorCurrent->faceTurnStep = gActorScriptArgument0;
    gActorCurrent->moveTurnStepLow = gActorScriptArgument1;
    gActorCurrent->faceTurnStepLow = gActorScriptArgument1;
}
void func_1507AD30(void) {
    gActorCurrent->dropScriptKey = gActorScriptArgument0;
    gActorCurrent->dropHeight = gActorScriptArgument1;
}
void func_1507AD60(void) {
    gActorCurrent->zoneSetId = gActorScriptArgument0;
}
s32 actor_script_read_word(void);
void func_1507AD7C(void) {
    s32 mask;

    mask = actor_script_read_word();
    gActorCurrent->movementControl |= mask;
}
void func_1507ADAC(void) {
    s32 mask;

    mask = ~actor_script_read_word();
    gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl & mask);
}
void func_1507ADE0(void) {
    s32 previous;
    s32 current;
    s32 var_a1;
    s32 temp_lo;

    previous = gActorCurrent->facingAngle;
    current = gActorCurrent->targetAngle;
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
    temp_lo = var_a1 / (s32) gActorScriptArgument0;
    gActorCurrent->faceTurnStep = (u8) (temp_lo >> 8);
    gActorCurrent->faceTurnStepLow = temp_lo & 0xFF;
}
void func_1507AE78(void) {
    gActorCurrent->sightHeight = gActorScriptArgument0;
}
void func_1507AE94(void) {
    gActorCurrent->hitRadius = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitHalfHeight = (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument3);
    gActorCurrent->hitRadius = (s16) (s32) ((f32) gActorCurrent->hitRadius * gActorCurrent->xz_scale);
    gActorCurrent->hitHalfHeight = (s16) (s32) ((f32) gActorCurrent->hitHalfHeight * gActorCurrent->y_scale);
}
void func_1507AF3C(void) {
    gActorCurrent->hitCenterY = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitCenterY = (s16) (s32) ((f32) gActorCurrent->hitCenterY * gActorCurrent->y_scale);
}
void func_1507AF98(void) {
    gActorCurrent->hitSideOffset = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitForwardOffset = (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument3);
    gActorCurrent->hitSideOffset = (s16) (s32) ((f32) gActorCurrent->hitSideOffset * gActorCurrent->xz_scale);
    gActorCurrent->hitForwardOffset = (s16) (s32) ((f32) gActorCurrent->hitForwardOffset * gActorCurrent->xz_scale);
}
void func_1507B040(void) {
    gActorCurrent->moveAngle = gActorCurrent->facingAngle;
}
void *actor_find_child(void *, s32);
void actor_fade(Actor *, u8, u8, u8, u8);
s32 actor_find_script_command(s32, s32);

void func_1507B058(void) {
    Actor *sp24;
    s32 sp20;

    sp24 = gActorCurrent;
    sp20 = (s32) gDebugActorIndex;
    gActorCurrent = actor_find_child(gActorCurrent, 0);
    gDebugActorIndex = (u8) ((s32) ((u8 *) gActorCurrent - (u8 *) gActors) / 812);
    if (gActorCurrent != 0) {
        switch (gActorScriptArgument0) {
        case 0:
            actor_fade(gActorCurrent, 1, (s32) gActorScriptArgument1, 0, 0U);
            break;
        case 1:
            gActorCurrent->scriptKey = gActorScriptArgument1;
        case 2:
            gActorCurrent->scriptCommand = (struct216 *)actor_find_script_command(0, gActorScriptArgument1);
            gActorCurrent->unk21C = 0;
            break;
        }
    }
    gDebugActorIndex = (u8) sp20;
    gActorCurrent = sp24;
}
void func_1507B15C(void) {
    gActorCurrent->disable_jump = gActorScriptArgument0;
}
/* Call context: func_15062B1C: unique active project prototype */
/* Call context: func_15062B50: unique active project prototype */
void func_15062B1C(void *, f32);
void func_15062B50(void *, f32);

void func_1507B178(void) {
    s16 temp_v1;

    temp_v1 = (gActorScriptArgument1 << 8) | gActorScriptArgument0;
    if (gActorScriptArgument3 == 2) {
        gActorCurrent->collisionCenterY = (s16) (s32) ((f32) temp_v1 * gActorCurrent->y_scale);
        return;
    }
    if (gActorScriptArgument3 == 1) {
        func_15062B50(gActorCurrent, (f32) temp_v1);
        return;
    }
    func_15062B1C(gActorCurrent, (f32) temp_v1);
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BAD8(s32, s32);
s32 func_1506E46C(Actor *, s32 *, s32);
s32 actor_script_read_word(void);

void func_1507B234(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B280(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BA4C(s32, s32);

void func_1507B2CC(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 0) != 0) {
        func_1506BA4C(0x12C, 0x708);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B318(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 0) != 0) {
        func_1506BA4C(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B364(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3B0(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 0) != 0) {
        func_1506BA4C(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3FC(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B448(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B494(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 0) != 0) {
        func_1506BA4C(0xBE, 0x514);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B4E0(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B52C(void) {
    gActorEventParameter = actor_script_read_word();
    if (func_1506E46C(gActorCurrent, &gActorEventParameter, 0) != 0) {
        func_1506BA4C(0x64, 0x320);
    }
}
void func_1507B578(void) {
    gActorCurrent->attackMoveIndexPlusOne = gActorScriptArgument0;
    gActorCurrent->attackMoveTimeLeft = (f32)(u32)gActorScriptArgument1;
}
void func_1507B5C4(void) {
    if (gActorCurrent->extension->availableAction == gActorScriptArgument1) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32)gActorScriptArgument0);
    }
}
void func_1507B630(void) {
    GameA28B0NestedState *extension;

    if ((gActorCurrent->disable_run == 0) && (gActorCurrent->heightAboveGround == 0.0f)) {
        if (gActorCurrent->extension->currentAction != 0) {
            gActorScriptArgument0 ^= 1;
        }
        if (gActorScriptArgument0 != 0) {
            extension = (GameA28B0NestedState *)gActorCurrent->extension;
            ((ActorExtension *)extension)->pressedButtons = (u16) (((ActorExtension *)extension)->pressedButtons | 0x4000);
            gActorCurrent->extension->pressedButtonsTicks = 0;
        }
    } else {
        gActorCurrent->scriptCommand -= 1;
    }
    gActorCurrent->unk21C = 0x64;
}
void func_1507B6E0(void) {
    if ((gActorCurrent->disable_run != 0) || (gActorCurrent->heightAboveGround > 5.0f)) {
        gActorCurrent->scriptCommand -= 1;
        gActorCurrent->unk21C = 0x64;
    }
}
void func_1507B734(void) {
    s32 temp_t9;

    temp_t9 = ((gActorScriptArgument0 << 8) | gActorScriptArgument1) & 0xFFFF;
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->extension->pressedButtons = temp_t9;
        gActorCurrent->extension->pressedButtonsTicks = gActorScriptArgument2;
        return;
    }
    gActorCurrent->extension->heldButtons = temp_t9;
    gActorCurrent->extension->heldButtonsTicks = gActorScriptArgument2;
}
void func_1507B7BC(void) {
    func_15075548();
    gActorCurrent->unk223 = 0x11;
}
void func_1507B7E8(void) {
    Actor *temp_v0;

    temp_v0 = &gActors[gActorCurrent->unk222];
    if ((temp_v0->stunned != 0) || (temp_v0->health == 0)) {
        gActorScriptArgument1 ^= 1;
    }
    if (gActorScriptArgument1 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
typedef void (*GameA28B0Callback)(s32);

void func_1507B884(void) {
    Actor *saved_state;
    s32 saved_index;
    u8 selector;
    GameA28B0Callback callback;

    selector = gActorScriptArgument0;
    callback = D_80086150[selector];
    if (callback != 0) {
        saved_state = gActorCurrent;
        saved_index = gDebugActorIndex;
        callback(selector);
        gActorCurrent = saved_state;
        gDebugActorIndex = saved_index;
    }
}
void func_1507B8F4(void) {
    ActorExtension *extension;

    if ((gMultiplayer != 0) && ((gActorScriptArgument1 != 0) || ((extension = gActorCurrent->extension, (extension != 0)) && (extension->computerControlled != 0)))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void func_1507B958(void) {
    gActorCurrent->floatWeight = gActorScriptArgument0;
}
void func_1507B974(void) {
    Actor *var_v1;
    s32 parentIndexPlusOne;

    parentIndexPlusOne = gActorCurrent->parentIndexPlusOne;
    var_v1 = gActorCurrent;
    if (parentIndexPlusOne != 0) {
        var_v1 = (Actor *) ((parentIndexPlusOne * 0x32C - 0x32C) + (u8 *)gActors);
    }
    if (gActorScriptArgument1 == gSpawnPaths[var_v1->spawnIndex][var_v1->pathPointIndex + gActorScriptArgument3].unk_6) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void func_15060A9C();

void func_1507BA48(void) {
    u16 value;

    value = (gActorScriptArgument2 << 8) | gActorScriptArgument3;
    if (gActorScriptArgument0 != 0) {
        value += random_u32() % gActorScriptArgument0;
    }
    func_15060A9C(value, gActorCurrent);
}
s32 actor_script_read_word();                                /* extern */

void func_1507BAD0(void) {
    gActorCurrent->unkFC = actor_script_read_word();
}
void func_1507BAF8(void) {
    gActorCurrent->impactSound = actor_script_read_word();
}
void func_1507BB20(void) {
}
typedef struct GameA28B0ScriptEntry {
    u8 *value;
    u8 key;
    u8 pad5[3];
} GameA28B0ScriptEntry;

extern GameA28B0ScriptEntry D_80086A88[];

s32 actor_find_script_command(s32 arg0, s32 arg1) {
    AnimationRoute *data;
    GameA28B0ScriptEntry *entries;
    s32 index;

    data = gModelAnimationRoutes[gActorCurrent->id];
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
            state->timer -= gActorTimeStepPercent;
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
        state->command = (u8 *)actor_find_script_command(0, state->script);
        state->timer = 0;
    }
    while (state->timer == 0) {
        if (*state->command >= 0xF7) {
            state->command++;
        } else {
            gActorScriptArgument0 = state->command[1];
            gActorScriptArgument1 = state->command[2];
            gActorScriptArgument2 = state->command[3];
            gActorScriptArgument3 = state->command[4];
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
 * table actor_find_script_command searches.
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
