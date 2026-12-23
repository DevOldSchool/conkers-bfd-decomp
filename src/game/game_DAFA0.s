/* US game: event script interpreter. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_handwritten_branch_out_routines.md
 *           docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *           docs/evidence/boundaries/game/families/game_raw_exception_entry_family.md
 *
 * ROM-relative 0xADAF0:0xAE2A0, two routines: the whole unit. Its six dispatch
 * tables, 0x800885C0-0x800886DC, are the .data section at the end of this
 * file. The three C functions that follow, from func_150AE2A0, were registered
 * in this unit
 * until it was split at 0xAE2A0 on 2026-12-23 (a maintainer ruling); they are
 * now src/done/game/game_DB750.c.
 *
 *   func_150ADAF0  run one event script from one of its five entries; its
 *                  span also holds ten native functions that scripts call
 *   func_150AE280  abandon the running script and return to the caller of
 *                  func_150ADAF0
 *
 * Script block (EventScript in include/game_objects.h), offsets from its start:
 *   +0x08  halfword: offset of the constants
 *   +0x0A  halfword: offset of the data
 *   +0x0E, +0x10, +0x12, +0x14  halfwords: offsets of entries 1 to 4
 *   +0x20  entry 0
 *
 * An instruction is one halfword, followed by its operands in order:
 *   bits 0-5    operation, 1 to 30
 *   bit 6       the first inline operand is a word, not a halfword
 *   bits 7-9    mode of operand 3
 *   bits 10-12  mode of operand 2
 *   bits 13-15  mode of operand 1
 * D_80087358 has one byte for each operation: its number of operands plus one.
 *
 * Every operand is a halfword in the code, except that the first inline operand
 * is a word when bit 6 is set. It gives an address and a value. Modes:
 *   0        signed offset from the frame base $s4
 *   1        signed offset from the data $s2
 *   2        signed offset from the constants $s3. Only the address is set up:
 *            the value register of operand 1 or 2 holds the offset, not the
 *            constant
 *   3, 4, 6  inline: the operand itself, sign-extended if a halfword
 *   5        the result cell D_800D3848; the halfword in the code is ignored
 * Two cases do not load what the others do. Operand 1 in mode 5 has only its
 * address set ($t2 keeps the 6 of a shift count), and operand 3 in mode 2 does
 * not read its offset: its value is 5, left from a shift count, and its address
 * is $s3 + 5.
 *
 * Operations (A, B, C = operands 1, 2, 3; "A =" stores at the address of A):
 *    1  A = B + C             16  jump to B if A is zero
 *    2  A = B - C             17  jump to B if A is not zero
 *    3  A = B * C             18  A = B < C
 *    4  A = B / C             19  A = B > C
 *    5  A = B % C             20  A = B <= C
 *    6  A = -B                21  A = B >= C
 *    7  A = !B                22  A = B == C
 *    8  A = ~B                23  A = B != C
 *    9  A = B & C             24  push A
 *   10  A = B | C             25  call A
 *   11  A = B ^ C             26  return the value A
 *   12  A = B << C            27  enter a frame with A bytes of locals
 *   13  A = B >> C (signed)   28  return
 *   14  A = B                 29  A = word C of the array at B
 *   15  jump to A             30  word C of the array at B = A
 * Jump and call targets are offsets from the start of the script block.
 * Operation 0 has a null address in the table. Nothing checks the operation,
 * the modes, a divisor or the depth of the script's stack.
 *
 * Registers while a script runs:
 *   $s0  script block           $s4  frame base of the script
 *   $s1  next code halfword     $s5  top of the script's stack
 *   $s2  data                   $s6  1 while a word operand is still to come
 *   $s3  constants              $s7  return address of native functions 3-7
 *   $a1  mode of operand 1
 *   $a2, $a3, $t0  addresses of operands 1, 2, 3
 *   $t2, $t3, $t4  values of operands 1, 2, 3
 *
 * Script stack: grows down from D_800D3860 + 0x17FC. Seen from $s4 in a frame:
 * +0 the caller's $s4, +4 the return address, +8 the last word pushed before
 * the call, and so on up; locals are below. Arguments are not removed after a
 * call: they stay until the calling script function returns.
 * Every run starts at the same top. A handler can start another script
 * (func_1509F850 case 6 through func_1509B5AC); that run writes over the top
 * of the first one's stack and leaves its own $sp in D_800D3858.
 *
 * Native functions: a call whose operand has mode 6 takes its value as an
 * index in the table at D_800886A4:
 *   0-2, 13  func_1509DD10, func_1509DD20, func_1509DD30, func_1509DD40
 *   3-6      call a handler from D_80088420, D_8008845C, D_80088498, D_800884D4
 *   7        random number          8       frame step
 *   9, 10    step a timer up, down  11, 12  16.16 multiply, divide
 * They get $a0 = address of the pushed words, the last one pushed first, and
 * return a word in $v0. Those in this file are labelled .Lnative_. "Timer" is
 * a reading.
 *
 * Other data (names kept from the reference; meanings read from this code):
 *   D_800D3840  number of words pushed for the current call; C handlers
 *               compare it to find out which optional arguments they have
 *   D_800D3844  number of words pushed since the last call or return
 *   D_800D3848  result cell: the value of the last call
 *   D_800D384C  address of the result cell; no reader was found in the source
 *   D_800D3858  $sp of the last func_150ADAF0 to start, for func_150AE280
 *   D_800BE9A0  byte: frame step (1/30 s, according to include/types.h)
 *
 * Do not change: any instruction's position, since the tables at 0x800885C0,
 * 0x800885D4, 0x800885F0, 0x8008860C, 0x80088628 and 0x800886A4 hold addresses
 * inside func_150ADAF0; the delay slots; the 64-bit instructions; and the
 * trapping add, addi, sub and neg, as in the original. The labels .Lentry_,
 * .Loperand1_, .Loperand2_, .Loperand3_, .Lop and .Lnative_ mark those table
 * targets, and no branch uses them; only the .Loperand labels ending in _word
 * and _done are branch targets instead.
 */

