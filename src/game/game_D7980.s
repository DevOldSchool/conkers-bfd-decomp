/* US game: does a triangle touch a box? Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * ROM-relative 0xAA4D0:0xAB1F0, seven registered routines:
 *
 *   func_150AA4D0  code a point against twelve planes that cut the box's edges
 *   func_150AA5A8  code a point against eight planes that cut its corners
 *   func_150AA644  code one point of a segment against the box's faces
 *     func_150AA678  does a segment cross a face of the box? (same span)
 *     0x150AA778     signs of a cross product (same span; .Lcross_signs here)
 *   func_150AA814  is a point inside a triangle?
 *   func_150AA9A0  compute and store the plane of the triangle
 *   func_150AAA20  the whole test, on a triangle already in registers
 *   func_150AAD98  the whole test, called from C with the triangle by value
 *
 * func_150AA470 (src/game/game_D7920.c) belongs to the same family: it codes
 * a point against the six faces.
 *
 * The box is centred on the origin and given by its half sizes hx, hy, hz.
 * func_150492CC in C stores them in D_800CC22C, D_800CC230 and D_800CC234,
 * with hy/hx in D_800CC238 and hz/hx in D_800CC23C (it divides by 0.001 when
 * the x size is 0).
 *
 * Only func_150AAD98 follows o32 towards its caller. The rest share these
 * registers; each odd-numbered float register holds a single of its own:
 *
 *   $f0-$f2    hx, hy, hz
 *   $f3-$f5    x, y, z of the point being tested
 *   $f18       0.0f
 *   $f19-$f22  plane of the triangle: normal x, y, z and the constant d,
 *              where normal . p = d for a point p on the plane
 *   $f23-$f25  vertex 1 (x, y, z)
 *   $f26-$f28  vertex 2
 *   $f29-$f31  vertex 3
 *   $t4-$t6    outside codes of vertices 1, 2 and 3
 *   $t7        return address of func_150AAA20 / func_150AAD98
 *   $t8        return address of func_150AA678; a mask in func_150AA814
 *   $t9        return address of func_150AA644 / func_150AA814
 *
 * An outside code has one bit per plane, set when the point is beyond it:
 *   bits 0-5    the faces (func_150AA470)
 *   bits 8-19   the edge planes (func_150AA4D0, shifted left by 8)
 *   bits 24-31  the corner planes (func_150AA5A8, shifted left by 24)
 *
 * The routines that answer a question return 0 for yes (touches, crosses,
 * inside) and 1 for no.
 *
 * Do not change: delay slots, some of which are also branch targets, and the
 * nops between multiplies, which are the original's.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Faces: bits set by func_150AA470. */
.equ FACE_XP,               0x01            /* x >  hx */
.equ FACE_XN,               0x02            /* x < -hx */
.equ FACE_YP,               0x04            /* y >  hy */
.equ FACE_YN,               0x08            /* y < -hy */
.equ FACE_ZP,               0x10            /* z >  hz */
.equ FACE_ZN,               0x20            /* z < -hz */
.equ FACE_ALL,              0x3F

/* Edge planes: bits set by func_150AA4D0. P and N give the signs of the two
 * coordinates; for example EDGE_XPYN is x - y > hx + hy. */
.equ EDGE_XPYP,             0x001
.equ EDGE_XPYN,             0x002
.equ EDGE_XNYP,             0x004
.equ EDGE_XNYN,             0x008
.equ EDGE_XPZP,             0x010
.equ EDGE_XPZN,             0x020
.equ EDGE_XNZP,             0x040
.equ EDGE_XNZN,             0x080
.equ EDGE_YPZP,             0x100
.equ EDGE_YPZN,             0x200
.equ EDGE_YNZP,             0x400
.equ EDGE_YNZN,             0x800
.equ EDGE_SHIFT,            8               /* position in a vertex's outside code */

/* Corner planes: bits set by func_150AA5A8. The letters are the signs of x,
 * y and z; for example CORNER_PPN is x + y - z > hx + hy + hz. */
.equ CORNER_PPP,            0x01
.equ CORNER_PPN,            0x02
.equ CORNER_PNP,            0x04
.equ CORNER_PNN,            0x08
.equ CORNER_NPP,            0x10
.equ CORNER_NPN,            0x20
.equ CORNER_NNP,            0x40
.equ CORNER_NNN,            0x80
.equ CORNER_SHIFT,          24              /* position in a vertex's outside code */

/* Components of a cross product, as coded at 0x150AA778. */
.equ SIGN_Z,                0x1
.equ SIGN_Y,                0x2
.equ SIGN_X,                0x4
.equ SIGN_ALL,              0x7

.equ ONE_F,                 0x3F800000      /* 1.0f */
.equ ZERO_DIVISOR_STAND_IN, 0x38D1B717      /* 0.0001f, used in place of a zero divisor */

/* func_150AAD98's frame. 0x0 and 0x34-0x54 are not used. */
.equ FRAME_SIZE,            0x58
.equ FRAME_F20,             0x04
.equ FRAME_F21,             0x08
.equ FRAME_F22,             0x0C
.equ FRAME_F23,             0x10
.equ FRAME_F24,             0x14
.equ FRAME_F25,             0x18
.equ FRAME_F26,             0x1C
.equ FRAME_F27,             0x20
.equ FRAME_F28,             0x24
.equ FRAME_F29,             0x28
.equ FRAME_F30,             0x2C
.equ FRAME_F31,             0x30


/* func_150AA4D0: code a point against the planes that cut the box's edges.
 *   Inputs:   $f0-$f2 = hx, hy, hz; $f3-$f5 = x, y, z.
 *   Outputs:  $v0 = EDGE_ bits, unshifted; a bit is set when the signed sum
 *             of two coordinates is greater than the sum of their half sizes.
 *   Keeps:    $f0-$f5.
 *   Clobbers: $f6-$f8.
 *   Called by func_150AAA20 and func_150AAD98, three times each.
 */
.type func_150AA4D0, @function
.globl func_150AA4D0
func_150AA4D0:
    or         $v0, $zero, $zero
    add.s      $f6, $f0, $f1                        /* hx + hy */
    add.s      $f7, $f3, $f4                        /* x + y */
    sub.s      $f8, $f3, $f4                        /* x - y */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_xy_2
     ori        $v0, $v0, EDGE_XPYP                 /* Set only when the sum is greater (branch-likely). */
.Ledge_xy_2:
    neg.s      $f7, $f7                             /* -x - y */
    c.ule.s    $f8, $f6
    bc1fl      .Ledge_xy_3
     ori        $v0, $v0, EDGE_XPYN
.Ledge_xy_3:
    neg.s      $f8, $f8                             /* y - x */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_xy_4
     ori        $v0, $v0, EDGE_XNYN
