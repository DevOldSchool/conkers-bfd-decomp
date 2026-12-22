"""Additional candidate-time gate for ROM-backed IDO overlay switch tables.

Run only after a full-span instruction CURRENT (0): instruction offsets then
identify the candidate's dispatch relocations. This does not prove final linker
placement, replace finish, or replace linked-ROM verification.
"""
from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path
import re
import struct

import hashlib
import json
import rzip_archive
import rom_span

ROOT = Path(__file__).resolve().parents[1]


class TableEvidenceError(ValueError):
    """A switch cannot be verified, or its emitted case targets differ."""


@dataclass(frozen=True)
class Table:
    upper: int
    load: int
    targets: tuple[int, ...]

def direct_target(word: int, address: int) -> int | None:
    """Decode only architectural direct control transfers, not a full CFG."""
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    if op in (2, 3):
        return ((address + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
    conditional = (op in (4, 5, 6, 7, 20, 21, 22, 23)
                   or (op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19))
                   or (op in (16, 17, 18) and rs == 8))
    if conditional:
        displacement = word & 0xFFFF
        if displacement & 0x8000:
            displacement -= 0x10000
        return address + 4 + displacement * 4
    return None


def is_transfer(word: int, address: int) -> bool:
    return (direct_target(word, address) is not None
            or (word >> 26 == 0 and (word & 63) in (8, 9)))


def is_move(word: int) -> bool:
    """The canonical OR-with-zero register move, not arbitrary R-type ALU."""
    return (word >> 26 == 0 and word & 0x7FF == 0x25
            and ((word >> 16) & 31) == 0)


def is_unrelated_shift(word: int) -> bool:
    """`sll rd,rt,sa` with a nonzero rd: func_1514306C precomputes the default
    case's own index in its bounds branch's delay slot."""
    return (word >> 26 == 0 and word & 0x3F == 0 and (word >> 21) & 31 == 0
            and (word >> 11) & 31 != 0)


def independent_word(word: int, protected: set[int]) -> bool:
    # lw/andi/xori/sltiu into an unprotected rt; andi is the flag masking
    # func_15117F3C schedules around its guard. Stores and lwc1 (func_1506CE6C
    # reloads an FPR in its bound branch's delay slot) write no GPR at all.
    if word >> 26 == 0x11 and (word >> 21) & 31 == 16 and word & 0x3F == 6:
        return True  # mov.s writes an FPR only
    if is_unrelated_shift(word):
        return (word >> 11) & 31 not in protected
    return (word == 0 or word >> 26 in (0x28, 0x29, 0x2B, 0x31, 0x39)
            or (word >> 26 in (0x23, 0x0C, 0x0E, 0x0B) and ((word >> 16) & 31) not in protected)
            or (is_move(word) and ((word >> 11) & 31) not in protected))


def is_constant(word: int) -> bool:
    """`addiu rt,zero,imm` (li), a small constant load that reads no GPR."""
    return word >> 26 == 0x09 and (word >> 21) & 31 == 0 and (word >> 16) & 31 != 0


def is_local_immediate(word: int) -> bool:
    """`addiu rt,rs,imm` or `ori rt,rs,imm` into a real GPR other than sp.

    func_150403C8 completes the addresses and constants its loop keeps in
    saved registers between its guard and branch.
    """
    return word >> 26 in (0x09, 0x0D) and (word >> 16) & 31 not in (0, 29)


def is_unrelated_add(word: int, switch_registers: set[int]) -> bool:
    """`addu rd,rs,rt` into a real GPR other than sp that the switch never uses.

    func_150169A0 computes the address its bounds branch's delay slot stores
    to between its guard and branch.
    """
    return (word >> 26 == 0 and word & 0x7FF == 0x21
            and (word >> 11) & 31 not in switch_registers | {0, 29})


DISTANT_LIMIT = 12
WIDE_GUARD_LIMIT = 12


def initialisation_word(word: int) -> bool:
    """`li rt,imm`, `move rd,zero`, `sw zero,off(sp)` or `mov.s`: writes no live GPR input."""
    return (is_constant(word)
            or (is_move(word) and (word >> 21) & 31 == 0)
            or (word >> 26 == 0x2B and (word >> 21) & 31 == 29 and (word >> 16) & 31 == 0)
            or (word >> 26 == 0x11 and (word >> 21) & 31 == 16 and word & 0x3F == 6))


def is_index_shift(word: int) -> bool:
    return word >> 26 == 0 and word & 0x7FF == 0x80 and (word >> 21) & 31 == 0 and (word >> 11) & 31 != 0


def distant_word(word: int, protected: set[int]) -> bool:
    """Straight-line work IDO schedules between a distant guard and its branch.

    Stores, loads, addu/subu/or and mflo/mfhi only; none may write a protected
    GPR. Transfers, immediates and multiplies are not accepted here.
    """
    op = word >> 26
    if word == 0 or op in (0x28, 0x29, 0x2B, 0x39):
        return True
    if op in (0x20, 0x21, 0x23, 0x24, 0x25):
        return (word >> 16) & 31 not in protected
    if op == 0 and (word & 0x7FF in (0x21, 0x23, 0x25)
                    or word & 0xFFFF07FF in (0x10, 0x12)):
        return (word >> 11) & 31 not in protected
    return False


JOINED_LIMIT = 32


def written_gprs(word: int) -> set[int] | None:
    """GPRs an instruction writes, or None when it is not decoded here.

    Calls, register jumps, absolute jumps, traps and unlisted opcodes are not
    decoded, so a caller that requires a known result fails closed on them.
    """
    op, rs, rt, rd, funct = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31, word & 63
    if op == 0:
        # jr, jalr, syscall, break, traps; mult/div with a nonzero rd field.
        if funct in (8, 9, 12, 13) or 0x30 <= funct <= 0x36 or (funct in (0x18, 0x19, 0x1A, 0x1B) and rd):
            return None
        if funct in (0x18, 0x19, 0x1A, 0x1B):
            return set()
        return {rd} - {0}
    if op == 1:
        # bltzal-family links and the trap-immediate forms are not decoded.
        return None if rt in (16, 17, 18, 19) or 8 <= rt <= 14 else set()
    if op in (4, 5, 6, 7, 20, 21, 22, 23):
        return set()
    if 8 <= op <= 15 or 0x20 <= op <= 0x26:
        return {rt} - {0}
    if op == 0x11:
        if rs in (0, 1, 2):  # mfc1, dmfc1, cfc1
            return {rt} - {0}
        return set()
    if op in (0x28, 0x29, 0x2B, 0x31, 0x35, 0x39, 0x3D):
        return set()
    return None


def guarded_shift_path(words, edges, start, shift, guard, end):
    """Prove the two taken branches carrying a pre-scaled index in func_15031FC8.

    Each destination follows an unconditional exit, so no fallthrough can
    bypass the shift. Reject any other direct entry into either basic block.
    """
    if shift == 0 or shift + 6 >= guard or guard < 7:
        return False
    middle = (edges[shift - 1] - start) // 4 if edges[shift - 1] is not None else -1
    if not shift + 3 < middle < guard - 3:
        return False
    index = (words[shift] >> 16) & 31
    scaled = (words[shift] >> 11) & 31
    test = (words[middle] >> 16) & 31
    if (scaled == index or test in (0, index, scaled)
            or words[middle] >> 26 != 10 or (words[middle] >> 21) & 31 != index
            or words[middle + 1] >> 16 != (5 << 10 | test << 5)
            or edges[middle + 1] != start + guard * 4
            or not is_constant(words[middle + 2])
            or (words[middle + 2] >> 16) & 31 in (index, scaled)):
        return False
    for origin, dest in ((shift - 1, middle), (middle + 1, guard)):
        if (words[origin] >> 26 != 5 or (words[origin] >> 16) & 31
                or words[dest - 2] >> 16 != 0x1000
                or is_transfer(words[dest - 1], start + (dest - 1) * 4)
                or is_transfer(words[dest - 3], start + (dest - 3) * 4)):
            return False
    allowed = {(shift - 1, middle), (middle + 1, guard)}
    for i, target in enumerate(edges):
        if target is None:
            continue
        j = (target - start) // 4
        if (middle - 1 <= j <= middle + 2 or guard - 1 <= j <= end) and (i, j) not in allowed:
            return False
    return True


def guarded_entry(words, edges, start, guard, end):
    """An incoming branch may repeat the identical bounds check in its slot."""
    for i, target in enumerate(edges):
        if target is None or not start + 4 * guard < target <= start + 4 * end:
            continue
        # The taken bc1f/t path executes its delay slot even for branch-likely.
        if (target != start + (guard + 1) * 4 or i + 1 >= guard
                or words[i] >> 18 != 0x45000000 >> 18
                or words[i + 1] != words[guard]):
            return False
    return True


def reference_tables(assembly: str, code: bytes, data: bytes,
                     code_vram: int, data_vram: int) -> tuple[int, list[Table]]:
    rows = list(re.finditer(
        r"(?m)^[ \t]*/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/[^\n]*", assembly))
    if not rows:
        raise TableEvidenceError("switch reference has no raw instruction addresses")
    start = int(rows[0][1], 16)
    addresses = {int(row[1], 16) for row in rows}
    words = [int(row[2], 16) for row in rows]
    for index, row in enumerate(rows):
        address = int(row[1], 16)
        if (address != start + index * 4 or address < code_vram
                or code[address - code_vram:address - code_vram + 4] != bytes.fromhex(row[2])):
            raise TableEvidenceError("switch raw instruction bytes differ from US ROM")
    rs = lambda word: (word >> 21) & 31
    rt = lambda word: (word >> 16) & 31
    rd = lambda word: (word >> 11) & 31
    direct_edges = [direct_target(word, start + i * 4) for i, word in enumerate(words)]
    tables = []
    guarded_regions = []
    for index, row in enumerate(rows):
        name = re.search(r"%lo\(jtbl_([0-9A-Fa-f]{8})(?:_\w+)?\)", row[0])
        if name is None:
            continue
        if index < 5 or index + 2 >= len(rows):
            raise TableEvidenceError("truncated switch dispatch")
        if is_transfer(words[index + 2], start + (index + 2) * 4):
            raise TableEvidenceError("control transfer in switch jump delay slot")
        upper, add, load, jump = words[index - 2:index + 2]
        # IDO can hoist the shift over an unrelated conditional exit, leaving
        # the table upper address in the bounds branch's delay slot.
        hoisted = index >= 7 and words[index - 3] >> 26 == 4
        # func_1511E780: the bound check sits directly before the hoisted
        # bounds branch, the index shift is scheduled above an earlier
        # forward if-chain, and that chain's join branch to the bounds
        # branch carries a copy of the guard in its delay slot.
        joined = (hoisted and index >= 8 and not is_index_shift(words[index - 6])
                  and words[index - 4] >> 26 == 0x0B)
        if joined:
            hoisted = False
            region_end = index - 4  # the guard
            shift_index = None
            for i in range(region_end - 1, max(-1, region_end - 1 - JOINED_LIMIT), -1):
                if (is_index_shift(words[i]) and rt(words[i]) == rs(words[index - 4])
                        and rd(words[i]) in (rs(words[index - 1]), rt(words[index - 1]))):
                    shift_index = i
                    break
            if shift_index is None:
                raise TableEvidenceError("unsupported switch dispatch shape")
        else:
            shift_index = index - 6 if hoisted else index - 3
        # func_151E2404: the guard and shift can also be scheduled ahead of a
        # straight-line run of record copies, leaving only the bounds branch
        # and its delay slot before the table address.
        distant = (not hoisted and index >= 8 and words[index - 4] >> 26 == 4
                   and not is_index_shift(words[index - 3]))
        early = False
        if distant:
            shift_index = next((i for i in range(index - 5, max(0, index - 5 - DISTANT_LIMIT), -1)
                                if is_index_shift(words[i])), None)
            if shift_index is None:
                # func_151E22BC: the index shift is scheduled above a forward
                # if-chain, the bound check follows the chain, and a
                # straight-line run of record stores separates the check from
                # its branch.
                distant = False
                early = True
                branch_index = index - 4
                guard_index = next((i for i in range(branch_index - 1, max(0, branch_index - 1 - DISTANT_LIMIT), -1)
                                    if words[i] >> 26 == 0x0B and rt(words[i]) == rs(words[branch_index])), None)
                if guard_index is not None:
                    shift_index = next((i for i in range(guard_index - 1, max(-1, guard_index - 1 - JOINED_LIMIT), -1)
                                        if is_index_shift(words[i]) and rt(words[i]) == rs(words[guard_index])
                                        and rd(words[i]) in (rs(add), rt(add))), None)
                if shift_index is None:
                    raise TableEvidenceError("unsupported switch dispatch shape")
        shift = words[shift_index]
        if not (shift >> 26 == 0 and shift & 0x7FF == 0x80 and rs(shift) == 0 and rd(shift) != 0
                and upper >> 26 == 0x0F and rs(upper) == 0 and rt(upper) not in (0, rd(shift))
                and add >> 26 == 0 and add & 0x7FF == 0x21 and rd(add) != 0
                and {rs(add), rt(add)} == {rt(upper), rd(shift)}
                and load >> 26 == 0x23 and rs(load) == rd(add) and rt(load) != 0
                and jump == ((rt(load) << 21) | 8)):
            raise TableEvidenceError("unsupported switch dispatch shape")
        counts = []
        strict_guards = []
        if hoisted:
            guard_index = index - 7
            guard, _, exit_branch, delay, branch = words[guard_index:index - 2]
            protected = {rs(guard), rt(guard), rd(shift)}
            guard_address = start + guard_index * 4
            dispatch_end = start + (index + 2) * 4
            exit_target = direct_target(exit_branch, start + (index - 5) * 4)
            default_target = direct_target(branch, start + (index - 3) * 4)
            # Only an ordinary/likely inequality exit is supported here. Its
            # delay slot is checked even when annulled on the dispatch path.
            if (guard >> 26 == 0x0B and rs(guard) == rt(shift)
                    and rt(guard) not in (0, rs(guard), rd(shift))
                    and 0 < (guard & 0xFFFF) <= 1024
                    and exit_branch >> 26 in (5, 21)
                    and exit_target in addresses and exit_target > dispatch_end
                    and branch >> 26 == 4 and rs(branch) == rt(guard) and rt(branch) == 0
                    and default_target in addresses and default_target > dispatch_end
                    and independent_word(delay, protected)
                    and not (guard_index and is_transfer(words[guard_index - 1], guard_address - 4))
                    and not any(target is not None and guard_address < target <= dispatch_end
                                for target in direct_edges)):
                counts.append(guard & 0xFFFF)
                strict_guards.append(guard_address)
        if joined:
            guard_index, branch_index = index - 4, index - 3
            guard, branch = words[guard_index], words[branch_index]
            protected = {rt(shift), rd(shift)}
            shift_address = start + shift_index * 4
            guard_address = start + guard_index * 4
            branch_address = start + branch_index * 4
            dispatch_end = start + (index + 2) * 4
            default_target = direct_target(branch, branch_address)
            between = range(shift_index + 1, guard_index)
            sound = (guard_index - shift_index - 1 <= JOINED_LIMIT
                     and rs(guard) == rt(shift)
                     and rt(guard) not in (0, rs(guard), rd(shift))
                     and 0 < (guard & 0xFFFF) <= 1024
                     and branch >> 26 == 4 and rs(branch) == rt(guard) and rt(branch) == 0
                     and default_target in addresses and default_target > dispatch_end)
            # Also accept a proven two-hop path with the shift in the
            # first branch delay slot. Exiting paths need not preserve it.
            carried = sound and guarded_shift_path(
                words, direct_edges, start, shift_index, guard_index, index + 2)
            for i in between:
                written = written_gprs(words[i])
                target = direct_edges[i]
                if (written is None or written & protected
                        or words[i] >> 26 in (2, 3)
                        or target is not None and not shift_address < target <= branch_address
                        or target == branch_address and words[i + 1] != guard):
                    sound = False
                    break
            # Every direct entry into the shift..dispatch span must come from
            # inside it; the shift itself may be entered from outside.
            if any(target is not None and shift_address < target <= dispatch_end
                   and not shift_index <= i < index + 2
                   for i, target in enumerate(direct_edges)):
                sound = False
            if sound or carried:
                counts.append(guard & 0xFFFF)
                strict_guards.append(shift_address)
        if early:
            guard, branch = words[guard_index], words[branch_index]
            protected = {rt(shift), rd(shift)}
            shift_address = start + shift_index * 4
            guard_address = start + guard_index * 4
            dispatch_end = start + (index + 2) * 4
            default_target = direct_target(branch, start + branch_index * 4)
            # The shift and the bound check must both run: neither may sit in
            # a branch delay slot. After the check only straight-line work
            # that leaves the index, its shift and the result alone is taken.
            sound = (rs(guard) == rt(shift)
                     and rt(guard) not in (0, rs(guard), rd(shift))
                     and 0 < (guard & 0xFFFF) <= 1024
                     and branch >> 26 == 4 and rs(branch) == rt(guard) and rt(branch) == 0
                     and default_target in addresses and default_target > dispatch_end
                     and not (shift_index and is_transfer(words[shift_index - 1], shift_address - 4))
                     and not is_transfer(words[guard_index - 1], guard_address - 4)
                     and all(distant_word(word, protected | {rt(guard)})
                             for word in words[guard_index + 1:branch_index] + [words[index - 3]]))
            # Between the shift and the check: decoded instructions that
            # write neither the index nor its shift, and forward or backward
            # branches that stay between the shift and the check.
            for i in range(shift_index + 1, guard_index):
                written = written_gprs(words[i])
                target = direct_edges[i]
                if (written is None or written & protected
                        or words[i] >> 26 in (2, 3)
                        or target is not None and not shift_address < target <= guard_address):
                    sound = False
                    break
            # Every direct entry into the shift..dispatch span must come from
            # between the shift and the check.
            if any(target is not None and shift_address < target <= dispatch_end
                   and not shift_index <= i < guard_index
                   for i, target in enumerate(direct_edges)):
                sound = False
            if sound:
                counts.append(guard & 0xFFFF)
                strict_guards.append(shift_address)
        if distant:
            # func_15007168: the same straight-line work can also separate
            # the guard from the shift; there it may still write the shift's
            # destination, but never the index or the guard result.
            guard_index = next((i for i in range(shift_index - 1, max(-1, shift_index - 1 - DISTANT_LIMIT), -1)
                                if words[i] >> 26 == 0x0B and rs(words[i]) == rt(shift)), shift_index - 1)
            branch_index = index - 4
            guard, branch = words[guard_index], words[branch_index]
            protected = {rs(guard), rt(guard), rd(shift)}
            if not all(distant_word(word, {rs(guard), rt(guard)})
                       for word in words[guard_index + 1:shift_index]):
                guard_index = -1
            guard_address = start + guard_index * 4
            dispatch_end = start + (index + 2) * 4
            default_target = direct_target(branch, start + branch_index * 4)
            between = words[shift_index + 1:branch_index] + [words[index - 3]]
            if (guard_index >= 0 and guard >> 26 == 0x0B and rs(guard) == rt(shift)
                    and rt(guard) not in (0, rs(guard), rd(shift))
                    and 0 < (guard & 0xFFFF) <= 1024
                    and branch >> 26 == 4 and rs(branch) == rt(guard) and rt(branch) == 0
                    and default_target in addresses and default_target > dispatch_end
                    and all(distant_word(word, protected) for word in between)
                    and not (guard_index and is_transfer(words[guard_index - 1], guard_address - 4))
                    and not any(target is not None and guard_address < target <= dispatch_end
                                for target in direct_edges)):
                counts.append(guard & 0xFFFF)
                strict_guards.append(guard_address)
        # Permit up to four independent instructions before the branch and
        # one delay slot before the shift. The boolean xori/sltiu scheduling
        # in func_1511DD98 cannot overwrite the index or guard result. swc1
        # names an FPR in rt, not a protected GPR. func_150DBD70 schedules four
        # stack stores and func_1514CA80 four `addiu rt,zero,imm` constants
        # there; such a constant load is accepted only into an unprotected GPR
        # and only in this guard window. Direct-edge vetoes below reject
        # bypasses for the new schedule, without inferring a full CFG.
        for guard_index in (() if hoisted or distant or joined or early else range(max(0, index - 4 - WIDE_GUARD_LIMIT - 1), index - 4)):
            guard = words[guard_index]
            if not (guard >> 26 == 0x0B and rs(guard) == rt(shift) and rt(guard) != 0
                    and rt(guard) != rs(guard) and 0 < (guard & 0xFFFF) <= 1024):
                continue
            for branch_index in (index - 4, index - 5):
                if not guard_index < branch_index <= guard_index + 1 + WIDE_GUARD_LIMIT:
                    continue
                branch = words[branch_index]
                if not (branch >> 26 == 4 and rs(branch) == rt(guard) and rt(branch) == 0
                        and 0 < (branch & 0xFFFF) < 0x8000
                        and start + branch_index * 4 + 4 + (branch & 0xFFFF) * 4 in addresses):
                    continue
                before, after = words[guard_index + 1:branch_index], words[branch_index + 1:index - 3]
                independent = before + after
                # Beyond four, only local initialisation (func_15036F34 zeroes
                # ten locals between its guard and branch) may sit in between,
                # including immediates into unprotected GPRs (func_150403C8)
                # and an addu into a GPR the whole dispatch leaves alone
                # (func_150169A0).
                protected = {rs(guard), rt(guard)}
                switch_registers = protected | {rd(shift), rt(upper), rd(add), rt(load)}
                wide = branch_index - guard_index > 5
                if wide:
                    before = [word for word in before
                              if not (is_local_immediate(word) and rt(word) not in protected
                                      or is_unrelated_add(word, switch_registers))]
                    if not all(initialisation_word(word) for word in before):
                        continue
                extended = (branch_index - guard_index > 3
                            or any(word >> 26 in (0x0C, 0x0E, 0x0B) or is_move(word) or is_constant(word)
                                   or is_unrelated_shift(word)
                                   for word in independent))
                # New boolean schedules require a single direct entry at the
                # guard. Legacy forms include reviewed guard-in-delay and
                # loop-entry shapes; do not reinterpret those with this local
                # check. Resolving arbitrary indirect entries is not a CFG
                # proof supplied by this recognizer.
                if extended:
                    guard_address = start + guard_index * 4
                    dispatch_end = start + (index + 2) * 4  # jr delay slot
                    if (guard_index and is_transfer(words[guard_index - 1], guard_address - 4)
                            or not guarded_entry(words, direct_edges, start, guard_index, index + 2)):
                        continue
                if any(not (independent_word(word, protected)
                            or is_constant(word) and rt(word) not in protected)
                       for word in before + after):
                    continue
                counts.append(guard & 0xFFFF)
                if extended:
                    strict_guards.append(guard_address)
        if len(counts) != 1:
            raise TableEvidenceError("switch bound is missing or ambiguous")
        guarded_regions.extend((address, start + (index + 2) * 4) for address in strict_guards)
        lower = load & 0xFFFF
        address = (((upper & 0xFFFF) << 16) + (lower if lower < 0x8000 else lower - 0x10000)) & 0xFFFFFFFF
        offset = address - data_vram
        if address != int(name[1], 16) or offset < 0 or offset % 4 or offset + counts[0] * 4 > len(data):
            raise TableEvidenceError("switch table outside ROM overlay data")
        targets = tuple(int.from_bytes(data[pos:pos + 4], "big")
                        for pos in range(offset, offset + counts[0] * 4, 4))
        if any(target not in addresses for target in targets):
            raise TableEvidenceError("ROM case target outside registered function")
        tables.append(Table((index - 2) * 4, index * 4, targets))
    if not tables:
        raise TableEvidenceError("switch reference has no supported dispatch")
    # Another verified table in this function must not enter an extended
    # dispatch after its bound check (direct edges were checked above).
    if any(begin < target <= end for begin, end in guarded_regions
           for table in tables for target in table.targets):
        raise TableEvidenceError("ROM case target bypasses switch bound")
    return start, tables


class Object32:
    """Minimal ELF32 big-endian MIPS REL reader; unsupported formats fail closed."""
    def __init__(self, data: bytes):
        self.data = data
        header = self.unpack(">16sHHIIIIIHHHHHH", 0)
        if (header[0][:7] != b"\x7fELF\x01\x02\x01" or header[1:4] != (1, 8, 1)
                or header[11] != 40 or header[12] == 0):
            raise TableEvidenceError("candidate is not a supported ELF32 MIPS REL object")
        self.sections = [self.unpack(">10I", header[6] + 40 * i) for i in range(header[12])]
        self.symbols = {}
        self.non_section_symbols = []
        self.relocations = {}
        for section in self.sections:
            if section[1] != 2:
                continue
            if section[9] != 16 or section[5] % 16:
                raise TableEvidenceError("invalid symbol table extent")
            strings = self.section(section[6])
            symbols = []
            for offset in range(0, section[5], 16):
                name, value, size, info, other, shndx = self.unpack(">IIIBBH", section[4] + offset)
                end = strings.find(b"\0", name)
                if end < name:
                    raise TableEvidenceError("invalid symbol name")
                symbols.append((strings[name:end].decode("ascii"), value, size, shndx))
                if info & 15 != 3:  # STT_SECTION describes the whole section.
                    self.non_section_symbols.append(symbols[-1])
            self.symbols[self.sections.index(section)] = symbols
        for section in self.sections:
            if section[1] == 4:
                raise TableEvidenceError("RELA relocations are unsupported")
            if section[1] != 9:
                continue
            if section[9] != 8 or section[5] % 8 or section[6] not in self.symbols:
                raise TableEvidenceError("invalid relocation table")
            symbols = self.symbols[section[6]]
            for offset in range(0, section[5], 8):
                location, info = self.unpack(">II", section[4] + offset)
                if info >> 8 >= len(symbols):
                    raise TableEvidenceError("invalid relocation symbol")
                key = (section[7], location)
                if key in self.relocations:
                    raise TableEvidenceError("ambiguous candidate relocation")
                self.relocations[key] = (info & 255, symbols[info >> 8])

    def unpack(self, format: str, offset: int):
        if offset < 0 or offset + struct.calcsize(format) > len(self.data):
            raise TableEvidenceError("truncated candidate object")
        return struct.unpack_from(format, self.data, offset)

    def section(self, index: int) -> bytes:
        if not 0 < index < len(self.sections):
            raise TableEvidenceError("invalid candidate section")
        section = self.sections[index]
        if section[1] == 8 or section[4] + section[5] > len(self.data):
            raise TableEvidenceError("candidate section has no complete payload")
        return self.data[section[4]:section[4] + section[5]]

    def word(self, section: int, offset: int) -> int:
        data = self.section(section)
        if offset < 0 or offset % 4 or offset + 4 > len(data):
            raise TableEvidenceError("candidate word outside section")
        return int.from_bytes(data[offset:offset + 4], "big")

    def relocation(self, section: int, offset: int, kind: int):
        relocation = self.relocations.get((section, offset))
        if relocation is None or relocation[0] != kind:
            raise TableEvidenceError(f"missing R_MIPS relocation {kind} at 0x{offset:X}")
        return relocation[1]


def verify_object(data: bytes, symbol: str, raw_start: int, tables: list[Table], expected_size: int) -> None:
    obj = Object32(data)
    functions = [s for syms in obj.symbols.values() for s in syms if s[0] == symbol]
    if len(functions) != 1:
        raise TableEvidenceError("candidate function symbol is missing or ambiguous")
    _, origin, size, text = functions[0]
    payload = obj.section(text)
    end = origin + expected_size
    tail = origin + size
    # func_1501C57C: the candidate object omits the unit's GLOBAL_ASM
    # functions, so its function origin, and with it the section's final
    # alignment, can differ from the reference unit's. When the registered
    # span ends on the reference's own 16-byte boundary and exceeds the
    # function by less than one alignment, the object's final alignment
    # stands for the registered one.
    shifted = (0 < size < expected_size and expected_size - size < 16
               and (raw_start + expected_size) % 16 == 0
               and end != len(payload) and len(payload) == ((tail + 15) & ~15))
    if shifted:
        end = len(payload)
    if (size <= 0 or origin % 4 or size % 4 or expected_size % 4
            or size > expected_size or end > len(payload)):
        raise TableEvidenceError("candidate function extent differs from registered span")
    if size < expected_size:
        # IDO excludes final .text alignment from STT_FUNC size. The caller
        # still compares every registered instruction, including these bytes.
        # Accept only the section's final zero-filled alignment to 16 bytes;
        # never absorb another symbol, relocation, or executable word.
        if (end != len(payload) or end != ((tail + 15) & ~15)
                or any(payload[tail:end])
                or any(section == text and tail <= offset < end
                       for section, offset in obj.relocations)
                or any(section == text and value < end
                       and (value >= tail or value + extent > tail)
                       for _, value, extent, section in obj.non_section_symbols)):
            raise TableEvidenceError("candidate function extent is not final zero alignment")
    for table in tables:
        high = obj.relocation(text, origin + table.upper, 5)
        low = obj.relocation(text, origin + table.load, 6)
        if high != low:
            raise TableEvidenceError("switch HI16/LO16 symbols disagree")
        upper = obj.word(text, origin + table.upper) & 0xFFFF
        lower = obj.word(text, origin + table.load) & 0xFFFF
        offset = high[1] + (upper << 16) + (lower if lower < 0x8000 else lower - 0x10000)
        for index, target in enumerate(table.targets):
            position = offset + index * 4
            case = obj.relocation(high[3], position, 2)
            relative = case[1] + obj.word(high[3], position) - origin
            if case[3] != text or not 0 <= relative < expected_size or relative % 4:
                raise TableEvidenceError("candidate case target is outside the function")
            if raw_start + relative != target:
                raise TableEvidenceError(f"switch table case {index} differs from US ROM")


def verify_candidate(candidate: Path, symbol: str, assembly: Path, expected_size: int,
                     *, overlay: str = "game", expected_start: int | None = None) -> None:
    raw = assembly.read_text()
    if overlay == "debugger":
        code, data, base, data_base, _ = rom_span.debugger_image(ROOT)
        rows = re.findall(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s*\*/", raw)
        if not rows:
            raise TableEvidenceError("debugger reference has no raw instruction addresses")
        rom_span.raw_span(raw, int(rows[0], 16) if expected_start is None else expected_start,
                          expected_size, code, base)
        if re.search(r"%lo\(jtbl_", raw):
            start, tables = reference_tables(raw, code, data, base, data_base)
            verify_object(candidate.read_bytes(), symbol, start, tables, expected_size)
        return
    if overlay != "game":
        raise TableEvidenceError(f"unsupported candidate table overlay: {overlay}")
    if not re.search(r"%lo\(jtbl_", raw):
        return
    layout = json.loads((ROOT / "config/rzip_layouts.json").read_text())["profiles"]["us"]
    rom, _ = rzip_archive.normalize_rom((ROOT / layout["default_rom"]).read_bytes())
    if hashlib.sha1(rom).hexdigest() not in layout["normalized_sha1"]:
        raise TableEvidenceError("switch verification requires a checksum-validated US ROM")
    game = rzip_archive.parse_game_archive(rom[int(layout["game_start"], 0):int(layout["game_end"], 0)])
    start, tables = reference_tables(raw, game.code, game.data,
                                    int(layout["game_vram"], 0), int(layout["game_data_vram"], 0))
    verify_object(candidate.read_bytes(), symbol, start, tables, expected_size)