/* Frame of func_150ADAF0. The word at 0x44 is not used. */
.equ FRAME_SIZE,            0x48
.equ SAVED_RA,              0x00
.equ SAVED_S0,              0x04
.equ SAVED_S1,              0x08
.equ SAVED_S2,              0x0C
.equ SAVED_S3,              0x10
.equ SAVED_S4,              0x14
.equ SAVED_S5,              0x18
.equ SAVED_S6,              0x1C
.equ SAVED_S7,              0x20
.equ SAVED_GP,              0x24
.equ SAVED_FP,              0x28
.equ SAVED_F20,             0x2C
.equ SAVED_F22,             0x30
.equ SAVED_F24,             0x34
.equ SAVED_F26,             0x38
.equ SAVED_F28,             0x3C
.equ SAVED_F30,             0x40

/* Script block. */
.equ SCRIPT_CONSTANTS,      0x08
.equ SCRIPT_DATA,           0x0A
.equ SCRIPT_ENTRY_1,        0x0E
.equ SCRIPT_ENTRY_2,        0x10
.equ SCRIPT_ENTRY_3,        0x12
.equ SCRIPT_ENTRY_4,        0x14
.equ SCRIPT_ENTRY_0,        0x20            /* the code itself, not an offset */

.equ SCRIPT_STACK_TOP,      0x17FC          /* from D_800D3860 */

/* Instruction halfword. */
.equ OP_MASK,               0x003F
.equ WIDE_MASK,             0x0040
.equ WIDE_SHIFT,            6
.equ MODE3_MASK,            0x0380
.equ MODE3_SHIFT,           5               /* leaves mode * 4 */
.equ MODE2_MASK,            0x1C00
.equ MODE2_SHIFT,           8               /* leaves mode * 4 */
.equ MODE1_MASK,            0xE000
.equ MODE1_SHIFT,           13

.equ MODE_CONSTANT,         2
.equ MODE_NATIVE,           6               /* as the operand of a call */

/* Values in D_80087358. */
.equ NO_OPERANDS,           1
.equ ONE_OPERAND,           2
.equ TWO_OPERANDS,          3

/* Native functions. */
.equ ARG_0,                 0x0             /* words at $a0 */
.equ ARG_1,                 0x4
.equ NATIVE_CALL_AREA,      0x8             /* stack below the frame during a native call */
.equ HANDLER_CALL_AREA,     0x10            /* and below that during a handler call */
.equ CLASS_MASK,            0xF000          /* descriptor: handler class, 0 for none */
.equ CLASS_SHIFT,           12
.equ NOT_CLASS_MASK,        0xFFFF0FFF
.equ FIXED_SHIFT,           16              /* fraction bits of a 16.16 number */

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* func_150ADAF0: run an event script until its outermost return.
 *   Called from C as void func_150ADAF0(u16 *script, s32 entry), only by
 *   src/done/game/game_C8950.c: entry 0 when the script has been loaded,
 *   entry 3 before it is unlinked, entries 1, 2 and 4 from func_1509BBA0.
 *   Inputs:   $a0 = script block, $a1 = entry, 0 to 4 (not checked).
 *   Outputs:  none in registers. D_800D3858 = this routine's $sp, left set on
 *             a normal return.
 *   Keeps:    $s0-$s7, $gp, $fp, $ra and the even registers $f20-$f30 (saved
 *             as single words).
 *   Clobbers: every other register: the native functions can call C.
 *   Return:   jr $ra from .Lscript_exit, reached by the outermost return of
 *             the script or from func_150AE280.
 *   The code here does not use $gp, $fp or the float registers. Saving them
 *   reads as provision for func_150AE280, which drops the frames of the C
 *   functions in between together with the registers saved in them ($gp has
 *   no such reason that the code shows).
 */
