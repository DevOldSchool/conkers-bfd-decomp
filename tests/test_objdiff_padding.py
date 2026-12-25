"""Guards of the object-padding credit, on synthetic objects: no ROM, SDK or assembler."""
import hashlib
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))

import objdiff_padding as padding
from objdiff_padding import Refused

TEXT, DATA = 1, 2


def make_object(payload: bytes, *, name='.rodata', symbols=(), text=b'', text_relocations=(),
                data_relocations=(), align=16, kind=1, flags=2) -> bytes:
    """An ELF32 big-endian MIPS object; a relocation is (offset, type, symbol index)."""
    labels = ['', '.text', name, '.symtab', '.strtab', '.shstrtab', '.rel.text', '.rel' + name]
    names = b''.join(label.encode() + b'\0' for label in labels)
    at = [sum(len(label) + 1 for label in labels[:index]) for index in range(len(labels))]
    strings, table = b'\0', bytes(16)
    for section in (TEXT, DATA):  # symbol 1 is .text, symbol 2 the data section
        table += struct.pack('>IIIBBH', 0, 0, 0, 3, 0, section)
    for label, value, size, section in symbols:
        table += struct.pack('>IIIBBH', len(strings), value, size, 0x11, 0, section)
        strings += label.encode() + b'\0'
    rel = [b''.join(struct.pack('>II', offset, symbol << 8 | kind_) for offset, kind_, symbol in rows)
           for rows in (text_relocations, data_relocations)]
    parts = [text, payload, table, strings, names, *rel]
    body, offsets = bytearray(52), []
    for part in parts:
        body += bytes(-len(body) % 4)
        offsets.append(len(body))
        body += part
    body += bytes(-len(body) % 4)
    rows = [(0,) * 10, (at[1], 1, 6, 0, offsets[0], len(text), 0, 0, 16, 0),
            (at[2], kind, flags, 0, offsets[1], len(payload), 0, 0, align, 0),
            (at[3], 2, 0, 0, offsets[2], len(table), 4, 3, 4, 16),
            (at[4], 3, 0, 0, offsets[3], len(strings), 0, 0, 1, 0),
            (at[5], 3, 0, 0, offsets[4], len(names), 0, 0, 1, 0),
            (at[6], 9, 0, 0, offsets[5], len(rel[0]), 3, 1, 4, 8),
            (at[7], 9, 0, 0, offsets[6], len(rel[1]), 3, 2, 4, 8)]
    struct.pack_into('>16sHHIIIIIHHHHHH', body, 0, b'\x7fELF\x01\x02\x01', 1, 8, 1, 0, 0, len(body),
                     0, 52, 0, 0, 40, len(rows), 5)
    return bytes(body) + b''.join(struct.pack('>10I', *row) for row in rows)


PLACED = bytes(range(1, 21))
PADDED = PLACED + bytes(12)


