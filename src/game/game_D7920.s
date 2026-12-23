/* US game: code a point against the faces of a box. Maintained source, not
 * generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xAA470:0xAA4D0.
 *
 * func_150AA470: tell which faces of a box a point is beyond. The box is
 * centred on the origin and given by its half sizes.
 *   Called by func_150AA644, func_150AAA20 and func_150AAD98
 *   (src/game/game_D7980.c), which hold these values in the same registers.
 *   It does not follow o32.
 *   Inputs:   $f0, $f1, $f2 = half sizes hx, hy, hz;
 *             $f3, $f4, $f5 = the point's x, y, z.
 *             Each odd register holds a single of its own.
 *   Outputs:  $v0 = one bit per face, 0 when the point is in the box or on its
 *             surface (bits: the FACE_ constants).
 *   Keeps:    everything else, including its inputs. The callers rely on this:
 *             they keep return addresses in $t7-$t9 across the call.
 *   Clobbers: $f13, the floating-point condition bit.
 *
 * Each branch-likely goes to the instruction right after its delay slot, so it
 * only decides whether the ori in the slot runs. Do not reorder these pairs.
 * The two tests differ in form (branch when "x <= hx" is false, branch when
 * "x < -hx" is true). Both comparisons are written so that a NaN sets no bit.
 */
.equ FACE_XP,               0x01            /* x >  hx */
.equ FACE_XN,               0x02            /* x < -hx */
.equ FACE_YP,               0x04            /* y >  hy */
.equ FACE_YN,               0x08            /* y < -hy */
.equ FACE_ZP,               0x10            /* z >  hz */
.equ FACE_ZN,               0x20            /* z < -hz */

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4


.type func_150AA470, @function
.globl func_150AA470
func_150AA470:
    or         $v0, $zero, $zero
    c.ule.s    $f3, $f0                             /* x <= hx? */
    neg.s      $f13, $f0                            /* -hx, for the second test. */
    bc1fl      .Lface_x_negative
     ori        $v0, $v0, FACE_XP                   /* Only when x > hx. */
.Lface_x_negative:
    c.olt.s    $f3, $f13
    bc1tl      .Lface_y_positive
     ori        $v0, $v0, FACE_XN                   /* Only when x < -hx. */
.Lface_y_positive:
    c.ule.s    $f4, $f1                             /* The same for y ... */
    neg.s      $f13, $f1
    bc1fl      .Lface_y_negative
     ori        $v0, $v0, FACE_YP
.Lface_y_negative:
    c.olt.s    $f4, $f13
    bc1tl      .Lface_z_positive
     ori        $v0, $v0, FACE_YN
.Lface_z_positive:
    c.ule.s    $f5, $f2                             /* ... and for z. */
    neg.s      $f13, $f2
    bc1fl      .Lface_z_negative
     ori        $v0, $v0, FACE_ZP
.Lface_z_negative:
    c.olt.s    $f5, $f13
    bc1tl      .Lface_done
     ori        $v0, $v0, FACE_ZN
.Lface_done:
    jr         $ra
     nop
.size func_150AA470, . - func_150AA470