.Ledge_xy_4:
    c.ule.s    $f8, $f6
    bc1fl      .Ledges_xz
     ori        $v0, $v0, EDGE_XNYP
.Ledges_xz:
    add.s      $f6, $f0, $f2                        /* hx + hz */
    add.s      $f7, $f3, $f5                        /* x + z */
    sub.s      $f8, $f3, $f5                        /* x - z */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_xz_2
     ori        $v0, $v0, EDGE_XPZP
.Ledge_xz_2:
    neg.s      $f7, $f7                             /* -x - z */
    c.ule.s    $f8, $f6
    bc1fl      .Ledge_xz_3
     ori        $v0, $v0, EDGE_XPZN
.Ledge_xz_3:
    neg.s      $f8, $f8                             /* z - x */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_xz_4
     ori        $v0, $v0, EDGE_XNZN
.Ledge_xz_4:
    c.ule.s    $f8, $f6
    bc1fl      .Ledges_yz
     ori        $v0, $v0, EDGE_XNZP
.Ledges_yz:
    add.s      $f6, $f1, $f2                        /* hy + hz */
    add.s      $f7, $f4, $f5                        /* y + z */
    sub.s      $f8, $f4, $f5                        /* y - z */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_yz_2
     ori        $v0, $v0, EDGE_YPZP
.Ledge_yz_2:
    neg.s      $f7, $f7                             /* -y - z */
    c.ule.s    $f8, $f6
    bc1fl      .Ledge_yz_3
     ori        $v0, $v0, EDGE_YPZN
.Ledge_yz_3:
    neg.s      $f8, $f8                             /* z - y */
    c.ule.s    $f7, $f6
    bc1fl      .Ledge_yz_4
     ori        $v0, $v0, EDGE_YNZN
.Ledge_yz_4:
    c.ule.s    $f8, $f6
    bc1fl      .Ledges_done
     ori        $v0, $v0, EDGE_YNZP
.Ledges_done:
    jr         $ra
     nop
.size func_150AA4D0, . - func_150AA4D0

/* func_150AA5A8: code a point against the planes that cut the box's corners.
 *   Inputs:   $f0-$f2 = hx, hy, hz; $f3-$f5 = x, y, z.
 *   Outputs:  $v0 = CORNER_ bits, unshifted; a bit is set when the signed sum
 *             of the three coordinates is greater than hx + hy + hz.
 *   Keeps:    $f0-$f5.
 *   Clobbers: $f6-$f10.
 *   Called by func_150AAA20 and func_150AAD98, three times each.
 */
.type func_150AA5A8, @function
.globl func_150AA5A8
func_150AA5A8:
    add.s      $f6, $f0, $f1
    or         $v0, $zero, $zero
    add.s      $f7, $f3, $f4
    add.s      $f6, $f6, $f2                        /* hx + hy + hz */
    add.s      $f8, $f7, $f5                        /* x + y + z */
    sub.s      $f9, $f7, $f5                        /* x + y - z */
    c.ule.s    $f8, $f6
    bc1fl      .Lcorner_ppn
     ori        $v0, $v0, CORNER_PPP
.Lcorner_ppn:
    sub.s      $f7, $f3, $f4                        /* x - y */
    c.ule.s    $f9, $f6
    bc1fl      .Lcorner_pnp
     ori        $v0, $v0, CORNER_PPN
.Lcorner_pnp:
    add.s      $f10, $f7, $f5                       /* x - y + z */
    sub.s      $f7, $f7, $f5                        /* x - y - z */
    c.ule.s    $f10, $f6
    bc1fl      .Lcorner_pnn
     ori        $v0, $v0, CORNER_PNP
.Lcorner_pnn:
    c.ule.s    $f7, $f6
    bc1fl      .Lcorner_opposite
     ori        $v0, $v0, CORNER_PNN
/* The same four sums negated: the opposite corners. */
.Lcorner_opposite:
    neg.s      $f8, $f8
    neg.s      $f9, $f9
    neg.s      $f10, $f10
    neg.s      $f7, $f7
    c.ule.s    $f8, $f6
    bc1fl      .Lcorner_nnp
     ori        $v0, $v0, CORNER_NNN
.Lcorner_nnp:
    c.ule.s    $f9, $f6
    bc1fl      .Lcorner_npn
     ori        $v0, $v0, CORNER_NNP
.Lcorner_npn:
    c.ule.s    $f10, $f6
    bc1fl      .Lcorner_npp
     ori        $v0, $v0, CORNER_NPN
.Lcorner_npp:
    c.ule.s    $f7, $f6
    bc1fl      .Lcorner_done
     ori        $v0, $v0, CORNER_NPP
.Lcorner_done:
    jr         $ra
     nop
.size func_150AA5A8, . - func_150AA5A8

/* func_150AA644: code one point of a segment against the box's faces.
 *   Inputs:   $f6-$f8 = end A, $f9-$f11 = end B, $f12 = t, the position on
 *             the segment (0 at B, 1 at A), $a0 = the FACE_ bits to look at,
 *             $f0-$f2 = hx, hy, hz.
 *   Outputs:  $v0 = the point's FACE_ bits, masked with $a0;
 *             $f3-$f5 = the point, B + t * (A - B).
 *   Keeps:    $a0, $f0-$f2, $f6-$f12.
 *   Clobbers: $t9, $f13, $ra.
 *   Returns through $t9, which takes $ra before the inner call.
 *   Called only by func_150AA678.
 * The registered span also holds func_150AA678 and the routine at 0x150AA778.
 */
.type func_150AA644, @function
.globl func_150AA644
func_150AA644:
    sub.s      $f3, $f6, $f9
    sub.s      $f4, $f7, $f10
    mul.s      $f3, $f3, $f12
    sub.s      $f5, $f8, $f11
    mul.s      $f4, $f4, $f12
    add.s      $f3, $f3, $f9                        /* x of the point. */
    mul.s      $f5, $f5, $f12
    add.s      $f4, $f4, $f10                       /* y */
    or         $t9, $ra, $zero                      /* Return address. */
    jal        func_150AA470                        /* $v0 = FACE_ bits of the point. */
     add.s      $f5, $f5, $f11                      /* z */
    jr         $t9
     and        $v0, $v0, $a0                       /* Drop the faces the caller does not ask about. */

