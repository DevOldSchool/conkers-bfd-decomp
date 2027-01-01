// Leave the transfer routine resident at the end of IMEM. A replacement
// task can overwrite everything up to the wait loop as it runs.
    .area 0x1fac - org(), 0
    .endarea
installExit:
    addi    t4, zero, retireTask
    addi    t3, zero, exitTransfer
switchWindow:
    lw      dlLow, 0(t3)
    lhu     dmaCount, 4(t3)
    jal     transfer
     lhu    dmaLocal, 6(t3)
    ori     ra, t4, 0
syncTransfer:
    mfc0    t3, SP_DMA_BUSY
pollBusy:
    bnez    t3, pollBusy
     mfc0   t3, SP_DMA_BUSY
returnSP:
    jr      ra
transfer:
     mfc0   t3, SP_DMA_FULL
pollQueue:
    bnez    t3, pollQueue
     mfc0   t3, SP_DMA_FULL
    mtc0    dmaLocal, SP_MEM_ADDR
    bltz    dmaLocal, copyOut
     mtc0   dlLow, SP_DRAM_ADDR
    jr      ra
     mtc0   dmaCount, SP_RD_LEN
copyOut:
    jr      ra
     mtc0   dmaCount, SP_WR_LEN

// The two windows below replace the startup code at the same PC.
.headersize 0x1000 - orga()
retireTask:
    sub     t3, packet, flushAt
    addiu   t4, t3, softLimit - 1
    bgezal  t4, drainBank
     nop
    jal     syncTransfer
     lw     dlLow, (ringTail)(zero)
    bltz    at, markComplete
     mtc0   dlLow, DPC_END
    bnez    at, suspendTask
     add    dlLimit, dlLimit, dlOffset

    // A zero reason chains into another microcode image. Retain the
    // lower part of DMEM, including the display list return stack.
    lw      dlLow, (batchLimit - 4)(dlOffset)
    sw      dlLimit, (jobList)(zero)
    sw      dlLow, (jobText)(zero)
    addiu   dmaLocal, zero, beginTask
    jal     transfer
     addi   dmaCount, zero, syncTransfer - beginTask - 1
    lw      dlLow, (firstHalf)(zero)
    addiu   dmaLocal, zero, planes
    andi    dmaCount, dlHigh, 0xfff
    add     dlLow, dlLow, dmaLocal
    jal     transfer
     sub    dmaCount, dmaCount, dmaLocal
    j       syncTransfer
     addi   ra, zero, markComplete

suspendTask:
    lw      t3, (jobText)(zero)
    sw      dlLimit, (resumeWords)(zero)
    sw      t3, (resumeWords + 4)(zero)
    addi    t4, zero, 0x5000
    lw      dlLow, (jobSave)(zero)
    addi    dmaLocal, zero, -0x8000
    addi    dmaCount, zero, resumeWords + 8 - 1
    j       transfer
     addi   ra, zero, signalHost
markComplete:
    addi    t4, zero, 0x4000
signalHost:
    mtc0    t4, SP_STATUS
    break
    nop
    nop
retireEnd:

.headersize 0x1000 - orga()
listCall:
    lbu     at, (returnDepth)(zero)
    sll     v0, dlHigh, 15
jumpList:
    jal     resolveAddress
     add    v1, dlLimit, dlOffset
    bltz    v0, fetchCommands
     ori    dlLimit, dlLow, 0
    sw      v1, (returnPCs)(at)
    addi    at, at, 4
updateDepth:
    j       fetchCommands
     sb     at, (returnDepth)(zero)

// t3 still holds the dispatch PC. Entering one instruction later
// selects the next DMEM word through the same displacement.
setTexture:
    addi    t3, zero, textureCommand - rectangle + saveRectangle
saveRectangle:
    sw      dlHigh, (rectangle - saveRectangle)(t3)
saveHalf:
    j       dispatchNext
     sw     dlLow, (rectangle + 4 - saveRectangle)(t3)