class SectionTailTests(unittest.TestCase):
    def refuse(self, reason, data, size=20, offset=0):
        with self.assertRaisesRegex(Refused, reason):
            padding.section_tail(data, '.rodata', offset, size)

    def test_returns_the_zero_tail(self):
        self.assertEqual(padding.section_tail(make_object(PADDED), '.rodata', 0, 20), bytes(12))

    def test_refuses_a_nonzero_tail(self):
        self.refuse('nonzero bytes', make_object(PLACED + bytes(11) + b'\1'))

    def test_refuses_a_section_that_grew_by_sixteen_bytes(self):
        self.refuse('more than alignment padding', make_object(PADDED + bytes(16)))

    def test_refuses_a_section_without_a_tail(self):
        self.refuse('no bytes after', make_object(PLACED + PLACED[:12]), size=32)

    def test_refuses_a_section_shorter_than_the_piece(self):
        self.refuse('outside the compiled section', make_object(PADDED), size=36)

    def test_refuses_other_alignment_or_an_unpadded_size(self):
        self.refuse('not aligned and padded', make_object(PADDED, align=4))
        self.refuse('not aligned and padded', make_object(PLACED + bytes(8)))

    def test_refuses_a_section_that_is_not_program_data(self):
        self.refuse('not allocated program data', make_object(PADDED, flags=0))

    def test_refuses_a_missing_section_and_a_broken_object(self):
        self.refuse('no .rodata section', make_object(PADDED, name='.data'))
        self.refuse('unreadable object', b'\x7fELF')

    def test_refuses_a_symbol_in_or_reaching_into_the_tail(self):
        self.refuse('symbol zero', make_object(PADDED, symbols=[('zero', 20, 0, DATA)]))
        self.refuse('symbol table', make_object(PADDED, symbols=[('table', 16, 8, DATA)]))
        padding.section_tail(make_object(PADDED, symbols=[('fine', 16, 4, DATA)]), '.rodata', 0, 20)

    def test_refuses_a_relocation_in_the_tail(self):
        self.refuse('a relocation sits', make_object(PADDED, data_relocations=[(24, 2, 1)]))

    def test_refuses_references_into_the_tail(self):
        def text(high, low):
            return struct.pack('>II', 0x3C010000 | high, 0xC4200000 | low)
        pair = [(0, 5, 2), (4, 6, 2)]
        self.refuse('points into the padding', make_object(PADDED, text=text(0, 20), text_relocations=pair))
        self.refuse('points into the padding',
                    make_object(PADDED, text=struct.pack('>I', 24), text_relocations=[(0, 2, 2)]))
        padding.section_tail(make_object(PADDED, text=text(0, 16), text_relocations=pair), '.rodata', 0, 20)

    def test_a_reference_before_the_section_is_a_biased_index_not_the_padding(self):
        # table[index - 8] on words: the address is the section start less 0x20.
        text = struct.pack('>II', 0x3C010000, 0xC420FFE0)
        padding.section_tail(make_object(PADDED, text=text, text_relocations=[(0, 5, 2), (4, 6, 2)]),
                             '.rodata', 0, 20)

    def test_refuses_references_it_cannot_resolve(self):
        word = struct.pack('>I', 0)
        self.refuse('no HI16', make_object(PADDED, text=word, text_relocations=[(0, 6, 2)]))
        self.refuse('no LO16', make_object(PADDED, text=word, text_relocations=[(0, 5, 2)]))
        self.refuse('unsupported relocation', make_object(PADDED, text=word, text_relocations=[(0, 7, 2)]))


