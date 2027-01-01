// Conker US graphics processor. See README.md for evidence and provenance.
// BG and BS select shading paths. NON selects the near-plane convention.
.rsp

// Live across display-list calls. The second word also carries DMA addresses.
dlHigh     equ $25
dlLow      equ $24
dlLimit    equ $26
dlOffset   equ $27
packet     equ $23
flushAt    equ $22
dmaCount   equ $19
dmaLocal   equ $20
effectBase equ $13

// Constant lanes survive every overlay.
vz equ $v0
vu equ $v1
vk equ $v30
vc equ $v31

// Three views of the same memory: packed inputs, expanded vertices and
// intersections built while clipping. Only the last eight bytes before
// the 0xc00 yield boundary are reserved for the resume address pair.
packedBytes equ 16
pointBytes equ 40
cacheSlots equ 32
batchBytes equ 21 * 8
batchStart equ points + cacheSlots * pointBytes
batchLimit equ batchStart + batchBytes
intersections equ batchLimit
softLimit equ 16
packetMax equ 176
bankA equ intersections + 12 * pointBytes
bankB equ bankA + softLimit + packetMax
resumeWords equ 0xbf8
job equ 0xfc0
jobFlags equ job + 4
jobText equ job + 0x10
jobMatrices equ job + 0x20
ringLo equ job + 0x28
ringHi equ job + 0x2c
jobList equ job + 0x30
jobSave equ job + 0x38

// Record layout also used by light_write_point_light in game_18A8F0.c.
lampBytes equ 48
lampRadius equ 12
lampAxis equ 24
lampPos equ 32
dotFlag equ 0x40
lampBias equ sceneLamps - planes

.if NON
    depthBit equ 0x80
    rejectBits equ 0x70b0
.else
    depthBit equ 0x40
    rejectBits equ 0x7070
.endif

// Each DMA source is initially relative to the start of the task image.
// orga gives the file offset even when the IMEM window is reused.
.macro transferRecord, firstPC, pastPC
    .word orga(firstPC)
    .dh pastPC - firstPC - 1, firstPC
.endmacro

.create DATA_FILE, 0
worldToEye:
    .fill 64
eyeToClip:
    .fill 64
worldToClip:
    .fill 64
cropCommand:
    .word 0xed000000, (320 * 4 << 12) | (240 * 4)
modeCommand:
    .word 0xef080cff, 0
rectangle:
    .fill 8
firstHalf:
    .word 0
perspectiveScale:
    .dh 0xffff
returnDepth:
    .db 0, 18 * 4
screenTransform:
    .fill 16
ringTail:
    .word 0
savedMatrixTop:
    .word 0
segmentBases:
    .fill 16 * 4

// The 18 return addresses overwrite this fixed-width identification field.
returnPCs:
    .ascii "RSP Gfx ucode F3DEX"
.if BG && BS
    .ascii "BGBS"
    .if NON
        .ascii ".No"
    .else
        .ascii "   "
    .endif
.else
    .if BG
        .ascii "BG"
    .elseif BS
        .ascii "BS"
    .endif
    .if NON
        .ascii ".NoN"
    .else
        .ascii "    "
    .endif
    .if !BG && !BS
        .ascii "  "
    .endif
    .ascii " "
.endif
    .ascii "fifo 2.08  Yoshitaka Yasumoto 1999 Nintendo."
    .db 10, 0

// Plane dot products in homogeneous coordinates. The final plane tests
// positive W alone when near clipping is disabled.
planes:
    .dh 1,0,0,2,  0,1,0,2
    .dh 1,0,0,-2, 0,1,0,-2
    .dh 0,0,1,-1, 0,0,1-NON,1
matrixSpill:
    .fill 32

// MoveWord 0x10 updates two copies of each adjustment, one per vertex.
.macro duplicateXYZ, xval, yval, zval
    .dh xval, yval, zval, 0, xval, yval, zval, 0
.endmacro
scaleWhole:
    duplicateXYZ 0, 0, -1
scaleFraction:
    duplicateXYZ 0x9598, 0x7760, 0x28d
eyeOffset:
    duplicateXYZ 0, 0, 201
swapHalves:
    .fill 16
laneConstants:
    .dh -1, 4, 8, 0x7f00, -4, 0x4000, points, 0x7fff
fixedScales:
    .dh 0x7ffc, pointBytes << 7, 0x1000, 256, -16, -8, 16, 32
reflectionCurve:
    .dh 0xc000, 0x44d3, 0x6cb3, 2
    .db 0
productReady:
    .db 1
    .dh 0
axesReady:
    .dh 0x100
lampSpan:
    .dh 0
    .fill 6
    .dh bankA
fogParams:
    .word 0
textureCommand:
    .fill 8
drawFlags:
    .word 0x00800000
originalRGBA:
    .fill 8
lookAxes:
    .fill 2 * lampBytes
sceneLamps:
    .fill 12 * lampBytes

exitTransfer:
    transferRecord retireTask, retireEnd
matrixTransfer:
    transferRecord listCall, stateEnd
normalXY:
    .fill cacheSlots * 2

