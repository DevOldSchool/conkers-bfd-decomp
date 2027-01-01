// Both windows have a three-instruction entry followed by a second
// entry for clipping. A miss installs the other window before continuing.
.headersize clipWindow - orga()
shadeWindow:
    lbu     t3, (axesReady)(zero)
    j       checkAxes
     lhu    topLamp, (lampSpan)(zero)
needClip:
    ori     fp, ra, 0
    addi    t3, zero, clipTransfer
    j       switchWindow
     addi   t4, zero, clipAfterReload

// Transpose the 3x3 part of the model-view transform. Addresses carried
// by the two cursors are biased so that planes marks the first lamp.
axisPtr equ $20
axisIn equ $v7
axisLo equ $v11
axisHi equ $v15
lengthLo equ $v16
lengthHi equ $v17
axisAt equ lampBias + lampAxis
positionAt equ lampBias + lampPos
radiusAt equ lampBias + lampRadius
checkAxes:
    bnez    t3, ensureProduct
     addi   topLamp, topLamp, planes - lampBytes
    sb      dlHigh, (axesReady)(zero)
    lqv     xLow[0], (worldToEye + 32)(zero)
    lqv     xRow[0], (worldToEye)(zero)
    lsv     yLow[2], (worldToEye + 42)(zero)
    lsv     yRow[2], (worldToEye + 10)(zero)
    vmov    yLow[0], xLow[1] :: lsv zLow[4], (worldToEye + 52)(zero)
    vmov    yRow[0], xRow[1] :: lsv zRow[4], (worldToEye + 20)(zero)
    vmov    zLow[0], xLow[2] :: addi axisPtr, zero, planes - 2 * lampBytes
    vmov    zRow[0], xRow[2] :: lpv axisIn[0], (lampBias + 8)(axisPtr)
    vmov    zLow[1], xLow[6] :: lsv yLow[4], (worldToEye + 50)(zero)
    vmov    zRow[1], xRow[6] :: lsv yRow[4], (worldToEye + 18)(zero)
    vmov    xLow[1], xLow[4] :: lsv xLow[4], (worldToEye + 48)(zero)
    vmov    xRow[1], xRow[4] :: lsv xRow[4], (worldToEye + 16)(zero)

// Store the previous result twice for two simultaneous dot products.
// The first iteration holds the cursor still to prime this pipeline.
rotateAxis:
    vmudn   workAcc, yLow, axisIn[1]
    vmadh   workAcc, yRow, axisIn[1]
    vmadn   workAcc, xLow, axisIn[0] :: spv axisHi[0], (axisAt)(axisPtr)
    vmadh   workAcc, xRow, axisIn[0] :: lw t4, (axisAt)(axisPtr)
    vmadn   workAcc, zLow, axisIn[2]
    vmadh   workAcc, zRow, axisIn[2]
    vsar    axisLo, axisLo, axisLo[1] :: sw t4, (axisAt + 4)(axisPtr)
    vsar    axisHi, axisHi, axisHi[0]
    beq     axisPtr, topLamp, ensureProduct
     vmudl  workAcc, axisLo, axisLo
    vmadm   workAcc, axisHi, axisLo
    vmadn   lengthLo, axisLo, axisHi
    beqz    t3, normalizeAxis
     vmadh  lengthHi, axisHi, axisHi
    addi    axisPtr, axisPtr, lampBytes
normalizeAxis:
    vaddc   $v18, lengthLo, lengthLo[1] :: addi t3, zero, 1
    vadd    workAcc, lengthHi, lengthHi[1]
    vaddc   lengthLo, $v18, lengthLo[2]
    vadd    lengthHi, workAcc, lengthHi[2]
    vrsqh   workAcc[0], lengthHi[0] :: lpv axisIn[0], (lampBias + lampBytes + 8)(axisPtr)
    vrsql   lengthLo[0], lengthLo[0]
    vrsqh   lengthHi[0], vz[0]
    vmudl   workAcc, axisLo, lengthLo[0]
    vmadm   workAcc, axisHi, lengthLo[0]
    vmadn   axisLo, axisLo, lengthHi[0]
    vmadh   axisHi, axisHi, lengthHi[0]
    vmudn   axisLo, axisLo, vk[3]
    j       rotateAxis
     vmadh  axisHi, axisHi, vk[3]

// The two halves of the vectors are in opposite order to the packed
// colours. Swap the coordinates once before visiting the lamp array.
normalPair equ $v7
normalY equ $v6
normalZ equ $v5
litRGB equ $v29
scaledXYZ equ $v21
scratchAt equ swapHalves - planes
rgbaAt equ originalRGBA - planes
shadePair:
    sqv     xRow[0], (matrixSpill)(zero)
    sqv     yRow[0], (matrixSpill + 16)(zero)
    suv     pairRGBA[0], (rgbaAt)(effectBase)
