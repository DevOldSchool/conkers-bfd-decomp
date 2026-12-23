"""ROM-free checks for the two halves of a completed GAME C unit, built from synthetic objects."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'scripts'))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import source_unit_split_check as check
from test_objdiff_game_candidate import elf

START, SPLIT, END = 0x15001000, 0x15001010, 0x15001020
RODATA = 0x800A1060
LUI_AT, JR_RA, NOP = 0x3C010000, 0x03E00008, 0


def lwc1(offset): return 49 << 26 | 1 << 21 | 4 << 16 | offset


def half(rodata, addend, symbol=None, text_words=None, extra=()):
    """One object: `lui at; lwc1 f4, addend(at); jr ra; nop` reading its own .rodata, or `symbol`."""
    words = text_words or [LUI_AT, lwc1(addend), JR_RA, NOP]
    symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata')]
    index = 2
    if symbol:
        symbols.append((symbol, 0, 0, 0x10, ''))
        index = 3
    sections = [('.text', struct.pack(f'>{len(words)}I', *words), 6), ('.rodata', rodata, 2), *extra]
    return elf(sections, symbols, {'.text': [(0, 5, index), (4, 6, index)]})


FIRST_RODATA = struct.pack('>f', -10000.0) + bytes(12)
SECOND_RODATA = struct.pack('>2I', 0x00800060, 0x01000100) + struct.pack('>f', 0.33) + bytes(4)
CODE = struct.pack('>8I', LUI_AT | 0x800A, lwc1(0x1060), JR_RA, NOP, LUI_AT | 0x800A, lwc1(0x1078), JR_RA, NOP)
DATA = FIRST_RODATA + SECOND_RODATA + struct.pack('>4I', 1, 2, 3, 4)


def rom_code(address, size, image=CODE): return image[address - START:address - START + size]
def rom_data(address, size, image=DATA): return image[address - RODATA:address - RODATA + size]
def resolve(name): return {'known': 0x80200000}.get(name)


def run(first, second, split=SPLIT, end=END, data=DATA, code=CODE):
    return check.check_split(first, second, start=START, split=split, end=end, rodata_start=RODATA,
                             rom_code=lambda a, n: rom_code(a, n, code),
                             rom_data=lambda a, n: rom_data(a, n, data), resolve=resolve)


class SplitCheckTests(unittest.TestCase):
    first, second = half(FIRST_RODATA, 0), half(SECOND_RODATA, 8)

    def test_two_whole_objects_that_follow_each_other_pass(self):
        head, tail = run(self.first, self.second)
        self.assertEqual((head.text_address, head.text_size, head.rodata_address, head.rodata_size),
                         (START, 16, RODATA, 16))
        self.assertEqual((tail.text_address, tail.text_size, tail.rodata_address, tail.rodata_size),
                         (SPLIT, 16, RODATA + 16, 16))

    def test_split_address_off_a_16_byte_boundary_is_refused(self):
        with self.assertRaisesRegex(check.SplitCheckError, 'not on a 16-byte boundary'):
            run(self.first, self.second, split=SPLIT + 8)
        with self.assertRaisesRegex(check.SplitCheckError, 'outside the unit'):
            run(self.first, self.second, split=END)

    def test_split_inside_a_function_is_refused(self):
        # The first half's code runs on past the split address: its last function straddles it.
        longer = half(FIRST_RODATA, 0, text_words=[LUI_AT, lwc1(0), NOP, NOP, NOP, NOP, JR_RA, NOP])
        code = struct.pack('>8I', LUI_AT | 0x800A, lwc1(0x1060), NOP, NOP, NOP, NOP, JR_RA, NOP)
        with self.assertRaisesRegex(check.SplitCheckError, 'not at the split address'):
            run(longer, self.second, code=code)
        with self.assertRaisesRegex(check.SplitCheckError, 'not at the unit end'):
            run(self.first, self.second, end=END + 16, code=CODE + bytes(16))

    def test_half_that_differs_from_the_rom_is_refused(self):
        other_value = half(struct.pack('>f', -9999.0) + bytes(12), 0)
        with self.assertRaisesRegex(check.SplitCheckError, r'first half: \.rodata differs from the ROM at 0x800A1060'):
            run(other_value, self.second)
        other_code = half(SECOND_RODATA, 4)  # reads the wrong word of its table
        with self.assertRaisesRegex(check.SplitCheckError, r'second half: \.text differs from the ROM in 1 words'):
            run(self.first, other_code)

    def test_half_that_would_need_trimming_is_refused(self):
        # The ROM holds another object's data where the second half's padding would stand.
        data = FIRST_RODATA + SECOND_RODATA[:12] + struct.pack('>I', 0x3F800000) + bytes(16)
        with self.assertRaisesRegex(check.SplitCheckError, 'would have to be trimmed'):
            run(self.first, self.second, data=data)

    def test_extern_standing_for_the_objects_own_data_is_refused(self):
        through_extern = half(SECOND_RODATA, 0, symbol='D_800A1078')
        with self.assertRaisesRegex(check.SplitCheckError,
                                    r"D_800A1078 reaches 0x800A1078 in the object's own \.rodata"):
            run(self.first, through_extern)
        # The same read of another object's data is an ordinary extern.
        code = CODE[:16] + struct.pack('>4I', LUI_AT | 0x800A, lwc1(0x1080), JR_RA, NOP)
        outside = half(SECOND_RODATA, 0, symbol='D_800A1080')
        run(self.first, outside, code=code)

    def test_extern_with_an_offset_into_the_objects_own_data_is_refused(self):
        # extern D_800A1060 (the first half's literal) read at +0x18: the second half's own 0x800A1078.
        offset = half(SECOND_RODATA, 0x18, symbol='D_800A1060')
        with self.assertRaisesRegex(check.SplitCheckError,
                                    r"D_800A1060 reaches 0x800A1078 in the object's own \.rodata"):
            run(self.first, offset)

    def test_half_whose_literals_are_all_externs_is_refused_on_the_units_own_ground(self):
        # The first half reads its literal through an extern and so has no .rodata of its own; the
        # bytes compare equal. Only the range no other unit owns shows the stand-in.
        words = [LUI_AT, lwc1(0), JR_RA, NOP]
        bare = elf([('.text', struct.pack('>4I', *words), 6)],
                   [('', 0, 0, 3, '.text'), ('D_800A1060', 0, 0, 0x10, '')], {'.text': [(0, 5, 2), (4, 6, 2)]})
        second = half(SECOND_RODATA, 8)

        def split(ground, start=RODATA + 16):
            return check.check_split(bare, second, start=START, split=SPLIT, end=END, rodata_start=start,
                                     rom_code=rom_code, rom_data=rom_data, resolve=resolve, own_ground=ground)
        self.assertEqual(split(None)[0].rodata_size, 0)
        with self.assertRaisesRegex(check.SplitCheckError,
                                    r"first half: the extern D_800A1060 reaches 0x800A1060 in the range "
                                    r"0x800A1060-0x800A1080 around the unit's \.rodata, in which no unit has a placement"):
            split((RODATA, RODATA + 0x20))
        # Data of another unit, outside the ground, stays an ordinary extern.
        self.assertEqual(split((RODATA + 16, RODATA + 0x20))[0].rodata_size, 0)

    def test_extern_for_a_named_object_of_the_other_half_is_an_ordinary_extern(self):
        ground = (RODATA, RODATA + 0x40)

        def named(rodata, addend, name, text_symbol=None):
            """A half whose .rodata starts with the global object `name` (4 bytes); it reads its own
            data at `addend`, or the extern `text_symbol`."""
            words = [LUI_AT, lwc1(0 if text_symbol else addend), JR_RA, NOP]
            symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), (name, 0, 4, 0x11, '.rodata')]
            if text_symbol:
                symbols.append((text_symbol, 0, 0, 0x10, ''))
            target = 4 if text_symbol else 2
            return elf([('.text', struct.pack('>4I', *words), 6), ('.rodata', rodata, 2)], symbols,
                       {'.text': [(0, 5, target), (4, 6, target)]})

        def split(first, second, code):
            return check.check_split(first, second, start=START, split=SPLIT, end=END, rodata_start=RODATA,
                                     rom_code=lambda a, n: rom_code(a, n, code), rom_data=rom_data,
                                     resolve=resolve, own_ground=ground)
        # The second half reads D_800A1060, which the first defines under that name.
        code = CODE[:16] + struct.pack('>4I', LUI_AT | 0x800A, lwc1(0x1060), JR_RA, NOP)
        reader = half(SECOND_RODATA, 0, symbol='D_800A1060')
        head, tail = split(named(FIRST_RODATA, 0, 'D_800A1060'), reader, code)
        self.assertEqual((head.rodata_size, tail.rodata_size), (16, 16))
        # The same read of the first half's unnamed literal crosses the seam: refused.
        with self.assertRaisesRegex(check.SplitCheckError, 'second half: the extern D_800A1060 reaches 0x800A1060'):
            split(self.first, reader, code)
        # The other direction: the first half reads the table the second defines by name.
        code = struct.pack('>4I', LUI_AT | 0x800A, lwc1(0x1070), JR_RA, NOP) + CODE[16:]
        first = named(FIRST_RODATA, 0, 'D_800A1060', text_symbol='D_800A1070')
        head, tail = split(first, named(SECOND_RODATA, 8, 'D_800A1070'), code)
        self.assertEqual((head.rodata_size, tail.rodata_size), (16, 16))
        with self.assertRaisesRegex(check.SplitCheckError, 'first half: the extern D_800A1070 reaches 0x800A1070'):
            split(first, self.second, code)
        # Past both halves, still inside the ground: nobody defines it.
        code = CODE[:16] + struct.pack('>4I', LUI_AT | 0x800A, lwc1(0x1080), JR_RA, NOP)
        with self.assertRaisesRegex(check.SplitCheckError, 'D_800A1080 reaches 0x800A1080 in the range'):
            split(self.first, half(SECOND_RODATA, 0, symbol='D_800A1080'), code)

    def test_split_layout_other_sections_and_unknown_names_are_refused(self):
        layout = half(FIRST_RODATA, 0, extra=[('.rodata.x_0', bytes(4), 2)])
        with self.assertRaisesRegex(check.SplitCheckError, 'reviewed split layout'):
            run(layout, self.second)
        with_data = half(FIRST_RODATA, 0, extra=[('.data', bytes(16), 3)])
        with self.assertRaisesRegex(check.SplitCheckError, r'has a \.data section and no reviewed address'):
            run(with_data, self.second)
        with_sdata = half(FIRST_RODATA, 0, extra=[('.sdata', bytes(16), 3)])
        with self.assertRaisesRegex(check.SplitCheckError, r'\.sdata is not empty'):
            run(with_sdata, self.second)
        unknown = half(SECOND_RODATA, 0, symbol='mystery')
        with self.assertRaisesRegex(check.SplitCheckError, 'cannot resolve the external symbol mystery'):
            run(self.first, unknown)
        with self.assertRaisesRegex(check.SplitCheckError, 'unsupported annotation ELF'):
            run(b'not an object' * 8, self.second)

    def test_external_names_resolve_by_their_address_or_the_callers_table(self):
        self.assertEqual(check.named_address('D_800A1070'), 0x800A1070)
        self.assertEqual(check.named_address('func_150E4550'), 0x150E4550)
        self.assertEqual(check.named_address('jtbl_80099F68_game'), 0x80099F68)
        self.assertIsNone(check.named_address('sqrtf'))
        code = CODE[:16] + struct.pack('>4I', LUI_AT | 0x8020, lwc1(0), JR_RA, NOP)
        run(self.first, half(SECOND_RODATA, 0, symbol='known'), code=code)


DATA_START = 0x80089520
FIRST_DATA = struct.pack('>4I', 7, 0, 0, 0x800A1060)   # a number and a pointer to the half's own literal
SECOND_DATA = struct.pack('>H', 5) + bytes(14)


def data_half(rodata, addend, data, pointer=False, text_words=None):
    """`half` with a `.data` section; `pointer` relocates its last word against the object's .rodata."""
    words = text_words or [LUI_AT, lwc1(addend), JR_RA, NOP]
    payload = data[:12] + bytes(4) if pointer else data
    sections = [('.text', struct.pack(f'>{len(words)}I', *words), 6), ('.rodata', rodata, 2), ('.data', payload, 3)]
    symbols = [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata')]
    relocations = {'.text': [(0, 5, 2), (4, 6, 2)]}
    if pointer:
        relocations['.data'] = [(12, 2, 2)]
    return elf(sections, symbols, relocations)


def run_with_data(first, second, image=FIRST_DATA + SECOND_DATA, data_start=DATA_START):
    def read(address, size):
        if address >= RODATA:
            return rom_data(address, size)
        return image[address - DATA_START:address - DATA_START + size]
    return check.check_split(first, second, start=START, split=SPLIT, end=END, rodata_start=RODATA,
                             rom_code=rom_code, rom_data=read, resolve=resolve, data_start=data_start)


class SplitDataTests(unittest.TestCase):
    first = data_half(FIRST_RODATA, 0, FIRST_DATA, pointer=True)
    second = data_half(SECOND_RODATA, 8, SECOND_DATA)

    def test_whole_data_sections_that_follow_each_other_pass(self):
        head, tail = run_with_data(self.first, self.second)
        self.assertEqual((head.data_address, head.data_size), (DATA_START, 16))
        self.assertEqual((tail.data_address, tail.data_size), (DATA_START + 16, 16))
        # Only one half has data: the other reports none.
        head, tail = run_with_data(SplitCheckTests.first, self.second, image=SECOND_DATA)
        self.assertEqual((head.data_size, tail.data_address, tail.data_size), (0, DATA_START, 16))

    def test_data_that_differs_from_the_rom_is_refused(self):
        wrong = FIRST_DATA[:3] + b'\x08' + FIRST_DATA[4:] + SECOND_DATA
        with self.assertRaisesRegex(check.SplitCheckError, r'first half: \.data differs from the ROM at 0x80089520'):
            run_with_data(self.first, self.second, image=wrong)
        # A pointer in .data is linked before it is compared.
        moved = FIRST_DATA[:12] + struct.pack('>I', 0x800A1064) + SECOND_DATA
        with self.assertRaisesRegex(check.SplitCheckError, r'\.data differs from the ROM at 0x8008952C'):
            run_with_data(self.first, self.second, image=moved)

    def test_data_that_would_need_trimming_is_refused(self):
        # The ROM has another object's bytes where the half's padding would stand.
        image = FIRST_DATA + SECOND_DATA[:8] + struct.pack('>2I', 1, 2)
        with self.assertRaisesRegex(check.SplitCheckError, r'second half: \.data equals the ROM for 0x4 bytes.*trimmed'):
            run_with_data(self.first, self.second, image=image)

    def test_data_needs_a_16_byte_address_and_a_whole_section(self):
        with self.assertRaisesRegex(check.SplitCheckError, r"\.data starts on a 16-byte address"):
            run_with_data(self.first, self.second, data_start=DATA_START + 4)
        short = data_half(FIRST_RODATA, 0, FIRST_DATA[:12])
        with self.assertRaisesRegex(check.SplitCheckError, 'not whole 16-byte padded sections'):
            run_with_data(short, self.second)

    def test_extern_for_the_halfs_own_data_is_refused(self):
        words = [LUI_AT, lwc1(0), JR_RA, NOP]
        reader = elf([('.text', struct.pack('>4I', *words), 6), ('.rodata', SECOND_RODATA, 2),
                      ('.data', SECOND_DATA, 3)],
                     [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), ('D_80089530', 0, 0, 0x10, '')],
                     {'.text': [(0, 5, 3), (4, 6, 3)]})
        with self.assertRaisesRegex(check.SplitCheckError,
                                    r"extern D_80089530 reaches 0x80089530 in the object's own \.data"):
            run_with_data(self.first, reader)

    def test_pointer_word_through_an_extern_into_the_halfs_own_rodata_is_refused(self):
        # A .data word relocated against the extern D_800A1070, the second half's own table.
        words = [LUI_AT, lwc1(8), JR_RA, NOP]
        pointing = elf([('.text', struct.pack('>4I', *words), 6), ('.rodata', SECOND_RODATA, 2),
                        ('.data', bytes(16), 3)],
                       [('', 0, 0, 3, '.text'), ('', 0, 0, 3, '.rodata'), ('D_800A1070', 0, 0, 0x10, '')],
                       {'.text': [(0, 5, 2), (4, 6, 2)], '.data': [(0, 2, 3)]})
        with self.assertRaisesRegex(check.SplitCheckError,
                                    r"extern D_800A1070 reaches 0x800A1070 in the object's own \.rodata"):
            run_with_data(self.first, pointing, image=FIRST_DATA + struct.pack('>I', 0x800A1070) + bytes(12))


if __name__ == '__main__':
    unittest.main()
