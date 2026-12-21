# US game_13AE20 shadow float constants

`func_1510DA84` places a ground shadow quad under an actor or object. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_13AE20/func_1510DA84.s` address `0x800A2D20`-`0x800A2D47`; no other reference
function touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds `C61C4000 38D1B717 4CBEBC20 4CBEBC20 461C4000 461C4000 4CBEBC20 4CBEBC20
461C4000 461C4000`: `-10000.0f` (fallback floor height), `0.0001f` (zero-distance guard), and the
`100000000.0f`/`10000.0f` squared-length clamps of the two quad edges (IDO emits one word per use). With the
literals the function is `CURRENT (0)`.

The generated `game_13AE20.o` has 0x30 bytes of `.rodata`: the 0x28-byte payload and 8 zero alignment bytes,
with no data relocations; no other member of the unit emits rodata. `config/game/us-rodata.ld` maps it as an
INFO section at `0x800A2D20` with a 0x28 extent assertion; `config/data/us.json` records the owner. The words
`0x800A2D48`-`0x800A2D4C` after it are zero in the ROM; only the payload is compared. No reference assembly,
compiler flag or verifier change is involved.
