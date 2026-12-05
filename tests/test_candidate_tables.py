from __future__ import annotations

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from candidate_tables import Table, TableEvidenceError, Object32, verify_object, reference_tables, direct_target


def object_fixture(*, wrong_case=False, missing_relocation=False, origin=32, table_offset=4,
                   function_size=32, text_size=32, tail_word=0, tail_symbol=False,
                   tail_relocation=False):
    text = bytearray(origin + text_size)
    if tail_word:
        struct.pack_into('>I', text, origin + function_size, tail_word)
    struct.pack_into('>I', text, origin, 0x3C010000 + (1 if table_offset >= 0x8000 else 0))
    struct.pack_into('>I', text, origin + 8, 0x8C220000 + table_offset)
    rodata = bytearray(table_offset + 8)
    struct.pack_into('>II', rodata, table_offset, origin + 16, origin + (16 if wrong_case else 20))
    strings = b'\0func_test\0'
    symbol = lambda name, value, size, info, section: struct.pack('>IIIBBH', name, value, size, info, 0, section)
    symbols = (bytes(16) + symbol(1, origin, function_size, 0x12, 1)
               + symbol(0, 0, origin + text_size, 3, 1) + symbol(0, 0, 0, 3, 2))
    if tail_symbol:
        symbols += symbol(0, origin + function_size, 4, 0x12, 1)
    reltext = struct.pack('>IIII', origin, 3 << 8 | 5, origin + 8, 3 << 8 | 6)
    if tail_relocation:
        reltext += struct.pack('>II', origin + function_size, 2 << 8 | 2)
    reltable = struct.pack('>II', table_offset, 2 << 8 | 2)
    if not missing_relocation:
        reltable += struct.pack('>II', table_offset + 4, 2 << 8 | 2)
    sections = [(0, b'', 0, 0, 0), (1, text, 0, 0, 0), (1, rodata, 0, 0, 0),
                (2, symbols, 4, 0, 16), (3, strings, 0, 0, 0),
                (9, reltext, 3, 1, 8), (9, reltable, 3, 2, 8)]
    body = bytearray(52)
    headers = []
    for kind, data, link, info, entsize in sections:
        headers.append(struct.pack('>10I', 0, kind, 0, 0, len(body), len(data), link, info, 4, entsize))
        body.extend(data)
    offset = len(body)
    body.extend(b''.join(headers))
    body[:52] = struct.pack('>16sHHIIIIIHHHHHH', b'\x7fELF\x01\x02\x01' + bytes(9),
                            1, 8, 1, 0, 0, offset, 0, 52, 0, 0, 40, len(sections), 0)
    return bytes(body)


