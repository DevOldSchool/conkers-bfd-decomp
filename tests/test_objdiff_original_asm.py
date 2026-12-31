from pathlib import Path
import sys
import tempfile
import shutil
import subprocess
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import objdiff_original_asm as original


class OriginalAssemblyCompletionTests(unittest.TestCase):
    def setUp(self):
        self.spec = {'kind': 'original_asm', 'overlay': 'debugger', 'source': 'src/debugger/tlb.c',
                     'key': 'debugger/tlb', 'original_asm_members': ['f'], 'start': 0x1A20D8, 'end': 0x1A2178}
        self.member = {'symbol': 'f', 'source': self.spec['source'], 'overlay': 'debugger',
                       'regions': {'us': {'state': 'original_asm', 'symbol': 'f',
                                         'vram': '0x16003650', 'size_bytes': 160}}}

    def test_runtime_proof_is_required(self):
        with self.assertRaisesRegex(ValueError, 'runtime image'):
            original.qualify(self.spec, {}, ROOT)

    def test_partial_span_cannot_complete_unit(self):
        self.member['regions']['us']['size_bytes'] = 152
        with patch.object(original.state, 'load_json', return_value={'functions': [self.member]}), \
             patch.object(original.original_asm, 'validate_metadata'), \
             self.assertRaisesRegex(ValueError, 'complete unit'):
            original.qualify(self.spec, {'runtime.elf': 'hash'}, ROOT)

    def test_actual_canonical_placement_is_required(self):
        with patch.object(original.state, 'load_json', return_value={'functions': [self.member]}), \
             patch.object(original.original_asm, 'validate_metadata'), \
             patch.object(original.state, 'mapped_subsegments', return_value=[(0x1A20D8, 'c', 'debugger/tlb'), (0x1A2178, 'data', 'data')]), \
             self.assertRaisesRegex(ValueError, 'canonical ASM placement'):
            original.qualify(self.spec, {'runtime.elf': 'hash'}, ROOT)

    def test_fresh_original_assembly_failure_prevents_completion(self):
        with patch.object(original.state, 'load_json', return_value={'functions': [self.member]}), \
             patch.object(original.original_asm, 'validate_metadata'), \
             patch.object(original.state, 'mapped_subsegments', return_value=[(0x1A20D8, 'asm', 'debugger/tlb'), (0x1A2178, 'data', 'data')]), \
             patch.object(original.prepare_nonmatching_asm, 'materialize'), \
             patch.object(original.objdiff_targets, 'sha256', return_value='hash'), \
             patch.object(original.original_asm, 'verify', side_effect=ValueError('changed instruction')), \
             self.assertRaisesRegex(ValueError, 'changed instruction'):
            original.qualify(self.spec, {'runtime.elf': 'hash'}, ROOT)

    def test_verified_completion_records_maintained_candidate(self):
        import json
        with patch.object(original.state, 'load_json', return_value={'functions': [self.member]}), \
             patch.object(original.original_asm, 'validate_metadata'), \
             patch.object(original.state, 'mapped_subsegments', return_value=[(0x1A20D8, 'asm', 'debugger/tlb'), (0x1A2178, 'data', 'data')]), \
             patch.object(original.prepare_nonmatching_asm, 'materialize'), \
             patch.object(original.objdiff_targets, 'sha256', return_value='hash'), \
             patch.object(original.original_asm, 'verify', return_value={'span_sha256': 'hash'}), \
             patch.object(original.original_asm, 'require_unchanged_span'), \
             patch.object(original, 'prepare_candidate', return_value={
                 'base_path': 'debugger/tlb/base.o', 'candidate_origin': 'maintained_original_assembly',
                 'maintained_source_inputs': {'src/debugger/tlb.s': 'hash'},
                 'maintained_linked_inputs': {'build/us/asm/us/debugger/tlb.o': 'hash'}}):
            result = original.qualify(self.spec, {'runtime.elf': 'hash'}, ROOT)
        self.assertTrue(result['complete'])
        self.assertTrue(result['original_asm_completion_verified'])
        self.assertEqual(result['base_path'], 'debugger/tlb/base.o')
        self.assertEqual(result['source_inputs']['src/debugger/tlb.s'], 'hash')
        self.assertTrue(result['reference_inputs'])
        self.assertTrue(all(p.startswith('asm/') for p in result['reference_inputs']))
        self.assertFalse(any(p.startswith('asm/') for p in result['source_inputs']))
        json.dumps(result)


