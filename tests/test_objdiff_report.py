from __future__ import annotations

import json
import io
import sys
import tempfile
from pathlib import Path
import unittest
from unittest.mock import MagicMock, patch
from contextlib import ExitStack, redirect_stdout

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import objdiff_report as report


class CoveragePlanTests(unittest.TestCase):
    def test_original_assembly_reuses_fresh_data_runtime_proof(self):
        path = 'build/us/original-assets/conker.us.elf'
        unit = {'kind': 'source_placement', 'overlay': 'debugger',
                'data_completion_verified': True, 'linked_inputs': {path: 'checked'}}
        self.assertEqual(report.debugger_runtime_from_data([unit]), {path: 'checked'})
        for units in ([], [{**unit, 'data_completion_verified': False}],
                      [{**unit, 'linked_inputs': {}}],
                      [unit, {**unit, 'linked_inputs': {path: 'different'}}]):
            with self.subTest(units=units), self.assertRaisesRegex(ValueError, 'fresh debugger'):
                report.debugger_runtime_from_data(units)

    def test_main_original_assembly_reuses_the_one_runtime_image_proof(self):
        path = 'build/us/original-assets/conker.us.elf'
        unit = {'kind': 'source_placement', 'overlay': 'debugger',
                'data_completion_verified': True, 'linked_inputs': {path: 'checked'}}
        self.assertEqual(report.runtime_from_data([unit], 'main'), {path: 'checked'})
        for units in ([], [{**unit, 'data_completion_verified': False}],
                      [{**unit, 'linked_inputs': {}}], [{**unit, 'overlay': 'main'}],
                      [unit, {**unit, 'linked_inputs': {path: 'different'}}]):
            with self.subTest(units=units), self.assertRaisesRegex(ValueError, 'fresh main'):
                report.runtime_from_data(units, 'main')
        with self.assertRaisesRegex(ValueError, 'no runtime image proof'):
            report.runtime_from_data([unit], 'effects')

    def test_game_original_assembly_needs_the_integrated_code_to_equal_the_rom(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            directory = root / 'build/game-integrated/us'
            directory.mkdir(parents=True)
            (directory / 'conker.game.us.integrated.elf').write_bytes(b'elf')
            (directory / 'conker.game.us.integrated.bin').write_bytes(b'code')
            with patch.object(report, 'ROOT', root), patch.object(report, 'OUTPUT', root / 'out'), \
                 patch.object(report.objdiff_data_targets, 'run_logged') as build, \
                 patch('rom_span.game_code', return_value=(b'code', 0x15000000, 'rom')):
                proof = report.runtime_from_data([], 'game')
                self.assertEqual(sorted(proof), ['build/game-integrated/us/conker.game.us.integrated.bin',
                                                 'build/game-integrated/us/conker.game.us.integrated.elf'])
                self.assertIn('game-integrated', build.call_args.args[0])
            with patch.object(report, 'ROOT', root), patch.object(report, 'OUTPUT', root / 'out'), \
                 patch.object(report.objdiff_data_targets, 'run_logged'), \
                 patch('rom_span.game_code', return_value=(b'other', 0x15000000, 'rom')), \
                 self.assertRaisesRegex(ValueError, 'fresh integrated GAME code proof'):
                report.runtime_from_data([], 'game')

    def test_unassigned_gaps_remain_in_denominator(self):
        plan = report.partition(0, 40, [{'start': 8, 'end': 20, 'kind': 'source'}], [4, 24, 32])
        self.assertEqual([(u['start'],u['end']) for u in plan],
                         [(0,4),(4,8),(8,20),(20,24),(24,32),(32,40)])
        self.assertEqual(sum(u['end']-u['start'] for u in plan), 40)

    def test_overlap_cannot_double_count_source_and_sdk(self):
        with self.assertRaisesRegex(ValueError, 'overlapping'):
            report.partition(0, 40, [{'start':0,'end':24}, {'start':20,'end':40}], [])

    def test_out_of_range_unit_is_rejected(self):
        with self.assertRaises(ValueError):
            report.partition(0, 40, [{'start':8,'end':44}], [])

    def test_entire_unknown_range_is_kept(self):
        self.assertEqual(report.partition(8, 24, [], []), [{'start':8,'end':24,'kind':'unassigned'}])

    def test_repository_plan_covers_all_cpu_ranges(self):
        plan = report.plan()
        ranges = report.state.validate_code_ranges(report.state.load_json(report.state.OVERLAYS_FILE))
        for overlay in ('main', 'game', 'debugger'):
            units = [u for u in plan if u['overlay']==overlay]
            start,end = ranges[overlay]['us']
            self.assertEqual(units[0]['start'], start)
            self.assertEqual(units[-1]['end'], end)
            self.assertTrue(all(a['end']==b['start'] for a,b in zip(units,units[1:])))
            self.assertEqual(sum(u['end']-u['start'] for u in units), end-start)


    def test_debugger_scaffolds_have_no_implicit_source_ownership(self):
        load_json = report.state.load_json
        def empty_inventory(path):
            if path == report.state.FUNCTIONS_FILE:
                return {'functions': []}
            if path == report.state.SOURCE_UNITS_FILE:
                return {'source_units': []}
            return load_json(path)
        with patch.object(report.state, 'load_json', side_effect=empty_inventory):
            units = [u for u in report.plan() if u['overlay'] == 'debugger']
        self.assertEqual([(u['start'], u['end']) for u in units],
                         [(0x19EA88, 0x1A0558), (0x1A0558, 0x1A20D8), (0x1A20D8, 0x1A2178)])
        self.assertTrue(all(u['kind'] == 'unassigned' and not u.get('complete')
                            and 'source' not in u for u in units))

    def test_prepared_debugger_missing_code_keeps_denominator_without_credit(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp) / 'report'
            specs, targets = [], {}
            for overlay in ('main', 'game', 'debugger'):
                key = overlay + '/000000'
                specs.append({'key': key, 'overlay': overlay, 'start': 0, 'end': 4,
                              'kind': 'unassigned'})
                directory = output / 'targets' / overlay
                directory.mkdir(parents=True)
                (directory / 'targets.bin').write_bytes(bytes.fromhex('03e00008'))
                targets[key] = {'path': f'targets/{overlay}/target.o', 'source': 'target.s',
                                'sha256': 'checked', 'text_bytes': 4}
            symbols = {'f': {'address': 0, 'size': 4, 'hidden': False}}
            with ExitStack() as stack:
                reference = stack.enter_context(patch.object(report, 'ensure_reference'))
                data_prepared = stack.enter_context(patch.object(
                    report, 'prepare_data', side_effect=lambda: (
                        self.assertTrue(reference.called), ([], [], {}))[1]))
                for context in (
                    patch.object(report, 'ROOT', Path(tmp)), patch.object(report, 'OUTPUT', output),
                    patch.object(report, 'plan', return_value=specs),
                    patch.object(report.objdiff_targets, 'prepare', return_value=(targets, {})),
                    patch.object(report, 'digest_files', return_value='inputs'),
                    patch.object(report.objdiff_ownership, 'verify_grouped_images'),

                    patch.object(report, 'prepare_font', return_value=(
                        {'size': 8, 'report_code_bytes': 0, 'report_data_bytes': 8},
                        {'name': 'assets/font', 'metadata': {'complete': False}})),
                    patch.object(report, 'prepare_textures', return_value=(
                        [{'size': 4, 'report_code_bytes': 0, 'report_data_bytes': 4},
                         {'size': 6, 'report_code_bytes': 0, 'report_data_bytes': 6}],
                        [{'name': 'assets/flat/textures/1063', 'metadata': {'complete': False}},
                         {'name': 'assets/flat/textures/1064', 'metadata': {'complete': False}}])),
                    patch.object(report, 'prepare_models', return_value=(
                        [{'size': 5, 'report_code_bytes': 0, 'report_data_bytes': 5}],
                        [{'name': 'assets/models/bank03/0003', 'metadata': {'complete': False}}])),
                    patch.object(report, 'prepare_adpcm', return_value=([], [])),
                    patch.object(report, 'prepare_asset_directories', return_value=([], [])),
                    patch.object(report, 'prepare_model_alignment', return_value=([], [])),
                    patch.object(report, 'prepare_save_layout', return_value=([], [])),
                    patch.object(report, 'prepare_camera_tracks', return_value=([], [])),
                    patch.object(report, 'prepare_morph_target', return_value=([], [])),
                    patch.object(report, 'prepare_menu_text', return_value=([], [])),
                    patch.object(report, 'prepare_dialogue', return_value=([], [])),
                    patch.object(report, 'prepare_scene_headers', return_value=([], [])),
                    patch.object(report, 'prepare_spawn_records', return_value=([], [])),
                    patch.object(report, 'prepare_character_defaults', return_value=([], [])),
                    patch.object(report, 'prepare_chapter_scenes', return_value=([], [])),
                    patch.object(report, 'prepare_actor_sounds', return_value=([], [])),
                    patch.object(report, 'prepare_backdrop_tiles', return_value=([], [])),
                    patch.object(report, 'prepare_small_storage', return_value=([], [])),
                    patch.object(report, 'prepare_navigation_variants', return_value=([], [])),
                    patch.object(report, 'prepare_audio_bank17_layout', return_value=([], [])),
                    patch.object(report, 'prepare_model_placements', return_value=([], [])),
                    patch.object(report, 'prepare_scene_structures', return_value=([], [])),
                    patch.object(report, 'prepare_bank_indexes', return_value=([], [])),
                    patch.object(report, 'prepare_direct_models', return_value=([], [])),
                    patch.object(report, 'prepare_duplicate_models', return_value=([], [])),
                    patch.object(report, 'prepare_unreferenced_normal_models', return_value=([], [])),
                    patch.object(report, 'prepare_collision_controls', return_value=([], [])),
                    patch.object(report, 'prepare_animation_programs', return_value=([], [])),
                    patch.object(report, 'prepare_mp3_layout', return_value=([], [])),
                    patch.object(report, 'prepare_sound_bank', return_value=([], [])),
                    patch.object(report, 'prepare_animation_controls', return_value=([], [])),
                    patch.object(report, 'prepare_scripts', return_value=([], [])),
                    patch.object(report, 'prepare_events', return_value=([], [])),
                    patch.object(report, 'prepare_sprites', return_value=([], [])),
                    patch.object(report, 'prepare_visibility', return_value=([], [])),
                    patch.object(report, 'prepare_animation_clips', return_value=([], [])),
                    patch.object(report, 'prepare_scene_fields', return_value=([], [])),
                    patch.object(report, 'prepare_scene_volumes', return_value=([], [])),
                    patch.object(report, 'prepare_animation_bank', return_value=([], [])),
                    patch.object(report, 'prepare_routes', return_value=([], [])),
                    patch.object(report, 'prepare_morphs', return_value=([], [])),
                    patch.object(report, 'prepare_mp3_spectral', return_value=([], [])),
                    patch.object(report, 'prepare_mp3_tables', return_value=([], [])),
                    patch.object(report, 'prepare_sequences', return_value=([], [])),
                    patch.object(report.objdiff_data_targets, 'prebuild_asset_objects'),
                    patch.object(report, 'prepare_storage', return_value=(
                        [{'kind': 'unreconstructed_asset', 'size': 7, 'report_code_bytes': 0,
                          'report_data_bytes': 7, 'complete': False}],
                        [{'name': 'assets/storage/flat/unreconstructed', 'metadata': {'complete': False}}],
                        {'stored_asset_bytes': 30})),
                    patch.object(report, 'elf_text_symbols', side_effect=lambda _: (
                        self.assertTrue(data_prepared.called), symbols)[1]),
                ):
                    stack.enter_context(context)
                run = stack.enter_context(patch.object(report.subprocess, 'run'))
                report.prepare()
            run.assert_not_called()
            config = json.loads((output / 'objdiff.json').read_text())
            coverage = json.loads((output / 'coverage.json').read_text())
            debugger = next(u for u in config['units'] if u['name'].startswith('debugger/'))
            self.assertNotIn('base_path', debugger)
            self.assertFalse(debugger['metadata']['complete'])
            self.assertEqual(debugger['metadata']['progress_categories'], ['debugger', 'project'])
            self.assertEqual(config['progress_categories'], [
                {'id': 'main', 'name': 'Main executable'},
                {'id': 'game', 'name': 'Game overlay'},
                {'id': 'debugger', 'name': 'Debugger overlay'},
                {'id': 'project', 'name': 'Project code'},
                {'id': 'sdk', 'name': 'SDK libraries'},
                {'id': 'data', 'name': 'Data'},
                {'id': 'original_assembly', 'name': 'Original assembly'},
                {'id': 'object_padding', 'name': 'Object padding'},
                {'id': 'data_file_padding', 'name': 'Padding after data-only files'},
                {'id': 'literal_padding', 'name': 'Padding behind literals'},
                {'id': 'assembly_padding', 'name': 'Alignment in maintained assembly'},
            ])
            self.assertEqual(coverage['mapped_code_bytes'], 12)
            self.assertEqual(coverage['expected_code_bytes'], 12)
            self.assertEqual(coverage['stored_asset_bytes'], 30)
            native = {'version': 2, 'measures': {'total_code': '12', 'total_data': '30'}, 'units': [
                {'name': u['name'], 'measures': {'total_code': '0', 'total_data': '8'}
                 if u['name'] == 'assets/font' else {'total_code': '0', 'total_data': '4'}
                 if u['name'] == 'assets/flat/textures/1063' else {'total_code': '0', 'total_data': '6'}
                 if u['name'] == 'assets/flat/textures/1064' else {'total_code': '0', 'total_data': '5'}
                 if u['name'] == 'assets/models/bank03/0003' else {'total_code': '0', 'total_data': '7'}
                 if u['name'] == 'assets/storage/flat/unreconstructed' else {'total_code': '4'}} for u in config['units']]}
            report.validate_report(native, coverage, config)
            stored = next(u for u in native['units'] if u['name'].endswith('/unreconstructed'))
            stored['measures']['matched_data'] = '7'
            with self.assertRaisesRegex(ValueError, 'without a matching candidate'):
                report.validate_report(native, coverage, config)
            stored['measures']['matched_data'] = '0'
            remainder = next(u for u in config['units'] if u['name'].endswith('/unreconstructed'))
            remainder['base_path'] = 'raw-copy.o'
            with self.assertRaisesRegex(ValueError, 'unreconstructed storage'):
                report.validate_report(native, coverage, config)


class SymbolMappingTests(unittest.TestCase):
    def test_a_weak_alias_maps_to_the_sized_function(self):
        def symbol(address, size):
            return {'address': address, 'size': size, 'type': 2, 'hidden': False}
        target = {'bzero': symbol(0, 156), 'func_80022E00': symbol(160, 8), 'osGetTime': symbol(176, 8)}
        member = {'bzero': symbol(0, 0), '_bzero': symbol(0, 156), 'blkclr': symbol(0, 0),
                  'osStopThread': symbol(160, 8), 'osGetTime': symbol(176, 8), '__osGetTime': symbol(176, 8)}
        self.assertEqual(report.symbol_mappings(target, member),
                         {'bzero': '_bzero', 'func_80022E00': 'osStopThread'})


class NativeReportValidationTests(unittest.TestCase):
    def test_generation_uses_canonical_progress_without_any_saved_summary(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            output = root / 'build/us/objdiff-report'
            (root / 'toolchain').mkdir()
            (root / 'toolchain/tools.lock.json').write_text(json.dumps({'objdiff_cli': {
                'version': 'test', 'assets': {'official': 'test'}}}))
            coverage = {'scope': 'synthetic', 'expected_code_bytes': 0,
                        'mapped_code_bytes': 0, 'excluded_zero_bytes': 0,
                        'target_method': 'synthetic', 'target_verification': {},
                        'compile_errors': [], 'units': []}
            native = {'version': 2, 'measures': {'total_code': '0'}, 'units': []}
            def run(command, **kwargs):
                if 'objdiff-report-prepare' in command:
                    (output / 'coverage.json').write_text(json.dumps(coverage))
                    (output / 'objdiff.json').write_text('{"units": []}')
                elif 'generate' in command:
                    (output / 'report.json').write_text(json.dumps(native))
            expected = report.state.summary(report.state.validate_project()[1])['code_bytes']['regions']['us']
            printed = io.StringIO()
            with patch.object(report, 'ROOT', root), patch.object(report, 'OUTPUT', output), \
                    patch.object(report, 'input_fingerprint', return_value='stable-inputs'), \
                    patch.object(report.subprocess, 'check_output', return_value='a' * 40), \
                    patch.object(report.subprocess, 'run', side_effect=run) as commands, redirect_stdout(printed):
                self.assertEqual(0, report.generate(Path('/synthetic/objdiff')))
                prepare = commands.call_args_list[0].args[0]
                self.assertEqual(prepare[1:], ['objdiff-report-prepare'])
                self.assertEqual(0, report.generate(Path('/synthetic/objdiff'), fresh=True))
                self.assertEqual(commands.call_args_list[3].args[0][1:], ['objdiff-report-prepare', '--fresh'])
            # The log gets a short summary; the full validation document goes to disk only.
            lines = printed.getvalue().splitlines()
            self.assertLess(len(lines), 30)
            self.assertTrue(lines[0].startswith('objdiff report: profile us, revision aaaaaaaaaaaa'))
            self.assertIn('  compile errors: 0', lines)
            self.assertNotIn('"snapshot_schema"', printed.getvalue())
            self.assertIn('validation.json', printed.getvalue())
            self.assertFalse((root / 'progress/summary.json').exists())
            self.assertFalse((root / 'build/progress/summary.json').exists())
            validation = json.loads((output / 'validation.json').read_text())
            self.assertEqual(expected, validation['existing_progress'])
            self.assertEqual('test', validation['native_toolchain']['version'])
            self.assertEqual(1, validation['snapshot_schema'])
            self.assertEqual('us', validation['profile'])
            self.assertEqual('a' * 40, validation['git_revision'])
            self.assertIn('source_dirty', validation)

    def test_object_padding_needs_its_proof_a_full_match_and_a_reconciled_total(self):
        import copy
        config = {'units': [{'name': 'game/data/80082B34', 'base_path': 'b.o', 'metadata': {
            'complete': False, 'progress_categories': ['game', 'data', 'object_padding']}}]}
        spec = {'kind': 'unassigned', 'overlay': 'game', 'start': 0x80082B34, 'end': 0x80082B40,
                'report_code_bytes': 0, 'report_data_bytes': 12, 'base_path': 'b.o',
                'candidate_origin': 'object_padding',
                'padding_proof': {'bytes': 12, 'piece_offset': 0, 'piece_size': 20, 'section_size': 32,
                                  'owner_source': 'src/game/game_1.c', 'probe': 'p.o'}}
        coverage = {'units': [spec], 'expected_code_bytes': 0, 'mapped_code_bytes': 0,
                    'excluded_zero_bytes': 0, 'expected_data_bytes': 12, 'unassigned_data_bytes': 12,
                    'object_padding': {'ranges': 1, 'bytes': 12}}
        measures = {'total_data': '12', 'matched_data': '12'}
        native = {'version': 2, 'measures': measures,
                  'units': [{'name': 'game/data/80082B34', 'measures': dict(measures)}]}
        report.validate_report(native, coverage, config)
        unmatched = copy.deepcopy(native)
        unmatched['measures']['matched_data'] = unmatched['units'][0]['measures']['matched_data'] = '8'
        with self.assertRaisesRegex(ValueError, 'differs from the independent ROM reference'):
            report.validate_report(unmatched, coverage, config)
        with self.assertRaisesRegex(ValueError, 'padding total'):
            report.validate_report(native, {**coverage, 'object_padding': {'bytes': 8}}, config)
        with self.assertRaisesRegex(ValueError, 'requires a padding proof'):
            report.validate_report(native, {**coverage, 'units': [{**spec, 'padding_proof': None}]}, config)
        with patch.object(report.objdiff_padding, 'verify_recorded', side_effect=ValueError('rechecked')):
            with self.assertRaisesRegex(ValueError, 'rechecked'):
                report.validate_report(native, coverage, config, root=Path('/synthetic'))
        # The same range after a data-only file has a label and a total of its own.
        proof = {**spec['padding_proof'], 'owner_source': 'src/game/data/game_data_1.c'}
        after = {**coverage, 'units': [{**spec, 'padding_proof': proof}],
                 'object_padding': {'bytes': 0, 'after_data_only_files': {'ranges': 1, 'bytes': 12}}}
        with self.assertRaisesRegex(ValueError, 'labelled'):
            report.validate_report(native, after, config)
        labelled = copy.deepcopy(config)
        labelled['units'][0]['metadata']['progress_categories'][-1] = 'data_file_padding'
        report.validate_report(native, after, labelled)
        with self.assertRaisesRegex(ValueError, 'padding total'):
            report.validate_report(native, {**after, 'object_padding': {'bytes': 12}}, labelled)
        # So do the two groups of the ruling of 2026-12-25.
        for group, category, key in (('literal_pool_end', 'literal_padding', 'behind_literals'),
                                     ('maintained_assembly', 'assembly_padding', 'in_maintained_assembly')):
            grouped = {**coverage, 'units': [{**spec, 'padding_proof': {**spec['padding_proof'], 'group': group}}],
                       'object_padding': {'bytes': 0, key: {'ranges': 1, 'bytes': 12}}}
            labelled['units'][0]['metadata']['progress_categories'][-1] = category
            report.validate_report(native, grouped, labelled)
            self.assertEqual(report.padding_bytes(grouped), 12)
            with self.assertRaisesRegex(ValueError, 'padding total'):
                report.validate_report(native, {**grouped, 'object_padding': {'bytes': 12}}, labelled)
            with self.assertRaisesRegex(ValueError, 'labelled'):
                report.validate_report(native, grouped, config)
        # The figure without padding stays readable next to the total.
        validation = {'profile': 'us', 'git_revision': 'a' * 40, 'native_toolchain': {},
                      'preparation_seconds': 0, 'report_and_validation_seconds': 0, 'report_sha256': ''}
        native['measures']['matched_data'] = '112'
        text = '\n'.join(report.summary_lines(validation, coverage, native))
        self.assertIn('matched 112 / 12 bytes, of which object padding 12, padding after data-only files 0, '
                      'padding behind literals 0 and alignment in maintained assembly 0 (without all four 100)', text)

    def test_original_assembly_credit_requires_maintained_source_and_native_match(self):
        import copy
        config = {'units': [{'name': 'tlb', 'base_path': 'base.o', 'metadata': {
            'complete': True, 'source_path': 'src/debugger/tlb.s',
            'progress_categories': ['debugger', 'original_assembly']}}]}
        spec = {'kind': 'original_asm', 'report_code_bytes': 152, 'report_data_bytes': 0,
                'start': 0, 'end': 160, 'base_path': 'base.o', 'assembly_source': 'src/debugger/tlb.s',
                'candidate_origin': 'maintained_original_assembly',
                'complete': True, 'original_asm_completion_verified': True,
                'maintained_assembly_proof': {'bytes': 160, 'matches_original': True},
                'original_asm_proofs': {'tlb': {'span_sha256': 'checked'}},
                'source_inputs': {'src/debugger/tlb.s': 'checked'}, 'linked_inputs': {'runtime.elf': 'checked'}}
        coverage = {'units': [spec], 'expected_code_bytes': 152, 'mapped_code_bytes': 160,
                    'excluded_zero_bytes': 8}
        measures = {'total_code': '152', 'matched_code': '152', 'complete_code': '152'}
        native = {'version': 2, 'measures': measures,
                  'units': [{'name': 'tlb', 'measures': dict(measures)}]}
        report.validate_report(native, coverage, config)
        for field in ('matched_code', 'complete_code'):
            changed = copy.deepcopy(native)
            changed['units'][0]['measures'][field] = '0'
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, 'original assembly'):
                report.validate_report(changed, coverage, config)
        for field in ('base_path', 'candidate_origin', 'maintained_assembly_proof', 'assembly_source',
                      'original_asm_completion_verified', 'original_asm_proofs', 'linked_inputs'):
            changed = copy.deepcopy(coverage)
            del changed['units'][0][field]
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, 'original assembly'):
                report.validate_report(native, changed, config)
        changed = copy.deepcopy(config)
        changed['units'][0]['metadata']['progress_categories'] = ['debugger']
        with self.assertRaisesRegex(ValueError, 'original assembly'):
            report.validate_report(native, coverage, changed)

    def fixtures(self):
        config = {'units': [{'name':'a'}, {'name':'b'}]}
        coverage = {'expected_code_bytes':12, 'mapped_code_bytes':16, 'excluded_zero_bytes':4,
                    'units':[{'report_code_bytes':4},{'report_code_bytes':8}]}
        native = {'version':2,'measures':{'total_code':'12'},'units':[
            {'name':'a','measures':{'total_code':'4'}}, {'name':'b','measures':{'total_code':'8'}}]}
        return native, coverage, config

    def test_native_string_encoded_counts_validate(self):
        report.validate_report(*self.fixtures())

    def test_equal_total_cannot_hide_wrong_unit_coverage(self):
        native, coverage, config = self.fixtures()
        native['units'][0]['measures']['total_code'] = '8'
        native['units'][1]['measures']['total_code'] = '4'
        with self.assertRaisesRegex(ValueError, 'unit coverage'):
            report.validate_report(native, coverage, config)

    def test_unaccounted_padding_is_rejected(self):
        native, coverage, config = self.fixtures()
        coverage['excluded_zero_bytes'] = 0
        with self.assertRaisesRegex(ValueError, 'zero gaps'):
            report.validate_report(native, coverage, config)

    def test_duplicate_unit_cannot_replace_missing_unit(self):
        native, coverage, config = self.fixtures()
        native['units'][1]['name'] = 'a'
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            report.validate_report(native, coverage, config)


