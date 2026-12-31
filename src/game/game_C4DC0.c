#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_C4DC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct GameC4DC0Owner {
    /* 0x000 */ u8 unk_0[0x8];
    /* 0x008 */ s16 unk_8;
    /* 0x00A */ u8 unk_A[0x4];
    /* 0x00E */ s16 unk_E;
    /* 0x010 */ u8 unk_10[0x6];
    /* 0x016 */ u8 unk_16;
    /* 0x017 */ u8 unk_17;
    /* 0x018 */ u8 unk_18[0x2];
    /* 0x01A */ u8 unk_1A;
    /* 0x01B */ u8 unk_1B;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ u8 swimFlags;
    /* 0x021 */ u8 unk_21[2];
    /* 0x023 */ s8 unk_23;
    /* 0x024 */ u8 unk_24[0xD];
    /* 0x031 */ u8 unk_31;
    /* 0x032 */ u16 walkAttributes;
    /* 0x034 */ s16 walkSnapHeading;
    /* 0x036 */ u8 unk_36[0x14];
    /* 0x04A */ u8 unk_4A;
    /* 0x04B */ u8 unk_4B[0x3];
    /* 0x04E */ u8 unk_4E;
    /* 0x04F */ u8 unk_4F[2];
    /* 0x051 */ u8 unk_51;
    /* 0x052 */ u8 unk_52[5];
    /* 0x057 */ u8 unk_57;
    /* 0x058 */ u8 unk_58[0x1D];
    /* 0x075 */ u8 unk_75;
    /* 0x076 */ u8 unk_76;
    /* 0x077 */ u8 unk_77;
    /* 0x078 */ u8 unk_78;
    /* 0x079 */ u8 unk_79;
    /* 0x07A */ u8 unk_7A;
    /* 0x07B */ u8 unk_7B;
    /* 0x07C */ u8 unk_7C;
    /* 0x07D */ u8 unk_7D;
    /* 0x07E */ u8 unk_7E[0xC];
    /* 0x08A */ s16 unk_8A;
    /* 0x08C */ s16 unk_8C;
    /* 0x08E */ u8 unk_8E;
    /* 0x08F */ u8 unk_8F;
    /* 0x090 */ u8 unk_90[5];
    /* 0x095 */ u8 unk_95;
    /* 0x096 */ u8 unk_96[0x84];
    /* 0x11A */ u8 unk_11A;
    /* 0x11B */ u8 unk_11B[0xD];
    /* 0x128 */ u8 unk_128;
    /* 0x129 */ u8 unk_129;
    /* 0x12A */ u8 unk_12A[0x6B];
    /* 0x195 */ s8 unk_195;
    /* 0x196 */ s8 unk_196;
    /* 0x197 */ u8 unk_197[0x17];
    /* 0x1AE */ s8 unk_1AE;
    /* 0x1AF */ u8 swayContactScale;
} GameC4DC0Owner;



s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
s32 spawn_find_index_by_id(s32);
void *actor_find_by_id(u8);

s32 event_spawn_actor(s32 arg0, s32 *arg1) {
    s32 result;
    s32 index;
    s32 selector;
    Actor *entry;

    selector = arg0 & 0xFF;
    result = spawn_find_index_by_id(selector);
    if (result != -1) {
        entry = actor_find_by_id(((u8 *)&selector)[3]);
        if (entry == 0) {
            gSpawnRecords[result].inactive = 0;
            if (actor_spawn(&gSpawnRecords[result], result, 0, 0, 0) == 0) {
                return -1;
            }
            index = spawn_find_index_by_id(((u8 *)&selector)[3]);
            result = index;
        } else {
            result = entry->spawnIndex;
        }
    }
    if (result != 0) {
        result |= 0x2000;
    }
    return result;
}
void actor_remove(u8 *, s32);
s32 actor_die(u8 *);
u8 *actor_find_by_spawn_index(s32);

s32 event_remove_actor(s32 arg0, s32 *arg1) {
    u8 *object;

    object = actor_find_by_spawn_index(arg0);
    if (object == NULL) {
        return 0;
    }
    if (arg0 < gSpawnRecordCount) {
        gSpawnRecords[arg0].inactive = 1;
    }
    if (gEventArgumentCount == 2) {
        if (arg1[1] == 0) {
            actor_remove(object, 0);
        } else {
            actor_die(object);
        }
    } else {
        actor_remove(object, 0);
    }
    return 0xF423F;
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void hud_set_layout_flags(u8);
void hud_attach_layout_to_object(s32, s32);
void hud_set_layout_position(s16, s16);
f32 cosf(f32);
f32 sinf(f32);
s32 math_angle_difference_int(s32, s32);
void actor_drop_carried_with_flag_script(void *);
s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_attach_to_carrier(void *, s32);
s32 actor_take_hit(void *, s32, u16, s32);
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);
void actor_fade(Actor *, u8, u8, u8, u8);
void player_change_kind(void *, s32, s32, f32);
void player_equip_action_9(void *);
void player_unequip_action_9(void *);
void player_equip_shotgun(void *);
void *actor_find_child(void *, s32);
s32 actor_find_script_command(s32, s32);
void player_die(void *, s32);
void player_respawn(void *);
void player_lose_life(s32);
void actor_set_default_expression(Actor *, s32);
void player_force_context_action(s32, s32, s32, s32);
s32 actor_add_attachment_set(s32, s32, f32, s32);
void actor_remove_attachment_set(void *, s32);
s32 actor_slot_from_spawn_index(s32);
void actor_set_respawn_index(void *, s32);
void player_set_stat(s16, s16, s32);
s32 player_get_stat(s16, s16);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void actor_attach_set_60_lights(Actor *);
void player_respawn_at_entrance(void *, s32);
void *actor_trail_find_or_create(void *, u8, s32);
void actor_trail_destroy_all(void *);
void actor_create_joint_10_pieces(u8 *, u8, s32);
void actor_create_money_display(Actor *, u8, s32);

