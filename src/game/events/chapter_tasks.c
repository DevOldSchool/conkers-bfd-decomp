#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/chapter_tasks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_dependency_core.md
 */

/* ROM-verified 0x14-byte records; names identify tasks/scenes when present. */
typedef struct TaskDescriptor {
    const char *name;
    s32 packedId;
    u16 level;
    u16 entranceAndFlags;
    const u16 *dependencies;
    const u16 *relatedTasks;
} TaskDescriptor;

/*
 * Assets each descriptor below depends on, as descriptor indices ending with
 * 0xFFFF. This unit's .rodata, 0x8009E470-0x8009F0C4, holds these lists and
 * then the descriptor names.
 * Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gTaskNoDependencies[] = { 0xFFFF };
const u16 gTaskTrainingDrunkenScarecrowDependencies[] = { TASK_INTRODUCTION, 0xFFFF };
const u16 gTaskTrainingJumpingDependencies[] = { 0xFFFF };
const u16 gTaskTrainingJumpingRelated[] = { TASK_TRAINING_CURE_HANG_OVER, 0xFFFF };
const u16 gTaskTrainingCureHangOverDependencies[] = { TASK_TRAINING_DRUNKEN_SCARECROW, 0xFFFF };
const u16 gTaskTrainingBeardyHeliumDependencies[] = { TASK_TRAINING_DRUNKEN_SCARECROW, 0xFFFF };
const u16 gTaskTrainingBeardyExtraDrinkDependencies[] = { TASK_TRAINING_BEARDY_HELIUM, 0xFFFF };
const u16 gTaskTrainingFryingPanDependencies[] = { TASK_INTRODUCTION, 0xFFFF };
const u16 gTaskTrainingFryingPanRelated[] = { TASK_TRAINING_JUMPING, TASK_TRAINING_CURE_HANG_OVER, 0xFFFF };
const u16 gTaskTrainingTheBaddieIntroDependencies[] = { TASK_TRAINING_JUMPING, 0xFFFF };
const u16 gTaskTrainingTheBaddieIntroRelated[] = {
    TASK_TRAINING_DOORS, TASK_TRAINING_FRYING_PAN, TASK_TRAINING_CURE_HANG_OVER,
    TASK_TRAINING_JUMPING, 0xFFFF
};
const u16 gTaskTrainingTheBaddieDependencies[] = { TASK_TRAINING_THE_BADDIE_INTRO, 0xFFFF };
const u16 gTaskTheSadBeesHiveDependencies[] = {
    TASK_TRAINING_FRYING_PAN, TASK_TRAINING_THE_BADDIE, TASK_THE_TABLE_PROBLEM, 0xFFFF
};
const u16 gTaskTheBeeHiveAgainWithCutsceneDependencies[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 gTaskTheBeeHiveAgainWithCutsceneRelated[] = {
    TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 73, 72, 74, TASK_RAMPARTS_CASH, 0xFFFF
};
const u16 gTaskTheBeeHiveAgainMusicDependencies[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 gTaskTheBeeHiveAgainLevelCutsceneDependencies[] = { TASK_UGGA_BOSS, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 gTaskTheBeeHiveAgainDependencies[] = { TASK_THE_BEE_HIVE_AGAIN_WITH_CUTSCENE, 0xFFFF };
const u16 gTaskAfterHiveReturnedDependencies[] = { TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 gTaskAfterHiveReturnedAgainDependencies[] = { TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, 0xFFFF };
const u16 gTaskHoneyMoneyDependencies[] = { TASK_A_RED_SQUIRREL, TASK_THE_SAD_BEES_HIVE, 0xFFFF };
const u16 gTaskBeetlesIntroRelated[] = {
    TASK_THE_TABLE_PROBLEM, TASK_THE_SAD_BEES_HIVE, TASK_BUY_CATAPULT_MANUAL, 0xFFFF
};
const u16 gTaskStompTheStumpsDependencies[] = { TASK_BEETLES_INTRO, 0xFFFF };
const u16 gTaskSlot22Dependencies[] = { TASK_STOMP_THE_STUMPS, TASK_BUY_CATAPULT_MANUAL, 0xFFFF };
const u16 gTaskGasMaskStartDependencies[] = { 22, 0xFFFF };
const u16 gTaskGasMaskDependencies[] = { TASK_GAS_MASK_START, 0xFFFF };
const u16 gTaskPooBallStartDependencies[] = { TASK_BULL_SHITTERS, 0xFFFF };
const u16 gTaskPooBallDependencies[] = { TASK_POO_BALL_START, 0xFFFF };
const u16 gTaskPooMountainBigBeetleDependencies[] = { TASK_THE_TABLE_PROBLEM, TASK_STOMP_THE_STUMPS, 0xFFFF };
const u16 gTaskPooMountainBigBeetleRelated[] = {
    TASK_BEETLES_INTRO, TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS, TASK_BULL_SHITTERS,
    TASK_LEAVE_POO_CABIN, 0xFFFF
};
const u16 gTaskPooMountainDependencies[] = { TASK_POO_MOUNTAIN_BIG_BEETLE, 0xFFFF };
const u16 gTaskPooMoneyDependencies[] = { TASK_A_RED_SQUIRREL, 0xFFFF };
const u16 gTaskWindmillExplodedDependencies[] = { TASK_HARBOUR_RETURN, 0xFFFF };
const u16 gTaskBeeCavernDeepStrikeDependencies[] = {
    TASK_UGGA_BOSS, TASK_WASP_GRUB_SHOOTING, TASK_THE_SAD_BEES_HIVE,
    TASK_THE_BEE_HIVE_AGAIN_LEVEL_CUTSCENE, 0xFFFF
};
const u16 gTaskBeeCavernDeepStrikeRelated[] = {
    TASK_UGGA_BOSS, TASK_WASP_GRUB_SHOOTING, TASK_THE_SAD_BEES_HIVE,
    TASK_THE_BEE_HIVE_AGAIN_LEVEL_CUTSCENE, 73, 0xFFFF
};
const u16 gTaskBeeCavernDeepStrikeReturnDependencies[] = { TASK_BEE_CAVERN_DEEP_STRIKE, 0xFFFF };
const u16 gTaskPooSweetcornTeethDependencies[] = {
    TASK_POO_MOUNTAIN, TASK_BEETLES_INTRO, TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS,
    TASK_BULL_SHITTERS, TASK_POO_BALL_START, 0xFFFF
};
const u16 gTaskPooBossDependencies[] = { TASK_POO_SWEETCORN_TEETH, 0xFFFF };
const u16 gTaskPooBossFlushDependencies[] = { TASK_POO_BOSS, 0xFFFF };
const u16 gTaskWeaselPooScamDependencies[] = { TASK_ROCKY_GETS_BERRI, TASK_POO_BOSS, 0xFFFF };
const u16 gTaskWhirlpoolSharedDependencies[] = { TASK_STOMP_THE_STUMPS, 0xFFFF };
const u16 gTaskWhirlpoolDependencies[] = { TASK_WHIRLPOOL_CLANGS, TASK_WHIRLPOOL_POO_CLANG, 0xFFFF };
const u16 gTaskStoneFacedIslandDependencies[] = { TASK_WEASEL_POO_SCAM, 0xFFFF };
const u16 gTaskRollAndRatStillNoMoneyDependencies[] = { TASK_ROLL_AND_RAT_START, 0xFFFF };
const u16 gTaskRollAndRatStillNoMoney2Dependencies[] = { TASK_ROLL_AND_RAT_STILL_NO_MONEY, 0xFFFF };
const u16 gTaskRollAndRatStillNoMoney3Dependencies[] = { TASK_ROLL_AND_RAT_STILL_NO_MONEY2, 0xFFFF };
const u16 gTaskRollAndRatDependencies[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_ROLL_AND_RAT_STILL_NO_MONEY3, TASK_UGGA_BOSS,
    73, 0xFFFF
};
const u16 gTaskRollAndRatRelated[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_ROLL_AND_RAT_STILL_NO_MONEY3, TASK_UGGA_BOSS,
    73, TASK_BARN_ARENA_ESCAPE, 0xFFFF
};
const u16 gTaskRollAndRatStartRelated[] = {
    TASK_BEE_CAVERN_DEEP_STRIKE_RETURN, TASK_UGGA_BOSS, 74, TASK_BARN_ARENA_ESCAPE, 0xFFFF
};
const u16 gTaskCheeseFrenzyArenaDependencies[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 gTaskBarnDoorsDependencies[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 gTaskLeaveTheBarnDependencies[] = { TASK_BARN_HATCH, TASK_POKE_THE_STACKS, 0xFFFF };
const u16 gTaskWaterTowerDependencies[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 gTaskMeetKingBeeDependencies[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 gTaskSunflowerBabeDependencies[] = { TASK_BARN_HATCH, 0xFFFF };
const u16 gTaskSunflowerBabeRelated[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 gTaskSunflowerBabeBounceableDependencies[] = { TASK_SUNFLOWER_BABE, 0xFFFF };
const u16 gTaskBarnHighDiveCashDependencies[] = { 0xFFFF };
const u16 gTaskLeapOfFaithDependencies[] = { TASK_BARN_ARENA_ESCAPE, TASK_WATER_TOWER, 0xFFFF };
const u16 gTaskMrAndMrsCrateDependencies[] = {
    TASK_THE_SAD_BEES_HIVE, TASK_STOMP_THE_STUMPS, TASK_THE_EXPERIMENT, 0xFFFF
};
const u16 gTaskMrAndMrsCrateRelated[] = { 22, 0xFFFF };
const u16 gTaskPokeTheStacksDependencies[] = { TASK_MR_AND_MRS_CRATE, 0xFFFF };
const u16 gTaskUnusedBurnTheBatsList1[] = { TASK_BURN_THE_BATS, 0xFFFF };
const u16 gTaskCreateTerminatorHaystackDependencies[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 gTaskBurnTheBatsStartDependencies[] = { TASK_POKE_THE_STACKS, TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 gTaskBurnTheBatsDependencies[] = { TASK_BURN_THE_BATS_START, TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 gTaskFreeFrankieDependencies[] = { TASK_LEAVE_THE_BARN, 0xFFFF };
const u16 gTaskTerminatorHaystackDependencies[] = {
    TASK_BURN_THE_BATS_START, TASK_CREATE_TERMINATOR_HAYSTACK, TASK_FREE_FRANKIE, 0xFFFF
};
const u16 gTaskUnusedBurnTheBatsList2[] = { TASK_BURN_THE_BATS, 0xFFFF };
const u16 gTaskTerminatorHaystack2Dependencies[] = { TASK_TERMINATOR_HAYSTACK, 0xFFFF };
const u16 gTaskBarnArenaEscapeDependencies[] = { TASK_TERMINATOR_HAYSTACK_2, 0xFFFF };
const u16 gTaskBarnInsideBackRoomDependencies[] = { TASK_BARN_ARENA_ESCAPE, 0xFFFF };
const u16 gTaskSecondSafeLockIntroDependencies[] = { 71, 0xFFFF };
const u16 gTaskSecondSafeLockDependencies[] = { TASK_SECOND_SAFE_LOCK_INTRO, 0xFFFF };
const u16 gTaskMinersHelmetDependencies[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 gTaskMinersHelmetWornDependencies[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 gTaskDogFishNurseryPart1Dependencies[] = { TASK_SECOND_SAFE_LOCK, 0xFFFF };
const u16 gTaskInsideSafeCashDependencies[] = { TASK_BOWLING_BOLLOCKS, 0xFFFF };
const u16 gTaskVampireBatsDependencies[] = { TASK_SNOBBY_CATFISH, 0xFFFF };
const u16 gTaskNastyAndNiceCogsDependencies[] = { TASK_SNOBBY_CATFISH, TASK_VAMPIRE_BATS, 0xFFFF };
const u16 gTaskTurnTheCogsRelated[] = {
    TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, TASK_VAMPIRE_BATS, 0xFFFF
};
const u16 gTaskCogsOrderDependencies[] = { TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, 0xFFFF };
const u16 gTaskOpenTheSafeDependencies[] = {
    TASK_SNOBBY_CATFISH, TASK_NASTY_AND_NICE_COGS, TASK_TURN_THE_COGS, 0xFFFF
};
const u16 gTaskOpenTheSafeRelated[] = { TASK_TURN_THE_COGS, 0xFFFF };
const u16 gTaskSlot71Dependencies[] = { TASK_OPEN_THE_SAFE, 0xFFFF };
const u16 gTaskSnobbyCatfishDependencies[] = {
    TASK_WHIRLPOOL_CLANGS, TASK_WHIRLPOOL_POO_CLANG, TASK_LEAVE_POO_CABIN,
    TASK_POO_BALL_START, 0xFFFF
};
const u16 gTaskSlot72Dependencies[] = { TASK_SNOBBY_CATFISH, TASK_INSIDE_SAFE_CASH, 71, 0xFFFF };
const u16 gTaskSlot72Related[] = { TASK_SNOBBY_CATFISH, TASK_BOWLING_BOLLOCKS, 71, 0xFFFF };
const u16 gTaskSlot73Dependencies[] = { 71, 0xFFFF };
const u16 gTaskSlot73Related[] = { TASK_INSIDE_SAFE_CASH, 0xFFFF };
const u16 gTaskSlot74Related[] = { 72, 0xFFFF };
const u16 gTaskRockRollingCavernDependencies[] = { TASK_STONE_FACED_ISLAND, 0xFFFF };
const u16 gTaskEnterBrontoCavernDependencies[] = { TASK_ROCK_ROLLING_CAVERN, 0xFFFF };
const u16 gTaskSacrificeAndBabyDinoSharedDependencies[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 gTaskFlamerRocksDependencies[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 gTaskBrontoSharedDependencies[] = { TASK_SACRIFICE, TASK_GET_BABY_DINO_TO_CAVERN, 0xFFFF };
const u16 gTaskWorshipMeDependencies[] = { TASK_FIND_UGGA_HAT, 0xFFFF };
const u16 gTaskRockyBouncersDependencies[] = { TASK_STONE_FACED_ISLAND, 0xFFFF };
const u16 gTaskBrontoHeadDependencies[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 gTaskRockSolidSharedDependencies[] = {
    TASK_FIND_UGGA_HAT, TASK_WORSHIP_ME, TASK_ROCKY_BOUNCERS, 0xFFFF
};
const u16 gTaskRockSolidCashDependencies[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 gTaskRockSolidDancingDependencies[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 gTaskMeetWeaselBossDependencies[] = { TASK_ROCK_SOLID_CASH, 0xFFFF };
const u16 gTaskWeaselCavernBombDependencies[] = { TASK_ROCK_SOLID, 0xFFFF };
const u16 gTaskWeaselBombTimerDependencies[] = { TASK_BLADE_BOARDROOM, 0xFFFF };
const u16 gTaskBrontoMouthTonsilDependencies[] = { TASK_SACRIFICE, 0xFFFF };
const u16 gTaskBladeBoardroomDependencies[] = { TASK_ROCK_SOLID_CASH, 0xFFFF };
const u16 gTaskEndArenaStartDependencies[] = { TASK_BANK_VAULT, 0xFFFF };
const u16 gTaskFightTheAlienNoSuitDependencies[] = { TASK_END_ARENA_START, 0xFFFF };
const u16 gTaskFightTheAlienDependencies[] = { TASK_FIGHT_THE_ALIEN_NO_SUIT, 0xFFFF };
const u16 gTaskEndGameCutsceneDependencies[] = { TASK_FIGHT_THE_ALIEN, TASK_INTRODUCTION, 0xFFFF };
const u16 gTaskHatchTheEggDependencies[] = { TASK_ENTER_BRONTO_CAVERN, 0xFFFF };
const u16 gTaskGetBabyDinoToCavernDependencies[] = { TASK_HATCH_THE_EGG, 0xFFFF };
const u16 gTaskFindUggaHatDependencies[] = { TASK_BRONTO_SNOT_HEAD, 0xFFFF };
const u16 gTaskThrowBombInNestDependencies[] = { TASK_FIND_UGGA_HAT, TASK_BLADE_BOARDROOM, 0xFFFF };
const u16 gTaskUggaLavaRaceStartDependencies[] = { TASK_THROW_BOMB_IN_NEST, 0xFFFF };
const u16 gTaskUggaLavaRaceDependencies[] = { TASK_UGGA_LAVA_RACE_START, 0xFFFF };
const u16 gTaskDiningDinoDependencies[] = { TASK_UGGA_LAVA_RACE, 0xFFFF };
const u16 gTaskUggaBossDependencies[] = { TASK_DINING_DINO, 0xFFFF };
const u16 gTaskUggaBabeAndDinoCashSharedDependencies[] = { TASK_UGGA_BOSS, 0xFFFF };
const u16 gTaskEnterPooCabinStartDependencies[] = {
    TASK_THE_SAD_BEES_HIVE, TASK_GAS_MASK_START, TASK_STOMP_THE_STUMPS,
    TASK_OPEN_POO_CABIN, TASK_A_RED_SQUIRREL, 0xFFFF
};
const u16 gTaskEnterPooCabinStartRelated[] = {
    TASK_MR_AND_MRS_CRATE, TASK_BARN_ROOF_CASH, TASK_BEETLES_INTRO, 0xFFFF
};
const u16 gTaskEnterPooCabinDependencies[] = { TASK_ENTER_POO_CABIN_START, 0xFFFF };
const u16 gTaskLeavePooCabinDependencies[] = {
    TASK_ENTER_POO_CABIN, TASK_POO_CABIN_TAPS, TASK_BULL_SHITTERS, 0xFFFF
};
const u16 gTaskBullShittersSharedDependencies[] = { TASK_ENTER_POO_CABIN, 0xFFFF };
const u16 gTaskBullShittersRelated[] = { TASK_BULL_SHITTERS_TAP, 0xFFFF };
const u16 gTaskFireImpFrenzyDependencies[] = { TASK_DOG_FISH_NURSERY_PART1, 0xFFFF };
const u16 gTaskBoilerBigNutsDependencies[] = { TASK_FIRE_IMP_FRENZY, 0xFFFF };
const u16 gTaskBowlingBollocksDependencies[] = { TASK_BOILER_BIG_NUTS, 0xFFFF };
const u16 gTaskBowlingBollocksDoneDependencies[] = { TASK_BOWLING_BOLLOCKS, 0xFFFF };
const u16 gTaskBeachAssaultDependencies[] = { TASK_ELECTRIC_EEL, TASK_BLOW_UP_THE_PLANE, 0xFFFF };
const u16 gTaskBunkerPadlockDependencies[] = { TASK_BEACH_ASSAULT, 0xFFFF };
const u16 gTaskBeachEscapeDependencies[] = { TASK_LIFT_TUNNEL_ESCAPE, 0xFFFF };
const u16 gTaskBeachSailAwayDependencies[] = { TASK_BEACH_ESCAPE, 0xFFFF };
const u16 gTaskLiftTunnelDependencies[] = { TASK_BUNKER_PADLOCK, 0xFFFF };
const u16 gTaskLiftTunnelEscapeDependencies[] = { TASK_WAR_BOSS, 0xFFFF };
const u16 gTaskFlameTunnelDependencies[] = { TASK_LIFT_TUNNEL, 0xFFFF };
const u16 gTaskMachineGunNestDependencies[] = { TASK_MEDICAL_SWITCHES, 0xFFFF };
const u16 gTaskAnnihilationDependencies[] = { TASK_MACHINE_GUN_NEST, 0xFFFF };
const u16 gTaskEelAndPlaneSharedDependencies[] = { TASK_ITS_WAR, 0xFFFF };
const u16 gTaskElectricEelRelated[] = { TASK_THE_BANK_BRIDGE, 0xFFFF };
const u16 gTaskBlowUpThePlaneRelated[] = { TASK_ELECTRIC_EEL, 0xFFFF };
const u16 gTaskHarbourReturnDependencies[] = { TASK_BEACH_SAIL_AWAY, 0xFFFF };
const u16 gTaskUpPeriscopeDependencies[] = { TASK_REMOTETANK, 0xFFFF };
const u16 gTaskWarBossDependencies[] = { TASK_UP_PERISCOPE, 0xFFFF };
const u16 gTaskWarBossCountdownDependencies[] = { TASK_WAR_BOSS, 0xFFFF };
const u16 gTaskExecutePrivateRodentDependencies[] = { TASK_ANNIHILATION, 0xFFFF };
const u16 gTaskSavedPrivateRodentDependencies[] = { TASK_EXECUTE_PRIVATE_RODENT, 0xFFFF };
const u16 gTaskMoleyMineFieldDependencies[] = { TASK_SAVED_PRIVATE_RODENT, 0xFFFF };
const u16 gTaskCanyonLockDependencies[] = { TASK_ANNIHILATION, 0xFFFF };
const u16 gTaskCanyonLockRelated[] = { TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 gTaskCanyonEndTedizDependencies[] = { TASK_CANYON_LOCK, 0xFFFF };
const u16 gTaskCanyonEndTedizRelated[] = { TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 gTaskTankStartDependencies[] = { TASK_CANYON_LOCK, TASK_MOLEY_MINE_FIELD, 0xFFFF };
const u16 gTaskTankStartRelated[] = { TASK_CANYON_END_TEDIZ, 0xFFFF };
const u16 gTaskTankDependencies[] = { TASK_TANK_START, 0xFFFF };
const u16 gTaskTankBlowTunnelDoorDependencies[] = { TASK_TANK_START, 0xFFFF };
const u16 gTaskRemotetankDependencies[] = { TASK_TANK_TUNNEL, 0xFFFF };
const u16 gTaskTankTunnelDependencies[] = { TASK_TANK_BLOW_TUNNEL_DOOR, 0xFFFF };
const u16 gTaskTankTunnelRisenAcidDependencies[] = { TASK_TANK_TUNNEL, 0xFFFF };
const u16 gTaskMedicalMayhemDependencies[] = { TASK_FLAME_TUNNEL, 0xFFFF };
const u16 gTaskMedicalSwitchesDependencies[] = { TASK_MEDICAL_MAYHEM, 0xFFFF };
const u16 gTaskZombieIntroDependencies[] = { TASK_ROLL_AND_RAT, TASK_TRAINING_THE_BADDIE, 0xFFFF };
const u16 gTaskZombieGraveShootDependencies[] = { TASK_ZOMBIE_INTRO, 0xFFFF };
const u16 gTaskWormsAndBatulaSharedDependencies[] = { TASK_ZOMBIE_GRAVE_SHOOT, 0xFFFF };
const u16 gTaskCountBatulaDependencies[] = { TASK_COUNT_BATULA_START, 0xFFFF };
const u16 gTaskZombieFestSharedDependencies[] = { TASK_COUNT_BATULA, 0xFFFF };
const u16 gTaskHauntedBarrelRollDependencies[] = { TASK_ZOMBIE_FEST, 0xFFFF };
const u16 gTaskHauntedBarrelRollEndDependencies[] = { TASK_HAUNTED_BARREL_ROLL, 0xFFFF };
const u16 gTaskBankEntranceStartDependencies[] = { TASK_WINDMILL_EXPLODED, 0xFFFF };
const u16 gTaskBankEntranceDependencies[] = { TASK_BANK_ENTRANCE_START, 0xFFFF };
const u16 gTaskTheHeistDependencies[] = { TASK_BANK_ENTRANCE, 0xFFFF };
const u16 gTaskBankVaultDependencies[] = { TASK_THE_HEIST, 0xFFFF };
const u16 gTaskTheBankBridgeDependencies[] = { TASK_GAS_MASK_START, 0xFFFF };
const u16 gTaskTheTableProblemDependencies[] = {
    TASK_INTRODUCTION, TASK_TRAINING_CURE_HANG_OVER, TASK_TRAINING_THE_BADDIE, 0xFFFF
};
const u16 gTaskTheExperimentDependencies[] = { TASK_STOMP_THE_STUMPS, TASK_THE_TABLE_PROBLEM, 0xFFFF };
const u16 gTaskARedSquirrelDependencies[] = {
    TASK_GAS_MASK_START, TASK_OPEN_POO_CABIN, TASK_THE_EXPERIMENT, 0xFFFF
};
const u16 gTaskRockyGetsBerriDependencies[] = { TASK_POO_BOSS_FLUSH, 0xFFFF };
const u16 gTaskItsWarDependencies[] = { TASK_HAUNTED_BARREL_ROLL, TASK_TRAINING_WATERFALL_CASH, 0xFFFF };
const u16 gTaskConkerMatrixDependencies[] = { TASK_BANK_ENTRANCE_START, 0xFFFF };
const u16 gTaskHaHaHaYourDeadDependencies[] = { TASK_INTRODUCTION, 0xFFFF };

/*
 * This unit's .data, 0x80087430-0x80088420: one descriptor for each of the
 * 0xCC assets task_find_by_list_number searches. Names identify tasks and scenes; an
 * asset without a name has NULL.
 */
