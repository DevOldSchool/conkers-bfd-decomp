# US game_15ABA0 envelope wave constants

`func_1512D980` drives four sine waves from an envelope record: each output is
`func_15047D60(elapsed * 0.033333335f * frequency * 360.0f * 0.017453292f)`
times a signed amplitude (frames to seconds, cycles to degrees, degrees to
radians). The raw code loads both factors with `lui`/`lwc1` once per wave from
`0x800A36F0`-`0x800A370C`, eight IDO per-function literals in use order rather
than named globals.

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A36F0` | `3D088889` | 0.033333335f | wave 0 frames to seconds |
| `0x800A36F4` | `3C8EFA35` | 0.017453292f | wave 0 degrees to radians |
| `0x800A36F8` | `3D088889` | 0.033333335f | wave 1 frames to seconds |
| `0x800A36FC` | `3C8EFA35` | 0.017453292f | wave 1 degrees to radians |
| `0x800A3700` | `3D088889` | 0.033333335f | wave 2 frames to seconds |
| `0x800A3704` | `3C8EFA35` | 0.017453292f | wave 2 degrees to radians |
| `0x800A3708` | `3D088889` | 0.033333335f | wave 3 frames to seconds |
| `0x800A370C` | `3C8EFA35` | 0.017453292f | wave 3 degrees to radians |

The words were read from the US ROM with
`build/us/manual-attempts/nov02/lit.py` (game-data base `0x80082B20`). No other
function of the unit reads rodata. The generated `game_15ABA0.o` has exactly
these eight words (0x20 bytes, no relocations); `config/game/us-rodata.ld` maps
the object `.rodata` at `0x800A36F0` as informational data with `SUBALIGN(4)`
and a 0x20-byte section-size assertion. The following words from
`0x800A3710` (`3FB33333` 1.4f, ...) belong to a later unit and are not owned
by this mapping.
