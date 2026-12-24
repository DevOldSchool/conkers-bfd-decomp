#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_C9EC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_dependency_core.md
 */

/* ROM-verified 0x14-byte records; names identify tasks/scenes when present. */
typedef struct ResourceDescriptor {
    const char *name;
    s32 packed_id;
    u16 field_8;
    u16 field_A;
    const u16 *dependencies;
    const u16 *related_dependencies;
} ResourceDescriptor;

/*
 * Assets each descriptor below depends on, as descriptor indices ending with
 * 0xFFFF. This unit's .rodata, 0x8009E470-0x8009F0C4, holds these lists and
 * then the descriptor names.
 * Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 D_8009E470[] = { 0xFFFF };
const u16 D_8009E474[] = { 191, 0xFFFF };
const u16 D_8009E478[] = { 0xFFFF };
const u16 D_8009E47C[] = { 1, 0xFFFF };
const u16 D_8009E480[] = { 0, 0xFFFF };
const u16 D_8009E484[] = { 0, 0xFFFF };
const u16 D_8009E488[] = { 2, 0xFFFF };
const u16 D_8009E48C[] = { 191, 0xFFFF };
const u16 D_8009E490[] = { 4, 1, 0xFFFF };
const u16 D_8009E498[] = { 4, 0xFFFF };
const u16 D_8009E49C[] = { 8, 5, 1, 4, 0xFFFF };
const u16 D_8009E4A8[] = { 6, 0xFFFF };
const u16 D_8009E4AC[] = { 5, 7, 192, 0xFFFF };
const u16 D_8009E4B4[] = { 114, 10, 0xFFFF };
const u16 D_8009E4BC[] = { 114, 10, 73, 72, 74, 86, 0xFFFF };
const u16 D_8009E4CC[] = { 114, 10, 0xFFFF };
const u16 D_8009E4D4[] = { 114, 10, 0xFFFF };
const u16 D_8009E4DC[] = { 11, 0xFFFF };
const u16 D_8009E4E0[] = { 10, 0xFFFF };
const u16 D_8009E4E4[] = { 44, 0xFFFF };
const u16 D_8009E4E8[] = { 194, 10, 0xFFFF };
const u16 D_8009E4F0[] = { 192, 10, 19, 0xFFFF };
const u16 D_8009E4F8[] = { 20, 0xFFFF };
const u16 D_8009E4FC[] = { 21, 19, 0xFFFF };
const u16 D_8009E504[] = { 22, 0xFFFF };
const u16 D_8009E508[] = { 23, 0xFFFF };
const u16 D_8009E50C[] = { 133, 0xFFFF };
const u16 D_8009E510[] = { 26, 0xFFFF };
const u16 D_8009E514[] = { 192, 21, 0xFFFF };
const u16 D_8009E51C[] = { 20, 118, 119, 133, 120, 0xFFFF };
const u16 D_8009E528[] = { 28, 0xFFFF };
const u16 D_8009E52C[] = { 194, 0xFFFF };
const u16 D_8009E530[] = { 160, 0xFFFF };
const u16 D_8009E534[] = { 114, 17, 10, 14, 0xFFFF };
const u16 D_8009E540[] = { 114, 17, 10, 14, 73, 0xFFFF };
const u16 D_8009E54C[] = { 43, 0xFFFF };
const u16 D_8009E550[] = { 29, 20, 118, 119, 133, 26, 0xFFFF };
const u16 D_8009E560[] = { 122, 0xFFFF };
const u16 D_8009E564[] = { 123, 0xFFFF };
const u16 D_8009E568[] = { 196, 123, 0xFFFF };
const u16 D_8009E570[] = { 21, 0xFFFF };
const u16 D_8009E574[] = { 32, 31, 0xFFFF };
const u16 D_8009E57C[] = { 126, 0xFFFF };
const u16 D_8009E580[] = { 35, 0xFFFF };
const u16 D_8009E584[] = { 36, 0xFFFF };
const u16 D_8009E588[] = { 37, 0xFFFF };
const u16 D_8009E58C[] = { 44, 38, 114, 73, 0xFFFF };
const u16 D_8009E598[] = { 44, 38, 114, 73, 68, 0xFFFF };
const u16 D_8009E5A4[] = { 44, 114, 74, 68, 0xFFFF };
const u16 D_8009E5B0[] = { 45, 0xFFFF };
const u16 D_8009E5B4[] = { 45, 0xFFFF };
const u16 D_8009E5B8[] = { 49, 60, 0xFFFF };
const u16 D_8009E5C0[] = { 45, 0xFFFF };
const u16 D_8009E5C4[] = { 51, 0xFFFF };
const u16 D_8009E5C8[] = { 49, 0xFFFF };
const u16 D_8009E5CC[] = { 45, 0xFFFF };
const u16 D_8009E5D0[] = { 55, 0xFFFF };
const u16 D_8009E5D4[] = { 0xFFFF };
const u16 D_8009E5D8[] = { 68, 53, 0xFFFF };
const u16 D_8009E5E0[] = { 10, 21, 193, 0xFFFF };
const u16 D_8009E5E8[] = { 22, 0xFFFF };
const u16 D_8009E5EC[] = { 45, 0xFFFF };
const u16 D_8009E5F0[] = { 62, 0xFFFF };
const u16 D_8009E5F4[] = { 51, 0xFFFF };
const u16 D_8009E5F8[] = { 60, 51, 0xFFFF };
const u16 D_8009E600[] = { 61, 51, 0xFFFF };
const u16 D_8009E608[] = { 51, 0xFFFF };
const u16 D_8009E60C[] = { 61, 64, 63, 0xFFFF };
const u16 D_8009E614[] = { 62, 0xFFFF };
const u16 D_8009E618[] = { 65, 0xFFFF };
const u16 D_8009E61C[] = { 67, 0xFFFF };
const u16 D_8009E620[] = { 68, 0xFFFF };
const u16 D_8009E624[] = { 71, 0xFFFF };
const u16 D_8009E628[] = { 75, 0xFFFF };
const u16 D_8009E62C[] = { 76, 0xFFFF };
const u16 D_8009E630[] = { 76, 0xFFFF };
const u16 D_8009E634[] = { 76, 0xFFFF };
const u16 D_8009E638[] = { 136, 0xFFFF };
const u16 D_8009E63C[] = { 69, 0xFFFF };
const u16 D_8009E640[] = { 69, 85, 0xFFFF };
const u16 D_8009E648[] = { 69, 81, 85, 0xFFFF };
const u16 D_8009E650[] = { 69, 81, 0xFFFF };
const u16 D_8009E658[] = { 69, 81, 83, 0xFFFF };
const u16 D_8009E660[] = { 83, 0xFFFF };
const u16 D_8009E664[] = { 70, 0xFFFF };
const u16 D_8009E668[] = { 32, 31, 120, 26, 0xFFFF };
const u16 D_8009E674[] = { 69, 79, 71, 0xFFFF };
const u16 D_8009E67C[] = { 69, 136, 71, 0xFFFF };
const u16 D_8009E684[] = { 71, 0xFFFF };
const u16 D_8009E688[] = { 79, 0xFFFF };
const u16 D_8009E68C[] = { 72, 0xFFFF };
const u16 D_8009E690[] = { 34, 0xFFFF };
const u16 D_8009E694[] = { 87, 0xFFFF };
const u16 D_8009E698[] = { 88, 0xFFFF };
const u16 D_8009E69C[] = { 88, 0xFFFF };
const u16 D_8009E6A0[] = { 89, 103, 0xFFFF };
const u16 D_8009E6A8[] = { 104, 0xFFFF };
const u16 D_8009E6AC[] = { 34, 0xFFFF };
const u16 D_8009E6B0[] = { 88, 0xFFFF };
const u16 D_8009E6B4[] = { 104, 96, 91, 0xFFFF };
const u16 D_8009E6BC[] = { 107, 0xFFFF };
const u16 D_8009E6C0[] = { 107, 0xFFFF };
const u16 D_8009E6C4[] = { 110, 0xFFFF };
const u16 D_8009E6C8[] = { 107, 0xFFFF };
const u16 D_8009E6CC[] = { 179, 0xFFFF };
const u16 D_8009E6D0[] = { 89, 0xFFFF };
const u16 D_8009E6D4[] = { 110, 0xFFFF };
const u16 D_8009E6D8[] = { 178, 0xFFFF };
const u16 D_8009E6DC[] = { 180, 0xFFFF };
const u16 D_8009E6E0[] = { 181, 0xFFFF };
const u16 D_8009E6E4[] = { 182, 191, 0xFFFF };
const u16 D_8009E6EC[] = { 88, 0xFFFF };
const u16 D_8009E6F0[] = { 102, 0xFFFF };
const u16 D_8009E6F4[] = { 94, 0xFFFF };
const u16 D_8009E6F8[] = { 104, 179, 0xFFFF };
const u16 D_8009E700[] = { 105, 0xFFFF };
const u16 D_8009E704[] = { 130, 0xFFFF };
const u16 D_8009E708[] = { 131, 0xFFFF };
const u16 D_8009E70C[] = { 113, 0xFFFF };
const u16 D_8009E710[] = { 114, 0xFFFF };
const u16 D_8009E714[] = { 10, 23, 21, 25, 194, 0xFFFF };
const u16 D_8009E720[] = { 45, 52, 20, 0xFFFF };
const u16 D_8009E728[] = { 117, 0xFFFF };
const u16 D_8009E72C[] = { 118, 119, 133, 0xFFFF };
const u16 D_8009E734[] = { 118, 0xFFFF };
const u16 D_8009E738[] = { 132, 0xFFFF };
const u16 D_8009E73C[] = { 80, 0xFFFF };
const u16 D_8009E740[] = { 134, 0xFFFF };
const u16 D_8009E744[] = { 135, 0xFFFF };
const u16 D_8009E748[] = { 136, 0xFFFF };
const u16 D_8009E74C[] = { 158, 159, 0xFFFF };
const u16 D_8009E754[] = { 138, 0xFFFF };
const u16 D_8009E758[] = { 143, 0xFFFF };
const u16 D_8009E75C[] = { 140, 0xFFFF };
const u16 D_8009E760[] = { 139, 0xFFFF };
const u16 D_8009E764[] = { 162, 0xFFFF };
const u16 D_8009E768[] = { 142, 0xFFFF };
const u16 D_8009E76C[] = { 165, 0xFFFF };
const u16 D_8009E770[] = { 145, 0xFFFF };
const u16 D_8009E774[] = { 197, 0xFFFF };
const u16 D_8009E778[] = { 195, 0xFFFF };
const u16 D_8009E77C[] = { 158, 0xFFFF };
const u16 D_8009E780[] = { 141, 0xFFFF };
const u16 D_8009E784[] = { 155, 0xFFFF };
const u16 D_8009E788[] = { 161, 0xFFFF };
const u16 D_8009E78C[] = { 162, 0xFFFF };
const u16 D_8009E790[] = { 146, 0xFFFF };
const u16 D_8009E794[] = { 147, 0xFFFF };
const u16 D_8009E798[] = { 148, 0xFFFF };
const u16 D_8009E79C[] = { 146, 0xFFFF };
const u16 D_8009E7A0[] = { 149, 0xFFFF };
const u16 D_8009E7A4[] = { 150, 0xFFFF };
const u16 D_8009E7A8[] = { 149, 0xFFFF };
const u16 D_8009E7AC[] = { 150, 149, 0xFFFF };
const u16 D_8009E7B4[] = { 151, 0xFFFF };
const u16 D_8009E7B8[] = { 152, 0xFFFF };
const u16 D_8009E7BC[] = { 152, 0xFFFF };
const u16 D_8009E7C0[] = { 156, 0xFFFF };
const u16 D_8009E7C4[] = { 154, 0xFFFF };
const u16 D_8009E7C8[] = { 156, 0xFFFF };
const u16 D_8009E7CC[] = { 144, 0xFFFF };
const u16 D_8009E7D0[] = { 164, 0xFFFF };
const u16 D_8009E7D4[] = { 39, 7, 0xFFFF };
const u16 D_8009E7DC[] = { 166, 0xFFFF };
const u16 D_8009E7E0[] = { 167, 0xFFFF };
const u16 D_8009E7E4[] = { 169, 0xFFFF };
const u16 D_8009E7E8[] = { 170, 0xFFFF };
const u16 D_8009E7EC[] = { 171, 0xFFFF };
const u16 D_8009E7F0[] = { 173, 0xFFFF };
const u16 D_8009E7F4[] = { 42, 0xFFFF };
const u16 D_8009E7F8[] = { 175, 0xFFFF };
const u16 D_8009E7FC[] = { 176, 0xFFFF };
const u16 D_8009E800[] = { 177, 0xFFFF };
const u16 D_8009E804[] = { 23, 0xFFFF };
const u16 D_8009E808[] = { 191, 1, 7, 0xFFFF };
const u16 D_8009E810[] = { 21, 192, 0xFFFF };
const u16 D_8009E818[] = { 23, 25, 193, 0xFFFF };
const u16 D_8009E820[] = { 124, 0xFFFF };
const u16 D_8009E824[] = { 173, 9, 0xFFFF };
const u16 D_8009E82C[] = { 175, 0xFFFF };
const u16 D_8009E830[] = { 191, 0xFFFF };

/*
 * This unit's .data, 0x80087430-0x80088420: one descriptor for each of the
 * 0xCC assets func_1509CA98 searches. Names identify tasks and scenes; an
 * asset without a name has NULL.
 */
