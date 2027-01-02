"""ROM-free checks for GAME comparison copies built from synthetic IDO-shaped objects."""
import builtins
import struct
import subprocess
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))
import objdiff_candidate as common
import objdiff_game_candidate as game

TEXT_BASE, RODATA_BASE, IMAGE_BASE = 0x15001000, 0x800A0100, 0x800A0000
LUI_AT, LUI_A0, NOP = 0x3C010000, 0x3C040000, 0
JR_T7 = 15 << 21 | 8


def lwc1(offset): return 49 << 26 | 1 << 21 | 4 << 16 | offset
def ldc1(offset): return 53 << 26 | 1 << 21 | 6 << 16 | offset
def lw_t7(offset): return 35 << 26 | 1 << 21 | 15 << 16 | offset
def addiu_a0(offset): return 9 << 26 | 4 << 21 | 4 << 16 | offset


def elf(sections, symbols, relocations):
    """Assemble a relocatable big-endian MIPS ELF.

    sections: [(name, payload, flags)]; symbols: [(name, value, size, info, section name or '')];
    relocations: {section name: [(offset, kind, symbol index counted from 1)]}.
    """
    names = [''] + [name for name, _, _ in sections]
    strings = bytearray(b'\0')
    entries = bytearray(16)
    for name, value, size, info, owner in symbols:
        offset = 0
        if name:
            offset = len(strings)
            strings += name.encode() + b'\0'
        entries += struct.pack('>IIIBBH', offset, value, size, info, 0, names.index(owner) if owner else 0)
    table = [('', b'', 0, 0, 0, 0, 0)] + [(name, payload, 1, flags, 0, 0, 0) for name, payload, flags in sections]
    symtab = len(table)
    table.append(('.symtab', bytes(entries), 2, 0, symtab + 1, 0, 16))
    table.append(('.strtab', bytes(strings), 3, 0, 0, 0, 0))
    for owner, items in relocations.items():
        payload = b''.join(struct.pack('>II', offset, index << 8 | kind) for offset, kind, index in items)
        table.append(('.rel' + owner, payload, 9, 0, symtab, names.index(owner), 8))
    section_names = bytearray(b'\0')
    offsets = []
    for name, *_ in table + [('.shstrtab',)]:
        offsets.append(len(section_names) if name else 0)
        if name:
            section_names += name.encode() + b'\0'
    table.append(('.shstrtab', bytes(section_names), 3, 0, 0, 0, 0))
    data = bytearray(52)
    headers = []
    for (name, payload, kind, flags, link, info, entsize), name_offset in zip(table, offsets):
        data += bytes(-len(data) % 4)
        headers.append((name_offset, kind, flags, 0, len(data) if kind else 0, len(payload), link, info, 4 if kind else 0, entsize))
        data += payload
    data += bytes(-len(data) % 4)
    start = len(data)
    data += b''.join(struct.pack('>10I', *header) for header in headers)
    struct.pack_into('>16sHHIIIIIHHHHHH', data, 0, b'\x7fELF\x01\x02\x01' + bytes(9), 1, 8, 1, 0, 0, start,
                     0, 52, 0, 0, 40, len(headers), len(headers) - 1)
    return bytes(data)


def whole_object():
    """One .rodata: float, alignment, double, three-entry table, eight-byte string, object padding."""
    text = [LUI_AT, lwc1(0), LUI_AT, ldc1(8), LUI_AT, NOP, lw_t7(0x10), JR_T7, NOP,
            LUI_A0, addiu_a0(0x20), NOP, NOP, NOP, NOP, NOP]
    rodata = (struct.pack('>f', 1.5) + bytes(4) + struct.pack('>d', 2.5)
              + struct.pack('>3I', 0x30, 0x34, 0x30) + bytes(4) + b'hello\0\0\0' + bytes(8))
    symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), ('func_15001000', 0, 0x40, 0x12, '.text')]
    relocations = {'.text': [(0, 5, 2), (4, 6, 2), (8, 5, 2), (12, 6, 2), (16, 5, 2), (24, 6, 2),
                             (36, 5, 2), (40, 6, 2)],
                   '.rodata': [(0x10, 2, 1), (0x14, 2, 1), (0x18, 2, 1)]}
    return elf([('.text', struct.pack(f'>{len(text)}I', *text), 6), ('.rodata', rodata, 2)], symbols, relocations)


WHOLE_BASES = {'.text': TEXT_BASE, '.rodata': RODATA_BASE}
WHOLE_EXTENTS = {'.rodata': 0x28}
WHOLE = game.Layout.placed(WHOLE_BASES, WHOLE_EXTENTS)


def whole_image():
    linked = (struct.pack('>f', 1.5) + bytes(4) + struct.pack('>d', 2.5)
              + struct.pack('>3I', TEXT_BASE + 0x30, TEXT_BASE + 0x34, TEXT_BASE + 0x30) + bytes(4) + b'hello\0\0\0')
    return bytes(RODATA_BASE - IMAGE_BASE) + linked + bytes(64)


def split_object():
    """A reviewed split: a two-float pool and a two-entry table behind linker-defined bases."""
    text = [LUI_AT, lwc1(0), lwc1(4), LUI_AT, NOP, lw_t7(0x10), JR_T7, NOP, NOP, NOP, NOP, NOP]
    symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'),
               ('__game_rodata_test_0_base', 0, 0, 0x10, ''), ('__game_rodata_test_10_base', 0, 0, 0x10, '')]
    relocations = {'.text': [(0, 5, 3), (4, 6, 3), (8, 6, 3), (12, 5, 4), (20, 6, 4)],
                   '.rodata.test_10': [(0, 2, 1), (4, 2, 1)]}
    return elf([('.text', struct.pack(f'>{len(text)}I', *text), 6), ('.rodata', b'', 2),
                ('.rodata.test_0', struct.pack('>2f', 0.25, 0.5), 2),
                ('.rodata.test_10', struct.pack('>2I', 0x20, 0x28), 2)], symbols, relocations)


SPLIT_BASES = {'.text': TEXT_BASE, '.rodata.test_0': RODATA_BASE, '.rodata.test_10': RODATA_BASE + 0x40}
SPLIT_EXTENTS = {'.rodata.test_0': 8, '.rodata.test_10': 8}
SPLIT = game.Layout.placed(SPLIT_BASES, SPLIT_EXTENTS)


def split_image():
    image = bytearray(RODATA_BASE - IMAGE_BASE + 0x80)
    struct.pack_into('>2f', image, RODATA_BASE - IMAGE_BASE, 0.25, 0.5)
    struct.pack_into('>2I', image, RODATA_BASE - IMAGE_BASE + 0x40, TEXT_BASE + 0x20, TEXT_BASE + 0x28)
    return bytes(image)


