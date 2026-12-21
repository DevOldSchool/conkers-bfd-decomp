"""Native character-default widths, zero lanes, unconsumed bytes and compression."""
import copy
import hashlib
from pathlib import Path
import struct
import sys
import unittest

try:
    from scripts import character_defaults_codec as codec, character_defaults_inputs as inputs
    ROOT = Path(__file__).resolve().parent.parent
except ModuleNotFoundError:  # draft location: build/us/manual-attempts/round-43/bank11
    HERE = Path(__file__).resolve().parent
    ROOT = HERE.parents[4]
    sys.path[:0] = [str(HERE), str(ROOT / 'scripts')]
    import character_defaults_codec as codec
    import character_defaults_inputs as inputs

ROM = ROOT / 'roms/baserom.us.z64'
BANK_START, BANK_END = 0x12FBCF0, 0x12FF550


def sample(expressions=2, *, unconsumed=False):
    values = {'u8': 0xFE, 's8': -3, 'u16': 0xFFFE, 's16': -3, 'u32': 0xFFFFFFFE}
    defaults = {codec.key(o, k): values[k] for o, k in codec.DEFAULT_FIELDS}
    if unconsumed:
        defaults.update({codec.unconsumed_key(o, k): 0x64 for o, k in codec.DEFAULT_UNCONSUMED})
    rows = [{codec.key(o, k): values[k] - i for o, k in codec.EXPRESSION_FIELDS}
            for i in range(expressions)]
    return {'defaults': defaults, 'expressions': rows}


class CharacterDefaultsCodecTests(unittest.TestCase):
    def test_field_map_covers_both_native_records_exactly_once(self):
        used = codec._coverage(codec.DEFAULTS_SIZE, codec.DEFAULT_FIELDS,
                               codec.DEFAULT_ZERO_OFFSETS, codec.DEFAULT_UNCONSUMED)
        self.assertNotIn(None, used)
        self.assertEqual(used.count('zero'), 2)
        self.assertEqual(sum(struct.calcsize('>' + codec.FORMATS[k][0])
                             for _, k in codec.DEFAULT_FIELDS), 59)
        used = codec._coverage(codec.EXPRESSION_SIZE, codec.EXPRESSION_FIELDS,
                               codec.EXPRESSION_ZERO_OFFSETS)
        self.assertEqual(used.count('zero'), 1)

    def test_native_widths_and_signedness(self):
        data = codec.encode(sample(1))
        base = codec.DEFAULTS_OFFSET
        self.assertEqual(data[base:base + 2], b'\xff\xfd')            # s16 at 00
        self.assertEqual(data[base + 0x0E:base + 0x10], b'\xff\xfe')  # u16 at 0E
        self.assertEqual(data[base + 0x2C], 0xFD)                     # s8 at 2C
        self.assertEqual(data[base + 0x34:base + 0x38], b'\xff\xff\xff\xfe')
        self.assertEqual(data[codec.EXPRESSION_OFFSET + 6:codec.EXPRESSION_OFFSET + 8], b'\xff\xfe')
        self.assertEqual(codec.decode(data), sample(1))

    def test_generated_directory_terminal_flag_and_alignment(self):
        for count, size in ((0, 80), (1, 96), (2, 112), (3, 112), (7, 160), (30, 384), (90, 992)):
            with self.subTest(count=count):
                data = codec.encode(sample(count))
                self.assertEqual(len(data), size)
                self.assertEqual(struct.unpack_from('>4I', data),
                                 (16, 64, 80 if count else 0, 0x80000000 | count * 10))
                end = 80 + count * 10
                self.assertFalse(any(data[end:]))
                self.assertEqual(codec.decode(data), sample(count))

    def test_zero_lanes_reject_unexplained_storage(self):
        data = bytearray(codec.encode(sample(1)))
        for position in (16 + 0x13, 16 + 0x3D, 80 + 5):
            with self.subTest(position=position):
                changed = bytearray(data)
                changed[position] = 1
                with self.assertRaisesRegex(ValueError, 'unexplained storage'):
                    codec.decode(bytes(changed))
                with self.assertRaisesRegex(ValueError, 'unexplained storage'):
                    codec.decode(bytes(changed), unconsumed=True)

    def test_unconsumed_bytes_are_rejected_unless_explicitly_exposed(self):
        data = bytearray(codec.encode(sample(1)))
        for offset, _ in codec.DEFAULT_UNCONSUMED:
            with self.subTest(offset=offset):
                changed = bytearray(data)
                changed[16 + offset] = 0x64
                with self.assertRaisesRegex(ValueError, 'unexplained storage'):
                    codec.decode(bytes(changed))
                record = codec.decode(bytes(changed), unconsumed=True)
                self.assertEqual(record['defaults'][codec.unconsumed_key(offset, 'u8')], 0x64)
                self.assertEqual(codec.encode(record, unconsumed=True), bytes(changed))
        with self.assertRaisesRegex(ValueError, 'unknown or missing'):
            codec.encode(sample(1, unconsumed=True))
        with self.assertRaisesRegex(ValueError, 'unknown or missing'):
            codec.encode(sample(1), unconsumed=True)

    def test_every_field_changes_the_encoding(self):
        record = sample(2, unconsumed=True)
        base = codec.encode(record, unconsumed=True)
        holders = [record['defaults'], *record['expressions']]
        count = 0
        for holder in holders:
            for name in holder:
                changed = copy.deepcopy(record)
                target = changed['defaults'] if holder is record['defaults'] else \
                    changed['expressions'][record['expressions'].index(holder)]
                target[name] ^= 1
                self.assertNotEqual(codec.encode(changed, unconsumed=True), base, name)
                count += 1
        self.assertEqual(count, 45 + 2 * 8)

    def test_invalid_sources_fail_closed(self):
        cases = []
        record = sample(1); del record['defaults']['u8_04']; cases.append(record)
        record = sample(1); record['defaults']['raw'] = 0; cases.append(record)
        record = sample(1); record['defaults']['u8_04'] = 256; cases.append(record)
        record = sample(1); record['defaults']['s8_2C'] = 128; cases.append(record)
        record = sample(1); record['defaults']['s16_00'] = True; cases.append(record)
        record = sample(1); record['defaults']['u16_0E'] = 1.0; cases.append(record)
        record = sample(1); record['expressions'][0]['u16_06'] = -1; cases.append(record)
        record = sample(1); record['expressions'][0]['u8_05'] = 0; cases.append(record)
        record = sample(1); record['expressions'] = tuple(record['expressions']); cases.append(record)
        record = sample(256); cases.append(record)
        record = sample(1); record['padding'] = ''; cases.append(record)
        for index, record in enumerate(cases):
            with self.subTest(index=index), self.assertRaises(ValueError):
                codec.encode(record)

    def test_invalid_containers_fail_closed(self):
        data = codec.encode(sample(1))
        cases = [data[:-16], data + bytes(16), data[:79], b'']
        for position, value in ((3, 17), (7, 65), (11, 81), (12, 0), (15, 11)):
            changed = bytearray(data)
            changed[position] = value
            cases.append(bytes(changed))
        empty = bytearray(codec.encode(sample(0)))
        empty[11] = 80  # an empty child must store offset zero
        cases.append(bytes(empty))
        for index, case in enumerate(cases):
            with self.subTest(index=index), self.assertRaises(ValueError):
                codec.decode(case)

    def test_compression_round_trip_and_malformed_streams(self):
        data = codec.encode(sample(3))
        blob = codec.compress(data)
        self.assertEqual(struct.unpack_from('>I', blob)[0], len(data))
        self.assertEqual(codec.unpack(blob), data)
        for case in (blob[:4], blob[:-1], blob + b'\0',
                     struct.pack('>I', len(data) + 16) + blob[4:],
                     struct.pack('>I', len(data) - 16) + blob[4:],
                     struct.pack('>I', 81) + blob[4:], blob[:4] + b'\xff' * 8):
            with self.subTest(case=case[:8]), self.assertRaises(ValueError):
                codec.unpack(case)


