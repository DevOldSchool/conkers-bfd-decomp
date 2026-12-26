/* US main: fixed TLB mapping and demand paging of the game code. Maintained
 * source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *           docs/evidence/boundaries/main/main_maintained_assembly.md
 *
 * One original object, ROM 0x5AB0:0x6240, five routines:
 *
 *   func_80005AB0  map the main code at virtual 0x10000000 and jump there
 *   func_80005B04  set up the page pool and its free bitmap
 *   func_80005BE0  mark every pool page free
 *   func_80005C2C  TLB-miss handler: load, unpack and map one game code page
 *   func_800061F8  invalidate a range of TLB entries
 *
 * The paged region is virtual 0x15000000, 0x1FC pages of 4 KB. Each page has
 * an 8-byte record in the table at D_80043B40:
 *
 *   +0x0  address of the pool page that holds it, or 0 when not loaded
 *   +0x4  age: cleared for the page that faulted, raised for every page on
 *         each eviction scan
 *
 * A TLB entry maps two pages, so the handler works on a pair of records.
 *
 * Globals (names kept from the reference; meanings read from this code):
 *   D_8003BE70  first byte of the free bitmap, one bit per pool page, 1 = free
 *   D_8003BE74  physical address of the page pool
 *   D_8003BE78  number of pool pages (halfword)
 *   D_8003BE7C  last byte of the free bitmap
 *   D_8003BE80, D_8003BE82  halfwords set to 0x1FC and 0x3FF by func_80005B04;
 *               not read in this object
 *   D_800354F8  buffer the packed page is read into
 *   D_800354FC  table of ROM offsets, one word per page; a page's packed
 *               length is the next offset minus its own
 *   D_80000308  libultra's osRomBase
 *   D_80032B18  top of the private stack used while unpacking
 *   D_8002AAE0  byte flag; when set, a miss is passed on as fatal
 *
 * Hazard nops after CP0 writes and around tlbp/tlbwi/tlbwr are the
 * original's. Keep them and every delay slot unchanged.
 *
 * Two operands are written through the reference's address symbols
 * (D_10001050, D_80000FF0) and not through the constants named below.
 * D_10001050 is a linked address and keeps its relocation, as in the report's
 * target; D_80000FF0 lies below the linked image and is an absolute value
 * (defined below), as the target has it. Both are checked against the ROM.
 */
.include "macro.inc"
.include "cp0.inc"
.set noat
.set noreorder
.set gp=64

/* Values the extracted reference names as D_ symbols although no object is
 * linked at them: device registers, addresses below the linked images and
 * plain numbers. They are defined here as absolute values, so %hi and %lo of
 * them assemble to plain immediates
 * with no relocation, as in the report's reference. */
.equ D_80000FF0, 0x80000FF0
.equ D_A4600000, 0xA4600000
.equ D_A4600010, 0xA4600010
.section .text, "ax"
.balign 4

/* Paged region and its page table. */
.equ PAGED_BASE,            0x15000000      /* first paged virtual address */
.equ PAGED_SIZE,            0x1FC000        /* 0x1FC pages of 4 KB */
.equ PAGE_SIZE,             0x1000
.equ PAGE_SHIFT,            12
.equ CONTEXT_OF_PAGED_BASE, 0xA8000         /* (PAGED_BASE >> 13) << 4, the Context value of the first pair */
.equ PAGE_REC_FRAME,        0x0             /* record: pool page address, 0 = not loaded */
.equ PAGE_REC_AGE,          0x4             /* record: age counter */
.equ PAGE_REC_SIZE,         0x8
.equ PAGE_TABLE_LAST,       0xFD8           /* offset of the last record (0x1FC - 1) * 8 */

/* TLB fields. */
.equ ENTRYHI_UNUSED,        0x80000000      /* EntryHi value given to an invalidated entry */
.equ ENTRYLO_GLOBAL,        0x01
.equ ENTRYLO_MAPPED_FLAGS,  0x1B            /* cacheable (cache field 3), valid, global; not writable */
.equ ENTRYLO_FRAME_SHIFT,   6

/* func_80005AB0's fixed entry 0: 8 MB at virtual 0x10000000 onto physical 0. */
.equ MAIN_ALIAS_PAGEMASK,   0x7FE000        /* 4 MB pages */
.equ MAIN_ALIAS_ENTRYHI,    0x10000000
.equ MAIN_ALIAS_ENTRYLO0,   0x1F            /* frame 0; cacheable, writable, valid, global */
.equ MAIN_ALIAS_ENTRYLO1,   0x1001F         /* frame at 4 MB; same flags */
.equ MAIN_ALIAS_ENTRY,      0x10001050      /* the main entry point seen through the alias */

