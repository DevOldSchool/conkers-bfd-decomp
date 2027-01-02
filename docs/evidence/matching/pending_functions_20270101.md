# US source review, 2027-01-01

## Matrix command in func_15040A78

The [US walker](../../../src/game/rendering/display_list_checker.c) dispatches commands inside
a selected range. ECTS tests the same range flag in the matrix case.
The [earlier comparison](pending_functions_20261226.md#the-matrix-case-in-func_15040a78)
identifies the flag, its writes and the switch entries in all three builds.

The [maintainer ruling](../../code-rules.md#ruling-of-2027-01-01) accepts
the empty `if (active)` for `G_MTX`. At ECTS `0x1503CAB0`, a branch on
`$t0` has a `nop` delay slot. Taken and fallthrough paths both reach
`0x1503CAB8`. The check at `0x1503CAC0` belongs to `G_MOVEMEM`, a separate
command. US advances directly at `0x15040C88`. Without the empty test,
`active` and the unmapped segment sentinel swap `$a2` and `$t0` (probe 725).
The linked US function agrees with the ROM across all 148 words.
The ECTS comparison supports the reconstruction. Since US omits the
test, the empty block remains `MATCH-PENDING` under R17.

### Reproducing the ECTS comparison

Use the [beta index](../../beta-evidence.md) and a private `./conker probe
func_15040A78 --unit --asm` variant. Start with the US body and make these
changes only for the comparison.

1. In `G_DL`, always do the address conversion. Omit the unmapped-segment
   test and its fallback. Reuse `segment` for `G_VTX` and remove
   `vtxSegment`. This puts the segment shift at `0x1503CA08` in `$a1`.
2. After `Vtx *vtx`, declare `u32 matrixAddress`, `u32 matrixSegment` and
   `Mtx *matrix`, in order. Inside the `G_MTX` test, repeat the vertex
   address conversion with those locals, ending in `matrix = (Mtx *) matrixAddress;`.
   Both SDK `gSPMatrix` and `gSPForceMatrix` take an address in word one.
3. Before advancing `G_MOVEMEM`, test `active`. In that block, declare
   `u32 index` and set it to `cmd->words.w0 & 0xFF`. Leave the
   `index == G_MV_LIGHT` arm empty. In the `else if (index == G_MV_MATRIX)`
   arm declare a separate `u32` address, `u32` segment and `Mtx *` in that
   order. Repeat the matrix conversion and end with the same empty loop
   as `G_VTX`, using the bound 8.

The object has six HI16/LO16 pairs in the function. Resolve the segment
table to `0x800AE4D0`, the callback table to `0x8006A680` and the switch
table to `0x80080040`, retaining the 64-byte addend on the segment end.
Every word of the 0x270-byte span at ECTS `0x1503C8B8` then agrees,
including the 0xD0 frame. The six table entries for opcodes 0xDA through
0xDF also agree after relocating them relative to the function start.

Removing just the matrix conversion and its three locals from `G_MTX`
leaves the C condition but loses the branch and its delay slot. The
result is 0x268 bytes with a 0xC0 frame. In the matching reconstruction,
IDO emits the conversion before assembly and the assembler drops it.
The address calculations are an inference. Only the ECTS flag test and
its position are directly visible, and the US source keeps no speculative
matrix loads.

## Deferred decode in func_1510D0EC

ECTS has the producer for the two-word `FlatAssetPendingDecode` record
that the [US release scan](../../../src/game/system/flat_asset_cache_and_tint.c) still reads.
The ECTS loader at `0x150FF4D4` distinguishes a request for state 0x3F
from an ordinary load. The result of the comparison at `0x150FF578`
goes to `sp+0x30`. It is both the final argument to the ROM read
(`0x150FF610`) and the decode decision (`0x150FF65C`).

* An immediate load decodes the buffer plus the parity offset, then
  frees the buffer.
* A deferred load stores the buffer and the offset in the destination
  at `0x150FF694` and `0x150FF698`. It sets state bit 0x40. The scan
  at `0x150FF7E0` reads these words at offsets 0 and 4, decodes into
  the same destination, frees the input and clears the bit. Compare
  the US calls at `0x1510D578` and `0x1510D580`.

A private ECTS reconstruction matches all 159 instructions outside the
25 ELF relocation fields. Use the four-argument allocator, an upper
bound of 0x20ED and no scan bounds or tick update. Declare the DMA size,
current resource size, ROM pointer, aligned ROM address, typed destination,
byte offset, buffer, blocking flag and result, in that order. Load the
result before updating the state. The same size local takes the packed
length and then the decoded length, including the optional output write.
Replacing the ROM pointer local with a separate decoded length preserves
the 0x50 frame but changes seven instructions. In particular the packed
length stays in `$a1` across the ROM address call instead of spilling
from `$v0` and reloading into `$a0`.

US passes 1 at `0x1510D260` and decodes unconditionally. Restoring the
deferred arm with a constant blocking policy leaves five register
differences in the packed size. The ECTS descriptor is independently
supported. The US test on the workspace is still unexplained.

## Swim camera yaw in func_15122440

The [US swim camera](../../../src/game/camera/camera_swim_and_follow.c) always uses the
current yaw. The [ruling](../../code-rules.md#ruling-of-2027-01-01)
accepts both branches from ECTS with a leading `1 ||`. The constant
short-circuits all three tests. A plain `if (1)` with the same update
and no `else` also scores 0 in a US whole-unit probe. The other function
in the unit is unchanged. US shows none of the three tests or the
`else` arm. The way the lock was disabled is inferred. US does show the
offset product in `$f12` at `0x15122670` and the yaw store at
`0x151226A0`. Removing the block changed the US schedule (score 1623).

ECTS `0x151141D8` tests the halfword at camera offset 0x290. The writer
starting at `0x15116EDC` compares the actor position with the saved
position, accounts for movement mode 0x100 and writes one at
`0x15116F54` or zero at `0x15116F38` and `0x15116F60`. Compare the
writes to `actorMoved` at offset 0x298 in US `camera_follow_actor`
(`0x151261B0`, `0x15126194`, `0x151261C0`).

If stationary, ECTS checks button 0x10 through camera offset 0x364
and then byte 0xFE of the actor at 0x3C8. Any true test selects the
calls at `0x15114208` and `0x15114214` and stores the yaw at offset
0x3D4 in the delay slot at `0x15114224`. Otherwise both calls
(`0x15114228`, `0x15114234`) read the saved yaw. US calls the field
`swimLockedYaw` at offset 0x3DC.

### Reproducing the camera comparison

Use a private whole-unit probe of `func_15122440` and the ECTS GAME
image. Start with the restored source and remove the leading `1 ||`.

1. Declare `f32 sinPitch` after `pitch`. Only clamp pitch when
   `actor->unk102` is set, to ±40 degrees. Omit the half scale, the
   ±88 clamp and the pitch history. Take the initial horizontal distance
   from `targetDistance` unconditionally. Save `sinf(pitch)` in
   `sinPitch` before multiplying by that distance.
2. Keep `speed = 1.0f`, pass 2.2f directly to each spring and omit all
   rate and speed adjustments. Compare the full position-to-look-at
   length directly with the length of the target distance and target
   height pair. Omit the outer button and actor guard. Declare the
   direction vector inside the shorter-distance arm and use
   `targetDistance` in place of 120. End after setting `yawOffset`.
3. Map the referenced camera fields from US 0x298 through 0x5F0 to
   offsets eight bytes lower. Keep `snapUpdates` at 0x23C and subtract
   0x24 for `timeStep` and `pitchOverride`. Map actor bytes 0x102 and
   0x1CA to 0xFE and 0x1C2. This accounts for 60 changed operands.
4. Resolve the vector to `0x800705D0` and the eight literals to
   `0x80089E20` through `0x80089E3C`. Check the values against the
   data image. Resolve the 12 calls using these targets.

| Callee | ECTS address |
|---|---|
| `camera_update_floor` | `0x1511A8C0` |
| `camera_update_relative_yaw` | `0x15114AEC` |
| `cosf` | `0x15044C80` |
| `sinf` | `0x15044DE0` |
| `math_spring_to_target` | `0x15046630` |
| `vector_get_direction` | `0x1504626C` |

After resolving all 30 relocation fields and mapping the member
operands, all 285 instructions from `0x15114040` through `0x151144B0`
agree. The remaining three words in the indexed span are zero padding.

## Texture wrap in func_1519FE6C

The [wake](../../../src/game/effects/trails/wake_trails.c) and
[missile smoke](../../../src/game/weapons/missile_smoke_and_exhaust.c)
renderers walk backward around a ring of points. Both draw a row, save
the old index, step to the previous point with wraparound and check
the old index against the tail before loading another row.

| US instruction | Wake `0x1519FE6C` | Missile smoke `0x151A3BE4` |
|---|---|---|
| Save the index from `$t0` in `$a0` (+0x8CC) | `0x151A0738` | `0x151A44B0` |
| Decrement it (+0x8D0) | `0x151A073C` | `0x151A44B4` |
| Compare the old index with the tail (+0x8E8) | `0x151A0754` | `0x151A44CC` |
| Carry the next S into the current S | No surviving copy | `0x151A44E0` |
| Read S for the new point | `0x151A07C0` | `0x151A4524` |

In missile smoke, `0x151A41F4` and `0x151A4200` copy the old and new
coordinates into `$a1` and `$a0`. The signed less-than at `0x151A4214`
feeds the branch at `0x151A4444`. When the texture wraps, the renderer
duplicates two vertices and adjusts S by 0x4000. When the tail has
not been reached, `andi $t3,$t1,0xFF` carries the next byte into the old
one before the new texture value replaces `$t1`. The same compare and
branch pattern occurs in [pipe streams](../../../src/game/effects/liquids/pipe_stream.c)
(`0x150B4CEC`, `0x150B4F28`), [flame jets](../../../src/game/effects/characterflamethrower.c)
(`0x1519775C`, `0x151978E0`) and [joint trails](../../../src/game/effects/trails/joint_trails.c)
(`0x1519DF20`, `0x1519E094`).

Wake writes raw signed halfwords for three vertices per row. Compare
the first S stores from `$t2` at `0x151A03B0`, `0x151A043C` and
`0x151A04B4` with those from `$a3` at `0x151A0560`, `0x151A05EC`
and `0x151A0680`. The last triangle leads straight to the index update.
The halfword load of the next S survives, but the comparison and the
copy do not. Removing the test changes the register assignment. Removing
the copy changes the choice of temporary at `0x151A07A8`. The
[maintainer ruling](../../code-rules.md#ruling-of-2027-01-01) accepts the
test and copy as inferences from these twins. The test runs in the twin
only, so the wake renderer remains `MATCH-PENDING` under R17. It has
no vertex duplication or 0x4000 adjustment.

## Effect selection in func_150379DC

The [selector](../../../src/game/actors/actor_look_targets.c) distinguishes an actor
(state 1), a level point (2) and an effect (3). After a successful
effect test it sets `$s7` to 3. That also supersedes any earlier
selection. The last two comparisons still test only 1 and 2.

| Build | Selector | Set state 3 | Branch after point call | Target index stub |
|---|---|---|---|---|
| US | `0x150379DC` | `0x15037FD8` | `0x15038074` | `0x1507E9E8` |
| Debug | `0x150371C4` | `0x150377B8` | `0x15037854` | `0x1507E29C` |
| ECTS | `0x150338EC` | `0x15033EE0` | `0x15033F7C` | `0x15079A4C` |

In each case, the last call in the state 2 arm goes to a four-word
stub that saves its two arguments and returns. The branch skips a
reload of `$ra` from `sp+0x84`. The delay slot does that same reload.
The extra branch is evidence for a further arm. It cannot identify
the deleted comparison by itself.

To reproduce the debug control, start from the US body in a private
`./conker probe func_150379DC --unit --asm` variant. Use a 0x328 actor
stride, change the last entry in the eight-element local list and the
corresponding effect comparison from 72 to 73, and traverse each list
with a `while` loop. Save `EffectLink *next = node->next;` inside each
iteration before testing the effect and finish the iteration with
`node = next;`. Moving the temporary to the outer scope changes the
branch delay slot. Compare the list at debug `0x8005CA60` with ECTS
`0x8006A598`.

Account for six layout differences at byte offsets from the start.
The camera pointer displacement at +0xB8 is four bytes smaller, the
four camera member offsets at +0xD4, +0xE0, +0xEC and +0xF4 are twelve
bytes smaller and the effect-list stride at +0x624 is 0x19C. Its
two-row end addend is 0x338. Resolve the 46 relocation fields, checking
repeated destinations and comparing the literals and list contents.
The data and read-only data bases for the unit are `0x8005CA00` and
`0x80070EE8`, and the effect lists start at `0x800BD870`. All 439
words then agree.

Removing only the empty arm gives 437 words. The branch at +0x690 and
its delay slot at +0x694 disappear. Exactly eight earlier branches
shorten by eight bytes, at +0x80, +0x94, +0x110, +0x12C, +0x220,
+0x64C, +0x658 and +0x680. Everything else in the two unlinked function
bodies agrees. The [2027-01-02 ruling](../../code-rules.md#ruling-of-2027-01-02)
accepts this empty arm. Comparing against state 3 is inferred from the
effect selection. No surviving instruction tests that value here.

## Previous path direction in func_15077508

In the [node chooser](../../../src/game/actors/actor_script_commands.c), the US shift
at `0x15077664` uses `$t9`. The previous-node byte is loaded at
`0x15077674` and compared with 0xFF at `0x15077684`. After the delay
slot both paths reach the same instruction. The next new temporary
is `$t7` at `0x150776A8`. Debug `0x15077178` and ECTS `0x1507281C`
have the same 250-word length as US `0x15077508` and the same
instruction upper halves throughout.

Run `./conker ugen-trace show func_15077508 --frees`. Between the
branch and the next temporary the pre-assembly trace explains all
seven skipped registers. Records 79–80 shift the previous index by
four into `$t0` and form its address in `$v0`. Records 81–83 load
signed halfwords at offset 0 into `$t1` and `$t2` and subtract into
`$t3`. Records 86–88 repeat that at offset 4 with `$t4` through
`$t6`. The trace includes the length calculation through `sqrt.s`.
It already lacks the divisions and the zero assignments. Even the
square root is gone after assembly. The register gap supports two
coordinate differences but cannot prove normalization or its guard.

The later offset block has four live floats. In all three builds
the shift at +0x290 follows the path-node store at +0x288. The branch at
+0x2F4 has a `nop` slot and the call to the random generator preserves
length, Z delta, X delta and width at `sp+0x40`, `+0x44`, `+0x48`
and `+0x4C`. ECTS still uses those four offsets even though its frame
is 0x98 instead of 0x88. The same function tests the later length
against 1. Using that threshold for the earlier calculation, with
either two divisions or a reciprocal and two multiplies and no short
edge assignments, gives a 0x90 US frame and a score of 5388.

On 2027-01-02 the maintainer kept this function pending until there
is evidence for normalization. No change was made to either block.

## Floor selection in func_1510E950

Both earlier builds remember whether an accepted floor was below a
limit. Debug initializes the flag at `0x15115190`, forms the limit
at `0x151155FC` and tests it after accepting a surface at
`0x151156FC`. ECTS has the corresponding operations at `0x15100A9C`,
`0x15100F6C` and `0x15101134`. This is separate from choosing the
highest candidate.

In [US](../../../src/game/collision/ground_queries_and_spatial_tree.c) the height ranking changed.
Keeping just the old flag update after the normal check, using
`height < referenceY + margin`, gives `referenceY` the right register
but loses the shared margin load at `0x1510EEDC` (probe 1023).
Computing the upper bound before ranking and testing it after the
normal check grows the frame from 0x148 to 0x150 (1934). Neither
comparison establishes the deleted gap test. Keep it pending.

## Heading update in func_1504BE2C

The [movement routine](../../../src/game/actors/actor_and_player_updates.c) reads a cycle byte
at extension offset 0x0B, multiplies it by 2π/256 and calls `math_sin`.
US writes the current heading to the angle at 0x10 on the path through
`0x1504BF20`. After the call it advances the cycle by two. The returned
sine is unused. The first save of the heading pointer at `0x1504BE98`
has a matching load at `0x1504BEA8`. The second save, in the delay slot
of the sine call, has no matching load.

| Build | Movement routine | Second save to sp+0x2C | Sine in the bitten path | Angle store in that path |
|---|---|---|---|---|
| US | `0x1504BE2C` | `0x1504BF2C` | `0x1504D8C4` | `0x1504D8F8` |
| Debug | `0x1504C9B8` | `0x1504CAB8` | `0x1504E4E0` | `0x1504E514` |
| ECTS | `0x15048D74` | `0x15048E74` | `0x1504B290` | `0x1504B2C4` |

In all three builds, the [caller's bitten path](../../../src/game/players/player_movement_and_slopes.c)
uses a different phase source, the low byte of 12 times the update
counter. It calls the same sine routine with the same radians per step,
multiplies the result by 10240, increments the cycle byte by 16 and
writes a truncated swing to the angle halfword. In
[`actor_move`](../../../src/game/actors/actor_movement_combat_and_animation.c), `0x15059CEC` skips the
addition when the bitten timer is nonpositive. The load, addition and
halfword stores at `0x15059CF4` through `0x15059D04` apply the swing.

The [2027-01-02 ruling](../../code-rules.md#ruling-of-2027-01-02)
accepts the caller's signed swing inside the disabled heading update.
Both multiplying before the disabled arm and writing
`*heading += (s16)(sway * 10240.0f);` inside it give a zero US probe
score. Keeping the old `*heading += sway;` inside the disabled arm also
scores 0. All three forms leave the other 15 functions unchanged.
The US bytes cannot distinguish the unscaled update from the signed
swing. The scale and cast come from the bitten path. The extra save
supports a use of the pointer across the call. No build establishes the
drunk amplitude, the write or the way the update was disabled.

## Edge index in func_151700D8

The [square emitter](../../../src/game/effects/particles/particle_emitters_and_sprites.c) walks four edges,
emitting one particle per inner iteration. The loop reloads the edge
index into `$a1` and stores it back unchanged. Only four floating-point
instructions separate the load from the store. Later, `mfc1` overwrites
`$a1` for the Y argument at US `0x151703DC`. The inner branch at
`0x1517049C` returns to `0x1517031C`. On exit `0x151704A4` takes the
next edge index from a different slot at `sp+0x104`.

| Build | Function | Save at sp+0x18C | Reload | Store back |
|---|---|---|---|---|
| US | `0x151700D8` | `0x15170310` | `0x15170334` | `0x15170348` |
| Debug | `0x15173F40` | `0x15174178` | `0x1517419C` | `0x151741B0` |
| ECTS | `0x1515F0A0` | `0x1515F2D8` | `0x1515F2FC` | `0x1515F310` |

Run `./conker ugen-trace show func_151700D8 --frees`. The branch is
already absent. Records 116, 117 and 136 are the three accesses, 151
overwrites the register and 211 loads the successor. Remove just the
empty `if (i)` in a private variant. The three literal accesses disappear
and the final instruction count falls from 266 to 261.

For a comparison, scan the registered US GAME spans and the two beta
GAME indexes. Look for `lw` followed by `sw` to the same displacement
off `$sp`, using the same GPR other than zero, `$sp` or `$ra`. Stop on
control transfer or a possible mention of the register. Count both
integer operand fields conservatively, plus the destination for SPECIAL
instructions. Skip floating-point arithmetic and consider only the
address base for FP loads and stores. Among 5,237 US, 5,647 debug and
5,130 ECTS spans this finds 49, 58 and 47 pairs respectively. Restrict
the accesses at the exact stack displacement over the entire span to
`sw`, `lw`, `sw` with that register. Just the function above remains in
each image. This checks direct stack accesses only. It supports a
deleted use of the current index, without identifying the condition.
The [2027-01-02 ruling](../../code-rules.md#ruling-of-2027-01-02)
accepts the existing `if (i)` on this evidence.

## EEPROM results in func_1500707C

The [erase operation](../../../src/game/system/save_slots_and_settings.c) writes blocks
`4 + 16*i` and `5 + 16*i` unconditionally on a slot match.
`0x1500711C` copies the first result into `$s1`. The only other references
to that register in the function save and restore it. The
[paced writer](../../../src/game/system/eeprom_write_request.c) really
tests for a nonzero error. The erase loop has no surviving error branch.

Compare `./conker ugen-trace show func_1500707C --frees` and
`./conker uopt-listing show func_1500707C` with private variants.

* The existing code assigns the first result to a second local and then
  compares equal values. UGEN record 26 captures the return value in
  `$s1`. After the second call, record 31 copies `$s1` into `$v1`. Only
  the first copy survives assembly.
* Assign the second return value to the second local instead. Testing
  the two results for inequality or testing their bitwise OR after
  the join both change record 31 to read `$v0`. Record 26 still exists
  before assembly, but the assembled code loses just that capture (210).
* Keep a first-result local and set a separate error word to the OR of
  both results inside the slot arm. Test the word for nonzero at the
  join. UGEN now reads the first result after the second call. All
  instructions survive in the right order, but five register choices
  differ (35). UOPT ranks the first result at 10, just below the slot
  pointer at 10.333. With a single accumulator initialized to zero
  per iteration, the score is 55. Its priority is 25, above the loop
  index at 20.5. Initializing only on the skipped path or indexing the
  slot table directly leaves the priority at 25 (500 and 310).

The capture is explained at the register level. It does not establish
a comparison of the first result with itself or identify any error
handling. None of these variants is a source clearance.

## Size calculation in func_1507C3E0

The [actor size routine](../../../src/game/actors/actor_size.c) preserves
the return address and saves all three output pointers across a region
with no surviving call. In each build an unconditional branch has
the instruction immediately after its delay slot as its destination.

| Build | Entry | Frame | Initial zero float stores | Branch |
|---|---|---|---|---|
| US | `0x1507C3E0` | 0xA0 | `sp+0x64` at `0x1507C404` | `0x1507C85C` |
| Debug | `0x1507BE10` | 0x98 | `sp+0x60` and `sp+0x5C` at `0x1507BE30` and `0x1507BE34` | `0x1507C2D4` |
| ECTS | `0x15077A00` | 0xA0 | None | `0x15077D88` |

Debug drops the save of `$f20`. ECTS keeps it and the same frame size
as US, even without the initialized float. Neither earlier body shows
the proposed corner array, calls or loop. The varying number of stores
rules out using the frame size alone to reconstruct this section.

## Limits of this pass

At the start of the review, 33 US functions matched in bytes but had
open source findings. The [December rulings](../../code-rules.md#ruling-of-2026-12-28)
cover `func_15099C14`, `func_15168118` and `func_151AECA0`.
The table records the 27 cases listed as open on January 1. The
[January 2 ruling](../../code-rules.md#ruling-of-2027-01-02) accepted
the effect arm, disabled swing and edge test.

The swim camera also passes. The matrix walker and wake trail remain
pending because the empty tests only run in another build or function.
That leaves 26 of the original 33 pending. Use `./conker rules --pending`
for the current list. For earlier controls
see the [whole-unit comparisons](pending_functions_20261226.md#whole-unit-comparisons)
and the [December source repairs](pending_functions_20261227.md).

| US function | Evidence limit |
|---|---|
| [1500707C](#eeprom-results-in-func_1500707c) | The first result survives the second write, but no consumer survives. |
| [150379DC](#effect-selection-in-func_150379dc) | The branch and repeated return-address load survive. The last state comparison is inferred. |
| [1504BE2C](#heading-update-in-func_1504be2c) | A live swing exists for the bitten path. Its magnitude on the drunk path is unknown. |
| 1504CB98 | At `0x1504E098` the camera yaw address is in `$a2`. An explicit pointer for the three reads grows the frame from 0x1C0 to 0x1C8 (5401). The eight tests have no independent support. |
| 1505C7D8 | ECTS `0x1505B28C` changes the frame and omits the US hit-position writes. Overlapping register uses alone do not fix the identities of the distance, angle and height locals. |
| [15077508](#previous-path-direction-in-func_15077508) | The previous-node differences explain seven skipped temporaries. The divisions and zero-length guard are still inferred. |
| [1507C3E0](#size-calculation-in-func_1507c3e0) | No live version of the disabled section. |
| 1507E2B0 | The one-tick store at `0x1507E3AC` accounts for the unsigned 1. The early load does not identify another timer test. |
| 150918EC | A copy at `0x15091BE4` and a bar address at `0x15092754` constrain order. Neither establishes a guard or resolves the two reused locals. |
| 1509D180 | Case 24 moves the owner before six argument stores. The callee checks for a null owner. None of the three callers at the corresponding sites tests it. |
| 150A7CB0 | A straight return moves the last store out of the delay slot. The float arguments at the call sites also disagree with the definition. |
| 150ED748 | All three builds multiply by 1. The spill at US `sp+0x130` preserves the braking test, without establishing reuse for the animation or the later float pairs. |
| [1510D0EC](#deferred-decode-in-func_1510d0ec) | The ECTS deferred load is real. The nearest restored US form still changes five packed-size registers (35). |
| 1510D404 | Keeping the upper bound in a new local changes the frame. Without the sentinel test, UOPT retains the exclusive end instead of spilling it to `sp+0x40`. |
| [1510E950](#floor-selection-in-func_1510e950) | Restoring the old accepted-floor flag changes the shared margin load. |
| 15114A1C | US saves and restores `$s3` without a body use. This does not identify the four tests of index 5. |
| 15145740 | The degree store and reload at `0x1514581C` and `0x15145820` do not identify the condition that created them. |
| 15154D80 | The order of the width and height loads does not imply an unsigned comparison with zero. |
| 1515D914 | With both guards removed, only the scheduling of `flags & 4` and a loop initialization differs (120). The bit is computed even for a light that bypasses the distance test. |
| 1516C934 | The owner copy and line-feed constant survive. Neither shows an entry null test. |
| [151700D8](#edge-index-in-func_151700d8) | A unique direct stack access sequence supports an extra use of the index. The predicate is unknown. |
| 151733D8 | In the single-return control the outer scope-end marker precedes the return in the generated assembly and the delay slot stays empty. No second return is visible. |
| 1518BD60 | The promoted index already feeds the byte store at `0x1518C018`. There is no independent zero test. |
| [151A1010](pending_functions_20261227.md#four-unsequenced-accesses) | IDO assigns the raw conversions and the narrowed results to separate registers. The argument reads and writes remain unsequenced in C. |
| [151B7328](pending_functions_20261226.md#c-semantics-to-review) | The uninitialized flag occupies `$v1` before assembly and forces the state reload into `$a3`. Splitting header and payload pointers grows the frame to 0x108 (398). |
| 151E3344 | Recomputed indices, saved menu variables and an integer zero converted to float do not establish how the option and marker widths were written. |
| 8000A420 | The denominator and distance still exchange registers when the deleted test is removed. The live pan calculation supplies no earlier use of the denominator. |