class PublishedDataTests(unittest.TestCase):
    def fixtures(self):
        native, coverage, config = NativeReportValidationTests().fixtures()
        config['units'] += [{'name': 'main/data/owned', 'base_path': 'data/base.o',
                             'metadata': {'complete': False}},
                            {'name': 'main/data/unknown', 'metadata': {'complete': False}}]
        coverage['units'] += [{'report_code_bytes': 0, 'report_data_bytes': 8},
                              {'report_code_bytes': 0, 'report_data_bytes': 24}]
        coverage.update(expected_data_bytes=32, mapped_data_bytes=8, unassigned_data_bytes=24)
        native['units'] += [{'name': 'main/data/owned', 'measures': {'total_data': '8', 'matched_data': '8'}},
                            {'name': 'main/data/unknown', 'measures': {'total_data': '24'}}]
        native['measures'].update(total_data='32', matched_data='8')
        return native, coverage, config

    def test_initialized_data_preserves_code_and_unknown_denominators(self):
        report.validate_report(*self.fixtures())

    def test_equal_data_total_cannot_hide_missing_unknown_bytes(self):
        native, coverage, config = self.fixtures()
        native['units'][-2]['measures']['total_data'] = '16'
        native['units'][-1]['measures']['total_data'] = '16'
        with self.assertRaisesRegex(ValueError, 'unit coverage'):
            report.validate_report(native, coverage, config)

    def test_target_only_data_cannot_earn_credit(self):
        native, coverage, config = self.fixtures()
        native['units'][-1]['measures']['matched_data'] = '24'
        native['measures']['matched_data'] = '32'
        with self.assertRaisesRegex(ValueError, 'without a matching candidate'):
            report.validate_report(native, coverage, config)

    def test_placement_cannot_earn_fully_linked_credit(self):
        native, coverage, config = self.fixtures()
        native['units'][-2]['measures']['complete_data'] = '8'
        native['measures']['complete_data'] = '8'
        with self.assertRaisesRegex(ValueError, 'fully linked'):
            report.validate_report(native, coverage, config)

    def test_data_total_must_include_all_audited_ranges(self):
        native, coverage, config = self.fixtures()
        coverage['unassigned_data_bytes'] = 0
        with self.assertRaisesRegex(ValueError, 'audited data and storage ranges'):
            report.validate_report(native, coverage, config)

    def test_published_preparation_uses_fresh_loaded_ranges_without_assets(self):
        with tempfile.TemporaryDirectory() as tmp:
            output = Path(tmp)
            audit = {'rom_sha1': 'checked', 'images': {o: {
                'loaded_bytes': 16, 'mapped_bytes': 0, 'unassigned_bytes': 16}
                for o in report.state.OVERLAYS}}
            def targets(image, rom, *, overlay, output):
                return ([{'key': overlay, 'overlay': overlay, 'size': 16,
                          'target_path': overlay + '.o'}], {'verified': True})
            def candidates(units, *, output):
                return [{'name': u['overlay'] + '/data/test', 'target_path': u['target_path'],
                         'metadata': {'complete': False}} for u in units]
            with patch.object(report, 'OUTPUT', output), \
                    patch.object(report.data_boundaries, 'audit', return_value=audit), \
                    patch.object(report.main_private_data, 'validated_rom', return_value=b'rom'), \
                    patch.object(report.objdiff_data_targets, 'prepare_targets', side_effect=targets), \
                    patch.object(report.objdiff_data_targets, 'prepare_candidates', side_effect=candidates), \
                    patch.object(report.objdiff_data_targets, 'prepare_font') as font:
                units, config, proof = report.prepare_data()
            font.assert_not_called()
            self.assertEqual(proof['expected_data_bytes'], 48)
            self.assertEqual(len(config), 3)
            for unit, item in zip(units, config):
                self.assertEqual(unit['report_code_bytes'], 0)
                self.assertEqual(unit['report_data_bytes'], 16)
                self.assertEqual(item['target_path'], 'data/' + unit['overlay'] + '.o')
                self.assertEqual(item['metadata']['progress_categories'], [unit['overlay'], 'data'])
                self.assertFalse(item['metadata']['complete'])


