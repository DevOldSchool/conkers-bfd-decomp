# Tasks and chapter start

[Names and their evidence](README.md)

These US names await review.

Each [task table](../../../src/game/events/chapter_tasks.c) entry
occupies 0x14 bytes. The pointer at 0x0C gives the dependencies
that task_check_dependencies checks recursively. The pointer at
0x10 gives tasks that task_complete_related marks complete. Both
lists end in 0xFFFF. Their direction matters. An entry in the
second list need not be complete to satisfy the first.

Names follow the **retail row that owns the pointer** in
[task_ids.h](../../../include/task_ids.h). A slot number preserves
the identity of rows 22 and 71 through 74, where the header
deliberately leaves a gap. The numbers in the tables below are
zero-based retail task indices. Each row shows the owner or
owners on the left of the arrow and the list contents in order
on the right.

Of the 180 address-labelled arrays in this unit, 178 have a
task table reference. Nine of those have two owners each.
The arrays at 0x8009E5F0 and 0x8009E614 both hold task 62
and the terminator. Neither has a pointer in this table.
The empty lists for tasks 4 and 58 have their own pointers,
distinct from gTaskNoDependencies.

## Starting a chapter

[chapter_start](../../../src/game/ui/menu_and_match_flow.c) gets
the task ID and start score from chapter_get_task unless the
override is enabled. The [chapter scene format](../../../scripts/chapter_scenes_codec.py)
also describes the leading score and the list of task indices.
The loader replaces the first entry's size with the number of
scenes and converts the task list length in bytes to a count.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509CC94` | `chapter_complete_start_dependencies` | Receives the selected task in a0 from chapter_start. The US instructions leave a0 intact through the call to task_complete_dependencies, despite the old-style declaration at the call site. |
| `D_8008FDAC` | `gChapterTaskOverride` | The selected task ID when the override mode is nonzero. This also supplies the level and default entrance. |
| `D_8008FDB4` | `gChapterOverrideMode` | A nonzero value bypasses the chapter lookup. Mode 2 briefly writes gDemoEntrance to gLevelEntrances[0]. The [level change](../../../src/game/levels/level_change_request.c) in case 6 writes the task entrance back. [Level load](../../../src/game/levels/level_start.c) selects the demo entrance separately for menu screen 2. |

## Individual dependencies

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009E474` | `gTaskTrainingDrunkenScarecrowDependencies` | 0 → 191 |
| `D_8009E480` | `gTaskTrainingCureHangOverDependencies` | 1 → 0 |
| `D_8009E484` | `gTaskTrainingBeardyHeliumDependencies` | 2 → 0 |
| `D_8009E488` | `gTaskTrainingBeardyExtraDrinkDependencies` | 3 → 2 |
| `D_8009E478` | `gTaskTrainingJumpingDependencies` | 4 → empty |
| `D_8009E48C` | `gTaskTrainingFryingPanDependencies` | 5 → 191 |
| `D_8009E498` | `gTaskTrainingTheBaddieIntroDependencies` | 6 → 4 |
| `D_8009E4A8` | `gTaskTrainingTheBaddieDependencies` | 7 → 6 |
| `D_8009E4AC` | `gTaskTheSadBeesHiveDependencies` | 10 → 5, 7, 192 |
| `D_8009E4B4` | `gTaskTheBeeHiveAgainWithCutsceneDependencies` | 11 → 114, 10 |
| `D_8009E4DC` | `gTaskTheBeeHiveAgainDependencies` | 12 → 11 |
| `D_8009E4CC` | `gTaskTheBeeHiveAgainMusicDependencies` | 13 → 114, 10 |
| `D_8009E4D4` | `gTaskTheBeeHiveAgainLevelCutsceneDependencies` | 14 → 114, 10 |
| `D_8009E4E0` | `gTaskAfterHiveReturnedDependencies` | 15 → 10 |
| `D_8009E4E4` | `gTaskAfterHiveReturnedAgainDependencies` | 16 → 44 |
| `D_8009E4E8` | `gTaskHoneyMoneyDependencies` | 18 → 194, 10 |
| `D_8009E4F8` | `gTaskStompTheStumpsDependencies` | 21 → 20 |
| `D_8009E4FC` | `gTaskSlot22Dependencies` | 22 → 21, 19 |
| `D_8009E504` | `gTaskGasMaskStartDependencies` | 23 → 22 |
| `D_8009E508` | `gTaskGasMaskDependencies` | 24 → 23 |
| `D_8009E50C` | `gTaskPooBallStartDependencies` | 26 → 133 |
| `D_8009E510` | `gTaskPooBallDependencies` | 27 → 26 |
| `D_8009E514` | `gTaskPooMountainBigBeetleDependencies` | 28 → 192, 21 |
| `D_8009E528` | `gTaskPooMountainDependencies` | 29 → 28 |
| `D_8009E52C` | `gTaskPooMoneyDependencies` | 30 → 194 |
| `D_8009E574` | `gTaskWhirlpoolDependencies` | 33 → 32, 31 |
| `D_8009E57C` | `gTaskStoneFacedIslandDependencies` | 34 → 126 |
| `D_8009E580` | `gTaskRollAndRatStillNoMoneyDependencies` | 36 → 35 |
| `D_8009E584` | `gTaskRollAndRatStillNoMoney2Dependencies` | 37 → 36 |
| `D_8009E588` | `gTaskRollAndRatStillNoMoney3Dependencies` | 38 → 37 |
| `D_8009E58C` | `gTaskRollAndRatDependencies` | 39 → 44, 38, 114, 73 |
| `D_8009E530` | `gTaskWindmillExplodedDependencies` | 42 → 160 |
| `D_8009E534` | `gTaskBeeCavernDeepStrikeDependencies` | 43 → 114, 17, 10, 14 |
| `D_8009E54C` | `gTaskBeeCavernDeepStrikeReturnDependencies` | 44 → 43 |
| `D_8009E5E0` | `gTaskMrAndMrsCrateDependencies` | 45 → 10, 21, 193 |
| `D_8009E5B0` | `gTaskCheeseFrenzyArenaDependencies` | 46 → 45 |
| `D_8009E5B4` | `gTaskBarnDoorsDependencies` | 48 → 45 |
| `D_8009E5B8` | `gTaskLeaveTheBarnDependencies` | 51 → 49, 60 |
| `D_8009E5C0` | `gTaskWaterTowerDependencies` | 53 → 45 |
| `D_8009E5C4` | `gTaskMeetKingBeeDependencies` | 54 → 51 |
| `D_8009E5C8` | `gTaskSunflowerBabeDependencies` | 55 → 49 |
| `D_8009E5D0` | `gTaskSunflowerBabeBounceableDependencies` | 56 → 55 |
| `D_8009E5D4` | `gTaskBarnHighDiveCashDependencies` | 58 → empty |
| `D_8009E5D8` | `gTaskLeapOfFaithDependencies` | 59 → 68, 53 |
| `D_8009E5EC` | `gTaskPokeTheStacksDependencies` | 60 → 45 |
| `D_8009E5F8` | `gTaskBurnTheBatsStartDependencies` | 61 → 60, 51 |
| `D_8009E600` | `gTaskBurnTheBatsDependencies` | 62 → 61, 51 |
| `D_8009E608` | `gTaskFreeFrankieDependencies` | 63 → 51 |
| `D_8009E5F4` | `gTaskCreateTerminatorHaystackDependencies` | 64 → 51 |
| `D_8009E60C` | `gTaskTerminatorHaystackDependencies` | 65 → 61, 64, 63 |
| `D_8009E620` | `gTaskBarnInsideBackRoomDependencies` | 66 → 68 |
| `D_8009E618` | `gTaskTerminatorHaystack2Dependencies` | 67 → 65 |
| `D_8009E61C` | `gTaskBarnArenaEscapeDependencies` | 68 → 67 |
| `D_8009E668` | `gTaskSnobbyCatfishDependencies` | 69 → 32, 31, 120, 26 |
| `D_8009E658` | `gTaskOpenTheSafeDependencies` | 70 → 69, 81, 83 |
| `D_8009E664` | `gTaskSlot71Dependencies` | 71 → 70 |
| `D_8009E674` | `gTaskSlot72Dependencies` | 72 → 69, 79, 71 |
| `D_8009E684` | `gTaskSlot73Dependencies` | 73 → 71 |
| `D_8009E624` | `gTaskSecondSafeLockIntroDependencies` | 75 → 71 |
| `D_8009E628` | `gTaskSecondSafeLockDependencies` | 76 → 75 |
| `D_8009E62C` | `gTaskMinersHelmetDependencies` | 77 → 76 |
| `D_8009E630` | `gTaskMinersHelmetWornDependencies` | 78 → 76 |
| `D_8009E638` | `gTaskInsideSafeCashDependencies` | 79 → 136 |
| `D_8009E634` | `gTaskDogFishNurseryPart1Dependencies` | 80 → 76 |
| `D_8009E640` | `gTaskNastyAndNiceCogsDependencies` | 81 → 69, 85 |
| `D_8009E650` | `gTaskCogsOrderDependencies` | 82 → 69, 81 |
| `D_8009E63C` | `gTaskVampireBatsDependencies` | 85 → 69 |
| `D_8009E690` | `gTaskRockRollingCavernDependencies` | 87 → 34 |
| `D_8009E694` | `gTaskEnterBrontoCavernDependencies` | 88 → 87 |
| `D_8009E6AC` | `gTaskRockyBouncersDependencies` | 91 → 34 |
| `D_8009E6B0` | `gTaskBrontoHeadDependencies` | 92 → 88 |
| `D_8009E69C` | `gTaskFlamerRocksDependencies` | 93 → 88 |
| `D_8009E6A8` | `gTaskWorshipMeDependencies` | 96 → 104 |
| `D_8009E6C8` | `gTaskWeaselCavernBombDependencies` | 97 → 107 |
| `D_8009E6CC` | `gTaskWeaselBombTimerDependencies` | 98 → 179 |
| `D_8009E6D0` | `gTaskBrontoMouthTonsilDependencies` | 100 → 89 |
| `D_8009E6EC` | `gTaskHatchTheEggDependencies` | 102 → 88 |
| `D_8009E6F0` | `gTaskGetBabyDinoToCavernDependencies` | 103 → 102 |
| `D_8009E6F4` | `gTaskFindUggaHatDependencies` | 104 → 94 |
| `D_8009E6F8` | `gTaskThrowBombInNestDependencies` | 105 → 104, 179 |
| `D_8009E6BC` | `gTaskRockSolidCashDependencies` | 110 → 107 |
| `D_8009E6C0` | `gTaskRockSolidDancingDependencies` | 111 → 107 |
| `D_8009E6C4` | `gTaskMeetWeaselBossDependencies` | 112 → 110 |
| `D_8009E708` | `gTaskDiningDinoDependencies` | 113 → 131 |
| `D_8009E70C` | `gTaskUggaBossDependencies` | 114 → 113 |
| `D_8009E714` | `gTaskEnterPooCabinStartDependencies` | 117 → 10, 23, 21, 25, 194 |
| `D_8009E728` | `gTaskEnterPooCabinDependencies` | 118 → 117 |
| `D_8009E72C` | `gTaskLeavePooCabinDependencies` | 120 → 118, 119, 133 |
| `D_8009E550` | `gTaskPooSweetcornTeethDependencies` | 122 → 29, 20, 118, 119, 133, 26 |
| `D_8009E560` | `gTaskPooBossDependencies` | 123 → 122 |
| `D_8009E564` | `gTaskPooBossFlushDependencies` | 124 → 123 |
| `D_8009E568` | `gTaskWeaselPooScamDependencies` | 126 → 196, 123 |
| `D_8009E700` | `gTaskUggaLavaRaceStartDependencies` | 130 → 105 |
| `D_8009E704` | `gTaskUggaLavaRaceDependencies` | 131 → 130 |
| `D_8009E73C` | `gTaskFireImpFrenzyDependencies` | 134 → 80 |
| `D_8009E740` | `gTaskBoilerBigNutsDependencies` | 135 → 134 |
| `D_8009E744` | `gTaskBowlingBollocksDependencies` | 136 → 135 |
| `D_8009E748` | `gTaskBowlingBollocksDoneDependencies` | 137 → 136 |
| `D_8009E74C` | `gTaskBeachAssaultDependencies` | 138 → 158, 159 |
| `D_8009E754` | `gTaskBunkerPadlockDependencies` | 139 → 138 |
| `D_8009E758` | `gTaskBeachEscapeDependencies` | 140 → 143 |
| `D_8009E75C` | `gTaskBeachSailAwayDependencies` | 141 → 140 |
| `D_8009E760` | `gTaskLiftTunnelDependencies` | 142 → 139 |
| `D_8009E764` | `gTaskLiftTunnelEscapeDependencies` | 143 → 162 |
| `D_8009E768` | `gTaskFlameTunnelDependencies` | 144 → 142 |
| `D_8009E76C` | `gTaskMachineGunNestDependencies` | 145 → 165 |
| `D_8009E770` | `gTaskAnnihilationDependencies` | 146 → 145 |
| `D_8009E790` | `gTaskExecutePrivateRodentDependencies` | 147 → 146 |
| `D_8009E794` | `gTaskSavedPrivateRodentDependencies` | 148 → 147 |
| `D_8009E798` | `gTaskMoleyMineFieldDependencies` | 149 → 148 |
| `D_8009E79C` | `gTaskCanyonLockDependencies` | 150 → 146 |
| `D_8009E7A4` | `gTaskCanyonEndTedizDependencies` | 151 → 150 |
| `D_8009E7AC` | `gTaskTankStartDependencies` | 152 → 150, 149 |
| `D_8009E7B8` | `gTaskTankDependencies` | 153 → 152 |
| `D_8009E7BC` | `gTaskTankBlowTunnelDoorDependencies` | 154 → 152 |
| `D_8009E7C0` | `gTaskRemotetankDependencies` | 155 → 156 |
| `D_8009E7C4` | `gTaskTankTunnelDependencies` | 156 → 154 |
| `D_8009E7C8` | `gTaskTankTunnelRisenAcidDependencies` | 157 → 156 |
| `D_8009E780` | `gTaskHarbourReturnDependencies` | 160 → 141 |
| `D_8009E784` | `gTaskUpPeriscopeDependencies` | 161 → 155 |
| `D_8009E788` | `gTaskWarBossDependencies` | 162 → 161 |
| `D_8009E78C` | `gTaskWarBossCountdownDependencies` | 163 → 162 |
| `D_8009E7CC` | `gTaskMedicalMayhemDependencies` | 164 → 144 |
| `D_8009E7D0` | `gTaskMedicalSwitchesDependencies` | 165 → 164 |
| `D_8009E7D4` | `gTaskZombieIntroDependencies` | 166 → 39, 7 |
| `D_8009E7DC` | `gTaskZombieGraveShootDependencies` | 167 → 166 |
| `D_8009E7E4` | `gTaskCountBatulaDependencies` | 170 → 169 |
| `D_8009E7EC` | `gTaskHauntedBarrelRollDependencies` | 173 → 171 |
| `D_8009E7F0` | `gTaskHauntedBarrelRollEndDependencies` | 174 → 173 |
| `D_8009E7F4` | `gTaskBankEntranceStartDependencies` | 175 → 42 |
| `D_8009E7F8` | `gTaskBankEntranceDependencies` | 176 → 175 |
| `D_8009E7FC` | `gTaskTheHeistDependencies` | 177 → 176 |
| `D_8009E800` | `gTaskBankVaultDependencies` | 178 → 177 |
| `D_8009E6D4` | `gTaskBladeBoardroomDependencies` | 179 → 110 |
| `D_8009E6D8` | `gTaskEndArenaStartDependencies` | 180 → 178 |
| `D_8009E6DC` | `gTaskFightTheAlienNoSuitDependencies` | 181 → 180 |
| `D_8009E6E0` | `gTaskFightTheAlienDependencies` | 182 → 181 |
| `D_8009E808` | `gTaskTheTableProblemDependencies` | 192 → 191, 1, 7 |
| `D_8009E810` | `gTaskTheExperimentDependencies` | 193 → 21, 192 |
| `D_8009E818` | `gTaskARedSquirrelDependencies` | 194 → 23, 25, 193 |
| `D_8009E804` | `gTaskTheBankBridgeDependencies` | 195 → 23 |
| `D_8009E820` | `gTaskRockyGetsBerriDependencies` | 196 → 124 |
| `D_8009E824` | `gTaskItsWarDependencies` | 197 → 173, 9 |
| `D_8009E82C` | `gTaskConkerMatrixDependencies` | 198 → 175 |
| `D_8009E6E4` | `gTaskEndGameCutsceneDependencies` | 199 → 182, 191 |
| `D_8009E830` | `gTaskHaHaHaYourDeadDependencies` | 203 → 191 |

