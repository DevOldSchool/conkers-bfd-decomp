#include "types.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/respawn_points_and_stats.c
 * Boundary evidence: docs/evidence/boundaries/game/game_object_seams.md
 */

typedef struct RespawnActorExtension {
    u8 unk_0[0x23];
    u8 doorWalkTimer;
    u8 unk_24[0x54];
    u8 unk_78;
    u8 unk_79[0x9B];
    s16 height;
    s16 width;
    s16 depth;
    u8 unk_11A;
    u8 respawnIndex;
    u8 unk_11C[0x7F];
    u8 unk_19B;
    u8 unk_19C[0x14];
    s8 lastTeamRespawnIndex;
} RespawnActorExtension;

f32 random_fraction(void);
f32 cosf(f32);
f32 sinf(f32);

s32 respawn_choose_point(s32 actorIndex, s32 pointIndex, s32 arg2, s16 *arg3, f32 *arg4, u8 *arg5, u8 *arg6,
                         s32 *arg7, s32 *arg8, s32 arg9, s32 *arg10) {
    s32 update;
    s32 mask;
    f32 dx;
    s32 team;
    s32 best;
    s32 j;
    f32 minDist;
    f32 bestDist;
    RespawnActorExtension *inner;
    s32 spawn;

    update = 1;
    if (gLevel == LEVEL_WMP_BEACH) {
        update = 0;
        gRespawnAfterDeath = 0;
    }
    if (gMultiplayer != 0 && gMenuState->rules == 0 && gMatchTimeLimitMinutes != 0) {
        update = 0;
    }
    if (actorIndex != 0xFF) {
        if (pointIndex == -1) {
            pointIndex = ((RespawnActorExtension *)gActors[actorIndex].extension)->respawnIndex;
        }
        if (update != 0) {
            ((RespawnActorExtension *)gActors[actorIndex].extension)->respawnIndex = 0;
        }
    }
    pointIndex &= 0xFFF;
    if (pointIndex >= gRespawnPointCount || pointIndex < 0) {
        pointIndex = 0;
    }
    if (gRespawnPoints != NULL) {
        if (gMultiplayer != 0 && gRespawnAfterDeath != 0) {
            s32 count;
            s32 lastTeamRespawnIndex;
            s32 player;
            f32 dz;
            f32 r;
            u8 candidates[24];

            team = gActors[actorIndex].team;
            inner = (RespawnActorExtension *)gActors[actorIndex].extension;
            count = 0;
            best = 0;
            if (team == 0) {
                mask = gRespawnMaskFirstTeam;
            } else {
                mask = gRespawnMaskOtherTeams;
            }
            for (spawn = 0; spawn < gRespawnPointCount; spawn++) {
                if ((1 << spawn) & mask) {
                    candidates[count++] = spawn;
                }
            }
            bestDist = 0.0f;
            lastTeamRespawnIndex = inner->lastTeamRespawnIndex;
            for (j = 0; j < count; j++) {
                if (lastTeamRespawnIndex != candidates[j]) {
                    minDist = 100000000.0f;
                    for (player = 0; player < gPlayerCountWithBots; player++) {
                        if (team != gActors[player].team) {
                            dx = gActors[player].x_position - gRespawnPoints[candidates[j]].x;
                            dz = gActors[player].z_position - gRespawnPoints[candidates[j]].z;
                            dx = dx * dx + dz * dz;
                            if (dx < minDist) {
                                minDist = dx;
                            }
                        }
                    }
                    r = random_fraction() * 500.0f;
                    minDist += r * r;
                    if (bestDist < minDist) {
                        best = j;
                        bestDist = minDist;
                    }
                }
            }
            inner = (RespawnActorExtension *)gActors[actorIndex].extension;
            if (gMenuState->rules != 0 || gMatchTimeLimitMinutes == 0) {
                pointIndex = candidates[best];
            }
            inner->lastTeamRespawnIndex = pointIndex;
            arg2 = 0;
        }
        spawn = pointIndex;
        if (arg2 != 0 && gRespawnPoints[pointIndex].alternateSpawn != 0) {
            spawn = gRespawnPoints[pointIndex].alternateSpawn;
            if (spawn == -1 || spawn >= gRespawnPointCount) {
                spawn = pointIndex;
            }
            if (arg10 != NULL) {
                if (gRespawnPoints[spawn].unk_15 >= 0) {
                    *arg10 = 0;
                } else if (gRespawnPoints[spawn].unk_15 == -1) {
                    *arg10 = 0;
                } else {
                    *arg10 = 1;
                }
            }
        } else if (arg2 != 0 && gRespawnPoints[pointIndex].alternateSpawn == 0) {
            gWipeOpenControl = 2;
        }
        arg4[0] = gRespawnPoints[spawn].cameraX;
        arg4[1] = gRespawnPoints[spawn].cameraY;
        arg4[2] = gRespawnPoints[spawn].cameraZ;
        arg3[0] = gRespawnPoints[spawn].x;
        arg3[1] = gRespawnPoints[spawn].y;
        arg3[2] = gRespawnPoints[spawn].z;
        *arg5 = gRespawnPoints[spawn].pitch;
        *arg6 = gRespawnPoints[spawn].heading;
        *arg7 = gRespawnPoints[spawn].unk_14;
        // RULE-EXCEPTION: constant index, the reference keeps &gMultiplayer in $t1 (lui/addiu at 0x15084DAC, reloaded at 0x150850E4; lbu 0($t1) at 0x15084DB4, 0x15084EB4, 0x150852C0); with arg3[0] below it is rebuilt with lui/lbu at each of the three reads (745; 30 is the relocation-only baseline)
        j = 0;
        *arg8 =gRespawnPoints[spawn].unk_15;
        if (gMultiplayer != 0 && gRespawnAfterDeath == 0) {
            f32 angle;
            f32 dist;
            f32 offset;

            angle = *arg6 * 3.1415927f * 0.0078125f;
            dist = random_fraction() * 80.0f - 40.0f;
            offset = sinf(angle) * dist;
            arg3[j] += offset;
            offset = cosf(angle) * dist;
            arg3[2] += offset;
        }
        if (actorIndex != 0xFF && update != 0) {
            ((RespawnActorExtension *)gActors[actorIndex].extension)->respawnIndex = pointIndex;
        }
        return 0;
    }
    return 1;
}
void actor_set_respawn_index(Actor *actor, s32 index) {
    ((RespawnActorExtension *)actor->extension)->respawnIndex = index;
}
u8 actor_get_respawn_index(Actor *actor) {
    return ((RespawnActorExtension *)actor->extension)->respawnIndex;
}
f32 actor_run_animation_events(void *, f32, u8);
void actor_get_size(void *, s16 *, s16 *, s16 *);
void actor_collide_with_actors(u8 *, s32);
void camera_place_at(void *, void *, Vec3f *);
void effect_send_event_to_all(s32, u8);

