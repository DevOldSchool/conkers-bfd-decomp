// Four faces share 60 bits. Each index becomes a byte offset into the
// halfword pointer array. Keep the low word in gp across packet flushes.
indexMask equ (cacheSlots - 1) * 2

.macro unpackTail, bits
    srl     at, bits, 9
    andi    at, at, indexMask
    sb      at, 5(packet)
    srl     v0, bits, 4
    andi    v0, v0, indexMask
    vor     $v3, vz, vc[5]
    sb      v0, 6(packet)
    sll     v1, bits, 1
    andi    v1, v1, indexMask
    sb      v1, 7(packet)
    jal     indexFace
     lpv    $v2[0], 0(packet)
.endmacro

drawFour:
    // Low word bits 29..15, then 14..0 of each word.
    srl     at, dlLow, 24
    andi    at, at, indexMask
    sb      at, 5(packet)
    move    gp, dlLow
    srl     v0, dlLow, 19
    andi    v0, v0, indexMask
    vor     $v3, vz, vc[5]
    sb      v0, 6(packet)
    srl     v1, dlLow, 14
    andi    v1, v1, indexMask
    sb      v1, 7(packet)
    jal     indexFace
     lpv    $v2[0], 0(packet)
    unpackTail gp
    unpackTail t9

    // High bits 27..23 and 22..18 include the varying opcode nibble.
    // Stitch the last index from high[17:15] and low[31:30].
    srl     v1, dlHigh, 12
    andi    v1, v1, 7 << 3
    srl     at, gp, 29
    andi    at, at, 3 << 1
    or      v1, v1, at
    sb      v1, 7(packet)
    srl     at, dlHigh, 22
    andi    at, at, indexMask
    vor     $v3, vz, vc[5]
    sb      at, 5(packet)
    srl     v0, dlHigh, 17
    andi    v0, v0, indexMask
    sb      v0, 6(packet)
    lpv     $v2[0], 0(packet)
    j       indexFace
     addi   ra, zero, dispatchNext
