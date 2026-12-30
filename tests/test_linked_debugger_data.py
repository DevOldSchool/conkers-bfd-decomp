from pathlib import Path
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import linked_debugger_data as linked


class DebuggerDataAliasTests(unittest.TestCase):
    def test_full_code_and_each_data_section_must_match(self):
        code, data = bytes(range(32)), bytes(range(32, 64))
        context = {'text_start': 0x16000008, 'text_end': 0x16000020, 'mappings': [
            {'start': 0x16000020, 'end': 0x16000030, 'input': '.data'},
            {'start': 0x16000030, 'end': 0x16000040, 'input': '.rodata'}]}
        expected = {'.text': ([], code[8:]), '.data': ([], data[:16]), '.rodata': ([], data[16:])}
        with patch.object(Path, 'read_bytes', return_value=b'elf'), \
             patch.object(linked.rom_span, 'debugger_image', return_value=(code, data, 0x16000000, 0x16000020, 'hash')):
            with patch.object(linked, 'sections', return_value=expected):
                self.assertTrue(linked.verify(ROOT, Path('candidate.elf'), context))
            for section in expected:
                changed = dict(expected)
                payload = expected[section][1]
                changed[section] = ([], payload[:-1] + bytes([payload[-1] ^ 1]))
                with self.subTest(section=section), patch.object(linked, 'sections', return_value=changed):
                    self.assertFalse(linked.verify(ROOT, Path('candidate.elf'), context))
            # A candidate matching only the requested function cannot substitute
            # for the required full unit in an address-alias proof.
            changed = {**expected, '.text': ([], code[8:16])}
            with patch.object(linked, 'sections', return_value=changed):
                self.assertFalse(linked.verify(ROOT, Path('candidate.elf'), context))


class RelocationAddendTests(unittest.TestCase):
    def object(self, relocations, words):
        from types import SimpleNamespace
        return SimpleNamespace(sections=[[0] * 5 + [32], [0] * 5 + [16]],
                               relocations=relocations, word=lambda section, offset: words[offset])

    def test_absolute_addend_cannot_escape_private_section(self):
        for addend, expected in [(0, True), (12, True), (16, True), (20, False), (0xFFFFFFFC, False)]:
            with self.subTest(addend=addend):
                obj = self.object({(0, 0): (2, ('.data', 0, 0, 1))}, {0: addend})
                self.assertEqual(linked.relocation_addends_fit(obj, {1}), expected)

    def test_zero_sized_end_label_is_a_legal_pointer(self):
        obj = self.object({(0, 0): (2, ('end', 16, 0, 1))}, {0: 0})
        self.assertTrue(linked.relocation_addends_fit(obj, {1}))
        obj = self.object({(0, 0): (2, ('end', 16, 0, 1))}, {0: 4})
        self.assertFalse(linked.relocation_addends_fit(obj, {1}))

    def test_negative_offset_can_stay_within_its_private_section(self):
        obj = self.object({(0, 0): (2, ('data', 8, 4, 1))}, {0: 0xFFFFFFFC})
        self.assertTrue(linked.relocation_addends_fit(obj, {1}))

    def test_instruction_hi_lo_addends_are_checked(self):
        target = ('.data', 0, 0, 1)
        relocations = {(0, 0): (5, target), (0, 4): (6, target)}
        for low, expected in [(0, True), (12, True), (16, True), (20, False), (0xFFFC, False)]:
            with self.subTest(low=low):
                obj = self.object(relocations, {0: 0x3C080000, 4: 0x25080000 | low})
                self.assertEqual(linked.relocation_addends_fit(obj, {1}), expected)

    def test_external_and_call_addends_do_not_change_named_destination(self):
        for kind, original, changed in [(2, 0, 4), (4, 0x0C000000, 0x0C000001)]:
            for word, expected in [(original, True), (changed, False)]:
                obj = self.object({(0, 0): (kind, ('func_16000000', 0, 0, 0))}, {0: word})
                self.assertEqual(linked.relocation_addends_fit(obj, set()), expected)