class FontCompletionTests(unittest.TestCase):
    def fixtures(self):
        native, coverage, config = PublishedDataTests().fixtures()
        config['units'].append({'name': 'assets/font', 'base_path': 'font/base.o',
                                'metadata': {'complete': True}})
        coverage['units'].append({'report_code_bytes': 0, 'report_data_bytes': 8,
            'kind': 'rebuilt_asset', 'complete': True, 'literal_payload_matches_rom': True,
            'source_inputs': {'glyph.pgm': 'hash'}, 'linked_inputs': {'font.o': 'hash'},
            'target_verification': {'matches_original': True}, 'candidate_source': 'fresh_encode'})
        coverage.update(expected_data_bytes=40, mapped_data_bytes=16)
        native['units'].append({'name': 'assets/font', 'measures': {
            'total_data': '8', 'matched_data': '8', 'complete_data': '8'}})
        native['measures'].update(total_data='40', matched_data='16', complete_data='8')
        return native, coverage, config

    def test_font_rebuilt_from_current_inputs_can_earn_completion(self):
        report.validate_report(*self.fixtures())

    def test_font_needs_all_rebuild_proofs(self):
        for field in ('literal_payload_matches_rom', 'source_inputs', 'linked_inputs', 'target_verification'):
            with self.subTest(field=field):
                native, coverage, config = self.fixtures()
                coverage['units'][-1].pop(field)
                with self.assertRaisesRegex(ValueError, 'fully linked'):
                    report.validate_report(native, coverage, config)

    def test_edited_font_cannot_retain_completion(self):
        native, coverage, config = self.fixtures()
        coverage['units'][-1]['literal_payload_matches_rom'] = False
        native['units'][-1]['measures']['matched_data'] = '0'
        native['measures']['matched_data'] = '8'
        with self.assertRaisesRegex(ValueError, 'fully linked'):
            report.validate_report(native, coverage, config)

    def reused_fixtures(self):
        native, coverage, config = self.fixtures()
        coverage['units'][-1].update(
            candidate_source='reused_receipt', payload_sha256='out',
            receipt={'family': 'font', 'path': 'build/us/asset-receipts/font.json',
                     'encoder_module': 'scripts/font_splits.py', 'encoder_extra': [], 'encoder_sha256': 'enc',
                     'part': 'font_rle', 'output': 'build/us/fonts/parts/font_rle.bin', 'output_sha256': 'out',
                     'input_directory': '', 'source_inputs': {'glyph.pgm': 'hash'}})
        return native, coverage, config

    def test_rebuilt_assets_record_their_candidate_origin(self):
        native, coverage, config = self.fixtures()
        del coverage['units'][-1]['candidate_source']
        with self.assertRaisesRegex(ValueError, 'origin is not recorded'):
            report.validate_report(native, coverage, config)
        coverage['units'][-1]['candidate_source'] = 'cached'
        with self.assertRaisesRegex(ValueError, 'origin is not recorded'):
            report.validate_report(native, coverage, config)

    def test_reused_receipt_must_match_compared_inputs_and_bytes(self):
        report.validate_report(*self.reused_fixtures())
        for change in ({'source_inputs': {'glyph.pgm': 'other'}}, {'output_sha256': 'other'},
                       {'encoder_sha256': ''}, {'encoder_module': ''}, {'output': ''}):
            native, coverage, config = self.reused_fixtures()
            coverage['units'][-1]['receipt'].update(change)
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'reused receipt'):
                report.validate_report(native, coverage, config)
        native, coverage, config = self.reused_fixtures()
        del coverage['units'][-1]['receipt']
        with self.assertRaisesRegex(ValueError, 'reused receipt'):
            report.validate_report(native, coverage, config)
        native, coverage, config = self.reused_fixtures()
        coverage['units'][-1]['payload_sha256'] = 'other'
        with self.assertRaisesRegex(ValueError, 'reused receipt'):
            report.validate_report(native, coverage, config)

    def test_reused_receipt_is_rederived_from_the_checkout(self):
        import hashlib
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'build/us/fonts/parts').mkdir(parents=True)
            (root / 'build/us/fonts/parts/font_rle.bin').write_bytes(b'font bytes')
            (root / 'glyph.pgm').write_bytes(b'glyph')
            native, coverage, config = self.reused_fixtures()
            unit = coverage['units'][-1]
            unit['source_inputs'] = {'glyph.pgm': hashlib.sha256(b'glyph').hexdigest()}
            unit['receipt']['source_inputs'] = dict(unit['source_inputs'])
            unit['payload_sha256'] = unit['receipt']['output_sha256'] = hashlib.sha256(b'font bytes').hexdigest()
            with patch.object(report.asset_receipts, 'encoder_fingerprint', return_value='enc') as fingerprint:
                report.validate_report(native, coverage, config, root=root)
                fingerprint.assert_called_once()
                self.assertEqual(fingerprint.call_args.args[1], 'scripts/font_splits.py')
                (root / 'build/us/fonts/parts/font_rle.bin').write_bytes(b'rebuilt differently')
                with self.assertRaisesRegex(ValueError, 'differs from the built file'):
                    report.validate_report(native, coverage, config, root=root)
                (root / 'build/us/fonts/parts/font_rle.bin').write_bytes(b'font bytes')
                (root / 'glyph.pgm').write_bytes(b'edited')
                with self.assertRaisesRegex(ValueError, 'receipt input changed'):
                    report.validate_report(native, coverage, config, root=root)
                (root / 'glyph.pgm').write_bytes(b'glyph')
                report.validate_report(native, coverage, config, root=root)
            with patch.object(report.asset_receipts, 'encoder_fingerprint', return_value='other encoder'), \
                    self.assertRaisesRegex(ValueError, 'encoder differs'):
                report.validate_report(native, coverage, config, root=root)
            # Without a root the structural checks still run and pass.
            report.validate_report(native, coverage, config)

    def test_unmatched_font_stays_in_denominator_without_completion(self):
        native, coverage, config = self.fixtures()
        coverage['units'][-1].update(complete=False, literal_payload_matches_rom=False)
        config['units'][-1]['metadata']['complete'] = False
        native['units'][-1]['measures'].update(matched_data='0', complete_data='0')
        native['measures'].update(matched_data='8', complete_data='0')
        report.validate_report(native, coverage, config)

    def test_font_preparation_checks_yaml_range_and_controls_completion(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config/profiles').mkdir(parents=True)
            profile = root / 'config/profiles/us.yaml'
            profile.write_text('segments: [{name: font_rle, type: group, start: 16}, [24]]')
            def font(rom, *, output):
                return ({'rom_start': 16, 'rom_end': 24, 'size': 8,
                         'literal_payload_matches_rom': True}, {'metadata': {}})
            with patch.object(report, 'ROOT', root), \
                    patch.object(report.main_private_data, 'validated_rom', return_value=b'rom'), \
                    patch.object(report.objdiff_data_targets, 'prepare_font', side_effect=font):
                unit, item = report.prepare_font()
                self.assertTrue(unit['complete'])
                self.assertTrue(item['metadata']['complete'])
                self.assertEqual(item['metadata']['progress_categories'], ['data'])
                profile.write_text('segments: [{name: font_rle, type: group, start: 16}, [28]]')
                with self.assertRaisesRegex(ValueError, 'canonical YAML'):
                    report.prepare_font()


class DataCompletionNotesTests(unittest.TestCase):
    def fixture(self, matched):
        native, coverage, config = PublishedDataTests().fixtures()
        spec = coverage['units'][-2]
        spec.update(complete=True, data_completion_verified=True,
                    linked_inputs={'actual-sdk.a': 'hash'})
        config['units'][-2]['metadata']['complete'] = True
        native['units'][-2]['measures'].update(matched_data=str(matched), complete_data='8')
        native['measures'].update(matched_data=str(matched), complete_data='8')
        return native, coverage, config

    def test_verified_completion_does_not_require_or_modify_native_matching(self):
        for matched in (0, 4, 8):
            with self.subTest(matched=matched):
                inputs = self.fixture(matched)
                original = json.dumps(inputs)
                notes = report.data_completion_notes(*inputs)
                self.assertEqual(json.dumps(inputs), original)
                self.assertEqual(len(notes), int(matched != 8))
                if notes:
                    self.assertEqual(notes[0]['data_bytes'], 8)
                    self.assertEqual(notes[0]['matched_data_bytes'], matched)
                    self.assertIn('verified independently', notes[0]['reason'])
                report.validate_report(*inputs)

    def test_match_without_build_proof_never_promotes_completion(self):
        native, coverage, config = PublishedDataTests().fixtures()
        original = json.dumps((native, coverage, config))
        self.assertEqual(report.data_completion_notes(native, coverage, config), [])
        self.assertEqual(json.dumps((native, coverage, config)), original)
        self.assertFalse(config['units'][-2]['metadata']['complete'])

    def test_completion_always_needs_independent_proof_and_linked_inputs(self):
        for matched in (0, 4, 8):
            for field in ('data_completion_verified', 'linked_inputs'):
                with self.subTest(matched=matched, field=field):
                    native, coverage, config = self.fixture(matched)
                    coverage['units'][-2].pop(field)
                    with self.assertRaisesRegex(ValueError, 'fully linked'):
                        report.data_completion_notes(native, coverage, config)

    def test_matching_other_units_cannot_replace_missing_completion_proof(self):
        native, coverage, config = self.fixture(0)
        config['units'][-1]['base_path'] = 'other.o'
        native['units'][-1]['measures']['matched_data'] = '24'
        native['measures']['matched_data'] = '24'
        coverage['units'][-2].pop('data_completion_verified')
        with self.assertRaisesRegex(ValueError, 'fully linked'):
            report.validate_report(native, coverage, config)

    def test_completed_data_requires_candidate_even_with_zero_native_match(self):
        native, coverage, config = self.fixture(0)
        config['units'][-2].pop('base_path')
        with self.assertRaisesRegex(ValueError, 'requires a candidate'):
            report.validate_report(native, coverage, config)

    def test_legacy_completion_cannot_override_native_matching(self):
        native, coverage, config = self.fixture(0)
        config['units'][-2]['complete'] = True
        with self.assertRaisesRegex(ValueError, 'legacy completion'):
            report.validate_report(native, coverage, config)


if __name__ == '__main__':
    unittest.main()

class ReportInputFreshnessTests(unittest.TestCase):
    def test_every_proof_input_is_checked_during_generation(self):
        import hashlib
        for field in ('reference_inputs', 'source_inputs', 'linked_inputs'):
            with self.subTest(field=field), tempfile.TemporaryDirectory() as tmp, \
                    patch.object(report, 'ROOT', Path(tmp)):
                root = Path(tmp)
                input_file = root / 'input'
                input_file.write_bytes(b'original')
                unit = {field: {'input': hashlib.sha256(input_file.read_bytes()).hexdigest()}}
                report.verify_input_files(unit)
                input_file.write_bytes(b'changed')
                with self.assertRaisesRegex(ValueError, 'input changed'):
                    report.verify_input_files(unit)


class DebuggerComparisonCopyTests(unittest.TestCase):
    RUNTIME = 'build/us/original-assets/conker.us.elf'

    def run_hook(self, unit, canonical=b'canonical'):
        import hashlib
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report, 'OUTPUT', Path(tmp) / 'out'), \
                patch.object(report.objdiff_candidate, 'linked_section_bases', return_value={'.text': 0}), \
                patch.object(report.objdiff_candidate, 'canonicalize',
                             side_effect=lambda raw, _: (canonical or raw, {'symbols': []})), \
                patch.object(report.objdiff_candidate, 'verify_linked_copies',
                             return_value={'.text': {'raw_and_canonical_match_runtime': True}}) as link:
            root = Path(tmp)
            (root / self.RUNTIME).parent.mkdir(parents=True)
            (root / self.RUNTIME).write_bytes(b'runtime')
            (root / 'out/code').mkdir(parents=True)
            (root / 'out/code/base.o').write_bytes(b'raw')
            unit.setdefault('linked_inputs', {self.RUNTIME: hashlib.sha256(b'runtime').hexdigest()})
            config = {'base_path': unit.get('base_path')}
            report.canonical_debugger_candidates([unit], [config])
            written = (root / 'out' / unit['base_path']).read_bytes() if unit.get('base_path') else None
            return unit, config, written, link.call_count

    def owner(self, **fields):
        return {'key': 'formatter', 'overlay': 'debugger', 'source': 'src/formatter.c',
                'data_ranges': [{}], 'complete': True, 'data_completion_verified': True,
                'base_path': 'code/base.o', **fields}

    def test_verified_debugger_owner_uses_linked_comparison_copy(self):
        unit, config, written, links = self.run_hook(self.owner())
        self.assertEqual(unit['base_path'], 'owned/formatter/base.o')
        self.assertEqual(config['base_path'], unit['base_path'])
        self.assertEqual(written, b'canonical')
        self.assertEqual(unit['comparison_copy']['raw_base_path'], 'code/base.o')
        self.assertEqual(links, 1)

    def test_owner_without_anonymous_data_keeps_actual_base(self):
        unit, config, written, links = self.run_hook(self.owner(), canonical=None)
        self.assertEqual((unit['base_path'], config['base_path'], written, links),
                         ('code/base.o', 'code/base.o', b'raw', 0))
        self.assertNotIn('comparison_copy', unit)

    def test_other_or_unverified_units_are_not_rewritten(self):
        for change in ({'overlay': 'main'}, {'complete': False}, {'data_completion_verified': False},
                       {'data_ranges': []}, {'source': None}):
            with self.subTest(change=change):
                unit, _, written, links = self.run_hook(self.owner(**change))
                self.assertEqual((unit['base_path'], written, links), ('code/base.o', b'raw', 0))

    def test_stale_runtime_proof_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'fresh runtime ELF'):
            self.run_hook(self.owner(linked_inputs={self.RUNTIME: 'stale'}))


