# Stuffing sprites and ground contact

[Names and their evidence](README.md)

These US names await review.

[Actor bursts](../../../src/game/effects/blood.c) compare the
profile address to the aliases at 0x800A3FF8 and 0x800A40C8.
Their offsets from 0x800A3FD8 give indices 2 and 15 at a stride
of 0x10. These are the Tediz lists in the
[profile switch](../../../src/game/effects/blood.c). The head burst for
those profiles reaches the same sprite constructor directly.

## Stuffing

[The producer](../../../src/game/weapons/attached_gun_and_stuffing.c) passes the address
of the first halfword. [The consumer](../../../src/game/effects/particle_spread_and_emission.c)
reads ten plus a draw modulo five for the count. The two records
differ in the signedness of the alpha range byte. The stored value
is 65 and the read is unsigned. The velocity uses a random byte
for yaw, ignoring the halfwords at 8 and 12. Their roles are open.

The sprite allocates 16 bytes of payload. Update slot 10 damps
the horizontal velocity. A random fraction below the threshold
selects slot 29, which also checks for landing. Both use the
first word as the damping factor.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151C61A0` | `stuffing_create_burst` | Profiles 2 and 15 pass the hit and burst position here for the stuffing path. Sets the base count to ten and range to four. |
| `func_15154684` | `stuffing_emit_sprites` | Each iteration samples a spherical velocity and calls stuffing_sprite_create with the supplied damping and ground. |

## Landing

[Sprite update](../../../src/game/effects/sprite_effects.c) saves the
previous position before moving the sprite. The ground check
uses its Y value with the current X and Z. The lower end of the
query is the new Y minus 0.060000002 times the half height.
A hit passes the ground height and the same horizontal coordinates
to landing slot zero.

Slot 27 reads the landing parameters directly after the sprite.
Slots 28 and 29 read them eight bytes into the payload. Slot 28
uses all three axes. Slot 29 damps X and Z only. The existing
void definitions in the update table are unchanged.

The bounce scales all three components by the supplied factor
and negates Y. An absolute vertical speed below 1.9970001 after
the bounce stops motion and clears the landing bit.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151319C4` | `sprite_effect_check_ground` | Tests downward motion before a ground query and passes the contact point to the selected landing callback. |
| `sprite_effect_damp_vertical_and_test_landing` | `sprite_effect_damp_and_test_landing` | Update slot 28 calls vector_damp on all three velocity components and tests for a landing. The earlier name described just the vertical component. |
