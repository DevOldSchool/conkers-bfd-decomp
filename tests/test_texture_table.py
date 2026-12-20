"""Raw-1D flat texture ID table: native widths, null slots and source preservation."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import texture_table_codec as codec, texture_table_inputs as inputs


class TextureTableTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name) / 'raw1D'
        self.source = {'format': codec.FORMAT, 'texture_ids': [3007, None, 1, 65535, None, 3042]}
        self.payload = codec.encode(self.source)
        self.parent = {'key': inputs.KEY, 'rom_start': 0x40, 'rom_end': 0x40 + len(self.payload),
                       'original_sha256': inputs.sha(self.payload),
                       'outer_record': {'stored_size': len(self.payload), 'flags': 8}}

    def test_halfword_roundtrip_and_null_is_the_only_empty_slot(self):
        self.assertEqual(self.payload, struct.pack('>6H', 3007, 0, 1, 65535, 0, 3042))
        self.assertEqual(codec.decode(self.payload), self.source)
        self.assertEqual(codec.encode(json.loads(json.dumps(self.source))), self.payload)
        for value in (0, -1, 65536, True, 1.0, '7', [7]):
            changed = copy.deepcopy(self.source)
            changed['texture_ids'][0] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                codec.encode(changed)

    def test_invalid_sources_and_extents_fail_closed(self):
        for source in ({}, [], dict(self.source, raw='00'), dict(self.source, format='other'),
                       {'format': codec.FORMAT, 'texture_ids': []},
                       {'format': codec.FORMAT, 'texture_ids': (1, 2)}):
            with self.assertRaises(ValueError):
                codec.encode(source)
        for raw in (b'', b'\x00', bytes(3)):
            with self.assertRaises(ValueError):
                codec.decode(raw)

    def test_every_id_mutation_changes_exactly_its_halfword(self):
        for index in range(len(self.source['texture_ids'])):
            changed = copy.deepcopy(self.source)
            changed['texture_ids'][index] = 0x1234
            fresh = codec.encode(changed)
            self.assertEqual(fresh[:index * 2] + fresh[index * 2 + 2:],
                             self.payload[:index * 2] + self.payload[index * 2 + 2:])
            self.assertEqual(fresh[index * 2:index * 2 + 2], b'\x12\x34')

    def test_inputs_are_published_once_and_edits_are_not_replaced(self):
        inputs.ensure_inputs(self.directory, self.parent, self.payload)
        self.assertEqual(inputs.encoded(self.directory, self.parent, self.payload), [(0, self.payload)])
        hashes = inputs.input_hashes(self.directory, self.parent, self.payload)
        self.assertEqual(set(hashes), {'manifest.json', 'table.json'})
        edited = dict(self.source, texture_ids=[3008] + self.source['texture_ids'][1:])
        (self.directory / 'table.json').write_text(json.dumps(edited))
        inputs.ensure_inputs(self.directory, self.parent, self.payload)
        self.assertEqual(json.loads((self.directory / 'table.json').read_text()), edited)
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            inputs.encoded(self.directory, self.parent, self.payload)

    def test_changed_backing_or_outer_record_is_rejected(self):
        for parent in (dict(self.parent, key='bank1D'),
                       dict(self.parent, outer_record={'stored_size': len(self.payload), 'flags': 0}),
                       dict(self.parent, outer_record={'stored_size': len(self.payload) + 2, 'flags': 8}),
                       dict(self.parent, original_sha256=inputs.sha(b'other'))):
            with self.assertRaises(ValueError):
                inputs.reviewed(self.payload, parent)
        with self.assertRaises(ValueError):
            inputs.reviewed(self.payload + b'\x00\x00', self.parent)

    def test_changed_native_consumer_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'evidence changed'):
            inputs.verify_consumers(bytes(0x400000), 0x15000000, bytes(0x40000), 0x80082B20)


if __name__ == '__main__':
    unittest.main()
