# SP task pointer aliases

[Names and their evidence](README.md)

These US names await review.

[The task loader](../../../src/main/init_3220.c) first copies the entire 0x40-byte OSTask to tmp_task at 0x80036B60. It passes each nonnull pointer below to osVirtualToPhysical and writes the result into the same field. The function returns the address of that copy.

These are linker aliases into the one temporary task. Compare the order and offsets of the fields in `PR/sptask.h` with the SDK's `src/io/sptask.c`. The boot code pointer at offset 8 is outside this conversion sequence.

## Pointer aliases in tmp_task

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80036B70` | `gTmpTaskUcode` | Offset 0x10 in tmp_task. Corresponds to OSTask.t.ucode. |
| `D_80036B78` | `gTmpTaskUcodeData` | Offset 0x18 in tmp_task. Corresponds to OSTask.t.ucode_data. |
| `D_80036B80` | `gTmpTaskDramStack` | Offset 0x20 in tmp_task. Corresponds to OSTask.t.dram_stack. |
| `D_80036B88` | `gTmpTaskOutputBuffer` | Offset 0x28 in tmp_task. Corresponds to OSTask.t.output_buff. |
| `D_80036B8C` | `gTmpTaskOutputBufferSize` | Offset 0x2C in tmp_task. Corresponds to OSTask.t.output_buff_size. |
| `D_80036B90` | `gTmpTaskData` | Offset 0x30 in tmp_task. Corresponds to OSTask.t.data_ptr. |
| `D_80036B98` | `gTmpTaskYieldData` | Offset 0x38 in tmp_task. Corresponds to OSTask.t.yield_data_ptr. |
