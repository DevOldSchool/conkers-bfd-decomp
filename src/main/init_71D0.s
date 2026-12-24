/* US main: exception entry, interrupt dispatch, thread switch and the fault
 * display. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *           docs/evidence/boundaries/main/main_maintained_assembly.md
 *
 * One original object, ROM 0x71D0:0x8120, eight registered routines:
 *
 *   func_800071D0  exception entry and interrupt dispatch
 *   func_8000777C  fault path, event posting, coprocessor fault, yield
 *   func_800079D8  put a thread on a queue in priority order
 *   func_80007A24  take the first thread off a queue
 *   func_80007A38  switch to the first thread of the run queue
 *   func_80007C74  fault display: hexadecimal word, text, glyph
 *   func_80007DA0  syscall
 *   func_80007DAC  fault display and debugger start
 *
 * The first five follow lib/ultralib/src/os/exceptasm.s block for block,
 * assembled here with every delay slot written out. Where a block
 * corresponds to a label of that file the comment says "SDK: name".
 * Differences from that file found by a block-by-block comparison:
 *
 *   Rare: the entry continues in the 0x10000000 alias of the main code
 *   Rare: all 32 FP registers are saved and restored (the SDK: 16)
 *   Rare: a TLB miss on a load calls func_80005C2C
 *   Rare: a breakpoint goes to the fault path; the SDK's handle_break
 *         (flag, CPU_BREAK event, redispatch) is absent
 *   Rare: the fault path calls the fault display func_80007DAC
 *   The cartridge and peripheral-interface handlers only post their
 *   events, with no callback table; for the peripheral interface that
 *   may be the SDK version, not a change.
 *
 * The comparison was not line by line, so other blocks may differ in detail.
 *
 * Thread fields: offsets up to the FP control word are those of the SDK's
 * OSThread (names are this file's); the FP registers follow as 32 slots of
 * 8 bytes. The event table D_80042910 has one 8-byte record per event:
 * message queue, then message.
 *
 * Keep the CP0 hazard nops and every delay slot unchanged.
 *
 * Four operands of func_80007DAC are written through the reference's
 * symbols for constants (D_63FFFF, D_19EA88, D_1A33E8, D_80004000). The
 * first three keep their relocations, as in the report's target; D_80004000
 * is an absolute value (defined below), as the target has it. All are
 * checked against the ROM.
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
.equ D_80004000, 0x80004000
.equ D_A4040010, 0xA4040010
.equ D_A4300000, 0xA4300000
.equ D_A4300008, 0xA4300008
.equ D_A430000C, 0xA430000C
.equ D_A4400010, 0xA4400010
.equ D_A450000C, 0xA450000C
.equ D_A4600010, 0xA4600010
.equ D_A4800018, 0xA4800018
.section .text, "ax"
.balign 4

/* Thread record. */
.equ THREAD_NEXT,           0x000
.equ THREAD_PRIORITY,       0x004
.equ THREAD_QUEUE,          0x008
.equ THREAD_STATE,          0x010           /* halfword */
.equ THREAD_FLAGS,          0x012           /* halfword */
.equ THREAD_ID,             0x014
.equ THREAD_FP_USED,        0x018
.equ THREAD_AT,             0x020           /* 64-bit integer registers from here */
.equ THREAD_V0,             0x028
.equ THREAD_V1,             0x030
.equ THREAD_A0,             0x038
.equ THREAD_A1,             0x040
.equ THREAD_A2,             0x048
.equ THREAD_A3,             0x050
.equ THREAD_T0,             0x058
.equ THREAD_T1,             0x060
.equ THREAD_T2,             0x068
.equ THREAD_T3,             0x070
.equ THREAD_T4,             0x078
.equ THREAD_T5,             0x080
.equ THREAD_T6,             0x088
.equ THREAD_T7,             0x090
.equ THREAD_S0,             0x098
.equ THREAD_S1,             0x0A0
.equ THREAD_S2,             0x0A8
.equ THREAD_S3,             0x0B0
.equ THREAD_S4,             0x0B8
.equ THREAD_S5,             0x0C0
.equ THREAD_S6,             0x0C8
.equ THREAD_S7,             0x0D0
.equ THREAD_T8,             0x0D8
.equ THREAD_T9,             0x0E0
.equ THREAD_GP,             0x0E8
.equ THREAD_SP,             0x0F0
.equ THREAD_S8,             0x0F8
.equ THREAD_RA,             0x100
.equ THREAD_LO,             0x108
.equ THREAD_HI,             0x110
.equ THREAD_STATUS,         0x118
.equ THREAD_PC,             0x11C
.equ THREAD_CAUSE,          0x120
.equ THREAD_BADVADDR,       0x124
.equ THREAD_RCP_MASK,       0x128
.equ THREAD_FPCSR,          0x12C
.equ THREAD_FPREGS,         0x130           /* $f0-$f31, 8 bytes each */

.equ STATE_STOPPED,         1
.equ STATE_RUNNABLE,        2
.equ STATE_RUNNING,         4
.equ FLAG_FAULT,            2

/* Message queue record used by the event posting. */
.equ MQ_WAITING_THREADS,    0x00
.equ MQ_VALID_COUNT,        0x08
.equ MQ_FIRST,              0x0C
.equ MQ_CAPACITY,           0x10
.equ MQ_MESSAGES,           0x14
.equ EVENT_QUEUE,           0x0
.equ EVENT_MESSAGE,         0x4

/* Event numbers times 8, as passed to the posting routine. */
.equ EVENT_SW1,             0x00
.equ EVENT_SW2,             0x08
.equ EVENT_CART,            0x10
.equ EVENT_COUNTER,         0x18
.equ EVENT_SP,              0x20
.equ EVENT_SI,              0x28
.equ EVENT_AI,              0x30
.equ EVENT_VI,              0x38
.equ EVENT_PI,              0x40
.equ EVENT_DP,              0x48
.equ EVENT_SP_BREAK,        0x58
.equ EVENT_FAULT,           0x60
.equ EVENT_PRENMI,          0x70

/* CP0 Status and Cause. */
.equ STATUS_CU1,            0x20000000
.equ STATUS_EXL,            0x2
.equ STATUS_INT_MASK,       0xFF00
.equ CAUSE_EXC_MASK,        0x7C
.equ EXC_INTERRUPT,         0x00
.equ EXC_TLB_LOAD,          0x08
.equ EXC_TLB_STORE,         0x0C
.equ EXC_BREAK,             0x24
.equ EXC_COP_UNUSABLE,      0x2C
.equ CAUSE_COP_MASK,        0x30000000

/* ROM range the fault display loads. It starts at the debugger overlay's code
 * start in config/overlays.json and ends past that file's code end (0x1A2178). */
.equ DEBUGGER_ROM_START,    0x19EA88
.equ DEBUGGER_ROM_END,      0x1A33E8



/* func_800071D0: exception entry.
 *   Entered by the processor with interrupts off; $k0 and $k1 are free.
 *   Saves the interrupted context in the running thread, then handles
 *   the exception by its code:
 *     interrupt             post an event per source, then reschedule
 *     TLB miss on a load    Rare: func_80005C2C loads the game code page
 *     TLB miss on a store, breakpoint, anything else
 *                           fault path (func_8000777C)
 *     coprocessor unusable  turn the FP unit on for the thread
 *   Leaves through func_80007A38 (eret); it never returns with jr $ra.
 *   SDK: __osExceptionPreamble, then __osException.
 */
.type func_800071D0, @function
.globl func_800071D0
func_800071D0:
    lui        $k0, %hi(D_100071E0)
    addiu      $k0, $k0, %lo(D_100071E0)
    jr         $k0                                  /* Continue through the 0x10000000 alias of the next instruction. */
     nop
