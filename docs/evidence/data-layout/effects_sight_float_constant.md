# US effects_sight interpolation constant

`func_151CBC60` interpolates sight colours over 35 steps. Its raw HI16/LO16
pair in `asm/nonmatchings/effects/effects_sight/func_151CBC60.s` loads
`0x800AAEBC`, and no other reference function touches that word. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds `3CEA0EA1` there, which round trips as
`0.028571429f` (1/35); the C source writes that literal.

The generated `effects_sight.o` has 0x10 bytes of `.rodata`
(`3cea0ea1 00000000 00000000 00000000`): the constant and 12 zero alignment
bytes, with no data relocations. The alignment bytes fall on `0x800AAEC0..`
(`0.01f`, `0.2f`, `4.2f`), which compiled functions in this unit read through
extern symbols such as `D_800AAEC0`; only the 4-byte payload is owned and
compared. `config/game/us-rodata.ld` maps the object as an INFO section at
`0x800AAEBC` with a 0x10 extent assertion and a 0x4 payload;
`config/data/us.json` records the owner. No reference assembly, compiler flag
or verifier change is involved.

## func_151C9BA0 switch split (round-23)

`func_151C9BA0` matched as a natural `switch` over cases 9..0x3B. Its raw dispatch
(`lui`/`lw` at text offsets 0x2A84/0x2A8C of the integrated object) loads
`jtbl_800AADBC_game`, whose 0x33 checksum-validated ROM words at
0x800AADBC..0x800AAE87 are the case targets `151C9C38`, `151C9C68`, `151C9C98`,
`151C9CB4`, `151C9D98`, `151C9DD4` and the default `151C9DC8`. The compiled table
emits the same targets as text-relative `R_MIPS_32` entries (default 0x2C14), and it
precedes the constant in text order, so `effects_sight.o` `.rodata` is now 0xD0 bytes:
the 0xCC table, the `3CEA0EA1` constant at offset 0xCC and no alignment tail.
The words between (0x800AAE88..0x800AAEBB) belong to other members and stay extern
reads. `effects_sight.o` joined `GAME_SPLIT_RODATA_OBJS`; `scripts/split_game_rodata.py`
splits it into `.rodata.effects_sight_0` (0xCC at 0x800AADBC, table sites 0x2A84/0x2A8C)
and `.rodata.effects_sight_cc` (0x4 at 0x800AAEBC), each with an exact linker size
assertion and a base symbol, replacing the former single 0x10 placement and its payload
symbol; `config/data/us.json` names both sections. The constant keeps its runtime
address, and the linked-payload verification compares both ranges with the ROM.

`func_151C899C` (also round-23) loads `491.0f`, `0.0605f`, `0.0523f`, `0.698f`,
`-0.44500002f` and `0.441f` from 0x800AAC58..0x800AAC6F (ROM `43F58000 3D77CED9
3D563886 3F32B021 BEE3D70B 3EE1CAC1`); no other reference function reads them. It
precedes `func_151C9BA0` in text, so its pool leads the object `.rodata` (now 0xF0
bytes: 0x18 pool, 0xCC table, 0x4 constant and 4 zero alignment bytes) as
`.rodata.effects_sight_0` at 0x800AAC58; the table and constant keep their runtime
addresses as `.rodata.effects_sight_18` and `.rodata.effects_sight_e4`.

## func_151C8FCC pool growth (round-29)

`func_151C8FCC` loads `30.1f`, `0.3f` and `0.000001f` from 0x800AAC70..0x800AAC7B
(checksum-validated ROM `41F0CCCD 3E99999A 358637BD`); its raw HI16/LO16 pairs
at 0x151C8FD4/0x151C8FD8, 0x151C9058/0x151C905C and 0x151C90E4/0x151C90EC are the
only reference reads of those words (`D_800AAC7C` belongs to `func_151C9198` and
stays an extern read). It sits between `func_151C899C` and `func_151C9BA0` in text,
so the compiled object places its three literals at `.rodata` offsets 0x18, 0x1C
and 0x20, directly after the `func_151C899C` pool and contiguous with it in ROM.
`.rodata.effects_sight_0` at 0x800AAC58 grows from 0x18 to 0x24; the object
`.rodata` is now 0x100 bytes (0x24 pool, 0xCC table, 0x4 constant and 0xC zero
alignment bytes), and the later ranges are renamed by their new offsets to
`.rodata.effects_sight_24` (table, sites 0x2A84/0x2A8C, still 0x800AADBC) and
`.rodata.effects_sight_f0` (constant, still 0x800AAEBC). The split layout, linker
sections, base symbols, extent assertions and `config/data/us.json` section names
follow; no text or reference assembly changes.

