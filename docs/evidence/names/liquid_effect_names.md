# Liquid effects and actor transitions

[Names and their evidence](README.md) · [Effects](effect_names.md) · [Flames, camera and blood](flame_camera_blood_names.md)

These US names await review. Three numbers enter a splash through
different paths. The actor profile picks a row of transition callbacks.
A callback supplies the splash kind, which selects the bursts. The
level supplies a liquid kind, which selects their appearance.

## How to identify a liquid callback

The two earlier reviews above left the individual pickers unnamed.
The zero-based slots of the three [liquid tables](../../../src/game/effects/liquids/liquid_effects.c)
give each function a role independent of its return value. The drop and
splat constructors write the result to a texture field. The mist
constructor passes its packet to a function that writes two RGB triples.
The numbers in the names are table indices. They make no claim about
the substances depicted.

- Kinds 7 and 8 share a drop function and a splat function. Their mist
  colors differ. Kinds 1 and 11 share a mist function but have separate
  functions returning drop texture 117.
- Splat kind 3 precedes kinds 1 and 2 in address order. Read the table
  in slot order. Each word list stores one texture ID per word and the
  picker reads byte 3, the low byte on the target. The four drop textures
  of kind 12 instead occupy four consecutive bytes.
- The [level default](../../../src/game/levels/level_default_liquid.c) reaches
  `gLevelLiquidKind` through [level setup](../../../src/game/effects/level_effect_setup.c).
  In Bull Paddock, `liquid_get_level_kind` returns 10 when the
  zone test for actor 0 and index `0x1C` returns zero.

## How to follow an actor transition

The [constructor](../../../src/game/effects/actor_state_effect_create.c) starts the state
at (2, 2, 2, 3, 0). The [classifiers](../../../src/game/effects/liquids/actor_water_state_and_bubbles.c)
and [update](../../../src/game/effects/actor_state_effect_update.c) give the five fields
below. Each field contributes one bit at its base plus its value.

| Base | Field | Values after an update |
| --- | --- | --- |
| 0 | Out of water | 0 in, 1 out. The test also reads ground material and an actor flag. |
| 3 | Depth | 0 shallow, 1 deep, 2 out. A depth of exactly 35 goes to shallow. |
| 6 | Near surface | 1 for shallow water or above the deep-water threshold, 0 outside or submerged. |
| 9 | Motion | 0 still, 1 newly moving, 2 still moving. |
| 13 | Contact | 3 for either profile 0 animation override, otherwise 2 in water, 1 off ground, 4 on ground. |

Profiles 2 and 3 force the first two fields to 0 and 1. They also
require cutscene state 1 for the near-surface test to succeed. At
exactly 75 below the surface the test fails. The contact field reads
the actor's separate `in_water` flag. Its value need not follow the
water-height test.

With effect flag 1 set, the update tests all 28 rules in order. Both
the previous and current bit sets must be subsets of the corresponding
rule masks. Several rules can fire on one update. For example, leaving
deep water in profile 0 selects callbacks 7, 16 and 21. When the
previous near-surface bit was set it also selects 10, between 7 and 16.
The names of the two identical exit routines and the two pairs of wake
routines follow their different masks. The empty function at slot 8
keeps its address name.

## Level and shared liquid data

