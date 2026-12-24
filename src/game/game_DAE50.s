/* US game: distance estimate and random numbers. Maintained source, not
 * generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * ROM-relative 0xAD9A0:0xADAF0, four routines, all leaves without a frame:
 *
 *   func_150AD9A0  approximate length of a 3-component integer vector
 *   func_150ADA20  next random number, 32 bits
 *   func_150ADA68  next random number as a float from 0 to 1
 *   func_150ADACC  set the seed
 *
 * Data:
 *   D_800885B0  64-bit state of the generator; the ROM starts it at
 *               0xAB8D9F7781280783 (src/game/game_DAE50.c)
 *   D_8009F740  float 1/65535, the scale of func_150ADA68
 *
 * One step of the generator, the same fifteen instructions in both routines.
 * Only bits 0-32 of the old state are used:
 *   t     = those 33 bits rotated right by one
 *   t     = t ^ (old state bits 0-19, moved up to bits 12-31)
 *   state = t ^ ((t >> 20) & 0xFFF)
 * The new state fits in 33 bits. A state whose low 33 bits are all 0 gives 0
 * again, so the generator would stay at 0.
 *
 * Do not change: the 64-bit instructions and the trapping add/sub, as in the
 * original. One hand-written caller, func_150ADAF0 (src/game/game_DAFA0.c),
 * keeps $t2 live across its call of func_150ADA20, so that routine must not
 * touch $t2.
 */
.equ MID_WEIGHT,            11              /* middle component: 11/32 */
.equ MID_SHIFT,             5
.equ MIN_SHIFT,             2               /* smallest component: 1/4 */

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4






/* func_150AD9A0: approximate length of the vector (x, y, z).
 *   Called from C as s32 func_150AD9A0(s32 x, s32 y, s32 z), with coordinate
 *   differences; the callers use the result as a distance.
 *   Inputs:   $a0, $a1, $a2 = x, y, z.
 *   Outputs:  $v0 = max + mid * 11 / 32 + min / 4 of the absolute values, each
 *             term rounded down.
 *   Clobbers: $at, $a0-$a2, HI, LO.
 *   The product keeps its low 32 bits only, so a middle value of 0x1745D175
 *   or more wraps. An input of 0x80000000 traps in the sub; very large values
 *   can also trap in the two adds.
 */
.type func_150AD9A0, @function
.globl func_150AD9A0
func_150AD9A0:
    sra        $v0, $a0, 31                         /* Absolute value of x: the mask is 0 or -1. */
    xor        $a0, $a0, $v0
    sub        $a0, $a0, $v0
    sra        $v0, $a1, 31                         /* Absolute value of y. */
    xor        $a1, $a1, $v0
    sub        $a1, $a1, $v0
    sra        $v0, $a2, 31                         /* Absolute value of z. */
    xor        $a2, $a2, $v0
    slt        $at, $a0, $a1
    beqz       $at, .Llength_xy_ordered             /* |x| >= |y|: already in order. */
     sub        $a2, $a2, $v0                       /* Last step of |z|; runs on both paths. */
    xor        $a1, $a1, $a0                        /* Swap $a0 and $a1. */
    xor        $a0, $a0, $a1
    xor        $a1, $a1, $a0
.Llength_xy_ordered:
    slt        $at, $a0, $a2
    beqz       $at, .Llength_max_found              /* $a0 is the largest of the three. */
     xor        $v0, $a2, $a0                       /* First step of the swap; unused when the branch is taken. */
    xor        $a0, $a0, $v0                        /* Swap $a0 and $a2: $a0 is now the largest. */
    xor        $a2, $v0, $a0
.Llength_max_found:
    slt        $at, $a1, $a2
    beqz       $at, .Llength_sorted                 /* $a1 is already the middle value. */
     addiu      $v0, $zero, MID_WEIGHT              /* Runs on both paths. */
    xor        $a2, $a2, $a1                        /* Swap $a1 and $a2. */
    xor        $a1, $a1, $a2
    xor        $a2, $a2, $a1
.Llength_sorted:
    mult       $a1, $v0                             /* Middle value * 11. */
    srl        $a2, $a2, MIN_SHIFT                  /* Smallest value / 4. */
    add        $a2, $a2, $a0                        /* Plus the largest. */
    mflo       $v0
    srl        $v0, $v0, MID_SHIFT                  /* Middle value * 11 / 32. */
    jr         $ra
     add        $v0, $v0, $a2
.size func_150AD9A0, . - func_150AD9A0

/* func_150ADA20: advance the generator and return a random number.
 *   Called from C as u32 func_150ADA20(); some calls pass a value, which is
 *   not read.
 *   Inputs:   none.
 *   Outputs:  $v0 = low 32 bits of the new state; D_800885B0 = the new state.
 *   Keeps:    every register except those below.
 *   Clobbers: $at, $a0-$a2.
 */
