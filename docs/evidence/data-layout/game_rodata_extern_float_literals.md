# US GAME float literals formerly read through extern symbols

[Data layout index](README.md)

107 completed GAME units read some of their own single-precision constants through
`extern f32 D_<address>` declarations, so the compiled objects did not contain those
words and the GAME data image took them from the preserved ROM stream. Each
unit below now writes the constants as float literals; IDO emits them in the
unit's `.rodata`, which `config/game/us-rodata.ld` places at the address the
reference code reads.

## Method

For each completed unit whose read-only `extern` symbols are all plain `f32`
reads (no address taken, no indexing), and for each such symbol that only this
unit's reference code addresses (`scripts/data_owners.py` reference map):

1. the `extern` use is replaced by the shortest float literal that round-trips
   to the ROM word at that address (`sweep.shortest_f32_literal`, as
   `./conker sweep literals` does for deferred candidates);
2. the unit is compiled and compared with its previous integrated object: the
   `.text` section must be byte-identical apart from the `%lo` addend of each
   converted load, every relocation site and every other relocation target
   must be unchanged, and `.data`/`.bss` sizes must be unchanged;
3. every `.rodata` word of the new object is mapped to a runtime address: a
   converted load maps its literal to the address the old `D_` relocation
   named, an unchanged load or switch dispatch maps through the unit's
   existing placement. The mapped words must form one contiguous range, cover
   the whole emitted payload, equal the checksum-validated ROM game data
   (base `0x80082B20`; switch-table words resolved at the unit's text
   address), and overlap no other unit's placement.

A unit that fails any step keeps its `extern` declarations; a changed function means the original source did not hold a literal there. The integrated
build then links the GAME data image and verifies each placement against the
ROM (`scripts/link_game_data.py`). No function, compiler flag or verifier was
changed.

## New placements (82 units, 1008 bytes)

| Unit | Address | Payload | Literals |
| --- | --- | --- | --- |
| `game_3C3D0` | `0x80096220` | 40 | 10 |
| `game_3F4D0` | `0x80096530` | 8 | 2 |
| `game_3F560` | `0x80096540` | 4 | 1 |
| `game_44C40` | `0x800968C0` | 4 | 1 |
| `game_63A20` | `0x80097D80` | 4 | 1 |
| `game_75810` | `0x80098DD0` | 16 | 4 |
| `game_75950` | `0x80098DE0` | 28 | 7 |
| `game_76710` | `0x80099080` | 4 | 1 |
| `game_770F0` | `0x80099090` | 12 | 3 |
| `game_7F710` | `0x8009933C` | 8 | 2 |
| `game_7FA40` | `0x80099344` | 4 | 1 |
| `game_BC430` | `0x8009DC80` | 4 | 1 |
| `game_D0960` | `0x8009F674` | 8 | 2 |
| `game_DF930` | `0x8009F900` | 24 | 6 |
| `game_E2880` | `0x8009FC20` | 16 | 4 |
| `game_E7380` | `0x8009FE10` | 32 | 8 |
| `game_E7DE0` | `0x8009FE60` | 8 | 2 |
| `game_E8090` | `0x8009FE70` | 12 | 3 |
| `game_E8710` | `0x8009FE7C` | 20 | 5 |
| `game_EBD00` | `0x800A00B0` | 8 | 2 |
| `game_EBE60` | `0x800A00C0` | 16 | 4 |
| `game_EC0E0` | `0x800A00D0` | 12 | 3 |
| `game_EDE60` | `0x800A01C0` | 4 | 1 |
| `game_F4890` | `0x800A04B0` | 4 | 1 |
| `game_F4B20` | `0x800A04C0` | 4 | 1 |
| `game_F4D20` | `0x800A04D0` | 8 | 2 |
| `game_F5BE0` | `0x800A04F0` | 16 | 4 |
| `game_FA240` | `0x800A0700` | 16 | 4 |
| `game_FC4F0` | `0x800A0838` | 4 | 1 |
| `game_FD110` | `0x800A0878` | 8 | 2 |
| `game_FE340` | `0x800A0890` | 24 | 6 |
| `game_FE9E0` | `0x800A08D0` | 8 | 2 |
| `game_FEFF0` | `0x800A08E0` | 4 | 1 |
| `game_1045D0` | `0x800A0AE0` | 12 | 3 |
| `game_105760` | `0x800A0B10` | 8 | 2 |
| `game_105A40` | `0x800A0B18` | 16 | 4 |
| `game_105D90` | `0x800A0B30` | 8 | 2 |
| `game_108AE0` | `0x800A0BF0` | 4 | 1 |
| `game_108E90` | `0x800A0C00` | 52 | 13 |
| `game_10B7D0` | `0x800A0D48` | 16 | 4 |
| `game_10CCD0` | `0x800A0F60` | 8 | 2 |
| `game_1114C0` | `0x800A1050` | 8 | 2 |
| `game_114740` (now part of `game_113D60`) | `0x800A1340` | 16 | 4 |
| `game_115D70` (now part of `game_113D60`) | `0x800A1378` | 4 | 1 |
| `game_117490` | `0x800A1410` | 40 | 10 |
| `game_117FC0` | `0x800A1460` | 4 | 1 |
| `game_118400` | `0x800A1470` | 8 | 2 |
| `game_118670` | `0x800A1480` | 4 | 1 |
| `game_11F5A0` | `0x800A191C` | 4 | 1 |
| `game_120860` | `0x800A1970` | 4 | 1 |
| `game_120950` | `0x800A1980` | 88 | 22 |
| `game_131A90` | `0x800A2370` | 4 | 1 |
| `game_137DE0` | `0x800A26A0` | 4 | 1 |
| `game_137ED0` | `0x800A26B0` | 12 | 3 |
| `game_138520` | `0x800A2C20` | 12 | 3 |
| `game_1435C0` | `0x800A2FA8` | 8 | 2 |
| `game_143DE0` | `0x800A2FD4` | 8 | 2 |
| `game_14C3F0` | `0x800A3378` | 4 | 1 |
| `game_15A840` | `0x800A36E0` | 4 | 1 |
| `game_15B200` | `0x800A3710` | 8 | 2 |
| `game_176A00` | `0x800A5780` | 20 | 5 |
| `game_177480` | `0x800A5794` | 28 | 7 |
| `game_197C20` | `0x800A6CD0` | 8 | 2 |
| `game_19EAB0` | `0x800A6FC0` | 8 | 2 |
| `game_1A7490` | `0x800A7220` | 12 | 3 |
| `game_1B6DB0` | `0x800A73A0` | 20 | 4 |
| `game_1B74A0` | `0x800A73C0` | 12 | 3 |
| `game_1C02A0` | `0x800A8194` | 24 | 6 |
| `game_1C0840` | `0x800A81B0` | 4 | 1 |
| `game_1D0600` | `0x800A8D3C` | 12 | 3 |
| `game_1D4140` | `0x800A8DB0` | 4 | 1 |
| `game_1D43B0` | `0x800A8DC0` | 8 | 2 |
| `game_1D5FD0` | `0x800A8F50` | 8 | 2 |
| `game_1D6570` | `0x800A8F58` | 24 | 6 |
| `game_1DBB60` | `0x800A9D70` | 4 | 1 |
| `game_1DBC60` | `0x800A9D80` | 4 | 1 |
| `game_1E30A0` | `0x800AA430` | 20 | 5 |
| `game_1E67C0` | `0x800AA568` | 4 | 1 |
| `game_1E6B10` | `0x800AA56C` | 8 | 2 |
| `game_1EBFD0` | `0x800AA8E0` | 4 | 1 |
| `game_1FBED0` | `0x800AB008` | 4 | 1 |
| `game_1FC0C0` | `0x800AB00C` | 8 | 2 |