class GameComparisonCopyTests(unittest.TestCase):
    IMAGE = 'build/game-integrated/us/game.data.bin'
    OBJECT = 'build/game-integrated/us/src/game/game_test.o'
    MIXED_OBJECT = 'build/game-integrated/us/src/game/game_test.o'
    SYMBOLS = 'config/symbols/game-us.txt'
    SYMBOL_TEXT = ('D_800A74D8 = 0x800A74D8; // size:0x5F0\n'
                   'D_800A7AC8 = 0x800A7AC8; // size:0x1\n')
    DECLARED = {'D_800A74D8': (0x800A74D8, 0x5F0), 'D_800A7AC8': (0x800A7AC8, 1)}

    def run_hook(self, unit, canonical=b'canonical', error=None, matches_rom=True, ranges=(), layout=None,
                 raw=b'raw', files=None):
        import hashlib
        manifest = {'image': {'path': self.IMAGE, 'matches_rom': matches_rom, 'vram_start': 0x80082B20,
                              'sha256': hashlib.sha256(b'image').hexdigest()}, 'ranges': list(ranges)}
        seen = []

        self.declared_extents = []

        def canonicalize(raw, described):
            if error:
                raise report.objdiff_candidate.AnnotationError(error)
            seen.append(described.pieces)
            self.declared_extents.append(described.declared_extents)
            return canonical or raw, {'symbols': []}

        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report, 'OUTPUT', Path(tmp) / 'out'), \
                patch.dict(sys.modules, {'link_game_data': MagicMock(load_manifest=lambda root: manifest)}), \
                patch.object(report.objdiff_data_targets, 'registered_game_function_symbols',
                             return_value={'func_15000040': (0x15000040, 0x20)}), \
                patch.object(report, 'game_c_only_layout', side_effect=layout) if layout else \
                patch.object(report.objdiff_game_candidate, 'discover'), \
                patch.object(report.objdiff_game_candidate, 'canonicalize', side_effect=canonicalize), \
                patch.object(report.objdiff_game_candidate, 'verify',
                             return_value={'linked_image_sections': {}}) as verify:
            root = Path(tmp)
            (root / self.IMAGE).parent.mkdir(parents=True)
            (root / self.IMAGE).write_bytes(b'image')
            (root / 'config/symbols').mkdir(parents=True)
            (root / self.SYMBOLS).write_text(self.SYMBOL_TEXT)
            (root / 'out/code').mkdir(parents=True)
            (root / 'out/code/base.o').write_bytes(raw)
            for path, content in (files or {}).items():
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_bytes(content)
            unit.setdefault('linked_inputs', {self.IMAGE: hashlib.sha256(b'image').hexdigest(),
                                              self.OBJECT: hashlib.sha256(raw).hexdigest()})
            config = {'base_path': unit.get('base_path')}
            report.canonical_game_candidates([unit], [config])
            written = (root / 'out' / unit['base_path']).read_bytes()
            return unit, config, written, verify.call_count, seen

    def owner(self, **fields):
        placed = {'kind': 'external_payload', 'linker_mode': 'INFO', 'data_completion_verified': True}
        return {'key': 'game/000040', 'overlay': 'game', 'kind': 'source', 'start': 0x40, 'end': 0x60,
                'source': 'src/game/game_test.c', 'complete': True, 'data_completion_verified': True,
                'candidate_origin': 'actual_build_object', 'base_path': 'code/base.o',
                'data_ranges': [{**placed, 'section': '.rodata', 'start': 0x800A0000, 'size': 12},
                                {**placed, 'section': '.data', 'start': 0x80083000, 'size': 8}], **fields}

    def test_a_completed_data_only_source_gets_a_copy_without_a_code_base(self):
        unit = self.owner(kind='external_payload', key='data/80083000')
        del unit['end']
        named = dict(unit)
        with patch.object(report, 'unnamed_section', return_value=False):
            self.assertEqual(self.run_hook(named)[1]['base_path'], 'code/base.o')
        with patch.object(report, 'unnamed_section', return_value=True):
            unit, config, written, verified, seen = self.run_hook(unit)
        self.assertEqual((config['base_path'], written, verified), ('owned/data/80083000/base.o', b'canonical', 1))
        self.assertEqual(set(seen[0]), {'.rodata', '.data'})
        raw = self.owner(kind='external_payload', key='data/80083000', complete=False)
        self.assertEqual(self.run_hook(raw)[1]['base_path'], 'code/base.o')

    def test_a_section_without_a_named_object_is_recognised(self):
        raw = report.objdiff_padding.padding_object('.data', bytes(12), [('D_80083000', 0, 12)])
        bare = report.objdiff_padding.padding_object('.data', bytes(12), [])
        self.assertFalse(report.unnamed_section(raw, {'.data'}))
        self.assertTrue(report.unnamed_section(bare, {'.data'}))

    def test_verified_completed_owner_uses_a_verified_comparison_copy(self):
        unit, config, written, verified, seen = self.run_hook(self.owner())
        self.assertEqual(unit['base_path'], 'owned/game/000040/base.o')
        self.assertEqual(config['base_path'], unit['base_path'])
        self.assertEqual((written, verified), (b'canonical', 1))
        self.assertEqual(unit['comparison_copy']['raw_base_path'], 'code/base.o')
        self.assertEqual(unit['comparison_copy']['candidate'], 'integrated_object')
        self.assertIn('semantic_verification', unit['comparison_copy'])
        self.assertEqual(seen, [{'.text': [(0, 0x100000000 - 0x15000040, 0x15000040)],
                                 '.rodata': [(0, 12, 0x800A0000)], '.data': [(0, 8, 0x80083000)]}])

    def test_copies_get_the_extents_the_symbol_file_declares(self):
        # The reference writes a pointer into a sized symbol as `symbol + offset`;
        # the copy can only agree when it is told the same sizes.
        import hashlib
        unit, _, _, _, _ = self.run_hook(self.owner())
        self.assertEqual(self.declared_extents, [self.DECLARED])
        self.assertEqual(unit['comparison_copy']['proof_inputs'][self.SYMBOLS],
                         hashlib.sha256(self.SYMBOL_TEXT.encode()).hexdigest())
        # The C-only layout is built from the same declarations.
        from test_objdiff_game_candidate import elf
        raw = elf([('.text', bytes(8), 6)],
                  [('', 0, 0, 3, '.text'), ('func_15000040', 0, 8, 0x12, '.text')], {})
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)):
            linked = Path(tmp) / self.MIXED_OBJECT
            linked.parent.mkdir(parents=True)
            linked.write_bytes(raw)
            layout, _ = report.game_c_only_layout(
                {**self.mixed(), 'data_ranges': []}, raw, {'by_placement': {}},
                {'func_15000040': (0x15000040, 8)}, self.DECLARED)
        self.assertEqual(layout.declared_extents, self.DECLARED)
        self.assertEqual(layout.pieces, {'.text': [(0, 8, 0x15000040)]})

    def test_owner_without_anonymous_data_keeps_actual_base(self):
        unit, config, written, verified, _ = self.run_hook(self.owner(), canonical=None)
        self.assertEqual((unit['base_path'], config['base_path'], written, verified),
                         ('code/base.o', 'code/base.o', b'raw', 0))
        self.assertNotIn('comparison_copy', unit)

    def test_undescribed_owner_keeps_actual_base_and_records_the_reason(self):
        unit, config, written, _, _ = self.run_hook(self.owner(), error='unsupported')
        self.assertEqual((unit['base_path'], config['base_path'], written), ('code/base.o', 'code/base.o', b'raw'))
        self.assertEqual(unit['comparison_copy_error'], 'unsupported')
        self.assertNotIn('comparison_copy', unit)

    def test_other_overlays_kinds_and_unverified_complete_units_are_not_rewritten(self):
        for change in ({'overlay': 'debugger'}, {'kind': 'sdk'}, {'data_completion_verified': False},
                       {'data_ranges': []}, {'candidate_origin': 'C_only_assembly_excluded'},
                       {'complete': False}):
            with self.subTest(change=change):
                unit, _, written, verified, _ = self.run_hook(self.owner(**change))
                self.assertEqual((unit['base_path'], written, verified), ('code/base.o', b'raw', 0))

    def test_stale_image_object_or_unverified_placement_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'fresh linked data image'):
            self.run_hook(self.owner(linked_inputs={self.IMAGE: 'stale'}))
        with self.assertRaisesRegex(ValueError, 'actual integrated object'):
            import hashlib
            self.run_hook(self.owner(linked_inputs={self.IMAGE: hashlib.sha256(b'image').hexdigest(),
                                                    self.OBJECT: 'stale'}))
        with self.assertRaisesRegex(ValueError, 'verified linked data image'):
            self.run_hook(self.owner(), matches_rom=False)
        unit = self.owner()
        unit['data_ranges'][0]['linker_mode'] = 'NOLOAD'
        with self.assertRaisesRegex(ValueError, 'one verified placement per section'):
            self.run_hook(unit)

    def mixed(self, **fields):
        return self.owner(source='src/game/game_test.c', complete=False, data_completion_verified=False,
                          candidate_origin='C_only_assembly_excluded', **fields)

    def test_c_only_candidate_is_copied_when_its_ranges_are_linked_from_the_source(self):
        described = report.objdiff_game_candidate.Layout({'.text': [(0, 0x20, 0x15000040)],
                                                          '.rodata': [(0, 12, 0x800A0000)]})
        unit, config, written, verified, seen = self.run_hook(
            self.mixed(), layout=lambda *args: (described, {self.MIXED_OBJECT: 'digest'}))
        self.assertEqual((unit['base_path'], written, verified), ('owned/game/000040/base.o', b'canonical', 1))
        self.assertEqual(unit['comparison_copy']['candidate'], 'c_only_candidate')
        self.assertEqual(unit['comparison_copy']['proof_inputs'][self.MIXED_OBJECT], 'digest')
        self.assertFalse(unit['complete'])
        self.assertEqual(seen, [described.pieces])

    def test_c_only_candidate_without_linked_ranges_keeps_its_base(self):
        unit, _, written, verified, _ = self.run_hook(self.mixed(), layout=lambda *args: None)
        self.assertEqual((unit['base_path'], written, verified), ('code/base.o', b'raw', 0))
        self.assertNotIn('comparison_copy_error', unit)

    def test_c_only_copy_gets_the_declared_extents_through_the_hook(self):
        # The real game_c_only_layout, called by the hook: the layout that reaches the copy
        # carries the symbol file's sizes, not only the one a direct call is handed.
        import hashlib
        from test_objdiff_game_candidate import elf
        raw = elf([('.text', bytes(0x20), 6), ('.rodata', bytes(12), 2), ('.data', bytes(8), 3)],
                  [('', 0, 0, 3, '.text'), ('func_15000040', 0, 0x20, 0x12, '.text')], {})
        linked = b'the integrated object'
        unit = self.mixed()
        ranges = []
        for span in unit['data_ranges']:
            span.update(output='.game_' + span['section'][1:], sha256='payload' + span['section'],
                        input_selector='*game_test.o(' + span['section'] + ')')
            ranges.append({'provenance': 'linked', 'kind': 'source', 'object': self.MIXED_OBJECT,
                           'object_sha256': hashlib.sha256(linked).hexdigest(),
                           **{key: span[key] for key in ('start', 'size', 'output', 'sha256', 'input_selector')}})
        unit, _, written, verified, seen = self.run_hook(unit, raw=raw, ranges=ranges,
                                                         files={self.MIXED_OBJECT: linked})
        self.assertEqual((unit['base_path'], written, verified), ('owned/game/000040/base.o', b'canonical', 1))
        self.assertEqual(unit['comparison_copy']['candidate'], 'c_only_candidate')
        self.assertEqual(seen, [{'.text': [(0, 0x20, 0x15000040)], '.rodata': [(0, 12, 0x800A0000)],
                                 '.data': [(0, 8, 0x80083000)]}])
        self.assertEqual(self.declared_extents, [self.DECLARED])
        self.assertEqual(unit['comparison_copy']['proof_inputs'],
                         {self.IMAGE: hashlib.sha256(b'image').hexdigest(),
                          self.SYMBOLS: hashlib.sha256(self.SYMBOL_TEXT.encode()).hexdigest(),
                          self.MIXED_OBJECT: hashlib.sha256(linked).hexdigest()})


