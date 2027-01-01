# Joint particle profiles and animation groups

[Names and their evidence](README.md)

These US names await review.

Follow joint_emitter_create_preset through
[the class 0x21 update](../../../src/game/effects/actors/joint_emitter_presets.c).
Its 12-byte creation record starts at the actor pointer in
[JointEmitterEffect](../../../include/game_effects.h). The
byte after the actor pointer is the actor key. The last three
named fields control the timer, expiry callback and profile.
The profile number differs from the preset supplied by the
caller.

## Selection and setup

The state has 100 slots. The selected configuration limits
both the number considered and the number allowed to be active.
The accumulator gains the rate when a slot is free. The update
enters the creation loop above one and can continue at exactly
one. A released particle gets the definition's four callback
bytes via [beam_effect_set_callbacks](../../../src/game/effects/quad_and_beam_effects.c),
a new timer and flag 1. Those four bytes select update, second
update, expiry and vertex routines.

[Setup callback 0](../../../src/game/effects/actors/joint_emitter_release_and_smoke.c)
initialises the flip byte. Callback 1 can set bit zero without
initialising the byte. Its caller passes a local with no initial
value. The named parameter describes its use by the texture
coordinate routine. It does not imply a defined initial value.
The two expiry callbacks start presets 3 and 4 respectively,
set 128 ticks on the old effect and clear its callback to -1.

The [two strings](../../../src/game/data/game_data_800A7460.c)
name Conker's body and tail fire to smoke transitions. Both
calls pass the current effect group and the corresponding
string. The last two arguments are unused in the callee.
The event sender copies a single kind, 33, before calling
effect_send_event.

In [the motion callbacks](../../../src/game/effects/actors/joint_particle_segments.c)
the three floats at payload offset 0x3C act as vertical
acceleration, horizontal drag and fractional shrink. The
following fields give the fade threshold and alpha multiplier,
the blend from the first endpoint toward the second and the
swing multiplier for vertex callback 5.

[Second update 9](../../../src/game/effects/fire/character_fire.c)
samples the first height interval three times out of four
and the interval above the pivot otherwise. Second update 12
uses the first interval only. The width and height endpoints
are stored in reverse order for definition 13 relative to
the other definitions. Height acts as a fraction of the
segment for vertex callback 6.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008D5E0` | `gJointEmitterProfiles` | Sixteen profile pointers. The byte at effect offset 0x22 selects one of them. |
| `D_8008D620` | `gJointParticleSetupCallbacks` | Two routines fill the texture, flips, four color bytes and modes before beam creation. |
| `D_8008D628` | `gJointEmitterExpiryCallbacks` | Timer expiry calls the body or tail fire transition for indices zero and one. A negative one skips the call. |
| `func_1518E524` | `joint_particle_setup_flame` | Setup 0 chooses flame texture 19 or 20, selects flips 2 or 3 and sets modes 0x301 and color alpha 255. |
| `func_1518E5D8` | `joint_particle_setup_smoke` | Setup 1 uses texture 22 with palette 3 or 4, modes 0x401 and color alpha 200. |
| `D_8008E940` | `gJointParticleDefinitions` | Seventeen records supplying the attached and released beam callbacks, size ranges and timing. |
| `D_8008ED80` | `gJointEmitterConfigs` | Twenty-four configurations. Each selects a particle definition, slot count, position source and release timing. |
| `D_800A7460` | `gBodyFireToSmokeName` | The body transition passes this label with preset 3. |
| `D_800A749C` | `gTailFireToSmokeName` | The tail transition passes this label with preset 4. |
| `D_800A74D4` | `gJointEmitterEventKind` | The event sender uses a one-element list containing kind 33. |

## Points and animation groups

Each point is a local offset and a joint index. The slot
number chooses the point for the matrix transform. The last
array in [the data block](../../../src/game/data/game_data_8008D690.c)
has 53 points. Configuration 22 uses a count of 72 from its
start. With joint matrices and that path active, slots 53
through 71 address bytes of the following particle definitions.
Configuration 23 starts at point 1 and uses 51 slots.

The group lists contain animation IDs. The comparison uses
the owner's animationId halfword. The representationIndex byte
selects the row independently.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008D690` | `gJointEmitterPoints1And8` | Profiles 1 and 8. The slot count 51 excludes the last of the 52 points. |
| `D_8008D9D0` | `gJointEmitterPoints7And9` | Profiles 7 and 9 share these 29 offsets and bone indices. |
| `D_8008DBA0` | `gJointEmitterShared72Points` | Profiles 0, 2 and 3 use configurations that point at this list. |
| `D_8008E020` | `gJointEmitterPoints10` | Profile 10 selects configuration 18, with 57 points. |
| `D_8008E3B0` | `gJointEmitterPoints11` | Profile 11 selects configuration 19, with 14 points. |
| `D_8008E490` | `gJointEmitterPoints12` | Profile 12 selects configuration 20, with 11 points. |
| `D_8008E540` | `gJointEmitterPoints13` | Profile 13 selects configuration 21, with 11 points. |
| `D_8008E5F0` | `gJointEmitterPoints14And15` | Profile 14 starts at point zero and profile 15 at point one. The array's declared length is 53. |
| `D_8008F728` | `gJointEmitterSharedAnimations0` | Seven animation IDs for the first column of profiles 1, 7, 8 and 9. |
| `D_8008F730` | `gJointEmitterSharedAnimations1` | Animation 2 selects their second column. |
| `D_8008F734` | `gJointEmitterSharedAnimations2` | Six animation IDs for their third column. |
| `D_8008F73C` | `gJointEmitterAnimations2` | Ten IDs for profile 2. |
| `D_8008F748` | `gJointEmitterAnimations3` | Animations 2 and 6 for profile 3. |
| `D_8008F74C` | `gJointEmitterAnimations6` | Animation 2 for profile 6. |
| `D_8008F750` | `gJointEmitterSharedGroups` | Three animation groups for profiles 1, 7, 8 and 9. |
| `D_8008F768` | `gJointEmitterGroups2` | One group for profile 2. |
| `D_8008F770` | `gJointEmitterGroups3` | One group for profile 3. |
| `D_8008F778` | `gJointEmitterGroups6` | One group for profile 6. |