/* CP0 Status. */
.equ STATUS_CU1,            0x20000000      /* coprocessor 1 usable */

/* Peripheral interface registers (uncached addresses). */
.equ PI_DRAM_ADDR_REG,      0xA4600000
.equ PI_CART_ADDR_REG,      0xA4600004
.equ PI_WR_LEN_REG,         0xA460000C      /* writing a length starts a cartridge-to-memory transfer */
.equ PI_STATUS_REG,         0xA4600010
.equ PI_STATUS_BUSY,        0x3             /* DMA busy | IO busy */
.equ PI_STATUS_CLR_INTR,    0x2

.equ KSEG0,                 0x80000000
.equ PHYS_MASK_28,          0xFFFFFFF
.equ PHYS_MASK_29,          0x1FFFFFFF

/* cache instruction operations. */
.equ CACHE_HIT_INVALIDATE_I,    0x10
.equ CACHE_HIT_INVALIDATE_D,    0x11
.equ CACHE_HIT_WRITEBACK_INV_D, 0x15
.equ CACHE_HIT_WRITEBACK_D,     0x19

/* func_80005B04's frame. */
.equ B04_FRAME,             0x20
.equ B04_ARG5,              0x10            /* fifth argument of memory_alloc_block */
.equ B04_SAVED_S0,          0x14
.equ B04_SAVED_RA,          0x18

/* func_80005C2C: register frame pushed on the private stack, then an FP area below it. */
.equ REGS_FRAME,            0x80
.equ FP_FRAME,              0x88
.equ FP_FRAME_STATUS,       0x80            /* Status as found on entry to the unpack call */


/* func_80005AB0: write TLB entry 0 so that virtual 0x10000000-0x107FFFFF
 * maps physical 0-0x7FFFFF, then jump to the main entry through it.
 *   Inputs:   none. Entered by jump from the ROM entry code.
 *   Outputs:  does not return; control goes to 0x10001050.
 *   Clobbers: $t0; CP0 PageMask, EntryHi, EntryLo0, EntryLo1, Index.
 */
.type func_80005AB0, @function
.globl func_80005AB0
func_80005AB0:
    lui        $t0, (MAIN_ALIAS_PAGEMASK >> 16)
    ori        $t0, $t0, (MAIN_ALIAS_PAGEMASK & 0xFFFF)
    c0_write   $t0, PageMask                        /* 4 MB pages. */
    lui        $t0, (MAIN_ALIAS_ENTRYHI >> 16)
    c0_write   $t0, EntryHi                         /* Virtual pair at 0x10000000. */
    addiu      $t0, $zero, MAIN_ALIAS_ENTRYLO0
    c0_write   $t0, EntryLo0                        /* Even page: physical 0. */
    lui        $t0, (MAIN_ALIAS_ENTRYLO1 >> 16)
    ori        $t0, $t0, (MAIN_ALIAS_ENTRYLO1 & 0xFFFF)
    c0_write   $t0, EntryLo1                        /* Odd page: physical 4 MB. */
    addiu      $t0, $zero, 0x0
    c0_write   $t0, Index                           /* Entry 0. */
    nop                                             /* CP0 write hazard. */
    tlbwi                                           /* Write the entry. */
    nop
    nop
    nop
    lui        $t0, %hi(D_10001050)                 /* D_10001050 = MAIN_ALIAS_ENTRY, written as the reference's symbol. */
    addiu      $t0, $t0, %lo(D_10001050)
    jr         $t0                                  /* Continue in the aliased main code. */
     nop
.size func_80005AB0, . - func_80005AB0

/* func_80005B04: reserve the page pool and its free bitmap.
 *   Inputs:   $a0 = number of pool pages wanted.
 *   Outputs:  D_8003BE70/74/78/7C/80/82 set; CP0 Context written with 0
 *             (its base field), Wired = 2.
 *   Calls:    memory_alloc_block(bytes, 0xFF, 4, 1, 2) for the pool,
 *             memory_alloc(bytes, 0xFF, 0, 0) for the bitmap.
 *   Clobbers: $at, $v0, $v1, $a0-$a3, $t0, $t1 and whatever the callees do.
 * If the pool cannot be had, it tries again with the page count that
 * D_8003BE78 held on entry.
 */
.type func_80005B04, @function
.globl func_80005B04
func_80005B04:
    addiu      $sp, $sp, -B04_FRAME
    sw         $s0, B04_SAVED_S0($sp)
    sw         $ra, B04_SAVED_RA($sp)
    c0_write   $zero, Context                       /* Page-table base field of Context = 0. */
    addiu      $t0, $zero, 0x2
    c0_write   $t0, Wired                           /* Entries 0 and 1 are fixed: tlbwr never picks them. */
    addiu      $t0, $zero, 0x1FC
    lui        $at, %hi(D_8003BE80)
    sh         $t0, %lo(D_8003BE80)($at)
    addiu      $t1, $zero, 0x3FF
    lui        $at, %hi(D_8003BE82)
    sh         $t1, %lo(D_8003BE82)($at)
    lui        $s0, %hi(D_8003BE78)
    lh         $s0, %lo(D_8003BE78)($s0)            /* $s0 = the page count already recorded. */
