// Load packed vertices against the high end of their cache allocation.
// The destination grows by 40 bytes per point while the input grows by 16.
packedPtr equ $14
pairEnd   equ $15
lastEnd   equ $8
bytesLeft equ $1 // Count in two-byte table indices, not source bytes.
geomHi    equ $5
topLamp   equ $6
fogShift  equ $7
cursorLamp equ $9
inputXYZ  equ $v20
clipFrac  equ $v23
clipWhole equ $v24
pairST    equ $v22
winScale  equ $v16
winOrigin equ $v17
stAndW    equ $v18
fogMask   equ $v19
winWhole  equ $v25
winFrac   equ $v26
pairRGBA  equ $v27

readPoints:
    lhu     dmaLocal, (pointPointers)(dlHigh)
    jal     resolveAddress
     lhu    bytesLeft, (batchLimit - 7)(dlOffset)
    sub     dmaLocal, dmaLocal, bytesLeft
    jal     transfer
     addi   dmaCount, bytesLeft, -1
    lhu     geomHi, (drawFlags)(zero)
    srl     bytesLeft, bytesLeft, 3
    sub     pairEnd, dlHigh, bytesLeft
    lhu     pairEnd, (pointPointers)(pairEnd)
    ori     packedPtr, dmaLocal, 0
    lbu     t0, (productReady)(zero)
    andi    topLamp, geomHi, 2
    bnez    topLamp, shadeWindow
     andi   fogShift, geomHi, 1

ensureProduct:
    bnez    t0, broadcastProduct
     sll    fogShift, fogShift, 3
    sb      dlHigh, (productReady)(zero)
    addi    s5, zero, eyeToClip
    addi    s4, zero, worldToEye
    jal     mulMatrices
     addi   s3, zero, worldToClip

// Each 16-byte load brings in two rows. Duplicate the four-element
// rows across both halves, keeping integer and fractional rows separate.
xRow equ $v8
yRow equ $v9
zRow equ $v10
wRow equ $v11
xLow equ $v12
yLow equ $v13
zLow equ $v14
wLow equ $v15
broadcastProduct:
    lqv     xRow[0], (worldToClip)(zero)
    lqv     zRow[0], (worldToClip + 16)(zero)
    lqv     xLow[0], (worldToClip + 32)(zero)
    lqv     zLow[0], (worldToClip + 48)(zero)
    vadd    yRow, xRow, vz[0]
    ldv     yRow[0], (worldToClip + 8)(zero)
    vadd    wRow, zRow, vz[0]
    ldv     wRow[0], (worldToClip + 24)(zero)
    vadd    yLow, xLow, vz[0]
    ldv     yLow[0], (worldToClip + 40)(zero)
    vadd    wLow, zLow, vz[0]
    ldv     wLow[0], (worldToClip + 56)(zero)
    ldv     xRow[8], (worldToClip)(zero)
    ldv     zRow[8], (worldToClip + 16)(zero)
    jal     prepareScreen
     ldv    xLow[8], (worldToClip + 32)(zero)
    jal     syncTransfer
     ldv    zLow[8], (worldToClip + 48)(zero)
    ldv     inputXYZ[0], 0(packedPtr)
    vmov    winScale[5], $v21[1]
    ldv     inputXYZ[8], (packedBytes)(packedPtr)

// Save S/T before using that word to put the two colours side by side.
// The unsigned load preserves RGBA for the lighting overlay.
transformPair:
    vmudn   $v29, wLow, vu[0]      :: lw   t3, 28(packedPtr)
    vmadh   $v29, wRow, vu[0]      :: llv  pairST[12], 8(packedPtr)
    vmadn   $v29, xLow, inputXYZ[0h] :: ori cursorLamp, topLamp, 0
    vmadh   $v29, xRow, inputXYZ[0h] :: sw  t3, 8(packedPtr)
    vmadn   $v29, yLow, inputXYZ[1h] :: luv pairRGBA[0], 8(packedPtr)
    vmadh   $v29, yRow, inputXYZ[1h] :: lpv $v7[0], 8(packedPtr)
    vmadn   clipFrac, zLow, inputXYZ[2h]
    bnez    topLamp, shadePair
     vmadh  clipWhole, zRow, inputXYZ[2h]
    vge     pairRGBA, winWhole, vc[3]
    llv     pairST[4], 24(packedPtr)