class WholeSectionTests(unittest.TestCase):
    def setUp(self):
        self.raw = whole_object()

    def test_names_and_extents_come_from_the_candidate_and_its_placement(self):
        with patch.object(builtins, 'open', side_effect=AssertionError('file access')), \
                patch.object(subprocess, 'run', side_effect=AssertionError('subprocess access')):
            result, proof = game.canonicalize(self.raw, WHOLE)
        self.assertEqual([(s['kind'], s['offset'], s['size'], s['name']) for s in proof['symbols']],
                         [('float', 0, 8, 'D_800A0100'), ('double', 8, 8, 'D_800A0108'),
                          ('jump_table', 0x10, 16, 'jtbl_800A0110'), ('object', 0x20, 8, 'D_800A0120')])
        self.assertEqual([s['entries'] for s in proof['symbols']], [0, 0, 3, 0])
        self.assertEqual(proof['destination_labels'], ['.L15001030', '.L15001034'])
        after = common.Elf(result)
        rodata = after.names.index('.rodata')
        self.assertEqual(after.payload(rodata)[0x10:0x1C], bytes(12))
        targets = [after.symbols[after.relocations[(rodata, at)][1]] for at in (0x10, 0x14, 0x18)]
        self.assertEqual([(s[0], s[1]) for s in targets],
                         [('.L15001030', 0x30), ('.L15001034', 0x34), ('.L15001030', 0x30)])
        before = common.Elf(self.raw)
        text = before.names.index('.text')
        self.assertEqual(after.payload(text), before.payload(text))
        self.assertEqual({k: v for k, v in after.relocations.items() if k[0] == text},
                         {k: v for k, v in before.relocations.items() if k[0] == text})

    def test_verified_copy_reproduces_the_linked_image(self):
        result, _ = game.canonicalize(self.raw, WHOLE)
        proof = game.verify(self.raw, result, WHOLE, whole_image(), IMAGE_BASE)
        self.assertEqual(proof['canonical_words'], 3)
        self.assertEqual([p['bytes'] for p in proof['linked_image_sections']['.rodata']], [0x28])

    def test_verification_rejects_a_different_image_byte_destination_or_storage(self):
        result, _ = game.canonicalize(self.raw, WHOLE)
        image = bytearray(whole_image())
        image[RODATA_BASE - IMAGE_BASE + 0x21] ^= 1
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(self.raw, result, WHOLE, bytes(image), IMAGE_BASE)
        image = bytearray(whole_image())
        struct.pack_into('>I', image, RODATA_BASE - IMAGE_BASE + 0x14, TEXT_BASE + 0x38)
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(self.raw, result, WHOLE, bytes(image), IMAGE_BASE)
        obj = common.Elf(result)
        for section, offset in (('.text', 4), ('.rodata', 0), ('.rodata', 0x10)):
            changed = bytearray(result)
            changed[obj.headers[obj.names.index(section)][4] + offset + 3] ^= 1
            with self.subTest(section=section, offset=offset), self.assertRaises(common.AnnotationError):
                game.verify(self.raw, bytes(changed), WHOLE, whole_image(), IMAGE_BASE)
        with self.assertRaises(common.AnnotationError):
            game.verify(self.raw, self.raw, WHOLE, whole_image(), IMAGE_BASE)

    def test_unplaced_or_out_of_payload_references_fail_closed(self):
        with self.assertRaisesRegex(common.AnnotationError, 'without a reviewed placement'):
            game.canonicalize(self.raw, game.Layout.placed({'.text': TEXT_BASE}, {}))
        with self.assertRaisesRegex(common.AnnotationError, 'outside the reviewed payload'):
            game.canonicalize(self.raw, game.Layout.placed(WHOLE_BASES, {'.rodata': 0x20}))
        with self.assertRaisesRegex(common.AnnotationError, 'extent/alignment'):
            game.canonicalize(self.raw, game.Layout.placed({'.text': TEXT_BASE, '.rodata': RODATA_BASE + 4}, WHOLE_EXTENTS))

    def test_a_table_entry_that_is_not_a_code_pointer_ends_the_table(self):
        obj = common.Elf(self.raw)
        relocation = next(i for i, h in enumerate(obj.headers) if h[1] == 9 and obj.names[h[7]] == '.rodata')
        data = bytearray(self.raw)
        # Retarget the third entry at the string in the read-only section itself.
        struct.pack_into('>I', data, obj.headers[relocation][4] + 16 + 4, 2 << 8 | 2)
        struct.pack_into('>I', data, obj.headers[obj.names.index('.rodata')][4] + 0x18, 0x20)
        symbols = game.discover(bytes(data), WHOLE)
        self.assertEqual([(s.kind, s.offset, s.size, s.entries) for s in symbols if s.kind == 'jump_table'],
                         [('jump_table', 0x10, 16, 2)])

    def test_source_named_objects_keep_their_symbols(self):
        obj = common.Elf(self.raw)
        named = common.add_labels(self.raw, [('D_800A0120', 0x20, 8, 0x11, 0, obj.names.index('.rodata'))])
        symbols = game.discover(named, WHOLE)
        self.assertEqual([s.name for s in symbols], ['D_800A0100', 'D_800A0108', 'jtbl_800A0110'])
        result, _ = game.canonicalize(named, WHOLE)
        game.verify(named, result, WHOLE, whole_image(), IMAGE_BASE)

    def test_own_constant_still_declared_extern_is_defined_in_place(self):
        # IDO records `extern f32 D_800A0100;` as an undefined global even when
        # the unit's own literal pool holds that address.
        obj = common.Elf(self.raw)
        declared = common.add_labels(self.raw, [('D_800A0100', 0, 4, 0x11, 0, 0), ('D_800C0000', 0, 4, 0x11, 0, 0)])
        result, proof = game.canonicalize(declared, WHOLE)
        self.assertEqual(proof['defined_externs'], ['D_800A0100'])
        after = common.Elf(result)
        rodata = after.names.index('.rodata')
        self.assertEqual([s for s in after.symbols if s[0] == 'D_800A0100'], [('D_800A0100', 0, 8, 0x11, 0, rodata)])
        self.assertEqual([s for s in after.symbols if s[0] == 'D_800C0000'], [('D_800C0000', 0, 4, 0x11, 0, 0)])
        game.verify(declared, result, WHOLE, whole_image(), IMAGE_BASE)
        defined = common.add_labels(self.raw, [('D_800A0100', 0x40, 4, 0x11, 0, obj.names.index('.text'))])
        with self.assertRaisesRegex(common.AnnotationError, 'name collision'):
            game.canonicalize(defined, WHOLE)

    def test_main_alias_bias_is_removed_from_table_destinations(self):
        obj = common.Elf(self.raw)
        data = bytearray(self.raw)
        at = obj.headers[obj.names.index('.rodata')][4]
        for offset, destination in ((0x10, 0x30), (0x14, 0x34), (0x18, 0x30)):
            struct.pack_into('>I', data, at + offset, 0x90000000 + destination)
        layout = game.Layout.placed({'.text': 0x10001000, '.rodata': 0x80020100}, {'.rodata': 0x28},
                                    code_bias=0x90000000)
        result, proof = game.canonicalize(bytes(data), layout)
        self.assertEqual(proof['destination_labels'], ['.L10001030', '.L10001034'])
        image = bytearray(0x20200)
        image[0x20100:0x20128] = (struct.pack('>f', 1.5) + bytes(4) + struct.pack('>d', 2.5)
                                  + struct.pack('>3I', 0x10001030, 0x10001034, 0x10001030) + bytes(4) + b'hello\0\0\0')
        game.verify(bytes(data), result, layout, bytes(image), 0x80000000)
        with self.assertRaises(common.AnnotationError):
            game.canonicalize(bytes(data), game.Layout.placed({'.text': 0x10001000, '.rodata': 0x80020100},
                                                              {'.rodata': 0x28}))

    def test_a_copy_is_already_canonical(self):
        result, _ = game.canonicalize(self.raw, WHOLE)
        self.assertEqual(game.canonicalize(result, WHOLE)[0], result)