class MainMaintainedAssemblyTests(unittest.TestCase):
    """A main unit is an unnamed asm map entry whose object is named by ROM offset."""

    def setUp(self):
        self.spec = {'kind': 'original_asm', 'overlay': 'main', 'source': 'src/main/init_8120.c',
                     'key': 'main/008120', 'original_asm_members': ['f'], 'start': 0x8120, 'end': 0x8180}
        self.member = {'symbol': 'f', 'source': self.spec['source'], 'overlay': 'main',
                       'regions': {'us': {'state': 'original_asm', 'symbol': 'f',
                                         'vram': '0x80008120', 'size_bytes': 96}}}
        self.entries = [(0x8120, 'asm', None), (0x8180, 'c', 'main/init_8180')]

    def qualify(self, entries, **candidate):
        with patch.object(original.state, 'load_json', return_value={'functions': [self.member]}), \
             patch.object(original.original_asm, 'validate_metadata'), \
             patch.object(original.state, 'mapped_subsegments', return_value=entries), \
             patch.object(original.prepare_nonmatching_asm, 'materialize'), \
             patch.object(original.objdiff_targets, 'sha256', return_value='hash'), \
             patch.object(original.original_asm, 'verify', return_value={'span_sha256': 'hash'}), \
             patch.object(original.original_asm, 'require_unchanged_span'), \
             patch.object(original, 'prepare_candidate', return_value={
                 'base_path': 'main/008120/base.o', 'candidate_origin': 'maintained_original_assembly',
                 'maintained_source_inputs': {'src/main/init_8120.s': 'hash'},
                 'maintained_linked_inputs': {'build/us/asm/us/8120.o': 'hash'}, **candidate}):
            return original.qualify(self.spec, {'runtime.elf': 'hash'}, ROOT)

    def test_runtime_object_is_named_by_rom_offset(self):
        self.assertEqual(original.linked_object(self.spec), 'build/us/asm/us/8120.o')
        self.assertEqual(original.linked_object({'overlay': 'debugger', 'source': 'src/debugger/tlb.c'}),
                         'build/us/asm/us/debugger/tlb.o')
        self.assertEqual(original.linked_object({'source': 'src/debugger/tlb.c'}),
                         'build/us/asm/us/debugger/tlb.o')

    def test_unnamed_asm_placement_completes_the_unit(self):
        result = self.qualify(self.entries)
        self.assertTrue(result['complete'])
        self.assertEqual(result['source_inputs']['src/main/init_8120.s'], 'hash')
        self.assertEqual(result['linked_inputs']['build/us/asm/us/8120.o'], 'hash')

    def test_other_placements_are_rejected(self):
        for entries in ([(0x8120, 'c', None), (0x8180, 'c', 'x')],
                        [(0x8120, 'asm', 'main/init_8120'), (0x8180, 'c', 'x')],
                        [(0x8120, 'asm', None), (0x8160, 'c', 'x')],
                        [(0x8100, 'asm', None), (0x8180, 'c', 'x')]):
            with self.subTest(entries=entries), self.assertRaisesRegex(ValueError, 'canonical ASM placement'):
                self.qualify(entries)

    def test_members_must_cover_the_unit_in_main(self):
        self.member['regions']['us']['size_bytes'] = 88
        with self.assertRaisesRegex(ValueError, 'complete unit'):
            self.qualify(self.entries)
        self.member['regions']['us']['size_bytes'] = 96
        self.member['overlay'] = 'debugger'
        with self.assertRaisesRegex(ValueError, 'complete unit'):
            self.qualify(self.entries)

    def test_unknown_overlays_have_no_maintained_route(self):
        with self.assertRaisesRegex(ValueError, 'runtime image'):
            original.qualify({**self.spec, 'overlay': 'effects'}, {'runtime.elf': 'hash'}, ROOT)

    def test_game_unit_is_the_c_entry_of_its_source_built_from_the_maintained_file(self):
        self.spec.update(overlay='game', source='src/game/system/memory_fill_bytes.c', key='game/0A7770',
                         start=0xA7770, end=0xA7790)
        self.member.update(overlay='game', source='src/game/system/memory_fill_bytes.c')
        self.member['regions']['us'].update(vram='0x150A7770', size_bytes=32)
        self.assertEqual(original.linked_object(self.spec),
                         'build/game-integrated/us/src/game/system/memory_fill_bytes.o')
        good = [(0xA7770, 'c', 'game/system/memory_fill_bytes'), (0xA7790, 'c', 'game/math/matrix_to_fixed')]
        with patch.object(original.objdiff_targets, 'origin', return_value=0x15000000):
            self.assertTrue(self.qualify(good)['complete'])
            for entries in ([(0xA7770, 'asm', 'game/system/memory_fill_bytes'), (0xA7790, 'c', 'x')],
                            [(0xA7770, 'c', 'game/game_other'), (0xA7790, 'c', 'x')],
                            [(0xA7770, 'c', None), (0xA7790, 'c', 'x')],
                            [(0xA7770, 'c', 'game/system/memory_fill_bytes'), (0xA7780, 'c', 'x')]):
                with self.subTest(entries=entries), self.assertRaisesRegex(ValueError, 'canonical ASM placement'):
                    self.qualify(entries)

    def test_game_unit_may_end_with_the_text_data_its_map_entry_records(self):
        self.spec.update(overlay='game', source='src/game/animation/animation_joint_matrices.c', key='game/0A81A0',
                         start=0xA81A0, end=0xAA470)
        self.member.update(overlay='game', source='src/game/animation/animation_joint_matrices.c')
        self.member['regions']['us'].update(vram='0x150A81A0', size_bytes=0x1AA0)
        entries = [(0xA81A0, 'c', 'game/animation/animation_joint_matrices'), (0xAA470, 'c', 'game/collision/collision_box_face_outcode')]
        with patch.object(original.objdiff_targets, 'origin', return_value=0x15000000):
            with patch.object(original, 'owned_text_tail', return_value=0xA9C40):
                self.assertTrue(self.qualify(entries)['complete'])
            for tail in (None, 0xA9C3C, 0xA9C44):
                with self.subTest(tail=tail), patch.object(original, 'owned_text_tail', return_value=tail), \
                        self.assertRaisesRegex(ValueError, 'complete unit'):
                    self.qualify(entries)

    def test_text_data_entry_is_read_from_the_checked_in_map_only_in_its_exact_form(self):
        spec = {'overlay': 'game', 'source': 'src/game/animation/animation_joint_matrices.c', 'start': 0xA81A0, 'end': 0xAA470}
        # The checked-in map has exactly one such entry, for this unit.
        self.assertEqual(original.owned_text_tail(ROOT, spec), 0xA9C40)
        self.assertIsNone(original.owned_text_tail(ROOT, {
            'overlay': 'game', 'source': 'src/game/collision/collision_box_face_outcode.c', 'start': 0xAA470, 'end': 0xAA4D0}))
        self.assertEqual(len(original.OWNED_TEXT_TAIL.findall(
            (ROOT / 'config/game/us.yaml').read_text())), 1)
        own = '      - [0xA81A0, c, game/animation/animation_joint_matrices]\n'
        tail = ('      - {start: 0xA9C40, type: .data, name: game/animation/animation_joint_matrices, '
                'linker_section_order: .text, linker_section: .text}\n')
        entry = own + '      # A comment may lie between.\n\n' + tail
        for text, expected in (
            (entry, 0xA9C40),
            (own + tail, 0xA9C40),
            ('', None),
            (tail, None),
            (own + '      - [0xA9000, c, game/game_other]\n' + tail, None),
            (own + '      - {start: 0xA9000, type: .data, name: game/game_other, '
                   'linker_section_order: .text, linker_section: .text}\n' + tail, None),
            (own.replace('0xA81A0', '0xA81B0') + tail, None),
            (own.replace(', c,', ', asm,') + tail, None),
            (entry.replace('name: game/animation/animation_joint_matrices', 'name: game/collision/collision_box_face_outcode'), None),
            (entry.replace(', linker_section: .text', ''), None),
            (entry.replace('linker_section: .text}', 'linker_section: .data}'), None),
            (entry.replace('type: .data', 'type: data'), None),
            (entry.replace('0xA9C40', '0xA81A0'), None),
            (entry.replace('0xA9C40', '0xAA470'), None),
            (entry.replace('0xA9C40', '0xA9C42'), None),
            (entry + tail, None),
        ):
            with self.subTest(text=text), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                (root / 'config/game').mkdir(parents=True)
                (root / 'config/game/us.yaml').write_text('    subsegments:\n' + text)
                self.assertEqual(original.owned_text_tail(root, spec), expected)
                self.assertIsNone(original.owned_text_tail(root, {**spec, 'overlay': 'main'}))


