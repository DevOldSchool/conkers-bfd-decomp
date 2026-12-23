/* US game: convert a float matrix to the N64 fixed-point matrix format.
 * Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *           docs/evidence/matching/particle_callback_storage_matching.md
 *
 * One routine, ROM-relative 0xA7790:0xA7960.
 *
 *   func_150A7790  4x4 floats -> 4x4 signed 16.16 numbers in Mtx layout
 *
 * Matrix layouts, row r, column c:
 *   float matrix  sixteen floats, element (r,c) at 4 * (4r + c): FMrc below
 *   Mtx           sixteen high halfwords (integer parts) at 0x00, then
 *                 sixteen low halfwords (fractions) at 0x20; element (r,c)
 *                 is at 2 * (4r + c) in each half: HMrc below
 *
 * Do not change: cvt.w.s rounds by the mode in the FPU control register,
 * which this routine does not set. A C cast to integer (trunc.w.s)
 * can give other values. The delay slot at the end holds the last store.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

.equ FLOAT_65536,      0x47800000           /* 65536.0: one in 16.16 */

/* The two halves of an Mtx. */
.equ MTX_INT,          0x00
.equ MTX_FRAC,         0x20

/* Element offsets within a half of an Mtx. */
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

/* Element offsets in a float matrix. */
.equ FM00,             0x00
.equ FM01,             0x04
.equ FM02,             0x08
.equ FM03,             0x0C
.equ FM10,             0x10
.equ FM11,             0x14
.equ FM12,             0x18
.equ FM13,             0x1C
.equ FM20,             0x20
.equ FM21,             0x24
.equ FM22,             0x28
.equ FM23,             0x2C
.equ FM30,             0x30
.equ FM31,             0x34
.equ FM32,             0x38
.equ FM33,             0x3C


/* func_150A7790: write a float matrix as an Mtx.
 *   Inputs:   $a0 = source, sixteen floats; $a1 = destination Mtx, 0x40 bytes.
 *   Outputs:  none in registers.
 *   Keeps:    $a0, $a1 and every register not listed below. No stack use.
 *   Clobbers: $at, $t0, $t1, $f2, $f4, $f18.
 *   Source and destination must not be the same matrix: the fraction of the
 *   first element is stored over element (2,0) before that is read.
 *   Values outside the signed 16.16 range are not checked.
 *   Called from matched C, for example game_5D2C0.c, as (matrix, destination).
 *
 *   The body is unrolled: eight steps of two elements each. The $f2/$t0 and
 *   $f4/$t1 halves of a step overlap; each element is scaled, converted,
 *   stored as a fraction, shifted down and stored as an integer part.
 */
.type func_150A7790, @function
.globl func_150A7790
func_150A7790:
    lui        $at, (FLOAT_65536 >> 16)
    mtc1       $at, $f18                            /* Scale factor, kept for the whole routine. */
/* Row 0. */
    lwc1       $f2, FM00($a0)
    mul.s      $f2, $f2, $f18                       /* To 16.16. */
    lwc1       $f4, FM01($a0)
    cvt.w.s    $f2, $f2                             /* Rounds by the current FPU mode. */
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM00($a1)              /* Low halfword: the fraction. */
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16                         /* High halfword: the integer part, sign included. */
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM00($a1)
    sh         $t1, MTX_FRAC+HM01($a1)              /* Second element of the pair, same steps. */
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM01($a1)
    lwc1       $f2, FM02($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM03($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM02($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM02($a1)
    sh         $t1, MTX_FRAC+HM03($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM03($a1)
/* Row 1. */
    lwc1       $f2, FM10($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM11($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM10($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM10($a1)
    sh         $t1, MTX_FRAC+HM11($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM11($a1)
    lwc1       $f2, FM12($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM13($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM12($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM12($a1)
    sh         $t1, MTX_FRAC+HM13($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM13($a1)
/* Row 2. */
    lwc1       $f2, FM20($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM21($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM20($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM20($a1)
    sh         $t1, MTX_FRAC+HM21($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM21($a1)
    lwc1       $f2, FM22($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM23($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM22($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM22($a1)
    sh         $t1, MTX_FRAC+HM23($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM23($a1)
/* Row 3. */
    lwc1       $f2, FM30($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM31($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM30($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM30($a1)
    sh         $t1, MTX_FRAC+HM31($a1)
    srl        $t1, $t1, 16
    sh         $t1, MTX_INT+HM31($a1)
    lwc1       $f2, FM32($a0)
    mul.s      $f2, $f2, $f18
    lwc1       $f4, FM33($a0)
    cvt.w.s    $f2, $f2
    mfc1       $t0, $f2
    mul.s      $f4, $f4, $f18
    sh         $t0, MTX_FRAC+HM32($a1)
    cvt.w.s    $f4, $f4
    srl        $t0, $t0, 16
    mfc1       $t1, $f4
    sh         $t0, MTX_INT+HM32($a1)
    sh         $t1, MTX_FRAC+HM33($a1)
    srl        $t1, $t1, 16
    jr         $ra
     sh         $t1, MTX_INT+HM33($a1)              /* Integer part of (3,3), the last store. */
.size func_150A7790, . - func_150A7790

/* Original alignment. */
    nop
