#!/usr/bin/env python3
"""Count handwritten-code markers in original_asm routines and in matched C.

Every marker is read from the ROM words of the registered span, never from the
recorded reason or from disassembler text. The matched C functions are the
control: a marker says something only when matched C never shows it.

    python3 scripts/original_asm_audit.py            # table per routine + control
    python3 scripts/original_asm_audit.py --detail func_150A6760
    python3 scripts/original_asm_audit.py --control J  # matched functions with J
    python3 scripts/original_asm_audit.py --elf a.o b.o  # .text of test objects
    python3 scripts/original_asm_audit.py --groups     # object chains by alignment
    python3 scripts/original_asm_audit.py --pieces     # spans cut at uncrossed returns

Needs the owned ROM and build/game-reference/us/game.code.bin (./conker game-asm).
"""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parent.parent
GAME_SHA1 = '90d7bf2f61e5fd4e2e6b72ea4d21ce9447382fe5'
ROM_SHA1 = '4cbadd3c4e0729dec46af64ad018050eada4f47a'
DEBUGGER_ROM = 0x19EA88

GPR = ('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 '
       's0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra').split()
SP, RA, GP = 29, 31, 28
HI, LO, FCC = 64, 65, 66
SAVED = set(range(16, 24)) | {30}
SAVED_FP = set(range(32 + 20, 64))
ARGS = {4, 5, 6, 7, 32 + 12, 32 + 13, 32 + 14, 32 + 15}
RETURNS = {2, 3, 32, 33, 34, 35}
MARKERS = {
    'T': 'trapping add/addi/sub',
    'D': '64-bit integer instruction',
    'P': 'CP0, TLB, cache or eret instruction',
    'S': 'syscall',
    'J': 'absolute j to an address inside the span',
    'XJ': 'absolute j out of the span',
    'XB': 'conditional or relative branch out of the span',
    'XR': 'jr through a register other than $ra whose value is not a loaded table entry',
    'NR': 'no jr $ra in the span',
    'C': 'cvt.w with no ctc1 within eight instructions',
    'F': 'single-precision arithmetic on an odd FP register',
    'FM': 'GPR parked in an FP register: mtc1 of an entry-valued saved GPR',
    'R': 'register read that no path defines (not argument, $sp, $ra or a save)',
    'RC': 'caller-saved register read after a call that no path redefines',
    'W': 'callee-saved register written, never stored in the span',
    'WG': '$gp written',
    'WK': '$k0/$k1 used',
    'KA': '$ra saved below the 16-byte o32 argument area of a calling function',
    'KM': '$sp adjusted other than one allocate and matching releases',
    'KB': 'store below $sp',
    'JA': 'absolute j inside the span together with a compare into $at',
    'ZD': 'addiu rX, $zero, 0 whose value is never read',
    'KR': '$ra written other than by a call or a stack reload',
    'KC': '$ra or a callee-saved register stored at or above the allocated frame',
    'DW': 'register written, never read and not a result (dead write)',
    'GO': '$t0-$t5 used although $t6-$t9 and one of $v0, $v1, $a0-$a3 are never named',
    'SU': 'five or more callee-saved registers saved and restored but never otherwise used',
    'SS': 'shift result shifted again in the same register (32-bit conversions excluded)',
    'UB': 'nop in a conditional-branch or call slot although an earlier ALU instruction could fill it',
    'Z': 'addiu rX, $zero, 0',
}


class Ins:
    __slots__ = ('a', 'w', 'n', 'd', 'u', 't', 'rs', 'rt', 'rd', 'imm', 'fmt')

    def __repr__(self):
        return f'{self.a:08X} {self.n}'


SPECIAL = {
    0: 'sll', 2: 'srl', 3: 'sra', 4: 'sllv', 6: 'srlv', 7: 'srav', 8: 'jr', 9: 'jalr',
    12: 'syscall', 13: 'break', 15: 'sync', 16: 'mfhi', 17: 'mthi', 18: 'mflo', 19: 'mtlo',
    20: 'dsllv', 22: 'dsrlv', 23: 'dsrav', 24: 'mult', 25: 'multu', 26: 'div', 27: 'divu',
    28: 'dmult', 29: 'dmultu', 30: 'ddiv', 31: 'ddivu', 32: 'add', 33: 'addu', 34: 'sub',
    35: 'subu', 36: 'and', 37: 'or', 38: 'xor', 39: 'nor', 42: 'slt', 43: 'sltu',
    44: 'dadd', 45: 'daddu', 46: 'dsub', 47: 'dsubu', 48: 'tge', 49: 'tgeu', 50: 'tlt',
    51: 'tltu', 52: 'teq', 54: 'tne', 56: 'dsll', 58: 'dsrl', 59: 'dsra', 60: 'dsll32',
    62: 'dsrl32', 63: 'dsra32'}