class StaticDataTests(unittest.TestCase):
    """A function-scope static has no symbol; a file-scope global keeps its own."""
    BASES = {'.text': TEXT_BASE, '.data': 0x80083000}
    EXTENTS = {'.data': 12}
    LAYOUT = game.Layout.placed(BASES, EXTENTS)

    def setUp(self):
        text = [LUI_AT, 32 << 26 | 1 << 21 | 2 << 16 | 0, LUI_AT, lw_t7(8), NOP, NOP]  # lb v0, 0(at); lw t7, 8(at)
        data = struct.pack('>b3xII', 5, 0x1234, 0) + bytes(4)
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083004', 4, 4, 0x11, '.data'),
                   ('func_15002000', 0, 0, 0x10, '')]
        relocations = {'.text': [(0, 5, 2), (4, 6, 2), (8, 5, 2), (12, 6, 2)], '.data': [(8, 2, 4)]}
        self.raw = elf([('.text', struct.pack(f'>{len(text)}I', *text), 6), ('.data', data, 3)], symbols, relocations)
        self.image = bytes(0x3000) + struct.pack('>b3xII', 5, 0x1234, 0x15002000) + bytes(16)

    def static_case(self):
        # An SDK member with `static char digits[]` and a `static` pair: the
        # code addresses .data+0 and .data+20, and no symbol names either.
        text = [LUI_AT, lw_t7(0), LUI_AT, lw_t7(20), NOP, NOP]
        data = b'0123456789abcdef' + bytes(4) + struct.pack('>2I', 7, 9) + bytes(4)
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data')]
        relocations = {'.text': [(0, 5, 2), (4, 6, 2), (8, 5, 2), (12, 6, 2)]}
        raw = elf([('.text', struct.pack(f'>{len(text)}I', *text), 6), ('.data', data, 3)], symbols, relocations)
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 32})
        return raw, data, layout

    def test_unnamed_statics_get_their_address_names(self):
        raw, data, layout = self.static_case()
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual([(s['name'], s['offset'], s['size']) for s in proof['symbols']],
                         [('D_80083000', 0, 20), ('D_80083014', 20, 12)])
        self.assertEqual(common.Elf(result).payload(common.Elf(result).names.index('.data')), data)
        game.verify(raw, result, layout, bytes(0x3000) + data, 0x80080000)

    def test_unnamed_static_with_another_value_in_the_image_fails(self):
        raw, data, layout = self.static_case()
        result, _ = game.canonicalize(raw, layout)
        for at in (0, 15, 24):
            wrong = bytearray(data); wrong[at] ^= 1
            with self.subTest(at=at), self.assertRaises(common.AnnotationError):
                game.verify(raw, result, layout, bytes(0x3000) + bytes(wrong), 0x80080000)

    def test_names_of_an_earlier_step_keep_their_sizes(self):
        # A literal the SDK literal step named with 4 bytes, then 4 zero bytes
        # of padding: the static step must not stretch it to 8.
        text = [NOP, NOP]
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), ('D_80083000', 0, 4, 0x11, '.rodata')]
        raw = elf([('.text', struct.pack('>2I', *text), 6), ('.rodata', struct.pack('>f', 0.5) + bytes(4), 2)],
                  symbols, {})
        sizes = {}
        for keep in (frozenset(), frozenset({'D_80083000'})):
            layout = game.Layout.placed({'.text': TEXT_BASE, '.rodata': 0x80083000}, {'.rodata': 8}, declared=keep)
            result, _ = game.canonicalize(raw, layout)
            sizes[bool(keep)] = [s[2] for s in common.Elf(result).symbols if s[0] == 'D_80083000'][0]
        self.assertEqual(sizes, {False: 8, True: 4})

    def declared_case(self, last_size, declared):
        # Two objects and 12 zero bytes of section padding, as IDO ends a section:
        # `u16 D_80083000[4]`, `u16 D_80083008[8]` (16 bytes), padding to 0x28.
        text = [NOP, NOP]
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 8, 0x11, '.data'),
                   ('D_80083008', 8, last_size, 0x11, '.data')]
        data = struct.pack('>12H', 1, 2, 3, 4, 1, 3, 4, 8, 16, 32, 0, 0) + bytes(12)
        raw = elf([('.text', struct.pack('>2I', *text), 6), ('.data', data, 3)], symbols, {})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 36}, declared=declared)
        result, proof = game.canonicalize(raw, layout)
        sizes = {s[0]: s[2] for s in common.Elf(result).symbols if s[0].startswith('D_')}
        game.verify(raw, result, layout, bytes(0x3000) + data, 0x80080000)
        return sizes, proof.get('padded_symbols', [])

    def test_declared_last_symbol_keeps_the_size_the_object_states(self):
        # The symbol file declares the size: the reference keeps 16 bytes and
        # leaves the padding anonymous, so the copy must not stretch it to 28.
        sizes, padded = self.declared_case(16, frozenset({'D_80083008'}))
        self.assertEqual(sizes, {'D_80083000': 8, 'D_80083008': 16})
        self.assertEqual(padded, [])

    def test_undeclared_last_symbol_reaches_the_padding_as_before(self):
        sizes, padded = self.declared_case(16, frozenset())
        self.assertEqual(sizes, {'D_80083000': 8, 'D_80083008': 28})
        self.assertEqual(padded, ['D_80083008'])
        # A declaration of another symbol changes nothing for this one.
        sizes, padded = self.declared_case(16, frozenset({'D_80083000'}))
        self.assertEqual(sizes['D_80083008'], 28)

    def test_declared_symbol_of_another_size_is_not_adjusted(self):
        # The object states 12 bytes where 16 are declared: the copy keeps
        # 12, so the comparison with the 16-byte reference symbol differs.
        # Stretching would have hidden it.
        sizes, padded = self.declared_case(12, frozenset({'D_80083008'}))
        self.assertEqual(sizes['D_80083008'], 12)
        self.assertEqual(padded, [])

    def test_named_object_reaches_over_zero_alignment_padding_only(self):
        # `u8 D_80083004 = 0x12;` in a 4-byte slot, then a relocated word.
        text = [NOP, NOP]
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 1, 0x11, '.data'),
                   ('D_80083004', 4, 2, 0x11, '.data'), ('D_80083008', 8, 4, 0x11, '.data'), ('ext', 0, 0, 0x10, '')]
        data = bytes([9, 0, 0, 0, 1, 2, 7, 0]) + bytes(8)
        raw = elf([('.text', struct.pack('>2I', *text), 6), ('.data', data, 3)], symbols, {'.data': [(8, 2, 6)]})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 12})
        result, proof = game.canonicalize(raw, layout)
        # The second object is followed by a nonzero byte: its size is kept.
        self.assertEqual(proof['padded_symbols'], ['D_80083000'])
        after = common.Elf(result)
        self.assertEqual([(s[0], s[1], s[2]) for s in after.symbols if s[0].startswith('D_')],
                         [('D_80083000', 0, 4), ('D_80083004', 4, 2), ('D_80083008', 8, 4)])
        image = bytes(0x3000) + data[:8] + struct.pack('>I', 0x80200000) + bytes(8)
        game.verify(raw, result, layout, image, 0x80080000)
        self.assertEqual(game.canonicalize(result, layout)[0], result)
        changed = bytearray(result)
        table = after.headers[after.symtab][4]
        struct.pack_into('>I', changed, table + 3 * 16 + 8, 3)
        with self.assertRaises(common.AnnotationError):
            game.verify(raw, bytes(changed), layout, image, 0x80080000)

    def test_pointer_into_a_named_table_is_respelled_as_the_object_there(self):
        # s32 rows[2][2] = {...}; s32 *table[] = { rows[0], rows[1], &other };
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 16, 0x11, '.data'),
                   ('D_80083010', 16, 12, 0x11, '.data'), ('other', 0, 0, 0x10, '')]
        data = struct.pack('>4I', 1, 2, 3, 4) + struct.pack('>3I', 0, 8, 4)
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.data', data, 3)], symbols,
                  {'.data': [(16, 2, 3), (20, 2, 3), (24, 2, 5)]})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 28})
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual([(s['offset'], s['size'], s['name']) for s in proof['symbols']], [(8, 8, 'D_80083008')])
        self.assertEqual(proof['canonical_pointer_words'], 1)
        after = common.Elf(result)
        data_index = after.names.index('.data')
        self.assertEqual([(s[0], s[1], s[2]) for s in after.symbols if s[0].startswith('D_')],
                         [('D_80083000', 0, 8), ('D_80083010', 16, 12), ('D_80083008', 8, 8)])
        targets = [(after.symbols[after.relocations[(data_index, at)][1]][0], after.word(data_index, at))
                   for at in (16, 20, 24)]
        self.assertEqual(targets, [('D_80083000', 0), ('D_80083008', 0), ('other', 4)])
        image = bytes(0x3000) + struct.pack('>4I', 1, 2, 3, 4) + struct.pack('>3I', 0x80083000, 0x80083008, 0x80200004)
        game.verify(raw, result, layout, image + bytes(8), 0x80080000)
        wrong = bytearray(result)
        struct.pack_into('>I', wrong, after.headers[data_index][4] + 20, 4)
        with self.assertRaises(common.AnnotationError):
            game.verify(raw, bytes(wrong), layout, image + bytes(8), 0x80080000)

    def test_pointer_to_an_unnamed_object_is_respelled_as_the_object_there(self):
        # char *names[] = { "ab", "cd" }; the literals have no symbol, only `.rodata + offset`.
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('', 0, 0, 3, '.rodata'),
                   ('D_80083000', 0, 8, 0x11, '.data')]
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.data', struct.pack('>2I', 0, 4), 3),
                   ('.rodata', b'ab\0\0cd\0\0', 2)], symbols, {'.data': [(0, 2, 3), (4, 2, 3)]})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000, '.rodata': 0x80090000},
                                    {'.data': 8, '.rodata': 8})
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual([(s['section'], s['offset'], s['name']) for s in proof['symbols']],
                         [('.rodata', 0, 'D_80090000'), ('.rodata', 4, 'D_80090004')])
        self.assertEqual(proof['canonical_pointer_words'], 2)
        after = common.Elf(result)
        data_index = after.names.index('.data')
        targets = [(after.symbols[after.relocations[(data_index, at)][1]][0], after.word(data_index, at))
                   for at in (0, 4)]
        self.assertEqual(targets, [('D_80090000', 0), ('D_80090004', 0)])
        image = (bytes(0x3000) + struct.pack('>2I', 0x80090000, 0x80090004) + bytes(0x10000 - 0x3008)
                 + b'ab\0\0cd\0\0')
        game.verify(raw, result, layout, image, 0x80080000)
        wrong = bytearray(result)
        struct.pack_into('>I', wrong, after.headers[data_index][4] + 4, 4)
        with self.assertRaisesRegex(common.AnnotationError, 'destination changed'):
            game.verify(raw, bytes(wrong), layout, image, 0x80080000)
        # The second word named as the first string: the copy no longer keeps the candidate's destination.
        retargeted = bytearray(result)
        relocations = next(h for h in after.headers if h[1] == 9 and h[7] == data_index)
        first = struct.unpack_from('>I', result, relocations[4] + 4)[0]
        struct.pack_into('>I', retargeted, relocations[4] + 12, first)
        with self.assertRaisesRegex(common.AnnotationError, 'destination changed'):
            game.verify(raw, bytes(retargeted), layout, image, 0x80080000)
        # A linked image whose second pointer reaches the first string disagrees with the copy.
        other = bytearray(image)
        struct.pack_into('>I', other, 0x3004, 0x80090000)
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, layout, bytes(other), 0x80080000)

    def test_extern_plus_offset_pointer_is_respelled_by_its_address(self):
        # Record *table[] = { &D_800A74D8[0], &D_800A74D8[1] }; with 0x50-byte records in another section.
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 8, 0x11, '.data'),
                   ('D_800A74D8', 0, 0, 0x10, '')]
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.data', struct.pack('>2I', 0, 0x50), 3)], symbols,
                  {'.data': [(0, 2, 4), (4, 2, 4)]})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 8})
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual(proof['canonical_pointer_words'], 1)
        after = common.Elf(result)
        data_index = after.names.index('.data')
        self.assertEqual([(after.symbols[after.relocations[(data_index, at)][1]], after.word(data_index, at))
                          for at in (0, 4)],
                         [(('D_800A74D8', 0, 0, 0x10, 0, 0), 0), (('D_800A7528', 0, 0, 0x10, 0, 0), 0)])
        image = bytes(0x3000) + struct.pack('>2I', 0x800A74D8, 0x800A7528) + bytes(8)
        game.verify(raw, result, layout, image, 0x80080000)
        self.assertEqual(game.canonicalize(result, layout)[0], result)
        other = bytes(0x3000) + struct.pack('>2I', 0x800A74D8, 0x800A752C) + bytes(8)
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, layout, other, 0x80080000)

    RECORDS = 0x800A74D8  # 19 records of 0x50 bytes in a data-only file: 0x5F0 bytes

    def extern_table(self, addends, declared=None, symbol=4):
        # Record *table[] = { &D_800A74D8[0], &D_800A74D8[1], ... }; every word relocates
        # against the undefined extern with the element offset as its in-place addend.
        count = len(addends)
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 4 * count, 0x11, '.data'),
                   ('D_800A74D8', 0, 0, 0x10, ''), ('D_800B0000', 0, 0, 0x10, '')]
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.data', struct.pack(f'>{count}I', *addends), 3)],
                  symbols, {'.data': [(4 * at, 2, symbol) for at in range(count)]})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 4 * count},
                                    declared_extents=declared)
        return raw, layout

    def targets(self, data, count):
        obj = common.Elf(data)
        index = obj.names.index('.data')
        return [(obj.symbols[obj.relocations[(index, 4 * at)][1]][0], obj.word(index, 4 * at)) for at in range(count)]

    @staticmethod
    def table_image(*words):
        return bytes(0x3000) + struct.pack(f'>{len(words)}I', *words) + bytes(8)

    def test_extern_offset_inside_a_declared_extent_keeps_its_spelling_and_verifies(self):
        # config/symbols/game-us.txt: `D_800A74D8 = 0x800A74D8; // size:0x5F0`. The reference
        # then writes `.word D_800A74D8 + 0x50`, so the copy must not respell the word.
        raw, layout = self.extern_table((0, 0x50, 0x5A0), {'D_800A74D8': (self.RECORDS, 0x5F0)})
        with patch.object(builtins, 'open', side_effect=AssertionError('file access')):
            result, _ = game.canonicalize(raw, layout)
        self.assertEqual(self.targets(result, 3),
                         [('D_800A74D8', 0), ('D_800A74D8', 0x50), ('D_800A74D8', 0x5A0)])
        self.assertEqual(result, raw)
        proof = game.verify(raw, result, layout,
                            self.table_image(self.RECORDS, self.RECORDS + 0x50, self.RECORDS + 0x5A0), 0x80080000)
        self.assertEqual((proof['declared_extent_words'], proof['canonical_words']), (2, 0))

    def test_extern_offset_without_a_containing_declared_extent_is_respelled_as_before(self):
        image = self.table_image(self.RECORDS, self.RECORDS + 0x50)
        cases = {'no declaration': None,
                 'size ends at the destination': {'D_800A74D8': (self.RECORDS, 0x50)},
                 'size ends before the destination': {'D_800A74D8': (self.RECORDS, 0x4C)},
                 'another symbol is declared': {'D_800B0000': (0x800B0000, 0x5F0)},
                 'declared at another address': {'D_800A74D8': (self.RECORDS - 0x10, 0x5F0)},
                 'a nearer declared symbol': {'D_800A74D8': (self.RECORDS, 0x5F0),
                                              'D_800A7500': (0x800A7500, 0x100)}}
        for name, declared in cases.items():
            with self.subTest(name):
                raw, layout = self.extern_table((0, 0x50), declared)
                result, proof = game.canonicalize(raw, layout)
                self.assertEqual(self.targets(result, 2), [('D_800A74D8', 0), ('D_800A7528', 0)])
                self.assertEqual(proof['canonical_pointer_words'], 1)
                verified = game.verify(raw, result, layout, image, 0x80080000)
                self.assertEqual((verified['declared_extent_words'], verified['canonical_words']), (0, 1))

    def test_another_declared_symbol_at_the_destination_takes_the_word(self):
        # The disassembly names a word by the nearest symbol at or below its value, so a symbol
        # declared exactly at the destination is the word's name, not `D_800A74D8 + 0x50`.
        image = self.table_image(self.RECORDS, self.RECORDS + 0x50)
        at = {'D_800A74D8': (self.RECORDS, 0x5F0), 'D_800A7528': (self.RECORDS + 0x50, 0x50)}
        raw, layout = self.extern_table((0, 0x50), at)
        self.assertFalse(layout.within_declared('D_800A74D8', self.RECORDS, self.RECORDS + 0x50))
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual(self.targets(result, 2), [('D_800A74D8', 0), ('D_800A7528', 0)])
        self.assertEqual(proof['canonical_pointer_words'], 1)
        verified = game.verify(raw, result, layout, image, 0x80080000)
        self.assertEqual((verified['declared_extent_words'], verified['canonical_words']), (0, 1))
        # One word further on, the other symbol starts past the destination and the word is kept.
        after = {'D_800A74D8': (self.RECORDS, 0x5F0), 'D_800A752C': (self.RECORDS + 0x54, 0x50)}
        raw, layout = self.extern_table((0, 0x50), after)
        self.assertTrue(layout.within_declared('D_800A74D8', self.RECORDS, self.RECORDS + 0x50))
        result, _ = game.canonicalize(raw, layout)
        self.assertEqual(self.targets(result, 2), [('D_800A74D8', 0), ('D_800A74D8', 0x50)])
        self.assertEqual(game.verify(raw, result, layout, image, 0x80080000)['declared_extent_words'], 1)
        # A second name declared at the extern's own address does not take its words.
        alias = {'D_800A74D8': (self.RECORDS, 0x5F0), 'other_name': (self.RECORDS, 0x5F0)}
        self.assertTrue(game.Layout({}, declared_extents=alias).within_declared(
            'D_800A74D8', self.RECORDS, self.RECORDS + 0x50))

    def test_kept_extern_offset_that_points_elsewhere_than_the_image_fails(self):
        declared = {'D_800A74D8': (self.RECORDS, 0x5F0), 'D_800B0000': (0x800B0000, 0x5F0)}
        raw, layout = self.extern_table((0, 0x50), declared)
        result, _ = game.canonicalize(raw, layout)
        self.assertEqual(self.targets(result, 2), [('D_800A74D8', 0), ('D_800A74D8', 0x50)])
        game.verify(raw, result, layout, self.table_image(self.RECORDS, self.RECORDS + 0x50), 0x80080000)
        # The image holds another element of the same array (the addend is wrong) ...
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, layout, self.table_image(self.RECORDS, self.RECORDS + 0xA0), 0x80080000)
        # ... or the same offset into another object (the symbol is wrong).
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, layout, self.table_image(self.RECORDS, 0x800B0050), 0x80080000)
        # The candidate itself names the other object where the image holds the records.
        other, layout = self.extern_table((0x50, 0x50), declared, symbol=5)
        kept, _ = game.canonicalize(other, layout)
        self.assertEqual(self.targets(kept, 2), [('D_800B0000', 0x50), ('D_800B0000', 0x50)])
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(other, kept, layout,
                        self.table_image(self.RECORDS + 0x50, self.RECORDS + 0x50), 0x80080000)
        # A kept word whose addend the copy changed is no longer the candidate's.
        changed = bytearray(result)
        obj = common.Elf(result)
        struct.pack_into('>I', changed, obj.headers[obj.names.index('.data')][4] + 4, 0xA0)
        with self.assertRaises(common.AnnotationError):
            game.verify(raw, bytes(changed), layout, self.table_image(self.RECORDS, self.RECORDS + 0xA0), 0x80080000)

    def test_destination_outside_the_declared_extent_is_not_kept(self):
        # The last element is kept; the address after the array and the one after that are
        # not `D_800A74D8 + offset` in the reference, whatever the extern is called here.
        raw, layout = self.extern_table((0x5A0, 0x5F0, 0x5F4), {'D_800A74D8': (self.RECORDS, 0x5F0)})
        result, proof = game.canonicalize(raw, layout)
        self.assertEqual(self.targets(result, 3),
                         [('D_800A74D8', 0x5A0), ('D_800A7AC8', 0), ('D_800A7ACC', 0)])
        self.assertEqual(proof['canonical_pointer_words'], 2)
        image = (self.RECORDS + 0x5A0, self.RECORDS + 0x5F0, self.RECORDS + 0x5F4)
        verified = game.verify(raw, result, layout, self.table_image(*image), 0x80080000)
        self.assertEqual((verified['declared_extent_words'], verified['canonical_words']), (1, 2))
        self.assertEqual(game.canonicalize(result, layout)[0], result)
        for at in range(3):
            wrong = list(image)
            wrong[at] += 4
            with self.subTest(at=at), self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
                game.verify(raw, result, layout, self.table_image(*wrong), 0x80080000)

    def test_recorded_size_that_overruns_the_next_object_is_cut_back(self):
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'), ('D_80083000', 0, 224, 0x11, '.data'),
                   ('D_80083004', 4, 4, 0x11, '.data')]
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.data', bytes(16), 3)], symbols, {})
        layout = game.Layout.placed({'.text': TEXT_BASE, '.data': 0x80083000}, {'.data': 8})
        result, _ = game.canonicalize(raw, layout)
        after = common.Elf(result)
        self.assertEqual([(s[0], s[1], s[2]) for s in after.symbols if s[0].startswith('D_')],
                         [('D_80083000', 0, 4), ('D_80083004', 4, 4)])
        game.verify(raw, result, layout, bytes(0x3000 + 16), 0x80080000)

    def test_static_is_named_up_to_the_next_object_and_pointers_are_untouched(self):
        result, proof = game.canonicalize(self.raw, self.LAYOUT)
        self.assertEqual([(s['section'], s['kind'], s['offset'], s['size'], s['name']) for s in proof['symbols']],
                         [('.data', 'object', 0, 4, 'D_80083000'), ('.data', 'object', 8, 4, 'D_80083008')])
        self.assertEqual(proof['destination_labels'], [])
        before, after = common.Elf(self.raw), common.Elf(result)
        self.assertEqual(after.relocations, before.relocations)
        linked = game.verify(self.raw, result, self.LAYOUT, self.image, 0x80080000)
        self.assertEqual([p['bytes'] for p in linked['linked_image_sections']['.data']], [12])