s32 event_command_actor(s32 arg0, s32 arg1, s32 *arg2) {
    Actor *actor;
    s32 point;

    actor = (Actor *)actor_find_by_spawn_index(arg0);
    if (actor == NULL) {
        return 0;
    }
    switch (arg1) {
    case 1:
        if (arg2[2] != 0) {
            actor->taskAttributes |= arg2[3];
        } else {
            actor->taskAttributes &= ~arg2[3];
        }
        return 1;
    case 0x52:
    case 0x5E:
        break;
    case 7:
        gActorCurrent = actor;
        actor_drop_carried_with_flag_script(gActorCurrent);
        return 1;
    case 2:
        actor->taskAttributes |= 8;
        return 1;
    case 3:
        actor->taskAttributes &= ~8;
        return 1;
    case 4:
        actor->taskAttributes |= 0x10;
        return 1;
    case 0xA:
        actor->taskAttributes &= ~4;
        break;
    case 6:
        actor->taskAttributes |= 4;
        actor->taskAttributes &= ~1;
        return 1;
    case 5:
        actor->taskAttributes |= 1;
        return 1;
    case 8:
        if (arg2[2] != 0x7FFFFFFF) {
            actor->x_position = arg2[2];
        }
        if (arg2[3] != 0x7FFFFFFF) {
            actor->y_position = arg2[3];
        }
        if (arg2[4] != 0x7FFFFFFF) {
            actor->z_position = arg2[4];
        }
        break;
    case 9:
        point = path_node_find_index_by_id(arg2[2]);
        if (point != -1) {
            path_node_get_position(point, &actor->x_position, &actor->y_position, &actor->z_position);
        }
        return 1;
    case 0xC:
    case 0xD:
        actor->xz_velocity = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0xE:
        actor->y_velocity = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0xF:
        actor->gravity = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x10:
        actor->moveAngle = actor->facingAngle = (u16)(arg2[2] * (1.0f / 65536.0f) * 182.04445f) - 0x4000;
        break;
    case 0x11:
        actor->moveAngle = actor->facingAngle = (u32)(arg2[2] * (1.0f / 256.0f));
        break;
    case 0x12:
        actor->targetAngle = (u32)(arg2[2] * (1.0f / 256.0f));
        break;
    case 0x13:
        actor->immune = arg2[2];
        break;
    case 0x14:
        actor->scriptKey = arg2[2];
        gActorCurrent = actor;
        gDebugActorIndex = gActorCurrent - gActors;
        actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, actor->scriptKey);
        actor->scriptTimer = 0;
        break;
    case 0x61: {
        s32 value;

        value = arg2[2];
        if (actor->extension != NULL) {
            if (value == -1) {
                value = 0x8000;
            }
            ((struct GameC4DC0Owner *)actor->extension)->unk_8C = value;
            ((struct GameC4DC0Owner *)actor->extension)->unk_8F = 0;
            switch (arg2[2]) {
            case -1:
            case 4:
            case 0x2000:
                actor->extension->heldButtons = value;
                ((struct GameC4DC0Owner *)actor->extension)->unk_8E = 2;
                break;
            }
        }
    }
        break;
    case 0x66:
        hud_attach_layout_to_object((s32)actor, arg2[2]);
        break;
    case 0x67: {
        s32 value;

        value = arg2[2];
        hud_set_layout_flags(0);
        switch (gViewLastIndex) {
        case 2:
        case 3:
            hud_set_layout_position((value & 1) * 150 + 10, (value >> 1) * 115);
            break;
        }
    }
        break;
    case 0x62: {
        s32 index;

        index = actor - gActors;
        if (index >= 0 && index < gPlayerCountWithBots) {
            player_set_stat(index, 10, arg2[2]);
        }
        gStoryScore = player_get_stat(index, 6);
    }
        break;
    case 0x63: {
        s32 index;

        index = actor - gActors;
        if (index >= 0 && index < gPlayerCountWithBots) {
            player_set_stat(index, 9, arg2[2]);
        }
        gStoryScore = player_get_stat(index, 6);
    }
        break;
    case 0x64: {
        s32 value;
        s32 index;

        value = arg2[2];
        if (gMultiplayer == 0 && (gCheatFlags & 0x200)) {
            value = 0x33;
        }
        index = actor - gActors;
        if (index >= 0 && index < gPlayerCountWithBots) {
            player_set_stat(index, 2, value);
        }
    }
        break;
    case 0x65: {
        s32 index;

        index = actor - gActors;
        if (index >= 0 && index < gPlayerCountWithBots) {
            player_set_stat(index, 3, arg2[2]);
        }
    }
        break;
    case 0x5F:
        if ((f32)arg2[2] < actor->stickSpeed) {
            actor->stickSpeed = arg2[2];
        }
        break;
    case 0x60:
        if (arg2[2] < 0) {
            actor->goalPathNode = 0xFF;
        } else {
            actor->goalPathNode = path_node_find_index_by_id(arg2[2]);
        }
        actor->pathNode = 0xFF;
        actor->taskAttributes &= ~0x800;
        actor->scriptKey = arg2[3];
        gActorCurrent = actor;
        gDebugActorIndex = gActorCurrent - gActors;
        actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, actor->scriptKey);
        actor->scriptTimer = 0;
        break;
    case 0x5B:
        if (arg2[2] < 0) {
            actor->goalPathNode = 0xFF;
        } else {
            actor->goalPathNode = path_node_find_index_by_id(arg2[2]);
        }
        break;
    case 0x5C:
        if (arg2[2] < 0) {
            actor->pathNode = 0xFF;
        } else {
            actor->pathNode = path_node_find_index_by_id(arg2[2]);
        }
        break;
    case 0x5D:
        if (arg2[2] < 0) {
            actor->pathNodeHints[0] = 0xFF;
        } else {
            actor->pathNodeHints[0] = path_node_find_index_by_id(arg2[2]);
        }
        break;
    case 0xB:
        actor->carrierActor = arg2[2];
        break;
    case 0x15:
        actor->pitch = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x16:
        actor->timeScale = arg2[2] * (1.0f / 65536.0f);
        break;
    case 0x17:
        if (arg2[2] != 0) {
            actor_trail_find_or_create(actor, 0xFF, 0);
        } else {
            actor_trail_destroy_all(actor);
        }
        break;
    case 0x72: {
        GameC4DC0Owner *owner;

        owner = (struct GameC4DC0Owner *)actor->extension;
        if (owner != NULL) {
            owner->unk_129 = arg2[2];
        } else {
            actor->scriptTarget = arg2[2];
        }
        break;
    }
    case 0x18:
        actor->acceleration = arg2[2];
        break;
    case 0x19:
        if (arg2[2] < 0) {
            actor->scriptTarget = arg2[2];
        } else if (actor_slot_from_spawn_index(arg2[2] & 0xFFFF0FFF) != -1) {
            actor->scriptTarget = actor_slot_from_spawn_index(arg2[2] & 0xFFFF0FFF);
        }
        break;
    case 0x1A:
        actor->unk_20A = arg2[2];
        break;
    case 0x1B:
        if (arg2[2] == 1) {
            actor->hiddenJoints |= arg2[3];
        } else {
            actor->hiddenJoints &= ~arg2[3];
        }
        break;
    case 0x1C:
        actor->targetXzScale = arg2[2] * (1.0f / 65536.0f);
        actor->targetYScale = arg2[3] * (1.0f / 65536.0f);
        actor->scaleStep = arg2[4] * (1.0f / 65536.0f);
        break;
    case 0x1E:
        if (arg2[2] != 0) {
            actor->visibleFlags |= 0x80;
        } else {
            actor->visibleFlags &= ~0x80;
        }
        break;
    case 0x1F:
        actor_set_respawn_index(actor, arg2[2] & 0xFFF);
        break;
    case 0x5A:
        player_respawn_at_entrance(actor, -1);
        break;
    case 0x20:
        actor->health = arg2[2];
        if (gEventArgumentCount == 4) {
            gHealthPiecesShown = actor->health;
            gHealthPiecesTarget = gHealthPiecesShown;
        }
        break;
    case 0x1D:
        if (arg2[2] != 0) {
            actor->disable_run = 0xFF;
            actor->disable_jump = 0xFF;
            actor->counter5 = 0xFF;
        } else {
            actor->disable_run = 0;
            actor->disable_jump = 0;
            actor->counter5 = 0;
        }
        break;
    case 0x53:
        actor->disable_run = arg2[2];
        break;
    case 0x21:
        player_set_stat(arg0, (s16)arg2[2], arg2[3]);
        break;
    case 0x22: {
        s32 i;

        for (i = 0; i < gEventArgumentCount - 2; i++) {
            if (arg2[i + 2] != 0x78000000) {
                actor->unk_2D8[i] = arg2[i + 2] * (1.0f / 65536.0f);
            }
        }
    }
        break;
    case 0x23: {
        s32 i;

        for (i = 0; i < gEventArgumentCount - 2; i++) {
            if (arg2[i + 2] != 0x7FFFFFFF) {
                /* unk2E4, unk2E8 and unk2EC are three consecutive script words */
                (&actor->unk2E4.w)[i] = arg2[i + 2];
            }
        }
    }
        break;
    case 0x25:
        ((struct GameC4DC0Owner *)actor->extension)->unk_8 = arg2[2];
        ((struct GameC4DC0Owner *)actor->extension)->unk_E = 0xA6;
        break;
    case 0x24:
        if (arg2[2] == 0) {
            actor_set_default_expression_zero(actor);
            ((struct GameC4DC0Owner *)actor->extension)->unk_8 = 0;
            actor->extension->hangover = 0;
        } else {
            ((struct GameC4DC0Owner *)actor->extension)->unk_8 = 1;
            if (arg2[2] == 1) {
                actor_set_default_expression(actor, 0x15);
            } else if (arg2[2] == 2) {
                actor_set_default_expression(actor, 0x2A);
                actor->extension->hangover = 0xFF;
            }
        }
        break;
    case 0x26:
        player_force_context_action(arg0, 0, arg2[2], 0);
        break;
    case 0x27:
        player_force_context_action(arg0, 1, arg2[2], 0);
        if (gEventArgumentCount == 3 && arg2[2] == 0) {
            actor->extension->currentAction = 0;
        }
        break;
    case 0x70:
        if (arg2[3] == 0) {
            actor->extension->matchItemFlags &= ~arg2[2];
        } else {
            actor->extension->matchItemFlags |= arg2[2];
        }
        break;
    case 0x28:
        ((struct GameC4DC0Owner *)actor->extension)->unk_76 = arg2[2];
        break;
    case 0x29:
        actor->scriptState = arg2[2];
        break;
    case 0x2A:
        actor_take_hit(actor, arg2[2], (u16)arg2[3], -1);
        break;
    case 0x2B:
        actor_take_hit(actor, arg2[2], (u16)arg2[3], arg2[4]);
        break;
    case 0x2C:
        area_attack_apply(arg2[3], arg2[4], arg2[5], arg2[2], arg2[6], arg2[7], 0, 0);
        break;
    case 0x2D:
        actor->pathPointIndex = arg2[2];
        break;
    case 0x2E:
        gControllerPressed[arg2[2]] = arg2[3];
        gPlayerControllers[arg2[2]]->button = arg2[3];
        break;
    case 0x56:
        actor->parentIndexPlusOne = arg2[2];
        break;
    case 0x2F: {
        Actor *other;

        other = actor_find_child(actor, arg2[2]);
        if (other != NULL) {
            switch (arg2[3]) {
            case 0:
                actor_set_scale(actor, arg2[4] * (1.0f / 65536.0f), arg2[5] * (1.0f / 65536.0f));
                break;
            case 1:
                actor_play_animation(other, (u16)arg2[4], arg2[5] * (1.0f / 65536.0f), arg2[6] * (1.0f / 65536.0f), 0.0f, 0.0f, 0);
                break;
            case 2:
                other->scriptCommand = 0;
                other->scriptKey = arg2[4];
                break;
            }
        }
    }
        break;
    case 0x30:
        actor->stunned = arg2[2];
        break;
    case 0x31:
        actor->hitRuleSet = arg2[2];
        break;
    case 0x32:
        actor->lastHitBy = arg2[2];
        break;
    case 0x33:
        gActorScriptTimeScales[arg2[2]] = arg2[3] * (1.0f / 65536.0f);
        break;
    case 0x34: {
        s32 x;
        s32 z;
        f32 y;

        x = gCameras->position.x;
        z = gCameras->position.z;
        x -= sinf(gCameras->viewYawRadians) * 1800.0f;
        z -= cosf(gCameras->viewYawRadians) * 1800.0f;
        x += random_u32() % 800 - 400;
        z += random_u32() % 800 - 400;
        if (x < arg2[2]) {
            x = arg2[2] + (arg2[2] - x);
        } else if (arg2[3] < x) {
            x = arg2[3] + (arg2[3] - x);
        }
        if (z < arg2[4]) {
            z = arg2[4] + (arg2[4] - z);
        } else if (arg2[5] < z) {
            z = arg2[5] + (arg2[5] - z);
        }
        y = gCameras->position.y;
        collision_query_ground_in_range(0, 0, &y, 0, 0, 0, x, y, z, y, 0, 0, -10000.0f, 20000.0f);
        actor->x_position = x;
        actor->y_position = arg2[6] + y;
        actor->z_position = z;
    }
        break;
    case 0x35:
        gActorCurrent = actor;
        gDebugActorIndex = gActorCurrent - gActors;
        actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, arg2[2]);
        actor->scriptTimer = 0;
        break;
    case 0x36:
        if (arg2[2] != 0) {
            ((struct GameC4DC0Owner *)actor->extension)->swimFlags |= arg2[3];
        } else {
            ((struct GameC4DC0Owner *)actor->extension)->swimFlags &= ~arg2[3];
        }
        break;
    case 0x37:
        actor->zoneSetId = arg2[2];
        break;
    case 0x38:
        actor->scriptKey = arg2[2];
        break;
    case 0x39:
        actor->pathStep = arg2[2];
        break;
    case 0x3A: {
        f32 scale;

        scale = arg2[2] * (1.0f / 65536.0f);
        actor_set_scale(actor, scale, scale);
    }
        break;
    case 0x3B:
        ((struct GameC4DC0Owner *)actor->extension)->walkAttributes |= arg2[2];
        if (gEventArgumentCount == 4) {
            ((struct GameC4DC0Owner *)actor->extension)->walkSnapHeading = arg2[3];
        }
        break;
    case 0x3C:
        if (arg2[2] != 0) {
            ((struct GameC4DC0Owner *)actor->extension)->unk_1A = 1;
        } else {
            ((struct GameC4DC0Owner *)actor->extension)->unk_1A = 0;
        }
        break;
    case 0x3D:
        if (arg2[2] == 0) {
            actor->hiddenParts = ~(arg2[3] | 1);
        } else if (arg2[2] == 1) {
            actor->hiddenParts &= ~arg2[3];
        } else {
            actor->hiddenParts |= arg2[3];
        }
        break;
    case 0x3E:
        actor_detach_parts(actor, arg2[2], arg2[3]);
        break;
    case 0x3F:
        actor->disable_jump = arg2[2];
        break;
    case 0x40:
        if (arg2[2] != 0) {
            actor->noShoveFlags |= arg2[3];
        } else {
            actor->noShoveFlags &= ~arg2[3];
        }
        break;
    case 0x41:
        actor->fallStartY = arg2[2];
        break;
    case 0x42:
        actor->animationRateControl = arg2[2] >> 8;
        actor->animationRateControlLow = arg2[2] & 0xFF;
        break;
    case 0x43:
        gSpawnPaths[actor->spawnIndex][arg2[2] + 1].x = arg2[3];
        gSpawnPaths[actor->spawnIndex][arg2[2] + 1].y = arg2[4];
        gSpawnPaths[actor->spawnIndex][arg2[2] + 1].z = arg2[5];
        break;
    case 0x44: {
        f32 px;
        f32 py;
        f32 pz;

        point = path_node_find_index_by_id(arg2[3]);
        if (point != -1) {
            path_node_get_position(point, &px, &py, &pz);
            gSpawnPaths[actor->spawnIndex][arg2[2] + 1].x = px;
            gSpawnPaths[actor->spawnIndex][arg2[2] + 1].y = py;
            gSpawnPaths[actor->spawnIndex][arg2[2] + 1].z = pz;
        }
        break;
    }
    case 0x45:
        ((struct GameC4DC0Owner *)actor->extension)->unk_7B = arg2[2];
        break;
    case 0x46:
        actor->nearScriptKey = arg2[2];
        actor->nearRange = arg2[3];
        actor->nearAngle = arg2[4];
        break;
    case 0x47:
        ((struct GameC4DC0Owner *)actor->extension)->unk_1B = arg2[2];
        break;
    case 0x48:
        actor->attackMoveIndexPlusOne = arg2[2];
        actor->attackMoveTimeLeft = arg2[3];
        break;
    case 0x49:
        actor->representationOverride = arg2[2];
        break;
    case 0x4A:
        actor_set_default_expression(actor, arg2[2]);
        break;
    case 0x4B: {
        // RULE-EXCEPTION: block, the declaration keeps lw $a1,0x8($s0) after mfc1 $a2,$fv0 (0x1509919C, 0x150991A0); without the block it moves ahead of the mfc1 and scores 80 (20 is the relocation-only baseline); any declaration works, an anim copy would add a frame slot
        s32 actor_add_attachment_set(s32, s32, f32, s32);

        actor_add_attachment_set((s32)actor, arg2[2], 0.0f, 0);
        break;
    }
    case 0x4C: {
        // RULE-EXCEPTION: once-used copy, the reference loads arg2[2] into $a1 (0x150991B4 lw $a1,0x8($s0)) before or $a0,$s1; inline scores 204, an unused declaration 140, a block-scope prototype 204
        s32 anim;

        anim = arg2[2];
        actor_remove_attachment_set(actor, anim);
        break;
    }
    case 0x4D: {
        // RULE-EXCEPTION: once-used copies, type and count put the loads first (0x150991C8 lw $a1,0x8($s0); 0x150991CC lw $a2,0xC($s0)); inline type scores 354 (unused declaration 290), inline count 204 (unused declaration 140)
        s32 type;
        s32 count;
        ActorAttachment *link;

        type = arg2[2];
        count = arg2[3];
        link = actor_find_attachment(actor, type, count);
        if (link != NULL) {
            link->unk_38 = arg2[4];
        }
    }
        break;
    case 0x4E: {
        Actor *other;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0xC0 that no instruction touches; without this local the lower homes shift (score 84; without both this and the 0x8D id the frame is 0x120 not 0x128, score 266)
        s32 index;

        other = actor_find_by_id(arg2[2] & 0xFF);
        if (other != NULL) {
            if (arg2[4] == 0) {
                actor->unk101 |= 4;
            }
            index = other - gActors;
            actor->parentIndexPlusOne = index + 1;
            actor->parentJoint = arg2[3];
        }
    }
        break;
    case 0x4F:
        actor->unique_id = arg2[2];
        break;
    case 0x50:
        actor->hiddenViews = (actor->hiddenViews & ~arg2[3]) | arg2[2];
        break;
    case 0x51:
        ((struct GameC4DC0Owner *)actor->extension)->unk_4A = arg2[2];
        break;
    case 0x54: {
        // RULE-EXCEPTION: once-used copy, the reference loads arg2[2] (0x150992B0 lw $t0,0x8($s0)) before the gEventArgumentCount test; reading it at the call scores 719 (unused declaration 655)
        s32 kind;
        s32 index;
        s32 value;

        kind = arg2[2];
        if (gEventArgumentCount == 3) {
            index = 1;
            value = 0;
        } else {
            index = 2;
            value = arg2[3];
        }
        actor_fade(actor, index, kind, value, 0);
    }
        break;
    case 0x57:
        actor->scriptTimer = arg2[2];
        break;
    case 0x58:
        actor->unk140 = arg2[2];
        break;
    case 0x55: {
        s32 index;

        index = actor - gActors;
        if (index < 4) {
            gPlayerControllers[index]->button |= 0x4000;
            gControllerPressed[index] |= 0x4000;
        }
    }
        break;
    case 0x59:
        actor->visibleWithIds[arg2[3]] = arg2[2];
        break;
    case 0x68:
        actor->drawDistance = arg2[2];
        break;
    case 0x69:
        gPlayerIdleRequests |= arg2[2];
        break;
    case 0x6C:
        if (arg2[2] == 9) {
            player_equip_action_9(actor);
        } else if (arg2[2] == 0x3B) {
            player_equip_shotgun(actor);
        }
        break;
    case 0x6D:
        if (arg2[2] == 9) {
            player_unequip_action_9(actor);
        }
        break;
    case 0x6A:
        if (arg2[2] != 0) {
            actor->unk101 |= 1;
        } else {
            actor->unk101 &= ~1;
        }
        break;
    case 0x6B:
        if (arg2[2] == 1) {
            actor->unk101 |= arg2[3];
        } else {
            actor->unk101 &= ~arg2[3];
        }
        break;
    case 0x6E: {
        // RULE-EXCEPTION: once-used copies, slot and level are loaded first into $v1 and $a0 (0x1509948C lw $v1,0x8($s0); 0x15099490 lw $a0,0xC($s0)); inline slot scores 1199 (unused declaration 1135), inline level 1119 (unused declaration 1055)
        s32 slot;
        s32 level;

        slot = arg2[2];
        level = arg2[3];
        actor->blinkCode[slot] = level + 10;
    }
        break;
    case 0x6F: {
        // RULE-EXCEPTION: once-used copies, slot and level are loaded first into $v1 and $a0 (0x150994A8 lw $v1,0x8($s0); 0x150994AC lw $a0,0xC($s0)); inline slot scores 1109 (unused declaration 1045), inline level 1099 (unused declaration 1035)
        s32 slot;
        s32 level;

        slot = arg2[2];
        level = arg2[3];
        actor->textureIndex[slot] = level;
    }
        break;
    case 0x71: {
        s32 lo;
        s32 hi;
        s32 dist;
        s32 range;
        f32 angle;

        if (arg2[6] >= arg2[7]) {
            lo = arg2[7] ^ arg2[6];
            hi = arg2[7] ^ lo;
            arg2[6] = lo ^ hi;
            arg2[7] = hi;
        }
        dist = math_angle_difference_int((f32)arg2[6], (f32)arg2[7]);
        dist = arg2[6] + random_u32() % dist;
        range = arg2[4] + random_u32() % (arg2[5] - arg2[4]);
        angle = dist * 0.017453292f;
        actor->x_position = arg2[2] + sinf(angle) * -(f32)range;
        actor->z_position = arg2[3] + cosf(angle) * -(f32)range;
    }
        break;
    case 0x73:
        actor->interaction_state = arg2[2];
        break;
    case 0x74:
        actor->extension->jumpStage = arg2[2];
        break;
    case 0x75:
        if (arg2[2] != 0) {
            actor->lookAndAnimationFlags |= arg2[3];
        } else {
            actor->lookAndAnimationFlags &= ~arg2[3];
        }
        break;
    case 0x76: {
        GameC4DC0Owner *owner;

        owner = (struct GameC4DC0Owner *)actor->extension;
        if (owner != NULL) {
            owner->unk_1AE = arg2[2];
        }
        break;
    }
    case 0x77:
        gActorLookScriptPoint[0] = arg2[2];
        gActorLookScriptPoint[1] = arg2[3];
        gActorLookScriptPoint[2] = arg2[4];
        break;
    case 0x78:
        switch (arg2[2]) {
        case 0: {
            s32 index;

            actor_add_attachment_set((s32)actor, 0x79, 0.0f, 0);
            index = actor - gActors;
            if (index < gPlayerCount) {
                actor->extension->transport = 2;
                actor_play_animation(actor, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            }
            break;
        }
        case 1:
            actor_attach_set_60_lights(actor);
            break;
        case 2:
            ((struct GameC4DC0Owner *)actor->extension)->unk_17 = 1;
            actor->representationOverride = 6;
            break;
        case 3: {
            Actor *other;

            other = (Actor *)actor_find_by_spawn_index(arg2[3] & 0xFFFF0FFF);
            if (other != NULL) {
                actor->extension->transport = 1;
                actor_catch_owner(other, 50.0f, 0x17, 4, 0, 1, 0, 0, 1, 0);
            }
            break;
        }
        case 4:
            actor_create_joint_10_pieces((u8 *)actor, 0xFF, 1);
            actor_create_joint_0_blood_spray(actor, 0xFF, 1);
            actor_create_money_display(actor, 0xFF, 1);
            break;
        case 5:
            actor_play_animation(actor, 0x16, 1.0f, 0.0f, 0.0f, 0.0f, 0);
            break;
        }
        break;
    case 0x79:
        if (arg2[2] != 0) {
            actor->extension->matrix_physics = 1;
        } else {
            actor->extension->matrix_physics = 0;
        }
        break;
    case 0x7A: {
        Actor *other;
        s32 index;

        other = actor_find_by_id(arg2[2] & 0xFF);
        if (other != NULL) {
            index = other - gActors;
            actor->carriedActor = index + 100;
            actor->xz_velocity = 0.0f;
            actor_attach_to_carrier(other, actor - gActors);
        }
    }
        break;
    case 0x7B:
        ((struct GameC4DC0Owner *)actor->extension)->swayContactScale = arg2[2];
        break;
    case 0x7C:
        actor->arrivalDistance = arg2[2];
        break;
    case 0x7D:
        actor->teamPlusOne = arg2[2] + 1;
        break;
    case 0x7E:
        ((struct GameC4DC0Owner *)actor->extension)->unk_7C = arg2[2];
        break;
    case 0x7F:
        actor->spawnRecord->spawnFlags = arg2[2];
        break;
    case 0x80: {
        f32 speed;

        speed = arg2[4] * 0.01f;
        player_change_kind(actor, arg2[2], arg2[3], speed);
        break;
    }
    case 0x81:
        actor->touchedIndexPlusOne = arg2[2];
        break;
    case 0x82: {
        u16 saved;

        saved = gMatchFlags;
        gMatchFlags = 0;
        player_respawn(actor);
        gMatchFlags = saved;
    }
        break;
    case 0x83:
        actor->stunEndScriptKey = arg2[2];
        break;
    case 0x84:
        actor->extension->transport = arg2[2];
        break;
    case 0x85:
        player_lose_life(actor - gActors);
        break;
    case 0x86:
        actor->sightRange = arg2[2];
        break;
    case 0x87:
        player_die(actor, 0xF);
        break;
    case 0x88:
        player_die(actor, 9);
        break;
    case 0x89:
        actor->sightDelay = arg2[2];
        break;
    case 0x8A:
        actor->tintMode = arg2[2];
        actor->tintParam0 = arg2[3];
        actor->tintParam1 = arg2[4];
        actor->tintData.w = arg2[5];
        actor->tintParam2 = arg2[6];
        break;
    case 0x8C:
        actor->extension->actionStage = arg2[2];
        break;
    case 0x8B: {
        s32 index;

        index = actor - gActors;
        if (gViewLastIndex >= index) {
            fade_start(arg2[2], arg2[3], arg2[4], arg2[5], arg2[6], index);
        }
        break;
    }
    case 0x8D: {
        s32 i;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x64 that no instruction touches; without this local the lower homes shift (score 60; without both this and the 0x4E index the frame is 0x120 not 0x128, score 266)
        s32 id;

        id = (actor - gActors) + 1;
        for (i = 0; i < 25; i++) {
            if (gActors[i].interaction_state != 0 && id == gActors[i].owner && gActors[i].drawType == 5) {
                actor_remove((u8 *)&gActors[i], 0);
            }
        }
    }
        break;
    case 0x8E:
        actor->groundY = arg2[2];
        break;
    default:
        return 0;
    }
    return 1;
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
u8 actor_get_respawn_index(void *);
u8 path_nodes_group_at_height(f32);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 path_links_find_crossing(f32, f32, f32, f32, f32);
u32 zone_find_first_actor_hit(u32, s32, s32 *);
Zone *zone_find_at_point(s32, s32, s32, s32, s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 math_wrap_degrees(f32);
s8 match_is_free_for_all(void);
s32 match_update_ranking(void);

s32 event_query_actor(s32 arg0, s32 arg1, s32 *arg2) {
    Actor *obj;
    Actor *other;
    s32 result;
    f32 dx;
    f32 dz;
    u32 actorRange;

    if (arg1 == 0xB7) {
        return spawn_find_index_by_id(arg0 & 0xFF);
    }
    obj = (Actor *)actor_find_by_spawn_index(arg0);
    if (arg1 == 0xB0) {
        if (obj == NULL) {
            return 1;
        }
        return 0;
    }
    if (arg1 == 0xB1) {
        if (obj == NULL) {
            return 1;
        }
        if (obj->interaction_state == 8 || obj->interaction_state == 0x27) {
            return 1;
        }
        return 0;
    }
    if (obj == NULL) {
        return 0;
    }
    switch (arg1) {
    case 0xA5:
        return player_get_stat(arg0, arg2[2]);
    case 0x91:
        return obj->scriptKey;
    case 0x92:
        return obj->scriptTimer;
    case 0x93:
        return obj->health;
    case 0xA8:
        if (obj->stunned != 0) {
            return 1;
        }
        break;
    case 0x94:
        if (obj->carrierActor != 0) {
            return 1;
        }
        break;
    case 0x95:
        if (obj->carriedActor != 0 && actor_slot_from_spawn_index(arg2[2] & 0xFFFF0FFF) + 100 == obj->carriedActor) {
            return 1;
        }
        break;
    case 0x96:
        if (obj->in_water == 1) {
            return 1;
        }
        break;
    case 0x97: {
        s32 x = obj->x_position;
        s32 z = obj->z_position;

        return ((u32)x << 16) | (z & 0xFFFF);
    }
    case 0x98:
        return (s16)obj->y_position;
    case 0x99: {
        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        actorRange = arg2[3];
        dx = obj->x_position - other->x_position;
        dz = obj->z_position - other->z_position;
        if (dx * dx + dz * dz < (s32)(actorRange * actorRange)) {
            return 1;
        }
        return 0;
    }
    case 0x9A:
        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        if (other == NULL) {
            return 32000;
        }
        dx = obj->x_position - other->x_position;
        dz = obj->z_position - other->z_position;
        return sqrtf(dx * dx + dz * dz);
    case 0x9B:
        return sqrtf((obj->x_position - arg2[2]) * (obj->x_position - arg2[2]) + (obj->z_position - arg2[3]) * (obj->z_position - arg2[3]));
    case 0x9C: {
        s32 yaw;
        f32 angle;

        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        yaw = math_heading(other->x_position - obj->x_position, obj->z_position - other->z_position, 0) + 0x4000;
        angle = yaw * 0.005493164f;
        return angle * 65536.0f;
    }
    case 0x9D: {
        u16 yaw = math_heading(arg2[2] - obj->x_position, obj->z_position - arg2[3], 0) - 0x4000;
        f32 angle = yaw * 0.005493164f;

        return angle * 65536.0f;
    }
    case 0x9E: {
        u32 range = arg2[4];
        u32 dx = (u32)(s32)obj->x_position - arg2[2];
        u32 dz = (u32)(s32)obj->z_position - arg2[3];

        if ((s32)(dx * dx + dz * dz) < (s32)(range * range)) {
            return 1;
        }
        return 0;
    }
    case 0x9F:
        return obj->timeScale;
    case 0xA0:
        return obj->moveMode;
    case 0xA1:
        return obj->nearScriptKey;
    case 0xB3:
        return obj->yaw * 65536.0f;
    case 0xA4:
        return obj->facingAngle;
    case 0xA2:
        result = 0;
        if (obj->extension->slamLanded != 0) {
            result = 1;
        }
        return result;
    case 0xA3:
        return obj->taskAttributes & 0x40;
    case 0xA6:
        return obj->fallStartY - obj->y_position > 150.0f;
    case 0xA7:
        return actor_get_respawn_index(obj) | 0xD000;
    case 0xA9:
        return ((struct GameC4DC0Owner *)obj->extension)->unk_77;
    case 0xAA:
        return obj->extension->currentAction;
    case 0xAB:
        return ((struct GameC4DC0Owner *)obj->extension)->unk_79;
    case 0xAC:
        result = zone_find_first_actor_hit(obj - gActors, gEventArgumentCount - 2, &arg2[2]);
        if (result != -1) {
            return result | 0x4000;
        }
        return 0;
    case 0xAD:
        return obj->scriptState;
    case 0xAE:
        return obj->xz_velocity;
    case 0xAF: {
        ActorExtension *owner = obj->extension;

        if (owner->hangover != 0) {
            return 2;
        }
        if (owner->drunkenness != 0) {
            return 1;
        }
        return 0;
    }
    case 0xB2:
        /* word 0 to 2: unk2E4, unk2E8, unk2EC */
        return (&obj->unk2E4.w)[arg2[2]];
    case 0xB4:
        return obj->lastHitBy;
    case 0xB5:
        result = obj->lastHitBy;
        if (result & 0x80) {
            return gActors[result & ~0x80].interaction_state;
        }
        return 0xFFFF;
    case 0xB6: {
        u8 *flags = &gPlayerLastAttackers[obj - gActors];
        s32 value = *flags;

        *flags &= 0x7F;
        return value;
    }
    case 0xB8:
        return obj->lookYaw;
    case 0xB9: {
        s32 x = gSpawnPaths[obj->spawnIndex][arg2[2]].x;
        s32 z = gSpawnPaths[obj->spawnIndex][arg2[2]].z;

        return ((u32)x << 16) | (z & 0xFFFF);
    }
    case 0xBA:
        return gSpawnPaths[obj->spawnIndex][arg2[2]].y;
    case 0xBB:
        if (obj->parentIndexPlusOne != 0) {
            return gActors[obj->parentIndexPlusOne - 1].spawnIndex;
        }
        return -1;
    case 0xBC:
        return obj->carriedActor;
    case 0xBE:
        return obj->y_velocity;
    case 0xBD: {
        Actor *target = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);

        dx = obj->x_position - target->x_position;
        dz = obj->z_position - target->z_position;
        return sqrtf(dx * dx + dz * dz);
    }
    case 0xBF:
        return (s32)obj->heightAboveGround * 65536.0f;
    case 0xC0:
        return ((struct GameC4DC0Owner *)obj->extension)->unk_1B;
    case 0xC1:
        return obj->extension->transport;
    case 0xC2:
        return obj->unique_id;
    case 0xC3:
        return obj->movementControl;
    case 0xC4:
        return obj->taskAttributes;
    case 0xC5:
        return obj->disable_run;
    case 0xC7:
        if (obj->goalPathNode == 0xFF) {
            return 1;
        }
        return obj->taskAttributes & 0x800;
    case 0xDB:
        if (arg2[2] == 1) {
            if (obj->pathNode == 0xFF) {
                return 0xFF;
            }
            return gPathNodes[obj->pathNode].id;
        }
        if (obj->goalPathNode == 0xFF) {
            return 0xFF;
        }
        return gPathNodes[obj->goalPathNode].id;
    case 0xC8: {
        f32 x;
        f32 y;
        f32 z;
        s32 found;
        s32 dist;
        s32 dist2;

        if (obj->pathNode == 0xFF || obj->goalPathNode == 0xFF) {
            return 0;
        }
        found = path_node_get_position(obj->pathNode, &x, &y, &z);
        if (found != 0) {
            x -= obj->x_position;
            y -= obj->y_position;
            z -= obj->z_position;
            dist = (s32)sqrtf(x * x + y * y + z * z) + obj->goalPathDistance;
            if (obj->pathNode != obj->goalPathNode) {
                found = path_node_get_position(obj->goalPathNode, &x, &y, &z);
                if (found != 0) {
                    x -= obj->x_position;
                    y -= obj->y_position;
                    z -= obj->z_position;
                    dist2 = sqrtf(x * x + y * y + z * z);
                    if (dist < dist2) {
                        dist = dist2;
                    }
                }
            }
        } else {
            dist = -1;
        }
        return dist;
    }
    case 0xC9:
        return path_nodes_group_at_height(obj->y_position);
    case 0xCA: {
        u8 none = 0xFF;

        if (obj->pathNode != 0xFF) {
            return gPathNodes[obj->pathNode].id;
        }
        gPathNodeSearchHint = obj->pathNodeHints[1];
        result = func_15086098(obj->x_position, obj->y_position, obj->z_position, 0, 0, &none, &none);
        obj->pathNodeHints[1] = result;
        if (result != 0xFF) {
            return gPathNodes[result].id;
        }
        return 0xFF;
    }
    case 0xCB: {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 hitX;
        f32 hitY;
        f32 hitZ;
        f32 hitDist;
        f32 dist;

        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        if (other == NULL) {
            return 0;
        }
        dx = other->x_position - obj->x_position;
        dy = other->y_position - obj->y_position;
        dz = other->z_position - obj->z_position;
        dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (collision_cast_ray(obj->x_position, obj->y_position + 100.0f, obj->z_position, dx, dy, dz, NULL, NULL, &hitX, &hitY, &hitZ, &hitDist, NULL, NULL, 0.0f) == 0) {
            return dist;
        }
        if (dist < hitDist) {
            if (path_links_find_crossing(obj->x_position, obj->y_position, obj->z_position, dx, dz) > 0.0f) {
                return 0;
            }
            return dist;
        }
        return 0;
    }
    case 0xCC: {
        Zone *entry = zone_find_at_point(3, 11, obj->x_position, obj->y_position, obj->z_position);
        s32 index;

        if (entry == NULL) {
            return -1;
        }
        index = entry - gZones;
        return index;
    }
    case 0xCF: {
        u8 node;
        s32 i;
        s32 n;
        s8 count;
        s8 extra;
        u8 list[16];

        extra = 0;
        n = arg2[2];
        count = 0;
        for (i = 0; i < n; i++) {
            list[count] = path_node_find_index_by_id(arg2[i + 3]);
            if (list[count] != 0xFF) {
                count++;
            }
        }
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): n holds the loop bound then the
        // returned node; the ROM keeps both in t0 and stores both to the one home sp+0x13C (sw at 0x1509A8E4 and
        // 0x1509A958); a separate local scores 713.
        n = -1;
        if (count != 0) {
            node = func_15086098(obj->x_position, obj->y_position, obj->z_position, count, extra, list, &extra);
            D_80087298 = 0xFF;
            if (node != 0xFF) {
                func_15086364(node, count, extra, list, &extra);
            }
            if (D_80087298 != 0xFF) {
                n = gPathNodes[D_80087298].id;
            }
        }
        return n;
    }
    case 0xD0: {
        s32 dist;
        f32 x;
        f32 y;
        f32 z;
        s32 point;

        point = path_node_find_index_by_id(arg2[2]);
        if (path_node_get_position(point, &x, &y, &z) != 0) {
            x -= obj->x_position;
            z -= obj->z_position;
            dist = sqrtf(x * x + z * z);
        } else {
            dist = 30000;
        }
        return dist;
    }
    case 0xCD: {
        f32 diff;
        f32 angle;
        f32 target;
        f32 facing;

        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        angle = (math_heading(other->x_position - obj->x_position, obj->z_position - other->z_position, 0) + 0x4000) * 0.005493164f;
        facing = obj->yaw;
        target = math_wrap_degrees(angle);
        diff = math_wrap_degrees(facing);
        diff = math_wrap_degrees(diff - target);
        if (diff > 180.0f) {
            diff = -360.0f + diff;
        }
        if (arg2[3] == 1 && diff < 0.0f) {
            diff = -diff;
        }
        return diff;
    }
    case 0xCE: {
        f32 dx;
        f32 dz;
        f32 dist;
        f32 angle;

        other = (Actor *)actor_find_by_spawn_index(arg2[2] & 0xFFFF0FFF);
        dx = other->x_position - obj->x_position;
        dz = other->z_position - obj->z_position;
        dist = sqrtf(dx * dx + dz * dz);
        angle = (u32)math_heading(dist, other->y_position - obj->y_position, 0) * 0.005493164f;
        angle = math_wrap_degrees(angle);
        if (angle > 180.0f) {
            angle = -360.0f + angle;
        }
        if (arg2[3] == 1 && angle < 0.0f) {
            angle = -angle;
        }
        return angle;
    }
    case 0xD1: {
        s32 flags = obj->moveFlags;

        obj->moveFlags = flags & 0xFEFF;
        return flags & 0x100;
    }
    case 0xD2: {
        s32 flags = obj->moveFlags;

        obj->moveFlags = flags & 0xFDFF;
        return flags & 0x200;
    }
    case 0xD4: {
        ActorExtension *owner = obj->extension;
        s32 result = 0;

        if (owner != NULL) {
            result = owner->currentAction;
        }
        return result;
    }
    case 0xD3: {
        ActorExtension *owner = obj->extension;
        s32 result = 0;

        if (owner != NULL) {
            switch (owner->availableAction & 0x7F) {
            case 0x3:
            case 0x9:
            case 0x15:
                return 2;
            case 0x21:
            case 0x22:
                return 3;
            case 0x14:
            case 0x16:
            case 0x18:
            case 0x23:
            case 0x24:
            case 0x37:
            case 0x38:
            case 0x39:
            case 0x3F:
            case 0x41:
                result = 1;
                break;
            }
        }
        return result;
    }
    case 0xD5:
        return match_is_free_for_all();
    case 0xD6:
        return match_update_ranking();
    case 0xD7:
        if (obj->fallStartY - obj->y_position > 600.0f && obj->waterY == -10000.0f) {
            return 1;
        }
        return 0;
    case 0xD8:
        return obj->in_water;
    case 0xD9:
        if (obj->unkA9 == 2) {
            return 1;
        }
        return 0;
    case 0xDA:
        return obj->groundY;
    case 0xDC:
        if (obj->extension->snipedTimer != 0) {
            return obj->extension->snipedByActorIndex | 0x80;
        }
        return 0;
    case 0xDD:
        if (obj->extension != NULL) {
            return obj->extension->doorWalkTimer;
        }
        return 0;
    case 0xDE:
        return obj - gActors;
    case 0xC6: {
        s32 index = obj - gActors;

        if (index >= 0 && index < gPlayerCountWithBots) {
            return player_get_stat(index, 6);
        }
        break;
    }
    case 0xDF:
        if (obj->extension != NULL) {
            return obj->extension->ammoCount;
        }
        return 0;
    case 0xE0:
        return obj->y_scale * 65536.0f;
    case 0xE1:
        return obj->immune;
    case 0xE2:
        return obj->extension->matrix_physics;
    case 0xE3:
        return gPlayerDeathScriptValue;
    case 0xE4:
        return gRespawnAfterDeath;
    case 0xE5:
        return obj->touchedIndexPlusOne;
    case 0xE6:
        if (obj->touchedIndexPlusOne != 0) {
            other = &gActors[obj->touchedIndexPlusOne - 1];
            obj->touchedIndexPlusOne = 0;
            if (other->id == arg2[2]) {
                return 1;
            }
            return 0;
        }
        return 0;
    case 0xE7: {
        GameSpatialPoint *points = gSpawnPaths[obj->spawnIndex];
        s32 count = gSpawnPathLengths[obj->spawnIndex];
        s32 best = -1;
        s32 x;
        s32 z;
        s32 maxDist;
        s32 minDist;
        s32 i;
        u32 dist;
        u32 dz;
        s32 id;
        Actor *target;

        if (points != NULL && count != 0) {
            // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has one more home below best (sp+0xCC) that no instruction
            // touches, so it does not show which value owns it; 712 with the mask in the call.
            id = arg2[2] & 0xFFFF0FFF;
            target = (Actor *)actor_find_by_spawn_index(id);
            x = target->x_position;
            z = target->z_position;
            maxDist = 100000000;
            minDist = -1;
            if (gEventArgumentCount >= 4) {
                actorRange = arg2[3];
                minDist = actorRange * actorRange;
                if (gEventArgumentCount >= 5) {
                    actorRange = arg2[4];
                    maxDist = actorRange * actorRange;
                }
            }
            for (i = 0; i < count; i++, points++) {
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the x delta
                // then the squared distance; both are in v1 (0x1509B054, 0x1509B06C), which is register evidence only;
                // a separate x delta scores 380 at best.
                dist = (u32)points->x - x;
                dz = (u32)points->z - z;
                dist = dz * dz + dist * dist;
                if ((s32)dist < maxDist && minDist < (s32)dist) {
                    best = i;
                    maxDist = dist;
                }
            }
        }
        return best;
    }
    case 0xE8:
        return obj->animationId.uh;
    case 0xE9:
        return ((struct GameC4DC0Owner *)obj->extension)->unk_51;
    case 0xEA: {
        // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has room for two more locals here that no instruction touches;
        // 895 with arg2[2] and arg2[3] in the call.
        s32 type = arg2[2];
        s32 count = arg2[3];
        ActorAttachment *anim = actor_find_attachment(obj, type, count);

        if (anim != NULL) {
            return anim->unk_38;
        }
        return 0;
    }
    case 0xEB: {
        s32 x = arg2[2];
        s32 z = arg2[3];
        f32 radius = arg2[4];
        f32 length;
        Vec3f *d;
        Vec3f delta;
        f32 distSq;
        f32 scale;

        // RULE-EXCEPTION: interchangeable form, the ROM reloads delta.x and delta.z after storing them (sp+0x7C at
        // 0x1509B268, sp+0x84 at 0x1509B270), as access through a pointer does; 350 with direct member access.
        d = &delta;
        d->x = obj->x_position - x;
        d->y = 0.0f;
        d->z = obj->z_position - z;
        distSq = d->z * d->z + d->x * d->x;
        if (distSq <= radius * radius) {
            x = obj->x_position;
            z = obj->z_position;
        } else {
            // RULE-EXCEPTION: frame, the ROM frame (0x1E0) has one more home above delta that no instruction touches, so
            // it does not show which value owns it; 712 with sqrtf() in the division.
            length = sqrtf(distSq);
            scale = radius / length;
            d->x *= scale;
            d->z *= scale;
            x = d->x + x;
            z = d->z + z;
        }
        return ((u32)x << 16) | (z & 0xFFFF);
    }
    case 0xEC:
        return obj->extension->climbZone;
    case 0xED:
        return gControllerPressed[arg0];
    case 0xEE: {
        f32 offsetX;
        f32 offsetY;
        f32 offsetZ;
        s16 x;
        s16 z;

        math_heading_offset(obj->facingAngle + 0x8000, arg2[2], 0.0f, &offsetX, &offsetZ, &offsetY);
        x = (s16)obj->x_position + offsetX;
        z = (s16)obj->z_position + offsetZ;
        return ((u32)x << 16) | (z & 0xFFFF);
    }
    case 0xEF:
        return obj->interaction_state;
    case 0xF0:
        return gMatchPlaces[obj->team];
    case 0xF1:
        return (obj->hiddenViews & 0xF) == 0xF;
    case 0xF2:
        if (obj->carriedActor != 0) {
            return gActors[obj->carriedActor].spawnIndex | 0x2000;
        }
        return 0;
    case 0xF3:
        if (obj->unkA9 == 2) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
    return 0;
}
