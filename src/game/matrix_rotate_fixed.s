/* US game: fixed-point rotation matrix from three angles in degrees.
 * Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA7DF0:0xA8050.
 *
 *   func_150A7DF0  build a rotation matrix in the N64 Mtx format
 *
 * With s and c the sine and cosine of angles 1, 2 and 3 the matrix is
 *
 *   c2*c3               c2*s3               -s2      0
 *   s1*s2*c3 - c1*s3    s1*s2*s3 + c1*c3    s1*c2    0
 *   c1*s2*c3 + s1*s3    c1*s2*s3 - s1*c3    c1*c2    0
 *   0                   0                   0        1
 *
 * For row vectors this turns by angle 1 about x, then by angle 2 about y,
 * then by angle 3 about z. func_150A8050 builds the matrix of the same formula
 * in floats, with func_150AD780 and func_150AD78C.
 *
 * Mtx layout: signed 16.16 numbers split in two. Sixteen high halfwords
 * (integer parts) at 0x00, then sixteen low halfwords (fractions) at 0x20;
 * element (row r, column c) is at 2 * (4r + c) in each half, HMrc below.
 *
 * Used from outside:
 *   D_8009F6B0     float 0.017453292 (pi / 180), degrees to radians
 *   func_15047C00  cosine of $f12 in $f0
 *   func_15047D60  sine of $f12 in $f0
 *   Both store $f12 at 0($sp), in their caller's stack.
 *
 * Do not change: the 8 bytes pushed round each call. They give the callee's
 * store at 0($sp) a place of its own; without them it would overwrite the
 * destination pointer pushed just before. Also the delay slots, which pass
 * the angle to each call and store the last element.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

.equ FLOAT_65536,      0x47800000           /* 65536.0: one in 16.16 */

/* Stack frame. */
.equ FRAME,            0x20
.equ SAVED_RA,         0x00
.equ SAVED_F20,        0x04
.equ SAVED_F22,        0x08
.equ SAVED_F24,        0x0C
.equ SAVED_F26,        0x10
.equ SAVED_F28,        0x14
.equ SAVED_F30,        0x18
/* Pushed below the frame. */
.equ DEST_PUSH,        0x08                 /* the destination pointer, at 0($sp) */
.equ CALL_PUSH,        0x08                 /* room for the callee's store at 0($sp) */

/* The two halves of an Mtx. */
.equ MTX_INT,          0x00
.equ MTX_FRAC,         0x20

/* Element offsets within a half. */
.equ HM00,             0x00
.equ HM01,             0x02
.equ HM02,             0x04
.equ HM03,             0x06
.equ HM10,             0x08
.equ HM11,             0x0A
.equ HM12,             0x0C
.equ HM13,             0x0E
.equ HM20,             0x10
.equ HM21,             0x12
.equ HM22,             0x14
.equ HM23,             0x16
.equ HM30,             0x18
.equ HM31,             0x1A
.equ HM32,             0x1C
.equ HM33,             0x1E


/* func_150A7DF0: build a rotation matrix as an Mtx.
 *   Inputs:   $a0 = destination Mtx, 0x40 bytes; $a1, $a2, $a3 = angles 1, 2
 *             and 3 in degrees, as float bits.
 *   Outputs:  the matrix; $a0 is unchanged on return.
 *   Keeps:    $f20, $f22, $f24, $f26, $f28, $f30, $ra (saved in the frame);
 *             $a1-$a3.
 *   Clobbers: $at, $t0, $t2-$t4, $f0, $f2, $f4, $f6, $f8, $f10, $f12, $f14,
 *             $f16, $f18, and what the two callees change besides ($v0, $v1,
 *             $t6, $t7, $t9).
 *   Called from matched C in game_159940.c as (matrix, angle 1, angle 2,
 *   angle 3).
 */