class ProbeTests(unittest.TestCase):
    """Zeros the source declares are data, not padding."""

    words = [0x3E811111, 0x3E822222, 0x3E833333]

    def fill(self, start, count, size):
        body = PLACED + bytes(start - 20) + b''.join(w.to_bytes(4, 'big') for w in self.words[:count])
        return make_object(body + bytes(size - len(body)))

    def test_accepts_a_tail_the_probe_fills(self):
        padding.tail_is_free(make_object(PADDED), self.fill(20, 3, 32), '.rodata', 20, self.words)

    def test_refuses_a_real_zero_at_the_end(self):
        # A trailing 0.0f, "" or zero table entry stands at 20: the probe starts at 24.
        with self.assertRaisesRegex(Refused, 'declares data in the tail'):
            padding.tail_is_free(make_object(PADDED), self.fill(24, 3, 48), '.rodata', 20, self.words)

    def test_refuses_a_real_zero_behind_the_probe(self):
        with self.assertRaisesRegex(Refused, 'declares data in the tail'):
            padding.tail_is_free(make_object(PADDED), self.fill(20, 3, 48), '.rodata', 20, self.words)

    def test_refuses_a_zero_left_between_the_probe_words(self):
        with self.assertRaisesRegex(Refused, 'declares data in the tail'):
            padding.tail_is_free(make_object(PADDED), self.fill(20, 2, 32), '.rodata', 20, self.words)

    def test_refuses_a_probe_that_moves_placed_data(self):
        moved = make_object(b'\xff' + self.fill(20, 3, 32)[52:][1:32])
        with self.assertRaisesRegex(Refused, 'declares data in the tail'):
            padding.tail_is_free(make_object(PADDED), moved, '.rodata', 20, self.words)

    def test_refuses_a_probe_of_another_size_than_the_tail(self):
        for words in ([], self.words[:2]):
            with self.assertRaisesRegex(Refused, 'size of the tail'):
                padding.tail_is_free(make_object(PADDED), make_object(PADDED), '.rodata', 20, words)

    def test_probe_words_are_new_and_read_back_exactly(self):
        words = padding.probe_words(PADDED + (0x3E813456).to_bytes(4, 'big'), 3)
        self.assertEqual(len(set(words)), 3)
        self.assertNotIn(0x3E813456, words)
        for word in words:
            literal = float(padding.float_literal(word).rstrip('f'))
            self.assertEqual(struct.unpack('>I', struct.pack('>f', literal))[0], word)

    def test_probe_source_keeps_the_unit_and_adds_after_it(self):
        text = padding.probe_source('int unit;', {'.rodata': self.words})
        self.assertTrue(text.startswith('int unit;\n'))
        self.assertEqual(text.count('return '), 3)
        self.assertIn('conker_padding_probe_data[3]', padding.probe_source('', {'.data': self.words}))
        with self.assertRaisesRegex(Refused, 'no probe'):
            padding.probe_source('', {'.sdata': self.words})


class RangeTests(unittest.TestCase):
    valid = dict(piece_start=0x80082B20, piece_size=20, start=0x80082B34, end=0x80082B40,
                 limit=0x80082B40, tail=bytes(12), rom=bytes(12), referenced=set())

    def refuse(self, reason, **changes):
        with self.assertRaisesRegex(Refused, reason):
            padding.prove_range(**{**self.valid, **changes})

    def test_accepts_the_exact_tail(self):
        padding.prove_range(**self.valid)

    def test_refuses_a_piece_that_ends_elsewhere(self):
        self.refuse('does not start at the end', piece_size=16)

    def test_refuses_a_range_longer_or_shorter_than_the_tail(self):
        self.refuse('the object pads 8', tail=bytes(8))
        self.refuse('the object pads 12', end=0x80082B3C, limit=0x80082B3C, rom=bytes(8))

    def test_refuses_nonzero_rom_or_object_bytes(self):
        self.refuse('ROM bytes', rom=bytes(11) + b'\1')
        self.refuse('object bytes', tail=b'\1' + bytes(11))

    def test_refuses_a_unit_off_a_sixteen_byte_address(self):
        self.refuse('16-byte address', piece_start=0x80082B24, start=0x80082B38, end=0x80082B44,
                    limit=0x80082B44)

    def test_refuses_a_moved_neighbour(self):
        self.refuse('next placement', limit=0x80082B44)

    def test_refuses_any_referenced_address_inside(self):
        for address in (0x80082B34, 0x80082B3F):
            self.refuse('is referenced', referenced={address})
        padding.prove_range(**{**self.valid, 'referenced': {0x80082B33, 0x80082B40}})

    def test_refuses_sixteen_bytes(self):
        self.refuse('shorter than the alignment', end=0x80082B44, limit=0x80082B44,
                    tail=bytes(16), rom=bytes(16))


