// The first two entry points are shared with the lighting window.
// A call to shade while this window is resident installs its replacement.
    .area 0x400, 0
clipWindow:
    addi    t3, zero, shadeTransfer
    j       switchWindow
     addi   t4, zero, shadeWindow

clipFace:
    ori     fp, ra, 0
clipAfterReload:
    addiu   a1, zero, 5 * 4
    addiu   s2, zero, 6
    addiu   t7, zero, intersections
    sh      at, (polygonLists - 6)(s2)
    sh      v0, (polygonLists - 4)(s2)
    sh      v1, (polygonLists - 2)(s2)
    sh      zero, (polygonLists)(s2)
    lw      sp, (enabledPlanes)(zero)

// s2 holds list base + 6. Toggling 6 and 26 exchanges the two lists.
// At each edge v1 is the previous endpoint, v0 the new endpoint.
outside equ $16
readEdge equ $17
writeEdge equ $21
insideEnd equ $19
currentPlane equ $9
clipOnePlane:
    lw      currentPlane, (planeBits)(a1)
    lw      outside, 36(v1)
    and     outside, outside, currentPlane
    addi    readEdge, s2, -6
    xori    s2, s2, 6 ^ 26
    addi    writeEdge, s2, -6
visitEdge:
    lhu     v0, (polygonLists)(readEdge)
    addi    readEdge, readEdge, 2
    beqz    v0, finishPlane
     lw     t3, 36(v0)
    and     t3, t3, currentPlane
    beq     t3, outside, takeEndpoint
     ori    outside, t3, 0
    beqz    outside, crossPlane
     ori    insideEnd, v0, 0
    ori     insideEnd, v1, 0
    ori     v1, v0, 0

