"""Bank-0D backdrop tile formats: two-valued table rows, texture agreement, streams."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import backdrop_tile_codec as codec, backdrop_tile_inputs as inputs


def record(seed):
    return {'format': codec.FORMAT, 'faces': [
        [codec.NAMES[(seed + face * 7 + tile * tile) % 3 == 0] for tile in range(codec.TILES_PER_FACE)]
        for face in range(codec.FACES)]}


class BackdropTileTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name) / 'bank0D'
        self.sets = [record(seed) for seed in range(inputs.SETS)]
        backing = bytearray(inputs.SETS * 8)
        self.spans = []
        for index, source in enumerate(self.sets):
            packed = codec.compress(codec.encode(source))
            backing.extend(bytes((-len(backing)) % 8))
            struct.pack_into('>2I', backing, index * 8, len(backing),
                             len(packed) | (9 if index == inputs.SETS - 1 else 1) << 28)
            self.spans.append((len(backing), packed))
            backing.extend(packed)
        backing.extend(bytes((-len(backing)) % 8))
        self.backing = bytes(backing)
        self.parent = {'key': 'bank0D', 'directory_size': inputs.SETS * 8, 'rom_start': 0x200,
                       'rom_end': 0x200 + len(backing), 'original_sha256': inputs.sha(self.backing)}

    def test_table_rows_and_face_order(self):
        source = self.sets[0]
        raw = codec.encode(source)
        self.assertEqual(len(raw), 360)
        self.assertEqual(set(raw), {0, 1})
        self.assertEqual(codec.decode(raw), source)
        self.assertEqual(codec.encode(json.loads(json.dumps(source))), raw)
        # Stored index is face * 72 + tile; row 0 is ci8 and row 1 is ci4.
        changed = copy.deepcopy(source)
        changed['faces'][3][5] = 'ci4' if source['faces'][3][5] == 'ci8' else 'ci8'
        fresh = codec.encode(changed)
        self.assertEqual([i for i in range(360) if fresh[i] != raw[i]], [3 * 72 + 5])
        self.assertEqual(fresh[3 * 72 + 5], codec.NAMES.index(changed['faces'][3][5]))
        self.assertEqual((codec.texture_size('ci8'), codec.texture_size('ci4')), (2560, 1056))

    def test_invalid_sources_and_extents_fail_closed(self):
        source = self.sets[0]
        for value in (0, 1, True, None, 'CI4', 'rgba16', ['ci4']):
            changed = copy.deepcopy(source)
            changed['faces'][0][0] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                codec.encode(changed)
        for faces in (source['faces'][:4], source['faces'] + [source['faces'][0]],
                      [face[:71] for face in source['faces']], [face + ['ci4'] for face in source['faces']]):
            with self.assertRaises(ValueError):
                codec.encode({'format': codec.FORMAT, 'faces': faces})
        with self.assertRaises(ValueError):
            codec.encode(dict(source, raw='opaque'))
        for raw in (b'', bytes(359), bytes(361), bytes(359) + b'\x02', b'\xff' * 360):
            with self.assertRaises(ValueError):
                codec.decode(raw)
        stream = self.spans[0][1]
        for bad in (stream[:-1], stream + b'x', bytes(5), struct.pack('>I', 359) + stream[4:]):
            with self.assertRaises(ValueError):
                codec.unpack(bad)

    def test_streams_come_from_the_repository_encoder_and_match_level_six(self):
        import zlib
        for source in self.sets:
            raw = codec.encode(source)
            stream = codec.compress(raw)
            self.assertEqual(stream[:4], struct.pack('>I', 360))
            self.assertEqual(codec.unpack(stream), raw)
            host = zlib.compressobj(level=6, wbits=-15)
            self.assertEqual(stream[4:], host.compress(raw) + host.flush())
        for raw in (b'', bytes(359), bytes(361)):
            with self.assertRaises(ValueError):
                codec.compress(raw)

    def test_texture_agreement_uses_per_face_bases(self):
        source = self.sets[2]
        bases = [1000, 2000, 500, 3000, 4000]
        sizes = {base + tile: codec.texture_size(name)
                 for base, face in zip(bases, source['faces']) for tile, name in enumerate(face)}
        codec.check_tile_textures(source, bases, sizes.__getitem__)
        sizes[2000 + 9] = 2560 if sizes[2000 + 9] == 1056 else 1056
        with self.assertRaisesRegex(ValueError, 'disagrees'):
            codec.check_tile_textures(source, bases, sizes.__getitem__)
        with self.assertRaises(ValueError):
            codec.check_tile_textures(source, bases[:4], sizes.__getitem__)

    def test_face_bases_follow_native_pointers(self):
        base = 0x80082B20
        data = bytearray(0x800891BC - base + 28)
        for index in range(inputs.SETS):
            at = 0x80089130 + index * 20
            struct.pack_into('>5i', data, at - base, *(index * 1000 + face for face in range(5)))
            struct.pack_into('>I', data, 0x800891BC - base + index * 4, at)
        self.assertEqual(inputs.face_bases(bytes(data), base)[6], [6000, 6001, 6002, 6003, 6004])
        struct.pack_into('>I', data, 0x800891BC - base, 0x80000000)
        with self.assertRaises(ValueError):
            inputs.face_bases(bytes(data), base)

    def test_inputs_reproduce_streams_and_preserve_edits(self):
        manifest, source = inputs.reviewed(self.backing, self.parent)
        self.assertEqual(source, {'format': codec.FORMAT, 'sets': self.sets})
        self.assertEqual([row['offset'] for row in manifest['entries']], [a for a, _ in self.spans])
        inputs.ensure_inputs(self.directory, self.parent, self.backing)
        self.assertEqual(inputs.encoded(self.directory, self.parent, self.backing), self.spans)
        self.assertEqual(set(inputs.input_hashes(self.directory, self.parent, self.backing)),
                         {'backdrop-tiles/manifest.json', 'backdrop-tiles/backdrops.json'})
        path = self.directory / inputs.DIRECTORY / 'backdrops.json'
        edited = json.loads(path.read_text())
        edited['sets'][4]['faces'][1][70] = 'ci8' if edited['sets'][4]['faces'][1][70] == 'ci4' else 'ci4'
        path.write_text(json.dumps(edited))
        inputs.ensure_inputs(self.directory, self.parent, self.backing)
        self.assertEqual(json.loads(path.read_text()), edited)
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            inputs.encoded(self.directory, self.parent, self.backing)
        path.write_text(json.dumps({'format': codec.FORMAT, 'sets': self.sets[:6]}))
        with self.assertRaisesRegex(ValueError, 'exactly seven'):
            inputs.encoded(self.directory, self.parent, self.backing)

    def test_wrong_flags_order_and_parent_are_rejected(self):
        changed = bytearray(self.backing)
        struct.pack_into('>I', changed, 4, len(self.spans[0][1]) | 9 << 28)
        with self.assertRaises(ValueError):
            inputs.reviewed(bytes(changed), dict(self.parent, original_sha256=inputs.sha(changed)))
        changed = bytearray(self.backing)
        changed[8:16], changed[0:8] = self.backing[0:8], self.backing[8:16]
        with self.assertRaises(ValueError):
            inputs.reviewed(bytes(changed), dict(self.parent, original_sha256=inputs.sha(changed)))
        for parent in (dict(self.parent, key='bank0E'), dict(self.parent, directory_size=48),
                       dict(self.parent, original_sha256='0' * 64)):
            with self.assertRaises(ValueError):
                inputs.reviewed(self.backing, parent)

    def test_changed_native_consumer_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'evidence changed'):
            inputs.verify_consumers(bytes(0x400000), 0x15000000, bytes(0x40000), 0x80082B20)


if __name__ == '__main__':
    unittest.main()
