/* US main: write one fixed TLB entry. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/main/main_tlb_alias_boundary.md
 *           docs/evidence/boundaries/main/main_maintained_assembly.md
 *
 * func_80008120 writes TLB entry 1 and returns. Called once, from the SDK
 * initialisation object at ROM 0x22910.
 *
 *   Inputs:   none.
 *   Outputs:  none. TLB entry 1 is replaced.
 *   Clobbers: $t0-$t3; CP0 Index, PageMask, EntryLo0 and EntryLo1.
 *   Keeps:    CP0 EntryHi (saved in $t0 and written back), $ra, $sp.
 *   Stack:    none.
 *
 * The entry written:
 *   EntryHi  = 0xB8000000   virtual page pair, address-space id 0
 *   PageMask = 0            4 KB pages
 *   EntryLo0 = (0x80000000 >> 6) | 0x17   even page: frame field 0x80000,
 *                           uncached, writable, valid, global
 *   EntryLo1 = 1            odd page: global only, so not valid
 *
 * What the mapping is used for is not established by this routine; the
 * boundary note calls it the 0xB8000000 alias.
 *
 * The nop after the last CP0 write and the four after tlbwi are the
 * original's hazard spacing. Keep them and the delay slots unchanged.
 */
.include "macro.inc"
.include "cp0.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

.equ TLB_INDEX_ALIAS,       1               /* TLB entry this routine owns */
.equ ALIAS_VIRTUAL_HI,      0xB800          /* upper half of 0xB8000000 */
.equ ALIAS_PHYSICAL_HI,     0x8000          /* upper half of 0x80000000 */
.equ ENTRYLO_FRAME_SHIFT,   6               /* address >> 6 gives the frame field */
.equ ENTRYLO_GLOBAL,        0x01
.equ ENTRYLO_VALID,         0x02
.equ ENTRYLO_WRITABLE,      0x04            /* the "dirty" bit */
.equ ENTRYLO_UNCACHED,      0x10            /* cache field = 2 */
.equ ENTRYLO_ALIAS_FLAGS,   ENTRYLO_UNCACHED | ENTRYLO_WRITABLE | ENTRYLO_VALID | ENTRYLO_GLOBAL

.globl func_80008120
.type func_80008120, @function
func_80008120:
    c0_read  $t0, EntryHi                   /* Save the current EntryHi. */
    addiu    $t1, $zero, TLB_INDEX_ALIAS
    c0_write $t1, Index                     /* Select entry 1. */
    c0_write $zero, PageMask                /* 4 KB pages. */
    addiu    $t2, $zero, ENTRYLO_ALIAS_FLAGS
    lui      $t1, ALIAS_VIRTUAL_HI
    c0_write $t1, EntryHi                   /* Virtual page pair 0xB8000000. */
    lui      $t1, ALIAS_PHYSICAL_HI
    srl      $t3, $t1, ENTRYLO_FRAME_SHIFT  /* Frame field of 0x80000000. */
    or       $t3, $t3, $t2
    c0_write $t3, EntryLo0                  /* Even page: mapped. */
    addiu    $t1, $zero, ENTRYLO_GLOBAL
    c0_write $t1, EntryLo1                  /* Odd page: global, not valid. */
    nop                                     /* CP0 write hazard. */
    tlbwi                                   /* Write the selected entry. */
    nop                                     /* Four-instruction hazard after tlbwi. */
    nop
    nop
    nop
    c0_write $t0, EntryHi                   /* Restore the caller's EntryHi. */
    jr       $ra
     nop
.size func_80008120, . - func_80008120

/* Original unit alignment: part of the 96-byte ROM span, not of the
 * 88-byte function. */
    nop
    nop
