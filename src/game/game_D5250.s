/* US game: write a translation matrix. Maintained source,
 * not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_float_leaf_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * Recorded as original assembly, likely rather than proven: no accepted marker shows
 * who wrote this routine. The first note above gives the reasons and the limits.
 *
 * One routine, ROM-relative 0xA7DA0:0xA7DF0.
 *
 * The matrix is 4 x 4 floats, 64 bytes, row by row. A translation is in the
 * last row.
 *
 * func_150A7DA0: write the matrix that moves by (x, y, z).
 *   Called from C as void func_150A7DA0(void *, f32, f32, f32).
 *   Inputs:   $a0 = matrix, 4-byte aligned;
 *             $a1, $a2, $a3 = x, y, z as float bits, the registers o32 gives
 *             to those parameters.
 *   Outputs:  the 64 bytes at $a0. $v0 is not set.
 *   Clobbers: $at, $f4.
 *
 * func_150A7BC0 (src/game/game_D5070.s) has the same form, without the translation.
 */
.equ ONE_FLOAT,             0x3F800000      /* 1.0f */
.equ MTX_XX,                0x00            /* row 0 */
.equ MTX_XY,                0x04
.equ MTX_XZ,                0x08
.equ MTX_XW,                0x0C
.equ MTX_YX,                0x10            /* row 1 */
.equ MTX_YY,                0x14
.equ MTX_YZ,                0x18
.equ MTX_YW,                0x1C
.equ MTX_ZX,                0x20            /* row 2 */
.equ MTX_ZY,                0x24
.equ MTX_ZZ,                0x28
.equ MTX_ZW,                0x2C
.equ MTX_TX,                0x30            /* row 3: the translation */
.equ MTX_TY,                0x34
.equ MTX_TZ,                0x38
.equ MTX_WW,                0x3C

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150A7DA0, @function
.globl func_150A7DA0
func_150A7DA0:
    lui        $at, (ONE_FLOAT >> 16)
    mtc1       $at, $f4                             /* 1.0, for the four diagonal elements. */
    sw         $zero, MTX_XY($a0)                   /* The zeros are written as integer words. */
    swc1       $f4, MTX_XX($a0)
    sw         $zero, MTX_XZ($a0)
    sw         $zero, MTX_XW($a0)
    sw         $zero, MTX_YX($a0)
    swc1       $f4, MTX_YY($a0)
    sw         $zero, MTX_YZ($a0)
    sw         $zero, MTX_YW($a0)
    sw         $zero, MTX_ZX($a0)
    sw         $zero, MTX_ZY($a0)
    swc1       $f4, MTX_ZZ($a0)
    sw         $zero, MTX_ZW($a0)
    sw         $a1, MTX_TX($a0)                     /* x, y and z, stored as they arrive. */
    sw         $a2, MTX_TY($a0)
    sw         $a3, MTX_TZ($a0)
    jr         $ra
     swc1       $f4, MTX_WW($a0)
.size func_150A7DA0, . - func_150A7DA0

/* Original alignment. */
    nop
