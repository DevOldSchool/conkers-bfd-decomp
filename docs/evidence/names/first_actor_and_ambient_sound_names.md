# Actor fields and shared ambient sounds

[Names and their evidence](README.md)

These US names await review.

The [Actor fields](../../../include/types.h) start at gActors (0x800CC2D0). The text box writes use the full actor stride even though the alias is declared as a byte array. They identify a byte previously labeled as padding. The early cutscene exit in text_box_update skips the normal fade. These writes alone do not identify a reader.

[Training](../../../src/game/levels/level_update_training.c) chooses a zone and positions the sound there. [Warboss](../../../src/game/levels/level_update_warboss.c) tests x to the fourth power plus z to the fourth power, then asks for listener pan at the actor's height. Both use the same delay byte and the same three IDs.

[The two listener helpers](../../../src/main/init_EB00.c) choose the closest camera by squared distance and pass its source deltas and view yaw to [sound_get_attenuation](../../../src/main/init_A420.c). The second set of deltas uses the distance origin, which can be the focus in single view. The listener helper scales the incoming volume by the returned attenuation and shifts right 15.

## Actor reset

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC26E` | `gActorResetViewMode` | [actors_reset](../../../src/game/actors/actor_reset.c) saves gPlayerState.viewMode in this byte for modes 2, 3 and 4 and writes zero for every other value. Its later use is unknown. |

## Actor array

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC40C` | `gFirstActorCarriedActor` | Byte 0x13C. [The Haunted House update](../../../src/game/levels/haunted_house_and_target_rings.c) subtracts 100 from this nonzero byte to select the actor to remove, exactly the carriedActor encoding. |
| `D_800CC454` | `gFirstActorGroundMaterial` | Word 0x184. The [horror intro](../../../src/game/levels/horror_intro_drift_requests.c) tests the low five bits for 3 or 4 before counting down the sound timer. |
| `D_800CC49A` | `gFirstActorHealth` | Byte 0x1CA. [The health display](../../../src/game/ui/hud_gauges_timer_and_radar.c) moves the target count toward this byte. The Haunted House death path zeroes it before player_die. |
| `D_800CC4B3` | `gFirstActorTextBoxActive` | Byte 0x1E3. [text_box_create](../../../src/game/ui/text_box_creation.c) writes one at this address plus the descriptor's actor index times 0x32C. [text_box_update](../../../src/game/ui/text_boxes.c) clears the same byte at the end of the normal fade, just before destroying the box. |

## Ambient sound

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D98F0` | `gLevelAmbientSoundTicks` | Both updates count this byte down by gFrameTicks, return on the tick that expires it and reload it with 128 to 255 on playing one of sounds 0x6C through 0x6E. |