.Lexception:
    lui        $k0, %hi(D_80037E40)                 /* $k0 = scratch thread record (SDK: __osThreadSave). */
    addiu      $k0, $k0, %lo(D_80037E40)
    sd         $at, THREAD_AT($k0)
    c0_read    $k1, Status                          /* Status as found. */
    sw         $k1, THREAD_STATUS($k0)
    addiu      $at, $zero, -0x4                     /* Clear the two low Status bits (interrupt enable, exception level). */
    and        $k1, $k1, $at
    c0_write   $k1, Status
    sd         $t0, THREAD_T0($k0)
    sd         $t1, THREAD_T1($k0)
    sd         $t2, THREAD_T2($k0)
    sd         $t3, THREAD_T3($k0)
    sw         $zero, THREAD_FP_USED($k0)           /* FP not saved yet. */
    c0_read    $t0, Cause                           /* Cause is read here and overwritten by the next instruction. */
    or         $t0, $k0, $zero                      /* $t0 = scratch record. */
    lui        $k0, %hi(__osRunningThread)
    lw         $k0, %lo(__osRunningThread)($k0)     /* $k0 = running thread. Move what the scratch record holds: */
    ld         $t1, THREAD_AT($t0)                  /* $at, */
    sd         $t1, THREAD_AT($k0)
    ld         $t1, THREAD_STATUS($t0)              /* Status (the 64-bit copy also moves the word after it), */
    sd         $t1, THREAD_STATUS($k0)
    ld         $t1, THREAD_T0($t0)                  /* $t0, $t1, $t2. */
    sd         $t1, THREAD_T0($k0)
    ld         $t1, THREAD_T1($t0)
    sd         $t1, THREAD_T1($k0)
    ld         $t1, THREAD_T2($t0)
    sd         $t1, THREAD_T2($k0)
    sd         $v0, THREAD_V0($k0)                  /* Everything else straight from the registers. */
    sd         $v1, THREAD_V1($k0)
    sd         $a0, THREAD_A0($k0)
    sd         $a1, THREAD_A1($k0)
    sd         $a2, THREAD_A2($k0)
    sd         $a3, THREAD_A3($k0)
    sd         $t3, THREAD_T3($k0)
    sd         $t4, THREAD_T4($k0)
    sd         $t5, THREAD_T5($k0)
    sd         $t6, THREAD_T6($k0)
    sd         $t7, THREAD_T7($k0)
    sd         $s0, THREAD_S0($k0)
    sd         $s1, THREAD_S1($k0)
    sd         $s2, THREAD_S2($k0)
    sd         $s3, THREAD_S3($k0)
    sd         $s4, THREAD_S4($k0)
    sd         $s5, THREAD_S5($k0)
    sd         $s6, THREAD_S6($k0)
    sd         $s7, THREAD_S7($k0)
    sd         $t8, THREAD_T8($k0)
    sd         $t9, THREAD_T9($k0)
    sd         $gp, THREAD_GP($k0)
    sd         $sp, THREAD_SP($k0)
    sd         $fp, THREAD_S8($k0)
    sd         $ra, THREAD_RA($k0)
    mflo       $t0                                  /* LO, with its two-instruction hazard. */
    nop
    nop
    sd         $t0, THREAD_LO($k0)
    mfhi       $t0
    nop
    nop
    sd         $t0, THREAD_HI($k0)
/* Merge the interrupt-mask bits that the global mask has switched off
 * back into the saved Status.
 */
    lw         $k1, THREAD_STATUS($k0)
    andi       $t1, $k1, 0xFF00
    beqz       $t1, .Lsave_rcp_mask
     nop
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t0, 0x0($t0)
    addiu      $at, $zero, -0x1
    xor        $t0, $t0, $at
    andi       $t0, $t0, 0xFF00
    or         $t1, $t1, $t0
    lui        $at, (0xFFFF00FF >> 16)
    ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    and        $k1, $k1, $at
    or         $k1, $k1, $t1
    sw         $k1, THREAD_STATUS($k0)
/* Same for the RCP interrupt mask. SDK: savercp. */
.Lsave_rcp_mask:
    lui        $t1, %hi(D_A430000C)
    lw         $t1, %lo(D_A430000C)($t1)
    beqz       $t1, .Lstore_rcp_mask
     nop
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t0, 0x0($t0)
    srl        $t0, $t0, 16
    addiu      $at, $zero, -0x1
    xor        $t0, $t0, $at
    andi       $t0, $t0, 0x3F
    lw         $t4, THREAD_RCP_MASK($k0)
    and        $t0, $t0, $t4
    or         $t1, $t1, $t0
.Lstore_rcp_mask:
    sw         $t1, THREAD_RCP_MASK($k0)
    c0_read    $t0, EPC                             /* EPC is the thread's program counter. */
    sw         $t0, THREAD_PC($k0)
    lw         $t0, THREAD_FP_USED($k0)
    beqz       $t0, .Lsave_cause                    /* FP unit never used by this thread: skip its registers. */
     nop
    cfc1       $t0, $31
    nop
    sw         $t0, THREAD_FPCSR($k0)
    sdc1       $f0, (THREAD_FPREGS + 0x130 - 0x130)($k0)
    sdc1       $f1, (THREAD_FPREGS + 0x138 - 0x130)($k0)
    sdc1       $f2, (THREAD_FPREGS + 0x140 - 0x130)($k0)
    sdc1       $f3, (THREAD_FPREGS + 0x148 - 0x130)($k0)
    sdc1       $f4, (THREAD_FPREGS + 0x150 - 0x130)($k0)
    sdc1       $f5, (THREAD_FPREGS + 0x158 - 0x130)($k0)
    sdc1       $f6, (THREAD_FPREGS + 0x160 - 0x130)($k0)
    sdc1       $f7, (THREAD_FPREGS + 0x168 - 0x130)($k0)
    sdc1       $f8, (THREAD_FPREGS + 0x170 - 0x130)($k0)
    sdc1       $f9, (THREAD_FPREGS + 0x178 - 0x130)($k0)
    sdc1       $f10, (THREAD_FPREGS + 0x180 - 0x130)($k0)
    sdc1       $f11, (THREAD_FPREGS + 0x188 - 0x130)($k0)
    sdc1       $f12, (THREAD_FPREGS + 0x190 - 0x130)($k0)
    sdc1       $f13, (THREAD_FPREGS + 0x198 - 0x130)($k0)
    sdc1       $f14, (THREAD_FPREGS + 0x1A0 - 0x130)($k0)
    sdc1       $f15, (THREAD_FPREGS + 0x1A8 - 0x130)($k0)
    sdc1       $f16, (THREAD_FPREGS + 0x1B0 - 0x130)($k0)
    sdc1       $f17, (THREAD_FPREGS + 0x1B8 - 0x130)($k0)
    sdc1       $f18, (THREAD_FPREGS + 0x1C0 - 0x130)($k0)
    sdc1       $f19, (THREAD_FPREGS + 0x1C8 - 0x130)($k0)
    sdc1       $f20, (THREAD_FPREGS + 0x1D0 - 0x130)($k0)
    sdc1       $f21, (THREAD_FPREGS + 0x1D8 - 0x130)($k0)
    sdc1       $f22, (THREAD_FPREGS + 0x1E0 - 0x130)($k0)
    sdc1       $f23, (THREAD_FPREGS + 0x1E8 - 0x130)($k0)
    sdc1       $f24, (THREAD_FPREGS + 0x1F0 - 0x130)($k0)
    sdc1       $f25, (THREAD_FPREGS + 0x1F8 - 0x130)($k0)
    sdc1       $f26, (THREAD_FPREGS + 0x200 - 0x130)($k0)
    sdc1       $f27, (THREAD_FPREGS + 0x208 - 0x130)($k0)
    sdc1       $f28, (THREAD_FPREGS + 0x210 - 0x130)($k0)
    sdc1       $f29, (THREAD_FPREGS + 0x218 - 0x130)($k0)
    sdc1       $f30, (THREAD_FPREGS + 0x220 - 0x130)($k0)
    sdc1       $f31, (THREAD_FPREGS + 0x228 - 0x130)($k0)
.Lsave_cause:
    c0_read    $t0, Cause                           /* Cause. */
    sw         $t0, THREAD_CAUSE($k0)
    addiu      $t1, $zero, STATE_RUNNABLE
    sh         $t1, THREAD_STATE($k0)
    andi       $t1, $t0, CAUSE_EXC_MASK
    addiu      $t2, $zero, EXC_TLB_LOAD
    beq        $t1, $t2, .Ltlb_load_miss
     nop
    addiu      $t2, $zero, EXC_TLB_STORE
    beq        $t1, $t2, .Ltlb_store_miss
     nop
    addiu      $t2, $zero, EXC_BREAK
    beq        $t1, $t2, .Lbreakpoint
     nop
    addiu      $t2, $zero, EXC_COP_UNUSABLE
    beq        $t1, $t2, .Lcop_unusable
     nop
    addiu      $t2, $zero, EXC_INTERRUPT
    bne        $t1, $t2, func_8000777C              /* Not an interrupt either: fault. */
     nop
    and        $s0, $k1, $t0                        /* $s0 = interrupts both pending and enabled. */
