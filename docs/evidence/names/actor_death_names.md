# Actor death effects and model fragments

[Names and their evidence](README.md)

These US names await review.

The [death switch](../../../src/game/players/player_death_and_respawn.c)
dispatches on owner->id. The model numbers in the names are
hexadecimal. These describe the switch cases without assuming
a particular character name or level. Several cases share one
handler. The event key and group are 0xFF and 1 on the calls
that take those arguments.

[model_effect_emit_each](../../../src/game/effects/particle_spread_and_emission.c)
walks model indices and size multipliers together. The related
model_effect_emit uses a selected index for both arrays.
These fragment IDs are separate from the model byte that
selects a death handler.

## Dispatch

[Model 0x20](../../../src/game/effects/actors/shed_pieces_and_edge_trails.c)
has two entry points, each with its own model check. For the
[detach wrapper](../../../src/game/actors/detached_parts.c), a group
of -1 queues all parts of that kind.
The [0x4A handler](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c)
reads 0x14C and 0x150. These are xz_scale and y_scale in
[Actor](../../../include/types.h).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B0348` | `actor_death_model_7f_burst` | Starts a sprite burst and emits models selected from a five-entry list. |
| `func_150BFFE0` | `actor_death_parts_and_sprites` | Models 0x10, 0x38 and 0x91 call actor_burst_into_parts and a sprite emitter. |
| `func_150D85AC` | `actor_death_scorch_and_smoke` | Models 0x3A and 0x3D probe below the actor, place a scorch mark on a qualifying hit and create smoke and sprites. |
| `func_150F1D10` | `actor_death_model_4a_explosion` | Uses the average of the actor's horizontal and vertical scales. Centers a blast twenty units above the actor and emits two kinds of debris. |
| `func_151CFA4C` | `actor_death_model_25_burst` | The 0x25 case checks actor state or either Windmill level. With joint matrices the handler creates seven transformed model fragments. |
| `func_150BE494` | `actor_death_model_79_burst` | The 0x79 case emits ten models, a second batch with model 57 and a liquid trail. |
| `func_151D22B0` | `actor_death_model_44_burst` | The 0x44 case stops actor audio, emits twelve models and additional debris and calls the trail emitter. |
| `func_1507DB44` | `actor_detach_all_parts` | Passes group -1 for the supplied kind. The callee sets both part masks to all ones. The death cases for 5 and 0xAD through 0xAF pass kind zero. |
| `func_150B7B40` | `actor_death_model_0d_burst` | Uses joint positions and a cylinder for the sprite, debris and trail effects. Falls back to actor and collision data without matrices. |
| `func_150BC488` | `actor_death_model_20_fast_fall` | Selected for vertical velocity strictly below -20. Emits model effects and a liquid trail. |
| `func_150BBB5C` | `actor_death_model_20_burst` | Selected at -20 and above. Also builds an upright sprite and plays sound. |
| `func_150E0870` | `actor_death_model_34_explosion` | Places an explosion, bursts the actor into parts and tests for other actors in the blast. |

## Joint positions and models

Compare the three transforms in
[model_0d_death_burst](../../../src/game/effects/actors/model_0d_death_burst.c) with the
[0x25 piece loop](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c).
The first uses three fixed measurement points on joint 2.
The second transforms a separate offset per piece with the
first joint matrix.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009FD30` | `gModel0DDeathCenterOffset` | A zero vector transformed by joint 2 gives the burst center when matrices are available. |
| `D_8009FD3C` | `gModel0DDeathHeightOffset` | Joint 2 transforms the point at local Y 83. The absolute Y difference from the center gives the height. |
| `D_8009FD48` | `gModel0DDeathRadiusOffset` | The XZ distance from the height point to this transformed point supplies the radius. |
| `D_800AAEEC` | `gModel25DeathPieceOffsets` | One three-float joint offset per 0x25 fragment, indexed by the same loop counter as the model. |
| `D_800AAF40` | `gModel25DeathPieceModels` | The seven IDs 111 through 117 are copied together. Each becomes a modelIndex in the creation loop. |

## Parallel fragment lists

The [0x79 handler](../../../src/game/effects/effects_sfx_w1_bee_cavern.c)
and [0x44 handler](../../../src/game/effects/actors/model_44_death_burst.c)
have distinct primary lists. Both secondary lists hold 57,
at different addresses. The existing spray packets in the
0x44 and 0x25 handlers do not initialize the word at offset
0x84 before it is forwarded. The names do not depend on that
word having any particular value.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009F790` | `gModel7FDeathModels` | Five choices, three entries for 6 and two for 82. |
| `D_8009F7A4` | `gModel7FDeathScales` | All five choices use a multiplier of 0.2. |
| `D_800A18C0` | `gModel4ADeathPieceModels` | The first emitter visits 189, 190 and 191. |
| `D_800A18CC` | `gModel4ADeathPieceScales` | The three model multipliers are all one. |
| `D_800A18D8` | `gModel4ADeathDebrisModels` | The second emitter chooses between 45 and 46. |
| `D_800A18E0` | `gModel4ADeathDebrisScales` | Both choices have unit scale. |
| `D_800A0010` | `gModel79DeathPieceModels` | The sequence starts with 198, 199, 200, repeats 199 and 200 and ends at 205. |
| `D_800A0038` | `gModel79DeathPieceScales` | Ten unit multipliers in the same order. |
| `D_800A0060` | `gModel79DeathDebrisModels` | Single choice 57 in the second emitter. |
| `D_800A0064` | `gModel79DeathDebrisScales` | One unit multiplier for that choice. |
| `D_800AB0B0` | `gModel44DeathPieceModels` | Twelve entries with repetitions of 64, 66 and 67, ending with 2 and 3. |
| `D_800AB0E0` | `gModel44DeathPieceScales` | Twelve unit multipliers in the same order. |
| `D_800AB110` | `gModel44DeathDebrisModels` | Separate one-entry array for 57 in model 0x44's second emitter. |
| `D_800AB114` | `gModel44DeathDebrisScales` | One unit multiplier for that entry. |