ResourceDescriptor D_80087430[204] = {
    { "Training - Scarecrow", 0xA0000002, 0x29, 0xD000, D_8009E474, D_8009E470 },
    { NULL, 0x60000000, 0x29, 0xD000, D_8009E480, D_8009E470 },
    { NULL, 0x60000000, 0x29, 0xD000, D_8009E484, D_8009E470 },
    { NULL, 0x60000000, 0x29, 0xD000, D_8009E488, D_8009E470 },
    { "Training - Jumping", 0x20000003, 0x29, 0xD000, D_8009E478, D_8009E47C },
    { "Training - Frying Pan", 0x20000004, 0x29, 0xD000, D_8009E48C, D_8009E490 },
    { "Training - The Baddie", 0x20000005, 0x29, 0xD006, D_8009E498, D_8009E49C },
    { NULL, 0x60000000, 0x29, 0xD006, D_8009E4A8, D_8009E470 },
    { NULL, 0x60000000, 0x29, 0xD000, D_8009E470, D_8009E470 },
    { "Training - Waterfall Cash", 0x20000006, 0x29, 0xD000, D_8009E470, D_8009E470 },
    { "The Queen's lost her Home!", 0xA0000007, 0x6, 0xD000, D_8009E4AC, D_8009E470 },
    { "The Queen's lost her Home (again)!", 0x20000008, 0x6, 0xD000, D_8009E4B4, D_8009E4BC },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4DC, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4CC, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4D4, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4E0, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4E4, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4E8, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E470, D_8009E470 },
    { "Shoot The Beetles?", 0xA0000009, 0x6, 0xD00B, D_8009E470, D_8009E4F0 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E4F8, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD00B, D_8009E4FC, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD006, D_8009E504, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E508, D_8009E470 },
    { "Open Poo Cabin", 0xA, 0x6, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E50C, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E510, D_8009E470 },
    { "Poo Mountain Big Beetle", 0x20000010, 0x6, 0xD006, D_8009E514, D_8009E51C },
    { NULL, 0x60000000, 0x6, 0xD006, D_8009E528, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E52C, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E570, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E570, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E574, D_8009E470 },
    { "Stone Faced Island", 0xA000002F, 0x19, 0x0, D_8009E57C, D_8009E470 },
    { "Roll And Rat Start", 0xA000000B, 0x6, 0xD000, D_8009E470, D_8009E5A4 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E580, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E584, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E588, D_8009E470 },
    { "Roll And Rat?", 0x2000000C, 0x6, 0xD000, D_8009E58C, D_8009E598 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD000, D_8009E470, D_8009E470 },
    { "Windmill Exploded", 0x2000005D, 0x3B, 0xD002, D_8009E530, D_8009E470 },
    { "Bee Cavern Deep Strike", 0xA0000043, 0x27, 0x0, D_8009E534, D_8009E540 },
    { "Bee Cavern Deep Strike Return", 0x20000044, 0x27, 0x0, D_8009E54C, D_8009E470 },
    { "Feed Marvin", 0xA0000015, 0xC, 0xD000, D_8009E5E0, D_8009E5E8 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E5B0, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E5B4, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E5B8, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E5C0, D_8009E470 },
    { "Meet King Bee", 0x20000017, 0xC, 0xD000, D_8009E5C4, D_8009E470 },
    { "Sunflower Babe", 0x20000018, 0xC, 0xD000, D_8009E5C8, D_8009E5CC },
    { "Sunflower Babe Bounceable", 0x20000019, 0xC, 0xD000, D_8009E5D0, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD000, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0xC, 0xD005, D_8009E5D4, D_8009E470 },
    { "Leap Of Faith", 0xA0000016, 0xC, 0xD005, D_8009E5D8, D_8009E470 },
    { "Frankie Wants to Poke You!", 0xA000001A, 0x1, 0xD000, D_8009E5EC, D_8009E470 },
    { "Burn The Bats", 0x2000001B, 0x1, 0xD001, D_8009E5F8, D_8009E470 },
    { NULL, 0x60000000, 0x1, 0xD001, D_8009E600, D_8009E470 },
    { "Free Frankie ? ! !", 0x2000001C, 0x1, 0xD001, D_8009E608, D_8009E470 },
    { NULL, 0x60000000, 0x1, 0xD000, D_8009E5F4, D_8009E470 },
    { "Giant Haystack", 0x2000001D, 0x1, 0xD000, D_8009E60C, D_8009E470 },
    { "Barn Flipper Cash", 0x20000020, 0x1, 0xD002, D_8009E620, D_8009E470 },
    { "Terminator Haystack", 0x2000001E, 0x10, 0xD000, D_8009E618, D_8009E470 },
    { "Barn Arena Escape", 0x2000001F, 0x10, 0xD000, D_8009E61C, D_8009E470 },
    { "Meet the Toff Catfish", 0xA0000021, 0x7, 0xD000, D_8009E668, D_8009E470 },
    { "Open The Safe", 0x20000025, 0x7, 0xD001, D_8009E658, D_8009E660 },
    { NULL, 0x60000000, 0x7, 0xD001, D_8009E664, D_8009E470 },
    { "Crazy Dogfish Escapes", 0x2000002E, 0x7, 0xD002, D_8009E674, D_8009E67C },
    { NULL, 0x60000000, 0x7, 0xD002, D_8009E684, D_8009E688 },
    { NULL, 0x60000000, 0x7, 0xD000, D_8009E470, D_8009E68C },
    { "Second Safe Lock Intro", 0x20000026, 0x12, 0xD000, D_8009E624, D_8009E470 },
    { "Open The Blast Doors", 0x20000027, 0x12, 0xD000, D_8009E628, D_8009E470 },
    { "Miners helmet", 0x20000028, 0x12, 0xD000, D_8009E62C, D_8009E470 },
    { NULL, 0x60000000, 0x12, 0xD000, D_8009E630, D_8009E470 },
    { "Inside Safe Cash", 0x2000002D, 0x12, 0xD002, D_8009E638, D_8009E470 },
    { "Through The Clang's Domain", 0x20000029, 0x17, 0xD000, D_8009E634, D_8009E470 },
    { "Cog Needs His Women", 0x20000023, 0xB, 0xD000, D_8009E640, D_8009E470 },
    { NULL, 0x60000000, 0xB, 0xD000, D_8009E650, D_8009E470 },
    { "Pull The Dogfish In", 0x20000024, 0xB, 0xD000, D_8009E470, D_8009E648 },
    { NULL, 0x60000000, 0xB, 0xD000, D_8009E470, D_8009E470 },
    { "The Vampire Bats Tower", 0x20000022, 0xB, 0xD000, D_8009E63C, D_8009E470 },
    { NULL, 0x60000000, 0xB, 0xD000, D_8009E470, D_8009E470 },
    { "Rock Rollin' Cavern", 0x20000030, 0x2, 0xD000, D_8009E690, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD000, D_8009E694, D_8009E470 },
    { "Sacrifice a Baby", 0x20000033, 0x2, 0xD005, D_8009E698, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD005, D_8009E698, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD000, D_8009E6AC, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD000, D_8009E6B0, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD000, D_8009E69C, D_8009E470 },
    { "Bronto Snot Head", 0x20000034, 0x2, 0xD007, D_8009E6A0, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD000, D_8009E6A0, D_8009E470 },
    { "Worship Me", 0x20000036, 0x2, 0xD002, D_8009E6A8, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD003, D_8009E6C8, D_8009E470 },
    { "BLOW UP THE CAVERN", 0x2000003C, 0x2, 0xD006, D_8009E6CC, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD004, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x2, 0xD004, D_8009E6D0, D_8009E470 },
    { NULL, 0x60000000, 0x42, 0x0, D_8009E470, D_8009E470 },
    { "HATCH THE EGG", 0x20000031, 0x43, 0xD001, D_8009E6EC, D_8009E470 },
    { "GET BABY DINO TO CAVERN", 0x20000032, 0x43, 0xD001, D_8009E6F0, D_8009E470 },
    { "FIND UGGA HAT", 0x20000035, 0x43, 0xD000, D_8009E6F4, D_8009E470 },
    { "THROW BOMB IN NEST", 0x2000003D, 0x43, 0xD000, D_8009E6F8, D_8009E470 },
    { NULL, 0x60000000, 0x44, 0x0, D_8009E470, D_8009E470 },
    { "Rock Solid", 0x20000038, 0x31, 0xD000, D_8009E6B4, D_8009E470 },
    { "Rock Solid Roll Rock", 0x20000037, 0x31, 0xD000, D_8009E6B4, D_8009E470 },
    { NULL, 0x60000000, 0x31, 0xD000, D_8009E470, D_8009E470 },
    { "Rock Solid Cash", 0x20000039, 0x31, 0xD000, D_8009E6BC, D_8009E470 },
    { NULL, 0x60000000, 0x31, 0xD000, D_8009E6C0, D_8009E470 },
    { "MEET WEASEL BOSS", 0x2000003A, 0x31, 0xD000, D_8009E6C4, D_8009E470 },
    { "Dining Dino", 0xA0000040, 0x14, 0xD000, D_8009E708, D_8009E470 },
    { "Bugga the Knut", 0x20000041, 0x14, 0xD000, D_8009E70C, D_8009E470 },
    { "Meet The Ugga Babe", 0x20000042, 0x14, 0xD000, D_8009E710, D_8009E470 },
    { NULL, 0x60000000, 0x37, 0xD002, D_8009E710, D_8009E470 },
    { "Enter Poo Cabin", 0x8000000D, 0x2C, 0xD000, D_8009E714, D_8009E720 },
    { NULL, 0x40000000, 0x2C, 0xD000, D_8009E728, D_8009E470 },
    { NULL, 0x60000000, 0x2C, 0xD001, D_8009E470, D_8009E470 },
    { "Leave Poo Cabin", 0x2000000F, 0x2C, 0xD001, D_8009E72C, D_8009E470 },
    { NULL, 0x60000000, 0x2C, 0xD001, D_8009E470, D_8009E470 },
    { "Poo Sweetcorn Teeth", 0xA0000011, 0x35, 0xD000, D_8009E550, D_8009E470 },
    { "Poovarotti Sings", 0x20000012, 0x35, 0xD000, D_8009E560, D_8009E470 },
    { "Poovarotti Flush", 0x20000013, 0x35, 0xD000, D_8009E564, D_8009E470 },
    { NULL, 0x60000000, 0x35, 0xD000, D_8009E470, D_8009E470 },
    { "WEASEL POO SCAM", 0xA0000014, 0x37, 0xD004, D_8009E568, D_8009E470 },
    { NULL, 0x60000000, 0x19, 0x0, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x19, 0x0, D_8009E470, D_8009E470 },
    { NULL, 0x60000000, 0x19, 0x0, D_8009E470, D_8009E470 },
    { "Ugga Lava Race Start", 0xA000003E, 0x32, 0x0, D_8009E700, D_8009E470 },
    { "Ugga Lava Race", 0x2000003F, 0x32, 0x0, D_8009E704, D_8009E470 },
    { "Bull Shitters", 0xE, 0x0, 0xD000, D_8009E734, D_8009E470 },
    { NULL, 0x40000000, 0x0, 0xD000, D_8009E734, D_8009E738 },
    { "Fire Imp Frenzy", 0x2000002A, 0xA, 0xD000, D_8009E73C, D_8009E470 },
    { "Boiler Big Nuts Boss", 0x2000002B, 0xA, 0xD000, D_8009E740, D_8009E470 },
    { "Bowling Bollocks", 0x2000002C, 0xA, 0xD004, D_8009E744, D_8009E470 },
    { NULL, 0x60000000, 0xA, 0xD004, D_8009E748, D_8009E470 },
    { "Beach Assault Bloodbath", 0x2000004C, 0x4, 0xD000, D_8009E74C, D_8009E470 },
    { NULL, 0x60000000, 0x4, 0xD001, D_8009E754, D_8009E470 },
    { NULL, 0x60000000, 0x23, 0xD002, D_8009E758, D_8009E470 },
    { "Beach Sail Away", 0x2000005C, 0x4, 0x0, D_8009E75C, D_8009E470 },
    { "Lift Tunnel", 0x2000004D, 0x1B, 0xD000, D_8009E760, D_8009E470 },
    { NULL, 0x60000000, 0x1B, 0xD004, D_8009E764, D_8009E470 },
    { "Flame Tunnel", 0x2000004E, 0x1E, 0xD000, D_8009E768, D_8009E470 },
    { "Machine Gun Nest", 0x20000050, 0x26, 0xD000, D_8009E76C, D_8009E470 },
    { "Annihilation", 0x20000051, 0x26, 0xD000, D_8009E770, D_8009E470 },
    { "Execute Private Rodent?", 0x20000052, 0x1C, 0xD000, D_8009E790, D_8009E470 },
    { "Saved Private Rodent", 0x20000053, 0x1C, 0xD000, D_8009E794, D_8009E470 },
    { NULL, 0x60000000, 0x1C, 0xD000, D_8009E798, D_8009E470 },
    { "Parachute Lock", 0x20000054, 0x1C, 0xD002, D_8009E79C, D_8009E7A0 },
    { "Canyon End Tediz", 0x20000055, 0x1C, 0xD002, D_8009E7A4, D_8009E7A8 },
    { NULL, 0x60000000, 0xE, 0xD000, D_8009E7AC, D_8009E7B4 },
    { NULL, 0x60000000, 0xE, 0xD000, D_8009E7B8, D_8009E470 },
    { "Tank Blow Tunnel Door", 0x20000056, 0xE, 0xD000, D_8009E7BC, D_8009E470 },
    { "A Tank Too Far", 0x20000058, 0xE, 0xD000, D_8009E7C0, D_8009E470 },
    { "Tank Acid Tunnel", 0x20000057, 0x28, 0x0, D_8009E7C4, D_8009E470 },
    { NULL, 0x60000000, 0x28, 0x0, D_8009E7C8, D_8009E470 },
    { "Electric Eel", 0xA000004A, 0x13, 0x0, D_8009E774, D_8009E778 },
    { "Blast the wreckage", 0x2000004B, 0x13, 0x0, D_8009E774, D_8009E77C },
    { NULL, 0x60000000, 0x13, 0x0, D_8009E780, D_8009E470 },
    { "Up Periscope", 0x20000059, 0x23, 0x0, D_8009E784, D_8009E470 },
    { "War Boss", 0x2000005A, 0x23, 0x0, D_8009E788, D_8009E470 },
    { "War Boss Countdown", 0x2000005B, 0x23, 0xD002, D_8009E78C, D_8009E470 },
    { "Medical Mayhem", 0x2000004F, 0x2F, 0xD000, D_8009E7CC, D_8009E470 },
    { NULL, 0x60000000, 0x2F, 0xD000, D_8009E7D0, D_8009E470 },
    { "Horror Intro", 0xA0000045, 0x41, 0x0, D_8009E7D4, D_8009E470 },
    { "Zombie Grave Shoot", 0x20000046, 0x41, 0xD004, D_8009E7DC, D_8009E470 },
    { NULL, 0x60000000, 0x3D, 0x0, D_8009E7E0, D_8009E470 },
    { "Count Batula", 0x20000047, 0x3C, 0xD005, D_8009E7E0, D_8009E470 },
    { NULL, 0x60000000, 0x3C, 0xD005, D_8009E7E4, D_8009E470 },
    { "Zombie Fest", 0x20000048, 0x3C, 0x0, D_8009E7E8, D_8009E470 },
    { NULL, 0x60000000, 0x3C, 0x0, D_8009E7E8, D_8009E470 },
    { "Haunted Barrel Roll", 0x20000049, 0x3C, 0x0, D_8009E7EC, D_8009E470 },
    { NULL, 0x60000000, 0x41, 0x0, D_8009E7F0, D_8009E470 },
    { "Bank Entrance", 0xA000005E, 0x39, 0xD001, D_8009E7F4, D_8009E470 },
    { NULL, 0x60000000, 0x39, 0xD001, D_8009E7F8, D_8009E470 },
    { "The Vertex (TM)", 0x2000005F, 0x36, 0x0, D_8009E7FC, D_8009E470 },
    { "Bank Vault", 0x20000060, 0x3A, 0x0, D_8009E800, D_8009E470 },
    { "Blade Boardroom", 0x2000003B, 0x38, 0x0, D_8009E6D4, D_8009E470 },
    { "End Arena", 0x20000061, 0x40, 0x0, D_8009E6D8, D_8009E470 },
    { "Fight The Alien (no suit)", 0x20000062, 0x40, 0xD003, D_8009E6DC, D_8009E470 },
    { "Fight The Alien", 0x20000063, 0x40, 0xD001, D_8009E6E0, D_8009E470 },
    { "MP Heist", 0xA0000065, 0x1A, 0x0, D_8009E470, D_8009E470 },
    { "MP Tank Battle", 0x20000066, 0x24, 0x0, D_8009E470, D_8009E470 },
    { "MP Beach", 0x20000067, 0x2B, 0x0, D_8009E470, D_8009E470 },
    { "MP War", 0x20000068, 0x2D, 0x0, D_8009E470, D_8009E470 },
    { "MP Beach War", 0x20000069, 0x30, 0x0, D_8009E470, D_8009E470 },
    { "MP Volcano", 0x2000006A, 0x33, 0x0, D_8009E470, D_8009E470 },
    { "MP Tunnels", 0x2000006B, 0x34, 0x0, D_8009E470, D_8009E470 },
    { "MP Raptor", 0x2000006C, 0x3F, 0x0, D_8009E470, D_8009E470 },
    { "Introduction", 0x20000001, 0x18, 0x0, D_8009E470, D_8009E470 },
    { "The Table Problem", 0x2000006E, 0x29, 0x9, D_8009E808, D_8009E470 },
    { "The Experiment", 0x2000006F, 0x6, 0xD000, D_8009E810, D_8009E470 },
    { "A Red Squirrel", 0x20000070, 0x6, 0xD000, D_8009E818, D_8009E470 },
    { "Is That Bridge Safe", 0xA000006D, 0x39, 0x0, D_8009E804, D_8009E470 },
    { "Rocky Gets Berri", 0x20000071, 0x35, 0x0, D_8009E820, D_8009E470 },
    { NULL, 0x60000000, 0x6, 0xD01A, D_8009E824, D_8009E470 },
    { NULL, 0x60000000, 0x39, 0xD001, D_8009E82C, D_8009E470 },
    { "End of Game Cutscene and Credits", 0x20000064, 0x40, 0x0, D_8009E6E4, D_8009E470 },
    { NULL, 0x60000000, 0x1D, 0x0, D_8009E470, D_8009E470 },
    { "LogoScreen", 0xA0000000, 0x21, 0x0, D_8009E470, D_8009E470 },
    { "First Death", 0x20000072, 0x22, 0x0, D_8009E470, D_8009E470 },
    { "Ha Ha Ha Your Dead", 0x20000073, 0x18, 0x0, D_8009E830, D_8009E470 },
};

