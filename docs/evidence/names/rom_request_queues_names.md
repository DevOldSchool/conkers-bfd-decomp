# ROM request queues

[Names and their evidence](README.md)

These US names await review.

[rom_init](../../../src/main/init_4470.c) creates the queues and initializes the request index. The [device manager](../../../src/main/init_2E50.c) and the direct reader coordinate through three volatile bytes. The 300-element arrays describe the storage. Both counters are bytes, so their comparisons to 0x12B and 0x12C cannot succeed. The per-thread lookup also admits index 3 despite the three initialized queues. Whether callers exercise these cases is a separate question.

## Queue storage

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800380E0` | `gPiManagerMessages` | The PI manager receives storage for 200 command messages ending at the next array. |
| `D_800388B0` | `gPiManagerQueue` | osCreatePiManager receives this queue and the 200-slot message buffer. |
| `D_80038400` | `gRomReadMessages` | Storage for the 300 completions on gRomReadQueue. |
| `D_800388F8` | `gRomBlockingMessages` | Each per-thread queue receives the address of one message slot here. |
| `D_80038904` | `gRomBlockingMessagesEnd` | rom_init compares the next message address to this label, three pointer slots beyond the start. |
| `D_80038908` | `gRomBlockingQueues` | Three queues initialized with capacity one. Both blocking read paths select one by thread index. |
| `D_800388E0` | `gMenuRomRequest` | The [pause menu](../../../src/game/ui/menu_and_match_flow.c) passes this OSIoMesg to osPiStartDma and receives the completion through the first blocking queue. |

## Direct and queued reads

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80038950` | `gRomReadRequests` | The nonblocking path indexes the OSIoMesg array before starting a PI transfer. |
| `D_8003A570` | `gRomReadRequestIndex` | Selects the next request, independently of the pending read count. The index is a byte in the matched source. |
| `D_8003A572` | `gRomDirectReadActive` | Set around rom_read_direct. The device manager tests it before starting a read. |
| `D_8003A573` | `gPiReadActive` | Raised on entry to the manager's read path and cleared on completion. The direct reader waits for it to clear. |
| `D_8003A575` | `gPiWaitingForDirectRead` | The manager sets this flag before stopping piThread and clears it after resuming. The direct reader checks it to restart the thread. |