/* Dispatch the highest pending interrupt through the two tables.
 * The tables carry this project's names __conkerIntOffTable and
 * __conkerIntTable; their sizes are the SDK's.
 * SDK: next_interrupt.
 */
.Lnext_interrupt:
    andi       $t1, $s0, 0xFF00
    srl        $t2, $t1, 12
    bnez       $t2, .Lint_table_index               /* Any of the four high lines: index by them. */
     nop
    srl        $t2, $t1, 8
    addi       $t2, $t2, 0x10                       /* Else index by the four low lines + 16 (trapping addi, as original). */
.Lint_table_index:
    lui        $at, %hi(__conkerIntOffTable)
    addu       $at, $at, $t2
    lbu        $t2, %lo(__conkerIntOffTable)($at)
    lui        $at, %hi(__conkerIntTable)
    addu       $at, $at, $t2
    lw         $t2, %lo(__conkerIntTable)($at)
    jr         $t2
     nop
.Lint_ip6:
/* Reached through the table. SDK: IP6_Hdlr. Drop the line and go on. */
    addiu      $at, $zero, -0x2001
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
.Lint_ip7:
/* SDK: IP7_Hdlr. */
    addiu      $at, $zero, -0x4001
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
.Lint_counter:
/* SDK: counter. Rewriting Compare clears the timer interrupt. */
    c0_read    $t1, Compare
    c0_write   $t1, Compare
    addiu      $a0, $zero, EVENT_COUNTER
    jal        func_800077B8
     nop
    lui        $at, (0xFFFF7FFF >> 16)
    ori        $at, $at, (0xFFFF7FFF & 0xFFFF)
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
.Lint_cart:
/* SDK: cart. */
    addiu      $a0, $zero, EVENT_CART
    addiu      $at, $zero, -0x801
    and        $s0, $s0, $at
    jal        func_800077B8
     nop
    b          .Lnext_interrupt
     nop
.Lint_rcp:
/* SDK: rcp. One event per pending RCP source, each acknowledged at its
 * own register.
 */
    lui        $s1, %hi(D_A4300008)
    lw         $s1, %lo(D_A4300008)($s1)
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t0, 0x0($t0)
    srl        $t0, $t0, 16
    and        $s1, $s1, $t0                        /* $s1 = pending and enabled RCP sources. */
    andi       $t1, $s1, 0x1                        /* Signal processor. */
    beqz       $t1, .Lrcp_vi
     nop
    andi       $s1, $s1, 0x3E
    lui        $t4, %hi(D_A4040010)
    lw         $t4, %lo(D_A4040010)($t4)
    addiu      $t1, $zero, 0x8
    lui        $at, %hi(D_A4040010)
    sw         $t1, %lo(D_A4040010)($at)            /* Clear its interrupt. */
    andi       $t4, $t4, 0x300
    beqz       $t4, .Lrcp_sp_break
     nop
    addiu      $a0, $zero, EVENT_SP
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
    b          .Lrcp_vi
     nop
.Lrcp_sp_break:
    addiu      $a0, $zero, EVENT_SP_BREAK
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
.Lrcp_vi:
    andi       $t1, $s1, 0x8                        /* Video interface. */
    beqz       $t1, .Lrcp_ai
     nop
    andi       $s1, $s1, 0x37
    lui        $at, %hi(D_A4400010)
    sw         $zero, %lo(D_A4400010)($at)
    addiu      $a0, $zero, EVENT_VI
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
.Lrcp_ai:
    andi       $t1, $s1, 0x4                        /* Audio interface. */
    beqz       $t1, .Lrcp_si
     nop
    andi       $s1, $s1, 0x3B
    addiu      $t1, $zero, 0x1
    lui        $at, %hi(D_A450000C)
    sw         $t1, %lo(D_A450000C)($at)
    addiu      $a0, $zero, EVENT_AI
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
.Lrcp_si:
    andi       $t1, $s1, 0x2                        /* Serial interface. */
    beqz       $t1, .Lrcp_pi
     nop
    andi       $s1, $s1, 0x3D
    lui        $at, %hi(D_A4800018)
    sw         $zero, %lo(D_A4800018)($at)
    addiu      $a0, $zero, EVENT_SI
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
.Lrcp_pi:
    andi       $t1, $s1, 0x10                       /* Peripheral interface. */
    beqz       $t1, .Lrcp_dp
     nop
    andi       $s1, $s1, 0x2F
    addiu      $t1, $zero, 0x2
    lui        $at, %hi(D_A4600010)
    sw         $t1, %lo(D_A4600010)($at)
    addiu      $a0, $zero, EVENT_PI
    jal        func_800077B8
     nop
    beqz       $s1, .Lrcp_done
     nop
.Lrcp_dp:
    andi       $t1, $s1, 0x20                       /* Display processor. */
    beqz       $t1, .Lrcp_done
     nop
    andi       $s1, $s1, 0x1F
    addiu      $t1, $zero, 0x800
    lui        $at, %hi(D_A4300000)
    sw         $t1, %lo(D_A4300000)($at)
    addiu      $a0, $zero, EVENT_DP
    jal        func_800077B8
     nop
.Lrcp_done:
    addiu      $at, $zero, -0x401
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
.Lint_prenmi:
/* SDK: prenmi. Mask the line in the thread's Status; post the event
 * only the first time.
 */
    lw         $k1, THREAD_STATUS($k0)
    addiu      $at, $zero, -0x1001
    and        $k1, $k1, $at
    sw         $k1, THREAD_STATUS($k0)
    lui        $t1, %hi(__osShutdown)
    addiu      $t1, $t1, %lo(__osShutdown)
    lw         $t2, 0x0($t1)
    beqz       $t2, .Lprenmi_first
     nop
    addiu      $at, $zero, -0x1001
    and        $s0, $s0, $at
    b          .Lreschedule
     nop
.Lprenmi_first:
    addiu      $t2, $zero, 0x1
    sw         $t2, 0x0($t1)
    addiu      $a0, $zero, EVENT_PRENMI
    jal        func_800077B8
     nop
    addiu      $at, $zero, -0x1001
    and        $s0, $s0, $at
    lui        $t2, %hi(__osRunQueue)
    lw         $t2, %lo(__osRunQueue)($t2)
    lw         $k1, THREAD_STATUS($t2)              /* Mask the line for the first thread of the run queue too. */
    addiu      $at, $zero, -0x1001
    and        $k1, $k1, $at
    sw         $k1, THREAD_STATUS($t2)
    b          .Lreschedule
     nop
.Lint_sw2:
/* SDK: sw2. Clear the software interrupt in Cause and post it. */
    addiu      $at, $zero, -0x201
    and        $t0, $t0, $at
    c0_write   $t0, Cause
    addiu      $a0, $zero, EVENT_SW2
    jal        func_800077B8
     nop
    addiu      $at, $zero, -0x201
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
.Lint_sw1:
/* SDK: sw1. */
    addiu      $at, $zero, -0x101
    and        $t0, $t0, $at
    c0_write   $t0, Cause
    addiu      $a0, $zero, EVENT_SW1
    jal        func_800077B8
     nop
    addiu      $at, $zero, -0x101
    and        $s0, $s0, $at
    b          .Lnext_interrupt
     nop
/* Rare: a TLB miss on a load is a demand-paging request. */
.Ltlb_load_miss:
    jal        func_80005C2C
     nop
    b          .Lreschedule
     nop
/* A TLB miss on a store is a fault, as in the SDK. Rare: so is a
 * breakpoint.
 */
.Ltlb_store_miss:
    j          func_8000777C
     nop
.Lbreakpoint:
    j          func_8000777C
     nop
/* SDK: redispatch. Run the interrupted thread again unless a thread
 * of higher priority is ready.
 */