void player_place_at_respawn(Actor *actor, s32 pointIndex, s32 arg2) {
    s16 position[3];
    Vec3f spawn;
    u8 pitch;
    u8 facing;
    s32 doorWalkTicks;
    s32 kind;
    void *previous;
    s32 previousIndex;
    struct {
        Actor *object;
        u8 kind;
    } descriptor;

    respawn_choose_point(actor->playerIndex, pointIndex, gRespawnAfterDeath, position, &spawn.x, &pitch, &facing,
                         &kind, &doorWalkTicks, arg2, NULL);
    previous = gActorCurrent;
    previousIndex = gDebugActorIndex;
    gActorCurrent = actor;
    gDebugActorIndex = actor - gActors;
    actor_run_animation_events(actor, 800.0f, 1);
    gActorCurrent = previous;
    gDebugActorIndex = previousIndex;
    actor->x_position = position[0];
    actor->y_position = position[1];
    actor->z_position = position[2];
    actor->old_x_position = actor->x_position;
    actor->old_y_position = actor->y_position;
    actor->old_z_position = actor->z_position;
    actor->moveAngle = actor->targetAngle = actor->facingAngle = facing << 8;
    // RULE-EXCEPTION: compiler-deleted store, the reference stores +0x40 once (swc1 at 0x15085588) and afterwards keeps y in $f0 and 0.0 in $f2 (lwc1 at 0x15085600, mtc1 at 0x150855FC); the single-expression form (f32)(s16)(actor->facingAngle + 0x4000) * 0.0054931640625f swaps the two registers (probe 1270)
    actor->yaw = (s16)(actor->facingAngle + 0x4000);
    actor->yaw *= 0.0054931640625f;
    actor->pitch = (pitch * 360) >> 8;
    while (actor->pitch > 180.0f) {
        actor->pitch -= 360.0f;
    }
    actor->heightAboveGround = 0.0f;
    actor->groundY = actor->y_position;
    if (actor->extension != NULL) {
        actor_get_size(actor, &((RespawnActorExtension *)actor->extension)->height,
                       &((RespawnActorExtension *)actor->extension)->width,
                       &((RespawnActorExtension *)actor->extension)->depth);
    }
    actor->fallStartY = actor->y_position;
    actor->lookAndAnimationFlags &= ~0x10;
    actor->moveFlags |= 0x200;
    actor->extraVelocityX = 0.0f;
    actor->extraVelocityZ = 0.0f;
    actor->extraVelocity2X = 0.0f;
    actor->extraVelocity2Z = 0.0f;
    if (actor->playerIndex != 0xFF) {
        ((RespawnActorExtension *)actor->extension)->doorWalkTimer = doorWalkTicks;
        if (gMultiplayer != 0 && gRespawnAfterDeath != 0) {
            actor_collide_with_actors((u8 *)actor, actor - gActors);
        }
        if (actor->extension->currentAction == 0 && actor->extension->grenadeThrowStage != 4 && actor->extension->grenadeThrowStage != 7) {
            actor->counter5 = 0;
        }
    } else {
        actor->counter5 = 0;
    }
    if (actor->camera != NULL) {
        camera_place_at(actor->camera, actor, &spawn);
    }
    descriptor.object = actor;
    descriptor.kind = actor->unique_id;
    effect_send_event_to_all((s32)&descriptor, 4);
}

