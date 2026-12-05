# US game_159940 camera orbit constants

`func_1512C490` updates the camera orbit: it eases radius and height with
`func_150495B0(..., 0.75f, 1.1f, rate)`, offsets the orbit angle by a quarter
turn (`angle - 1.5707964f`) for the sine and cosine, decays six shake fields
by `0.08f` on each of two paths, and converts the target pitch to degrees
(`* 57.295776f`) and an angle to radians (`* 0.017453292f`). The raw code loads
each factor with `lui`/`lwc1` from `0x800A36A0`-`0x800A36BC`, eight IDO
per-function literals in use order rather than named globals.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A36A0` | `3F8CCCCD` | 1.1f | radius ease limit |
| `0x800A36A4` | `3F8CCCCD` | 1.1f | height ease limit |
| `0x800A36A8` | `3FC90FDB` | 1.5707964f | sine phase offset |
| `0x800A36AC` | `3FC90FDB` | 1.5707964f | cosine phase offset |
| `0x800A36B0` | `3DA3D70A` | 0.08f | shake decay, `unk_197` path |
| `0x800A36B4` | `3DA3D70A` | 0.08f | shake decay, other path |
| `0x800A36B8` | `42652EE0` | 57.295776f | pitch radians to degrees |
| `0x800A36BC` | `3C8EFA35` | 0.017453292f | angle degrees to radians |

The words were read from the US ROM with
`build/us/manual-attempts/nov02/lit.py` (game-data base `0x80082B20`). The
generated `game_159940.o` has exactly these eight words (0x20 bytes, no
relocations); `config/game/us-rodata.ld` maps the object `.rodata` at
`0x800A36A0` as informational data with `SUBALIGN(4)` and a 0x20-byte
section-size assertion. The following words from `0x800A36C0` (`3B449BA6`
0.003f, `3D23D70A` 0.04f, ...) are read by `func_1512D070` through the
`D_800A36C0`-`D_800A36D8` extern symbols and are not owned by this mapping;
when that function uses literals the extent must grow.