.Lreschedule:
    lw         $t1, THREAD_PRIORITY($k0)
    lui        $t2, %hi(__osRunQueue)
    lw         $t2, %lo(__osRunQueue)($t2)
    lw         $t3, THREAD_PRIORITY($t2)
    slt        $at, $t1, $t3
    beqz       $at, .Lrun_interrupted_first
     nop
    or         $a1, $k0, $zero
    lui        $a0, %hi(__osRunQueue)
    addiu      $a0, $a0, %lo(__osRunQueue)
    jal        func_800079D8                        /* Queue it by priority ... */
     nop
    j          func_80007A38                        /* ... and switch. */
     nop
/* SDK: enqueueRunning. Put the interrupted thread at the head of the
 * run queue. Also the continuation that func_80007DAC can install
 * as its return address (through the alias D_10007760).
 */
.Lrun_interrupted_first:
    lui        $t1, %hi(__osRunQueue)
    addiu      $t1, $t1, %lo(__osRunQueue)
    lw         $t2, 0x0($t1)
    sw         $t2, THREAD_NEXT($k0)
    sw         $k0, 0x0($t1)
    j          func_80007A38
     nop
.size func_800071D0, . - func_800071D0

/* func_8000777C: fault path. SDK: panic.
 *   Entered by jump with $k0 = the faulting thread.
 *   Marks the thread stopped and faulted, Rare: shows the fault display
 *   (func_80007DAC), posts the fault event and switches thread. When
 *   func_80007DAC replaces its return address, the event is not posted
 *   and the thread is put back on the run queue instead.
 */
.type func_8000777C, @function
.globl func_8000777C
func_8000777C:
    lui        $at, %hi(__osFaultedThread)
    sw         $k0, %lo(__osFaultedThread)($at)
    addiu      $t1, $zero, STATE_STOPPED
    sh         $t1, THREAD_STATE($k0)
    addiu      $t1, $zero, FLAG_FAULT
    sh         $t1, THREAD_FLAGS($k0)
    c0_read    $t2, BadVAddr
    sw         $t2, THREAD_BADVADDR($k0)
    jal        func_80007DAC                        /* Rare: fault display. */
     nop
    addiu      $a0, $zero, EVENT_FAULT
    jal        func_800077B8
     nop
    j          func_80007A38
     nop
/* func_800077B8: post an event. SDK: send_mesg.
 *   Inputs:   $a0 = event number * 8.
 *   Returns through $s2, where it keeps $ra across its calls.
 *   Does nothing when the event has no queue or the queue is full.
 */
.globl func_800077B8
func_800077B8:
    or         $s2, $ra, $zero
    lui        $t2, %hi(D_80042910)
    addiu      $t2, $t2, %lo(D_80042910)
    addu       $t2, $t2, $a0
    lw         $t1, EVENT_QUEUE($t2)
    beqz       $t1, .Lpost_done
     nop
    lw         $t3, MQ_VALID_COUNT($t1)
    lw         $t4, MQ_CAPACITY($t1)
    slt        $at, $t3, $t4
    beqz       $at, .Lpost_done
     nop
/* Slot = (first + count) mod capacity. The break instructions are the
 * assembler's usual guards round a division.
 */
    lw         $t5, MQ_FIRST($t1)
    addu       $t5, $t5, $t3
    div        $zero, $t5, $t4
    bnez       $t4, .Lpost_div_nonzero
     nop
    break      7
.Lpost_div_nonzero:
    addiu      $at, $zero, -0x1
    bne        $t4, $at, .Lpost_div_ok
     lui        $at, (0x80000000 >> 16)
    bne        $t5, $at, .Lpost_div_ok
     nop
    break      6
.Lpost_div_ok:
    mfhi       $t5
    nop
    nop
    lw         $t4, MQ_MESSAGES($t1)
    sll        $t5, $t5, 2
    addu       $t4, $t4, $t5
    lw         $t5, EVENT_MESSAGE($t2)
    sw         $t5, 0x0($t4)                        /* Store the event's message. */
    addiu      $t2, $t3, 0x1
    sw         $t2, MQ_VALID_COUNT($t1)
    lw         $t2, MQ_WAITING_THREADS($t1)
    lw         $t3, 0x0($t2)
    beqz       $t3, .Lpost_done                     /* No thread waits on the queue: done. */
     nop
    or         $a0, $t1, $zero
    jal        func_80007A24                        /* Wake the first waiting thread: off the queue ... */
     nop
    or         $t2, $v0, $zero
    or         $a1, $t2, $zero
    lui        $a0, %hi(__osRunQueue)
    addiu      $a0, $a0, %lo(__osRunQueue)
    jal        func_800079D8                        /* ... and onto the run queue. */
     nop
.Lpost_done:
    jr         $s2
     nop
/* SDK: handle_CpU. Only coprocessor 1 is expected; anything else is a
 * fault. Mark the thread as an FP user and let it run again.
 */
.Lcop_unusable:
    lui        $at, (CAUSE_COP_MASK >> 16)
    and        $t1, $t0, $at
    srl        $t1, $t1, 28
    addiu      $t2, $zero, 0x1
    bne        $t1, $t2, func_8000777C
     nop
    addiu      $t1, $zero, 0x1
    sw         $t1, THREAD_FP_USED($k0)
    lw         $k1, THREAD_STATUS($k0)
    lui        $at, (STATUS_CU1 >> 16)
    or         $k1, $k1, $at
    sw         $k1, THREAD_STATUS($k0)
    b          .Lrun_interrupted_first
     nop
.Lenqueue_and_yield:
/* SDK: __osEnqueueAndYield. $a0 = queue to wait on, or 0. The boundary
 * note lists SDK call sites (0x22B8C, 0x22C6C, 0x22E74); they are not
 * shown by this file.
 *   Saves the callee-saved state of the running thread as a voluntary
 *   switch (program counter = $ra), queues it and switches thread.
 */
    lui        $a1, %hi(__osRunningThread)
    lw         $a1, %lo(__osRunningThread)($a1)
    c0_read    $t0, Status
    ori        $t0, $t0, STATUS_EXL
    sw         $t0, THREAD_STATUS($a1)
    sd         $s0, THREAD_S0($a1)
    sd         $s1, THREAD_S1($a1)
    sd         $s2, THREAD_S2($a1)
    sd         $s3, THREAD_S3($a1)
    sd         $s4, THREAD_S4($a1)
    sd         $s5, THREAD_S5($a1)
    sd         $s6, THREAD_S6($a1)
    sd         $s7, THREAD_S7($a1)
    sd         $gp, THREAD_GP($a1)
    sd         $sp, THREAD_SP($a1)
    sd         $fp, THREAD_S8($a1)
    sd         $ra, THREAD_RA($a1)
    sw         $ra, THREAD_PC($a1)
    lw         $k1, THREAD_FP_USED($a1)
    beqz       $k1, .Lyield_status
     nop
    cfc1       $k1, $31
    nop
    sw         $k1, THREAD_FPCSR($a1)
    sdc1       $f20, (THREAD_FPREGS + 0x1D0 - 0x130)($a1)
    sdc1       $f21, (THREAD_FPREGS + 0x1D8 - 0x130)($a1)
    sdc1       $f22, (THREAD_FPREGS + 0x1E0 - 0x130)($a1)
    sdc1       $f23, (THREAD_FPREGS + 0x1E8 - 0x130)($a1)
    sdc1       $f24, (THREAD_FPREGS + 0x1F0 - 0x130)($a1)
    sdc1       $f25, (THREAD_FPREGS + 0x1F8 - 0x130)($a1)
    sdc1       $f26, (THREAD_FPREGS + 0x200 - 0x130)($a1)
    sdc1       $f27, (THREAD_FPREGS + 0x208 - 0x130)($a1)
    sdc1       $f28, (THREAD_FPREGS + 0x210 - 0x130)($a1)
    sdc1       $f29, (THREAD_FPREGS + 0x218 - 0x130)($a1)
    sdc1       $f30, (THREAD_FPREGS + 0x220 - 0x130)($a1)
    sdc1       $f31, (THREAD_FPREGS + 0x228 - 0x130)($a1)
.Lyield_status:
    lw         $k1, THREAD_STATUS($a1)
    andi       $t1, $k1, 0xFF00
    beqz       $t1, .Lyield_rcp_mask
     nop
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t0, 0x0($t0)
    addiu      $at, $zero, -0x1
    xor        $t0, $t0, $at
    andi       $t0, $t0, 0xFF00
    or         $t1, $t1, $t0
    lui        $at, (0xFFFF00FF >> 16)
    ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    and        $k1, $k1, $at
    or         $k1, $k1, $t1
    sw         $k1, THREAD_STATUS($a1)