/* func_150AA678: does a segment cross a face of the box?
 *   Inputs:   $f6-$f8 = end A, $f9-$f11 = end B, $f0-$f2 = hx, hy, hz,
 *             $v1 = the two ends' outside codes ORed; only the FACE_ bits
 *             are read.
 *   Outputs:  $v0 = 0 when the segment meets a face inside the face's
 *             outline, 1 when it does not.
 *   Keeps:    $v1, $f0-$f2, $f6-$f11.
 *   Clobbers: $at, $a0, $t0, $t8, $t9, $f3-$f5, $f12-$f15, $ra.
 *   Returns through $t8, which takes $ra before the inner calls.
 *   Called by func_150AAA20 and func_150AAD98, three times each, and only
 *   when no outside bit is common to both ends. So a bit set in $v1 means
 *   the ends are on different sides of that face's plane, and the divisor
 *   below is not zero.
 * For each such face: find t where the segment meets the plane, then code
 * that point against the other five faces.
 */
.globl func_150AA678
func_150AA678:
    lui        $at, (ONE_F >> 16)
    mtc1       $at, $f14
    or         $t8, $ra, $zero                      /* Return address. */
    andi       $t0, $v1, (FACE_XP | FACE_XN)
    beqz       $t0, .Lseg_y_faces                   /* Neither x face lies between the ends. */
     andi       $t0, $v1, FACE_XP
    sub.s      $f15, $f6, $f9
    beqz       $t0, .Lseg_face_xn
     div.s      $f15, $f14, $f15                    /* 1 / (A.x - B.x), for both faces. */
    sub.s      $f12, $f0, $f9
    mul.s      $f12, $f12, $f15                     /* t where x = hx. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_XP)
    beqz       $v0, .Lseg_return                    /* Within the other five faces: crossed. */
     andi       $t0, $v1, FACE_XN
    beqz       $t0, .Lseg_y_faces
.Lseg_face_xn:
     add.s      $f12, $f0, $f9                      /* Delay slot, and the target when only this face is in question. */
    neg.s      $f12, $f12
    mul.s      $f12, $f12, $f15                     /* t where x = -hx. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_XN)
    beqz       $v0, .Lseg_return                    /* Crossed. */
.Lseg_y_faces:
     andi       $t0, $v1, (FACE_YP | FACE_YN)       /* Delay slot, and the target when the x faces are skipped. */
    beqz       $t0, .Lseg_z_faces                   /* Neither y face lies between the ends. */
     andi       $t0, $v1, FACE_YP
    sub.s      $f15, $f7, $f10
    beqz       $t0, .Lseg_face_yn
     div.s      $f15, $f14, $f15                    /* 1 / (A.y - B.y), for both faces. */
    sub.s      $f12, $f1, $f10
    mul.s      $f12, $f12, $f15                     /* t where y = hy. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_YP)
    beqz       $v0, .Lseg_return                    /* Within the other five faces: crossed. */
     andi       $t0, $v1, FACE_YN
    beqz       $t0, .Lseg_z_faces
.Lseg_face_yn:
     add.s      $f12, $f1, $f10                     /* Delay slot, and the target when only this face is in question. */
    neg.s      $f12, $f12
    mul.s      $f12, $f12, $f15                     /* t where y = -hy. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_YN)
    beqz       $v0, .Lseg_return                    /* Crossed. */
.Lseg_z_faces:
     andi       $t0, $v1, (FACE_ZP | FACE_ZN)       /* Delay slot, and the target when the y faces are skipped. */
    beqz       $t0, .Lseg_no_crossing               /* Neither z face lies between the ends. */
     andi       $t0, $v1, FACE_ZP
    sub.s      $f15, $f8, $f11
    beqz       $t0, .Lseg_face_zn
     div.s      $f15, $f14, $f15                    /* 1 / (A.z - B.z), for both faces. */
    sub.s      $f12, $f2, $f11
    mul.s      $f12, $f12, $f15                     /* t where z = hz. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_ZP)
    beqz       $v0, .Lseg_return                    /* Within the other five faces: crossed. */
     andi       $t0, $v1, FACE_ZN
    beqz       $t0, .Lseg_no_crossing
.Lseg_face_zn:
     add.s      $f12, $f2, $f11                     /* Delay slot, and the target when only this face is in question. */
    neg.s      $f12, $f12
    mul.s      $f12, $f12, $f15                     /* t where z = -hz. */
    jal        func_150AA644
     addiu      $a0, $zero, (FACE_ALL & ~FACE_ZN)
    beqz       $v0, .Lseg_return                    /* Crossed. */
     nop
.Lseg_no_crossing:
    addiu      $v0, $zero, 0x1
.Lseg_return:
    jr         $t8
     nop

/* 0x150AA778: signs of the cross product (A - B) x (A - P).
 *   Inputs:   $f3-$f5 = P, $f6-$f8 = A, $f9-$f11 = B, $f18 = 0.0f,
 *             $f12 = size below which a component counts as zero,
 *             $t8 = mask of the components still of use (SIGN_ bits).
 *   Outputs:  $v0 = SIGN_ bits of the components that are negative;
 *             $t8 = the mask without the components that count as zero;
 *             $f13-$f15 = the cross product.
 *   Keeps:    $f3-$f5, $f12, $f18.
 *   Clobbers: $f6-$f11.
 *   Called three times by func_150AA814, once per side of the triangle. The
 *   extracted reference has no label here; .Lcross_signs is this file's.
 */
.Lcross_signs:
    sub.s      $f10, $f7, $f10                      /* (A - B).y */
    sub.s      $f11, $f8, $f11                      /* (A - B).z */
    sub.s      $f7, $f7, $f4                        /* (A - P).y */
    sub.s      $f8, $f8, $f5                        /* (A - P).z */
    mul.s      $f13, $f10, $f8
    sub.s      $f9, $f6, $f9                        /* (A - B).x */
    mul.s      $f15, $f11, $f7
    sub.s      $f6, $f6, $f3                        /* (A - P).x */
    sub.s      $f13, $f13, $f15                     /* x component. */
    mul.s      $f14, $f9, $f8
    c.olt.s    $f13, $f18
    mul.s      $f15, $f11, $f6
    bc1tl      .Lcross_y
     addiu      $v0, $zero, SIGN_X
    addiu      $v0, $zero, 0x0
.Lcross_y:
    sub.s      $f14, $f15, $f14                     /* y component. */
    mul.s      $f15, $f9, $f7
    c.olt.s    $f14, $f18
    mul.s      $f8, $f10, $f6
    bc1tl      .Lcross_z
     ori        $v0, $v0, SIGN_Y
.Lcross_z:
    sub.s      $f15, $f15, $f8                      /* z component. */
    c.olt.s    $f15, $f18
    bc1tl      .Lcross_small_x
     ori        $v0, $v0, SIGN_Z
/* Take each component smaller than $f12 out of the mask. */
.Lcross_small_x:
    abs.s      $f8, $f13
    c.olt.s    $f8, $f12
    bc1tl      .Lcross_small_y
     andi       $t8, $t8, (SIGN_ALL & ~SIGN_X)