class CandidateMismatchTests(unittest.TestCase):
    def test_candidate_failure_falls_back_but_metadata_error_is_not_hidden(self):
        import linked_aliases
        for error in [linked.CandidateMismatch('wrong candidate layout'), ValueError('bad metadata')]:
            with self.subTest(error=type(error).__name__), \
                 patch.object(Path, 'read_bytes', return_value=b'elf'), \
                 patch.object(linked_aliases, 'Object32'), \
                 patch.object(linked_aliases, 'address_alias_present', return_value=True), \
                 patch.object(linked_aliases, 'si_definitions', return_value={}), \
                 patch.object(linked, 'context', side_effect=error), \
                 patch.object(linked_aliases.rom_span, 'code_image') as image:
                args = (ROOT, Path('candidate'), Path('reference'), Path('asm'), 'func_16000000', 0x16000000, 8)
                if isinstance(error, linked.CandidateMismatch):
                    self.assertIsNone(linked_aliases.prepare(*args, overlay='debugger'))
                else:
                    with self.assertRaisesRegex(ValueError, 'bad metadata'):
                        linked_aliases.prepare(*args, overlay='debugger')
                image.assert_not_called()

    def test_missing_or_wrong_candidate_section_is_a_mismatch(self):
        import json, tempfile
        from types import SimpleNamespace
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config/profiles').mkdir(parents=True)
            (root / 'config/profiles/us.yaml').write_text('{}')
            (root / 'progress').mkdir()
            entry = {'symbol': 'f', 'overlay': 'debugger', 'source': 'src/f.c',
                     'regions': {'us': {'symbol': 'f', 'vram': '0x10'}}}
            unit = {'source': 'src/f.c', 'functions': ['f'], 'boundary_evidence': {'us': {'reviewed': True}},
                    'regions': {'us': {'start': '0x10', 'end': '0x18'}}}
            (root / 'progress/functions.json').write_text(json.dumps({'functions': [entry]}))
            (root / 'progress/source_units.json').write_text(json.dumps({'source_units': [unit]}))
            text = [0, 1, 6, 0, 0, 8, 0, 0, 4, 0]
            data = [0, 1, 2, 0, 8, 4, 0, 0, 4, 0]
            obj = SimpleNamespace(data=b'elf', sections=[text, data], relocations={})
            mappings = [{'source': 'src/f.c', 'input': '.data', 'start': 32, 'end': 40}]
            with patch.object(linked.data_boundaries, 'debugger_source_mappings', return_value=mappings), \
                 patch.object(linked.debugger_layout, 'load', return_value={'origin': 0}), \
                 patch.object(linked.layout_check, 'archived_object_layout', return_value=({}, 8, 4)), \
                 patch.object(linked.layout_check, 'validate_layout'):
                for parsed in [{'.text': (text, b'0' * 8)}, {'.text': (text, b'0' * 8), '.data': (data, b'0' * 4)}]:
                    with self.subTest(parsed=list(parsed)), patch.object(linked, 'sections', return_value=parsed):
                        with self.assertRaises(linked.CandidateMismatch):
                            linked.context(root, obj, 'f', 16)
                data[5] = 8
                obj.relocations = {(0, 0): (2, ('end', 8, 0, 1))}
                obj.word = lambda section, offset: 0
                with patch.object(linked, 'sections', return_value={'.text': (text, b'0' * 8), '.data': (data, b'0' * 8)}):
                    self.assertIsNotNone(linked.context(root, obj, 'f', 16))

