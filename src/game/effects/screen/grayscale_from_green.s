/* US game: turn 16-bit pixels grey. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xB1DB0:0xB1E20.
 *
 * func_150B1DB0: replace red and blue by green in a run of 16-bit pixels.
 *   Called from func_150AF790 in C as (start, start + 0x1ECC0, start).
 *   Inputs:   $a0 = first byte, 8-byte aligned; $a1 = end address.
 *             The third argument, $a2, is not read.
 *   Outputs:  the pixels, in place. $a0 is left after the last 16 bytes
 *             changed.
 *   Clobbers: $at, $a0, $t0-$t8.
 *   The masks fit pixels of 5 bits red, 5 green, 5 blue and 1 alpha; that
 *   format is a reading from the masks. Green and the lowest bit are kept.
 *   One pass does 16 bytes, eight pixels, and the end is tested after the pass:
 *   at least 16 bytes are always changed, and a length that is not a multiple
 *   of 16 is rounded up.
 *
 * Data: two 8-byte masks, one halfword per pixel:
 *   D_8009F8D0  0x07C0 four times: green
 *   D_8009F8D8  0x07C1 four times: green and the lowest bit
 *
 * $t0 follows $a0 as an address in the uncached segment, but nothing reads it:
 * all loads and stores go through $a0. The symbol D_A0000010 is only the
 * listing's way to pair the 0xA000 of the lui with the 0x10 of the addi; it is
 * not a data item.
 *
 * The two addi are trapping adds, as in the original.
 */
.equ PASS_SIZE,             0x10

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4
/* Values the extracted reference names as D_ symbols although no object is
 * linked at them: device registers and plain numbers. They are defined here
 * as absolute values, so %hi and %lo of them assemble to plain immediates
 * with no relocation, as in the report's reference. */
.equ D_A0000010, 0xA0000010


.type func_150B1DB0, @function
.globl func_150B1DB0
func_150B1DB0:
    lui        $t0, %hi(D_A0000010)                 /* Unused uncached address. */
    or         $t0, $t0, $a0
    lui        $t1, %hi(D_8009F8D0)
    ld         $t1, %lo(D_8009F8D0)($t1)            /* Green mask. */
    lui        $t6, %hi(D_8009F8D8)
    ld         $t6, %lo(D_8009F8D8)($t6)            /* Green and lowest-bit mask. */
/* One pass: eight pixels, four in $t2 and four in $t3. */
.Lgrey_next:
    ld         $t2, 0x0($a0)
    ld         $t3, 0x8($a0)
    and        $t7, $t2, $t6                        /* Green and the lowest bit stay. */
    and        $t2, $t2, $t1                        /* Green alone ... */
    dsll       $t4, $t2, 5                          /* ... moved up to red ... */
    or         $t4, $t7, $t4
    dsrl       $t2, $t2, 5                          /* ... and down to blue. */
    or         $t2, $t2, $t4
    sd         $t2, 0x0($a0)
    and        $t8, $t3, $t6                        /* The same for the other four pixels. */
    and        $t3, $t3, $t1
    dsll       $t5, $t3, 5
    or         $t5, $t8, $t5
    dsrl       $t3, $t3, 5
    or         $t3, $t3, $t5
    sd         $t3, 0x8($a0)
    addi       $a0, $a0, PASS_SIZE
    slt        $at, $a0, $a1                        /* Signed compare of the addresses. */
    bnez       $at, .Lgrey_next
     addi       $t0, $t0, %lo(D_A0000010)           /* Steps the unused address. */
    jr         $ra
     nop
.size func_150B1DB0, . - func_150B1DB0

/* The unit's .rodata, 0x8009F8D0-0x8009F8E0. The code above loads
 * each constant with ld at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 8
.globl D_8009F8D0
D_8009F8D0:
    .word 0x07C007C0, 0x07C007C0                /* 0x07C0 four times, the green mask; func_150B1DB0 loads it at 0x150B1DBC. */
.globl D_8009F8D8
D_8009F8D8:
    .word 0x07C107C1, 0x07C107C1                /* 0x07C1 four times, green and the lowest bit; func_150B1DB0 loads it at 0x150B1DC4. */