/* Retry entry: $a0 = page count to ask for. */
.globl func_80005B3C
func_80005B3C:
    lui        $at, %hi(D_8003BE78)
    sh         $a0, %lo(D_8003BE78)($at)            /* Record the count. */
    sll        $a0, $a0, PAGE_SHIFT                 /* Pool size in bytes. */
    addiu      $a1, $zero, 0xFF
    addiu      $a2, $zero, 0x4
    addiu      $a3, $zero, 0x1
    addiu      $t0, $zero, 0x2
    jal        memory_alloc_block
     sw         $t0, B04_ARG5($sp)
    bnez       $v0, .Lb04_pool_ok
     nop
    j          func_80005B3C                        /* No pool: ask again for the previous count. */
     or         $a0, $s0, $zero
.Lb04_pool_ok:
    lui        $t0, (PHYS_MASK_28 >> 16)
    ori        $t0, $t0, (PHYS_MASK_28 & 0xFFFF)
    and        $v0, $v0, $t0
    lui        $at, %hi(D_8003BE74)
    sw         $v0, %lo(D_8003BE74)($at)            /* Pool address, physical. */
    lui        $a0, %hi(D_8003BE78)
    lh         $a0, %lo(D_8003BE78)($a0)
    addiu      $a0, $a0, 0x7
    sra        $a0, $a0, 3                          /* Bitmap bytes = (pages + 7) / 8. */
    addiu      $a1, $zero, 0xFF
    addiu      $a2, $zero, 0x0
    jal        memory_alloc
     addiu      $a3, $zero, 0x0
    lui        $at, %hi(D_8003BE70)
    sw         $v0, %lo(D_8003BE70)($at)            /* First bitmap byte. */
    lui        $a0, %hi(D_8003BE78)
    lh         $a0, %lo(D_8003BE78)($a0)
    addiu      $a0, $a0, 0x7
    sra        $a0, $a0, 3
    addiu      $a0, $a0, -0x1
    addu       $v1, $v0, $a0
    lui        $at, %hi(D_8003BE7C)
    sw         $v1, %lo(D_8003BE7C)($at)            /* Last bitmap byte. */
    lw         $s0, B04_SAVED_S0($sp)
    lw         $ra, B04_SAVED_RA($sp)
    addiu      $sp, $sp, B04_FRAME
    jr         $ra
     nop
.size func_80005B04, . - func_80005B04

/* func_80005BE0: mark every pool page free.
 *   Inputs:   none (reads D_8003BE70, D_8003BE7C, D_8003BE78).
 *   Outputs:  bitmap filled with 1 bits; in the last byte only the bits
 *             of pages that exist, when the count is not a multiple of 8.
 *   Clobbers: $v0, $v1, $a0, $t0.
 */
.type func_80005BE0, @function
.globl func_80005BE0
func_80005BE0:
    addiu      $t0, $zero, 0xFF
    lui        $v0, %hi(D_8003BE70)
    lw         $v0, %lo(D_8003BE70)($v0)
    lui        $v1, %hi(D_8003BE7C)
    lw         $v1, %lo(D_8003BE7C)($v1)
.Lbe0_fill:
    sb         $t0, 0x0($v0)
    bne        $v0, $v1, .Lbe0_fill                 /* Through the last byte, inclusive. */
     addiu      $v0, $v0, 0x1
    lui        $a0, %hi(D_8003BE78)
    lh         $a0, %lo(D_8003BE78)($a0)
    andi       $a0, $a0, 0x7                        /* Pages in the last byte, 0 = all eight. */
    beqz       $a0, .Lbe0_done
     addiu      $a0, $a0, -0x1
    addiu      $t0, $zero, 0x2
    sllv       $t0, $t0, $a0                        /* 2 << (n - 1) ... */
    addiu      $t0, $t0, -0x1                       /* ... minus 1 = n low bits set. */
    sb         $t0, 0x0($v1)
.Lbe0_done:
    jr         $ra
     nop
.size func_80005BE0, . - func_80005BE0