ASSEMBLED_DATA_BASE = 0x800A0100
ASSEMBLED_ENTRIES = (0x10, 0x18, 0x10, 0, 0x20, 0x24, 0, 0x28)  # in-place addends; the fourth is `.word 0`
ASSEMBLED_LINKED = (TEXT_BASE + 0x10, TEXT_BASE + 0x18, TEXT_BASE + 0x10, 0, TEXT_BASE + 0x20, TEXT_BASE + 0x24,
                    0x15000500, TEXT_BASE + 0x28)


def assembled_object(entries=ASSEMBLED_ENTRIES,
                     labels=('jtbl_800A0100_game', 'jtbl_800A010C_game', 'D_800A0118'), extra=(),
                     offsets=(0, 0xC, 0x18), padding=0, sections=(), relocated=None):
    """Three tables of labels inside a routine, as GNU as assembles a maintained file.

    `.word .Llabel` is R_MIPS_32 against the .text section symbol with the
    label's offset in place; a global label has no size without `.size`. Two
    routines (0x30 and 0xC bytes of a 0x40-byte .text), 0x20 bytes of tables
    and 4 of section padding; the seventh word is another unit's function.
    ``offsets`` are the three labels' places, ``padding`` the word after the
    tables, ``sections`` further sections and ``relocated`` further
    relocations by section name.
    """
    text = [LUI_AT, lw_t7(0), JR_T7, NOP] + [NOP] * 12
    data = struct.pack('>9I', *entries, padding)
    symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.data'),
               ('func_15001000', 0, 0x30, 0x12, '.text'), ('func_15001030', 0x30, 0xC, 0x12, '.text'),
               (labels[0], offsets[0], 0, 0x10, '.data'), (labels[1], offsets[1], 0, 0x10, '.data'),
               (labels[2], offsets[2], 0, 0x10, '.data'), ('func_15000500', 0, 0, 0x10, ''), *extra]
    relocations = {'.text': [(0, 5, 5), (4, 6, 5)],
                   '.data': [(0, 2, 1), (4, 2, 1), (8, 2, 1), (0x10, 2, 1), (0x14, 2, 1), (0x18, 2, 8), (0x1C, 2, 1)]}
    for name, items in (relocated or {}).items():
        relocations.setdefault(name, []).extend(items)
    return elf([('.text', struct.pack(f'>{len(text)}I', *text), 6), ('.data', data, 3), *sections],
               symbols, relocations)


