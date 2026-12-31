# Constructor literal pool in game_981E0

The source-valid `func_1506F1A8` and `func_1506F54C` constructors have registered
US text spans of 892 and 884 bytes, respectively:
`[0x1506F1A8,0x1506F524)` and `[0x1506F54C,0x1506F8C0)`.
Their natural floating literals contribute 30 and 29 four-byte constants to one
input section. The existing INFO mapping in `config/game/us-rodata.ld` recreates
their original addresses without appending bytes to the game code image.

## Descriptor and signed-byte contracts

Both constructors pass a complete `Game981E0FlameDescriptor`, extent `0x11C`,
to the unchanged four-word provider `func_151994B8`. Its finite copies establish
the input representation: `[+004,+050)`, `[+058,+09C)`, `[+09C,+0E0)`, and
`[+0E0,+11C)`, including the final halfwords. The internal gaps remain uninitialized
and unchanged. The complete type and provider prototype are visible before
`func_1506F1A8`; function-definition order and the provider ABI are unchanged.

Each callback receives one full word through `func_15071D38` and
`D_80086150`; the ROM table entry at `0x80086174` names `func_1506F1A8`.
Its unused argument therefore remains `s32`. Each constructor requests 15 records.
The provider and allocator establish a `0x450`-byte owner allocation, a state
pointer at owner `+0x98`, and `0x158` bytes of state storage at owner `+0xA0`.
The constructor's input object is distinct from this transformed state.

Only descriptor bytes `+038` and `+03A` change from `u8` to `s8` in this recovery.
This follows actual signed sentinel/index consumers, independently of compiler
score:

- Provider `15199514..1519954C` copies input `+004` to local `sp+06C`.
  Thus input `+038` reaches `sp+0A0`. At `151997A0` the provider loads this
  byte with `lb`, compares it with `-1`, and skips the indexed callback through
  `D_8008F8A4` for that sentinel
- Input `+03A` reaches `sp+0A2`. Provider `15199754..15199764` copies
  `0x154` bytes from `sp+06C` into the state pointer loaded from owner `+98`;
  the byte becomes state `+36`. The accepted 144-byte `func_15199980` loads
  that state pointer at `15199988`, uses `lb` at `151999C0`, and compares
  with `-1` at `151999C4..151999CC`. The sentinel skips the callback indexed
  through `D_8008F8B4`. The accepted `CharacterFlamethrowerState.unk36`
  declaration is already `s8`

Provider, allocator and consumer instruction spans were independently checked
against the checksum-validated ROM. Ordinary `-1` assignments express these
protocol values. No other descriptor types, extents, caller signatures, storage,
or accepted function bodies change. In particular, `+03E` remains unsigned.

## ROM and current complete-object evidence