// Byte index 0x0e selects the normal stream. Word writes to axesReady
// invalidate the transformed lights and set lampSpan in one operation.
readTargets:
    .dh intersections, worldToEye, intersections, eyeToClip
    .dh screenTransform, lookAxes, points, normalXY
writeTargets:
    .dh worldToClip, axesReady, planes, segmentBases
    .dh fogParams, sceneLamps, productReady - 1, perspectiveScale - 2
    .dh scaleWhole, 0, 0

// The opcode is sign extended. Entries for 0xd0..0xff precede opcode zero.
// The first three slots double as DMA continuations for 0xd8, 0xda, 0xdc.
afterRead:
    .dh awaitBatch, combineMatrices, awaitBatch, dispatchNext
    .dh dispatchNext, dispatchNext, copyBlock, setTexture
    .dh popMatrix, setGeometry, setMatrix, putWord
    .dh copyState, installExit, listCall, listReturn
    .dh dispatchNext, saveHalf, modeLow, modeHigh
    .dh saveRectangle, saveRectangle, emitSingle, emitSingle
    .dh emitSingle, emitSingle, emitPair, emitPair
    .dh emitPair, setCrop, emitPair, setModes
    .dh emitPair, finishRectangle, emitPair, emitPair
    .dh emitPair, emitPair, emitPair, emitPair
    .dh emitPair, emitPair, emitPair, emitPair
    .dh emitPair, setImage, setImage, setImage
opcodeZero:
    .dh emitSingle, readPoints, changePoint, cullList
    .dh testDepth, drawOne, drawTwo, drawTwo
    .dh dispatchNext, emitSingle, emitSingle, emitSingle
    .dh emitSingle, emitSingle, emitSingle, emitSingle
    // Four bits of the TRI4 opcode are vertex data.
    .dh drawFour, drawFour, drawFour, drawFour
    .dh drawFour, drawFour, drawFour, drawFour
    .dh drawFour, drawFour, drawFour, drawFour
    .dh drawFour, drawFour, drawFour, drawFour
    .dh emitSingle

.macro pointGroup, n
    .dh points + n * pointBytes, points + (n+1) * pointBytes
    .dh points + (n+2) * pointBytes, points + (n+3) * pointBytes
.endmacro
pointPointers:
    pointGroup 0
    pointGroup 4
    pointGroup 8
    pointGroup 12
    pointGroup 16
    pointGroup 20
    pointGroup 24
    pointGroup 28
    .dh batchStart // End pointer for the last possible vertex DMA.
windingTests:
    .dh -1, 0x8000, 0, 0, 0x8000
enabledPlanes:
    .dh 0x3030, 0x4000 | depthBit
polygonLists:
    .fill 2 * 10 * 2
planeBits:
    .word 1 << 20, 1 << 21, 1 << 28, 1 << 29, 0x4000, depthBit
shadeTransfer:
    transferRecord shadeWindow, shadeEnd
clipTransfer:
    transferRecord clipWindow, clipLimit
points:
    .fill 8 // The initialised image ends at the next 16-byte boundary.
.close

.create CODE_FILE, 0x1080
beginTask:
    vxor    vz, vz, vz
    lqv     vc[0], (laneConstants)(zero)
    lqv     vk[0], (fixedScales)(zero)
    addi    packet, zero, bankA
    vadd    vu, vz, vz
    addi    flushAt, zero, bankA + softLimit
    vsub    vu, vz, vc[0]

    lw      t3, (ringTail)(zero)
    lw      t4, (jobFlags)(zero)
    addi    at, zero, 0x2800
    beqz    t3, openRing
     mtc0   at, SP_STATUS
    andi    t4, t4, 1
    beqz    t4, bindTransfers
     sw     zero, (jobFlags)(zero)
    j       installState
     lw     dlLimit, (resumeWords)(zero)

// Keep an active DP ring only if its cursors are usable by this task.
openRing:
    mfc0    t3, DPC_STATUS
    andi    t3, t3, 1
    bnez    t3, resetRing
     mfc0   v0, DPC_END
    lw      v1, (ringLo)(zero)
    sub     t3, v1, v0
    bgtz    t3, resetRing
     mfc0   at, DPC_CURRENT
    lw      a0, (ringHi)(zero)
    beqz    at, resetRing
     sub    t3, at, a0
    bgez    t3, resetRing
     nop
    bne     at, v0, rememberTail
resetRing:
     mfc0   t3, DPC_STATUS
    andi    t3, t3, 0x400
    bnez    t3, resetRing
     addi   t3, zero, 1
    mtc0    t3, DPC_STATUS
    lw      v0, (ringHi)(zero)
    mtc0    v0, DPC_START
    mtc0    v0, DPC_END
rememberTail:
    sw      v0, (ringTail)(zero)
    lw      t3, (savedMatrixTop)(zero)
    bnez    t3, bindTransfers
     lw     t3, (jobMatrices)(zero)
    sw      t3, (savedMatrixTop)(zero)

