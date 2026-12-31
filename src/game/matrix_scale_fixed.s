/* US game: build a fixed-point scale matrix. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA7C10:0xA7CB0.
 *
 * The matrix is the N64 fixed-point layout: 64 bytes, first the sixteen
 * integer halves (signed halfwords, row by row), then the sixteen fraction
 * halves in the same order. An element is integer + fraction / 65536.
 *
 * func_150A7C10: write the matrix that scales by (x, y, z).
 *   Inputs:   $a0 = matrix, 8-byte aligned (it is cleared with sd);
 *             $a1, $a2, $a3 = x, y, z as float bits.
 *             These are the registers o32 gives to f(void *, f32, f32, f32).
 *             No caller was found in the repository.
 *   Outputs:  the 64 bytes at $a0. $v0 is not set.
 *   Clobbers: $at, $a1-$a3, $t0-$t3, $f0, $f2.
 *   The scales are truncated towards zero to 1/65536 and are not checked for
 *   range.
 *
 * func_150A7D00 (src/game/game_D51B0.c) has the same form, for a translation.
 * The clearing stores are interleaved with the conversions, so the order of
 * the lines is the original's and is kept.
 */
.equ MTX_XX_INT,            0x00            /* diagonal, integer halves */
.equ MTX_YY_INT,            0x0A
.equ MTX_ZZ_INT,            0x14
.equ MTX_WW_INT,            0x1E
.equ MTX_XX_FRAC,           0x20            /* diagonal, fraction halves */
.equ MTX_YY_FRAC,           0x2A
.equ MTX_ZZ_FRAC,           0x34

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150A7C10, @function
.globl func_150A7C10
func_150A7C10:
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
/* Ones on the diagonal. The first three are overwritten by the scales below;
 * only the last one stays.
 */
    sh         $t0, MTX_XX_INT($a0)
    mul.s      $f0, $f0, $f2
    sh         $t0, MTX_YY_INT($a0)
    trunc.w.s  $f0, $f0
    sh         $t0, MTX_ZZ_INT($a0)
    mfc1       $a3, $f0                             /* z in 16.16. */
    sh         $t0, MTX_WW_INT($a0)
    srl        $t3, $a3, 16                         /* Its integer half. */
    sh         $t1, MTX_XX_INT($a0)                 /* Integer halves of the scales. */
    sh         $t2, MTX_YY_INT($a0)
    sh         $t3, MTX_ZZ_INT($a0)
    sh         $a1, MTX_XX_FRAC($a0)                /* Fraction halves. */
    sh         $a2, MTX_YY_FRAC($a0)
    jr         $ra
     sh         $a3, MTX_ZZ_FRAC($a0)
.size func_150A7C10, . - func_150A7C10

/* Original alignment. */
    nop
    nop
    nop
