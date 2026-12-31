# Bite blood attachment and release

[Names and their evidence](README.md)

These US names await review.

[The timed effect](../../../src/game/effects/actors/bite_blood_and_splatter.c) gets its
position from the owner. The second actor, when present, supplies
a fragment effect profile. The start code skips profile 0x63
and variant 2. Variant 1 selects liquid kind 1.

[Timed slot 19 and event 15](../../../src/game/effects/timed_effects.c)
keep eleven nodes in 0x98 bytes behind the header. The effect
tracks the actor key and clears the attached beams if the joint
matrices disappear or all four views hide the owner.

## Joint locations

The default layout uses joints 5 and 6. Initial placement always
uses this table. The choice between the two layouts occurs in
the loop over existing nodes.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AA120` | `sBiteBloodBurstOffset` | bite_blood_burst_create transforms this offset by joint 6 before emitting the burst. |
| `D_800AA12C` | `sBiteBloodMounts` | Eleven joint and offset pairs. Used for all newly created beams and for tracking unless the owner has model ID 0x36. |
| `D_800AA1DC` | `sBiteBloodModel36Mounts` | The alternative eleven locations on joints 4 and 5, selected for an existing node when the owner model is 0x36. |

## Beam motion

See [the beam callback tables](../../../src/game/effects/quad_and_beam_effects.c).
The node timer starts between 20 and 50. When it goes negative
the beam inherits the horizontal motion of its attachment.
The falling and fade callbacks replace the attached update.
The vertex callback stays in place.

The ground test flag and liquid kind are the last two used
bytes of the 0x28-byte motion payload. The shape is based on
width 5 and height 25 with amplitudes 2 and 8.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B1828` | `bite_blood_update_attached` | Update 17. Advances two phases and moves the dimensions halfway toward the modulated base width and height. |
| `func_151B118C` | `bite_blood_update_falling` | Update 16. Integrates gravity, damps horizontal velocity and optionally tests the lower edge for a splat or splash sprite. |
| `func_151B1478` | `bite_blood_fade` | Second update 27. At less than 32 ticks this reduces alpha to at most eight times the timer. |
| `func_151B14AC` | `bite_blood_build_vertices` | Vertex callback 16. Tilts the quad using a signed quarter of the square root of the projected speed, clamped to a quarter turn. |
