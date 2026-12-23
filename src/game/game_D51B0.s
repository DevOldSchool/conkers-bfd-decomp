/* US game: build a fixed-point translation matrix. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA7D00:0xA7DA0.
 *
 * The matrix is the N64 fixed-point layout: 64 bytes, first the sixteen
 * integer halves (signed halfwords, row by row), then the sixteen fraction
 * halves in the same order. An element is integer + fraction / 65536.
 *
 * func_150A7D00: write the matrix that moves by (x, y, z): the identity with
 * x, y and z in the first three elements of its last row.
 *   Called from C as void func_150A7D00(void *matrix, f32 x, f32 y, f32 z);
 *   some of the callers put the matrix in a display list right after.
 *   Inputs:   $a0 = matrix, 8-byte aligned (it is cleared with sd);
 *             $a1, $a2, $a3 = x, y, z as float bits.
 *   Outputs:  the 64 bytes at $a0. $v0 is not set.
 *   Clobbers: $at, $a1-$a3, $t0-$t3, $f0, $f2.
 *   The offsets are truncated towards zero to 1/65536 and are not checked for
 *   range.
 *
 * func_150A7C10 (src/game/game_D50C0.c) has the same form, for a scale.
 * The clearing stores are interleaved with the conversions, so the order of
 * the lines is the original's and is kept.
 */
.equ MTX_XX_INT,            0x00            /* diagonal, integer halves */
.equ MTX_YY_INT,            0x0A
.equ MTX_ZZ_INT,            0x14
.equ MTX_WW_INT,            0x1E
.equ MTX_MOVE_X_INT,        0x18            /* last row, integer halves */
.equ MTX_MOVE_Y_INT,        0x1A
.equ MTX_MOVE_Z_INT,        0x1C
.equ MTX_MOVE_X_FRAC,       0x38            /* last row, fraction halves */
.equ MTX_MOVE_Y_FRAC,       0x3A
.equ MTX_MOVE_Z_FRAC,       0x3C

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150A7D00, @function
.globl func_150A7D00
func_150A7D00:
    addiu      $t0, $zero, 0x1
    lui        $at, (0x47800000 >> 16)              /* 65536.0f. */
    mtc1       $at, $f2
    mtc1       $a1, $f0
    sd         $zero, 0x0($a0)                      /* Clear the matrix, 8 bytes per sd, in the lines below. */
    mul.s      $f0, $f0, $f2                        /* x * 65536. */
    sd         $zero, 0x8($a0)
    trunc.w.s  $f0, $f0
    sd         $zero, 0x10($a0)
    mfc1       $a1, $f0                             /* x in 16.16 fixed point. */
    sd         $zero, 0x18($a0)
    srl        $t1, $a1, 16                         /* Its integer half. */
    mtc1       $a2, $f0
    sd         $zero, 0x20($a0)
    mul.s      $f0, $f0, $f2
    sd         $zero, 0x28($a0)
    trunc.w.s  $f0, $f0
    sd         $zero, 0x30($a0)
    mfc1       $a2, $f0                             /* y in 16.16. */
    sd         $zero, 0x38($a0)
    srl        $t2, $a2, 16                         /* Its integer half. */
    mtc1       $a3, $f0
    sh         $t0, MTX_XX_INT($a0)                 /* Ones on the diagonal. */
    mul.s      $f0, $f0, $f2
    sh         $t0, MTX_YY_INT($a0)
    trunc.w.s  $f0, $f0
    sh         $t0, MTX_ZZ_INT($a0)
    mfc1       $a3, $f0                             /* z in 16.16. */
    sh         $t0, MTX_WW_INT($a0)
    srl        $t3, $a3, 16                         /* Its integer half. */
    sh         $t1, MTX_MOVE_X_INT($a0)             /* Integer halves of the offsets. */
    sh         $t2, MTX_MOVE_Y_INT($a0)
    sh         $t3, MTX_MOVE_Z_INT($a0)
    sh         $a1, MTX_MOVE_X_FRAC($a0)            /* Fraction halves. */
    sh         $a2, MTX_MOVE_Y_FRAC($a0)
    jr         $ra
     sh         $a3, MTX_MOVE_Z_FRAC($a0)
.size func_150A7D00, . - func_150A7D00

/* Original alignment. */
    nop
    nop
    nop