.type func_150ADAF0, @function
.globl func_150ADAF0
func_150ADAF0:
    addiu      $sp, $sp, -FRAME_SIZE
    lui        $at, %hi(D_800D3858)
    sw         $sp, %lo(D_800D3858)($at)            /* For func_150AE280. */
    sw         $s0, SAVED_S0($sp)
    sw         $ra, SAVED_RA($sp)
    sw         $gp, SAVED_GP($sp)
    sw         $fp, SAVED_FP($sp)
    swc1       $f20, SAVED_F20($sp)
    swc1       $f22, SAVED_F22($sp)
    swc1       $f24, SAVED_F24($sp)
    swc1       $f26, SAVED_F26($sp)
    swc1       $f28, SAVED_F28($sp)
    swc1       $f30, SAVED_F30($sp)
    or         $s0, $a0, $zero                      /* The script block. */
    sw         $s5, SAVED_S5($sp)
    lui        $v1, %hi(D_800D3860)
    addiu      $v1, $v1, %lo(D_800D3860)
    sw         $s4, SAVED_S4($sp)
    addiu      $s5, $v1, SCRIPT_STACK_TOP           /* The script's stack starts empty ... */
    sw         $s2, SAVED_S2($sp)
    or         $s4, $s5, $zero                      /* ... with the frame base at its top. */
    lhu        $v1, SCRIPT_DATA($a0)
    sw         $s3, SAVED_S3($sp)
    addu       $s2, $v1, $a0                        /* Data of the script. */
    lhu        $t1, SCRIPT_CONSTANTS($a0)
    addu       $s3, $t1, $a0                        /* Constants of the script. */
    sw         $s1, SAVED_S1($sp)
    sll        $a1, $a1, 2                          /* Entry number to table offset. */
    lui        $v1, %hi(jtbl_800885C0_game)
    addiu      $v1, $v1, %lo(jtbl_800885C0_game)
    sw         $s6, SAVED_S6($sp)
    addu       $v1, $v1, $a1
    sw         $s7, SAVED_S7($sp)
    lw         $v1, 0x0($v1)                        /* Address of .Lentry_0 to .Lentry_4. */
    lui        $at, %hi(D_800D3840)
    sw         $zero, %lo(D_800D3840)($at)          /* No arguments ... */
    lui        $t1, %hi(D_800D3844)
    addiu      $t1, $t1, %lo(D_800D3844)
    jr         $v1
     sw         $zero, 0x0($t1)                     /* ... and nothing pushed yet. */

/* The five entries, through jtbl_800885C0_game: $s1 = first code halfword. */
.Lentry_0:
    b          .Lnext_instruction
     addiu      $s1, $a0, SCRIPT_ENTRY_0
.Lentry_1:
    lhu        $t2, SCRIPT_ENTRY_1($a0)
    b          .Lnext_instruction
     addu       $s1, $t2, $a0
.Lentry_2:
    lhu        $t2, SCRIPT_ENTRY_2($a0)
    b          .Lnext_instruction
     addu       $s1, $t2, $a0
.Lentry_3:
    lhu        $t2, SCRIPT_ENTRY_3($a0)
    b          .Lnext_instruction
     addu       $s1, $t2, $a0
.Lentry_4:
    lhu        $t2, SCRIPT_ENTRY_4($a0)
    addu       $s1, $t2, $a0

/* One pass runs one instruction. Every operation comes back here, except the
 * last return and a native call that reaches func_150AE280.
 */
.Lnext_instruction:
    lhu        $a0, 0x0($s1)
    lui        $v1, %hi(D_80087358)
    addiu      $v1, $v1, %lo(D_80087358)
    addiu      $s1, $s1, 0x2
    or         $t7, $a0, $zero                      /* $t7 = the whole instruction halfword. */
    andi       $a0, $a0, OP_MASK                    /* $a0 = operation. */
    or         $t2, $a0, $zero
    addu       $t2, $t2, $v1
    lbu        $t8, 0x0($t2)                        /* Number of operands plus one. */
    addiu      $at, $zero, NO_OPERANDS
    beql       $t8, $at, .Lrun_operation            /* No operands: go and run it. */
     sll        $a0, $a0, 2                         /* Table offset; only when the branch is taken. */
    andi       $t9, $t7, MODE1_MASK
    addiu      $t2, $zero, MODE1_SHIFT
    srlv       $t9, $t9, $t2
    andi       $s6, $t7, WIDE_MASK
    addiu      $t2, $zero, WIDE_SHIFT
    srlv       $s6, $s6, $t2                        /* $s6 = 1 when the first inline operand is a word. */
    or         $a1, $t9, $zero                      /* Mode of operand 1, kept for push and call. */
    sll        $t9, $t9, 2
    lui        $v1, %hi(jtbl_800885D4_game)
    addiu      $v1, $v1, %lo(jtbl_800885D4_game)
    addu       $v1, $v1, $t9
    lw         $v1, 0x0($v1)
    jr         $v1                                  /* To the .Loperand1_ label of its mode. */
     nop

/* Operand 1: address in $a2, value in $t2. */
.Loperand1_inline:
    addiu      $a2, $s1, 0x0                        /* The operand itself, in the code. */
    bnez       $s6, .Loperand1_word
     nop
    addiu      $s1, $s1, 0x2
    b          .Loperand1_done
     lh         $t2, 0x0($a2)                       /* Sign-extended halfword. */
.Loperand1_word:
    lwl        $t2, 0x0($a2)                        /* Words in the code need not be aligned. */
    addiu      $s1, $s1, 0x4
    or         $s6, $zero, $zero                    /* Later inline operands are halfwords. */
    b          .Loperand1_done
     lwr        $t2, 0x3($a2)
.Loperand1_result:
    lui        $a2, %hi(D_800D3848)
    addiu      $a2, $a2, %lo(D_800D3848)
    lui        $v1, %hi(D_800D384C)
    addiu      $v1, $v1, %lo(D_800D384C)
    addiu      $s1, $s1, 0x2                        /* Skip the unused halfword. */
    b          .Loperand1_done
     sw         $a2, 0x0($v1)                       /* $t2 is not loaded in this mode. */
