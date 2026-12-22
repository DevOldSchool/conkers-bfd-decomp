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
        # branch delay slot, or the lwc1 func_1506CE6C reloads there. FPR
        # indices matching at/t6 must not be treated as writes to those GPRs;
        # a GPR-writing instruction still fails.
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
        for delay in (0xE4440000, 0xE4410000, 0xE5CE0000,
                      0xC7AC0094, 0xC4410000, 0xC5CE0000):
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

    def test_final_alignment_of_an_object_without_its_global_asm_neighbours(self):
        # func_1501C57C: the object omits an earlier GLOBAL_ASM function, so the
        # function sits at another offset modulo 16 and the section's final
        # alignment is shorter (or longer) than the registered one.
        for origin, function_size, text_size, expected_size in ((8, 24, 24, 32), (8, 20, 24, 32),
                                                                (4, 28, 28, 32)):
            with self.subTest(origin=origin, size=function_size):
                verify_object(object_fixture(origin=origin, function_size=function_size,
                                             text_size=text_size),
                              'func_test', 0x15000000, self.tables, expected_size)
        # The registered span must end on the reference's 16-byte boundary,
        # exceed the function by less than one alignment, and the object must
        # end at its own zero-filled final alignment.
        for raw_start, options, expected_size in (
                (0x15000004, {'function_size': 24, 'text_size': 24}, 32),
                (0x15000000, {'function_size': 24, 'text_size': 24}, 48),
                (0x15000000, {'function_size': 24, 'text_size': 40}, 32),
                (0x15000000, {'function_size': 20, 'text_size': 24, 'tail_word': 0x03E00008}, 32),
                (0x15000000, {'function_size': 20, 'text_size': 24, 'tail_symbol': True}, 32),
                (0x15000000, {'function_size': 20, 'text_size': 24, 'tail_relocation': True}, 32)):
            with self.subTest(raw_start=hex(raw_start), options=options, expected=expected_size):
                with self.assertRaisesRegex(TableEvidenceError, 'extent'):
                    verify_object(object_fixture(origin=8, **options),
                                  'func_test', raw_start, self.tables, expected_size)

    def test_object_final_alignment_longer_than_the_registered_tail(self):
        # The registered span ends four bytes after the function at the
        # reference's 16-byte boundary; the object places the function at
        # origin 12, so its own zero alignment is twelve bytes.
        tables = [Table(0, 8, (0x15000014, 0x15000018))]
        verify_object(object_fixture(origin=12, function_size=24, text_size=36),
                      'func_test', 0x15000004, tables, 28)
        for options in ({'tail_word': 0x03E00008}, {'tail_symbol': True},
                        {'tail_relocation': True}):
            with self.subTest(options=options), self.assertRaisesRegex(TableEvidenceError, 'extent'):
                verify_object(object_fixture(origin=12, function_size=24, text_size=36, **options),
                              'func_test', 0x15000004, tables, 28)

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

    # func_150403C8: sltiu at,t0,0x4D; addiu fp/s7, ori s6, addiu s5/s2 finish
    # loop addresses and constants; li s3,1; beqz at with a move s4,zero delay
    # slot; sll t0,t0,2; lui/addu/lw/jr (table moved to this test's address).
    immediates = [0x2D01004D, 0x27DE68A0, 0x26F768A1, 0x36D6005B, 0x26B5C8E0,
                  0x2652E9C0, 0x24130001, 0x10200007, 0x0000A025, 0x00084080,
                  0x3C018009, 0x00280821, 0x8C280000, 0x01000008, 0, 0x03E00008, 0]

    def test_loop_immediates_between_guard_and_branch(self):
        self.assertEqual(self.verify(self.immediates, 0x4D, load=12, target=60),
                         (0x15000000, [Table(40, 48, (0x1500003C,) * 0x4D)]))
        # Into at, the index, zero or sp; other immediate and ALU forms.
        for word in (0x27C168A0, 0x27C868A0, 0x36C1005B, 0x36C8005B, 0x25080001,
                     0x34210001, 0x27C00001, 0x27BD0010, 0x36DD0001, 0x2AD60001,
                     0x32D6005B, 0x3AD6005B, 0x3C16005B, 0x02D70821, 0x02D74021,
                     0x02D7B023, 0x8ED60000):
            for position in (1, 3, 6):
                with self.subTest(position=position, word=hex(word)):
                    bad = self.immediates.copy()
                    bad[position] = word
                    self.reject(bad, 0x4D, load=12, target=60)
        # The bound branch's delay slot does not accept them.
        for word in (0x27DE68A0, 0x36D6005B):
            with self.subTest(delay=hex(word)):
                bad = self.immediates.copy()
                bad[8] = word
                self.reject(bad, 0x4D, load=12, target=60)

    # func_150169A0: sltiu at,v0,0x29; addu t6,t9,v1; addiu t3/t0 finish loop
    # addresses; li a3/t1/t2/t4/t5/ra; beqz at with a sb zero,2(t6) delay slot;
    # sll t7,v0,2; lui/addu/lw/jr (table moved to this test's address).
    addition = [0x2C410029, 0x03237021, 0x256BFD90, 0x2508E9F0, 0x24070001,
                0x24090096, 0x240A0015, 0x240C0077, 0x240D00A8, 0x241F0003,
                0x10200007, 0xA1C00002, 0x00027880, 0x3C018009, 0x002F0821,
                0x8C2F0000, 0x01E00008, 0, 0x03E00008, 0]

    @staticmethod
    def addu(destination):
        return 0x03230021 | destination << 11  # addu destination,t9,v1

    def test_unrelated_addu_between_guard_and_branch(self):
        expected = (0x15000000, [Table(52, 60, (0x15000048,) * 0x29)])
        self.assertEqual(self.addu(14), self.addition[1])
        self.assertEqual(self.verify(self.addition, 0x29, load=15, target=72), expected)
        # Its position does not matter, nor does which unused GPR it writes.
        for position in range(1, 10):
            for destination in (3, 14, 25, 31):
                with self.subTest(position=position, destination=destination):
                    words = self.addition.copy()
                    words[position] = self.addu(destination)
                    self.assertEqual(self.verify(words, 0x29, load=15, target=72), expected)

    def test_addu_into_a_switch_register_is_rejected(self):
        # zero, the guard result at, the index v0, the scaled index t7 and sp.
        for destination in (0, 1, 2, 15, 29):
            for position in (1, 5, 9):
                with self.subTest(position=position, destination=destination):
                    bad = self.addition.copy()
                    bad[position] = self.addu(destination)
                    self.reject(bad, 0x29, load=15, target=72)

    def test_addu_into_any_dispatch_register_is_rejected(self):
        # The same switch with a separate register for each dispatch step:
        # lui s0; addu s1,s0,t7; lw s2,0(s1); jr s2.
        words = self.addition.copy()
        words[13:17] = [0x3C108009, 0x020F8821, 0x8E320000, 0x02400008]
        self.assertEqual(self.verify(words, 0x29, load=15, target=72),
                         (0x15000000, [Table(52, 60, (0x15000048,) * 0x29)]))
        for destination in (1, 2, 15, 16, 17, 18):
            with self.subTest(destination=destination):
                bad = words.copy()
                bad[1] = self.addu(destination)
                self.reject(bad, 0x29, load=15, target=72)

    def test_only_a_canonical_addu_is_accepted(self):
        addu = self.addition[1]
        words = [addu & ~0x3F | function for function in range(64) if function != 0x21]
        words += [addu | shift << 6 for shift in (1, 2, 16, 31)]  # nonzero shamt field
        words += [addu | opcode << 26 for opcode in (0x10, 0x11, 0x12, 0x1C)]
        for word in words:
            for position in (1, 9):
                with self.subTest(position=position, word=hex(word)):
                    bad = self.addition.copy()
                    bad[position] = word
                    self.reject(bad, 0x29, load=15, target=72)

    def test_addu_outside_the_wide_window_is_rejected(self):
        # The bounds branch's delay slot.
        bad = self.addition.copy()
        bad[11] = self.addu(14)
        self.reject(bad, 0x29, load=15, target=72)
        # One to four words between the guard and its branch.
        for count in range(1, 5):
            for position in range(1, count + 1):
                with self.subTest(count=count, position=position):
                    narrow = self.addition[:1] + self.addition[4:4 + count] + self.addition[10:]
                    load, target = 6 + count, 4 * (9 + count)
                    self.verify(narrow, 0x29, load=load, target=target)
                    narrow[position] = self.addu(14)
                    self.reject(narrow, 0x29, load=load, target=target)

    def test_entries_after_a_wide_guard_are_rejected(self):
        for words, count, load in ((self.immediates, 0x4D, 12), (self.addition, 0x29, 15)):
            for target_index in range(1, load + 3):
                address = 0x15000000 + target_index * 4
                with self.subTest(count=count, target=target_index):
                    self.reject(words + [0x08000000 | ((address >> 2) & 0x03FFFFFF), 0],
                                count, load=load, target=(load + 3) * 4)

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

    # func_15065A5C: addiu t9,s1,-1; bc1fl to the bound branch with a copy of
    # the guard in its delay slot; mtc1/nop/add.s; sltiu at,t9,0x42; beqz at
    # with an `or v0,s1,zero` delay slot; sll t9,t9,2; lui/addu/lw/jr. The
    # dispatch words are the US ROM's (table moved to this test's 0x80090000);
    # the default and case bodies are synthetic.
    copied = [0x2639FFFF, 0x45020005, 0x2F210042, 0x44818000, 0, 0x46106300,
              0x2F210042, 0x10200009, 0x02201025, 0x0019C880, 0x3C018009,
              0x00390821, 0x8C390000, 0x03200008, 0, 0x03E00008, 0, 0x03E00008, 0]

    def test_guard_copied_into_a_branch_to_the_bound_branch(self):
        self.assertEqual(self.verify(self.copied, 0x42, load=12, target=60),
                         (0x15000000, [Table(40, 48, (0x1500003C,) * 0x42)]))
        # The copy must be the guard itself: no other bound, index or result.
        for word in (0, 0x2F210043, 0x2F010042, 0x2F290042):
            with self.subTest(delay=hex(word)):
                bad = self.copied.copy()
                bad[2] = word
                self.reject(bad, 0x42, load=12, target=60)
        # The copy only covers an entry at the bound branch itself (an entry
        # at the guard is outside the guarded span and stays accepted).
        for offset in (6, 7, 8):
            with self.subTest(offset=offset):
                bad = self.copied.copy()
                bad[1] = 0x45020000 | offset
                self.reject(bad, 0x42, load=12, target=60)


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