IMM = {8: 'addi', 9: 'addiu', 10: 'slti', 11: 'sltiu', 12: 'andi', 13: 'ori', 14: 'xori',
       15: 'lui', 24: 'daddi', 25: 'daddiu'}
LOAD = {26: 'ldl', 27: 'ldr', 32: 'lb', 33: 'lh', 34: 'lwl', 35: 'lw', 36: 'lbu', 37: 'lhu',
        38: 'lwr', 39: 'lwu', 48: 'll', 52: 'lld', 55: 'ld'}
STORE = {40: 'sb', 41: 'sh', 42: 'swl', 43: 'sw', 44: 'sdl', 45: 'sdr', 46: 'swr', 56: 'sc',
         60: 'scd', 63: 'sd'}
FLOAD = {49: 'lwc1', 53: 'ldc1'}
FSTORE = {57: 'swc1', 61: 'sdc1'}
BRANCH = {4: 'beq', 5: 'bne', 6: 'blez', 7: 'bgtz', 20: 'beql', 21: 'bnel', 22: 'blezl', 23: 'bgtzl'}
REGIMM = {0: 'bltz', 1: 'bgez', 2: 'bltzl', 3: 'bgezl', 16: 'bltzal', 17: 'bgezal'}
FOPS = {0: 'add', 1: 'sub', 2: 'mul', 3: 'div', 4: 'sqrt', 5: 'abs', 6: 'mov', 7: 'neg',
        8: 'round.l', 9: 'trunc.l', 10: 'ceil.l', 11: 'floor.l', 12: 'round.w', 13: 'trunc.w',
        14: 'ceil.w', 15: 'floor.w', 32: 'cvt.s', 33: 'cvt.d', 36: 'cvt.w', 37: 'cvt.l'}
WIDE = {'ld', 'sd', 'ldl', 'ldr', 'sdl', 'sdr', 'lwu', 'lld', 'scd', 'daddi', 'daddiu', 'dsllv',
        'dsrlv', 'dsrav', 'dmult', 'dmultu', 'ddiv', 'ddivu', 'dadd', 'daddu', 'dsub', 'dsubu',
        'dsll', 'dsrl', 'dsra', 'dsll32', 'dsrl32', 'dsra32', 'dmtc1', 'dmfc1', 'dmfc0', 'dmtc0'}


def fp(reg, fmt):
    return {32 + reg, 32 + (reg ^ 1)} if fmt in ('d', 'l') else {32 + reg}