// Only an edge with one inside endpoint reaches here. Compute the
// signed distance at that endpoint and the difference along the edge.
inLo equ $v4
inHi equ $v5
outLo equ $v6
outHi equ $v7
distLo equ $v8
distHi equ $v9
deltaLo equ $v10
deltaHi equ $v11
invLo equ $v12
invHi equ $v13
crossPlane:
    sll     t3, a1, 1
    ldv     $v2[0], (planes)(t3)
    ldv     inLo[0], 8(insideEnd)
    ldv     inHi[0], 0(insideEnd)
    ldv     outLo[0], 8(v1)
    ldv     outHi[0], 0(v1)
    vmudh   $v3, $v2, vc[0]
    vmudn   distLo, inLo, $v2
    vmadh   distHi, inHi, $v2
    vmadn   deltaLo, outLo, $v3
    vmadh   deltaHi, outHi, $v3
    vaddc   distLo, distLo, distLo[0q]
    lqv     $v25[0], (reflectionCurve)(zero)
    vadd    distHi, distHi, distHi[0q]
    vaddc   deltaLo, deltaLo, deltaLo[0q]
    vadd    deltaHi, deltaHi, deltaHi[0q]
    vaddc   distLo, distLo, distLo[1h]
    vadd    distHi, distHi, distHi[1h]
    vaddc   deltaLo, deltaLo, deltaLo[1h]
    vadd    deltaHi, deltaHi, deltaHi[1h]

    // Scale the denominator, then refine its reciprocal in lane 3.
    vor     $v29, deltaHi, vu[0]
    vrcph   $v3[3], deltaHi[3]
    vrcpl   $v2[3], deltaLo[3]
    vrcph   $v3[3], vz[0]
    vabs    $v29, $v29, $v25[3]
    vmudn   $v2, $v2, $v29[3]
    vmadh   $v3, $v3, $v29[3]
    veq     $v3, $v3, vz[0]
    vmrg    $v2, $v2, vc[0]
    vmudl   $v29, deltaLo, $v2[3]
    vmadm   deltaHi, deltaHi, $v2[3]
    vmadn   deltaLo, vz, vz[0]
    vrcph   invHi[3], deltaHi[3]
    vrcpl   invLo[3], deltaLo[3]
    vrcph   invHi[3], vz[0]
    vmudl   $v29, invLo, deltaLo
    vmadm   $v29, invHi, deltaLo
    vmadn   deltaLo, invLo, deltaHi
    vmadh   deltaHi, invHi, deltaHi
    vmudh   $v29, vu, vc[1]
    vmadn   deltaLo, deltaLo, vc[4]
    vmadh   deltaHi, deltaHi, vc[4]
    vmudl   $v29, invLo, deltaLo
    vmadm   $v29, invHi, deltaLo
    vmadn   invLo, invLo, deltaHi
    vmadh   invHi, invHi, deltaHi

    // Reuse the difference registers for the clamped interpolation weight.
    vmudl   $v29, distLo, invLo
    luv     $v26[0], 16(v1)
    vmadm   $v29, distHi, invLo
    llv     $v26[8], 20(v1)
    vmadn   deltaLo, distLo, invHi
    luv     $v25[0], 16(insideEnd)
    vmadh   deltaHi, distHi, invHi
    llv     $v25[8], 20(insideEnd)
    vmudl   $v29, deltaLo, $v2[3]
    vmadm   deltaHi, deltaHi, $v2[3]
    vmadn   deltaLo, deltaLo, vz[0]
    vlt     deltaHi, deltaHi, vu[0]
    vmrg    deltaLo, deltaLo, vc[0]
    vsubc   $v29, deltaLo, vu[0]
    vge     deltaHi, deltaHi, vz[0]
    vmrg    deltaLo, deltaLo, vu[0]
    vmudn   $v2, deltaLo, vc[0]

    vmudl   $v29, outLo, deltaLo[3]
    vmadm   $v29, outHi, deltaLo[3]
    vmadl   $v29, inLo, $v2[3]
    vmadm   $v24, inHi, $v2[3]
    vmadn   $v23, vz, vz[0]
    vmudm   $v29, $v26, deltaLo[3]
    vmadm   $v22, $v25, $v2[3]

    // Send a single intersection through the usual divide. A negative
    // return address selects the single-vertex store on the way back.
    addi    a3, zero, 0
    addi    at, zero, 2
    sh      t7, (polygonLists)(writeEdge)
    j       prepareScreen
     addi   ra, zero, dividePair - 0x8000

    .area clipWindow + 0x380 - org(), 0
    .endarea
saveIntersection:
    slv     $v25[0], -56(t7)
    ssv     $v26[4], -50(t7)
    suv     $v22[0], -64(t7)
    slv     $v22[8], -60(t7)
    ssv     $v3[4], -52(t7)
    addi    t7, t7, -pointBytes
    addi    writeEdge, writeEdge, 2
takeEndpoint:
    bnez    outside, visitEdge
     ori    v1, v0, 0
    sh      v1, (polygonLists)(writeEdge)
    j       visitEdge
     addi   writeEdge, writeEdge, 2

finishPlane:
    sub     t3, writeEdge, s2
    bltz    t3, leaveClip
     sh     zero, (polygonLists)(writeEdge)
    lhu     v1, (polygonLists - 2)(writeEdge)
    bnez    a1, clipOnePlane
     addi   a1, a1, -4

    // Disable recursive clipping while drawing the fan around the last point.
    sw      zero, (enabledPlanes)(zero)
drawFan:
    lhu     at, (polygonLists - 6)(s2)
    lhu     v0, (polygonLists - 4)(s2)
    lhu     v1, (polygonLists - 2)(writeEdge)
    mtc2    at, $v2[10]
    vor     $v3, vz, vc[5]
    mtc2    v0, $v4[12]
    jal     setupFace
     mtc2   v1, $v2[14]
    bne     writeEdge, s2, drawFan
     addi   s2, s2, 2
leaveClip:
    jr      fp
     sw     sp, (enabledPlanes)(zero)
    nop
    .endarea
clipLimit:
