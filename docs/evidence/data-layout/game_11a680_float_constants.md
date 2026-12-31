# US game_11A680 trajectory and aiming constants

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

`func_150ED748`, which drives the actor and turns its pitch and yaw aim angles, reads
the next seventeen words, `0x800A15AC..0x800A15EF`. No other reference function
touches them, and it has no jump table:

| Address | Word | Value | Use |
| --- | --- | --- | --- |
| `0x800A15AC` | `3F23D70A` | `0.64f` | stick to speed scale |
| `0x800A15B0` | `3EA3D70A` | `0.32f` | steering scale numerator |
| `0x800A15B4` | `3ECCCCCD` | `0.4f` | requested-speed share of the drive value |
| `0x800A15B8` | `3F19999A` | `0.6f` | current-speed share of the drive value |
| `0x800A15BC` | `3C8EFA35` | `0.017453292f` | degrees to radians, target facing |
| `0x800A15C0` | `3C8EFA35` | `0.017453292f` | degrees to radians, heading to target |
| `0x800A15C4` | `3C8EFA35` | `0.017453292f` | degrees to radians, `unk_C4` |
| `0x800A15C8` | `3C8EFA35` | `0.017453292f` | degrees to radians, `unk_B8` |
| `0x800A15CC` | `42652EE0` | `57.295776f` | radians to degrees, tilt |
| `0x800A15D0` | `3A83126F` | `0.001f` | pitch step, followed actor |
| `0x800A15D4` | `3F666666` | `0.9f` | decay with no followed actor |
| `0x800A15D8` | `45DAC000` | `7000.0f` | auto-aim range |
| `0x800A15DC` | `3A83126F` | `0.001f` | pitch step, auto-aim |
| `0x800A15E0` | `3F666666` | `0.9f` | decay with no auto-aim target |
| `0x800A15E4` | `47C35000` | `100000.0f` | camera ray range |
| `0x800A15E8` | `3A83126F` | `0.001f` | pitch step, camera ray hit |
| `0x800A15EC` | `3F666666` | `0.9f` | decay with no camera ray hit |

The generated `game_11A680.o` has 0x60 bytes of `.rodata`: the twenty-four
constants in ROM order, with no padding and no data relocations. The next ROM
word, `0x800A15F0` (`C29C0000`, `-78.0f`), is outside the claim.
`config/game/us-rodata.ld` maps the pool as an INFO section at `0x800A1590` and
asserts the 0x60 extent; `config/data/us.json` records the owner. The range
starts where the `green_vapor_and_actor_tint.c` pool ends. No reference assembly, compiler flag
or verifier change is involved.