class LinkedPieceTests(unittest.TestCase):
    def test_accepts_a_trimmed_or_an_untouched_linked_section(self):
        for linked in (PLACED, PADDED):
            padding.same_placed_piece(make_object(PADDED), '.rodata', 0, 20,
                                      make_object(linked, align=4), '.rodata')

    def test_refuses_another_piece_size_or_relocations(self):
        compiled = make_object(PADDED)
        for linked, reason in ((make_object(b'\xff' + PLACED[1:]), 'differs'),
                               (make_object(PLACED[:16]), 'not the placed piece'),
                               (make_object(PLACED + bytes(11) + b'\1'), 'not the placed piece'),
                               (make_object(PLACED, data_relocations=[(4, 2, 1)]), 'differs')):
            with self.assertRaisesRegex(Refused, reason):
                padding.same_placed_piece(compiled, '.rodata', 0, 20, linked, '.rodata')

    def test_storage_comparison_sees_bytes_symbols_and_relocations(self):
        base = make_object(PADDED, text=bytes(4))
        self.assertTrue(padding.same_linked_storage(base, base))
        for other in (make_object(PADDED, text=b'\0\0\0\1'), make_object(PADDED, text=bytes(4), align=4),
                      make_object(PADDED, text=bytes(4), symbols=[('a', 0, 4, DATA)]),
                      make_object(PADDED, text=bytes(4), text_relocations=[(0, 2, 1)]), b'broken'):
            self.assertFalse(padding.same_linked_storage(base, other))


class ReferenceScanTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.files = {}
        for overlay in padding.OVERLAYS:
            path = self.root / f'{overlay}.s'
            path.write_text('/* 4 10000004 8C420000 */ lw $v0, %lo(D_80082B34 + 0x8)($v0)\n'
                            '/* 8 10000008 8C420004 */ lw $v0, %lo(named - 0x4)($v0)\n')
            self.files[overlay] = [path]
        self.symbols = {'us.txt': 'named = 0x80010000; // size:4\n'}
        self.images = {overlay: struct.pack('>I', 0x80090000) for overlay in padding.OVERLAYS}
        # The first word precedes the disassembly, as main's entry code does.
        self.codes = {overlay: (struct.pack('>III', 0x3C028009, 0x8C420000, 0x8C420004), 0x10000000)
                      for overlay in padding.OVERLAYS}

    def test_collects_code_symbols_and_data_words_and_lists_them(self):
        found, scanned = padding.scan_references(self.symbols, self.files, self.images, self.codes)
        # `named - 0x4` is a biased index into `named`, not a use of the word before it.
        self.assertLessEqual({0x80082B3C, 0x80010000, 0x80090000}, found)
        self.assertNotIn(0x8000FFFC, found)
        self.assertEqual(scanned['disassembly_files'], dict.fromkeys(padding.OVERLAYS, 1))
        self.assertEqual(scanned['data_image_words'], dict.fromkeys(padding.OVERLAYS, 1))

    def test_refuses_a_missing_or_empty_input(self):
        for overlay in padding.OVERLAYS:
            for field in (self.files, self.images):
                short = {key: value for key, value in field.items() if key != overlay}
                arguments = (self.symbols, short if field is self.files else self.files,
                             short if field is self.images else self.images)
                with self.assertRaises(Refused):
                    padding.scan_references(*arguments, self.codes)
        with self.assertRaisesRegex(Refused, 'read nothing'):
            padding.scan_references(self.symbols, self.files, {**self.images, 'main': b''}, self.codes)
        with self.assertRaisesRegex(Refused, 'read nothing'):
            padding.scan_references(self.symbols, {**self.files, 'game': []}, self.images, self.codes)
        with self.assertRaisesRegex(Refused, 'no declared symbol'):
            padding.scan_references({'us.txt': ''}, self.files, self.images, self.codes)

    def test_refuses_a_shortened_or_changed_disassembly(self):
        path = self.files['game'][0]
        text = path.read_text()
        for changed in (text.splitlines()[0], text.replace('8C420004', '8C420008')):
            path.write_text(changed)
            with self.assertRaisesRegex(Refused, 'does not show the ROM word at 0x10000008'):
                padding.scan_references(self.symbols, self.files, self.images, self.codes)

    def test_reads_the_entry_code_in_front_of_the_disassembly(self):
        code = struct.pack('>IIII', 0x3C088009, 0x2508FFF0, 0x3C098008, 0x35292B34)
        self.assertEqual(padding.entry_references(code), {0x8008FFF0, 0x80082B34})

    def test_a_reviewed_bias_refers_to_the_table_not_to_the_bytes_before_it(self):
        self.assertEqual(padding.code_references('lw $v0, %lo(D_80084230 - 0x4)($v0)', {}), {0x80084230})
        self.assertEqual(padding.code_references('lw $v0, %lo(D_8008422C)($v0)', {}), {0x8008422C})
        self.assertEqual(padding.code_references('lw $v0, %lo(D_80084230 + 0x4)($v0)', {}), {0x80084234})

    def test_refuses_an_operand_it_cannot_read(self):
        for line in ('lw $v0, %lo(unknown)($v0)', 'lw $v0, %lo(D_80082B34 + 8)($v0)'):
            with self.assertRaises(Refused):
                padding.code_references(line, {})

    def test_refuses_a_disassembly_file_the_link_took_but_nobody_kept(self):
        (self.root / 'targets.ld').write_text('.u0 : { "build/a/000000.o"(.text) }\n.u1 : { "build/a/000090.o"(.text) }')
        (self.root / '000000.s').write_text('')
        with self.assertRaisesRegex(Refused, '000090.s'):
            padding.disassembly_files(self.root)
        (self.root / 'targets.ld').unlink()
        with self.assertRaisesRegex(Refused, 'no reference link script'):
            padding.disassembly_files(self.root)