.Loperand1_frame:
    lh         $t2, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a2, $s4, $t2
    b          .Loperand1_done
     lw         $t2, 0x0($a2)
.Loperand1_data:
    lh         $t2, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a2, $s2, $t2
    b          .Loperand1_done
     lw         $t2, 0x0($a2)
.Loperand1_constant:
    lh         $t2, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a2, $s3, $t2                        /* Address only; $t2 stays the offset. */
.Loperand1_done:
    addiu      $at, $zero, ONE_OPERAND
    beql       $t8, $at, .Lrun_operation            /* No more operands: go and run it. */
     sll        $a0, $a0, 2                         /* Only when the branch is taken. */
    andi       $t9, $t7, MODE2_MASK
    addiu      $t4, $zero, MODE2_SHIFT
    srlv       $t9, $t9, $t4
    lui        $v1, %hi(jtbl_800885F0_game)
    addiu      $v1, $v1, %lo(jtbl_800885F0_game)
    addu       $v1, $v1, $t9
    lw         $v1, 0x0($v1)
    jr         $v1                                  /* To the .Loperand2_ label of its mode. */
     nop

/* Operand 2: address in $a3, value in $t3. */
.Loperand2_inline:
    addiu      $a3, $s1, 0x0
    bnez       $s6, .Loperand2_word
     nop
    addiu      $s1, $s1, 0x2
    b          .Loperand2_done
     lh         $t3, 0x0($a3)                       /* Sign-extended halfword. */
.Loperand2_word:
    lwl        $t3, 0x0($a3)
    addiu      $s1, $s1, 0x4
    or         $s6, $zero, $zero                    /* The word operand has been used. */
    b          .Loperand2_done
     lwr        $t3, 0x3($a3)
.Loperand2_result:
    lui        $a3, %hi(D_800D3848)
    addiu      $a3, $a3, %lo(D_800D3848)
    lui        $v1, %hi(D_800D384C)
    addiu      $v1, $v1, %lo(D_800D384C)
    addiu      $s1, $s1, 0x2                        /* Skip the unused halfword. */
    sw         $a3, 0x0($v1)
    b          .Loperand2_done
     lw         $t3, 0x0($a3)                       /* Value of the last call. */
.Loperand2_frame:
    lh         $t3, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a3, $s4, $t3
    b          .Loperand2_done
     lw         $t3, 0x0($a3)
.Loperand2_data:
    lh         $t3, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a3, $s2, $t3
    b          .Loperand2_done
     lw         $t3, 0x0($a3)
.Loperand2_constant:
    lh         $t3, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $a3, $s3, $t3                        /* Address only; $t3 stays the offset. */
.Loperand2_done:
    addiu      $at, $zero, TWO_OPERANDS
    beql       $t8, $at, .Lrun_operation            /* No more operands: go and run it. */
     sll        $a0, $a0, 2                         /* Only when the branch is taken. */
    andi       $t9, $t7, MODE3_MASK
    addiu      $t4, $zero, MODE3_SHIFT
    srlv       $t9, $t9, $t4
    lui        $v1, %hi(jtbl_8008860C_game)
    addiu      $v1, $v1, %lo(jtbl_8008860C_game)
    addu       $v1, $v1, $t9
    lw         $v1, 0x0($v1)
    jr         $v1                                  /* To the .Loperand3_ label of its mode. */
     nop

/* Operand 3: address in $t0, value in $t4. No operation uses the address. */
.Loperand3_inline:
    addiu      $t0, $s1, 0x0
    bnez       $s6, .Loperand3_word
     nop
    addiu      $s1, $s1, 0x2
    b          .Loperand3_done
     lh         $t4, 0x0($t0)                       /* Sign-extended halfword. */
.Loperand3_word:
    lwl        $t4, 0x0($t0)
    addiu      $s1, $s1, 0x4
    or         $s6, $zero, $zero
    b          .Loperand3_done
     lwr        $t4, 0x3($t0)
.Loperand3_result:
    lui        $t0, %hi(D_800D3848)
    addiu      $t0, $t0, %lo(D_800D3848)
    lui        $v1, %hi(D_800D384C)
    addiu      $v1, $v1, %lo(D_800D384C)
    addiu      $s1, $s1, 0x2                        /* Skip the unused halfword. */
    sw         $t0, 0x0($v1)
    b          .Loperand3_done
     lw         $t4, 0x0($t0)                       /* Value of the last call. */
.Loperand3_frame:
    lh         $t4, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $t0, $s4, $t4
    b          .Loperand3_done
     lw         $t4, 0x0($t0)
.Loperand3_data:
    lh         $t4, 0x0($s1)
    addiu      $s1, $s1, 0x2
    addu       $t0, $s2, $t4
    b          .Loperand3_done
     lw         $t4, 0x0($t0)
.Loperand3_constant:
    addiu      $s1, $s1, 0x2
    addu       $t0, $s3, $t4                        /* $t4 is still MODE3_SHIFT here: the offset is not read. */
.Loperand3_done:
    sll        $a0, $a0, 2                          /* Operation to table offset. */
.Lrun_operation:
    lui        $v1, %hi(jtbl_80088628_game)
    addiu      $v1, $v1, %lo(jtbl_80088628_game)
    addu       $v1, $v1, $a0
    lw         $v1, 0x0($v1)
    lhu        $a0, 0x0($s1)                        /* Not used: .Lnext_instruction loads it again. */
    jr         $v1                                  /* To the .Lop label of the operation. */
     nop

