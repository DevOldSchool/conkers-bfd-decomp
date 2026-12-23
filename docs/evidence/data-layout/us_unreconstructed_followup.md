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
