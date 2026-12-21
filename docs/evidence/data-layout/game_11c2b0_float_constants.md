# US game_11C2B0 beam literals

`func_150EEF80` builds a beam effect. It scales two random draws by the same
constant, loaded once into `$f20` with `lui`/`lwc1` from `D_800A1814`, and
stores one particle scale loaded with `lui`/`lwc1` from `D_800A1818`. With
extern symbols the first constant is reloaded after the intervening call
(CURRENT 670); the literals `6.2831855f` and `0.95f` reproduce the raw
function (CURRENT 0, frame 0x170).

The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
the big-endian words `40C90FDB` at `0x800A1814` (`6.2831855f`) and `3F733333`
at `0x800A1818` (`0.95f`).

The generated `game_11C2B0.o` has 0x10 bytes of `.rodata`: the 8-byte payload
followed by 8 zero alignment bytes, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800A1814` and
asserts the 8-byte payload; `config/data/us.json` records the owner. The next
words, `D_800A181C` and `D_800A1820` (both `3E23D70B`, 0.16000001), are loaded
by `func_150EF38C`, which is matched in this unit with extern references; they
lie outside the owned payload and are not replaced. Converting them to
literals grows this object's rodata and needs the size assertion updated. No
reference assembly, compiler flag or verifier change is involved.
