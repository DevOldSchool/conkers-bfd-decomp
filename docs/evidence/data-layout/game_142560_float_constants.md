# US game_142560 sway and return-distance float constants

`func_15115368` loads two per-function constants. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_142560/func_15115368.s` address `0x800A2F90` and `0x800A2F94`; no other reference function
touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds `3F20C49C 48742400` there, the single-precision values of `0.628f` (sway phase rate) and
`250000.0f` (squared return distance, 500 units). With extern symbols the product `elapsed * 0.628f` is not shared
across the first `func_15047D60` call and the candidate scores CURRENT 1966; with the literals the function is
`CURRENT (0)`.

The generated `game_142560.o` has 0x10 bytes of `.rodata`: the 0x8-byte payload and 8 zero alignment bytes, with no
data relocations; no other member of the unit emitted rodata then (`func_151152A8` read `0.05f` at `0x800A2F8C`
through an extern; it is a literal since). `config/game/us-rodata.ld` mapped it as an INFO section at `0x800A2F90`
with a 0x8 extent assertion (now `0x800A2F70` and 0x28, see below); `config/data/us.json` records the owner. The following word `0x800A2F98` starts the
[game_142A70](game_142a70_float_constants.md) pool; only the payload is compared. No reference assembly, compiler flag or verifier
change is involved.

## Two tables of the same object (2026-12-24)

`0x800A2F70`-`0x800A2F8A` holds two objects that only `game_1483E0` reads:

| Address | Definition | Reader |
| --- | --- | --- |
| `0x800A2F70` | `const u8 D_800A2F70[17]`: the count 8, then eight pairs | `func_1511B7D4` loads the count (`lbu` at `0x1511B828`) and the address of the first pair (`0x1511B80C`/`0x1511B818`), and takes one pair for each count |
| `0x800A2F84` | `const Game1483E0SoundSet D_800A2F84`: three `u16` ids | `func_1511C638` copies the six bytes to a local (address at `0x1511C7C8`/`0x1511C7CC`) |

They are defined in `game_142560`, whose literals follow them. What this rests on is that the run from
`0x800A2F70` is one original object that holds this unit's literals (and runs on through those of
`game_142A70` at `0x800A2F98` and `game_1435C0` at `0x800A2FA8`, neither on a 16-byte address):

- An object's `.rodata` starts on a 16-byte address
  ([evidence](game_rodata_tables.md#which-object-a-table-that-the-unit-does-not-read-belongs-to)). The literal
  `0x800A2F8C`, which `func_151152A8` of this unit loads, does not start on one, so its object starts at
  `0x800A2F80` or before.
- It does not start at `0x800A2F80`. That byte is the second half of the eighth pair: the loop runs eight times and
  steps two bytes from `0x800A2F71`, so it reads up to and including `0x800A2F80`. The object therefore starts at
  `0x800A2F70` or before, and holds both tables.

Why the tables are not the end of the object before it. The last data before them is `game_13F9D0`'s literal
`0x800A2F60` (`func_1511473C`), with twelve zero bytes after it. The compiler writes an object's constant tables
before its literals, so a table that follows that literal is not in its object. And if the tables ended an earlier
object, that object would be padded to `0x800A2F90`, where this unit's literals already stand. So the object starts at
`0x800A2F70` exactly.

What is not shown: whether `game_1483E0`, which reads the tables, was compiled in the same object. Its own `.rodata`
starts at `0x800A3188`, and two units between them have literals that start on 16-byte addresses (`0x800A3170`,
`0x800A3180`). No unit's code boundary changes here.

The object's `.rodata` is `0x30` bytes: `0x28` equal to the ROM at `0x800A2F70`-`0x800A2F98`, then eight zero alignment
bytes of its own section; the next unit's literals stand at `0x800A2F98`, so they are not placed. The section is mapped
at `0x800A2F70` with a `0x28` assertion. `game_1483E0` reads the tables through `include/globals.h`; the type of the
sound set moved to `include/game_objects.h`. Compared on the compiled objects: `game_142560`, `game_1483E0`,
`game_13F9D0` and `game_142A70` against the ROM's code and placed data.
