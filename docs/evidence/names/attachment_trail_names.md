# Attachment trail points, flares and sound

[Names and their evidence](README.md)

These US names await review.

In [the attachment switch](../../../src/game/actors/actor_attachments.c) the
trigger is 0x5D. [The trail](../../../src/game/effects/trails/attachment_trail.c)
looks for attachment 0x7A on actor model 0x48, otherwise 0x79.
The actor view and player count also affect sound creation.

## Placing the trail

With no joint matrices the two outputs lie 100 and 600 above
the actor. The sampler can still add a point but turns both
flares off. A failed transform with matrices present disables
the flares and returns before adding a point.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D3360` | `attachment_trail_create` | Called by attachment_apply_actor_effects for 0x5D along with actor_ground_spray_create. Sets up a 25-slot ring, two flares and the sound callbacks. |
| `func_150D4AE0` | `attachment_trail_get_endpoints` | Transforms two offsets with attachment_transform_points. Returns 1 on success, 0 on transform failure and 2 when there are no joint matrices. |
| `D_800A09D0` | `gAttachmentTrailStart` | First vector. The first output becomes the trail position and each flare's start. |
| `D_800A09DC` | `gAttachmentTrailEnd` | Second vector. The second output becomes each flare's end. |

## Motion and drawing

The [trail callbacks](../../../src/game/effects/trails/trail_effects.c) use
a 20-byte point whose fourth float holds the distance from
the preceding sample. The sampler leaves one slot empty.
The first flare is a glow. The second takes
[beam second update 39](../../../src/game/effects/quad_and_beam_effects.c).

The three control modes select target widths 50, 20 and 10
respectively. The secondary flare targets are 2.1, 1 and 0.2.
For a computer-controlled actor the tests are stick speed
above 6 and above 3. For the first four player slots the
manual tests are vertical stick above 20 and below -20.

Both [flare constructors](../../../src/game/effects/beams/flare_beams.c)
receive a 0x5C-byte local prefix, with copy sizes 0x60 and
0x68. The second flare then gets an eight-byte timer and size
extension at 0x170. The original copy sizes are unchanged.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D3A68` | `attachment_trail_sample` | Trail second update 13. Samples the attachment, updates the two flares, appends a point and selects the width and spark size from the controls. |
| `func_150D3FD4` | `attachment_trail_trim` | Trail third update 1. Limits arc length to between 0 and 600, interpolates the oldest retained point, then recomputes widths. |
| `func_150D4300` | `attachment_trail_draw` | Trail draw 13. Puts three vertices across the strip at each sample and uses texture source 120. |
| `func_150D4CC4` | `attachment_trail_update_spark` | Beam second update 39. Chooses another texture when the timer becomes negative and moves the flare size toward its target. |
| `func_150D4D58` | `attachment_trail_emit_sparks` | Entering mode 0 creates 10 to 20 sprites with directions based on actor yaw. The X and Z components account for reverse velocity. |
| `D_800A09C0` | `gAttachmentTrailSparkTextures` | The second flare and the emitted sprites index this list of texture sources 96 to 99 with the low two random bits. |

## Ownership and sound

Trail callback set 15 selects the event and both release paths.
The [dynamic sound loop](../../../src/main/init_EB00.c)
passes active, volume, pan, cents, mix and sound by address
after the record. The callback's three unused parameters
keep their original word declarations. Pitch approaches its
target by 256 cents per tick upward and 8 downward.
The stored level is cleared below 500. For example, key 0x5B3
in mode 1 at height 300 targets 12000. Starting from zero with
one tick per call, the first increase is 256 and the clear
repeats. Two ticks allow a first increase of 512. This is a
property of the callback in isolation. The initial level
and tick count at runtime matter.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D49C0` | `attachment_trail_event` | Event 45 changes the actor and looks up its attachment again. Events 0, 3 and 46 remove the effect on a pointer or key match. |
| `func_150D4BD4` | `attachment_trail_free_later` | Calls the common cleanup before trail_effect_free_later. |
| `func_150D4C00` | `attachment_trail_free` | Calls the common cleanup before trail_effect_free. |
| `func_150D4C2C` | `attachment_trail_stop` | Stops the dynamic sounds by callback and owner, then destroys both flares if present. |
| `func_150D5124` | `attachment_trail_update_sound` | The dynamic callback follows the actor coordinates and adjusts the sound level and pitch for keys 0x5B3, 0x5B4 and 0x5BC. |
