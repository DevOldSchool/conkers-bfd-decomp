# Runtime addresses of OS callbacks

[Names and their evidence](README.md)

These US names await review.

[PI setup](../../../src/main/init_30A0.c), [VI setup](../../../src/main/init_34E0.c) and [thread initialization](../../../src/main/init_37F0.c) use the 0x10000000 mapping of main. The suffix distinguishes those addresses from the 0x80000000 symbols for the same code. The existing byte declaration for the return address supplies an address only.

Compare the SDK sources `src/io/pimgr.c`, `src/io/vimgr.c` and `src/os/createthread.c`. For the DMA entries the linked names follow the aliases in `include/PRinternal/piint.h`. The [US profile](../../../config/profiles/us.yaml) places the two library objects at 0x23850 and 0x23930.

## Thread destinations

| Was | Name | Evidence |
| --- | --- | --- |
| `D_10002E50` | `__osDevMgrMain_runtime` | The PI thread starts here with &__osPiDevMgr. The linked main routine at 0x80002E50 is __osDevMgrMain. |
| `D_10003658` | `viMgrMain_runtime` | The VI thread starts here with &__osViDevMgr. The body in the same file is viMgrMain at 0x80003658. |
| `D_10007BF8` | `__osCleanupThread_runtime` | The saved ra in a new thread. The [return path](../../../src/main/init_71D0.s) clears a0 and calls the thread destroy routine. |

## PI transfers

| Was | Name | Evidence |
| --- | --- | --- |
| `D_10023850` | `osPiRawStartDma_runtime` | The PI manager's dma field takes four arguments. The linked pirawdma object defines osPiRawStartDma at 0x80023850. |
| `D_10023930` | `osEPiRawStartDma_runtime` | The edma field takes an additional OSPiHandle pointer first. The epirawdma object defines osEPiRawStartDma at 0x80023930. |