class CharacterDefaultsInputTests(unittest.TestCase):
    def setUp(self):
        backing = bytearray(inputs.DIRECTORY_SIZE)
        self.streams = {}
        for index in range(inputs.SLOTS):
            if index in inputs.EMPTY_SLOTS:
                struct.pack_into('>II', backing, index * 8, len(backing), 0)
                continue
            decoded = bytearray(codec.encode(sample(index % 4)))
            decoded[16] = index  # distinct records
            if index % 2:
                decoded[16 + 0x31] = 0xFF  # stored, never loaded
            stream = codec.compress(bytes(decoded))
            offset = len(backing)
            flags = 0x90000000 if index == inputs.SLOTS - 1 else 0x10000000
            struct.pack_into('>II', backing, index * 8, offset, len(stream) | flags)
            backing.extend(stream)
            backing.extend(b'\xcc' * ((-len(backing)) % 8))
            self.streams[index] = (offset, stream)
        self.backing = bytes(backing)
        self.parent = {'key': 'bank11', 'rom_start': 6, 'rom_end': 6 + len(backing),
                       'directory_size': inputs.DIRECTORY_SIZE,
                       'original_sha256': hashlib.sha256(self.backing).hexdigest()}

    def test_strict_selection_excludes_streams_with_unconsumed_storage(self):
        manifest, source = inputs.reviewed(self.backing, self.parent, unconsumed=False)
        even = [i for i in self.streams if not i % 2]
        self.assertFalse(manifest['unconsumed_fields'])
        self.assertEqual([row['index'] for row in manifest['entries']], even)
        self.assertEqual(manifest['excluded'], [i for i in self.streams if i % 2])
        self.assertTrue(all('unconsumed_u8_31' not in e['defaults'] for e in source['entries']))
        spans = inputs.encode_source(source, manifest)
        self.assertEqual(spans, [self.streams[i] for i in even])

    def test_ruling_mode_names_the_unconsumed_bytes_and_selects_every_stream(self):
        manifest, source = inputs.reviewed(self.backing, self.parent, unconsumed=True)
        self.assertTrue(manifest['unconsumed_fields'])
        self.assertEqual(manifest['excluded'], [])
        self.assertEqual(source['entries'][1]['defaults']['unconsumed_u8_31'], 0xFF)
        self.assertEqual(inputs.encode_source(source, manifest), list(self.streams.values()))

    def test_default_policy_follows_ruling_3(self):
        # RULING 3 (maintainer, 2026-12-20) admits the named unconsumed_* bytes.
        self.assertIs(inputs.UNCONSUMED_RULING, True)
        self.assertEqual(inputs.reviewed(self.backing, self.parent),
                         inputs.reviewed(self.backing, self.parent, unconsumed=True))

    def test_edits_selection_changes_and_policy_mixups_fail(self):
        manifest, source = inputs.reviewed(self.backing, self.parent, unconsumed=False)
        changed = copy.deepcopy(source)
        changed['entries'][0]['defaults']['u8_04'] ^= 1
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            inputs.encode_source(changed, manifest)
        changed = copy.deepcopy(source)
        changed['entries'][0]['expressions'].append(sample(1)['expressions'][0])
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            inputs.encode_source(changed, manifest)
        changed = copy.deepcopy(source)
        changed['entries'][0]['index'] = 1
        with self.assertRaisesRegex(ValueError, 'selection changed'):
            inputs.encode_source(changed, manifest)
        changed = copy.deepcopy(source)
        changed['entries'].pop()
        with self.assertRaisesRegex(ValueError, 'invalid character-default bank source'):
            inputs.encode_source(changed, manifest)
        changed = copy.deepcopy(source)
        changed['entries'][0]['defaults']['unconsumed_u8_31'] = 0
        with self.assertRaisesRegex(ValueError, 'unknown or missing'):
            inputs.encode_source(changed, manifest)
        _, ruled = inputs.reviewed(self.backing, self.parent, unconsumed=True)
        with self.assertRaises(ValueError):
            inputs.encode_source(ruled, manifest)

    def test_bank_mutations_fail_closed(self):
        def parent(data):
            return {**self.parent, 'original_sha256': hashlib.sha256(data).hexdigest()}
        with self.assertRaisesRegex(ValueError, 'reviewed storage'):
            inputs.reviewed(self.backing[:-1] + b'\0', self.parent)
        with self.assertRaisesRegex(ValueError, 'reviewed storage'):
            inputs.reviewed(self.backing, {**self.parent, 'key': 'bank12'})
        changed = bytearray(self.backing)
        struct.pack_into('>I', changed, 4, struct.unpack_from('>I', changed, 4)[0] ^ 0x20000000)
        with self.assertRaisesRegex(ValueError, 'extent or flags'):
            inputs.reviewed(bytes(changed), parent(changed))
        changed = bytearray(self.backing)
        offset, stream = self.streams[84]
        struct.pack_into('>II', changed, 85 * 8, offset + len(stream), 0x10000001)
        with self.assertRaisesRegex(ValueError, 'empty character-default slot'):
            inputs.reviewed(bytes(changed), parent(changed))
        changed = bytearray(self.backing)
        offset, stream = self.streams[0]
        changed[offset + len(stream) - 1] ^= 0xFF
        with self.assertRaises(ValueError):
            inputs.reviewed(bytes(changed), parent(changed))