class CandidateTableTests(unittest.TestCase):
    tables = [Table(0, 8, (0x15000010, 0x15000014))]

    def test_float_store_delay_slot_cannot_clobber_guard_gprs(self):
        # The same bounded dispatch as func_150415E0, with a swc1 in the
        # branch delay slot. FPR indices matching at/t6 must not be treated
        # as writes to those GPRs; a GPR-writing instruction still fails.
        def reference(delay, branch=0x10200007):
            words = [0x2DC10002, 0x8FA30020, 0x8FA5001C, branch, delay,
                     0x000E7080, 0x3C018009, 0x002E0821, 0x8C2E0000,
                     0x01C00008, 0, 0]
            raw = ''.join(f'/* {i*4:06X} {0x15000000+i*4:08X} {word:08X} */ '
                          + ('lw $t6,%lo(jtbl_80090000)($at)' if i == 8 else 'instruction')
                          + '\n' for i, word in enumerate(words))
            code = b''.join(word.to_bytes(4, 'big') for word in words)
            return raw, code

        data = struct.pack('>II', 0x15000028, 0x1500002C)
        expected = (0x15000000, [Table(24, 32, (0x15000028, 0x1500002C))])
        for delay in (0xE4440000, 0xE4410000, 0xE5CE0000):
            with self.subTest(delay=hex(delay)):
                raw, code = reference(delay)
                self.assertEqual(expected, reference_tables(raw, code, data,
                                                            0x15000000, 0x80090000))
        for delay in (0x440E0000, 0x44010000, 0x8C4E0000, 0x25CE0001):
            with self.subTest(gpr_clobber=hex(delay)):
                raw, code = reference(delay)
                with self.assertRaisesRegex(TableEvidenceError, 'bound is missing'):
                    reference_tables(raw, code, data, 0x15000000, 0x80090000)
        raw, code = reference(0xE4440000, branch=0x14200007)
        with self.assertRaisesRegex(TableEvidenceError, 'bound is missing'):
            reference_tables(raw, code, data, 0x15000000, 0x80090000)

    def test_relocates_case_targets_relative_to_candidate_function(self):
        for origin in (0, 32, 128):
            for offset in (4, 0x8000):
                verify_object(object_fixture(origin=origin, table_offset=offset), 'func_test',
                              0x15000000, self.tables, 32)

    def test_same_instructions_with_wrong_table_are_rejected(self):
        with self.assertRaisesRegex(TableEvidenceError, 'case 1 differs'):
            verify_object(object_fixture(wrong_case=True), 'func_test', 0x15000000, self.tables, 32)

    def test_missing_relocation_and_wrong_function_extent_fail_closed(self):
        with self.assertRaisesRegex(TableEvidenceError, 'missing R_MIPS'):
            verify_object(object_fixture(missing_relocation=True), 'func_test', 0x15000000, self.tables, 32)
        with self.assertRaisesRegex(TableEvidenceError, 'extent'):
            verify_object(object_fixture(), 'func_test', 0x15000000, self.tables, 28)

    def test_final_text_alignment_is_checked_without_shortening_registered_span(self):
        for origin in (0, 4, 32):
            # Function ends four bytes before the next section alignment.
            verify_object(object_fixture(origin=origin, function_size=28 - origin % 16,
                                         text_size=32 - origin % 16),
                          'func_test', 0x15000000, self.tables, 32 - origin % 16)
        with self.assertRaisesRegex(TableEvidenceError, 'case 1 differs'):
            verify_object(object_fixture(function_size=28, wrong_case=True),
                          'func_test', 0x15000000, self.tables, 32)

    def test_padding_cannot_hide_instructions_symbols_or_relocations(self):
        for options in ({'tail_word': 0x03E00008}, {'tail_symbol': True},
                        {'tail_relocation': True}, {'text_size': 48}):
            with self.subTest(options=options), self.assertRaisesRegex(TableEvidenceError, 'extent'):
                verify_object(object_fixture(function_size=28, **options),
                              'func_test', 0x15000000, self.tables, 32)

    def test_invalid_extents_cannot_be_treated_as_alignment(self):
        for function_size, text_size, expected_size in ((0, 32, 32), (27, 32, 32),
                                                       (16, 32, 32), (28, 28, 32),
                                                       (28, 36, 36), (32, 32, 36)):
            with self.subTest(size=function_size, text=text_size, expected=expected_size):
                with self.assertRaisesRegex(TableEvidenceError, 'extent'):
                    verify_object(object_fixture(function_size=function_size, text_size=text_size),
                                  'func_test', 0x15000000, self.tables, expected_size)

    def test_truncated_or_foreign_objects_fail_closed(self):
        for data in (b'', object_fixture()[:80], b'not ELF' + object_fixture()[7:]):
            with self.assertRaises(TableEvidenceError):
                Object32(data)

    def test_reference_validates_scheduled_dispatch_bounds_and_rom_bytes(self):
        # sltiu at,t6,2; two independent loads; beqz at,default; sh delay;
        # sll t6,t6,2; lui at,8009; addu at,at,t6; lw t6,0(at); jr t6.
        words = [0x2DC10002, 0x8FA30020, 0x8FA5001C, 0x10200007, 0xA4400000,
                 0x000E7080, 0x3C018009, 0x002E0821, 0x8C2E0000, 0x01C00008, 0, 0]
        raw = ''.join(f'/* {i*4:06X} {0x15000000+i*4:08X} {word:08X} */ '
                      + ('lw $t6,%lo(jtbl_80090000)($at)' if i == 8 else 'instruction') + '\n'
                      for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>II', 0x15000028, 0x1500002C)
        self.assertEqual((0x15000000, [Table(24, 32, (0x15000028, 0x1500002C))]),
                         reference_tables(raw, code, data, 0x15000000, 0x80090000))
        for bad_raw, bad_code, bad_data in ((raw, bytes(len(code)), data),
                                          (raw, code, data[:4]),
                                          (raw, code, struct.pack('>II', 0x15010000, 0x1500002C))):
            with self.assertRaises(TableEvidenceError):
                reference_tables(bad_raw, bad_code, bad_data, 0x15000000, 0x80090000)
        clobbered = raw.replace('8FA30020', '8FAE0020')
        with self.assertRaises(TableEvidenceError):
            reference_tables(clobbered, code[:4] + bytes.fromhex('8FAE0020') + code[8:],
                             data, 0x15000000, 0x80090000)


class ScheduledBooleanGuardTests(unittest.TestCase):
    # The scheduling of func_1511DD98, including two unrelated boolean
    # sltiu instructions. Case bodies start strictly after the jr delay.
    words = [0x2F210036, 0x3847003B, 0x38460080, 0x2CE70001,
             0x10200007, 0x2CC60001, 0x0019C880, 0x3C018009,
             0x00390821, 0x8C390000, 0x03200008, 0,
             0x03E00008, 0]

    def verify(self, words=None, count=54, load=9):
        words = self.words.copy() if words is None else words
        start = 0x15000000
        raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                      + ('lw $t9,%lo(jtbl_80090000)($at)' if i == load else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>' + 'I' * count, *([start + 48] * count))
        return reference_tables(raw, code, data, start, 0x80090000)

    def reject(self, words):
        with self.assertRaises(TableEvidenceError):
            self.verify(words)

    def test_three_boolean_instructions_and_delay_preserve_true_bound(self):
        start, tables = self.verify()
        self.assertEqual(start, 0x15000000)
        self.assertEqual(tables, [Table(28, 36, (0x15000030,) * 54)])
        for count in (1, 1024):
            words = self.words.copy()
            words[0] = 0x2F210000 | count
            self.assertEqual(len(self.verify(words, count)[1][0].targets), count)
        # Reading either protected GPR while writing an independent GPR is safe.
        for source in (1, 25):
            words = self.words.copy()
            words[1] = (0x0E << 26) | (source << 21) | (7 << 16) | 1
            self.verify(words)

    def test_protected_destination_in_each_scheduled_position_is_rejected(self):
        for position in (1, 2, 3, 5):
            for opcode in (0x23, 0x0E, 0x0B):
                for destination in (1, 25):
                    with self.subTest(position=position, opcode=opcode, destination=destination):
                        words = self.words.copy()
                        words[position] = (opcode << 26) | (2 << 21) | (destination << 16) | 1
                        self.reject(words)

    def test_unrelated_wrong_register_and_invalid_limit_guards_are_rejected(self):
        for guard in (0x2C410036, 0x2F230036, 0x2F390036, 0x2F210000, 0x2F210401, 0):
            with self.subTest(guard=hex(guard)):
                words = self.words.copy()
                words[0] = guard
                self.reject(words)
        for branch in (0x14200007, 0x10E00007, 0x10200000, 0x1020FFFF, 0x10207FFF):
            with self.subTest(branch=hex(branch)):
                words = self.words.copy()
                words[4] = branch
                self.reject(words)

    def test_only_narrow_independent_opcodes_are_accepted(self):
        for position in (1, 2, 3, 5):
            for word in (0x24470001, 0x34470001, 0x44070000, 0x08000000,
                         0x0C000000, 0x03E00008, 0x0320F809, 0x10000001,
                         0x50000001, 0x45010001):
                with self.subTest(position=position, word=hex(word)):
                    words = self.words.copy()
                    words[position] = word
                    self.reject(words)
        # Five intervening instructions remain unsupported (four are covered
        # by WideGuardWindowTests).
        words = self.words[:4] + [0, 0] + self.words[4:]
        with self.assertRaises(TableEvidenceError):
            self.verify(words, load=11)

    def test_direct_entries_and_default_inside_dispatch_are_rejected(self):
        start = 0x15000000
        for target_index in range(1, 12):
            for opcode in (2, 3):
                with self.subTest(target=target_index, opcode=opcode):
                    word = (opcode << 26) | (((start + target_index * 4) >> 2) & 0x03FFFFFF)
                    self.reject(self.words + [word, 0])
            # Backward ordinary/likely/REGIMM/COP branches from after the cases.
            displacement = (target_index - 15) & 0xFFFF
            for branch in (0x10000000, 0x50000000, 0x04010000, 0x45010000):
                self.reject(self.words + [branch | displacement, 0])
        for target_index in range(5, 12):
            words = self.words.copy()
            words[4] = 0x10200000 | (target_index - 5)
            self.reject(words)
        # A direct entry from before the guard is rejected as well. The
        # preceding nop avoids conflating this with the guard-delay check.
        for target_index in range(3, 14):
            target = start + target_index * 4
            for opcode in (2, 3):
                with self.assertRaises(TableEvidenceError):
                    self.verify([(opcode << 26) | ((target >> 2) & 0x03FFFFFF), 0]
                                + self.words, load=11)
        # Entry at the guard itself or just after the dispatch is allowed.
        for target_index in (0, 12):
            target = start + target_index * 4
            self.verify(self.words + [(2 << 26) | ((target >> 2) & 0x03FFFFFF), 0])

    def test_guard_and_jump_delay_slots_are_checked(self):
        # A guard in the delay slot of a preceding transfer is not independent.
        with self.assertRaises(TableEvidenceError):
            self.verify([0x08000000] + self.words, load=10)
        with self.assertRaises(TableEvidenceError):
            self.verify(self.words[:11])
        for transfer in (0x03E00008, 0x08000000, 0x10000001, 0x45010001):
            words = self.words.copy()
            words[11] = transfer
            self.reject(words)

    def test_direct_target_decoding_uses_signed_offsets_and_pc_high_bits(self):
        address = 0x8FFFFFFC
        for op in (2, 3):
            self.assertEqual(direct_target((op << 26) | 3, address), 0x9000000C)
        for branch in (0x10000000, 0x50000000, 0x04010000, 0x45010000):
            self.assertEqual(direct_target(branch | 0xFFFF, 0x15000040), 0x15000040)
            self.assertEqual(direct_target(branch | 2, 0x15000040), 0x1500004C)
        self.assertIsNone(direct_target(0x2F210036, 0x15000000))


class HoistedLightDispatchTests(unittest.TestCase):
    # func_151604A0's nested dispatch: sltiu; sll; bnel; lw delay;
    # beqz; lui delay; addu; lw; jr; nop. Cases follow the dispatch.
    words = [0x2C410002, 0x00024080, 0x57190008, 0x8FBF002C,
             0x10200006, 0x3C018009, 0x00280821, 0x8C280000,
             0x01000008, 0, 0, 0, 0]

    def verify(self, words=None, targets=None, load=7):
        words = self.words.copy() if words is None else words
        start = 0x15000000
        raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                      + ('lw $t0,%lo(jtbl_80090000)($at)' if i == load else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>II', *(targets or (start + 40, start + 44)))
        return reference_tables(raw, code, data, start, 0x80090000)

    def reject(self, words, **kwargs):
        with self.assertRaises(TableEvidenceError):
            self.verify(words, **kwargs)

    def test_hoisted_index_with_ordinary_and_likely_exit(self):
        for opcode in (5, 21):
            words = self.words.copy()
            words[2] = (words[2] & 0x03FFFFFF) | opcode << 26
            self.assertEqual(self.verify(words),
                             (0x15000000, [Table(20, 28, (0x15000028, 0x1500002C))]))

    def test_guard_shift_and_address_chain_must_agree(self):
        for position, bad in ((0, 0x2C610002), (0, 0x2C480002), (0, 0x2C410000),
                              (0, 0x2C410401), (1, 0x00034080), (1, 0x00024040),
                              (1, 0x00020880), (4, 0x14200006), (4, 0x10400006),
                              (5, 0x3C088009), (6, 0x00290821), (7, 0x8C480000),
                              (8, 0x01200008), (9, 0x03E00008)):
            with self.subTest(position=position, bad=hex(bad)):
                words = self.words.copy()
                words[position] = bad
                self.reject(words)

    def test_exit_cannot_call_jump_or_enter_dispatch(self):
        for opcode in (2, 3, 4, 20):
            words = self.words.copy()
            words[2] = (words[2] & 0x03FFFFFF) | opcode << 26
            self.reject(words)
        for position in (2, 4):
            for target in range(10):
                words = self.words.copy()
                words[position] = (words[position] & 0xFFFF0000) | ((target - position - 1) & 0xFFFF)
                self.reject(words)
            words[position] = (words[position] & 0xFFFF0000) | 0x7FFF
            self.reject(words)

    def test_exit_delay_cannot_clobber_index_shift_or_guard(self):
        for register in (1, 2, 8):
            for opcode in (0x23, 0x0B, 0x0E):
                words = self.words.copy()
                words[3] = opcode << 26 | 29 << 21 | register << 16 | 44
                self.reject(words)
            words = self.words.copy()
            words[3] = 6 << 21 | register << 11 | 0x25
            self.reject(words)
        for transfer in (0x03E00008, 0x10000001, 0x0C000000):
            words = self.words.copy()
            words[3] = transfer
            self.reject(words)

    def test_direct_and_table_entries_cannot_bypass_guard(self):
        for target in range(1, 10):
            address = 0x15000000 + target * 4
            self.reject(self.words + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0])
            self.reject(self.words, targets=(address, 0x15000028))
        for target in (0, 10):
            address = 0x15000000 + target * 4
            self.verify(self.words + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0])
        self.reject([0x08000000] + self.words, load=8)

    def test_independent_move_in_normal_guard_delay(self):
        # Outer light dispatch: sltiu at,t7; beqz; move v0,a2; sll t7.
        words = [0x2DE10002, 0x10200008, 0x00C01025, 0x000F7880,
                 0x3C018009, 0x002F0821, 0x8C2F0000, 0x01E00008, 0, 0, 0, 0]
        self.assertEqual(self.verify(words, load=6)[1],
                         [Table(16, 24, (0x15000028, 0x1500002C))])
        for register in (1, 15):
            bad = words.copy()
            bad[2] = 6 << 21 | register << 11 | 0x25
            self.reject(bad, load=6)
        for target in range(1, 9):
            address = 0x15000000 + target * 4
            self.reject(words + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0], load=6)

    def test_actual_nested_light_dispatch_offsets_and_table_counts(self):
        # Inline dispatch words survive clean builds, which remove matched
        # nonmatching assembly. Case bodies here are synthetic nops.
        words = [
            0x27BDFFB8, 0xAFB00028, 0xAFA60050, 0x30CE00FF, 0x01C03025,
            0x00808025, 0xAFBF002C, 0x24CFFFE9, 0x2DE1000C, 0x10200040,
            0x00C01025, 0x000F7880, 0x3C01800A, 0x002F0821, 0x8C2F6A18,
            0x01E00008, 0x00000000, 0x90B80000, 0x92190012, 0x2C410023,
            0x00024080, 0x5719003E, 0x8FBF002C, 0x1020003B, 0x3C01800A,
            0x00280821, 0x8C286A48, 0x01000008, 0x00000000,
        ] + [0] * (88 - 29)
        symbols = {14: 'jtbl_800A6A18_game', 26: 'jtbl_800A6A48_game'}
        raw = ''.join(f'/* {i*4:06X} {0x151604A0+i*4:08X} {word:08X} */ '
                      + (f'lw $t0,%lo({symbols[i]})($at)' if i in symbols else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        # Synthetic table payload makes this a ROM-independent shape test;
        # finish separately checks real checksum-validated ROM bytes/targets.
        data = struct.pack('>47I', *([0x151604E4] * 12 + [0x15160514] * 35))
        self.assertEqual(reference_tables(raw, code, data, 0x151604A0, 0x800A6A18),
                         (0x151604A0, [Table(0x30, 0x38, (0x151604E4,) * 12),
                                       Table(0x60, 0x68, (0x15160514,) * 35)]))
        # The outer table must not jump into the nested dispatch after its guard.
        with self.assertRaisesRegex(TableEvidenceError, 'bypasses switch bound'):
            reference_tables(raw, code, struct.pack('>I', 0x151604F0) + data[4:],
                             0x151604A0, 0x800A6A18)


class WideGuardWindowTests(unittest.TestCase):
    # Guard five words before beqz at, with four independent instructions
    # between them, as in the US raw schedules below.
    # func_150DBD70: sltiu at,a0,6; swc1/sb/sh/sb stack stores; beqz at with
    # an `or v1,a0,zero` delay slot; sll t7,a0,2; lui/addu/lw/jr.
    stores = [0x2C810006, 0xE7A00068, 0xA3A00088, 0xA7A00172, 0xA3A0007C,
              0x10200007, 0x00801825, 0x00047880, 0x3C018009, 0x002F0821,
              0x8C2F0000, 0x01E00008, 0, 0x03E00008, 0]
    # func_1514CA80's second dispatch: sltiu at,t6,0x36; four
    # `addiu tN,zero,imm` constants; beqz at with another constant in its
    # delay slot; sll t6,t6,2; lui/addu/lw/jr.
    constants = [0x2DC10036, 0x24090006, 0x240A0003, 0x240B0009, 0x240C0004,
                 0x10200007, 0x240D0007, 0x000E7080, 0x3C018009, 0x002E0821,
                 0x8C2E0000, 0x01C00008, 0, 0x03E00008, 0]

    # func_15117F3C: sltiu at,t7,0x41; li v1,0x4B8; andi t3/t4,v0; beqz at
    # with `andi t2,v0,8` in its delay slot; sll t7,t7,2; lui/addu/lw/jr.
    masks = [0x2DE10041, 0x240304B8, 0x304B0003, 0x304C0004, 0x10200008,
             0x304A0008, 0x000F7880, 0x3C018009, 0x002F0821, 0x8C2F0000,
             0x01E00008, 0, 0x03E00008, 0]

    def verify(self, words, count, load=10, target=52):
        start = 0x15000000
        raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                      + ('lw $t7,%lo(jtbl_80090000)($at)' if i == load else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>' + 'I' * count, *([start + target] * count))
        return reference_tables(raw, code, data, start, 0x80090000)

    def reject(self, words, count, load=10, target=52):
        with self.assertRaises(TableEvidenceError):
            self.verify(words, count, load, target)

    def test_stack_stores_and_move_delay(self):
        self.assertEqual(self.verify(self.stores, 6),
                         (0x15000000, [Table(32, 40, (0x15000034,) * 6)]))

    def test_constant_loads_into_unprotected_registers(self):
        self.assertEqual(self.verify(self.constants, 54),
                         (0x15000000, [Table(32, 40, (0x15000034,) * 54)]))

    # func_15036F34: sltiu at,t8,4; li t0/t1/t3; move a2/t4/t2,zero; sw zero,0x70(sp);
    # move ra/t5,zero; mov.s; move a1,zero; beqz at with a swc1 delay slot;
    # sll t8,t8,2; lui/addu/lw/jr.
    zeroing = [0x2F010004, 0x24080001, 0x24090002, 0x240B0003, 0x00003025,
               0x00006025, 0x00005025, 0xAFA00070, 0x0000F825, 0x00006825,
               0x46000086, 0x00002825, 0x10200007, 0xE7A40084, 0x0018C080,
               0x3C018009, 0x00380821, 0x8C380000, 0x03000008, 0, 0x03E00008, 0]

    def test_long_local_initialisation_between_guard_and_branch(self):
        self.assertEqual(self.verify(self.zeroing, 4, load=17, target=80),
                         (0x15000000, [Table(60, 68, (0x15000050,) * 4)]))
        for position, word in ((5, 0x00A06025), (7, 0xAFA20070), (9, 0)):
            with self.subTest(position=position, word=hex(word)):
                bad = self.zeroing.copy()
                bad[position] = word  # a real move, a live store, a nop
                self.reject(bad, 4, load=17, target=80)

    def test_flag_masks_into_unprotected_registers(self):
        self.assertEqual(self.verify(self.masks, 65, load=9),
                         (0x15000000, [Table(28, 36, (0x15000034,) * 65)]))
        for position in (2, 3, 5):
            for word in (0x30410003, 0x304F0003):  # andi into at / the index
                with self.subTest(position=position, word=hex(word)):
                    bad = self.masks.copy()
                    bad[position] = word
                    self.reject(bad, 65, load=9)

    def test_writes_to_guard_or_index_are_rejected(self):
        for words, index in ((self.stores, 4), (self.constants, 14)):
            for position in (1, 2, 3, 4, 6):
                for word in (0x24010001, 0x24000001 | index << 16,
                             0x8FA00000 | 1 << 16, 0x8FA00000 | index << 16,
                             0x00600025 | 1 << 11, 0x00600025 | index << 11):
                    with self.subTest(index=index, position=position, word=hex(word)):
                        bad = words.copy()
                        bad[position] = word
                        self.reject(bad, 54)

    def test_only_zero_based_constant_loads_are_accepted(self):
        for position in (1, 4, 6):
            for word in (0x25C90001, 0x24490001, 0x34090001, 0x24000001):
                with self.subTest(position=position, word=hex(word)):
                    bad = self.constants.copy()
                    bad[position] = word
                    self.reject(bad, 54)

    def test_five_intervening_instructions_are_rejected(self):
        for words in (self.stores, self.constants):
            self.reject(words[:1] + [0] + words[1:], 54, load=11)

    def test_entries_into_guarded_region_are_rejected(self):
        start = 0x15000000
        for words in (self.stores, self.constants):
            for target_index in range(1, 13):
                address = start + target_index * 4
                with self.subTest(target=target_index):
                    self.reject(words + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0], 54)


class DistantGuardDispatchTests(unittest.TestCase):
    # func_151E2404: sltiu at,v1,10 and sll t5,v1,2 are scheduled ahead of
    # ten record-copy instructions; beqz at and its sb delay slot precede
    # lui/addu/lw/jr. These are the US ROM words; the table holds the US ROM targets.
    start = 0x151E2404
    words = [
        0x27BDFFE8, 0x3C04800E, 0x24840BE0, 0xAFBF0014, 0x2405000A, 0x3C0E8009,
        0x8DCEFDD4, 0x3C03800B, 0x3C088008, 0x81CF0042, 0x8D082BBC, 0x01E50019,
        0x0000C012, 0x00781821, 0x8063B690, 0x00650019, 0x2C61000A, 0x00036880,
        0x0000C812, 0x03281021, 0xA0400000, 0x80890002, 0xA0490001, 0x808A0003,
        0xA04A0002, 0x808B0010, 0xA04B0003, 0x808C0011, 0x10200015, 0xA04C0004,
        0x3C01800B, 0x002D0821, 0x8C2DB9BC, 0x01A00008, 0x00000000, 0x808E0004,
        0x1000000D, 0xA04E0005, 0x808F000D, 0xA04F0005, 0x8098000E, 0x10000008,
        0xA0580006, 0x80990012, 0x10000005, 0xA0590005, 0x80880007, 0xA0480005,
        0x80890013, 0xA0490006, 0x808A0016, 0xA04A0008, 0x808B0006, 0x0D401DA8,
        0xA04B0009, 0x8FBF0014, 0x27BD0018, 0x03E00008, 0x00000000,
    ]
    targets = (0x151E2490, 0x151E249C, 0x151E249C, 0x151E24CC, 0x151E24CC,
               0x151E24B0, 0x151E24CC, 0x151E24B0, 0x151E24BC, 0x151E24BC)

    def verify(self, words=None, targets=None, load=32):
        words = self.words.copy() if words is None else words
        raw = ''.join(f'/* {i*4:06X} {self.start+i*4:08X} {word:08X} */ '
                      + ('lw $t5,%lo(jtbl_800AB9BC_game)($at)' if i == load else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>10I', *(targets or self.targets))
        return reference_tables(raw, code, data, self.start, 0x800AB9BC)

    def reject(self, words, **kwargs):
        with self.assertRaises(TableEvidenceError):
            self.verify(words, **kwargs)

    def test_real_distant_guard_dispatch(self):
        self.assertEqual(self.verify(), (self.start, [Table(0x78, 0x80, self.targets)]))

    def test_intervening_writes_to_index_guard_or_shift_are_rejected(self):
        # Positions 18..27 lie between the shift and the branch; 29 is its delay.
        for position in (18, 19, 21, 27, 29):
            for register in (1, 3, 13):
                for word in (0x80800002 | register << 16, 0x8C800002 | register << 16,
                             0x00000012 | register << 11, 0x03280021 | register << 11):
                    with self.subTest(position=position, register=register, word=hex(word)):
                        words = self.words.copy()
                        words[position] = word
                        self.reject(words)

    def test_only_narrow_straight_line_opcodes_are_accepted(self):
        for position in (18, 22, 29):
            for word in (0x24420001, 0x00651019, 0x0C000000, 0x08000000, 0x10000001,
                         0x03E00008, 0x0320F809, 0x45010001, 0x00021080):
                with self.subTest(position=position, word=hex(word)):
                    words = self.words.copy()
                    words[position] = word
                    self.reject(words)

    def test_guard_shift_and_branch_must_agree(self):
        for position, bad in ((16, 0x2C81000A), (16, 0x2C6D000A), (16, 0x2C610000),
                              (16, 0x2C610401), (16, 0), (17, 0x00046880),
                              (28, 0x14200015), (28, 0x10600015), (28, 0x10200001)):
            with self.subTest(position=position, bad=hex(bad)):
                words = self.words.copy()
                words[position] = bad
                self.reject(words)

    def test_run_longer_than_limit_is_rejected(self):
        words = self.words[:20] + [0xA0400000] * 3 + self.words[20:]
        self.reject(words, load=35)

    def test_entries_into_guarded_region_are_rejected(self):
        for target_index in range(17, 35):
            address = self.start + target_index * 4
            with self.subTest(target=target_index):
                self.reject(self.words[:-1] + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0])
                self.reject(self.words, targets=(address,) + self.targets[1:])
        address = self.start + 16 * 4
        self.verify(self.words[:-1] + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0])

    def test_adjacent_guard_with_shift_overwriting_index(self):
        # func_150538CC's second dispatch: sltiu at,t7,15; sll t7,t7,2;
        # beqz at; swc1 delay; lui/addu/lw/jr. The guard reads the index
        # before the shift overwrites it.
        start = 0x15054050
        words = [0, 0, 0x244FFFFD, 0x2DE1000F, 0x000F7880, 0x1020000A, 0xE60A00B8,
                 0x3C01800A, 0x002F0821, 0x8C2F93C0, 0x01E00008, 0] + [0] * 6
        raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                      + ('lw $t7,%lo(jtbl_800993C0_game)($at)' if i == 9 else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>15I', *([start + 48] * 15))
        self.assertEqual(reference_tables(raw, code, data, start, 0x800993C0),
                         (start, [Table(28, 36, (start + 48,) * 15)]))
        # A delay slot that writes the guard or shifted index is rejected.
        for delay in (0x8E010000, 0x8E0F0000):
            bad = words.copy()
            bad[6] = delay
            bad_code = b''.join(word.to_bytes(4, 'big') for word in bad)
            bad_raw = raw.replace(f'{words[6]:08X}', f'{delay:08X}')
            with self.assertRaises(TableEvidenceError):
                reference_tables(bad_raw, bad_code, data, start, 0x800993C0)


class JoinedGuardDispatchTests(unittest.TestCase):
    # func_1511E780: sll t5,v1,2 is scheduled above a forward if-chain. The
    # bound check sltiu at,v1,14 sits before beqz at (whose delay holds the
    # table upper), and the chain's join branch `b` to beqz carries a copy of
    # the guard in its delay slot. These are the US ROM words from 0x1511E874
    # through the dispatch; the rest of the span is padded so the table's
    # US ROM targets stay inside the reference.
    start = 0x1511E874
    words = [
        0x3C0B800C, 0x8D6BE9E4, 0x8C83003C, 0x3C01428C, 0x448B2000, 0x44818000, 0x3C0140C0,
        0x46802020, 0x44819000, 0x00036403, 0x01801825, 0x24010002, 0x00036880, 0x46007382,
        0x1181000A, 0x24010004, 0x11810008, 0x24010006, 0x15810009, 0x3C014040, 0x44819000,
        0x3C0142A4, 0x44818000, 0x10000005, 0x2C61000E, 0x3C0142A0, 0x44818000, 0x00000000,
        0x2C61000E, 0x102000CE, 0x3C01800A, 0x002D0821, 0x8C2D331C, 0x01A00008, 0x00000000,
    ] + [0] * 203
    targets = (0x1511E900, 0x1511EC24, 0x1511E9E0, 0x1511E970, 0x1511EA48, 0x1511EC24,
               0x1511EA48, 0x1511EA48, 0x1511E9E0, 0x1511EC24, 0x1511EAB0, 0x1511EAD8,
               0x1511EBA8, 0x1511EBD0)

    def verify(self, words=None, start=None):
        words = self.words.copy() if words is None else words
        start = self.start if start is None else start
        raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                      + ('lw $t5,%lo(jtbl_800A331C_game)($at)' if word == 0x8C2D331C else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>14I', *self.targets)
        return reference_tables(raw, code, data, start, 0x800A331C)

    def reject(self, words):
        with self.assertRaises(TableEvidenceError):
            self.verify(words)

    def replaced(self, **changes):
        words = self.words.copy()
        for position, word in changes.items():
            words[int(position[1:])] = word
        return words

    def test_real_joined_guard_dispatch(self):
        self.assertEqual(self.verify(), (self.start, [Table(0x78, 0x80, self.targets)]))

    def test_join_branch_must_carry_the_same_guard(self):
        for delay in (0, 0x2C61000D, 0x2C41000E, 0x2C62000E):
            with self.subTest(delay=hex(delay)):
                self.reject(self.replaced(p24=delay))

    def test_writes_to_index_or_shift_between_shift_and_guard_are_rejected(self):
        for position in (13, 15, 19, 22, 24, 27):
            for register in (3, 13):
                for word in (0x24000001 | register << 16, 0x8C800000 | register << 16,
                             0x00000025 | register << 11, 0x44000000 | register << 16,
                             0x44200000 | register << 16):
                    with self.subTest(position=position, register=register, word=hex(word)):
                        self.reject(self.replaced(**{f'p{position}': word}))

    def test_calls_jumps_traps_and_undecoded_words_are_rejected(self):
        # jal, j, jr ra, jalr v1, bgezal, teq v1,zero, tgei v1,0, an unlisted opcode.
        for word in (0x0C000000, 0x08000000, 0x03E00008, 0x0060F809, 0x04110001,
                     0x00600034, 0x04680000, 0x7C000000):
            with self.subTest(word=hex(word)):
                self.reject(self.replaced(p20=word))

    def test_chain_branch_cannot_leave_or_skip_past_the_bound(self):
        # beq t4,at to the jr delay slot, then to the first case target.
        for offset in (0x13, 0x22):
            with self.subTest(offset=hex(offset)):
                self.reject(self.replaced(p14=0x11810000 | offset))

    def test_direct_entry_from_outside_is_rejected(self):
        # A branch after the dispatch back to the bound check (index 40 -> 28).
        self.reject(self.replaced(p40=0x1000FFF3))

    def test_missing_or_mismatched_shift_is_rejected(self):
        for word in (0, 0x00036840, 0x00046880, 0x00037080):
            with self.subTest(word=hex(word)):
                self.reject(self.replaced(p12=word))

    def test_shift_may_be_the_first_word_of_the_span(self):
        # Drop the words before the shift so it sits at word 0.
        start = self.start + 12 * 4
        self.assertEqual(self.verify(self.words[12:], start),
                         (start, [Table(0x78 - 0x30, 0x80 - 0x30, self.targets)]))
