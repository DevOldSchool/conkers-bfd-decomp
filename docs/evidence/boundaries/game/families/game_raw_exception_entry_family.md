# US exception-entry source family

Evidence kind: `structural_analysis`. The complete raw range
`0xADAF0:0xAE5B0` contains four callable entries: `func_150ADAF0`,
`func_150AE280`, `func_150AE35C`, and `func_150AE36C`. The raw assembly index
recognizes all four, while the independent linear CSV folds `func_150AE280`
into the preceding handwritten routine.

`func_150AE280` is an externally referenced entry: `func_1509F850` calls it
directly. Its code restores the saved stack pointer at `D_800D3858` and
branches back into the handwritten exception routine, establishing a deliberate
alternate entry rather than a speculative split. Owned game-data words select
`func_150AE35C` and `func_150AE36C` at `0x80089D14` and `0x80089E70`.

The 2,752-byte range is 16-byte aligned, no conditional branch crosses its
outer endpoints, and its SHA-1 is
`77f4adddbc625d3d881dba5c7ecd89e3f4a8a58e`. Every member remains raw assembly.

## Split at `0xAE2A0` (maintainer ruling, 2026-12-23)

The maintainer approved splitting this unit at `0xAE2A0` on 2026-12-23. The
approval covers this boundary only. The paragraphs above describe the range
as it was registered before the split and before `func_150AE2A0` was
separated from `func_150AE280`
([branch-out routines](game_handwritten_branch_out_routines.md)); "Every
member remains raw assembly" no longer holds.

| Unit | US range | Bytes | SHA-1 | Members |
| --- | --- | ---: | --- | --- |
| `src/game/game_DAFA0.c` (object from `src/game/game_DAFA0.s`) | `0xADAF0:0xAE2A0` | 1,968 | `e40598d5987a799a2d67d4f5a8bc0c560361d666` | `func_150ADAF0`, `func_150AE280`: original assembly |
| `src/done/game/game_DB750.c` | `0xAE2A0:0xAE5B0` | 784 | `7ffccbeac42d2d57a707ff84acc1c260f5fdaaff` | `func_150AE2A0`, `func_150AE35C`, `func_150AE36C`: matched C |

Evidence that `0xAE2A0` is an object boundary:

- The two sides cannot come from one compiler input. `func_150ADAF0` holds
  eleven trapping `add`/`addi`/`sub` instructions (first at `0x150ADE24`)
  and is entered again by `func_150AE280`, which replaces `$sp` in the delay
  slot (`0x150AE294`) of a branch into its body (`b .L150AE0AC` at
  `0x150AE290`); the [original assembly audit](../../original_asm_audit.md)
  records both as proven assembly. The three functions from `0x150AE2A0`
  are byte-identical IDO 5.3 output of the checked-in C. IDO C has no inline
  assembly, so an object holds one or the other.
- `0xAE2A0` is 16-byte aligned, and `func_150AE280` ends with two zero
  words (`0x150AE298`, `0x150AE29C`) after the delay slot of its final
  branch. Nothing branches to them; they are the padding an assembler or
  linker adds at the end of a `.text` section.
- The new C unit ends on a boundary too: `jr $ra` at `0x150AE5A4`, a zero
  word in its delay slot and one more zero word up to `0xAE5B0`.
- The unit's only `.rodata` (four `f32` constants at `0x8009F750`,
  [float constants](../../../data-layout/game_db750_float_constants.md)) is
  read by `func_150AE2A0` alone. It moves with the C unit.
- No branch, jump or direct call crosses `0xAE2A0` in either direction.
  (Calls through registers were not traced.)

`./conker split-source-unit --source src/game/game_DAFA0.c --new-source
src/game/game_DB750.c --us-split 0xAE2A0` made the split and
`./conker progress integrate func_150AE2A0` completed the C unit. The
integrated GAME image is byte-identical with the two objects. The three C
functions keep their `matched` state; `./conker rules` reports the same
result for them before and after (3 with matching bytes, 2 matched under the
rules, the same 16 R4 findings in `func_150AE36C`).

The family name is historical. Nothing in `func_150ADAF0` or
`func_150AE280` handles a processor exception: the first interprets event
scripts and the second abandons the running script, as the comments in
`src/game/game_DAFA0.s` set out instruction by instruction.