/* func_80005C2C: TLB-miss handler for the paged game code.
 *   Entered by jal from the exception handler (func_800071D0 at 0x80007708)
 *   with the miss still described by CP0 Context and BadVAddr.
 *   Outputs:  the faulting page is in memory and mapped; returns with jr $ra.
 *             A miss outside the paged region, or with D_8002AAE0 set,
 *             leaves by jump to func_8000777C and does not return.
 *   Register use across the routine:
 *     $s0  record of the even page of the faulting pair
 *     $s1  pool page for the faulting page
 *     $s5  virtual address of the pair; $fp = PAGED_BASE
 *     $t9  1 when the odd page of the pair faulted
 *     $t5  1 when the page was already loaded
 *     $s6  peripheral-interface status before the transfer
 *   Their incoming values are not preserved, nor are $at, $a0, $t0-$t2,
 *   $t6-$t8, $s4, $gp (eviction scan) and CP0 PageMask, EntryLo0,
 *   EntryLo1, Index. Not shown by this file: func_800071D0 stores the
 *   interrupted integer registers in the running thread before its jal.
 */
.type func_80005C2C, @function
.globl func_80005C2C
func_80005C2C:
    lui        $t0, %hi(D_8002AAE0)
    lbu        $t0, %lo(D_8002AAE0)($t0)
    bnez       $t0, .Lc2c_fatal
     nop
    c0_read    $t0, Context                         /* Context = pair number << 4 (base field is 0). */
    lui        $t1, %hi(D_80043B40)
    addiu      $t1, $t1, %lo(D_80043B40)
    lui        $at, (CONTEXT_OF_PAGED_BASE >> 16)
    ori        $at, $at, (CONTEXT_OF_PAGED_BASE & 0xFFFF)
    subu       $t1, $t1, $at
    addu       $s0, $t0, $t1                        /* $s0 = record of the pair's even page. */
    lui        $fp, (PAGED_BASE >> 16)
    sll        $s5, $t0, 9                          /* $s5 = virtual address of the pair. */
    slt        $at, $s5, $fp
    bnez       $at, .Lc2c_fatal                     /* Below the paged region: fatal. */
     lui        $t1, (PAGED_SIZE >> 16)
    ori        $t1, $t1, (PAGED_SIZE & 0xFFFF)
    addu       $t1, $t1, $fp
    slt        $at, $s5, $t1
    beqz       $at, .Lc2c_fatal                     /* At or above its end: fatal. */
     nop
    c0_read    $t9, BadVAddr
    srl        $t9, $t9, PAGE_SHIFT
    andi       $t9, $t9, 0x1                        /* $t9 = 1 for the odd page of the pair. */
    beql       $t9, $zero, .Lc2c_have_frame
     lw         $s1, PAGE_REC_FRAME($s0)
    lw         $s1, (PAGE_REC_SIZE + PAGE_REC_FRAME)($s0)
.Lc2c_have_frame:
    bnez       $s1, .Lc2c_map                       /* Already loaded: only the mapping is missing. */
     addiu      $t5, $zero, 0x1                     /* $t5 = 1 (delay slot), cleared just below when a load is needed. */
    addiu      $t5, $zero, 0x0
/* Find a free pool page: the first 1 bit in the bitmap. */
    lui        $t1, %hi(D_8003BE70)
    lw         $t1, %lo(D_8003BE70)($t1)
    lui        $t2, %hi(D_8003BE7C)
    lw         $t2, %lo(D_8003BE7C)($t2)
.Lc2c_scan_byte:
    lbu        $t0, 0x0($t1)
    beqz       $t0, .Lc2c_next_byte
     nop
    addiu      $t6, $zero, 0x0
    addiu      $t7, $zero, 0x1
.Lc2c_scan_bit:
    and        $t8, $t0, $t7
    bnez       $t8, .Lc2c_take_page
     nop
    addiu      $t6, $t6, 0x1
    addiu      $at, $zero, 0x8
    bne        $t6, $at, .Lc2c_scan_bit
     sll        $t7, $t7, 1
.Lc2c_next_byte:
    bne        $t1, $t2, .Lc2c_scan_byte            /* Through the last byte, inclusive. */
     addiu      $t1, $t1, 0x1
    j          func_80006138                        /* Nothing free: evict a page. */
     nop
.Lc2c_take_page:
    xor        $t0, $t0, $t7                        /* Clear the bit: the page is in use. */
    sb         $t0, 0x0($t1)
    lui        $t2, %hi(D_8003BE70)
    lw         $t2, %lo(D_8003BE70)($t2)
    lui        $s1, %hi(D_8003BE74)
    lw         $s1, %lo(D_8003BE74)($s1)
    subu       $t1, $t1, $t2
    sll        $t1, $t1, 3                          /* Byte index * 8 ... */
    addu       $t0, $t6, $t1                        /* ... plus bit = pool page number. */
    sll        $t0, $t0, PAGE_SHIFT
    addu       $s1, $s1, $t0                        /* $s1 = address of the pool page. */