@unittest.skipUnless(shutil.which('mips-linux-gnu-as') and shutil.which('mips-linux-gnu-ld'),
                     'requires pinned MIPS binutils')
class MaintainedAssemblyProofTests(unittest.TestCase):
    def test_candidate_instructions_padding_and_actual_runtime_are_verified(self):
        good = '.set noreorder\n.text\n.globl f\n.type f,@function\nf:\njr $ra\nnop\n.size f,.-f\n.word 0,0\n'
        for edit, runtime_changes, error in (
            (good, True, None),
            (good.replace('jr $ra', 'jr $t0'), True, 'differs from original bytes'),
            (good.replace('.word 0,0', '.word 1,0'), True, 'differs from original bytes'),
            (good.replace('jr $ra', 'jr $t0'), False, 'actual runtime linker input'),
            (good + '.word 0,0,0,0\n', True, 'full reviewed extent'),
            (good.replace('jr $ra', 'j unreviewed'), True, 'unreviewed external symbol'),
        ):
            with self.subTest(error=error), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                shutil.copy(ROOT / 'Makefile', root / 'Makefile')
                source = root / 'src/debugger/tlb.s'
                source.parent.mkdir(parents=True)
                (root / 'config/symbols').mkdir(parents=True)
                (root / 'config/symbols/us.txt').write_text('')
                (root / 'include').mkdir()
                linked = root / 'build/us/asm/us/debugger/tlb.o'
                linked.parent.mkdir(parents=True)
                source.write_text(edit if runtime_changes else good)
                subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', str(linked), 'src/debugger/tlb.s'], cwd=root, check=True)
                source.write_text(edit)
                spec = {'source': 'src/debugger/tlb.c', 'key': 'debugger/tlb',
                        'start': 0x1A20D8, 'end': 0x1A20E8, 'original_asm_members': ['f']}
                expected = bytes.fromhex('03e00008000000000000000000000000')
                with patch.object(original.rom_span, 'debugger_code',
                                  return_value=(expected, 0x16003650, 'checked-rom')):
                    if error:
                        with self.assertRaisesRegex(ValueError, error):
                            original.prepare_candidate(spec, root, root / 'report')
                    else:
                        result = original.prepare_candidate(spec, root, root / 'report')
                        self.assertEqual(result['maintained_assembly_proof']['bytes'], 16)
                        self.assertTrue(result['maintained_assembly_proof']['matches_original'])
                        self.assertEqual(result['assembly_source'], 'src/debugger/tlb.s')

    def test_unit_of_several_routines_is_proven_whole_with_each_member_placed(self):
        good = ('.set noreorder\n.text\n.globl f\nf:\njal g\nnop\njr $ra\nnop\n'
                '.globl g\ng:\njr $ra\nnop\nnop\nnop\n')
        rom = bytes.fromhex('0c00204c' '00000000' '03e00008' '00000000' '03e00008' '00000000'
                            '00000000' '00000000')
        for edit, offsets, error in (
            (good, [0, 16], None),
            (good, [0, 12], 'not at its registered address'),
            (good.replace('.globl g\ng:', 'g_moved:\n.globl g\ng = f'), [0, 16], 'not at its registered address'),
            (good.replace('jal g', 'jal f'), [0, 16], 'differs from original bytes'),
            (good + 'nop\n' * 4, [0, 16], 'full reviewed extent'),
            (good, None, 'registered offset of every member'),
            (good + '.data\n.word 1\n', [0, 16], 'unmapped allocated target section'),
        ):
            with self.subTest(error=error, offsets=offsets), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                shutil.copy(ROOT / 'Makefile', root / 'Makefile')
                source = root / 'src/main/init_8120.s'
                source.parent.mkdir(parents=True)
                (root / 'config/symbols').mkdir(parents=True)
                (root / 'config/symbols/us.txt').write_text('')
                (root / 'include').mkdir()
                linked = root / 'build/us/asm/us/8120.o'
                linked.parent.mkdir(parents=True)
                source.write_text(edit)
                subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', str(linked), 'src/main/init_8120.s'], cwd=root, check=True)
                spec = {'source': 'src/main/init_8120.c', 'key': 'main/008120', 'overlay': 'main',
                        'start': 0x8120, 'end': 0x8140, 'original_asm_members': ['f', 'g'],
                        **({'original_asm_member_offsets': offsets} if offsets else {})}
                with patch.object(original.rom_span, 'code_image',
                                  return_value=(b'\0' * 0x8120 + rom, 0x80000000, 'rom')):
                    if error:
                        with self.assertRaisesRegex(ValueError, error):
                            original.prepare_candidate(spec, root, root / 'report')
                    else:
                        result = original.prepare_candidate(spec, root, root / 'report')
                        self.assertEqual(result['maintained_assembly_proof']['bytes'], 32)

    def test_game_unit_text_data_must_start_at_a_label_and_equal_the_rom(self):
        good = ('.set noreorder\n.text\n.globl f\nf:\njr $ra\nnop\n'
                '.globl table\ntable:\n.word 1, 2\n.size f, . - f\n')
        rom = bytes.fromhex('03e00008' '00000000' '00000001' '00000002')
        entry = ('      - [0xA0000, c, game/game_X]\n'
                 '      - {start: 0xA0008, type: .data, name: game/game_X, '
                 'linker_section_order: .text, linker_section: .text}\n')
        for edit, map_text, error in (
            (good, entry, None),
            (good.replace('.globl table\ntable:\n', ''), entry, 'does not label its text data'),
            (good.replace('.globl table\ntable:\n.word 1, 2', '.word 1\n.globl table\ntable:\n.word 2'),
             entry, 'does not label its text data'),
            (good.replace('.word 1, 2', '.word 1, 3'), entry, 'differs from original bytes'),
            (good, entry.replace('0xA0008', '0xA000C'), 'does not label its text data'),
        ):
            with self.subTest(error=error, edit=edit), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                shutil.copy(ROOT / 'Makefile', root / 'Makefile')
                source = root / 'src/game/game_X.s'
                source.parent.mkdir(parents=True)
                (root / 'config/symbols').mkdir(parents=True)
                (root / 'config/symbols/us.txt').write_text('')
                (root / 'config/game').mkdir(parents=True)
                (root / 'config/game/us.yaml').write_text('    subsegments:\n' + map_text)
                (root / 'include').mkdir()
                linked = root / 'build/game-integrated/us/src/game/game_X.o'
                linked.parent.mkdir(parents=True)
                source.write_text(edit)
                subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', str(linked), 'src/game/game_X.s'], cwd=root, check=True)
                spec = {'source': 'src/game/game_X.c', 'key': 'game/0A0000', 'overlay': 'game',
                        'start': 0xA0000, 'end': 0xA0010, 'original_asm_members': ['f'],
                        'original_asm_member_offsets': [0]}
                with patch.object(original.rom_span, 'code_image',
                                  return_value=(b'\0' * 0xA0000 + rom, 0x15000000, 'rom')):
                    if error:
                        with self.assertRaisesRegex(ValueError, error):
                            original.prepare_candidate(spec, root, root / 'report')
                    else:
                        result = original.prepare_candidate(spec, root, root / 'report')
                        self.assertEqual(result['maintained_assembly_proof']['bytes'], 16)

    def test_address_label_relocations_still_require_exact_rom_bytes(self):
        source_text = ('.set noreorder\n.text\n.globl f\n.type f,@function\nf:\n'
                       'lui $t0,%hi(D_160038AC)\naddiu $t0,$t0,%lo(D_160038AC)\n'
                       'jr $ra\nnop\n.size f,.-f\n')
        for name, matches in [('D_160038AC', True), ('D_160038B0', False)]:
            with self.subTest(name=name), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                shutil.copy(ROOT / 'Makefile', root / 'Makefile')
                source = root / 'src/debugger/tlb.s'
                source.parent.mkdir(parents=True)
                source.write_text(source_text.replace('D_160038AC', name))
                (root / 'config/symbols').mkdir(parents=True)
                (root / 'config/symbols/us.txt').write_text('')
                (root / 'include').mkdir()
                linked = root / 'build/us/asm/us/debugger/tlb.o'
                linked.parent.mkdir(parents=True)
                subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                    '-I', 'include', '-o', str(linked), 'src/debugger/tlb.s'], cwd=root, check=True)
                spec = {'source': 'src/debugger/tlb.c', 'key': 'debugger/tlb',
                        'start': 0x1A20D8, 'end': 0x1A20E8, 'original_asm_members': ['f']}
                expected = bytes.fromhex('3c081600250838ac03e0000800000000')
                with patch.object(original.rom_span, 'debugger_code',
                                  return_value=(expected, 0x16003650, 'checked-rom')):
                    if matches:
                        self.assertTrue(original.prepare_candidate(spec, root, root / 'report')
                                        ['maintained_assembly_proof']['matches_original'])
                    else:
                        with self.assertRaisesRegex(ValueError, 'differs from original bytes'):
                            original.prepare_candidate(spec, root, root / 'report')

    def test_missing_maintained_source_cannot_use_generated_fallback(self):
        with tempfile.TemporaryDirectory() as tmp, self.assertRaisesRegex(ValueError, 'missing'):
            original.prepare_candidate({'source': 'src/debugger/tlb.c'}, Path(tmp), Path(tmp) / 'report')

