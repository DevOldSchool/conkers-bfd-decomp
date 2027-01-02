# Windmill contacts and actor particle emitters

[Names and their evidence](README.md)

These US names await review.

[windmill_and_cutscene_effects.c](../../../src/game/effects/windmill_and_cutscene_effects.c) contains both helpers for the Windmill update and effects used by actor scripts. The two contact directions are kept numeric. Neither the object model nor the material emitted by the joint effect is inferred here.

## Contact hits

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AF200` | `windmill_hit_first_actor_on_contact` | The Windmill update supplies object IDs E2/E1 or DF/DE. Unless the first actor is stunned, bit zero of the first object's contact mask sends hit 0x3F at 0x6E00 to the base actor and returns. The second mask instead gives 0xEE00, half a turn away. |

## Actor joint emitters

[Scripted movement](../../../src/game/actors/actor_scripted_movement.c) supplies the actor and joints. [Particle creation and update](../../../src/game/effects/particles/particle_emitters_and_sprites.c) show where the arguments land and how the joint is read. [The effect command](../../../src/game/animation/actor_animation_events.c) removes emitters by actor index without checking the joint or preset.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150AFC68` | `particle_emitter_create_at_actor_joint` | Scripted movement spends task bit 0x80 on joints 3 and 2. The type 0x11 emitter indexes the actor and its joint matrices through payload bytes 0x1B and 0x23 and transforms both endpoints. Payload byte 0x19 scales the random radius added to X and Z. |
| `func_150AFDB0` | `actor_destroy_group_zero_particle_emitters` | Effect command 13 walks this one list and destroys every node whose actor index at payload byte 0x1B equals the current actor index. It saves the next link before destruction. |
| `D_800DCE94` | `gGroupZeroParticleEmitters` | The first list row starts at 0x800DCE50. The pointer 0x44 bytes into that row is slot 17, the nonalternate particle emitter class. It aliases the list head, with no additional storage. |
