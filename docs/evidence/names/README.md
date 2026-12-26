# Names and their evidence

[Evidence index](../README.md) · [Documentation](../../README.md)

| Read this for | Page |
| --- | --- |
| Names from the SDK and from ROM strings, and how the others were found | this page |
| Names that wait for the pending functions | [Waiting names](waiting_names.md) |
| Functions that belong to one level | [Level functions](level_functions.md) |

The [naming ruling](../../code-rules.md#naming) puts our own conventions first
(maintainer, 2026-12-26). A label in a ROM is evidence for what a thing is, and
its spelling is not copied. SDK names keep the SDK's spelling. No name comes
from another project; `lib/libultrare` was built from other reconstructions, so
its names do not count either.

The names change no byte. All 803 objects of main, the debugger and GAME were
compared before and after: section bytes are equal and relocations differ only
in the symbol names.

## SDK functions and globals

Each address was already bound to its SDK object by the reviewed library
layout, or the C was compared with the file. Paths are under `lib/ultralib/`.
`0x1002xxxx` addresses are the names GAME calls them by.

| Address | Was | Name | Evidence |
| --- | --- | --- | --- |
| `0x10022EEC` | `func_10022EEC` | `strlen` | `src/libc/string.c` |
| `0x10023580` | `func_10023580` | `osSendMesg` | `src/os/sendmesg.c` |
| `0x10023720` | `func_10023720` | `__osPiGetAccess` | `src/io/piacs.c` |
| `0x10023764` | `func_10023764` | `__osPiRelAccess` | `src/io/piacs.c` |
| `0x10024770` | `func_10024770` | `osGetCount` | `src/os/getcount.s` |
| `0x10024A40` | `func_10024A40` | `osSetTimer` | `src/os/settimer.c` |
| `0x10024C84` | `func_10024C84` | `osContGetReadData` | `src/io/contreaddata.c` |
| `0x10025340` | `func_10025340` | `osContInit` | `src/io/controller.c` |
| `0x10025750` | `func_10025750` | `__osSiGetAccess` | `src/io/siacs.c` |
| `0x10025794` | `func_10025794` | `__osSiRelAccess` | `src/io/siacs.c` |
| `0x100257C0` | `func_100257C0` | `__osSiRawStartDma` | `src/io/sirawdma.c` |
| `0x100267A0` | `func_100267A0` | `osPiRawReadIo` | `include/PRinternal/piint.h` |
| `0x10026800` | `func_10026800` | `__ull_rshift` | `src/libc/ll.c` |
| `0x10026868` | `func_10026868` | `__ull_div` | `src/libc/ll.c` |
| `0x100268A4` | `func_100268A4` | `__ll_lshift` | `src/libc/ll.c` |
| `0x10026968` | `func_10026968` | `__ll_mul` | `src/libc/ll.c` |
| `0x15047F00` | `func_15047F00` | `guPerspectiveF` | `src/gu/perspective.c` |
| `0x15048134` | `func_15048134` | `guPerspective` | `src/gu/perspective.c` |
| `0x151DD460` | `func_151DD460` | `osEepromProbe` | `src/io/conteepprobe.c` |
| `0x151DD65C` | `func_151DD65C` | `__osPackEepWriteData` | `src/io/conteepwrite.c` |
| `0x151DD710` | `func_151DD710` | `__osEepStatus` | `src/io/conteepwrite.c` |
| `0x151EF640` | `func_151EF640` | `osViSetSpecialFeatures` | `src/io/visetspecial.c` |
| `0x151EF954` | `func_151EF954` | `guOrtho` | `src/gu/ortho.c` |
| `0x151EFD00` | `func_151EFD00` | `guMtxF2L` | `src/mgu/mtxf2l.s` |
| `0x151EFE00` | `func_151EFE00` | `guMtxIdentF` | `src/mgu/mtxidentf.s` |
| `0x151EFF94` | `func_151EFF94` | `sprintf` | `src/libc/sprintf.c` |
| `0x151F00E0` | `func_151F00E0` | `guMtxCatL` | `src/gu/mtxcatl.c` |
| `0x151F0140` | `func_151F0140` | `guMtxXFMF` | `src/gu/mtxcatf.c` |
| `0x8000030C` | `D_8000030C` | `osResetType` | `include/PR/os_system.h` |
| `0x80000310` | `D_80000310` | `osCicId` | `include/PR/os_system.h` |
| `0x80002DB0` | `func_80002DB0` | `osAiSetNextBuffer` | `src/io/aisetnextbuf.c` |
| `0x80002E50` | `func_80002E50` | `__osDevMgrMain` | `src/io/devmgr.c` |
| `0x800030A0` | `func_800030A0` | `osCreatePiManager` | `src/io/pimgr.c` |
| `0x80003220` | `func_80003220` | `_VirtualToPhysicalTask` | `src/io/sptask.c` |
| `0x80003330` | `func_80003330` | `osSpTaskLoad` | `src/io/sptask.c` |
| `0x8000349C` | `func_8000349C` | `osSpTaskStartGo` | `src/io/sptask.c` |
| `0x800034E0` | `func_800034E0` | `osCreateViManager` | `src/io/vimgr.c` |
| `0x80003658` | `func_80003658` | `viMgrMain` | `src/io/vimgr.c` |
| `0x80012820` | `func_80012820` | `alHeapInit` | `src/audio/heapinit.c` |
| `0x80012844` | `func_80012844` | `alHeapDBAlloc` | `src/audio/heapalloc.c` |
| `0x800128D0` | `func_800128D0` | `alSeqFileNew` | `src/audio/bnkf.c` |
| `0x800186DC` | `func_800186DC` | `alCSeqSetLoc` | `src/audio/cseq.c` |
| `0x80019AB0` | `func_80019AB0` | `alCents2Ratio` | `src/audio/cents2ratio.c` |
| `0x800226F0` | `func_800226F0` | `bzero` | `src/libc/bzero.s` |
| `0x80022790` | `func_80022790` | `osInitialize` | `include/PR/os_host.h` |
| `0x80022A30` | `func_80022A30` | `__osSetSR` | `src/os/setsr.s` |
| `0x80022A40` | `func_80022A40` | `__osGetSR` | `src/os/getsr.s` |
| `0x80022A50` | `func_80022A50` | `__osSetFpcCsr` | `src/os/setfpccsr.s` |
| `0x80022A60` | `func_80022A60` | `osStartThread` | `src/os/startthread.c` |
| `0x80022BB0` | `func_80022BB0` | `osSetThreadPri` | `src/os/setthreadpri.c` |
| `0x80022C90` | `func_80022C90` | `osInvalICache` | `src/os/invalicache.s` |
| `0x80022D10` | `func_80022D10` | `osInvalDCache` | `src/os/invaldcache.s` |
| `0x80022E00` | `func_80022E00` | `osStopThread` | `src/os/stopthread.c` |
| `0x80023390` | `func_80023390` | `__osAiDeviceBusy` | `src/io/ai.c` |
| `0x800233C0` | `func_800233C0` | `osVirtualToPhysical` | `src/os/virtualtophysical.c` |
| `0x80023440` | `func_80023440` | `osRecvMesg` | `src/os/recvmesg.c` |
| `0x80023580` | `func_80023580` | `osSendMesg` | `src/os/sendmesg.c` |
| `0x800236D0` | `func_800236D0` | `__osPiCreateAccessQueue` | `src/io/piacs.c` |
| `0x80023790` | `func_80023790` | `osCreateMesgQueue` | `src/os/createmesgqueue.c` |
| `0x80023830` | `func_80023830` | `osGetThreadPri` | `src/os/getthreadpri.c` |
| `0x80023A10` | `func_80023A10` | `bcopy` | `src/libc/bcopy.s` |
| `0x80023D20` | `func_80023D20` | `osWritebackDCache` | `src/os/writebackdcache.s` |
| `0x80023DA0` | `func_80023DA0` | `__osSpSetStatus` | `src/io/spsetstat.c` |
| `0x80023DB0` | `func_80023DB0` | `__osSpSetPc` | `src/io/spsetpc.c` |
| `0x80023DF0` | `func_80023DF0` | `__osSpRawStartDma` | `src/io/sprawdma.c` |
| `0x80023E80` | `func_80023E80` | `__osSpDeviceBusy` | `src/io/sp.c` |
| `0x80023EB0` | `func_80023EB0` | `__osTimerServicesInit` | `src/os/timerintr.c` |
| `0x80023F3C` | `func_80023F3C` | `__osTimerInterrupt` | `src/os/timerintr.c` |
| `0x800242B0` | `func_800242B0` | `__osViInit` | `src/io/vi.c` |
| `0x80024400` | `func_80024400` | `__osViGetCurrentContext` | `src/io/vigetcurrcontext.c` |
| `0x80024410` | `func_80024410` | `__osViSwapContext` | `src/io/viswapcontext.c` |
| `0x80024770` | `func_80024770` | `osGetCount` | `src/os/getcount.s` |
| `0x800247C0` | `func_800247C0` | `osViSetMode` | `src/io/visetmode.c` |
| `0x80024830` | `func_80024830` | `osViSwapBuffer` | `src/io/viswapbuf.c` |
| `0x80024880` | `func_80024880` | `osSetIntMask` | `src/os/setintmask.s` |
| `0x80024920` | `func_80024920` | `osPiStartDma` | `src/io/pidma.c` |
| `0x80024A30` | `func_80024A30` | `osAiGetStatus` | `src/io/aigetstat.c` |
| `0x80024A40` | `func_80024A40` | `osSetTimer` | `src/os/settimer.c` |
| `0x80024B20` | `func_80024B20` | `osSpTaskYielded` | `src/io/sptaskyielded.c` |
| `0x80024BA0` | `func_80024BA0` | `osSpTaskYield` | `src/io/sptaskyield.c` |
| `0x80024E20` | `func_80024E20` | `osViGetCurrentFramebuffer` | `src/io/vigetcurrframebuf.c` |
| `0x80024E60` | `func_80024E60` | `osViGetNextFramebuffer` | `src/io/vigetnextframebuf.c` |
| `0x80024EA0` | `func_80024EA0` | `osViSetEvent` | `src/io/visetevent.c` |
| `0x80024F10` | `func_80024F10` | `osWritebackDCacheAll` | `src/os/writebackdcacheall.s` |
| `0x80024F40` | `func_80024F40` | `osGetTime` | `src/os/gettime.c` |
| `0x80025750` | `func_80025750` | `__osSiGetAccess` | `src/io/siacs.c` |
| `0x80025794` | `func_80025794` | `__osSiRelAccess` | `src/io/siacs.c` |
| `0x800257C0` | `func_800257C0` | `__osSiRawStartDma` | `src/io/sirawdma.c` |
| `0x80025870` | `func_80025870` | `__osContRamWrite` | `src/io/contramwrite.c` |
| `0x80025C20` | `func_80025C20` | `__osContRamRead` | `src/io/contramread.c` |
| `0x80025FD0` | `func_80025FD0` | `__osContAddressCrc` | `src/io/crc.c` |
| `0x800263D0` | `func_800263D0` | `osAiSetFrequency` | `src/io/aisetfreq.c` |
| `0x8002AB50` | `D_8002AB50` | `__osPiDevMgr` | `src/io/pimgr.c` |
| `0x8002AB6C` | `D_8002AB6C` | `__osPiTable` | `src/io/pimgr.c` |
| `0x8002AB70` | `D_8002AB70` | `__osViDevMgr` | `src/io/vimgr.c` |
| `0x8002BD10` | `D_8002BD10` | `osClockRate` | `src/os/initialize.c` |
| `0x8002BD60` | `D_8002BD60` | `__osPiAccessQueueEnabled` | `src/io/piacs.c` |
| `0x8002BDE0` | `D_8002BDE0` | `__osViCurr` | `src/io/vi.c` |
| `0x8002BDFC` | `D_8002BDFC` | `__osActiveQueue` | `src/os/thread.c` |
| `0x8002BE00` | `D_8002BE00` | `__osRunningThread` | `src/os/thread.c` |
| `0x80035910` | `D_80035910` | `piThread` | `src/io/pimgr.c` |
| `0x80036B40` | `D_80036B40` | `piEventQueue` | `src/io/pimgr.c` |
| `0x80036B58` | `D_80036B58` | `piEventBuf` | `src/io/pimgr.c` |
| `0x80036B60` | `D_80036B60` | `tmp_task` | `src/io/sptask.c` |
| `0x80036BA0` | `D_80036BA0` | `viThread` | `src/io/vimgr.c` |
| `0x80037DD0` | `D_80037DD0` | `viEventQueue` | `src/io/vimgr.c` |
| `0x80037DE8` | `D_80037DE8` | `viEventBuf` | `src/io/vimgr.c` |
| `0x80037E00` | `D_80037E00` | `viRetraceMsg` | `src/io/vimgr.c` |
| `0x80037E18` | `D_80037E18` | `viCounterMsg` | `src/io/vimgr.c` |
| `0x80037E30` | `D_80037E30` | `retrace` | `src/io/vimgr.c` |
| `0x800419A8` | `D_800419A8` | `gSoundTunes` | debug ROM `0x195850`: `tuneArray[%d]` |
| `0x80041FE0` | `D_80041FE0` | `gSoundDynamicSounds` | debug ROM `0x195884`: `dynamicSounds[%d]` |
| `0x800428F8` | `D_800428F8` | `__osPiAccessQueue` | `include/PRinternal/piint.h` |
| `0x800429B0` | `D_800429B0` | `__osCurrentTime` | `src/os/timerintr.c` |
| `0x800429B8` | `D_800429B8` | `__osBaseCounter` | `src/os/timerintr.c` |
| `0x800429BC` | `D_800429BC` | `__osViIntrCount` | `src/os/timerintr.c` |
| `0x800429D0` | `D_800429D0` | `__osPfsPifRam` | `src/io/pfsisplug.c` |
| `0x80042A10` | `D_80042A10` | `__osContPifRam` | `src/io/controller.c` |
| `0x80042A50` | `D_80042A50` | `__osContLastCmd` | `src/io/controller.c` |
| `0x80042A51` | `D_80042A51` | `__osMaxControllers` | `src/io/controller.c` |
| `0x80042A58` | `D_80042A58` | `__osEepromTimer` | `src/io/controller.c` |
| `0x80042A78` | `D_80042A78` | `__osEepromTimerQ` | `include/PRinternal/controller.h` |
| `0x80042A90` | `D_80042A90` | `__osEepromTimerMsg` | `src/io/controller.c` |
| `0x800E0A30` | `D_800E0A30` | `__osEepPifRam` | `src/io/conteepread.c` |

## Struct members

The debug ROM (SHA-1 `3b99222ee76f6277a963142cd807b3df25d5174f`) has struct
inspectors, `rom_debug_struct.c`, that print a label and then load the member.
The load gives the debug offset, width and sign.

Offsets in the actor extension are the same in both builds. The actor grows by 4
from about `0x1C4`. The camera grows by 2 to `0x10` in steps from `0x270` on, so
each camera offset was checked against members known on both sides of it, and
against instructions of paired functions where one uses the member.

| Struct | Offset | Was | Name | Label and its address |
| --- | --- | --- | --- | --- |
| actor, `struct127` | `0x268` | `unk_268` | `hitTriangleBounds` | `hit_box_array`, `0x195EB0` |
| actor, `struct127` | `0x26C` | `unk_26C` | `hitTriangleHeights` | `hit_ylimit_array`, `0x195EC0` |
| actor extension, `struct126` | `0x14` | `unk14` | `drunkWaistWobble` | `pssd_waist_wobble`, `0x195FCC` |
| actor extension, `struct126` | `0x1C` | `unk_1C` | `waterRiseSpeed` | `water_up`, `0x196010` |
| actor extension, `struct126` | `0x23` | `unk_23` | `doorWalkTimer` | `door_walkf_time`, `0x19602C` |
| actor extension, `struct126` | `0x3C` | `unk_3C` | `turn` | `turn`, `0x1960C0` |
| actor extension, `struct126` | `0x74` | `unk_74` | `contextA` | `context_a`, `0x196188` |
| actor extension, `struct126` | `0x7A` | `unk_7A` | `contextZoneIndex` | `cont_zone_ind`, `0x1961DC` |
| actor extension, `struct126` | `0x195` | `unk195` | `snipedTimer` | `being_sniped`, `0x196220` |
| actor extension, `struct126` | `0x196` | `unk_196` | `snipedByActorIndex` | `being_s_char`, `0x196230` |
| actor extension, `struct126` | `0x1AC` | `unk_1AC` | `onFire` | `on_fire`, `0x1962AC` |
| actor extension, `struct126` | `0x1AE` | `unk_1AE` | `ammoCount` | `ammo_count`, `0x1962B4` |
| camera, `struct108` | `0xDC` | `unkDC` | `motion` | `Motion`, `0x196BC4` |
| camera, `struct108` | `0x238` | `unk238` | `lastFrame` | `LastFrame`, `0x196C60` |
| camera, `struct108` | `0x240` | `unk240` | `specialMoveFlags` | `SpecialMove`, `0x196C88` |
| camera, `struct108` | `0x24C` | `unk24C` | `distanceSpeedXZ` | `DistSpeedXZ`, `0x196CB8` |
| camera, `struct108` | `0x250` | `unk250` | `distanceSpeedY` | `DistSpeedY`, `0x196CC4` |
| camera, `struct108` | `0x26C` | `unk26C` | `slackenFactor` | `SlackenK`, `0x196D0C` |
| camera, `struct108` | `0x274` | `unk_274` | `fixedTransitionStatus` | `FToFromStatus`, `0x196D28` |
| camera, `struct108` | `0x38C` | `unk38C` | `addedPitch` | `AddOnPitch`, `0x196E0C` |
| camera, `struct108` | `0x3CC` | `unk3CC` | `actorIndex` | `CharIndex`, `0x196EF0` |
| camera, `struct108` | `0x3DC` | `unk_3DC` | `swimLockedYaw` | `SwimLockedRy`, `0x196F18` |
| camera, `struct108` | `0x3E0` | `unk3E0` | `fixedZoneAngleRadians` | `FZoneAdjustAngleRad`, `0x196F28` |
| camera, `struct108` | `0x5D0` | `unk_5D0` | `clampYAngle` | `ClampYAngle`, `0x196FC8` |
| camera, `struct108` | `0x5D4` | `unk5D4` | `clampYTop` | `ClampYTop`, `0x196FD4` |
| camera, `struct108` | `0x5D8` | `unk5D8` | `clampYBottom` | `ClampYBottom`, `0x196FE0` |
| camera, `struct108` | `0x5DC` | `unk_5DC` | `panButtonYaw` | `PanButtonAddOn`, `0x196FF0` |
| camera, `struct108` | `0x5F8` | `unk_5F8` | `sideHitsClear` | `SideHitsClear`, `0x19704C` |
| camera, `struct108` | `0x5FA` | `unk5FA` | `verticalHitsCounter` | `UDHitsCounter`, `0x19705C` |
| camera, `struct108` | `0x630` | `unk_630` | `autoRotateVelocity` | `AutoRotateAngleVel`, `0x1970B4` |
| camera, `struct108` | `0x640` | `unk_640` | `attributes` | `Attributes`, `0x1970FC` |
| camera, `struct108` | `0x67C` | `unk67C` | `nearPlane` | `NearPlane`, `0x19717C` |
| camera, `struct108` | `0x738` | `unk_738` | `lastMagnitudesZone` | `LastMagsZoneConsider`, `0x1971E4` |
| camera, `struct108` | `0x7BC` | `unk7BC` | `centerBias` | `CentreBias`, `0x19724C` |
| camera, `struct108` | `0x7C0` | `unk_7C0` | `targetCenterBias` | `CentreBiasTarget`, `0x197258` |
| camera, `struct108` | `0x7E6` | `unk7E6` | `alignBehindCounter` | `AlignBehindCounter`, `0x197310` |
| camera, `struct108` | `0x7E8` | `unk7E8` | `cameraRadius` | `CameraRadius`, `0x197324` |
| camera, `struct108` | `0x844` | `unk_844` | `ladderYawVelocity` | `LadderAngleVel`, `0x19739C` |
| camera, `struct108` | `0x860` | `unk_860` | `deltaX` | `DeltaX`, `0x197418` |
| camera, `struct108` | `0x864` | `unk_864` | `deltaY` | `DeltaY`, `0x197420` |
| camera, `struct108` | `0x868` | `unk_868` | `deltaZ` | `DeltaZ`, `0x197428` |
| camera, `struct108` | `0x8B4` | `unk_8B4` | `lastGunRecoil` | `LastGunRecoil`, `0x197440` |
| camera, `struct108` | `0x8D0` | `unk_8D0` | `ropeDirection` | `RopeDirection`, `0x1974D0` |
| camera, `struct108` | `0x8ED` | `unk8ED` | `holdUntilActorMoves` | `DontMoveTilCharacterDoes`, `0x197560` |
| camera, `struct108` | `0x8F0` | `unk_8F0` | `railTargetX` | `RailWantedX`, `0x19757C` |
| camera, `struct108` | `0x8F8` | `unk_8F8` | `railTargetY` | `RailWantedY`, `0x197598` |
| camera, `struct108` | `0x900` | `unk_900` | `railTargetZ` | `RailWantedZ`, `0x1975B4` |
| camera, `struct108` | `0x928` | `unk_928` | `railMagnitudeY` | `RailMagY`, `0x197648` |
| `SequenceRecordState` | `0x20` | `field20` | `jumpSync` | `jumpSync`, `0x1963E4` |
| `SequenceRecordState` | `0x24` | `field24` | `jumpPoint` | `jumpPoint`, `0x1963CC` |
| `SequenceRecordState` | `0x38` | `flags38` | `tuneOffChannels` | `tuneOffChannels`, `0x196378` |
| `SoundArrayRecord` | `0x0` | `field0` | `sample` | `sample`, `0x1964EC` |
| `SoundArrayRecord` | `0x22` | `field22` | `pan` | `pan`, `0x19650C` |

## Parameters and locals of SDK functions

The functions in `game_20A990.c`, `init_2DB0.c`, `init_2E50.c`, `init_30A0.c`,
`init_3220.c`, `init_34E0.c` and `init_37F0.c` that are copies of SDK functions
now use the parameter and local names of the same functions in
`lib/ultralib/src/` (43 names, one file static and one member).

## Constants

| Header | Constants | Evidence |
| --- | --- | --- |
| `level_ids.h` | `LEVEL_*`, 69 levels | the debug ROM's task lister prints one name per level, string table at `0x1600B238`; the level column of the task table `gTaskTable` gives the same numbers |
| `task_ids.h` | `TASK_*` and `TASK_FLAG_*` | the same lister, string table at `0x1600AF0C`; the header explains how debug numbers map to retail ones. Tasks 72 to 74 have no constant, because the debug names and titles disagree there |
| `types.h` | `ZONE_KIND_*`, 26 kinds of `struct178.kindAndShape >> 2` | the zone inspector prints one label per kind |
| `types.h` | `CAMERA_SLOT_*`, 20 save slots of `struct108` | the inspector labels the entries of `savedMovementMode` `MCache[NORMAL]` to `MCache[ON_LADDER]`. The code agrees: slot 1 is saved when aiming starts, 5 by the pause menu and 17 by a task command |
| `activity_ids.h` | `ACTIVITY_*`, top byte of `D_8003C8E0` | the retail crash screen prints one label per number |
| `activity_ids.h` | `LOCKUP_*`, low byte of a main-code lockup | the same list of labels. Three numbers whose code fits the label are named |

These files hold pending functions and still use plain level numbers:

| File | Level numbers left |
| --- | ---: |
| `effects/blood.c` | 1 |
| `game_13BB20.c` | 1 |
| `game_13D350.c` | 23 |
| `game_13F9D0.c` | 3 |
| `game_1483E0.c` | 6 |
| `game_14D110.c` | 3 |
| `game_16EE20.c` | 12 |
| `game_20B0D0.c` | 3, and the arguments `0x21`, `0x1D`, `0x25` of `func_1501C730` and `func_1501D348` |
| `game_33990.c` | 1 |
| `game_58F80.c` | 1 |
| `game_77BE0.c` | 4 |
| `game_79F10.c` | 10 |
| `game_83300.c` | 15 |
| `game_981E0.c` | 3 |
| `game_BC510.c` | 4 |

## Tuning constants

The ECTS ROM passes the source text of each constant, with its value, to a
tuning function. The retail code uses the same values in the same places.

| File | Constants | ECTS function |
| --- | --- | --- |
| `effects_sfx_w1_bee_cavern.c` | `MINIMUM_FRAMES_TIL_SCREENSPLAT`, `FRAMES_TIL_SCREENSPLAT_RANGE`, `POSITION_S_RANGE`, `POSITION_T`, `MINIMUM_WIDTH`, `WIDTH_RANGE`, `MINIMUM_HEIGHT`, `HEIGHT_RANGE`, `MINIMUM_ALPHA`, `ALPHA_RANGE`, `MINIMUM_SPEED`, `SPEED_RANGE`, `BOTTOM_OF_SCREEN` | `0x150B6C1C`, `0x150B7250` |
| `effects_sight.c` | `WIDTH`, `HEIGHT`, `TOP_POSITION`, `BOTTOM_POSITION` | `0x151B82D0` |

`func_150B3188` in `effects/pipeexplode.c` passes a label for each value to the
tuning function, and its locals follow the labels: `gravityBase` (`min grav`),
`scaleBase` (`min scale`), `angleXZ` (`xz angle`) and `angleYZ` (`yz angle`).

## Names from what the code does

The maintainer approved these on 2026-12-26. The commits hold the full lists.

| Group | Applied | Rule |
| --- | ---: | --- |
| Level functions | 118 | the scene header of a level selects the function; see [Level functions](level_functions.md) |
| Other functions and globals | 28 | the body, or a reviewed comment at the function |
| Effect packets | 2,813 | the constructor copies the packet into a named effect at a fixed offset; table below |
| Callback rows of the effects | 21 | which table the number indexes, and when the code calls it |
| Shared members | 443 | same offset and width as a named member of the full record, or copied from or to one |
| Parameters | 1,231 | passed on or stored under one name only |
| Locals | 168 | hold one named member only |

Values were followed through the source by a script, chains of calls included.
Generic names (`value`, `index`, `state`) were left out, and a name was dropped
where a value also goes somewhere that contradicts it.

Two functions take the word order of a string that they pass to
`func_1518D1C0`: `effect_character_body_fire_to_smoke` and
`effect_character_tail_fire_to_smoke`.

### Packets and their effects

A packet member is the effect member at its offset plus the copy offset.

| Effect | Constructor | Copy |
| --- | --- | --- |
| `SpriteEffect` | `func_15130280`, `func_15130374` | 0x70 bytes to `0x10` |
| `ModelEffect` | `func_1513264C`, `func_15132A4C` | 0x7C bytes to `0x10` |
| `BeamEffect` | `func_1513D2F0`, `func_1513D524`, `func_1513D594`, `func_151407D0` (`arg2`) | 0x58 bytes to `0x18` |
| `QuadEffect` | `func_1513C350`, `func_1513C650`, `func_1513C73C` | 0x28 bytes to `0x18` |
| `ScreenEffect` | `func_1515548C` | 0x58 bytes to `0x10` |
| `TrailEffect` | `func_15147A80`, `func_15147DA0`, `func_1515C2F0` | 0x1C bytes to `0x10` |
| `TrailMotion` | `func_15147DA0` (`arg1`) | 0x20 bytes to `0x0` |
| `TrailMotion` render flags | `func_15147DA0` (`arg11`) | 0x20 bytes to `0x28` |
| `Game1944C0MovingEffect` | `func_15167D84` | 0x38 bytes to `0x10` |
| `Game205C90Effect` | `func_151D8868` | 8 bytes to `0xE` |
| `Game152190Config` | `func_15152190` | each member is used as `rand % (range + 1) + base` |
| `Game152B38Config` | `func_15152B38` | each member is used as `rand % (range + 1) + base` |
| `Game153CCCConfig` | `func_15153F18` (`arg1`) | each member is used as `rand % (range + 1) + base` |
| `Game151D6CConfig` | `func_15151D6C` | each member is used as `rand * range + base` |
| `Game15080CConfig` | `func_1515080C` | each member is used as `rand % (range + 1) + base` |

Three members keep their old name because the struct already uses the new one:
`Game1DEF60Billboard.kind`, `Game1FC830ImpactParticle.unk_1C` and
`Game105FC0Spawn.count`. About 190 structs still describe the packets of these
few constructors. One shared type per constructor would replace them.

## Recorded, but not applied

| Address | Placeholder kept | SDK name | Reason |
| --- | --- | --- | --- |
| `0x80000308` | `D_80000308` | `osRomBase` | a unit declares it with another type than the SDK header |
| `0x10012844` | `func_10012844` | `alHeapDBAlloc` | a unit declares it with another type than the SDK header |
| `0x10023790` | `func_10023790` | `osCreateMesgQueue` | a unit declares it with another type than the SDK header |
| `0x10027660` | `func_10027660` | `osPfsInit` | a unit declares it with another type than the SDK header |
| `0x151EF040` | `func_151EF040` | `osPiReadIo` | a unit declares it with another type than the SDK header |
| `0x80017A80` | `func_80017A80` | `alCSPGetState` | a unit declares it with another type than the SDK header |
| `0x80017EC0` | `func_80017EC0` | `alCSPGetTempo` | a unit declares it with another type than the SDK header |
| `0x80022DC0` | `func_80022DC0` | `__osDisableInt` | a unit declares it with another type than the SDK header |
| `0x80022DE0` | `func_80022DE0` | `__osRestoreInt` | a unit declares it with another type than the SDK header |
| `0x800237C0` | `func_800237C0` | `osSetEventMesg` | a unit declares it with another type than the SDK header |
| `0x80024BC0` | `func_80024BC0` | `osContStartReadData` | a unit declares it with another type than the SDK header |
| `0x100237C0` | `func_100237C0` | `osSetEventMesg` | a unit declares it with another type than the SDK header |
| `0x800037F0` | `func_800037F0` | `osCreateThread` | a unit declares it with another type than the SDK header |
| `0x800071D0` | `func_800071D0` | `__osExceptionPreamble` | held as original assembly with a checked digest |
| `0x800079D8` | `func_800079D8` | `__osEnqueueThread` | held as original assembly with a checked digest |
| `0x80007A24` | `func_80007A24` | `__osPopThread` | held as original assembly with a checked digest |
| `0x80007A38` | `func_80007A38` | `__osDispatchThread` | held as original assembly with a checked digest |
| `0x80008120` | `func_80008120` | `osMapTLBRdb` | held as original assembly with a checked digest |
| `0x10022F14` | `func_10022F14` | `strchr` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x10022F60` | `func_10022F60` | `lldiv` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x10023060` | `func_10023060` | `ldiv` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x100233C0` | `func_100233C0` | `osVirtualToPhysical` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x10024770` | `func_10024770` | `osGetCount` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x1002682C` | `func_1002682C` | `__ull_rem` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x10026868` | `func_10026868` | `__ull_div` | debugger only: main links the name at its `0x8000xxxx` address |
| `0x10026530` | `func_10026530` | `sqrtf` | `game_71820.c` also uses the compiler's own `sqrtf` |
| `0x80003C40` | `func_80003C40` | our `memory_alloc` | original assembly in `init_5AB0` calls it |

## Not decided

- `effects_sfx_<level>.c` as the name of the units that hold the functions of one
  level: [Level functions](level_functions.md#lead-names-of-the-source-units).
- `lib/libultrare` names for the audio functions (`sndp_*`, `mp3_*`, `osc_*`,
  `alSurround_*`, `n_al*`, `n_eqpower`) stay out of the game code.

## Unclear, placeholder kept

- `func_80003C6C`: the allocator behind `func_80003C40`; its fourth argument
  selects one of two free lists, with no clue to what the lists are for.
- `func_15169804`: moves an effect to type 1; what type 1 means is not known.
- `D_800BE616`: set for eight level numbers. It behaves like a multiplayer flag.
- `func_1513264C`, `func_15132A4C`, `func_1513C350`, `func_15130280`: effect
  constructors whose arguments are not identified.
- `func_151DCEF0`, `func_151DCFD8`: Rare's own EEPROM writer and its wait; the
  SDK's `osEepromLongWrite` is another function.
