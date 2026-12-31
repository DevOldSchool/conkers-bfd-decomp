/* US game: dot product and length of vectors. Maintained source,
 * not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_float_leaf_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * Recorded as original assembly, likely rather than proven: no accepted marker shows
 * who wrote these routines. The first note above gives the reasons and the limits.
 *
 * func_150AD930 is also the output of one C form through GCC 2.7.2 and IDO's
 * assembler at different -mips levels. The evidence note says why that is not
 * a match.
 *
 * Two routines, ROM-relative 0xAD900:0xAD960:
 *
 *   func_150AD900  dot product
 *   func_150AD930  length
 *
 * A vector is three floats: x, y, z.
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



/* func_150AD900: dot product.
 *   Most C callers declare it f32 func_150AD900(f32 *a, f32 *b).
 *   Inputs:   $a0 = a, $a1 = b.
 *   Outputs:  $f0 = (a.x * b.x + a.y * b.y) + a.z * b.z, added in this order.
 *   Clobbers: $f2, $f4, $f6, $f8, $f10.
 */
.type func_150AD900, @function
.globl func_150AD900
func_150AD900:
    lwc1       $f0, VEC_X($a0)                      /* a.x */
    lwc1       $f2, VEC_X($a1)                      /* b.x */
    lwc1       $f4, VEC_Y($a0)                      /* a.y */
    mul.s      $f0, $f0, $f2                        /* a.x * b.x */
    lwc1       $f6, VEC_Y($a1)                      /* b.y */
    lwc1       $f8, VEC_Z($a0)                      /* a.z */
    mul.s      $f4, $f4, $f6                        /* a.y * b.y */
    lwc1       $f10, VEC_Z($a1)                     /* b.z */
    add.s      $f0, $f0, $f4                        /* x and y parts. */
    mul.s      $f8, $f8, $f10                       /* a.z * b.z */
    jr         $ra
     add.s      $f0, $f0, $f8                       /* Plus the z part. */
.size func_150AD900, . - func_150AD900

/* func_150AD930: length of a vector.
 *   Most C callers declare it f32 func_150AD930(void *).
 *   Inputs:   $a0 = vector.
 *   Outputs:  $f0 = the square root of (x * x + y * y) + z * z, added in this
 *             order.
 *   Clobbers: $f2, $f4.
 */
.type func_150AD930, @function
.globl func_150AD930
func_150AD930:
    lwc1       $f0, VEC_X($a0)                      /* x */
    lwc1       $f2, VEC_Y($a0)                      /* y */
    mul.s      $f0, $f0, $f0                        /* x * x */
    lwc1       $f4, VEC_Z($a0)                      /* z */
    mul.s      $f2, $f2, $f2                        /* y * y */
    nop                                             /* Keeps the two multiplies apart. */
    mul.s      $f4, $f4, $f4                        /* z * z */
    add.s      $f0, $f0, $f2
    add.s      $f0, $f0, $f4                        /* The squared length. */
    jr         $ra
     sqrt.s     $f0, $f0
.size func_150AD930, . - func_150AD930

/* Original alignment. */
    nop
