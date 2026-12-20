"""Round-44 flat-rest additions to the landed flat texture families (ROM-backed).

Covers the rows added to texture_mip_chain, texture_indexed_sources and
texture_ci8_sources (the lane's core variant). Each must pass its family's own
guards; the two new mip layouts must regenerate their consumer-proven
model-storage siblings; refused readings stay refused. The lane's eleven
structured-source rows (blueprint tiles 133-142, 1587, 2367, 3425) await a
maintainer ruling and must stay out of every table, flat.yaml texture row and
encoder key.
"""
import json
import unittest
from pathlib import Path

from scripts import (texture_ci8_sources as ci8, texture_indexed_sources as indexed,
                     texture_mip_chain as chain, texture_structured_sources as structured,
                     texture_tmem_structure as tmem)

ROOT = Path(__file__).resolve().parents[1]
ROM = ROOT / 'roms/baserom.us.z64'

NEW_MIP = {7689: 'ci8-32x32-5', 7690: 'ci8-32x32-5', 7691: 'ci8-32x32-5', 7693: 'ci8-32x32-5',
           4523: 'ci4-64x32-5', 615: 'ci8-32x16-4', 7699: 'ci8-16x16-4'}
# Consumer-proven (model display list) siblings with the two new level tables.
LAYOUT_SIBLINGS = {'ci8-32x16-4': (1614, 2336, 2727), 'ci8-16x16-4': (1070, 1651, 3929)}
NEW_INDEXED = {380: ('ci4-mip', 32, 64), 1265: ('ci4-mip', 32, 64), 7664: ('ci4-mip', 32, 64),
               900: ('ci8', 64, 16), 1257: ('ci8', 32, 32), 1892: ('ci8', 32, 32),
               1893: ('ci8', 32, 32), 1705: ('ci8', 16, 16)}
NEW_CI8 = {1880: (32, 64), 1881: (32, 64)}
# Ruling-flagged structured readings (texture_tmem_structure.DROPPED margin
# refusals), runtime resource ID -> physical flat index. Not wired.
HELD_FOR_RULING = {133: 133, 134: 134, 135: 135, 136: 136, 138: 138, 140: 140, 141: 141,
                   142: 142, 1587: 1587, 2367: 2365, 3425: 3423}


class TableTests(unittest.TestCase):
    def test_new_rows_are_listed_once_in_their_tables(self):
        for resource, name in NEW_MIP.items():
            self.assertEqual(chain.RESOURCE_LAYOUT[resource], name)
        table = indexed.image_table()
        for resource, contract in NEW_INDEXED.items():
            self.assertEqual(table[resource], contract)
        table = ci8.image_table()
        for resource, geometry in NEW_CI8.items():
            self.assertEqual(table[resource], geometry)

    def test_image_review_refusals_stay_out(self):
        # The tmem lane refused these because an alternative picture was also
        # plausible.
        review_refused = {r for r, why in tmem.DROPPED.items() if 'image review' in why}
        self.assertFalse(review_refused & set(structured.RESOURCE_IDS))

    def test_ruling_flagged_rows_stay_raw(self):
        held = set(HELD_FOR_RULING)
        self.assertTrue(held <= {r for r, why in tmem.DROPPED.items() if 'margin' in why})
        self.assertFalse(held & set(structured.RESOURCE_IDS))
        self.assertFalse(held & (set(indexed.image_table()) | set(ci8.image_table())
                                 | set(chain.RESOURCE_LAYOUT)))
        keys = {f'{index:04d}' for index in HELD_FOR_RULING.values()}
        encoders = json.loads((ROOT / 'config/texture_encoders.us.json').read_text())['encoders']
        self.assertFalse(keys & set(encoders))
        rows = (ROOT / 'config/profiles/us/assets/flat.yaml').read_text()
        for key in keys:
            self.assertNotIn(f'flat/textures/{key}]', rows)
        self.assertFalse({3352, 3079, 4033} & (set(indexed.image_table()) | set(ci8.image_table())))


@unittest.skipUnless(ROM.is_file(), 'US reference ROM is not available')
class RomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from scripts import texture_catalog
        rom = ROM.read_bytes()
        _, entries, _ = texture_catalog.runtime_context(ROM, rom)
        cls.payloads = {entry.index: entry.data for entry in entries}

    def test_new_mip_rows_regenerate_under_exactly_their_layout(self):
        for resource, name in NEW_MIP.items():
            payload = self.payloads[resource]
            self.assertEqual(chain.regenerating_layouts(payload), [name], resource)
            self.assertIsNotNone(chain.storage_contract(resource, payload), resource)

    def test_new_layouts_regenerate_their_model_storage_siblings(self):
        for name, siblings in LAYOUT_SIBLINGS.items():
            for sibling in siblings:
                self.assertEqual(chain.regenerating_layouts(self.payloads[sibling]), [name], sibling)

    def test_a_changed_reduced_level_is_refused(self):
        payload = bytearray(self.payloads[615])
        payload[chain.levels(chain.LAYOUTS['ci8-32x16-4'])[1]['offset']] ^= 1
        self.assertIsNone(chain.storage_contract(615, bytes(payload)))

    def test_new_indexed_and_ci8_rows_meet_their_contracts(self):
        for resource, (fmt, width, height) in NEW_INDEXED.items():
            self.assertIsNotNone(indexed.storage_contract(resource, self.payloads[resource], fmt, width, height),
                                 resource)
        for resource, (width, height) in NEW_CI8.items():
            self.assertIsNotNone(ci8.storage_contract(resource, self.payloads[resource], width, height), resource)

    def test_other_geometries_of_the_new_single_level_rows_are_refused(self):
        for resource, (fmt, width, height) in NEW_INDEXED.items():
            if fmt == 'ci4-mip':
                continue
            for other in indexed.GEOMETRIES[fmt][len(self.payloads[resource])]:
                if other != (width, height):
                    self.assertIsNone(indexed.storage_contract(resource, self.payloads[resource], fmt, *other))
        for resource, geometry in NEW_CI8.items():
            for other in ci8.GEOMETRIES[2560]:
                if other != geometry:
                    self.assertIsNone(ci8.storage_contract(resource, self.payloads[resource], *other))

    def test_3352_stays_refused(self):
        payload = self.payloads[3352]
        self.assertEqual(len(payload), 160)
        self.assertIsNone(indexed.single_level_tlut_order(payload, 'ci4', 16, 16))


if __name__ == '__main__':
    unittest.main()