## Extended placements (25 units, 472 new bytes)

These units already owned literals or switch tables. The converted literals
join them in source order, so the placement keeps one contiguous range.

| Unit | Previous range | New range | Literals converted |
| --- | --- | --- | --- |
| `game_3BA70` | `0x800961D0`-`0x80096210` | `0x800961D0`-`0x80096220` | 4 |
| `game_61490` | `0x80097C80`-`0x80097D14` | `0x80097C80`-`0x80097D1C` | 2 |
| `game_71820` | `0x80098D60`-`0x80098D6C` | `0x80098D40`-`0x80098D6C` | 8 |
| `game_97AA0` | `0x80099A10`-`0x80099A28` | `0x80099A10`-`0x80099A2C` | 1 |
| `game_DE5A0` | `0x8009F8A0`-`0x8009F8BC` | `0x8009F8A0`-`0x8009F8D0` | 5 |
| `game_EEE70` | `0x800A0210`-`0x800A0224` | `0x800A0210`-`0x800A0230` | 1 |
| `game_F44D0` | `0x800A0494`-`0x800A04A8` | `0x800A0490`-`0x800A04A8` | 1 |
| `game_FA360` | `0x800A0710`-`0x800A07A4` | `0x800A0710`-`0x800A07A8` | 1 |
| `game_1179B0` | `0x800A143C`-`0x800A1440` | `0x800A1438`-`0x800A145C` | 9 |
| `game_11D030` | `0x800A1824`-`0x800A1830` | `0x800A1824`-`0x800A1838` | 2 |
| `game_123D40` | `0x800A1B74`-`0x800A1B80` | `0x800A1B70`-`0x800A1B80` | 1 |
| `game_135D00` | `0x800A2498`-`0x800A24A8` | `0x800A2470`-`0x800A24A8` | 10 |
| `game_142560` | `0x800A2F90`-`0x800A2F98` | `0x800A2F8C`-`0x800A2F98` | 1 |
| `game_143870` | `0x800A2FB8`-`0x800A2FD4` | `0x800A2FB0`-`0x800A2FD4` | 2 |
| `game_144C70` | `0x800A3004`-`0x800A3108` | `0x800A2FDC`-`0x800A3170` | 36 |
| `game_159940` | `0x800A36A0`-`0x800A36C0` | `0x800A36A0`-`0x800A36DC` | 7 |
| `game_1A6360` | `0x800A71F0`-`0x800A7204` | `0x800A71F0`-`0x800A720C` | 2 |
| `game_1B81D0` | `0x800A73E0`-`0x800A73F4` | `0x800A73D0`-`0x800A73F4` | 4 |
| `game_1B8F40` | `0x800A7410`-`0x800A7434` | `0x800A7410`-`0x800A7440` | 3 |
| `game_1BA670` | `0x800A7B14`-`0x800A7B5C` | `0x800A7B14`-`0x800A7B60` | 1 |
| `game_1D0840` | `0x800A8D58`-`0x800A8D5C` | `0x800A8D50`-`0x800A8D68` | 5 |
| `game_1D8DE0` | `0x800A9018`-`0x800A9020` | `0x800A9014`-`0x800A9020` | 1 |
| `game_1DBD40` | `0x800A9D8C`-`0x800A9D98` | `0x800A9D84`-`0x800A9DA8` | 6 |
| `game_1DC720` | `0x800A9DD4`-`0x800A9DE4` | `0x800A9DCC`-`0x800A9DE4` | 6 |
| `game_1E2490` | `0x800AA3E8`-`0x800AA3F8` | `0x800AA3E0`-`0x800AA3F8` | 2 |

## Not converted

These float-only units keep their `extern` declarations:

- `game_173D40`: the unit already has a reviewed split layout; its remaining constants need new split ranges.
- `game_209B50`: the unit already has a reviewed split layout; its remaining constants need new split ranges.


One unit that stood in this list was converted on 2026-12-24, when its word was
taken as a literal of a second original object
([boundaries](../boundaries/game/game_object_seams.md)): `game_156160` (a
literal of `game_156D70`). It needed no split layout.

`game_121A20` left this list on 2026-12-24 as well: its two remaining constants, the doubles at `0x800A1A88` and
`0x800A1A90`, are literals of `func_150F4A38`, and with them the unit's `.rodata` is one whole placement and needs no
split layout ([record](game_121a20_float_constants.md)).

`game_1E9A30` was never in this list because it also reads other symbols. Its eight extern floats
`0x800AA848`-`0x800AA864` became literals of `func_151BC794`, `func_151BD2F8`, `func_151BD43C` and `func_151BD750`
on 2026-12-24, and its whole placement grew from `0x800AA868`-`0x800AA89C` to `0x800AA848`-`0x800AA89C`
([record](game_1e9a30_float_constants.md)). `func_151BD750` needed its counter read written in the expression.

