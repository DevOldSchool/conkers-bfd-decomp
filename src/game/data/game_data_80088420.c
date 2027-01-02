#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088420-0x80088528 (264 bytes, placed with the eight zero bytes up
 * to 0x80088530).
 * Original file unknown. The tables stand between chapter_tasks's descriptor table, which ends at 0x80088420,
 * and animation_joint_matrices's placed .data at 0x80088540. Neither reader of the four handler tables links here.
 * Candidates for the handler tables, if chapter_tasks defines the descriptor table (ruling of 2026-12-23,
 * neither end proven) and event_counters the two u16 tables (not shown): the eleven units that link from the
 * one to the other, chapter_tasks, event_effect, event_swarm, event_match_and_spring, event_voice, event_music, event_placed_object, event_sound,
 * event_class_12, event_task and event_counters. The handlers themselves are functions of fourteen units, from
 * camera_point_views to event_zone.
 * The two u16 tables at the end are read by event_counters alone, which does link here, but the one-end rule
 * of 2026-12-12 does not give it the range: neither end is fixed. Its start depends on who owns the handler
 * tables, which end on the 16-byte address where the first u16 table starts, with no padding to show a
 * boundary; and after the second table come eight zero bytes and, at 0x80088530, a string that nothing
 * reads, so the end could be 0x80088530 or 0x80088540.
 * Read by: event_script_interpreter (maintained assembly, all four handler tables: native script functions 3 to 6),
 * task_scripts (event_script_query calls gEventQueryHandlers and event_script_command calls gEventCommandHandlers), event_counters (event_counters_update,
 * the two u16 tables).
 * Counts: 15 entries in each handler table; the index is bits 12-15 of a descriptor less one (event_script_interpreter
 * does not call class 0; the two C callers do not test for it). Six entries in each u16 table by fit: the index is a 4-bit field with no bound in the
 * reader, the first table has six entries up to the address of the second, and the second is written with
 * six like it; its last entry and the eight zero bytes after it could as well be more zero entries.
 * The string "%d\n" at 0x80088530, which no code or data word refers to, is in game_data_80088530.c; the
 * padding of this file's section ends before it.
 * Casts: 14 of the 39 handlers are defined with another type than their table has and are cast below.
 * Twelve take a struct of their own unit laid over the argument words (four of them with a u32 command,
 * and one returns nothing), event_destroy_swarm takes a u16, and event_native_4_class_15_noop has the
 * table's parameters but returns nothing.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

typedef struct EffectCreateArgs EffectCreateArgs;
typedef struct EffectCommandArgs EffectCommandArgs;
typedef struct SwarmCreateArgs SwarmCreateArgs;
typedef struct MatchAndSpringArgs MatchAndSpringArgs;
typedef struct EventSpringInitArgs EventSpringInitArgs;
typedef struct MusicEventArgs MusicEventArgs;
typedef struct PlacedObjectEventArgs PlacedObjectEventArgs;
typedef struct EventZoneQuery EventZoneQuery;
typedef struct SwarmEventArgs SwarmEventArgs;

s32 event_spawn_actor(s32 arg0, s32 *arg1);
s32 event_play_sound(s32 arg0, s32 *arg1);
s32 event_create_swarm(s32 descriptor, SwarmCreateArgs *args);
s32 event_create_counter(s32 arg0, s32 *arg1);
s32 event_create_effect(s32 effectId, EffectCreateArgs *command);
void event_init_spring(s32 descriptor, EventSpringInitArgs *record);

s32 event_remove_actor(s32 arg0, s32 *arg1);
s32 event_stop_sound(s32 arg0, s32 *arg1);
s32 event_destroy_swarm(s32 descriptor, u16 swarmId);
s32 event_dispatch_effect_native_4(s32 effectId, s32 *args);
void event_native_4_class_15_noop(s32 arg0, s32 *arg1);