.Lcross_small_y:
    abs.s      $f8, $f14
    c.olt.s    $f8, $f12
    bc1tl      .Lcross_small_z
     andi       $t8, $t8, (SIGN_ALL & ~SIGN_Y)
.Lcross_small_z:
    abs.s      $f8, $f15
    c.olt.s    $f8, $f12
    bc1tl      .Lcross_return
     andi       $t8, $t8, (SIGN_ALL & ~SIGN_Z)
.Lcross_return:
    jr         $ra
     nop
.size func_150AA644, . - func_150AA644

/* func_150AA814: is a point inside the triangle?
 *   Inputs:   $f3-$f5 = the point; the callers pass a point on the
 *             triangle's plane, except perhaps when they have replaced
 *             a zero divisor by 0.0001f. $f23-$f31 = the vertices, $f18 = 0.0f.
 *   Outputs:  $v0 = 0 inside, 1 outside.
 *   Keeps:    $f0-$f5, $f16-$f31 and the integer registers not listed next.
 *   Clobbers: $at, $t0, $t1, $t8, $t9, $f6-$f15, $ra.
 *   Returns through $t9, which takes $ra before the inner calls.
 *   Called by func_150AAA20 and func_150AAD98, four times each.
 * First the point must lie in the triangle's bounding box, widened by the
 * value at D_8009F6E0 (0.005f in the US data). Then the cross products of
 * the three sides with the direction to the point must have the same signs
 * in every component that is at least 1.0f in size on all three sides.
 * The extracted listing gives this span as data words; they are written
 * here as the instructions they encode. Addresses are numbers, so that the
 * object has no relocations where the report's target has none.
 */
.type func_150AA814, @function
.globl func_150AA814
func_150AA814:
    lui        $at, (ONE_F >> 16)
    mtc1       $at, $f12                            /* Cross-product components below 1.0f count as zero. */
    nop
    lui        $at, 0x800A
    lwc1       $f8, -0x920($at)                     /* D_8009F6E0: margin of the bounding box. */
    or         $t9, $ra, $zero                      /* Return address. */
/* Lowest and highest vertex x in $f6 and $f7. */
    mov.s      $f6, $f23
    mov.s      $f7, $f23
    c.olt.s    $f26, $f23
    bc1tl      .Ltri_x_third
     mov.s      $f6, $f26                           /* Vertex 2 is the lowest so far; the highest stays vertex 1. */
    mov.s      $f7, $f26                            /* Otherwise vertex 2 is the highest so far. */
.Ltri_x_third:
    c.olt.s    $f29, $f6
    bc1tl      .Ltri_x_check
     mov.s      $f6, $f29
    c.ule.s    $f29, $f7
    bc1fl      .Ltri_x_check
     mov.s      $f7, $f29
.Ltri_x_check:
    sub.s      $f6, $f6, $f8                        /* Widen the range at both ends. */
    add.s      $f7, $f7, $f8
    c.ule.s    $f3, $f7
    bc1f       .Ltri_outside                        /* Above it. */
     c.olt.s    $f3, $f6
    bc1t       .Ltri_outside                        /* Below it. */
     mov.s      $f6, $f24                           /* Lowest and highest vertex y, begun in the delay slot. */
    mov.s      $f7, $f24
    c.olt.s    $f27, $f24
    bc1tl      .Ltri_y_third
     mov.s      $f6, $f27                           /* Vertex 2 is the lowest so far; the highest stays vertex 1. */
    mov.s      $f7, $f27                            /* Otherwise vertex 2 is the highest so far. */
.Ltri_y_third:
    c.olt.s    $f30, $f6
    bc1tl      .Ltri_y_check
     mov.s      $f6, $f30
    c.ule.s    $f30, $f7
    bc1fl      .Ltri_y_check
     mov.s      $f7, $f30
.Ltri_y_check:
    sub.s      $f6, $f6, $f8                        /* Widen the range at both ends. */
    add.s      $f7, $f7, $f8
    c.ule.s    $f4, $f7
    bc1f       .Ltri_outside                        /* Above it. */
     c.olt.s    $f4, $f6
    bc1t       .Ltri_outside                        /* Below it. */
     mov.s      $f6, $f25                           /* Lowest and highest vertex z, begun in the delay slot. */
    mov.s      $f7, $f25
    c.olt.s    $f28, $f25
    bc1tl      .Ltri_z_third
     mov.s      $f6, $f28                           /* Vertex 2 is the lowest so far; the highest stays vertex 1. */
    mov.s      $f7, $f28                            /* Otherwise vertex 2 is the highest so far. */
.Ltri_z_third:
    c.olt.s    $f31, $f6
    bc1tl      .Ltri_z_check
     mov.s      $f6, $f31
    c.ule.s    $f31, $f7
    bc1fl      .Ltri_z_check
     mov.s      $f7, $f31
.Ltri_z_check:
    sub.s      $f6, $f6, $f8                        /* Widen the range at both ends. */
    add.s      $f7, $f7, $f8
    c.ule.s    $f5, $f7
    bc1f       .Ltri_outside                        /* Above it. */
     c.olt.s    $f5, $f6
    bc1t       .Ltri_outside                        /* Below it. */
     addiu      $t8, $zero, SIGN_ALL                /* All three components in use. */
/* Side from vertex 1 to vertex 2. */
    mov.s      $f6, $f23
    mov.s      $f7, $f24
    mov.s      $f8, $f25
    mov.s      $f9, $f26
    mov.s      $f10, $f27
    jal        0x150AA778                           /* .Lcross_signs, written as a number. */
     mov.s      $f11, $f28
    or         $t0, $v0, $zero
/* Side from vertex 2 to vertex 3. */
    mov.s      $f6, $f26
    mov.s      $f7, $f27
    mov.s      $f8, $f28
    mov.s      $f9, $f29
    mov.s      $f10, $f30
    jal        0x150AA778                           /* .Lcross_signs, written as a number. */
     mov.s      $f11, $f31
    or         $t1, $v0, $zero
/* Side from vertex 3 to vertex 1. */
    mov.s      $f6, $f29
    mov.s      $f7, $f30
    mov.s      $f8, $f31
    mov.s      $f9, $f23
    mov.s      $f10, $f24
    jal        0x150AA778                           /* .Lcross_signs, written as a number. */
     mov.s      $f11, $f25
/* Compare the signs in the components that were large enough on all three
 * sides. With no such component left the point counts as inside.
 */
    and        $t0, $t0, $t8
    and        $t1, $t1, $t8
    bne        $t0, $t1, .Ltri_outside
     and        $v0, $v0, $t8
    bne        $t1, $v0, .Ltri_outside
     nop
    jr         $t9
     addiu      $v0, $zero, 0x0                     /* Inside. */