class PrepareTests(unittest.TestCase):
    """The whole path with the compiler replaced, one changed input at a time."""

    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        self.output = self.root / 'data'
        (self.root / 'config/game').mkdir(parents=True)
        (self.root / 'config/game/us-rodata.ld').write_text('')
        self.image = PADDED + b'\7' * 16
        self.base = 0x80082B20
        self.referenced = set()
        self.source = 'src/done/game/game_1.c'
        self.fresh, self.linked = make_object(PADDED, name='.data'), make_object(PADDED, name='.data')
        self.fill = True
        self.text = 'int unit;'
        self.failing = None

    def run_prepare(self, **before_changes):
        path = self.root / self.source
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(self.text)
        before = {'key': '80082B20', 'overlay': 'game', 'kind': 'external_payload', 'section': '.data',
                  'start': self.base, 'end': self.base + 20, 'size': 20, 'source': self.source,
                  'owner': {'sources': [self.source]}, 'input_selector': '*game_1.o(.data)',
                  'base_path': 'before.o', 'complete': True, 'data_completion_verified': True,
                  **before_changes}
        unit = {'key': '80082B34', 'overlay': 'game', 'kind': 'unassigned', 'section': '.data',
                'start': before['end'], 'end': self.base + 32, 'size': self.base + 32 - before['end'],
                'target_path': 'target.o', 'report_data_bytes': 12}
        after = {'key': '80082B40', 'overlay': 'game', 'kind': 'external_payload',
                 'start': self.base + 32, 'end': self.base + 48, 'size': 16}
        self.output.mkdir(exist_ok=True)
        (self.output / 'before.o').write_bytes(self.linked)
        (self.output / 'target.o').write_bytes(
            padding.padding_object('.data', bytes(12), [('D_80082B34', 0, 12)]))
        config = [{'metadata': {'progress_categories': []}} for _ in range(3)]

        def compile_unit(source, text, target, root):
            if self.failing == ('probe' if '.probe.' in target.name else 'fresh'):
                return None
            data = self.fresh
            if '.probe.' in target.name and self.fill:
                words = padding.probe_words(PADDED, 3)
                data = make_object(PLACED + b''.join(w.to_bytes(4, 'big') for w in words), name='.data')
            target.write_bytes(data)
            return data

        import game_defined_globals
        import link_game_data
        import rom_span
        scan = ({'return_value': (self.referenced, {'read': 'all'})} if self.referenced is not None
                else {'side_effect': Refused('no main disassembly')})
        with (patch.object(padding, 'compile_unit', compile_unit),
              patch.object(padding, 'referenced_addresses', **scan),
              patch.object(rom_span, 'game_data', return_value=(self.image, self.base, '')),
              patch.object(link_game_data, 'load_manifest', return_value={'ranges': []}),
              patch.object(game_defined_globals, 'manifest', return_value={}),
              patch.object(game_defined_globals, 'static_storage', return_value={})):
            self.scanned = padding.prepare([before, unit, after], config, output=self.output, root=self.root)
        self.placed = {before['end']: before}
        return unit, config[1]

    def assert_open(self, reason, **changes):
        unit, item = self.run_prepare(**changes)
        self.assertRegex(unit['padding_refusal'], reason)
        self.assertNotIn('padding_proof', unit)
        self.assertNotIn('base_path', unit)
        self.assertNotIn('base_path', item)

    def test_counts_the_padding_and_rechecks_it(self):
        unit, item = self.run_prepare()
        self.assertNotIn('padding_refusal', unit)
        self.assertEqual(unit['base_path'], item['base_path'])
        summary = padding.summary([unit], self.scanned)
        self.assertEqual((summary['ranges'], summary['bytes']), (1, 12))
        self.assertEqual(summary['reference_scan']['read'], 'all')
        item['metadata']['progress_categories'].append(padding.CATEGORY)
        padding.verify_recorded(unit, item, self.root, self.output, self.placed)
        proof = unit['padding_proof']
        for path in (self.root / proof['object'], self.root / proof['probe'], self.output / unit['base_path']):
            kept = path.read_bytes()
            path.write_bytes(kept + b'\0')
            with self.assertRaises(ValueError):
                padding.verify_recorded(unit, item, self.root, self.output, self.placed)
            path.write_bytes(kept)
        for change in ({'source': 'src/done/game/game_2.c'}, {'size': 16}, {'section': '.rodata'},
                       {'complete': False}, {'kind': 'unassigned'}, {'input_selector': '*game_2.o(.data)'}):
            placed = {unit['start']: {**self.placed[unit['start']], **change}}
            with self.assertRaisesRegex(ValueError, 'does not belong'):
                padding.verify_recorded(unit, item, self.root, self.output, placed)
        moved = {**unit, 'start': unit['start'] + 16, 'end': unit['end'] + 16}
        with self.assertRaisesRegex(ValueError, 'does not belong'):
            padding.verify_recorded(moved, item, self.root, self.output, self.placed)
        source = self.root / self.source
        source.write_text('int changed;')
        with self.assertRaisesRegex(ValueError, 'changed source'):
            padding.verify_recorded(unit, item, self.root, self.output, self.placed)
        source.write_text(self.text)
        source.with_suffix('.s').write_text('')
        with self.assertRaisesRegex(ValueError, 'changed source'):
            padding.verify_recorded(unit, item, self.root, self.output, self.placed)
        source.with_suffix('.s').unlink()
        # The recorded hash is not enough: a grown object fails its proof again.
        grown = make_object(PADDED + bytes(16), name='.data')
        (self.root / proof['object']).write_bytes(grown)
        proof['object_sha256'] = hashlib.sha256(grown).hexdigest()
        with self.assertRaisesRegex(ValueError, 'no longer holds'):
            padding.verify_recorded(unit, item, self.root, self.output, self.placed)

    def test_stays_open_when_the_compile_differs_from_the_link(self):
        self.fresh = make_object(PADDED, name='.data', text=bytes(4))
        self.assert_open('does not reproduce')

    def test_stays_open_when_the_source_declares_the_zeros(self):
        self.fill = False
        self.assert_open('declares data in the tail')

    def test_stays_open_when_referenced(self):
        self.referenced = {self.base + 24}
        self.assert_open('is referenced')

    def test_stays_open_without_a_complete_scan(self):
        self.referenced = None
        self.assert_open('no complete reference scan')

    def test_stays_open_for_an_unverified_piece(self):
        self.assert_open('verified object', complete=False)
        self.assert_open('verified object', data_completion_verified=False)

    def test_stays_open_after_assembly(self):
        self.assert_open('not compiled from a C source', source='src/game/game_1.s')
        self.text = '#pragma GLOBAL_ASM("asm/x.s")\n'
        self.assert_open('GLOBAL_ASM')
        self.text = 'int unit;'
        path = self.root / 'src/done/game/game_1.s'
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text('.word 0')
        self.assert_open('maintained assembly')

    def test_stays_open_when_a_compile_fails(self):
        self.failing = 'fresh'
        self.assert_open('does not compile alone')
        self.failing = 'probe'
        self.assert_open('does not compile with the probe')

    def test_stays_open_without_a_compiled_object(self):
        self.assert_open('no compiled object', base_path=None)

    def test_a_nonzero_range_is_not_looked_at(self):
        self.image = PLACED + bytes(11) + b'\1' + b'\7' * 16
        unit, item = self.run_prepare()
        self.assertNotIn('padding_refusal', unit)
        self.assertNotIn('base_path', item)

    def test_padding_after_a_data_only_file_is_counted_under_its_own_label(self):
        self.source = 'src/done/game/data/game_data_1.c'
        unit, item = self.run_prepare()
        self.assertEqual(unit['base_path'], item['base_path'])
        self.assertEqual(padding.category(unit['padding_proof']), padding.DATA_FILE_CATEGORY)
        summary = padding.summary([unit], self.scanned)
        self.assertEqual((summary['ranges'], summary['bytes']), (0, 0))
        self.assertEqual(summary['after_data_only_files'], {'ranges': 1, 'bytes': 12})
        item['metadata']['progress_categories'] = [padding.CATEGORY]
        with self.assertRaisesRegex(ValueError, 'labelled'):
            padding.verify_recorded(unit, item, self.root, self.output, self.placed)
        item['metadata']['progress_categories'] = [padding.DATA_FILE_CATEGORY]
        padding.verify_recorded(unit, item, self.root, self.output, self.placed)

    def test_padding_after_sdk_members_is_measured_but_not_counted(self):
        unit, item = self.run_prepare(source=None, owner={'archive': 'a', 'member': 'b.o'})
        self.assertEqual(unit['padding_uncounted']['group'], 'sdk_member')
        self.assertNotIn('base_path', item)

    def test_the_reference_must_hold_the_range_under_its_address(self):
        # A second label is where code indexes the table behind the range with a bias.
        for labels in ([('D_80082B34', 0, 12)], [('D_80082B34', 0, 8), ('D_80082B3C', 8, 4)],
                       [('D_80082B34', 0, 11), ('D_80082B3F', 11, 1)]):
            good = padding.padding_object('.data', bytes(12), labels)
            self.assertEqual(padding.reference_labels(good, '.data', 0x80082B34, 12), labels)
        for size, labels in ((12, [('reviewed_name', 0, 12)]), (8, [('D_80082B34', 0, 8)]), (12, []),
                             (12, [('D_80082B34', 0, 8)]), (12, [('D_80082B34', 0, 8), ('D_80082B3D', 9, 3)]),
                             (12, [('D_80082B34', 0, 8), ('reviewed_name', 8, 4)])):
            with self.subTest(size=size, labels=labels), self.assertRaises(Refused):
                padding.reference_labels(padding.padding_object('.data', bytes(size), labels),
                                         '.data', 0x80082B34, 12)


