"""Independent ROM-free regression checks for main-runtime comparison pointers."""
import copy
import hashlib
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import objdiff_candidate as c
import objdiff_data_targets as targets
import objdiff_sdk_pointers as sdk
from prepare_main_library_object import rebase_code_pointers


class ReferenceNamesTests(unittest.TestCase):
    def test_generated_suffix_only_and_matching_link_definition(self):
        text = '/* 0 80000000 10001234 */ .word .L10001234_main_data'
        self.assertEqual(targets.reference_definitions(text, bytes.fromhex('10001234')), {'.L10001234': 0x10001234})
        self.assertEqual(targets.reference_label_names('.L10001234_game .L10001234_main_data_extra x.L10001234_main_data'),
                         '.L10001234_game .L10001234_main_data_extra x.L10001234_main_data')
        self.assertIn('.word .L10001234', targets.reference_assembly('.section .data\n' + text, '.data'))

    def test_words_outside_every_linked_range_stay_plain(self):
        ranges = targets.GAME_ADDRESS_RANGES + [(0x15000000, 0x151FA920), (0x00082B20, 0x00200000)]
        self.assertEqual(targets.plain_non_address_words('    /* 0 80084168 00089470 */ .word D_89470\n', ranges),
                         '    /* 0 80084168 00089470 */ .word D_89470\n')
        text = ('    /* 2076CC 800900BC 0000088C */ .word D_88C\n'
                '    /* 2076D0 800900C0 000007F3 */ .word D_7F2 + 0x1\n'
                '    /* 2076D4 800900C4 A0000000 */ .word D_A0000000\n'
                '    /* 2076D8 800900C8 800DBED0 */ .word D_800DBED0\n'
                '    /* 2076DC 800900CC 15012344 */ .word func_15012340 + 0x4\n'
                '    /* 2076E0 800900D0 1000BAFC */ .word .L1000BAFC\n'
                '    /* 2076E4 800900D4 000007DB */ .word 0x000007DB\n')
        self.assertEqual(targets.plain_non_address_words(text, ranges),
                         '    /* 2076CC 800900BC 0000088C */ .word 0x0000088C\n'
                         '    /* 2076D0 800900C0 000007F3 */ .word 0x000007F3\n'
                         '    /* 2076D4 800900C4 A0000000 */ .word 0xA0000000\n'
                         '    /* 2076D8 800900C8 800DBED0 */ .word D_800DBED0\n'
                         '    /* 2076DC 800900CC 15012344 */ .word func_15012340 + 0x4\n'
                         '    /* 2076E0 800900D0 1000BAFC */ .word .L1000BAFC\n'
                         '    /* 2076E4 800900D4 000007DB */ .word 0x000007DB\n')

    def test_plain_words_inside_game_ram_are_named_by_their_value(self):
        text = ('    /* 200854 80089244 800DBED4 */ .word 0x800DBED4\n'
                '    /* 200858 80089248 80088B10 */ .word 0x80088B10\n'
                '    /* 20085C 8008924C 80008000 */ .word 0x80008000\n'
                '    /* 200860 80089250 804000FF */ .word 0x804000FF\n'
                '    /* 200864 80089254 800DBED0 */ .word D_800DBED0\n')
        named = targets.named_game_ram_words(text, 0x80082B20, targets.GAME_RAM_END)
        self.assertEqual(named, text.replace('0x800DBED4\n', 'D_800DBED4\n').replace('0x80088B10\n', 'D_80088B10\n'))
        rom = bytes(0x200854) + bytes.fromhex('800DBED4')
        self.assertEqual(targets.reference_definitions(named.splitlines()[0], rom, origin=0x80089244 - 0x200854),
                         {'D_800DBED4': 0x800DBED4})

    def test_plain_game_ram_words_use_only_exact_reviewed_data_names(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'config/symbols/game-us.txt'
            path.parent.mkdir(parents=True)
            path.write_text('gViewList = 0x800DBED4;\n'
                            'gBuffer = 0x800DBEE0; // size:0x10\n')
            names = targets.reviewed_pointer_names(Path(tmp), 'game', 0x80082B20, targets.GAME_RAM_END)
        text = ('    /* 0 80089244 800DBED4 */ .word 0x800DBED4\n'
                '    /* 4 80089248 800DBEE4 */ .word 0x800DBEE4\n'
                '    /* 8 8008924C 800DBED4 */ .word 0x800DBED4\n'
                '    /* C 80089250 800DBED4 */ .word 0x800DBED8\n'
                '    /* 10 80089254 800DBEE0 */ .word gExisting\n')
        named = targets.named_game_ram_words(text, 0x80082B20, targets.GAME_RAM_END,
                                             frozenset({8}), names=names)
        self.assertEqual(named, text.replace('0x800DBED4\n', 'gViewList\n', 1)
                         .replace('0x800DBEE4\n', 'D_800DBEE4\n'))
        row = named.splitlines()[0]
        self.assertEqual(targets.reference_definitions(row, bytes.fromhex('800DBED4'), origin=0x80089244),
                         {'gViewList': 0x800DBED4})
        with self.assertRaisesRegex(ValueError, 'differs from original ROM'):
            targets.reference_definitions(row, bytes.fromhex('800DBED8'), origin=0x80089244)

    def test_conflicting_names_for_one_game_ram_address_are_not_guessed(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'config/symbols/game-us.txt'
            path.parent.mkdir(parents=True)
            path.write_text('gViewList = 0x800DBED4;\ngOther = 0x800DBED4;\n')
            with self.assertRaisesRegex(ValueError, '0x800DBED4'):
                targets.reviewed_pointer_names(Path(tmp), 'game', 0x80082B20, targets.GAME_RAM_END)

    def test_main_callbacks_use_runtime_function_names_only_at_exact_destinations(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'config/symbols/us.txt'
            path.parent.mkdir(parents=True)
            path.write_text('update = 0x8000B638; // type:func\n'
                            'update_runtime = 0x1000B638; // type:func\n'
                            'gData = 0x1000B830;\n')
            names = targets.reviewed_pointer_names(Path(tmp), 'main', 0x10001000, 0x100292A0, functions=True)
        self.assertEqual(names, {0x1000B638: 'update_runtime'})
        row = '    /* 0 8002B08C 1000B638 */ .word D_1000B638\n'
        text = (row + '    /* 4 8002B090 1000B830 */ .word D_1000B830\n'
                '    /* 8 8002B094 1000B638 */ .word func_1000B638\n'
                '    /* C 8002B098 1000B638 */ .word 0x1000B638\n')
        self.assertEqual(targets.named_main_callbacks(text, names), text.replace('D_1000B638', 'update_runtime'))
        self.assertEqual(targets.named_main_callbacks(text, {}), text)
        with self.assertRaisesRegex(ValueError, 'callback'):
            targets.named_main_callbacks(row.replace('1000B638 */', '1000B830 */'), names)

    def test_plain_words_inside_game_code_are_named_as_functions(self):
        text = ('    /* 20417C 8008CB6C 151787A4 */ .word 0x151787A4\n'
                '    /* 204180 8008CB70 150AE2A0 */ .word 0x150AE2A0\n'
                '    /* 204184 8008CB74 150AE2A2 */ .word 0x150AE2A2\n'
                '    /* 204188 8008CB78 15200000 */ .word 0x15200000\n')
        named = targets.named_game_code_words(text, 0x15000000, 0x151FA920, {'effects_draw': (0x151787A4, 0x40)})
        self.assertEqual(named, text.replace('0x151787A4\n', 'effects_draw\n').replace('0x150AE2A0\n', 'func_150AE2A0\n'))

    def test_reviewed_plain_words_keep_their_number(self):
        # A byte 0x15 and three padding bytes read as the first GAME function,
        # and a packed id as a RAM address; a reviewed MIPS_NONE line names the row.
        code = ('    /* 220AEC 800A94DC 15000000 */ .word 0x15000000\n'
                '    /* 220AF0 800A94E0 15000000 */ .word 0x15000000\n')
        named = targets.named_game_code_words(code, 0x15000000, 0x151FA920, {}, frozenset({0x220AEC}))
        self.assertEqual(named, code.replace('800A94E0 15000000 */ .word 0x15000000', '800A94E0 15000000 */ .word func_15000000'))
        ram = ('    /* 200854 80089244 800DBED4 */ .word 0x800DBED4\n'
               '    /* 200858 80089248 800DBED4 */ .word 0x800DBED4\n')
        named = targets.named_game_ram_words(ram, 0x80082B20, targets.GAME_RAM_END, frozenset({0x200858}))
        self.assertEqual(named, ram.replace('80089244 800DBED4 */ .word 0x800DBED4', '80089244 800DBED4 */ .word D_800DBED4'))
        symbolic = ('    /* 1FF368 80087D58 8000000D */ .word D_8000000D\n'
                    '    /* 1FF36C 80087D5C 80087D60 */ .word D_80087D60\n')
        ranges = [(0x80000000, 0x80800000)]
        self.assertEqual(targets.plain_non_address_words(symbolic, ranges), symbolic)
        self.assertEqual(targets.plain_non_address_words(symbolic, ranges, frozenset({0x1FF368})),
                         symbolic.replace('.word D_8000000D', '.word 0x8000000D'))

    def test_reviewed_plain_words_list_each_word_with_address_and_value(self):
        import tempfile
        from pathlib import Path
        line = 'rom:0x220AEC vram:0x800A94DC value:0x15000000 reloc:MIPS_NONE symbol:func_15000000\n'
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'relocs.txt'
            path.write_text('// a joint byte and three padding bytes\n\n' + line)
            self.assertEqual(targets.reviewed_plain_words(path),
                             {0x220AEC: (0x800A94DC, 0x15000000, 'func_15000000')})
            with self.assertRaises(FileNotFoundError):  # the list is required
                targets.reviewed_plain_words(Path(directory) / 'missing.txt')
            for bad in ('rom:0x220AEC reloc:MIPS_NONE symbol:func_15000000\n',   # no address or value
                        'value:0x15000000 reloc:MIPS_NONE\n',                     # a pattern, not a word
                        line + line):                                             # listed twice
                path.write_text(bad)
                with self.assertRaises(ValueError):
                    targets.reviewed_plain_words(path)

    def test_plain_word_with_another_value_or_address_is_refused(self):
        entries = {8: (0x80000008, 0x15000000, 'func_15000000')}
        payload = bytes(8) + bytes.fromhex('15000000')
        targets.check_plain_words(entries, payload, 0x80000000)
        with self.assertRaisesRegex(ValueError, 'does not hold'):
            targets.check_plain_words(entries, bytes(8) + bytes.fromhex('15000004'), 0x80000000)
        with self.assertRaisesRegex(ValueError, 'is not at'):
            targets.check_plain_words(entries, payload, 0x80000004)
        with self.assertRaisesRegex(ValueError, 'is not at'):
            targets.check_plain_words({8: (0x80000008, 0, 'x')}, bytes(8), 0x80000000)

    def test_plain_word_must_name_the_row_that_would_be_named(self):
        entries = {0x220AEC: (0x800A94DC, 0x15000000, 'func_15000000'),
                   0x1FF368: (0x80087D58, 0x8000000D, 'D_8000000D')}
        row = '    /* 220AEC 800A94DC 15000000 */ .word func_15000000\n'
        self.assertEqual(targets.plain_word_rows(row, entries), {0x220AEC})
        self.assertEqual(targets.plain_word_rows('    /* 220AF0 800A94E0 15000000 */ .word func_15000000\n', entries),
                         set())
        for other in ('    /* 220AEC 800A94DC 15000000 */ .word 0x15000000\n',      # already a number
                      '    /* 220AEC 800A94DC 15000000 */ .word func_15000000_x\n',  # another name
                      row + row):                                                    # two rows
            with self.assertRaisesRegex(ValueError, 'is not the row'):
                targets.plain_word_rows(other, entries)

    def test_the_reviewed_game_list_holds_the_proven_words(self):
        entries = targets.reviewed_plain_words(targets.GAME_PLAIN_WORDS)
        origin = 0x80082B20 - 0x1FA130  # GAME data base less the code that precedes it in the buffer
        self.assertEqual(sorted((address, value, symbol) for address, value, symbol in entries.values()), [
            (0x80087D58, 0x8000000D, 'D_8000000D'),
            (0x8008F8A0, 0x15161700, 'func_15161700'),
            (0x8008FF8C, 0x15161718, 'func_15161718'),
            (0x80098874, 0x15181E00, 'func_15181E00'),
            (0x8009AA98, 0x15000000, 'music_init'),
            (0x800A94DC, 0x15000000, 'music_init'),
            (0x800A981C, 0x15000000, 'music_init')])
        self.assertTrue(all(origin + offset == address for offset, (address, _, _) in entries.items()))

    def test_plain_word_off_a_word_boundary_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'is not at'):
            targets.check_plain_words({6: (0x80000006, 0, 'x')}, bytes(16), 0x80000000)

    def test_plain_word_that_the_linked_object_relocates_is_refused(self):
        entries = {0x220AEC: (0x800A94DC, 0x15000000, 'func_15000000'),
                   0x1FF368: (0x80087D58, 0x8000000D, 'D_8000000D')}
        # The object placed at 0x800A92A0 relocates its words at 0x8 and 0x23C.
        self.assertEqual(targets.plain_pointer_conflicts(entries, 0x800A92A0, 0xAC8, {0x8}), [])
        self.assertEqual(targets.plain_pointer_conflicts(entries, 0x800A92A0, 0xAC8, {0x8, 0x23C}), [0x800A94DC])
        self.assertEqual(targets.plain_pointer_conflicts(entries, 0x80087430, 0xFF0, {0x928}), [0x80087D58])
        self.assertEqual(targets.plain_pointer_conflicts(entries, 0x80090000, 0x100, {0x23C}), [])

    def test_game_data_labels_use_the_address_only_spelling(self):
        text = '/* 0 80082B20 15194358 */ .word .L15194358_game_data'
        self.assertEqual(targets.reference_definitions(text, bytes.fromhex('15194358'), origin=0x80082B20),
                         {'.L15194358': 0x15194358})
        self.assertEqual(targets.reference_label_names('.L15194358_game_data .L15194358_game_data_x .L15194D70'),
                         '.L15194358 .L15194358_game_data_x .L15194D70')

    def test_only_main_analysis_context_uses_execution_alias(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp);directory = root / 'targets';directory.mkdir()
            binary = root / 'input.bin';binary.write_bytes(bytes(64))
            image = {'vram_start': 0x80000020, 'ranges': [{'start': 0x80000020}]}
            with patch.object(targets, 'ROOT', root):
                main = targets.target_config(image, directory, binary, 0, 32, code_vram=0x80001000)
                game = targets.target_config(image, directory, binary, 0, 32, overlay='game', code_vram=0x15000000)
            self.assertEqual(main['segments'][0]['vram'], 0x10001000)
            self.assertEqual(main['segments'][1]['vram'], 0x80000020)
            self.assertEqual(main['options']['reloc_addrs_path'], ['config/relocs/main-data-us.txt'])
            self.assertEqual(game['segments'][0]['vram'], 0x15000000)
            self.assertNotIn('reloc_addrs_path', game['options'])


@unittest.skipUnless(shutil.which('mips-linux-gnu-as') and shutil.which('mips-linux-gnu-ld'),
                     'requires pinned MIPS binutils')
class RuntimePointerTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory();self.addCleanup(self.tmp.cleanup)
        self.directory = Path(self.tmp.name);self.raw_path = self.directory / 'raw.o'
        subprocess.run(['mips-linux-gnu-as', '-EB', '-march=vr4300', '-mabi=32', '-no-pad-sections',
                        '-o', str(self.raw_path), str(ROOT / 'tests/fixtures/objdiff_candidate/adjacent_switches.s')], check=True)
        self.original = self.raw_path.read_bytes()
        self.raw = rebase_code_pointers(self.original, sdk.ALIAS_DELTA, 5)
        self.raw_path.write_bytes(self.raw);self.obj = c.Elf(self.raw)
        self.bases = {'.text': 0x80001000, '.rodata': 0x80002000}
        script = self.directory / 'runtime.ld';self.runtime_path = self.directory / 'runtime.elf'
        script.write_text('SECTIONS { .text 0x80001000 : { *(.text) } '
                          '.rodata 0x80002000 : { *(.rodata) } .bss 0x80003000 : { *(.bss) } '
                          '/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.gnu.attributes) } }\n')
        subprocess.run(['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', str(script),
                        '-o', str(self.runtime_path), str(self.raw_path)], check=True)

    def test_adjacent_bounds_and_exact_runtime_destinations(self):
        result, proof = sdk.canonicalize(self.raw, self.bases, 5)
        self.assertEqual([(s['offset'], s['size']) for s in proof['symbols']], [(0, 8), (8, 12)])
        after = c.Elf(result);text = self.obj.names.index('.text');rodata = self.obj.names.index('.rodata')
        self.assertEqual(after.payload(text), self.obj.payload(text))
        self.assertEqual(after.payload(rodata), bytes(20))
        for (section, offset), (kind, index) in self.obj.relocations.items():
            if section != rodata:continue
            original = (self.bases['.text'] + self.obj.symbols[index][1] + self.obj.word(section, offset)) & 0xffffffff
            new_kind, new_index = after.relocations[(section, offset)]
            self.assertEqual(new_kind, kind)
            self.assertEqual(after.symbols[new_index][1], original)
            self.assertEqual(after.symbols[new_index][5], 0xfff1)
        path = self.directory / 'canonical.o';path.write_bytes(result)
        linked = sdk.verify_linked(self.raw_path, path, self.runtime_path.read_bytes(), self.bases, self.directory / 'proof')
        self.assertTrue(linked['raw_and_canonical_match_runtime'])
        self.assertEqual(linked['nobits_placements'], {'.bss': 0x80003000})
        self.assertEqual(self.raw_path.read_bytes(), self.raw)

    def test_bad_guards_registers_delay_slots_and_destinations_are_rejected(self):
        text = self.obj.names.index('.text');rodata = self.obj.names.index('.rodata')
        for section, offset, value in [(text, 0, 0x2c810001), (text, 4, 0x10200000),
                                       (text, 8, 0x24040002), (text, 12, 0), (text, 20, 0),
                                       (text, 28, 0), (text, 32, 0x24020001),
                                       (rodata, 0, 0x9000ffff)]:
            changed = bytearray(self.raw);struct.pack_into('>I', changed, self.obj.headers[section][4] + offset, value)
            with self.subTest(section=section, offset=offset), self.assertRaises((ValueError, c.AnnotationError)):
                sdk.canonicalize(bytes(changed), self.bases, 5)
        with self.assertRaises(ValueError):sdk.canonicalize(self.raw, self.bases, 4)
        with self.assertRaises(c.AnnotationError):sdk.canonicalize(self.original, self.bases, 5)
        with self.assertRaises(c.AnnotationError):sdk.canonicalize(self.raw, {**self.bases, '.text': 0x15000000}, 5)

    def test_verifier_rejects_code_pointer_symbol_and_relocation_tampering(self):
        result, _ = sdk.canonicalize(self.raw, self.bases, 5);obj = c.Elf(result)
        text, rodata = obj.names.index('.text'), obj.names.index('.rodata')
        rel = obj.names.index('.rel.rodata')
        label = next(i for i,s in enumerate(obj.symbols) if s[5] == 0xfff1)
        edits = [(obj.headers[text][4], obj.word(text, 0) ^ 1), (obj.headers[rodata][4], 4),
                 (obj.headers[rel][4]+4, 2), (obj.headers[obj.symtab][4]+label*16+4, 0x10001000)]
        for at, value in edits:
            changed = bytearray(result);struct.pack_into('>I', changed, at, value)
            with self.subTest(at=at), self.assertRaises(c.AnnotationError):
                sdk.verify(self.raw, bytes(changed), self.bases, 5)

    def test_whole_link_rejects_wrong_code_placement_and_corrupted_runtime(self):
        result, _ = sdk.canonicalize(self.raw, self.bases, 5);path=self.directory/'canonical.o';path.write_bytes(result)
        with self.assertRaises(c.AnnotationError):
            sdk.verify_linked(self.raw_path,path,self.runtime_path.read_bytes(),{**self.bases,'.text':0x80001100},self.directory/'bad-base')
        runtime=bytearray(self.runtime_path.read_bytes());obj=c.Elf(bytes(runtime),2)
        runtime[obj.headers[obj.names.index('.rodata')][4]]^=1
        with self.assertRaises(c.AnnotationError):
            sdk.verify_linked(self.raw_path,path,bytes(runtime),self.bases,self.directory/'bad-runtime')

    def test_report_hook_requires_actual_archive_and_complete_reviewed_ownership(self):
        root = self.directory / 'checkout';output = root / 'report';output.mkdir(parents=True)
        (output / 'raw.o').write_bytes(self.raw)
        archive = root / 'build/us/lib/libultrare.a';archive.parent.mkdir(parents=True)
        archive.write_bytes(b'fixture archive')
        (root / 'build/us/conker.us.elf').write_bytes(self.runtime_path.read_bytes())
        runtime=c.Elf(self.runtime_path.read_bytes(),2)
        code=runtime.payload(runtime.names.index('.text'))
        digest=hashlib.sha256(runtime.payload(runtime.names.index('.rodata'))).hexdigest()
        unit = {'kind':'sdk','overlay':'main','archive':'libultrare','member':'fixture.o',
                'start':0x1000,'end':0x1000+len(code),'key':'main/fixture','base_path':'raw.o','complete':False,
                'data_ranges':[{'kind':'sdk_placement','owner':{'archive':'libultrare','member':'fixture.o'},
                                'evidence_reference':'config/profiles/us.yaml','section':'.rodata',
                                'start':0x80002000,'size':20,'sha256':digest}]}
        config = {'base_path':'raw.o','metadata':{'complete':False}}
        with patch.object(sdk,'OWNERS',{'fixture.o':5}), \
             patch.object(sdk.rom_span,'main_code',return_value=(code,0x80001000,'fixture')), \
             patch.object(sdk.subprocess,'check_output',return_value=self.raw):
            for key,value in [('size',16),('evidence_reference','unreviewed'),('sha256','0'*64),
                              ('owner',{'archive':'other','member':'fixture.o'})]:
                bad=copy.deepcopy(unit);bad['data_ranges'][0][key]=value
                with self.subTest(key=key), self.assertRaises(c.AnnotationError):
                    sdk.prepare_candidates([bad],[copy.deepcopy(config)],root,output)
            (output/'raw.o').write_bytes(b'stale')
            with self.assertRaisesRegex(c.AnnotationError,'actual archive'):
                sdk.prepare_candidates([unit],[config],root,output)
            (output/'raw.o').write_bytes(self.raw)
            sdk.prepare_candidates([unit],[config],root,output)
        self.assertEqual((output/'raw.o').read_bytes(),self.raw)
        self.assertFalse(unit['complete']);self.assertFalse(config['metadata']['complete'])
        self.assertTrue(unit['comparison_copy']['linked_verification']['raw_and_canonical_match_runtime'])


if __name__ == '__main__':
    unittest.main()