.Ltri_outside:
    jr         $t9
     addiu      $v0, $zero, 0x1                     /* Outside. */

/* Data, not code: the 15 characters "%s%sv %f %f %f\n", then five zero bytes
 * up to the next routine. It reads as a debug format string; nothing in this
 * unit refers to it. It belongs to func_150AA814's registered span.
 */
    .word      0x25732573                           /* "%s%s" */
    .word      0x76202566                           /* "v %f" */
    .word      0x20256620                           /* " %f " */
    .word      0x25660A00                           /* "%f\n", 0 */
    .word      0x00000000

/* func_150AA9A0: compute the plane of the triangle and store it.
 *   Inputs:   $f23-$f31 = the vertices.
 *   Outputs:  $f19-$f21 = normal, (vertex 1 - vertex 2) x (vertex 1 - vertex 3),
 *             not scaled to unit length; $f22 = normal . vertex 1;
 *             the same four in D_800CC210, D_800CC214, D_800CC218, D_800CC21C.
 *   Keeps:    $f0-$f2, $f11-$f18, $f23-$f31 and every integer register but $at.
 *   Clobbers: $at, $f3-$f10.
 *   Called by func_150AAA20 and func_150AAD98, on every path that reports a
 *   touch and before the test of the box's diagonals. func_15049350 computes
 *   the same four values in C.
 * The extracted listing gives this span as data words; they are written
 * here as the instructions they encode. Addresses are numbers, so that the
 * object has no relocations where the report's target has none.
 * The inventory registers this routine on its own (128 bytes). The report's
 * reference has no size for it: the string before it makes the extractor
 * run func_150AA814 on to 0x150AAA20 as one symbol of 524 bytes. The size
 * directive for func_150AA814 therefore follows this routine, so that the
 * two objects are compared symbol for symbol; no instruction depends on it.
 */
.type func_150AA9A0, @function
.globl func_150AA9A0
func_150AA9A0:
    sub.s      $f4, $f24, $f27                      /* y1 - y2 */
    sub.s      $f8, $f25, $f31                      /* z1 - z3 */
    sub.s      $f7, $f24, $f30                      /* y1 - y3 */
    mul.s      $f19, $f4, $f8
    sub.s      $f5, $f25, $f28                      /* z1 - z2 */
    sub.s      $f3, $f23, $f26                      /* x1 - x2 */
    mul.s      $f9, $f5, $f7
    sub.s      $f6, $f23, $f29                      /* x1 - x3 */
    mul.s      $f20, $f3, $f8
    sub.s      $f19, $f19, $f9                      /* Normal x. */
    mul.s      $f9, $f5, $f6
    nop
    mul.s      $f21, $f3, $f7
    sub.s      $f20, $f9, $f20                      /* Normal y. */
    mul.s      $f9, $f4, $f6
    nop
    mul.s      $f10, $f20, $f24
    sub.s      $f21, $f21, $f9                      /* Normal z. */
    mul.s      $f9, $f19, $f23
    add.s      $f22, $f9, $f10
    mul.s      $f10, $f21, $f25
    add.s      $f22, $f22, $f10                     /* d = normal . vertex 1. */
    lui        $at, 0x800D
    swc1       $f19, -0x3DF0($at)                   /* D_800CC210 */
    lui        $at, 0x800D
    swc1       $f20, -0x3DEC($at)                   /* D_800CC214 */
    lui        $at, 0x800D
    swc1       $f21, -0x3DE8($at)                   /* D_800CC218 */
    lui        $at, 0x800D
    swc1       $f22, -0x3DE4($at)                   /* D_800CC21C */
    jr         $ra
     nop
.size func_150AA814, . - func_150AA814

/* func_150AAA20: does the triangle in $f23-$f31 touch the box?
 *   Inputs:   $f0-$f2 = hx, hy, hz; $f23-$f31 = the vertices, relative to the
 *             centre of the box; D_800CC238 and D_800CC23C = hy/hx, hz/hx.
 *   Outputs:  $v0 = 0 touching, 1 apart. When touching, D_800CC210,
 *             D_800CC214, D_800CC218 and D_800CC21C hold the triangle's
 *             plane; when apart they may or may not have been written.
 *   Keeps:    $f0-$f2, $f23-$f31, $a3, $t2, $t3, $s0-$s7, $gp, $sp, $fp.
 *   Clobbers: $at, $v1, $a0-$a2, $t0, $t1, $t4-$t9, $f3-$f22. $f19-$f22 are
 *             not a result; see func_150AAD84.
 *   Returns through $t7, which takes $ra before the inner calls; $ra is set
 *   back as well. No stack frame.
 *   Called by func_150AB1F0 and func_150AC3E4 (src/game/game_D86A0.c), which
 *   read the plane back from memory.
 */
.type func_150AAA20, @function
.globl func_150AAA20
func_150AAA20:
    or         $t7, $ra, $zero                      /* Return address, kept across the inner calls. */
    mtc1       $zero, $f18                          /* 0.0f for the whole test. */
/* Each vertex against the six faces. One that is outside none of them is
 * in the box: touching.
 */
    mov.s      $f3, $f23
    mov.s      $f4, $f24
    jal        func_150AA470
     mov.s      $f5, $f25
    bnez       $v0, .Lreg_vertex2
     or         $t4, $v0, $zero                     /* Code of vertex 1. */
    jal        func_150AA9A0                        /* Every touching exit stores the plane first. */
     nop
    j          func_150AAD84
     nop
.Lreg_vertex2:
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA470
     mov.s      $f5, $f28
    bnez       $v0, .Lreg_vertex3
     or         $t5, $v0, $zero                     /* Code of vertex 2. */
    jal        func_150AA9A0
     nop
    j          func_150AAD84
     nop
.Lreg_vertex3:
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA470
     mov.s      $f5, $f31
    bnez       $v0, .Lreg_codes
     or         $t6, $v0, $zero                     /* Code of vertex 3. */
    jal        func_150AA9A0
     nop
    j          func_150AAD84
     nop
.Lreg_codes:
    and        $t0, $t4, $t5
    and        $t0, $t0, $t6
    bnez       $t0, .Lreg_apart                     /* All three beyond one face: apart. */
     mov.s      $f3, $f23
/* Each vertex against the edge planes. Vertex 1 x was loaded in the delay
 * slot above.
 */
    mov.s      $f4, $f24
    jal        func_150AA4D0
     mov.s      $f5, $f25
    sll        $v0, $v0, EDGE_SHIFT
    or         $t4, $t4, $v0
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA4D0
     mov.s      $f5, $f28
    sll        $v0, $v0, EDGE_SHIFT
    or         $t5, $t5, $v0
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA4D0
     mov.s      $f5, $f31
    sll        $v0, $v0, EDGE_SHIFT
    or         $t6, $t6, $v0
    and        $t0, $t4, $t5
    and        $t0, $t0, $t6
    bnez       $t0, .Lreg_apart                     /* All three beyond one plane: apart. */
     mov.s      $f3, $f23