.Lyield_rcp_mask:
    lui        $k1, %hi(D_A430000C)
    lw         $k1, %lo(D_A430000C)($k1)
    beqz       $k1, .Lyield_store_rcp
     nop
    lui        $k0, %hi(__OSGlobalIntMask)
    addiu      $k0, $k0, %lo(__OSGlobalIntMask)
    lw         $k0, 0x0($k0)
    srl        $k0, $k0, 16
    addiu      $at, $zero, -0x1
    xor        $k0, $k0, $at
    andi       $k0, $k0, 0x3F
    lw         $t0, THREAD_RCP_MASK($a1)
    and        $k0, $k0, $t0
    or         $k1, $k1, $k0
.Lyield_store_rcp:
    sw         $k1, THREAD_RCP_MASK($a1)
    beqz       $a0, .Lyield_switch
     nop
    jal        func_800079D8
     nop
.Lyield_switch:
    j          func_80007A38
     nop
.size func_8000777C, . - func_8000777C

/* func_800079D8: insert a thread into a queue, before the first thread
 * of lower priority. SDK: __osEnqueueThread, instruction for instruction.
 *   Inputs:   $a0 = queue, $a1 = thread.
 *   Clobbers: $at, $t6-$t9.
 */
.type func_800079D8, @function
.globl func_800079D8
func_800079D8:
    or         $t9, $a0, $zero
    lw         $t8, THREAD_NEXT($a0)
    lw         $t7, THREAD_PRIORITY($a1)
    lw         $t6, THREAD_PRIORITY($t8)
    slt        $at, $t6, $t7
    bnez       $at, .Lenqueue_here
     nop
.Lenqueue_walk:
    or         $t9, $t8, $zero
    lw         $t8, THREAD_NEXT($t8)
    lw         $t6, THREAD_PRIORITY($t8)
    slt        $at, $t6, $t7
    beqz       $at, .Lenqueue_walk
     nop
.Lenqueue_here:
    lw         $t8, THREAD_NEXT($t9)
    sw         $t8, THREAD_NEXT($a1)
    sw         $a1, THREAD_NEXT($t9)
    sw         $a0, THREAD_QUEUE($a1)
    jr         $ra
     nop
.size func_800079D8, . - func_800079D8

/* func_80007A24: remove and return the first thread of a queue.
 * SDK: __osPopThread, instruction for instruction.
 *   Inputs:   $a0 = queue.   Outputs: $v0 = thread.   Clobbers: $t9.
 */
.type func_80007A24, @function
.globl func_80007A24
func_80007A24:
    lw         $v0, 0x0($a0)
    lw         $t9, THREAD_NEXT($v0)
    sw         $t9, 0x0($a0)
    jr         $ra
     nop
.size func_80007A24, . - func_80007A24

/* func_80007A38: switch to the first thread of the run queue.
 * SDK: __osDispatchThread.
 *   Entered by jump. Restores the thread's whole context and leaves
 *   with eret.
 */
.type func_80007A38, @function
.globl func_80007A38
func_80007A38:
    lui        $a0, %hi(__osRunQueue)
    addiu      $a0, $a0, %lo(__osRunQueue)
    jal        func_80007A24
     nop
    lui        $at, %hi(__osRunningThread)
    sw         $v0, %lo(__osRunningThread)($at)
    addiu      $t0, $zero, STATE_RUNNING
    sh         $t0, THREAD_STATE($v0)
    or         $k0, $v0, $zero
    lw         $k1, THREAD_STATUS($k0)
    lui        $t0, %hi(__OSGlobalIntMask)
    addiu      $t0, $t0, %lo(__OSGlobalIntMask)
    lw         $t0, 0x0($t0)
    andi       $t0, $t0, 0xFF00
    andi       $t1, $k1, 0xFF00
    and        $t1, $t1, $t0
    lui        $at, (0xFFFF00FF >> 16)
    ori        $at, $at, (0xFFFF00FF & 0xFFFF)
    and        $k1, $k1, $at
    or         $k1, $k1, $t1                        /* Its Status, with only the globally enabled interrupt lines. */
    c0_write   $k1, Status
    ld         $at, THREAD_AT($k0)
    ld         $v0, THREAD_V0($k0)
    ld         $v1, THREAD_V1($k0)
    ld         $a0, THREAD_A0($k0)
    ld         $a1, THREAD_A1($k0)
    ld         $a2, THREAD_A2($k0)
    ld         $a3, THREAD_A3($k0)
    ld         $t0, THREAD_T0($k0)
    ld         $t1, THREAD_T1($k0)
    ld         $t2, THREAD_T2($k0)
    ld         $t3, THREAD_T3($k0)
    ld         $t4, THREAD_T4($k0)
    ld         $t5, THREAD_T5($k0)
    ld         $t6, THREAD_T6($k0)
    ld         $t7, THREAD_T7($k0)
    ld         $s0, THREAD_S0($k0)
    ld         $s1, THREAD_S1($k0)
    ld         $s2, THREAD_S2($k0)
    ld         $s3, THREAD_S3($k0)
    ld         $s4, THREAD_S4($k0)
    ld         $s5, THREAD_S5($k0)
    ld         $s6, THREAD_S6($k0)
    ld         $s7, THREAD_S7($k0)
    ld         $t8, THREAD_T8($k0)
    ld         $t9, THREAD_T9($k0)
    ld         $gp, THREAD_GP($k0)
    ld         $sp, THREAD_SP($k0)
    ld         $fp, THREAD_S8($k0)
    ld         $ra, THREAD_RA($k0)
    ld         $k1, THREAD_LO($k0)
    mtlo       $k1
    ld         $k1, THREAD_HI($k0)
    mthi       $k1
    lw         $k1, THREAD_PC($k0)
    c0_write   $k1, EPC                             /* Resume address. */
    lw         $k1, THREAD_FP_USED($k0)
    beqz       $k1, .Ldispatch_rcp_mask
     nop
    lw         $k1, THREAD_FPCSR($k0)
    ctc1       $k1, $31
    ldc1       $f0, (THREAD_FPREGS + 0x130 - 0x130)($k0)
    ldc1       $f1, (THREAD_FPREGS + 0x138 - 0x130)($k0)
    ldc1       $f2, (THREAD_FPREGS + 0x140 - 0x130)($k0)
    ldc1       $f3, (THREAD_FPREGS + 0x148 - 0x130)($k0)
    ldc1       $f4, (THREAD_FPREGS + 0x150 - 0x130)($k0)
    ldc1       $f5, (THREAD_FPREGS + 0x158 - 0x130)($k0)
    ldc1       $f6, (THREAD_FPREGS + 0x160 - 0x130)($k0)
    ldc1       $f7, (THREAD_FPREGS + 0x168 - 0x130)($k0)
    ldc1       $f8, (THREAD_FPREGS + 0x170 - 0x130)($k0)
    ldc1       $f9, (THREAD_FPREGS + 0x178 - 0x130)($k0)
    ldc1       $f10, (THREAD_FPREGS + 0x180 - 0x130)($k0)
    ldc1       $f11, (THREAD_FPREGS + 0x188 - 0x130)($k0)
    ldc1       $f12, (THREAD_FPREGS + 0x190 - 0x130)($k0)
    ldc1       $f13, (THREAD_FPREGS + 0x198 - 0x130)($k0)
    ldc1       $f14, (THREAD_FPREGS + 0x1A0 - 0x130)($k0)
    ldc1       $f15, (THREAD_FPREGS + 0x1A8 - 0x130)($k0)
    ldc1       $f16, (THREAD_FPREGS + 0x1B0 - 0x130)($k0)
    ldc1       $f17, (THREAD_FPREGS + 0x1B8 - 0x130)($k0)
    ldc1       $f18, (THREAD_FPREGS + 0x1C0 - 0x130)($k0)
    ldc1       $f19, (THREAD_FPREGS + 0x1C8 - 0x130)($k0)
    ldc1       $f20, (THREAD_FPREGS + 0x1D0 - 0x130)($k0)
    ldc1       $f21, (THREAD_FPREGS + 0x1D8 - 0x130)($k0)
    ldc1       $f22, (THREAD_FPREGS + 0x1E0 - 0x130)($k0)
    ldc1       $f23, (THREAD_FPREGS + 0x1E8 - 0x130)($k0)
    ldc1       $f24, (THREAD_FPREGS + 0x1F0 - 0x130)($k0)
    ldc1       $f25, (THREAD_FPREGS + 0x1F8 - 0x130)($k0)
    ldc1       $f26, (THREAD_FPREGS + 0x200 - 0x130)($k0)
    ldc1       $f27, (THREAD_FPREGS + 0x208 - 0x130)($k0)
    ldc1       $f28, (THREAD_FPREGS + 0x210 - 0x130)($k0)
    ldc1       $f29, (THREAD_FPREGS + 0x218 - 0x130)($k0)
    ldc1       $f30, (THREAD_FPREGS + 0x220 - 0x130)($k0)
    ldc1       $f31, (THREAD_FPREGS + 0x228 - 0x130)($k0)
