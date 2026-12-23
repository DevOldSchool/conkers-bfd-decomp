/* US game: fill bytes. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA7770:0xA7790.
 *
 * func_150A7770: store one byte value into a run of bytes.
 *   Inputs:   $a0 = first byte to write, $a1 = value (its low byte is stored),
 *             $a2 = number of bytes.
 *   Outputs:  none. $a0 is left one past the last byte written.
 *   Clobbers: $a0, $a2.
 *   The count is tested after the first store and after it is decremented,
 *   so a count of 1 writes one byte and a count of 0 does not stop at zero:
 *   it wraps and keeps writing.
 *   The two addi are trapping adds, as in the original.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4


.type func_150A7770, @function
.globl func_150A7770
func_150A7770:
    sb         $a1, 0x0($a0)                        /* First byte. */
.Lfill_next:
    addi       $a2, $a2, -0x1                       /* One fewer to go. */
    addi       $a0, $a0, 0x1
    bnel       $a2, $zero, .Lfill_next              /* More to write: store the next byte in the delay slot. */
     sb         $a1, 0x0($a0)                       /* Skipped when the count has reached zero (branch-likely). */
    jr         $ra
     nop
.size func_150A7770, . - func_150A7770

/* Original alignment to 16 bytes. */
    nop