`game_1DCA70` was not in this list either: it takes the address of two of its symbols. On 2026-12-24 its six extern
floats `0x800AA108`-`0x800AA11C` became literals of `func_151AF6D4` and `func_151AFC88` without a change to either
function's code, together with the definition of its two tables in front of them
([tables](game_rodata_tables.md#tables)); the two equal words `0x800AA108` and `0x800AA10C` (`0.001f`) are two
uses in one function and the compiler emits both.

`game_1DD500` likewise indexes two of its symbols and so was not in this list. On 2026-12-24 its 25 extern floats
`0x800AA28C`-`0x800AA2EC` became literals of `func_151B0050`, `func_151B01B8`, `func_151B03B8` and
`func_151B0B88` without a change to any function's code, together with the definition of its three tables in
front of them, and its whole placement grew from `0x800AA2F0`-`0x800AA300` to `0x800AA120`-`0x800AA300`
([record](game_1dd500_float_constant.md)).

`game_1368C0`, which was not a float-only unit (it reads tables too), was converted on 2026-12-24: the 22 words
`0x800A2634`-`0x800A268C` are literals of `func_15109848`, `func_15109C20` and `func_1510A344`, and the unit defines
the tables before them, so its `.rodata` is one whole placement at `0x800A24B0`. `func_15109C20` keeps the ROM's code
only with its size statement written another way ([record](game_1368c0_float_constants.md)).

`game_476D0` was converted in two steps on 2026-12-24, the second [below](#words-that-needed-another-source-form): the four words
`0x800968E4`-`0x800968F4` are literals of `func_1501A8C0` and join the unit's placement, which then started at
`0x800968E4` ([record](game_476d0_float_constants.md)).

`player_movement_and_slopes`, which was not in the list, was extended on 2026-12-24: the three words `0x80099330`-`0x8009933C` are
literals of `func_1505210C`, its last function, and its placement runs `0x80099204`-`0x8009933C`
([record](game_79f10_float_constants.md)).

`game_E6A10`, which was not a float-only unit and so stood in neither list, was converted on 2026-12-24: the eleven
words at `0x8009FDD4`-`0x8009FE00` are literals of `func_150B9560` and `func_150B963C`, and the unit's placement grew
from `0x8009FE00`-`0x8009FE04` to `0x8009FDD4`-`0x8009FE04` ([record](game_e6a10_float_constant.md)).

`game_10D080` left this list on 2026-12-24. Its five words, `0x800A0FA0`-`0x800A0FB4`, stand in function order
(`0.55`, `0.55`, `0.05`, `0.05` read by `func_150DFCA8`, `2706.0` by `func_150DFDA4`), and no other unit's reference
code names them. Three are literals now: the two `0.05f` and `2706.0f`. The two `0.55` words are not literals:
`func_150DFCA8` loads the second (`lwc1 $f14` at `0x150DFD18`) and negates it in code (`neg.s` at `0x150DFD20`), and
with `0.55f` written in its place the compiler folds the negation into one literal `-0.55f` (`BF0CCCCD`, which the
ROM does not have; 46 code words differ). A word that is read as an object stands before every literal of its
object, so the first `0.55` is not a literal either. A scalar `const f32` was compiled as well: the compiler puts it
in `.data`, so the words are elements of a constant aggregate. The unit defines them as
`const f32 D_800A0FA0[2] = { 0.55f, 0.55f }`, read as `[0]` and `[1]`; the `0.05` words are literals and not further elements: with one
`const f32[4]` or `[5]` holding them too the function differs in 68 code words (the array's address is loaded once),
and with a second `const f32[2]` for them in one word (the operand order of `add.s` at `0x150DFD44`). That the two
`0.55` words are one array of two is not shown: a `static` array, a `const` struct of two `f32` and two arrays of
one element give the same code and bytes. The object's `.rodata` is the array, the three literals and twelve zero bytes; it is placed whole at
`0x800A0FA0` (20 bytes). Measured on the compiled object (`romcheck`): the code of the three functions and the 20
bytes equal the ROM. The last of the five, `0x800A0FB0`, is followed directly by `game_10D7B0`'s
first literal at `0x800A0FB4`, off a 16-byte address, where two objects would be separated by alignment padding: the
two units' functions were compiled in one object ([criterion](game_rodata_tables.md)). The two tables in front
(`0x800A0F70`-`0x800A0FA0`), which only `game_10D7B0` reads, agree with that without showing it, because they start
and end on 16-byte addresses. The units are not merged here.

`light`, which was not among the units the method above covered, was converted on 2026-12-24:
sixteen literals at `0x800A6AD4`-`0x800A6B14`, one reader per word, in function order after the switch tables of
`func_151604A0`; its placement grew from `0x800A6690`-`0x800A6AD4` to `0x800A6690`-`0x800A6B14`
([record](effects_light_jump_tables.md)). Checked on the object alone (code and whole `.rodata` against the ROM).

`game_19F150` was converted in part on 2026-12-24: the three words at `0x800A7144`-`0x800A7150` are literals of
`func_151725FC` and its placement grew from `0x800A6FD0`-`0x800A7144` to `0x800A6FD0`-`0x800A7150`. The next three
words followed the same day ([below](#words-that-needed-another-source-form)).

`game_1A1B40` got a new placement on 2026-12-24: `0x800A7160`, 8 bytes, 2 literals. Both words (`-10000.0f`,
`0.017453292f`) are read only by `func_15174690`, in order of use; they start at a 16-byte address and eight zero
bytes follow up to `game_1A20A0`'s tables at `0x800A7170`. The function's code is unchanged with the literals.

`game_1C0B10` left the list above on 2026-12-24. Its ten remaining words, `0x800A81E4`-`0x800A820C`, are literals of
`func_151937F4` (1), `func_151938E4` (1) and `func_151938FC` (8), in function order after the nine it owned; the
placement grew from `0x800A81C0`-`0x800A81E4` to `0x800A81C0`-`0x800A820C`. The code size changed because
`340.0f * 0.001f` folds into one constant; written with a random range of zero,
`(func_150ADA68() * 0.0f + 340.0f) * 0.001f`, the function compiles to the ROM's code
([record](game_1c0b10_float_constants.md)).

`game_188440` left the list above on 2026-12-24 too. The six words before its placement, `0x800A6420`-`0x800A6438`,
are literals of its first function, `func_1515AF90`; the placement now starts at `0x800A6420` and runs to
`0x800A646C`. As in `game_1C0B10`, the code size changed because `195.0f * 0.001f` folds; written
`(func_150ADA68() * 0.0f + 195.0f) * 0.001f` the function compiles to the ROM's code
([record](game_188440_float_constants.md)).

`blood` (effects/blood), a split-layout unit that reads tables too and so never stood in the list, was converted on
2026-12-24. Its 38 extern floats were the words between its placed pieces: `0x800A45B0`, `0x800A45B4`,
`0x800A461C`-`0x800A4630`, `0x800A481C`-`0x800A4870`, `0x800A48F8`, `0x800A48FC` and `0x800A4938`-`0x800A494C`.
Order check: only the unit's code reads them, each word has one reading function, every function's words are
contiguous, and the functions stand in code order between the literals and switch tables the unit already owned
(`func_15134CEC`, `func_15135670`, then the owned words of `func_151356D4`, `func_15135DD0` and `func_15136404`;
`func_15136A50`, `func_15136AE4` and `func_15136C3C` before the owned words of `func_15136F50`; `func_1513783C`,
`func_15137E10`, `func_15137F30`, `func_151382E0`, `func_15138424` and `func_151389A8` between the two switch
tables; the two words of `func_15139578` after the owned ones of `func_15138E98`; the six of `func_1513A24C`
after the owned ones of `func_15139D74`). Equal words inside one function
(`0.001f` twice in `func_1513783C`; in `func_15138424` `0.001f` in three statements and `24496.0f` and
`-12248.0f` in two)
are separate uses and the compiler emits each. Every use took the shortest literal that gives the ROM word and
no function's code changed. The object's `.rodata` is 0xC50 bytes; its ranges from offset 0x840 on are now two
switch tables and three literal ranges, each equal to the ROM, and together with the tables in front the compiled
`.rodata` equals the ROM from `0x800A4118` to `0x800A49B8`
([placements](game_rodata_literal_sub_pools.md)). The unit kept its split layout then, because the 20 fragment
profiles at `0x800A3FD8`-`0x800A4118` were not defined in it; they are since, and the unit has one whole
placement ([record](game_blood_fragment_profiles.md)).

`game_F5D80`, a split-layout unit with a table, was converted on 2026-12-24: its 25 extern floats (`0x800A0528`,
`0x800A0570`-`0x800A059C` and `0x800A05AC`-`0x800A05D8`) are literals of `func_150C88D0`, `func_150C99B4`,
`func_150C9DC4`, `func_150CAA04` and `func_150CADD0`. `func_150CADD0` has its last product written in a chained
store, as `func_150C9DC4` has (stored through a local, the product grew the frame by 8 bytes), and
`func_150CAA04` stores its size directly after computing it (with the stores after the position copies, the
literal changes the float register numbering). The object's `.rodata` is then one piece equal to the ROM and the
unit has a whole placement again ([record](game_f5d80_float_constants.md)).

`game_1483E0`, a split-layout unit with two switch tables, was converted on 2026-12-24: its 20 extern floats and
one extern double (22 words at `0x800A3188`-`0x800A3194`, `0x800A31BC`-`0x800A31C8`, `0x800A31D0`-`0x800A31F4` and
`0x800A3208`-`0x800A3214`)
are literals of nine functions without a change to any function's code; `0x800A3208` is the double `0.01` of
`func_1511D9E4`. The object's `.rodata` is then one piece equal to the ROM and the unit has a whole placement
again ([record](game_1483e0_jump_table.md)).

`game_40490`, a split-layout unit with tables and a switch table, was converted on 2026-12-24: its 19 extern
floats (`0x80096640`-`0x80096684` and `0x800966B4`) are literals of seven functions. Six keep their code as it
was; `func_150142EC` needed its two reads of `arg0->unk_20` written directly instead of through a local copy
(with the copy, the literal form moves two products behind a call). The object's `.rodata` is then one piece
equal to the ROM and the unit has a whole placement again ([record](game_40490_float_constants.md)).

`game_1EF500`, a split-layout unit, was converted in part on 2026-12-24: 13 of its 14 extern floats
(`0x800AAA34`, `0x800AAA3C`-`0x800AAA60`, `0x800AAA80` and `0x800AAA84`) are literals of five functions without
a change to any function's code. `0x800AAA30` (0.1, `func_151C2050`) followed the same day
([below](#words-that-needed-another-source-form)).

`game_B4080`, a split-layout unit, was converted on 2026-12-24: its six extern floats (`0x8009DA00`-`0x8009DA10`
and `0x8009DA8C`) are literals of `func_150883B0`, `func_15088D58`, `func_150891E8`, `func_150896EC` and
`func_1508D850` without a change to any function's code. Order check: only this unit's code reads them, one
function each, in code order; the five at `0x8009DA00` stand between the literals of `func_15087350` and the
double of `func_150896EC` at `0x8009DA18`, and the compiler's alignment word for that double is the zero word
`0x8009DA14`; `0x8009DA8C` stands between the literals of `func_1508CAD8` and `func_1508DC24`. The unit keeps
its split layout, because its object writes the format string of `func_1508A6FC` first and the ROM has it at
`0x8009DA20` ([placements](game_rodata_literal_sub_pools.md)).

`actor_movement_combat_and_animation` stood in neither list (it had a split layout and reads tables). On 2026-12-24 its 45 remaining extern
floats (`0x80099440`-`0x80099484`, `0x800994A8`-`0x800994D8`, `0x8009950C`-`0x8009953C`, `0x80099690`) became
literals of the 20 functions that read them. Forty-three keep their function's code as plain replacements.
`func_1505A184` and `func_1505D34C` do not as they stood: each had a local that the ROM never stores (a height, a
struct of three values), and with the literal the frame grew by eight bytes. Without those locals, with
`angle = ... * literal;` passed to the sine and the cosine call, both compile to the ROM's code. The unit's `.rodata` is now one
whole placement at `0x80099420` ([record](game_83300_float_constants.md#whole-placement-2026-12-24)).

`camera_camera` (split layout, reads tables) had 38 extern floats between its ranges. On 2026-12-24 they became
literals of the 15 functions that read them (`0x800A34D0`-`0x800A3528`, `0x800A3530`-`0x800A3554`, `0x800A3580`,
`0x800A35A0`-`0x800A35AC`). Thirty-six are plain replacements that leave every instruction as it was. The two
`0.017453292f` words of `func_15125A6C` (`0x800A3550`, `0x800A3554`) grew the frame by eight bytes as long as the
function kept three locals that held the constants `138.0f`, `46.0f` and `96.0f`; the ROM stores none of them, and
with the constants written in the expressions the function compiles to the ROM's code. The object's `.rodata` is
then 0x100 bytes equal to the ROM at `0x800A34B0`-`0x800A35B0`, and the unit has one whole placement
([placements](game_rodata_literal_sub_pools.md#placements)).

`game_90840` (split layout, reads tables): on 2026-12-24 its four extern floats `0x80099790`-`0x8009979C` became
literals of `func_15063FA0` without a change to the function's code, and with them the unit's `.rodata` is one whole
placement at `0x800996A0` (0x364 bytes) and needs no split layout
([record](game_rodata_literal_sub_pools.md#placements)).

`ground_effects_and_render_helpers` (split layout, reads tables): on 2026-12-24 its 16 extern floats (`0x800A5470`, `0x800A5474`,
`0x800A5624`, `0x800A5628`, `0x800A5644`, `0x800A5694`-`0x800A569C`, `0x800A56A4`-`0x800A56B0`,
`0x800A56BC`-`0x800A56C8`) became literals of the eleven functions that read them, without a change to any
function's code; `func_1514462C` loses its two block-scope `extern` declarations. The unit keeps a split layout,
now of twelve ranges ([placements](game_rodata_literal_sub_pools.md#placements)): its second run of tables stands at
`0x800A5480`, after the literals of `func_15142180` and two zero words, so the unit holds more than one original
object and its `.rodata` is not one piece. Three zero words (`0x800A5478`, `0x800A547C`, `0x800A56CC`) are read by
no code and stay unplaced.

`effects_sight` (split layout, reads tables): on 2026-12-24 its 13 extern floats (`0x800AAC38`, `0x800AAC3C`,
`0x800AAC50`, `0x800AAC54`, `0x800AAC7C`, `0x800AAE88`, `0x800AAEA8`-`0x800AAEB8`, `0x800AAED4`, `0x800AAED8`)
became literals of the eight functions that read them, without a change to any function's code. `func_151C9198`
uses `0x800AAC7C` (`0.4f`) twice and the compiler emits one word for both, as the ROM has. The unit's seven ranges
became five ([placements](game_rodata_literal_sub_pools.md#placements)); it stays split because its second run of
tables (`0x800AAC80`) follows the first literal range. The zero word `0x800AAEDC` is read by no code and stays
unplaced.

`game_AEB40` (split layout): on 2026-12-24 its five extern floats became literals without a change to any function's
code: `0x8009CBE0` (`func_15081690`, the unit's first function, in front of the `func_15081E78` table) and
`0x8009CC30`-`0x8009CC3C` (`func_150825C0`, between the `func_15081E78` literal and the `func_150829D8` table). The
unit now has six ranges ([placements](game_rodata_literal_sub_pools.md#placements)) covering
`0x8009CBE0`-`0x8009CDCC` except the zero word `0x8009CC2C`, which no code reads and which stays unplaced; because
of that word the unit's `.rodata` is not one piece.

`game_981E0` (split layout, reads tables) had 56 extern floats between its ranges, in five runs:
`0x80099C34`-`0x80099C48`, `0x80099D44`-`0x80099D50`, `0x80099E98`-`0x80099EA8`, `0x80099F2C`-`0x80099F4C` and
`0x8009A094`-`0x8009A110`. On 2026-12-24 fifty-four became literals of the 28 functions that read them, as plain
replacements that leave every instruction as it was; the order check passes for all five runs. `0x8009A0F4` in
`func_15074A94` and `0x8009A0DC` in `func_15073FA0` followed the same day with another form of each function
([below](#words-that-needed-another-source-form)). The unit's layout has thirteen
ranges ([placements](game_rodata_literal_sub_pools.md#placements)) and covers `0x80099AD8`-`0x8009A114`.

`game_1A20A0`'s last extern word, `0x800A7178` (`0.01f`), became the literal of its only reader `func_15175390` on
2026-12-24. The word stands between the literal of `func_15174BF0` and the pool of `func_15175958`, in function
order, and the function's code is unchanged. The unit's `.rodata` is now one piece, `0x800A7170`-`0x800A71BC`, and
it left the split tool ([record](game_1a20a0_float_constants.md)).

`menu_and_match_flow`'s three extern words, `0x800ABA2C`-`0x800ABA38` (`0.87f`, `0.000001f`, `0.011111111f`), became
literals of their only reader `func_151E4EE8` on 2026-12-24, between the pool of `func_151E3344` and the table of
`func_151E565C`, in function order; the function's code is unchanged. The unit's `.rodata` is now one piece,
`0x800AB570`-`0x800ABA90`, and it left the split tool ([record](game_20b0d0_jump_table.md)).

`game_1F2730`'s eight extern words became literals on 2026-12-24: `0x800AAABC`-`0x800AAACC` (`1001.0f`, `0.01f`,
`0.1f`, `359.0f`) of `func_151C5588` and `0x800AAAF0`-`0x800AAB00` (`0.703f` of `func_151C5F44`; `-0.208f`,
`0.085f`, `0.970632f` of `func_151C61A0`). Each group stands where its function's literals fall in function order,
and the three functions' code is unchanged. The unit is one piece of `.rodata` since 2026-12-25, when the unread
word `0x800AAAD8` between its literals got its source form ([record](game_rodata_literal_sub_pools.md)).

`game_11D830`'s 36 extern words became literals on 2026-12-24: `0x800A1838`-`0x800A1854` (`func_150F03F8`),
`0x800A1858`-`0x800A1878` (`func_150F0A24`, `func_150F0BEC`, `func_150F0E48`), `0x800A1898`-`0x800A18B8`
(`func_150F16DC`) and `0x800A18E8`-`0x800A191C` (`func_150F1A00`, `func_150F1B48`, `func_150F1D10`). Every word
has one reader, the groups stand in function order around the literals the unit already owned, and all eight
functions keep their code. The comparison in `func_150F1B48` is written `(f32)value > -6553.6f`; the earlier
constant-first order gives the same code. The unit keeps a split layout, three ranges, because its
`func_150F1D10` tables stand between its literals ([placements](game_rodata_literal_sub_pools.md)).

`game_F9430`'s nine extern words became literals on 2026-12-24: `0x800A06CC` of `func_150CC6B8` and
`0x800A06DC`-`0x800A06FC` of their only reader `func_150CCA7C`, directly after the other three words of
`func_150CC6B8`. Seven are plain replacements; the last `0.001f`
changes the frame as a plain replacement, and the function compiles to the ROM's code with the product written at
the stores, `packet.size0 = packet.size1 = size * 0.001f;`. The word `0x800A06CC` (`401.0f`, `func_150CC6B8`)
changes register numbers in ten or twelve words while the two stores of `size` follow the position copies; with
the stores directly after the assignment the function compiles to the ROM's code. The object's `.rodata` is then
one piece equal to the ROM at `0x800A0640`-`0x800A06FC` and the unit has a whole placement again
([record](game_f9430_float_constants.md)).

`actor_look_targets`'s extern word `0x80098250` (`-99999.0f`) became the literal of its only reader `func_15036C70` on
2026-12-24. The word stands after the unit's tables and before the jump table of `func_15036CE8`, where the first
literal of the unit's first function falls. A plain replacement moves the constant's load by one instruction; the
loop written over the block's two arrays compiles to the ROM's code. The unit's `.rodata` is now one piece,
`0x80097D90`-`0x800986F0`, and it left the split tool ([record](game_64120_float_constant.md)).

`game_5D2C0`'s extern word `0x80097B68` (`-10000.0f`) became the literal of its only reader `func_150333A8` on
2026-12-24, after the unit's last jump table; the function's code is unchanged and the unit's split layout gained
an eleventh range. Its other extern word, `0x800970DC` (`0.008333334f`, `func_15031E7C`), followed the same day
([below](#words-that-needed-another-source-form)).

`game_FE850` left the list above on 2026-12-24. Its four words are literals now: `0x800A08B0`-`0x800A08BC`
(`0.99f`, `0.97f`, `0.95f`, in order of use in `func_150D13A0`) and `0x800A08C0` (`0.2489f`, an argument of
`func_150D149C`). Order check: one reader per word, the first function's three words are contiguous and stand
before the last function's word. Both functions keep their code. Between the two runs stands a zero word, and each
run starts on a 16-byte address, so the unit holds two original objects; it got a split layout of two literal
ranges and no boundary is changed ([placements](game_rodata_literal_sub_pools.md)).

`lights_and_zone_actions`, which was not a float-only unit and so stood in neither list, was converted on 2026-12-24: the
words `0x800A6530` (`0.071f`, `func_1515F850`) and `0x800A6534` (`0.01f`, `func_1515FC60`) are literals now. Order
check: one reader per word, in function order, after the two words the unit owned (`func_1515F040`,
`func_1515F0AC`, `0x800A6520`-`0x800A6528`). Both functions keep their code. Eight zero bytes stand between the
owned words and the new ones, and both runs start on a 16-byte address, so the unit holds two original objects;
its placement became a split layout of two literal ranges and no boundary is changed
([placements](game_rodata_literal_sub_pools.md)).

`game_14EE80` left the list above on 2026-12-24. Its word `0x800A3430` (`0.017453292f`) is a literal of its only
reader `func_15121C00`, the function after `func_151219D0`, whose two words the unit owned (`0x800A3420`); the
function's code is unchanged. Eight zero bytes stand between the owned words and the new one, which starts on a
16-byte address, so the unit holds two original objects; its placement became a split layout of two literal
ranges and no boundary is changed ([record](game_14ee80_float_constants.md)).

`placed_object_update_and_draw`, which was not a float-only unit and so stood in neither list, was converted on 2026-12-24: the
word `0x800A2F60` (`182.04445f`) is a literal of its only reader `func_1511473C`, a later function than
`func_15112520`, whose two words the unit owned (`0x800A2F50`); the function's code is unchanged. Eight zero bytes
stand between the owned words and the new one, which starts on a 16-byte address, so the unit holds two original
objects; its placement became a split layout of two literal ranges and no boundary is changed
([record](game_13f9d0_float_constants.md)).

`game_3F820`, which stood in neither list, was converted on 2026-12-24: the word `0x80096560` (`20000.0f`) is a
literal of its only reader `func_15012370`, the unit's first function; the function's code is unchanged. The word
stands before the one the unit owned (`0x80096570`, `func_150124A0`, its last function), in function order, with
twelve zero bytes between them and both on 16-byte addresses, so the unit holds two original objects; its
placement became a split layout of two literal ranges and no boundary is changed
([record](game_3f820_float_constant.md)).

`game_FB060` left the list above on 2026-12-24 and got a new placement: `0x800A07B0`, 52 bytes, 13 literals. Order
check: only this unit's reference code reads the words, one function each, in function order (`3000.0f` of
`func_150CDBB0`; `401.0f`, `0.1f`, `1.0196f`, `0.95091f` of `func_150CDCF4`; `0.2f`, `0.1f` three times, `311.0f`,
`-1217.0f` and `0.001f` twice of `func_150CDF10`). As plain replacements eleven words keep the code. `401.0f`
changes register numbers in twelve words of `func_150CDCF4` while the two stores of `size` follow the position
copies; with `packet.size0 = size; packet.size1 = size;` directly after the assignment the function compiles to the
ROM's code, as `func_150CC6B8` of `game_F9430` does. The ROM stores the position before the size with either source
order, so its store order does not show the source order; the register numbers do. The last `0.001f` grows the
frame of `func_150CDF10` by eight bytes when the product is assigned to `size`; with the sum in `size` and
`packet.size0 = packet.size1 = size * 0.001f;` after the two zero stores, as `func_150CCA7C` has, the function
compiles to the ROM's code. The object's `.rodata` is the 13 words and twelve zero bytes; the zero words
`0x800A07E4`-`0x800A07EC` up to `game_FB600` are read by no code and are not placed. Checked on the object alone
(code and the 52 bytes against the ROM).

`game_E0F60` was not in the list above: it takes the address of one of its symbols. On 2026-12-24 its six extern
floats `0x8009FBCC`-`0x8009FBE0` became literals of `func_150B3C0C` without a change to either function's code,
together with the definition of the point at `0x8009FBC0` in front of them
([tables](game_rodata_tables.md#tables)). Order check: only this unit's reference code names the seven symbols;
the address-taken object stands first, as a const definition does in an object, and the six words follow in the
order `func_150B3C0C` uses them. The literals are the shortest that round to the ROM words (`1.9530001f`, `3.736f`,
`0.94000006f`, `2.223f`, `2.6599998f`, `1.8499999f`); three of them stand one unit beside a short decimal, and what
expression the source had is not shown. New placement `0x8009FBC0`, 36 bytes.

`game_C1D70` left the list above on 2026-12-24 and got a new placement: `0x8009DEA0`, 4 bytes, one literal
(`0.017453292f`), read only by `func_15094AB8` (`lwc1` at `0x15094AD8`); the unit has no other `.rodata`, the word
starts at a 16-byte address and twelve zero bytes follow up to `game_C2350`. The ROM's frame is 0x40 bytes, with the
angle in radians saved at `0x24(sp)` across the sine call and the sine at `0x34(sp)` across the cosine call; the
half sizes are recomputed in the loop and never stored. With the `extern` read the function had eight locals
(`halfWidth`, `halfHeight`, `sine`, `cosine`, `centerX`, `centerY`, `angle`, `i`) whose slots gave those offsets.
With the literal the compiler no longer keeps the product in the local's slot and saves it in a slot of its own
below the locals: the same eight locals give a 0x48 frame (15 words differ); without `halfWidth` and `halfHeight`
the frame is 0x40 but the two slots are `0x20` and `0x3C` (4 words); with `centerX`, `centerY` declared in front and
`angle` kept, the angle's slot is `0x20` (2 words); with the product assigned to `arg3` the frame is 0x30. The
function compiles to the ROM's code with five locals, two of them declared before `sine`, and the conversion
written in both calls (`func_15047D60(arg3 * 0.017453292f)`, `func_15047C00(arg3 * 0.017453292f)`); the compiler
computes it once and emits one word. Which two locals stand before `sine` is not shown (`centerX`, `centerY` and
`i`, `cosine` both match). Checked on the object alone (code and the word against the ROM).

`game_FC410` left the list above on 2026-12-24 and got a new placement: `0x800A0830`, 8 bytes, two literals of its
only function `func_150CEF60`, in order of use: `0.017453292f` (`lwc1` at `0x150CEF78`) and `-1805.0f` (`lwc1` at
`0x150CEFF0`). The first is a plain replacement. The second is not: the ROM loads the word and converts it to an
integer at run time (`trunc.w.s` at `0x150CF000`), and `(s16)(s32)-1805.0f` is folded into `li a3,-1805` (four
instructions fewer). The function holds its other constants in locals (`originX = -1.0f`, `originZ = 44.0f`,
`76.0f`, `241.0f`), and the ROM subtracts those at run time as well; with the depth held the same way,
`z = -1805.0f;` and `(s16)(s32)z` as the last argument of `func_150A3444`, the function compiles to the ROM's code.
The assignment matches beside the other four and after the two subtractions; the local is declared last, and its
position among the declarations is not shown, since the ROM never stores it. The zero word `0x800A082C` in front
follows `game_FBBF0`'s last literal up to the 16-byte boundary and is not placed. `game_FC4F0`'s literal follows
directly at `0x800A0838`, off a 16-byte address, where two objects would be separated by alignment padding
([criterion](game_rodata_tables.md)); the units are not merged here. Checked on the object alone (code and the two
words against the ROM).

`game_E2E00` was not in the list above: it also takes the address of a table. On 2026-12-24 its nine extern floats
`0x8009FC98`-`0x8009FCB8` became literals without a change to any function's code: `0.10824f` twice in
`func_150B5950` (two comparisons; the compiler emits both words), `10.08f`, `-1.353f`, `0.731f` in `func_150B5A3C`
and `15.88f`, `36.1f`, `-3.6030002f`, `2.1660001f` in `func_150B5C38`. Order check: only this unit's reference code
reads the words, one function each, in function order. The object's `.rodata` is the 36 bytes and twelve zero
bytes; `game_E35C0`'s literals follow directly at `0x8009FCBC`. With the literals placed, the five tables in
front of them (`0x8009FC60`-`0x8009FC98`, until then in a data-only file) are defined in the unit, and its `.rodata`
is one placement at `0x8009FC60`, 0x5C bytes ([tables](game_rodata_tables.md#tables)).

`game_15B5F0` got a new placement on 2026-12-24: `0x800A3720`, 4 bytes, one literal (`-10000.0f`), read only by
`func_1512E140` (`lwc1` at `0x1512E45C`, a comparison with `actor->unk360`); the word is a plain read, not an
address. It starts at a 16-byte address after `game_15B200`'s literals and eight zero bytes, and twelve zero bytes
follow. The comparison is written `actor->unk360 != -10000.0f`; the earlier constant-first order gives the same
code with the literal too. The function's code is unchanged.

`game_15B960` left the list above on 2026-12-24 and got a new placement: `0x800A3730`, 4 bytes, one literal
(`3.1415927f`), read only by the unit's only function `func_1512E4B0` (`lwc1` at `0x1512E554`). The word starts at a
16-byte address; three zero words stand before it and three after it, up to `game_15BD90`'s literal. The ROM's
frame is 40 bytes, with the angle in radians saved at `0x18(sp)` across the sine call. With the `extern` read the
function had six locals: a copy of its parameter, a `register` flag, and locals for the angle in radians and the
sine product. With the literal the same body has a 56-byte frame (seven instructions, all stack offsets). With the
parameter typed `struct108 *`, the conversion `((f32)angle * 3.1415927f) / 1800.0f` written in both calls and no
local for either product, the frame is 40 bytes and the function compiles to the ROM's code; the compiler computes
the conversion once and emits one word. A local for the angle alone, or one for the sine product alone, changes the
stack offsets again. The `register` keyword makes no difference and was dropped. Checked on the object alone (code
and the word against the ROM).

`game_14F130` left the list above on 2026-12-24 and got a new placement: `0x800A3440`, 24 bytes, six literals of its
only function `func_15121C80`, in the order it uses them: `0.017453292f` (`lwc1` at `0x15121DEC`), `0.02f`
(`0x15121E78`), `999.0f` (`0x15121F1C`), `2.8f` (`0x1512204C`), `2.2f` (`0x15122058`) and `0.017453292f` again
(`0x15122088`; the two branches do not share the word). Order check: no other reference code names the six words;
they start at a 16-byte address, and two zero words follow up to `game_14F580`'s first word. A plain replacement
changes one instruction, the comparison of the target's yaw with `999.0f` (`c.eq.s` at `0x15121F24` with its operands
exchanged), while the yaw and the `999.0f` are held in the locals `speed` and `limit`, and exchanging the operands in
the source does not change it. With the test, the copy and the store written on the field itself
(`if (arg0->target->yaw != 999.0f)`), the function compiles to the ROM's code; the two locals keep only their use as
speed and limit. Checked on the object alone (code and the 24 bytes against the ROM).

`camera_swim_and_follow` was converted on 2026-12-24: seven words `0x800A3480`-`0x800A349C` are literals of `func_15122440` and
`0x800A34A0` is one of `func_15122980`. The zero word `0x800A349C` and the 16-byte start of the second run show two
original objects, so the unit has a split layout of two pieces and its code boundary is unchanged
([placements](game_rodata_literal_sub_pools.md)). `func_15122440` loads `2.2f` twice and adds the two; with
`rate = 2.2f;` before the branches and `rate *= 2.0f;` in one of them it compiles to the ROM's code, while the
literals in place of the symbols in the sum change 242 words. Checked on the object alone.

Six more units were converted on 2026-12-24, each compared on its own object:

- `game_F8590`: two points (`0x800A05E0`, `0x800A05EC`, handed to `func_15143134`) and 15 literals, one whole
  placement at `0x800A05E0`. `func_150CB800` stores its size in a chained store of the whole expression before the two
  zero stores, and `func_150CBABC` stores `size` directly after the assignment; with the former statement order the
  literals change 47 and 10 words. The siblings in `game_F5D80` and `game_F9430` have the same two forms.
- `game_E8C10`: six literals of `func_150BD954` (`0x8009FFD0`), plain replacements. They start a second object after
  the data-only file at `0x8009FF40`, so the unit has two pieces.
- `game_14F580`: five literals, plain replacements, in two pieces (`0x800A3460`, `0x800A3470`).
- `game_7FC10`: seven of eight literals, plain replacements. `0x80099360` (`0.1f`) of `func_150528C8` followed the same
  day with another form of the function ([below](#words-that-needed-another-source-form)). The unit's `.rodata` is one
  piece, `0x80099348`-`0x80099368`, and is not in the split tool.
- `game_193430`: `0x800A6C94` of `func_15165F80`. With the literal, the raw cursor loops give a frame eight bytes off.
  Written with the unit's own vertex type and one loop counter, as `func_15166118` beside it is, and with the angle
  expression in both calls, the function compiles to the ROM's code. The word is not on a 16-byte address, so its
  object starts at the 17 bytes of `0xFF` at `0x800A6C80`; no code reads those; the unit defines them since 2026-12-24 ([unread data](game_unread_data.md)).
- `game_B21B0` (now `game_B2220`): two literals behind the model groups ([record](game_b21b0_jump_table.md)).

## Words that needed another source form

A plain replacement changed the code of these functions. On 2026-12-24 another form of the function was found for
each, and the words are literals now. In each the earlier source held a value in a local, or a literal behind a
pointer, that the new form reads where it is used.

| Unit | Words | Function | Form that keeps the ROM's code |
| --- | --- | --- | --- |
| `game_EF410` | `0x800A0268` (`8500.0f`) | `func_150C2424` | the literal in both arguments, in place of a pointer to the word |
| `game_19F150` | `0x800A7150` (`0.017453292f`) | `func_151725FC` | the loop multiplies by `size` itself, without a float copy; the angle's local stands where the copy was |
| `game_19F150` | `0x800A7154` (`0.017453292f`) | `func_15172B20` | the conversion written in both calls, without a local |
| `game_1EF500` | `0x800AAA30` (`0.1f`) | `func_151C2050` | the scene id read from the track in each comparison, without the two scene locals |
| `game_476D0` | `0x800968E0` (`0.8f`) | `func_1501A220` | `D_800BE63C - 2.0f` written in both uses, without a local |
| `game_5D2C0` | `0x800970DC` (`0.008333334f`) | `func_15031E7C` | `animationTime` read from the object in each use, without a local |
| `game_981E0` | `0x8009A0F4` (`0.3f`) | `func_15074A94` | a local for `unk148 - 0.3f`, in place of a pointer to the word and a copy of `unk148` |
| `game_981E0` | `0x8009A0DC` (`182.04445f`) | `func_15073FA0` | `D_800CC2D0[index]` in each use, without the pointer `obj`; a local for the extension around the call |
| `game_7FC10` | `0x80099360` (`0.1f`) | `func_150528C8` | `actor->unk226` in each use, without the copy `count`; `width` stands where the copy was |
| `effects/effects_sfx_w1_bee_cavern` | `0x800A0068` (`0.128f`) | `func_150BE2E8` | the new position in three locals before the three stores |

Where a local's position among the declarations matters (`game_19F150`, `game_1EF500`), only the position that gives
the ROM's stack offsets is shown to fit; its name is not known. `game_19F150`'s third word, `0x800A7158`
(`-10000.0f`), is a plain replacement in `func_15172B20`.

The placements that follow from these words:

- `game_EF410` had one placement for the twenty literals of `func_150C2C00`. Its other 42 float words are plain
  replacements except the one above, and the unit has a split layout of three pieces
  ([record](game_ef410_float_constants.md)).
- `game_5D2C0` and `game_1EF500` are one piece now, `0x80096F40`-`0x80097B6C` and `0x800AA9D0`-`0x800AAA88`, and left
  the split tool.
- `game_19F150` ends at `0x800A715C`, `game_476D0` starts at `0x800968E0`, and `game_981E0`'s
  last three ranges are one, `0x8009A094`-`0x8009A114`.
- `effects/effects_sfx_w1_bee_cavern` got a split layout of two pieces: the two literals of `func_150BDF0C` at
  `0x800A0000`, and the one of `func_150BE2E8` with the fourteen of `func_150BE494` at `0x800A0068`. All but the one of
  `func_150BE2E8` are plain replacements.
- `game_7FC10` is one piece, `0x80099348`-`0x80099368`, and left the split tool.

The forms of the last three functions rest on what the compiler does with each (`./conker uopt-listing show` prints it):

- `func_150528C8` (`game_7FC10`): the ROM computes the width before it moves the first argument. uopt puts
  `count * 0.1f` in place of `width` at its first use, after that move, when the expression reads only locals and
  constants; it keeps the assignment where it stands when the expression reads memory. The `extern` read had supplied
  that memory read; `actor->unk226 * 0.1f` does too. The test `mode != 2 && actor->unk226` has no `!= 0`: with it the
  compiler keeps the byte in a second register.
- `func_15073FA0` (`game_981E0`): the ROM shows a block that ends after the store of `y_velocity`. A local declared in
  that block gives the block and takes one stack word, and the frame has no word left for it. Without `obj` it fits:
  the compiler keeps the address of `D_800CC2D0[index]` in the same register by itself. The unit writes
  `D_800CC2D0[index].` in other functions as well. `model` stands among the function's locals before the six
  coordinates, where the offsets of those need one more word than `actor`. Which value the block's local held is not
  shown: the extension pointer and `height * 4` both give the ROM's code.
- `func_150BE2E8` (`effects/effects_sfx_w1_bee_cavern`): the ROM loads `1.0f` twice. uopt splits a long run of
  statements into blocks; with the products written in the three stores the split falls between the second and the
  third store, and the comparison lies in a block with free registers, so both uses of `1.0f` share one. With the
  position in locals before the stores, all six coordinates live into the block of the comparison, no register is
  free there, and `1.0f` is loaded at each use. `s32` locals, or further locals for the three differences, give the
  same code; the plain `f32` form is used.