/* Each vertex against the corner planes. */
    mov.s      $f4, $f24
    jal        func_150AA5A8
     mov.s      $f5, $f25
    sll        $v0, $v0, CORNER_SHIFT
    or         $t4, $t4, $v0
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA5A8
     mov.s      $f5, $f28
    sll        $v0, $v0, CORNER_SHIFT
    or         $t5, $t5, $v0
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA5A8
     mov.s      $f5, $f31
    sll        $v0, $v0, CORNER_SHIFT
    or         $t6, $t6, $v0
    and        $t1, $t4, $t5                        /* Planes both vertex 1 and vertex 2 are beyond. */
    and        $t0, $t1, $t6
    bnez       $t0, .Lreg_apart                     /* All three beyond one plane: apart. */
     nop
/* Each side of the triangle against the faces. A side whose two ends are
 * beyond the same plane cannot reach the box and is skipped.
 */
    bnez       $t1, .Lreg_side13
     and        $t1, $t4, $t6                       /* For the next side: vertices 1 and 3. */
    or         $v1, $t4, $t5                        /* Planes that either end is beyond. */
    mov.s      $f6, $f23
    mov.s      $f7, $f24
    mov.s      $f8, $f25
    mov.s      $f9, $f26
    mov.s      $f10, $f27
    jal        func_150AA678                        /* Side from vertex 1 to vertex 2. */
     mov.s      $f11, $f28
    bnez       $v0, .Lreg_side13                    /* It does not cross a face. */
     nop
    jal        func_150AA9A0
     nop
    j          func_150AAD84
     nop
.Lreg_side13:
    bnez       $t1, .Lreg_side23
     and        $t1, $t5, $t6                       /* For the next side: vertices 2 and 3. */
    or         $v1, $t4, $t6
    mov.s      $f6, $f23
    mov.s      $f7, $f24
    mov.s      $f8, $f25
    mov.s      $f9, $f29
    mov.s      $f10, $f30
    jal        func_150AA678                        /* Side from vertex 1 to vertex 3. */
     mov.s      $f11, $f31
    bnez       $v0, .Lreg_side23
     nop
    jal        func_150AA9A0
     nop
    j          func_150AAD84
     nop
.Lreg_side23:
    bnez       $t1, .Lreg_diagonals
     or         $v1, $t5, $t6
    mov.s      $f6, $f26
    mov.s      $f7, $f27
    mov.s      $f8, $f28
    mov.s      $f9, $f29
    mov.s      $f10, $f30
    jal        func_150AA678                        /* Side from vertex 2 to vertex 3. */
     mov.s      $f11, $f31
    bnez       $v0, .Lreg_diagonals
     nop
    jal        func_150AA9A0
     nop
    j          func_150AAD84
     nop
/* No vertex is in the box and no side crosses it, but the box may still
 * poke through the middle of the triangle. Test where each of the four
 * diagonals of the box meets the triangle's plane.
 */
.Lreg_diagonals:
    jal        func_150AA9A0
     nop
    c.ult.s    $f21, $f18                           /* Turn the plane so that normal z is not negative. */
    bc1f       .Lreg_plane_ready
     nop
    neg.s      $f19, $f19
    neg.s      $f20, $f20
    neg.s      $f21, $f21
    neg.s      $f22, $f22
.Lreg_plane_ready:
    lui        $a2, (ZERO_DIVISOR_STAND_IN >> 16)
    ori        $a2, $a2, (ZERO_DIVISOR_STAND_IN & 0xFFFF)
    lui        $at, %hi(D_800CC238)
    lwc1       $f16, %lo(D_800CC238)($at)           /* hy / hx */
    lui        $at, %hi(D_800CC238 + 0x4)
    lwc1       $f17, %lo(D_800CC238 + 0x4)($at)     /* hz / hx (D_800CC23C). */
    mfc1       $a0, $f20                            /* Keep normal y; $f20 becomes normal y * hy / hx. */
    mul.s      $f20, $f20, $f16
    mfc1       $a1, $f21                            /* Keep normal z; $f21 becomes normal z * hz / hx. */
/* Diagonal through (hx, hy, hz). It meets the plane at x = d / $f3.
 * The multiply after the first add finishes the set-up.
 */
    add.s      $f3, $f19, $f20
    mul.s      $f21, $f21, $f17
    add.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Lreg_diag1_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Lreg_diag1_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Lreg_diag2                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     nop
    beqz       $v0, func_150AAD84                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, hy, -hz). */
.Lreg_diag2:
    add.s      $f3, $f19, $f20
    sub.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Lreg_diag2_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Lreg_diag2_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Lreg_diag3                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f5, $f5
    beqz       $v0, func_150AAD84                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, -hy, hz). */
.Lreg_diag3:
    sub.s      $f3, $f19, $f20
    add.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Lreg_diag3_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Lreg_diag3_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Lreg_diag4                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f4, $f4
    beqz       $v0, func_150AAD84                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, -hy, -hz). */
.Lreg_diag4:
    sub.s      $f3, $f19, $f20
    sub.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Lreg_diag4_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Lreg_diag4_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Lreg_restore_normal                 /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    neg.s      $f4, $f4
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f5, $f5
    beqz       $v0, func_150AAD84                   /* In the triangle: touching. */
     nop
.Lreg_restore_normal:
    mtc1       $a0, $f20                            /* y and z of the turned normal, without the scaling. */
    mtc1       $a1, $f21
.Lreg_apart:
    or         $ra, $t7, $zero
    jr         $t7
     addiu      $v0, $zero, 0x1                     /* Apart. */
/* func_150AAD84: the touching exit of func_150AAA20, entered by its jumps and
 * by its branches on func_150AA814's result.
 * $a0 and $a1 hold normal y and z only after the diagonal tests have begun.
 * Before that $a1 still holds what the caller left there, and $a0 the caller's
 * value or the last face mask from func_150AA678, so $f20 and $f21 are not
 * meaningful then.
 */
.globl func_150AAD84
func_150AAD84:
    mtc1       $a0, $f20
    mtc1       $a1, $f21
    or         $ra, $t7, $zero
    jr         $t7
     addiu      $v0, $zero, 0x0                     /* Touching. */
.size func_150AAA20, . - func_150AAA20