## Profiles and rows

Each row has one column per animation group followed by the
default and fallback. When a joint array is available and at
least one view is visible, the first matching group wins and a
miss uses the default. The fallback uses the actor position.
A hidden current view takes a separate early path before row
selection. Six rows are stored per profile. The update does
not check that the representation index is within this range.

The preset numbers below come from the constructor switch.
The [control function](../../../src/game/effects/actor_start_effects.c)
can also change a live profile.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008F780` | `gJointEmitterProfile0` | No listed preset. 0 animation groups. |
| `D_8008F2C0` | `gJointEmitterRows0` | Six copies of the configuration sequence 0, 0. |
| `D_8008F78C` | `gJointEmitterProfile1` | Presets 1, 11. 3 animation groups. |
| `D_8008F2F0` | `gJointEmitterRows1` | Six copies of the configuration sequence 2, 3, 1, 2, 2. |
| `D_8008F7A4` | `gJointEmitterProfile2` | Preset 5. 1 animation group. |
| `D_8008F3E0` | `gJointEmitterRows2` | Six copies of the configuration sequence 4, 5, 8. |
| `D_8008F7B0` | `gJointEmitterProfile3` | Preset 6. 1 animation group. |
| `D_8008F428` | `gJointEmitterRows3` | Six copies of the configuration sequence 7, 6, 6. |
| `D_8008F7D4` | `gJointEmitterProfile4` | Preset 7. 0 animation groups. |
| `D_8008F4E8` | `gJointEmitterRows4` | Six copies of the configuration sequence 9, 9. |
| `D_8008F7BC` | `gJointEmitterProfile5` | Preset 8. 0 animation groups. |
| `D_8008F470` | `gJointEmitterRows5` | Six copies of the configuration sequence 10, 10. |
| `D_8008F7C8` | `gJointEmitterProfile6` | Preset 9. 1 animation group. |
| `D_8008F4A0` | `gJointEmitterRows6` | Six copies of the configuration sequence 11, 12, 12. |
| `D_8008F798` | `gJointEmitterProfile7` | Presets 2, 10, 12. 3 animation groups. |
| `D_8008F368` | `gJointEmitterRows7` | Six copies of the configuration sequence 14, 15, 13, 14, 14. |
| `D_8008F7E0` | `gJointEmitterProfile8` | Preset 3. 3 animation groups. |
| `D_8008F518` | `gJointEmitterRows8` | Six copies of the configuration sequence 16, 16, 16, 16, 16. |
| `D_8008F7EC` | `gJointEmitterProfile9` | Preset 4. 3 animation groups. |
| `D_8008F590` | `gJointEmitterRows9` | Six copies of the configuration sequence 17, 17, 17, 17, 17. |
| `D_8008F7F8` | `gJointEmitterProfile10` | Preset 13. 0 animation groups. |
| `D_8008F608` | `gJointEmitterRows10` | Six copies of the configuration sequence 18, 18. |
| `D_8008F804` | `gJointEmitterProfile11` | Preset 14. 0 animation groups. |
| `D_8008F638` | `gJointEmitterRows11` | Six copies of the configuration sequence 19, 19. |
| `D_8008F810` | `gJointEmitterProfile12` | Preset 15. 0 animation groups. |
| `D_8008F668` | `gJointEmitterRows12` | Six copies of the configuration sequence 20, 20. |
| `D_8008F81C` | `gJointEmitterProfile13` | Preset 16. 0 animation groups. |
| `D_8008F698` | `gJointEmitterRows13` | Six copies of the configuration sequence 21, 21. |
| `D_8008F828` | `gJointEmitterProfile14` | Preset 17. 0 animation groups. |
| `D_8008F6C8` | `gJointEmitterRows14` | Six copies of the configuration sequence 22, 22. |
| `D_8008F834` | `gJointEmitterProfile15` | Preset 18. 0 animation groups. |
| `D_8008F6F8` | `gJointEmitterRows15` | Six copies of the configuration sequence 23, 23. |
