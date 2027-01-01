#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_script_interpreter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_exception_entry_family.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/events/event_script_interpreter.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * The unit's .data, 0x800885C0-0x800886E0 (six dispatch tables of labels of
 * event_script_run), is defined in that file only: C cannot name the labels, so
 * this scaffold repeats nothing of it.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/events/event_script_interpreter/event_script_run.s")
#pragma GLOBAL_ASM("asm/nonmatchings/events/event_script_interpreter/event_script_abandon.s")