putWord:
    srl     v0, dlHigh, 16
    lhu     at, (writeTargets + 0x10000 - 0xdb00)(v0)
storeWord:
    add     at, at, dlHigh
    j       dispatchNext
     sw     dlLow, 0(at)

popMatrix:
    lw      t3, (savedMatrixTop)(zero)
    lw      v0, (jobMatrices)(zero)
    sub     dlLow, t3, dlLow
    sub     at, dlLow, v0
    bgez    at, restoreTop
     nop
    ori     dlLow, v0, 0
restoreTop:
    beq     dlLow, t3, dispatchNext
     sw     dlLow, (savedMatrixTop)(zero)
    j       startRead
     sw     zero, (productReady)(zero)

combineMatrices:
    lhu     dmaCount, (readTargets + 2)(at)
    jal     syncTransfer
     lhu    s5, (readTargets + 2)(at)
    addi    ra, zero, dispatchNext

// Two rows at once. Halfwords 32 bytes apart form a 16.16 value.
// Keep the first pair in registers until both input matrices are consumed.
matDst equ $19
matLeft equ $20
matRight equ $21
mulMatrices:
    addi    t4, matLeft, 24
nextRowPair:
    vmadn   $v9, vz, vz[0] :: addi t3, matLeft, 8
    vmadh   $v8, vz, vz[0] :: addi matRight, matRight, -32
    vmudh   workAcc, vz, vz[0]
sumColumn:
    ldv     $v5[0], 64(matRight)
    ldv     $v5[8], 64(matRight)
    lqv     $v3[0], 32(matLeft)
    ldv     $v4[0], 32(matRight)
    ldv     $v4[8], 32(matRight)
    lqv     $v2[0], 0(matLeft)
    vmadl   workAcc, $v5, $v3[0h] :: addi matLeft, matLeft, 2
    vmadm   workAcc, $v4, $v3[0h] :: addi matRight, matRight, 8
    vmadn   $v7, $v5, $v2[0h]
    bne     matLeft, t3, sumColumn
     vmadh  $v6, $v4, $v2[0h]
    bne     matLeft, t4, nextRowPair
     addi   matLeft, matLeft, 8
    sqv     $v9[0], 32(matDst)
    sqv     $v8[0], 0(matDst)
    sqv     $v7[0], 48(matDst)
    jr      ra
     sqv    $v6[0], 16(matDst)

setMatrix:
    andi    t3, dlHigh, 5
    bnez    t3, selectMatrix
     andi   v0, dlHigh, 2
    lw      dlLow, (savedMatrixTop)(zero)
    addi    dmaLocal, zero, -0x2000
    jal     transfer
     addi   dmaCount, zero, 64 - 1
    addi    dlLow, dlLow, 64
    sw      dlLow, (savedMatrixTop)(zero)
    lw      dlLow, (batchLimit - 4)(dlOffset)
selectMatrix:
    add     t4, t4, v0
    sw      zero, (productReady)(zero)
copyState:
    jal     resolveAddress
startRead:
     andi   at, dlHigh, 0xfe
    lbu     dmaCount, (batchLimit - 7)(dlOffset)
    lhu     dmaLocal, (readTargets)(at)
    srl     v0, dlHigh, 5
    lhu     ra, (afterRead + 0x100 - 0xd8)(t4)
    j       transfer
modeHigh:
     add    dmaLocal, dmaLocal, v0
modeLow:
    lw      v1, (modeCommand + 4 - modeLow)(t3)
    lui     v0, 0x8000
    srav    v0, v0, dlHigh
    srl     at, dlHigh, 8
    srlv    v0, v0, at
    nor     v0, v0, zero
    and     v1, v1, v0
    or      v1, v1, dlLow
    sw      v1, (modeCommand + 4 - modeLow)(t3)
    lw      dlHigh, (modeCommand)(zero)
    j       emitPair
     lw     dlLow, (modeCommand + 4)(zero)
stateEnd:
