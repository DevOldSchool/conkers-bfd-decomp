#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_A9D90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void player_finish_death(Actor *arg0, s32 deathStageTicks) {
    arg0->extension->deathStage = 2;
    arg0->extension->deathStageTicks = deathStageTicks;
}
typedef struct GameA9D90Status {
    u8 pad0[0x84];
    u8 team;
    u8 pad85[0x9B];
    u8 state;
    u8 pad121;
    u8 finished;
    u8 pad123;
    s16 timer;
    s16 elapsed;
} GameA9D90Status;

void actor_fade(Actor *, u8, u8, u8, u8);
void func_1507CD0C(Actor *);
void player_lose_life(s32);
void func_1507E1D0(Actor *, f32 *, f32 *, f32 *);
s32 player_get_stat(s32, s16);
void wipe_set_center(s32, f32, f32, f32, s32);

void player_update_deaths(void) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    Actor *player;

    if (gPaused == 0) {
        player = gActors;
        for (i = 0; i < gPlayerCountWithBots; i++, player++) {
            if (player->extension == NULL) {
                continue;
            }
            if (player->extension->deathStage == 0) {
                ((GameA9D90Status *)player->extension)->elapsed = 0;
                continue;
            }
            if (player->extension->deathStage == 1) {
                continue;
            }
            if (i <= gViewLastIndex) {
                if (gMultiplayer != 0 && (gPlayersOutFading & (1 << i))) {
                    player->extension->deathStage = 2;
                    player->extension->deathStageTicks = 60;
                }
                if (player->extension->deathStage == 11) {
                    fade_start(0, 0, 0, 15, 1, i);
                    player->extension->deathStage = 12;
                    continue;
                }
                if (player->extension->deathStage == 12) {
                    if (fade_is_opaque(i) != 0) {
                        player_lose_life(i);
                    }
                    continue;
                }
                if (player->extension->deathStage == 2) {
                    if (player->extension->deathStageTicks > 0) {
                        player->extension->deathStageTicks -= gFrameTicks;
                    } else {
                        func_1507CD0C(player);
                    }
                } else if (player->extension->deathStage == 7) {
                    if (player->extension->deathStageTicks > 0) {
                        player->extension->deathStageTicks -= gFrameTicks;
                    } else {
                        player->extension->deathStage = 8;
                        actor_fade(player, 2, 0, 60, 0);
                    }
                }
                ((GameA9D90Status *)player->extension)->elapsed += gFrameTicks;
                if ((gControllerPressed[i] & 0x8000) || (gMultiplayer != 0 && player->extension->computerControlled == 0) ||
                    player_get_stat((s16)i, 3) < 2 || (player->extension->computerControlled == 1 && ((GameA9D90Status *)player->extension)->elapsed >= 181)) {
                    player->extension->respawnRequested = 1;
                }
                if (gMatchFlags & 0x80) {
                    player->extension->respawnRequested = 0;
                }
                func_1507E1D0(player, &x, &y, &z);
                wipe_set_center(0, x, y, z, i);
                if (player->extension->respawnRequested != 0 && player->extension->deathStage == 5) {
                    player->extension->deathStage = 6;
                }
                if (player->extension->deathStage == 9) {
                    player_lose_life(i);
                }
            } else if (player->extension->deathStage == 11) {
                player_lose_life(i);
                continue;
            } else if (player->extension->deathStage == 2) {
                if (player->extension->deathStageTicks > 0) {
                    player->extension->deathStageTicks -= gFrameTicks;
                } else {
                    player->extension->deathStage = 7;
                }
            } else {
                ((GameA9D90Status *)player->extension)->elapsed += gFrameTicks;
                if (player->opacity == 0xFF && ((GameA9D90Status *)player->extension)->elapsed >= 161) {
                    actor_fade(player, 2, 0, 60, 0);
                }
                if (((GameA9D90Status *)player->extension)->elapsed >= 181 && player->extension->deathStage != 10) {
                    player_lose_life(i);
                }
            }
        }
        gMatchFlags &= ~0x80;
    }
}
void wipe_start_closing(s32);

void func_1507CD0C(Actor *arg0) {
    s32 temp_a1;
    s32 temp_lo;

    temp_a1 = (s32)((u32)arg0 - (u32)gActors);
    temp_lo = temp_a1 / 812;
    arg0->extension->deathStage = 3;
    if (temp_lo <= gViewLastIndex) {
        wipe_start_closing(temp_lo);
    }
}
typedef struct GameA9D90ActorState {
    u8 pad0[0x46];
    s16 field_46;
    u8 pad48[0xD8];
    u8 field_120;
    u8 field_121;
    u8 pad122[0x8A];
    u8 field_1AC;
} GameA9D90ActorState;

void actor_drop_carried_with_flag_script(void *);
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);
void player_die(Actor *, s32);
void player_set_stat(s16, s16, s32);
f32 random_fraction(void);
void *screen_impact_marks_create(s16, f32, u8, s32);
void effect_send_event_to_all(s32, u8);

void player_die(Actor *arg0, s32 arg1) {
    s32 slot;
    s32 sound;
    s32 flag;
    s32 mode;
    s32 restart;

    if (arg0->extension != NULL) {
        slot = arg0 - gActors;
        if (slot < gPlayerCountWithBots) {
            if (arg0->extension->deathStage != 0) {
                if (arg1 != 9) {
                    return;
                }
                if (arg1 == arg0->extension->unk121) {
                    return;
                }
                restart = 1;
            } else {
                restart = 0;
            }
            arg0->extension->unk121 = arg1;
            if (gMultiplayer != 0 && restart == 0) {
                if (slot < 0x10) {
                    gPlayerDeaths[slot]++;
                }
                if ((gMatchFlags & 0x20) && arg0->team == 0) {
                    player_set_stat(1, 0xA, 1);
                }
            }
            {
                struct { void *object; u8 kind; } descriptor;

                descriptor.object = arg0;
                descriptor.kind = arg0->unique_id;
                effect_send_event_to_all((s32)&descriptor, 3);
            }
            D_800D18A9 = 0;
            sound = -1;
            flag = 0;
            mode = 0;
            if (((GameA9D90ActorState *)arg0->extension)->field_1AC != 0) {
                D_800D18A9 = 2;
            }
            switch (arg1) {
            case 11:
                sound = 0x2D4;
                break;
            case 12:
                sound = 0x2D6;
                break;
            case 0:
                sound = 0x58;
                break;
            case 1:
                sound = 0x13;
                flag = 1;
                break;
            case 2:
                sound = 7;
                flag = 1;
                break;
            case 3:
                sound = 0x28;
                D_800D18A9 = 1;
                break;
            case 4:
                sound = 0x24;
                mode = 1;
                D_800D18A9 = 1;
                break;
            case 5:
                sound = 0x24;
                mode = 1;
                D_800D18A9 = 3;
                break;
            case 6:
                if (arg0->interaction_state == 1 || arg0->interaction_state == 0x15 || arg0->drawType == 3 || arg0->parentIndexPlusOne != 0) {
                    sound = 0x170;
                }
                mode = 1;
                break;
            case 7:
                sound = 0x16F;
                break;
            case 8:
                sound = 0x170;
                mode = 1;
                D_800D18A9 = 3;
                break;
            case 15:
                sound = 0x170;
                mode = 3;
                D_800D18A9 = 3;
                break;
            case 9:
                mode = 2;
                break;
            case 10:
                sound = 0x2F;
                D_800D18A9 = 3;
                break;
            case 14:
                sound = 0x1E;
                mode = 1;
                break;
            case 13:
                sound = 0x2D8;
                mode = 1;
                break;
            case 16:
                sound = 0xF6;
                mode = 1;
                break;
            }
            if (sound != -1) {
                actor_play_animation(arg0, sound & 0xFFFF, 1.0f, 3.0f, 0.0f, 0.0f, flag);
            }
            arg0->health = 0;
            arg0->immune = 0xFF;
            arg0->stunned = 0xFF;
            arg0->disable_run = 0xFF;
            arg0->noShoveFlags |= 0x200;
            arg0->collisionRadius = 0;
            arg0->collisionHalfHeight = 0;
            arg0->xz_velocity = 0.0f;
            ((GameA9D90ActorState *)arg0->extension)->field_46 = 0;
            if (arg0->carriedActor != 0) {
                void *saved = gActorCurrent;

                gActorCurrent = arg0;
                actor_drop_carried_with_flag_script(arg0);
                gActorCurrent = saved;
            }
            if (mode == 0 || mode == 3) {
                arg0->extension->deathStage = 1;
            } else {
                player_finish_death(arg0, 0);
            }
            if (mode == 2) {
                arg0->extension->deathStage = 0xB;
            } else if (mode == 3) {
                player_lose_life(slot);
            }
            if (slot == 0 && gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
                u32 random;
                f32 scale;

                random = random_u32();
                scale = random_fraction() * 0.1f + 0.3f;
                screen_impact_marks_create((random % 3) + 4, scale, 0xFF, 0);
            }
        }
    }
}
s32 event_script_command(s32, s32, s32, ...);