.if BG
    luv     litRGB[0], (lampBias + lampBytes)(cursorLamp)
    .if BS
        vmulu litRGB, litRGB, pairRGBA
    .endif
.else
    // Two XY halfwords from MoveMem 0x0e, Z from each packed point.
    lb      v0, 7(packedPtr)
    lb      v1, (packedBytes + 7)(packedPtr)
    subu    a0, dlHigh, bytesLeft
    lh      t2, (normalXY + 2)(a0)
    lh      a0, (normalXY)(a0)
    luv     litRGB[0], (lampBias + lampBytes)(cursorLamp)
    sb      v0, 14(packedPtr)
    sb      v1, 10(packedPtr)
    sh      a0, 12(packedPtr)
    sh      t2, 8(packedPtr)
    .if BS
        andi    v0, geomHi, dotFlag
        bnez    v0, scalePair
         nop
        vmulu   litRGB, litRGB, pairRGBA
    .endif
.endif
scalePair:
    lpv     normalPair[0], 8(packedPtr)
    sdv     clipWhole[0], (scratchAt + 8)(effectBase)
    sdv     clipWhole[8], (scratchAt)(effectBase)
.if !BG
    lpv     $v4[0], (axisAt)(cursorLamp)
.endif
    lqv     $v9[0], (scratchAt)(effectBase)
    lqv     $v2[0], (eyeOffset)(zero)
.if !BG
    vadd    normalY, vz, normalPair[1h]
.endif
    sdv     clipFrac[0], (scratchAt + 8)(effectBase)
.if !BG
    vadd    normalZ, vz, normalPair[2h]
.endif
    sdv     clipFrac[8], (scratchAt)(effectBase)
.if !BG
    vmulu   $v3, normalPair, $v4[0h]
.endif
    lqv     $v28[0], (scratchAt)(effectBase)
    vadd    $v9, $v9, $v2
    lqv     $v8[0], (scaleFraction)(zero)
.if !BG
    vmacu   $v3, normalY, $v4[1h]
.endif
    lqv     $v2[0], (scaleWhole)(zero)
.if !BG
    vmacu   $v3, normalZ, $v4[2h]
.endif
    vmudl   scaledXYZ, $v28, $v8
    vmadm   scaledXYZ, $v9, $v8
.if !BG
    luv     $v8[0], (lampBias)(cursorLamp)
.endif
    vmadn   scaledXYZ, $v28, $v2
    vmadh   scaledXYZ, $v9, $v2
.if !BG
    vmulf   litRGB, litRGB, vc[7]
    vmacf   litRGB, $v8, $v3[0h]
.endif
    beq     cursorLamp, effectBase, mixSurface
     addi   cursorLamp, cursorLamp, -lampBytes

// Each step evaluates two lamps against both points. Split each range
// byte at bit 4 to multiply the 32-bit reciprocal of squared distance.
.if BG
    maskS equ $v4
    maskT equ $v3
    // BG preloads the next positions during the reciprocal sequence.
    lqv     $v2[0], (positionAt)(cursorLamp)
    lqv     $v9[0], (positionAt - lampBytes)(cursorLamp)
    vsub    $v2, scaledXYZ, $v2 :: lbu v0, (radiusAt)(cursorLamp)
    vsub    $v9, scaledXYZ, $v9 :: srl v1, v0, 4
    vmudh   $v8, $v2, $v2
    vsar    $v2, vc, vc[0]
    vsar    $v8, vc, vc[1]
    vmudh   $v28, $v9, $v9