class ReviewedNameTests(unittest.TestCase):
    """An external that states no address resolves only through the reviewed names."""

    def context(self, relocations, words, names=None):
        import json, tempfile
        from types import SimpleNamespace
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config/profiles').mkdir(parents=True)
            (root / 'config/profiles/us.yaml').write_text('{}')
            (root / 'progress').mkdir()
            entry = {'symbol': 'f', 'overlay': 'debugger', 'source': 'src/f.c',
                     'regions': {'us': {'symbol': 'f', 'vram': '0x10'}}}
            local = {'symbol': 'func_00000014', 'overlay': 'debugger', 'source': 'src/f.c',
                     'regions': {'us': {'symbol': 'osLocal', 'vram': '0x14'}}}
            unit = {'source': 'src/f.c', 'functions': ['f', local['symbol']],
                    'boundary_evidence': {'us': {'reviewed': True}},
                    'regions': {'us': {'start': '0x10', 'end': '0x18'}}}
            (root / 'progress/functions.json').write_text(json.dumps({'functions': [entry, local]}))
            (root / 'progress/source_units.json').write_text(json.dumps({'source_units': [unit]}))
            null = [0] * 10
            text = [0, 1, 6, 0, 0, 8, 0, 0, 4, 0]
            data = [0, 1, 2, 0, 8, 8, 0, 0, 4, 0]
            obj = SimpleNamespace(data=b'elf', sections=[null, text, data], relocations=relocations,
                                  word=lambda section, offset: words[offset])
            mappings = [{'source': 'src/f.c', 'input': '.data', 'start': 32, 'end': 40}]
            parsed = {'.text': (text, b'0' * 8), '.data': (data, b'0' * 8)}
            with patch.object(linked.data_boundaries, 'debugger_source_mappings', return_value=mappings), \
                 patch.object(linked.debugger_layout, 'load', return_value={'origin': 0}), \
                 patch.object(linked.layout_check, 'archived_object_layout', return_value=({}, 8, 4)), \
                 patch.object(linked.layout_check, 'validate_layout'), \
                 patch.object(linked, 'sections', return_value=parsed):
                return linked.context(root, obj, 'f', 16, names)

    def names(self, refused=(), **addresses):
        import linked_aliases
        return linked_aliases.ReviewedNames(addresses, frozenset(n for n in addresses if n.startswith('os')),
                                            frozenset(refused))

    def test_defined_text_target_uses_recorded_function_at_exact_unit_offset(self):
        for kind in (2, 4):
            with self.subTest(kind=kind):
                call = {(1, 0): (kind, ('osLocal', 4, 4, 1))}
                context = self.context(call, {0: 0}, self.names(osLocal=0x14))
                self.assertEqual(context['definitions'], {})
                address = {(1, 0): (kind, ('func_00000014', 4, 4, 1))}
                self.assertEqual(self.context(address, {0: 0}), context)

    def test_defined_text_target_must_be_one_registered_member_with_no_addend(self):
        valid = self.names(osLocal=0x14)
        for case, name, value, kind, word, names in (
                ('no map', 'osLocal', 4, 4, 0, None),
                ('missing', 'osLocal', 4, 4, 0, self.names()),
                ('wrong address', 'osLocal', 4, 4, 0, self.names(osLocal=0x10)),
                ('not a member', 'osOther', 4, 4, 0, self.names(osOther=0x14)),
                ('data name', 'gLocal', 4, 4, 0, self.names(gLocal=0x14)),
                ('refused', 'osLocal', 4, 4, 0, self.names(('osLocal',), osLocal=0x14)),
                ('wrong offset', 'osLocal', 0, 4, 0, valid),
                ('adjusted map', 'osLocal', 0, 4, 0, self.names(osLocal=0x10)),
                ('wrong kind', 'osLocal', 4, 5, 0, valid),
                ('call with addend', 'osLocal', 4, 4, 1, valid),
                ('pointer with addend', 'osLocal', 4, 2, 4, valid),
                ('wrong numeric label', 'func_00000010', 4, 4, 0, None),
                ('unaligned', 'func_00000011', 1, 4, 0, None),
                ('outside', 'func_00000018', 8, 4, 0, None)):
            with self.subTest(case=case), self.assertRaises(linked.CandidateMismatch):
                self.context({(1, 0): (kind, (name, value, 4, 1))}, {0: word}, names)

    def test_named_global_and_function_take_their_recorded_addresses(self):
        pair = {(1, 0): (5, ('__osViCurr', 0, 0, 0)), (1, 4): (6, ('__osViCurr', 0, 0, 0))}
        words = {0: 0x3C080000, 4: 0x25080000}
        names = self.names(__osViCurr=0x800A5F10, osFoo=0x80023580)
        self.assertEqual({'__osViCurr': 0x800A5F10}, self.context(pair, words, names)['definitions'])
        call = {(1, 0): (4, ('osFoo', 0, 0, 0))}
        self.assertEqual({'osFoo': 0x80023580}, self.context(call, {0: 0x0C000000}, names)['definitions'])
        # A label that states its address never needs the table.
        label = {(1, 0): (4, ('func_80023580', 0, 0, 0))}
        self.assertEqual({'func_80023580': 0x80023580}, self.context(label, {0: 0x0C000000})['definitions'])

    def test_unrecorded_unaligned_or_offset_names_are_a_mismatch(self):
        pair = {(1, 0): (5, ('__osViCurr', 0, 0, 0)), (1, 4): (6, ('__osViCurr', 0, 0, 0))}
        words = {0: 0x3C080000, 4: 0x25080000}
        call = {(1, 0): (4, ('osFoo', 0, 0, 0))}
        for name, relocations, values, names in (
                ('no table', pair, words, None),
                ('name not recorded', pair, words, self.names(osFoo=0x80023580)),
                ('call target off a word', call, {0: 0x0C000000}, self.names(osFoo=0x80023582)),
                ('name recorded twice', pair, words, self.names(refused=['__osViCurr'])),
                ('label recorded against its spelling', {(1, 0): (4, ('func_80023580', 0, 0, 0))},
                 {0: 0x0C000000}, self.names(refused=['func_80023580'])),
                # Like a func_ label, a reviewed function name takes no addend.
                ('call with an addend', call, {0: 0x0C000001}, self.names(osFoo=0x80023580))):
            with self.subTest(name=name), self.assertRaises(linked.CandidateMismatch):
                self.context(relocations, values, names)
        # A reviewed data name may carry an offset; the linked bytes decide.
        offset = {0: 0x3C080000, 4: 0x25080040}
        self.assertIsNotNone(self.context(pair, offset, self.names(__osViCurr=0x800A5F10)))


class CandidateFallbackTests(unittest.TestCase):
    def test_legacy_si_candidate_error_falls_back_to_symbolic_diff(self):
        import linked_aliases
        with patch.object(Path, 'read_bytes', return_value=b'elf'), \
             patch.object(linked_aliases, 'Object32'), \
             patch.object(linked_aliases, 'address_alias_present', return_value=True), \
             patch.object(linked, 'context', return_value=None), \
             patch.object(linked_aliases, 'si_definitions', side_effect=[{}, ValueError('candidate extent')]), \
             patch.object(linked_aliases.rom_span, 'code_image') as image:
            result = linked_aliases.prepare(ROOT, Path('candidate'), Path('reference'), Path('asm'),
                                             'func_16000000', 0x16000000, 8, overlay='debugger')
        self.assertIsNone(result)
        image.assert_not_called()