/* Operations, through jtbl_80088628_game. Arithmetic and logic: the result
 * is stored at operand 1, in the delay slot of the branch back.
 */
.Lop01_add:
    add        $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop02_subtract:
    sub        $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop03_multiply:
    mult       $t3, $t4
    mflo       $t3                                  /* Low 32 bits. */
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop04_divide:
    div        $zero, $t3, $t4                      /* Signed; a zero divisor is not checked. */
    mflo       $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop05_remainder:
    div        $zero, $t3, $t4
    mfhi       $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop06_negate:
    neg        $t3, $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop07_logical_not:
    xor        $t3, $t3, $zero
    sltiu      $t3, $t3, 0x1                        /* 1 if the value is zero, else 0. */
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop08_bitwise_not:
    not        $t3, $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop09_and:
    and        $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop10_or:
    or         $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop11_xor:
    xor        $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop12_shift_left:
    sllv       $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop13_shift_right:
    srav       $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)

/* Arrays of words: the address of operand 2 is the array, operand 3 the index. */
.Lop29_load_indexed:
    sll        $t4, $t4, 2
    addu       $a3, $a3, $t4
    lw         $t2, 0x0($a3)
    b          .Lnext_instruction
     sw         $t2, 0x0($a2)
.Lop30_store_indexed:
    sll        $t4, $t4, 2
    addu       $a3, $a3, $t4
    b          .Lnext_instruction
     sw         $t2, 0x0($a3)                       /* Stores the value of operand 1. */

.Lop14_copy:
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)

/* Jumps: the target is an offset from the start of the script block. */
.Lop15_jump:
    or         $s1, $t2, $zero
    b          .Lnext_instruction
     addu       $s1, $s1, $s0
.Lop16_jump_if_zero:
    bnez       $t2, .Lnext_instruction              /* Not zero: go on with the next instruction. */
     nop
    or         $s1, $t3, $zero
    b          .Lnext_instruction
     addu       $s1, $s1, $s0
.Lop17_jump_if_not_zero:
    beqz       $t2, .Lnext_instruction              /* Zero: go on with the next instruction. */
     nop
    or         $s1, $t3, $zero
    b          .Lnext_instruction
     addu       $s1, $s1, $s0

/* Signed comparisons: 1 or 0 is stored at operand 1. */
.Lop18_less:
    slt        $t3, $t3, $t4
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop19_greater:
    slt        $t3, $t4, $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop20_less_or_equal:
    slt        $t3, $t4, $t3
    xori       $t3, $t3, 0x1                        /* Not (B > C). */
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop21_greater_or_equal:
    slt        $t3, $t3, $t4
    xori       $t3, $t3, 0x1                        /* Not (B < C). */
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop22_equal:
    xor        $t3, $t3, $t4
    sltiu      $t3, $t3, 0x1
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)
.Lop23_not_equal:
    xor        $t3, $t3, $t4
    sltu       $t3, $zero, $t3
    b          .Lnext_instruction
     sw         $t3, 0x0($a2)

/* Push operand 1: its address when it is a constant, else its value. */
.Lop24_push:
    addi       $s5, $s5, -0x4
    lui        $t3, %hi(D_800D3844)
    lw         $t3, %lo(D_800D3844)($t3)
    addiu      $t3, $t3, 0x1                        /* One more word for the next call. */
    lui        $at, %hi(D_800D3844)
    sw         $t3, %lo(D_800D3844)($at)
    addiu      $at, $zero, MODE_CONSTANT
    bne        $a1, $at, .Lpush_value
     nop
    b          .Lnext_instruction
     sw         $a2, 0x0($s5)                       /* Address of the constant. */
.Lpush_value:
    b          .Lnext_instruction
     sw         $t2, 0x0($s5)

/* Call. Mode 6: operand 1 is the number of a native function. Any other
 * mode: it is the offset of a script function.
 */
.Lop25_call:
    lui        $t3, %hi(D_800D3844)
    lw         $t3, %lo(D_800D3844)($t3)
    lui        $at, %hi(D_800D3840)
    sw         $t3, %lo(D_800D3840)($at)            /* The words pushed become the call's argument count. */
    addiu      $at, $zero, MODE_NATIVE
    bnel       $a1, $at, .Lcall_script
     addi       $s5, $s5, -0x4                      /* Room for the return address; only when the branch is taken. */
    or         $a0, $s5, $zero                      /* $a0 = the pushed words, last one first. */
    lui        $v1, %hi(D_800886A4)
    addiu      $v1, $v1, %lo(D_800886A4)
    sll        $t2, $t2, 2
    addu       $v1, $v1, $t2
    lw         $v1, 0x0($v1)                        /* Address of the native function. */
    lui        $t1, %hi(D_800D3844)
    addiu      $t1, $t1, %lo(D_800D3844)
    addiu      $sp, $sp, -NATIVE_CALL_AREA          /* Keeps homes of $a0 and $a1 off the saved registers. */
    jalr       $v1
     sw         $zero, 0x0($t1)                     /* The next call counts from zero. */
    addiu      $sp, $sp, NATIVE_CALL_AREA
    lui        $at, %hi(D_800D3848)
    sw         $v0, %lo(D_800D3848)($at)            /* Its value goes to the result cell. */
    lui        $t5, %hi(D_800D3848)
    addiu      $t5, $t5, %lo(D_800D3848)
    lui        $t1, %hi(D_800D384C)
    addiu      $t1, $t1, %lo(D_800D384C)
    b          .Lnext_instruction
     sw         $t5, 0x0($t1)                       /* The arguments stay on the script's stack. */
