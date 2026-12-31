#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/view_box_and_visibility.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_entry_families.md
 *
 * Inventory/reference scaffold, not a compiled C implementation.
 * Every member is original assembly. The integrated GAME image and the
 * objdiff candidate assemble the maintained src/game/rendering/view_box_and_visibility.s; the
 * GLOBAL_ASM lines are kept for the independent original-span verification.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 */

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/view_box_and_visibility/view_test_box_current.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/view_box_and_visibility/view_test_box_current_return.s")

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/view_box_and_visibility/view_test_box.s")
#pragma GLOBAL_ASM("asm/nonmatchings/rendering/view_box_and_visibility/collision_list_objects_at_xz.s")
typedef struct GameD36C0CodeEntry {
    u16 byte_offset;
    s16 bit_index;
} GameD36C0CodeEntry;

typedef struct GameD36C0TreeNode {
    s16 value;
    s16 zero_offset;
    s16 one_offset;
} GameD36C0TreeNode;

#pragma GLOBAL_ASM("asm/nonmatchings/rendering/view_box_and_visibility/visibility_decode_row.s")

/*
 * This unit's .rodata section, 0x8009F6A0-0x8009F6A4 plus end-of-object
 * padding to 0x8009F6B0: the constant the handwritten code loads with lwc1.
 * Evidence: docs/evidence/boundaries/game/game_maintained_assembly.md
 * A constant stands in .rodata only as an array, so each is an array of one.
 *
 * The linked section is defined in src/game/rendering/view_box_and_visibility.s. The definition below
 * is the same bytes; it is kept for the report's C-only data comparison.
 */
const f32 gViewBoxExtentScale[1] = { 0.70710677f };
