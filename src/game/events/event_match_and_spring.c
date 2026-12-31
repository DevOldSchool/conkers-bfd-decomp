#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_match_and_spring.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct EventSpringInitArgs {
    s32 descriptor;
    s32 type;
    s32 index;
    s32 value;
} EventSpringInitArgs;

void event_init_spring(s32 descriptor, EventSpringInitArgs *record) {
    if ((record->type == 1) && (gEventArgumentCount == 3)) {
        gEventSpringVelocities[record->index] = (f32)record->value * 0.000015258789f;
        gEventSpringValues[record->index] = (f32)record->value * 0.000015258789f;
        gEventSpringInitFlags[record->index] = 1;
    }
}
/* Entry 14 of gEventNative4Handlers. The ROM code stores its two arguments to their homes and
 * returns (0x1509DFB4-0x1509DFC0). The script gets whatever was already in $v0. */
void event_native_4_class_15_noop(s32 descriptor, s32 *arguments) {
}
typedef struct MatchAndSpringArgs {
    s32 header[2];
    s32 first;
    s32 second;
    s32 third;
    s32 fourth;
} MatchAndSpringArgs;

void wipe_start_opening(s32);
void timer_display_set_enabled(s32);
s32 bot_table_init(void);
s32 bot_update_enemy_ranking(void);
s32 bot_table_update(void);
s32 bot_assign_team_targets(void);
s32 event_match_command_8_stub(s32);
s32 bot_aim_at_target(s32, s32, s32, s32, s32, s32);
s32 match_items_init(void);
s32 match_items_update(void);
s32 match_item_drop(s32, s32);
s32 bot_choose_target(void);
s32 bot_update_fire(s32);
s32 player_take_over_bot(s32, s32);
s32 path_node_find_index_by_id(s32);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
void bot_add_danger_area(f32, f32, f32, f32);
void race_entries_create(s32, s32, s32);
void race_entry_update(s32, s32, f32);
void race_entry_set_group(s32, s32);
void race_entry_set_target_side(s32, s32);
void race_entry_set_actor(s32, s32);
s32 race_entry_finish(s32, s32);
void player_clear_team_kills(s32);
void *actor_find_by_id(u8);
void actor_remove(u8 *, s32);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void math_spring_angle_to_target(f32 *, f32, f32 *, f32, f32, f32);

s32 event_command_match_and_spring(s32 descriptor, u32 command, MatchAndSpringArgs *args) {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u8 *actor;
    f32 scale;

    switch (command) {
    case 0:
        wipe_start_opening(0);
        return 0;
    case 1:
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
        hud_queue_layout_at(0x96, 0x56, 1, (s32)"%d", (args->first + 59) / 60);
        gMatchFlags |= 0x80;
        break;
    case 2:
        gTimerDisplayTicks = args->first;
        break;
    case 3:
        timer_display_set_enabled(args->first);
        return 0;
    case 4:
        return bot_table_init();
    case 5:
        return bot_update_enemy_ranking();
    case 6:
        return bot_table_update();
    case 7:
        return bot_assign_team_targets();
    case 8:
        return event_match_command_8_stub(args->first);
    case 9:
        return bot_aim_at_target(args->first, args->second, args->third, args->fourth, 0, 0);
    case 10:
        return match_items_init();
    case 11:
        return match_items_update();
    case 12:
        return match_item_drop(args->first, args->second);
    case 13:
        return bot_choose_target();
    case 14:
        return bot_update_fire(args->first);
    case 15:
        return player_take_over_bot(args->first, args->second);
    case 16:
        id = path_node_find_index_by_id(args->first);

        if (id != 0xFF) {
            path_node_get_position(id, &x, &y, &z);
            bot_add_danger_area(x, y, z, args->second);
            return 0;
        }
        break;
    case 17:
        race_entries_create(args->first, args->second, args->third);
        return 0;
    case 18:
        race_entry_update(args->first, args->second, 0.1f);
        return 0;
    case 19:
        race_entry_set_group(args->first, args->second);
        return 0;
    case 20:
        race_entry_set_target_side(args->first, args->second);
        return 0;
    case 21:
        race_entry_set_actor(args->first, args->second);
        return 0;
    case 22:
        return race_entry_finish(args->first, args->second);
    case 23:
        player_clear_team_kills(args->first);
        return 0;
    case 25:
        scale = 0.000015258789f;
        {
            Camera *view = gCameras;

            math_spring_to_target(&gEventSpringValues[args->first], args->second * scale,
                          &gEventSpringVelocities[args->first], args->third * scale,
                          args->fourth * scale, view->timeStep);
        }
        return gEventSpringValues[args->first] * 65536.0f;
    case 26:
        scale = 0.000015258789f;
        {
            Camera *view = gCameras;

            math_spring_angle_to_target(&gEventSpringValues[args->first], args->second * scale,
                          &gEventSpringVelocities[args->first], args->third * scale,
                          args->fourth * scale, view->timeStep);
        }
        return gEventSpringValues[args->first] * 65536.0f;
    case 24:
        actor = actor_find_by_id(args->first);

        if (actor != 0) {
            actor_remove(actor, 0);
        }
        break;
    }
    return 0;
}


typedef struct {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
} EventActorPosition;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 event_offset_angle_degrees(s32, s32);
s8 bot_get_next_player(void);
s32 bot_get_next_index(void);
s32 bot_update_sight(s32, s32);
s32 bot_choose_visible_player(s32);
s32 bot_get_action_range(s32);
s32 race_entry_get_side(u8 *);
s32 race_entry_get_progress(s32);
s32 race_entry_get_speed(s32);
s8 race_entry_get_lap(s32);
s32 race_entry_get_gap_by_rank(s32, s32);
s32 race_camera_is_at_path_end(void);
s16 player_get_team_kills(s32);

s32 event_query_match_and_spring(s32 descriptor, u32 query, MatchAndSpringArgs *args) {
    switch (query) {
    case 0:
        return (s32)event_offset_angle_degrees(args->first, args->second);
    case 1: {
        s32 dx = args->first - args->third;
        s32 dz = args->second - args->fourth;

        return (s32)sqrtf((f32)(dx * dx + dz * dz));
    }
    case 2:
        return bot_get_next_player();
    case 3:
        return bot_get_next_index();
    case 4:
        return bot_update_sight(args->first, args->second);
    case 5:
        return gBotSkill;
    case 6:
        return bot_choose_visible_player(args->first);
    case 7:
        return bot_get_action_range(args->first);
    case 8:
        return 0;
    case 9:
        return race_entry_get_side((u8 *)args->first);
    case 10:
        return race_entry_get_progress(args->first);
    case 11:
        return race_entry_get_speed(args->first);
    case 12:
        return race_entry_get_lap(args->first);
    case 13:
        return race_entry_get_gap_by_rank(args->first, args->second);
    case 14:
        return race_camera_is_at_path_end();
    case 15:
        return gMatchFlags & 0x40;
    case 16:
        return gOptions[args->first];
    case 17:
        return player_get_team_kills(args->first);
    case 20:
    case 21:
        return (s32)(gEventSpringValues[args->first] * 65536.0f);
    case 18: {
        EventActorPosition *actor = actor_find_by_id(args->first);

        if (actor != 0) {
            s32 dx = (s32)actor->x;
            s32 dz = (s32)actor->z;

            return ((u32)dx << 16) | (dz & 0xFFFF);
        }
        return 0;
    }
    case 19: {
        EventActorPosition *actor = actor_find_by_id(args->first);

        if (actor != 0) {
            return (s16)(s32)actor->y;
        }
        return 0;
    }
    default:
        return 0;
    }
}