void player_run_script_command_three(s32 player, s32 command, s32 first, s32 second, s32 third) {
    u8 spawnIndex;

    spawnIndex = (&gActorFirstSpawnIndex)[player * 0x32C];
    event_script_command(3, spawnIndex | 0x2000, command, first, second, third);
}
void camera_init(Camera *, u32, s16, s32);
void actor_remove(u8 *, s32);
void player_place_at_respawn(void *, s32, s32);
void player_set_stat(s16, s16, s32);
s32 player_get_stat(s32, s16);
void wipe_reset(s32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
void race_place_player_on_track(Actor *);

void player_respawn(Actor *actor) {
    s32 value;
    s32 saved;
    s8 respawnIndex;
    s8 lastTeamRespawnIndex;
    s8 savedTeamPlusOne;
    s8 mode;
    s32 choice;
    s32 slot;

    saved = actor->extension->attackCount;
    lastTeamRespawnIndex = actor->extension->lastTeamRespawnIndex;
    savedTeamPlusOne = actor->teamPlusOne;
    mode = actor->extension->unk_1AF;
    if (gMultiplayer != 0) {
        respawnIndex = actor->extension->respawnIndex;
    } else {
        respawnIndex = -1;
    }
    if (gLevel == LEVEL_WMP_BEACH) {
        slot = actor - gActors;
        value = player_get_stat((s16)slot, 1);
        if (value >= 0x11 && value < 0x21) {
            choice = (random_u32() & 0xF) + 0x11;
            player_set_stat(slot, 0, choice);
            if (choice < 0x1D) {
                gSpawnRecords[slot].kind = 0x9C;
            } else {
                gSpawnRecords[slot].kind = 0x9D;
            }
        }
    }
    slot = actor - gActors;
    actor_remove((u8 *)actor, 0);
    gRespawnAfterDeath = 1;
    actor_spawn(&gSpawnRecords[slot], slot, 0, 0, 0);
    actor->extension->lastTeamRespawnIndex = lastTeamRespawnIndex;
    actor->extension->unk_1AF = mode;
    actor->teamPlusOne = savedTeamPlusOne;
    if (gViewLastIndex >= slot) {
        camera_init(&gCameras[slot], slot, D_800BE9F2, (s8)respawnIndex);
        wipe_reset(slot);
        fade_start(0, 0, 0, 0, 1, slot);
        fade_start(0, 0, 0, 0x1E, 0, slot);
    } else {
        player_place_at_respawn(actor, (s8)respawnIndex, 0);
    }
    gRespawnAfterDeath = 0;
    actor->extension->deathStage = 0;
    actor->extension->respawnRequested = 0;
    actor->extension->deathStageTicks = 0;
    actor->extension->attackCount = saved;
    actor->health = gStartingHealth;
    actor->moveFlags = actor->moveFlags | 0x100;
    actor->extension->availableAction = 0;
    actor->pathNode = 0xFF;
    actor->previousPathNode = 0xFF;
    actor->goalPathNode = 0xFF;
    actor->scriptKey = 1;
    actor->scriptCommand = 0;
    actor->extension->respawnIndex = (s8)respawnIndex;
    if (gMultiplayer != 0) {
        actor->immune = 0x96;
        actor->extension->unk_1B1 = actor->immune;
        if (gLevel == LEVEL_WMP_VOLCANO_RACE) {
            player_run_script_command_three(slot, 0x78, 0, 0, 0);
            race_place_player_on_track(actor);
        }
    }
}
void level_request_change(s32, s32, s32, s32, s32);
s32 player_get_stat(s32, s16);
void save_update_checkpoint(void);
void player_respawn(Actor *);
void player_set_stat(s16, s16, s32);

void player_lose_life(s32 arg0) {
    Actor *actor;
    Actor *actor2;
    union {
        s32 word;
        s16 halves[2];
    } index;

    if (!(gMatchFlags & 1)) {
        player_set_stat((s16)arg0, 4, 1);
    }
    index.word = (s16)arg0;
    if (player_get_stat(index.word, 3) != 0) {
        player_set_stat(index.halves[1], 5, gStartingHealth);
        actor = (Actor *)((s32)gActors + arg0 * 0x32C);
        actor->airUsedTicks = 0;
        if (gMultiplayer != 0) {
            if (gMatchOver == 0) {
                player_respawn(actor);
                return;
            }
            actor->extension->deathStage = 0xA;
            return;
        }
        gRespawnAfterDeath = 1;
        if (!(gTaskDoneBits[TASK_FIRST_DEATH >> 3] & (1 << (TASK_FIRST_DEATH & 7))) && gSaveSlotPlaying >= 0) {
            level_request_change(1, LEVEL_WFRONTEND_HELL, 0, 0, 0);
            return;
        }
        level_request_change(2, gCheckpointLevel, gCheckpointEntrance, 0, 0);
        return;
    }
    if (gMultiplayer == 0) {
        gSavePending = 1;
        save_update_checkpoint();
        gRespawnAfterDeath = 1;
        player_set_stat(index.halves[1], 5, gStartingHealth);
        player_set_stat(index.halves[1], 2, gStartingLives);
        level_request_change(1, LEVEL_W5_THRONE_ROOM, 0, 0, 0);
    } else {
        gPlayersOutMask |= 1U << arg0;
    }
    actor2 = (Actor *)((s32)gActors + arg0 * 0x32C);
    if (actor2->extension->computerControlled == 0) {
        gPlayersAlive -= 1;
    }
    actor2->extension->deathStage = 0xA;
    gPlayersAliveWithBots -= 1;
}

typedef struct GameA9D90Spawn {
    f32 pitch;
    f32 yaw;
    f32 roll;
    u8 padC[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x58];
    u8 field_6E;
    u8 pad6F[0xD];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 pad88[2];
    u8 field_8A;
} GameA9D90Spawn;

void actor_detach_all_parts(void *, s32);
s32 *actor_find_rider(s32);
void actor_create_death_drips(void *);
void actor_death_model_7f_burst(void *, s32, s32);
void actor_death_model_0d_burst(void *, u8, s32);
s32 actor_death_model_20_burst(void *);
s32 actor_death_model_20_fast_fall(void *);
void actor_death_model_79_burst(void *, u8, s32);
void actor_death_parts_and_sprites(void *);
void actor_death_scorch_and_smoke(void *);
void actor_death_model_34_explosion(void *, u8, s32);
void actor_death_model_4a_explosion(u8 *, u8, s32);
void actor_burst_into_parts(void *, u8, u8, u8, u8, u8, u8, s32);
void actor_hide_body(u8 *);
void actor_create_debris_explosion(void *, u8, s32);
void actor_emit_death_model_fragments(void *, s32, s32);
void actor_create_explosion(Actor *, u8, s32);
void actor_death_model_25_burst(void *, u8, s32);
// The callee homes a1 and reads it as a byte (sw $a1,0x19C($sp) at 0x151D22C0; lbu $t3,0x19F($sp) at 0x151D23C8).
void actor_death_model_44_burst(void *, u8, s32);

s32 actor_create_death_effect(Actor *owner) {
    GameA9D90Spawn *spawn;
    s32 *target;

    switch (owner->id) {
    case 0x7F:
        actor_death_model_7f_burst(owner, 0xFF, 1);
        break;
    case 0x10:
    case 0x38:
    case 0x91:
        actor_death_parts_and_sprites(owner);
        break;
    case 0x3A:
    case 0x3D:
        actor_death_scorch_and_smoke(owner);
        break;
    case 0x4A:
        actor_death_model_4a_explosion((u8 *)owner, 0xFF, 1);
        break;
    case 0x47:
        actor_create_explosion(owner, 0xFF, 1);
        break;
    case 0x25:
        if (owner->unk2EC != 0 || gLevel == LEVEL_THE_WINDMILL || gLevel == LEVEL_W1_WINDMILL_EXPLODED) {
            actor_death_model_25_burst(owner, 0xFF, 1);
        }
        return 0;
    case 0x79:
        actor_death_model_79_burst(owner, 0xFF, 1);
        break;
    case 0x5:
    case 0xAD:
    case 0xAE:
    case 0xAF:
        owner->teamPlusOne = 0;
        actor_detach_all_parts(owner, 0);
        actor_create_death_drips(owner);
        return 1;
    case 0x53:
        if (gMultiplayer != 0) {
            player_die(owner, 0xA);
            return 2;
        }
        break;
    case 0x90:
        if (gMultiplayer != 0 && gLevel == LEVEL_WMP_VOLCANO_RACE) {
            player_die(owner, 8);
            return 2;
        }
        break;
    case 0x28:
    case 0x77:
        spawn = NULL;
        actor_emit_death_model_fragments(owner, 0xFF, 1);
        actor_hide_body((u8 *)owner);
        if (gMultiplayer != 0) {
            player_die(owner, 6);
            spawn = placed_object_find_by_id(owner->playerIndex + 0xB);
        } else {
            if (gLevel == LEVEL_W2_WARBOSS) {
                spawn = placed_object_find_by_id(1);
            }
            target = actor_find_rider((s32)owner);
            if (target != NULL && gCutsceneState[0] != 1) {
                actor_burst_into_parts(target, 1, 1, 1, 1, 0, 0xFF, 1);
            }
        }
        if (spawn != NULL) {
            spawn->field_6E = 0;
            spawn->x = owner->x_position;
            spawn->y = owner->y_position;
            spawn->z = owner->z_position;
            spawn->pitch = owner->pitch;
            spawn->yaw = owner->yaw;
            spawn->roll = owner->roll;
            spawn->field_8A = 0xFF;
            spawn->field_7C = 0;
            spawn->field_80 = 0;
            spawn->field_84 = 0;
        }
        if (gMultiplayer != 0) {
            return 2;
        }
        break;
    case 0xD:
        actor_death_model_0d_burst(owner, 0xFF, 1);
        break;
    case 0x20:
        if (owner->y_velocity < -20.0f) {
            actor_death_model_20_fast_fall(owner);
        } else {
            actor_death_model_20_burst(owner);
        }
        break;
    case 0x4F:
    case 0x83:
        actor_create_debris_explosion(owner, 0xFF, 1);
        break;
    case 0x34:
        actor_death_model_34_explosion(owner, 0xFF, 1);
        break;
    case 0x44:
        actor_death_model_44_burst(owner, 0xFF, 1);
        break;
    }
    return 0;
}

void func_1507DB34(void) {
}

void func_1507DB3C(void) {
}

void actor_detach_all_parts(void *actor, s32 kind) {
    actor_detach_parts(actor, kind, -1);
}

void func_1507DB64(void) {
}
typedef struct GameA9D90Command { u32 first, second; } GameA9D90Command;

s32 flat_asset_load(s32, s32 *, s32, s32);
void wipe_reset(s32);

GameA9D90Command *player_out_draw(GameA9D90Command *arg0, s32 arg1) {
    s32 texture;
    s32 size;
    s32 right, left, bottom, top;
    s32 scale;

    { GameA9D90Command *command = arg0++; command->first = 0xDE000000; command->second = (u32)D_80086B80; }
    texture = flat_asset_load((s32)&D_D0F, 0, 3, 0);
    { GameA9D90Command *command = arg0++; command->first = 0xFD180000; command->second = texture; }
    { GameA9D90Command *command = arg0++; command->first = 0xF5180000; command->second = 0x07080200; }
    { GameA9D90Command *command = arg0++; command->first = 0xE6000000; command->second = 0; }
    { GameA9D90Command *command = arg0++; command->first = 0xF3000000; command->second = 0x073FF000; }
    { GameA9D90Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
    { GameA9D90Command *command = arg0++; command->first = 0xF5181000; command->second = 0x00080200; }
    { GameA9D90Command *command = arg0++; command->first = 0xF2000000; command->second = 0x0007C07C; }
    { GameA9D90Command *command = arg0++; command->first = 0xEF002C3F; command->second = 0x0F0A4004; }
    if (gPlayersOutFading & (1 << arg1)) {
        if (gPlayersOutAlpha[arg1] >= 4) {
            gPlayersOutAlpha[arg1] -= 4;
        } else {
            gPlayersOutFading &= ~(1 << arg1);
            wipe_reset(arg1);
            fade_start(0, 0, 0, 120, 0, arg1);
            return arg0;
        }
    } else {
        gPlayersOutAlpha[arg1] += 4;
        if (gPlayersOutAlpha[arg1] > 60) {
            gPlayersOutAlpha[arg1] = 60;
        }
    }
    size = gPlayersOutAlpha[arg1] + 4;
    left = right = (s32)(gViews[arg1].left + gViews[arg1].right) * 2;
    top = bottom = (s32)(gViews[arg1].top + gViews[arg1].bottom) * 2;
    left -= size;
    right += size;
    top -= size;
    bottom += size;
    scale = 0x20000 / (right - left);
    gSPTextureRectangle(arg0++, left, top, right, bottom, 0, 0, 0, scale, scale);
    return arg0;
}
void actor_remove_attachment_set(void *, s32);

void actor_hide_head(Actor *arg0) {
    s32 temp_v0;

    if (arg0->interaction_state == 1) {
        actor_remove_attachment_set(arg0, 0x44);
        actor_remove_attachment_set(arg0, 0x23);
        arg0->hiddenJoints |= 0xF000;
        actor_remove_attachment_set(arg0, 0x44);
        actor_remove_attachment_set(arg0, 0x23);
        return;
    }
    temp_v0 = arg0->id;
    if ((temp_v0 != 0x5A) && (temp_v0 != 0x74) && (temp_v0 != 0x7A)) {
        if ((temp_v0 == 0x9F) || (temp_v0 == 0xA0)) {
            arg0->hiddenJoints |= 0xF000;
        }
    } else {
        arg0->hiddenJoints |= 0xFF8;
    }
}
void actor_hide_parts_by_hit_priority(Actor *actor, s32 priority) {
    switch (priority) {
    case 9:
        actor->hiddenParts = (actor->hiddenParts | 0x20);
        actor->hiddenJoints = (actor->hiddenJoints | 0x78);
        actor->unk2E4.w = 1;
        return;
    case 8:
        actor->hiddenParts |= 0x40;
        actor->hiddenParts &= ~0x200;
        actor->hiddenJoints = (actor->hiddenJoints | 0xF00);
        actor->unk2E4.w = 2;
        return;
    case 6:
    case 7:
        actor->hiddenParts |= 0xE;
        actor->hiddenParts &= ~0x410;
        actor->hiddenJoints = (actor->hiddenJoints | 0xEE0000);
        actor->unk2E4.w = 4;
        return;
    case 4:
    case 5:
        actor->hiddenParts |= 0x80;
        actor->hiddenParts &= ~0x500;
        actor->unk2E4.w = 8;
        /* fallthrough */
    default:
        return;
    }
}
void cutscene_start(s32, s32, s32, s32, s32);
void cutscene_set_origin(s16, s16, s16, f32);
void respawn_choose_point(s32, s32, s32, void *, void *, void *, void *, void *, void *, s32, s32 *);

void respawn_play_cutscene(s32 arg0, s32 arg1) {
    s32 sp64;
    s16 sp5C[3];
    u8 sp50[12];
    u8 sp4F;
    u8 sp4E;
    s32 sp48;
    s32 sp44;
    f32 angle;
    s32 sp3C;
    s32 sp38;

    if (gCutsceneState[0] != 1) {
        respawn_choose_point(0, arg0, 1, sp5C, sp50, &sp4F, &sp4E,
                      &sp44, &sp48, 1, &sp38);
        angle = ((f32)(sp4E - 0x40) * 1.40625f) + 180.0f;
        if (sp38 == 0) {
            sp3C = 1;
            goto play;
        }
        if (sp38 == 1) {
            sp3C = 3;
play:
            cutscene_set_origin(sp5C[0], sp5C[1], sp5C[2], angle);
            sp64 = gLevel;
            gLevel = LEVEL_GENERIC_CUTSCENES;
            gCutsceneIsGeneric = 1;
            cutscene_start(LEVEL_GENERIC_CUTSCENES, sp3C, 0, 0, 0);
            gCutsceneAssumeWatched = 1;
            gLevel = sp64;
        }
    }
}

s32 respawn_find_checkpoint(s32 arg0) {
    s32 sp5C;
    u8 sp54[8];
    u8 sp48[12];
    s32 sp44;
    u8 sp43;
    u8 sp42;
    u8 sp3C[6];

    if (gRespawnAfterDeath == 0) {
        return 0;
    }
    if ((gNextLevel == LEVEL_WFRONTEND_HELL) || (gNextLevel == LEVEL_W5_THRONE_ROOM)) {
        return 0;
    }
    gNextLevel = gCheckpointLevel;
    respawn_choose_point(0, gCheckpointEntrance, 1, &sp54, &sp48, &sp43, &sp42, &sp44, &sp3C, 1, &sp5C);
    return sp5C + 1;
}

void matrix_transform_offset(const f32 *, f32 *, s32);

void func_1507E1D0(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    if (arg0->jointMatrices != 0) {
        f32 (*jointMatrices)[4][4];
        Vec3f input;
        Vec3f output;

        input.x = 0.0f;
        input.y = arg0->y_scale * 30.0f;
        input.z = 0.0f;
        jointMatrices = arg0->jointMatrices;
        if (arg0->interaction_state == 1) {
            jointMatrices += 12;
        } else if (arg0->interaction_state == 0x1E) {
            jointMatrices += 3;
        }
        matrix_transform_offset(&input.x, &output.x, (s32)jointMatrices);
        *arg1 = output.x;
        *arg2 = output.y;
        *arg3 = output.z;
    } else {
        *arg1 = arg0->x_position;
        *arg2 = arg0->y_position;
        *arg3 = arg0->z_position;
    }
}

/*
 * This unit's .data from 0x80086B80 (partial): the display list
 * player_out_draw calls first, 0x80086B80-0x80086BA0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80086B80[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};
