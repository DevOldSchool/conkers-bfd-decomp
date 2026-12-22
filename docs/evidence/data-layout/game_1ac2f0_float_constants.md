# US game_1AC2F0 camera clamp and fade constants

`func_1517F814` clamps two projected coordinates to `[-10000, 10000]`. The raw
HI16/LO16 pairs in `asm/nonmatchings/game_1AC2F0/func_1517F814.s` address
`0x800A7280`, `0x800A7284` and `0x800A7288`. The checksum-validated US ROM
(SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`)
holds big-endian `461C4000 C61C4000 C61C4000` there: `10000.0f` and two copies
of `-10000.0f`. IDO emits one pool entry for each use of the literal, which
explains the duplicate.

Originally these three words were the unit's only C literals, mapped as one
INFO placement at `0x800A7280` (0x10 extent, 0xC payload). The split below
replaces that placement. No reference assembly, compiler flag or verifier
change is involved.

## func_151814FC split

`func_151814FC` reads six literals through raw HI16/LO16 pairs addressing
`0x800A7294..0x800A72A8`. The ROM holds `3F666666 3C23D70A 3C1374BC 3B83126F
3D4CCCCD BC1374BC` there: `0.9f`, `0.01f`, `0.009f`, `0.004f`, `0.05f` and
`-0.009f`, which the C writes as literals. The two words between the pools
(`0x800A728C`, `0x800A7290`) still belong to the assembly member
`func_15180580` and keep their extern symbols. The generated object now has
0x30 bytes of `.rodata` (the three clamp words, the six fade words and 12 zero
alignment bytes). `game_1AC2F0.o` joins `GAME_SPLIT_RODATA_OBJS`, and
`scripts/split_game_rodata.py` splits it into `.rodata.1ac2f0_0` (0xC at
`0x800A7280`) and `.rodata.1ac2f0_c` (0x18 at `0x800A7294`), each with an exact
linker size assertion and a base symbol, replacing the single 0x10 placement
and its payload symbol. `config/data/us.json` names both sections. See
[literal sub-pools](game_rodata_literal_sub_pools.md).

## func_15180580 rejoins the pools (round-33)

`func_15180580` draws the letterbox and scope overlay. Its raw HI16/LO16 pairs
address `0x800A728C` and `0x800A7290`, where the ROM holds `3C23D70A C3C78000`
(`0.01f` and `-399.0f`). The matched C writes them as literals, and IDO emits
them between `func_1517F814`'s three words and `func_151814FC`'s six, in
function order. The object `.rodata` is now one contiguous 0x2C payload
(`461C4000 C61C4000 C61C4000 3C23D70A C3C78000 3F666666 3C23D70A 3C1374BC
3B83126F 3D4CCCCD BC1374BC`) plus four zero alignment bytes, at the ROM
addresses `0x800A7280..0x800A72AB`.

The split is no longer needed. `game_1AC2F0.o` leaves `GAME_SPLIT_RODATA_OBJS`
and `scripts/split_game_rodata.py` `LAYOUTS`; `config/game/us-rodata.ld` places
the whole object `.rodata` at `0x800A7280` and asserts its 0x2C payload, and
`scripts/trim_game_rodata.py` drops the zero tail. The two base symbols and
the per-pool assertions are gone, and `config/data/us.json` names the single
`.rodata` owner again.

## func_15181EE0 and its neighbours complete the pool (round-45)

`func_15181EE0` draws the two closing bars and their soft edges. Its raw
HI16/LO16 pairs address `0x800A72B8`, `0x800A72BC` and `0x800A72C0`, where the
ROM holds `3C23D70A 3F333333 3F333333` (`0.01f` and two copies of `0.7f`). The
C assigns `0.7f` once to a local, used as `scale` and `1.0f - scale`, and IDO
emits a pool entry for each use.

The three words before them belong to matched functions that read them through
`extern` symbols until now: `3F3AE148` at `0x800A72AC` (`0.73f`,
`func_15181D00`), `3C23D70A` at `0x800A72B0` (`0.01f`, `func_15181D70`) and
`BB83126F` at `0x800A72B4` (`-0.004f`, `func_15181E18`). Those functions now
write the literals, which IDO emits in function order between
`func_151814FC`'s six words and `func_15181EE0`'s three.

The object `.rodata` is one contiguous 0x44 payload at
`0x800A7280..0x800A72C3`, plus twelve zero alignment bytes that
`scripts/trim_game_rodata.py` drops. The placement and the `.rodata` owner are
unchanged; `config/game/us-rodata.ld` now asserts 0x44 instead of 0x2C.
