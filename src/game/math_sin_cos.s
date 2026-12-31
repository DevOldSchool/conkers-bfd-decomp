/* US game: cosine and sine. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * ROM-relative 0xAD780:0xAD8B0, two routines in one run of code:
 *
 *   func_150AD780  cosine: add pi/2 and fall into func_150AD78C
 *   func_150AD78C  sine of an angle in radians
 *
 * Matched C declares both as f32 (f32) and stores the results in fields named
 * for the cosine and sine. Hand-written callers (func_150A44F0, func_150A8050,
 * func_150A9B0C) call them too; func_150A44F0 and func_150A9B0C keep $f4 live
 * across the call.
 *
 * Constants (values as in the ROM):
 *   D_8009F710  1.5707964     pi/2
 *   D_8009F714  2.6057805e-6  \
 *   D_8009F718  -1.980960e-4   | coefficients of x^9, x^7, x^5 and x^3
 *   D_8009F71C  8.3330665e-3   |
 *   D_8009F720  -0.16666660   /
 *   D_8009F724  0.31830987    1/pi
 *   D_8009F728  3.1415927     pi as a float
 *   D_8009F72C  3.1786509e-8  second, small part of the reduction by pi; it moves
 *                             the total away from pi (see below)
 *   D_8009F730-D_8009F73C     the four coefficients again, same values
 *
 * Do not change: func_150AD780 has no return and must stay directly in front
 * of func_150AD78C. The delay slots, two of them branch-likely, and the
 * nops between two multiplies are the original's.
 */
/* Bits 22-30 of the float: the exponent and the top fraction bit, no sign. */
.equ SIZE_SHIFT,            22
.equ SIZE_MASK,             0x1FF
.equ SIZE_1_5,              0xFF            /* |x| >= 1.5 */
.equ SIZE_TINY,             0xE6            /* |x| < 2^-12 below this */
.equ SIZE_HUGE,             0x136           /* |x| >= 2^28 */

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4





/* func_150AD780: cosine, as the sine of x + pi/2.
 *   Called from C as f32 func_150AD780(f32 x).
 *   Inputs:   $f12 = angle in radians.
 *   Outputs:  $f0 = cosine.
 *   Clobbers: $f10 and $f12 here, then as func_150AD78C.
 *   Has no return: falls through into func_150AD78C.
 */
.type func_150AD780, @function
.globl func_150AD780
func_150AD780:
    lui        $at, %hi(D_8009F710)
    lwc1       $f10, %lo(D_8009F710)($at)           /* pi/2. */
    add.s      $f12, $f12, $f10
.size func_150AD780, . - func_150AD780

/* func_150AD78C: sine.
 *   Called from C as f32 func_150AD78C(f32 x); func_150AD780 falls in here.
 *   Inputs:   $f12 = angle in radians.
 *   Outputs:  $f0 = sine: x itself when |x| < 2^-12, 0 when |x| >= 2^28 (also
 *             for an infinity or a NaN), else a polynomial of degree 9.
 *   Clobbers: $at, $t0, $t1, $f10, $f12, $f16, $f18. Below 1.5, $t1 and
 *             $f12 are kept.
 */
.type func_150AD78C, @function
.globl func_150AD78C
func_150AD78C:
    mfc1       $t0, $f12
    sra        $t0, $t0, SIZE_SHIFT
    andi       $t0, $t0, SIZE_MASK                  /* Order of magnitude of x, as an integer. */
    slti       $at, $t0, SIZE_1_5
    beqz       $at, .Lsine_reduce                   /* |x| >= 1.5: bring it into range first. */
     nop
    slti       $at, $t0, SIZE_TINY
    bnez       $at, func_150AD89C                   /* Tiny: return x. */
     mov.s      $f0, $f12                           /* Runs on both paths; replaced below when x is not tiny. */
    mul.s      $f16, $f12, $f12                     /* x^2. */
    lui        $at, %hi(D_8009F714)
    lwc1       $f18, %lo(D_8009F714)($at)           /* Coefficient of x^9. */
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F718)
    lwc1       $f10, %lo(D_8009F718)($at)           /* Coefficient of x^7. */
    add.s      $f18, $f10, $f18
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F71C)
    lwc1       $f10, %lo(D_8009F71C)($at)           /* Coefficient of x^5. */
    add.s      $f18, $f10, $f18
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F720)
    lwc1       $f10, %lo(D_8009F720)($at)           /* Coefficient of x^3. */
    add.s      $f18, $f10, $f18
    mul.s      $f10, $f16, $f12                     /* x^3. */
    nop
    mul.s      $f18, $f18, $f10
    j          func_150AD89C
     add.s      $f0, $f18, $f12                     /* Plus x: the sine. */
