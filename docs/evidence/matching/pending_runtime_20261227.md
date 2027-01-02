# US pending functions, branch and runtime evidence (2026-12-27)

Of the 36 functions from the [source review](pending_functions_20261227.md),
three now pass the rules. All 36 still match the US bytes. The
[December 25](pending_functions_20261225.md) and
[December 26](pending_functions_20261226.md) records describe earlier
attempts. No ruling changed.

## Two branches that survived in US

In [camera_move_aim](../../../src/game/camera/camera_aim.c)
(`func_15120158`), the US code calls
`math_angle_difference` at 0x15120524, takes the absolute value at
0x15120534 and compares it to 0.01 at 0x1512053C. The branch-likely at
0x15120544 and the jump at 0x1512054C both reach 0x15120570. Each path
executes the same signed byte load. The comparison has no effect on
which path updates the turn.

The other arm sets two fields and jumps from 0x15120564 to 0x1512124C,
the same destination reached from 0x151206B0. A label at the end of the
mode 1 arm skips the distance check and spring updates. IDO threads that
jump through the enclosing join, as it does for the local exits in
[15191980 and 15191A84](../../../src/game/effects/liquids/body_drips.c).
This preserves the actual empty comparison under the December 17 ruling
and removes the invented `&& FALSE`. The first probe with this local
exit matched all 4,920 bytes.

In [func_150ED748](../../../src/game/actors/tank_controls_and_immune_states.c), 0x150EE898
branches over the last yaw correction. The delay slot and 0x150EE8B4
both load the extension pointer before the pitch and yaw stores.
The source now jumps straight to those stores when no correction is
needed. All four normalization loops use the same 360-degree turn.
This removes the constant `snap` flag. Four other notes keep the
function pending.

## Light fade

In [func_150C73E0](../../../src/game/effects/lighting/attachment_light_brightness.c), the random arm reloads
the attachment countdown after `random_u32`. The next arm subtracts 60
at 0x150C74BC and divides by 240. The earlier C had a local copy of the
countdown and an empty test on the resulting fraction.

Removing that test and reading the field only in the fraction expression
scored 275. Using `arg0->unk_38` directly in the tests, calculations and
update kept the divide at 0x150C74E0 in `$f2` with a single use of the
fraction. This matched all 656 bytes. The later `quarter = 0.25` still
matters. The ROM loads this constant into `$f2` at 0x150C7518, while
`0.25f` makes IDO share `$f12` across three arms.

## Sound key

[func_151BB0E0](../../../src/game/weapons/vehicle_and_projectile_effects.c) reads the packed key at
0x151BB118. Bits 0–6 hold the previous motion state, bit 7 the direction
of the volume change, bits 8–15 the level and bits 16–27 the timer.
The function packs the updated fields back into the key before it returns.

Reading the word as unsigned and shifting the level and timer before
resetting the motion state lets IDO keep the state in `$v1` and the
next sound in `$t0`. The four empty tests on the state are gone.
The other eleven functions in the unit still match.

## Replaying the US paths

These were staged US emulator runs. The scene and cutscene selections
were forced to isolate the paths. The game code was unchanged.
VI numbers below count from each loaded state. Use
`./conker asset-read-watch --watch-groups "" --watch-ram name:address:length`
for the ranges below. Check the closing counts by PC as well as the
first printed reads. Separate PC traces identified the writers, actor
states and call order. Reads before state load are excluded.

### Mounted player and sight

In scene 38, walk toward the gun nest and jump onto it. With player
action 0x1B, parent model 0x8A and no override, the following sequence
repeated in 29 updates over 60 VIs in [player_update](../../../src/game/players/player_movement_and_slopes.c).

1. The call at 0x1504A7AC leaves return address 0x1504A7B4 at 0x800316E4
   via the store at 0x15082968. This word becomes `sp+0x1BC` in the update.
2. 0x1504CC28 clears the other halfword. 0x1504D174 takes the branch
   to 0x1504DC40. The delay slot at 0x1504E178 reads the old 0x1504.
3. Adding camera yaw 0xC000 gives 0xD504. 0x1504E354 writes it to
   0x800CC27E. Speed is zero and 0x1504EC84 replaces the heading.
   No read at 0x1504F7A0 occurred in this window.

The [screen effect](../../../src/game/effects/screen/screen_effects.c) also reaches
the 0xFF case identified in the source review. From the jump approach,
a 680-VI watch on `0x8009175A:4` recorded 544 reads each at
0x151550CC and 0x151550EC. The width and height were 2 and 0.
They belong to two other objects beyond the 207-entry image table.
The trace confirms the out-of-range access. It does not extend the
table or make the C indexing valid.

### Barn contacts

Use scene 12, entrance 2, near the crate with model 21. Watch
`0x8003166C:4`, `0x80031664:4` and `0x800CC2C0:12` for the X and Z
stack slots and the impact position in [actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c).

- With neutral input, actor 2 reached 0x1505CD84 on move 3 at VI 230
  and move 2 at VI 353. Both records had flags 0x81. 0x1505CD88 and
  0x1505CEF8 read the old X and Z words. Both were zero from earlier
  floating-point register saves. The globals held the copied values at
  entry to 0x1505C1E4. No game read of the globals followed through VI 408.