.type func_150A7DF0, @function
.globl func_150A7DF0
func_150A7DF0:
    addiu      $sp, $sp, -FRAME
    sw         $ra, SAVED_RA($sp)
    swc1       $f20, SAVED_F20($sp)
    swc1       $f22, SAVED_F22($sp)
    swc1       $f24, SAVED_F24($sp)
    swc1       $f26, SAVED_F26($sp)
    swc1       $f28, SAVED_F28($sp)
    swc1       $f30, SAVED_F30($sp)
    lui        $at, %hi(D_8009F6B0)
    lwc1       $f30, %lo(D_8009F6B0)($at)           /* Degrees to radians. */
    mtc1       $a1, $f24                            /* Angle 1. */
    addiu      $sp, $sp, -DEST_PUSH
    mtc1       $a2, $f26                            /* Angle 2. */
    sw         $a0, 0x0($sp)                        /* Destination, kept over the calls. */
    mtc1       $a3, $f28                            /* Angle 3. */
    mul.s      $f24, $f24, $f30                     /* Angle 1 in radians. */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047C00
     mov.s      $f12, $f24
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f20, $f0                            /* c1 */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047D60
     mov.s      $f12, $f24
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f22, $f0                            /* s1 */
    mul.s      $f26, $f26, $f30                     /* Angle 2 in radians. */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047C00
     mov.s      $f12, $f26
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f24, $f0                            /* c2, over angle 1. */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047D60
     mov.s      $f12, $f26
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f26, $f0                            /* s2, over angle 2. */
    mul.s      $f30, $f28, $f30                     /* Angle 3 in radians, over the factor. */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047C00
     mov.s      $f12, $f30
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f28, $f0                            /* c3, over angle 3 in degrees. */
    addiu      $sp, $sp, -CALL_PUSH
    jal        func_15047D60
     mov.s      $f12, $f30
    addiu      $sp, $sp, CALL_PUSH
    mov.s      $f30, $f0                            /* s3, over angle 3 in radians. */
    lw         $a0, 0x0($sp)                        /* Destination again. */
    addiu      $sp, $sp, DEST_PUSH
/* The nine products as floats, mixed with the stores of the constant zeros.
 * Now $f20 = c1, $f22 = s1, $f24 = c2, $f26 = s2, $f28 = c3, $f30 = s3.
 */
    mul.s      $f0, $f24, $f28                      /* (0,0) = c2*c3 */
    neg.s      $f4, $f26                            /* (0,2) = -s2 */
    mul.s      $f2, $f24, $f30                      /* (0,1) = c2*s3 */
    sh         $zero, MTX_INT+HM03($a0)
    mul.s      $f18, $f22, $f26                     /* s1*s2 */
    sh         $zero, MTX_INT+HM13($a0)
    mul.s      $f6, $f18, $f28                      /* s1*s2*c3 */
    sh         $zero, MTX_INT+HM23($a0)
    mul.s      $f8, $f20, $f30                      /* c1*s3 */
    sh         $zero, MTX_INT+HM30($a0)
    sub.s      $f6, $f6, $f8                        /* (1,0) = s1*s2*c3 - c1*s3 */
    mul.s      $f8, $f18, $f30                      /* s1*s2*s3 */
    sh         $zero, MTX_INT+HM31($a0)
    mul.s      $f10, $f20, $f28                     /* c1*c3 */
    sh         $zero, MTX_INT+HM32($a0)
    add.s      $f8, $f8, $f10                       /* (1,1) = s1*s2*s3 + c1*c3 */
    mul.s      $f10, $f22, $f24                     /* (1,2) = s1*c2 */
    sh         $zero, MTX_FRAC+HM03($a0)
    mul.s      $f26, $f20, $f26                     /* c1*s2, over s2. */
    sh         $zero, MTX_FRAC+HM13($a0)
    mul.s      $f12, $f26, $f28                     /* c1*s2*c3 */
    sh         $zero, MTX_FRAC+HM23($a0)
    mul.s      $f14, $f22, $f30                     /* s1*s3 */
    sh         $zero, MTX_FRAC+HM30($a0)
    add.s      $f12, $f12, $f14                     /* (2,0) = c1*s2*c3 + s1*s3 */
    mul.s      $f14, $f26, $f30                     /* c1*s2*s3 */
    sh         $zero, MTX_FRAC+HM31($a0)
    mul.s      $f16, $f22, $f28                     /* s1*c3 */
    sh         $zero, MTX_FRAC+HM32($a0)
    sub.s      $f14, $f14, $f16                     /* (2,1) = c1*s2*s3 - s1*c3 */
    sh         $zero, MTX_FRAC+HM33($a0)
    mul.s      $f16, $f20, $f24                     /* (2,2) = c1*c2 */