distanceOnly:
    vsar    $v9, vc, vc[0]       :: mtc2 v1, $v4[0]
    vsar    $v28, vc, vc[1]      :: sll v1, v0, 12
    vaddc   $v8, $v8, $v8[1q]
    vadd    $v2, $v2, $v2[1q]
    vaddc   $v28, $v28, $v28[1q] :: mtc2 v1, $v4[8]
    vadd    $v9, $v9, $v9[1q]
    vaddc   $v20, $v8, $v8[2h]
    vadd    $v2, $v2, $v2[2h]    :: lbu v0, (radiusAt - lampBytes)(cursorLamp)
    vaddc   $v3, $v28, $v28[2h]
    vadd    $v9, $v9, $v9[2h]
    vrcph   $v4[2], $v2[0]      :: srl v1, v0, 4
    vrcpl   $v8[0], $v20[0]     :: mtc2 v1, $v4[2]
    vrcph   $v27[0], $v2[4]     :: sll v1, v0, 12
    vrcpl   $v8[4], $v20[4]     :: lqv $v2[0], (positionAt - 2 * lampBytes)(cursorLamp)
    vrcph   $v27[4], $v9[0]     :: mtc2 v1, $v4[10]
    vrcpl   $v28[0], $v3[0]
    vrcph   $v5[0], $v9[4]
    vsub    $v2, scaledXYZ, $v2 :: lbu v0, (radiusAt - 2 * lampBytes)(cursorLamp)
    vrcpl   $v28[4], $v3[4]     :: lqv $v9[0], (positionAt - 3 * lampBytes)(cursorLamp)
    vrcph   $v5[4], vc[0]

    vmudl   $v20, $v8, $v4[4]
    vmadm   $v20, $v27, $v4[4]
    vmadn   $v8, $v8, $v4[0]
    vmadh   $v27, $v27, $v4[0] :: luv $v3[0], (lampBias)(cursorLamp)
    vmudl   $v20, $v28, $v4[5] :: addi t3, cursorLamp, -lampBytes
    vmadm   $v20, $v5, $v4[5]
    vmadn   $v28, $v28, $v4[1]
    vmadh   $v5, $v5, $v4[1] :: luv $v4[0], (lampBias - lampBytes)(cursorLamp)
    vmudm   $v8, $v3, $v8[0h] :: addi cursorLamp, cursorLamp, -2 * lampBytes
    vmadh   $v8, $v3, $v27[0h]
    vsub    $v9, scaledXYZ, $v9 :: srl v1, v0, 4
    vmudm   $v28, $v4, $v28[0h]
    vmadh   $v28, $v4, $v5[0h]
    vlt     $v3, $v8, $v3
    vmudh   $v8, $v2, $v2
    vsar    $v2, vc, vc[0]
    vlt     $v4, $v28, $v4
    vadd    litRGB, litRGB, $v3
    vsar    $v8, vc, vc[1]
    vmudh   $v28, $v9, $v9
    bne     t3, effectBase, distanceOnly
     vadd   litRGB, litRGB, $v4
.else
    maskS equ $v3
    maskT equ $v4
distanceAndNormal:
    lqv     $v8[0], (positionAt)(cursorLamp)
    lqv     $v9[0], (positionAt - lampBytes)(cursorLamp)
    vsub    $v8, scaledXYZ, $v8 :: lbu v0, (radiusAt)(cursorLamp)
    vsub    $v9, scaledXYZ, $v9
    vmudh   $v2, $v8, $v8
    vsar    $v8, $v8, $v8[0]
    vsar    $v2, vc, vc[1]     :: srl v1, v0, 4
    vmudh   $v28, $v9, $v9     :: mtc2 v1, $v3[0]
    vsar    $v9, $v9, $v9[0]   :: sll v1, v0, 12
    vsar    $v28, vc, vc[1]
    vaddc   $v2, $v2, $v2[1q]
    vadd    $v8, $v8, $v8[1q] :: mtc2 v1, $v3[8]
    vaddc   $v28, $v28, $v28[1q] :: lbu v0, (radiusAt - lampBytes)(cursorLamp)
    vadd    $v9, $v9, $v9[1q] :: srl v1, v0, 4
    vaddc   $v4, $v2, $v2[2h]
    vadd    $v8, $v8, $v8[2h] :: mtc2 v1, $v3[2]
    vaddc   $v27, $v28, $v28[2h] :: sll v1, v0, 12
    vadd    $v9, $v9, $v9[2h]

    vrcph   $v20[0], $v8[0]
    vrcpl   $v2[0], $v4[0] :: mtc2 v1, $v3[10]
    vrcph   $v8[0], $v8[4]
    vrcpl   $v2[4], $v4[4]
    vrcph   $v8[4], $v9[0]
    vrcpl   $v28[0], $v27[0]
    vrcph   $v9[0], $v9[4]
    vrcpl   $v28[4], $v27[4]
    vrcph   $v9[4], vc[0]
    vmudl   $v20, $v2, $v3[4]
    vmadm   $v20, $v8, $v3[4]
    vmadn   $v2, $v2, $v3[0]
    vmadh   $v8, $v8, $v3[0]
    vmudl   $v20, $v28, $v3[5] :: luv $v4[0], (lampBias)(cursorLamp)
    vmadm   $v20, $v9, $v3[5]
    vmadn   $v28, $v28, $v3[1]
    vmadh   $v9, $v9, $v3[1] :: luv $v3[0], (lampBias - lampBytes)(cursorLamp)

    // Limit each contribution to the lamp colour before optional weighting.
    vmudm   $v2, $v4, $v2[0h]
    vmadh   $v8, $v4, $v8[0h]
    vlt     $v4, $v8, $v4          :: lpv $v2[0], (axisAt)(cursorLamp)
    vmudm   $v28, $v3, $v28[0h]    :: lpv $v20[0], (axisAt - lampBytes)(cursorLamp)
    vmadh   $v9, $v3, $v9[0h]      :: andi v0, geomHi, dotFlag
    vlt     $v3, $v9, $v3
    beqz    v0, addUnweighted
     vmulu  $v27, normalPair, $v2[0h]
    vmacu   $v27, normalY, $v2[1h]
    vmacu   $v27, normalZ, $v2[2h] :: luv $v8[0], 8(packedPtr)
    vmulu   $v28, normalPair, $v20[0h]
    vmacu   $v28, normalY, $v20[1h] :: addi t3, cursorLamp, -lampBytes
    vmacu   $v28, normalZ, $v20[2h] :: addi cursorLamp, cursorLamp, -2 * lampBytes
    vand    $v27, $v27, vc[7]
    vand    $v28, $v28, vc[7]
    vmulf   litRGB, litRGB, vc[7]
    vmacf   litRGB, $v4, $v27[0h]
    bne     t3, effectBase, distanceAndNormal
     vmacf  litRGB, $v3, $v28[0h]