class EarlyShiftDispatchTests(unittest.TestCase):
    # func_151E22BC: sll t6,a1,2 is scheduled above a forward if-chain, the
    # bound check sltiu at,a1,10 follows the chain, and four record-copy
    # instructions separate it from beqz at. These are the US ROM words of
    # the whole function; the table holds the US ROM targets.
    start = 0x151E22BC
    words = [
        0x27BDFFE8, 0xAFBF0014, 0x2404000A, 0x3C0E8009, 0x8DCEFDD4, 0x3C05800B, 0x3C088008,
        0x81CF0042, 0x8D082BBC, 0x24090004, 0x01E40019, 0x240A0001, 0x0000C012, 0x00B82821,
        0x80A5B690, 0x00A40019, 0x00057080, 0x0000C812, 0x03281021, 0x90430003, 0x28610005,
        0x14200003, 0x00000000, 0xA0490003, 0x312300FF, 0x04630003, 0x80440001, 0xA0400003,
        0x80440001, 0x3C03800E, 0x24630BE0, 0x5C800004, 0xA0640002, 0xA04A0001, 0x80440001,
        0xA0640002, 0x804B0002, 0xA060000B, 0x2CA1000A, 0xA06B0003, 0x904C0003, 0xA06C0010,
        0x904D0004, 0x1020001D, 0xA06D0011, 0x3C01800B, 0x002E0821, 0x8C2EB994, 0x01C00008,
        0x00000000, 0x904F0005, 0x10000015, 0xA06F0004, 0x90580005, 0xA078000D, 0x90590006,
        0x10000010, 0xA079000E, 0x90480005, 0x1000000D, 0xA0680012, 0xA0600011, 0x90490005,
        0x10000009, 0xA0690012, 0x904A0005, 0x240C0001, 0x240D0002, 0xA06A0007, 0x904B0006,
        0xA06C0011, 0xA06D0003, 0xA06B0013, 0x904E0008, 0xA06E0016, 0x904F0009, 0x0D477679,
        0xA06F0006, 0x8FBF0014, 0x27BD0018, 0x03E00008, 0x00000000,
    ]
    targets = (0x151E2384, 0x151E2390, 0x151E2390, 0x151E23E0, 0x151E23E0,
               0x151E23B0, 0x151E23E0, 0x151E23A4, 0x151E23C0, 0x151E23C0)

    def verify(self, words=None, targets=None):
        words = self.words.copy() if words is None else words
        raw = ''.join(f'/* {i*4:06X} {self.start+i*4:08X} {word:08X} */ '
                      + ('lw $t6,%lo(jtbl_800AB994_game)($at)' if word == 0x8C2EB994 else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        data = struct.pack('>10I', *(targets or self.targets))
        return reference_tables(raw, code, data, self.start, 0x800AB994)

    def reject(self, position, word):
        words = self.words.copy()
        words[position] = word
        with self.assertRaises(TableEvidenceError):
            self.verify(words)

    def test_real_early_shift_dispatch(self):
        self.assertEqual(self.verify(), (self.start, [Table(0xB4, 0xBC, self.targets)]))

    def test_writes_to_index_or_shift_before_the_check_are_rejected(self):
        # Positions 17..37 lie between the shift (16) and the check (38).
        for position in (17, 20, 24, 30, 37):
            for register in (5, 14):
                for word in (0x24000001 | register << 16, 0x8C800000 | register << 16,
                             0x00000025 | register << 11):
                    with self.subTest(position=position, register=register, word=hex(word)):
                        self.reject(position, word)

    def test_only_straight_line_work_follows_the_check(self):
        # Positions 39..42 lie between the check and its branch; 44 is the delay slot.
        for position in (39, 42, 44):
            for register in (1, 5, 14):
                with self.subTest(position=position, register=register):
                    self.reject(position, 0x80800002 | register << 16)
            for word in (0x24420001, 0x0C000000, 0x08000000, 0x10000001, 0x03E00008):
                with self.subTest(position=position, word=hex(word)):
                    self.reject(position, word)

    def test_calls_jumps_and_undecoded_words_before_the_check_are_rejected(self):
        for word in (0x0C000000, 0x08000000, 0x03E00008, 0x0060F809, 0x04110001, 0x7C000000):
            with self.subTest(word=hex(word)):
                self.reject(22, word)

    def test_chain_branch_cannot_skip_the_check_or_leave(self):
        # bnez at from position 21 to the word after the check, the dispatch, a case and the tail.
        for offset in (17, 23, 28, 56):
            with self.subTest(offset=offset):
                self.reject(21, 0x14200000 | offset)

    def test_shift_and_check_cannot_sit_in_delay_slots(self):
        self.reject(37, 0x50800001)  # beqzl before the check
        self.reject(15, 0x50800001)  # beqzl before the shift

    def test_entries_from_outside_are_rejected(self):
        self.reject(51, 0x1000FFEA)  # a case branches back into the chain
        for target_index in range(17, 49):
            with self.subTest(target=target_index):
                with self.assertRaises(TableEvidenceError):
                    self.verify(targets=(self.start + target_index * 4,) + self.targets[1:])

    def test_check_shift_and_branch_must_agree(self):
        for position, bad in ((38, 0x2C81000A), (38, 0x2CAE000A), (38, 0x2CA10000), (38, 0x2CA10401),
                              (16, 0), (16, 0x00057040), (16, 0x00047080), (16, 0x00056880),
                              (43, 0x1420001D), (43, 0x10A0001D)):
            with self.subTest(position=position, bad=hex(bad)):
                self.reject(position, bad)

    def test_floating_point_branch_cannot_skip_the_check(self):
        # bc1t from position 24 past the check (38): after it, to the
        # bounds branch, into the dispatch and to the tail.
        for target_index in (39, 43, 45, 56):
            with self.subTest(target=target_index):
                self.reject(24, 0x45010000 | (target_index - 25))
        # A bc1t that stays between the shift and the check is chain work.
        words = self.words.copy()
        words[24] = 0x45010000 | (30 - 25)
        self.assertEqual(self.verify(words), (self.start, [Table(0xB4, 0xBC, self.targets)]))

    def test_back_edge_cannot_reach_above_the_shift(self):
        # bnez at from position 24 back to before the shift (16).
        for target_index in (0, 10, 15):
            with self.subTest(target=target_index):
                self.reject(24, 0x14200000 | ((target_index - 25) & 0xFFFF))
        # A back edge that stays between the shift and the check is accepted.
        words = self.words.copy()
        words[24] = 0x14200000 | ((20 - 25) & 0xFFFF)
        self.assertEqual(self.verify(words), (self.start, [Table(0xB4, 0xBC, self.targets)]))


class DelaySlotShiftDispatchTests(unittest.TestCase):
    # func_1514306C: sltiu at,t7,6; beqz at with sll t1,a1,2 (the default
    # case's own index) in its delay slot; sll t7,t7,2; lui/addu/lw/jr.
    start = 0x1514306C
    words = [0xAFA7000C, 0x30EE00FF, 0x01C03825, 0x24EFFFFF, 0x2DE10006, 0x10200021, 0x00054880,
             0x000F7880, 0x3C01800A, 0x002F0821, 0x8C2F562C, 0x01E00008, 0x00000000] + [0] * 40
    targets = (0x151430B8, 0x151430C0, 0x151430AC, 0x151430A0, 0x151430D4, 0x151430DC)

    def verify(self, words=None):
        words = self.words.copy() if words is None else words
        raw = ''.join(f'/* {i*4:06X} {self.start+i*4:08X} {word:08X} */ '
                      + ('lw $t7,%lo(jtbl_800A562C_game)($at)' if word == 0x8C2F562C else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        return reference_tables(raw, code, struct.pack('>6I', *self.targets), self.start, 0x800A562C)

    def test_real_delay_slot_shift_dispatch(self):
        self.assertEqual(self.verify(), (self.start, [Table(0x20, 0x28, self.targets)]))

    def test_shift_into_index_or_guard_is_rejected(self):
        for register in (1, 15):
            with self.subTest(register=register):
                words = self.words.copy()
                words[6] = 0x00050080 | register << 11
                with self.assertRaises(TableEvidenceError):
                    self.verify(words)

    def test_other_shifts_and_alu_words_stay_rejected(self):
        # srl, sra, sllv, addu, addiu into t1.
        for word in (0x00054882, 0x00054883, 0x00A54804, 0x00A54821, 0x24A90001):
            with self.subTest(word=hex(word)):
                words = self.words.copy()
                words[6] = word
                with self.assertRaises(TableEvidenceError):
                    self.verify(words)

    def test_direct_entry_after_the_guard_is_rejected(self):
        words = self.words.copy()
        words[20] = 0x1000FFF1  # b back to the delay slot (index 6)
        with self.assertRaises(TableEvidenceError):
            self.verify(words)

    def test_hoisted_exit_delay_shift_must_leave_protected_registers(self):
        # func_151604A0's hoisted shape (sltiu at,v0,2; sll t0,v0,2; bnel;
        # delay; beqz at; lui delay; addu; lw; jr) with an unrelated sll in
        # the exit's delay slot: accepted into t1, rejected into the guard
        # result, the index or the shift's destination.
        start = 0x15000000
        base = [0x2C410002, 0x00024080, 0x57190008, 0x00054880, 0x10200006, 0x3C018009,
                0x00280821, 0x8C280000, 0x01000008, 0, 0, 0, 0]

        def verify(delay):
            words = base.copy()
            words[3] = delay
            raw = ''.join(f'/* {i*4:06X} {start+i*4:08X} {word:08X} */ '
                          + ('lw $t0,%lo(jtbl_80090000)($at)' if i == 7 else 'instruction')
                          + '\n' for i, word in enumerate(words))
            code = b''.join(word.to_bytes(4, 'big') for word in words)
            data = struct.pack('>II', start + 40, start + 44)
            return reference_tables(raw, code, data, start, 0x80090000)

        self.assertEqual(verify(0x00054880), (start, [Table(20, 28, (start + 40, start + 44))]))
        for register in (1, 2, 8):
            with self.subTest(register=register), self.assertRaises(TableEvidenceError):
                verify(0x00050080 | register << 11)


class GuardAheadOfShiftDispatchTests(unittest.TestCase):
    # func_15007168: sltiu at,v0,10 is followed by six record-store
    # instructions, then sll t8,v0,2, four more, and beqz at with an sb delay
    # slot. One of the six loads t8 before the shift overwrites it. These are
    # the US ROM words of the whole function.
    start = 0x15007168
    words = [
        0x3C03800C, 0x3C02800C, 0x2442E358, 0x2463E2F0, 0x24630001, 0x0062082B, 0x1420FFFD,
        0xA060FFFF, 0x3C048008, 0x24842BBC, 0x00001025, 0x00001825, 0x240B0005, 0x240A0014,
        0x24090003, 0x2408000A, 0x24070001, 0x24060002, 0x24050003, 0x8C8E0000, 0x2C41000A,
        0x01C37821, 0xA1E50001, 0x8C980000, 0x0303C821, 0xA3260003, 0x8C8C0000, 0x0002C080,
        0x01836821, 0xA1A70004, 0x8C8E0000, 0x01C37821, 0x1020001C, 0xA1E80002, 0x3C018009,
        0x00380821, 0x8C385A00, 0x03000008, 0x00000000, 0x8C990000, 0x03236021, 0x10000013,
        0xA1890005, 0x8C8D0000, 0x01A37021, 0x1000000F, 0xA1CB0005, 0x8C8F0000, 0x01E3C021,
        0x1000000B, 0xA30A0005, 0x8C990000, 0x03236021, 0xA18A0005, 0x8C8D0000, 0x01A37021,
        0x10000004, 0xA1C00002, 0x8C8F0000, 0x01E3C021, 0xA3090005, 0x8C990000, 0x24420001,
        0x03236021, 0x2463000A, 0x1448FFD1, 0xA1800009, 0x03E00008, 0x00000000,
    ]

    def verify(self, words=None, targets=None):
        words = self.words.copy() if words is None else words
        raw = ''.join(f'/* {i*4:06X} {self.start+i*4:08X} {word:08X} */ '
                      + ('lw $t8,%lo(jtbl_80095A00_game)($at)' if word == 0x8C385A00 else 'instruction')
                      + '\n' for i, word in enumerate(words))
        code = b''.join(word.to_bytes(4, 'big') for word in words)
        targets = targets or (self.start + 39 * 4,) * 10
        return reference_tables(raw, code, struct.pack('>10I', *targets), self.start, 0x80095A00)

    def reject(self, position, word):
        words = self.words.copy()
        words[position] = word
        with self.assertRaises(TableEvidenceError):
            self.verify(words)

    def test_real_guard_ahead_of_shift_dispatch(self):
        start, tables = self.verify()
        self.assertEqual((start, tables[0].upper, tables[0].load), (self.start, 0x88, 0x90))

    def test_writes_to_index_or_guard_before_the_shift_are_rejected(self):
        # Positions 21..26 lie between the guard (20) and the shift (27).
        for position in (21, 23, 26):
            for register in (1, 2):
                for word in (0x8C800000 | register << 16, 0x03230021 | register << 11):
                    with self.subTest(position=position, register=register, word=hex(word)):
                        self.reject(position, word)

    def test_only_straight_line_work_separates_guard_and_shift(self):
        for word in (0x24420001, 0x0C000000, 0x08000000, 0x10000001, 0x03E00008, 0x00021080):
            with self.subTest(word=hex(word)):
                self.reject(23, word)

    def test_writes_to_the_shift_after_it_are_rejected(self):
        self.reject(30, 0x8C980000)

    def test_entries_after_the_guard_are_rejected(self):
        for target_index in range(21, 39):
            with self.subTest(target=target_index):
                with self.assertRaises(TableEvidenceError):
                    self.verify(targets=(self.start + target_index * 4,) * 10)
        self.reject(65, 0x1448FFD4)  # the loop back edge lands after the guard

    def test_nearer_check_on_the_same_result_replaces_the_bound(self):
        # sltiu at,v0,5 at position 24 sits nearer the shift (27) than the
        # guard (20); at holds its result at beqz, so its bound is the one.
        words = self.words.copy()
        words[24] = 0x2C410005
        start, tables = self.verify(words)
        self.assertEqual((start, tables[0].upper, tables[0].load, tables[0].targets),
                         (self.start, 0x88, 0x90, (self.start + 39 * 4,) * 5))
        self.reject(24, 0x2C480005)  # sltiu t0,v0,5: the branch tests another register
        self.reject(24, 0x2C610005)  # sltiu at,v1,5: overwrites the guard on another index