// Rebase once. Resuming a yielded task skips this step.
bindTransfers:
    lw      at, (jobText)(zero)
    lw      v0, (exitTransfer)(zero)
    lw      v1, (matrixTransfer)(zero)
    lw      a0, (shadeTransfer)(zero)
    lw      a1, (clipTransfer)(zero)
    add     v0, v0, at
    add     v1, v1, at
    sw      v0, (exitTransfer)(zero)
    sw      v1, (matrixTransfer)(zero)
    add     a0, a0, at
    add     a1, a1, at
    sw      a0, (shadeTransfer)(zero)
    sw      a1, (clipTransfer)(zero)
    lw      dlLimit, (jobList)(zero)
installState:
    addi    t3, zero, matrixTransfer
    nop
    jal     switchWindow
     ori    t4, ra, 0

// dlOffset is negative until the last command in the batch has issued.
fetchCommands:
    addi    dmaCount, zero, batchBytes - 1
    ori     dlLow, dlLimit, 0
    jal     transfer
     addiu  dmaLocal, zero, batchStart
    addiu   dlLimit, dlLimit, batchBytes
    addi    dlOffset, zero, -batchBytes
awaitBatch:
    jal     syncTransfer
dispatchNext:
     mfc0   at, SP_STATUS
    lw      dlHigh, (batchLimit)(dlOffset)
    beqz    dlOffset, fetchCommands
     andi   at, at, 0x80
    sra     t4, dlHigh, 24
    sll     t3, t4, 1
    lhu     t3, (opcodeZero)(t3)
    bnez    at, installExit
     lw     dlLow, (batchLimit + 4)(dlOffset)
    jr      t3
     addiu  dlOffset, dlOffset, 8

copyBlock:
    jal     resolveAddress
     lh     dmaLocal, (batchLimit - 7)(dlOffset)
    andi    dmaCount, dlHigh, 0xff8
    sra     dmaLocal, dmaLocal, 2
    j       transfer
     addi   ra, zero, awaitBatch
setGeometry:
    lw      t3, (drawFlags)(zero)
    and     t3, t3, dlHigh
    or      t3, t3, dlLow
    j       dispatchNext
     sw     t3, (drawFlags)(zero)
listReturn:
    lbu     at, (returnDepth)(zero)
    beqz    at, installExit
     addi   at, at, -4
    j       updateDepth
     lw     dlLimit, (returnPCs)(at)

// The rectangle header and its first parameter arrived in earlier commands.
finishRectangle:
    ldv     $v29[0], (rectangle)(zero)
    lw      dlHigh, (firstHalf)(zero)
    addi    packet, packet, 8
    sdv     $v29[0], -8(packet)
emitPair:
    sw      dlLow, 4(packet)
emitSingle:
    sw      dlHigh, 0(packet)
    j       submitPacket
     addi   packet, packet, 8
setImage:
    addi    ra, zero, emitPair
resolveAddress:
    srl     t3, dlLow, 22
    andi    t3, t3, 0x3c
    lw      t3, (segmentBases)(t3)
    sll     dlLow, dlLow, 8
    srl     dlLow, dlLow, 8
    jr      ra
     add    dlLow, dlLow, t3
setModes:
    sw      dlHigh, (modeCommand)(zero)
    j       emitPair
     sw     dlLow, (modeCommand + 4)(zero)
setCrop:
    sw      dlHigh, (cropCommand)(zero)
    j       emitPair
     sw     dlLow, (cropCommand + 4)(zero)

// A triangle returns to its caller. Direct commands resume dispatch.
submitPacket:
    addi    ra, zero, dispatchNext
checkSpace:
    sub     t3, packet, flushAt
    blez    t3, returnSP
drainBank:
     mfc0   t4, SP_DMA_BUSY
    lw      dlLow, (ringTail)(zero)
    addiu   dmaCount, t3, softLimit
    bnez    t4, drainBank
     lw     t4, (ringHi)(zero)
    mtc0    dlLow, DPC_END
    add     t3, dlLow, dmaCount
    sub     t4, t4, t3
    bgez    t4, avoidReader
waitWrapSlot:
     mfc0   t3, DPC_STATUS
    andi    t3, t3, 0x400
    bnez    t3, waitWrapSlot
     lw     dlLow, (ringLo)(zero)
waitReader:
    mfc0    t3, DPC_CURRENT
    beq     t3, dlLow, waitReader
     nop
    mtc0    dlLow, DPC_START
avoidReader:
    mfc0    t3, DPC_CURRENT
    sub     t3, t3, dlLow
    blez    t3, sendBank
     sub    t3, t3, dmaCount
    blez    t3, avoidReader
sendBank:
     add    t3, dlLow, dmaCount
    sw      t3, (ringTail)(zero)
    addi    dmaCount, dmaCount, -1
    addi    dmaLocal, flushAt, -(0x2000 + softLimit)
    xori    flushAt, flushAt, (bankA + softLimit) ^ (bankB + softLimit)
    j       transfer
     addi   packet, flushAt, -softLimit

.include "src/rsp/gfx/clip.inc"
.include "src/rsp/gfx/vertices.inc"
.include "src/rsp/gfx/tri4.inc"
.include "src/rsp/gfx/triangle.inc"
.include "src/rsp/gfx/task.inc"
.include "src/rsp/gfx/lighting.inc"
.close
