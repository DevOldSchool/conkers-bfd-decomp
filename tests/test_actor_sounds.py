"""Actor sound slot semantics and bank-12 source preservation."""
import copy
import json
from pathlib import Path
import struct
import tempfile
import unittest

from scripts import actor_sounds_codec as codec, actor_sounds_inputs as inputs

ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


def table(seed):
    slots = [None] * codec.SLOTS
    for slot in range(0, codec.SLOTS, 2):
        slots[slot] = {'chance': (seed * 37 + slot * 11) % 256, 'variant_count': (seed + slot) % 32,
                       'first_sound': 1 + seed * 100 + slot}
    return {'format': codec.FORMAT, 'slots': slots}


def resolve(word, random_byte, request=codec.SLOT_BASE):
    """func_1506E46C from 0x1506E540: request and slot word to the played sound."""
    if not word:
        return None
    override = request & 0xFF200000                      # 0x1506E540..0x1506E544
    if override:                                         # 0x1506E560..0x1506E578
        word = override | word & 0x00FFFFFF
    if word >> 16:
        if (word >> 24) < random_byte:
            return None
        count = word >> 16 & 0x1F
        return (word & 0x7FFF, count) if count else (word & 0x7FFF, 1)
    return (word, 1)


class ActorSoundCodecTests(unittest.TestCase):
    def test_bit_fields_match_the_native_resolver(self):
        source = {'format': codec.FORMAT, 'slots': [None] * codec.SLOTS}
        source['slots'][0] = {'chance': 255, 'variant_count': 2, 'first_sound': 0x46C}
        source['slots'][6] = {'chance': 0, 'variant_count': 0, 'first_sound': 0x167}
        source['slots'][15] = {'chance': 0x20, 'variant_count': 3, 'first_sound': 0x17E}
        raw = codec.encode(source)
        words = struct.unpack('>24I', raw)
        self.assertEqual((words[0], words[6], words[15]), (0xFF02046C, 0x00000167, 0x2003017E))
        self.assertEqual(codec.decode(raw), source)
        self.assertEqual(codec.encode(json.loads(json.dumps(source))), raw)
        self.assertEqual(resolve(words[0], 255), (0x46C, 2))
        self.assertEqual(resolve(words[6], 255), (0x167, 1))
        self.assertEqual(resolve(words[15], 0x20), (0x17E, 3))
        self.assertIsNone(resolve(words[15], 0x21))
        self.assertIsNone(resolve(words[1], 0))
        # A request that carries its own top byte replaces the slot's chance;
        # variant count and first sound still come from the slot.
        self.assertEqual(resolve(words[0], 0x10, codec.SLOT_BASE | 0x10000000), (0x46C, 2))
        self.assertIsNone(resolve(words[0], 0x11, codec.SLOT_BASE | 0x10000000))
        self.assertEqual(resolve(words[15], 0x80, codec.SLOT_BASE + 15 | 0xFF000000), (0x17E, 3))
        self.assertIsNone(resolve(words[1], 0, codec.SLOT_BASE + 1 | 0xFF000000))

    def test_every_field_changes_exactly_its_slot(self):
        source = table(3)
        raw = codec.encode(source)
        for slot, record in enumerate(source['slots']):
            if record is None:
                continue
            for field in codec.FIELDS:
                changed = copy.deepcopy(source)
                changed['slots'][slot][field] ^= 1
                fresh = codec.encode(changed)
                self.assertEqual([i // 4 for i in range(len(raw)) if raw[i] != fresh[i]], [slot])

    def test_invalid_sources_and_unreviewed_bits_are_rejected(self):
        good = table(1)
        for slots in (good['slots'][:-1], good['slots'] + [None], 'x',
                      [{'chance': 0, 'variant_count': 0, 'first_sound': 0}] + good['slots'][1:],
                      [{'chance': 256, 'variant_count': 0, 'first_sound': 1}] + good['slots'][1:],
                      [{'chance': 0, 'variant_count': 32, 'first_sound': 1}] + good['slots'][1:],
                      [{'chance': 0, 'variant_count': 0, 'first_sound': 0x8000}] + good['slots'][1:],
                      [{'chance': True, 'variant_count': 0, 'first_sound': 1}] + good['slots'][1:],
                      [{'chance': 0, 'variant_count': 0, 'first_sound': 1, 'word': 1}] + good['slots'][1:],
                      [0x167] + good['slots'][1:]):
            with self.subTest(slots=str(slots)[:50]), self.assertRaises(ValueError):
                codec.encode(dict(good, slots=slots))
        with self.assertRaises(ValueError):
            codec.encode(dict(good, format='other'))
        for word in (0x00200001, 0x00400001, 0x00800001, 0x00008001):
            with self.subTest(word=hex(word)), self.assertRaises(ValueError):
                codec.decode(struct.pack('>I', word) + bytes(92))
        for data in (b'', bytes(95), bytes(100)):
            with self.assertRaises(ValueError):
                codec.decode(data)


class ActorSoundInputTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name) / 'bank12'
        self.directory.mkdir()
        self.types = (0, 59, 186)
        size = 8 * inputs.ACTOR_TYPES
        backing = bytearray(size)
        cursor = size
        for actor_type in range(inputs.ACTOR_TYPES):
            stored = 96 if actor_type in self.types else 0
            struct.pack_into('>II', backing, 8 * actor_type, cursor,
                             stored | (0x80000000 if actor_type == inputs.ACTOR_TYPES - 1 else 0))
            if stored:
                backing.extend(codec.encode(table(actor_type)))
                cursor += stored
        self.backing = bytes(backing)
        self.expected = {'key': 'bank12', 'directory_size': size, 'rom_start': 64,
                         'rom_end': 64 + len(backing), 'original_sha256': inputs.sha(self.backing)}
        inputs.ensure_inputs(self.directory, self.expected, self.backing)
        self.source = self.directory / inputs.DIRECTORY / 'sounds.json'

    def test_tables_are_keyed_by_actor_type_and_rebuilt(self):
        spans = inputs.encoded(self.directory, self.expected, self.backing)
        self.assertEqual([offset for offset, _ in spans], [1496, 1592, 1688])
        self.assertEqual(b''.join(data for _, data in spans), self.backing[1496:])
        self.assertEqual(set(json.loads(self.source.read_text())['tables']), {'0', '59', '186'})

    def test_edits_missing_types_and_changed_manifest_fail(self):
        original = json.loads(self.source.read_text())
        changed = copy.deepcopy(original)
        changed['tables']['59']['slots'][0]['first_sound'] += 1
        self.source.write_text(json.dumps(changed))
        before = self.source.read_bytes()
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            inputs.encoded(self.directory, self.expected, self.backing)
        self.assertEqual(self.source.read_bytes(), before)
        del changed['tables']['59']
        self.source.write_text(json.dumps(changed))
        with self.assertRaisesRegex(ValueError, 'reviewed actor types'):
            inputs.encoded(self.directory, self.expected, self.backing)
        (self.directory / inputs.DIRECTORY / 'manifest.json').write_text('{}')
        with self.assertRaisesRegex(ValueError, 'manifest differs'):
            inputs.input_hashes(self.directory, self.expected, self.backing)

    def test_compressed_short_or_trailing_storage_is_rejected(self):
        for change in ('flag', 'size', 'tail'):
            backing = bytearray(self.backing)
            if change == 'flag':
                backing[4] |= 0x10
            elif change == 'size':
                struct.pack_into('>I', backing, 4, 92)
            else:
                backing.extend(bytes(8))
            expected = dict(self.expected, original_sha256=inputs.sha(bytes(backing)),
                            rom_end=64 + len(backing))
            with self.subTest(change), self.assertRaises(ValueError):
                inputs.reviewed(bytes(backing), expected)


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class ActorSoundRomTests(unittest.TestCase):
    def test_bank_12_is_reproduced_and_consumers_are_pinned(self):
        from scripts import model_assets, rzip_archive
        path, layout = model_assets.resolve_rom('us', ROM)
        rom, _ = rzip_archive.read_rom(path)
        game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
        inputs.verify_consumers(game.code, layout['game_vram'], rom)
        changed = bytearray(rom)
        changed[0xF568] ^= 1
        with self.assertRaises(ValueError):
            inputs.verify_consumers(game.code, layout['game_vram'], bytes(changed))
        # func_1506E46C subtracts 2000 slots (lw -0x1F40) and func_15016850
        # loads only actor types below 0xBB, the directory's record count.
        base = layout['game_vram']
        self.assertEqual(struct.unpack_from('>I', game.code, 0x1506E54C - base)[0] & 0xFFFF, 0xE0C0)
        self.assertEqual(-0x1F40 // 4, -codec.SLOT_BASE)
        bank = rzip_archive.parse_asset_banks(rom, layout['asset_table'])[0x12]
        backing = rom[bank.start:bank.end]
        expected = {'key': 'bank12', 'directory_size': 8 * inputs.ACTOR_TYPES, 'rom_start': bank.start,
                    'rom_end': bank.end, 'original_sha256': inputs.sha(backing)}
        manifest, source = inputs.reviewed(backing, expected)
        self.assertEqual(len(manifest['entries']), 17)
        self.assertEqual(sum(entry['stored_size'] for entry in manifest['entries']), 1632)
        self.assertEqual(source['tables']['0']['slots'][0],
                         {'chance': 255, 'variant_count': 2, 'first_sound': 0x46C})
        self.assertEqual(source['tables']['178']['slots'], [None] * 24)


if __name__ == '__main__':
    unittest.main()