s32 event_query_cutscene(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_actor(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_placed_object(s32 arg0, s32 arg1, PlacedObjectEventArgs *arg2);
s32 event_query_zone(s32 arg0, u32 arg1, EventZoneQuery *arg2);
s32 event_query_task(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_voice(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_sound(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_swarm(s32 swarmId, s32 query, SwarmEventArgs *args);
s32 event_query_camera(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_music(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_counter(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_class_12_stub(s32 arg0, s32 arg1, s32 *arg2);
s32 event_query_effect(s32 effectId, s32 query, s32 *args);
s32 event_query_match_and_spring(s32 descriptor, u32 query, MatchAndSpringArgs *args);

s32 event_command_cutscene(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_actor(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_placed_object(s32 arg0, s32 arg1, PlacedObjectEventArgs *arg2);
s32 event_command_zone(s32 arg0, s32 arg1, s32 *arg2);
s32 task_command(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_voice(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_sound(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_swarm(s32 swarmId, s32 command, SwarmEventArgs *args);
s32 event_command_camera(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_music(s32 tune, u32 kind, MusicEventArgs *args);
s32 event_command_counter(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_class_12_syscall(s32 arg0, s32 arg1, s32 *arg2);
s32 event_command_effect(s32 effectId, s32 command, EffectCommandArgs *args);
s32 event_command_match_and_spring(s32 descriptor, u32 command, MatchAndSpringArgs *args);

/* The handlers of the script's native functions 3 and 4, by descriptor class 1 to 15. event_script_interpreter calls an
 * entry with the descriptor without its class and the address of the script's argument words, and gives the
 * result back to the script. No C code calls these two tables. */
s32 (*gEventNative3Handlers[15])(s32, s32 *) = {
    NULL,
    event_spawn_actor,
    NULL,
    NULL,
    NULL,
    NULL,
    event_play_sound,
    (s32 (*)(s32, s32 *))event_create_swarm,
    NULL,
    NULL,
    event_create_counter,
    NULL,
    NULL,
    (s32 (*)(s32, s32 *))event_create_effect,
    (s32 (*)(s32, s32 *))event_init_spring,
};
s32 (*gEventNative4Handlers[15])(s32, s32 *) = {
    NULL,
    event_remove_actor,
    NULL,
    NULL,
    NULL,
    NULL,
    event_stop_sound,
    (s32 (*)(s32, s32 *))event_destroy_swarm,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    event_dispatch_effect_native_4,
    (s32 (*)(s32, s32 *))event_native_4_class_15_noop,
};

/* The handlers of native functions 5 and 6: the descriptor without its class, a command and the address of
 * the argument words. event_script_query and event_script_command of task_scripts pass gEventScriptArguments for the
 * argument words. */
s32 (*gEventQueryHandlers[15])(s32, s32, s32 *) = {
    event_query_cutscene,
    event_query_actor,
    (s32 (*)(s32, s32, s32 *))event_query_placed_object,
    (s32 (*)(s32, s32, s32 *))event_query_zone,
    event_query_task,
    event_query_voice,
    event_query_sound,
    (s32 (*)(s32, s32, s32 *))event_query_swarm,
    event_query_camera,
    event_query_music,
    event_query_counter,
    event_query_class_12_stub,
    NULL,
    event_query_effect,
    (s32 (*)(s32, s32, s32 *))event_query_match_and_spring,
};
s32 (*gEventCommandHandlers[15])(s32, s32, s32 *) = {
    event_command_cutscene,
    event_command_actor,
    (s32 (*)(s32, s32, s32 *))event_command_placed_object,
    event_command_zone,
    task_command,
    event_command_voice,
    event_command_sound,
    (s32 (*)(s32, s32, s32 *))event_command_swarm,
    event_command_camera,
    (s32 (*)(s32, s32, s32 *))event_command_music,
    event_command_counter,
    event_command_class_12_syscall,
    NULL,
    (s32 (*)(s32, s32, s32 *))event_command_effect,
    (s32 (*)(s32, s32, s32 *))event_command_match_and_spring,
};

/* By the kind of a counter of event_counters (event_counters_update): the time, in the units of gFrameTicks, after which
 * the counter goes up by one, and the count at which it starts again from zero, 0 for never. 20864 is
 * 0x5180. */
u16 gEventCounterTickIntervals[6] = { 2, 6, 60, 3600, 20864, 0 };
u16 gEventCounterModuli[6] = { 0, 10, 60, 60, 24, 0 };
