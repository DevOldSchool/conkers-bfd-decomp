# US text-icon glyph textures outside the descriptor count byte

Evidence record for the texture family `cpu-glyph-selector`
(`scripts/texture_cpu_glyphs.py`), integrated in round 43. All addresses refer to the original US ROM,
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Runtime resource IDs include
the two empty slots at 1767 and 1768; physical stream ordinals do not.

Eleven flat RZIP entries, **5,130 stored bytes** and 13,312 decoded bytes, are
rebuilt from eleven RGBA16 PNGs. Seven belong to literal descriptors whose
count byte is zero. Four are the fourth frame of arrays whose count byte is
three. The earlier effect and glyph family
([texture reconstruction](us_texture_reconstruction.md), "Effect, literal-image
and glyph descriptors") took its frame list from the count byte and therefore
stopped short of both groups.

## Native evidence

The text renderer `func_150417AC`
(`asm/nonmatchings/game_6EA90/func_150417AC.s`) reads one byte per character.
At `0x15041C10:0x15041C2C` it subtracts `0xA1`, bounds the result below 27
and jumps through the table at `0x80098B14`. Twenty arms, for control bytes
`0xA8` through `0xBB`, load a literal descriptor address into `s2` and a
frame index into `s1`:

| Control bytes | Arm | Frame index in `s1` |
| --- | --- | --- |
| `0xA8`..`0xB0`, `0xB6`..`0xBA` | `lui/addiu s2; b 0x15041E9C; or s1, zero, zero` | constant 0 |
| `0xB2`..`0xB5` | `lhu s1, 0(s7); sra t, s1, 8; andi s1, t, 3` | `(phase >> 8) & 3`: 0..3 |
| `0xBB` | `lhu s1, 0(s7); sra t, s1, 10; andi s1, t, 1` | `(phase >> 10) & 1`: 0..1 |
| `0xB1` | `lhu s1, 0(s7); sra t, s1, 8; div t, 10; mfhi s1` | `(phase >> 8) % 10`: 0..9 |

`s7` is `&D_800CBD4E` (`0x15041958:0x1504195C`). `func_151749F8`
(`src/game/levels/level_scenery_callbacks.c`) adds `D_800BE9E4 << 6` to that unsigned
halfword on every update, so every value of bits 8 and 9 recurs.

After the join at `0x15041E9C` the renderer passes `a1 = s2`
(`0x15041FD0`) and `a2 = s1 << 8` (`0x15041FC0`) to `func_15094F70`
(`0x150420E4`). The draw is gated at `0x15041EFC:0x15041F08`
(`slti at, a0, 0xA8; bnez`, `slti at, a0, 0x100; beqz`): only bytes in
`0xA8..0xFF` reach the call, which covers every control byte of the table
above. Between the join and the call the only write to either register is
`or s1, a2, zero` at `0x15041FCC`, after `a2` has been formed, and no
instruction writes `s2`; the descriptor and frame chosen by the arm are the
ones passed. The matched source in `src/game/rendering/sprite_drawing.c` shows what the
callee does with them:

- `func_15095060` copies the descriptor into the upload record. For a pointer
  descriptor it stores `((u32 *)data)[arg1 >> 8]`. It copies the count byte to
  `D_800D2C90.frames` and never compares the frame with it.
- `func_15094F70` calls `func_150950D4` with a literal zero pixel-frame
  argument. `func_150950D4` uses the count byte only for
  `if (arg1->frames == 0) arg4 = 0;`, which leaves that zero unchanged.

The frame domain of this route is therefore the selector's own index range.
The count byte bounds nothing here.

### Descriptors with a zero count byte

Nine descriptors at `0x800915DC..0x8009165C` have count 0, flags 0, and a
pointer to the single resource word stored directly before them. The arms pass
frame 0, so `func_15095060` reads exactly that word.

| Control | Descriptor | Word | Resource | Declared image | Payload |
| --- | --- | --- | ---: | --- | ---: |
| `0xA8` | `0x800915DC` | `0x800915D8` | 2164 | RGBA32 32 x 32 | already rebuilt |
| `0xA9` | `0x800915EC` | `0x800915E8` | 2168 | RGBA32 32 x 32 | already rebuilt |
| `0xAE` | `0x800915FC` | `0x800915F8` | 7731 | RGBA16 16 x 32 | 1,024 |
| `0xAF` | `0x8009160C` | `0x80091608` | 2941 | RGBA16 32 x 16 | 1,024 |
| `0xB0` | `0x8009161C` | `0x80091618` | 3668 | RGBA16 32 x 16 | 1,024 |
| `0xAA` | `0x8009162C` | `0x80091628` | 2985 | RGBA16 32 x 32 | 2,048 |
| `0xAB` | `0x8009163C` | `0x80091638` | 3744 | RGBA16 32 x 32 | 2,048 |
| `0xAC` | `0x8009164C` | `0x80091648` | 4695 | RGBA16 32 x 32 | 2,048 |
| `0xAD` | `0x8009165C` | `0x80091658` | 1689 | RGBA16 32 x 32 | 2,048 |

Resources 2164 and 2168 keep their existing reviewed artwork contracts. Their
descriptors use the same zero count, and `scripts/dialogue_codec.py` already
names controls `0xA8`, `0xA9`, `0xAE` and `0xAF` as stored dialogue controls.
The decoded images are the four C buttons and the L, R and Z buttons.
The PNG inputs follow the family's bottom-left source origin, so they are
stored vertically mirrored relative to the artwork, exactly like the sibling
frames that were already rebuilt.

### Fourth frame of the masked arrays

Four descriptors declare count 3, RGBA16 16 x 16, and point at an array stored
directly before them. Each array has four words; the fourth ends exactly at
the descriptor. The `& 3` arms reach all four.

| Control | Descriptor | Array | Frames 0..2 (already rebuilt) | Frame 3 |
| --- | --- | --- | --- | ---: |
| `0xB2` | `0x800916AC` | `0x8009169C` | 4096, 4097, 4098 | 4099 |
| `0xB4` | `0x800916C8` | `0x800916B8` | 4235, 4236, 4237 | 4238 |
| `0xB3` | `0x800916E4` | `0x800916D4` | 4320, 4321, 4322 | 4323 |
| `0xB5` | `0x80091700` | `0x800916F0` | 3069, 3070, 3071 | 3072 |

The four decoded images are the lightning, skull, star and spiral symbols of
the censored-speech icons. The other two phase arms stay inside their count: `0xBB` reads two words of a
two-frame array and `0xB1` reads ten words of a ten-frame array.

## Storage contract

`func_150950D4` computes the LoadBlock transfer and render stride from the
tables at `0x8009DEB0`. The contract reuses
`texture_cpu_descriptors.storage_contract` unchanged except that the count
byte is not a gate: flags must be zero, the row must fill whole 64-bit TMEM
words, the transfer must equal `width * height * 2` bytes and the payload must
have exactly that size. The source pointer offset, TMEM origin and DXT are
zero. No palette, tail or padding exists in these eleven payloads.

Each payload becomes one RGBA16 PNG in the existing schema-1 texture bundle
(`manifest.json` plus `NNNN.rgba16.png`). The PNG inverse must return the
complete payload, and fresh zlib level-9 raw DEFLATE behind the four-byte RZIP
length must equal the stored entry.

## Guards

The module rejects a changed ROM, a changed consumer or changed data before
any contract is returned:

| Guard | Extent | SHA-1 |
| --- | ---: | --- |
| `func_150417AC` | 4,392 | `a778546ac55048b14f49c93aa0016b5771218e39` |
| `func_15094F70` | 120 | `feaf43a9d43b1baf9c70caf21784a0a4a3cd8a28` |
| `func_15095060` | 116 | `29ae9b967b84e38fc29b3ae88ecfc3d3bed7ed83` |
| `func_150950D4` | 1,384 | `d8a2113e6fa9599a3110d2f404dadee24165ef7a` |
| `func_1510D0EC` | 648 | `47b67aab9ed8a4eb1706ced5424981ff21373aba` |
| `func_151749F8` | 172 | `8749405317b70ff18a55471aad596dcfd5a57404` |
| Jump table `0x80098B14` | 108 | `bb82701baa65290c194dbfd69518d35c414cecca` |
| Twenty descriptors, control order | 240 | `efd08f0c1dfb1caef5482ba6056fc46920b11a29` |
| Frame words read in the frame domain | 168 | `57c197652d246b340a03a8e3868c834b85421206` |

Every arm is also decoded instruction by instruction. An arm that loads the
descriptor into another register, reads another frame source, branches
elsewhere, uses a non-contiguous mask or a different divisor register fails
closed. Seven fixed instruction words (the table bounds test, the phase
address, `a1`, `a2` and the call) are checked separately. A frame word that is
not a flat resource ID is rejected.

## Scope and limits

These are complete storage contracts for images inside the native selector's
frame domain. They do not claim that a stored text uses every control byte:
the reviewed dialogue controls cover `0xA8`, `0xA9`, `0xAE`, `0xAF`, `0xB1`
to `0xB5` and `0xBA`; no stored use of `0xAA` to `0xAD` or `0xB0` was
searched for. The rule does not extend to other descriptor routes: the
indexed CPU table and the pointer table keep their existing count-bounded
frame lists, and this record makes no statement about their callers.

## Validation

Validated on top of `8e541b4e` with this batch applied:

- `./conker test -p 'test_texture*'`: 176 tests passed in the container.
  `./conker test -p 'test_objdiff*'`: 185 tests passed (1 skipped).
- `./conker build --assets` passed; the rebuilt `build/us/conker.us.z64`
  matches the original US ROM byte for byte.
- `./conker objdiff report`: 6,876 texture units, all fully matched and
  complete; the eleven new units total 5,130 matched bytes (866, 476, 869, 70,
  463, 869, 59, 63, 54, 849 and 492). Data rose from 63,271,343 to
  63,276,473 of 65,120,512 bytes; the unchanged denominator means
  `assets/storage/flat/unreconstructed` shrank by the same 5,130 bytes. No
  compile errors.
- `./conker progress check` and `git diff --check` passed.
