# Actor sound events and cooldowns

[Names and their evidence](README.md)

These US names await review.

[Sound mode 4](../../../src/game/events/event_sound.c) passes a sample, a
12-bit spawn index, variant count, cooldown slot and paired flag.
[The starter](../../../src/game/audio/actor_event_sounds.c) checks the selected
slot before resolving the spawn. It rejects an absent actor or a busy
primary channel. Sample 0x58D bypasses the cooldown check alone.

The packed delay occupies the dynamic record's owner word and the
actor pointer occupies its key word. Compare the argument order in
[`sound_start_dynamic` and `sound_update_dynamic_sounds`](../../../src/main/init_EB00.c).
The latter passes the record, activity, volume, pan, cents, mix
and sample by address. The callbacks update the record's XYZ from the
actor. While a delay remains, a nonzero sample is saved in the high
half of the delay word, the record sample is cleared and sound 0x5B0
plays. A missing handle after the delay triggers sound 0x5B1.

## Cooldown and playback

The [actor](../../../include/types.h) has two 16-bit handles at
0x8C and 0x8E. `sound_play_at_actor` and
`sound_play_at_actor_channel2` store their results in those respective
fields of the sound owner's view. The camera callback stops the old
first handle before replacing it. [The surface sound event](../../../src/game/animation/actor_animation_events.c)
checks the second one's sound ID before using channel 2. Projectile
creation also copies an attachment sound there when transferring its
dynamic owner. The attachment word itself has other uses.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9AB0` | `gEventActorSoundCooldowns` | Four unsigned halfwords. The reset clears eight bytes, the frame update visits four slots and the starter stores 600 ticks in the selected slot. |
| `func_15103800` | `event_sound_reset_actor_cooldowns` | Clears all four slots with bzero. Called during Beach and Main War level setup. |
| `func_15103828` | `event_sound_tick_actor_cooldowns` | Subtracts gFrameTicks from each nonzero slot, saturating at zero. |
| `func_15103C14` | `event_sound_play_actor_variant` | Starts a dynamic sound at the actor and sets the cooldown. Variants advance by one, or by two with an extra step for a paired sound on an actor without a camera. |
| `func_15103910` | `event_sound_update_actor_with_camera` | Selected when the actor has a camera. Counts down the low halfword and replaces the primary actor handle when a different nonzero handle is ready. |
| `func_15103AA0` | `event_sound_update_actor_without_camera` | Counts down the low 15 bits. The paired flag in bit 15 controls the parameter change on the dynamic handle. |

## Level entry points

The [initialization table](../../../src/game/effects/level_effect_setup.c) and
[update table](../../../src/game/levels/level_scenery_callbacks.c) retain these rows,
although none of the 67 [US scene headers](level_functions.md) selects
them. The names describe the operations in
[the initializer](../../../src/game/levels/level_init_beach_and_volcano_race.c) and
[the update](../../../src/game/effects/beams/sound_cooldowns_and_strike_beam.c) without assigning a level.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15011C70` | `level_reset_event_zones_and_sound_cooldowns` | Initializer 28 clears the three event 27 zone pointers, then resets the four sound timers. |
| `func_150FCFB0` | `level_update_actor_sound_cooldowns` | Update 16 calls the same tick routine as Beach and Main War. |