/* Resource descriptor name accessor; unnamed records return NULL. */
const char *func_1509CA10(s32 descriptor_index) {
    return D_80087430[descriptor_index].name;
}
u16 func_1509CA30(s32 arg0) {
    return D_80087430[arg0].field_8;
}
s32 func_1509CA50(s32 arg0) {
    return D_80087430[arg0].field_A & 0xFFF;
}
s32 func_1509CA78(s32 arg0) {
    return D_80087430[arg0].packed_id;
}
s32 func_1509CA98(s32 arg0) {
    s32 i = 0;

    for (; i < 204; i++) {
        if ((D_80087430[i].name != 0) && (arg0 == ((D_80087430[i].packed_id & 0x1FFFFFFF) + 1))) {
            return i;
        }
    }
    return 204;
}

s32 func_1509CB68(void) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 204; i++) {
        if (D_80087430[i].name != 0) {
            count++;
        }
    }
    return count;
}

s32 func_1509CBD4(s32 arg0) {
    const u16 *deps = D_80087430[arg0].dependencies;
    s32 i;
    s32 r;

    for (i = 0; deps[i] != 0xFFFF; i++) {
        r = func_1509CBD4(deps[i]);
        if (!(D_800D2E4C[deps[i] >> 3] & (1 << (deps[i] & 7))) || r == 0) {
            return 0;
        }
    }
    return 1;
}
extern void func_1509CE64(s32 arg0, void (*arg1)(s32));
void func_1509CCB4();

