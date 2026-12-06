from __future__ import annotations

import os
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import diagnostic_uopt

STUB_OFFSET = 0x100
STUB = bytes(range(0x40, 0x40 + 44))
TEXT_END = 0x200
DATA_OFFSET = 0x400


def executable(*, stub: bytes = STUB, padding: bytes = b'', data_address: int = 0x1400,
               text_end: int = TEXT_END) -> bytes:
    """A minimal 64-bit little-endian ELF: an executable segment, zero padding, a data segment."""

    image = bytearray(DATA_OFFSET + 0x40)
    image[:6] = b'\x7fELF\x02\x01'
    struct.pack_into('<Q', image, 0x20, 0x40)
    struct.pack_into('<HH', image, 0x36, 56, 2)
    struct.pack_into('<IIQQQQQQ', image, 0x40, 1, 5, 0, 0, 0, text_end, text_end, 0x1000)
    struct.pack_into('<IIQQQQQQ', image, 0x40 + 56, 1, 6, DATA_OFFSET, data_address, data_address, 0x40, 0x40,
                     0x1000)
    image[STUB_OFFSET:STUB_OFFSET + len(stub)] = stub
    image[text_end:text_end + len(padding)] = padding
    image[DATA_OFFSET:] = b'\x11' * 0x40
    return bytes(image)


def known(binary: bytes, *, machine: str = 'aarch64') -> diagnostic_uopt.KnownUopt:
    return diagnostic_uopt.KnownUopt('test binary', machine, STUB_OFFSET, len(STUB), diagnostic_uopt.sha256(STUB))


def relocatable(code: bytes, *, data: bytes = b'', relocations: int = 0, entry: int = 0,
                symbol: str = diagnostic_uopt.WRAPPER_SYMBOL) -> bytes:
    """A minimal ELF64 relocatable object with .text, .data, .rela.text and one function symbol."""

    names = b'\0.text\0.data\0.rela.text\0.symtab\0.strtab\0.shstrtab\0'
    strings = b'\0' + symbol.encode() + b'\0'
    symbols = bytes(24) + struct.pack('<IBBHQQ', 1, 0x12, 0, 1, entry, len(code))
    rela = bytes(24 * relocations)
    body = bytearray(0x40)
    offsets = {}
    for name, content in (('text', code), ('data', data), ('rela', rela), ('symtab', symbols),
                          ('strtab', strings), ('shstrtab', names)):
        offsets[name] = len(body)
        body += content
    section_offset = len(body)

    def header(name: bytes, kind: int, flags: int, key: str, size: int, link: int = 0, info: int = 0) -> bytes:
        return struct.pack('<IIQQQQIIQQ', names.index(name), kind, flags, 0, offsets[key], size, link, info, 1, 0)

    body += bytes(64)
    body += header(b'.text', 1, 6, 'text', len(code))
    body += header(b'.data', 1, 3, 'data', len(data))
    body += header(b'.rela.text', 4, 0, 'rela', len(rela), 4, 1)
    body += header(b'.symtab', 2, 0, 'symtab', len(symbols), 5, 1)
    body += header(b'.strtab', 3, 0, 'strtab', len(strings))
    body += header(b'.shstrtab', 3, 0, 'shstrtab', len(names))
    body[:6] = b'\x7fELF\x02\x01'
    struct.pack_into('<Q', body, 0x28, section_offset)
    struct.pack_into('<HHH', body, 0x3A, 64, 7, 6)
    return bytes(body)


