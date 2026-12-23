# US unreconstructed storage: follow-up findings

Follow-up to [the storage map](us_unreconstructed_storage.md), started 2026-12-23 at
`5ab84c3b`. It records what was learned about the 27,642 bytes that stay
unreconstructed. Nothing here is credited: each section says what a maintainer ruling
would have to accept. The run-time watch of bank 0C and bank 15 is in
[its own record](us_unreconstructed_runtime_reads.md).

Each finding was derived by one agent and then re-derived by a second agent that was
asked to refute it. "Review" lines give that second result. IDs are runtime flat
resource IDs; instruction addresses are debugger addresses of the US game.

## Flat 2873 has a reader (100 bytes)

Result: **reader found, statically and at run time.** The map held it back because
"the only descriptor declares twice the payload".

- CPU texture descriptor 120 at `80091100` is `{frame list 8009087C, 1 frame, flags 0,
  256x1, format 4 (I), size 1 (8-bit)}`. The word at `8009087C` is 2873, and it is the
  only word in game data with that value.
- `func_150D4300` (address taken at `150D4458`, call `150D4478`) and `func_151B7C38`
  (`151B7D08`, call `151B7D2C`) pass that descriptor and index `0x78` to
  `func_15142E24`. They are entries 13 and 14 of the effect draw table `D_8008A2A4`,
  dispatched by `func_15147C4C`, the draw callback of node classes 34 and 77.
- `func_150950D4` uploads `(1 + 256) >> 1 = 128` 16-bit units, 256 bytes, from the
  128-byte payload.
- The class start list `D_8008A1D0` holds `gsSPTexture(0x8000, 0x8000, ...)` at
  `8008A1E0`, and the vertex S values are 5, `0xFFA` and `0x1FA4` (`150D43DC..150D43E4`,
  `151B7F08/0C`): texels 0.08, 63.9 and 126.6 at scale 0.5. The draws address texels
  0-127, the 128 stored bytes. The other 128 uploaded bytes are never addressed.
- Run time: in forced scene 51 the flat loader's miss path (`1510D1D8`) was entered with
  `a0 = 0xB39` from `func_150950D4` (return address `15095194`, the call at `1509518C`).
  See the run-time record.

The stored bytes read as 256 4-bit texels: the nibble sequence is an exact palindrome
(0 mismatches), rising 0 to 15 and falling in steps of one, while the 128 bytes are not
(14 mismatches). That the picture was authored as I4 256x1 is inference; the descriptor
samples it as I8 128x1.

Review: survives. Not excluded: a scale change through an indirect call or a display
list edited at run time. No function that emits `G_TEXTURE` is reachable by direct calls
(depth 6) from the 18 table entries.

Ruling needed: the source form (I4 256x1 as stored, or I8 128x1 as sampled), and that a
descriptor which uploads more than the payload holds is acceptable, as for the
`cpu-source-strip` class (1956/1957).

## Flat 1208 is named by a descriptor (7 stored bytes)

Result: **correction to the map; no reader.** The map said no literal, table or
descriptor names the five one-byte flats. For 1208 that is wrong, as
[us_texture_ci8_factored.md](us_texture_ci8_factored.md) already notes.

- Record 32 of the CPU texture descriptor table `D_80090B60`, at `80090CE0`, points to
  the frame list at `80090840` and declares one IA8 64x64 frame. The first list word is
  `0x4B8` = 1208. Records 33-36 use the next four words, 1209-1212, which are 4,096-byte
  frames.
- The payload of 1208 is one zero byte, so the descriptor declares 4,096 bytes that the
  flat does not hold.
- No code takes the address `80090CE0`, and the only pointer to `80090840` is the
  descriptor's own word. 21 code sites index the table with a value from object bytes,
  arguments, callbacks or data records. Among the constant indices (66 of 82 calls of
  the `func_15130280` family, 30 of 51 of the `func_1513D2F0` family) none is 32-36.
  That covers about 75 of 207 descriptors, so it does not show that 32 is never used.
- Run time: a read watch on `80090CE0..80090CEB` and `80090840..80090843` saw no load
  from game code in any traced run, and flat 1208 was never inflated.
- Flats 4018, 4019 and 4020 equal 1208, 1209 and 1210 byte for byte (stored and
  decoded); 4021 and 4022 do not equal 1211 and 1212. Nothing names 4018-4020.

Review: survives. Whether any object selects descriptor 32 cannot be closed statically.

The other placeholders (1035, 1036, 3062, 4018) stay as before: no literal (all 53
`lui r,0` pairs in game code give 45 literal IDs, none a target or within 30 below one),
no game-data word outside the size table, the glyph tables and one coordinate table, no
preload base (all 35 are 4811 or more) and no `FD` command in the scanned banks. The
boot walk `func_15003570` reads the first 16 bytes of every flat entry and keeps only the
4-byte length, so the stored header of each placeholder is read and its payload is not.

## Flats 2-6, 184 and 3312 (601 bytes)

Result: **still unknown; no reader.** Two structural facts are new.

Loader: `func_1510D0EC` is the only code that fetches a flat payload (64 `jal` sites, no
pointer to it in data; its miss path at `1510D1D8` is the only caller of
`func_1510D374`). None of the 64 sites can pass 2-6, 184 or `0xCF0`: literals are
`0x508..0x1673`, computed IDs start at 4811, static table values at `0x102`, the 207
descriptors name 237 frame IDs with minimum 287, the bank 01 texture tables hold 971 IDs
without a target, and no texture command in the scanned banks names one. Limit: a small
value such as 2-6 cannot be searched as a plain data word, so an asset-driven byte field
outside those formats is not excluded. At run time none of the seven was inflated.

Flat 3312 (256 decoded bytes): read as 128 big-endian RGBA5551 texels it is six uniform
bands of 8, 24, 24, 24, 24 and 24 texels: grey with alpha 0, then green, lime, yellow,
orange and red with alpha 1. Rows are uniform at widths 1, 2, 4 and 8 and not at 16, so
the bytes do not fix a width. Its neighbours 3313 and 3314 are loaded as literals at
`15093150` and 3315 at `15093C68`; `0xCF0` is loaded nowhere. Reading it as an unused
meter strip is a guess.

Flats 2-6 (120 bytes each) and 184 (88 bytes):

- every 16-byte record has byte 6 equal to byte 7 and byte 12 equal to byte 13;
- flats 2-6 differ only at offsets `09, 12, 13, 14, 15, 18, 1B, 1E, 1F`, all inside
  their first 32 bytes, and are identical from byte 32 on;
- that shared 88-byte part has the same equal-pair positions as flat 184, so 184 and the
  common part of 2-6 look like one record type;
- 120 and 88 are the only flat sizes that are not a multiple of 32, apart from the
  one-byte entries.

Layouts that failed: images with 8-byte rows at 4, 8, 16 and 32 bits; a mip chain (later
levels are not averages; 88 fits no chain); CI4 with a 32-byte palette at either end;
1-bit bitmaps; `Vtx` records (the flag word is non-zero); display-list commands;
PNG-style filtered rows; a copy of other data (no 6-byte window with four or more
distinct bytes occurs elsewhere in the ROM).

Review: the loader and band facts survive; "no ID route" survives a bounded attack; the
layout list could not be checked independently beyond the facts above.