The normalized US ROM has SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`; its decompressed game code is
2,072,880 bytes, SHA-1 `90d7bf2f61e5fd4e2e6b72ea4d21ce9447382fe5`.
Game data has SHA-1 `42bbe7f02702ca7af5da499fb5cf2f34b7d3d23b` and starts
at `0x80082B20`. The existing extractor verifies the ROM checksum first.

The complete source object emits exactly one `.rodata` input section, size
`0xF0`, alignment 16. Its first `0xEC` bytes equal ROM
`[0x80099DAC,0x80099E98)` exactly, with no gap or deduplicated address:

- `func_1506F1A8`: 120 bytes, `[0x80099DAC,0x80099E24)`, SHA-256
  `b19c6340402e3581fc4928b57483f991392d43a96cb87f235b29892316ab3d20`
- `func_1506F54C`: 116 unchanged bytes, `[0x80099E24,0x80099E98)`, SHA-256
  `f98ce2c7f9f3b7115d7451a1a605c61f723c56c41c0fbbbdb3a9fd80f47ae1a2`
- Combined payload SHA-256:
  `62409fa04043ffb56800a5a68b73330c9ae3835a3c87011f839d48a6db047d9a`

The final four compiler-alignment bytes are zero. All 118 incoming relocations
are 59 MIPS HI16/LO16 pairs, owned only by these constructors (30 and 29 pairs).
Their addends are exactly `0,4,...,0xE8`; every independently decoded original
address equals `0x80099DAC + addend`. No relocation targets the zero tail and
there are no relocations in the pool. All 329 registered member starts and the
`0xA6D0` text extent remain unchanged. Registered spans, including their tails,
remain authoritative even when ELF symbol annotations are shorter.

## Padding and neighboring ownership

The unchanged whole-input selector is `*game_981E0.o(.rodata)`. The mapping uses
base `0x80099DAC`, `SUBALIGN(4)`, exact section assertion `0xF0`, and the explicit
absolute payload symbol and assertion `0xEC`. Its non-ALLOC INFO extent ends
at `0x80099E9C`, while owned payload ends at `0x80099E98`.

The four informational zero-tail bytes do not own or replace the independently
referenced ROM constant at `0x80099E98`. The original game-data archive supplies
runtime data. These five real neighboring constants remain external:

- `0x80099E98`: `4424C000`, used by `func_1506F8F0`
- `0x80099E9C`: `C42A4000`, used by `func_1506FA90`
- `0x80099EA0`: `43AC8000`, used by `func_1506FD30`
- `0x80099EA4`: `4020C49C`, used by `func_15070300`
- `0x80099EA8`: `4065C290`, used by `func_15070300`

All 46 other explicit game/SDK mapping intervals are disjoint from both the
payload and the full 240-byte informational extent. This remains an explicit
ownership audit: the production verifier has no generic cross-section overlap
guard. No historical whole-file rodata boundary, unobserved array capacity, or
absence of every possible computed alias is inferred. The separate constructor
at `func_15070898` is not included in this recovery.

## Dispatch table and leading literals from 0x80099D54

The mapping now starts at `0x80099D54`: payload `0x144` bytes,
`[0x80099D54,0x80099E98)`, in a `0x150`-byte section whose 12 tail bytes are
zero object alignment. The constructor geometry above (`0xEC` payload at
`0x80099DAC`, section `0xF0`) is the earlier state and remains valid for the
unchanged 236 constructor bytes, which now sit at object offsets `0x58..0x143`.

Two members matched in this change, `func_1506DE84` and `func_1506E0EC`, own
the new leading bytes together with three already accepted members:

| Object offset | Address | ROM words | Owner (text offset in unit) |
| --- | --- | --- | --- |
| `0x0` | `0x80099D54` | 14 case targets, below | `func_1506DE84` (0x3154) jump table |
| `0x38` | `0x80099D8C` | `3DCCCCCD` (`0.1f`) | `func_1506DE84` case 0 |
| `0x3C` | `0x80099D90` | `3CF5C28F` (`0.03f`) | `func_1506DE84` case 1 |
| `0x40` | `0x80099D94` | `3CA3D70A` (`0.02f`) | `func_1506DE84` case 1 |
| `0x44` | `0x80099D98` | `3DCCCCCD` (`0.1f`) | `func_1506E0EC` (0x33BC) |
| `0x48` | `0x80099D9C` | `3E051EB8` (`0.13f`) | `func_1506E0EC` |
| `0x4C` | `0x80099DA0` | `49742400` (`1000000.0f`) | `func_1506EA98` (0x3D68) |
| `0x50` | `0x80099DA4` | `49742400` (`1000000.0f`) | `func_1506EBC0` (0x3E90) |
| `0x54` | `0x80099DA8` | `3E4CCCCD` (`0.2f`) | `func_1506EC50` (0x3F20) |

### func_1506DE84 table

The raw dispatch is `sltiu $at,$t6,0xE` at `1506DE94`, then
`lui`/`addu`/`lw` of `jtbl_80099D54_game` at `1506DEA0..1506DEA8` and `jr $t6`.
The bound is 14 and the table is 14 words. The ROM words at `0x80099D54` are
`1506DEB4 1506DF0C 1506DF84 1506DFA4 1506DFC4 1506DFE4 1506E010 1506E03C
1506E068 1506E078 1506E088 1506E098 1506E0A8 1506E0D4`. Each lies inside the
`func_1506DE84` span `[0x1506DE84,0x1506E0EC)`. The compiled object carries 14
`R_MIPS_32` relocations against `.text` at rodata offsets `0x0..0x34`, with
addends `0x3184 0x31DC 0x3254 0x3274 0x3294 0x32B4 0x32E0 0x330C 0x3338 0x3348
0x3358 0x3368 0x3378 0x33A4`. Adding the unit text base `0x1506AD30` to each
addend gives exactly the ROM word at the same index.

The function is a fourteen-case `switch (D_800D1580)`. Its preserved candidate
read the three floats through `extern f32 D_80099D8C/D90/D94` and scored
CURRENT 275; with the literals `0.1f, 0.1f` and `0.03f, 0.02f` it is
`CURRENT (0)`. Case 0 passes `0.1f` twice and the reference loads the word once
into `$fv0` and stores it to both argument slots, which is one pooled literal.

### func_1506E0EC literals

`func_1506E0EC` passes `0.13f` and `0.1f` as the last two arguments of
`func_151875E0` inside a four-iteration loop. The reference loads both words
once, before the loop, into callee-saved `$fs3`/`$fs2` (`lui`/`lwc1` at
`1506E158..1506E174`). With `extern f32` objects IDO reloads them after every
call (CURRENT 3735, frame `0xD0`), because a call may modify an external; only
constants are hoisted. The literal form reaches `CURRENT (0)` with frame `0xE0`,
and IDO emits `0.1f` before `0.13f`, matching the ROM order.

### Accepted members converted to literals

`func_1506EA98`, `func_1506EBC0` and `func_1506EC50` were already accepted with
`extern f32 D_80099DA0/DA4/DA8`. Their words lie between the new leading
literals and the constructor pool, so they now use `1000000.0f`, `1000000.0f`
and `0.2f`. Each still probes at `CURRENT (0)`; a `lui`/`lwc1` pair is the same
for a literal and an external. The two adjacent `1000000.0f` words are separate
per-function literals, which is why the value appears twice. The eight externs
`D_80099D8C` through `D_80099DA8` are no longer declared in `actor_animation_events.c`, and
no other source refers to them.

### Complete object

The object emits one `.rodata` input section of `0x150` bytes. Bytes
`0x38..0x143` equal ROM `[0x80099D8C,0x80099E98)`, SHA-256
`af3d8e1ec3e5c64eb32048141bf43395a04cad16dc6850f5621bed5360ab78d7`. Bytes `0x0..0x37` are the relocated table above, and bytes
`0x144..0x14F` are zero. The object has 136 `.text` relocations against
`.rodata`: 68 HI16/LO16 pairs, the 59 constructor pairs, one table pair and
eight literal pairs.

The 12 informational tail bytes cover `0x80099E98..0x80099EA3`, which hold the
neighbouring constants `4424C000`, `C42A4000` and `43AC8000` listed under
"Padding and neighboring ownership". Those words stay external and are still
supplied by the game-data archive, as the single tail word was before.

The words below `0x80099D54` (`...3C23D70A C61C4000 C61C4000`) are float data
read by other members through externs and are not part of this mapping.
`config/data/us.json` and `tests/test_data_boundaries.py` record the new start,
the 336-byte emitted size and 12 padding bytes. See the pull request that adds
this section for the tested commit and the `verify-batch` result.

## Historical F54C-only recovery

The earlier accepted F54C-only mapping at `0x80099E24` verified payload `0x74`
(116 bytes) in section `0x80` (128 bytes), with 12 excluded zero-tail bytes.
That proof and the unchanged 116-byte subpayload remain valid historical
evidence; the current combined 236/240/4 geometry supersedes that mapping.
The original unmapped natural-literal candidate reached focused zero but
failed image placement, appending 128 bytes with the pool at `0x151FA130`.
The alternative explicit-external-scalar form reached CURRENT 1162 and was
preserved separately. Neither failed outcome was relabeled as accepted when
the original mapping recovery passed. Their source/object and failure records
remain distinct from this later sibling trial.

## Verification and bounded history

The initial unchanged-type trial reached CURRENT 10: only two immediates
materially differed, `0xFF` instead of `-1`, at `1506F3A4` and `1506F3AC`.
Its source, objects and failure records remain separate. The original mapping
correctly rejected that enlarged section. One semantic type revision and the
separately reviewed exact mapping expansion reached full-span CURRENT 0 and
preserved layout. The accepted 884-byte `func_1506F54C` and 572-byte
`func_15070D24` independently retain CURRENT 0.

The normal game build verifies all 236 linked payload bytes against ROM and the
four excluded alignment bytes as zero. The actual linked ELF contains one
non-ALLOC section at the required address and one absolute payload symbol equal
to 236. The complete game image equals the ROM-derived image. Every one of the
275 previously accepted same-unit registered spans remains byte-identical, as
does the new 892-byte span. The 275 prior source bodies are unchanged.

Separate ignored linker fixtures reject missing object selection, removed
`SUBALIGN`, changed payload assertion, shortened/grown section and doubled input.
The unchanged verifier rejects wrong base, missing/wrong payload symbol, changed
payload byte and nonzero alignment. Exact positive links pass before and after
these 11 negatives. Explicit overlap tests reject 141 conflicting cases and
accept 92 exact-boundary cases. Production configuration is unchanged during
these fixtures. The full US ROM and all four RSP payloads verify exactly.
The clean 276-member same-unit batch completes with `BATCH_COMPLETE`, including
1,655 tests (23 skipped), metadata, progress and whitespace checks. These gates
remain required on replay; focused zero alone grants no acceptance.

No compiler, linker implementation, verifier, comparator, Makefile, shared header,
assembly, or source-unit boundary mechanism is changed.

## func_15070898 literals and the split (nov13)

`func_15070898` fills a third flame descriptor with 32 per-function constants. Its raw HI16/LO16 pairs address the
consecutive words `0x80099EAC..0x80099F2B`; no other reference function touches them. The checksum-validated US ROM
holds `4205E4C2 C10D6870 C31FC000 3E99999A C0977CF0 C2DFEA4A 3E8E5604 3F53F7D0 3EA66666 40E33333 41111EB8 3BE1C582
3C2A10E0 3EBBE76D 3E83126F 3EB33334 3E51EB86 3F46A7F0 3F4F9DB3 3FA7CEDA 3F6F63F5 3F718612 3E9D2F1B 3B03126F
3ECD4FE0 3F3645A2 3E50E561 3F010625 3E23D70B 3DE76C8C BF049BA6 3EC08313` there (33.473396, -8.837997, -159.75, 0.3,
-4.734001, -111.957596, 0.278, 0.82800007, 0.325, 7.1, 9.07, 0.00689, 0.01038, 0.367, 0.256, 0.35000002, 0.20500001,
0.776, 0.81100005, 1.3110001, 0.935119, 0.943452, 0.307, 0.002, 0.40100002, 0.712, 0.20400001, 0.504, 0.16000001,
0.113000005, -0.518, 0.37600002). IDO emits each distinct value once within the function, in this order, and the
compiled object's rodata bytes `0x144..0x1C3` equal those 32 words. With these literals the function is `CURRENT (0)`;
the deferred candidate (identical apart from writing the integer `5` for the float field at `+0C0`) scored 2825.

The words between the pools, `0x80099E98..0x80099EA8`, stay extern reads of matched members (`D_80099E98`,
`D_80099E9C`, `D_80099EA0`, `D_80099EA4`, `D_80099EA8`), and `0x80099F2C` is an extern of a later member. game_981E0 is
therefore a split unit. The object's 0x1D0-byte rodata (0x1C4 payload and 12 zero alignment bytes) is split by
`scripts/split_game_rodata.py` into `.rodata.981e0_0` (the `func_1506DE84` table, 0x38 at `0x80099D54`, sites
0x3170/0x3178), `.rodata.981e0_38` (the leading and constructor literals, 0x10C at `0x80099D8C`) and
`.rodata.981e0_144` (0x80 at `0x80099EAC`), each with an exact size assertion. `config/data/us.json` records the three
owners and `tests/test_data_boundaries.py` checks the constructor range by its new section name.
(Superseded in round-38: the section names and object offsets in this paragraph changed when `func_1506CE6C`
added rodata in front of them; see the last section.)

## func_1506CE6C pool and table (round-38)

`func_1506CE6C` owns the unit's first rodata: the literals `323.0`, `57.295776`, `-0.2333` and `0.133`
(`43A18000 42652EE0 BE6EE632 3E083127`) at `0x80099CD8..0x80099CE7`, its 18-entry jump table at
`0x80099CE8..0x80099D2F` (dispatch at `0x1506D0EC`, table reference sites `0x23CC`/`0x23D4` in the object), and the
literals `2.2`, `3.3`, `2.4`, `593.0` and `182.04445` (`400CCCCD 40533333 4019999A 44144000 43360B61`) at
`0x80099D30..0x80099D43`. IDO emits the function's literals in source order around its table, and the compiled
object's rodata bytes `0x0..0x6B` equal those ROM words; the function is `CURRENT (0)`.

The four words `0x80099D44..0x80099D53` remain extern reads of later, not yet matched members (`D_80099D44`,
`D_80099D48`, `D_80099D4C`), so the object's rodata is now 0x230 bytes split into six sections:
`.rodata.981e0_0` (0x10 at `0x80099CD8`), `.rodata.981e0_10` (0x48 at `0x80099CE8`), `.rodata.981e0_58`
(0x14 at `0x80099D30`), and the three earlier ranges renamed by their new object offsets: `.rodata.981e0_6c`
(0x38 at `0x80099D54`), `.rodata.981e0_a4` (0x10C at `0x80099D8C`) and `.rodata.981e0_1b0` (0x80 at `0x80099EAC`).
Each has an exact size assertion in `config/game/us-rodata.ld` and an owner record in `config/data/us.json`.

The switch-bound recogniser (`scripts/candidate_tables.py`) accepts the `lwc1 $f12,0x94($sp)` this function keeps
in its bound branch's delay slot: like a store, it writes no general register the dispatch reads.

## func_1506C460 tables and literals (lands only with the function's match)

`func_1506C460` precedes `func_1506CE6C` in the unit, so once it is C its rodata is emitted first and occupies
`0x80099C4C..0x80099CD7`, directly before the existing `0x80099CD8` piece. ROM words, each checked against
`rom_game_data()` and the compiled object (35 of 35 equal):

- `0x80099C4C..0x80099C8F`: 17-entry jump table for `switch (arg5)` cases 2..18 (dispatch `lui`/`lw` at object
  `.text` offsets `0x1A9C`/`0x1AA4`, ROM `0x1506C7CC`/`0x1506C7D4`; targets `0x1506C7E0..0x1506C848`).
- `0x80099C90`, `0x80099C94`: the literals `182.04445f` (`43360B61`) and `10430.378f` (`4622F983`), loaded at
  `.text` `0x1B2C` and `0x1E4C`.
- `0x80099C98..0x80099CD7`: 16-entry jump table for the final `switch (arg5)` cases 0..15 (dispatch at `.text`
  `0x205C`/`0x2064`, ROM `0x1506CD8C`/`0x1506CD94`; targets `0x1506CDA0..0x1506CE54`).

With these the object rodata becomes 0x2C0 bytes (0x2BC of payload plus alignment) in nine sections:
`.rodata.981e0_0` (0x44), `.rodata.981e0_44` (0x8), `.rodata.981e0_4c` (0x40), and the six existing ranges renamed by
their new offsets (`_8c`, `_9c`, `_e4`, `_f8`, `_130`, `_23c`; addresses unchanged).

## func_15072B44 jump tables (round-44)

`func_15072B44` dispatches its model switch through two jump tables: the 6-entry table for models `0x26F..0x274` at
`0x80099F50..0x80099F67` (dispatch `lui`/`lw` at `0x15072B88`/`0x15072B90`, object sites 0x7E58/0x7E60) and the
75-entry table for models `0x12C..0x176` at `0x80099F68..0x8009A093` (dispatch at `0x15072BF0`/`0x15072BF8`, object
sites 0x7EC0/0x7EC8). Every word of both tables is a `.text` pointer into the function. IDO emits them after the
earlier pools, so the object's rodata grows to 0x400 bytes and `scripts/split_game_rodata.py` adds
`.rodata.981e0_2bc` (0x18 at `0x80099F50`) and `.rodata.981e0_2d4` (0x12C at `0x80099F68`), each with an exact size
assertion and a `config/data/us.json` owner. The literals `0x80099F2C..0x80099F4C` between the earlier pool and the
first table stay extern reads of matched members. `./conker game-build` reports both sections' linked payload equal to
the US ROM.

Since 2026-12-24 the float words between the ranges described above are literals of their functions and the
unit's layout has thirteen ranges; the object offsets and section names on this page are those of the layouts at the
time each paragraph was written. Current offsets: [placements](game_rodata_literal_sub_pools.md#placements).