void func_1509CC94(void) {
    func_1509CCB4();
}

void func_1509CCB4(s32 arg0) {
    func_1509CE64((s32)D_80087430[arg0].dependencies, func_1509CCB4);
}

s32 func_1509CCF4(s32 arg0) {
    s32 var_s1;
    const u16 *var_s0;
    u8 *var_s4;
    s32 var_s3;
    u16 var_v1;
    u8 *temp_v0;

    var_s0 = D_80087430[arg0].related_dependencies;
    var_s1 = 0;
    var_v1 = *var_s0;
    var_s4 = D_800D2E70;
    var_s3 = 3;
    if (var_v1 != 0xFFFF) {
        do {
            temp_v0 = ((s32)var_v1 >> 3) + D_800D2E4C;
            *temp_v0 |= 1 << (var_v1 & 7);
            if (*(u8 *)((u32)var_s4 + *var_s0) != (0, var_s3)) {
                *(u8 *)((u32)var_s4 + *var_s0) = 3;
                func_1509CCB4(*var_s0);
                var_s1 += 1;
            }
            var_v1 = var_s0[1];
            var_s0 += 1;
        } while (var_v1 != 0xFFFF);
    }
    return var_s1;
}

void func_1509CDDC(s32 arg0) {
    s32 i;
    s32 count;

    func_1509CCF4(arg0);
    do {
        count = 0;
        for (i = 0; i < 0xCC; i++) {
            if (D_800D2E70[i] == 3) {
                count += func_1509CCF4(i);
            }
        }
    } while (count != 0);
}
void func_1509CE64(s32 arg0, void (*arg1)(s32)) {
    u16 *deps = (u16 *)arg0;

    for (; *deps != 0xFFFF; deps++) {
        arg1(*deps);
        D_800D2E70[*deps] = 3;
        D_800D2E4C[*deps >> 3] |= 1 << (*deps & 7);
    }
}
s32 func_1502B6BC(u32 *, s32, u32 *, s32, ...);

