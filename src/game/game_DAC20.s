/* US game: stop with a system-call exception. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xAD770:0xAD780.
 *
 * func_150AD770: raise a system-call exception.
 *   Called from C as void func_150AD770(void). Several callers store a code in
 *   D_8003C8E0 just before; the fault display (func_80007DAC in
 *   src/main/init_71D0.s) shows that word.
 *   Inputs, outputs: none.
 *   Clobbers: nothing here; the exception handler takes over.
 *   Has no return. If the thread were resumed after the syscall, it would run
 *   through the nops into func_150AD780 (src/game/game_DAC30.c), which follows
 *   directly.
 *
 * The exception handler func_800071D0 has no case for a syscall and takes its
 * fault path (see src/main/init_71D0.s). The debugger
 * (src/done/debugger/debugger_0000.c) compares the stopped thread's program
 * counter with this address and its Cause with 0x20, the syscall code, to
 * recognise a stop made here. So the syscall must stay the first instruction.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4



.type func_150AD770, @function
.globl func_150AD770
func_150AD770:
    syscall    0
.size func_150AD770, . - func_150AD770

/* Original alignment. */
    nop
    nop
    nop
