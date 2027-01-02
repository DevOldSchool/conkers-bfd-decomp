# US game_79F10 player actor update, tilt and drift constants

`player_movement_and_slopes.c` owns the 78 literal words 0x80099204..0x8009933B of four functions, in
function order. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) supplies the
values below.

`func_1504CB98` is the per-frame update of a player-controlled actor. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_79F10/func_1504CB98.s` address the 53 words
0x80099204..0x800992D7, one pair per word. In address order they hold:

| Start | Words | Values |
| --- | --- | --- |
| 0x80099204 | `3F19999A 451EC000 3DCCCCCD 43360B61 3F690453 3ECCCCCD` | `0.6f`, `2540.0f`, `0.1f`, `182.04445f`, `0.91022223f`, `0.4f` |
| 0x8009921C | `3CC90FDB 3F690453 43360B61 3C23D70A 3F4CCCCD 3E99999A` | `0.024543693f`, `0.91022223f`, `182.04445f`, `0.01f`, `0.8f`, `0.3f` |
| 0x80099234 | `3F19999A 3F8CCCCD 3F59999A 3E19999A 3F19999A 3E8A3D71` | `0.6f`, `1.1f`, `0.85f`, `0.15f`, `0.6f`, `0.27f` |
| 0x8009924C | `3F4CCCCD 3E4CCCCD 3F266666 404CCCCD 3D75C28F 3DCCCCCD` | `0.8f`, `0.2f`, `0.65f`, `3.2f`, `0.06f`, `0.1f` |
| 0x80099264 | `3F733333 3DA3D70A 3CCCCCCD 43360B61 3E0F5C29 3E4CCCCD` | `0.95f`, `0.08f`, `0.025f`, `182.04445f`, `0.14f`, `0.2f` |
| 0x8009927C | `3E4CCCCD 3DCCCCCD 3ECCCCCD 3E99999A 3F19999A 3E99999A` | `0.2f`, `0.1f`, `0.4f`, `0.3f`, `0.6f`, `0.3f` |
| 0x80099294 | `3F19999A 3C23D70A 3F19999A 46EA6000 C61C4000 C61C4000` | `0.6f`, `0.01f`, `0.6f`, `30000.0f`, `-10000.0f`, `-10000.0f` |
| 0x800992AC | `C61C4000 C61C4000 3F333333 C61C4000 3CCCCCCD C60CA000` | `-10000.0f`, `-10000.0f`, `0.7f`, `-10000.0f`, `0.025f`, `-9000.0f` |
| 0x800992C4 | `C61C4000 C61C4000 C019999A 3ECCCCCD C61C4000` | `-10000.0f`, `-10000.0f`, `-2.4f`, `0.4f`, `-10000.0f` |

The C literals of the function produce exactly these words in this order. Several
values repeat in separate words; the compiler produces the same repetition from the C
source. For 0.1 (0x8009920C, 0x80099260, 0x80099280) that needs two spellings, `0.1` for the
first and last word and `0.1f` for the middle one; the ROM does not show the spelling. No
other function in the reference assembly and no other unit refers to an address in this
range; the word before it, 0x80099200, is an external symbol of `actor_and_player_updates.c`.

`func_150511E8` eases an actor's pitch and roll toward the surface slope and sets its tilt
heading. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_79F10/func_150511E8.s`
(`15051220`/`15051224` through `1505121C`/`15051514`) address the eleven words
0x800992D8..0x80099303, one load per word. They hold `3F333333 3E99999A 3F333333 3F666666
3E4CCCCD 3F19999A 3DB851EC 3E4CCCCD 3F4CCCCD 3D4CCCCD 3DCCCCCD`, exactly `0.7f`, `0.3f`,
`0.7`, `0.9f`, `0.2f`, `0.6f`, `0.09f`, `0.2f`, `0.8f`, `0.05f` and `0.1f`, the literals of
the C source in that order. The two 0.7 words are separate in the ROM. The compiler merges
two equal spellings inside one function, so the source writes one as `0.7f` and one as
`0.7`; the ROM does not show which one had which spelling.

`func_15051558` updates an actor's tilt, pitch and roll drift. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_79F10/func_15051558.s` (`15051578`/`1505157C` through
`1505205C`/`1505208C`) address the eleven words 0x80099304..0x8009932F, one load per
word. They hold `3E4CCCCD 3FB33333 418F3333 3E19999A 3C1374BC 3E4CCCCD 3C656042 3E4CCCCD
3F4CCCCD 3ECCCCCD 3C23D70A`, exactly `0.2f`, `1.4f`, `17.9f`, `0.15f`, `0.009f`, `0.2f`,
`0.014f`, `0.2f`, `0.8f`, `0.4f` and `0.01f`, the literals of the C source in that order.

`func_1505210C`, the unit's last function, turns two offsets by an actor's yaw and converts
the two arctangent results to degrees. Its raw HI16/LO16 pairs in the reference assembly
(`4CA60.s`; the loads at `1505212C`, `15052188` and `150521AC`) address the three words
0x80099330..0x8009933B, one load per word; the reference map names no other unit for them
and no other function of the unit reads them. They hold `3C8EFA35 42652EE0 42652EE0`,
exactly `0.017453292f` (pi / 180) and `57.295776f` (180 / pi) twice. The source read them
through `extern f32 D_80099330`, `D_80099334` and `D_80099338`; with the three literals in
place of the symbols the function keeps the ROM's code, and the object emits `57.295776f`
once per use (a call stands between the two), as the ROM has it. The words follow the
literals of `func_15051558` directly, in order of use.

The generated `game_79F10.o` has 0x138 bytes of `.rodata` payload: the 78 constants in ROM
order with no data relocations (the compiler pads the section to 0x140;
`scripts/trim_game_rodata.py` drops the zero tail). `config/game/us-rodata.ld` maps it as
an INFO section at 0x80099204 with a 0x138 extent assertion; `config/data/us.json` records
the owner. The section ends at 0x8009933C, where `game_7F710`'s literals start. No reference
assembly, compiler flag or verifier change is involved.

Checked per object, no link, for the 0x138 extent: all five functions of the unit equal the
ROM's code with every relocation resolved at the placement, and the `.rodata` equals the ROM
at 0x80099204 (`romcheck`).
