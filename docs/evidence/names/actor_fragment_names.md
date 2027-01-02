# Actor fragment model lists and explosion effects

[Names and their evidence](README.md)

These US names await review.

The [profile switch](../../../src/game/effects/blood.c)
maps the actor model byte to a profile or 0x63. The model lists
hold indices for model effects. They are separate from the
[fragment profiles](../data-layout/game_blood_fragment_profiles.md)
that give the joint offset, head model and variant. See the [profile names](actor_table_elements_names.md) for the table
and the eight element addresses.

## Model selectors

actor_burst_into_parts passes the whole list or shortens the
count by two. player_burst_on_ground advances the pointer by
two and shortens the count by two, keeping a different subset.
The average of horizontal and vertical actor scale supplies
the size base. [The emission loop](../../../src/game/effects/particle_spread_and_emission.c)
multiplies it by the selected scale.

The callback byte at 0x40 becomes groundCallback when the
chance test succeeds. It selects slot 12 for the spider, 13 for
rock models, 10 for profile 18 and 11 for the rest.
[Draw slot 1](../../../src/game/effects/model_effects.c) reads profile 1's
texture number, segment 6 and minimum user count of 3 after
the event counter. The counter starts at four. These fields
are only initialized for that draw slot.

fragment_model_event subtracts one on event 0x45. It sets flag
0x80 after the count goes below zero. actor_emit_fragments
broadcasts this event after its call to the emission loop.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80089A20` | `gFragmentModelsByProfile` | Pointers to 20 model-index lists in the order returned by actor_get_fragment_effect_profile_index. |
| `D_800A3F14` | `gFragmentModelCounts` | Each word counts the s32 indices in one list. The counts also give the distance to the next list in words. |
| `D_800A3F64` | `gFragmentGroundCallbacks` | The last byte of the burst descriptor selects a model ground callback when the chance test succeeds. |
| `D_800A3C30` | `gFragmentScales` | Fifteen scale multipliers, all 1.0. model_effect_emit_each uses the same index for a model ID and its multiplier. |
| `D_800A4258` | `gWeaselFragmentTeamTextures` | Profile 1 passes a texture in the binding at payload offset four. Actor team selects entries 0 to 2 or the fallback at 3. |
| `func_15133D20` | `fragment_bounce_with_sound` | Ground slot 11 invokes the low-speed check and can play sound 0x1B8 through 0x1C1 at the previous position. |

## Fragment lists

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A3C6C` | `gConkerFragmentModels` | Profile 0. Model IDs 0 to 4. |
| `D_800A3C94` | `gWeaselFragmentModels` | Profile 1. Both guard variants and the Wise Guy. |
| `D_800A3CB4` | `gTedizFragmentModels` | Profile 2. Includes the ammunition belt and three other Tediz variants. |
| `D_800A3CD4` | `gSoldierFragmentModels` | Profile 3. Includes Rodent and both ordinary soldier cases. |
| `D_800A3CF4` | `gUgaBugaFragmentModels` | Profile 4. Both Uga Buga cases and the Surf Punk with sunglasses. |
| `D_800A3D14` | `gBrownHatFragmentModels` | Profile 5. Brown hat villager. |
| `D_800A3D34` | `gBonnetFragmentModels` | Profile 6. Striped bonnet villager. |
| `D_800A3D54` | `gBlackOutfitFragmentModels` | Profile 7. Conker in the black outfit. |
| `D_800A3D7C` | `gPurpleDressZombieFragmentModels` | Profile 8. Zombie in the purple dress. |
| `D_800A3D9C` | `gDarkSuitZombieFragmentModels` | Profile 9. Zombie in the dark suit. |
| `D_800A3DBC` | `gRoboSpiderFragmentModels` | Profile 10. This is the longest list with twelve entries. |
| `D_800A3DEC` | `gTntImpFragmentModels` | Profile 11. TNT Imp. |
| `D_800A3E0C` | `gHelmetWeaselFragmentModels` | Profile 12. Weasel in black helmet and uniform. |
| `D_800A3E2C` | `gRockFragmentModels` | Profile 13. Rockman, Rockman with bow tie and Rockwoman. |
| `D_800A3E48` | `gDecoratedSoldierFragmentModels` | Profile 14. Both decorated uniform cases. |
| `D_800A3E70` | `gBroadShoulderTedizFragmentModels` | Profile 15. Broad-shouldered Tediz variant. |
| `D_800A3E90` | `gUnrobedGreggFragmentModels` | Profile 16. Gregg without the robe. |
| `D_800A3EB4` | `gHoodedGreggFragmentModels` | Profile 17. Hooded Gregg and the scythe model. |
| `D_800A3ED4` | `gModelABFragmentModels` | Profile 18. The only case is actor model 0xAB. |
| `D_800A3EF0` | `gModel9AFragmentModels` | Profile 19. The only case is actor model 0x9A. |

## Explosion path

[Event 32](../../../src/game/events/event_effect.c) and
[player transport handling](../../../src/game/players/player_movement_and_slopes.c)
call the [explosion routine](../../../src/game/effects/ground/ground_spray_and_fragments.c).
The sound, shake, rumble and body hide precede the joint matrix
and visibility tests. With the first three models, a visible
burst requests one more model than the profile count.

The independent spread initializer in this unit has no known
caller. Compare [explosion_init_particles](../../../src/game/weapons/rockets_and_explosions.c)
for the count and callback layout. Its name describes the
writes only and leaves the event unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D5A6C` | `actor_explode_into_fragments` | Event 32 and the transport death path. Hides the body and uses the motion and collision normal to scatter model effects. |
| `D_800A0A30` | `gExplosionFragmentModels` | The three additional models 108, 109 and 110 precede the profile models starting at index two. |
| `func_150D6388` | `fragment_explosion_create_expansion` | Spawns an expanding model with random duration and alpha at the explosion center. |
| `func_150D6434` | `fragment_explosion_create_pulse` | Spawns a pulse model at the same position with three randomized parameters. |
| `func_150D66A4` | `fragment_explosion_flash_view` | Requests a white flash for the actor camera. Alpha ranges from 200 to 255 and duration from 25 to 30. |
| `func_150D64E8` | `particle_spread_init_six_stream_base` | Sets the stream count base to six and range to three. The callback index is disabled for at least three views or eight players including bots. |
