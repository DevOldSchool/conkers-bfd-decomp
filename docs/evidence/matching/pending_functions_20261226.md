# Pending functions, US source review (2026-12-26)

Five of the 41 pending functions now pass the
[code rules](../../code-rules.md#ruling-of-2026-12-26). All five use
branches already present in US to remove empty tests. The checks and
rulings are unchanged. The baseline was the same on `349092498268`
and `1f7f6b923517`.

| Whole-tree result | Before | After |
|---|---:|---:|
| Byte-matched C functions | 5,415 | 5,415 |
| Matched under the rules | 5,374 | 5,379 |
| Pending functions | 41 | 36 |
| Functions with R17 | 29 | 24 |
| Functions with a marked exception | 35 | 32 |
| Functions with both | 23 | 20 |

The five changes remove five R17 findings and three marked exceptions.
Two other changes replace guesses about the table index in `func_15168118`
and the frame in `func_151AECA0`. The notes for `func_15040A78` and
`func_1509D180` now describe the relevant instructions more precisely.
All four remained pending after this pass.

## Visible sprites in func_1502C408

In [actor_draw_and_pose.c](../../../src/game/actors/actor_draw_and_pose.c), opacity zero returns the
incoming display list. The other arm calculates the dimensions, finds the
texture, opens the display list and synchronizes the pipeline. Texture
loading follows that setup. The former empty pointer test is gone.

Removing the test alone makes the actor base at `0x1502C458` use `$t1`
instead of `$t0` (score 2902). Closing the visible arm after the two commands
restores `$t0`. With that change, the three hand-written command blocks
can use `gSPDisplayList` and `gDPPipeSync`, and the frame load remains
signed. The display-list parameter and return value are now `Gfx *`.
The only direct caller, `func_1502BAD0` at `0x1502BC80`, converts its local
command type at the call. Both functions score `CURRENT (0)`. The other
37 functions in the unit, including the caller, compile identically.

## Column advance in func_15110CFC

In [sky_render.c](../../../src/game/rendering/sky_render.c), the branch at
`0x15111230` skips drawing a tile and jumps to `0x15111660`. The image load
still precedes the check. Moving the column advance into the loop update
lets the skip use `continue` without missing any of the three increments.
The other arm writes four vertices. Only then can the tile enter the batch.

That boundary keeps the row count in `$s6`, the tile array in `$s7` and
the slot address in `$v1` at `0x15111454`. Deleting just the image test
scores 8558. A skip after the vertex arm scores 8353. Checking the limit
first and keeping the vertex writes in the other arm gives `CURRENT (0)`.
The table lookup also adds the byte offset directly to a typed pointer,
keeping the operand order at `0x15111470`. All 11 other functions match.

## A real exit in func_1505F298

In [actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c), a jump with a stage below
three can enter the launch path. It must skip the stage increment and the
continuation physics, whether or not the button starts the launch. The US
branches at `0x15060180` and `0x1506029C` both reach the common animation and
sound dispatch at `0x150603D4`. The latter branch follows the three calls
that start the animation.

Giving that path an explicit exit keeps the two ways of updating the stage
together. One arm can set it to 3 and the other increments it. Only the
incrementing arm reaches the velocity and animation updates. The old empty
animation test and its exception are gone.

| Source form | Promoted old stage | Reload after the store |
|---|---|---|
| Delete the empty test only | `$a1` in block 212 | `$v0` in block 212 |
| Exit, then increment outside the branch | `$a1` in block 212 | `$v0` in block 212 |
| Exit, with the increment in the other arm | `$v0` in block 212 | `$v0` in block 213 |

The last form lets IDO use the same register twice. The move at `0x1506016C`
and addition at `0x150602AC` now match. The full-unit probe leaves 88 sibling
functions unchanged. The focused symbolic score of 10 is also present on main
at the unrelated actor address below. The linked comparison covers all 4,548
bytes, including the delay slot, and scores `CURRENT (0)`.

## Blood spray events in func_15135480

Entry 41 in [the callback table](../../../src/game/effects/effect_dispatch_and_lifetime.c) pairs this
handler with `func_1513532C` and `func_151353A8`. The existing
[BloodSprayEffect and EffectEvent](../../../include/game_effects.h) describe
the actor key at `+0x18`, actor at `+0x1C`, callback set at `+0x50` and both
events. The [next handler](../../../src/game/effects/blood.c) also uses these
types. The two local overlay structs are unnecessary.

Event `0x2D` swaps the two actor references and keys. In the default callback,
only event zero carries the removal data. Other events leave through the
branch at `0x1513551C`. The removal compares the stored actor address and key,
as [func_15169850](../../../src/game/effects/effect_dispatch_and_lifetime.c) does for the same event.

With one event pointer from the top of the function and no empty test, the
owner and event loads tie at priority 1.5, and the event takes `$v0` first.
Binding the removal record in the event-zero arm and leaving the switch in
the other arm raises the owner load to 2.5. The event stays at 1.5. An early
break followed by an unconditional assignment gives the tie again (score 85).

The remaining comparison depends on the event field. Saving the owner in a
local gets all but the operand order at `0x1513552C` (score 10). Comparing
the actor to `subject.address` as a number gives the observed `beq $t1,$v0`
and `CURRENT (0)` with no empty test. All 64 other functions in this unit
compare identically in the probe.

## Rotation in func_1511B51C

The [rotation update](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) has two exits that
matter to the compiler. At `0x1511B598`, an angle already at its target
with zero velocity skips the update. Otherwise the two parameters get
their defaults and the angle advances. At `0x1511B62C`, the branch skips
the bounce when the absolute error is not less than the absolute velocity.
The negated comparison preserves the branch for unordered operands too.
Only the bounce checks for a stop. Both paths then wrap the angle.

Deleting just the second acceleration test makes IDO save `$f20` and
enlarges the frame from `0x50` to `0x58` (score 1231). Ending the first
arm after the angle update and the second after velocity reversal keeps
acceleration in `$f18`. A separate exit at the stopping threshold still
loses the zero load at `0x1511B660` (score 405). Keeping the positive
threshold test gives `CURRENT (0)`, including the angle addition in the
delay slot at `0x1511B5D0`. All 19 other functions compile identically.

## The table index in func_15168118

In [effect_dispatch_and_lifetime.c](../../../src/game/effects/effect_dispatch_and_lifetime.c), the first image
selection used to read entry zero when a [TextureSource](../../../include/types.h)
named a table. No instruction established that index. It now uses the
current frame, just like the selection that supplies `func_15142E24` and
the [reviewed lookup](../../code-rules.md#ruling-of-2026-12-26) in
`func_15167C58`.

All three builds load a signed halfword from `+0x1C`, shift it right by
eight, scale the result by four and read the entry. The direct-id path
passes the id instead. The addresses below refer to the table path.

| Build | Load threshold | Compare id | Load frame | Shift | Read entry |
|---|---|---|---|---|---|
| US | `1516813C` | `15168190` | `151681A8` | `151681AC` | `151681B8` |
| Debug | `1516C22C` | `1516C280` | `1516C298` | `1516C29C` | `1516C2A8` |
| ECTS | `151575A4` | `151575F8` | `15157610` | `15157614` | `15157620` |

Changing the index alone scores 545. The frame and table tie at priority
2.0 and the frame takes `$v0` first. Reusing `image` for the same id or
table, keeping the selected texture local to the draw and naming all four
primary color channels restores the `0xA8` frame and gives `CURRENT (0)`.
The other 41 functions compile identically.

Deleting the first selection still moves the threshold load from `$v1`
at `0x1516813C` to `$at` at `0x1516817C` (score 1410). These instructions
show which index the draw uses. They cannot prove the original source
contained two selections. The first result is overwritten, so the function
stayed `MATCH-PENDING` until the
[ruling of 2026-12-28](../../code-rules.md#ruling-of-2026-12-28) accepted it.

## Why six vectors fit func_151AECA0

In [actor_ground_splatter.c](../../../src/game/effects/ground/actor_ground_splatter.c), US reserves 72 bytes at
`sp+0x74..0xBB` without accessing them. The [previous guess](pending_functions_20261225.md)
was two surface records based on `func_151B03B8`. The debug build has a better
source for the types.

The US neighbours at `0x151AEAB4` and `0x151AF270` map to debug `0x151B1C34`
and `0x151B2980`. Each pair brackets one function. The debug function at
`0x151B1E20` shares the collision and effect calls with US. The similar function
at `0x151B39F0` lies outside the brackets. This identification uses the neighbours
and the call sites, since the extra code defeats a direct length match.

After the checks around `0x151B2260`, the debug path at `0x151B23F8..0x151B2954`
makes 32 direct calls. ECTS has a similar path at `0x1519BDDC`. In US the call at
`0x151AF244` leads straight to the epilogue. Comparing offsets from the incoming
stack pointer accounts for the eight-byte difference between the debug frame
(`0x168`) and US (`0x160`).

| Inferred vector | Debug sp + | US sp + | Debug evidence |
|---|---:|---:|---|
| Offset position | `0xB8` | `0xB0` | X and Z outputs of the call at `0x151B240C`, then position added |
| Top of offset | `0xAC` | `0xA4` | Address at `0x151B2428` for the collision call at `0x151B2474` |
| Spawn position | `0xA0` | `0x98` | XYZ stores at `0x151B2560/6C/78`, first argument at `0x151B2724` |
| Velocity | `0x94` | `0x8C` | Address saved at `0x151B25C8` and passed at `0x151B2728` |
| Rotation | `0x88` | `0x80` | Fourth argument at `0x151B272C` |
| Rotation speed | `0x7C` | `0x74` | Fifth argument prepared at `0x151B26FC` |

The last four vectors go to debug `0x151B9460` at `0x151B2758`. Its US counterpart
[func_151B6010](../../../src/game/effects/pulsing_model_3.c) copies those arguments into
the model effect. The types in retail remain inferred. Removing the six vectors
alone, with the twenty tests kept, gave a `0x118` frame and score 3603.

Removing just the twenty empty tests raises the frame to `0x178` and the score
to 7472. The uopt listing shows the priority of the last two incoming values
rising from 1.05 to 2.10 as their live ranges shrink from 20 blocks to 10.

On 2026-12-28 the debug path itself replaced the twenty tests. It is the other arm
of the ground stain. Debug leaves the stain when the actor has health left or the
game is multiplayer. Otherwise it draws a blood quad behind the actor and throws two
models. With that condition the source compiles to the 728 words at `0x151B1E20`
apart from linked addresses and two member offsets. All 28 float literals are equal
and the 53 calls correspond one to one.

US never runs the arm. The compiler has to see it and delete it, because its blocks
still count when saved registers are priced. The tested condition decides the score:

| Condition before the stain | Score |
|---|---:|
| No other arm | 7472 |
| `if (1)` | 6064 |
| `health != 0 \|\| gMultiplayer != 0 \|\| 1` | 298 |
| The same with a third loaded value | 80 |
| `arg0 == NULL \|\| health != 0 \|\| gMultiplayer != 0 \|\| 1` | 0 |

The arm, its six vectors and the two debug terms have evidence. The final 1 and the
`NULL` test are guesses: something turned the arm off, and one more term that loads
nothing is needed. The [ruling of 2026-12-28](../../code-rules.md#ruling-of-2026-12-28)
accepted the function on the debug evidence.

## The matrix case in func_15040A78

The [US command walker](../../../src/game/rendering/display_list_checker.c) has an empty
`if (active)` in the `G_MTX` case. ECTS actually tests the flag there.
This identifies the command and the tested value independently of which
source variants happen to give the same US code.

In ECTS `func_1503C8B8`, `$t0` starts at zero at `0x1503C918`, becomes one
at the start command at `0x1503C940`, gates the callback at `0x1503C944`
and is cleared at the end command at `0x1503C998`. The command byte in
`$s1` is reduced by `0xDA` at `0x1503C9A4`. The first of six jump table
entries therefore selects `G_MTX`. Read the words in the decoded GAME
data of each [evidence build](../../beta-evidence.md) to distinguish it
from the following `G_MOVEMEM` case.

| Build | Table | `0xDA` | `0xDC` |
|---|---|---|---|
| ECTS | `0x80080040` | `0x1503CAB0` | `0x1503CAC0` |
| Debug | `0x80071BD0` | `0x15040B08` | `0x15040B10` |
| US | `0x80098A94` | `0x15040C88` | `0x15040C90` |

At `0x1503CAB0` the branch on zero has a `nop` delay slot and targets
`0x1503CAB8`. Fallthrough reaches that same instruction. Both paths then
advance the command by eight bytes. Debug and US advance directly. The
ECTS branch supports the source location and operand but cannot establish
the exact US source. The [2026-12-26 ruling](../../code-rules.md#ruling-of-2026-12-26)
required a separate decision. The maintainer accepted this test on
[2027-01-01](../../code-rules.md#ruling-of-2027-01-01) after the
[ECTS reconstruction](pending_functions_20270101.md#matrix-command-in-func_15040a78).

## The loop bound and the selected id in func_15099C14

In [case 0xCF](../../../src/game/events/event_actor.c) the loop bound lives across
a call, then the selected id starts at -1 and lives across later calls.
Each build saves both in the same word, `0xA4` bytes below the incoming
stack pointer. The table gives the first save of the bound, the reset
and two saves of the result.

| Build and entry | Frame | Slot above sp | Bound | Reset | Result |
|---|---|---|---|---|---|
| US `0x15099C14` | `0x1E0` | `0x13C` | `0x1509A8E4` | `0x1509A934` | `0x1509A958`, `0x1509A9A8` |
| Debug `0x1509940C` | `0x1D8` | `0x134` | `0x1509A0CC` | `0x1509A118` | `0x1509A154`, `0x1509A198` |
| ECTS `0x15095684` | `0x190` | `0xEC` | `0x150962AC` | `0x150962F8` | `0x15096334`, `0x15096378` |

The ECTS index groups this code under `0x1508A8E0`. Check the prologue
at `0x15095684`, the sequence of calls and the stores in this case. A
shared stack slot supports reuse of `n` but cannot prove the source used
one variable. The other cases, including the distance calculation in
case `0xE7`, still had independent questions. The
[ruling of 2026-12-28](../../code-rules.md#ruling-of-2026-12-28) accepted both
reused variables.

## Other comparisons across builds

- The 80 bytes of `func_150A7CB0` recur at debug `0x150A7270` and ECTS
  `0x150A2810`. The 12 bytes of `func_151733D8` recur at debug `0x151771D8`
  and ECTS `0x15162318`. The latter always returns the input pointer in
  the delay slot. Nothing shows a second return.
- The reload and spill at `0x15170334` and `0x15170348` in `func_151700D8`
  survive in debug at `0x1517419C` and `0x151741B0` and ECTS at `0x1515F2FC`
  and `0x1515F310`. They do not explain the deleted comparison.
- In `func_1509D180` the owner lookup at `0x1509D468` has counterparts at
  debug `0x1509CC88` and ECTS `0x15098920`. All three move the result
  and reach the next call without the suspected owner check. In US,
  eight instructions set up arguments after the lookup returns.
  The move at `0x1509D490` immediately precedes six stack argument stores.
  The [callee](../../../src/game/effects/fire/character_fire.c) itself returns zero
  for a null owner.
- In `func_1518BD60`, the copy from `$s3` to `$s4` before the first random
  draw and the byte store through the new link survive in US
  (`0x1518BE24`, `0x1518C018`), debug (`0x1518F630`, `0x1518F820`) and
  ECTS (`0x1517A190`, `0x1517A380`). The store consumes the promoted
  index. None has a zero test on that index at the marked site.
- The fade in `func_150C73E0` uses the same divide into `$f2`, multiply
  by 0.75 and add 0.25 at US `0x150C74E0`, debug `0x150C60F0` and
  ECTS `0x1502F590`. No comparison of the fraction survives.
- The debug counterpart of `func_1500707C` makes one call in the loop at
  `0x15007204` with a stride of 15. US uses a stride of 16 and calls
  `osEepromWrite` twice, saving the first result in `$s1` at
  `0x1500711C`. Debug therefore cannot establish how US used that result.

## C semantics to review

Two pending functions have problems even if the compiler produces the
expected instructions. In
[func_151B7328](../../../src/game/effects/trails/projectile_and_linked_trails.c), the empty test reads
`firstFlag` before initialization. Defining it first or removing the
test changes the register in three instructions. In
[func_151A1010](../../../src/game/effects/particles/sparks_and_particle_streams.c), assignments to `height`,
`depth`, `speed` and `range` are unsequenced relative to reads in other
arguments of the same call. Both patterns have undefined behavior in C.
Using separate statements for the four conversions, even when each
word is narrowed immediately, changes the load order and scores 7454.

Two conditional reads are also documented in
[actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c). In `func_1505C7D8`, the
path with move bit `0x80` skips setting X and Z before a successful hit
can copy them. In `func_1505F298`, the water branch can read `anim` at
`0x1505F61C` without a preceding assignment if `in_water` is neither 0
nor 1. This field has other values in the source. For example,
`func_15058F24` sets it to 100. The launch change leaves this existing
rule exception intact. These are source-level paths. Whether those
inputs reach the reads during play is unverified.

## Whole-unit comparisons

All 41 functions were tested with `./conker probe --unit --diff`. The table
counts 382 compiled comparisons including controls. Five drafts that failed to
compile are excluded. Three controls were rejected for changing the data
flow or adding a redundant jump. Each score describes the example in that
row. Some trials isolate one finding and leave others in place. Earlier
low scores are in the [second pass](pending_functions_20261225.md).

The status column describes the source kept after this pass. R17 flags
possible fake code. NOTE identifies an exception marked `MATCH-PENDING`.
Any row with either flag remains a candidate, even with a score of zero.

| Function and source | Status | Probes | Example score | What changed |
|---|---|---:|---:|---|
| [`func_1500707C`](../../../src/game/system/save_slots_and_settings.c#L271) | R17 | 2 | 828 | Combining both EEPROM write results changes the move that keeps only the first result across the second call. |
| [`func_1502C408`](../../../src/game/actors/actor_draw_and_pose.c#L311) | Matched | 12 | 0 | Keep the display-list setup in the visible arm. All three commands use SDK macros. |
| [`func_150379DC`](../../../src/game/actors/actor_look_targets.c#L722) | R17, NOTE | 7 | 430 | Terminal state dispatch without the empty arm still changes the branch near the state 3 store. |
| [`func_15040A78`](../../../src/game/rendering/display_list_checker.c#L699) | R17, NOTE | 7 | 694 | The ECTS table confirms an active test here. Widening the flag and removing the test still changes the US code. |
| [`func_1504BE2C`](../../../src/game/actors/actor_and_player_updates.c#L689) | NOTE | 2 | 1563 | Keeping the phase call and capturing the heading leaves the missing use of the result unexplained. |
| [`func_1504CB98`](../../../src/game/players/player_movement_and_slopes.c#L216) | R17, NOTE | 16 | 34 | Removing just the heading and button tests shifts six stack references. See the offsets below. |
| [`func_1505C7D8`](../../../src/game/actors/actor_movement_combat_and_animation.c#L2835) | NOTE | 3 | 1447 | Independent extents change the allocation of the distance register. Splitting the yaw also changes the code. |
| [`func_1505F298`](../../../src/game/actors/actor_movement_combat_and_animation.c#L4012) | Matched | 15 | 10 | The launch exit removes the empty animation test. Only the pre-existing actor address differs symbolically. |
| [`func_15077508`](../../../src/game/actors/actor_script_commands.c#L769) | NOTE | 3 | 1575 | Separating width from normalization still changes the code. The deleted body has no confirmed data source. |
| [`func_1507C3E0`](../../../src/game/actors/actor_size.c#L40) | NOTE | 8 | 10244 | Removing the whole speculative debug section changes allocation even with the stack declarations retained. |
| [`func_1507E2B0`](../../../src/game/actors/actor_expressions.c#L10) | R17, NOTE | 4 | 235 | One frame as the default blink interval still changes the register holding 1 at `0x1507E340`. |
| [`func_150918EC`](../../../src/game/ui/hud_gauges_timer_and_radar.c#L892) | R17, NOTE | 9 | 60 | Removing only the initial HUD guard changes the code. Naming the texture or line separately leaves the same score. |
| [`func_15099C14`](../../../src/game/events/event_actor.c#L1078) | NOTE | 8 | 55 | The bound and id share a slot in three builds. A separate range in the distance calculation still changes allocation. |
| [`func_1509D180`](../../../src/game/events/event_effect.c#L56) | R17 | 7 | 316 | Without the empty test the owner move follows the stack stores even with a register declaration. |
| [`func_150A7CB0`](../../../src/game/math/matrix_scale.c#L33) | R17 | 2 | 60 | The final zero store moves out of the return delay slot. The callers also pass three floats where the definition takes words. |
| [`func_150C73E0`](../../../src/game/effects/lighting/attachment_light_brightness.c#L12) | R17 | 6 | 615 | Interpolation from the quarter-intensity endpoint still changes the second path. |
| [`func_150ED748`](../../../src/game/actors/tank_controls_and_immune_states.c#L170) | NOTE | 3 | 330 | Separating the aiming values changes allocation. The snapshot test remains unexplained. |
| [`func_1510D0EC`](../../../src/game/system/flat_asset_cache_and_tint.c#L186) | R17, NOTE | 15 | 35 | The real 0x3F request test has the same register difference as an aligned read length. |
| [`func_1510D404`](../../../src/game/system/flat_asset_cache_and_tint.c#L289) | R17, NOTE | 7 | 661 | Capturing only the new upper bound changes the result even with the sentinel check. |
| [`func_1510E950`](../../../src/game/collision/ground_queries_and_spatial_tree.c#L102) | R17, NOTE | 7 | 1633 | Using the free word for the upper bound changes the generated code, as does keeping the scale there. |
| [`func_15110CFC`](../../../src/game/rendering/sky_render.c#L323) | Matched | 9 | 0 | Advance the loop on an out-of-range row after loading the image and before writing vertices. |
| [`func_15114A1C`](../../../src/game/placed_objects/placed_object_update_and_draw.c#L805) | R17, NOTE | 2 | 2537 | Freeing and clearing through a vertex slot still changes the code on the two paths. |
| [`func_1511B51C`](../../../src/game/placed_objects/placed_object_mesh_and_sway.c#L217) | Matched | 17 | 0 | Separate the stationary path and the acceleration path. Keep the stop test in the bounce path. |
| [`func_15120158`](../../../src/game/camera/camera_aim.c#L275) | NOTE | 11 | 2349 | Keeping the yaw comparison within the mode branch still changes the shared exit at `0x15120570`. |
| [`func_15122440`](../../../src/game/camera/camera_swim_and_follow.c#L29) | NOTE | 2 | 2161 | Scoping the yaw calculation separately did not recover the ECTS guard. The [restored branch](pending_functions_20270101.md#swim-camera-yaw-in-func_15122440) was accepted on 2027-01-01. |
| [`func_15135480`](../../../src/game/effects/blood.c#L791) | Matched | 44 | 0 | Binding the removal record only for event zero gives the correct loads and comparison without the test. |
| [`func_15145740`](../../../src/game/effects/ground_effects_and_render_helpers.c#L1993) | NOTE | 4 | 3780 | Moving the signed pitch conversion out of the test still changes the code. |
| [`func_15154D80`](../../../src/game/effects/screen/screen_effects.c#L67) | R17, NOTE | 23 | 40 | Keeping the gradients in the visible arm leaves width and height tied at priority 0.75. Their registers still swap. |
| [`func_1515D914`](../../../src/game/rendering/lights_and_zone_actions.c#L162) | R17, NOTE | 6 | 235 | Separate channel levels change allocation. Removing the two guards and simplifying dispatch together scores 850. |
| [`func_15168118`](../../../src/game/effects/effect_dispatch_and_lifetime.c#L527) | NOTE | 23 | 0 | The unused lookup now selects the current frame. The compiler deletes the lookup, so it needed a ruling, given on 2026-12-28. |
| [`func_1516C934`](../../../src/game/ui/text_boxes.c#L476) | R17, NOTE | 8 | 113 | Scoping the byte lookup after the capacity check restores the float registers. The index and text box still trade `$s2` and `$s3`. The entry test remains. |
| [`func_151700D8`](../../../src/game/effects/particles/particle_emitters_and_sprites.c#L1063) | R17, NOTE | 7 | 1634 | Indexing both endpoints in the interpolation loop still drops the reload and spill at `0x15170334` and `0x15170348`. |
| [`func_151733D8`](../../../src/game/rendering/level_fog.c#L55) | R17, NOTE | 2 | 60 | One return puts the move before `jr` and leaves a nop in its delay slot. A named cursor produces the same result. |
| [`func_1518BD60`](../../../src/game/effects/trails/actor_trail_emitter.c#L45) | R17, NOTE | 11 | 470 | Widening the joint number keeps the link index in `$s4` but moves the copy before the timer branch and uses `$s4` in the position calculation. |
| [`func_1519FE6C`](../../../src/game/effects/trails/wake_trails.c#L565) | R17, NOTE | 5 | 4438 | Reading the texture at the strip boundary preserves the initial three vertices but changes the code. The [twin comparison](pending_functions_20270101.md#texture-wrap-in-func_1519fe6c) supported the ruling on 2027-01-01. |
| [`func_151A1010`](../../../src/game/effects/particles/sparks_and_particle_streams.c#L37) | NOTE | 24 | 50 | Taking the outer scale directly reverses five multiply operands. The unsequenced argument accesses remain. |
| [`func_151AECA0`](../../../src/game/effects/ground/actor_ground_splatter.c#L25) | NOTE | 6 | 7472 | Six vectors with all twenty tests removed grow the frame to `0x178`. The deleted debug path replaced the tests, and the ruling of 2026-12-28 accepted it. |
| [`func_151B7328`](../../../src/game/effects/trails/projectile_and_linked_trails.c#L538) | R17, NOTE | 16 | 15 | Copying into the stored payload pointer changes three instructions at `0x151B73FC`. Initializing the flag also scores 15. |
| [`func_151BB0E0`](../../../src/game/weapons/vehicle_and_projectile_effects.c#L545) | R17, NOTE | 8 | 182 | Treating the two motion states as bits leaves the same swap of `$v1` and `$t0` as a register declaration. |
| [`func_151E3344`](../../../src/game/ui/menu_and_match_flow.c#L2354) | NOTE | 3 | 2238 | A separate selected option changes the ranking of the cursor and index. |
| [`func_8000A420`](../../../src/main/init_A420.c#L17) | R17, NOTE | 8 | 230 | Saturating the gain with two conditional expressions still swaps the denominator and distance registers. |

## Linked addresses and focused scores

On the clean base, `./conker diff` gives 31 zeros, nine scores of 10 and one
score of 30. The ten nonzero scores cover twelve high/low address pairs.
The table gives hexadecimal instruction offsets and equivalent addresses.
All 41 linked spans match the US reference over 87,728 bytes. The nonzero
symbolic scores are included in the probe numbers above.

| Function | High / low | Reference | Linked expression |
|---|---|---|---|
| `func_150379DC` | 624 / 628 | `D_800DD190` | `gEffectLists + 0x340` |
| `func_15040A78` | 20 / 28 | `D_800C68A0` | `D_800C6860 + 0x40` |
| `func_1504CB98` | 1A84 / 1AB8 | `D_800B85A4` | `gActors - 0x13D2C` |
| `func_1505C7D8` | 1F4 / 210 | `D_800CC5FC` | `gActors + 0x32C` |
| `func_1505F298` | 5D4 / 5DC | `D_800CBFA8` | `gActors - 0x328` |
| `func_1507C3E0` | 3EC / 420 | `D_800B85A4` | `gActors - 0x13D2C` |
| `func_150ED748` | DC / 110 | `D_800CC5EC` | `gActors + 0x31C` |
| `func_1510E950` | 77C / 7AC | `D_800CC2D4` | `gActors + 4` |
| `func_1510E950` | 88C / 894 and 920 / 928 | `D_800D330C` | `D_800D3300 + 0xC` |
| `func_1519FE6C` | 18C / 1A8 | `D_80090E0C` | `D_80090B60 + 0x2AC` |
| `func_151E3344` | 7F0 / 7F4 | `D_800E0BE3` | `D_800E0BE0 + 3` |

For the two negative actor indices, combine the high and low parts before
interpreting the addend. An actor is `0x32C` bytes and its id is at `+4`.
Subtracting 100 actors and adding 4 yields `-0x13D2C`.

Two controls show why it matters to inspect the individual instructions.

- In `func_1504CB98` the saved values at `sp+0x60` and `sp+0x58` share
  `sp+0x5C` after removal of both early tests. Four accesses to the first
  slot and two to the second change.
- In `func_1505F298`, simply removing the animation test scores 20. The
  move at `+0xED4` and add at `+0x1014` use
  `$a1` where US uses `$v0`.

To check the spans, use the US sizes from `active_function_sizes`, read each
reference with `rom_span.raw_span` against the verified code image, and locate
the same symbol and start address in the integrated GAME or US executable.
Compare the full span in the executable section, including the last delay slot.
For the independent focused score, pass the two verified spans to
`linked_aliases.comparison_object` separately and run `diff.run_required_asm_diff`
on the pair with the registered byte count. The native objdiff report checks
the full code and data totals separately.

## Verification

The checks used US at `1f7f6b923517` with the edits above. No shared
dependencies, checker rules or build flags changed.

- `./conker verify-batch --full-tests` returned `BATCH_COMPLETE` for the
  original 41 and the direct caller `func_1502BAD0`. The suite ran 4,251
  tests with 44 skips. The US build and all 772 GAME objects passed.
  Progress and whitespace checks passed.
- Independent comparisons against the US image covered all 336 registered
  functions in the nine edited C files. All 143,696 bytes matched.
- `./conker rules --findings` on those nine files went from 314 to 319 of
  336 functions passing. It still reports 16 pre-existing R2 findings in
  12 other functions. Only the full scan can verify that a type and global
  are [private to one unit](../../code-rules.md#externs-with-a-private-type-r2).
  That scan reports zero R2 findings and supplies the totals at the top.
- `./conker build --assets` reproduced the US ROM. The fresh native report
  (`./conker objdiff report --fresh`) encoded all 12,825 assets again and
  reported zero compile errors. All 2,246,328 code bytes and all 65,120,512
  data bytes matched. The separate complete data count remained at
  65,116,368 bytes (99.994%).