def assembled_image(words=ASSEMBLED_LINKED):
    """The linked data image from IMAGE_BASE with the tables at ASSEMBLED_DATA_BASE."""
    return bytes(ASSEMBLED_DATA_BASE - IMAGE_BASE) + struct.pack('>8I', *words) + bytes(32)


class AssembledTableTests(unittest.TestCase):
    """An object assembled from a maintained file: named tables of labels inside its routine."""
    DATA_BASE = ASSEMBLED_DATA_BASE
    # Two registered functions tile .text; the tables are the placed 0x20 bytes of a 0x24-byte .data.
    LAYOUT = game.Layout({'.text': [(0, 0x30, TEXT_BASE), (0x30, 0x10, TEXT_BASE + 0x30)],
                          '.data': [(0, 0x20, DATA_BASE)]}, assembled=True)
    ENTRIES, LINKED = ASSEMBLED_ENTRIES, ASSEMBLED_LINKED

    def assembled(self, entries=ENTRIES, **fields):
        return assembled_object(entries, **fields)

    def image(self, words=LINKED):
        return assembled_image(words)

    @staticmethod
    def entries(data):
        obj = common.Elf(data)
        index = obj.names.index('.data')
        return [(obj.symbols[obj.relocations[(index, at)][1]][0], obj.symbols[obj.relocations[(index, at)][1]][5],
                 obj.word(index, at)) for at in (0, 4, 8, 0x10, 0x14, 0x18, 0x1C)]

    def test_tables_get_the_reference_names_extents_and_code_names(self):
        raw = self.assembled()
        with patch.object(builtins, 'open', side_effect=AssertionError('file access')), \
                patch.object(subprocess, 'run', side_effect=AssertionError('subprocess access')):
            result, proof = game.canonicalize(raw, self.LAYOUT)
        before, after = common.Elf(raw), common.Elf(result)
        data = after.names.index('.data')
        # Names without the code disassembly's suffix; each label reaches the next one or the payload end.
        self.assertEqual([(s[0], s[1], s[2], s[3]) for s in after.symbols if s[5] == data and s[0]],
                         [('jtbl_800A0100', 0, 0xC, 0x10), ('jtbl_800A010C', 0xC, 0xC, 0x10),
                          ('D_800A0118', 0x18, 8, 0x10)])
        self.assertFalse([s[0] for s in after.symbols if s[0].endswith('_game')])
        self.assertEqual(proof['renamed_tables'], {'jtbl_800A0100_game': 'jtbl_800A0100',
                                                   'jtbl_800A010C_game': 'jtbl_800A010C'})
        self.assertEqual(proof['sized_labels'], ['D_800A0118', 'jtbl_800A0100', 'jtbl_800A010C'])
        self.assertEqual((proof['canonical_code_words'], proof['symbols'], proof['padded_symbols']), (6, [], []))
        # Each entry names the linked address of its offset, undefined and with a zero addend;
        # the pointer to another unit's function is the object's own relocation, untouched.
        self.assertEqual(self.entries(result),
                         [('func_15001010', 0, 0), ('func_15001018', 0, 0), ('func_15001010', 0, 0),
                          ('func_15001020', 0, 0), ('func_15001024', 0, 0), ('func_15000500', 0, 0),
                          ('func_15001028', 0, 0)])
        self.assertEqual(after.payload(data), bytes(0x24))
        self.assertEqual([s for s in after.symbols if s[0] == 'func_15001010'], [('func_15001010', 0, 0, 0x10, 0, 0)])
        # The code, its relocations and every symbol's place are as assembled.
        text = before.names.index('.text')
        self.assertEqual(after.payload(text), before.payload(text))
        self.assertEqual({k: v for k, v in after.relocations.items() if k[0] == text},
                         {k: v for k, v in before.relocations.items() if k[0] == text})
        self.assertEqual([s[1:] for s in after.symbols[:len(before.symbols)] if s[5] != data],
                         [s[1:] for s in before.symbols if s[5] != data])
        verified = game.verify(raw, result, self.LAYOUT, self.image(), IMAGE_BASE)
        self.assertEqual((verified['code_words'], verified['canonical_words']), (6, 6))
        self.assertEqual([(p['address'], p['bytes']) for p in verified['linked_image_sections']['.data']],
                         [(self.DATA_BASE, 0x20)])
        self.assertEqual(game.canonicalize(result, self.LAYOUT)[0], result)

    def test_a_compiled_objects_layout_does_none_of_this(self):
        # Without `assembled` the same object is left exactly as it is: the rules are opt-in.
        raw = self.assembled()
        plain = game.Layout(self.LAYOUT.pieces)
        self.assertEqual(game.canonicalize(raw, plain)[0], raw)
        self.assertEqual((game.code_words(common.Elf(raw), plain), game.table_renames(common.Elf(raw), plain, set()),
                          game.label_extents(common.Elf(raw), [], plain)), ({}, {}, {}))

    def test_a_table_word_at_another_label_than_the_image_fails(self):
        raw = self.assembled()
        result, _ = game.canonicalize(raw, self.LAYOUT)
        # The ROM-checked image holds another label of the routine in the second entry ...
        other = list(self.LINKED)
        other[1] = TEXT_BASE + 0x1C
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, self.LAYOUT, self.image(other), IMAGE_BASE)
        # ... or the candidate's entry addresses another label than the image's.
        for at, addend in ((1, 0x1C), (4, 0x24), (7, 0x2C)):
            entries = list(self.ENTRIES)
            entries[at] = addend
            wrong = self.assembled(entries)
            copy, _ = game.canonicalize(wrong, self.LAYOUT)
            with self.subTest(at=at), self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
                game.verify(wrong, copy, self.LAYOUT, self.image(), IMAGE_BASE)
        # A linked base that is off by one instruction names every entry wrongly.
        shifted = game.Layout({'.text': [(0, 0x40, TEXT_BASE + 4)], '.data': self.LAYOUT.pieces['.data']},
                              assembled=True)
        copy, _ = game.canonicalize(raw, shifted)
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, copy, shifted, self.image(), IMAGE_BASE)
        # The plain word and the other unit's function are compared with the image as well.
        for at in (3, 6):
            other = list(self.LINKED)
            other[at] ^= 4
            with self.subTest(image=at), self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
                game.verify(raw, result, self.LAYOUT, self.image(other), IMAGE_BASE)

    def test_a_copy_that_names_another_destination_than_the_candidate_is_refused(self):
        raw = self.assembled()
        result, _ = game.canonicalize(raw, self.LAYOUT)
        obj = common.Elf(result)
        data = obj.names.index('.data')
        relocations = next(h for h in obj.headers if h[1] == 9 and h[7] == data)
        # The second entry renamed as the first one's destination, with an image that agrees with the new name.
        retargeted = bytearray(result)
        first = struct.unpack_from('>I', result, relocations[4] + 4)[0]
        struct.pack_into('>I', retargeted, relocations[4] + 12, first)
        agreeing = list(self.LINKED)
        agreeing[1] = agreeing[0]
        with self.assertRaisesRegex(common.AnnotationError, 'code pointer changed'):
            game.verify(raw, bytes(retargeted), self.LAYOUT, self.image(agreeing), IMAGE_BASE)
        # A nonzero addend left under the new name.
        offset = bytearray(result)
        struct.pack_into('>I', offset, obj.headers[data][4] + 4, 4)
        with self.assertRaisesRegex(common.AnnotationError, 'code pointer changed'):
            game.verify(raw, bytes(offset), self.LAYOUT, self.image(), IMAGE_BASE)
        # A label given another extent or another name than the derived one.
        table = obj.headers[obj.symtab][4]
        index = next(i for i, s in enumerate(obj.symbols) if s[0] == 'jtbl_800A010C')
        for field, value in ((8, 8), (4, 0x10)):
            changed = bytearray(result)
            struct.pack_into('>I', changed, table + index * 16 + field, value)
            with self.subTest(field=field), self.assertRaisesRegex(common.AnnotationError, 'structure or symbols'):
                game.verify(raw, bytes(changed), self.LAYOUT, self.image(), IMAGE_BASE)
        with self.assertRaisesRegex(common.AnnotationError, 'structure or symbols'):
            game.verify(raw, result.replace(b'jtbl_800A010C\0', b'jtbl_800A010D\0'), self.LAYOUT, self.image(),
                        IMAGE_BASE)
        # The raw object is not its own copy.
        with self.assertRaises(common.AnnotationError):
            game.verify(raw, raw, self.LAYOUT, self.image(), IMAGE_BASE)

    def test_a_table_word_outside_the_units_linked_code_fails(self):
        cases = {'past the end of the object\'s code': (0x40, self.LAYOUT, 'outside candidate text'),
                 'far outside': (0x15001010, self.LAYOUT, 'outside candidate text'),
                 'not an instruction boundary': (0x12, self.LAYOUT, 'outside candidate text'),
                 # Code of the object that no registered function of the unit covers.
                 'outside the registered functions': (0x34, game.Layout(
                     {'.text': [(0, 0x30, TEXT_BASE)], '.data': self.LAYOUT.pieces['.data']}, assembled=True),
                     'outside the linked code')}
        for name, (addend, layout, message) in cases.items():
            entries = list(self.ENTRIES)
            entries[1] = addend
            with self.subTest(name), self.assertRaisesRegex(common.AnnotationError, message):
                game.canonicalize(self.assembled(entries), layout)

    def test_a_label_that_states_another_address_than_its_own_fails(self):
        # jtbl_800A0110_game at 0x800A010C: the name would not say where the bytes are linked.
        raw = self.assembled(labels=('jtbl_800A0100_game', 'jtbl_800A0110_game', 'D_800A0118'))
        with self.assertRaisesRegex(common.AnnotationError, 'table label is not linked at the address it states'):
            game.canonicalize(raw, self.LAYOUT)
        moved = game.Layout({'.text': self.LAYOUT.pieces['.text'], '.data': [(0, 0x20, self.DATA_BASE + 4)]},
                            assembled=True)
        with self.assertRaisesRegex(common.AnnotationError, 'table label is not linked at the address it states'):
            game.canonicalize(self.assembled(), moved)
        # The new name may not be one the object already uses for something else.
        taken = self.assembled(extra=[('jtbl_800A0100', 0x20, 4, 0x11, '.text')])
        with self.assertRaisesRegex(common.AnnotationError, 'name collision'):
            game.canonicalize(taken, self.LAYOUT)

    def test_an_entry_name_the_object_already_uses_is_reused_or_refused(self):
        # A word that addresses the start of the object's own second routine uses that symbol.
        entries = list(self.ENTRIES)
        entries[7] = 0x30
        raw = self.assembled(entries)
        result, _ = game.canonicalize(raw, self.LAYOUT)
        text = common.Elf(result).names.index('.text')
        self.assertEqual(self.entries(result)[-1], ('func_15001030', text, 0))
        linked = list(self.LINKED)
        linked[7] = TEXT_BASE + 0x30
        game.verify(raw, result, self.LAYOUT, self.image(linked), IMAGE_BASE)
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, self.LAYOUT, self.image(), IMAGE_BASE)
        # An undefined reference to the same name is that name already.
        declared = self.assembled(extra=[('func_15001010', 0, 0, 0x10, '')])
        result, _ = game.canonicalize(declared, self.LAYOUT)
        self.assertEqual(len([s for s in common.Elf(result).symbols if s[0] == 'func_15001010']), 1)
        game.verify(declared, result, self.LAYOUT, self.image(), IMAGE_BASE)
        # The name defined anywhere else in the object would mean two addresses.
        elsewhere = self.assembled(extra=[('func_15001010', 0x14, 0, 0x10, '.text')])
        with self.assertRaisesRegex(common.AnnotationError, 'code pointer name collision'):
            game.canonicalize(elsewhere, self.LAYOUT)

    def test_a_code_word_outside_the_placed_payload_is_left_as_assembled(self):
        # Two more `.word .Lentry`: one in the section padding after the placed 0x20 bytes of
        # .data, one in a .rodata the unit has no placement for. `verify` compares only placed
        # bytes with the image, so a respelled name there would never be checked against it.
        raw = self.assembled(padding=0x14, sections=[('.rodata', struct.pack('>2I', 0x2C, 0), 2)],
                             relocated={'.data': [(0x20, 2, 1)], '.rodata': [(0, 2, 1)]})
        obj = common.Elf(raw)
        data, rodata = obj.names.index('.data'), obj.names.index('.rodata')
        self.assertEqual(sorted(game.code_words(obj, self.LAYOUT)),
                         [(data, at) for at in (0, 4, 8, 0x10, 0x14, 0x1C)])
        result, proof = game.canonicalize(raw, self.LAYOUT)
        after = common.Elf(result)
        self.assertEqual(proof['canonical_code_words'], 6)
        for key, addend in (((data, 0x20), 0x14), ((rodata, 0), 0x2C)):
            with self.subTest(key=key):
                # Still `.text + offset`: the section symbol, with the offset in place.
                self.assertEqual(after.relocations[key], obj.relocations[key])
                self.assertEqual(after.symbols[after.relocations[key][1]], obj.symbols[1])
                self.assertEqual(after.word(*key), addend)
        # No name was made for either destination.
        self.assertFalse([s[0] for s in after.symbols if s[0] in ('func_15001014', 'func_1500102C')])
        self.assertEqual(self.entries(result), self.entries(game.canonicalize(self.assembled(), self.LAYOUT)[0]))
        verified = game.verify(raw, result, self.LAYOUT, self.image(), IMAGE_BASE)
        self.assertEqual((verified['code_words'], set(verified['linked_image_sections'])), (6, {'.data'}))

    def test_another_units_function_with_an_addend_must_be_in_the_image(self):
        # `.word func_15000500 + 8`: the object's own relocation, kept as it is. The image must
        # hold the address in the name plus the addend, not merely whatever word it has there.
        entries = list(self.ENTRIES)
        entries[6] = 8
        raw = self.assembled(entries)
        result, _ = game.canonicalize(raw, self.LAYOUT)
        self.assertEqual(self.entries(result)[5], ('func_15000500', 0, 8))
        with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
            game.verify(raw, result, self.LAYOUT, self.image(), IMAGE_BASE)  # the image holds func_15000500
        linked = list(self.LINKED)
        for value, passes in ((0x15000508, True), (0x15000504, False), (0x1500050C, False), (8, False)):
            linked[6] = value
            with self.subTest(value=hex(value)):
                if passes:
                    game.verify(raw, result, self.LAYOUT, self.image(linked), IMAGE_BASE)
                else:
                    with self.assertRaisesRegex(common.AnnotationError, 'linked GAME data image'):
                        game.verify(raw, result, self.LAYOUT, self.image(linked), IMAGE_BASE)

    def test_a_data_label_that_states_another_address_than_its_own_fails(self):
        # D_800A0118 four bytes on: the bytes, the relocated words and the image are the same,
        # so only the label's own name shows that it does not stand where it says.
        moved = self.assembled(offsets=(0, 0xC, 0x1C))
        with self.assertRaisesRegex(common.AnnotationError, 'data label is not linked at the address it states: '
                                                            'D_800A0118'):
            game.canonicalize(moved, self.LAYOUT)
        # The same label under a name that states another address, in either letter case.
        for name in ('D_800A011C', 'D_800a011c'):
            with self.subTest(name), self.assertRaisesRegex(common.AnnotationError,
                                                            'data label is not linked at the address it states'):
                game.canonicalize(self.assembled(labels=('jtbl_800A0100_game', 'jtbl_800A010C_game', name)),
                                  self.LAYOUT)
        # A placement four bytes off moves every label; with no table label left to refuse, the data label does.
        plain = self.assembled(labels=('D_800A0100', 'D_800A010C', 'D_800A0118'))
        game.verify(plain, game.canonicalize(plain, self.LAYOUT)[0], self.LAYOUT, self.image(), IMAGE_BASE)
        shifted = game.Layout({'.text': self.LAYOUT.pieces['.text'], '.data': [(0, 0x20, self.DATA_BASE + 4)]},
                              assembled=True)
        with self.assertRaisesRegex(common.AnnotationError, 'data label is not linked at the address it states'):
            game.canonicalize(plain, shifted)
        # A label in the section's padding, outside the placed payload, has no linked address to state.
        with self.assertRaisesRegex(common.AnnotationError, 'data label is not linked at the address it states'):
            game.canonicalize(self.assembled(offsets=(0, 0xC, 0x20), labels=(
                'jtbl_800A0100_game', 'jtbl_800A010C_game', 'D_800A0120')), self.LAYOUT)
        # The verifier refuses such an object whatever made the copy.
        with patch.object(game, 'stated_addresses', return_value=[]):
            copy, _ = game.canonicalize(moved, self.LAYOUT)
            game.verify(moved, copy, self.LAYOUT, self.image(), IMAGE_BASE)  # what passed before the check
        with self.assertRaisesRegex(common.AnnotationError, 'data label is not linked at the address it states'):
            game.verify(moved, copy, self.LAYOUT, self.image(), IMAGE_BASE)
        # A compiled object's layout is not held to this: its names are the build's own.
        self.assertEqual(game.stated_addresses(common.Elf(moved), game.Layout(self.LAYOUT.pieces)), [])
        self.assertEqual(game.stated_addresses(common.Elf(self.assembled()), self.LAYOUT), ['D_800A0118'])

    def test_the_table_name_pattern_is_the_code_comparisons_and_costs_no_import(self):
        import linked_aliases
        self.assertEqual((game.GAME_TABLE.pattern, game.GAME_TABLE.flags),
                         (linked_aliases.GAME_TABLE.pattern, linked_aliases.GAME_TABLE.flags))
        # The module stays self-contained: importing it loads neither linked_aliases nor what that loads.
        scripts = str(Path(game.__file__).resolve().parent)
        loaded = subprocess.run(
            [sys.executable, '-c', 'import sys; sys.path.insert(0, sys.argv[1]); import objdiff_game_candidate; '
                                   'print(sorted(set(sys.modules) & {"linked_aliases", "yaml", "compile_c", "layout_check"}))',
             scripts], capture_output=True, text=True, check=True)
        self.assertEqual(loaded.stdout.strip(), '[]')


