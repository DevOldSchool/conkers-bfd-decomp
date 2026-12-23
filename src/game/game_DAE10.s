/* US game: approximate distance in a plane. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xAD960:0xAD9A0.
 *
 * func_150AD960: approximate distance between two points of a plane.
 *   Called from C as s32 func_150AD960(s32 x0, s32 z0, s32 x1, s32 z1); most
 *   callers pass x and z coordinates and use the result as a distance.
 *   Inputs:   $a0, $a1 = first point; $a2, $a3 = second point.
 *   Outputs:  $v0 = |dx| + |dz| - min / 2, where min is the smaller of the two
 *             and the half is rounded down. This is max + min / 2, rounded up.
 *   Clobbers: $at, $a2, $a3 (left as |dx| and |dz|), $t0.
 *   Every add, sub and neg here is a trapping one, as in the original.
 *
 * func_150AD9A0 (src/game/game_DAE50.c) is the counterpart for three
 * components, with other weights.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150AD960, @function
.globl func_150AD960
func_150AD960:
    sub        $a2, $a2, $a0                        /* dx. */
    bgez       $a2, .Lplane_dx_positive
     sub        $a3, $a3, $a1                       /* dz; runs on both paths. */
    neg        $a2, $a2
.Lplane_dx_positive:
    bltzl      $a3, .Lplane_compare
     neg        $a3, $a3                            /* Only when dz is negative. */
.Lplane_compare:
    slt        $at, $a3, $a2
    beqz       $at, .Lplane_dx_smaller              /* |dx| is the smaller, or they are equal. */
     add        $v0, $a2, $a3                       /* The sum; runs on both paths. */
    j          func_150AD990
     sra        $t0, $a3, 1                         /* Half of |dz|, the smaller. */
.Lplane_dx_smaller:
    sra        $t0, $a2, 1                          /* Half of |dx|. */
/* The shared end: take off half of the smaller difference. No entry from outside
 * this unit was found.
 */
.globl func_150AD990
func_150AD990:
    jr         $ra
     sub        $v0, $v0, $t0
.size func_150AD960, . - func_150AD960

/* Original alignment. */
    nop
    nop