class GameAssemblyComparisonCopyTests(unittest.TestCase):
    """Data that only a maintained assembly file defines, with the real copy and verifier."""
    IMAGE = 'build/game-integrated/us/game.data.bin'
    SOURCE = 'src/game/game_test.c'
    OBJECT = 'build/game-integrated/us/src/game/game_test.o'
    SYMBOLS = 'config/symbols/game-us.txt'
    RAW_BASE = 'data/800A0100/base.o'
    FUNCTIONS = {'func_15001000': (0x15001000, 0x30), 'func_15001030': (0x15001030, 0x10),
                 'func_15000500': (0x15000500, 0x10)}

    def unit(self, **fields):
        placed = {'kind': 'external_payload', 'linker_mode': 'INFO', 'section': '.data', 'start': 0x800A0100,
                  'size': 0x20, 'output': '.game_rodata_test_data', 'sha256': 'payload',
                  'input_selector': '*game_test.o(.data)'}
        return {**placed, 'key': 'data/800A0100', 'overlay': 'game', 'source': self.SOURCE, 'complete': False,
                'candidate_origin': 'actual_build_object', 'base_path': self.RAW_BASE,
                'data_ranges': [dict(placed)], **fields}

    def run_hook(self, unit, *, raw=None, image=None, linked=None, placement=None, functions=None,
                 listed=True, placements=None, symbols=b'', maintained=True, group=None):
        """Run the hook on one unit with the real layout, copy and verifier.

        ``placements`` replaces the single manifest range by several, each given
        as its differences from the default one. ``group`` is the unit's
        objdiff config: the unit then goes through objdiff_ownership.group_units
        first, as the report passes it. The layouts handed to the copy are kept
        in ``self.layouts``.
        """
        import hashlib
        import test_objdiff_game_candidate as fixture
        raw = fixture.assembled_object() if raw is None else raw
        image = fixture.assembled_image() if image is None else image
        linked = raw if linked is None else linked
        placed = [{'provenance': 'linked', 'kind': 'source', 'start': 0x800A0100, 'size': 0x20,
                   'output': '.game_rodata_test_data', 'sha256': 'payload',
                   'input_selector': '*game_test.o(.data)', 'object': self.OBJECT,
                   'object_sha256': hashlib.sha256(linked).hexdigest(), **changes}
                  for changes in (placements or [placement or {}])]
        manifest = {'image': {'path': self.IMAGE, 'matches_rom': True, 'vram_start': fixture.IMAGE_BASE,
                              'sha256': hashlib.sha256(image).hexdigest()}, 'ranges': placed}
        self.layouts = []
        canonicalize = report.objdiff_game_candidate.canonicalize

        def recorded(candidate, layout):
            self.layouts.append(layout)
            return canonicalize(candidate, layout)

        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report.objdiff_game_candidate, 'canonicalize', side_effect=recorded), \
                patch.object(report, 'OUTPUT', Path(tmp) / 'out'), \
                patch.object(report.objdiff_data_targets, 'ROOT', Path(tmp)), \
                patch.object(report.objdiff_data_targets, 'GAME_ASSEMBLY_DATA',
                             frozenset({self.SOURCE} if listed else ())), \
                patch.dict(sys.modules, {'link_game_data': MagicMock(load_manifest=lambda root: manifest)}), \
                patch.object(report.objdiff_data_targets, 'registered_game_function_symbols',
                             return_value=self.FUNCTIONS if functions is None else functions):
            root = Path(tmp)
            for path, content in ((self.IMAGE, image), (self.OBJECT, linked), (self.SYMBOLS, symbols),
                                  (self.SOURCE, b''), ('out/' + self.RAW_BASE, raw),
                                  *([(self.SOURCE.removesuffix('.c') + '.s', b'')] if maintained else [])):
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_bytes(content)
            config = {'base_path': unit.get('base_path')}
            if group is not None:
                (unit,), (config,) = report.objdiff_ownership.group_units(
                    [unit], [group], root, root / 'out', verify=False)
            report.canonical_game_candidates([unit], [config])
            copies = sorted(path.relative_to(root / 'out').as_posix() for path in (root / 'out').rglob('*.o'))
            written = (root / 'out' / unit['base_path']).read_bytes() if unit.get('base_path') else None
            return unit, config, written, raw, copies

    def test_assembled_tables_are_compared_through_a_proven_copy(self):
        import hashlib
        unit, config, written, raw, copies = self.run_hook(self.unit())
        self.assertEqual((unit['base_path'], config['base_path']), ('owned/data/800A0100/base.o',) * 2)
        self.assertEqual(copies, [self.RAW_BASE, 'owned/data/800A0100/base.o'])
        self.assertNotIn('comparison_copy_error', unit)
        proof = unit['comparison_copy']
        self.assertEqual((proof['candidate'], proof['raw_base_path'], proof['raw_base_sha256']),
                         ('maintained_assembly_object', self.RAW_BASE, hashlib.sha256(raw).hexdigest()))
        self.assertEqual(proof['proof_inputs'][self.OBJECT], hashlib.sha256(raw).hexdigest())
        self.assertEqual(proof['renamed_tables'], {'jtbl_800A0100_game': 'jtbl_800A0100',
                                                   'jtbl_800A010C_game': 'jtbl_800A010C'})
        self.assertEqual((proof['canonical_code_words'], proof['semantic_verification']['code_words']), (6, 6))
        self.assertEqual(unit['base_sha256'], hashlib.sha256(written).hexdigest())
        copy = report.objdiff_candidate.Elf(written)
        data = copy.names.index('.data')
        self.assertEqual([(s[0], s[1], s[2]) for s in copy.symbols if s[5] == data and s[0]],
                         [('jtbl_800A0100', 0, 0xC), ('jtbl_800A010C', 0xC, 0xC), ('D_800A0118', 0x18, 8)])
        self.assertEqual([copy.symbols[copy.relocations[(data, at)][1]][0] for at in (0, 4, 8, 0x10, 0x14, 0x18, 0x1C)],
                         ['func_15001010', 'func_15001018', 'func_15001010', 'func_15001020', 'func_15001024',
                          'func_15000500', 'func_15001028'])
        # The copy grants no completion and the linker input is not the file that was rewritten.
        self.assertFalse(unit['complete'])
        self.assertNotEqual(written, raw)

    def assert_raw_kept(self, message, unit=None, **changes):
        unit, config, written, raw, copies = self.run_hook(self.unit() if unit is None else unit, **changes)
        self.assertEqual((unit['base_path'], config['base_path'], written, copies),
                         (self.RAW_BASE, self.RAW_BASE, raw, [self.RAW_BASE]))
        self.assertNotIn('comparison_copy', unit)
        self.assertRegex(unit['comparison_copy_error'], message)

    def test_failed_proof_keeps_the_assembled_object_and_records_the_reason(self):
        import test_objdiff_game_candidate as fixture
        # The ROM-checked image holds another label in an entry than the candidate addresses.
        words = list(fixture.ASSEMBLED_LINKED)
        words[1] = fixture.TEXT_BASE + 0x1C
        self.assert_raw_kept('differs from the linked GAME data image', image=fixture.assembled_image(words))
        # The candidate's entry addresses another label than the image's.
        entries = list(fixture.ASSEMBLED_ENTRIES)
        entries[4] = 0x24
        self.assert_raw_kept('differs from the linked GAME data image', raw=fixture.assembled_object(entries))
        # An entry outside the unit's linked code: no registered function covers the offset.
        self.assert_raw_kept('outside the linked code',
                             functions={'func_15001000': (0x15001000, 0x20), 'func_15001030': (0x15001030, 0x10)})
        entries[4] = 0x15000500
        self.assert_raw_kept('outside candidate text', raw=fixture.assembled_object(entries))
        # The other unit's function is another one in the image.
        words = list(fixture.ASSEMBLED_LINKED)
        words[6] = 0x15000510
        self.assert_raw_kept('differs from the linked GAME data image', image=fixture.assembled_image(words))

    def test_a_candidate_that_the_data_link_did_not_take_is_not_copied(self):
        import test_objdiff_game_candidate as fixture
        other = fixture.assembled_object(extra=[('unused', 0, 0, 0x10, '')])
        self.assert_raw_kept('not the assembled object of the integrated link', linked=other)
        self.assert_raw_kept('not a linked range', placement={'object_sha256': 'another object'})
        self.assert_raw_kept('not a linked range', placement={'kind': 'sdk'})
        self.assert_raw_kept('not a linked range', placement={'start': 0x800A0104})
        self.assert_raw_kept('not a linked range', placement={'size': 0x24})
        self.assert_raw_kept('one linked base',
                             functions={'func_15001000': (0x15001000, 0x30), 'func_15001030': (0x15001034, 0x10)})
        self.assert_raw_kept('one linked base', functions={})

    def test_only_listed_assembly_data_units_are_copied(self):
        # Units of another source, and the listed file's routine (its own original-assembly
        # unit under the same source, without data), are passed over without a word.
        for changes, listed in (({}, False), ({'overlay': 'main'}, False), ({'kind': 'private_section'}, False),
                                ({'candidate_origin': 'C_only_assembly_excluded'}, False),
                                ({'data_ranges': []}, True), ({'source': 'src/game/game_other.c'}, True),
                                ({'source': 'src/game/game_other.s'}, True),
                                ({'kind': 'original_asm', 'data_ranges': []}, True),
                                ({'kind': 'original_asm', 'candidate_origin': 'maintained_original_assembly',
                                  'data_ranges': None}, True)):
            with self.subTest(changes=changes, listed=listed):
                unit, config, written, raw, copies = self.run_hook(self.unit(**changes), listed=listed)
                self.assertEqual((unit['base_path'], written, copies), (self.RAW_BASE, raw, [self.RAW_BASE]))
                self.assertNotIn('comparison_copy', unit)
                self.assertNotIn('comparison_copy_error', unit)

    def test_a_listed_data_unit_that_is_not_selected_records_the_reason(self):
        # The scaffold of a listed source defines none of the data, so a data unit of it that
        # is not taken as the assembled object would otherwise keep its raw candidate unseen.
        prefix = 'unit of GAME_ASSEMBLY_DATA is not compared through its assembled object: '
        cases = (({'kind': 'private_section'}, 'its kind is private_section, not external_payload'),
                 ({'kind': 'source'}, 'its kind is source, not external_payload'),
                 # A C-only candidate of the scaffold gets no C-only copy either.
                 ({'kind': 'source', 'candidate_origin': 'C_only_assembly_excluded', 'start': 0x1000,
                   'end': 0x1040}, 'its kind is source, not external_payload'),
                 ({'candidate_origin': 'C_only_assembly_excluded'},
                  'its candidate_origin is C_only_assembly_excluded, not actual_build_object'),
                 ({'candidate_origin': None}, 'its candidate_origin is None, not actual_build_object'),
                 ({'overlay': 'main'}, 'its overlay is main, not game'),
                 # The source as objdiff_data_targets.prepare_candidates leaves it, not yet grouped.
                 ({'source': 'src/game/game_test.s'},
                  'its source is src/game/game_test.s, not the listed src/game/game_test.c'))
        for changes, reason in cases:
            with self.subTest(changes=changes):
                self.assert_raw_kept('^' + prefix + reason + '$', unit=self.unit(**changes))
                self.assertEqual(self.layouts, [])  # no copy of any kind was tried
        self.assert_raw_kept('^' + prefix + 'its maintained assembly file is missing$', maintained=False)
        unit, config, written, _, copies = self.run_hook(self.unit(base_path=None))
        self.assertEqual((unit['comparison_copy_error'], unit['base_path'], config['base_path'], written, copies),
                         (prefix + 'it has no candidate object', None, None, None, [self.RAW_BASE]))
        self.assertNotIn('comparison_copy', unit)

    def grouped(self, **fields):
        """The data unit and config as objdiff_data_targets.prepare_candidates hands them to the grouping."""
        unit = self.unit(source=self.SOURCE.removesuffix('.c') + '.s', report_data_bytes=0x20,
                         owner={'sources': [self.SOURCE]}, **fields)
        del unit['data_ranges']
        config = {'name': 'game/data/data/800A0100', 'target_path': 'data/800A0100/target.o',
                  'base_path': self.RAW_BASE, 'metadata': {'complete': False, 'progress_categories': ['game-data']}}
        return unit, config

    def test_the_unit_the_grouping_produces_is_the_one_selected(self):
        # prepare_candidates names the `.s` file as the source; group_units replaces it by the
        # owner row's active source, the `.c` scaffold GAME_ASSEMBLY_DATA lists.
        spec, group = self.grouped()
        self.assertEqual(spec['source'], 'src/game/game_test.s')
        unit, config, written, raw, copies = self.run_hook(spec, group=group)
        self.assertEqual((unit['source'], config['name'], config['metadata']['source_path']),
                         (self.SOURCE, 'game/game_test.c', self.SOURCE))
        self.assertEqual([(span['section'], span['start'], span['size']) for span in unit['data_ranges']],
                         [('.data', 0x800A0100, 0x20)])
        self.assertNotIn('comparison_copy_error', unit)
        self.assertEqual(unit['comparison_copy']['candidate'], 'maintained_assembly_object')
        self.assertEqual((unit['base_path'], config['base_path'], copies),
                         ('owned/data/800A0100/base.o',) * 2 + ([self.RAW_BASE, 'owned/data/800A0100/base.o'],))
        self.assertEqual([layout.assembled for layout in self.layouts], [True])
        self.assertNotEqual(written, raw)

    def test_an_assembled_unit_marked_complete_takes_the_assembly_path_alone(self):
        # The completed-owner path is for compiled objects: it would need linked_inputs and
        # would lay the object out without the assembled rules. An assembled unit never takes it.
        import hashlib
        direct = self.unit(complete=True, data_completion_verified=True)
        direct['data_ranges'][0]['data_completion_verified'] = True
        spec, group = self.grouped(complete=True, data_completion_verified=True, linked_inputs={
            self.IMAGE: 'a stale image proof', self.OBJECT: 'a stale object proof'})
        for name, (unit, config) in {'direct': (direct, None), 'grouped': (spec, group)}.items():
            with self.subTest(name):
                unit, config, written, raw, copies = self.run_hook(unit, group=config)
                self.assertTrue(unit['complete'] and unit['data_completion_verified'])
                self.assertNotIn('comparison_copy_error', unit)
                proof = unit['comparison_copy']
                self.assertEqual((proof['candidate'], proof['proof_inputs'][self.OBJECT]),
                                 ('maintained_assembly_object', hashlib.sha256(raw).hexdigest()))
                self.assertEqual((proof['canonical_code_words'], len(proof['renamed_tables'])), (6, 2))
                self.assertEqual([(layout.assembled, sorted(layout.pieces)) for layout in self.layouts],
                                 [(True, ['.data', '.text'])])
                self.assertEqual(self.layouts[0].pieces['.text'],
                                 [(0, 0x30, 0x15001000), (0x30, 0x10, 0x15001030)])
                self.assertEqual(copies, [self.RAW_BASE, 'owned/data/800A0100/base.o'])

    def test_assembled_copy_gets_the_declared_extents_through_the_hook(self):
        unit, _, _, _, _ = self.run_hook(self.unit(), symbols=b'D_800A74D8 = 0x800A74D8; // size:0x5F0\n')
        self.assertIn('comparison_copy', unit)
        self.assertEqual([(layout.assembled, layout.declared_extents) for layout in self.layouts],
                         [(True, {'D_800A74D8': (0x800A74D8, 0x5F0)})])

    def test_assembled_data_needs_one_whole_section_placement_per_section(self):
        placed = self.unit()['data_ranges'][0]
        message = '^assembled data needs one whole-section placement per section$'
        # Two ranges of one section, each a linked range of the image from this object.
        halves = [{'size': 0x10}, {'start': 0x800A0110, 'size': 0x10}]
        self.assert_raw_kept(message, unit=self.unit(data_ranges=[{**placed, **half} for half in halves]),
                             placements=halves)
        self.assert_raw_kept(message, unit=self.unit(data_ranges=[dict(placed), dict(placed)]))
        self.assertEqual(self.layouts, [])
        # A range of a split section or of a section that holds no initialized data is not a whole
        # `.data` or `.rodata`.
        for section in ('.rodata.test_10', '.data.part', '.bss', '.text'):
            with self.subTest(section=section):
                self.assert_raw_kept(message, unit=self.unit(data_ranges=[{**placed, 'section': section}]))
                self.assertEqual(self.layouts, [])
        # The whole `.data` and a whole `.rodata` beside it are one range each.
        import test_objdiff_game_candidate as fixture
        raw = fixture.assembled_object(sections=[('.rodata', bytes(8), 2)])
        both = [{}, {'start': 0x800A0130, 'size': 8, 'output': '.game_rodata_test_rodata'}]
        unit, _, _, _, _ = self.run_hook(
            self.unit(data_ranges=[placed, {**placed, 'section': '.rodata', **both[1]}]), raw=raw, placements=both)
        self.assertNotIn('comparison_copy_error', unit)
        self.assertEqual({name: pieces for name, pieces in self.layouts[0].pieces.items() if name != '.text'},
                         {'.data': [(0, 0x20, 0x800A0100)], '.rodata': [(0, 8, 0x800A0130)]})