The global arrays below are distinct from the shorter private lists
referenced by the individual pickers. The [body drip](../../../src/game/effects/liquids/body_drips.c)
and [bite blood](../../../src/game/effects/actors/bite_blood_and_splatter.c) updates share one
beam texture table. Its recorded size remains 13 bytes.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15012720` | `level_default_liquid_kind` | Supplies the value copied to `gLevelLiquidKind` by level setup. The three W1 cases return 2, Tanktunnel returns 6, all others return 5. |
| `D_800AB310` | `gLiquidDripBeamTextures` | Both body drips and bite blood read this 13-byte table into the texture of a beam packet with modes `0x1001`. |
| `D_800AB330` | `gLiquidModeFlags` | Per-kind switches for bit `0x800000` on drops and hits, `0x20000` on splats and `0x80` on trails. |
| `D_800AB404` | `gLiquidColorFlags` | Kinds 6, 7 and 8 select color flag `0x20` for trails and the splash trail arc callback. |
| `D_800AB3E8` | `gLiquidSplatDownVector` | The splat code takes the dot product of this (0, −1, 0) vector and a normalized triangle normal, with a threshold of −0.5. |

## Drop textures

Each entry lists the texture IDs in selection order. The parity cases
give the even result first. The other variable choices use the list
order shown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D8E6C` | `liquid_pick_drop_texture_kind_0` | Slot 0. Indexes 3 bytes with the draw modulo 3. |
| `D_800AB340` | `gLiquidDropTexturesKind0` | The list for `liquid_pick_drop_texture_kind_0` stores 88, 64, 62. |
| `func_151D8EB0` | `liquid_pick_drop_texture_kind_1` | Slot 1. Returns 117 without a random draw. |
| `func_151D8EBC` | `liquid_pick_drop_texture_kind_2` | Slot 2. Returns 29 without a random draw. |
| `func_151D8EC8` | `liquid_pick_drop_texture_kind_3` | Slot 3. Returns 147 on an even draw and 17 on an odd draw. |
| `func_151D8EFC` | `liquid_pick_drop_texture_kind_4` | Slot 4. Returns 91 on an even draw and 90 on an odd draw. |
| `func_151D8F30` | `liquid_pick_drop_texture_kind_5` | Slot 5. Indexes 5 bytes with the draw modulo 5. |
| `D_800AB344` | `gLiquidDropTexturesKind5` | The list for `liquid_pick_drop_texture_kind_5` stores 46, 48, 45, 51, 52. |
| `func_151D8F7C` | `liquid_pick_drop_texture_kind_6` | Slot 6. Returns 103 on an even draw and 102 on an odd draw. |
| `func_151D8FB0` | `liquid_pick_drop_texture_kinds_7_8` | Slots 7 and 8. Returns 149 without a random draw. |
| `func_151D8FBC` | `liquid_pick_drop_texture_kind_9` | Slot 9. Returns 159 without a random draw. |
| `func_151D8FC8` | `liquid_pick_drop_texture_kind_10` | Slot 10. Returns 179 without a random draw. |
| `func_151D8FD4` | `liquid_pick_drop_texture_kind_11` | Slot 11. Returns 117 without a random draw. |
| `func_151D8FE0` | `liquid_pick_drop_texture_kind_12` | Slot 12. Indexes 4 bytes with the low two bits. |
| `D_800AB34C` | `gLiquidDropTexturesKind12` | The list for `liquid_pick_drop_texture_kind_12` stores 96, 97, 98, 99. |

## Splat textures