def decode(a, w):
    i = Ins()
    i.a, i.w, i.t, i.fmt = a, w, None, None
    op = w >> 26
    i.rs, i.rt, i.rd = rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    i.imm = imm = (w & 0xFFFF) - ((w & 0x8000) << 1)
    n, d, u = None, set(), set()
    if w == 0:
        n = 'nop'
    elif op == 0:
        f = w & 63
        n = SPECIAL.get(f)
        if n in ('jr', 'jalr'):
            u = {rs}
            d = {rd} if n == 'jalr' else set()
        elif n in ('syscall', 'break', 'sync'):
            pass
        elif n in ('mfhi', 'mflo'):
            d, u = {rd}, {HI if n == 'mfhi' else LO}
        elif n in ('mthi', 'mtlo'):
            d, u = {HI if n == 'mthi' else LO}, {rs}
        elif n and 24 <= f <= 31:
            d, u = {HI, LO}, {rs, rt}
        elif n and 48 <= f <= 54:
            u = {rs, rt}
        elif n in ('sll', 'srl', 'sra', 'dsll', 'dsrl', 'dsra', 'dsll32', 'dsrl32', 'dsra32'):
            d, u = {rd}, {rt}
        elif n:
            d, u = {rd}, {rs, rt}
    elif op == 1:
        n = REGIMM.get(rt)
        u, i.t = {rs}, a + 4 + imm * 4
    elif op in (2, 3):
        n = 'j' if op == 2 else 'jal'
        i.t = (a & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
        d = {RA} if op == 3 else set()
    elif op in BRANCH:
        n = BRANCH[op]
        u, i.t = {rs, rt}, a + 4 + imm * 4
    elif op in IMM:
        n = IMM[op]
        d, u = {rt}, ({rs} if n != 'lui' else set())
    elif op in LOAD:
        n = LOAD[op]
        d, u = {rt}, {rs}
        if n in ('lwl', 'lwr', 'ldl', 'ldr'):
            u = {rs}  # merges: the partner load defines the rest
    elif op in STORE:
        n = STORE[op]
        u = {rs, rt}
    elif op in FLOAD:
        n = FLOAD[op]
        i.fmt = 'd' if n == 'ldc1' else 's'
        d, u = fp(rt, i.fmt), {rs}
    elif op in FSTORE:
        n = FSTORE[op]
        i.fmt = 'd' if n == 'sdc1' else 's'
        u = fp(rt, i.fmt) | {rs}
    elif op == 47:
        n, u = 'cache', {rs}
    elif op == 16:
        if rs == 0:
            n, d = 'mfc0', {rt}
        elif rs == 4:
            n, u = 'mtc0', {rt}
        elif rs in (1, 5):
            n = 'dmfc0' if rs == 1 else 'dmtc0'
        elif rs >= 16:
            n = {1: 'tlbr', 2: 'tlbwi', 6: 'tlbwr', 8: 'tlbp', 24: 'eret'}.get(w & 63)
    elif op == 17:
        if rs in (0, 1, 2, 4, 5, 6):
            n = {0: 'mfc1', 1: 'dmfc1', 2: 'cfc1', 4: 'mtc1', 5: 'dmtc1', 6: 'ctc1'}[rs]
            i.fmt = 's'
            if n == 'mfc1' or n == 'dmfc1':
                d, u = {rt}, {32 + rd}
            elif n == 'mtc1' or n == 'dmtc1':
                d, u = {32 + rd}, {rt}
            elif n == 'cfc1':
                d = {rt}
            else:
                u = {rt}
        elif rs == 8:
            n = ('bc1f', 'bc1t', 'bc1fl', 'bc1tl')[rt & 3]
            u, i.t = {FCC}, a + 4 + imm * 4
        elif rs in (16, 17, 20, 21):
            i.fmt = fmt = {16: 's', 17: 'd', 20: 'w', 21: 'l'}[rs]
            f, fs, fd = w & 63, rd, (w >> 6) & 31
            if f >= 48:
                n, d, u = 'c.' + fmt, {FCC}, fp(fs, fmt) | fp(rt, fmt)
            elif f in FOPS:
                n = FOPS[f] + '.' + fmt
                u = fp(fs, fmt) | (fp(rt, fmt) if f < 4 else set())
                out = {32: 's', 33: 'd', 36: 's', 37: 'd'}.get(f, 'd' if 8 <= f <= 11 else
                                                             's' if 12 <= f <= 15 else fmt)
                d = fp(fd, out)
    i.n = n or f'.word{op}'
    i.d, i.u = d - {0}, u - {0}
    return i


CALLS = ('jal', 'jalr', 'bltzal', 'bgezal')
CALLER_SAVED = (({1, 2, 3} | set(range(4, 16)) | {24, 25} | set(range(32, 52)) | {HI, LO, FCC})
                - RETURNS)


def is_exit(i):
    return i.n == 'jr' or i.n == 'j'


def live_out(code, start, table_targets):
    """Backward liveness after each instruction; None where no path to an exit is known."""
    n = len(code)
    results = RETURNS | SAVED | SAVED_FP | {SP, GP, RA, 26, 27}
    everything = set(range(67))
    before = [set() for _ in range(n + 2)]
    after = [set() for _ in range(n)]
    changed = True

    def at(k):
        return before[k] if 0 <= k < n else everything
    while changed:
        changed = False
        for k in range(n - 1, -1, -1):
            i = code[k]
            prior = code[k - 1] if k else None
            if prior is not None and (prior.t is not None or prior.n in ('jr', 'jalr')):
                # k is a delay slot: control continues where the branch goes
                b = prior
                if b.n in CALLS:
                    out = (at(k + 1) - CALLER_SAVED - RETURNS) | ARGS | {SP, GP, RA}
                elif b.n == 'jr':
                    out = set(results) if b.rs == RA else set(everything)
                    if b.rs != RA and table_targets:
                        out = set().union(*(at(t) for t in table_targets))
                elif b.n == 'j' or b.w >> 16 == 0x1000:
                    out = set(at((b.t - start) // 4))
                else:
                    out = at((b.t - start) // 4) | (set() if b.n.endswith('l') else at(k + 1))
                # a branch may also target the slot itself
            else:
                out = set(at(k + 1))
            if i.t is not None or i.n in ('jr', 'jalr'):
                if i.n.endswith('l') and i.n not in CALLS:
                    out = out | at(k + 2)
            new = (out - i.d) | i.u
            if out != after[k] or new != before[k]:
                after[k], before[k] = out, new
                changed = True
    return after


def flow(code, start, table_targets):
    """Forward may-define sets. Returns regs possibly defined before each instruction.

    The state holds, per register, a bitmask: 1 entry value may reach here,
    2 some definition may reach here, 4 a call's clobber may reach here.
    """
    n = len(code)
    order = [None] * n
    entry = {r: 1 for r in range(67)}
    order[0] = entry
    work = collections.deque([(0, entry)])
    seeds = [0]

    def step(state, i):
        out = state
        if i.d:
            out = dict(state)
            for r in i.d:
                out[r] = 2
        return out

    def merge(index, state):
        if not 0 <= index < n:
            return
        old = order[index]
        if old is None:
            order[index] = dict(state)
            work.append((index, order[index]))
            return
        changed = False
        for r, v in state.items():
            if old[r] | v != old[r]:
                old[r] |= v
                changed = True
        if changed:
            work.append((index, old))

    in_slot = {}

    def run():
        while work:
            k, state = work.popleft()
            i = code[k]
            after = step(state, i)
            if i.t is None and i.n not in ('jr', 'jalr', 'eret'):
                merge(k + 1, after)
                continue
            if i.n == 'eret':
                continue
            # delay slot
            slot = code[k + 1] if k + 1 < n else None
            taken = after
            if slot is not None:
                in_slot.setdefault(k + 1, dict(after))
                for r, v in after.items():
                    in_slot[k + 1][r] |= v
                taken = step(after, slot)
            likely = i.n.endswith('l') and i.n not in CALLS
            if i.n in CALLS:
                called = dict(taken)
                for r in CALLER_SAVED:
                    called[r] = 4
                for r in RETURNS:
                    called[r] = 2
                merge(k + 2, called)
            elif i.n == 'j':
                merge((i.t - start) // 4, taken)
            elif i.n == 'jr':
                if i.rs != RA:
                    for t in table_targets:
                        merge(t, taken)
            else:
                always = i.w >> 16 == 0x1000
                merge((i.t - start) // 4, taken)
                if not always:
                    merge(k + 2, after if likely else taken)

    run()
    # code no known edge reaches: continue from an all-defined state
    for k in range(n):
        if order[k] is None and k not in in_slot:
            order[k] = {r: 2 for r in range(67)}
            work.append((k, order[k]))
            seeds.append(k)
            run()
    for k, s in in_slot.items():
        if order[k] is None:
            order[k] = s
        else:
            for r, v in s.items():
                order[k][r] |= v
    return order, seeds


def analyse(start, words, table_targets=()):
    code = [decode(start + 4 * k, w) for k, w in enumerate(words)]
    end = start + 4 * len(words)
    hits = collections.defaultdict(list)

    def hit(m, i, note=''):
        hits[m].append((i.a, i.n + (' ' + note if note else '')))

    calls = any(i.n in CALLS for i in code)
    alloc = [i for i in code if i.n in ('addiu', 'addi', 'daddiu') and i.rt == SP and i.rs == SP]
    frames = [-i.imm for i in alloc if i.imm < 0]
    frame = frames[0] if frames else 0
    stored = set()
    for i in code:
        if i.n in ('sw', 'sd') or i.n in ('swc1', 'sdc1'):
            stored |= i.u - {i.rs}
    for k, i in enumerate(code):
        n = i.n
        if n in ('add', 'addi', 'sub'):
            hit('T', i)
        if n in WIDE:
            hit('D', i)
        if n in ('mfc0', 'mtc0', 'tlbr', 'tlbwi', 'tlbwr', 'tlbp', 'eret', 'cache', 'dmfc0', 'dmtc0'):
            hit('P', i)
        if n == 'syscall':
            hit('S', i)
        if n == 'j':
            hit('J' if start <= i.t < end else 'XJ', i, f'0x{i.t:08X}')
        elif i.t is not None and n not in CALLS and not start <= i.t < end:
            hit('XB', i, f'0x{i.t:08X}')
        if n == 'jr' and i.rs != RA:
            source = next((p for p in reversed(code[max(0, k - 12):k]) if i.rs in p.d), None)
            if source is None or source.n != 'lw' or source.rs == SP:
                hit('XR', i, '$' + GPR[i.rs])
        if n in ('cvt.w.s', 'cvt.w.d'):
            near = code[max(0, k - 8):k + 9]
            if not any(p.n == 'ctc1' for p in near):
                hit('C', i)
        # not lwc1/swc1 (-mips1 moves doubles that way) and not trunc.l (64-bit result pair)
        if (n.endswith('.s') and '.l.' not in n) or n in ('cvt.s.w', 'cvt.s.d'):
            regs = {r for r in i.d | i.u if 32 <= r < 64 and r & 1}
            if i.fmt == 'd':
                regs = {r for r in i.d if r & 1}
            if n.startswith('cvt.d'):
                regs = set()
            if regs:
                hit('F', i, ' '.join(f'$f{r - 32}' for r in sorted(regs)))
        if GP in i.d:
            hit('WG', i)
        if (i.d | i.u) & {26, 27}:
            hit('WK', i)
        if RA in i.d and n not in CALLS and not (n in ('lw', 'ld') and i.rs == SP):
            hit('KR', i)
        if n in ('sw', 'sd') and i.rt == RA and i.rs == SP and calls and i.imm < 16:
            hit('KA', i, f'{i.imm:#x}($sp)')
        if (n in STORE.values() or n in FSTORE.values()) and i.rs == SP and i.imm < 0:
            hit('KB', i, f'{i.imm:#x}($sp)')
        if SP in i.d and i not in alloc:
            hit('KM', i, '$sp set')
        if n == 'addiu' and i.rs == 0 and i.imm == 0:
            hit('Z', i, '$' + GPR[i.rt])
    if len(set(frames)) > 1 or len(frames) > 1 or any(i.imm > 0 and i.imm != frame for i in alloc):
        for i in alloc:
            hit('KM', i, f'{i.imm:+#x}')
    if not any(i.n == 'jr' and i.rs == RA for i in code):
        hits['NR'].append((start, 'no jr $ra'))
    for i in code:
        if i.n in ('sw', 'sd', 'swc1', 'sdc1') and i.rs == SP and i.imm >= frame:
            r = i.rt if i.n in ('sw', 'sd') else 32 + i.rt
            if r in SAVED | SAVED_FP | {RA, GP}:
                hit('KC', i, f'{i.imm:#x}($sp)')
    named = set().union(*(i.d | i.u for i in code))
    if named & set(range(8, 14)) and not named & {14, 15, 24, 25} and not named >= {2, 3, 4, 5, 6, 7}:
        hits['GO'].append((start, ' '.join('$' + GPR[r] for r in sorted(named) if r < 32)))
    for r in sorted(SAVED):
        if any(i.n == 'sw' and i.rs == SP and i.rt == r for i in code) and all(
                (i.n in ('sw', 'lw') and i.rs == SP and i.rt == r) for i in code if r in i.d | i.u):
            hits['SU'].append((start, '$' + GPR[r]))
    if len(hits['SU']) < 5:
        del hits['SU']
    shifts = {'sll', 'srl', 'sra', 'dsll', 'dsrl', 'dsra', 'dsll32', 'dsrl32', 'dsra32'}
    heads = {(i.t - start) // 4 for i in code if i.t is not None and i.n not in CALLS and start <= i.t < end}
    heads |= set(table_targets)
    for k, i in enumerate(code):
        if i.n not in shifts or i.rd != i.rt:
            continue
        for p in reversed(code[max(0, k - 6):k]):
            if i.rd in p.d | p.u:
                wide = p.n.endswith('32') and i.n.endswith('32') and (p.w >> 6 & 31, i.w >> 6 & 31) == (0, 0)
                if p.n in shifts and i.rd in p.d and not wide:
                    hit('SS', i, '$' + GPR[i.rd])
                break
    alu = shifts | {'addiu', 'addu', 'subu', 'or', 'and', 'xor', 'nor', 'andi', 'ori', 'xori',
                    'lui', 'slt', 'slti', 'sltu', 'sltiu', 'daddiu', 'daddu', 'add', 'addi', 'sub'}
    for k, i in enumerate(code[:-1]):
        branch = i.t is not None and i.n not in ('j', 'jal') and i.w >> 16 != 0x1000 and not i.n.endswith('l')
        if not (branch or i.n in ('jal', 'jalr')) or code[k + 1].w:
            continue
        touched_d, touched_u = set(i.d), set(i.u)
        for q in range(k - 1, -1, -1):
            c = code[q]
            if q + 1 in heads or c.t is not None or c.n in ('jr', 'jalr', 'syscall', 'break'):
                break
            slot = q and (code[q - 1].t is not None or code[q - 1].n in ('jr', 'jalr'))
            if slot:
                break
            if c.n in alu and SP not in c.d and not c.d & (touched_d | touched_u) and not c.u & touched_d:
                hit('UB', i, f'could take 0x{c.a:08X} {c.n}')
                break
            touched_d |= c.d
            touched_u |= c.u
            if q in heads:
                break
    after = live_out(code, start, table_targets)
    for k, i in enumerate(code):
        dead = {r for r in i.d if r not in after[k] and r not in (HI, LO, FCC)}
        if dead and dead == i.d - {HI, LO, FCC} and i.n not in CALLS:
            hit('DW', i, ' '.join('$' + (GPR[r] if r < 32 else f'f{r - 32}') for r in sorted(dead)))
            if i.n == 'addiu' and i.rs == 0 and i.imm == 0:
                hit('ZD', i, '$' + GPR[i.rt])
    # IDO never emits the j; GCC never compares into $at, the assembler's register
    compares = [i for i in code if i.n in ('slt', 'sltu', 'slti', 'sltiu') and 1 in i.d]
    if 'J' in hits and compares:
        hit('JA', compares[0], 'with ' + hits['J'][0][1])
    order, _ = flow(code, start, table_targets)
    allowed = ARGS | {0, SP, RA, FCC}
    for k, i in enumerate(code):
        s = order[k]
        for r in i.u:
            if r in allowed:
                continue
            if s[r] == 1:
                name = GPR[r] if r < 32 else f'f{r - 32}' if r < 64 else {HI: 'hi', LO: 'lo'}[r]
                save = i.n in ('sw', 'sd', 'swc1', 'sdc1') and i.rs == SP and r != i.rs
                if save:
                    continue
                if i.n in ('mtc1',) and r in SAVED | {GP}:
                    hit('FM', i, '$' + name)
                hit('R', i, '$' + name)
            elif s[r] == 4:
                name = GPR[r] if r < 32 else f'f{r - 32}' if r < 64 else {HI: 'hi', LO: 'lo'}[r]
                hit('RC', i, '$' + name)
    for k, i in enumerate(code):
        for r in i.d:
            if (r in SAVED or r in SAVED_FP) and r not in stored and (r ^ 1) not in (
                    stored if r in SAVED_FP else ()):
                hit('W', i, '$' + (GPR[r] if r < 32 else f'f{r - 32}'))
    return code, hits


def jump_table_targets(start, words, read_word):
    """Interior targets of compiler jump tables: lui/addiu or lui+lw pairs before a jr."""
    code = [decode(start + 4 * k, w) for k, w in enumerate(words)]
    end = start + 4 * len(words)
    out = set()
    for k, i in enumerate(code):
        if i.n != 'jr' or i.rs == RA:
            continue
        for p in range(k - 1, max(-1, k - 16), -1):
            q = code[p]
            if q.n == 'lw' and i.rs in q.d:
                hi = next((c for c in reversed(code[max(0, p - 10):p]) if c.n == 'lui'), None)
                if hi:
                    addr = ((hi.imm & 0xFFFF) << 16) + q.imm
                    for x in range(512):
                        t = read_word(addr + 4 * x)
                        if t is None or not start <= t < end or t & 3:
                            break
                        out.add((t - start) // 4)
                break
    return out


class Image:
    def __init__(self, root):
        self.rom = (root / 'roms/baserom.us.z64').read_bytes()
        self.game = (root / 'build/game-reference/us/game.code.bin').read_bytes()
        if hashlib.sha1(self.rom).hexdigest() != ROM_SHA1:
            raise SystemExit('ROM SHA-1 differs from the reviewed US ROM')
        if hashlib.sha1(self.game).hexdigest() != GAME_SHA1:
            raise SystemExit('game.code.bin differs from the reviewed US game code')

    def read(self, overlay, vram, size):
        if overlay == 'game':
            data, offset = self.game, vram - 0x15000000
        elif overlay == 'debugger':
            data, offset = self.rom, vram - 0x16000000 + DEBUGGER_ROM
        else:
            data, offset = self.rom, (vram & 0x0FFFFFFF)
        return data[offset:offset + size]

    def functions(self):
        inventory = json.loads((ROOT / 'progress/functions.json').read_text())['functions']
        listed = [(item['overlay'], int(us['vram'], 16), item, us) for item in inventory
                  if (us := item['regions'].get('us'))]
        listed.sort(key=lambda row: row[:2])
        for k, (overlay, vram, item, us) in enumerate(listed):
            if 'size_bytes' not in us:
                # 245 early GAME records carry no size: use the next registered start
                us = dict(us, size_bytes=listed[k + 1][1] - vram)
            yield item, us, vram


def words_of(data):
    return list(struct.unpack(f'>{len(data) // 4}I', data))


def analyse_function(image, item, us, vram):
    data = image.read(item['overlay'], vram, us['size_bytes'])
    words = words_of(data)

    def read_word(addr):
        if item['overlay'] == 'game' and 0x15000000 <= addr < 0x15000000 + len(image.game) - 3:
            return struct.unpack_from('>I', image.game, addr - 0x15000000)[0]
        if item['overlay'] == 'main' and 0x80000000 <= addr < 0x80100000:
            return struct.unpack_from('>I', image.rom, addr & 0x0FFFFFFF)[0]
        return None
    # `j` in main code targets the 0x80000000 or the 0x10000000 alias
    code, hits = analyse(vram, words, jump_table_targets(vram, words, read_word))
    return data, code, hits


def elf_functions(path):
    data = Path(path).read_bytes()
    shoff, = struct.unpack_from('>I', data, 32)
    shentsize, shnum, shstr = struct.unpack_from('>3H', data, 46)
    sections = [struct.unpack_from('>10I', data, shoff + k * shentsize) for k in range(shnum)]
    names = sections[shstr][4]

    def text(at):
        return data[at:data.index(b'\0', at)].decode()
    index = next(k for k, s in enumerate(sections) if text(names + s[0]) == '.text')
    body = data[sections[index][4]:sections[index][4] + sections[index][5]]
    symtab = next(s for s in sections if s[1] == 2)
    strings = sections[symtab[6]][4]
    found = {}
    for at in range(symtab[4], symtab[4] + symtab[5], 16):
        name, value, size, info, _, shndx = struct.unpack_from('>3I2BH', data, at)
        if shndx == index and info & 15 == 2:
            found[value] = (text(strings + name), size)
    starts = sorted(found)
    for k, value in enumerate(starts):
        stop = starts[k + 1] if k + 1 < len(starts) else len(body)
        yield found[value][0], value, body[value:stop], body


def groups(image):
    """Chains of routines where each member after the first starts off a 16-byte boundary."""
    listed = list(image.functions())
    units = collections.defaultdict(list)
    for item, us, vram in listed:
        units[item['source']].append(vram)
    inventory = json.loads((ROOT / 'progress/source_units.json').read_text())['source_units']
    done = [min(units[unit['source']]) for unit in inventory if unit['integration'] == 'c']
    print(f'completed C units: {len(done)}; starting off a 16-byte boundary: {sum(v % 16 != 0 for v in done)}')
    chains, chain = [], []
    for k, (item, us, vram) in enumerate(listed):
        previous = listed[k - 1] if k else None
        joined = (chain and previous[0]['overlay'] == item['overlay']
                  and previous[2] + previous[1]['size_bytes'] == vram and vram % 16)
        if not joined:
            chain = []
            chains.append(chain)
        chain.append(us)
    mixed = 0
    for chain in chains:
        states = {us['state'] for us in chain}
        if 'original_asm' in states:
            mixed += len(states) > 1
            if len(chain) > 1:
                print(' + '.join(us['symbol'] + ('' if us['state'] == 'original_asm' else ' (matched C)')
                                 for us in chain))
    print(f'chains mixing matched C and original_asm: {mixed}')


PROOF = ('P', 'S', 'T', 'C', 'NR', 'XJ', 'XB', 'XR', 'FM', 'R', 'RC', 'W', 'WG', 'WK', 'KA', 'KB', 'JA', 'ZD')
OTHER = ('J', 'F', 'KM', 'GO', 'D')


def call_sites(image):
    """jal targets and data words by address: who enters an interior address."""
    calls, words = collections.Counter(), collections.Counter()
    for item, us, vram in image.functions():
        for w in words_of(image.read(item['overlay'], vram, us['size_bytes'])):
            if w >> 26 == 3:
                calls[(w & 0x3FFFFFF) << 2] += 1
    for data in (image.game, image.rom[:0x42450]):
        for (w,) in struct.iter_unpack('>I', data[:len(data) & ~3]):
            if 0x15000000 <= w < 0x15200000:
                words[w] += 1
            elif 0x80000000 <= w < 0x80042450 or 0x10000000 <= w < 0x10042450:
                words[w & 0x0FFFFFFF] += 1
    return calls, words


def pieces(image, only=None):
    """Cut each original_asm span after every unconditional exit no branch crosses."""
    calls, words = call_sites(image)
    for item, us, vram in image.functions():
        if us['state'] != 'original_asm' or (only and us['symbol'] not in only):
            continue
        data = image.read(item['overlay'], vram, us['size_bytes'])
        code = [decode(vram + 4 * k, w) for k, w in enumerate(words_of(data))]
        end = vram + len(data)
        spans = [(i.a, i.t) for i in code if i.t is not None and i.n not in CALLS and vram <= i.t < end]
        cuts = [vram]
        for k, i in enumerate(code[:-2]):
            leaves = i.n in ('jr', 'eret') or (i.n == 'j' and not vram <= i.t < end) or (
                i.w >> 16 == 0x1000 and not vram <= i.t < end)
            after = code[k + 2].a if i.n != 'eret' else code[k + 1].a
            if leaves and not any(min(a, t) < after <= max(a, t) for a, t in spans):
                cuts.append(after)
        cuts = sorted(set(cuts)) + [end]
        rows = []
        for start, stop in zip(cuts, cuts[1:]):
            body = words_of(data[start - vram:stop - vram])
            while body and body[-1] == 0 and len(body) > 1 and decode(0, body[-2]).n not in ('jr', 'j', 'jal', 'jalr') \
                    and decode(0, body[-2]).t is None:
                body.pop()
            if not any(body):
                continue
            key = start & 0x0FFFFFFF if item['overlay'] == 'main' else start
            _, hits = analyse(start, body)
            proof = ' '.join(f'{m}{len(hits[m])}' for m in PROOF if m in hits)
            other = ' '.join(f'{m}{len(hits[m])}' for m in OTHER if m in hits)
            rows.append((start, 4 * len(body), calls[key & 0x0FFFFFFF if item['overlay'] != 'main' else key],
                         words[key], proof, other))
        if len(rows) > 1 or (only and us['symbol'] in only):
            print(us['symbol'], us['size_bytes'])
            for start, size, jal, word, proof, other in rows:
                flag = '' if proof else ('  <-- no proof marker' if not other else '  <-- only ' + other)
                print(f'  0x{start:08X} {size:5} bytes  jal {jal:3}  data words {word:2}  [{proof}] ({other}){flag}')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--detail', nargs='+', metavar='FUNC')
    parser.add_argument('--control', metavar='MARKER')
    parser.add_argument('--json', type=Path)
    parser.add_argument('--elf', nargs='+', type=Path)
    parser.add_argument('--groups', action='store_true')
    parser.add_argument('--pieces', nargs='*', metavar='FUNC')
    args = parser.parse_args()
    if args.elf:
        total = collections.Counter()
        count = 0
        for path in args.elf:
            for name, value, body, _ in elf_functions(path):
                count += 1
                _, hits = analyse(value, words_of(body))
                for m in hits:
                    total[m] += 1
                if args.detail and name in args.detail:
                    print(name, {m: h[:4] for m, h in hits.items()})
        print(f'{count} functions:', dict(total))
        return 0
    image = Image(ROOT)
    if args.groups:
        groups(image)
        return 0
    if args.pieces is not None:
        pieces(image, args.pieces)
        return 0
    control, control_names, audited = collections.Counter(), collections.defaultdict(list), []
    matched = 0
    for item, us, vram in image.functions():
        if us['state'] == 'matched' and not args.detail:
            matched += 1
            _, _, hits = analyse_function(image, item, us, vram)
            for m in hits:
                control[m] += 1
                control_names[m].append((us['symbol'], hits[m]))
        elif us['state'] == 'original_asm':
            data, code, hits = analyse_function(image, item, us, vram)
            expected = us['evidence'].get('span_sha256')
            if expected and hashlib.sha256(data).hexdigest() != expected:
                raise SystemExit(f"{us['symbol']}: ROM span differs from its recorded proof")
            audited.append((item, us, vram, code, hits))
    if args.detail:
        for item, us, vram, code, hits in audited:
            if us['symbol'] in args.detail:
                print(us['symbol'], us['size_bytes'])
                for m, rows in sorted(hits.items()):
                    print(f'  {m:3} x{len(rows):<4}', '; '.join(f'0x{a:08X} {t}' for a, t in rows[:8]))
        return 0
    if args.control:
        for name, rows in control_names[args.control]:
            print(name, '; '.join(f'0x{a:08X} {t}' for a, t in rows[:4]))
        return 0
    print(f'control: {matched} matched C functions; {len(audited)} original_asm routines')
    routines = collections.Counter(m for *_, hits in audited for m in hits)
    for m, text in MARKERS.items():
        if control[m] or routines[m]:
            print(f'  {m:3} control {control[m]:5}  routines {routines[m]:3}  {text}')
    clean = {m for m in MARKERS if not control[m]}
    for item, us, vram, code, hits in sorted(audited, key=lambda x: (x[0]['overlay'], x[2])):
        strong = ' '.join(f'{m}{len(hits[m])}' for m in MARKERS if m in hits and m in clean)
        weak = ' '.join(f'{m}{len(hits[m])}' for m in MARKERS if m in hits and m not in clean)
        print(f"{us['symbol']} {us['size_bytes']:5}  [{strong}]  ({weak})")
    if args.json:
        args.json.write_text(json.dumps({
            'control': control, 'matched': matched,
            'routines': {us['symbol']: {m: [[f'0x{a:08X}', t] for a, t in rows] for m, rows in hits.items()}
                         for item, us, vram, code, hits in audited}}, indent=1))
    return 0


if __name__ == '__main__':
    sys.exit(main())
