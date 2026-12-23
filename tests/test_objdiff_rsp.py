from __future__ import annotations

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import objdiff_report as report
import objdiff_rsp

START = 0x80001000
# j 0x04001064; addi; jal to the second function; nop; nop; nop; jr ra; nop.
# The assembler pads .text to 16 bytes, so the payload is a multiple of 16.
WORDS = (0x09000419, 0x20010FC0, 0x0C000402, 0x00000000, 0x00000000, 0x00000000, 0x03E00008, 0x00000000)
PAYLOAD = b''.join(w.to_bytes(4, 'big') for w in WORDS)


def symbol(address, size, hidden=False):
    return {'address': address, 'size': size, 'type': 0, 'hidden': hidden}


SYMBOLS = {'func_80001000': symbol(0, 8), 'func_80001008': symbol(8, 24)}


class RspCandidateTests(unittest.TestCase):
    def test_words_come_from_the_member_and_jumps_name_their_own_target(self):
        source, externals = objdiff_rsp.assembly(PAYLOAD, START, SYMBOLS)
        self.assertEqual(externals, {'func_84001064': 0x84001064})
        self.assertIn('j func_84001064\n', source)
        self.assertIn('jal func_80001008\n', source)
        self.assertEqual(source.count('.word'), 6)
        self.assertIn('.size func_80001008, . - func_80001008\n', source)

    def test_symbols_must_be_address_names_inside_the_payload(self):
        for symbols in ({'other': symbol(0, 8)}, {'func_80001004': symbol(0, 8)},
                        {'func_80001000': symbol(0, 36)}, {'func_80001000': symbol(0, 6)}):
            with self.subTest(symbols=symbols), self.assertRaisesRegex(ValueError, 'RSP report symbol'):
                objdiff_rsp.assembly(PAYLOAD, START, symbols)
        for payload in (b'', PAYLOAD[:-1]):
            with self.assertRaisesRegex(ValueError, 'whole instructions'):
                objdiff_rsp.assembly(payload, START, {})

    def test_members_name_their_maintained_source(self):
        self.assertEqual(objdiff_rsp.member_source(ROOT, 'rspboot.o'), 'src/rsp/rspboot.s')
        self.assertEqual(objdiff_rsp.member_source(ROOT, 'asp_overlay0.o'), 'src/rsp/asp.s')
        for member in ('asp_data.o', 'missing.o'):
            with self.subTest(member=member), self.assertRaisesRegex(ValueError, 'not reviewed'):
                objdiff_rsp.member_source(ROOT, member)

    def test_plan_assigns_the_rsp_tail_of_the_main_range(self):
        units = [u for u in report.plan() if u['kind'] == 'rsp']
        self.assertEqual([(u['start'], u['end'], u['member'], u['assembly_source']) for u in units],
                         [(0x290D0, 0x291A0, 'rspboot.o', 'src/rsp/rspboot.s'),
                          (0x291A0, 0x292F0, 'asp_overlay0.o', 'src/rsp/asp.s')])

    @unittest.skipUnless(shutil.which('mips-linux-gnu-as'), 'needs MIPS binutils')
    def test_candidate_relinks_to_the_member_and_follows_a_changed_member(self):
        changed = PAYLOAD[:4] + b'\x20\x01\x0F\xC4' + PAYLOAD[8:]
        for payload in (PAYLOAD, changed):
            with self.subTest(payload=payload.hex()), tempfile.TemporaryDirectory() as tmp:
                directory = Path(tmp)
                (directory / 'member.bin').write_bytes(payload)
                subprocess.run(['mips-linux-gnu-objcopy', '-I', 'binary', '-O', 'elf32-tradbigmips', '-B', 'mips',
                                '--rename-section', '.data=.text,alloc,load,readonly,code,contents',
                                'member.bin', 'member.o'], cwd=directory, check=True)
                subprocess.run(['mips-linux-gnu-ar', 'crs', 'librsp.a', 'member.o'], cwd=directory, check=True)
                proof = objdiff_rsp.prepare(directory / 'librsp.a', 'member.o', START, len(payload),
                                            SYMBOLS, directory)
                self.assertEqual(proof, {'member_text_bytes': 32, 'compared_bytes': 32,
                                         'jump_relocations': 2, 'relinks_to_member': True})
                symbols = report.elf_text_symbols(directory / 'base.o')
                self.assertEqual({n: (s['address'], s['size']) for n, s in symbols.items()},
                                 {n: (s['address'], s['size']) for n, s in SYMBOLS.items()})
                with self.assertRaisesRegex(ValueError, 'exceeds its member'):
                    objdiff_rsp.prepare(directory / 'librsp.a', 'member.o', START, 36, SYMBOLS, directory)


if __name__ == '__main__':
    unittest.main()