class MainComparisonCopyTests(unittest.TestCase):
    def run_hook(self, unit, canonical=b'canonical', error=None):
        seen = []

        def canonicalize(raw, described):
            if error:
                raise report.objdiff_candidate.AnnotationError(error)
            seen.append(described.pieces)
            return canonical or raw, {'symbols': []}

        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'OUTPUT', Path(tmp)), \
                patch.object(report.main_private_data, 'validated_rom', return_value=b'rom'), \
                patch.object(report.objdiff_game_candidate, 'canonicalize', side_effect=canonicalize), \
                patch.object(report.objdiff_game_candidate, 'verify', return_value={}) as verify:
            (Path(tmp) / 'code').mkdir()
            (Path(tmp) / 'code/base.o').write_bytes(b'raw')
            config = {'base_path': unit['base_path']}
            report.canonical_main_candidates([unit], [config])
            arguments = verify.call_args.args[3:] if verify.call_count else None
            return unit, config, (Path(tmp) / unit['base_path']).read_bytes(), arguments, seen

    def owner(self, **fields):
        return {'key': 'main/002E50', 'overlay': 'main', 'kind': 'source', 'start': 0x2E50,
                'source': 'src/main/init_2E50.c', 'complete': False,
                'candidate_origin': 'actual_build_object', 'base_path': 'code/base.o',
                'data_ranges': [{'section': '.rodata', 'start': 0x8002C080, 'size': 32}], **fields}

    def test_completed_main_source_is_copied_and_checked_against_the_rom(self):
        unit, config, written, arguments, seen = self.run_hook(self.owner())
        self.assertEqual((unit['base_path'], config['base_path'], written),
                         ('owned/main/002E50/base.o', 'owned/main/002E50/base.o', b'canonical'))
        self.assertEqual(arguments, (b'rom', 0x80000000))
        self.assertEqual(seen, [{'.text': [(0, 0x100000000 - 0x10002E50, 0x10002E50)],
                                 '.rodata': [(0, 32, 0x8002C080)]}])
        self.assertFalse(unit['complete'])

    def test_other_units_keep_their_base(self):
        for change in ({'overlay': 'game'}, {'kind': 'sdk'},
                       {'candidate_origin': 'C_only_assembly_excluded'}, {'data_ranges': []}):
            with self.subTest(change=change):
                unit, _, written, arguments, _ = self.run_hook(self.owner(**change))
                self.assertEqual((unit['base_path'], written, arguments), ('code/base.o', b'raw', None))

    def test_undescribed_owner_records_the_reason(self):
        unit, _, written, _, _ = self.run_hook(self.owner(), error='unsupported')
        self.assertEqual((unit['base_path'], written, unit['comparison_copy_error']),
                         ('code/base.o', b'raw', 'unsupported'))


