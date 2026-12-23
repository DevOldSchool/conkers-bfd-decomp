/* US game: write a fixed-point identity matrix. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA7B80:0xA7BC0.
 *
 * The matrix is the N64 fixed-point layout: 64 bytes, first the sixteen
 * integer halves (signed halfwords, row by row), then the sixteen fraction
 * halves in the same order. An element is integer + fraction / 65536.
 *
 * func_150A7B80: write the identity matrix.
 *   Called from C as void func_150A7B80(void *matrix).
 *   Inputs:   $a0 = matrix, 8-byte aligned (it is cleared with sd).
 *   Outputs:  the 64 bytes at $a0. $v0 is not set.
 *   Keeps:    $a0 and every other register except $t0.
 *   Clobbers: $t0.
 */
.equ MTX_XX_INT,            0x00            /* diagonal, integer halves */
.equ MTX_YY_INT,            0x0A
.equ MTX_ZZ_INT,            0x14
.equ MTX_WW_INT,            0x1E

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150A7B80, @function
.globl func_150A7B80
func_150A7B80:
    addiu      $t0, $zero, 0x1
    sd         $zero, 0x0($a0)                      /* Clear all 64 bytes. */
    sd         $zero, 0x8($a0)
    sd         $zero, 0x10($a0)
    sd         $zero, 0x18($a0)
    sd         $zero, 0x20($a0)
    sd         $zero, 0x28($a0)
    sd         $zero, 0x30($a0)
    sd         $zero, 0x38($a0)
    sh         $t0, MTX_XX_INT($a0)                 /* Ones on the diagonal; every fraction half stays 0. */
    sh         $t0, MTX_YY_INT($a0)
    sh         $t0, MTX_ZZ_INT($a0)
    jr         $ra
     sh         $t0, MTX_WW_INT($a0)
.size func_150A7B80, . - func_150A7B80

/* Original alignment. */
    nop
    nop