.Lsine_reduce:
    slti       $at, $t0, SIZE_HUGE
    beql       $at, $zero, func_150AD89C            /* Too large to reduce: return 0. */
     mtc1       $zero, $f0                          /* Only when the branch is taken. */
    lui        $at, %hi(D_8009F724)
    lwc1       $f16, %lo(D_8009F724)($at)           /* 1/pi. */
    mul.s      $f16, $f16, $f12
    cvt.w.s    $f16, $f16                           /* n = x / pi, rounded in the current rounding mode. */
    mfc1       $t1, $f16                            /* Kept for the sign at the end. */
    cvt.s.w    $f16, $f16
    lui        $at, %hi(D_8009F728)
    lwc1       $f18, %lo(D_8009F728)($at)           /* pi. */
    mul.s      $f18, $f18, $f16
    sub.s      $f12, $f12, $f18                     /* x - n * pi. */
/* The second part of the reduction. D_8009F728 is above pi by 8.7e-8, so an
 * exact correction would be -8.7e-8; the original subtracts n * 3.2e-8.
 */
    lui        $at, %hi(D_8009F72C)
    lwc1       $f18, %lo(D_8009F72C)($at)
    mul.s      $f18, $f18, $f16
    sub.s      $f12, $f12, $f18
    mul.s      $f16, $f12, $f12                     /* r^2, where r is the reduced angle. */
    lui        $at, %hi(D_8009F730)
    lwc1       $f18, %lo(D_8009F730)($at)           /* Coefficient of r^9. */
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F734)
    lwc1       $f10, %lo(D_8009F734)($at)           /* Coefficient of r^7. */
    add.s      $f18, $f10, $f18
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F738)
    lwc1       $f10, %lo(D_8009F738)($at)           /* Coefficient of r^5. */
    add.s      $f18, $f10, $f18
    mul.s      $f18, $f18, $f16
    lui        $at, %hi(D_8009F73C)
    lwc1       $f10, %lo(D_8009F73C)($at)           /* Coefficient of r^3. */
    add.s      $f18, $f10, $f18
    mul.s      $f18, $f18, $f16                     /* Times r^2 ... */
    nop
    mul.s      $f18, $f18, $f12                     /* ... and times r. */
    add.s      $f0, $f18, $f12                      /* Plus r: the sine of r. */
    andi       $t1, $t1, 0x1                        /* Is n odd? */
    bnel       $t1, $zero, func_150AD89C
     neg.s      $f0, $f0                            /* An odd number of half turns: change the sign. */
/* The shared return of func_150AD78C. No entry from outside this unit was found. */
.globl func_150AD89C
func_150AD89C:
    jr         $ra
     nop
.size func_150AD78C, . - func_150AD78C

/* Original alignment. */
    nop
    nop
    nop

/* The unit's .rodata, 0x8009F710-0x8009F740. The code above loads
 * each constant with lwc1 at one place. The integrated link checks that
 * this section is 0x30 bytes. */
.section .rodata
.balign 4
.globl D_8009F710
D_8009F710:
    .float 1.5707964                            /* Pi/2; func_150AD780 loads it at 0x150AD784. */
.globl D_8009F714
D_8009F714:
    .float 2.6057805e-06                        /* Coefficient of x^9; func_150AD78C loads it at 0x150AD7B8. */
.globl D_8009F718
D_8009F718:
    .float -0.00019809602                       /* Coefficient of x^7; func_150AD78C loads it at 0x150AD7C4. */
.globl D_8009F71C
D_8009F71C:
    .float 0.0083330665                         /* Coefficient of x^5; func_150AD78C loads it at 0x150AD7D4. */
.globl D_8009F720
D_8009F720:
    .float -0.1666666                           /* Coefficient of x^3; func_150AD78C loads it at 0x150AD7E4. */
.globl D_8009F724
D_8009F724:
    .float 0.31830987                           /* 1/pi; func_150AD78C loads it at 0x150AD810. */
.globl D_8009F728
D_8009F728:
    .float 3.1415927                            /* Pi as a float; func_150AD78C loads it at 0x150AD828. */
.globl D_8009F72C
D_8009F72C:
    .float 3.178651e-08                         /* Second, small part of the reduction by pi; func_150AD78C loads it at 0x150AD838. */
.globl D_8009F730
D_8009F730:
    .float 2.6057805e-06                        /* Coefficient of r^9; func_150AD78C loads it at 0x150AD84C. */
.globl D_8009F734
D_8009F734:
    .float -0.00019809602                       /* Coefficient of r^7; func_150AD78C loads it at 0x150AD858. */
.globl D_8009F738
D_8009F738:
    .float 0.0083330665                         /* Coefficient of r^5; func_150AD78C loads it at 0x150AD868. */
.globl D_8009F73C
D_8009F73C:
    .float -0.1666666                           /* Coefficient of r^3; func_150AD78C loads it at 0x150AD878. */