class GameSdkComparisonCopyTests(unittest.TestCase):
    IMAGE = 'build/game-integrated/us/game.data.bin'

    def run_hook(self, unit, canonical=b'canonical'):
        import hashlib
        manifest = {'image': {'path': self.IMAGE, 'matches_rom': True, 'vram_start': 0x80082B20,
                              'sha256': hashlib.sha256(b'image').hexdigest()}, 'ranges': []}
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report, 'OUTPUT', Path(tmp) / 'out'), \
                patch.dict(sys.modules, {'link_game_data': MagicMock(load_manifest=lambda root: manifest)}), \
                patch.object(report.objdiff_game_candidate, 'canonicalize',
                             side_effect=lambda raw, layout: (canonical or raw, {'symbols': []})), \
                patch.object(report.objdiff_game_candidate, 'verify', return_value={}) as verify:
            root = Path(tmp)
            (root / self.IMAGE).parent.mkdir(parents=True)
            (root / self.IMAGE).write_bytes(b'image')
            (root / 'out/code').mkdir(parents=True)
            (root / 'out/code/base.o').write_bytes(b'raw')
            unit.setdefault('linked_inputs', {self.IMAGE: hashlib.sha256(b'image').hexdigest()})
            config = {'base_path': unit['base_path']}
            report.canonical_game_sdk_candidates([unit], [config])
            return unit, (root / 'out' / unit['base_path']).read_bytes(), verify.call_count

    def member(self, **fields):
        return {'key': 'game/047C00', 'overlay': 'game', 'kind': 'sdk', 'archive': 'libultrare', 'member': 'cosf.o',
                'start': 0x47C00, 'complete': True, 'data_completion_verified': True, 'base_path': 'code/base.o',
                'data_ranges': [{'section': '.rodata', 'start': 0x80098D70, 'size': 32, 'linker_mode': 'INFO',
                                 'data_completion_verified': True}], **fields}

    def test_linked_member_gets_a_verified_copy(self):
        unit, written, verified = self.run_hook(self.member())
        self.assertEqual((unit['base_path'], written, verified), ('owned/game/047C00/base.o', b'canonical', 1))
        self.assertEqual(unit['comparison_copy']['candidate'], 'archive_member')

    def test_reviewed_literal_owner_other_overlay_and_unverified_member_are_left_alone(self):
        for change in ({'comparison_copy': {'raw_base_path': 'code/base.o'}}, {'overlay': 'main'},
                       {'kind': 'source'}, {'complete': False}, {'data_completion_verified': False}):
            with self.subTest(change=change):
                unit, written, verified = self.run_hook(self.member(**change))
                self.assertEqual((unit['base_path'], written, verified), ('code/base.o', b'raw', 0))

    def test_unverified_placement_is_recorded_not_copied(self):
        unit = self.member()
        unit['data_ranges'][0]['data_completion_verified'] = False
        unit, written, _ = self.run_hook(unit)
        self.assertEqual((unit['base_path'], written), ('code/base.o', b'raw'))
        self.assertIn('one verified placement', unit['comparison_copy_error'])