class BuildStepTests(unittest.TestCase):
    steps = {'layouts': {}, 'sizes': {}, 'pins': {}, 'storage': {}}

    def test_applies_the_trim_and_refuses_a_failing_step(self):
        trimmed = padding.built_object(make_object(PADDED), 'game_1', **{**self.steps, 'sizes': {'game_1.o': 20}})
        self.assertEqual(padding.section_index(trimmed, '.rodata')[1][5], 20)
        with self.assertRaisesRegex(Refused, 'a build step refuses'):
            padding.built_object(make_object(PADDED), 'game_1', **{**self.steps, 'sizes': {'game_1.o': 16}})

    def test_a_split_piece_must_be_a_reviewed_range(self):
        import split_game_rodata
        unit = {'section': '.rodata.1_10', 'source': 'src/done/game/game_1.c', 'size': 8}
        with patch.object(split_game_rodata, 'LAYOUTS', {'game_1': (0x18, [(0, 16), (16, 8)])}):
            self.assertEqual(padding.piece_in_object(unit), ('.rodata', 16))
            with self.assertRaisesRegex(Refused, 'not a range'):
                padding.piece_in_object({**unit, 'size': 4})
            with self.assertRaisesRegex(Refused, 'without a reviewed layout'):
                padding.piece_in_object({**unit, 'source': 'src/done/game/game_2.c'})

    def test_an_underivable_command_is_a_refusal(self):
        root = Path('/synthetic')
        with patch('pathlib.Path.unlink'), self.assertRaisesRegex(Refused, 'no compile command'):
            padding.compile_unit(Path('a.c'), '/* CONKER_COMPILE_WITHOUT: -O2 */\n', root / 'a.o', root)

    def test_unreadable_objects_and_inputs_are_refusals(self):
        good, bad = make_object(PADDED), b'\x7fELF'
        for call in (lambda: padding.same_placed_piece(bad, '.rodata', 0, 20, good, '.rodata'),
                     lambda: padding.reference_labels(bad, '.rodata', 0, 4),
                     lambda: padding.tail_is_free(good, bad, '.rodata', 20, [1, 2, 3]),
                     lambda: padding.section_tail(make_object(PADDED, text_relocations=[(64, 2, 2)]),
                                                  '.rodata', 0, 20)):
            with self.assertRaisesRegex(Refused, 'unreadable'):
                call()
        with tempfile.TemporaryDirectory() as root, self.assertRaisesRegex(Refused, 'reference input is missing'):
            padding.referenced_addresses(Path(root), Path(root))


