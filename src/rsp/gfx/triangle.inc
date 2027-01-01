// Single and double commands share the same three bytes in the packet
// scratch area. The first return of a double falls into the single path.
drawTwo:
    jal     unpackFace
     sw     dlLow, 4(packet)
drawOne:
    addi    ra, zero, dispatchNext
    sw      dlHigh, 4(packet)
unpackFace:
    lpv     $v2[0], 0(packet)
    lbu     at, 5(packet)
    lbu     v0, 6(packet)
    lbu     v1, 7(packet)
    vor     $v3, vz, vc[5]
indexFace:
    lhu     at, (pointPointers)(at)
    vmudn   $v4, vu, vc[6]
    lhu     v0, (pointPointers)(v0)
    vmadl   $v2, $v2, vk[1]
    lhu     v1, (pointPointers)(v1)
    vmadn   $v4, vz, vz[0]
    ori     a0, at, 0

// Carry the DMEM addresses in lane 6 while sorting by screen Y. Keep
// the original first point in a0 for flat colour, even on a clipped fan.
faceA equ $v6
faceB equ $v4
faceC equ $v8
upper equ $v14
middle equ $v2
lower equ $v10
workAcc equ $v29
setupFace:
    vnxor   $v5, vz, vc[7]      :: llv faceA[0], 24(at)
    vnxor   $v7, vz, vc[7]      :: llv faceB[0], 24(v0)
    vmov    faceA[6], $v2[5]    :: llv faceC[0], 24(v1)
    vnxor   $v9, vz, vc[7]      :: lw a1, 36(at)
    vmov    faceC[6], $v2[7]    :: lw a2, 36(v0)
    vadd    $v2, vz, faceA[1]   :: lw a3, 36(v1)
    vsub    $v10, faceA, faceB  :: andi t3, a1, rejectBits
    vsub    $v11, faceB, faceA  :: and t3, a2, t3
    vsub    $v12, faceA, faceC  :: and t3, a3, t3
    vlt     $v13, $v2, faceB[1]
    vmrg    upper, faceA, faceB
    bnez    t3, returnSP
     lbu    t3, (drawFlags + 2)(zero)

    // Signed area and mask of planes touched by any point.
    vmudh   workAcc, $v10, $v12[1]  :: lw t4, (enabledPlanes)(zero)
    vmadh   workAcc, $v12, $v11[1]  :: or a1, a1, a2
    vge     $v2, $v2, faceB[1]      :: or a1, a1, a3
    vmrg    lower, faceA, faceB     :: lw t3, (windingTests)(t3)
    vge     faceA, $v13, faceC[1]   :: mfc2 a2, workAcc[0]
    vmrg    faceB, upper, faceC     :: and a1, a1, t4
    vmrg    upper, faceC, upper
    bnez    a1, clipFace
     add    t3, a2, t3
    vlt     faceA, faceA, $v2
    bgez    t3, returnSP
     vmrg   middle, faceB, lower
    vmrg    lower, lower, faceB

// Reuse the three address registers in sorted order from here on.
shortXY equ $v6
longXY equ $v8
edgeRate equ $v15
rateFrac equ $v20
areaLo equ $v16
areaHi equ $v17
invAreaLo equ $v23
invAreaHi equ $v24
attrTop equ $v18
attrMid equ $v19
attrEnd equ $v21
    mfc2    at, upper[12]
    vmudn   $v4, upper, vc[5]
    beqz    a2, returnSP
     vsub   shortXY, middle, upper
    mfc2    v0, middle[12]
    vsub    longXY, lower, upper
    mfc2    v1, lower[12]
    vsub    $v11, upper, middle     :: lw a2, (drawFlags)(zero)
    vsub    $v12, upper, lower      :: llv $v13[0], 32(at)
    vsub    edgeRate, lower, middle :: llv $v13[8], 32(v0)
    vmudh   areaLo, shortXY, longXY[0] :: llv $v13[12], 32(v1)
    vmadh   areaLo, longXY, $v11[0] :: sll t3, a2, 10
    vsar    areaHi, areaHi, areaHi[0]
    bgez    t3, constantRGB
     vsar   areaLo, areaLo, areaLo[1]

    lpv     attrTop[0], 16(at) :: vmov edgeRate[2], shortXY[0]
    lpv     attrMid[0], 16(v0) :: vrcp rateFrac[0], edgeRate[1]
    lpv     attrEnd[0], 16(v1) :: vrcph $v22[0], areaHi[1]
    vrcpl   invAreaLo[1], areaLo[1]
    j       finishRates
     vrcph  invAreaHi[1], vz[0]