/* Set the RCP interrupt mask from the thread's and the global mask,
 * through the table at D_8002C850.
 */
.Ldispatch_rcp_mask:
    lw         $k1, THREAD_RCP_MASK($k0)
    lui        $k0, %hi(__OSGlobalIntMask)
    addiu      $k0, $k0, %lo(__OSGlobalIntMask)
    lw         $k0, 0x0($k0)
    srl        $k0, $k0, 16
    and        $k1, $k1, $k0
    sll        $k1, $k1, 1
    lui        $k0, %hi(D_8002C850)
    addiu      $k0, $k0, %lo(D_8002C850)
    addu       $k1, $k1, $k0
    lhu        $k1, 0x0($k1)
    lui        $k0, %hi(D_A430000C)
    addiu      $k0, $k0, %lo(D_A430000C)
    sw         $k1, 0x0($k0)
    nop
    nop
    nop
    nop
    eret                                            /* Back into the thread. */
.Lthread_return:
/* SDK: __osCleanupThread. A thread whose entry routine returns comes
 * here and destroys itself (func_80026150 with 0).
 */
    or         $a0, $zero, $zero
    jal        func_80026150
     nop
.Ldisplay_cursor:
/* Rare: fault display helper, called with jalr $t3 through the alias
 * D_10007C04, returns with jr $t3.
 *   Inputs:   $a0 = position: row in the bits above the low five,
 *             column in the low five.
 *   Outputs:  $t1 = address in the first buffer of D_8002AAE8,
 *             $t2 = second buffer minus first, $t4 = glyph table D_8002AC84.
 *   When D_8002AAE8 holds no buffers it returns with jr $ra instead,
 *   that is to the caller of the routine that called it.
 */
    lui        $t2, %hi(D_8002AAE8)
    addiu      $t2, $t2, %lo(D_8002AAE8)
    beqz       $t2, .Ldisplay_none
     nop
    lw         $t1, 0x0($t2)
    beqz       $t1, .Ldisplay_none
     nop
    lw         $t2, 0x4($t2)
    beqz       $t2, .Ldisplay_none
     nop
    sub        $t2, $t2, $t1                        /* Trapping sub, as original. */
    andi       $t0, $a0, 0xFFE0
    sll        $t4, $t0, 4
    addu       $t1, $t1, $t4
    sll        $t4, $t0, 1
    addu       $t1, $t1, $t4
    sll        $t0, $t0, 7
    addu       $t1, $t1, $t0
    andi       $t0, $a0, 0x1F
    sll        $t0, $t0, 4
    addu       $t1, $t1, $t0
    addiu      $t1, $t1, 0x4A0
    lui        $t4, %hi(D_8002AC84)
    addiu      $t4, $t4, %lo(D_8002AC84)
    jr         $t3
     nop
.Ldisplay_none:
    jr         $ra
     nop
.size func_80007A38, . - func_80007A38

/* func_80007C74: draw a word as eight hexadecimal digits.
 *   Inputs:   $a0 = position, $a1 = the word.
 *   Outputs:  $v0 = the drawing address left after the eighth digit.
 *   Keeps its return address in $a1 and returns with jr $a1.
 *   Digits are drawn from the lowest, right to left.
 */
.type func_80007C74, @function
.globl func_80007C74
func_80007C74:
    addi       $a0, $a0, 0x9
    lui        $t0, %hi(D_10007C04)
    addiu      $t0, $t0, %lo(D_10007C04)
    jalr       $t3, $t0
     nop
    addi       $a0, $a0, -0x9
    or         $v1, $a1, $zero
    or         $a1, $ra, $zero
    addiu      $v0, $zero, 0x8
.Lhex_digit:
    andi       $t3, $v1, 0xF
    addi       $t3, $t3, 0x9                        /* Glyph number of the digit (trapping addi, as original). */
    srl        $v1, $v1, 4
    jal        func_80007D28
     addi       $t1, $t1, -0x20
    addiu      $v0, $v0, -0x1
    bnez       $v0, .Lhex_digit
     nop
    or         $v0, $t1, $zero
    jr         $a1
     nop
/* func_80007CC4: draw a zero-terminated text.
 *   Inputs:   $a0 = position, $a1 = text.
 *   Keeps its return address in $a1 and returns with jr $a1.
 */
.globl func_80007CC4
func_80007CC4:
    lui        $t0, %hi(D_10007C04)
    addiu      $t0, $t0, %lo(D_10007C04)
    jalr       $t3, $t0
     nop
    or         $v1, $a1, $zero
    or         $a1, $ra, $zero
    lb         $t3, 0x0($v1)
    beqz       $t3, .Ltext_done
     nop
.Ltext_char:
    addi       $t5, $t3, -0x41
    bltz       $t5, .Ltext_not_letter
     nop
    addi       $t3, $t3, -0x7
.Ltext_not_letter:
    addi       $t3, $t3, -0x27
    bgez       $t3, .Ltext_glyph
     nop
    or         $t3, $zero, $zero                    /* Anything below the first glyph draws glyph 0. */
.Ltext_glyph:
    addiu      $v1, $v1, 0x1
    jal        func_80007D28
     nop
    lb         $t3, 0x0($v1)
    bnez       $t3, .Ltext_char
     nop
.Ltext_done:
    jr         $a1
     nop
/* func_80007D28: draw one 8x8 glyph into both buffers.
 *   Inputs:   $t3 = glyph number, $t1 = address in the first buffer,
 *             $t2 = second buffer minus first, $t4 = glyph table.
 *   Outputs:  $t1 advanced by one glyph (0x10 bytes).
 *   Clobbers: $at, $a2, $a3, $t3, $t5-$t8.
 */
.globl func_80007D28
func_80007D28:
    addiu      $a2, $zero, 0x8
    or         $t7, $t1, $zero
    addu       $t8, $t2, $t7
    sll        $t3, $t3, 3
    addu       $t6, $t4, $t3
.Lglyph_row:
    addiu      $a3, $zero, 0x8
    lbu        $t5, 0x0($t6)
.Lglyph_pixel:
    andi       $at, $t5, 0x80
    addiu      $t3, $zero, -0x1                     /* Set bit: 0xFFFF. */
    bnez       $at, .Lglyph_store
     nop
    lui        $t3, (0x10001 >> 16)                 /* Clear bit: 0x0001 (the low half of this constant). */
    ori        $t3, $t3, (0x10001 & 0xFFFF)
.Lglyph_store:
    sh         $t3, 0x0($t7)
    sh         $t3, 0x0($t8)
    addiu      $t7, $t7, 0x2
    addiu      $t8, $t8, 0x2
    addiu      $a3, $a3, -0x1
    sll        $t5, $t5, 1
    bnez       $a3, .Lglyph_pixel
     nop
    addiu      $t6, $t6, 0x1
    addiu      $a2, $a2, -0x1
    addiu      $t7, $t7, 0x238                      /* Next row: 8 pixels drawn + 0x238 = one line of 0x248 bytes. */
    addiu      $t8, $t8, 0x238
    bnez       $a2, .Lglyph_row
     nop
    addiu      $t1, $t1, 0x10
    jr         $ra
     nop
.size func_80007C74, . - func_80007C74

/* func_80007DA0: raise a system-call exception. func_800071D0 has no
 * case for it, so it takes the fault path; the jr $ra runs only if the
 * thread is resumed after the syscall.
 */