/* func_80005D20: load the faulting page into pool page $s1. Also reached
 * by jump from the eviction scan, which supplies $s1.
 */
.globl func_80005D20
func_80005D20:
    c0_read    $t2, BadVAddr
    lui        $t0, (0xFFF000 >> 16)                /* Page-aligned low 24 bits of the faulting address ... */
    ori        $t0, $t0, (0xFFF000 & 0xFFFF)
    and        $t2, $t2, $t0
    srl        $t2, $t2, 10                         /* ... as a word offset into the ROM offset table. */
    lui        $t1, %hi(D_800354FC)
    lw         $t1, %lo(D_800354FC)($t1)
    addu       $t0, $t1, $t2
    lw         $t2, 0x0($t0)                        /* ROM offset of this page's packed data. */
    lw         $t0, 0x4($t0)                        /* ROM offset of the next page's. */
    subu       $t0, $t0, $t2
    addiu      $t1, $zero, -0x10
    addiu      $t0, $t0, 0xF
    and        $t6, $t0, $t1                        /* $t6 = packed length rounded up to 16. */
    lui        $t0, (PI_STATUS_REG >> 16)
    ori        $t0, $t0, (PI_STATUS_REG & 0xFFFF)
.Lc2c_wait_pi_idle:
    lw         $t1, 0x0($t0)
    andi       $t1, $t1, PI_STATUS_BUSY
    bnez       $t1, .Lc2c_wait_pi_idle
     nop
    lui        $s6, %hi(D_A4600010)
    lw         $s6, %lo(D_A4600010)($s6)            /* $s6 = status once idle; tested after the transfer. */
    lui        $t0, %hi(D_A4600000)
    lui        $t1, %hi(D_800354F8)
    lw         $t1, %lo(D_800354F8)($t1)
    lui        $t7, (PHYS_MASK_28 >> 16)
    ori        $t7, $t7, (PHYS_MASK_28 & 0xFFFF)
    and        $t1, $t1, $t7
    sw         $t1, %lo(D_A4600000)($t0)            /* Destination: the read buffer, physical. */
    lui        $t0, (PI_CART_ADDR_REG >> 16)
    ori        $t0, $t0, (PI_CART_ADDR_REG & 0xFFFF)
    lui        $t1, %hi(D_80000308)
    lw         $t1, %lo(D_80000308)($t1)
    or         $t1, $t1, $t2
    lui        $t2, (PHYS_MASK_29 >> 16)
    ori        $t2, $t2, (PHYS_MASK_29 & 0xFFFF)
    and        $t1, $t1, $t2
    sw         $t1, 0x0($t0)                        /* Source: ROM base | offset. */
    lui        $t0, (PI_WR_LEN_REG >> 16)
    ori        $t0, $t0, (PI_WR_LEN_REG & 0xFFFF)
    addiu      $t6, $t6, -0x1
    sw         $t6, 0x0($t0)                        /* Length - 1 starts the transfer. */
    beql       $t9, $zero, .Lc2c_frame_recorded
     sw         $s1, PAGE_REC_FRAME($s0)            /* Record the pool page for the even page ... */
    sw         $s1, (PAGE_REC_SIZE + PAGE_REC_FRAME)($s0)/* ... or for the odd one. */
.Lc2c_frame_recorded:
    lui        $t0, (PI_STATUS_REG >> 16)
    ori        $t0, $t0, (PI_STATUS_REG & 0xFFFF)
.Lc2c_wait_transfer:
    lw         $t1, 0x0($t0)
    andi       $t1, $t1, PI_STATUS_BUSY
    bnez       $t1, .Lc2c_wait_transfer
     nop
/* Hit_Writeback_Invalidate over the read buffer and one line past it.
 * The transfer wrote memory directly; this code does not show why no
 * line of the buffer can be dirty at this point.
 */
    lui        $t0, %hi(D_800354F8)
    lw         $t0, %lo(D_800354F8)($t0)
    addiu      $t1, $t0, PAGE_SIZE
