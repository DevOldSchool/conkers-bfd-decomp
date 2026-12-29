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
const u16 gTaskNoDependencies[] = { 0xFFFF };
const u16 D_8009E474[] = { TASK_INTRODUCTION, 0xFFFF };
const u16 D_8009E478[] = { 0xFFFF };
const u16 D_8009E47C[] = { TASK_TRAINING_CURE_HANG_OVER, 0xFFFF };
const u16 D_8009E480[] = { TASK_TRAINING_DRUNKEN_SCARECROW, 0xFFFF };
const u16 D_8009E484[] = { TASK_TRAINING_DRUNKEN_SCARECROW, 0xFFFF };
const u16 D_8009E488[] = { TASK_TRAINING_BEARDY_HELIUM, 0xFFFF };
const u16 D_8009E48C[] = { TASK_INTRODUCTION, 0xFFFF };
const u16 D_8009E490[] = { TASK_TRAINING_JUMPING, TASK_TRAINING_CURE_HANG_OVER, 0xFFFF };
const u16 D_8009E498[] = { TASK_TRAINING_JUMPING, 0xFFFF };
const u16 D_8009E49C[] = {
    TASK_TRAINING_DOORS, TASK_TRAINING_FRYING_PAN, TASK_TRAINING_CURE_HANG_OVER,
    TASK_TRAINING_JUMPING, 0xFFFF
};
const u16 D_8009E4A8[] = { TASK_TRAINING_THE_BADDIE_INTRO, 0xFFFF };
const u16 D_8009E4AC[] = {
    TASK_TRAINING_FRYING_PAN, TASK_TRAINING_THE_BADDIE, TASK_THE_TABLE_PROBLEM, 0xFFFF
};
const u16 D_8009E4B4[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 D_8009E4BC[] = {
    TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 73, 72, 74, TASK_RAMPARTS_CASH, 0xFFFF
};
const u16 D_8009E4CC[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 D_8009E4D4[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 D_8009E4DC[] = { TASK_THE_BEE_HIVE_AGAIN_WITH_CUTSCENE, 0xFFFF };
const u16 D_8009E4E0[] = { TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 D_8009E4E4[] = { TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, 0xFFFF };
const u16 D_8009E4E8[] = { TASK_A_RED_SQUIRREL, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 D_8009E4F0[] = {
    TASK_THE_TABLE_PROBLEM, TASK_THE_SAD_BEES_HIVE, TASK_BUY_CATAPULT_MANUAL, 0xFFFF
};
const u16 D_8009E4F8[] = { TASK_BEETLES_INTRO, 0xFFFF };
const u16 D_8009E4FC[] = { TASK_STOMP_THE_STUMPS, TASK_BUY_CATAPULT_MANUAL, 0xFFFF };
const u16 D_8009E504[] = { 22, 0xFFFF };
const u16 D_8009E508[] = { TASK_GAS_MASK_START, 0xFFFF };
const u16 D_8009E50C[] = { TASK_BULL_SHITTERS, 0xFFFF };
const u16 D_8009E510[] = { TASK_POO_BALL_START, 0xFFFF };
const u16 D_8009E514[] = { TASK_THE_TABLE_PROBLEM, TASK_STOMP_THE_STUMPS, 0xFFFF };
const u16 D_8009E51C[] = {
    TASK_BEETLES_INTRO, TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS, TASK_BULL_SHITTERS,
    TASK_LEAVE_POO_CABIN, 0xFFFF
};
const u16 D_8009E528[] = { TASK_POO_MOUNTAIN_BIG_BEETLE, 0xFFFF };
const u16 D_8009E52C[] = { TASK_A_RED_SQUIRREL, 0xFFFF };
const u16 D_8009E530[] = { TASK_HARBOUR_RETURN, 0xFFFF };
const u16 D_8009E534[] = {
    TASK_UGGA_BOSS, TASK_WASP_GRUB_SHOOTING, TASK_THE_SAD_BEES_HIVE,
    TASK_THE_BEE_HIVE_AGAIN_LEVEL_CUTSCENE, 0xFFFF
};
const u16 D_8009E540[] = {
    TASK_UGGA_BOSS, TASK_WASP_GRUB_SHOOTING, TASK_THE_SAD_BEES_HIVE,
    TASK_THE_BEE_HIVE_AGAIN_LEVEL_CUTSCENE, 73, 0xFFFF
};
const u16 D_8009E54C[] = { TASK_BEE_CAVERN_DEEP_STRIKE, 0xFFFF };
const u16 D_8009E550[] = {
    TASK_POO_MOUNTAIN, TASK_BEETLES_INTRO, TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS,
    TASK_BULL_SHITTERS, TASK_POO_BALL_START, 0xFFFF
};
const u16 D_8009E560[] = { TASK_POO_SWEETCORN_TEETH, 0xFFFF };
const u16 D_8009E564[] = { TASK_POO_BOSS, 0xFFFF };
const u16 D_8009E568[] = { TASK_ROCKY_GETS_BERRI, TASK_POO_BOSS, 0xFFFF };
const u16 D_8009E570[] = { TASK_STOMP_THE_STUMPS, 0xFFFF };
const u16 D_8009E574[] = { TASK_WHIRLPOOL_CLANGS, TASK_WHIRLPOOL_POO_CLANG, 0xFFFF };
const u16 D_8009E57C[] = { TASK_WEASEL_POO_SCAM, 0xFFFF };
const u16 D_8009E580[] = { TASK_ROLL_AND_RAT_START, 0xFFFF };
const u16 D_8009E584[] = { TASK_ROLL_AND_RAT_STILL_NO_MONEY, 0xFFFF };
const u16 D_8009E588[] = { TASK_ROLL_AND_RAT_STILL_NO_MONEY2, 0xFFFF };
const u16 D_8009E58C[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_ROLL_AND_RAT_STILL_NO_MONEY3, TASK_UGGA_BOSS,
    73, 0xFFFF
};
const u16 D_8009E598[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_ROLL_AND_RAT_STILL_NO_MONEY3, TASK_UGGA_BOSS,
    73, TASK_BARN_ARENA_ESCAPE, 0xFFFF
};
const u16 D_8009E5A4[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_UGGA_BOSS, 74, TASK_BARN_ARENA_ESCAPE, 0xFFFF
};
const u16 D_8009E5B0[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 D_8009E5B4[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 D_8009E5B8[] = { TASK_BARN_HATCH, TASK_POKE_THE_STACKS, 0xFFFF };
const u16 D_8009E5C0[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 D_8009E5C4[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 D_8009E5C8[] = { TASK_BARN_HATCH, 0xFFFF };
const u16 D_8009E5CC[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 D_8009E5D0[] = { TASK_SUNFLOWER_BABE, 0xFFFF };
const u16 D_8009E5D4[] = { 0xFFFF };
const u16 D_8009E5D8[] = { TASK_BARN_ARENA_ESCAPE, TASK_WATER_TOWER, 0xFFFF };
const u16 D_8009E5E0[] = {
    TASK_THE_SAD_BEES_HIVE, TASK_STOMP_THE_STUMPS, TASK_THE_EXPERIMENT, 0xFFFF
};
const u16 D_8009E5E8[] = { 22, 0xFFFF };
const u16 D_8009E5EC[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 D_8009E5F0[] = { TASK_BURN_THE_BATS, 0xFFFF };
const u16 D_8009E5F4[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 D_8009E5F8[] = { TASK_POKE_THE_STACKS, TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 D_8009E600[] = { TASK_BURN_THE_BATS_START, TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 D_8009E608[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 D_8009E60C[] = {
    TASK_BURN_THE_BATS_START, TASK_CREATE_TERMINATOR_HAYSTACK, TASK_FREE_FRANKIE, 0xFFFF
};
const u16 D_8009E614[] = { TASK_BURN_THE_BATS, 0xFFFF };
const u16 D_8009E618[] = { TASK_TERMINATOR_HAYSTACK, 0xFFFF };
const u16 D_8009E61C[] = { TASK_TERMINATOR_HAYSTACK_2, 0xFFFF };
const u16 D_8009E620[] = { TASK_BARN_ARENA_ESCAPE, 0xFFFF };
const u16 D_8009E624[] = { 71, 0xFFFF };
const u16 D_8009E628[] = { TASK_SECOND_SAFE_LOCK_INTRO, 0xFFFF };
const u16 D_8009E62C[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 D_8009E630[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 D_8009E634[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 D_8009E638[] = { TASK_BOWLING_BOLLOCKS, 0xFFFF };
const u16 D_8009E63C[] = { TASK_SNOBBY_CATFISH, 0xFFFF };
const u16 D_8009E640[] = { TASK_SNOBBY_CATFISH, TASK_VAMPIRE_BATS, 0xFFFF };
const u16 D_8009E648[] = {
    TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, TASK_VAMPIRE_BATS, 0xFFFF
};
const u16 D_8009E650[] = { TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, 0xFFFF };
const u16 D_8009E658[] = {
    TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, TASK_TURN_THE_COGS, 0xFFFF
};
const u16 D_8009E660[] = { TASK_TURN_THE_COGS, 0xFFFF };
const u16 D_8009E664[] = { TASK_OPEN_THE_SAFE, 0xFFFF };
const u16 D_8009E668[] = {
    TASK_WHIRLPOOL_CLANGS, TASK_WHIRLPOOL_POO_CLANG, TASK_LEAVE_POO_CABIN,
    TASK_POO_BALL_START, 0xFFFF
};
const u16 D_8009E674[] = { TASK_SNOBBY_CATFISH, TASK_INSIDE_SAFE_CASH, 71, 0xFFFF };
const u16 D_8009E67C[] = { TASK_SNOBBY_CATFISH, TASK_BOWLING_BOLLOCKS, 71, 0xFFFF };
const u16 D_8009E684[] = { 71, 0xFFFF };
const u16 D_8009E688[] = { TASK_INSIDE_SAFE_CASH, 0xFFFF };
const u16 D_8009E68C[] = { 72, 0xFFFF };
const u16 D_8009E690[] = { TASK_STONE_FACED_ISLAND, 0xFFFF };
const u16 D_8009E694[] = { TASK_ROCK_ROLLING_CAVERN, 0xFFFF };
const u16 D_8009E698[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 D_8009E69C[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 D_8009E6A0[] = { TASK_SACRIFICE, TASK_GET_BABY_DINO_TO_CAVERN, 0xFFFF };
const u16 D_8009E6A8[] = { TASK_FIND_UGGA_HAT, 0xFFFF };
const u16 D_8009E6AC[] = { TASK_STONE_FACED_ISLAND, 0xFFFF };
const u16 D_8009E6B0[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 D_8009E6B4[] = {
    TASK_FIND_UGGA_HAT, TASK_WORSHIP_ME, TASK_ROCKY_BOUNCERS, 0xFFFF
};
const u16 D_8009E6BC[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 D_8009E6C0[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 D_8009E6C4[] = { TASK_ROCK_SOLID_CASH, 0xFFFF };
const u16 D_8009E6C8[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 D_8009E6CC[] = { TASK_BLADE_BOARDROOM, 0xFFFF };
const u16 D_8009E6D0[] = { TASK_SACRIFICE, 0xFFFF };
const u16 D_8009E6D4[] = { TASK_ROCK_SOLID_CASH, 0xFFFF };
const u16 D_8009E6D8[] = { TASK_BANK_VAULT, 0xFFFF };
const u16 D_8009E6DC[] = { TASK_END_ARENA_START, 0xFFFF };
const u16 D_8009E6E0[] = { TASK_FIGHT_THE_ALIEN_NO_SUIT, 0xFFFF };
const u16 D_8009E6E4[] = { TASK_FIGHT_THE_ALIEN, TASK_INTRODUCTION, 0xFFFF };
const u16 D_8009E6EC[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 D_8009E6F0[] = { TASK_HATCH_THE_EGG, 0xFFFF };
const u16 D_8009E6F4[] = { TASK_BRONTO_SNOT_HEAD, 0xFFFF };
const u16 D_8009E6F8[] = { TASK_FIND_UGGA_HAT, TASK_BLADE_BOARDROOM, 0xFFFF };
const u16 D_8009E700[] = { TASK_THROW_BOMB_IN_NEST, 0xFFFF };
const u16 D_8009E704[] = { TASK_UGGA_LAVA_RACE_START, 0xFFFF };
const u16 D_8009E708[] = { TASK_UGGA_LAVA_RACE, 0xFFFF };
const u16 D_8009E70C[] = { TASK_DINING_DINO, 0xFFFF };
const u16 D_8009E710[] = { TASK_UGGA_BOSS, 0xFFFF };
const u16 D_8009E714[] = {
    TASK_THE_SAD_BEES_HIVE, TASK_GAS_MASK_START, TASK_STOMP_THE_STUMPS,
    TASK_OPEN_POO_CABIN, TASK_A_RED_SQUIRREL, 0xFFFF
};
const u16 D_8009E720[] = {
    TASK_MR_AND_MRS_CRATE, TASK_BARN_ROOF_CASH, TASK_BEETLES_INTRO, 0xFFFF
};
const u16 D_8009E728[] = { TASK_ENTER_POO_CABIN_START, 0xFFFF };
const u16 D_8009E72C[] = {
    TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS, TASK_BULL_SHITTERS, 0xFFFF
};
const u16 D_8009E734[] = { TASK_ENTER_POO_CABIN, 0xFFFF };
const u16 D_8009E738[] = { TASK_BULL_SHITTERS_TAP, 0xFFFF };
const u16 D_8009E73C[] = { TASK_DOG_FISH_NURSERY_PART1, 0xFFFF };
const u16 D_8009E740[] = { TASK_FIRE_IMP_FRENZY, 0xFFFF };
const u16 D_8009E744[] = { TASK_BOILER_BIG_NUTS, 0xFFFF };
const u16 D_8009E748[] = { TASK_BOWLING_BOLLOCKS, 0xFFFF };
const u16 D_8009E74C[] = { TASK_ELECTRIC_EEL, TASK_BLOW_UP_THE_PLANE, 0xFFFF };
const u16 D_8009E754[] = { TASK_BEACH_ASSAULT, 0xFFFF };
const u16 D_8009E758[] = { TASK_LIFT_TUNNEL_ESCAPE, 0xFFFF };
const u16 D_8009E75C[] = { TASK_BEACH_ESCAPE, 0xFFFF };
const u16 D_8009E760[] = { TASK_BUNKER_PADLOCK, 0xFFFF };
const u16 D_8009E764[] = { TASK_WAR_BOSS, 0xFFFF };
const u16 D_8009E768[] = { TASK_LIFT_TUNNEL, 0xFFFF };
const u16 D_8009E76C[] = { TASK_MEDICAL_SWITCHES, 0xFFFF };
const u16 D_8009E770[] = { TASK_MACHINE_GUN_NEST, 0xFFFF };
const u16 D_8009E774[] = { TASK_ITS_WAR, 0xFFFF };
const u16 D_8009E778[] = { TASK_THE_BANK_BRIDGE, 0xFFFF };
const u16 D_8009E77C[] = { TASK_ELECTRIC_EEL, 0xFFFF };
const u16 D_8009E780[] = { TASK_BEACH_SAIL_AWAY, 0xFFFF };
const u16 D_8009E784[] = { TASK_REMOTETANK, 0xFFFF };
const u16 D_8009E788[] = { TASK_UP_PERISCOPE, 0xFFFF };
const u16 D_8009E78C[] = { TASK_WAR_BOSS, 0xFFFF };
const u16 D_8009E790[] = { TASK_ANNIHILATION, 0xFFFF };
const u16 D_8009E794[] = { TASK_EXECUTE_PRIVATE_RODENT, 0xFFFF };
const u16 D_8009E798[] = { TASK_SAVED_PRIVATE_RODENT, 0xFFFF };
const u16 D_8009E79C[] = { TASK_ANNIHILATION, 0xFFFF };
const u16 D_8009E7A0[] = { TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 D_8009E7A4[] = { TASK_CANYON_LOCK, 0xFFFF };
const u16 D_8009E7A8[] = { TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 D_8009E7AC[] = { TASK_CANYON_LOCK, TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 D_8009E7B4[] = { TASK_CANYON_END_TEDIZ, 0xFFFF };
const u16 D_8009E7B8[] = { TASK_TANK_START, 0xFFFF };
const u16 D_8009E7BC[] = { TASK_TANK_START, 0xFFFF };
const u16 D_8009E7C0[] = { TASK_TANK_TUNNEL, 0xFFFF };
const u16 D_8009E7C4[] = { TASK_TANK_BLOW_TUNNEL_DOOR, 0xFFFF };
const u16 D_8009E7C8[] = { TASK_TANK_TUNNEL, 0xFFFF };
const u16 D_8009E7CC[] = { TASK_FLAME_TUNNEL, 0xFFFF };
const u16 D_8009E7D0[] = { TASK_MEDICAL_MAYHEM, 0xFFFF };
const u16 D_8009E7D4[] = { TASK_ROLL_AND_RAT, TASK_TRAINING_THE_BADDIE, 0xFFFF };
const u16 D_8009E7DC[] = { TASK_ZOMBIE_INTRO, 0xFFFF };
const u16 D_8009E7E0[] = { TASK_ZOMBIE_GRAVE_SHOOT, 0xFFFF };
const u16 D_8009E7E4[] = { TASK_COUNT_BATULA_START, 0xFFFF };
const u16 D_8009E7E8[] = { TASK_COUNT_BATULA, 0xFFFF };
const u16 D_8009E7EC[] = { TASK_ZOMBIE_FEST, 0xFFFF };
const u16 D_8009E7F0[] = { TASK_HAUNTED_BARREL_ROLL, 0xFFFF };
const u16 D_8009E7F4[] = { TASK_WINDMILL_EXPLODED, 0xFFFF };
const u16 D_8009E7F8[] = { TASK_BANK_ENTRANCE_START, 0xFFFF };
const u16 D_8009E7FC[] = { TASK_BANK_ENTRANCE, 0xFFFF };
const u16 D_8009E800[] = { TASK_THE_HEIST, 0xFFFF };
const u16 D_8009E804[] = { TASK_GAS_MASK_START, 0xFFFF };
const u16 D_8009E808[] = {
    TASK_INTRODUCTION, TASK_TRAINING_CURE_HANG_OVER, TASK_TRAINING_THE_BADDIE, 0xFFFF
};
const u16 D_8009E810[] = { TASK_STOMP_THE_STUMPS, TASK_THE_TABLE_PROBLEM, 0xFFFF };
const u16 D_8009E818[] = {
    TASK_GAS_MASK_START, TASK_OPEN_POO_CABIN, TASK_THE_EXPERIMENT, 0xFFFF
};
const u16 D_8009E820[] = { TASK_POO_BOSS_FLUSH, 0xFFFF };
const u16 D_8009E824[] = { TASK_HAUNTED_BARREL_ROLL, TASK_TRAINING_WATERFALL_CASH, 0xFFFF };
const u16 D_8009E82C[] = { TASK_BANK_ENTRANCE_START, 0xFFFF };
const u16 D_8009E830[] = { TASK_INTRODUCTION, 0xFFFF };

/*
 * This unit's .data, 0x80087430-0x80088420: one descriptor for each of the
 * 0xCC assets task_find_by_list_number searches. Names identify tasks and scenes; an
 * asset without a name has NULL.
 */
ResourceDescriptor gTaskTable[204] = {
    { "Training - Scarecrow", 0xA0000002, LEVEL_W1_TRAINING, 0xD000, D_8009E474, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, D_8009E480, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, D_8009E484, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, D_8009E488, gTaskNoDependencies },
    { "Training - Jumping", 0x20000003, LEVEL_W1_TRAINING, 0xD000, D_8009E478, D_8009E47C },
    { "Training - Frying Pan", 0x20000004, LEVEL_W1_TRAINING, 0xD000, D_8009E48C, D_8009E490 },
    { "Training - The Baddie", 0x20000005, LEVEL_W1_TRAINING, 0xD006, D_8009E498, D_8009E49C },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD006, D_8009E4A8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Training - Waterfall Cash", 0x20000006, LEVEL_W1_TRAINING, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "The Queen's lost her Home!", 0xA0000007, LEVEL_THE_WINDMILL, 0xD000, D_8009E4AC, gTaskNoDependencies },
    { "The Queen's lost her Home (again)!", 0x20000008, LEVEL_THE_WINDMILL, 0xD000, D_8009E4B4, D_8009E4BC },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4DC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4CC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4D4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4E0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4E4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4E8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Shoot The Beetles?", 0xA0000009, LEVEL_THE_WINDMILL, 0xD00B, gTaskNoDependencies, D_8009E4F0 },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E4F8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD00B, D_8009E4FC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD006, D_8009E504, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E508, gTaskNoDependencies },
    { "Open Poo Cabin", 0xA, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E50C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E510, gTaskNoDependencies },
    { "Poo Mountain Big Beetle", 0x20000010, LEVEL_THE_WINDMILL, 0xD006, D_8009E514, D_8009E51C },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD006, D_8009E528, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E52C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E570, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E570, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E574, gTaskNoDependencies },
    { "Stone Faced Island", 0xA000002F, LEVEL_W1_VOLCANO_INSIDE, 0x0, D_8009E57C, gTaskNoDependencies },
    { "Roll And Rat Start", 0xA000000B, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, D_8009E5A4 },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E580, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E584, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, D_8009E588, gTaskNoDependencies },
    { "Roll And Rat?", 0x2000000C, LEVEL_THE_WINDMILL, 0xD000, D_8009E58C, D_8009E598 },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Windmill Exploded", 0x2000005D, LEVEL_W1_WINDMILL_EXPLODED, 0xD002, D_8009E530, gTaskNoDependencies },
    { "Bee Cavern Deep Strike", 0xA0000043, LEVEL_W1_BEE_CAVERN, 0x0, D_8009E534, D_8009E540 },
    { "Bee Cavern Deep Strike Return", 0x20000044, LEVEL_W1_BEE_CAVERN, 0x0, D_8009E54C, gTaskNoDependencies },
    { "Feed Marvin", 0xA0000015, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5E0, D_8009E5E8 },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5B0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5B4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5B8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5C0, gTaskNoDependencies },
    { "Meet King Bee", 0x20000017, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5C4, gTaskNoDependencies },
    { "Sunflower Babe", 0x20000018, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5C8, D_8009E5CC },
    { "Sunflower Babe Bounceable", 0x20000019, LEVEL_W1_BARN_OUTSIDE, 0xD000, D_8009E5D0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD005, D_8009E5D4, gTaskNoDependencies },
    { "Leap Of Faith", 0xA0000016, LEVEL_W1_BARN_OUTSIDE, 0xD005, D_8009E5D8, gTaskNoDependencies },
    { "Frankie Wants to Poke You!", 0xA000001A, LEVEL_W1_BARN_INSIDE, 0xD000, D_8009E5EC, gTaskNoDependencies },
    { "Burn The Bats", 0x2000001B, LEVEL_W1_BARN_INSIDE, 0xD001, D_8009E5F8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_INSIDE, 0xD001, D_8009E600, gTaskNoDependencies },
    { "Free Frankie ? ! !", 0x2000001C, LEVEL_W1_BARN_INSIDE, 0xD001, D_8009E608, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_INSIDE, 0xD000, D_8009E5F4, gTaskNoDependencies },
    { "Giant Haystack", 0x2000001D, LEVEL_W1_BARN_INSIDE, 0xD000, D_8009E60C, gTaskNoDependencies },
    { "Barn Flipper Cash", 0x20000020, LEVEL_W1_BARN_INSIDE, 0xD002, D_8009E620, gTaskNoDependencies },
    { "Terminator Haystack", 0x2000001E, LEVEL_W1_BARN_ARENA, 0xD000, D_8009E618, gTaskNoDependencies },
    { "Barn Arena Escape", 0x2000001F, LEVEL_W1_BARN_ARENA, 0xD000, D_8009E61C, gTaskNoDependencies },
    { "Meet the Toff Catfish", 0xA0000021, LEVEL_W1_DOG_FISH, 0xD000, D_8009E668, gTaskNoDependencies },
    { "Open The Safe", 0x20000025, LEVEL_W1_DOG_FISH, 0xD001, D_8009E658, D_8009E660 },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD001, D_8009E664, gTaskNoDependencies },
    { "Crazy Dogfish Escapes", 0x2000002E, LEVEL_W1_DOG_FISH, 0xD002, D_8009E674, D_8009E67C },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD002, D_8009E684, D_8009E688 },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD000, gTaskNoDependencies, D_8009E68C },
    { "Second Safe Lock Intro", 0x20000026, LEVEL_W1_INSIDE_SAFE, 0xD000, D_8009E624, gTaskNoDependencies },
    { "Open The Blast Doors", 0x20000027, LEVEL_W1_INSIDE_SAFE, 0xD000, D_8009E628, gTaskNoDependencies },
    { "Miners helmet", 0x20000028, LEVEL_W1_INSIDE_SAFE, 0xD000, D_8009E62C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_INSIDE_SAFE, 0xD000, D_8009E630, gTaskNoDependencies },
    { "Inside Safe Cash", 0x2000002D, LEVEL_W1_INSIDE_SAFE, 0xD002, D_8009E638, gTaskNoDependencies },
    { "Through The Clang's Domain", 0x20000029, LEVEL_W1_DOG_FISH_NURSERY_PART1, 0xD000, D_8009E634, gTaskNoDependencies },
    { "Cog Needs His Women", 0x20000023, LEVEL_W1_COG_LAND, 0xD000, D_8009E640, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, D_8009E650, gTaskNoDependencies },
    { "Pull The Dogfish In", 0x20000024, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, D_8009E648 },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "The Vampire Bats Tower", 0x20000022, LEVEL_W1_COG_LAND, 0xD000, D_8009E63C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Rollin' Cavern", 0x20000030, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E690, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E694, gTaskNoDependencies },
    { "Sacrifice a Baby", 0x20000033, LEVEL_W1_BRONTO_CAVERN, 0xD005, D_8009E698, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD005, D_8009E698, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E6AC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E6B0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E69C, gTaskNoDependencies },
    { "Bronto Snot Head", 0x20000034, LEVEL_W1_BRONTO_CAVERN, 0xD007, D_8009E6A0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, D_8009E6A0, gTaskNoDependencies },
    { "Worship Me", 0x20000036, LEVEL_W1_BRONTO_CAVERN, 0xD002, D_8009E6A8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD003, D_8009E6C8, gTaskNoDependencies },
    { "BLOW UP THE CAVERN", 0x2000003C, LEVEL_W1_BRONTO_CAVERN, 0xD006, D_8009E6CC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD004, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD004, D_8009E6D0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_THROAT, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "HATCH THE EGG", 0x20000031, LEVEL_W1_RAPTOR_NEST, 0xD001, D_8009E6EC, gTaskNoDependencies },
    { "GET BABY DINO TO CAVERN", 0x20000032, LEVEL_W1_RAPTOR_NEST, 0xD001, D_8009E6F0, gTaskNoDependencies },
    { "FIND UGGA HAT", 0x20000035, LEVEL_W1_RAPTOR_NEST, 0xD000, D_8009E6F4, gTaskNoDependencies },
    { "THROW BOMB IN NEST", 0x2000003D, LEVEL_W1_RAPTOR_NEST, 0xD000, D_8009E6F8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_RAPTOR_NEST_FLOODED, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Solid", 0x20000038, LEVEL_W1_ROCK_SOLID, 0xD000, D_8009E6B4, gTaskNoDependencies },
    { "Rock Solid Roll Rock", 0x20000037, LEVEL_W1_ROCK_SOLID, 0xD000, D_8009E6B4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_ROCK_SOLID, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Solid Cash", 0x20000039, LEVEL_W1_ROCK_SOLID, 0xD000, D_8009E6BC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_ROCK_SOLID, 0xD000, D_8009E6C0, gTaskNoDependencies },
    { "MEET WEASEL BOSS", 0x2000003A, LEVEL_W1_ROCK_SOLID, 0xD000, D_8009E6C4, gTaskNoDependencies },
    { "Dining Dino", 0xA0000040, LEVEL_W1_DINO_ARENA, 0xD000, D_8009E708, gTaskNoDependencies },
    { "Bugga the Knut", 0x20000041, LEVEL_W1_DINO_ARENA, 0xD000, D_8009E70C, gTaskNoDependencies },
    { "Meet The Ugga Babe", 0x20000042, LEVEL_W1_DINO_ARENA, 0xD000, D_8009E710, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_U_BEND, 0xD002, D_8009E710, gTaskNoDependencies },
    { "Enter Poo Cabin", 0x8000000D, LEVEL_W1_POO_CABIN, 0xD000, D_8009E714, D_8009E720 },
    { NULL, 0x40000000, LEVEL_W1_POO_CABIN, 0xD000, D_8009E728, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_CABIN, 0xD001, gTaskNoDependencies, gTaskNoDependencies },
    { "Leave Poo Cabin", 0x2000000F, LEVEL_W1_POO_CABIN, 0xD001, D_8009E72C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_CABIN, 0xD001, gTaskNoDependencies, gTaskNoDependencies },
    { "Poo Sweetcorn Teeth", 0xA0000011, LEVEL_W1_POO_BOSS, 0xD000, D_8009E550, gTaskNoDependencies },
    { "Poovarotti Sings", 0x20000012, LEVEL_W1_POO_BOSS, 0xD000, D_8009E560, gTaskNoDependencies },
    { "Poovarotti Flush", 0x20000013, LEVEL_W1_POO_BOSS, 0xD000, D_8009E564, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_BOSS, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "WEASEL POO SCAM", 0xA0000014, LEVEL_W1_U_BEND, 0xD004, D_8009E568, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Ugga Lava Race Start", 0xA000003E, LEVEL_W1_VOLCANO_RACE, 0x0, D_8009E700, gTaskNoDependencies },
    { "Ugga Lava Race", 0x2000003F, LEVEL_W1_VOLCANO_RACE, 0x0, D_8009E704, gTaskNoDependencies },
    { "Bull Shitters", 0xE, LEVEL_W1_BULL_PADDOCK, 0xD000, D_8009E734, gTaskNoDependencies },
    { NULL, 0x40000000, LEVEL_W1_BULL_PADDOCK, 0xD000, D_8009E734, D_8009E738 },
    { "Fire Imp Frenzy", 0x2000002A, LEVEL_W2_BOILERROOM, 0xD000, D_8009E73C, gTaskNoDependencies },
    { "Boiler Big Nuts Boss", 0x2000002B, LEVEL_W2_BOILERROOM, 0xD000, D_8009E740, gTaskNoDependencies },
    { "Bowling Bollocks", 0x2000002C, LEVEL_W2_BOILERROOM, 0xD004, D_8009E744, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_BOILERROOM, 0xD004, D_8009E748, gTaskNoDependencies },
    { "Beach Assault Bloodbath", 0x2000004C, LEVEL_W2_OUTSIDE_MOLEHOLE, 0xD000, D_8009E74C, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_OUTSIDE_MOLEHOLE, 0xD001, D_8009E754, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_WARBOSS, 0xD002, D_8009E758, gTaskNoDependencies },
    { "Beach Sail Away", 0x2000005C, LEVEL_W2_OUTSIDE_MOLEHOLE, 0x0, D_8009E75C, gTaskNoDependencies },
    { "Lift Tunnel", 0x2000004D, LEVEL_W2_LIFTTUNNEL, 0xD000, D_8009E760, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_LIFTTUNNEL, 0xD004, D_8009E764, gTaskNoDependencies },
    { "Flame Tunnel", 0x2000004E, LEVEL_W2_FLAMETUNNEL, 0xD000, D_8009E768, gTaskNoDependencies },
    { "Machine Gun Nest", 0x20000050, LEVEL_W2_MACHINEGUNNEST, 0xD000, D_8009E76C, gTaskNoDependencies },
    { "Annihilation", 0x20000051, LEVEL_W2_MACHINEGUNNEST, 0xD000, D_8009E770, gTaskNoDependencies },
    { "Execute Private Rodent?", 0x20000052, LEVEL_W2_CANYON, 0xD000, D_8009E790, gTaskNoDependencies },
    { "Saved Private Rodent", 0x20000053, LEVEL_W2_CANYON, 0xD000, D_8009E794, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_CANYON, 0xD000, D_8009E798, gTaskNoDependencies },
    { "Parachute Lock", 0x20000054, LEVEL_W2_CANYON, 0xD002, D_8009E79C, D_8009E7A0 },
    { "Canyon End Tediz", 0x20000055, LEVEL_W2_CANYON, 0xD002, D_8009E7A4, D_8009E7A8 },
    { NULL, 0x60000000, LEVEL_W2_TANK_FACTORY, 0xD000, D_8009E7AC, D_8009E7B4 },
    { NULL, 0x60000000, LEVEL_W2_TANK_FACTORY, 0xD000, D_8009E7B8, gTaskNoDependencies },
    { "Tank Blow Tunnel Door", 0x20000056, LEVEL_W2_TANK_FACTORY, 0xD000, D_8009E7BC, gTaskNoDependencies },
    { "A Tank Too Far", 0x20000058, LEVEL_W2_TANK_FACTORY, 0xD000, D_8009E7C0, gTaskNoDependencies },
    { "Tank Acid Tunnel", 0x20000057, LEVEL_W2_TANKTUNNEL, 0x0, D_8009E7C4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_TANKTUNNEL, 0x0, D_8009E7C8, gTaskNoDependencies },
    { "Electric Eel", 0xA000004A, LEVEL_W2_HARBOUR, 0x0, D_8009E774, D_8009E778 },
    { "Blast the wreckage", 0x2000004B, LEVEL_W2_HARBOUR, 0x0, D_8009E774, D_8009E77C },
    { NULL, 0x60000000, LEVEL_W2_HARBOUR, 0x0, D_8009E780, gTaskNoDependencies },
    { "Up Periscope", 0x20000059, LEVEL_W2_WARBOSS, 0x0, D_8009E784, gTaskNoDependencies },
    { "War Boss", 0x2000005A, LEVEL_W2_WARBOSS, 0x0, D_8009E788, gTaskNoDependencies },
    { "War Boss Countdown", 0x2000005B, LEVEL_W2_WARBOSS, 0xD002, D_8009E78C, gTaskNoDependencies },
    { "Medical Mayhem", 0x2000004F, LEVEL_W2_LAB, 0xD000, D_8009E7CC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_LAB, 0xD000, D_8009E7D0, gTaskNoDependencies },
    { "Horror Intro", 0xA0000045, LEVEL_W3_HORROR_INTRO, 0x0, D_8009E7D4, gTaskNoDependencies },
    { "Zombie Grave Shoot", 0x20000046, LEVEL_W3_HORROR_INTRO, 0xD004, D_8009E7DC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_OUTHOUSE, 0x0, D_8009E7E0, gTaskNoDependencies },
    { "Count Batula", 0x20000047, LEVEL_W3_HAUNTED_HOUSE, 0xD005, D_8009E7E0, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_HOUSE, 0xD005, D_8009E7E4, gTaskNoDependencies },
    { "Zombie Fest", 0x20000048, LEVEL_W3_HAUNTED_HOUSE, 0x0, D_8009E7E8, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_HOUSE, 0x0, D_8009E7E8, gTaskNoDependencies },
    { "Haunted Barrel Roll", 0x20000049, LEVEL_W3_HAUNTED_HOUSE, 0x0, D_8009E7EC, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HORROR_INTRO, 0x0, D_8009E7F0, gTaskNoDependencies },
    { "Bank Entrance", 0xA000005E, LEVEL_W5_BANK_ENTRANCE, 0xD001, D_8009E7F4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W5_BANK_ENTRANCE, 0xD001, D_8009E7F8, gTaskNoDependencies },
    { "The Vertex (TM)", 0x2000005F, LEVEL_W5_BANK, 0x0, D_8009E7FC, gTaskNoDependencies },
    { "Bank Vault", 0x20000060, LEVEL_W5_BANK_END, 0x0, D_8009E800, gTaskNoDependencies },
    { "Blade Boardroom", 0x2000003B, LEVEL_W5_BLADE_BOARDROOM, 0x0, D_8009E6D4, gTaskNoDependencies },
    { "End Arena", 0x20000061, LEVEL_W5_END_ARENA, 0x0, D_8009E6D8, gTaskNoDependencies },
    { "Fight The Alien (no suit)", 0x20000062, LEVEL_W5_END_ARENA, 0xD003, D_8009E6DC, gTaskNoDependencies },
    { "Fight The Alien", 0x20000063, LEVEL_W5_END_ARENA, 0xD001, D_8009E6E0, gTaskNoDependencies },
    { "MP Heist", 0xA0000065, LEVEL_WMP_HEIST, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Tank Battle", 0x20000066, LEVEL_WMP_TANK, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Beach", 0x20000067, LEVEL_WMP_BEACH, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP War", 0x20000068, LEVEL_WMP_MAIN_WAR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Beach War", 0x20000069, LEVEL_WMP_BEACH_WAR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Volcano", 0x2000006A, LEVEL_WMP_VOLCANO_RACE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Tunnels", 0x2000006B, LEVEL_WMP_TUNNELS, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Raptor", 0x2000006C, LEVEL_WMP_RAPTOR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Introduction", 0x20000001, LEVEL_W5_THRONE_ROOM, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "The Table Problem", 0x2000006E, LEVEL_W1_TRAINING, 0x9, D_8009E808, gTaskNoDependencies },
    { "The Experiment", 0x2000006F, LEVEL_THE_WINDMILL, 0xD000, D_8009E810, gTaskNoDependencies },
    { "A Red Squirrel", 0x20000070, LEVEL_THE_WINDMILL, 0xD000, D_8009E818, gTaskNoDependencies },
    { "Is That Bridge Safe", 0xA000006D, LEVEL_W5_BANK_ENTRANCE, 0x0, D_8009E804, gTaskNoDependencies },
    { "Rocky Gets Berri", 0x20000071, LEVEL_W1_POO_BOSS, 0x0, D_8009E820, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD01A, D_8009E824, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W5_BANK_ENTRANCE, 0xD001, D_8009E82C, gTaskNoDependencies },
    { "End of Game Cutscene and Credits", 0x20000064, LEVEL_W5_END_ARENA, 0x0, D_8009E6E4, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_FRONTEND, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "LogoScreen", 0xA0000000, LEVEL_WFRONTEND_TABLE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "First Death", 0x20000072, LEVEL_WFRONTEND_HELL, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Ha Ha Ha Your Dead", 0x20000073, LEVEL_W5_THRONE_ROOM, 0x0, D_8009E830, gTaskNoDependencies },
};

/* Resource descriptor name accessor; unnamed records return NULL. */
const char *task_get_name(s32 descriptor_index) {
    return gTaskTable[descriptor_index].name;
}
u16 task_get_level(s32 arg0) {
    return gTaskTable[arg0].field_8;
}
s32 task_get_entrance(s32 arg0) {
    return gTaskTable[arg0].field_A & 0xFFF;
}
s32 task_get_packed_id(s32 taskId) {
    return gTaskTable[taskId].packed_id;
}
s32 task_find_by_list_number(s32 listNumber) {
    s32 i = 0;

    for (; i < 204; i++) {
        if ((gTaskTable[i].name != 0) && (listNumber == ((gTaskTable[i].packed_id & 0x1FFFFFFF) + 1))) {
            return i;
        }
    }
    return 204;
}

s32 task_count_named(void) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 204; i++) {
        if (gTaskTable[i].name != 0) {
            count++;
        }
    }
    return count;
}

s32 task_check_dependencies(s32 arg0) {
    const u16 *deps = gTaskTable[arg0].dependencies;
    s32 i;
    s32 r;

    for (i = 0; deps[i] != 0xFFFF; i++) {
        r = task_check_dependencies(deps[i]);
        if (!(gTaskDoneBits[deps[i] >> 3] & (1 << (deps[i] & 7))) || r == 0) {
            return 0;
        }
    }
    return 1;
}
extern void task_complete_list(s32 arg0, void (*arg1)(s32));
void task_complete_dependencies();

void func_1509CC94(void) {
    task_complete_dependencies();
}

void task_complete_dependencies(s32 taskId) {
    task_complete_list((s32)gTaskTable[taskId].dependencies, task_complete_dependencies);
}

s32 task_complete_related(s32 taskId) {
    s32 changed;
    const u16 *related;
    u8 *states;
    s32 doneState;
    u16 relatedId;
    u8 *doneByte;

    related = gTaskTable[taskId].related_dependencies;
    changed = 0;
    relatedId = *related;
    states = gTaskStates;
    doneState = 3;
    if (relatedId != 0xFFFF) {
        do {
            doneByte = ((s32)relatedId >> 3) + gTaskDoneBits;
            *doneByte |= 1 << (relatedId & 7);
            if (*(u8 *)((u32)states + *related) != (0, doneState)) {
                *(u8 *)((u32)states + *related) = 3;
                task_complete_dependencies(*related);
                changed += 1;
            }
            relatedId = related[1];
            related += 1;
        } while (relatedId != 0xFFFF);
    }
    return changed;
}

void task_propagate_related_completion(s32 taskId) {
    s32 i;
    s32 count;

    task_complete_related(taskId);
    do {
        count = 0;
        for (i = 0; i < 0xCC; i++) {
            if (gTaskStates[i] == 3) {
                count += task_complete_related(i);
            }
        }
    } while (count != 0);
}
void task_complete_list(s32 list, void (*callback)(s32)) {
    u16 *deps = (u16 *)list;

    for (; *deps != 0xFFFF; deps++) {
        callback(*deps);
        gTaskStates[*deps] = 3;
        gTaskDoneBits[*deps >> 3] |= 1 << (*deps & 7);
    }
}
s32 asset_load_relocated(u32 *, s32, u32 *, s32, ...);

typedef struct GameC9EC0Reloc {
    s32 offset;
    u32 flags;
} GameC9EC0Reloc;

/* One entry of the list gChapterTaskResources. The first holds the number of the others. */
typedef struct GameC9EC0Resource {
    void *data;
    s32 unk_04;
} GameC9EC0Resource;

/* What one resource entry points to; chapter_load_tasks drops the top four bits of count and halves the rest. */
typedef struct GameC9EC0Data {
    s16 *unk_00;
    s32 unk_04;
    s16 *dependencies;
    u32 count;
} GameC9EC0Data;

u8 chapter_load_tasks(s32 arg0, s32 *arg1) {
    u8 *base;
    u32 index;
    s32 done;
    u32 count;
    GameC9EC0Reloc *reloc;
    GameC9EC0Data *resource;

    count = 0;
    base = gChapterTaskResources = (u8 *)asset_load_relocated(0, 0, &count, 3, 8, 0, arg0);
    if (base == NULL) {
        *arg1 = 0;
        return 0;
    }
    ((GameC9EC0Resource *)base)->unk_04 = count - 1;
    *arg1 = count - 1;
    for (index = 1; index < count; index++) {
        done = 0;
        reloc = *(GameC9EC0Reloc **)((u8 (*)[8])gChapterTaskResources)[index];
        while (!done) {
            reloc->offset += *(s32 *)((u8 (*)[8])gChapterTaskResources)[index];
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
void memory_free(s32 arg0);

void chapter_free_tasks(void) {
    if (gChapterTaskResources != 0) {
        memory_free((s32)gChapterTaskResources);
        gChapterTaskResources = 0;
    }
}
s32 chapter_get_task(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    u8 *base;
    u8 *entry;
    GameC9EC0Data *resource;
    s16 *dependencies;
    s16 dependency;
    u32 index;
    u32 count;

    base = (u8 *)gChapterTaskResources;
    entry = ((u8 (*)[8])base)[arg1];
    if (base == 0) {
        if (arg2 != 0) {
            *arg2 = TASK_INTRODUCTION;
        }
        if (arg3 != 0) {
            *arg3 = 0;
        }
        return 0;
    }
    resource = ((GameC9EC0Resource *)entry)[1].data;
    if (resource == 0) {
        if (arg2 != 0) {
            *arg2 = TASK_INTRODUCTION;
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
                  gTaskDoneBits[dependency >> 3] & 1 << (*dependencies & 7))) {
                return 0;
            }
            dependencies++;
        } while (index < count);
    }
    return 1;
}