/* Convert the nine to 16.16, in row order. Each is scaled, cut to an integer
 * (trunc.w.s, towards zero), stored as a fraction, shifted down and stored as
 * an integer part. The steps of neighbours overlap; $t2, $t3 and $t4 take turns.
 */
    lui        $at, (FLOAT_65536 >> 16)
    mtc1       $at, $f30                            /* Scale factor, over s3. */
    addiu      $t0, $zero, 0x1                      /* Integer part of (3,3). */
    mul.s      $f0, $f0, $f30
    trunc.w.s  $f0, $f0
    sh         $zero, MTX_INT+HM30($a0)             /* Stored a second time, as in the original. */
    mfc1       $t2, $f0
    mul.s      $f2, $f2, $f30
    sh         $t2, MTX_FRAC+HM00($a0)              /* Low halfword: the fraction. */
    trunc.w.s  $f2, $f2
    srl        $t2, $t2, 16                         /* High halfword: the integer part, sign included. */
    mfc1       $t3, $f2
    sh         $t2, MTX_INT+HM00($a0)
    mul.s      $f4, $f4, $f30
    sh         $t3, MTX_FRAC+HM01($a0)
    trunc.w.s  $f4, $f4
    srl        $t3, $t3, 16
    mfc1       $t4, $f4
    sh         $t3, MTX_INT+HM01($a0)
    mul.s      $f6, $f6, $f30
    sh         $t4, MTX_FRAC+HM02($a0)
    trunc.w.s  $f6, $f6
    srl        $t4, $t4, 16
    mfc1       $t2, $f6
    sh         $t4, MTX_INT+HM02($a0)
    mul.s      $f8, $f8, $f30
    sh         $t2, MTX_FRAC+HM10($a0)
    trunc.w.s  $f8, $f8
    srl        $t2, $t2, 16
    mfc1       $t3, $f8
    sh         $t2, MTX_INT+HM10($a0)
    mul.s      $f10, $f10, $f30
    sh         $t3, MTX_FRAC+HM11($a0)
    trunc.w.s  $f10, $f10
    srl        $t3, $t3, 16
    mfc1       $t4, $f10
    sh         $t3, MTX_INT+HM11($a0)
    mul.s      $f12, $f12, $f30
    sh         $t4, MTX_FRAC+HM12($a0)
    trunc.w.s  $f12, $f12
    srl        $t4, $t4, 16
    mfc1       $t2, $f12
    sh         $t4, MTX_INT+HM12($a0)
    mul.s      $f14, $f14, $f30
    sh         $t2, MTX_FRAC+HM20($a0)
    trunc.w.s  $f14, $f14
    srl        $t2, $t2, 16
    mfc1       $t3, $f14
    sh         $t2, MTX_INT+HM20($a0)
    mul.s      $f16, $f16, $f30
    sh         $t3, MTX_FRAC+HM21($a0)
    trunc.w.s  $f16, $f16
    srl        $t3, $t3, 16
    mfc1       $t4, $f16
    sh         $t3, MTX_INT+HM21($a0)
    sh         $t4, MTX_FRAC+HM22($a0)
    srl        $t4, $t4, 16
    sh         $t4, MTX_INT+HM22($a0)
    lw         $ra, SAVED_RA($sp)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f22, SAVED_F22($sp)
    lwc1       $f24, SAVED_F24($sp)
    lwc1       $f26, SAVED_F26($sp)
    lwc1       $f28, SAVED_F28($sp)
    lwc1       $f30, SAVED_F30($sp)
    addiu      $sp, $sp, FRAME
    jr         $ra
     sh         $t0, MTX_INT+HM33($a0)              /* (3,3) = 1: the fraction was cleared above. */
.size func_150A7DF0, . - func_150A7DF0

/* Original alignment. */
    nop
    nop

/* The unit's .rodata, 0x8009F6B0-0x8009F6B4 and padding to 0x8009F6C0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F6B0
D_8009F6B0:
    .float 0.017453292                          /* pi/180, degrees to radians; func_150A7DF0 loads it at 0x150A7E14. */
.balign 16