class IdentifyTests(unittest.TestCase):
    def test_unknown_binary_is_refused(self):
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not a binary this tool has a verified'):
            diagnostic_uopt.identify(executable(), 'aarch64')

    def test_binary_for_another_machine_is_refused(self):
        binary = executable()
        with mock.patch.dict(diagnostic_uopt.KNOWN_UOPT, {diagnostic_uopt.sha256(binary): known(binary)}), \
                self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'aarch64 binary but this host is x86_64'):
            diagnostic_uopt.identify(binary, 'x86_64')

    def test_recorded_stub_bytes_must_be_at_the_recorded_offset(self):
        binary = executable(stub=bytes(44))
        with mock.patch.dict(diagnostic_uopt.KNOWN_UOPT, {diagnostic_uopt.sha256(binary): known(binary)}), \
                self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, r'uopt\+0x100 are not the recorded'):
            diagnostic_uopt.identify(binary, 'aarch64')

    def test_known_binary_is_identified(self):
        binary = executable()
        entry = known(binary)
        with mock.patch.dict(diagnostic_uopt.KNOWN_UOPT, {diagnostic_uopt.sha256(binary): entry}):
            self.assertIs(diagnostic_uopt.identify(binary, 'aarch64'), entry)

    def test_every_recorded_binary_has_a_branch_encoding_and_full_hashes(self):
        for digest, entry in diagnostic_uopt.KNOWN_UOPT.items():
            self.assertEqual(len(digest), 64)
            self.assertEqual(len(entry.stub_sha256), 64)
            self.assertIn(entry.machine, diagnostic_uopt.BRANCHES)
            self.assertEqual(entry.stub_offset % 4, 0)


class PatchTests(unittest.TestCase):
    CODE = b'\xAA' * 12

    def test_code_goes_after_the_segment_and_the_stub_branches_to_it(self):
        binary = executable()
        output = diagnostic_uopt.patched(binary, self.CODE, known(binary))
        self.assertEqual(output[0x200:0x20C], self.CODE)
        self.assertEqual(struct.unpack_from('<I', output, STUB_OFFSET)[0], 0x14000000 | (0x100 >> 2))
        self.assertEqual(struct.unpack_from('<QQ', output, 0x40 + 0x20), (0x20C, 0x20C))
        changed = [index for index in range(len(binary)) if binary[index] != output[index]]
        self.assertTrue(all(STUB_OFFSET <= index < STUB_OFFSET + 4 or 0x60 <= index < 0x70
                            or 0x200 <= index < 0x20C for index in changed))
        self.assertEqual(len(output), len(binary))

    def test_code_starts_on_a_sixteen_byte_boundary(self):
        binary = executable(text_end=0x1F4)
        output = diagnostic_uopt.patched(binary, self.CODE, known(binary))
        self.assertEqual(output[0x200:0x20C], self.CODE)
        self.assertEqual(struct.unpack_from('<Q', output, 0x40 + 0x20)[0], 0x20C)

    def test_changed_stub_bytes_are_refused(self):
        binary = executable(stub=b'\x01' * 44)
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not the recorded wrapper_ecvt stub'):
            diagnostic_uopt.patched(binary, self.CODE, known(binary))

    def test_stub_offset_outside_the_file_is_refused(self):
        binary = executable()
        entry = diagnostic_uopt.KnownUopt('test', 'aarch64', len(binary) - 8, 44, diagnostic_uopt.sha256(STUB))
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not the recorded wrapper_ecvt stub'):
            diagnostic_uopt.patched(binary, self.CODE, entry)

    def test_used_padding_is_refused(self):
        binary = executable(padding=b'\0' * 0x80 + b'\x01')
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'padding after uopt'):
            diagnostic_uopt.patched(binary, self.CODE, known(binary))

    def test_code_larger_than_the_padding_is_refused(self):
        binary = executable()
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'padding after uopt'):
            diagnostic_uopt.patched(binary, bytes(0x204), known(binary))

    def test_extension_into_the_next_segment_page_is_refused(self):
        binary = executable(data_address=0x400)
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'overlap the next segment'):
            diagnostic_uopt.patched(binary, self.CODE, known(binary))

    def test_unknown_machine_has_no_branch(self):
        binary = executable()
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'no branch encoding for x86_64'):
            diagnostic_uopt.patched(binary, self.CODE, known(binary, machine='x86_64'))

    def test_non_elf_input_is_refused(self):
        binary = b'\0' * 6 + executable()[6:]
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not a 64-bit little-endian ELF'):
            diagnostic_uopt.patched(binary, self.CODE, known(binary))