class DataOnlyTests(unittest.TestCase):
    """A source without code: a pointer table that names the string literals."""

    RAW = elf([('.data', struct.pack('>2I', 0, 4), 3), ('.rodata', b'ab\0\0cd\0\0', 2)],
              [('', 0, 0, 3, '.rodata'), ('D_80083000', 0, 8, 0x11, '.data')],
              {'.data': [(0, 2, 1), (4, 2, 1)]})
    DATA, STRINGS = 0x80083000, 0x80083010

    def layout(self, **more):
        return game.Layout.placed({'.data': self.DATA, '.rodata': self.STRINGS, **more},
                                  {'.data': 8, '.rodata': 8})

    def test_names_the_literals_without_a_code_section(self):
        copy, proof = game.canonicalize(self.RAW, self.layout())
        self.assertEqual([(s['name'], s['size']) for s in proof['symbols']], [('D_80083010', 4), ('D_80083014', 4)])
        image = struct.pack('>2I', self.STRINGS, self.STRINGS + 4) + bytes(8) + b'ab\0\0cd\0\0'
        game.verify(self.RAW, copy, self.layout(), image, self.DATA)
        with self.assertRaises(common.AnnotationError):
            game.verify(self.RAW, copy, self.layout(), image[:4] + bytes(4) + image[8:], self.DATA)

    def test_a_layout_with_code_still_needs_the_section(self):
        with self.assertRaisesRegex(common.AnnotationError, 'no code section'):
            game.canonicalize(self.RAW, self.layout(**{'.text': 0x15000000}))


