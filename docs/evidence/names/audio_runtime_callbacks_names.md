# Audio callback addresses

[Names and their evidence](README.md)

These US names await review.

The [manager](../../../src/main/init_8F90.c) assigns these function addresses to the thread entry point and [driver callbacks](../../../include/main_audio.h). The runtime aliases in main identify the same code as the existing definitions 0x70000000 higher. They have their own symbols because both addresses occur in the main link. The unchanged callback declarations describe how the driver calls them. These are code addresses even though their old labels began with `D_`.

## Entry points in the 0x1000 mapping

The two factories initialize their list heads on first use. In each manager the available list begins at the corresponding buffer array. A cache miss in `audio_dma_read` moves a node to the active list at offset 4. `audio_dma_release_old` returns expired nodes to the available list.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_10009400` | `audio_thread_runtime` | Thread 4 is created with this entry point, corresponding to audio_thread at 0x80009400. |
| `D_10009980` | `audio_dma_new_runtime` | The driver configuration's dma callback is the runtime address of audio_dma_new. |
| `D_100097CC` | `audio_dma_read_runtime` | audio_dma_new returns this ALDMAproc. The main implementation is audio_dma_read. |
| `D_10009FFC` | `audio_bank_fetch_new_runtime` | The fetch factory in AudioDriverConfig points to audio_bank_fetch_new. |
| `D_10009CBC` | `audio_bank_fetch_runtime` | The bank factory returns the runtime address of audio_bank_fetch after initializing the bank lists. |
| `D_10009B2C` | `audio_bank_release_runtime` | The release callback corresponds to audio_bank_release, which decrements the reference count on an untagged handle. |
| `D_10009B4C` | `audio_bank_release_now_runtime` | The releaseNow callback corresponds to audio_bank_release_now. It frees the record when the count reaches zero. |
| `D_10009B90` | `audio_bank_retain_runtime` | The retain callback corresponds to audio_bank_retain, which checks the record state and fetch mode before adjusting the count. |