// Projection is pipelined. Finish the previous pair while launching both
// reciprocals for the current one. The first stores go to packet scratch.
wScaleHi equ $v2
wScaleLo equ $v21
recipHi  equ $v4
recipLo  equ $v5
wideHi   equ $v6
wideLo   equ $v7
clipCode equ $10
dividePair:
    vge     $v3, winWhole, vz[0]            :: addi bytesLeft, bytesLeft, -4
    vmudl   $v29, clipFrac, stAndW[4]       :: sub  t3, lastEnd, fogShift
    vmadm   wScaleHi, clipWhole, stAndW[4]  :: sbv  pairRGBA[15], -13(t3)
    vmadn   wScaleLo, vz, vz[0]             :: sbv  pairRGBA[7], -53(t3)
    vmov    winFrac[1], $v3[2]              :: ssv  $v3[12], -12(lastEnd)
    vmudn   wideLo, clipFrac, stAndW[5]     :: slv  winWhole[8], -16(lastEnd)
    vmadh   wideHi, clipWhole, stAndW[5]    :: sdv  winWhole[0], -56(lastEnd)
    vrcph   $v29[0], wScaleHi[3]            :: ssv  winFrac[12], -10(lastEnd)
    vrcpl   recipLo[3], wScaleLo[3]         :: slv  winFrac[2], -52(lastEnd)
    vrcph   recipHi[3], wScaleHi[7]         :: ldv  $v3[0], 8(packedPtr)
    vrcpl   recipLo[7], wScaleLo[7]         :: sra  t3, bytesLeft, 31
    vrcph   recipHi[7], vz[0]               :: andi t3, t3, pointBytes

    // For an odd count the second store aliases the first destination.
    vch     $v29, clipWhole, clipWhole[3h]  :: addi pairEnd, pairEnd, 2 * pointBytes
    vcl     $v29, clipFrac, clipFrac[3h]    :: sub  lastEnd, pairEnd, t3
    vmudl   $v29, wScaleLo, recipLo         :: cfc2 clipCode, VCC
    vmadm   $v29, wScaleHi, recipLo         :: sdv  clipFrac[8], -32(lastEnd)
    vmadn   wScaleLo, wScaleLo, recipHi     :: ldv  inputXYZ[0], 32(packedPtr)
    vmadh   wScaleHi, wScaleHi, recipHi     :: sdv  clipFrac[0], -72(pairEnd)
    vge     $v29, clipWhole, vz[0]          :: lsv  clipFrac[14], -28(lastEnd)
    vmudh   $v29, vu, vc[1]                 :: sdv  clipWhole[8], -40(lastEnd)
    vmadn   winFrac, wScaleLo, vc[4]        :: lsv  clipFrac[6], -68(pairEnd)
    vmadh   winWhole, wScaleHi, vc[4]       :: sdv  clipWhole[0], -80(pairEnd)
    vmrg    wScaleHi, vz, vc[7]             :: ldv  inputXYZ[8], 48(packedPtr)

    // Store the two clip masks separately. The second uses the wider
    // guard band supplied by the clip plane scale.
    vch     $v29, clipWhole, wideHi[3h]     :: slv  $v3[0], -24(lastEnd)
    vmudl   $v29, winFrac, recipLo           :: lsv  clipWhole[14], -36(lastEnd)
    vmadm   $v29, winWhole, recipLo          :: slv  $v3[4], -64(pairEnd)
    vmadn   recipLo, winFrac, recipHi        :: lsv  clipWhole[6], -76(pairEnd)
    vmadh   recipHi, winWhole, recipHi       :: sh   clipCode, -2(lastEnd)
    vmadh   wScaleHi, wScaleHi, vc[7]        :: sll  t3, clipCode, 4
    vcl     $v29, clipFrac, wideLo[3h]       :: cfc2 clipCode, VCC

    vmudl   $v29, clipFrac, recipLo[3h]      :: ssv  recipLo[14], -6(lastEnd)
    vmadm   $v29, clipWhole, recipLo[3h]     :: addi packedPtr, packedPtr, 2 * packedBytes
    vmadn   winFrac, clipFrac, wScaleHi[3h]  :: sh   clipCode, -4(lastEnd)
    vmadh   winWhole, clipWhole, wScaleHi[3h] :: sll clipCode, clipCode, 4
    vmudm   $v3, pairST, stAndW              :: sh   t3, -42(pairEnd)
    sh      clipCode, -44(pairEnd)
    vmudl   $v29, winFrac, stAndW[4]         :: ssv  recipLo[6], -46(pairEnd)
    vmadm   winWhole, winWhole, stAndW[4]    :: ssv  recipHi[14], -8(lastEnd)
    vmadn   winFrac, vz, vz[0]               :: ssv  recipHi[6], -48(pairEnd)
    slv     $v3[4], -20(lastEnd)
    vmudh   $v29, winOrigin, vu[0]           :: slv  $v3[12], -60(pairEnd)
    vmadh   $v29, fogMask, vc[3]
    vmadn   winFrac, winFrac, winScale
    bgtz    bytesLeft, transformPair
     vmadh  winWhole, winWhole, winScale

    // Flush the last pair, or return the single clipped intersection.
    bltz    ra, saveIntersection
     vge    $v3, winWhole, vz[0]
    slv     winWhole[8], -16(lastEnd)
    vge     pairRGBA, winWhole, vc[3]
    slv     winWhole[0], -56(pairEnd)
    ssv     winFrac[12], -10(lastEnd)
    ssv     winFrac[4], -50(pairEnd)
    ssv     $v3[12], -12(lastEnd)
    beqz    fogShift, dispatchNext
     ssv    $v3[4], -52(pairEnd)
    sbv     pairRGBA[15], -21(lastEnd)
    j       dispatchNext
     sbv    pairRGBA[7], -61(pairEnd)

prepareScreen:
    addi    effectBase, zero, planes
    ldv     winScale[0], (screenTransform)(zero)
    ldv     winScale[8], (screenTransform)(zero)
    llv     $v29[0], (fogParams - planes)(effectBase)
    ldv     winOrigin[0], (screenTransform + 8)(zero)
    ldv     winOrigin[8], (screenTransform + 8)(zero)
    vlt     fogMask, vc, vc[3]
    vsub    $v21, vz, winScale
    llv     stAndW[4], (textureCommand + 4 - planes)(effectBase)
    vmrg    winScale, winScale, $v29[0]
    llv     stAndW[12], (textureCommand + 4 - planes)(effectBase)
    vmrg    fogMask, vz, vu[0]
    llv     stAndW[8], (perspectiveScale)(zero)
    vmrg    winOrigin, winOrigin, $v29[1]
    lsv     stAndW[10], 6(effectBase)
    vmov    winScale[1], $v21[1]
    jr      ra
     addi   lastEnd, packet, 2 * pointBytes
