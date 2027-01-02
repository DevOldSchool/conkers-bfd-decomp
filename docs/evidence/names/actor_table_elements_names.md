# Actor fragment profiles, turn animation sets and thrown object moves

[Names and their evidence](README.md)

These US names await review.

The three arrays stay whole. The ROM builds each of the eleven
interior addresses independently. The named declarations in
[globals.h](../../../include/globals.h) let C refer to those addresses.
The [element check](../../../scripts/game_element_names.py) compares
their original positions with the US GAME symbol map, the declarations
and the notes beside the initializers. See the linked code comparisons
for the [fragment profiles](../data-layout/game_blood_fragment_profiles.md)
and the [animation and move tables](../data-layout/game_981e0_front_tables.md).

## Fragment profiles

[actor_get_fragment_effect_profile_index](../../../src/game/effects/blood.c)
switches on the actor's model byte. Each name below identifies a result
of that switch. Some models share a profile. The switch identifies
model 0xAB by number only.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A3FD8` | `gFragmentProfiles` | Twenty records give the joint offset, head model and variant. The burst and fragment routines select a record with the result of the model switch. |
| `D_800A3FF8` | `gTedizFragments` | Entry 2 covers the base Tediz, the ammunition belt and three variants. |
| `D_800A4018` | `gUgaAndPunkFragments` | Entry 4 covers both Uga Buga models in the switch and the surf punk with sunglasses. |
| `D_800A4028` | `gHatVillagerFragments` | Entry 5 selects the villager in a brown hat. |
| `D_800A4038` | `gBonnetVillagerFragments` | Entry 6 selects the villager in a striped bonnet. It has its own address even though its record equals entry 5. |
| `D_800A4058` | `gDressZombieFragments` | Entry 8 selects the zombie in a purple dress. |
| `D_800A4068` | `gSuitZombieFragments` | Entry 9 selects the zombie in a dark suit. The fragment code compares the selected address to both zombie entries. |
| `D_800A40C8` | `gBroadTedizFragments` | Entry 15 selects the broad-shouldered Tediz variant. The burst code also uses this address to choose a 0.6 scale. |
| `D_800A40F8` | `gModel171Fragments` | Model 171 (0xAB) selects entry 18. The burst code tests this address alongside entries 2 and 15. |

## Turn animation sets

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099A3C` | `gTurnAnimationSets` | [actor_start_turn_animation](../../../src/game/actors/actor_movement_combat_and_animation.c) chooses left and right animation IDs from a ten-byte row using two angle limits. The actor stores the row plus one in `turnAnimationSet`. |
| `D_80099A3E` | `gTurnSet0MiddleLimit` | [actor_play_turn_to_player](../../../src/game/animation/actor_animation_events.c) selects index 2 above the angle at row 0, column 2 after testing the upper limit. |
| `D_80099A43` | `gTurnSet0UpperLimit` | The same function tests row 0, column 7 first for index 5. Its value of 255 leaves this branch unreachable for a byte angle. |

## Thrown object moves

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099AC4` | `gThrownObjectMoves` | [thrown_object_create](../../../src/game/animation/actor_animation_events.c) adds one to the move selected by object kind and stores the result in `attackMoveIndexPlusOne`. The hit path also indexes the 19-byte table. |
| `D_80099AD1` | `gThrowExplosionMove` | The [hit path](../../../src/game/actors/actor_spawning_and_shots.c) calls `explosion_create_with_particle_spread` when the selected address is entry 13. Other entries with the same move number do not pass this comparison. |