## func_151C756C pool (round-33)

`func_151C756C` loads `6.2831855f` twice and `0.001f` twice from 0x800AAC40..0x800AAC4F
(checksum-validated ROM `40C90FDB 40C90FDB 3A83126F 3A83126F`). It precedes
`func_151C899C` in text, so its four literals lead the object `.rodata` at offsets
0x0..0xF; the words 0x800AAC50 (`0.08f`) and 0x800AAC54 (`142.5f`) belong to other
members and stay extern reads, so the pool is a separate range ahead of the
`func_151C899C`/`func_151C8FCC` pool. The object `.rodata` is now 0x120 bytes (0x10
pool, 0x24 pool, 0xCC table, 0x18 pool and 8 zero alignment bytes). The split layout
adds `.rodata.effects_sight_0` (0x10 at 0x800AAC40) and renames the later ranges by
their new offsets to `.rodata.effects_sight_10` (0x800AAC58), `.rodata.effects_sight_34`
(table, sites 0x2A84/0x2A8C, 0x800AADBC) and `.rodata.effects_sight_100` (0x800AAEBC);
linker sections, base symbols, exact payload assertions and `config/data/us.json`
section names follow. No text or reference assembly changes.

## func_151CB110 pool (round-35)

`func_151CB110` loads `0.6693122f` once and `0.083333336f` twice from 0x800AAE9C..0x800AAEA7
(checksum-validated ROM `3F2B580B 3DAAAAAB 3DAAAAAB`); its raw HI16/LO16 pairs at
0x151CB248/0x151CB294, 0x151CB2C8/0x151CB420 and 0x151CB438/0x151CB43C are the only
reference reads of those words (the former externs `D_800AAE9C..A4`). It sits between
`func_151C9BA0` and `func_151CBC60` in text, so its three literals take object `.rodata`
offsets 0x100..0x10B, after the table and ahead of the 0x18 pool. The words
0x800AAEA8..0x800AAEBB belong to other members and stay extern reads, so the pool is a
separate range. The object `.rodata` is now 0x130 bytes (0x10 pool, 0x24 pool, 0xCC table,
0xC pool, 0x18 pool and 0xC zero alignment bytes). The split layout adds
`.rodata.effects_sight_100` (0xC at 0x800AAE9C) and renames the last range by its new
offset to `.rodata.effects_sight_10c` (still 0x800AAEBC); linker sections, base symbols,
exact payload assertions and `config/data/us.json` section names follow. No text or
reference assembly changes.

## func_151CA6A0 literals (round-37)

`func_151CA6A0` loads `99999.0f`, `0.016129032f`, `0.02f` and `0.5235988f` from
0x800AAE8C..0x800AAE9B (checksum-validated ROM `47C34F80 3C842108 3CA3D70A 3F060A92`).
It sits between `func_151C9BA0` and `func_151CB110` in text, so its literals take object
`.rodata` offsets 0x100..0x10F, directly ahead of the `func_151CB110` words at 0x800AAE9C.
The two pools are contiguous in ROM, so they form one range: `.rodata.effects_sight_100`
moves to 0x800AAE8C and grows to 0x1C, and the last range is renamed by its new offset to
`.rodata.effects_sight_11c` (still 0x800AAEBC). The object `.rodata` is now 0x140 bytes
(0x10 pool, 0x24 pool, 0xCC table, 0x1C pool, 0x18 pool and 0xC zero alignment bytes).
Linker sections, base symbols, exact payload assertions, the split layout and
`config/data/us.json` section names follow. No text or reference assembly changes.

Since 2026-12-24 the unit's remaining 13 extern floats are literals of their functions and its layout has five
ranges: the tables at `0x800AAC30` and `0x800AAC80`, literals at `0x800AAC38`-`0x800AAC7F` (object offset 0x144),
this switch table at object offset 0x18C (still `0x800AADBC`), and literals at `0x800AAE88`-`0x800AAEDB` (object
offset 0x258). Offsets and section names given above are those of the earlier layouts
([placements](game_rodata_literal_sub_pools.md#placements)).
