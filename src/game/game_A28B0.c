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

/* The default actor script, five commands of an opcode and four argument bytes.
 * actor_find_script_command returns it for both keys in gActorFallbackScriptEntries.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gActorDefaultScript[25] = {
    0x67, 0x14, 0x0F, 0x19, 0x00,
    0x31, 0x80, 0x00, 0x00, 0x00,
    0x33, 0xFF, 0x00, 0x00, 0x00,
    0x01, 0x14, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00,
};

typedef struct ActorScriptExtension {
    u8 unk_00[8];
    s16 drunkenness;
    u8 unk_0A[0xC];
    u8 hangover;
    u8 unk_17[0x5E];
    u8 availableAction;
    u8 unk_76[2];
    u8 currentAction;
    u8 unk_79[4];
    u8 matrixPhysics;
} ActorScriptExtension;

void actor_script_begin_move(void);
void actor_script_go_to_path_point(void);
void actor_remove_attachment_set(void *arg0, s32 arg1);

void actor_script_skip_to(s32 countOrLabel) {
    u8 count;
    u8 label;

    if (countOrLabel < 0xF7) {
        gActorCurrent->scriptCommand += countOrLabel;
        return;
    }
    for (count = 0; count < 100; count++) {
        if (gActorCurrent->scriptCommand->opcode < 0xF7) {
            gActorCurrent->scriptCommand += 1;
        } else {
            label = *(u8 *)gActorCurrent->scriptCommand;
            *(u8 **)&gActorCurrent->scriptCommand += 1;
            if (countOrLabel == label) {
                gActorCurrent->scriptCommand -= 1;
                return;
            }
        }
    }
}

void actor_script_set_animation(void) {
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

void actor_script_begin_move(void) {
    gActorCurrent->moveMode = 0;
    gActorCurrent->scriptTimer = (s16) (gActorScriptArgument0 * 0x64);
    if (gActorScriptArgument2 != 0xFF) {
        gActorCurrent->stickSpeed = (f32) (u32) gActorScriptArgument2;
        if (gActorCurrent->stickSpeed == 1.0f) {
            gActorCurrent->stickSpeed = 0.5f;
        }
        if ((gMultiplayer != 0) && (gActorCurrent->id == 0x28) && (gActorCurrent->extension->matchItemFlags & 1)) {
            gActorCurrent->stickSpeed = (f32) (gActorCurrent->stickSpeed * 1.4f);
        }
    }
    actor_script_set_animation();
}


void actor_script_go_to_path_point(void) {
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
        if (gActorCurrent->moveMode != 13) {
            gActorCurrent->pathPointIndex = gActorCurrent->firstPathPoint + random_u32() % count;
        }
    } else if (gActorScriptArgument1 == 0xFE) {
        if (gActorCurrent->moveMode != 13) {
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
    gActorCurrent->moveMode = 0;
    gActorCurrent->scriptTimer = gActorScriptArgument0 * 100;
    if (gActorScriptArgument2 != 0xFF) {
        gActorCurrent->stickSpeed = gActorScriptArgument2;
        if (gActorCurrent->stickSpeed == 1.0f) {
            gActorCurrent->stickSpeed = 0.5f;
        }
    }
    if (gActorCurrent->pathPointIndex < gActorCurrent->firstPathPoint) {
        gActorCurrent->pathPointIndex = gActorCurrent->firstPathPoint;
    }
    actor_script_set_animation();
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void actor_script_move_timed(void) {
    f32 x;
    f32 z;
    f32 distance;
    GameSpatialPoint *point;

    actor_script_begin_move();
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex];
    x = (f32) point[1].x - gActorCurrent->x_position;
    z = (f32) point[1].z - gActorCurrent->z_position;
    distance = sqrtf(x * x + z * z);
    x = (f32) (u32) gActorScriptArgument1;
    gActorCurrent->stickSpeed = 2.0f * (distance / x);
}
void actor_script_skip_by_previous_path_point(void) {
    s32 position;
    s32 desired;
    s32 matched;

    matched = 0;
    position = gActorCurrent->pathPointIndex - gActorCurrent->pathStep;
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


void actor_script_skip_by_path_point(void) {
    u8 pathPointIndex;

    pathPointIndex = gActorCurrent->pathPointIndex;
    if (((gActorScriptArgument2 == 0) && (gActorScriptArgument1 == pathPointIndex)) || ((gActorScriptArgument2 == 1) && (gActorScriptArgument1 != pathPointIndex))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void actor_script_move_unless_at_point(void) {
    f32 absX;
    f32 x;
    f32 z;
    GameSpatialPoint *point;

    actor_script_begin_move();
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument1];
    x = (f32) point->x - gActorCurrent->x_position;
    z = (f32) point->z - gActorCurrent->z_position;
    absX = fabsf(x);
    if (fabsf(z) + absX < 40.0f) {
        gActorCurrent->scriptTimer = 0;
        gActorCurrent->xz_velocity = 0.0f;
    }
}
void actor_script_patrol(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 0xA;
}
void actor_script_patrol_to_path_point(void) {
    actor_script_go_to_path_point();
    gActorCurrent->moveMode = 0xA;
}
void actor_script_begin_move_flag_2(void) {
    actor_script_begin_move();
    gActorCurrent->moveFlags =
        (u16) (gActorCurrent->moveFlags | 2);
}

void actor_script_set_sight_script(void) {
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->moveFlags = (u16) (gActorCurrent->moveFlags | 0x80);
    }
    gActorCurrent->sightScriptKey = gActorScriptArgument0;
}
void actor_script_set_y_velocity(void) {
    if (gActorScriptArgument3 != 1) {
        gActorCurrent->y_velocity = (f32) (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument0);
    }
    if (gActorScriptArgument3 != 2) {
        gActorCurrent->gravity = (f32) (s8) gActorScriptArgument1;
    }
}
void actor_script_chase(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 1;
}
void actor_script_intercept(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 0x10;
    gActorCurrent->interceptSpeed = gActorScriptArgument1;
}
void actor_script_chase_outside_area(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 0xF;
}
void actor_script_fly_at_target(void) {
    actor_script_chase();
    gActorCurrent->moveMode = 0xE;
}
void actor_script_go_to_player(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 0xC;
    gActorCurrent->scriptTarget = 0;
}
void actor_script_go_to_target(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 9;
}
void actor_script_forward_chase(void) {
    actor_script_chase();
}
s32 actor_find_script_command(s32, s32);

void actor_script_jump_to_script(void) {
    if (gActorScriptArgument1 == 0) {
        gActorScriptArgument1 = gActorCurrent->scriptKey;
    }
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->scriptKey = gActorScriptArgument3;
    }
    gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorScriptArgument1);
    gActorCurrent->scriptCommand -= 1;
}
void actor_script_flee(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 2;
}
void actor_script_set_wide_sight_script(void) {
    gActorCurrent->wideSightScriptKey = gActorScriptArgument0;
}

void actor_script_skip_randomly(void) {
    if ((u32) (random_u32() % 100U) < (u8) gActorScriptArgument2) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}


void actor_script_set_near_script(void) {
    gActorCurrent->nearScriptKey = gActorScriptArgument0;
    gActorCurrent->nearRange = gActorScriptArgument1;
    gActorCurrent->nearAngle = gActorScriptArgument2;
}
void actor_script_charge_target(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 3;
}
void actor_script_set_hop(void) {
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
/* Call context: actor_script_begin_move: unique active declaration in the allowed source */
void actor_script_begin_move(void);

void actor_script_jump_to_path_point(void) {
    f32 dz;
    f32 dx;
    f32 jumpTicks;
    GameSpatialPoint *point;

    actor_script_begin_move();
    gActorCurrent->pathPointIndex = gActorScriptArgument1;
    point = &gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument1];
    dx = (f32) point[1].x - gActorCurrent->x_position;
    dz = (f32) point[1].z - gActorCurrent->z_position;
    jumpTicks = 2.0f * (sqrtf((dx * dx) + (dz * dz)) / gActorCurrent->stickSpeed);
    if (jumpTicks < 12.0f) {
        gActorCurrent->stickSpeed *= jumpTicks * 0.083333f;
        jumpTicks = 12.0f;
    }
    gActorCurrent->scriptTimer = (s16) (u32) (jumpTicks * 100.0f);
    gActorCurrent->y_velocity = (f32) (gActorCurrent->gravity * jumpTicks * 0.5f);
    gActorCurrent->moveMode = 4;
}
void actor_script_orbit_path_point(void) {
    actor_script_go_to_path_point();
    gActorCurrent->moveMode = 5;
}
void actor_script_orbit_target(void) {
    gActorCurrent->moveMode = 6;
    gActorCurrent->moveFlags = (u16) (gActorCurrent->moveFlags & 0xFFFE);
}
void actor_script_keep_beside_target(void) {
    actor_script_orbit_target();
    gActorCurrent->moveFlags = (u16) (gActorCurrent->moveFlags | 1);
}
void actor_play_sound_on_channel(s32, Actor *, u16, s32, s32, s32, s32);