TaskDescriptor gTaskTable[204] = {
    { "Training - Scarecrow", 0xA0000002, LEVEL_W1_TRAINING, 0xD000,
        gTaskTrainingDrunkenScarecrowDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, gTaskTrainingCureHangOverDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, gTaskTrainingBeardyHeliumDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, gTaskTrainingBeardyExtraDrinkDependencies, gTaskNoDependencies },
    { "Training - Jumping", 0x20000003, LEVEL_W1_TRAINING, 0xD000,
        gTaskTrainingJumpingDependencies, gTaskTrainingJumpingRelated },
    { "Training - Frying Pan", 0x20000004, LEVEL_W1_TRAINING, 0xD000,
        gTaskTrainingFryingPanDependencies, gTaskTrainingFryingPanRelated },
    { "Training - The Baddie", 0x20000005, LEVEL_W1_TRAINING, 0xD006,
        gTaskTrainingTheBaddieIntroDependencies, gTaskTrainingTheBaddieIntroRelated },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD006, gTaskTrainingTheBaddieDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_TRAINING, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Training - Waterfall Cash", 0x20000006, LEVEL_W1_TRAINING, 0xD000,
        gTaskNoDependencies, gTaskNoDependencies },
    { "The Queen's lost her Home!", 0xA0000007, LEVEL_THE_WINDMILL, 0xD000,
        gTaskTheSadBeesHiveDependencies, gTaskNoDependencies },
    { "The Queen's lost her Home (again)!", 0x20000008, LEVEL_THE_WINDMILL, 0xD000,
        gTaskTheBeeHiveAgainWithCutsceneDependencies, gTaskTheBeeHiveAgainWithCutsceneRelated },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskTheBeeHiveAgainDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskTheBeeHiveAgainMusicDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000,
        gTaskTheBeeHiveAgainLevelCutsceneDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskAfterHiveReturnedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskAfterHiveReturnedAgainDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskHoneyMoneyDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Shoot The Beetles?", 0xA0000009, LEVEL_THE_WINDMILL, 0xD00B, gTaskNoDependencies, gTaskBeetlesIntroRelated },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskStompTheStumpsDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD00B, gTaskSlot22Dependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD006, gTaskGasMaskStartDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskGasMaskDependencies, gTaskNoDependencies },
    { "Open Poo Cabin", 0xA, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskPooBallStartDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskPooBallDependencies, gTaskNoDependencies },
    { "Poo Mountain Big Beetle", 0x20000010, LEVEL_THE_WINDMILL, 0xD006,
        gTaskPooMountainBigBeetleDependencies, gTaskPooMountainBigBeetleRelated },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD006, gTaskPooMountainDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskPooMoneyDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskWhirlpoolSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskWhirlpoolSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskWhirlpoolDependencies, gTaskNoDependencies },
    { "Stone Faced Island", 0xA000002F, LEVEL_W1_VOLCANO_INSIDE, 0x0,
        gTaskStoneFacedIslandDependencies, gTaskNoDependencies },
    { "Roll And Rat Start", 0xA000000B, LEVEL_THE_WINDMILL, 0xD000,
        gTaskNoDependencies, gTaskRollAndRatStartRelated },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskRollAndRatStillNoMoneyDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskRollAndRatStillNoMoney2Dependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskRollAndRatStillNoMoney3Dependencies, gTaskNoDependencies },
    { "Roll And Rat?", 0x2000000C, LEVEL_THE_WINDMILL, 0xD000,
        gTaskRollAndRatDependencies, gTaskRollAndRatRelated },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Windmill Exploded", 0x2000005D, LEVEL_W1_WINDMILL_EXPLODED, 0xD002,
        gTaskWindmillExplodedDependencies, gTaskNoDependencies },
    { "Bee Cavern Deep Strike", 0xA0000043, LEVEL_W1_BEE_CAVERN, 0x0,
        gTaskBeeCavernDeepStrikeDependencies, gTaskBeeCavernDeepStrikeRelated },
    { "Bee Cavern Deep Strike Return", 0x20000044, LEVEL_W1_BEE_CAVERN, 0x0,
        gTaskBeeCavernDeepStrikeReturnDependencies, gTaskNoDependencies },
    { "Feed Marvin", 0xA0000015, LEVEL_W1_BARN_OUTSIDE, 0xD000,
        gTaskMrAndMrsCrateDependencies, gTaskMrAndMrsCrateRelated },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskCheeseFrenzyArenaDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskBarnDoorsDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskLeaveTheBarnDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskWaterTowerDependencies, gTaskNoDependencies },
    { "Meet King Bee", 0x20000017, LEVEL_W1_BARN_OUTSIDE, 0xD000,
        gTaskMeetKingBeeDependencies, gTaskNoDependencies },
    { "Sunflower Babe", 0x20000018, LEVEL_W1_BARN_OUTSIDE, 0xD000,
        gTaskSunflowerBabeDependencies, gTaskSunflowerBabeRelated },
    { "Sunflower Babe Bounceable", 0x20000019, LEVEL_W1_BARN_OUTSIDE, 0xD000,
        gTaskSunflowerBabeBounceableDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_OUTSIDE, 0xD005, gTaskBarnHighDiveCashDependencies, gTaskNoDependencies },
    { "Leap Of Faith", 0xA0000016, LEVEL_W1_BARN_OUTSIDE, 0xD005,
        gTaskLeapOfFaithDependencies, gTaskNoDependencies },
    { "Frankie Wants to Poke You!", 0xA000001A, LEVEL_W1_BARN_INSIDE, 0xD000,
        gTaskPokeTheStacksDependencies, gTaskNoDependencies },
    { "Burn The Bats", 0x2000001B, LEVEL_W1_BARN_INSIDE, 0xD001,
        gTaskBurnTheBatsStartDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_INSIDE, 0xD001, gTaskBurnTheBatsDependencies, gTaskNoDependencies },
    { "Free Frankie ? ! !", 0x2000001C, LEVEL_W1_BARN_INSIDE, 0xD001,
        gTaskFreeFrankieDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BARN_INSIDE, 0xD000,
        gTaskCreateTerminatorHaystackDependencies, gTaskNoDependencies },
    { "Giant Haystack", 0x2000001D, LEVEL_W1_BARN_INSIDE, 0xD000,
        gTaskTerminatorHaystackDependencies, gTaskNoDependencies },
    { "Barn Flipper Cash", 0x20000020, LEVEL_W1_BARN_INSIDE, 0xD002,
        gTaskBarnInsideBackRoomDependencies, gTaskNoDependencies },
    { "Terminator Haystack", 0x2000001E, LEVEL_W1_BARN_ARENA, 0xD000,
        gTaskTerminatorHaystack2Dependencies, gTaskNoDependencies },
    { "Barn Arena Escape", 0x2000001F, LEVEL_W1_BARN_ARENA, 0xD000,
        gTaskBarnArenaEscapeDependencies, gTaskNoDependencies },
    { "Meet the Toff Catfish", 0xA0000021, LEVEL_W1_DOG_FISH, 0xD000,
        gTaskSnobbyCatfishDependencies, gTaskNoDependencies },
    { "Open The Safe", 0x20000025, LEVEL_W1_DOG_FISH, 0xD001,
        gTaskOpenTheSafeDependencies, gTaskOpenTheSafeRelated },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD001, gTaskSlot71Dependencies, gTaskNoDependencies },
    { "Crazy Dogfish Escapes", 0x2000002E, LEVEL_W1_DOG_FISH, 0xD002, gTaskSlot72Dependencies, gTaskSlot72Related },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD002, gTaskSlot73Dependencies, gTaskSlot73Related },
    { NULL, 0x60000000, LEVEL_W1_DOG_FISH, 0xD000, gTaskNoDependencies, gTaskSlot74Related },
    { "Second Safe Lock Intro", 0x20000026, LEVEL_W1_INSIDE_SAFE, 0xD000,
        gTaskSecondSafeLockIntroDependencies, gTaskNoDependencies },
    { "Open The Blast Doors", 0x20000027, LEVEL_W1_INSIDE_SAFE, 0xD000,
        gTaskSecondSafeLockDependencies, gTaskNoDependencies },
    { "Miners helmet", 0x20000028, LEVEL_W1_INSIDE_SAFE, 0xD000,
        gTaskMinersHelmetDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_INSIDE_SAFE, 0xD000, gTaskMinersHelmetWornDependencies, gTaskNoDependencies },
    { "Inside Safe Cash", 0x2000002D, LEVEL_W1_INSIDE_SAFE, 0xD002,
        gTaskInsideSafeCashDependencies, gTaskNoDependencies },
    { "Through The Clang's Domain", 0x20000029, LEVEL_W1_DOG_FISH_NURSERY_PART1, 0xD000,
        gTaskDogFishNurseryPart1Dependencies, gTaskNoDependencies },
    { "Cog Needs His Women", 0x20000023, LEVEL_W1_COG_LAND, 0xD000,
        gTaskNastyAndNiceCogsDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, gTaskCogsOrderDependencies, gTaskNoDependencies },
    { "Pull The Dogfish In", 0x20000024, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, gTaskTurnTheCogsRelated },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "The Vampire Bats Tower", 0x20000022, LEVEL_W1_COG_LAND, 0xD000,
        gTaskVampireBatsDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_COG_LAND, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Rollin' Cavern", 0x20000030, LEVEL_W1_BRONTO_CAVERN, 0xD000,
        gTaskRockRollingCavernDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, gTaskEnterBrontoCavernDependencies, gTaskNoDependencies },
    { "Sacrifice a Baby", 0x20000033, LEVEL_W1_BRONTO_CAVERN, 0xD005,
        gTaskSacrificeAndBabyDinoSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD005,
        gTaskSacrificeAndBabyDinoSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, gTaskRockyBouncersDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, gTaskBrontoHeadDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, gTaskFlamerRocksDependencies, gTaskNoDependencies },
    { "Bronto Snot Head", 0x20000034, LEVEL_W1_BRONTO_CAVERN, 0xD007,
        gTaskBrontoSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD000, gTaskBrontoSharedDependencies, gTaskNoDependencies },
    { "Worship Me", 0x20000036, LEVEL_W1_BRONTO_CAVERN, 0xD002, gTaskWorshipMeDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD003, gTaskWeaselCavernBombDependencies, gTaskNoDependencies },
    { "BLOW UP THE CAVERN", 0x2000003C, LEVEL_W1_BRONTO_CAVERN, 0xD006,
        gTaskWeaselBombTimerDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD004, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_CAVERN, 0xD004, gTaskBrontoMouthTonsilDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_BRONTO_THROAT, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "HATCH THE EGG", 0x20000031, LEVEL_W1_RAPTOR_NEST, 0xD001,
        gTaskHatchTheEggDependencies, gTaskNoDependencies },
    { "GET BABY DINO TO CAVERN", 0x20000032, LEVEL_W1_RAPTOR_NEST, 0xD001,
        gTaskGetBabyDinoToCavernDependencies, gTaskNoDependencies },
    { "FIND UGGA HAT", 0x20000035, LEVEL_W1_RAPTOR_NEST, 0xD000,
        gTaskFindUggaHatDependencies, gTaskNoDependencies },
    { "THROW BOMB IN NEST", 0x2000003D, LEVEL_W1_RAPTOR_NEST, 0xD000,
        gTaskThrowBombInNestDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_RAPTOR_NEST_FLOODED, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Solid", 0x20000038, LEVEL_W1_ROCK_SOLID, 0xD000,
        gTaskRockSolidSharedDependencies, gTaskNoDependencies },
    { "Rock Solid Roll Rock", 0x20000037, LEVEL_W1_ROCK_SOLID, 0xD000,
        gTaskRockSolidSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_ROCK_SOLID, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "Rock Solid Cash", 0x20000039, LEVEL_W1_ROCK_SOLID, 0xD000,
        gTaskRockSolidCashDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_ROCK_SOLID, 0xD000, gTaskRockSolidDancingDependencies, gTaskNoDependencies },
    { "MEET WEASEL BOSS", 0x2000003A, LEVEL_W1_ROCK_SOLID, 0xD000,
        gTaskMeetWeaselBossDependencies, gTaskNoDependencies },
    { "Dining Dino", 0xA0000040, LEVEL_W1_DINO_ARENA, 0xD000, gTaskDiningDinoDependencies, gTaskNoDependencies },
    { "Bugga the Knut", 0x20000041, LEVEL_W1_DINO_ARENA, 0xD000, gTaskUggaBossDependencies, gTaskNoDependencies },
    { "Meet The Ugga Babe", 0x20000042, LEVEL_W1_DINO_ARENA, 0xD000,
        gTaskUggaBabeAndDinoCashSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_U_BEND, 0xD002, gTaskUggaBabeAndDinoCashSharedDependencies, gTaskNoDependencies },
    { "Enter Poo Cabin", 0x8000000D, LEVEL_W1_POO_CABIN, 0xD000,
        gTaskEnterPooCabinStartDependencies, gTaskEnterPooCabinStartRelated },
    { NULL, 0x40000000, LEVEL_W1_POO_CABIN, 0xD000, gTaskEnterPooCabinDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_CABIN, 0xD001, gTaskNoDependencies, gTaskNoDependencies },
    { "Leave Poo Cabin", 0x2000000F, LEVEL_W1_POO_CABIN, 0xD001,
        gTaskLeavePooCabinDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_CABIN, 0xD001, gTaskNoDependencies, gTaskNoDependencies },
    { "Poo Sweetcorn Teeth", 0xA0000011, LEVEL_W1_POO_BOSS, 0xD000,
        gTaskPooSweetcornTeethDependencies, gTaskNoDependencies },
    { "Poovarotti Sings", 0x20000012, LEVEL_W1_POO_BOSS, 0xD000, gTaskPooBossDependencies, gTaskNoDependencies },
    { "Poovarotti Flush", 0x20000013, LEVEL_W1_POO_BOSS, 0xD000,
        gTaskPooBossFlushDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_POO_BOSS, 0xD000, gTaskNoDependencies, gTaskNoDependencies },
    { "WEASEL POO SCAM", 0xA0000014, LEVEL_W1_U_BEND, 0xD004, gTaskWeaselPooScamDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W1_VOLCANO_INSIDE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Ugga Lava Race Start", 0xA000003E, LEVEL_W1_VOLCANO_RACE, 0x0,
        gTaskUggaLavaRaceStartDependencies, gTaskNoDependencies },
    { "Ugga Lava Race", 0x2000003F, LEVEL_W1_VOLCANO_RACE, 0x0,
        gTaskUggaLavaRaceDependencies, gTaskNoDependencies },
    { "Bull Shitters", 0xE, LEVEL_W1_BULL_PADDOCK, 0xD000,
        gTaskBullShittersSharedDependencies, gTaskNoDependencies },
    { NULL, 0x40000000, LEVEL_W1_BULL_PADDOCK, 0xD000,
        gTaskBullShittersSharedDependencies, gTaskBullShittersRelated },
    { "Fire Imp Frenzy", 0x2000002A, LEVEL_W2_BOILERROOM, 0xD000,
        gTaskFireImpFrenzyDependencies, gTaskNoDependencies },
    { "Boiler Big Nuts Boss", 0x2000002B, LEVEL_W2_BOILERROOM, 0xD000,
        gTaskBoilerBigNutsDependencies, gTaskNoDependencies },
    { "Bowling Bollocks", 0x2000002C, LEVEL_W2_BOILERROOM, 0xD004,
        gTaskBowlingBollocksDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_BOILERROOM, 0xD004, gTaskBowlingBollocksDoneDependencies, gTaskNoDependencies },
    { "Beach Assault Bloodbath", 0x2000004C, LEVEL_W2_OUTSIDE_MOLEHOLE, 0xD000,
        gTaskBeachAssaultDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_OUTSIDE_MOLEHOLE, 0xD001, gTaskBunkerPadlockDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_WARBOSS, 0xD002, gTaskBeachEscapeDependencies, gTaskNoDependencies },
    { "Beach Sail Away", 0x2000005C, LEVEL_W2_OUTSIDE_MOLEHOLE, 0x0,
        gTaskBeachSailAwayDependencies, gTaskNoDependencies },
    { "Lift Tunnel", 0x2000004D, LEVEL_W2_LIFTTUNNEL, 0xD000, gTaskLiftTunnelDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_LIFTTUNNEL, 0xD004, gTaskLiftTunnelEscapeDependencies, gTaskNoDependencies },
    { "Flame Tunnel", 0x2000004E, LEVEL_W2_FLAMETUNNEL, 0xD000, gTaskFlameTunnelDependencies, gTaskNoDependencies },
    { "Machine Gun Nest", 0x20000050, LEVEL_W2_MACHINEGUNNEST, 0xD000,
        gTaskMachineGunNestDependencies, gTaskNoDependencies },
    { "Annihilation", 0x20000051, LEVEL_W2_MACHINEGUNNEST, 0xD000,
        gTaskAnnihilationDependencies, gTaskNoDependencies },
    { "Execute Private Rodent?", 0x20000052, LEVEL_W2_CANYON, 0xD000,
        gTaskExecutePrivateRodentDependencies, gTaskNoDependencies },
    { "Saved Private Rodent", 0x20000053, LEVEL_W2_CANYON, 0xD000,
        gTaskSavedPrivateRodentDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_CANYON, 0xD000, gTaskMoleyMineFieldDependencies, gTaskNoDependencies },
    { "Parachute Lock", 0x20000054, LEVEL_W2_CANYON, 0xD002, gTaskCanyonLockDependencies, gTaskCanyonLockRelated },
    { "Canyon End Tediz", 0x20000055, LEVEL_W2_CANYON, 0xD002,
        gTaskCanyonEndTedizDependencies, gTaskCanyonEndTedizRelated },
    { NULL, 0x60000000, LEVEL_W2_TANK_FACTORY, 0xD000, gTaskTankStartDependencies, gTaskTankStartRelated },
    { NULL, 0x60000000, LEVEL_W2_TANK_FACTORY, 0xD000, gTaskTankDependencies, gTaskNoDependencies },
    { "Tank Blow Tunnel Door", 0x20000056, LEVEL_W2_TANK_FACTORY, 0xD000,
        gTaskTankBlowTunnelDoorDependencies, gTaskNoDependencies },
    { "A Tank Too Far", 0x20000058, LEVEL_W2_TANK_FACTORY, 0xD000,
        gTaskRemotetankDependencies, gTaskNoDependencies },
    { "Tank Acid Tunnel", 0x20000057, LEVEL_W2_TANKTUNNEL, 0x0, gTaskTankTunnelDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_TANKTUNNEL, 0x0, gTaskTankTunnelRisenAcidDependencies, gTaskNoDependencies },
    { "Electric Eel", 0xA000004A, LEVEL_W2_HARBOUR, 0x0,
        gTaskEelAndPlaneSharedDependencies, gTaskElectricEelRelated },
    { "Blast the wreckage", 0x2000004B, LEVEL_W2_HARBOUR, 0x0,
        gTaskEelAndPlaneSharedDependencies, gTaskBlowUpThePlaneRelated },
    { NULL, 0x60000000, LEVEL_W2_HARBOUR, 0x0, gTaskHarbourReturnDependencies, gTaskNoDependencies },
    { "Up Periscope", 0x20000059, LEVEL_W2_WARBOSS, 0x0, gTaskUpPeriscopeDependencies, gTaskNoDependencies },
    { "War Boss", 0x2000005A, LEVEL_W2_WARBOSS, 0x0, gTaskWarBossDependencies, gTaskNoDependencies },
    { "War Boss Countdown", 0x2000005B, LEVEL_W2_WARBOSS, 0xD002,
        gTaskWarBossCountdownDependencies, gTaskNoDependencies },
    { "Medical Mayhem", 0x2000004F, LEVEL_W2_LAB, 0xD000, gTaskMedicalMayhemDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W2_LAB, 0xD000, gTaskMedicalSwitchesDependencies, gTaskNoDependencies },
    { "Horror Intro", 0xA0000045, LEVEL_W3_HORROR_INTRO, 0x0, gTaskZombieIntroDependencies, gTaskNoDependencies },
    { "Zombie Grave Shoot", 0x20000046, LEVEL_W3_HORROR_INTRO, 0xD004,
        gTaskZombieGraveShootDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_OUTHOUSE, 0x0,
        gTaskWormsAndBatulaSharedDependencies, gTaskNoDependencies },
    { "Count Batula", 0x20000047, LEVEL_W3_HAUNTED_HOUSE, 0xD005,
        gTaskWormsAndBatulaSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_HOUSE, 0xD005, gTaskCountBatulaDependencies, gTaskNoDependencies },
    { "Zombie Fest", 0x20000048, LEVEL_W3_HAUNTED_HOUSE, 0x0,
        gTaskZombieFestSharedDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HAUNTED_HOUSE, 0x0, gTaskZombieFestSharedDependencies, gTaskNoDependencies },
    { "Haunted Barrel Roll", 0x20000049, LEVEL_W3_HAUNTED_HOUSE, 0x0,
        gTaskHauntedBarrelRollDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W3_HORROR_INTRO, 0x0, gTaskHauntedBarrelRollEndDependencies, gTaskNoDependencies },
    { "Bank Entrance", 0xA000005E, LEVEL_W5_BANK_ENTRANCE, 0xD001,
        gTaskBankEntranceStartDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W5_BANK_ENTRANCE, 0xD001, gTaskBankEntranceDependencies, gTaskNoDependencies },
    { "The Vertex (TM)", 0x2000005F, LEVEL_W5_BANK, 0x0, gTaskTheHeistDependencies, gTaskNoDependencies },
    { "Bank Vault", 0x20000060, LEVEL_W5_BANK_END, 0x0, gTaskBankVaultDependencies, gTaskNoDependencies },
    { "Blade Boardroom", 0x2000003B, LEVEL_W5_BLADE_BOARDROOM, 0x0,
        gTaskBladeBoardroomDependencies, gTaskNoDependencies },
    { "End Arena", 0x20000061, LEVEL_W5_END_ARENA, 0x0, gTaskEndArenaStartDependencies, gTaskNoDependencies },
    { "Fight The Alien (no suit)", 0x20000062, LEVEL_W5_END_ARENA, 0xD003,
        gTaskFightTheAlienNoSuitDependencies, gTaskNoDependencies },
    { "Fight The Alien", 0x20000063, LEVEL_W5_END_ARENA, 0xD001,
        gTaskFightTheAlienDependencies, gTaskNoDependencies },
    { "MP Heist", 0xA0000065, LEVEL_WMP_HEIST, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Tank Battle", 0x20000066, LEVEL_WMP_TANK, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Beach", 0x20000067, LEVEL_WMP_BEACH, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP War", 0x20000068, LEVEL_WMP_MAIN_WAR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Beach War", 0x20000069, LEVEL_WMP_BEACH_WAR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Volcano", 0x2000006A, LEVEL_WMP_VOLCANO_RACE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Tunnels", 0x2000006B, LEVEL_WMP_TUNNELS, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "MP Raptor", 0x2000006C, LEVEL_WMP_RAPTOR, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Introduction", 0x20000001, LEVEL_W5_THRONE_ROOM, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "The Table Problem", 0x2000006E, LEVEL_W1_TRAINING, 0x9,
        gTaskTheTableProblemDependencies, gTaskNoDependencies },
    { "The Experiment", 0x2000006F, LEVEL_THE_WINDMILL, 0xD000,
        gTaskTheExperimentDependencies, gTaskNoDependencies },
    { "A Red Squirrel", 0x20000070, LEVEL_THE_WINDMILL, 0xD000,
        gTaskARedSquirrelDependencies, gTaskNoDependencies },
    { "Is That Bridge Safe", 0xA000006D, LEVEL_W5_BANK_ENTRANCE, 0x0,
        gTaskTheBankBridgeDependencies, gTaskNoDependencies },
    { "Rocky Gets Berri", 0x20000071, LEVEL_W1_POO_BOSS, 0x0,
        gTaskRockyGetsBerriDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_THE_WINDMILL, 0xD01A, gTaskItsWarDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_W5_BANK_ENTRANCE, 0xD001, gTaskConkerMatrixDependencies, gTaskNoDependencies },
    { "End of Game Cutscene and Credits", 0x20000064, LEVEL_W5_END_ARENA, 0x0,
        gTaskEndGameCutsceneDependencies, gTaskNoDependencies },
    { NULL, 0x60000000, LEVEL_FRONTEND, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "LogoScreen", 0xA0000000, LEVEL_WFRONTEND_TABLE, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "First Death", 0x20000072, LEVEL_WFRONTEND_HELL, 0x0, gTaskNoDependencies, gTaskNoDependencies },
    { "Ha Ha Ha Your Dead", 0x20000073, LEVEL_W5_THRONE_ROOM, 0x0,
        gTaskHaHaHaYourDeadDependencies, gTaskNoDependencies },
};