@unittest.skipUnless(ROM.is_file(), 'requires the US ROM')
class CharacterDefaultsRomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        rom = ROM.read_bytes()
        if hashlib.sha1(rom).hexdigest() != '4cbadd3c4e0729dec46af64ad018050eada4f47a':
            raise unittest.SkipTest('requires the normalized US ROM')
        cls.backing = rom[BANK_START:BANK_END]
        cls.parent = {'key': 'bank11', 'rom_start': BANK_START, 'rom_end': BANK_END,
                      'directory_size': 1496,
                      'original_sha256': hashlib.sha256(cls.backing).hexdigest()}

    def test_no_original_stream_is_free_of_unconsumed_storage(self):
        manifest, source = inputs.reviewed(self.backing, self.parent, unconsumed=False)
        self.assertEqual((manifest['entries'], source['entries']), ([], []))
        self.assertEqual(len(manifest['excluded']), 186)

    def test_named_fields_reproduce_every_stream_when_unconsumed_bytes_are_exposed(self):
        manifest, source = inputs.reviewed(self.backing, self.parent, unconsumed=True)
        spans = inputs.encode_source(source, manifest)
        self.assertEqual(len(spans), 186)
        self.assertEqual(sum(len(data) for _, data in spans), 12271)
        self.assertEqual(sum(len(e['expressions']) for e in source['entries']), 258)
        for offset, data in spans:
            self.assertEqual(self.backing[offset:offset + len(data)], data)
        values = {(e['defaults']['unconsumed_u8_31'], e['defaults']['unconsumed_u8_32'])
                  for e in source['entries']}
        self.assertEqual(values, {(255, 100), (255, 200)})
        self.assertEqual(sum(e['defaults']['unconsumed_u8_16'] for e in source['entries']), 8)


if __name__ == '__main__':
    unittest.main()
