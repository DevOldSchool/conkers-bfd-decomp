# US game_E6A10 splash follow constant

`func_150B963C` eases a splash towards its target with three
`position += 0.2f * (target - position)` updates. The raw function loads the
factor once, by the HI16/LO16 pair at `150B9CB4`/`150B9CB8` (function offsets
0x678/0x67C), from `0x8009FE00`. The checksum-validated US ROM holds the
big-endian word `3E4CCCCD` there, which round trips as `0.2f`. The C writes it
as a literal and reaches `CURRENT (0)` (round-42).

## The whole pool (2026-12-24)

The eleven words before it, `0x8009FDD4`-`0x8009FE00`, were read through
`extern f32` declarations. They are literals of the same two functions, in
function order and, inside each function, in the order of their loads:

| Address | ROM word | Literal | Function | Load |
| --- | --- | --- | --- | --- |
| `0x8009FDD4` | `3E99999A` | `0.3f` | `func_150B9560` | `150B9570` |
| `0x8009FDD8` | `3FACCCCD` | `1.35f` | `func_150B9560` | `150B95B4` |
| `0x8009FDDC` | `3F99999A` | `1.2f` | `func_150B9560` | `150B95E4` |
| `0x8009FDE0` | `451C4000` | `2500.0f` | `func_150B963C` | `150B96DC` |
| `0x8009FDE4` | `3FA66666` | `1.3f` | `func_150B963C` | `150B97A0` |
| `0x8009FDE8` | `3FA66666` | `1.3f` | `func_150B963C` | `150B97F8` |
| `0x8009FDEC` | `3A83126F` | `0.001f` | `func_150B963C` | `150B98F4` |
| `0x8009FDF0` | `3727C5AC` | `0.00001f` | `func_150B963C` | `150B998C` |
| `0x8009FDF4` | `40466667` | `3.1000001f` | `func_150B963C` | `150B9A94` |
| `0x8009FDF8` | `3F347AE2` | `0.70500004f` | `func_150B963C` | `150B9A9C` |
| `0x8009FDFC` | `3E9EB852` | `0.31f` | `func_150B963C` | `150B9AA4` |
| `0x8009FE00` | `3E4CCCCD` | `0.2f` | `func_150B963C` | `150B9CB8` |

No other reference code names any of these addresses. The two `1.3f` words are
two literals: the compiler writes one word for each of the two statements
(the x and the z velocity, with a call between them), as the ROM has them.
Each literal is the shortest spelling that rounds to the ROM word. `3.1f` and
`0.705f` round one unit below the ROM words `40466667` and `3F347AE2`; the
products `31.0f * 0.1f` and `7.05f * 0.1f` round to them, which may be how the
source wrote the two values, but nothing else measured here supports that
form, so the plain spellings are kept.

`func_150B963C` had declared two of the words as block-scope `extern`s in its
early-return branch; those declarations also opened a debug block there,
which the ROM's code needs (the branch at `0x150B9870` is `beqzl` with
`addiu a0,sp,116` in its delay slot). With literals the declarations are gone,
and the block is opened by the branch's own locals: `sine` and `cosine` are
declared in the early-return branch and `probe` in its `else` branch. Forms
compiled, each with all twelve literals:

| Form | Result against the ROM |
| --- | --- |
| `sine`, `cosine`, `probe` at function scope, no block-scope declaration | 405 code words differ, from `0x150B9690` |
| `sine`, `cosine` in the early-return branch, `probe` at function scope | 10 code words differ, all stack offsets: `probe` at `sp+0x164` and `sine`/`cosine` at `sp+0x160`/`sp+0x15C`, where the ROM has `0x15C` and `0x16C`/`0x168` |
| all three at the top of the distance test's block | 259 code words differ; `0x150B9870` is `beqz` with `li t2,25` in its delay slot |
| `sine`, `cosine` in the early-return branch, `probe` in a bare block after it | equal |
| `sine`, `cosine` in the early-return branch, `probe` in its `else` branch (kept) | equal |

The ROM's stack offsets say that `sine` and `cosine` are declared before
`probe`; they do not say which of the last two forms the source had.

The generated `game_E6A10.o` has 0x30 bytes of `.rodata`, the twelve words
with no padding and no data relocations. `config/game/us-rodata.ld` maps it
as an INFO section at `0x8009FDD4` with a 0x30 extent assertion and a 0x30
payload; `config/data/us.json` records the owner. Measured on the compiled
object (`romcheck`): the code of all six functions equals the ROM with every
literal load resolved at this placement, and the 48 bytes equal ROM
`0x8009FDD4`-`0x8009FE04`. The link, the full build and the report have not
been run with this change. No reference assembly, compiler flag or verifier
change is involved.
