# Damage stage pairs and object visibility

[Names and their evidence](README.md)

These US names await review.

[The zone initializer](../../../src/game/levels/level_init_war.c) gets a
selector from the zone word at 0x1C. It uses one column of the
[eight rows of object IDs](../../../src/game/data/game_data_800A1C00.c).
It records the zone pointer at payload offset 0, selector at 4,
stage at 8 and object pointers at 0x0C. Selector values from 4
upwards reverse the sign of the emission angles.

[Timed event slot 56](../../../src/game/zones/impact_sparks_and_damage_stages.c) checks two
different fields. For event 0x3F, [zone action 9](../../../src/game/rendering/lights_and_zone_actions.c)
sends the zone pointer. On equality the stage timer runs down according
to the number of actors with model 0x98, animation 0x1EB and byte
0x222 clear. For 0x42 the receiver matches the selector instead.

## Forcing the final stage

[Native effect 4, case 39](../../../src/game/events/event_effect.c) passes a
byte to [the pair sender](../../../src/game/zones/damage_release_and_cutscene_gun.c). The four
rows fill the gap between the ID grid and the next vector. The sender
itself has no bounds test.

[Object lookup](../../../src/game/placed_objects/placed_object_update_and_draw.c) returns a pointer to a
[PlacedObject](../../../include/types.h). Offset 0x6E is `disabled`.
The visibility pass skips objects with that byte set. The final stage
sets it on objects 0 through 6 and clears it on object 7. The incremental
path sets the old object's byte, advances the index and clears the new one.

After the eight pointers, offsets 0x2C, 0x30, 0x34 and 0x38 hold pending
counts for mist, smoke bursts, debris bursts and spark bursts respectively.
One smoke burst attempts 7 to 19 sprites at the same point. One debris
burst attempts 5 to 11 models. The independent sound timer follows at
0x3C.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A1C40` | `gDamageStageSelectorPairs` | Four pairs of bytes. Each pairs a selector from 0 to 3 with the column four places later. |
| `func_150F9720` | `damage_stages_finish_pair` | Sends event 0x42 twice, once per selector. Matching timers switch directly to stage 7. |