class MainOwnDataPlacementTests(unittest.TestCase):
    """A main unit's own data is admitted only at the address the canonical map links it at."""

    def test_placements_are_read_from_the_canonical_map(self):
        self.assertEqual(original.own_data_placement(ROOT, {'overlay': 'main', 'start': 0x6240}),
                         {'.rodata': 0x8002C0C0})
        self.assertEqual(original.own_data_placement(ROOT, {'overlay': 'main', 'start': 0x71D0}),
                         {'.data': 0x8002AC70})
        for start in (0x5AB0, 0x8120, 0x240):
            with self.subTest(start=hex(start)):
                self.assertEqual(original.own_data_placement(ROOT, {'overlay': 'main', 'start': start}), {})

    def test_other_objects_and_sections_are_not_picked_up(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'config/profiles').mkdir(parents=True)
            (root / 'config/profiles/us.yaml').write_text(
                '      - {start: 0x2C000, type: .rodata, name: 16240, linker_section_order: .data}\n'
                '      - {start: 0x2C100, type: .rodata, name: main/init_6240}\n'
                '      - [0x6240, asm]\n')
            self.assertEqual(original.own_data_placement(root, {'overlay': 'main', 'start': 0x6240}), {})
            self.assertEqual(original.own_data_placement(root, {'overlay': 'main', 'start': 0x16240}),
                             {'.rodata': 0x8002C000})


