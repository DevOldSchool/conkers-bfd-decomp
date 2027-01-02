# Climbable ropes and rider motion

[Names and their evidence](README.md)

These US names await review.

[Zone setup](../../../src/game/zones/zone_effect_setup.c) creates a rope from the two ends of the volume unless a level reserves the ID. Cog Land reserves IDs below 6. The [level initializer](../../../src/game/levels/level_init_cog_land.c) builds 1, 2, 3 and 5. It assigns the endpoints and ID for 4 but replaces them before calling the creator. Poo Cabin reserves IDs below 7 and creates six, while Machine Gun Nest reserves IDs below 2 and creates one. Zone setup compares the whole unsigned argument at 0x18 against those limits. The request and rider lookup use its low byte at 0x1B.

The 0x24 byte request goes to 0x10 in the rope. It includes a byte ID, two endpoints and a height. Initialization fixes X and Z at the upper endpoint and steps from bottom to top in Y. The highest of 20 points remains fixed during the update. Each point gets four vertices per framebuffer. The 0x1E0 point allocation and 0xA00 vertex allocation agree with those counts.

The rider state at 0x31C in the actor is its extension. See [the control code](../../../src/game/players/player_movement_and_slopes.c) for the rope ID at 0x98, rope pointer at 0x9C and progress at 0xA0. Stick Y changes progress in proportion to the reciprocal of the rope length. The event writes swing speed, relative angle and timer at 0xA8, 0xAC and 0xAD. Both the rider placement and the rope update use the point index at 0xAE. The placement subtracts a number of steps corresponding to 140 units from the usable range. The grab path loops indefinitely when the ID lookup fails.

## Ropes in the level

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150156F4` | `zone_init_climb_rope` | Type 3 subtype 5 orders endpoints by Y, calculates the vertical span and passes the rope ID from the zone. |
| `func_151ACBD4` | `climb_rope_create` | Creates effect 0x4E for Poo Cabin and 0x2F elsewhere. Sets up the points, velocities and both vertex buffers. |
| `func_151AD174` | `climb_rope_update` | Both classes apply rider and release impulses. The update damps velocity, constrains each moving point to a step from the next and starts a sound if horizontal movement exceeds the threshold. |
| `func_151AD92C` | `climb_rope_draw` | Builds four vertices around each point. Loads the selected texture and connects successive rings with triangles. |
| `func_151AE640` | `climb_rope_event` | Clears the matching rider on event zero and exchanges actor pointers on event 0x2D. |
| `func_151AE590` | `climb_rope_find` | Searches both groups for the given rope ID at offset 0x10 of an effect in the two rope classes. |
| `D_800A9270` | `gClimbRopeEffectTypes` | Both entries match the classes passed to effect_create and are used as list indices by climb_rope_find. |

## Fixed endpoints

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80096320` | `gCogLandRope1` | The first upper and lower XYZ pair used for ID 1. |
| `D_80096338` | `gCogLandRope2` | The second pair supplies ID 2. |
| `D_80096350` | `gCogLandRope3` | The third pair supplies ID 3. |
| `D_80096368` | `gCogLandRope4` | The initializer assigns this pair to ID 4 and then overwrites it without creating that rope. |
| `D_80096380` | `gCogLandRope5` | The final pair is passed with ID 5. |
| `D_800963A0` | `gPooCabinRopes` | Six upper and lower point pairs. The loop in level_w1_poo_cabin_init sets each ID to the array index plus one. |
| `D_80096430` | `gMachineGunNestRope` | The endpoints copied to the request with ID 1 by level_w2_machinegunnest_init. |

## Rider effect

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151ACA60` | `rope_rider_create` | Creates class 0x30 for an eligible actor. Saves its key and array index. The start callback passes 20 as the radial offset. |
| `func_151ACB38` | `rope_rider_is_eligible` | Both the creator and zone handler call this test. It accepts exactly actor key 1. On success it writes 1 to the supplied byte as well as returning it. |
| `func_151ACB60` | `rope_rider_update` | Class 0x30 checks the extension's rope pointer before placing the actor. |
| `func_151ACB94` | `rope_rider_event` | Passes the event to effect_follow_owner_event with the actor and key at 0x1C and 0x20 of the effect. |
| `func_151AE06C` | `rope_rider_enter_zone` | The neutral zone handler calls this for subtype 5. It keeps the current rope if the IDs agree, otherwise drops it before trying the new one. |
| `func_151AE0E4` | `rope_rider_try_grab` | Checks the release timer, health and stun state and a squared XYZ distance of at most 10000. Links the actor and rope and blocks jumping for 18 ticks. |
| `func_151AE264` | `rope_rider_release` | Clears both links, starts a 20 tick wait and saves the movement angle, current point and 0.89 times the horizontal speed for the next rope updates. |
| `func_151AE2BC` | `rope_rider_progress_at_y` | Finds the interval by point height. Clamps at both ends and interpolates within the interior using two different divisors. |
| `func_151AE3A8` | `rope_rider_place` | Interpolates between adjacent rope points using the rider's progress, adds the facing-dependent radial offset and writes the actor's position. |
| `func_15073B38` | `actor_event_set_rope_swing` | Splits the event word into speed in the low half, angle in the next byte and timer in the high byte. The rope update combines the angle with the rider's move angle. |