.Lcall_script:
    sw         $s1, 0x0($s5)                        /* Return address: the next code halfword. */
    lui        $at, %hi(D_800D3844)
    sw         $zero, %lo(D_800D3844)($at)          /* The next call counts from zero. */
    or         $s1, $t2, $zero
    b          .Lnext_instruction
     addu       $s1, $s1, $s0                       /* Go on at the function. */

/* Enter a frame: save the caller's frame base, then make room for locals. */
.Lop27_enter:
    addi       $s5, $s5, -0x4
    sw         $s4, 0x0($s5)
    or         $s4, $s5, $zero
    b          .Lnext_instruction
     sub        $s5, $s5, $t2                       /* Operand 1 is their size in bytes. */

/* Return with a value: put it in the result cell, then do a plain return. */
.Lop26_return_value:
    or         $v0, $t2, $zero
    lui        $t5, %hi(D_800D3848)
    addiu      $t5, $t5, %lo(D_800D3848)
    lui        $at, %hi(D_800D3848)
    sw         $v0, %lo(D_800D3848)($at)
    lui        $at, %hi(D_800D384C)
    sw         $t5, %lo(D_800D384C)($at)
/* Return: undo .Lop27_enter and the push of the return address. */
.Lop28_return:
    or         $s5, $s4, $zero                      /* Drops the locals. */
    lw         $s4, 0x0($s5)                        /* The caller's frame base. */
    addi       $s5, $s5, 0x4
    lw         $s1, 0x0($s5)                        /* The return address. */
    addi       $s5, $s5, 0x4
    lui        $v1, %hi(D_800D3860)
    addiu      $v1, $v1, %lo(D_800D3860)
    lui        $at, %hi(D_800D3840)
    sw         $zero, %lo(D_800D3840)($at)          /* Clear the argument count. */
    addiu      $t1, $v1, SCRIPT_STACK_TOP
    lui        $v1, %hi(D_800D3844)
    addiu      $v1, $v1, %lo(D_800D3844)
    slt        $at, $s5, $t1
    bnez       $at, .Lnext_instruction              /* Still below the top: the caller goes on. */
     sw         $zero, 0x0($v1)                     /* Nothing pushed; runs on both paths. */

/* The outermost function has returned. func_150AE280 also comes here, with
 * $sp set to this frame.
 */
.Lscript_exit:
    lw         $ra, SAVED_RA($sp)
    lw         $s0, SAVED_S0($sp)
    lw         $s1, SAVED_S1($sp)
    lw         $s2, SAVED_S2($sp)
    lw         $s3, SAVED_S3($sp)
    lw         $s4, SAVED_S4($sp)
    lw         $s5, SAVED_S5($sp)
    lw         $s6, SAVED_S6($sp)
    lw         $s7, SAVED_S7($sp)
    lw         $gp, SAVED_GP($sp)
    lw         $fp, SAVED_FP($sp)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f22, SAVED_F22($sp)
    lwc1       $f24, SAVED_F24($sp)
    lwc1       $f26, SAVED_F26($sp)
    lwc1       $f28, SAVED_F28($sp)
    lwc1       $f30, SAVED_F30($sp)
    jr         $ra
     addiu      $sp, $sp, FRAME_SIZE

/* Native functions 3 to 6: call the handler of a descriptor.
 *   Inputs:   $a0 = script arguments: +0 descriptor, +4 command (5 and 6).
 *   Outputs:  $v0 = the handler's value, 0 for a descriptor of class 0.
 *   Bits 12-15 of the descriptor are its class. Each function has its own
 *   table of 15 handlers, for classes 1 to 15; a null entry is not checked.
 *   The handler gets the descriptor without its class in $a0, then
 *   3 and 4: $a1 = the arguments; 5 and 6: $a1 = command, $a2 = the arguments.
 *   func_1509BE40 and func_1509BFB0 call the tables of 5 and 6 from C; they pass
 *   only bits 0-11 of the descriptor and do not test for class 0.
 *   Return address in $s7, which func_150ADAF0 has saved for its caller.
 */
.Lnative_03_handler_a:
    lui        $v1, %hi(D_80088420)
    addiu      $v1, $v1, %lo(D_80088420)
    b          .Lcall_handler
     or         $a1, $a0, $zero
.Lnative_04_handler_b:
    lui        $v1, %hi(D_8008845C)
    addiu      $v1, $v1, %lo(D_8008845C)
    b          .Lcall_handler
     or         $a1, $a0, $zero
.Lnative_05_handler_c:
    lw         $a1, ARG_1($a0)
    lui        $v1, %hi(D_80088498)
    addiu      $v1, $v1, %lo(D_80088498)
    b          .Lcall_handler
     or         $a2, $a0, $zero
.Lnative_06_handler_d:
    lw         $a1, ARG_1($a0)
    lui        $v1, %hi(D_800884D4)
    addiu      $v1, $v1, %lo(D_800884D4)
    b          .Lcall_handler
     or         $a2, $a0, $zero
