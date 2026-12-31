# Character fire particles and rising beams

[Names and their evidence](README.md)

These US names await review.

[The emitter](../../../src/game/effects/fire/character_fire.c)
creates two objects per successful attachment. Type 61 stores
the actor, joint, offset and timer. Its beam carries the drawn
particle. A normal release transfers the motion to the beam.
The next list update can reuse the capacity.

[The beam constructor](../../../src/game/effects/fire/flame_lava_and_rising_beams.c)
appends 0x50 bytes. Fourteen floats of size and frame state
come before the velocity vector and the acceleration, damping
and blend parameters. Vertex slot 28 draws the ribbon.
The [other caller](../../../src/game/effects/particles/scatter_quads_and_beams.c) appends
eight more bytes for a second timed phase.

## Attachment and release

[Listed particles](../../../src/game/effects/particle_lists.c)
are inserted at the head. A timer below zero releases the beam
at the transformed point. Releasing the entire list uses the
last stored position, so the initial displacement is zero.
The particle clears its beam pointer before destruction. A
missing parent in the end callback destroys the beam instead.

Emission requires an accumulator strictly above one.
The loop spends a unit even when the cap prevents allocation.
Without matrices or with all four views hidden, the same
amount is discarded without creating particles. The code
does not inspect the linked particle allocation result after
a successful beam allocation.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518F8E0` | `character_fire_emit` | Chooses a point and transforms its offset through the joint. Builds a rising beam and links a particle to its parent. |
| `func_1518FC04` | `character_fire_follow_joint` | Listed update 0 moves the start to the joint point and blends the end toward the vertical. |
| `func_1518FC44` | `character_fire_follow_joint_upright` | Listed update 1 moves the start and puts the end 100 units directly above it. |
| `func_1518FC84` | `character_fire_release_beam` | Listed end callback 0. Sets velocity from displacement, copies fade settings, picks a lifetime and starts independent movement. |
| `func_151D2DAC` | `listed_particle_unlink` | Both free paths call this wrapper for particle_list_remove before dealing with a remaining beam. |

## Varying the beam dimensions

The float indices are shared by the two size callbacks.
Slots 0 and 2 give the width base and range. Slots 1, 3 and
6 give the height base and the two ranges. Slots 4 and 5
hold the targets and 7 and 8 the countdowns. The frame speed
uses base 9, range 10, target 11, countdown 12 and current
value 13. The beam receives the integer part.

Both size wrappers are declared void at their definitions.
[The table](../../../src/game/effects/quad_and_beam_effects.c) uses a signed
return and the US build leaves the controller's one in the
return register. The fourth constructor argument supplies
alpha. The constructor starts the frame at zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514B8E4` | `rising_beam_create` | Makes the beam with modes 0x2203. Copies width and height factors, initial velocity and movement parameters into the payload. |
| `func_1514BC08` | `rising_beam_vary_size_and_frame_speed` | Selects new targets on three separate countdowns and approaches them each call. |
| `func_1514BE00` | `rising_beam_update_initial_size` | Second update 35. Passes the payload to the size controller before release. |
| `func_1514BF7C` | `rising_beam_update_released_size` | Second update 36. The release and expiry paths switch to this second entry for the same controller. |

## Beam motion

The [movement code](../../../src/game/effects/beams/rising_beam_motion.c)
multiplies the velocity by the retention factor once per tick.
It adds acceleration times the frame step to the Y component.
The blended path uses [a normalised direction](../../../src/game/effects/beams/rising_beam_tip.c).
A degenerate direction puts the tip at the start.

The end callback sets flags 0x08000001, enabling timer and
alpha fade. The settings at record offsets 0x3C and 0x3E
land at beam offsets 0x6C and 0x6E. These are the threshold
and multiplier in the beam update.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514BE20` | `rising_beam_blend_tip` | Interpolates the end toward the point 100 units above the start, then restores a length of 100 for a nonzero vector. |
| `func_1514BF50` | `rising_beam_set_upright_tip` | Copies X and Z from the start and adds 100 to Y. |
| `func_1514BF9C` | `rising_beam_integrate_velocity` | Damps once per tick and applies vertical acceleration before integrating displacement from the old and new velocities. |
| `func_1514C258` | `rising_beam_update_motion` | Movement callback 32 integrates velocity and blends the end. |
| `func_1514C288` | `rising_beam_update_upright_motion` | Movement callback 33 integrates velocity and resets the end to vertical. |
| `func_1514C2B8` | `rising_beam_start_second_phase` | Expiry callback 2 clears itself, loads the second timer and acceleration, sets second update 36 and enables fading. |