- As a positive control, approach from about (-1278, 1, -805), using
  stick (46, 14) for 15 VIs and B for nine VIs from VI 25.
  The player's move 10 at VI 56 published a position. The response
  through 0x151942E8 and 0x15193CA0 read all three words at
  0x15193CC8, 0x15193CD0 and 0x15193CD8. At VI 63 the crate's move 3
  published stale X and Z again. No later read appeared through VI 110.

The short windows establish that the writes occur and the watch can
detect a consumer. Other contacts may use the stale position.

### Windmill ring selector

In scene 6, queue cutscene 30 after loading. Child 29, list 11, invokes
[func_151B7328](../../../src/game/effects/trails/projectile_and_linked_trails.c) with selector 1 and
eight payload bytes. In 980 VIs a watch on `0x8008FB90:16` saw the
second callback read 14 times at 0x151B7428 and 983 times at 0x151B7858.
0x151B82F4 read the null event slot 19 times. The [unit data
layout](../data-layout/game_unit_data.md) now includes that last word
in the second table. No byte moved.

On all 14 spawns, 0x151459FC copied the unwritten last parameter word
from 0x80030E34. It held an earlier return address, 0x150B0184.
The flag read at 0x151B75D8 from 0x80030D80 was already initialized
by the random draw. There was no corresponding earlier read in the US
instructions for the empty `firstFlag` test in C. Removing it still
puts the state pointer in `$v1` instead of `$a3` at 0x151B73FC.
The runtime result cannot justify that test.

## Remaining C risks

- The early ring flag test reads an uninitialized local in C.
- [func_151A1010](../../../src/game/effects/particles/sparks_and_particle_streams.c) still assigns four
  values and reads them in other arguments of the same call. IDO keeps
  four full words separate from their signed halfword forms. Computing
  the words before the call changes the instruction order. Repeating
  the expressions loses the separate values. The empty callee gives
  no evidence for another argument contract.

Both stay pending. The mounted heading, contact position and image
index above are additional reasons to check C behavior independently
of a zero US diff. One separate overread was repairable in place.
All [53 standalone HUD sprite formats](../assets/naming/hud_layout_semantics.md#sprite-control-byte)
now include the byte read after the selector.

## Regional cross-check

The PAL GAME archive provides a second compiled example. Compare the
decoded text for each revision using the [overlay profiles](../../../config/overlays.json).
For finding candidate spans, ignore jump targets, load-upper constants
and address or arithmetic immediates based on registers other than
zero and the stack pointer. Retain the branch displacements, registers,
shifts and stack offsets. Of the 36 US functions, 31 had a unique PAL
sequence under this comparison. Check the actual operands separately.

- The scale call at US 0x151A1010 has the same order at PAL 0x151A15C0.
  The multiplier is still 1500.0 and the helper at 0x151A177C still
  returns immediately. The 848 bytes of ring setup at PAL 0x151B78D8
  also keep the US register assignments. To locate the data, find
  the three consecutive callback pointers followed by a null word at
  PAL 0x8008FF30. The speed constants and four choices agree. Neither
  function shows extra instructions for the suspected C constructs.
- PAL changes the timer constants in the counterpart of 0x150C73E0
  and the asset limits in both flat asset routines. It changes the
  frame of the player update and adds settings in the options menu.
  The 36 words from 0x1504DCE0 still occur at 0x1504DFD8. The menu's
  carousel at PAL 0x151E3AE4 still uses the same registers for the
  ambiguous roles.

These comparisons support the US interpretation. They do not establish
that the same C would compile for PAL.

## US verification

On `8c415cfa`, 196 focused comparisons and the same 196 independent
linked comparisons reported `CURRENT (0)`. These include the original
36 functions, covering 79,144 bytes. Across the affected sources and
additional checks, 1,457 full spans covering 618,308 bytes agreed with
the reference. The clean batch finished with `BATCH_COMPLETE` and
the progress and whitespace checks passed. The asset build produced
the same ROM as the reference.

At that commit 5,415 C functions matched and 5,380 passed the rules.
The 35 exceptions include 24 R17 findings and 31 pending notes, with
overlap. There were no R1, R2, R4 or R18 findings. The native objdiff
report matched all 2,246,328 code bytes and all 65,120,512 data bytes.
The separate complete-unit data count was 65,116,372 bytes.

After the light fade change at `ed19ce5e`, the focused diff and all
36 independent linked comparisons again reported `CURRENT (0)`.
The US builds, clean batch, progress and whitespace checks passed.
The full scan counted **5,415 byte matches and 5,381 rule matches**.
Of the 34 remaining functions, 23 have R17 findings and 31 have
pending notes. Twenty have both. R1, R2, R4 and R18 remain clear.

The sound change at `5fd0518b` brought the count to **5,382 of 5,415**
under the rules. The changes to actor queries, lighting, text and
particles at `a07d7f4f` kept that count. All four focused diffs reported
`CURRENT (0)` and the clean batch finished with `BATCH_COMPLETE`.
Of the 33 remaining functions, 22 have R17 findings, 30 have pending
notes and 19 have both.