/* func_150AAD98: does a triangle passed by value touch the box?
 *   Called from C by func_15049260 as s32 func_150AAD98(struct of nine words).
 *   Inputs:   $a0-$a3 and 0x10-0x20 of the caller's argument area = x, y, z of
 *             the three vertices as floats, relative to the centre of the box;
 *             D_800CC22C-D_800CC23C = half sizes and ratios (func_150492CC).
 *   Outputs:  $v0 = 0 touching, 1 apart; the plane in D_800CC210-D_800CC21C
 *             as for func_150AAA20.
 *   Keeps:    $f20-$f31 (saved as twelve single words), $s0-$s7, $gp, $sp, $fp.
 *   Clobbers: $at, $v1, $a0-$a2, $t0, $t1, $t4-$t9, $f0-$f19.
 *   Returns through $t7. $ra is held there and is not saved in the frame.
 * From 0x150AAE08 to the restore of the normal at 0x150AB158 the code is the
 * same as func_150AAA20's, apart from its jump targets.
 */
.type func_150AAD98, @function
.globl func_150AAD98
func_150AAD98:
    addiu      $sp, $sp, -FRAME_SIZE
    swc1       $f20, FRAME_F20($sp)
    swc1       $f21, FRAME_F21($sp)
    swc1       $f22, FRAME_F22($sp)
    swc1       $f23, FRAME_F23($sp)
    swc1       $f24, FRAME_F24($sp)
    swc1       $f25, FRAME_F25($sp)
    swc1       $f26, FRAME_F26($sp)
    swc1       $f27, FRAME_F27($sp)
    swc1       $f28, FRAME_F28($sp)
    swc1       $f29, FRAME_F29($sp)
    swc1       $f30, FRAME_F30($sp)
    swc1       $f31, FRAME_F31($sp)
    mtc1       $a0, $f23                            /* Vertex 1, from the integer argument registers. */
    mtc1       $a1, $f24
    mtc1       $a2, $f25
    mtc1       $a3, $f26                            /* Vertex 2 x. */
    lwc1       $f27, (FRAME_SIZE+0x10)($sp)         /* Vertex 2 y and z, from the caller's stack. */
    lwc1       $f28, (FRAME_SIZE+0x14)($sp)
    lwc1       $f29, (FRAME_SIZE+0x18)($sp)         /* Vertex 3. */
    lwc1       $f30, (FRAME_SIZE+0x1C)($sp)
    lwc1       $f31, (FRAME_SIZE+0x20)($sp)
    lui        $at, %hi(D_800CC22C)
    lwc1       $f0, %lo(D_800CC22C)($at)            /* hx */
    lui        $at, %hi(D_800CC230)
    lwc1       $f1, %lo(D_800CC230)($at)            /* hy */
    lui        $at, %hi(D_800CC234)
    lwc1       $f2, %lo(D_800CC234)($at)            /* hz */
    or         $t7, $ra, $zero                      /* Return address, kept across the inner calls. */
    mtc1       $zero, $f18                          /* 0.0f for the whole test. */
/* Each vertex against the six faces. One that is outside none of them is
 * in the box: touching.
 */
    mov.s      $f3, $f23
    mov.s      $f4, $f24
    jal        func_150AA470
     mov.s      $f5, $f25
    bnez       $v0, .Larg_vertex2
     or         $t4, $v0, $zero                     /* Code of vertex 1. */
    jal        func_150AA9A0                        /* Every touching exit stores the plane first. */
     nop
    j          func_150AB1A0
     nop
.Larg_vertex2:
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA470
     mov.s      $f5, $f28
    bnez       $v0, .Larg_vertex3
     or         $t5, $v0, $zero                     /* Code of vertex 2. */
    jal        func_150AA9A0
     nop
    j          func_150AB1A0
     nop
.Larg_vertex3:
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA470
     mov.s      $f5, $f31
    bnez       $v0, .Larg_codes
     or         $t6, $v0, $zero                     /* Code of vertex 3. */
    jal        func_150AA9A0
     nop
    j          func_150AB1A0
     nop
.Larg_codes:
    and        $t0, $t4, $t5
    and        $t0, $t0, $t6
    bnez       $t0, .Larg_apart                     /* All three beyond one face: apart. */
     mov.s      $f3, $f23
/* Each vertex against the edge planes. Vertex 1 x was loaded in the delay
 * slot above.
 */
    mov.s      $f4, $f24
    jal        func_150AA4D0
     mov.s      $f5, $f25
    sll        $v0, $v0, EDGE_SHIFT
    or         $t4, $t4, $v0
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA4D0
     mov.s      $f5, $f28
    sll        $v0, $v0, EDGE_SHIFT
    or         $t5, $t5, $v0
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA4D0
     mov.s      $f5, $f31
    sll        $v0, $v0, EDGE_SHIFT
    or         $t6, $t6, $v0
    and        $t0, $t4, $t5
    and        $t0, $t0, $t6
    bnez       $t0, .Larg_apart                     /* All three beyond one plane: apart. */
     mov.s      $f3, $f23
/* Each vertex against the corner planes. */
    mov.s      $f4, $f24
    jal        func_150AA5A8
     mov.s      $f5, $f25
    sll        $v0, $v0, CORNER_SHIFT
    or         $t4, $t4, $v0
    mov.s      $f3, $f26
    mov.s      $f4, $f27
    jal        func_150AA5A8
     mov.s      $f5, $f28
    sll        $v0, $v0, CORNER_SHIFT
    or         $t5, $t5, $v0
    mov.s      $f3, $f29
    mov.s      $f4, $f30
    jal        func_150AA5A8
     mov.s      $f5, $f31
    sll        $v0, $v0, CORNER_SHIFT
    or         $t6, $t6, $v0
    and        $t1, $t4, $t5                        /* Planes both vertex 1 and vertex 2 are beyond. */
    and        $t0, $t1, $t6
    bnez       $t0, .Larg_apart                     /* All three beyond one plane: apart. */
     nop
/* Each side of the triangle against the faces. A side whose two ends are
 * beyond the same plane cannot reach the box and is skipped.
 */
    bnez       $t1, .Larg_side13
     and        $t1, $t4, $t6                       /* For the next side: vertices 1 and 3. */
    or         $v1, $t4, $t5                        /* Planes that either end is beyond. */
    mov.s      $f6, $f23
    mov.s      $f7, $f24
    mov.s      $f8, $f25
    mov.s      $f9, $f26
    mov.s      $f10, $f27
    jal        func_150AA678                        /* Side from vertex 1 to vertex 2. */
     mov.s      $f11, $f28
    bnez       $v0, .Larg_side13                    /* It does not cross a face. */
     nop
    jal        func_150AA9A0
     nop
    j          func_150AB1A0
     nop
