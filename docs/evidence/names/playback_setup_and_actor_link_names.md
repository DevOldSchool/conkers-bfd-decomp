# MP3 playback setup and actor object links

[Names and their evidence](README.md)

These US names await review.

The [playback reconstruction](../libraries/libultrare_us_mp3_playback_reconstruction.md) identifies the final call at 0x151F3C34 as `mp3_set_dma_func` and its argument at 0x151F3C4C as `mp3_handle_dma`. The three calls to 0x10012844 pass the same heap in the third argument of `alHeapDBAlloc`. Its main image address is [0x80012844](../../../config/symbols/us.txt). These identify this initializer without assuming a caller.

In `actor_update_placed_object_link`, bits 12 through 14 give the type and bits 0 through 11 give the object index. The optional resolution step happens before the test for type 3. The stub never changes the link in this build.

## Playback setup

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15016170` | `mp3_init_playback` | [The initializer](../../../src/game/audio/mp3_playback_init.c) clears the playback block, requests buffers of 0x50, 0x440 and 8 bytes from one audio heap, sets pan to 64 and volume to 0x7FFF and installs the DMA handler. |
| `D_800E0D80` | `g_Mp3Vars` | [The SDK link script](../../../config/game/us-sdk.ld) places this symbol at the start of the block. The [GAME view](../../../include/game_mp3.h) includes the full 0xA0-byte clear, four bytes beyond the SDK structure. |
| `D_8002BC10` | `n_eqpower` | The same link script places the SDK table here. The mixer uses pan and 127 minus pan to index the two channel gains, then scales both products by shifting right 15. |

## Actor links

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504AEF4` | `actor_resolve_object_link_stub` | [The caller](../../../src/game/actors/actor_and_player_updates.c) passes the selected object link and the address of an index only for type zero. It would pack a nonzero returned type above the index. This stub returns zero for every input and leaves the index untouched. |