.type func_80007DA0, @function
.globl func_80007DA0
func_80007DA0:
    syscall    0
    jr         $ra
     nop
.size func_80007DA0, . - func_80007DA0

/* func_80007DAC: Rare's fault display.
 *   Entered by jal from the fault path with $k0 = the faulting thread.
 *   Keeps $sp and $ra in D_8003C8FC and D_8003C8F8 and returns through
 *   the stored address, which it may replace (see below).
 *   Does nothing unless bit 0x2000 of D_800E9D00 is set.
 *   Otherwise, while the display position D_8002AE34 is below 0x240 (at
 *   or above it only one text is drawn), it draws the thread's program counter, Cause, Status,
 *   fault address, $ra and id, and the word at D_8003C8E0; then loads
 *   ROM 0x19EA88-0x1A33E8 (the debugger overlay's range) into memory,
 *   maps it at 0x16000000 and calls into it.
 *   The purposes of the SDK and main routines it calls (func_80026250,
 *   func_80024F10, func_80023850, func_800262C0, func_800262D0,
 *   func_80026310, func_80022D10, func_80022C90, func_80001420) are
 *   not established in this file.
 */
.type func_80007DAC, @function
.globl func_80007DAC
func_80007DAC:
    lui        $at, %hi(D_8003C8FC)
    sw         $sp, %lo(D_8003C8FC)($at)
    lui        $at, %hi(D_8003C8F8)
    sw         $ra, %lo(D_8003C8F8)($at)
    or         $s1, $ra, $zero
    lui        $t1, %hi(D_800E9D00)
    lw         $t1, %lo(D_800E9D00)($t1)
    andi       $t1, $t1, 0x2000
    beqz       $t1, .Lfault_return
     nop
    lui        $t1, %hi(D_63FFFF)                   /* Count 0x640000 down to 0, a delay: lui 0x64, then add -1 (the */
.Lfault_delay:
    addiu      $t1, $t1, %lo(D_63FFFF)              /* reference writes the pair as its symbol D_63FFFF). */
    bnez       $t1, .Lfault_delay
     nop
    or         $a2, $ra, $zero
    or         $a0, $zero, $zero
    jal        func_80026250
     nop
    or         $a0, $a2, $zero
    lui        $a0, %hi(D_8002AE34)
    lw         $a0, %lo(D_8002AE34)($a0)
    slti       $at, $a0, 0x240                      /* D_8002AE34 = next display position; at 0x240 or more only a */
    bnez       $at, .Lfault_show_thread
     nop                                            /* text is drawn and the routine returns. */
    lui        $a1, %hi(D_8002AE1F)
    addiu      $a1, $a1, %lo(D_8002AE1F)
    addiu      $a0, $zero, 0x307
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
    lui        $ra, %hi(D_8003C8F8)
    lw         $ra, %lo(D_8003C8F8)($ra)
    jr         $ra
     nop