.Larg_side13:
    bnez       $t1, .Larg_side23
     and        $t1, $t5, $t6                       /* For the next side: vertices 2 and 3. */
    or         $v1, $t4, $t6
    mov.s      $f6, $f23
    mov.s      $f7, $f24
    mov.s      $f8, $f25
    mov.s      $f9, $f29
    mov.s      $f10, $f30
    jal        func_150AA678                        /* Side from vertex 1 to vertex 3. */
     mov.s      $f11, $f31
    bnez       $v0, .Larg_side23
     nop
    jal        func_150AA9A0
     nop
    j          func_150AB1A0
     nop
.Larg_side23:
    bnez       $t1, .Larg_diagonals
     or         $v1, $t5, $t6
    mov.s      $f6, $f26
    mov.s      $f7, $f27
    mov.s      $f8, $f28
    mov.s      $f9, $f29
    mov.s      $f10, $f30
    jal        func_150AA678                        /* Side from vertex 2 to vertex 3. */
     mov.s      $f11, $f31
    bnez       $v0, .Larg_diagonals
     nop
    jal        func_150AA9A0
     nop
    j          func_150AB1A0
     nop
/* No vertex is in the box and no side crosses it, but the box may still
 * poke through the middle of the triangle. Test where each of the four
 * diagonals of the box meets the triangle's plane.
 */
.Larg_diagonals:
    jal        func_150AA9A0
     nop
    c.ult.s    $f21, $f18                           /* Turn the plane so that normal z is not negative. */
    bc1f       .Larg_plane_ready
     nop
    neg.s      $f19, $f19
    neg.s      $f20, $f20
    neg.s      $f21, $f21
    neg.s      $f22, $f22
.Larg_plane_ready:
    lui        $a2, (ZERO_DIVISOR_STAND_IN >> 16)
    ori        $a2, $a2, (ZERO_DIVISOR_STAND_IN & 0xFFFF)
    lui        $at, %hi(D_800CC238)
    lwc1       $f16, %lo(D_800CC238)($at)           /* hy / hx */
    lui        $at, %hi(D_800CC238 + 0x4)
    lwc1       $f17, %lo(D_800CC238 + 0x4)($at)     /* hz / hx (D_800CC23C). */
    mfc1       $a0, $f20                            /* Keep normal y; $f20 becomes normal y * hy / hx. */
    mul.s      $f20, $f20, $f16
    mfc1       $a1, $f21                            /* Keep normal z; $f21 becomes normal z * hz / hx. */
/* Diagonal through (hx, hy, hz). It meets the plane at x = d / $f3.
 * The multiply after the first add finishes the set-up.
 */
    add.s      $f3, $f19, $f20
    mul.s      $f21, $f21, $f17
    add.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Larg_diag1_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Larg_diag1_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Larg_diag2                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     nop
    beqz       $v0, func_150AB1A0                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, hy, -hz). */
.Larg_diag2:
    add.s      $f3, $f19, $f20
    sub.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Larg_diag2_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Larg_diag2_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Larg_diag3                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f5, $f5
    beqz       $v0, func_150AB1A0                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, -hy, hz). */
.Larg_diag3:
    sub.s      $f3, $f19, $f20
    add.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Larg_diag3_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Larg_diag3_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Larg_diag4                          /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    nop
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f4, $f4
    beqz       $v0, func_150AB1A0                   /* In the triangle: touching. */
     nop
/* Diagonal through (hx, -hy, -hz). */
.Larg_diag4:
    sub.s      $f3, $f19, $f20
    sub.s      $f3, $f3, $f21
    c.eq.s     $f18, $f3
    bc1tl      .Larg_diag4_divide
     mtc1       $a2, $f3                            /* Avoid dividing by zero. */
.Larg_diag4_divide:
    div.s      $f3, $f22, $f3                       /* x where the diagonal meets the plane. */
    abs.s      $f6, $f3
    c.ule.s    $f6, $f0
    bc1f       .Larg_restore_normal                 /* Skip when |x| > hx: beyond the end of the diagonal. */
     nop
    mul.s      $f4, $f3, $f16                       /* y of the meeting point. */
    neg.s      $f4, $f4
    mul.s      $f5, $f3, $f17                       /* z of the meeting point. */
    jal        func_150AA814
     neg.s      $f5, $f5
    beqz       $v0, func_150AB1A0                   /* In the triangle: touching. */
     nop
.Larg_restore_normal:
    mtc1       $a0, $f20                            /* As in func_150AAA20, but no effect: both are reloaded below. */
    mtc1       $a1, $f21
.Larg_apart:
    lwc1       $f20, FRAME_F20($sp)
    lwc1       $f21, FRAME_F21($sp)
    lwc1       $f22, FRAME_F22($sp)
    lwc1       $f23, FRAME_F23($sp)
    lwc1       $f24, FRAME_F24($sp)
    lwc1       $f25, FRAME_F25($sp)
    lwc1       $f26, FRAME_F26($sp)
    lwc1       $f27, FRAME_F27($sp)
    lwc1       $f28, FRAME_F28($sp)
    lwc1       $f29, FRAME_F29($sp)
    lwc1       $f30, FRAME_F30($sp)
    lwc1       $f31, FRAME_F31($sp)
    addiu      $sp, $sp, FRAME_SIZE
    or         $ra, $t7, $zero
    jr         $t7
     addiu      $v0, $zero, 0x1                     /* Apart. */
/* func_150AB1A0: the touching exit of func_150AAD98, entered by its jumps and
 * by its branches on func_150AA814's result. The two moves have no effect:
 * $f20 and $f21 are reloaded from the frame straight after.
 */
.globl func_150AB1A0
func_150AB1A0:
    mtc1       $a0, $f20
    mtc1       $a1, $f21
    lwc1       $f20, FRAME_F20($sp)
    lwc1       $f21, FRAME_F21($sp)
    lwc1       $f22, FRAME_F22($sp)
    lwc1       $f23, FRAME_F23($sp)
    lwc1       $f24, FRAME_F24($sp)
    lwc1       $f25, FRAME_F25($sp)
    lwc1       $f26, FRAME_F26($sp)
    lwc1       $f27, FRAME_F27($sp)
    lwc1       $f28, FRAME_F28($sp)
    lwc1       $f29, FRAME_F29($sp)
    lwc1       $f30, FRAME_F30($sp)
    lwc1       $f31, FRAME_F31($sp)
    addiu      $sp, $sp, FRAME_SIZE
    or         $ra, $t7, $zero
    jr         $t7
     addiu      $v0, $zero, 0x0                     /* Touching. */
.size func_150AAD98, . - func_150AAD98

/* Original alignment. */
    nop
    nop

/* The unit's .rodata, 0x8009F6E0-0x8009F6E4 and padding to 0x8009F6F0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F6E0
D_8009F6E0:
    .float 0.005                                /* 0.005, the margin of the bounding box; func_150AA814 loads it at 0x150AA824. */
.balign 16