The table stores 13 callbacks and references 12 distinct word lists.
Kind 10 uses a single word without consuming a random draw.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151D97A8` | `liquid_pick_splat_texture_kind_0` | Slot 0. Indexes 7 words with the draw modulo 7. |
| `D_800AB350` | `gLiquidSplatTexturesKind0` | The list for `liquid_pick_splat_texture_kind_0` stores 0, 1, 2, 58, 59, 60, 61. |
| `func_151D9878` | `liquid_pick_splat_texture_kind_1` | Slot 1. Indexes 3 words with the draw modulo 3. |
| `D_800AB378` | `gLiquidSplatTexturesKind1` | The list for `liquid_pick_splat_texture_kind_1` stores 143, 144, 145. |
| `func_151D98D0` | `liquid_pick_splat_texture_kind_2` | Slot 2. Indexes 2 words with the draw modulo 2. |
| `D_800AB384` | `gLiquidSplatTexturesKind2` | The list for `liquid_pick_splat_texture_kind_2` stores 29, 30. |
| `func_151D9820` | `liquid_pick_splat_texture_kind_3` | Slot 3. Indexes 3 words with the draw modulo 3. |
| `D_800AB36C` | `gLiquidSplatTexturesKind3` | The list for `liquid_pick_splat_texture_kind_3` stores 15, 16, 17. |
| `func_151D9918` | `liquid_pick_splat_texture_kind_4` | Slot 4. Indexes 2 words with the draw modulo 2. |
| `D_800AB38C` | `gLiquidSplatTexturesKind4` | The list for `liquid_pick_splat_texture_kind_4` stores 8, 9. |
| `func_151D9960` | `liquid_pick_splat_texture_kind_5` | Slot 5. Indexes 5 words with the draw modulo 5. |
| `D_800AB394` | `gLiquidSplatTexturesKind5` | The list for `liquid_pick_splat_texture_kind_5` stores 49, 50, 51, 13, 14. |
| `func_151D99C8` | `liquid_pick_splat_texture_kind_6` | Slot 6. Indexes 3 words with the draw modulo 3. |
| `D_800AB3A8` | `gLiquidSplatTexturesKind6` | The list for `liquid_pick_splat_texture_kind_6` stores 150, 151, 152. |
| `func_151D9A20` | `liquid_pick_splat_texture_kinds_7_8` | Slots 7 and 8. Indexes 2 words with the draw modulo 2. |
| `D_800AB3B4` | `gLiquidSplatTexturesKinds7And8` | The list for `liquid_pick_splat_texture_kinds_7_8` stores 27, 28. |
| `func_151D9A68` | `liquid_pick_splat_texture_kind_9` | Slot 9. Indexes 3 words with the draw modulo 3. |
| `D_800AB3BC` | `gLiquidSplatTexturesKind9` | The list for `liquid_pick_splat_texture_kind_9` stores 160, 161, 162. |
| `func_151D9AC0` | `liquid_pick_splat_texture_kind_10` | Slot 10. Returns 179 without a random draw. |
| `D_800AB3C8` | `gLiquidSplatTexturesKind10` | The list for `liquid_pick_splat_texture_kind_10` stores 179. |
| `func_151D9ADC` | `liquid_pick_splat_texture_kind_11` | Slot 11. Indexes 3 words with the draw modulo 3. |
| `D_800AB3CC` | `gLiquidSplatTexturesKind11` | The list for `liquid_pick_splat_texture_kind_11` stores 185, 186, 187. |
| `func_151D9B34` | `liquid_pick_splat_texture_kind_12` | Slot 12. Indexes 4 words with the low two bits. |
| `D_800AB3D8` | `gLiquidSplatTexturesKind12` | The list for `liquid_pick_splat_texture_kind_12` stores 96, 97, 98, 99. |

## Mist colors

The pairs below describe the first and second colors in the sprite
packet. Separate draws for two channels can produce different values
even when the ranges are identical.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151DB004` | `liquid_set_mist_color_kind_0` | Slot 0. Two independent red values. Green and blue are zero in both colors. |
| `func_151DB068` | `liquid_set_mist_color_kinds_1_11` | Slots 1 and 11. One shared red and green value per color, starting at 100 and 180. Both blue bytes are zero. |
| `func_151DB0CC` | `liquid_set_mist_color_kind_2` | Slot 2. Independent red and green draws for each color, with both blue bytes zero. |
| `func_151DB15C` | `liquid_set_mist_color_kind_3` | Slot 3. Independent red and green draws for each color, with both blue bytes zero. |
| `func_151DB1EC` | `liquid_set_mist_color_kind_4` | Slot 4. Independent red and green draws for each color, with both blue bytes zero. |
| `func_151DB27C` | `liquid_set_mist_color_kind_5` | Slot 5. White followed by RGB (180, 200, 200), with no random draw. |
| `func_151DB2A8` | `liquid_set_mist_color_kind_6` | Slot 6. Both colors are RGB (0, 200, 0), with no random draw. |
| `func_151DB2CC` | `liquid_set_mist_color_kind_7` | Slot 7. Two independent green values. Red and blue are zero in both colors. |
| `func_151DB330` | `liquid_set_mist_color_kind_8` | Slot 8. Six independent draws with channel minima (95, 95, 45) and (58, 60, 25). |
| `func_151DB3D8` | `liquid_set_mist_color_kind_9` | Slot 9. Green and blue share a draw in each color. Both red bytes are zero. |
| `func_151DB43C` | `liquid_set_mist_color_kind_10` | Slot 10. Independent red and blue draws in each color. Green stays zero. |
| `func_151DB4CC` | `liquid_set_mist_color_kind_12` | Slot 12. All six channels draw independently in the range 200–255. |