constantRGB:
    // Preserve the independent alpha bytes (fog can vary with depth).
    lpv     attrTop[0], 16(a0) :: vrcp rateFrac[0], edgeRate[1]
    lbv     attrTop[6], 19(at) :: vrcph $v22[0], areaHi[1]
    lpv     attrMid[0], 16(a0) :: vrcpl invAreaLo[1], areaLo[1]
    lbv     attrMid[6], 19(v0) :: vrcph invAreaHi[1], vz[0]
    lpv     attrEnd[0], 16(a0) :: vmov edgeRate[2], shortXY[0]
    lbv     attrEnd[6], 19(v1)

finishRates:
    vrcp    rateFrac[2], shortXY[1]
    vrcph   $v22[2], shortXY[1]     :: lw a1, 32(at)
    vrcp    rateFrac[3], longXY[1]  :: lw a3, 32(v0)
    vrcph   $v22[3], longXY[1]      :: lw t0, 32(v1)

    // Select the largest reciprocal W for texture normalization.
    vmudl   attrTop, attrTop, vk[3] :: lbu t1, (textureCommand + 3)(zero)
    vmudl   attrMid, attrMid, vk[3] :: sub t3, a1, a3
    vmudl   attrEnd, attrEnd, vk[3] :: sra t4, t3, 31
    vmov    edgeRate[3], longXY[0]  :: and t3, t3, t4
    vmudl   workAcc, rateFrac, vk[7] :: sub a1, a1, t3
    vmadm   $v22, $v22, vk[7]       :: sub t3, a1, t0
    vmadn   rateFrac, vz, vz[0]     :: sra t4, t3, 31
    vmudm   $v25, edgeRate, vk[2]   :: and t3, t3, t4
    vmadn   edgeRate, vz, vz[0]     :: sub a1, a1, t3
    vsubc   $v4, vz, $v4            :: sw a1, 16(packet)
    vsub    $v26, vz, vz            :: llv $v27[0], 16(packet)

    vmudm   workAcc, $v25, rateFrac    :: mfc2 a1, areaHi[1]
    vmadl   workAcc, edgeRate, rateFrac :: lbu a3, (textureCommand + 2)(zero)
    vmadn   rateFrac, edgeRate, $v22   :: lsv attrMid[14], 28(v0)
    vmadh   edgeRate, $v25, $v22       :: lsv attrEnd[14], 28(v1)
    vmudl   workAcc, invAreaLo, areaLo :: lsv $v7[14], 30(v0)
    vmadm   workAcc, invAreaHi, areaLo :: lsv $v9[14], 30(v1)
    vmadn   areaLo, invAreaLo, areaHi  :: ori t3, a2, 0xc8
    vmadh   areaHi, invAreaHi, areaHi  :: or t3, t3, t1

    // Edge command header, lower/middle/upper Y, then the major side.
    vand    $v22, rateFrac, vk[5]
    vcr     edgeRate, edgeRate, vk[3] :: sb t3, 0(packet)
    vmudh   workAcc, vu, vk[6]        :: ssv lower[2], 2(packet)
    vmadn   areaLo, areaLo, vk[4]      :: ssv middle[2], 4(packet)
    vmadh   areaHi, areaHi, vk[4]      :: ssv upper[2], 6(packet)
    vmudn   workAcc, $v3, upper[0]     :: andi t4, a1, 0x80
    vmadl   workAcc, $v22, $v4[1]     :: or t4, t4, a3
    vmadm   workAcc, edgeRate, $v4[1] :: sb t4, 1(packet)
    vmadn   $v2, $v22, $v26[1]
    beqz    t1, makeGradients
     vmadh  $v3, edgeRate, $v26[1]

    // Merge perspective-correct S,T,W into lanes 4..6 alongside RGBA,Z.
    vrcph   workAcc[0], $v27[0]
    vrcpl   $v10[0], $v27[1]
    vadd    $v14, vz, $v13[1q]
    vrcph   $v27[0], vz[0]
    vor     $v22, vz, vc[7]
    vmudm   workAcc, $v13, $v10[0]
    vmadl   workAcc, $v14, $v10[0] :: llv $v22[0], 20(at)
    vmadn   $v14, $v14, $v27[0]    :: llv $v22[8], 20(v0)
    vmadh   $v13, $v13, $v27[0]
    vor     $v10, vz, vc[7]
    vge     workAcc, vk, vk[7]     :: llv $v10[8], 20(v1)
    vmudm   workAcc, $v22, $v14[0h]
    vmadh   $v22, $v22, $v13[0h]
    vmadn   $v25, vz, vz[0]
    vmudm   workAcc, $v10, $v14[6]
    vmadh   $v10, $v10, $v13[6]
    vmadn   $v13, vz, vz[0]
    sdv     $v22[0], 32(packet) :: vmrg attrMid, attrMid, $v22
    sdv     $v25[0], 40(packet) :: vmrg $v7, $v7, $v25
    ldv     attrTop[8], 32(packet) :: vmrg attrEnd, attrEnd, $v10
    ldv     $v5[8], 40(packet) :: vmrg $v9, $v9, $v13