.Lfault_show_thread:
    lw         $a1, THREAD_PC($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lw         $a1, THREAD_CAUSE($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lw         $a1, THREAD_STATUS($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lw         $a1, THREAD_BADVADDR($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    ld         $a1, THREAD_RA($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lw         $a1, THREAD_ID($k0)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lui        $a1, %hi(D_8003C8E0)
    lw         $a1, %lo(D_8003C8E0)($a1)
    jal        func_80007C74
     nop
    addi       $a0, $a0, 0x20
    lui        $at, %hi(D_8002AE34)                 /* Remember the position for the next fault. */
    sw         $a0, %lo(D_8002AE34)($at)
    lui        $a1, %hi(D_8002ADFF)
    addiu      $a1, $a1, %lo(D_8002ADFF)
    addiu      $a0, $zero, 0x56
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
    lui        $s6, %hi(D_A4600010)
    lw         $s6, %lo(D_A4600010)($s6)            /* $s6 = peripheral-interface status before the load. */
    lui        $s1, %hi(D_8003BE74)
    lw         $s1, %lo(D_8003BE74)($s1)
    lui        $at, (0xFFFF0000 >> 16)
    and        $s1, $s1, $at
    lui        $at, (0x80010000 >> 16)
    add        $s1, $s1, $at                        /* $s1 = (pool address & 0xFFFF0000) + 0x80010000 (trapping add). */
    lui        $a1, %hi(D_16005958)
    addiu      $a1, $a1, %lo(D_16005958)
    lui        $a0, (0x16000000 >> 16)
    subu       $a1, $a1, $a0
    addu       $sp, $a1, $s1                        /* New stack: $s1 + (D_16005958 - 0x16000000), past the bytes loaded. */
    or         $a1, $s1, $zero
    addiu      $a0, $zero, 0x76
    jal        func_80007C74
     nop
    jal        func_80024F10
     nop
    addiu      $a0, $zero, 0x0
    lui        $a1, %hi(D_19EA88)                   /* D_19EA88 = DEBUGGER_ROM_START. */
    addiu      $a1, $a1, %lo(D_19EA88)
    or         $a2, $s1, $zero
    lui        $at, (0x80000000 >> 16)
    or         $a2, $a2, $at
    lui        $a3, %hi(D_1A33E8)                   /* D_1A33E8 = DEBUGGER_ROM_END. */
    addiu      $a3, $a3, %lo(D_1A33E8)
    subu       $a3, $a3, $a1
    jal        func_80023850                        /* func_80023850(0, ROM start, $s1 | 0x80000000, length) */
     nop
    andi       $t0, $v0, 0x5
    beqz       $t0, .Lfault_wait_load
     nop
    lui        $a1, %hi(D_8002AE0D)
    addiu      $a1, $a1, %lo(D_8002AE0D)
    addiu      $a0, $zero, 0x96
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
/* func_80007F70: bit 0 or 2 of func_80023850's result was set; a text
 * has been drawn and execution stays here.
 */
.globl func_80007F70
func_80007F70:
    j          func_80007F70
     nop
.Lfault_wait_load:
    jal        func_800262C0
     nop
    andi       $t0, $v0, 0x1
    bnez       $t0, .Lfault_wait_load               /* Wait while bit 0 of func_800262C0's result is set. */
     nop
    bnez       $s6, .Lfault_loaded
     nop
    addiu      $t0, $zero, 0x2
    lui        $at, %hi(D_A4600010)
    sw         $t0, %lo(D_A4600010)($at)
.Lfault_loaded:
    lui        $a1, %hi(D_8002AE06)
    addiu      $a1, $a1, %lo(D_8002AE06)
    addiu      $a0, $zero, 0x96
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
    addiu      $a0, $zero, 0xF
    jal        func_800262D0
     nop
    addiu      $sp, $sp, -0x18
    addiu      $a0, $zero, 0xF
    lui        $a1, (0x1E000 >> 16)
    ori        $a1, $a1, (0x1E000 & 0xFFFF)
    lui        $a2, %hi(func_16000000)
    addiu      $a2, $a2, %lo(func_16000000)
    lui        $at, (0xFFFFFFF >> 16)
    ori        $at, $at, (0xFFFFFFF & 0xFFFF)
    and        $a3, $s1, $at
    lui        $t0, (0x10000 >> 16)
    add        $t0, $a3, $t0
    sw         $t0, 0x10($sp)
    addiu      $t0, $zero, -0x1
    sw         $t0, 0x14($sp)
    jal        func_80026310                        /* func_80026310(15, 0x1E000, 0x16000000, pool & 0x0FFFFFFF, + 0x10000, -1) */
     nop
    addiu      $sp, $sp, 0x18
    lui        $a0, %hi(func_16000000)
    addiu      $a0, $a0, %lo(func_16000000)
    lui        $a1, (0x40000 >> 16)
    jal        func_80022D10
     nop
    lui        $a0, %hi(func_16000000)
    addiu      $a0, $a0, %lo(func_16000000)
    lui        $a1, (0x40000 >> 16)
    jal        func_80022C90
     nop
    lui        $t0, %hi(func_16000B14)
    addiu      $t0, $t0, %lo(func_16000B14)
    lw         $t0, 0x0($t0)
    or         $a1, $t0, $zero
    addiu      $a0, $zero, 0xB6
    jal        func_80007C74
     nop
    lui        $a1, %hi(D_8002AE18)
    addiu      $a1, $a1, %lo(D_8002AE18)
    addiu      $a0, $zero, 0xD6
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
    or         $a0, $k0, $zero
    jal        func_86000B14                        /* jal keeps this code's top address bits (the 0x10000000 alias): target 0x16000B14. */
     nop
    or         $s2, $v1, $zero
    beqz       $v0, .Lfault_unmap
     nop
    lui        $v0, %hi(D_10007760)                 /* It returned nonzero: return to the head-of-queue continuation */
    addiu      $v0, $v0, %lo(D_10007760)
    lui        $at, %hi(D_8003C8F8)
    sw         $v0, %lo(D_8003C8F8)($at)            /* (0x10007760) instead of to the caller. */
.Lfault_unmap:
    addiu      $s1, $zero, 0x2                      /* Invalidate TLB entries 2 to 31 through func_800262D0. */
.Lfault_unmap_next:
    or         $a0, $s1, $zero
    jal        func_800262D0
     nop
    addi       $s1, $s1, 0x1                        /* Trapping addi, as original. */
    addiu      $at, $zero, 0x20
    bne        $s1, $at, .Lfault_unmap_next
     nop
    jal        func_80001420
     nop
    jal        func_80005BE0
     nop
    lui        $t0, %hi(D_80004000)                 /* D_80004000 = 0x80000000 + 0x4000, the reference's symbol. */
    addiu      $t1, $t0, %lo(D_80004000)
.Lfault_flush_icache:
    cache      0x00, 0x0($t0)                       /* Index_Invalidate over the 0x4000-byte instruction cache. */
    sltu       $at, $t0, $t1
    bnez       $at, .Lfault_flush_icache
     addiu      $t0, $t0, 0x20
    lui        $a1, %hi(D_8002ADEC)
    addiu      $a1, $a1, %lo(D_8002ADEC)
    addiu      $a0, $zero, 0x300
    jal        func_80007CC4
     nop
    jal        func_80024F10
     nop
    lui        $at, %hi(D_8002AE34)
    sw         $zero, %lo(D_8002AE34)($at)
    lui        $sp, %hi(D_8003C8FC)
    lw         $sp, %lo(D_8003C8FC)($sp)
.Lfault_return:
    lui        $ra, %hi(D_8003C8F8)
    lw         $ra, %lo(D_8003C8F8)($ra)
    jr         $ra
     nop
.size func_80007DAC, . - func_80007DAC

/* Original object alignment. */
    nop
    nop

/* This object's initialized data, ROM 0x2AC70:0x2AE40. */
.section .data, "wa"
.balign 4

/* The SDK's __osHwIntTable: one handler address for each of five hardware
 * interrupt lines, all empty. Only the SDK's sethwinterrupt (0x80026AC0)
 * stores to it; the interrupt code in this file does not read it. The SDK
 * objects reach it through a linker definition of that name. */
dlabel D_8002AC70
    .word 0, 0, 0, 0, 0

/* The 8 by 8 font of the fault display: one byte for each row, the leftmost
 * pixel in bit 7. It holds the characters from space to '9' without '!' to
 * "'" (space, then '(' to '9') and the letters 'A' to 'Z', 45 in all.
 * func_80007A38 takes its address. */
dlabel D_8002AC84
    /* ' ' */
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    /* '(' */
    .byte 0b00001100
    .byte 0b00011000
    .byte 0b00110000
    .byte 0b00110000
    .byte 0b00110000
    .byte 0b00011000
    .byte 0b00001100
    .byte 0b00000000
    /* ')' */
    .byte 0b00110000
    .byte 0b00011000
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b00011000
    .byte 0b00110000
    .byte 0b00000000
    /* '*' */
    .byte 0b00000000
    .byte 0b00011000
    .byte 0b01111110
    .byte 0b00111100
    .byte 0b01111110
    .byte 0b00011000
    .byte 0b00000000
    .byte 0b00000000
    /* '+' */
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b01111110
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00000000
    /* ',' */
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00110000
    .byte 0b00000000
    /* '-' */
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b01111110
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    /* '.' */
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00000000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00000000
    /* '/' */
    .byte 0b00000000
    .byte 0b00000110
    .byte 0b00001100
    .byte 0b00011000
    .byte 0b00110000
    .byte 0b01100000
    .byte 0b11000000
    .byte 0b00000000
    /* '0' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01101110
    .byte 0b01111110
    .byte 0b01110110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* '1' */
    .byte 0b00011000
    .byte 0b00111000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b01111110
    .byte 0b00000000
    /* '2' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b00000110
    .byte 0b00011100
    .byte 0b00110000
    .byte 0b01100000
    .byte 0b01111110
    .byte 0b00000000
    /* '3' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b00000110
    .byte 0b00011100
    .byte 0b00000110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* '4' */
    .byte 0b00001100
    .byte 0b00011100
    .byte 0b00111100
    .byte 0b01101100
    .byte 0b01111110
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b00000000
    /* '5' */
    .byte 0b01111110
    .byte 0b01100000
    .byte 0b01111100
    .byte 0b00000110
    .byte 0b00000110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* '6' */
    .byte 0b00011100
    .byte 0b00110000
    .byte 0b01100000
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* '7' */
    .byte 0b01111110
    .byte 0b00000110
    .byte 0b00001100
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00000000
    /* '8' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* '9' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111110
    .byte 0b00000110
    .byte 0b00001100
    .byte 0b00111000
    .byte 0b00000000
    /* 'A' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'B' */
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111100
    .byte 0b00000000
    /* 'C' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* 'D' */
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111100
    .byte 0b00000000
    /* 'E' */
    .byte 0b01111110
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01111000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01111110
    .byte 0b00000000
    /* 'F' */
    .byte 0b01111110
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01111000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b00000000
    /* 'G' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100000
    .byte 0b01101110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* 'H' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'I' */
    .byte 0b01111110
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b01111110
    .byte 0b00000000
    /* 'J' */
    .byte 0b00111110
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b00001100
    .byte 0b01101100
    .byte 0b00111000
    .byte 0b00000000
    /* 'K' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01101100
    .byte 0b01111000
    .byte 0b01101100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'L' */
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01111110
    .byte 0b00000000
    /* 'M' */
    .byte 0b11000110
    .byte 0b11101110
    .byte 0b11111110
    .byte 0b11010110
    .byte 0b11000110
    .byte 0b11000110
    .byte 0b11000110
    .byte 0b00000000
    /* 'N' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01110110
    .byte 0b01111110
    .byte 0b01101110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'O' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* 'P' */
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111100
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b01100000
    .byte 0b00000000
    /* 'Q' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01101100
    .byte 0b00110110
    .byte 0b00000000
    /* 'R' */
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'S' */
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100000
    .byte 0b00111100
    .byte 0b00000110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* 'T' */
    .byte 0b01111110
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00000000
    /* 'U' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00000000
    /* 'V' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00011000
    .byte 0b00000000
    /* 'W' */
    .byte 0b11000110
    .byte 0b11000110
    .byte 0b11000110
    .byte 0b11010110
    .byte 0b11111110
    .byte 0b11101110
    .byte 0b11000110
    .byte 0b00000000
    /* 'X' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00011000
    .byte 0b00111100
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00000000
    /* 'Y' */
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b01100110
    .byte 0b00111100
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00011000
    .byte 0b00000000
    /* 'Z' */
    .byte 0b01111110
    .byte 0b00000110
    .byte 0b00001100
    .byte 0b00011000
    .byte 0b00110000
    .byte 0b01100000
    .byte 0b01111110
    .byte 0b00000000

/* The messages of the fault display. func_80007DAC and func_80007F70 take
 * their addresses; nothing refers to "CHECKING". */
dlabel D_8002ADEC
    .asciz "EXITED OK"
dlabel D_8002ADF6
    .asciz "CHECKING"
dlabel D_8002ADFF
    .asciz "DMAING"
dlabel D_8002AE06
    .asciz "DMA-OK"
dlabel D_8002AE0D
    .asciz "DMA-FAILED"
dlabel D_8002AE18
    .asciz "TLB-OK"
dlabel D_8002AE1F
    .asciz "ERROR SKIPING DEBUG"

/* Next position on the fault display; func_80007DAC loads and stores it. */
.balign 4
dlabel D_8002AE34
    .word 0

/* Original section alignment. */
.balign 16