.Lc2c_flush_buffer:
    cache      CACHE_HIT_WRITEBACK_INV_D, 0x0($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lc2c_flush_buffer
     addiu      $t0, $t0, 0x10
    bnez       $s6, .Lc2c_switch_stack              /* Status had other bits set before the transfer: leave them. */
     nop
    addiu      $t0, $zero, PI_STATUS_CLR_INTR
    lui        $at, %hi(D_A4600010)
    sw         $t0, %lo(D_A4600010)($at)            /* Clear the transfer's interrupt. */
/* Unpack on a private stack. Every integer register is saved first,
 * caller-saved ones included, so this handler's values survive the call.
 */
.Lc2c_switch_stack:
    lui        $a0, %hi(D_80032B18)
    addiu      $a0, $a0, %lo(D_80032B18)
    sw         $sp, 0x0($a0)                        /* Old $sp at the top of the private stack. */
    addiu      $sp, $a0, 0x0
    addiu      $sp, $sp, -REGS_FRAME
    sw         $ra, 0x0($sp)
    sw         $at, 0x4($sp)
    sw         $v0, 0x8($sp)
    sw         $v1, 0xC($sp)
    sw         $a0, 0x10($sp)
    sw         $a1, 0x14($sp)
    sw         $a2, 0x18($sp)
    sw         $a3, 0x1C($sp)
    sw         $t0, 0x20($sp)
    sw         $t1, 0x24($sp)
    sw         $t2, 0x28($sp)
    sw         $t3, 0x2C($sp)
    sw         $t4, 0x30($sp)
    sw         $t5, 0x34($sp)
    sw         $t6, 0x38($sp)
    sw         $t7, 0x3C($sp)
    sw         $s0, 0x40($sp)
    sw         $s1, 0x44($sp)
    sw         $s2, 0x48($sp)
    sw         $s3, 0x4C($sp)
    sw         $s4, 0x50($sp)
    sw         $s5, 0x54($sp)
    sw         $s6, 0x58($sp)
    sw         $s7, 0x5C($sp)
    sw         $t8, 0x60($sp)
    sw         $t9, 0x64($sp)
    sw         $gp, 0x70($sp)
    sw         $sp, 0x74($sp)
    sw         $fp, 0x78($sp)
    lui        $a0, %hi(D_800354F8)                 /* $a0 = packed data. */
    lw         $a0, %lo(D_800354F8)($a0)
    lui        $t0, (KSEG0 >> 16)
    or         $a1, $s1, $t0                        /* $a1 = the pool page, cached address. */
    addiu      $sp, $sp, -FP_FRAME
    c0_read    $a3, Status
    lui        $at, (STATUS_CU1 >> 16)
    and        $a2, $a3, $at
    sw         $a3, FP_FRAME_STATUS($sp)
    bnez       $a2, .Lc2c_unpack                    /* FP unit already on: its registers are not saved here. */
     lui        $at, (STATUS_CU1 >> 16)
    or         $a2, $a3, $at
    c0_write   $a2, Status                          /* Turn the FP unit on ... */
    nop
    nop
    nop
    sdc1       $f0, 0x0($sp)                        /* ... and save $f0-$f11 and $f16-$f19 as 64-bit values. */
    sdc1       $f1, 0x8($sp)
    sdc1       $f2, 0x10($sp)
    sdc1       $f3, 0x18($sp)
    sdc1       $f4, 0x20($sp)
    sdc1       $f5, 0x28($sp)
    sdc1       $f6, 0x30($sp)
    sdc1       $f7, 0x38($sp)
    sdc1       $f8, 0x40($sp)
    sdc1       $f9, 0x48($sp)
    sdc1       $f10, 0x50($sp)
    sdc1       $f11, 0x58($sp)
    sdc1       $f16, 0x60($sp)
    sdc1       $f17, 0x68($sp)
    sdc1       $f18, 0x70($sp)
    sdc1       $f19, 0x78($sp)
.Lc2c_unpack:
    lui        $a2, %hi(D_800340E8)
    addiu      $a2, $a2, %lo(D_800340E8)
    jal        func_8000625C                        /* func_8000625C(packed, page, D_800340E8) */
     nop
    lw         $a3, FP_FRAME_STATUS($sp)
    lui        $at, (STATUS_CU1 >> 16)
    and        $a2, $a3, $at
    bnez       $a2, .Lc2c_restore_status            /* FP unit was on: skip the reload (the delay slot still loads $f0). */
     ldc1       $f0, 0x0($sp)
    ldc1       $f1, 0x8($sp)
    ldc1       $f2, 0x10($sp)
    ldc1       $f3, 0x18($sp)
    ldc1       $f4, 0x20($sp)
    ldc1       $f5, 0x28($sp)
    ldc1       $f6, 0x30($sp)
    ldc1       $f7, 0x38($sp)
    ldc1       $f8, 0x40($sp)
    ldc1       $f9, 0x48($sp)
    ldc1       $f10, 0x50($sp)
    ldc1       $f11, 0x58($sp)
    ldc1       $f16, 0x60($sp)
    ldc1       $f17, 0x68($sp)
    ldc1       $f18, 0x70($sp)
    ldc1       $f19, 0x78($sp)
.Lc2c_restore_status:
    addiu      $sp, $sp, FP_FRAME
    c0_write   $a3, Status                          /* Status as found. */
    nop
    nop
    nop
    lw         $ra, 0x0($sp)
    lw         $at, 0x4($sp)
    lw         $v0, 0x8($sp)
    lw         $v1, 0xC($sp)
    lw         $a0, 0x10($sp)
    lw         $a1, 0x14($sp)
    lw         $a2, 0x18($sp)
    lw         $a3, 0x1C($sp)
    lw         $t0, 0x20($sp)
    lw         $t1, 0x24($sp)
    lw         $t2, 0x28($sp)
    lw         $t3, 0x2C($sp)
    lw         $t4, 0x30($sp)
    lw         $t5, 0x34($sp)
    lw         $t6, 0x38($sp)
    lw         $t7, 0x3C($sp)
    lw         $s0, 0x40($sp)
    lw         $s1, 0x44($sp)
    lw         $s2, 0x48($sp)
    lw         $s3, 0x4C($sp)
    lw         $s4, 0x50($sp)
    lw         $s5, 0x54($sp)
    lw         $s6, 0x58($sp)
    lw         $s7, 0x5C($sp)
    lw         $t8, 0x60($sp)
    lw         $t9, 0x64($sp)
    lw         $gp, 0x70($sp)
    lw         $sp, 0x74($sp)                       /* (The saved $sp is the frame address itself.) */
    lw         $fp, 0x78($sp)
    addiu      $sp, $sp, REGS_FRAME
    lui        $a0, %hi(D_80032B18)
    addiu      $a0, $a0, %lo(D_80032B18)
    lw         $sp, 0x0($a0)                        /* Back on the interrupted stack. */
/* Write the unpacked page from the data cache to memory. */
    lui        $t0, %hi(D_80000FF0)                 /* D_80000FF0 = KSEG0 + PAGE_SIZE - 0x10, the reference's symbol for that constant. */
    or         $t0, $s1, $t0
    addiu      $t1, $t0, %lo(D_80000FF0)
.Lc2c_writeback_page:
    cache      CACHE_HIT_WRITEBACK_D, 0x0($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lc2c_writeback_page
     addiu      $t0, $t0, 0x10
/* Map the pair. Entered directly when the page was already loaded. */
.Lc2c_map:
    beql       $t9, $zero, .Lc2c_age_cleared
     sw         $zero, PAGE_REC_AGE($s0)            /* Age 0 for the even page ... */
    sw         $zero, (PAGE_REC_SIZE + PAGE_REC_AGE)($s0)/* ... or for the odd one. */
.Lc2c_age_cleared:
    c0_read    $t2, EntryHi                         /* EntryHi as it is now, written back at the exit. */
    addiu      $t0, $zero, 0x0
    c0_write   $t0, PageMask
    c0_write   $s5, EntryHi                         /* Look for an entry that already maps this pair. */
    nop
    nop
    nop
    tlbp
    nop
    nop
    c0_read    $t1, Index                           /* $t1 = its index, negative when there is none. */
    c0_write   $t0, PageMask
    c0_write   $s5, EntryHi
    lw         $t0, PAGE_REC_FRAME($s0)
    srl        $t0, $t0, PAGE_SHIFT
    sll        $t0, $t0, ENTRYLO_FRAME_SHIFT
    bnel       $t0, $zero, .Lc2c_lo0_ready
     ori        $t0, $t0, ENTRYLO_MAPPED_FLAGS      /* Loaded: valid, read-only. */
.Lc2c_lo0_ready:
    ori        $t0, $t0, ENTRYLO_GLOBAL
    c0_write   $t0, EntryLo0                        /* Even page. */
    lw         $t0, (PAGE_REC_SIZE + PAGE_REC_FRAME)($s0)
    srl        $t0, $t0, PAGE_SHIFT
    sll        $t0, $t0, ENTRYLO_FRAME_SHIFT
    bnel       $t0, $zero, .Lc2c_lo1_ready
     ori        $t0, $t0, ENTRYLO_MAPPED_FLAGS
.Lc2c_lo1_ready:
    ori        $t0, $t0, ENTRYLO_GLOBAL
    c0_write   $t0, EntryLo1                        /* Odd page. */
    bgez       $t1, .Lc2c_rewrite_entry
     nop
    nop
    tlbwr                                           /* No entry yet: take a random unwired one. */
    nop
    nop
    nop
    nop
    j          func_800060F0
     nop
.Lc2c_rewrite_entry:
    nop
    tlbwi                                           /* Replace the entry the probe found. */
    nop
    nop
    nop
    nop
/* func_800060F0: common exit. Write back the EntryHi read at .Lc2c_map
 * (after an eviction that is not the value on entry); after a load,
 * invalidate both caches over the page's virtual address.
 */
.globl func_800060F0
func_800060F0:
    nop
    c0_write   $t2, EntryHi
    nop
    bnez       $t5, .Lc2c_return                    /* Nothing was loaded: done. */
     or         $t0, $s5, $zero
    bnel       $t9, $zero, .Lc2c_flush_range
     addiu      $t0, $t0, PAGE_SIZE                 /* Odd page of the pair. */
.Lc2c_flush_range:
    addiu      $t1, $t0, 0xFE0
    andi       $t2, $t0, 0x1F
    subu       $t0, $t0, $t2                        /* Align down to a 32-byte line. */
.Lc2c_flush_virtual:
    cache      CACHE_HIT_INVALIDATE_I, 0x0($t0)
    cache      CACHE_HIT_INVALIDATE_D, 0x0($t0)
    cache      CACHE_HIT_INVALIDATE_D, 0x10($t0)
    sltu       $at, $t0, $t1
    bnez       $at, .Lc2c_flush_virtual
     addiu      $t0, $t0, 0x20
.Lc2c_return:
    jr         $ra
     nop
/* func_80006138: no free pool page. Take the loaded page with the
 * greatest age, raise every age by one, unmap the victim and load the
 * faulting page into its pool page.
 */
.globl func_80006138
func_80006138:
    addiu      $t0, $zero, -0x1                     /* Best age so far. */
    lui        $s4, %hi(D_80043B40)
    addiu      $s4, $s4, %lo(D_80043B40)
    or         $t6, $s4, $zero
    addiu      $gp, $s4, PAGE_TABLE_LAST
.Lc2c_evict_scan:
    lw         $t7, PAGE_REC_FRAME($t6)
    lw         $t2, PAGE_REC_AGE($t6)
    beqz       $t7, .Lc2c_evict_next                /* Not loaded: not a candidate. */
     slt        $at, $t0, $t2
    beqz       $at, .Lc2c_evict_next                /* Not older than the best: skip. */
     nop
    or         $t0, $t2, $zero
    or         $t1, $t6, $zero                      /* $t1 = victim record, $s1 = its pool page. */
    or         $s1, $t7, $zero
.Lc2c_evict_next:
    addiu      $t2, $t2, 0x1
    sw         $t2, PAGE_REC_AGE($t6)
    bne        $t6, $gp, .Lc2c_evict_scan
     addiu      $t6, $t6, PAGE_REC_SIZE
    subu       $t0, $t1, $s4
    srl        $t0, $t0, 3                          /* Victim's page number. */
    sw         $zero, PAGE_REC_FRAME($t1)           /* It is no longer loaded. */
    sll        $t0, $t0, PAGE_SHIFT
    addu       $t0, $t0, $fp                        /* Its virtual address. */
    addiu      $t2, $zero, -PAGE_SIZE
    and        $t0, $t0, $t2
    c0_write   $t0, EntryHi                         /* Probe for the entry that maps it. */
    addiu      $t0, $zero, 0x0
    c0_write   $t0, PageMask
    nop
    nop
    nop
    tlbp
    nop
    nop
    c0_read    $t1, Index
    c0_read    $t0, EntryHi
    bltz       $t1, .Lc2c_evict_load                /* Not mapped: nothing to invalidate. */
     nop
    lui        $t1, (ENTRYHI_UNUSED >> 16)
    c0_write   $t1, EntryHi
    c0_write   $zero, EntryLo0
    c0_write   $zero, EntryLo1
    nop
    tlbwi                                           /* Invalidate the pair's entry. */
.Lc2c_evict_load:
    j          func_80005D20
     nop
.Lc2c_fatal:
    j          func_8000777C                        /* Outside the paged region, or D_8002AAE0 set. */
     nop
.size func_80005C2C, . - func_80005C2C

/* func_800061F8: invalidate TLB entries $a0 through $a1.
 *   Inputs:   $a0 = first index, $a1 = last index ($a1 >= $a0).
 *   Outputs:  each entry gets EntryHi 0x80000000 and both pages invalid.
 *   Clobbers: $t0, $t2, $a1; CP0 Index, EntryLo0, EntryLo1.
 *   Keeps:    CP0 EntryHi.
 */
.type func_800061F8, @function
.globl func_800061F8
func_800061F8:
    c0_read    $t0, EntryHi
    lui        $t2, (ENTRYHI_UNUSED >> 16)
    c0_write   $t2, EntryHi
    c0_write   $zero, EntryLo0
    c0_write   $zero, EntryLo1
.L1f8_next:
    c0_write   $a1, Index
    nop
    tlbwi
    nop
    nop
    bne        $a1, $a0, .L1f8_next
     addi       $a1, $a1, -0x1                      /* Trapping addi, as in the original. */
    c0_write   $t0, EntryHi                         /* Restore EntryHi. */
    jr         $ra
     nop
.size func_800061F8, . - func_800061F8

/* Original object alignment. */
    nop
    nop
    nop