.endif

// At the end of the loop the cursor points into the two look axes.
// BS can move surface modulation to the ambient term at entry.
mixSurface:
.if BG
    luv     pairRGBA[0], (rgbaAt)(effectBase)
    vne     maskS, vc, vc[3h]
.else
    vne     maskS, vc, vc[3h]
    luv     pairRGBA[0], (rgbaAt)(effectBase)
.endif
    vmrg    maskS, vz, vc[5]
    llv     pairST[4], (packedBytes + 8)(packedPtr)
.if !BG
    .if BS
        andi    v0, geomHi, dotFlag
        beqz    v0, readLookAxes
         nop
    .endif
    vmulf   litRGB, litRGB, pairRGBA
.endif
readLookAxes:
    lpv     $v2[0], (axisAt)(cursorLamp)
    lpv     $v20[0], (axisAt - lampBytes)(cursorLamp)
.if BG && !BS
    vmulf   litRGB, litRGB, pairRGBA
.endif
    vmrg    litRGB, litRGB, pairRGBA
    lqv     xRow[0], (matrixSpill)(zero)
    lqv     yRow[0], (matrixSpill + 16)(zero)

    // A negative flag restores that point's unlit colour.
.if BG
    suv     litRGB[0], 8(packedPtr)
.endif
    lb      v0, 6(packedPtr)
    ldv     pairRGBA[0], (rgbaAt)(effectBase)
.if BG
    bgez    v0, tryOtherPoint
     lb     v1, (packedBytes + 6)(packedPtr)
.else
    lb      v1, (packedBytes + 6)(packedPtr)
    bgez    v0, tryOtherPoint
     suv    litRGB[0], 8(packedPtr)
.endif
    slv     pairRGBA[4], 12(packedPtr)
tryOtherPoint:
    bgez    v1, projectNormals
     nop
    slv     pairRGBA[0], 8(packedPtr)

// Geometry bits 18 and 19 enable generated S/T and its polynomial
// correction. BG deferred the Y and Z broadcasts until this point.
projectNormals:
    vge     pairRGBA, winWhole, vc[3]
    andi    t3, geomHi, 4
    vmulf   $v21, normalPair, $v2[0h]
    beqz    t3, dividePair
.if BG
     vadd   normalY, vz, normalPair[1h]
    vadd    normalZ, vz, normalPair[2h]
.endif
     vmacf  $v21, normalY, $v2[1h]
    andi    t4, geomHi, 8
    vmacf   $v21, normalZ, $v2[2h]
    vxor    maskT, maskS, vc[5]
    vmulf   $v28, normalPair, $v20[0h]
    vmacf   $v28, normalY, $v20[1h]
    vmacf   $v28, normalZ, $v20[2h]
    lqv     $v2[0], (reflectionCurve)(zero)
    vmudh   pairST, vu, vc[5]
    vmacf   pairST, maskS, $v21[0h]
    beqz    t4, dividePair
     vmacf  pairST, maskT, $v28[0h]
    vmadh   pairST, vu, $v2[0]
    vmulf   maskT, pairST, pairST
    vmulf   maskS, pairST, vc[7]
    vmacf   maskS, pairST, $v2[2]
    vmudh   $v21, vu, vc[5]
    vmacf   pairST, pairST, $v2[1]
    j       dividePair
     vmacf  pairST, maskT, maskS

.if !BG
addUnweighted:
    addi    t3, cursorLamp, -lampBytes
    addi    cursorLamp, cursorLamp, -2 * lampBytes
    vadd    litRGB, litRGB, $v4
    bne     t3, effectBase, distanceAndNormal
     vadd   litRGB, litRGB, $v3
    j       mixSurface
     nop
    .if !BS
        nop
    .endif
.endif
shadeEnd:

// These two words are stored in the BS-only image outside the transfer.
.if BS && !BG
    nop
    nop
.endif
