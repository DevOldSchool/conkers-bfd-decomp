# US game_11A680 trajectory constants

`func_150ED298` computes how far a launched object lands from a target
distance: it converts a pitch between degrees and radians, scales the launch
speed and solves the fall time. Its raw HI16/LO16 pairs address seven
consecutive words at `0x800A1590..0x800A15AB`; no other reference function
touches them. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Value | Use |
| --- | --- | --- | --- |
| `0x800A1590` | `42652EE0` | `57.295776f` | radians to degrees, matrix pitch |
| `0x800A1594` | `459C4000` | `5000.0f` | default result |
| `0x800A1598` | `3C8EFA35` | `0.017453292f` | degrees to radians |
| `0x800A159C` | `43144000` | `148.25f` | horizontal launch speed |
| `0x800A15A0` | `43144000` | `148.25f` | vertical launch speed |
| `0x800A15A4` | `3BDD0834` | `0.0067453627f` | `1 / 148.25`, required speed to sine |
| `0x800A15A8` | `42652EE0` | `57.295776f` | radians to degrees, required pitch |

The generated `game_11A680.o` has 0x20 bytes of `.rodata`: the seven constants
in ROM order and one zero alignment word, with no data relocations. The next
ROM word, `0x800A15AC` (`3F23D70A`, `0.64f`), is the first constant of the raw
member `func_150ED748`, so the alignment word is not part of the claim.
`config/game/us-rodata.ld` maps the pool as an INFO section at `0x800A1590` and
asserts the 0x1C payload; `config/data/us.json` records the owner. The range
starts where the `game_1199D0.c` pool ends. When `func_150ED748` is written in C
its constants extend this pool from `0x800A15AC` and the extent assertion has to
grow with them. No reference assembly, compiler flag or verifier change is
involved.