/* Takes s16 player and selector and a full-word value: the prologue narrows a0/a1
 * (sll/sra at 0x15085714..0x15085724) but never a2, which cases 0/1/9 store as a word
 * (0x15085768, 0x15085784, 0x15085920) and cases 10/11 add or subtract as a word. */
void player_set_stat(s16 playerIndex, s16 operation, s32 value) {
    PlayerRecord *record = &gPlayerState.records[playerIndex];

    if (playerIndex >= 0xFF) {
        return;
    }
    switch (operation) {
    case 0:
        record->appearance = value;
        break;
    case 1:
        record->unk_04 = value;
        break;
    case 2:
        if (gMatchFlags & 1) {
            value = 6;
        }
        record->lives = value;
        break;
    case 3:
        record->lives += value;
        record->lives = (record->lives > 100) ? 100 : record->lives;
        break;
    case 4:
        if (!(gMatchFlags & 1)) {
            record->lives -= value;
        }
        break;
    case 5:
        record->health = value;
        break;
    case 6:
        record->health += value;
        record->health = (record->health > 99) ? 99 : record->health;
        break;
    case 7:
        record->health -= value;
        record->health = (record->health < 0) ? 0 : record->health;
        break;
    case 8:
        record->unk_0A = value;
        break;
    case 9:
        record->score = value;
        break;
    case 10:
        if (gMultiplayer == 0 || gMatchOver == 0) {
            // RULE-EXCEPTION: block, keeps sw $t9,0xC($v0) out of the jr delay slot, a nop in the reference
            // (0x15085960, 0x15085968). Direct record->score += value scores 320. Relocation alone scores 60.
            s32 *score = &record->score;

            *score += value;
        }
        break;
    case 11:
        record->score -= value;
        record->score = (record->score < 0) ? 0 : record->score;
        break;
    }
}

s32 player_get_stat(s16 playerIndex, s16 stat) {
    if (playerIndex >= 0xFF) {
        return 0;
    }
    switch (stat) {
    case 0:
        return gPlayerMask & (1 << playerIndex);
    case 1:
        return gPlayerRecords[playerIndex].appearance;
    case 2:
        return gPlayerRecords[playerIndex].unk_04;
    case 3:
        return gPlayerRecords[playerIndex].lives;
    case 4:
        return gPlayerRecords[playerIndex].health;
    case 5:
        return gPlayerRecords[playerIndex].unk_0A;
    case 6:
        return gPlayerRecords[playerIndex].score;
    }
}


void players_store_health(s16 arg0) {
    s32 i;

    if (gRespawnAfterDeath != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if ((1 << i) & arg0) {
            player_set_stat(i, 5, gActors[i].health);
        }
    }
}