/* Resource descriptor name accessor; unnamed records return NULL. */
const char *task_get_name(s32 taskId) {
    return gTaskTable[taskId].name;
}
u16 task_get_level(s32 taskId) {
    return gTaskTable[taskId].level;
}
s32 task_get_entrance(s32 taskId) {
    return gTaskTable[taskId].entranceAndFlags & 0xFFF;
}
s32 task_get_packed_id(s32 taskId) {
    return gTaskTable[taskId].packedId;
}
s32 task_find_by_list_number(s32 listNumber) {
    s32 i = 0;

    for (; i < 204; i++) {
        if ((gTaskTable[i].name != 0) && (listNumber == ((gTaskTable[i].packedId & 0x1FFFFFFF) + 1))) {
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

s32 task_check_dependencies(s32 taskId) {
    const u16 *deps = gTaskTable[taskId].dependencies;
    s32 i;
    s32 dependenciesDone;

    for (i = 0; deps[i] != 0xFFFF; i++) {
        dependenciesDone = task_check_dependencies(deps[i]);
        if (!(gTaskDoneBits[deps[i] >> 3] & (1 << (deps[i] & 7))) || dependenciesDone == 0) {
            return 0;
        }
    }
    return 1;
}
extern void task_complete_list(s32 arg0, void (*arg1)(s32));
void task_complete_dependencies();

void chapter_complete_start_dependencies(void) {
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

    related = gTaskTable[taskId].relatedTasks;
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

typedef struct ChapterSceneRelocation {
    s32 offset;
    u32 sizeAndFlags;
} ChapterSceneRelocation;

/* One entry of the list gChapterTaskResources. The first holds the number of the others. */
typedef struct ChapterDirectoryEntry {
    void *data;
    s32 sizeOrSceneCount;
} ChapterDirectoryEntry;

/* What one resource entry points to; chapter_load_tasks drops the top four bits of count and halves the rest. */
typedef struct ChapterSceneTasks {
    s16 *startScore;
    s32 scoreSize;
    s16 *dependencies;
    u32 count;
} ChapterSceneTasks;

u8 chapter_load_tasks(s32 chapter, s32 *sceneCountOut) {
    u8 *base;
    u32 index;
    s32 done;
    u32 count;
    ChapterSceneRelocation *reloc;
    ChapterSceneTasks *resource;

    count = 0;
    base = gChapterTaskResources = (u8 *)asset_load_relocated(0, 0, &count, 3, 8, 0, chapter);
    if (base == NULL) {
        *sceneCountOut = 0;
        return 0;
    }
    ((ChapterDirectoryEntry *)base)->sizeOrSceneCount = count - 1;
    *sceneCountOut = count - 1;
    for (index = 1; index < count; index++) {
        done = 0;
        reloc = *(ChapterSceneRelocation **)((u8 (*)[8])gChapterTaskResources)[index];
        while (!done) {
            reloc->offset += *(s32 *)((u8 (*)[8])gChapterTaskResources)[index];
            if (reloc->sizeAndFlags & 0x80000000) {
                done = 1;
            }
            reloc->sizeAndFlags &= 0x0FFFFFFF;
            reloc++;
        }
        resource = (&((ChapterDirectoryEntry *)base)[index - 1])[1].data;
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
s32 chapter_get_task(s32 chapter, s32 sceneIndex, s32 *taskOut, s32 *scoreOut) {
    u8 *base;
    u8 *entry;
    ChapterSceneTasks *resource;
    s16 *dependencies;
    s16 dependency;
    u32 index;
    u32 count;

    base = (u8 *)gChapterTaskResources;
    entry = ((u8 (*)[8])base)[sceneIndex];
    if (base == 0) {
        if (taskOut != 0) {
            *taskOut = TASK_INTRODUCTION;
        }
        if (scoreOut != 0) {
            *scoreOut = 0;
        }
        return 0;
    }
    resource = ((ChapterDirectoryEntry *)entry)[1].data;
    if (resource == 0) {
        if (taskOut != 0) {
            *taskOut = TASK_INTRODUCTION;
        }
        if (scoreOut != 0) {
            *scoreOut = 0;
        }
        return 0;
    }
    if (taskOut != 0) {
        *taskOut = resource->dependencies[0];
        resource = ((ChapterDirectoryEntry *)entry)[1].data;
    }
    if (scoreOut != 0) {
        *scoreOut = resource->startScore[0];
        resource = ((ChapterDirectoryEntry *)entry)[1].data;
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