class PiecewiseLayoutTests(unittest.TestCase):
    """A C-only candidate: unsplit .rodata, text laid out without the assembly functions."""

    def setUp(self):
        self.raw = whole_object()
        # Two registered functions, linked 0x100 bytes apart from the C-only layout;
        # the float/double pool and the table/string are placed 0x200 bytes apart.
        self.layout = game.Layout({'.text': [(0, 0x30, 0x15001000), (0x30, 0x10, 0x15001130)],
                                   '.rodata': [(0, 0x10, 0x800A0100), (0x10, 0x18, 0x800A0300)]})
        image = bytearray(0x400)
        image[0x100:0x110] = struct.pack('>f', 1.5) + bytes(4) + struct.pack('>d', 2.5)
        image[0x300:0x318] = struct.pack('>3I', 0x15001130, 0x15001134, 0x15001130) + bytes(4) + b'hello\0\0\0'
        self.image = bytes(image)

    def test_names_and_labels_follow_each_piece(self):
        result, proof = game.canonicalize(self.raw, self.layout)
        self.assertEqual([(s['offset'], s['size'], s['name']) for s in proof['symbols']],
                         [(0, 8, 'D_800A0100'), (8, 8, 'D_800A0108'), (0x10, 16, 'jtbl_800A0300'),
                          (0x20, 8, 'D_800A0310')])
        self.assertEqual(proof['destination_labels'], ['.L15001130', '.L15001134'])
        linked = game.verify(self.raw, result, self.layout, self.image, IMAGE_BASE)
        self.assertEqual([(p['offset'], p['bytes']) for p in linked['linked_image_sections']['.rodata']],
                         [(0, 0x10), (0x10, 0x18)])

    def test_destination_outside_a_registered_function_fails_closed(self):
        layout = game.Layout({'.text': [(0, 0x30, 0x15001000)], '.rodata': self.layout.pieces['.rodata']})
        with self.assertRaisesRegex(common.AnnotationError, 'outside the linked code'):
            game.canonicalize(self.raw, layout)

    def test_object_may_not_cross_a_piece(self):
        layout = game.Layout({'.text': self.layout.pieces['.text'],
                              '.rodata': [(0, 0xC, 0x800A0100), (0x10, 0x18, 0x800A0300)]})
        with self.assertRaisesRegex(common.AnnotationError, 'outside the reviewed payload|extent/alignment'):
            game.canonicalize(self.raw, layout)

    def test_overlapping_pieces_are_rejected(self):
        with self.assertRaisesRegex(common.AnnotationError, 'overlapping'):
            game.Layout({'.rodata': [(0, 0x10, 0x800A0100), (0x8, 0x10, 0x800A0200)]})