class GameOwnDataPlacementTests(unittest.TestCase):
    """A GAME unit's own .data and .rodata are admitted only at the address the link script places them at."""

    def test_data_and_rodata_placements_are_read_from_the_link_script(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'config/game').mkdir(parents=True)
            (root / 'config/game/us-rodata.ld').write_text(
                '    .game_rodata_dae50 0x8009F740 (INFO) : SUBALIGN(4) { *random_and_approximate_length.o(.rodata) }\n'
                '    .game_rodata_DAE50_data 0x800885B0 (INFO) : SUBALIGN(4) { *random_and_approximate_length.o(.data) }\n'
                '    .game_rodata_dafa0_data 0x800885C0 (INFO) : SUBALIGN(4) { *event_script_interpreter.o(.data) }\n'
                '    .game_rodata_df260 0x8009F8D0 (INFO) : SUBALIGN(4) { *grayscale_from_green.o(.rodata) }\n'
                '    .game_rodata_1dae50 0x80090000 (INFO) : SUBALIGN(4) { *game_1DAE50.o(.rodata) }\n'
                '    .game_rodata_d0960_10 0x80091000 (INFO) : SUBALIGN(4) { *zone_cylinder_intersection.o(.rodata.game_10) }\n')
            def placement(unit):
                return original.own_data_placement(root, {'overlay': 'game', 'source': f'src/game/{unit}.c'})
            self.assertEqual(placement('random_and_approximate_length'), {'.data': 0x800885B0, '.rodata': 0x8009F740})
            self.assertEqual(placement('event_script_interpreter'), {'.data': 0x800885C0})
            self.assertEqual(placement('grayscale_from_green'), {'.rodata': 0x8009F8D0})
            # Another unit's line, and a part of a section, place nothing.
            self.assertEqual(placement('zone_cylinder_intersection'), {})
            self.assertEqual(placement('memory_fill_bytes'), {})

    def test_two_placements_of_one_section_are_an_error(self):
        for section, name in (('.data', 'dae50_data'), ('.rodata', 'dae50')):
            with self.subTest(section=section), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                (root / 'config/game').mkdir(parents=True)
                (root / 'config/game/us-rodata.ld').write_text(''.join(
                    f'    .game_rodata_{prefix}{name} {address} (INFO) : SUBALIGN(4) {{ *random_and_approximate_length.o({section}) }}\n'
                    for prefix, address in (('', '0x8009F740'), ('other_', '0x8009F750'))))
                with self.assertRaisesRegex(ValueError, 'random_and_approximate_length: 2 whole-section placements'):
                    original.own_data_placement(root, {'overlay': 'game', 'source': 'src/game/math/random_and_approximate_length.c'})

    def test_the_checked_in_script_places_the_constants_of_the_maintained_files(self):
        expected = {
            'collision/collision_surfaces': 0x8009F680,
            'rendering/visibility_triangle_filter': 0x8009F690,
            'rendering/view_box_and_visibility': 0x8009F6A0,
            'math/matrix_rotate_fixed': 0x8009F6B0,
            'math/matrix_rotate': 0x8009F6C0,
            'animation/animation_joint_matrices': 0x8009F6D0,
            'collision/collision_box_and_triangle_tests': 0x8009F6E0,
            'collision/actor_triangle_push_and_ledge': 0x8009F6F0,
            'math/math_sin_cos': 0x8009F710,
            'math/random_and_approximate_length': 0x8009F740,
            'effects/screen/grayscale_from_green': 0x8009F8D0,
        }
        for unit, address in expected.items():
            with self.subTest(unit=unit):
                found = original.own_data_placement(ROOT, {'overlay': 'game', 'source': f'src/game/{unit}.c'})
                self.assertEqual(found.get('.rodata'), address)
                self.assertIn('.section .rodata', (ROOT / f'src/game/{unit}.s').read_text())
        self.assertEqual(original.own_data_placement(ROOT, {'overlay': 'game', 'source': 'src/game/math/random_and_approximate_length.c'}),
                         {'.data': 0x800885B0, '.rodata': 0x8009F740})
        self.assertEqual(original.own_data_placement(ROOT, {'overlay': 'game', 'source': 'src/game/system/memory_fill_bytes.c'}), {})


class SharedAssemblerSettingsTests(unittest.TestCase):
    def test_report_target_obeys_make_assembler_and_flags(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            fake = root / 'assembler.py'
            fake.write_text('import sys\nfrom pathlib import Path\nPath("args").write_text(" ".join(sys.argv[1:]))\n')
            result = subprocess.run(['make', '-f', str(ROOT / 'Makefile'), 'assemble-maintained',
                                     'AS=' + sys.executable + ' ' + str(fake), 'ASFLAGS=--changed-flag',
                                     'MAINTAINED_SOURCE=source.s', 'MAINTAINED_OBJECT=candidate.o'],
                                    cwd=root, text=True, capture_output=True)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual((root / 'args').read_text(), '--changed-flag -o candidate.o source.s')
