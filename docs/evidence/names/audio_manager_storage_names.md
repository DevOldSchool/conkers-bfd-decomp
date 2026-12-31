# Audio manager storage

[Names and their evidence](README.md)

These US names await review.

[The audio manager](../../../src/main/init_8F90.c) allocates two command buffers and three output buffers. The four queue capacities come from osCreateMesgQueue. The [library wrappers](../../../lib/libultrare/src/libultrare/audio/n_sl.c) identify the driver storage and the SDK [microcode header](../../../lib/ultralib/include/PR/ucode.h) supplies the aspMain spelling. The AudioBufferState byte at 0x16 records the fetch mode, separate from the signed reference count changed by retain and release.

## Manager storage and commands

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AE4C` | `gAudioCommandIndex` | Picks one of the two command buffers for n_alAudioFrame. The task uses the same buffer and submission toggles the index with XOR 1. |
| `D_8002AE54` | `gAudioEffectParameters` | Copied into a local AudioEffectParameters whose two rows supply params[0] and params[1] to driver initialization. |
| `D_8002C960` | `aspMainDataStart` | The task's ucode_data points at the start of asp_data in the [US profile](../../../config/profiles/us.yaml). The SDK's ucode.h declares the aspMain data symbol. |
| `D_8003E380` | `gAudioDriverGlobalsPtr` | Receives the same address as the first argument to n_alInit. |
| `D_8003E384` | `gAudioFreeUnusedBanksRequested` | [Level setup](../../../src/game/levels/level_start.c) sets this flag. audio_bank_finish_reads calls audio_bank_free_unused and clears it. |
| `D_8003E388` | `gAudioSlots` | The AudioWorkSlots view stores the command buffers and task pointers. audio_make_frame indexes the initial Acmd pointers directly. |
| `D_8003E640` | `gAudioDriverGlobals` | The linked n_alInit and n_alClose both receive this storage for the driver globals. |
| `D_80040F90` | `gAudioBufferSampleCapacity` | Frame samples plus 0x54. Each of the three sample buffers allocates four bytes times this count. |
| `D_80040F94` | `gAudioMaxCommands` | Receives the device configuration's maxCommands after the allocation loop. |

## Queues and transfers

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8003B200` | `gAudioTaskQueue` | The [scheduler](../../../src/main/init_49E0.c) receives the pointer sent by audio_make_frame into gSchedulerAudioTask. |
| `D_8003E5E8` | `gAudioMessages` | Eight message slots for gAudioQueue. |
| `D_8003E620` | `gAudioCompletionMessages` | Eight message slots for gAudioCompletionQueue. |
| `D_80040F98` | `gAudioDmaRequests` | Thirty-two OSIoMesg records indexed by the DMA read count in audio_dma_read. |
| `D_800412B0` | `gAudioDmaMessages` | The 32 message slots supplied to gAudioDmaQueue. |
| `D_80041330` | `gAudioBankRequests` | Forty OSIoMesg records selected by the bank read count in audio_bank_fetch. |
| `D_80041708` | `gAudioBankMessages` | The 40 message slots supplied to gAudioBankQueue. |