typedef struct GameC9EC0Reloc {
    s32 offset;
    u32 flags;
} GameC9EC0Reloc;

/* One entry of the list D_800D2FB0. The first holds the number of the others. */
typedef struct GameC9EC0Resource {
    void *data;
    s32 unk_04;
} GameC9EC0Resource;

/* What one resource entry points to; func_1509CF28 drops the top four bits of count and halves the rest. */
typedef struct GameC9EC0Data {
    s16 *unk_00;
    s32 unk_04;
    s16 *dependencies;
    u32 count;
} GameC9EC0Data;

u8 func_1509CF28(s32 arg0, s32 *arg1) {
    u8 *base;
    u32 index;
    s32 done;
    u32 count;
    GameC9EC0Reloc *reloc;
    GameC9EC0Data *resource;

    count = 0;
    base = D_800D2FB0 = (u8 *)func_1502B6BC(0, 0, &count, 3, 8, 0, arg0);
    if (base == NULL) {
        *arg1 = 0;
        return 0;
    }
    ((GameC9EC0Resource *)base)->unk_04 = count - 1;
    *arg1 = count - 1;
    for (index = 1; index < count; index++) {
        done = 0;
        reloc = *(GameC9EC0Reloc **)((u8 (*)[8])D_800D2FB0)[index];
        while (!done) {
            reloc->offset += *(s32 *)((u8 (*)[8])D_800D2FB0)[index];
            if (reloc->flags & 0x80000000) {
                done = 1;
            }
            reloc->flags &= 0x0FFFFFFF;
            reloc++;
        }
        resource = (&((GameC9EC0Resource *)base)[index - 1])[1].data;
        resource->count = (resource->count & 0x0FFFFFFF) >> 1;
    }
    return 1;
}
void func_10004074(s32 arg0);

