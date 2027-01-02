# Impact spray, bite drips and drops on a grabbed actor

[Names and their evidence](README.md)

These US names await review.

[Impact callbacks](../../../src/game/effects/actors/actor_impact_effects.c)
can affect both actors. The paired mist sprays belong to the
first actor. The second may receive a joint drip and trails.
The [blood update](../../../src/game/effects/blood.c) computes
displacement from the current point back to the previous point.
The drop helpers negate it before scaling, with no division by
the frame duration.

The [liquid constructors](../../../src/game/effects/liquids/liquid_effects.c) treat
a drop's kind as a texture selector. The other selector chooses
update 0x21 or 0x22. The drop timer includes 18 extra ticks when
given the positive lifetime inputs here.

## Impact and spray

The [paired spray](../../../src/game/effects/liquids/mist_sprays.c) and
[impact drip](../../../src/game/effects/liquids/actor_impact_drip.c) both store
300 when passed duration zero and leave timing disabled.
The [drip emitter](../../../src/game/effects/liquids/impact_drip_trail.c) skips
draws below 0.15, emits a trail below 0.25 after that and
otherwise emits a drop. Its yaw and pitch terms use
[the cosine table](../../../src/game/effects/ground_effects_and_render_helpers.c).
Subtracting a quarter turn gives the sine.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C7020` | `actor_create_paired_mist_sprays` | Creates type 0x29 sprays on joints 13 and 12 with opposite X offsets. Both select the axis mist emitter. |
| `func_15194408` | `actor_impact_create_drip_and_trails` | For actor IDs 0 through 4 starts a joint drip for 90 ticks, queries the ground and emits liquid trails 50 units above the actor. |
| `func_151AE7B0` | `actor_create_impact_drip` | Sends event 0x11 to drip effects. Creates a joint 1 emitter with radius 15.4, a supplied rate and optional duration. |
| `func_151AE890` | `blood_drip_emit_impact_liquid` | Drip slot 6. The first random draw selects no output, a trail or a drop. |
| `func_151AE984` | `impact_drip_create_drop` | Uses the reversed displacement times 0.103 and chooses a lifetime input of 60 through 90. |
| `func_151AEAB4` | `impact_drip_create_trail` | Chooses a random yaw, pitch and speed and emits a liquid trail with capacity 3 through 7. |

## Profile variant and bite

The [profile](../../../src/game/effects/liquids/profile_drips.c) and
[bite](../../../src/game/effects/liquids/bite_drips.c) constructors send
event 0x16, which compares the event argument itself to the
stored actor. In contrast, event 0x11 checks callback set 5 and
matches either the actor pointer in the message or the key byte.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B4CD0` | `actor_create_profile_drip` | Skips absent profiles and variant 2, then stores a drop kind byte after the joint 2 effect. Uses emitter 8 for 40 to 60 ticks. |
| `func_151B4E4C` | `blood_drip_emit_profile_drop` | Drip slot 8 forwards the kind after the effect, the event key and all six position and displacement components. |
| `func_151B4EA4` | `profile_drip_create_drop` | Reverses the displacement and scales by 0.205. The stored kind selects a liquid drop texture callback. |
| `func_151AF270` | `actor_create_bite_drip` | The bite handler starts a 320-tick joint 1 drip after event 0x16. Uses emitter 10. |
| `func_151AF338` | `blood_drip_emit_bite_drop` | Drip slot 10 uses the bite drip event key at offset 12. |
| `func_151AF388` | `bite_drip_create_drop` | Passes kind 0, the reversed displacement times 0.13 and one of two update modes to liquid_drop_create. |

## Grab

[The grab callback](../../../src/game/animation/actor_animation_events.c)
checks the actor at gDebugActorIndex and the target through
[the ID pair test](../../../src/game/effects/liquids/grab_drip_request.c).
[The joint 2 constructor](../../../src/game/effects/liquids/grab_drips.c)
uses the same offset as the profile emitter, but the drop kind
is fixed at zero and the 300-tick field does not count down.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B5BA0` | `actor_maybe_create_grab_drip` | actor_event_grab_target passes the source and grabbed actors. The check requires IDs 0x53 and 0x16 in that order. |
| `func_151B4FE0` | `actor_create_grab_drip` | Uses joint 2 with offset (0, -27, 16), flags 2 and emitter 9. The timed flag is clear. |
| `func_151B50A4` | `blood_drip_emit_grab_drop` | Drip slot 9 forwards the position, displacement and the event key. |
| `func_151B50F4` | `grab_drip_create_drop` | Same drop settings as the bite path. Its separate entry point belongs to the grab emitter. |