class RecordedTests(unittest.TestCase):
    def fixture(self):
        spec = {'kind': 'unassigned', 'overlay': 'game', 'start': 0x80082B34, 'end': 0x80082B40,
                'report_data_bytes': 12, 'candidate_origin': 'object_padding', 'base_path': 'b.o',
                'padding_proof': {'bytes': 12, 'piece_offset': 0, 'piece_size': 20, 'section_size': 32,
                                  'owner_source': 'src/done/game/game_1.c', 'probe': 'p.o'}}
        return spec, {'base_path': 'b.o', 'metadata': {'progress_categories': [padding.CATEGORY]}}

    def test_accepts_a_proved_range_and_an_open_one(self):
        padding.check_recorded(*self.fixture())
        padding.check_recorded({'kind': 'unassigned'}, {'metadata': {}})

    def test_refuses_a_candidate_without_its_proof_or_label(self):
        for spec_change, item_change in (
                ({'padding_proof': None}, {}), ({'kind': 'external_payload'}, {}), ({'overlay': 'main'}, {}),
                ({'candidate_origin': 'other'}, {}), ({'complete': True}, {}), ({'report_data_bytes': 8}, {}),
                ({}, {'metadata': {'progress_categories': []}}), ({}, {'base_path': 'c.o'}),
                ({}, {'metadata': {'complete': True, 'progress_categories': [padding.CATEGORY]}})):
            spec, item = self.fixture()
            with self.assertRaises(ValueError):
                padding.check_recorded({**spec, **spec_change}, {**item, **item_change})
        for change in ({'bytes': 8}, {'section_size': 48}, {'owner_source': None}, {'probe': None},
                       {'owner_source': 'src/done/game/data/game_data_1.c'}):  # needs the other label
            spec, item = self.fixture()
            spec['padding_proof'].update(change)
            with self.assertRaises(ValueError):
                padding.check_recorded(spec, item)


if __name__ == '__main__':
    unittest.main()