.type func_150ADA20, @function
.globl func_150ADA20
func_150ADA20:
    lui        $a0, %hi(D_800885B0)
    ld         $a0, %lo(D_800885B0)($a0)            /* The state. */
    dsll32     $a2, $a0, 31                         /* Bit 0 of the state ... */
    dsrl       $a2, $a2, 31                         /* ... goes to bit 32. */
    dsll       $a1, $a0, 31                         /* Bits 1-32 of the state ... */
    dsrl32     $a1, $a1, 0                          /* ... go to bits 0-31. */
    or         $a2, $a2, $a1                        /* The low 33 bits rotated right by one. */
    dsll32     $a0, $a0, 12                         /* Bits 0-19 of the state ... */
    dsrl32     $a0, $a0, 0                          /* ... go to bits 12-31. */
    xor        $a2, $a2, $a0
    dsrl       $a0, $a2, 20                         /* Fold bits 20-31 into bits 0-11. */
    andi       $a0, $a0, 0xFFF
    xor        $a0, $a0, $a2
    lui        $at, %hi(D_800885B0)
    sd         $a0, %lo(D_800885B0)($at)            /* The new state. */
    dsll32     $v0, $a0, 0                          /* Return its low word, sign-extended as o32 has it. */
    jr         $ra
     dsra32     $v0, $v0, 0
.size func_150ADA20, . - func_150ADA20

/* func_150ADA68: advance the generator and return a random float.
 *   Called from C as f32 func_150ADA68(void).
 *   Inputs:   none.
 *   Outputs:  $f0 = (low 16 bits of the new state) / 65535, from 0.0 to 1.0
 *             with both ends possible; D_800885B0 = the new state.
 *   Clobbers: $at, $v0, $a0-$a2, $f2, $f4.
 *   The step is that of func_150ADA20, written out again.
 */
.type func_150ADA68, @function
.globl func_150ADA68
func_150ADA68:
    lui        $a0, %hi(D_800885B0)
    ld         $a0, %lo(D_800885B0)($a0)            /* The state. */
    dsll32     $a2, $a0, 31                         /* Bit 0 to bit 32. */
    dsrl       $a2, $a2, 31
    dsll       $a1, $a0, 31                         /* Bits 1-32 to bits 0-31. */
    dsrl32     $a1, $a1, 0
    or         $a2, $a2, $a1                        /* The low 33 bits rotated right by one. */
    dsll32     $a0, $a0, 12                         /* Bits 0-19 to bits 12-31. */
    dsrl32     $a0, $a0, 0
    xor        $a2, $a2, $a0
    dsrl       $a0, $a2, 20                         /* Fold bits 20-31 into bits 0-11. */
    andi       $a0, $a0, 0xFFF
    xor        $a0, $a0, $a2
    lui        $at, %hi(D_800885B0)
    sd         $a0, %lo(D_800885B0)($at)            /* The new state. */
    dsll32     $v0, $a0, 0
    dsra32     $v0, $v0, 0
    andi       $v0, $v0, 0xFFFF                     /* Only the low 16 bits make the float. */
    mtc1       $v0, $f2
    lui        $at, %hi(D_8009F740)
    lwc1       $f4, %lo(D_8009F740)($at)            /* 1/65535. */
    cvt.s.w    $f0, $f2                             /* The 16-bit number as a float. */
    mul.s      $f0, $f0, $f4
    jr         $ra
     nop
.size func_150ADA68, . - func_150ADA68

/* func_150ADACC: set the state of the generator to seed + 1.
 *   Called from C as void func_150ADACC(s32 seed). Both calls found there pass
 *   0x81280783, the low word of the state in the ROM; the 1 is added to it.
 *   Inputs:   $a0 = seed, taken as the whole 64-bit register (a C caller
 *             passes a sign-extended word).
 *   Outputs:  D_800885B0.
 *   Clobbers: $at; $a0 is left 0.
 *   A seed of -1 gives the state 0, which the generator never leaves.
 */
.type func_150ADACC, @function
.globl func_150ADACC
func_150ADACC:
    daddiu     $a0, $a0, 0x1
    lui        $at, %hi(D_800885B0)
    sd         $a0, %lo(D_800885B0)($at)
    addiu      $a0, $zero, 0x0                      /* Not used here. */
    jr         $ra
     nop
.size func_150ADACC, . - func_150ADACC

/* Original alignment. */
    nop
    nop
    nop

/* The unit's .data, 0x800885B0-0x800885B8 and padding to 0x800885C0: the
 * 64-bit state of the generator, with its start value. The integrated link
 * checks that this section is 0x10 bytes. */
.section .data
.balign 8
.globl D_800885B0
D_800885B0:
    .word 0xAB8D9F77, 0x81280783
.balign 16

/* The unit's .rodata, 0x8009F740-0x8009F744 and padding to 0x8009F750. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F740
D_8009F740:
    .float 1.5259022e-05                        /* 1/65535, the scale of the random float; func_150ADA68 loads it at 0x150ADAB8. */
.balign 16