/* Common part: $v1 = table, $a1 and $a2 set, $a0 = script arguments. */
.Lcall_handler:
    or         $s7, $ra, $zero
    lw         $t2, ARG_0($a0)                      /* The descriptor. */
    andi       $t3, $t2, CLASS_MASK
    srl        $t3, $t3, CLASS_SHIFT
    bnez       $t3, .Lhandler_class_set
     nop
    or         $ra, $s7, $zero                      /* Class 0: nothing to call, return 0. */
    jr         $ra
     or         $v0, $zero, $zero
.Lhandler_class_set:
    addiu      $t3, $t3, -0x1                       /* Class 1 is entry 0. */
    sll        $t3, $t3, 2
    addu       $v1, $v1, $t3
    lw         $v1, 0x0($v1)                        /* The handler. */
    lui        $t3, (NOT_CLASS_MASK >> 16)
    ori        $t3, $t3, (NOT_CLASS_MASK & 0xFFFF)
    addiu      $sp, $sp, -HANDLER_CALL_AREA         /* Space for the homes of $a0-$a3. */
    jalr       $v1
     and        $a0, $t2, $t3                       /* The descriptor without its class. */
    or         $ra, $s7, $zero
    jr         $ra
     addiu      $sp, $sp, HANDLER_CALL_AREA

/* Native function 7: random number from 0 to argument 0 less one (unsigned).
 *   Return address in $s7. $t2 is kept across the call: func_150ADA20 does
 *   not write it. An argument of 0 is not checked.
 */
.Lnative_07_random:
    or         $s7, $ra, $zero
    jal        func_150ADA20
     lw         $t2, ARG_0($a0)                     /* The limit. */
    divu       $zero, $v0, $t2
    or         $ra, $s7, $zero
    jr         $ra
     mfhi       $v0                                 /* Random number % limit. */

/* Native function 8: the frame step. */
.Lnative_08_frame_step:
    lui        $t2, %hi(D_800BE9A0)
    addiu      $t2, $t2, %lo(D_800BE9A0)
    jr         $ra
     lbu        $v0, 0x0($t2)

/* Native function 11: argument 0 * argument 1, both 16.16. The product is
 * shifted as 64 bits; the interpreter keeps the low word of the result.
 */
.Lnative_11_fixed_multiply:
    lw         $t2, ARG_0($a0)
    lw         $t3, ARG_1($a0)
    dmult      $t2, $t3
    mflo       $t2
    addiu      $t3, $zero, FIXED_SHIFT
    jr         $ra
     dsrlv      $v0, $t2, $t3

/* Native function 12: argument 0 / argument 1, both 16.16. A zero divisor is
 * not checked.
 */
.Lnative_12_fixed_divide:
    lw         $t2, ARG_0($a0)
    lw         $t3, ARG_1($a0)
    dsll       $t2, $t2, FIXED_SHIFT
    ddiv       $zero, $t2, $t3
    jr         $ra
     mflo       $v0

/* Native function 9: step a timer up.
 *   Inputs:   argument 0 = old value.
 *   Outputs:  $v0 = 0 if a negative value would reach or pass 0;
 *             1 if the old value is 0; else the old value + the frame step.
 *   So a timer that counts up from below 0 always has the values 0 and 1 for
 *   one step each, whatever the frame step is. "Timer" is a reading.
 */
.Lnative_09_timer_up:
    lw         $t2, ARG_0($a0)
    or         $t3, $t2, $zero
    lui        $t4, %hi(D_800BE9A0)
    lbu        $t4, %lo(D_800BE9A0)($t4)
    bgez       $t2, .Ltimer_up_not_crossing         /* Old value not negative. */
     add        $t3, $t3, $t4                       /* $t3 = new value; computed on both paths. */
    bltz       $t3, .Ltimer_up_not_crossing         /* Still negative. */
     nop
    jr         $ra
     or         $v0, $zero, $zero                   /* Stop at 0 first. */
.Ltimer_up_not_crossing:
    bnez       $t2, .Ltimer_up_plain
     nop
    jr         $ra
     addiu      $v0, $zero, 0x1                     /* From 0 to 1. */
.Ltimer_up_plain:
    jr         $ra
     or         $v0, $t3, $zero

/* Native function 10: step a timer down.
 *   Inputs:   argument 0 = old value.
 *   Outputs:  $v0 = 1 if a value of 2 or more would go below 2;
 *             0 if the old value is 1; else the old value - the frame step.
 *   The values 1 and 0 are again never passed over. From 0 it goes on below 0.
 */
.Lnative_10_timer_down:
    lw         $t2, ARG_0($a0)
    or         $t3, $t2, $zero
    lui        $t4, %hi(D_800BE9A0)
    lbu        $t4, %lo(D_800BE9A0)($t4)
    slti       $at, $t2, 0x2
    bnez       $at, .Ltimer_down_not_crossing       /* Old value below 2. */
     sub        $t3, $t3, $t4                       /* $t3 = new value; computed on both paths. */
    slti       $at, $t3, 0x2
    beqz       $at, .Ltimer_down_not_crossing       /* Still 2 or more. */
     nop
    jr         $ra
     addiu      $v0, $zero, 0x1                     /* Stop at 1 first. */
.Ltimer_down_not_crossing:
    addiu      $at, $zero, 0x1
    bne        $t2, $at, .Ltimer_down_plain
     nop
    jr         $ra
     or         $v0, $zero, $zero                   /* From 1 to 0. */