class GameCOnlyLayoutTests(unittest.TestCase):
    def layout(self, unit, placed, symbols=(('func_15000040', 0x10, 0x20, 0x12, 0, 1),)):
        import hashlib
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report.objdiff_candidate, 'Elf',
                             return_value=MagicMock(names=['', '.text', '.rodata'], symbols=list(symbols))):
            linked = Path(tmp) / 'build/game-integrated/us/src/game/game_test.o'
            linked.parent.mkdir(parents=True)
            linked.write_bytes(b'linked')
            digest = hashlib.sha256(b'linked').hexdigest()
            for item in placed:
                item.setdefault('object', 'build/game-integrated/us/src/game/game_test.o')
                item.setdefault('object_sha256', digest)
            manifest = {'by_placement': {(r['start'], r['output']): r for r in placed}}
            return report.game_c_only_layout(unit, b'raw', manifest, {'func_15000040': (0x15000040, 0x20),
                                                                     'func_15100000': (0x15100000, 0x20)})

    def unit(self, sections):
        ranges = [{'kind': 'external_payload', 'linker_mode': 'INFO', 'section': section, 'start': start,
                   'size': size, 'sha256': 'h', 'output': section, 'input_selector': 'sel'}
                  for section, start, size in sections]
        return {'source': 'src/game/game_test.c', 'start': 0x40, 'end': 0x80, 'data_ranges': ranges}

    def placed(self, unit, **change):
        return [{'kind': 'source', 'start': r['start'], 'output': r['output'], 'size': r['size'],
                 'sha256': r['sha256'], 'input_selector': r['input_selector'], **change} for r in unit['data_ranges']]

    def test_split_ranges_become_pieces_of_the_unsplit_section(self):
        unit = self.unit([('.rodata.test_0', 0x800A0000, 8), ('.rodata.test_10', 0x800A0040, 12),
                          ('.data', 0x80083000, 4)])
        layout, proof = self.layout(unit, self.placed(unit))
        self.assertEqual(layout.pieces, {'.rodata': [(0, 8, 0x800A0000), (0x10, 12, 0x800A0040)],
                                         '.data': [(0, 4, 0x80083000)], '.text': [(0x10, 0x20, 0x15000040)]})
        self.assertEqual(list(proof), ['build/game-integrated/us/src/game/game_test.o'])

    def test_renamed_split_uses_the_reviewed_section_prefix(self):
        unit = self.unit([('.rodata.abc_10', 0x800A0040, 12)])
        with patch.dict(report.split_game_rodata.PREFIXES, {'game_test': 'abc'}):
            layout, _ = self.layout(unit, self.placed(unit))
            self.assertEqual(layout.pieces['.rodata'], [(0x10, 12, 0x800A0040)])
            wrong = self.unit([('.rodata.test_10', 0x800A0040, 12)])
            self.assertIsNone(self.layout(wrong, self.placed(wrong)))

    def test_range_not_linked_from_this_source_or_foreign_split_name_gives_no_layout(self):
        unit = self.unit([('.rodata', 0x800A0000, 8)])
        self.assertIsNone(self.layout(unit, []))
        for change in ({'kind': 'sdk'}, {'size': 4}, {'sha256': 'other'}, {'object_sha256': 'stale'},
                       {'object': 'build/game-integrated/us/src/game/other.o'}, {'input_selector': 'x'}):
            with self.subTest(change=change):
                self.assertIsNone(self.layout(unit, self.placed(unit, **change)))
        unit = self.unit([('.rodata.other_0', 0x800A0000, 8)])
        self.assertIsNone(self.layout(unit, self.placed(unit)))

    def test_candidate_without_code_gives_no_layout(self):
        unit = self.unit([('.rodata', 0x800A0000, 8)])
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report.objdiff_candidate, 'Elf', return_value=MagicMock(names=['', '.rodata'], symbols=[])):
            linked = Path(tmp) / 'build/game-integrated/us/src/game/game_test.o'
            linked.parent.mkdir(parents=True)
            linked.write_bytes(b'linked')
            placed = self.placed(unit, object='build/game-integrated/us/src/game/game_test.o',
                                 object_sha256=report.objdiff_targets.sha256(linked))
            manifest = {'by_placement': {(r['start'], r['output']): r for r in placed}}
            self.assertIsNone(report.game_c_only_layout(unit, b'raw', manifest, {}))

    def test_functions_outside_the_unit_span_or_unregistered_get_no_code_piece(self):
        unit = self.unit([('.rodata', 0x800A0000, 8)])
        symbols = (('func_15100000', 0, 0x20, 0x12, 0, 1), ('helper', 0x20, 8, 0x12, 0, 1),
                   ('func_15000040', 0x30, 0x20, 0x12, 0, 1))
        layout, _ = self.layout(unit, self.placed(unit), symbols)
        self.assertEqual(layout.pieces['.text'], [(0x30, 0x20, 0x15000040)])


class DebuggerReferencePreparationTests(unittest.TestCase):
    SPLIT = 'reference/us/asm/debugger/debugger.s'

    def run_ensure(self, present_before, produced):
        with tempfile.TemporaryDirectory() as tmp, patch.object(report, 'ROOT', Path(tmp)), \
                patch.object(report, 'OUTPUT', Path(tmp) / 'out'), \
                patch.object(report.subprocess, 'run') as run:
            split = Path(tmp) / self.SPLIT
            if present_before:
                split.parent.mkdir(parents=True)
                split.write_text('glabel x\n')

            def prepare(*args, **kwargs):
                if produced:
                    split.parent.mkdir(parents=True, exist_ok=True)
                    split.write_text('glabel x\n')
            run.side_effect = prepare
            report.ensure_reference()
            return run.call_args_list

    def test_existing_reference_is_reused(self):
        self.assertEqual(self.run_ensure(True, False), [])

    def test_missing_reference_is_prepared_once(self):
        calls = self.run_ensure(False, True)
        self.assertEqual([c.args[0] for c in calls], [['make', 'prepare-reference', 'PROFILE=us']])

    def test_failed_preparation_is_reported(self):
        with self.assertRaisesRegex(ValueError, 'debugger split'):
            self.run_ensure(False, False)
