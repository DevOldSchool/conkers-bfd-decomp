# R4 member conversion pilot (US)

[Matching evidence](README.md) · [Workflow section](../../decompilation-workflow.md#clearing-r4-in-matched-functions)

Scope: ten complete `src/done/game` units, chosen for the most functions whose
only [match] finding was R4. `./conker r4-convert` (default options) on commit
`4eab3954`, 2026-12-14. No function's bytes changed; no shared header, prototype or
`GLOBAL_ASM` was touched.

## Result

| unit | R4 findings | functions with R4 | converted | partial | reverted | untouched | matched under the rules | unit object digest | compiles |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `camera/camera_camera.c` | 483 → 120 | 27 → 5 | 22 | 1 | 4 | 0 | 5 → 16 of 45 | `caeb9d916e777907` | 36 |
| `effects/effects_sight.c` | 241 → 91 | 26 → 9 | 17 | 2 | 6 | 1 | 9 → 18 of 46 | `c44b8df2b86f302f` | 32 |
| `effects/light.c` | 163 → 35 | 53 → 5 | 48 | 2 | 3 | 0 | 20 → 42 of 78 | `1ffca857b7b4f2e8` | 63 |
| `game_133190.c` | 106 → 55 | 19 → 4 | 15 | 1 | 3 | 0 | 17 → 28 of 37 | `1b875e7dd01b9191` | 22 |
| `game_179F30.c` | 76 → 4 | 26 → 3 | 23 | 1 | 0 | 2 | 41 → 54 of 78 | `4f5736b3809c20b9` | 3 |
| `game_1D6E80.c` | 174 → 2 | 30 → 1 | 29 | 1 | 0 | 0 | 6 → 17 of 37 | `e13038c0c23c75cf` | 3 |
| `game_1E9A30.c` | 76 → 39 | 14 → 5 | 9 | 0 | 5 | 0 | 2 → 8 of 19 | `a9042e5293428888` | 21 |
| `game_1FFF60.c` | 68 → 24 | 11 → 2 | 9 | 0 | 2 | 0 | 4 → 12 of 19 | `50d933c012e4d761` | 15 |
| `game_204660.c` | 60 → 6 | 15 → 3 | 12 | 2 | 1 | 0 | 5 → 15 of 23 | `0e309d5364ee6e5c` | 19 |
| `game_2062D0.c` | 112 → 20 | 18 → 2 | 16 | 1 | 1 | 0 | 11 → 25 of 62 | `0f38468c36bab68d` | 23 |
| **total** | 1,559 → 396 | 239 → 39 | 200 | 11 | 25 | 3 | 120 → 235 of 444 | | 237 |

- **converted**: every R4 finding of the function is gone and the unit's object is unchanged.
- **partial**: the accesses the plan could place were rewritten; the others stay for the reasons below.
- **reverted**: the complete rewrite changed the object, so the function is exactly as it was.
- **untouched**: the plan could place nothing.

Conversion rate: 200 of 239 functions (83.7%). The byte gate reverted 25
(10.5%), so 200 of the 225 complete rewrites it judged were kept (88.9%); the
plan limited the other 14 (5.9%). The matched-under-the-rules column is
`./conker rules <unit>` on that unit alone. Over all of `src/` the summary moved
from 1,250 to 1,364 functions matched under the rules, R4 from 1,889 functions
and 11,411 findings to 1,689 and 10,248; R1, R2, R17 and R18 did not move.

## Proof that bytes did not change

1. Per unit, `r4-convert` compiled the source before and after with the
   project compiler and compared every loaded section, relocation (by symbol
   name) and defined symbol. The digest column is that comparison's SHA-256
   of the unit object, identical before and after.
2. `./conker game-build` on the rewritten tree: `build/game-integrated/us/conker.game.us.integrated.bin: OK`.
3. Each function reported as converted has no R4 finding in
   `./conker rules --findings`, and each function reported otherwise still has one.

## Reverted functions

The rewrite compiled but changed instructions in the function itself. The
last two columns come from a `--partial --dry-run` over the same tree: how
many accesses can be rewritten without changing the object, and which ones
the bytes need as written.

| function | unit | accesses that can be rewritten | accesses the bytes need as written |
| --- | --- | --- | --- |
| `func_151247C0` | `camera_camera.c` | 69 | 9: `*(f32*)(camera+0x2A4)`, `*(f32*)(camera+0x2AC)`, `*(f32*)(target+0x14)`, `*(f32*)(target+0x18)`, `*(f32*)(target+0x1C)`, `*(s32*)(target+0x9C)` |
| `func_1512523C` | `camera_camera.c` | 18 | 1: `*(f32*)((u8*)arg0+0x388)` |
| `func_15126138` | `camera_camera.c` | 13 | 3: `*(f32*)(target+0x14)`, `*(f32*)(target+0x18)`, `*(f32*)(target+0x1C)` |
| `func_1512623C` | `camera_camera.c` | 5 | 1: `*(f32*)(arg0+0x18)` |
| `func_151C86AC` | `effects_sight.c` | 4 | 1: `*(s32*)((u8*)arg1+4)` |
| `func_151CAACC` | `effects_sight.c` | 3 | 1: `*(void**)((u8*)other+0x318)` |
| `func_151CB918` | `effects_sight.c` | 7 | 1: `*(u8*)((u8*)temp_v0+0xE)` |
| `func_151CB970` | `effects_sight.c` | 21 | 1: `*(f32*)((u8*)temp_v1+0x18)` |
| `func_151CBBE0` | `effects_sight.c` | 6 | 1: `*(f32*)(state+0x18)` |
| `func_151CBC60` | `effects_sight.c` | 22 | 5: `*(f32*)(state+0x18)`, `*(f32*)(state+0x3C)`, `*(f32*)(state+0x40)`, `*(f32*)(state+0x44)`, `*(f32*)(state+0x48)` |
| `func_15160B74` | `light.c` | 14 | 1: `*(s32*)(entity+0x1D4)` |
| `func_15163F50` | `light.c` | 8 | 1: `*(u8*)((u8*)temp_v1+0x3B)` |
| `func_1516434C` | `light.c` | 11 | 1: `*(u8*)((u8*)temp_v0+4)` |
| `func_15106214` | `game_133190.c` | 20 | 6: `*(f32*)((u8*)arg0+0x38)`, `*(f32*)((u8*)arg0+0x3C)`, `*(f32*)((u8*)arg0+0x40)` |
| `func_15107924` | `game_133190.c` | 12 | 1: `*(u8*)((u8*)temp_t6+0x3B)` |
| `func_15107E48` | `game_133190.c` | 9 | 4: `*(f32*)((u8*)arg0+0x14)`, `*(f32*)((u8*)arg0+0x18)`, `*(f32*)((u8*)arg0+0x1C)`, `*(u8*)((u8*)temp_s1+0x3B)` |
| `func_151BC5A4` | `game_1E9A30.c` | 9 | 1: `*(u8*)((u8*)arg0+0x44)` |
| `func_151BC64C` | `game_1E9A30.c` | 14 | 1: `*(s8*)(actor+0x2D)` |
| `func_151BD2BC` | `game_1E9A30.c` | 3 | 1: `*(u8*)((u8*)temp_v0+0x3B)` |
| `func_151BD828` | `game_1E9A30.c` | 2 | 1: `*(f32*)(arg0+0x14C)` |
| `func_151BE0AC` | `game_1E9A30.c` | 1 | 1: `((u8*)arg1)[4]` |
| `func_151D2E5C` | `game_1FFF60.c` | 12 | 1: `*(s32*)((u8*)arg0+0x10)` |
| `func_151D324C` | `game_1FFF60.c` | 9 | 2: `*(s32*)((u8*)arg0+0x10)` |
| `func_151D7538` | `game_204660.c` | 1 | 1: `((u8*)arg1)[4]` |
| `func_151D9534` | `game_2062D0.c` | 16 | 2: `*(f32*)(actor+0x38)`, `*(f32*)(actor+0x3C)` |

In 18 of the 25 a single access is the difference. Where it was inspected
(`func_1512523C`), the member form moved one `lwc1` across a `lui`: the same
instructions in another order. These functions keep their R4 findings; the
profile's `// RULE-EXCEPTION` note is the route for an access the bytes pin,
and the checker does not read that note for R4 today.

## Accesses the plan left

| count | reason |
| --- | --- |
| 14 | overlaps unk_N |
| 6 | <struct> has no member at 0xN |
| 5 | f32 and Vec3f share offset 0xN |
| 3 | a global is declared as a struct in another unit elsewhere |
| 1 | offset expression is not a plain base plus constant |
| 1 | 0xN is in padding member pad18 of <struct> |
| 1 | f32 and Vec3i share offset 0xN |
| 1 | s16 does not fit member unknown1C (u8) |
| 1 | type Entry is not declared at file scope |

"Overlaps" and "share offset" are two reads of one range at different widths
or as different aggregates (a `Vec3f` and its first `f32`); a person decides
which is the member. "Has no member" and "padding member" mean the base
already has a struct that does not describe the offset yet: extend that
struct, do not add a second one.

## Whole-tree estimate

`./conker r4-convert --plan` over all of `src/` after the pilot (no compiler):
1,688 functions still have R4 shapes, 9,413 accesses can be placed and 810
cannot; 1,349 functions (80%) are fully covered by the plan and 204 have
nothing the plan can place. At the pilot's gate pass rate that is about
1,200 further functions cleared of R4 (about 71% of the remainder, the same
proportion the round-30 typed-member sweep measured on deferred candidates).
Only functions with no other [match] finding then count as matched under the
rules: 114 of the pilot's 200 did; the rest still carry R2 (or, for one, R1).

## Limits of the generated source

- Parameters keep their declared type, so the body casts at each use
  (`((Func1512317CArg0 *)arg0)->unk_2C`). Retyping the parameter is a prototype
  change and was out of scope.
- Structs are per pointer per function. Identical ones in a unit are emitted
  once; a caller and callee that read different members of one object still
  get two structs. Merging them is review work with call evidence.
- Member types are the cast types the source used, not ROM-audited types.