.Ltimer_down_plain:
    jr         $ra
     or         $v0, $t3, $zero
.size func_150ADAF0, . - func_150ADAF0

/* func_150AE280: abandon the running script.
 *   Called from C as void func_150AE280(void), by func_1509F850
 *   (src/done/game/game_CCD00.c), itself a handler of native function 6; in
 *   one of its two calls only when the script it marks is D_800D2E48, the one
 *   func_1509BBA0 is working on.
 *   Inputs:   D_800D3858 = $sp of the last func_150ADAF0 to start (a value of
 *             0 is not checked).
 *   Outputs:  D_800D3858 = 0.
 *   Return:   not to its caller. It takes the frame of func_150ADAF0 and
 *             leaves through .Lscript_exit, which restores the saved registers
 *             and returns to the caller of func_150ADAF0.
 *   Clobbers: $at, $t2.
 */
.type func_150AE280, @function
.globl func_150AE280
func_150AE280:
    lui        $t2, %hi(D_800D3858)
    lw         $t2, %lo(D_800D3858)($t2)            /* $sp of the last func_150ADAF0 to start. */
    lui        $at, %hi(D_800D3858)
    sw         $zero, %lo(D_800D3858)($at)          /* It can be used once. */
    b          .Lscript_exit                        /* Into the body of func_150ADAF0. */
     or         $sp, $t2, $zero                     /* Drop every deeper frame. */
.size func_150AE280, . - func_150AE280

/* Original alignment. */
    nop
    nop

/* The unit's .data, 0x800885C0-0x800886DC and padding to 0x800886E0: the six
 * dispatch tables of the interpreter. Each entry is the address of a label of
 * func_150ADAF0 above, or of a C function of game_CB1C0. No index is checked
 * against a table's length; each count is the one that fits up to the next
 * table. The integrated link checks that this section is 0x120 bytes.
 * Owner and extent: docs/evidence/data-layout/game_unit_data.md. */
.section .data
.balign 16
/* 0x800885C0, void *[5]: the five entries of func_150ADAF0, by entry number. */
.globl jtbl_800885C0_game
jtbl_800885C0_game:
    .word .Lentry_0
    .word .Lentry_1
    .word .Lentry_2
    .word .Lentry_3
    .word .Lentry_4

/* 0x800885D4, void *[7]: the handlers of operand 1, by mode (bits 13-15 of the instruction). */
.globl jtbl_800885D4_game
jtbl_800885D4_game:
    .word .Loperand1_frame
    .word .Loperand1_data
    .word .Loperand1_constant
    .word .Loperand1_inline
    .word .Loperand1_inline
    .word .Loperand1_result
    .word .Loperand1_inline

/* 0x800885F0, void *[7]: the handlers of operand 2, by mode (bits 10-12). */
.globl jtbl_800885F0_game
jtbl_800885F0_game:
    .word .Loperand2_frame
    .word .Loperand2_data
    .word .Loperand2_constant
    .word .Loperand2_inline
    .word .Loperand2_inline
    .word .Loperand2_result
    .word .Loperand2_inline

/* 0x8008860C, void *[7]: the handlers of operand 3, by mode (bits 7-9). */
.globl jtbl_8008860C_game
jtbl_8008860C_game:
    .word .Loperand3_frame
    .word .Loperand3_data
    .word .Loperand3_constant
    .word .Loperand3_inline
    .word .Loperand3_inline
    .word .Loperand3_result
    .word .Loperand3_inline

/* 0x80088628, void *[31]: the operations, by number (bits 0-5); operation 0 has no handler. */
.globl jtbl_80088628_game
jtbl_80088628_game:
    .word 0
    .word .Lop01_add
    .word .Lop02_subtract
    .word .Lop03_multiply
    .word .Lop04_divide
    .word .Lop05_remainder
    .word .Lop06_negate
    .word .Lop07_logical_not
    .word .Lop08_bitwise_not
    .word .Lop09_and
    .word .Lop10_or
    .word .Lop11_xor
    .word .Lop12_shift_left
    .word .Lop13_shift_right
    .word .Lop14_copy
    .word .Lop15_jump
    .word .Lop16_jump_if_zero
    .word .Lop17_jump_if_not_zero
    .word .Lop18_less
    .word .Lop19_greater
    .word .Lop20_less_or_equal
    .word .Lop21_greater_or_equal
    .word .Lop22_equal
    .word .Lop23_not_equal
    .word .Lop24_push
    .word .Lop25_call
    .word .Lop26_return_value
    .word .Lop27_enter
    .word .Lop28_return
    .word .Lop29_load_indexed
    .word .Lop30_store_indexed

/* 0x800886A4, void *[14]: the native functions a call with mode 6 names, by number. */
.globl D_800886A4
D_800886A4:
    .word func_1509DD10
    .word func_1509DD20
    .word func_1509DD30
    .word .Lnative_03_handler_a
    .word .Lnative_04_handler_b
    .word .Lnative_05_handler_c
    .word .Lnative_06_handler_d
    .word .Lnative_07_random
    .word .Lnative_08_frame_step
    .word .Lnative_09_timer_up
    .word .Lnative_10_timer_down
    .word .Lnative_11_fixed_multiply
    .word .Lnative_12_fixed_divide
    .word func_1509DD40
.balign 16