class WrapperCodeTests(unittest.TestCase):
    def test_returns_the_text_bytes(self):
        self.assertEqual(diagnostic_uopt.wrapper_code(relocatable(b'\x1f\x20\x03\xd5' * 3)), b'\x1f\x20\x03\xd5' * 3)

    def test_relocations_are_refused(self):
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, r'has relocations \(\.rela\.text\)'):
            diagnostic_uopt.wrapper_code(relocatable(bytes(8), relocations=1))

    def test_data_is_refused(self):
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, r'non-empty \.data section'):
            diagnostic_uopt.wrapper_code(relocatable(bytes(8), data=b'\x01'))

    def test_entry_must_be_the_first_instruction(self):
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not at the start'):
            diagnostic_uopt.wrapper_code(relocatable(bytes(8), entry=4))
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'not at the start'):
            diagnostic_uopt.wrapper_code(relocatable(bytes(8), symbol='other'))

    def test_empty_code_is_refused(self):
        with self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'has no code'):
            diagnostic_uopt.wrapper_code(relocatable(b''))

    def test_replacement_source_defines_the_entry_symbol(self):
        source = diagnostic_uopt.WRAPPER_SOURCE.read_text(encoding='utf-8')
        self.assertIn(f'u32 {diagnostic_uopt.WRAPPER_SYMBOL}(u8 *mem, double value, int ndigits', source)


class EnsureTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.uopt = self.root / 'ido' / 'uopt'
        self.uopt.parent.mkdir()
        self.binary = executable()
        self.uopt.write_bytes(self.binary)
        patches = [
            mock.patch.object(diagnostic_uopt, 'OUTPUT_ROOT', self.root / 'build' / 'diagnostic-uopt'),
            mock.patch.object(diagnostic_uopt.platform, 'machine', return_value='aarch64'),
        ]
        for patch in patches:
            patch.start()
            self.addCleanup(patch.stop)

    def test_unknown_binary_builds_nothing(self):
        with mock.patch.object(diagnostic_uopt, 'compile_wrapper') as compile_wrapper, \
                self.assertRaises(diagnostic_uopt.DiagnosticUoptError):
            diagnostic_uopt.ensure(self.uopt)
        compile_wrapper.assert_not_called()
        self.assertFalse((self.root / 'build').exists())

    def test_builds_a_suffixed_copy_once_and_leaves_the_original_alone(self):
        entry = {diagnostic_uopt.sha256(self.binary): known(self.binary)}
        with mock.patch.dict(diagnostic_uopt.KNOWN_UOPT, entry), \
                mock.patch.object(diagnostic_uopt, 'compile_wrapper', return_value=b'\xAA' * 8) as compile_wrapper:
            first = diagnostic_uopt.ensure(self.uopt)
            second = diagnostic_uopt.ensure(self.uopt)
        self.assertEqual(first, second)
        compile_wrapper.assert_called_once()
        target = first / f'uopt{diagnostic_uopt.PASS_SUFFIX}'
        self.assertEqual([path.name for path in first.iterdir() if path.name.startswith('uopt')], [target.name])
        self.assertTrue(os.access(target, os.X_OK))
        self.assertEqual(target.read_bytes()[0x200:0x208], b'\xAA' * 8)
        self.assertEqual(self.uopt.read_bytes(), self.binary)
        self.assertIn(self.root / 'build' / 'diagnostic-uopt', first.parents)

    def test_missing_compiler_is_a_refusal(self):
        entry = {diagnostic_uopt.sha256(self.binary): known(self.binary)}
        with mock.patch.dict(diagnostic_uopt.KNOWN_UOPT, entry), \
                mock.patch.object(diagnostic_uopt.subprocess, 'run', side_effect=FileNotFoundError('gcc')), \
                self.assertRaisesRegex(diagnostic_uopt.DiagnosticUoptError, 'could not run gcc'):
            diagnostic_uopt.ensure(self.uopt)
        self.assertEqual(list((self.root / 'build' / 'diagnostic-uopt').glob('*/uopt*')), [])


if __name__ == '__main__':
    unittest.main()
