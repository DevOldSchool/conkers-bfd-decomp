# US game_197F20 camera switch table and constants

The unit's `.rodata` is one contiguous 0x114 payload at `0x800A6CD8..0x800A6DEB`: the switch table of `func_1516AA70`
and the literals of four functions. IDO emits them in function order, which is also their ROM order:

| Object offset | Size | Address | Contents |
| --- | --- | --- | --- |
| 0x0 | 0x80 | 0x800A6CD8 | 32-entry switch table (`func_1516AA70`, `jtbl_800A6CD8_game`) |
| 0x80 | 0x4 | 0x800A6D58 | `0.33333334f` (`func_1516AA70`) |
| 0x84 | 0x60 | 0x800A6D5C | 24 floats (`func_1516B6BC`) |
| 0xE4 | 0x8 | 0x800A6DBC | `0.01f`, `0.017453292f` (`func_1516CC58`) |
| 0xEC | 0x4 | 0x800A6DC4 | zero alignment word before the double |
| 0xF0 | 0x1C | 0x800A6DC8 | the double `-90.0`, then `0.017453292f`, `3.1415927f`, `1.15f`, `3.1415927f`, `1.04f` (`func_1516CC58`) |
| 0x10C | 0x8 | 0x800A6DE4 | `3.1415927f`, `1.15f` (`func_1516D0CC`) |

The object `.rodata` is 0x120 bytes: this payload and 0xC zero alignment bytes. The ROM word at `0x800A6DEC` is zero and
the next data starts at `0x800A6DF0`.

## func_1516B6BC literals (round-45)

`func_1516B6BC` draws the camera view's frame, tail and text. Its 24 literals are loaded once each, in source order. The
checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`) holds:

| Address | ROM words | Values |
| --- | --- | --- |
| 0x800A6D5C | `45133333 45851EB8` | 2355.2, 4259.84 (sprite scale) |
| 0x800A6D64 | `40490FDB 3F933333 40490FDB 3F851EB8` | 3.1415927, 1.15, 3.1415927, 1.04 (draw position) |
| 0x800A6D74 | `40490FDB 3FC90FDB 4096CBE4` | 3.1415927, 1.5707964, 4.712389 (flip tests) |
| 0x800A6D80 | `3FC90FDB 3E99999A 3E99999A 3FC90FDB 3FC90FDB` | 1.5707964, 0.3, 0.3, 1.5707964, 1.5707964 (shadow pass) |
| 0x800A6D94 | `40490FDB 3FC90FDB 4096CBE4` | 3.1415927, 1.5707964, 4.712389 (flip tests) |
| 0x800A6DA0 | `45133333 45851EB8` | 2355.2, 4259.84 (tail scale) |
| 0x800A6DA8 | `3FC90FDB 3FC90FDB 3FC90FDB` | 1.5707964 three times (tail side) |
| 0x800A6DB4 | `45133333 45851EB8` | 2355.2, 4259.84 (final sprite scale) |

These words were the gap between the `func_1516AA70` literal and the `func_1516CC58` pool, so until this match the
object was split into four ranges. `config/game/us-rodata.ld` now maps the whole section at `0x800A6CD8` with a 0x114
extent assertion, `config/data/us.json` records one owner, and `game_197F20.o` is no longer in `GAME_SPLIT_RODATA_OBJS`
or `scripts/split_game_rodata.py`. The integrated build compares every linked payload byte with the ROM. No reference
assembly, compiler flag or verifier change is involved.
