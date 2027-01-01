# US source review, 2027-01-01

## Matrix command in func_15040A78

The [US walker](../../../src/game/game_6D800.c) dispatches commands inside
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
that the [US release scan](../../../src/game/game_139FC0.c) still reads.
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

The [US swim camera](../../../src/game/game_14F8F0.c) always uses the
current yaw. The [ruling](../../code-rules.md#ruling-of-2027-01-01)
accepts both branches from ECTS with a leading `1 ||`. The constant
short-circuits all three tests. This spelling is inferred. US shows
neither a check nor a read from the saved yaw here. It does show the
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

The [wake](../../../src/game/game_1CC440.c) and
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
test and copy as inferences from these twins. The wake renderer has no
vertex duplication or 0x4000 adjustment.
