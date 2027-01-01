# Actor stream profiles and pulsing drops

[Names and their evidence](README.md)

These US names await review.

[Actor callbacks](../../../src/game/animation/actor_animation_events.c) request a
50-tick stream or one with timing disabled. The
[cutscene commands](../../../src/game/cutscenes/cutscene_events.c) also
supply a duration or use 50. These streams use
[timed slot 29](../../../src/game/effects/timed_effects.c).
They have a separate constructor from the
[falling trails](liquid_stream_names.md).

## Actor profiles

[The model switch](../../../src/game/effects/liquids/actor_liquid_stream.c) maps IDs
0 to 4 to row zero. Models 0x10, 0x58 and 0x79 take rows one
through three. The owner address and key lead the 0x68-byte
payload. An inactive owner or changed key sets the timer to -1.
An accumulated value strictly above one spends whole units.
Missing joint matrices spend them without making sprites.

A failed ground query or a point outside the world sets the
height to -9500. The threshold also produces a flag argument
on each iteration. The sprite constructor ignores this argument,
so the random comparison does not select the update slot.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A8030` | `gActorStreamOffsets` | The four offsets are transformed by the selected actor joint when a drop is due. |
| `D_800A8060` | `gActorStreamJoints` | Shifted left six bits for a byte offset into the matrix array. The four indices are 15, 5, 8 and 2. |
| `D_800A8064` | `gActorStreamRateBases` | Added to a random fraction of the next row's range before multiplication by the frame step. |
| `D_800A8074` | `gActorStreamRateRanges` | Scales the random term of the emission rate. |
| `D_800A8084` | `gActorStreamGravityBases` | The resulting value is written to sprite gravity. Initial velocity is zero. |
| `D_800A8094` | `gActorStreamGravityRanges` | Scales the random term added to gravity. |
| `D_800A80A4` | `gActorStreamLifeBases` | The selected lifetime gets an additional 18 ticks for the fade. |
| `D_800A80AC` | `gActorStreamLifeRanges` | Each entry is an inclusive lifetime range. Two are zero. |
| `D_800A80B4` | `gActorStreamSizeBases` | The initial half sizes are equal. The same base size scales both pulse amplitudes. |
| `D_800A80C4` | `gActorStreamSizeRanges` | Each value multiplies a random fraction for one drop. |
| `D_800A80D4` | `gActorStreamGroundThresholds` | A positive entry enables the ground query. The result of a separate random comparison is passed to an unused parameter. |
| `D_800A80E4` | `gActorStreamLiquidKinds` | Selects the drop texture callback and the kind passed to liquid_splat_create and liquid_trail_create. |

## Pulse and ground contact

The first 16 bytes hold the base half size, two phase bytes,
two step bytes and two amplitudes. The
[size helper](../../../src/game/effects/sprite_effects.c) uses the steps
as signed bytes. The constructor chooses values from 5 to 10.
The [sprite update table](../../../src/game/effects/sprite_effects.c)
selects the two individual operations or their combined form.

[Ground data](../../../include/game_collision.h) starts with
the height and nine signed halfwords. These 18 bytes after
the height reach [the splat](../../../src/game/effects/liquids/liquid_effects.c).
Contact requires the current Y to be below the saved height.
Both the splat and the new trail start two units above it.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519203C` | `actor_stream_drop_create` | Makes a sprite with callback 15, the selected liquid texture and a 40-byte payload. |
| `func_15192308` | `sprite_effect_pulse_size_base_first` | Update slot 13 reads the base size before the phases. Its layout differs from slot 38. |
| `func_15192358` | `actor_stream_drop_check_ground` | Update slot 14 returns zero after spawning a splat and a trail below the stored height. |
| `func_1519257C` | `actor_stream_drop_update` | Update slot 15 runs the size pulse before the contact check. |