void actor_script_play_sound_on_channel(void) {
    s32 id;

    id = (gActorScriptArgument0 << 8) | gActorScriptArgument1;
    actor_play_sound_on_channel(id, gActorCurrent, 0x7D00, -100, 500, 2500, gActorScriptArgument2);
}
extern void music_fade_pair_runtime(u8);

void actor_script_fade_music_pair(void) {
    music_fade_pair_runtime(gActorScriptArgument0);
}

void actor_script_create_triple_strip(void) {
    triple_strip_create((s32)gActorCurrent->x_position,
                  (s32)(gActorCurrent->y_position + 100.0f),
                  (s32)gActorCurrent->z_position, 0.45f, 0xFF, 0);
}
void actor_script_skip_if_no_hit(void) {
    if (gActorCurrent->hasHit == 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
    if (gActorScriptArgument1 != 0) {
        gActorCurrent->hasHit = 0;
    }
}
void actor_script_set_near_range(void) {
    gActorCurrent->nearRange = gActorScriptArgument0;
}
void actor_script_set_turn_steps(void) {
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
void actor_script_set_stun_end_key(void) {
    gActorCurrent->stunEndScriptKey = gActorScriptArgument0;
}
void actor_script_set_hit_rule_set(void) {
    gActorCurrent->hitRuleSet = gActorScriptArgument0;
}

void actor_script_set_sight_delay(void) {
    gActorCurrent->sightDelay = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
}

void actor_script_set_immune(void) {
    if (gActorScriptArgument1 != 0) {
        gFirstActorImmune[gActorCurrent->owner * 0x32C] = gActorScriptArgument0;
        return;
    }
    gActorCurrent->immune = gActorScriptArgument0;
}
void actor_script_raise(void) {
    gActorCurrent->y_position = (f32) (gActorCurrent->y_position + (f32) (gActorScriptArgument0 * 0x64));
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->y_position = 1800.0f;
    }
}
void actor_script_noop_61(void) {

}
void actor_script_set_sharp_turn_script(void) {
    gActorCurrent->sharpTurnScriptKey = gActorScriptArgument0;
}
void actor_script_add_no_shove_flags(void) {
    s32 mask = (gActorScriptArgument0 << 24) | (gActorScriptArgument1 << 16) | (gActorScriptArgument2 << 8) | gActorScriptArgument3;

    gActorCurrent->noShoveFlags |= mask;
}
void actor_script_clear_no_shove_flags(void) {
    s32 mask = (gActorScriptArgument0 << 24) | (gActorScriptArgument1 << 16) | (gActorScriptArgument2 << 8) | gActorScriptArgument3;

    gActorCurrent->noShoveFlags &= ~mask;
}
void actor_script_wait_for_ground(void) {
    f32 heightAboveGround;

    heightAboveGround = gActorCurrent->heightAboveGround;
    if (((heightAboveGround > 0.0f) && (gActorScriptArgument0 == 0)) || (((f32) (gActorScriptArgument0 * 0x32) < heightAboveGround) && (gActorScriptArgument0 != 0))) {
        gActorCurrent->scriptTimer = 0x63;
        gActorCurrent->scriptCommand -= 1;
    }
}
void actor_script_noop_70(void) {

}

void collision_get_actor_ground(void *, Actor *);
void lava_impact_create_effects(f32 *, void *, u8, s32);
void flame_jet_stop();
void actor_script_control_flame_jet(void) {
    f32 position[3];
    f32 ground[9];

    switch (gActorScriptArgument0) {
    case 0:
        flame_jet_stop(gActorCurrent);
        break;
    case 1: {
        Actor *actor = gActorCurrent;
        position[0] = actor->x_position;
        position[1] = -390.0f;
        position[2] = actor->z_position;
        dummy_label_222019: ;
        collision_get_actor_ground(ground, actor);
        lava_impact_create_effects(position, ground, 0xFF, 0);
        break;
    }
    }
}
u16 math_heading(f32, f32, s32);

void actor_script_skip_if_behind_target(void) {
    Actor *other;
    s32 angle;

    other = &gActors[gActorCurrent->scriptTarget];
    angle = math_heading(other->x_position - gActorCurrent->x_position,
                        gActorCurrent->z_position - other->z_position, 0);
    if (((((u16) angle >> 8) -
           (*(u16 *)((u8 *)&gFirstActorFacingAngle + gActorCurrent->scriptTarget * 0x32C) >> 8) +
          gActorScriptArgument1) & 0xFF) < gActorScriptArgument1 * 2) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}

void actor_script_find_target(void) {
    f32 distance;
    f32 nearest;
    Actor *selected;
    s32 index;
    s32 currentIndex;
    s32 width;
    u8 direction;
    ModelDescriptor *record;

    nearest = gActorScriptArgument0 * 8;
    gActorCurrent->unkA8 = 0;
    currentIndex = gActorCurrent - gActors;
    for (index = 0; index < 25; index++) {
        if ((gActors[index].interaction_state != 0) && (gActors[index].health != 0) &&
            (gActors[index].noShoveFlags & 0x20) && (index != currentIndex) &&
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
        gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorScriptArgument3);
        gActorCurrent->scriptCommand -= 1;
        if (gActorScriptArgument2 != 0) {
            s32 slot = gActorCurrent->unkA8 & 0x7F;

            selected = &gActors[slot];
            selected->scriptCommand = NULL;
            selected->scriptKey = gActorScriptArgument2;
            selected->scriptTarget = currentIndex;
        }
    }
}
void actor_script_target_found_actor(void) {
    gActorCurrent->scriptTarget = gActorCurrent->unkA8 & 0x7F;
}
void actor_script_set_draw_type(void) {
    gActorCurrent->drawType = gActorScriptArgument0;
}

void actor_script_go_to_actor_id(void) {
    s32 i;

    i = gActorCurrent - gActors;
    if (gActorScriptArgument1 != 0) {
        i = 25;
    }
    for (; i != 0; i--) {
        if ((gActorScriptArgument0 == gActors[i - 1].id) && (gActors[i - 1].health != 0)) {
                actor_script_begin_move();
                gActorCurrent->moveMode = 9;
                gActorCurrent->scriptTarget = i - 1;
                gActorCurrent->scriptTimer = 1000;
                return;
        }
    }
}
void actor_fade(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void actor_script_fade_out(void) {
    actor_fade(gActorCurrent, 1, gActorScriptArgument0, 0, 0);
}
void actor_script_face_target_angle(void) {
    gActorCurrent->moveAngle = gActorCurrent->targetAngle;
}
/* Call context: actor_remove: unique active project prototype */
void actor_remove(u8 *, s32);

void actor_script_remove(void) {
    gActorCurrent->scriptTimer = 0x2710;
    actor_remove((u8 *) gActorCurrent, 1);
}
void actor_script_set_xz_velocity(void) {
    gActorCurrent->xz_velocity = (f32)(u32)gActorScriptArgument0;
}

void actor_script_set_scale(void) {
    f32 scale = 0.01f;
    s16 x = gActorScriptArgument0 | (gActorScriptArgument1 << 8);
    s16 y = gActorScriptArgument2 | (gActorScriptArgument3 << 8);

    gActorCurrent->xz_scale = (f32) x * scale;
    gActorCurrent->y_scale = (f32) y * scale;
    gActorCurrent->targetXzScale = gActorCurrent->xz_scale;
    gActorCurrent->targetYScale = gActorCurrent->y_scale;
    actor_set_scale(gActorCurrent, gActorCurrent->xz_scale, gActorCurrent->y_scale);
}
void actor_script_set_interaction_state(void) {
    gActorCurrent->interaction_state = gActorScriptArgument0;
}
void actor_script_set_blend_and_move_flags(void) {
    gActorCurrent->wantedBlendTime = gActorScriptArgument0;
    gActorCurrent->moveFlags = (u16) (gActorCurrent->moveFlags | gActorScriptArgument1);
}
void actor_script_noop_113(void) {
}
/* Call context: actor_script_begin_move: unique active project prototype */

void actor_script_hop_randomly(void) {
    actor_script_begin_move();
    gActorCurrent->y_velocity = (f32) ((f32) (random_u32() % 20U) + 55.0f);
    gActorCurrent->gravity = 2.0f;
    gActorCurrent->targetAngle = (u16) (random_u32(&gActorCurrent) % 65535U);
    gActorCurrent->xz_velocity = (f32) ((random_u32(&gActorCurrent) % 20U) + 0xF);
    gActorCurrent->stickSpeed = (f32) gActorCurrent->xz_velocity;
    gActorCurrent->moveMode = 7;
}
/* Call context: actor_remove: unique active project prototype */

void actor_script_remove_time_1000(void) {
    gActorCurrent->scriptTimer = 0x3E8;
    actor_remove((u8 *) gActorCurrent, 1);
}
void actor_script_set_root_offset(void) {
    s32 value;

    value = *(s8 *)&gActorScriptArgument0;
    gActorCurrent->rootOffsetY = value;
    value = *(s8 *)&gActorScriptArgument1;
    gActorCurrent->targetRootOffsetY = value;
}
void actor_script_scatter(void) {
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

void actor_script_skip_if_target_slower(void) {
    if (*(f32 *)((u8 *) &gFirstActorXzVelocity + (gActorCurrent->scriptTarget * 0x32C)) < (f32)(u32)gActorScriptArgument2) {
        actor_script_skip_to((s32) gActorScriptArgument3);
    }
}
void actor_script_set_death_action(void) {
    gActorCurrent->deathActionKind = gActorScriptArgument0;
}
void sound_play_at_actor_overlap(u16, Actor *, s32, s32, s32);

void actor_script_play_sound_with_volume(void) {
    s32 value;
    s32 shiftedByte;

    value = (gActorScriptArgument0 << 8) | gActorScriptArgument1;
    if (value != 0) {
        shiftedByte = gActorScriptArgument2 << 7;
        sound_play_at_actor_overlap(value, gActorCurrent, shiftedByte, 0x1F4, 0x9C4);
    }
}
/* Call context: actor_start_decreasing_black_tint: unique active project prototype */
/* Call context: actor_start_increasing_black_tint: unique active project prototype */
/* Call context: actor_fade: unique active project prototype */
void actor_start_decreasing_black_tint(Actor *, s32);
void actor_start_increasing_black_tint(Actor *, s32);

void actor_script_fade(void) {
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
        actor_start_decreasing_black_tint(gActorCurrent, (s32) gActorScriptArgument0);
        return;
    }
    actor_start_increasing_black_tint(gActorCurrent, (s32) gActorScriptArgument0);
}
void actor_script_set_health(void) {
    switch (gActorScriptArgument1) {                           /* irregular */
    case 0:
        gActorCurrent->health = gActorScriptArgument0;
        return;
    case 1:
        gActorCurrent->health -= 1;
        return;
    }
}
void actor_script_detach_parts(void) {
    actor_detach_parts(gActorCurrent, (s32) gActorScriptArgument0, -1);
}
void actor_script_set_hidden(void) {
    if (gActorScriptArgument0 != 0) {
        gActorCurrent->unk101 |= 1;
        return;
    }
    gActorCurrent->unk101 &= 0xFFFE;
}
void actor_script_shared_noop(void) {
}
void actor_script_set_movement_rates(void) {
    if (gActorScriptArgument3 != 0) {
        gActorScriptArgument0 += random_u32() % (u8) gActorScriptArgument3;
    }
    gActorCurrent->animationRateControl = gActorScriptArgument0;
    gActorCurrent->animationRateControlLow = 0;
    gActorCurrent->acceleration = gActorScriptArgument1;
    gActorCurrent->deceleration = gActorScriptArgument2;
}

void actor_script_change_animation_rate(void) {
    if (gActorScriptArgument3 != 0) {
        s16 rate;
        s16 delta;

        rate = ((gActorCurrent->animationRateControl & 0x1F) << 8) + gActorCurrent->animationRateControlLow;
        delta = (gActorScriptArgument1 << 8) + gActorScriptArgument2;
        rate += delta * gFrameTicks;
        if (rate < 0) {
            rate = 0;
        }
        gActorCurrent->animationRateControl = (rate >> 8) | 0x80;
        gActorCurrent->animationRateControlLow = (u8) rate;
    } else {
        gActorCurrent->animationRateControl = gActorScriptArgument0;
    }
}
void actor_script_skip_at_goal_node(void) {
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
void actor_script_choose_path_node(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 targetCount;
    s8 avoidCount;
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
        avoidCount = 0;
        targetCount = 0;
        if (gActorCurrent->goalPathNode != 0xFF) {
            targetCount = 1;
        }
        if (gActorCurrent->pathNodeHints[0] != 0xFF) {
            avoidCount = 1;
        }
        if (gActorCurrent->pathNode == 0xFF) {
            if (gActorScriptArgument0 == 1) {
                avoidCount = 0;
                targetCount = 0;
                target = gActorCurrent->previousPathNode;
            }
            if (target == 0xFF) {
                target = func_15086098(gActorCurrent->x_position, gActorCurrent->y_position, gActorCurrent->z_position,
                    targetCount, avoidCount, &gActorCurrent->goalPathNode, &gActorCurrent->pathNodeHints[0]);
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
                target = func_15086364(gActorCurrent->pathNode, targetCount, avoidCount, &gActorCurrent->goalPathNode,
                    &gActorCurrent->pathNodeHints[0]);
            }
        }
        if (target != 0xFF) {
            gActorCurrent->pathPointIndex = 0;
            if (path_node_get_position(target, &x, &y, &z) != 0) {
                gActorCurrent->goalPathDistance = gPathSearchDistance;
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
void actor_script_next_path_point(void) {
    u8 limit;
    u8 override;
    u8 minimum;

    limit = gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
    override = gActorCurrent->pathPointLimit;
    if (override != 0) {
        limit = override;
    }
    gActorCurrent->pathPointIndex += gActorCurrent->pathStep;
    gActorCurrent->pathPointIndex += limit;
    gActorCurrent->pathPointIndex %= limit;
    minimum = gActorCurrent->firstPathPoint;
    if (gActorCurrent->pathPointIndex < minimum) {
        gActorCurrent->pathPointIndex = minimum;
    }
}
void actor_script_go_to_path_point_mode_11(void) {
    actor_script_go_to_path_point();
    gActorCurrent->moveMode = 0xB;
}

void actor_script_skip_if_near(void) {
    Actor *target;
    u8 targetIndex;
    f32 distance;
    f32 threshold;

    targetIndex = 0;
    if (gActorScriptArgument2 != 0) {
        targetIndex = gActorCurrent->scriptTarget;
    }
    if ((targetIndex != *(u8 *) &gDebugActorIndex) &&
        ((target = &gActors[targetIndex], (target->interaction_state != 1)) || (target->parentIndexPlusOne == 0)) &&
        ((distance = actor_distance_xz(gActorCurrent, target)) < (threshold = (f32) (gActorScriptArgument3 * 8)))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void actor_script_set_hit_rules(void) {
    gActorCurrent->hitRuleSet = gActorScriptArgument0;
}
void actor_script_set_orbit(void) {
    gActorCurrent->orbitRadius = (u8) gActorScriptArgument0;
    gActorCurrent->orbitStep = gActorScriptArgument1;
    gActorCurrent->unk86 = (u8) (random_u32() % 255U);
}
void actor_script_set_landed_on_script(void) {
    gActorCurrent->landedOnScriptKey = gActorScriptArgument0;
    gActorCurrent->unk24D = gActorScriptArgument1;
}
void actor_play_sound();

void actor_script_play_sound(void) {
    actor_play_sound((gActorScriptArgument0 << 8) + gActorScriptArgument1, gActorCurrent);
}
void actor_script_add_task_attributes(void) {
    s32 mask;

    mask = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    gActorCurrent->taskAttributes |= mask;
}
Actor *actor_find_active_by_id(s32);

void actor_script_set_script_by_id(void) {
    Actor *target;

    target = actor_find_active_by_id(gActorScriptArgument1);
    target->scriptCommand = 0;
    target->scriptKey = (u8) gActorScriptArgument0;
}
void actor_script_clear_task_attributes(void) {
    s32 mask;

    mask = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    mask = ~mask;
    gActorCurrent->taskAttributes &= mask;
}
void actor_script_set_sight_range(void) {
    gActorCurrent->sightRange = gActorScriptArgument0;
}

void actor_script_choose_target(void) {
    f32 distance;
    f32 best;
    Actor *entry;
    s32 i;

    best = 9999999.0f;
    gActorCurrent->scriptTarget = 0;
    for (i = 0, entry = gActors; i != 25; i++, entry++) {
        if (entry->interaction_state != 0 && entry->health != 0 &&
            (entry->immune == 0 || entry->immune == 0xFF) &&
            (entry->parentIndexPlusOne == 0 || gActorScriptArgument2 != 0) &&
            (entry->id == gActorScriptArgument0 ||
             (entry->interaction_state == gActorScriptArgument1 && entry->stunned == 0))) {
            if (gActorScriptArgument3 == 0) {
                gActorCurrent->scriptTarget = i;
                return;
            }
            distance = actor_distance(gActorCurrent, entry);
            if (distance < best) {
                best = distance;
                gActorCurrent->scriptTarget = i;
            }
        }
    }
}
void actor_script_set_path_point(void) {
    gActorCurrent->pathPointIndex = gActorScriptArgument0;
}
void actor_script_place_at_path_point(void) {
    if (gActorScriptArgument0 != 0xFA) {
        gActorCurrent->pathPointIndex = gActorScriptArgument0;
    }
    gActorCurrent->x_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].x;
    gActorCurrent->y_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].y;
    gActorCurrent->z_position = gSpawnPaths[gActorCurrent->spawnIndex][gActorCurrent->pathPointIndex + 1].z;
}
/* Call context: voice_play_at_actor: unique active project prototype */
void voice_play_at_actor(u16, u8 *, s32, s16, s32);

void actor_script_play_voice(void) {
    s32 id = (gActorScriptArgument0 << 8) + gActorScriptArgument1;

    voice_play_at_actor(id, (u8 *) gActorCurrent, 0x5DC0, 0x1F4, 0x9C4);
}
void actor_script_set_hit_player_script(void) {
    gActorCurrent->hitPlayerScriptKey = gActorScriptArgument0;
}
void actor_script_set_max_turn_step_change(void) {
    gActorCurrent->maxTurnStepChange = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
}
void actor_script_set_turn_animation(void) {
    gActorCurrent->turnAnimationSet = gActorScriptArgument0;
    gActorCurrent->turnAnimationRate = gActorScriptArgument1;
}
void actor_start_turn_animation(Actor *, u8, u8);

void actor_script_turn_to_path_point(void) {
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
    if (gTurnAnimationSets[mode][0] < angle) {
        gActorCurrent->turnAnimationRate = gActorScriptArgument1;
        actor_start_turn_animation(gActorCurrent, angle, mode);
    }
}

void actor_script_skip_if_any_near(void) {
    f32 radius;
    s32 index;
    Actor *actor;

    radius = (f32) (gActorScriptArgument3 * 8);
    for (index = 0, actor = gActors; index < 0x19; index++, actor = (actor + 1)) {
        if ((actor->interaction_state != 0) && (index != gDebugActorIndex) &&
            (actor_distance_xz(gActorCurrent, actor) < radius)) {
            actor_script_skip_to((s32) gActorScriptArgument0);
            return;
        }
    }
}
void actor_script_skip_if_target_gone(void) {
    s32 index = gActorCurrent->scriptTarget;

    if (gActors[index].interaction_state == 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void actor_script_seek_actor(void) {
    gActorCurrent->soughtRange = gActorScriptArgument1;
    gActorCurrent->soughtId = gActorScriptArgument2;
    gActorCurrent->foundScriptKey = gActorScriptArgument0;
    gActorCurrent->foundActorScriptKey = gActorScriptArgument3;
}
void actor_script_skip_by_path_point_distance(void) {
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
void actor_script_set_arrival_distance(void) {
    gActorCurrent->arrivalDistance = gActorScriptArgument0;
}
void actor_script_skip_by_unique_id(void) {
    if (((gActorScriptArgument2 == 0) && (gActorCurrent->unique_id == gActorScriptArgument1)) || ((gActorScriptArgument2 == 1) && (gActorCurrent->unique_id != gActorScriptArgument1))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void actor_script_target_actor_id(void) {
    s32 targetIndex;

    targetIndex = actor_find_index_by_id(gActorScriptArgument0);
    gActorCurrent->scriptTarget = targetIndex;
    if (targetIndex == -1) {
        gActorCurrent->scriptTarget = 0;
    }
}

void actor_script_skip_by_target_distance(void) {
    f32 distance;
    f32 threshold;

    if (gActorScriptArgument2 == 0) {
        distance = actor_distance_xz(gActorCurrent, &gActors[gActorCurrent->scriptTarget]);
    } else if (gActorScriptArgument2 == 1) {
        distance = actor_distance(gActorCurrent, &gActors[gActorCurrent->scriptTarget]);
    } else {
        distance = fabsf(gActorCurrent->y_position -
                         *(f32 *)((u8 *)&gFirstActorY + gActorCurrent->scriptTarget * 0x32C));
    }
    threshold = (f32) (gActorScriptArgument3 * 8);
    if (gActorScriptArgument3 == 0xFF) {
        threshold = (f32) (gActorCurrent->sightRange * 8);
    }
    if (((gActorScriptArgument1 == 0) && (distance < threshold)) ||
        ((gActorScriptArgument1 == 1) && (threshold < distance))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void actor_script_skip(void) {
    actor_script_skip_to((s32) gActorScriptArgument0);
}
f32 sinf(f32);
f32 math_atan2(f32, f32);
f32 cosf(f32);

void actor_script_set_path_point_from_target(void) {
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
    y = gActors[gActorCurrent->scriptTarget].y_position;
    x = gActors[gActorCurrent->scriptTarget].x_position;
    z = gActors[gActorCurrent->scriptTarget].z_position;
    offset_x = (((s8)gActorScriptArgument1 * 16) | (gActorScriptArgument3 >> 4)) * 8;
    offset_z = (((s8)gActorScriptArgument2 * 16) | (gActorScriptArgument3 & 15)) * 8;
    if (mode == 0) {
        angle = (u8)(gActors[gActorCurrent->scriptTarget].facingAngle >> 8) - 0x40;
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

void actor_script_skip_by_target_animation_time(void) {
    f32 animationTime;
    AnimationPlayback *state;

    state = *(AnimationPlayback **)((u8 *)&gFirstActorAnimation + gActorCurrent->scriptTarget * 0x32C);
    animationTime = state->animationTime;
    if (((gActorScriptArgument2 == 0) && (animationTime < (f32)(u32)gActorScriptArgument1)) ||
        ((gActorScriptArgument2 == 1) && ((f32)(u32)gActorScriptArgument1 < animationTime))) {
        actor_script_skip_to(gActorScriptArgument0);
    }
}
void actor_script_set_state(void) {
    gActorCurrent->scriptState = gActorScriptArgument0;
}
void actor_script_skip_by_state(void) {
    u32 mode = gActorScriptArgument2;

    if (((mode == 0) && (gActorCurrent->scriptState == gActorScriptArgument1)) ||
         ((mode == 1) && (gActorCurrent->scriptState != gActorScriptArgument1))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void actor_script_skip_by_target_state(void) {
    if (gActorScriptArgument3 != 0) {
        if (gActorCurrent->scriptTarget == 0) {
            actor_script_skip_to((s32) gActorScriptArgument0);
        }
    } else if (((gActorScriptArgument2 == 0) &&
                (gActorScriptArgument1 == *(&gFirstActorScriptState + (gActorCurrent->scriptTarget * 0x32C)))) ||
               ((gActorScriptArgument2 == 1) &&
                (gActorScriptArgument1 != *(&gFirstActorScriptState + (gActorCurrent->scriptTarget * 0x32C))))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void actor_script_copy_target_animation_time(void) {
    AnimationPlayback *target;
    AnimationPlayback *animation;

    animation = gActorCurrent->animation;
    target = *(AnimationPlayback **)((u8 *)&gFirstActorAnimation + (gActorCurrent->scriptTarget * 0x32C));
    animation->animationTime = target->animationTime;
    animation->previousAnimationTime = target->previousAnimationTime;
}

s32 actor_script_test_value(s32 actorIndex) {
    s32 value;

    // RULE-EXCEPTION: uninitialised read, an out-of-range gActorScriptArgument2 skips the switch (0x15078A74 beqz $at,.L15078F58) and the comparison still loads value's home (0x15078F60 lw $a2,0x24($sp)), which only the cases store; value = 0 scores 7381 and a default case 7750
    switch (gActorScriptArgument2) {
    case 0:
        value = gActors[actorIndex].xz_velocity;
        break;
    case 1:
        value = gActors[actorIndex].unk2E4.w;
        break;
    case 2:
        value = gActors[actorIndex].unk2E8;
        break;
    case 3:
        value = gActors[actorIndex].unk2EC;
        break;
    case 4:
        value = gActors[actorIndex].y_position;
        break;
    case 5:
        value = gActors[actorIndex].stickSpeed;
        break;
    case 6: {
        f32 dx;
        f32 dz;
        u8 heading;
        Actor *other;
        s32 difference;

        other = &gActors[actorIndex];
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
        value = gActors[actorIndex].carriedActor;
        break;
    case 8:
        value = gActors[actorIndex].stunned;
        break;
    case 9: {
        ActorScriptExtension *extension;

        extension = (ActorScriptExtension *)gActors[actorIndex].extension;
        value = 0;
        if (extension->drunkenness != 0 && extension->hangover != 0) {
            value = 2;
        }
        break;
    }
    case 10:
        value = gActors[actorIndex].heightAboveGround;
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
        value = gActorScriptCheatMode;
        break;
    case 15:
        value = gActors[gActorCurrent->scriptTarget].id;
        break;
    case 16:
        value = gActors[actorIndex].health;
        break;
    case 17:
        value = gActors[gActorCurrent->scriptTarget].scriptKey;
        break;
    case 18:
        value = gActors[actorIndex].disable_run;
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
s32 actor_script_test_value(s32);

void actor_script_skip_if_player_value(void) {
    if (actor_script_test_value(0U) != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
s32 actor_script_test_value(s32);                              /* extern */
s32 actor_find_script_command(s32, s32);                         /* extern */

void actor_script_jump_if_player_value(void) {
    if (actor_script_test_value(0U) != 0) {
        gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorScriptArgument0);
        gActorCurrent->scriptCommand -= 1;
    }
}

void actor_script_skip_if_value(void) {
    if (actor_script_test_value(gDebugActorIndex) != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
s32 actor_find_script_command(s32, s32);

void actor_script_jump_if_value(void) {
    if (actor_script_test_value(gDebugActorIndex) != 0) {
        gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorScriptArgument0);
        gActorCurrent->scriptCommand -= 1;
    }
}
void actor_script_skip_if_coordinate_below(void) {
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

void actor_script_take_hit_from_zone(void) {
    f32 zoneX;
    f32 zoneZ;
    s32 heading;
    s32 hitAngle;

    zoneX = gZones[gActorCurrent->scriptState].x;
    zoneZ = gZones[gActorCurrent->scriptState].z;
    heading = math_heading(gActorCurrent->x_position - zoneX, zoneZ - gActorCurrent->z_position, 0);
    hitAngle = heading & 0xFFFF;
    if (heading == 0) {
        hitAngle = 1;
    }
    actor_take_hit(gActorCurrent, gActorScriptArgument0, hitAngle, -1);
    gActorCurrent->scriptCommand -= 1;
    gActorCurrent->scriptTimer = 1;
}
void actor_script_set_script_key(void) {
    gActorCurrent->scriptKey = gActorScriptArgument0;
}
void actor_script_set_look_mode(void) {
    gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags & 0xFFF8);
    gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags | gActorScriptArgument0);
}
void actor_script_set_found_actor_script(void) {
    Actor *target;
    u32 selection;

    selection = gActorCurrent->unkA8;
    if (selection != 0) {
        target = &gActors[selection & 0x7F];
        target->scriptCommand = 0;
        target->scriptKey = (u8) gActorScriptArgument0;
    }
}
/* Raw callee sign-extends arg1 to 16 bits and returns its result in v0. */
extern s32 actor_control_attached_effects(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void actor_script_control_attached_effects(void) {
    s32 kind;
    s32 command;
    s32 value;

    kind = gActorScriptArgument0;
    command = gActorScriptArgument1;
    value = gActorScriptArgument2;
    actor_control_attached_effects(gActorCurrent, kind, command, value);
}
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);

void actor_script_place_path_point_near_player(void) {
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
    math_heading_offset(angle, 550.0f, 0.0f, &offset_x, &offset_z, &offset_y);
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

void actor_script_jump_at_target(void) {
    f32 distance;
    f32 jumpTicks;

    distance = actor_distance_xz(gActorCurrent, &gActors[gActorCurrent->scriptTarget]);
    gActorCurrent->stickSpeed = (f32) gActorCurrent->xz_velocity;
    jumpTicks = 2.0f * (distance / gActorCurrent->stickSpeed);
    gActorCurrent->y_velocity = (f32) (gActorCurrent->gravity * jumpTicks * 0.5f);
    gActorCurrent->y_velocity +=
        2.0f * ((*(f32 *) ((u8 *) &gFirstActorY + gActorCurrent->scriptTarget * 0x32C) -
                gActorCurrent->y_position) / jumpTicks);
}
void actor_script_set_script_of_actor(void) {
    s32 index;
    Actor *state;

    index = actor_find_index_by_id(gActorScriptArgument0);
    if (index != -1) {
        state = &gActors[index];
        state->scriptKey = gActorScriptArgument1;
        state->scriptCommand = 0;
        state->pendingStunScriptKey = 0;
    }
}

void actor_script_skip_if_actor_stunned(void) {
    s32 index;

    index = actor_find_index_by_id(gActorScriptArgument0);
    if (gActorScriptArgument2 != 0) {
        if (index != -1) {
            gFirstActorImmune[index * 0x32C] = gActorScriptArgument1;
        }
    } else if (index != -1 && (&gFirstActorStunned)[index * 0x32C] != 0) {
        actor_script_skip_to(gActorScriptArgument1);
    }
}
void actor_script_place_fire_imp(void) {
    s16 offsetX;
    s16 offsetZ;

    if (gActorScriptArgument2 != 0) {
        gActorCurrent->id = 0xFF;
        return;
    }
    gActorCurrent->id = 0x3A;
    offsetX = (random_u32() % 500U) - 250;
    offsetZ = (random_u32() % 500U) - 250;
    gActorCurrent->x_position = (f32) (gSpawnPaths[gActorCurrent->spawnIndex]->x + offsetX);
    gActorCurrent->z_position = (f32) (gSpawnPaths[gActorCurrent->spawnIndex]->z + offsetZ);
}
/* Call context: actor_script_begin_move: unique active project prototype */

void actor_script_begin_move_at_player_speed(void) {
    s32 speed;

    speed = (s32) (*(f32 *)&gFirstActorXzVelocity + (f32) (s8) gActorScriptArgument2);
    if (speed < (s32) gActorScriptArgument1) {
        speed = (s32) gActorScriptArgument1;
    } else if (speed >= 0xFB) {
        speed = 0xFA;
    }
    gActorScriptArgument2 = (u8) speed;
    actor_script_begin_move();
}
void actor_script_skip_by_path_point_distance(void);

void actor_script_skip_by_current_path_point_distance(void) {
    gActorScriptArgument1 = gActorCurrent->pathPointIndex;
    actor_script_skip_by_path_point_distance();
}
void actor_set_timed_expression(Actor *, u8, u8, s32, s32);

void actor_script_set_expression(void) {
    s32 value;

    value = (gActorScriptArgument1 << 16) + gActorScriptArgument2;
    if ((value &= 0xFFFF) == 0) {
        value = 0xFFFF;
    }
    actor_set_timed_expression(gActorCurrent, gActorScriptArgument0, gActorScriptArgument3, value, 0);
}
/* Call context: actor_set_default_expression: unique active project prototype */
void actor_set_default_expression(Actor *, s32);

void actor_script_set_default_expression(void) {
    actor_set_default_expression(gActorCurrent, (s32) gActorScriptArgument0);
}
void actor_script_play_random_sound(void) {
    s32 sound;

    sound = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
    if (gActorScriptArgument2 != 0) {
        sound += random_u32(sound) % (u8) gActorScriptArgument2;
    }
    actor_play_sound(sound, gActorCurrent);
}
void actor_script_set_fall_action(void) {
    gActorCurrent->fallAction = gActorScriptArgument0;
    gActorCurrent->fallActionHeight = gActorScriptArgument1;
}

void actor_script_set_respawn_delay(void) {
    gSpawnDelays[gActorCurrent->spawnIndex] = (gActorScriptArgument0 << 8) + gActorScriptArgument1;
}

/* Call context: math_heading: unique active declaration in the allowed source */
u16 math_heading(f32, f32, s32);

s32 actor_script_heading_to_path_start(s32 actorIndex) {
    GameSpatialPoint *path;
    Actor *actor;

    path = gSpawnPaths[gActorCurrent->spawnIndex];
    actor = &gActors[actorIndex];
    return math_heading((f32)path->x - actor->x_position,
                  actor->z_position - (f32)path->z,
                  0);
}

void actor_script_change_value(void) {
    s32 index;
    s32 *counter;

    switch (gActorScriptArgument1) {
    case 0:
    case 1:
        index = gDebugActorIndex;
        break;
    default:
        index = actor_find_index_by_id(gActorScriptArgument1 - 2);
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
            gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorCurrent->scriptKey);
            gActorCurrent->scriptTimer = 0;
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

        angle = actor_script_heading_to_path_start(gActorCurrent->scriptTarget);
        if ((actor_script_heading_to_path_start(gDebugActorIndex) - angle) & 0x8000) {
            gActorCurrent->pathStep = gActorScriptArgument0;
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

void actor_script_set_time_scale(void) {
    gActorCurrent->timeScale = gActorScriptTimeScales[gActorScriptArgument0];
}
void actor_script_set_hit_action(void) {
    gActorCurrent->hitActionOverride = gActorScriptArgument0;
}
void actor_script_set_flight(void) {
    unsigned tmp0 = gActorScriptArgument0;
    unsigned tmp1 = gActorScriptArgument1 & 0xFFu;

    gActorCurrent->unk224 = (tmp0 << 8) | tmp1;
    gActorCurrent->unk22B = gActorScriptArgument2;
    gActorCurrent->unk226 = gActorScriptArgument3;
}

void actor_script_run_with_player(void) {
    s16 speed;

    if ((gActors[0].parentIndexPlusOne == 0) ||
        (gActors[0].stickSpeed < 5.0f)) {
        gActorCurrent->scriptKey = gActorScriptArgument1;
        gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorCurrent->scriptKey);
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
    actor_script_charge_target();
    gActorCurrent->movementControl |= 0x40;
}
void actor_script_set_path_point_coordinate(void) {
    s32 value;

    value = ((s8)gActorScriptArgument2 << 8) | gActorScriptArgument3;
    (&gSpawnPaths[gActorCurrent->spawnIndex][gActorScriptArgument0 + 1].x)[gActorScriptArgument1] =
        value;
}

void actor_script_match_player_speed(void) {
    s32 speed;
    s32 bound;

    speed = (s32) (*(f32 *) &gFirstActorXzVelocity + (f32) (s8) gActorScriptArgument2);
    bound = gActorScriptArgument1;
    if (speed < bound) {
        speed = bound;
    } else {
        bound = gActorScriptArgument0;
        if (bound < speed) {
            speed = bound;
        }
    }
    gActorCurrent->stickSpeed = (f32) speed;
    if (gActorCurrent->stickSpeed == 1.0f) {
        gActorCurrent->stickSpeed = 0.5f;
    }
}
void actor_script_stop_and_animate(void) {
    gActorCurrent->moveMode = 0;
    gActorCurrent->scriptTimer = (s16) (gActorScriptArgument0 * 0x64);
    gActorCurrent->moveFlags = (u16) (gActorCurrent->moveFlags & 0xFD);
    actor_script_set_animation();
}
void actor_script_detach_part_set(void) {
    actor_detach_parts(gActorCurrent, (s32) gActorScriptArgument0, (s32) (s8) gActorScriptArgument1);
}
/* Call context: actor_script_chase: unique active project prototype */

void actor_script_chase_random_animation(void) {
    gActorScriptArgument3 = (random_u32() % (u8) gActorScriptArgument1) + gActorScriptArgument3;
    actor_script_chase();
}
void actor_script_target_random_actor(void) {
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
        gActorCurrent->unkA8 = gActorCurrent->scriptTarget;
        gActorCurrent->scriptTarget = candidates[index];
    }
}
void actor_script_restore_target(void) {
    gActorCurrent->scriptTarget = gActorCurrent->unkA8;
}
void actor_script_set_sight_height(void) {
    gActorCurrent->sightHeight = gActorScriptArgument0;
}

s32 actor_script_read_word(void) {
    return (((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF));
}
void actor_script_show_only_parts(void) {
    s32 tmp = ((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF);
    gActorCurrent->hiddenParts = ~(tmp | 1);
}
void actor_script_show_parts(void)
{
  Actor *new_var;
  s32 tmp = ((((gActorScriptArgument0 << 16) << 8) | (((((((((((gActorScriptArgument1 & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) << 0x10)) | ((gActorScriptArgument2 << 3) << 5)) | (gActorScriptArgument3 & 0xFFu);
  new_var = (0, gActorCurrent);
  new_var->hiddenParts &= ~tmp;
}
void actor_script_hide_parts(void) {
    s32 tmp = ((((gActorScriptArgument0 << 12) << 12) | ((gActorScriptArgument1 << 8) << 8)) | ((gActorScriptArgument2 << 4) << 4)) | (gActorScriptArgument3 & 0xFF);
    gActorCurrent->hiddenParts |= tmp;
}
void actor_script_set_path_direction(void) {
    s32 nextPoint;
    s8 step;
    s32 pointCount;

    if (gActorScriptArgument0 == 0) {
        gActorCurrent->pathStep = gActorScriptArgument1;
        return;
    }
    if (gActorScriptArgument0 == 1) {
        gActorCurrent->pathStep = (u8) -gActorCurrent->pathStep;
        return;
    }
    if (gActorScriptArgument0 == 2) {
        pointCount = gActorScriptArgument2 ? gActorScriptArgument2 : gSpawnPathLengths[gActorCurrent->spawnIndex] - 1;
        gActorCurrent->pathStep = -gActorCurrent->pathStep;
        step = gActorCurrent->pathStep;
        nextPoint = gActorCurrent->pathPointIndex + step;
        if (step > 0) {
            nextPoint += gActorScriptArgument3;
        } else {
            nextPoint -= gActorScriptArgument3;
        }
        if (nextPoint >= (s32) pointCount) {
            nextPoint -= pointCount;
        } else if (nextPoint < 0) {
            nextPoint += pointCount;
        }
        gActorCurrent->pathPointIndex = (u8) nextPoint;
    }
}
/* Call context: math_heading: unique active declaration in the allowed source */

void actor_script_skip_by_heading(void) {
    Actor *other;
    Actor *state;
    u16 angle;

    state = gActorCurrent;
    angle = state->scriptTarget;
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

u16 actor_script_get_pad_buttons(s32 controller) {
    return gControllerPads[controller].button;
}
void actor_script_skip_if_buttons(void) {
    s32 flags;
    u16 mask;

    flags = actor_script_get_pad_buttons(gActorScriptArgument0);
    mask = (gActorScriptArgument1 << 8) | gActorScriptArgument2;
    if (((flags & 0xFFFF) & mask) == mask) {
        actor_script_skip_to(gActorScriptArgument3);
    }
}

void actor_script_skip_if_level(void) {
    u16 value;

    value = (gActorScriptArgument1 << 8) | gActorScriptArgument2;
    if (value == gLevel) {
        actor_script_skip_to((s32)gActorScriptArgument0);
    }
}
void actor_script_set_disable_run(void) {
    gActorCurrent->disable_run = gActorScriptArgument0;
}
void actor_script_remove_attachment_set(void) {
    actor_remove_attachment_set(gActorCurrent, gActorScriptArgument0);
}
void actor_script_change_move_flags(void) {
    gActorCurrent->moveFlags = (u16) ((gActorCurrent->moveFlags & gActorScriptArgument0) | gActorScriptArgument1);
}
void actor_script_skip_if_health(void) {
    if (gActorCurrent->health == gActorScriptArgument1) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void camera_shake(Camera *arg0, s32 arg1, s32 arg2);

void actor_script_shake_camera(void) {
    camera_shake(0, (s32) gActorScriptArgument0, (s32) gActorScriptArgument1);
}

void actor_script_skip_if_player_attached(void) {
    if ((gFirstActorParentIndexPlusOne != 0) || (gMultiplayer != 0)) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}

void actor_script_skip_by_target_id(void) {
    if (gActorScriptArgument1 == *(&gFirstActorModelId + (gActorCurrent->scriptTarget * 0x32C))) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void *actor_find_by_id(u8);

void actor_script_attach_to_actor(void) {
    void *parent;

    if (gActorScriptArgument0 != 0) {
        parent = actor_find_by_id(gActorScriptArgument0);
        if (parent != 0) {
            if (gActorScriptArgument2 == 0) {
                gActorCurrent->unk101 |= 4;
            }
            if (gActorScriptArgument3 != 0) {
                gActorCurrent->unk101 |= 0x40;
            }
            gActorCurrent->parentIndexPlusOne = ((s32) ((Actor *)parent - gActors)) + 1;
            gActorCurrent->parentJoint = (s32) gActorScriptArgument1;
        }
    } else {
        gActorCurrent->parentIndexPlusOne = 0;
    }
}

void actor_script_set_angles(void) {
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
        gActorCurrent->moveAngle =
            *(u16 *)((u8 *)&gFirstActorFacingAngle + gActorCurrent->scriptTarget * 0x32C) + angle;
        break;
    case 8:
        gActorCurrent->moveAngle = gActorCurrent->facingAngle;
        break;
    }
}
void actor_script_set_path_range(void) {
    gActorCurrent->firstPathPoint = gActorScriptArgument0;
    gActorCurrent->pathPointLimit = gActorScriptArgument1;
}
void actor_script_set_turn_step(void) {
    gActorCurrent->moveTurnStep = gActorScriptArgument0;
    gActorCurrent->faceTurnStep = gActorScriptArgument0;
    gActorCurrent->moveTurnStepLow = gActorScriptArgument1;
    gActorCurrent->faceTurnStepLow = gActorScriptArgument1;
}
void actor_script_set_drop_script(void) {
    gActorCurrent->dropScriptKey = gActorScriptArgument0;
    gActorCurrent->dropHeight = gActorScriptArgument1;
}
void actor_script_set_zone_set(void) {
    gActorCurrent->zoneSetId = gActorScriptArgument0;
}
s32 actor_script_read_word(void);
void actor_script_add_movement_control(void) {
    s32 mask;

    mask = actor_script_read_word();
    gActorCurrent->movementControl |= mask;
}
void actor_script_clear_movement_control(void) {
    s32 mask;

    mask = ~actor_script_read_word();
    gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl & mask);
}
void actor_script_set_face_turn_time(void) {
    s32 previous;
    s32 current;
    s32 angleDifference;
    s32 turnStep;

    previous = gActorCurrent->facingAngle;
    current = gActorCurrent->targetAngle;
    angleDifference = current - previous;
    if (angleDifference < 0) {
        angleDifference = -angleDifference;
    }
    if (angleDifference >= 0x8001) {
        angleDifference += 0xFFFF0000;
    }
    if (angleDifference < 0) {
        angleDifference = -angleDifference;
    }
    turnStep = angleDifference / (s32) gActorScriptArgument0;
    gActorCurrent->faceTurnStep = (u8) (turnStep >> 8);
    gActorCurrent->faceTurnStepLow = turnStep & 0xFF;
}
void actor_script_set_sight_height_alt(void) {
    gActorCurrent->sightHeight = gActorScriptArgument0;
}
void actor_script_set_hit_size(void) {
    gActorCurrent->hitRadius = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitHalfHeight = (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument3);
    gActorCurrent->hitRadius = (s16) (s32) ((f32) gActorCurrent->hitRadius * gActorCurrent->xz_scale);
    gActorCurrent->hitHalfHeight = (s16) (s32) ((f32) gActorCurrent->hitHalfHeight * gActorCurrent->y_scale);
}
void actor_script_set_hit_center(void) {
    gActorCurrent->hitCenterY = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitCenterY = (s16) (s32) ((f32) gActorCurrent->hitCenterY * gActorCurrent->y_scale);
}
void actor_script_set_hit_offset(void) {
    gActorCurrent->hitSideOffset = (s16) ((gActorScriptArgument0 << 8) | gActorScriptArgument1);
    gActorCurrent->hitForwardOffset = (s16) ((gActorScriptArgument2 << 8) | gActorScriptArgument3);
    gActorCurrent->hitSideOffset = (s16) (s32) ((f32) gActorCurrent->hitSideOffset * gActorCurrent->xz_scale);
    gActorCurrent->hitForwardOffset = (s16) (s32) ((f32) gActorCurrent->hitForwardOffset * gActorCurrent->xz_scale);
}
void actor_script_face_facing_angle(void) {
    gActorCurrent->moveAngle = gActorCurrent->facingAngle;
}
void *actor_find_child(void *, s32);
void actor_fade(Actor *, u8, u8, u8, u8);
s32 actor_find_script_command(s32, s32);

void actor_script_control_child(void) {
    Actor *savedActor;
    s32 savedIndex;

    savedActor = gActorCurrent;
    savedIndex = (s32) gDebugActorIndex;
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
            gActorCurrent->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, gActorScriptArgument1);
            gActorCurrent->scriptTimer = 0;
            break;
        }
    }
    gDebugActorIndex = (u8) savedIndex;
    gActorCurrent = savedActor;
}
void actor_script_set_disable_jump(void) {
    gActorCurrent->disable_jump = gActorScriptArgument0;
}
/* Call context: actor_set_collision_radius: unique active project prototype */
/* Call context: actor_set_collision_half_height: unique active project prototype */
void actor_set_collision_radius(void *, f32);
void actor_set_collision_half_height(void *, f32);

void actor_script_set_collision_size(void) {
    s16 size;

    size = (gActorScriptArgument1 << 8) | gActorScriptArgument0;
    if (gActorScriptArgument3 == 2) {
        gActorCurrent->collisionCenterY = (s16) (s32) ((f32) size * gActorCurrent->y_scale);
        return;
    }
    if (gActorScriptArgument3 == 1) {
        actor_set_collision_half_height(gActorCurrent, (f32) size);
        return;
    }
    actor_set_collision_radius(gActorCurrent, (f32) size);
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */
void actor_event_play_channel1(s32, s32);
s32 actor_event_resolve_sound(Actor *, s32 *, s32);
s32 actor_script_read_word(void);

void actor_script_play_channel1_to_1800(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x12C, 0x708);
    }
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel1_to_3000(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x12C, 0xBB8);
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */
void actor_event_play_channel2(s32, s32);

void actor_script_play_channel2_to_1800(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x12C, 0x708);
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel2_to_3000(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x12C, 0xBB8);
    }
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel1_to_4000(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x2BC, 0xFA0);
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel2_to_4000(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x2BC, 0xFA0);
    }
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel1_to_8000(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0xBB8, 0x1F40);
    }
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel1_to_1300(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0xBE, 0x514);
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel2_to_1300(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0xBE, 0x514);
    }
}
/* Call context: actor_event_play_channel1: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel1_to_800(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x64, 0x320);
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */

void actor_script_play_channel2_to_800(void) {
    gActorEventParameter = actor_script_read_word();
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x64, 0x320);
    }
}
void actor_script_start_attack_move(void) {
    gActorCurrent->attackMoveIndexPlusOne = gActorScriptArgument0;
    gActorCurrent->attackMoveTimeLeft = (f32)(u32)gActorScriptArgument1;
}
void actor_script_skip_by_available_action(void) {
    if (gActorCurrent->extension->availableAction == gActorScriptArgument1) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32)gActorScriptArgument0);
    }
}
void actor_script_press_b(void) {
    ActorScriptExtension *extension;

    if ((gActorCurrent->disable_run == 0) && (gActorCurrent->heightAboveGround == 0.0f)) {
        if (gActorCurrent->extension->currentAction != 0) {
            gActorScriptArgument0 ^= 1;
        }
        if (gActorScriptArgument0 != 0) {
            extension = (ActorScriptExtension *)gActorCurrent->extension;
            ((ActorExtension *)extension)->pressedButtons = (u16) (((ActorExtension *)extension)->pressedButtons | 0x4000);
            gActorCurrent->extension->pressedButtonsTicks = 0;
        }
    } else {
        gActorCurrent->scriptCommand -= 1;
    }
    gActorCurrent->scriptTimer = 0x64;
}
void actor_script_wait_until_ready(void) {
    if ((gActorCurrent->disable_run != 0) || (gActorCurrent->heightAboveGround > 5.0f)) {
        gActorCurrent->scriptCommand -= 1;
        gActorCurrent->scriptTimer = 0x64;
    }
}
void actor_script_press_buttons(void) {
    s32 buttons;

    buttons = ((gActorScriptArgument0 << 8) | gActorScriptArgument1) & 0xFFFF;
    if (gActorScriptArgument3 != 0) {
        gActorCurrent->extension->pressedButtons = buttons;
        gActorCurrent->extension->pressedButtonsTicks = gActorScriptArgument2;
        return;
    }
    gActorCurrent->extension->heldButtons = buttons;
    gActorCurrent->extension->heldButtonsTicks = gActorScriptArgument2;
}
void actor_script_zigzag(void) {
    actor_script_begin_move();
    gActorCurrent->moveMode = 0x11;
}
void actor_script_skip_by_target_down(void) {
    Actor *target;

    target = &gActors[gActorCurrent->scriptTarget];
    if ((target->stunned != 0) || (target->health == 0)) {
        gActorScriptArgument1 ^= 1;
    }
    if (gActorScriptArgument1 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
typedef void (*ActorScriptCallback)(s32);

void actor_script_run_callback(void) {
    Actor *savedActor;
    s32 savedIndex;
    u8 selector;
    ActorScriptCallback callback;

    selector = gActorScriptArgument0;
    callback = gActorCallbacks[selector];
    if (callback != 0) {
        savedActor = gActorCurrent;
        savedIndex = gDebugActorIndex;
        callback(selector);
        gActorCurrent = savedActor;
        gDebugActorIndex = savedIndex;
    }
}
void actor_script_skip_if_computer_player(void) {
    ActorExtension *extension;

    if ((gMultiplayer != 0) && ((gActorScriptArgument1 != 0) || ((extension = gActorCurrent->extension, (extension != 0)) && (extension->computerControlled != 0)))) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void actor_script_set_float_weight(void) {
    gActorCurrent->floatWeight = gActorScriptArgument0;
}
void actor_script_skip_by_path_point_value(void) {
    Actor *actor;
    s32 parentIndexPlusOne;

    parentIndexPlusOne = gActorCurrent->parentIndexPlusOne;
    actor = gActorCurrent;
    if (parentIndexPlusOne != 0) {
        actor = (Actor *) ((parentIndexPlusOne * 0x32C - 0x32C) + (u8 *)gActors);
    }
    if (gActorScriptArgument1 == gSpawnPaths[actor->spawnIndex][actor->pathPointIndex + gActorScriptArgument3].unk_6) {
        gActorScriptArgument2 ^= 1;
    }
    if (gActorScriptArgument2 != 0) {
        actor_script_skip_to((s32) gActorScriptArgument0);
    }
}
void actor_play_voice_sound();

void actor_script_play_random_voice(void) {
    u16 value;

    value = (gActorScriptArgument2 << 8) | gActorScriptArgument3;
    if (gActorScriptArgument0 != 0) {
        value += random_u32() % gActorScriptArgument0;
    }
    actor_play_voice_sound(value, gActorCurrent);
}
s32 actor_script_read_word();                                /* extern */

void actor_script_set_hit_voice(void) {
    gActorCurrent->hitVoice = actor_script_read_word();
}
void actor_script_set_impact_sound(void) {
    gActorCurrent->impactSound = actor_script_read_word();
}
void actor_script_noop_108(void) {
}
typedef struct ActorScriptEntry {
    u8 *bytecode;
    u8 key;
    u8 unk_5[3];
} ActorScriptEntry;

extern ActorScriptEntry gActorFallbackScriptEntries[];

s32 actor_find_script_command(s32 arg0, s32 scriptKey) {
    AnimationRoute *routes;
    ActorScriptEntry *entries;
    s32 index;

    routes = gModelAnimationRoutes[gActorCurrent->id];
    if (routes == NULL) {
        return (s32)gActorDefaultScript;
    }
    entries = ((ModelRouteHeader *)routes - 1)->entries;
    if (entries == NULL) {
        return (s32)gActorDefaultScript;
    }
    for (index = 0; scriptKey != entries[index].key; index++) {
        if (entries[index].bytecode == 0) {
            index = 0;
            entries = gActorFallbackScriptEntries;
            while (scriptKey != entries[index].key) {
                if (entries[index].bytecode == 0) {
                    for (;;) {
                    }
                }
                index++;
            }
            return (s32)entries[index].bytecode;
        }
    }
    return (s32)entries[index].bytecode;
}

typedef struct ActorScriptState {
    u8 unk_0[0xF4];
    s32 flags;
    u8 unk_F8[0x120];
    u8 *command;
    u16 timer;
    u8 unk_21E[0x14];
    u8 script;
} ActorScriptState;

void actor_script_run(ActorScriptState *state) {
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
            gActorScriptCommands[*state->command]();
            state->command += 5;
        }
    }
}

void actor_script_choose_path_node(void);
void actor_script_change_value(void);

/*
 * This unit's .data from 0x80086730 (partial), in address order: the script
 * command handlers actor_script_run dispatches by opcode, and the default script
 * table actor_find_script_command searches.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gActorScriptCommands[])(void) = {
    actor_script_shared_noop, actor_script_begin_move, actor_script_set_sight_script, actor_script_skip_if_level,
    actor_script_skip_if_buttons, actor_script_set_disable_run, actor_script_set_y_velocity, actor_script_chase,
    actor_script_jump_to_script, actor_script_flee, actor_script_set_wide_sight_script, actor_script_skip_randomly,
    actor_script_set_near_script, actor_script_charge_target, actor_script_play_random_voice, actor_script_set_hop,
    actor_script_jump_to_path_point, actor_script_orbit_path_point, actor_script_set_hit_voice,
        actor_script_orbit_target,
    actor_script_set_hit_size, actor_script_remove_attachment_set, actor_script_skip_if_health, actor_script_shake_camera,
    actor_script_play_sound_on_channel, actor_script_fade_music_pair, actor_script_skip_if_player_attached,
        actor_script_set_angles,
    actor_script_set_path_range, actor_script_set_turn_step, actor_script_skip_by_heading, actor_script_set_hit_center,
    actor_script_keep_beside_target, actor_script_skip_if_no_hit, actor_script_change_animation_rate, actor_script_intercept,
    actor_script_begin_move_flag_2, NULL, actor_script_forward_chase, actor_script_create_triple_strip,
    actor_script_set_drop_script, actor_script_set_zone_set, actor_script_skip_by_target_id, actor_script_set_face_turn_time,
    actor_script_set_near_range, actor_script_set_stun_end_key,
    actor_script_set_sight_height_alt, actor_script_set_hit_rule_set,
    actor_script_set_sight_delay, actor_script_set_turn_steps, actor_script_set_hit_offset, actor_script_set_immune,
    actor_script_face_facing_angle, actor_script_control_child, actor_script_raise, actor_script_skip_if_coordinate_below,
    actor_script_set_disable_jump, actor_script_play_channel1_to_1800, actor_script_play_channel1_to_3000, actor_script_play_channel2_to_1800,
    actor_script_play_channel2_to_3000, actor_script_noop_61, actor_script_play_channel1_to_4000,
        actor_script_play_channel2_to_4000,
    actor_script_play_channel1_to_8000, actor_script_add_no_shove_flags, actor_script_set_collision_size, actor_script_set_sharp_turn_script,
    actor_script_skip_by_path_point_value, actor_script_wait_for_ground, actor_script_noop_70,
        actor_script_control_flame_jet,
    actor_script_start_attack_move, actor_script_set_impact_sound, actor_script_skip_if_behind_target, actor_script_find_target,
    actor_script_target_found_actor, actor_script_set_draw_type, actor_script_begin_move, actor_script_fade_out,
    actor_script_face_target_angle, actor_script_go_to_actor_id, actor_script_add_movement_control, actor_script_clear_movement_control,
    actor_script_remove, actor_script_set_xz_velocity, actor_script_set_scale, actor_script_zigzag,
    actor_script_set_interaction_state, actor_script_play_channel1_to_1300, actor_script_play_channel2_to_1300, actor_script_play_channel1_to_800,
    actor_script_begin_move, actor_script_play_channel2_to_800, actor_script_patrol_to_path_point, actor_script_skip_by_target_down,
    actor_script_begin_move, actor_script_skip_if_computer_player, actor_script_fade, actor_script_detach_parts,
    actor_script_clear_no_shove_flags, actor_script_change_move_flags, actor_script_go_to_path_point, actor_script_set_movement_rates,
    actor_script_next_path_point, actor_script_go_to_path_point_mode_11, actor_script_skip_if_near,
        actor_script_go_to_player,
    actor_script_noop_108, actor_script_move_unless_at_point, actor_script_play_sound_with_volume, actor_script_patrol,
    actor_script_set_blend_and_move_flags, actor_script_noop_113, actor_script_skip_by_available_action,
        actor_script_press_b,
    actor_script_wait_until_ready, actor_script_hop_randomly, actor_script_press_buttons, actor_script_remove_time_1000,
    actor_script_set_root_offset, actor_script_scatter, actor_script_clear_task_attributes, actor_script_skip_if_target_slower,
    actor_script_set_death_action, actor_script_set_float_weight, actor_script_go_to_target, actor_script_set_health,
    actor_script_jump_at_target, actor_script_set_script_of_actor, actor_script_skip_if_actor_stunned,
        actor_script_shared_noop,
    actor_script_target_random_actor, actor_script_restore_target, actor_script_set_path_direction,
        actor_script_shared_noop,
    actor_script_shared_noop, actor_script_shared_noop, actor_script_set_hit_rules, actor_script_shared_noop,
    actor_script_set_orbit, actor_script_set_landed_on_script, actor_script_play_sound, actor_script_set_sight_range,
    actor_script_skip_by_previous_path_point, actor_script_move_timed, actor_script_choose_target, actor_script_skip_by_path_point,
    actor_script_add_task_attributes, actor_script_set_script_by_id, actor_script_set_path_point, NULL,
    actor_script_play_voice, actor_script_place_at_path_point, actor_script_set_hit_player_script, actor_script_set_max_turn_step_change,
    actor_script_set_turn_animation, actor_script_turn_to_path_point, actor_script_skip_if_any_near, actor_script_skip_if_target_gone,
    actor_script_seek_actor, actor_script_skip_by_path_point_distance, actor_script_set_arrival_distance, NULL,
    actor_script_skip_by_unique_id, actor_script_target_actor_id, actor_script_skip_by_target_distance, actor_script_skip,
    actor_script_set_path_point_from_target, actor_script_skip_by_target_animation_time, actor_script_set_state, actor_script_skip_by_state,
    actor_script_skip_by_target_state, actor_script_copy_target_animation_time, actor_script_skip_if_player_value, actor_script_take_hit_from_zone,
    actor_script_set_script_key, actor_script_set_look_mode, actor_script_control_attached_effects,
        actor_script_jump_if_player_value,
    actor_script_place_path_point_near_player, actor_script_begin_move_at_player_speed, actor_script_skip_by_current_path_point_distance, actor_script_set_expression,
    actor_script_set_default_expression, actor_script_skip_if_value, actor_script_play_random_sound,
        actor_script_place_fire_imp,
    actor_script_set_found_actor_script, actor_script_set_representation_override, actor_script_set_fall_action, actor_script_set_respawn_delay,
    actor_script_change_value, actor_script_set_time_scale, actor_script_set_hit_action, actor_script_set_flight,
    actor_script_run_with_player, actor_script_set_path_point_coordinate, actor_script_match_player_speed,
        actor_script_stop_and_animate,
    actor_script_jump_if_value, actor_script_fly_at_target, actor_script_detach_part_set, actor_script_chase_outside_area,
    actor_script_chase_random_animation, actor_script_set_sight_height, actor_script_show_only_parts, actor_script_show_parts,
    actor_script_hide_parts, actor_script_attach_to_actor, actor_script_choose_path_node, actor_script_skip_at_goal_node,
    actor_script_set_hidden, actor_script_run_callback,
};
/* Key 1 and 0xFA both select the script gActorDefaultScript; a NULL bytecode pointer ends the table. */
ActorScriptEntry gActorFallbackScriptEntries[] = {
    { (u8 *)gActorDefaultScript, 1 },
    { (u8 *)gActorDefaultScript, 0xFA },
    { NULL, 0 },
};