## Actor state and transition tables

The profile selector applies its tests in order. An actor ID case
wins over a matching draw type, which in turn wins over the initial
multiplayer and unique ID checks. The user of the wildcard query in
[player_idle](../../../src/game/players/player_idle.c) tests (0, 0, −1, −1, −1).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15159084` | `actor_state_effect_is_out_of_water` | State 0. Checks the water height, the material bits and `unk137`. Profiles 2 and 3 always return zero. |
| `func_15159120` | `actor_state_effect_is_deep_water` | State 1. Compares ground height with water height minus 35. Profiles 2 and 3 force one. |
| `func_15159184` | `actor_state_effect_is_near_surface` | State 2. Tests whether actor Y exceeds water Y minus 75, with an extra cutscene check for profiles 2 and 3. |
| `func_15159230` | `actor_state_effect_motion_state` | State 3. Compares the saved position with all three coordinates. Returns zero for still, one on initial movement, two for continued movement. |
| `func_151592B8` | `actor_state_effect_contact_state` | State 4. Animation overrides take precedence over the in-water, off-ground and on-ground results. |
| `D_8008B040` | `gActorStateAnimationIds` | The profile 0 override compares the animation ID with each byte of `0x3B3C`. |
| `func_15159370` | `actor_state_effect_select_profile` | Writes the profile ID used by the constructor. An unrecognized actor with no earlier selection causes the new effect to be freed. |
| `func_1515942C` | `actor_state_effect_matches` | Looks up attachment `0x13`, tests its five fields against a mask and accepts −1 as a wildcard in each position. |
| `func_1515A920` | `actor_state_effect_get_ground` | Looks up the same attachment and returns object + `0x34` through an output pointer. This is the ground record passed to the bubble creator. |
| `D_800A6200` | `gActorStateTransitionRules` | The update tests each old and new mask against one of these 28 pairs. |
| `D_8008AFD0` | `gActorStateEffectCallbacks` | The selected signed index calls one of 23 entries with the current state effect. |
| `D_8008B02C` | `gActorStateEffectProfiles` | Five rows selected by the ID written at creation. Each row has one signed callback index per rule. |
| `D_800A62E0` | `gActorStateProfile0` | Callback indices for the multiplayer or unique ID 1 selection, before more specific overrides. |
| `D_800A62FC` | `gActorStateProfile1` | Draw types 5 and 2 select this row unless the actor ID overrides it. Four entries select callback 22. |
| `D_800A6318` | `gActorStateProfile2` | Actor ID 8 selects this row. All 28 indices are −1. |
| `D_800A6334` | `gActorStateProfile3` | Actor ID 10 selects this row. Rules 19 and 24 select callbacks 18 and 17. |
| `D_800A6350` | `gActorStateProfile4` | Actor IDs 41 and 42 select this row. All 28 indices are −1. |

## Water entry and exit

The [water callbacks](../../../src/game/effects/liquids/actor_splashes_and_wakes.c) probe the
second collision list before creating a splash. Entry names refer to
the previous contact and the new depth. The separate [body drip
event](../../../src/game/effects/liquids/body_drip_stop.c) sends an actor pointer and key.
The [profile 1 handler](../../../src/game/effects/liquids/actor_splash_profile_1.c) uses the same
splash kind on four transitions.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A99D0` | `actor_state_splash_ground_to_shallow` | Rule 0, callback 0. Previous contact 4, new depth 0. Splash 3 on a hit, with no sound call. |
| `func_151A9AA4` | `actor_state_splash_ground_to_deep` | Rule 2, callback 1. Previous contact 4, new depth 1. Splash 3 and sound `0x11` on a hit. Also sends the body drip event. |
| `func_151A9BA0` | `actor_state_splash_air_to_shallow` | Rule 4, callback 2. Previous contact 1, new depth 0. Splash 1 and sound `0x11` on a hit. |
| `func_151A9CA0` | `actor_state_splash_air_to_deep` | Rule 5, callback 3. Previous contact 1, new depth 1. The climb-zone check guards splash 1, sound 8 and both drip operations. |
| `func_151A9DC0` | `actor_state_splash_animation_to_shallow` | Rule 6, callback 4. Previous contact 3, new depth 0. Splash 2 and sound `0x11` on a hit. |
| `func_151A9EC0` | `actor_state_splash_animation_to_deep` | Rule 7, callback 5. Previous contact 3, new depth 1. Splash 2 and sound 8 on a hit, followed by the drip operations. |
| `func_151A9FC8` | `actor_state_splash_leave_shallow` | Rule 8, callback 6. Splash 4 when leaving depth 0. |
| `func_151AA09C` | `actor_state_splash_leave_deep` | Rule 9, callback 7. The same splash 4 when leaving depth 1. |
| `func_151AA17C` | `actor_state_start_wake_at_surface` | Rule 10, callback 9. Surface state becomes 1. Sends event 10 to trails and timed effects, then starts the wake. |
| `func_151AA1D0` | `actor_state_stop_wake_off_surface` | Rule 11, callback 10. Surface state leaves 1 and the wake stops. |
| `func_151AA1F0` | `actor_state_stop_wake_when_still` | Rule 22, callback 11. Stops the wake as movement ceases at the surface. |
| `func_151AA210` | `actor_state_start_wake_on_motion` | Rule 23, callback 12. Sends both events and starts the wake when movement starts at the surface. |
| `func_151AB1C4` | `actor_state_splash_submerge` | Rule 25, callback 15. Surface to submerged from contact 2 or 4. Splash 3 and sound `0x11` on a hit, then a ground flag check for drips. |
| `func_151AB828` | `actor_state_request_exit_timer` | Rule 26, callback 16. Leaving the water requests timed effect handler 4 on the actor. |
| `func_151AB854` | `actor_state_create_body_drip` | Rule 27, callback 21. Leaving depth 1 can start a body drip with life 300 on a restricted set of actor IDs. |
| `func_151AE6B0` | `actor_state_splash_profile_1` | Callback 22. The four entry rules enabled for profile 1 use splash 5 and sound `0x11` on a hit. |
| `func_151AA264` | `actor_state_create_drip_on_ground_flag` | Checks ground flag 1 before creating a blood drip with emitter 2 and a lifetime of 30. |
| `func_151ABE00` | `body_drip_stop_for_actor` | Sends event 12 to type `0x20` with the actor and its unique ID. The body drip event handler destroys a matching effect. |