## Shared dependencies

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009E570` | `gTaskWhirlpoolSharedDependencies` | 31, 32 → 21 |
| `D_8009E698` | `gTaskSacrificeAndBabyDinoSharedDependencies` | 89, 90 → 88 |
| `D_8009E6A0` | `gTaskBrontoSharedDependencies` | 94, 95 → 89, 103 |
| `D_8009E6B4` | `gTaskRockSolidSharedDependencies` | 107, 108 → 104, 96, 91 |
| `D_8009E710` | `gTaskUggaBabeAndDinoCashSharedDependencies` | 115, 116 → 114 |
| `D_8009E734` | `gTaskBullShittersSharedDependencies` | 132, 133 → 118 |
| `D_8009E774` | `gTaskEelAndPlaneSharedDependencies` | 158, 159 → 197 |
| `D_8009E7E0` | `gTaskWormsAndBatulaSharedDependencies` | 168, 169 → 167 |
| `D_8009E7E8` | `gTaskZombieFestSharedDependencies` | 171, 172 → 170 |

## Related completions

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009E47C` | `gTaskTrainingJumpingRelated` | 4 → 1 |
| `D_8009E490` | `gTaskTrainingFryingPanRelated` | 5 → 4, 1 |
| `D_8009E49C` | `gTaskTrainingTheBaddieIntroRelated` | 6 → 8, 5, 1, 4 |
| `D_8009E4BC` | `gTaskTheBeeHiveAgainWithCutsceneRelated` | 11 → 114, 10, 73, 72, 74, 86 |
| `D_8009E4F0` | `gTaskBeetlesIntroRelated` | 20 → 192, 10, 19 |
| `D_8009E51C` | `gTaskPooMountainBigBeetleRelated` | 28 → 20, 118, 119, 133, 120 |
| `D_8009E5A4` | `gTaskRollAndRatStartRelated` | 35 → 44, 114, 74, 68 |
| `D_8009E598` | `gTaskRollAndRatRelated` | 39 → 44, 38, 114, 73, 68 |
| `D_8009E540` | `gTaskBeeCavernDeepStrikeRelated` | 43 → 114, 17, 10, 14, 73 |
| `D_8009E5E8` | `gTaskMrAndMrsCrateRelated` | 45 → 22 |
| `D_8009E5CC` | `gTaskSunflowerBabeRelated` | 55 → 45 |
| `D_8009E660` | `gTaskOpenTheSafeRelated` | 70 → 83 |
| `D_8009E67C` | `gTaskSlot72Related` | 72 → 69, 136, 71 |
| `D_8009E688` | `gTaskSlot73Related` | 73 → 79 |
| `D_8009E68C` | `gTaskSlot74Related` | 74 → 72 |
| `D_8009E648` | `gTaskTurnTheCogsRelated` | 83 → 69, 81, 85 |
| `D_8009E720` | `gTaskEnterPooCabinStartRelated` | 117 → 45, 52, 20 |
| `D_8009E738` | `gTaskBullShittersRelated` | 133 → 132 |
| `D_8009E7A0` | `gTaskCanyonLockRelated` | 150 → 149 |
| `D_8009E7A8` | `gTaskCanyonEndTedizRelated` | 151 → 149 |
| `D_8009E7B4` | `gTaskTankStartRelated` | 152 → 151 |
| `D_8009E778` | `gTaskElectricEelRelated` | 158 → 195 |
| `D_8009E77C` | `gTaskBlowUpThePlaneRelated` | 159 → 158 |