void func_1509D054(void) {
    if (D_800D2FB0 != 0) {
        func_10004074((s32)D_800D2FB0);
        D_800D2FB0 = 0;
    }
}
s32 func_1509D08C(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    u8 *base;
    u8 *entry;
    GameC9EC0Data *resource;
    s16 *dependencies;
    s16 dependency;
    u32 index;
    u32 count;

    base = (u8 *)D_800D2FB0;
    entry = ((u8 (*)[8])base)[arg1];
    if (base == 0) {
        if (arg2 != 0) {
            *arg2 = 0xBF;
        }
        if (arg3 != 0) {
            *arg3 = 0;
        }
        return 0;
    }
    resource = ((GameC9EC0Resource *)entry)[1].data;
    if (resource == 0) {
        if (arg2 != 0) {
            *arg2 = 0xBF;
        }
        if (arg3 != 0) {
            *arg3 = 0;
        }
        return 0;
    }
    if (arg2 != 0) {
        *arg2 = resource->dependencies[0];
        resource = ((GameC9EC0Resource *)entry)[1].data;
    }
    if (arg3 != 0) {
        *arg3 = resource->unk_00[0];
        resource = ((GameC9EC0Resource *)entry)[1].data;
    }
    index = 0;
    count = resource->count;
    if (count != 0) {
        dependencies = resource->dependencies;
        do {
            dependency = *dependencies;
            index++;
            if (!(
                  D_800D2E4C[dependency >> 3] & 1 << (*dependencies & 7))) {
                return 0;
            }
            dependencies++;
        } while (index < count);
    }
    return 1;
}
