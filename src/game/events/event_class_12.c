#include "types.h"

/*
 * Reviewed source unit: src/game/events/event_class_12.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

s32 event_query_class_12_stub(s32 descriptor, s32 query, s32 *arguments) {
    return 0;
}
void game_raise_syscall(void);

s32 event_command_class_12_syscall(s32 descriptor, s32 command, s32 *arguments) {
    game_raise_syscall();
    return 0;
}
