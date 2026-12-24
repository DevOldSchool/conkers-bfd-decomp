from __future__ import annotations

import hashlib
import importlib.util
import json
import re
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'scripts'))
import data_boundaries as data


def placement(name='game_rodata_pool', address=0x1020, size=0x20, payload=None,
              selector='*pool.o(.rodata)', mode='INFO'):
    text = (f'.{name} 0x{address:X} ({mode}) : SUBALIGN(4) {{ {selector} }}\n'
            f'ASSERT(SIZEOF(.{name}) == 0 || SIZEOF(.{name}) == {size}, "extent")\n')
    if payload is not None:
        text += f'__{name}_payload_size = {payload};\n'
    return text


class DataBoundaryTests(unittest.TestCase):
    def test_zero_gaps_remain_unassigned(self):
        spans = data.partition(0x1000, bytes(0x50), data.external_mappings(
            placement(payload=0x14), 'evidence.ld'))
        self.assertEqual([(s['start'], s['end'], s['kind']) for s in spans], [
            (0x1000, 0x1020, 'unassigned'), (0x1020, 0x1034, 'external_payload'),
            (0x1034, 0x1050, 'unassigned')])
        self.assertEqual(sum(s['size'] for s in spans), 0x50)
        self.assertEqual(spans[1]['compiler_padding_bytes'], 12)

    def test_invalid_ranges_fail(self):
        for spans in ([{'start': 0, 'end': 5}, {'start': 4, 'end': 8}],
                      [{'start': -1, 'end': 3}], [{'start': 0, 'end': 17}],
                      [{'start': 4, 'end': 4}]):
            with self.subTest(spans=spans), self.assertRaises(ValueError):
                data.partition(0, bytes(16), spans)

    def test_no_ownership_inferred_from_nonzero_or_zero_bytes(self):
        raw = bytes(range(16))
        spans = data.partition(100, raw, [])
        self.assertEqual(len(spans), 1)
        self.assertEqual(spans[0]['kind'], 'unassigned')
        self.assertEqual(spans[0]['sha256'], hashlib.sha256(raw).hexdigest())

    def test_missing_conflicting_duplicate_and_invalid_extents_fail(self):
        cases = [placement().split('ASSERT')[0], placement() + placement(),
                 placement() + 'ASSERT(SIZEOF(.game_rodata_pool) == 48, "changed")',
                 placement(payload=0), placement(payload=0x21), placement(payload=3),
                 placement(payload=0x10), placement(selector='*pool.o(.rodata) *other.o(.data)'),
                 placement().replace('(INFO)', '(COPY)'),
                 placement().replace('0x1020', '4128')]
        for text in cases:
            with self.subTest(text=text), self.assertRaises(ValueError):
                data.external_mappings(text, 'evidence.ld')

    def test_noload_does_not_imply_bss(self):
        result = data.external_mappings(placement(name='sdk_seed_data', mode='NOLOAD',
            selector='build/game-libs/us/libultra_2_0G.a:random.o(.data)'), 'sdk.ld')
        self.assertEqual(result[0]['input'], '.data')
        self.assertEqual(result[0]['end'] - result[0]['start'], 32)

    def test_real_constructor_payload_excludes_neighbor(self):
        mappings = data.external_mappings((ROOT / 'config/game/us-rodata.ld').read_text(), 'game.ld')
        pool = next(s for s in mappings if s['output'] == '.game_rodata_981e0_28c')
        self.assertEqual((pool['start'], pool['end']), (0x80099D8C, 0x80099E98))
        self.assertEqual(pool['emitted_size'], 0x10C)
        self.assertEqual(pool['compiler_padding_bytes'], 0)
        tail = next(s for s in mappings if s['output'] == '.game_rodata_981e0_398')
        self.assertEqual((tail['start'], tail['end']), (0x80099EAC, 0x80099F2C))

    def test_allocated_debugger_ranges_follow_canonical_profile(self):
        mapped = data.debugger_source_mappings(ROOT)
        self.assertEqual([(r['start'], r['end'], r['input']) for r in mapped], [
            (0x160036F0, 0x16003C70, '.data'), (0x16003C70, 0x16003CE0, '.data'),
            (0x16003CE0, 0x16004800, '.rodata'), (0x16004800, 0x16004960, '.rodata')])
        self.assertTrue(all(r['kind'] == 'source_placement' and r['linker_mode'] == 'allocated'
                            for r in mapped))
        self.assertEqual([r['emitted_size'] for r in mapped], [1408, 112, 2848, 352])

    def test_allocated_debugger_rejects_unreviewed_source_path(self):
        profile = {'segments': [{'name': 'debugger', 'start': 0, 'vram': 0x16000000,
                                 'subsegments': [{'start': 0, 'type': '.data', 'name': '../other'},
                                                 [16, 'data', 'raw']]}]}
        with patch.object(data, 'original_asset_profile', return_value=profile):
            with self.assertRaisesRegex(ValueError, 'owner'):
                data.debugger_source_mappings(ROOT)

    def test_shared_backing_counted_once_and_bss_excluded(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            for overlay in ('main', 'game', 'debugger'):
                (root / 'config' / overlay).mkdir(parents=True)
                (root / f'config/{overlay}/us-rodata.ld').write_text('')
            (root / 'config/game/us-sdk.ld').write_text(
                placement(name='sdk_shared', address=0x1000, size=16,
                          selector='build/game-libs/us/lib.a:controller.o(.data)', mode='NOLOAD') +
                placement(name='sdk_workspace', address=0x9000, size=16,
                          selector='build/game-libs/us/lib.a:pfs.o(.bss)', mode='NOLOAD'))
            digest = hashlib.sha1(bytes(32)).hexdigest()
            (root / 'config/rzip_layouts.json').write_text(json.dumps({'profiles': {'us': {
                'normalized_sha1': [digest], 'game_format': 'rzip', 'game_start': '0x0',
                'game_end': '0x20', 'game_data_vram': '0x2000'}}}))
            with patch.object(data, 'debugger_source_mappings', return_value=[]), \
                    patch.object(data, 'checked_manifest', side_effect=lambda root, images, digest: images), \
                    patch.object(data.main_private_data, 'validated_rom', return_value=bytes(32)), \
                    patch.object(data, 'main_image', return_value=(bytes(32), 0x1000,
                        [{'start': 0x1000, 'end': 0x1010, 'kind': 'sdk_placement'}])), \
                    patch.object(data.rzip_archive, 'parse_game_archive', return_value=SimpleNamespace(data=bytes(32))), \
                    patch.object(data.rom_span, 'debugger_image', return_value=(b'', bytes(32), 0, 0x3000, digest)):
                result = data.audit(root)
            main = result['images']['main']
            self.assertEqual(main['mapped_bytes'], 16)
            self.assertEqual(main['ranges'][0]['shared_placements'][0]['consumer_overlay'], 'game')
            self.assertEqual(result['images']['game']['mapped_bytes'], 0)
            self.assertEqual(len(result['excluded_bindings']), 1)

    def test_failed_generation_removes_previous_audit(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            output = root / 'build/us/data-boundaries/audit.json'
            output.parent.mkdir(parents=True)
            output.write_text('{}')
            with patch.object(data, 'audit', side_effect=ValueError('bad ROM')), self.assertRaises(ValueError):
                data.generate(root)
            self.assertFalse(output.exists())

    def test_command_does_not_install_objdiff_or_build(self):
        spec = importlib.util.spec_from_file_location('objdiff_command', ROOT / 'scripts/objdiff.py')
        command = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(command)
        with patch.object(sys, 'argv', ['objdiff.py', 'data-audit']), \
                patch.object(command, 'install', side_effect=AssertionError('download')), \
                patch.object(data, 'generate', return_value=0) as generate:
            self.assertEqual(command.main(), 0)
        generate.assert_called_once_with(ROOT)


class CheckedManifestTests(unittest.TestCase):
    def fixture(self, root):
        (root / 'config/data').mkdir(parents=True)
        (root / 'src/main').mkdir(parents=True)
        (root / 'src/main/pool.c').touch()
        images = {'main': {'vram_start': 0x1000, 'vram_end': 0x1030, 'ranges': [
            {'start': 0x1000, 'end': 0x1020, 'kind': 'external_payload',
             'input': '.rodata', 'input_selector': '*pool.o(.rodata)'},
            {'start': 0x1020, 'end': 0x1030, 'kind': 'unassigned'}]}}
        document = {'schema_version': 2, 'rom_sha1': 'rom', 'owners': {'main': [
            {'address': '0x00001000', 'section': '.rodata',
             'owner': {'sources': ['src/main/pool.c', 'src/done/main/pool.c']}}]}}
        return images, document

    def test_extent_follows_build_without_copying_boundary_into_manifest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            images, document = self.fixture(root)
            (root / 'config/data/us.json').write_text(json.dumps(document))
            images['main']['ranges'][0]['end'] = 0x1024
            images['main']['ranges'][1]['start'] = 0x1024
            result = data.checked_manifest(root, images, 'rom')['main']['ranges']
            self.assertEqual(result[0]['end'], 0x1024)
            self.assertEqual(result[0]['owner'], document['owners']['main'][0]['owner'])
            self.assertIsNone(result[1]['owner'])

    def test_missing_extra_duplicate_wrong_section_and_invented_owners_fail(self):
        from copy import deepcopy
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            images, document = self.fixture(root)
            for change in ('missing', 'extra', 'duplicate', 'section', 'source', 'sdk',
                           'decimal', 'rom', 'extent'):
                bad = deepcopy(document)
                owners = bad['owners']['main']
                if change == 'missing':
                    owners.clear()
                elif change == 'extra':
                    owners.append({**owners[0], 'address': '0x00001020'})
                elif change == 'duplicate':
                    owners.append(dict(owners[0]))
                elif change == 'section':
                    owners[0]['section'] = '.data'
                elif change == 'source':
                    owners[0]['owner'] = {'sources': ['src/main/fake.c']}
                elif change == 'sdk':
                    owners[0]['owner'] = {'archive': 'fake', 'member': 'pool.o'}
                elif change == 'decimal':
                    owners[0]['address'] = 4096
                elif change == 'rom':
                    bad['rom_sha1'] = 'different'
                else:
                    owners[0]['end'] = '0x00001020'
                (root / 'config/data/us.json').write_text(json.dumps(bad))
                with self.subTest(change=change), self.assertRaises(ValueError):
                    data.checked_manifest(root, deepcopy(images), 'rom')

    def test_source_move_preserves_manifest_without_editing_owners(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            images, document = self.fixture(root)
            manifest = root / 'config/data/us.json'
            manifest.write_text(json.dumps(document))
            before = manifest.read_bytes()
            data.checked_manifest(root, images, 'rom')
            destination = root / 'src/done/main/pool.c'
            destination.parent.mkdir(parents=True)
            (root / 'src/main/pool.c').rename(destination)
            data.checked_manifest(root, images, 'rom')
            self.assertEqual(manifest.read_bytes(), before)
            self.assertEqual(data.active_source(root, document['owners']['main'][0]['owner']['sources']),
                             'src/done/main/pool.c')

    def test_real_source_owners_support_raw_and_done_paths(self):
        document = json.loads((ROOT / 'config/data/us.json').read_text())
        for records in document['owners'].values():
            for record in records:
                sources = record['owner'].get('sources')
                if sources:
                    raw = sources[0].replace('src/done/', 'src/')
                    with self.subTest(address=record['address'], source=raw):
                        self.assertEqual(sources, [raw, raw.replace('src/', 'src/done/', 1)])

    def test_real_external_placements_have_matching_source_owners(self):
        # Run without a ROM in public CI and GAME-only verify-batch. A new
        # linker placement must not silently omit its ownership record.
        document = json.loads((ROOT / 'config/data/us.json').read_text())
        for overlay in ('game', 'debugger'):
            path = f'config/{overlay}/us-rodata.ld'
            owners = {(int(record['address'], 16), record['section']): record['owner']
                      for record in document['owners'][overlay]}
            for mapping in data.external_mappings((ROOT / path).read_text(), path):
                if mapping['input'] in ('.bss', '.sbss'):
                    continue
                key = (mapping['start'], mapping['input'])
                with self.subTest(path=path, address=hex(key[0]), section=key[1]):
                    self.assertIn(key, owners, 'external placement needs a data owner')
                    sources = owners[key]['sources']
                    self.assertTrue(sources)
                    for source in sources:
                        self.assertEqual('*' + data.object_stem(source) + '.o(' + key[1] + ')',
                                         mapping['input_selector'])
                    data.active_source(ROOT, sources)

    def test_main_data_linked_from_units_has_matching_source_owners(self):
        # Main links its data from the units' own sections in the canonical
        # map; there is no INFO script for it. Every such entry needs an owner
        # whose object is the one the entry names. Runs without a ROM.
        self.assertFalse((ROOT / 'config/main/us-rodata.ld').exists())
        document = json.loads((ROOT / 'config/data/us.json').read_text())
        owners = {(int(record['address'], 16), record['section']): record['owner']
                  for record in document['owners']['main']}
        text = (ROOT / 'config/profiles/us.yaml').read_text()
        rows = re.findall(r'^\s*-\s*\{start:\s*(0x2[0-9A-F]{4}),\s*type:\s*(\.(?:data|rodata)),\s*name:\s*([\w/]+)',
                          text, re.M)
        self.assertGreaterEqual(len(rows), 19)
        # No linked entry is written in a form this check would not read.
        self.assertEqual(len(rows), len(re.findall(r'type:\s*\.(?:data|rodata)\b', text.split('- name: debugger')[0])))
        self.assertIn(('0x2C930', '.rodata', 'done/main/data/main_data_8002C930'), rows)
        for start, section, name in rows:
            key = (0x80000000 + int(start, 16), section)
            with self.subTest(start=start, section=section, name=name):
                self.assertIn(key, owners, 'linked data needs a data owner')
                for source in owners[key]['sources']:
                    self.assertEqual(data.object_stem(source), Path(name).name)
                data.active_source(ROOT, owners[key]['sources'])

    def test_maintained_main_assembly_is_linked_under_its_rom_offset(self):
        self.assertEqual(data.object_stem('src/main/init_6240.s'), '6240')
        self.assertEqual(data.object_stem('src/done/main/init_71D0.s'), '71D0')
        for source in ('src/main/init_6240.c', 'src/game/init_6240.s', 'src/main/tlb.s',
                       'src/done/main/init_EB00.c'):
            with self.subTest(source=source):
                self.assertEqual(data.object_stem(source), Path(source).stem)

    def test_a_main_data_only_file_owns_the_section_the_map_links_from_it(self):
        if not (ROOT / 'roms/baserom.us.z64').is_file():
            self.skipTest('owned US ROM unavailable')
        _, _, owned = data.main_image(ROOT, data.main_private_data.validated_rom(ROOT))
        owner = next(o for o in owned if o['start'] == 0x8002C930)
        self.assertEqual((owner['end'], owner['kind'], owner['input'], owner['linker_mode']),
                         (0x8002C960, 'source_placement', '.rodata', 'allocated'))
        self.assertEqual(owner['source'], 'src/done/main/data/main_data_8002C930.c')
        self.assertEqual(owner['input_selector'], '*main_data_8002C930.o(.rodata)')
        self.assertTrue((ROOT / owner['source']).is_file())

    def test_main_names_the_source_of_a_linked_section_or_refuses(self):
        for name, source in (('done/main/init_A420', 'src/done/main/init_A420.c'),
                             ('done/main/data/main_data_8002C930', 'src/done/main/data/main_data_8002C930.c'),
                             ('6240', 'src/main/init_6240.s')):
            with self.subTest(name=name):
                self.assertEqual(data.main_section_source(name), source)
        for name in ('done/main/data/deeper/file', 'done/game/data/game_data_80082FA0', 'done/main/../game/x',
                     'done/main/data/', '', 'main/init_A420'):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, 'unsupported main source data owner'):
                data.main_section_source(name)

    def test_active_source_rejects_missing_and_ambiguous_alternatives(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            sources = ['raw.c', 'done.c']
            with self.assertRaisesRegex(ValueError, 'exactly one'):
                data.active_source(root, sources)
            (root / 'done.c').touch()
            self.assertEqual(data.active_source(root, sources), 'done.c')
            (root / 'raw.c').touch()
            with self.assertRaisesRegex(ValueError, 'exactly one'):
                data.active_source(root, sources)


if __name__ == '__main__':
    unittest.main()