// The same vector arithmetic produces eight gradients. The RDP takes
// separate integer and fractional halves, interleaved by derivative.
dxLo equ $v2
dxHi equ $v3
dyLo equ $v6
dyHi equ $v7
deLo equ $v8
deHi equ $v9
shadeOut equ $2
texOut equ $1
makeGradients:
    vmudl   workAcc, areaLo, invAreaLo :: lsv $v5[14], 30(at)
    vmadm   workAcc, areaHi, invAreaLo :: lsv attrTop[14], 28(at)
    vmadn   invAreaLo, areaLo, invAreaHi :: lh at, 24(v0)
    vmadh   invAreaHi, areaHi, invAreaHi :: addiu shadeOut, packet, 32
    vsubc   $v10, $v9, $v5    :: andi v1, a2, 4
    vsub    $v9, attrEnd, attrTop :: sll at, at, 14
    vsubc   $v13, $v7, $v5    :: sw at, 8(packet)
    vsub    $v7, attrMid, attrTop :: ssv $v3[6], 16(packet)

    vmudn   workAcc, $v10, shortXY[1] :: ssv $v2[6], 18(packet)
    vmadh   workAcc, $v9, shortXY[1]  :: ssv $v3[4], 24(packet)
    vmadn   workAcc, $v13, $v12[1]    :: ssv $v2[4], 26(packet)
    vmadh   workAcc, $v7, $v12[1]     :: ssv edgeRate[0], 12(packet)
    vsar    dxLo, dxLo, dxLo[1]       :: ssv rateFrac[0], 14(packet)
    vsar    dxHi, dxHi, dxHi[0]       :: ssv edgeRate[6], 20(packet)
    vmudn   workAcc, $v13, longXY[0]  :: ssv rateFrac[6], 22(packet)
    vmadh   workAcc, $v7, longXY[0]   :: ssv edgeRate[4], 28(packet)
    vmadn   workAcc, $v10, $v11[0]    :: ssv rateFrac[4], 30(packet)
    vmadh   workAcc, $v9, $v11[0]     :: sll t3, v1, 4

    // Advance by 64 bytes each for shading and texture, 16 for Z.
    vsar    dyLo, dyLo, dyLo[1]       :: add texOut, shadeOut, t3
    vsar    dyHi, dyHi, dyHi[0]       :: sll t3, t1, 5
    vmudl   workAcc, dxLo, invAreaLo[1] :: add packet, texOut, t3
    vmadm   workAcc, dxHi, invAreaLo[1] :: andi a2, a2, 1
    vmadn   dxLo, dxLo, invAreaHi[1]  :: sll t3, a2, 4
    vmadh   dxHi, dxHi, invAreaHi[1]  :: add packet, packet, t3
    vmudl   workAcc, dyLo, invAreaLo[1]
    vmadm   workAcc, dyHi, invAreaLo[1]
    vmadn   dyLo, dyLo, invAreaHi[1] :: sdv dxLo[0], 24(shadeOut)
    vmadh   dyHi, dyHi, invAreaHi[1] :: sdv dxHi[0], 8(shadeOut)

    vmadl   workAcc, dxLo, rateFrac[3] :: sdv dxLo[8], 24(texOut)
    vmadm   workAcc, dxHi, rateFrac[3] :: sdv dxHi[8], 8(texOut)
    vmadn   deLo, dxLo, edgeRate[3]    :: sdv dyLo[0], 56(shadeOut)
    vmadh   deHi, dxHi, edgeRate[3]    :: sdv dyHi[0], 40(shadeOut)
    vmudn   workAcc, $v5, vu[0]       :: sdv dyLo[8], 56(texOut)
    vmadh   workAcc, attrTop, vu[0]   :: sdv dyHi[8], 40(texOut)
    vmadl   workAcc, deLo, $v4[1]     :: sdv deLo[0], 48(shadeOut)
    vmadm   workAcc, deHi, $v4[1]     :: sdv deHi[0], 32(shadeOut)
    vmadn   $v5, deLo, $v26[1]        :: sdv deLo[8], 48(texOut)
    vmadh   attrTop, deHi, $v26[1]    :: sdv deHi[8], 32(texOut)
    vmudn   $v10, deLo, $v4[1]
    beqz    a2, endWithoutDepth
     vmudn  deLo, deLo, vk[7]

    // Z is the last lane of each vector, written as four 32-bit values.
    vmadh   deHi, deHi, vk[7]       :: sdv $v5[0], 16(shadeOut)
    vmudn   dxLo, dxLo, vk[7]       :: sdv attrTop[0], 0(shadeOut)
    vmadh   dxHi, dxHi, vk[7]       :: sdv $v5[8], 16(texOut)
    vmudn   dyLo, dyLo, vk[7]       :: sdv attrTop[8], 0(texOut)
    vmadh   dyHi, dyHi, vk[7]       :: ssv deLo[14], -6(packet)
    vmudl   workAcc, $v10, vk[7]    :: ssv deHi[14], -8(packet)
    vmadn   $v5, $v5, vk[7]         :: ssv dxLo[14], -10(packet)
    vmadh   attrTop, attrTop, vk[7] :: ssv dxHi[14], -12(packet)
    ssv     dyLo[14], -2(packet)
    ssv     dyHi[14], -4(packet)
    ssv     $v5[14], -14(packet)
    j       checkSpace
     ssv    attrTop[14], -16(packet)
endWithoutDepth:
    sdv     $v5[0], 16(shadeOut)
    sdv     attrTop[0], 0(shadeOut)
    sdv     $v5[8], 16(texOut)
    j       checkSpace
     sdv    attrTop[8], 0(texOut)

// A common outside plane across the inclusive range ends this list.
cullList:
    lhu     dlHigh, (pointPointers)(dlHigh)
    lhu     dlLow, (pointPointers)(dlLow)
    addiu   at, zero, rejectBits
    lw      t3, 36(dlHigh)
intersectFlags:
    and     at, at, t3
    beqz    at, dispatchNext
     lw     t3, (pointBytes + 36)(dlHigh)
    bne     dlHigh, dlLow, intersectFlags
     addiu  dlHigh, dlHigh, pointBytes
    j       listReturn
testDepth:
    lhu     dlHigh, (pointPointers)(dlHigh)
    lw      dlHigh, 28(dlHigh)
    sub     v0, dlHigh, dlLow
    bgez    v0, dispatchNext
     lw     dlLow, (firstHalf)(zero)
    j       jumpList
changePoint:
    lbu     at, (batchLimit - 7)(dlOffset)
    j       storeWord
     lhu    dlHigh, (pointPointers)(dlHigh)