class SplitSectionTests(unittest.TestCase):
    def test_split_bases_address_their_own_sections(self):
        raw = split_object()
        result, proof = game.canonicalize(raw, SPLIT)
        self.assertEqual([(s['section'], s['kind'], s['offset'], s['size'], s['name']) for s in proof['symbols']],
                         [('.rodata.test_0', 'float', 0, 4, 'D_800A0100'),
                          ('.rodata.test_0', 'float', 4, 4, 'D_800A0104'),
                          ('.rodata.test_10', 'jump_table', 0, 8, 'jtbl_800A0140')])
        self.assertEqual(proof['destination_labels'], ['.L15001020', '.L15001028'])
        linked = game.verify(raw, result, SPLIT, split_image(), IMAGE_BASE)
        self.assertEqual(set(linked['linked_image_sections']), {'.rodata.test_0', '.rodata.test_10'})

    def test_alignment_is_judged_at_the_linked_address(self):
        text = [LUI_AT, ldc1(4), NOP, NOP]
        raw = elf([('.text', struct.pack('>4I', *text), 6), ('.rodata', b'', 2),
                   ('.rodata.test_0', bytes(4) + struct.pack('>d', 2.5), 2)],
                  [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), ('__game_rodata_test_0_base', 0, 0, 0x10, '')],
                  {'.text': [(0, 5, 3), (4, 6, 3)]})
        symbols = game.discover(raw, game.Layout.placed({'.text': TEXT_BASE, '.rodata.test_0': 0x800A0104}, {'.rodata.test_0': 12}))
        self.assertEqual([(s.kind, s.offset, s.size, s.name) for s in symbols],
                         [('object', 0, 4, 'D_800A0104'), ('double', 4, 8, 'D_800A0108')])
        with self.assertRaisesRegex(common.AnnotationError, 'extent/alignment'):
            game.discover(raw, game.Layout.placed({'.text': TEXT_BASE, '.rodata.test_0': 0x800A0100}, {'.rodata.test_0': 12}))

    def test_base_symbol_without_its_section_fails_closed(self):
        raw = split_object().replace(b'__game_rodata_test_10_base', b'__game_rodata_test_20_base')
        with self.assertRaisesRegex(common.AnnotationError, 'split base symbol'):
            game.canonicalize(raw, SPLIT)

    def test_object_without_read_only_references_is_unchanged(self):
        raw = elf([('.text', struct.pack('>2I', NOP, NOP), 6), ('.rodata', b'', 2)],
                  [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata')], {})
        self.assertEqual(game.canonicalize(raw, game.Layout.placed({'.text': TEXT_BASE}, {}))[0], raw)


class OwnTableOperandTests(unittest.TestCase):
    """A code operand against the unit's own source-named table, with an offset below the table.

    actor_movement_combat_and_animation reads ``D_80099420[id - 20]``: the object relocates ``lui``/``lhu`` against
    D_80099420 with the in-place addend -0x28, and the address the code builds is the last word
    of another unit's switch table. The copy leaves such an operand exactly as the object has
    it, whatever the symbol file declares about the other table. Nothing here proves the address:
    the report's function comparison requires only a relocation of the same type at that place
    and compares neither its symbol nor its addend, so only the integrated build's code image,
    compared with the ROM, proves it.
    """
    BASES = {'.text': TEXT_BASE, '.rodata.test_0': RODATA_BASE, '.rodata.test_8': RODATA_BASE + 8}
    EXTENTS = {'.rodata.test_0': 8, '.rodata.test_8': 4}
    LHU_T8 = 37 << 26 | 24 << 21 | 24 << 16 | 0xFFD8  # lhu t8, -0x28(t8)

    def setUp(self):
        text = [0x3C180000, self.LHU_T8, LUI_AT, lwc1(8), NOP, NOP]  # lui t8, 0; ...; the unit's own float
        symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'),
                   ('__game_rodata_test_0_base', 0, 0, 0x10, ''), ('__game_rodata_test_8_base', 0, 0, 0x10, ''),
                   ('D_800A0100', 0, 8, 0x11, '.rodata.test_0')]
        relocations = {'.text': [(0, 5, 5), (4, 6, 5), (8, 5, 4), (12, 6, 4)]}
        self.raw = elf([('.text', struct.pack('>6I', *text), 6), ('.rodata', b'', 2),
                        ('.rodata.test_0', struct.pack('>4H', 533, 270, 264, 585), 2),
                        ('.rodata.test_8', struct.pack('>f', 1.5), 2)], symbols, relocations)
        self.image = (bytes(RODATA_BASE - IMAGE_BASE) + struct.pack('>4H', 533, 270, 264, 585)
                      + struct.pack('>f', 1.5) + bytes(16))
        self.layout = game.Layout.placed(self.BASES, self.EXTENTS)

    def test_the_operand_is_left_as_the_object_has_it(self):
        result, proof = game.canonicalize(self.raw, self.layout)
        self.assertEqual([(s['section'], s['kind'], s['name']) for s in proof['symbols']],
                         [('.rodata.test_8', 'float', 'D_800A0108')])
        before, after = common.Elf(self.raw), common.Elf(result)
        text = before.names.index('.text')
        self.assertEqual(after.payload(text), before.payload(text))
        for site, kind in ((0, 5), (4, 6)):
            self.assertEqual(after.relocations[(text, site)][0], kind)
            name, value, size, _, _, section = after.symbols[after.relocations[(text, site)][1]]
            self.assertEqual((name, value, size, after.names[section]), ('D_800A0100', 0, 8, '.rodata.test_0'))
        self.assertEqual(after.word(text, 4) & 0xFFFF, 0xFFD8)
        game.verify(self.raw, result, self.layout, self.image, IMAGE_BASE)

    def test_a_declared_size_of_the_table_the_address_lies_in_changes_nothing(self):
        # The other unit's switch table, 0x3C bytes, whose last word is at D_800A0100 - 0x28.
        declared = {'jtbl_800A00A0': (0x800A00A0, 0x3C)}
        self.assertEqual(0x800A0100 - 0x28, 0x800A00A0 + 0x3C - 4)
        sized = game.Layout.placed(self.BASES, self.EXTENTS, declared_extents=declared)
        self.assertEqual(game.canonicalize(self.raw, sized)[0], game.canonicalize(self.raw, self.layout)[0])
        game.verify(self.raw, game.canonicalize(self.raw, sized)[0], sized, self.image, IMAGE_BASE)

    def test_a_copy_that_changes_the_operand_is_refused(self):
        result, _ = game.canonicalize(self.raw, self.layout)
        obj = common.Elf(result)
        text = obj.names.index('.text')
        moved = bytearray(result)  # lhu t8, -0x24(t8): another address than the object states
        struct.pack_into('>I', moved, obj.headers[text][4] + 4, self.LHU_T8 + 4)
        with self.assertRaisesRegex(common.AnnotationError, 'unapproved section/header byte change'):
            game.verify(self.raw, bytes(moved), self.layout, self.image, IMAGE_BASE)
        renamed = bytearray(result)  # the same instruction against the unit's float instead of its table
        relocations = next(h for h in obj.headers if h[1] == 9 and h[7] == text)
        added = next(i for i, symbol in enumerate(obj.symbols) if symbol[0] == 'D_800A0108')
        struct.pack_into('>I', renamed, relocations[4] + 8 + 4, added << 8 | 6)
        with self.assertRaisesRegex(common.AnnotationError, 'unrelated relocation changed'):
            game.verify(self.raw, bytes(renamed), self.layout, self.image, IMAGE_BASE)


if __name__ == '__main__':
    unittest.main()
