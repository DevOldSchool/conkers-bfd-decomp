"""The glyph frame domain comes from the selector's instructions, not the count byte."""
from contextlib import ExitStack
import hashlib
from pathlib import Path
import struct
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from scripts import hud_assets as h, texture_cpu_glyphs as glyphs

CODE = 0x15000000
DATA = 0x80000000
JOIN = CODE + 0x48
ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


def sha(raw):
    return hashlib.sha1(raw).hexdigest()


def branch(pc):
    return 0x10000000 | ((JOIN - pc - 4) >> 2) & 0xFFFF


def descriptor(pointer, count, width=16, height=16, flags=0):
    return struct.pack('>IBBHHBB', pointer, count, flags, width, height, 0, 2)


class GlyphSelectorTests(unittest.TestCase):
    def fixture(self):
        words = [
            # 0xA8: constant frame, descriptor +0x300
            0x3C128000, 0x26520300, branch(CODE + 0x08), 0x00008825,
            # 0xA9: (phase >> 8) & 3, descriptor +0x320
            0x96F10000, 0x3C128000, 0x26520320, 0x00117A03, branch(CODE + 0x20), 0x31F10003,
            # 0xAA: (phase >> 8) % 3, descriptor +0x350, falls through to JOIN
            0x96F10000, 0x24010003, 0x3C128000, 0x00117203, 0x01C1001A, 0x00008810,
            0x26520350, 0x00000000,
            # JOIN and the fixed call-site words
            0x3C17800D, 0x26F7BD4E, 0x00113200, 0x02402825, 0x0D4253DC,
        ]
        code = struct.pack(f'>{len(words)}I', *words)
        data = bytearray(0x700)
        table = struct.pack('>3I', CODE, CODE + 0x10, CODE + 0x28)
        rows = ((0x100, table),
                (0x2FC, struct.pack('>I', 50)), (0x300, descriptor(DATA + 0x2FC, 0)),
                (0x310, struct.pack('>4I', 60, 61, 62, 63)), (0x320, descriptor(DATA + 0x310, 3)),
                (0x340, struct.pack('>3I', 70, 71, 72)), (0x350, descriptor(DATA + 0x340, 2)),
                (0x600, glyphs.cpu.SIZE_BYTES))
        for offset, raw in rows:
            data[offset:offset + len(raw)] = raw
        descriptors = b''.join(bytes(data[o:o + 12]) for o in (0x300, 0x320, 0x350))
        frames = bytes(data[0x2FC:0x300]) + bytes(data[0x310:0x320]) + bytes(data[0x340:0x34C])
        guards = dict(
            SELECTOR=CODE, JOIN=JOIN, CONSUMERS=((CODE, len(code), sha(code)),),
            FIXED_WORDS=((JOIN, 0x3C17800D), (JOIN + 4, 0x26F7BD4E), (JOIN + 8, 0x00113200),
                         (JOIN + 12, 0x02402825), (JOIN + 16, 0x0D4253DC)),
            JUMP_TABLE=DATA + 0x100, JUMP_COUNT=3, JUMP_SHA1=sha(table),
            FIRST_CONTROL=0xA8, GLYPH_CONTROLS=(0xA8, 0xA9, 0xAA),
            DESCRIPTORS_SHA1=sha(descriptors), FRAMES_SHA1=sha(frames))
        return code, data, guards

    def parse(self, code, data, guards):
        with patch.multiple(glyphs, **guards), patch.object(glyphs.cpu, 'SIZE_TABLE', DATA + 0x600):
            return glyphs.verified_glyphs(code, CODE, data, DATA)

    def test_frame_domain_is_decoded_from_each_arm_not_from_the_count_byte(self):
        code, data, guards = self.fixture()
        records = self.parse(code, data, guards)
        self.assertEqual([r['control_byte'] for r in records], [0xA8, 0xA9, 0xAA])
        self.assertEqual([r['count'] for r in records], [0, 3, 2])
        self.assertEqual([r['frame_rule'] for r in records], [
            {'kind': 'constant', 'frames': [0]},
            {'kind': 'phase-mask', 'shift': 8, 'mask': 3, 'frames': [0, 1, 2, 3]},
            {'kind': 'phase-modulo', 'shift': 8, 'modulus': 3, 'frames': [0, 1, 2]}])
        self.assertEqual([r['resources'] for r in records],
                         [[50], [60, 61, 62, 63], [70, 71, 72]])

    def test_every_arm_instruction_is_an_acceptance_gate(self):
        code, data, guards = self.fixture()
        loose = {**guards, 'CONSUMERS': ()}
        # One changed instruction per arm: frame source, branch target, mask
        # register, non-contiguous mask, divisor register, mfhi, trailing nop.
        for index, word in ((3, 0x00008826), (2, branch(CODE + 0x0C)), (0, 0x3C138000),
                            (4, 0x96F00000), (9, 0x31D10003), (9, 0x31F10005),
                            (8, branch(CODE + 0x24)), (14, 0x01E1001A), (15, 0x00008812),
                            (17, 0x24000000), (11, 0x24020003)):
            altered = bytearray(code)
            struct.pack_into('>I', altered, index * 4, word)
            with self.subTest(index=index, word=hex(word)), self.assertRaises(ValueError):
                self.parse(bytes(altered), data, loose)

    def test_native_code_tables_descriptors_and_frame_words_fail_closed(self):
        code, data, guards = self.fixture()
        with self.assertRaisesRegex(ValueError, 'consumer changed'):
            self.parse(code[:-1] + b'!', data, guards)
        for name, value, label in (('FIXED_WORDS', ((JOIN + 8, 0x00113201),), 'instruction changed'),
                                   ('GLYPH_CONTROLS', (0xA8, 0xA9), 'descriptors changed')):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, label):
                self.parse(code, data, {**guards, name: value})
        for offset, label in ((0x103, 'jump table'), (0x305, 'descriptors changed'),
                              (0x32B, 'descriptors changed'), (0x2FF, 'frame words'),
                              (0x31F, 'frame words'), (0x34B, 'frame words'),
                              (0x600, 'transfer-size')):
            altered = bytearray(data)
            altered[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, label):
                self.parse(code, altered, guards)
        # The word after a three-frame modulo array is outside the frame domain.
        altered = bytearray(data)
        altered[0x34F] ^= 1
        self.assertEqual(len(self.parse(code, altered, guards)), 3)

    def test_arm_outside_switch_and_non_resource_frame_word_rejected(self):
        code, data, guards = self.fixture()
        table = struct.pack('>3I', JOIN, CODE + 0x10, CODE + 0x28)
        altered = bytearray(data)
        altered[0x100:0x10C] = table
        with self.assertRaisesRegex(ValueError, 'outside the reviewed switch'):
            self.parse(code, altered, {**guards, 'JUMP_SHA1': sha(table)})
        altered = bytearray(data)
        altered[0x31C:0x320] = struct.pack('>I', DATA + 0x300)
        with self.assertRaisesRegex(ValueError, 'not a flat resource ID'):
            self.parse(code, altered, guards)

    def test_count_byte_is_ignored_but_flags_extent_and_tails_are_not(self):
        payload = bytes((i * 37 + 1) % 256 | (i & 1) for i in range(512))
        record = dict(pointer=DATA, count=0, flags=0, width=16, height=16, format=0, size=2)
        contract = glyphs.storage_contract(record, payload)
        self.assertEqual((contract['format'], contract['width'], contract['height']),
                         ('rgba16', 16, 16))
        self.assertEqual(glyphs.storage_contract(dict(record, count=3), payload), contract)
        self.assertIsNone(glyphs.storage_contract(dict(record, flags=1), payload))
        self.assertIsNone(glyphs.storage_contract(dict(record, width=32), payload))
        for size in (0, 1, 510, 514, 1024):
            self.assertIsNone(glyphs.storage_contract(record, bytes(size)))

    def test_load_admits_frames_beyond_count_and_preserves_existing_sources(self):
        code, data, guards = self.fixture()
        rom = b'synthetic reference'
        layout = dict(normalized_sha1=[sha(rom)], game_start=0, game_end=len(rom),
                      game_vram=CODE, game_data_vram=DATA)
        entries = [SimpleNamespace(index=i, data=bytes(512))
                   for i in (50, 60, 61, 62, 63, 70, 71, 72)]
        entries.append(SimpleNamespace(index=64, data=bytes(512)))  # fifth word: never read
        with ExitStack() as stack:
            stack.enter_context(patch.multiple(glyphs, **guards))
            stack.enter_context(patch.object(glyphs.cpu, 'SIZE_TABLE', DATA + 0x600))
            stack.enter_context(patch.object(glyphs.h, 'resolve_rom', return_value=(None, layout)))
            stack.enter_context(patch.object(glyphs.h, 'parse_game_archive',
                                             return_value=SimpleNamespace(code=code, data=bytes(data))))
            result = glyphs.load(Path('/synthetic'), rom, entries, {60, 61, 62, 70})
            self.assertEqual(list(result), [50, 63, 71, 72])
            self.assertEqual({r: c['family'] for r, c in result.items()},
                             dict.fromkeys((50, 63, 71, 72), 'cpu-glyph-selector'))
            self.assertEqual([result[r]['consumer']['selected_frame'] for r in result], [0, 3, 1, 2])
            self.assertEqual([result[r]['consumer']['frame_beyond_count_byte'] for r in result],
                             [True, True, False, True])
            self.assertEqual(result[63]['consumer']['descriptor']['resources'], [60, 61, 62, 63])
            self.assertEqual(result[63]['consumer']['scope'], glyphs.SCOPE)
            with patch.object(glyphs.cpu, 'reversible', return_value=False):
                self.assertEqual(glyphs.load(Path('/synthetic'), rom, entries), {})
            short = [SimpleNamespace(index=e.index, data=e.data[:-2]) for e in entries]
            self.assertEqual(glyphs.load(Path('/synthetic'), rom, short), {})
            with self.assertRaisesRegex(ValueError, 'reference ROM changed'):
                glyphs.load(Path('/synthetic'), b'changed', entries)

    @unittest.skipUnless(ROM.is_file(), 'US reference ROM is not available')
    def test_us_selector_domain(self):
        rom = ROM.read_bytes()
        _, layout = h.resolve_rom('us', ROM)
        game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
        records = glyphs.verified_glyphs(game.code, layout['game_vram'],
                                         game.data, layout['game_data_vram'])
        self.assertEqual([r['control_byte'] for r in records], list(range(0xA8, 0xBC)))
        beyond = {r['address']: [res for frame, res in zip(r['frame_rule']['frames'], r['resources'])
                                 if frame >= r['count']] for r in records}
        self.assertEqual({a: v for a, v in beyond.items() if v}, {
            '0x800915DC': [2164], '0x800915EC': [2168], '0x8009162C': [2985],
            '0x8009163C': [3744], '0x8009164C': [4695], '0x8009165C': [1689],
            '0x800915FC': [7731], '0x8009160C': [2941], '0x8009161C': [3668],
            '0x800916AC': [4099], '0x800916E4': [4323], '0x800916C8': [4238],
            '0x80091700': [3072]})


if __name__ == '__main__':
    unittest.main()
