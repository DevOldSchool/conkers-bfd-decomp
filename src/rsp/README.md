# Conker US RSP source

`rspboot.s` and `asp.s` derive from `src/rsp/` in
[n64decomp/perfect_dark](https://github.com/n64decomp/perfect_dark/tree/169ed48bdcbfb3b568b028bd5bebb27680073514/src/rsp),
revision `169ed48bdcbfb3b568b028bd5bebb27680073514`. The upstream MIT notice is
retained in `LICENSE`. Original source annotations containing Perfect Dark ROM
addresses and instruction words have been removed; instructions remain symbolic
RSP assembly. Local `.L040...` labels retain their upstream identities, not
claims about Conker addresses. `rspboot.s` is otherwise unchanged.

Build with `./conker rsp`. armips v0.11.0 is pinned to commit
`156f78f6bccfc07498578ac491ce7fe2a1e807a6` in `toolchain/tools.lock.json`.
`toolchain/rsp.Dockerfile` adds it to the digest-pinned CPU toolchain without
changing IDO. The assembler build explicitly includes `<limits>` for GCC 13
compatibility; its upstream source is unchanged. The child-image cache key includes the base image ID, recipe and
assembler revision. Assembler output has no ROM input. The build verifies the
owned ROM SHA-1, the independently reviewed range MD5s, exact byte equality,
and complete output ownership before atomically replacing `librsp.a`.

## Graphics microcode

The [US manifest](../../config/rsp/us.json) selects eight combinations of
three switches. Each armips invocation assembles one program and writes its
text, initialized data and symbol map to `build/rsp/us/`.

| Source | Role |
| --- | --- |
| [`gfx.s`](gfx.s) | Register conventions, DMEM layout, startup, command dispatch and RDP output |
| [`gfx/clip.inc`](gfx/clip.inc) | Clip polygons against six planes and emit a triangle fan |
| [`gfx/vertices.inc`](gfx/vertices.inc) | Transform, project and cache pairs of vertices |
| [`gfx/tri4.inc`](gfx/tri4.inc) | Unpack four triangles from a single command |
| [`gfx/triangle.inc`](gfx/triangle.inc) | Cull faces, sort edges and calculate RDP gradients |
| [`gfx/task.inc`](gfx/task.inc) | DMA, task exit, display lists, matrix operations and state changes |
| [`gfx/lighting.inc`](gfx/lighting.inc) | Transform lamp axes, accumulate point lighting and generate texture coordinates |

The graphics instructions and data are reconstructed from the retail US ROM.
Local labels describe the observed roles of routines and memory locations.
The comparison below uses
[Mr-Wiseguy’s F3DEX2 reconstruction](https://github.com/Mr-Wiseguy/f3dex2/tree/bd31393fd02b89e024b043c8c50c9a5a10143fb6)
([CC0](https://github.com/Mr-Wiseguy/f3dex2/blob/bd31393fd02b89e024b043c8c50c9a5a10143fb6/LICENSE)).

### Reading the source

An armips `::` separates consecutive instructions in issue order. A
branch still executes its delay slot, including when the slot begins a
second entry point. Register aliases describe a value during its live
range and may share a physical register across phases. For example,
`cursorLamp` walks backwards in 48-byte steps and uses the same base as
`effectBase`. Adding `lampBias` gives the actual record address.

The `drawFour` routine feeds byte offsets to `indexFace`, which resolves
them through `pointPointers`. Clipped triangles rejoin at `setupFace`
with addresses already resolved. The lighting window returns to
`dividePair` so both shading paths share projection and storage.

### US loader mapping

[`microcode_load`](../game/cutscenes/cutscene_tracks.c) selects primary and alternate rows
from the eight entries in `gGraphicsMicrocodeRanges` at `0x80084078`. Each
entry holds text and data offsets relative to `gGraphicsMicrocodeRomBase`
(ROM `0x2D4B0`).
The following ranges are end-exclusive and in storage order.
Each data image is 1,728 bytes. The first column is the runtime table index.

| Row | Program | Text | Data |
| ---: | --- | --- | --- |
| 0 | F3DEX.NoN | 31A10–32F20 | 3D910–3DFD0 |
| 2 | F3DEX | 32F20–34430 | 3DFD0–3E690 |
| 1 | F3DEXBS.NoN | 34430–35960 | 3E690–3ED50 |
| 3 | F3DEXBS | 35960–36E90 | 3ED50–3F410 |
| 4 | F3DEXBG.NoN | 36E90–38330 | 3F410–3FAD0 |
| 6 | F3DEXBG | 38330–397D0 | 3FAD0–40190 |
| 5 | F3DEXBGBS.NoN | 397D0–3AC70 | 40190–40850 |
| 7 | F3DEXBGBS | 3AC70–3C110 | 40850–40F10 |

The loader selects row `4 * BG + 2 * (1 - NON) + BS`. The switch names
follow the ID strings. The fixed-width field truncates F3DEXBGBS.NoN to
F3DEXBGBS.No. Within each clipping mode all four text images agree through
offset 0x1187. The rest is the lighting overlay and any stored padding.

### Overlay layout

The boot program loads 0xF80 bytes at IMEM 0x1080. Four descriptors in DMEM
supply the file offset, transfer length minus one and destination. Entry adds
the task's DRAM code address to each file offset. The assembler computes each
descriptor from the labels, including the copy of the clip code already
present in the resident image.

| DMEM | Text offset | IMEM | Bytes | Role |
| --- | --- | --- | --- | --- |
| 500 | F80 | 1000 | 98 | Finish, yield or load another program |
| 508 | 1018 | 1000 | 170 | Display-list and matrix commands |
| 6A8 | 1188 | 12D8 | 388 / 3A0 / 318 | Lighting for F3DEX / F3DEXBS / both BG families |
| 6B0 | 258 | 12D8 | 400 | Restore triangle clipping |

All offsets and lengths in these tables are hexadecimal. The two F3DEXBS
images have eight trailing bytes outside the lighting DMA. The full stored
image is compared, including those bytes. Jump and branch targets use IMEM
addresses. Labels at the same address in different overlays are intentional.

### Rare’s changes to F3DEX2 FIFO 2.08

The [developer commentary](https://www.youtube.com/watch?v=jcIupBUAy98&t=56s)
credits Tony Wong with expanding lighting. The comparison below describes
the shipped code. It cannot identify the author of each change or establish
the exact source revision Rare started from.

**Lighting.** The first 64 instruction slots of overlay 2 retain 50 exact
stock words. The other 14 adjust addresses, the light stride and the width
of the byte count. The new per-vertex loop begins at `shadePair`, IMEM
0x13D8 (file offset 0x1288). The standard program uses directional lights.
Nintendo’s separate 2.08 PL edition supports points, selecting one light at
a time by type and using constant, linear and quadratic attenuation terms.

Conker processes two points for two vertices per iteration. In
[`lights_and_zone_actions.c`](../game/rendering/lights_and_zone_actions.c), `lights_draw_nearest` pads an odd
point count with a black light, then supplies a directional record and
ambient. `light_write_point_light` prepares view-space positions. The RSP
reads range at +12 and position at +32, scales the reciprocal squared
distance by range, clamps the colour contribution and steps back 96 bytes.
MoveWord index 0x10 supplies projection adjustments at `scaleWhole`.

| Switch | Effect |
| --- | --- |
| `BG` clear | MoveMem index 0x0E supplies normal X/Y at `normalXY`. Z comes from vertex byte 7. The vertex retains its colour. Geometry bit 0x00400000 enables extra normal weighting of point contributions. |
| `BG` set | `distanceOnly` overlaps the next pair of loads with the current calculations and skips the directional dot product. |
| `BS` | Modulates ambient by vertex colour before point accumulation. With BG clear and geometry bit 0x00400000 set, modulation still follows accumulation. With BS clear, modulation always follows accumulation. |
| `NON` | Preserves the stock NoN near-plane behaviour. Only two instruction bytes change per pair, in the triangle and CullDL rejection masks. The lighting code stays identical. |

**DMEM.** The vertex cache still holds 32 vertices of 40 bytes each.
The RDP staging buffers retain 176 bytes each beyond the flush threshold
for a maximum-size command. Sizes and counts below are decimal.

| Field | Standard 2.08 | Conker US |
| --- | ---: | ---: |
| Initialised DMEM bytes | 1,056 | 1,728 |
| Light record bytes | 24 | 48 |
| Light count in bytes | 8-bit | 16-bit |
| Main slots excluding ambient and look-at | 7 | 11 |
| Vertex buffer start | 0x420 | 0x6B8 |
| RDP flush threshold in bytes | 344 | 16 |

**TRI4.** Opcodes 0x10–0x1F enter `drawFour` at IMEM 0x1994.
Four opcode bits leave 60 bits for twelve five-bit vertex indices. The
last index crosses the word boundary. Each triangle joins the ordinary
path at `indexFace`. The handler adds 53 instructions (212 bytes).

**Comparison method.** Compare each overlay separately against the
[standard and NoN 2.08 FIFO builds](https://github.com/Mr-Wiseguy/f3dex2/blob/bd31393fd02b89e024b043c8c50c9a5a10143fb6/ucodes_database.mk#L152-L176).
Align the following IMEM ranges before counting differences. Endpoints
are exclusive. Skip the two reserved gaps and compare branch destinations
and DMEM operands at their corresponding labels.

| Shared code | Stock | Conker |
| --- | --- | --- |
| Resident entry through clip interpolation | 1080–1478 | 1080–1478 |
| Clip continuation and vertex path | 1478–17B4 | 1658–1994 |
| TRI2 through ModifyVtx | 17B4–1C8C | 1A68–1F40 |
| Overlay loader and DMA | 1FAC–2000 | 1FAC–2000 |
| Overlay 0 and overlay 1 | 1000–1098 and 1000–1170 | unchanged ranges |

Of the 922 shared instruction slots outside lighting and padding, 822 match
exactly, 91 change only an address, seven adjust RDP staging and two change
vertex colour preparation. The additional TRI4 code occupies space freed
by reducing total resident padding from 800 to 588 bytes.

### Verification

Run `./conker rsp` to compare each program and each data image with the
checksum-validated US ROM. The graphics total is 42,752 text bytes and
13,824 initialized data bytes. Both `./conker build` and
`./conker build --assets` link the 16 graphics members from `librsp.a`.
The independent CPU reference map and the CPU matching totals stay unchanged.
The ROM-backed test in `tests/test_rsp.py` checks the text/data pairs against
the decompressed GAME table, independently of the profile placements.

## Conker audio variant

Overlay 0 loads at IMEM `0x1080`; overlay 1 at `0x1238`. File offsets are
`0x0000:0x0F70` and `0x0F70:0x1930`. Descriptors and dispatch entries are computed
from source labels. Conker differs from Perfect Dark in these reviewed ways:

- Command dispatch decrements the local command count centrally. Handler exits
  no longer repeat that decrement, and some use useful work in the delay slot.
- Buffer addresses use direct command-relative adds; redundant masks are absent.
- MP3ADDY stores only the MP3 address, omitting the extra high-word store.
- The resampler uses two lane-selection vectors with interleaved vector merges.
- The envelope mixer reads both channel flag halfwords and applies separate gain
  vectors before accumulation, instead of the Perfect Dark XOR-only path.
- The MP3 instruction body is unchanged. Four trailing NOPs belong to Conker's
  descriptor-covered `0x9C0` bytes. They follow the final return and delay slot;
  they are verified target instructions, not padding used to hide a code mismatch.

## Audio data ownership

`asp.s` owns the full `0xB50`-byte initialized payload. File layout:

| File range | Contents |
|---|---|
| `0x000:0x010` | Two 8-byte overlay DMA descriptors: file offset, length minus one, IMEM destination |
| `0x010:0x030` | Sixteen command-dispatch halfwords, resolved from overlay 0 labels |
| `0x030:0x0C0` | ADPCM masks, lane offsets, unit vectors, resampler selectors, envelope constants and reserved zero vector |
| `0x0C0:0x2C0` | 64 phases of four signed 16-bit resampling filter coefficients |
| `0x2C0:0x310` | MP3 transform coefficient vectors (overlay 1 DMEM `0x10:0x60`) |
| `0x310:0x330` | MP3 synthesis-window endpoint vector (DMEM `0x60:0x80`) |
| `0x330:0xB50` | MP3 synthesis/dewindow lookup table (DMEM `0x80:0x8A0`) |

The two data overlays both load their initialized bodies at DMEM `0x10`.
`.headersize` expresses their distinct logical addresses. The following `.skip`
declarations describe runtime scratch buffers and task state; they produce no
initialized payload bytes. The MP3 coefficient/window tables retain upstream
values, while overlay descriptors, dispatch addresses and overlay 0 vectors are
Conker-specific. No data bytes are copied from the ROM by the build.

RSP code and initialized data are reported separately from CPU function matching.
The existing CPU progress denominator is preserved, including its historical
cut at `0x292F0`; no RSP bytes are credited to its CPU numerator.
The objdiff report compares the 544 RSP bytes inside that cut with the members
of `librsp.a` built here; see [the report scope](../../docs/objdiff.md).
