/* US game: cross product of two vectors. Maintained source,
 * not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_float_leaf_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * Recorded as original assembly, likely rather than proven: no accepted marker shows
 * who wrote this routine. The first note above gives the reasons and the limits.
 *
 * One routine, ROM-relative 0xAD8B0:0xAD900.
 *
 * A vector is three floats: x, y, z.
 *
 * func_150AD8B0: out = a x b.
 *   Called from C as void func_150AD8B0(f32 *a, f32 *b, f32 *out).
 *   Inputs:   $a0 = a, $a1 = b, $a2 = out.
 *   Outputs:  the 12 bytes at $a2. $v0 and $f0 return nothing.
 *   Clobbers: $f0, $f2, $f4, $f6, $f8, $f10, $f12, $f14, $f16, $f18.
 *
 *     out.x = a.y * b.z - a.z * b.y
 *     out.y = a.z * b.x - a.x * b.z
 *     out.z = a.x * b.y - a.y * b.x
 *
 * out may be the same vector as a or b: all six inputs are loaded before the
 * first store. The components are stored in the order z, x, y, and the lines
 * for x lie between those for z and y. This is the ROM's order and is kept.
 */
.equ VEC_X,                 0x0
.equ VEC_Y,                 0x4
.equ VEC_Z,                 0x8

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150AD8B0, @function
.globl func_150AD8B0
func_150AD8B0:
    lwc1       $f0, VEC_X($a0)                      /* a.x */
    lwc1       $f2, VEC_Y($a0)                      /* a.y */
    lwc1       $f4, VEC_X($a1)                      /* b.x */
    lwc1       $f6, VEC_Y($a1)                      /* b.y */
    mul.s      $f16, $f2, $f4                       /* a.y * b.x */
    lwc1       $f8, VEC_Z($a1)                      /* b.z */
    mul.s      $f18, $f0, $f6                       /* a.x * b.y */
    lwc1       $f10, VEC_Z($a0)                     /* a.z, the last load. */
    mul.s      $f12, $f2, $f8                       /* a.y * b.z */
    sub.s      $f16, $f18, $f16                     /* z = a.x * b.y - a.y * b.x */
    mul.s      $f14, $f10, $f6                      /* a.z * b.y */
    swc1       $f16, VEC_Z($a2)                     /* Store z; $f16 is used again below. */
    mul.s      $f16, $f10, $f4                      /* a.z * b.x */
    sub.s      $f12, $f12, $f14                     /* x = a.y * b.z - a.z * b.y */
    mul.s      $f18, $f0, $f8                       /* a.x * b.z */
    swc1       $f12, VEC_X($a2)
    sub.s      $f16, $f16, $f18                     /* y = a.z * b.x - a.x * b.z */
    jr         $ra
     swc1       $f16, VEC_Y($a2)
.size func_150AD8B0, . - func_150AD8B0

/* Original alignment. */
    nop