## Bubbles, blood drips and surface marks

Follow the [quad](../../../src/game/effects/quad_and_beam_effects.c),
[blood drip](../../../src/game/effects/blood.c) and
[sprite](../../../src/game/effects/sprite_effects.c) dispatch tables. Numbers
on marks are quad update slots. Numbers on drip handlers identify
emitters. Profile 3 uses [mark 8 and emitter 4](../../../src/game/effects/liquids/actor_mark_8_and_drips_4.c).
The parallel [mark 9 and emitter 5](../../../src/game/effects/liquids/actor_mark_9_and_drips_5.c)
occupy state callback slots 19 and 20. None of the five rows selects
these last two slots. Their names describe their definitions and
bindings, without assuming a live caller.

The timer views use the same offsets as the state blocks copied after
each quad. The request byte is at offset 4, the target speed at
`0x10`, the countdown at `0x14` and the interpolation factor at
`0x1C`. The owner keeps separate references to the mark and the drips.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A636C` | `gBubbleZoneEmitterPresets` | The zone emitter accepts only index zero. It copies rates and particle parameters from this single record. |
| `func_1515A11C` | `bubble_column_particle_update` | Sprite callback 12 from `bubble_column_update`. Oscillates the two half-sizes and multiplies the offset vector by a sine. |
| `func_1515A238` | `bubble_create_with_ground` | Uses bubble texture `0x2F`, optional ground data and sprite update 20 or 21. Called by the underwater drip emitter. |
| `func_1515A60C` | `bubble_update_wobble` | Sprite callback 20 animates two sizes and two offsets with four phases and applies velocity damping. |
| `func_1515A78C` | `bubble_update_wobble_and_surface` | Sprite callback 21 also checks the ceiling or height limit while rising and can create a ripple on contact. |
| `func_1515AB88` | `bubble_emitter_update` | Timed callback accumulates a fractional count and creates sprites with bubble texture `0x2F` and update 4. |
| `D_80089AA0` | `gBloodDripUpdateCallbacks` | Three entries called by the blood drip update when the signed selector differs from −1. A zero result ends the drip. |
| `func_151AAABC` | `actor_state_request_submerged_effects` | Callback 13 creates or refreshes the neck spray and the paired bubble emitter at payload offsets `0x14` and `0x1C`. |
| `func_151AADF8` | `actor_state_request_surface_mark` | Callback 14 refreshes a quad or creates it on a hit triangle using ripple colors and quad selectors 7 and 1. |
| `func_151AB2C4` | `actor_state_create_submerged_drips` | Creates the second effect for callback 13 with emitter 3, update 0 and release pair 1. |
| `func_151AB3A4` | `blood_drip_emit_submerged_bubbles` | Emitter 3 creates sprites with bubble texture `0x2F` and update 4, copying 40 bytes of motion data. |
| `func_151AB6B8` | `blood_drip_update_submerged` | Update 0 starts or stops sound `0x355` according to camera flag 1, then consumes the request flag. |
| `func_151AB788` | `blood_drip_free_later_submerged` | Release pair 1. Stops the sound, clears the owner slot at `0x1C` and calls the deferred free routine. |
| `func_151AB7D8` | `blood_drip_free_submerged` | Release pair 1. Stops the sound, clears the owner slot at `0x1C` and calls the immediate free routine. |
| `func_150C5DC0` | `actor_state_request_mark_8` | Callback 17 refreshes the mark at payload offset 0 or calls the creator for quad update 8. |
| `func_150C6460` | `actor_state_create_mark_8` | Triangle quad with selectors 8 and 2, using a scale of 100 plus a random fraction times 100. |
| `func_150C5E0C` | `actor_state_update_mark_8` | Quad update 8 consumes the request flag and eases frame speed toward a periodically sampled value. |
| `func_150C5EFC` | `actor_state_detach_mark_8` | Quad expiry callback 2 clears the owner slot at payload offset 0, the owner pointer and both callbacks. |
| `func_150C5F40` | `actor_state_request_drips_4` | Callback 18 refreshes the drips at payload offset 4 or calls the creator for emitter 4. |
| `func_150C5F94` | `actor_state_create_drips_4` | Stores the ground search result and owner in the payload. Selects emitter 4, update 1 and release pair 2. |
| `func_150C60D8` | `blood_drip_emit_bubbles_4` | Emitter 4 uses the stored height with texture `0x2F` and sprite update 4. |
| `func_150C63EC` | `blood_drip_update_emitter_4` | Update 1 returns whether the owner requested this effect and clears that flag. |
| `func_150C6410` | `blood_drip_free_later_emitter_4` | Release pair 2. Clears the owner slot at payload offset 4 before deferred free. |
| `func_150C6438` | `blood_drip_free_emitter_4` | Release pair 2. Clears the owner slot at payload offset 4 before immediate free. |
| `D_800887D0` | `gActorStateMark8Anchor` | The zero vector transformed through the joint matrices for mark 8. |
| `func_150C66F0` | `actor_state_request_mark_9` | Callback 19 refreshes the mark at payload offset 20 or calls the creator for quad update 9. |
| `func_150C6D90` | `actor_state_create_mark_9` | Triangle quad with selectors 9 and 3, using a scale of 200 plus a random fraction times 200. |
| `func_150C673C` | `actor_state_update_mark_9` | Quad update 9 consumes the request flag and eases frame speed toward a periodically sampled value. |
| `func_150C682C` | `actor_state_detach_mark_9` | Quad expiry callback 3 clears the owner slot at payload offset 20, the owner pointer and both callbacks. |
| `func_150C6870` | `actor_state_request_drips_5` | Callback 20 refreshes the drips at payload offset 24 or calls the creator for emitter 5. |
| `func_150C68C4` | `actor_state_create_drips_5` | Stores the ground search result and owner in the payload. Selects emitter 5, update 2 and release pair 3. |
| `func_150C6A08` | `blood_drip_emit_bubbles_5` | Emitter 5 uses the stored height with texture `0x2F` and sprite update 4. |
| `func_150C6D1C` | `blood_drip_update_emitter_5` | Update 2 returns whether the owner requested this effect and clears that flag. |
| `func_150C6D40` | `blood_drip_free_later_emitter_5` | Release pair 3. Clears the owner slot at payload offset 24 before deferred free. |
| `func_150C6D68` | `blood_drip_free_emitter_5` | Release pair 3. Clears the owner slot at payload offset 24 before immediate free. |
| `D_800887E0` | `gActorStateMark9Anchor` | The zero vector transformed through the joint matrices for mark 9. |
| `func_151AB090` | `actor_state_update_surface_mark` | Quad update 7 consumes the request for the surface mark and varies frame speed as the timer expires. |
| `func_151AB180` | `actor_state_detach_surface_mark` | Expired callback 1 clears the mark at owner payload offset `0x18`, the owner pointer and both callbacks. |
| `func_151303BC` | `sprite_effect_create_default` | The three bubble emitters call this wrapper. It forwards the descriptor, selector and payload size with final arguments `0xFF` and group 0. |
| `D_800A8F70` | `gActorFootRippleJoints` | The foot ripple routine looks up joint 5, 10, 19 or 23 before probing the ground under that joint. |

## Surface splash bursts

The [six selections](../../../src/game/data/game_data_800A9020.c)
drive [two bursts and a ripple](../../../src/game/effects/liquids/surface_splash_trails.c).
Kind 4 has −1 in the first four columns but retains index 0 in
the last column. Leaving water can therefore create a ripple even
when neither burst runs. Kind 5 selects row 4 of both bursts. Trace
[arc slots 11 and 12](../../../src/game/effects/beams/arc_point_callbacks.c) to the trail
and [drop emitter](../../../src/game/effects/liquids/splash_drops_and_beam_scale.c). The trail can
enable [hit callbacks](../../../src/game/effects/trails/trail_motion.c) 6 and 2.

The shared selection fields now describe the trail range and style,
drop range and style, and ripple index. The five one-byte fields
stay in their original order. The selection and ripple symbols retain
their recorded sizes of 30 and 12 bytes.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A9020` | `gSurfaceSplashSelections` | Six rows of five signed indices. The first two select a trail burst, the next two a drop burst, the last a ripple. |
| `D_800A9040` | `gSurfaceSplashTrailRanges` | Radius and count for arc callback 11. |
| `D_800A9068` | `gSurfaceSplashTrailStyles` | Arc callback 11 reads the selected pitch, speed, lifetime, size, growth and chance. |
| `D_800A9158` | `gSurfaceSplashDropRanges` | Radius and count for arc callback 12. |
| `D_800A9180` | `gSurfaceSplashDropStyles` | Arc callback 12 reads the selected angle, speed, lifetime, alpha, size and rate. |
| `D_800A925C` | `gSurfaceSplashRipples` | The last selection index leads to this one record of scale, duration and magnitude. The call also requires surface flag 1. |
| `func_151AC078` | `surface_splash_emit_trail` | Arc callback 11 creates a moving trail using the first style and the liquid kind supplied in the payload. |
| `func_151AC61C` | `surface_splash_emit_drop` | Arc callback 12 converts the chosen angles and speed to a velocity and creates a liquid drop with the second style. |
| `func_151AC3CC` | `trail_motion_fade_by_eight` | Second update table, slot 8. Caps motion alpha at eight times the remaining timer, limited to 255. |
| `func_151AADBC` | `trail_motion_fade_by_sixteen` | Second update table, slot 9. Caps motion alpha at sixteen times the remaining timer, limited to 255. |
| `func_151AC408` | `surface_splash_trail_hit_ground` | Hit slot 6 chooses a splat or a splash sprite at the trail tail, then sets motion update 4. |
| `func_151AC550` | `surface_splash_trail_hit_water` | Water hit slot 2 makes a ripple at the tail seven times the trail width, then sets motion update 4. |
