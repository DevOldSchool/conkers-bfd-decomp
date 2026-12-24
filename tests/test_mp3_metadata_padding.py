"""Uniform fill after terminated ID3v1 fields: derived extents, one closed form, source recovery.

Bytes after a terminator that are not one repeated printable character have no
source form. The one exception is derived, not stored: the title remainder that
follows the rule of 2026-12-24 (a shared constant, then the artist text).
"""
import copy
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from scripts import mp3_metadata_codec as tags, mp3_metadata_padding_codec as codec
from scripts import mp3_metadata_build as metadata, mp3_metadata_padding_build as padding
from scripts import mp3_spectral_build as build
from test_mp3_spectral_build import fixture

# The 21 bytes after the title terminator of the reviewed US records. They are
# not uniform, so padding.json can never describe them; codec.title_remainder derives them.
TITLE_RESIDUE = b' /c:"" /a:"Robin Bean'
FILL = {'kind': 'fill', 'character': ' '}


def tag(title=b'untitled\0' + TITLE_RESIDUE, artist=b'Robin Beanland\0' + b' ' * 15):
    """The shape of the 151 reviewed US records."""
    return b'TAG' + title + artist + b' ' * 30 + b'2000' + b' ' * 28 + b'00' + b'\0'


def space_filled_tag():
    """The shape of the five reviewed records that have no terminator."""
    return tag(b'untitled'.ljust(30), b'Robin Beanland'.ljust(30))


def metadata_fixture_tag():
    """The tag of tests/test_mp3_metadata_build.py: a terminated title with unexplained residue."""
    return (b'TAG' + b'title\0' + b'UNEXPLAINED'.ljust(24, b'!')
            + b'artist'.ljust(30, b' ') + b'album'.ljust(30, b' ')
            + b'2000' + b'comment'.ljust(30, b' ') + bytes([101]))


def apply(spans, base=None):
    image = bytearray(base if base is not None else bytes(codec.RECORD_SIZE))
    for at, data in spans:
        image[at:at + len(data)] = data
    return image


class FillCodecTests(unittest.TestCase):
    def setUp(self):
        self.tag = tags.decode(tag())
        self.record = codec.decode(tag())

    def test_only_the_uniform_remainder_is_owned_and_its_extent_is_derived(self):
        self.assertEqual(self.record, {'format': codec.FORMAT, 'fields': {'artist': FILL}})
        # Both fields have bytes after their NUL; only the artist's are uniform.
        self.assertEqual(codec.padded_fields(self.tag), [('title', 12, 21), ('artist', 48, 15)])
        self.assertEqual(codec.encode(self.record, self.tag), [(48, b' ' * 15)])
        # Text and fill are disjoint; only the derived title remainder is left.
        joined = tags.merge([*tags.encode(self.tag), *codec.encode(self.record, self.tag)])
        self.assertEqual(joined, [(0, tag()[:12]), (33, tag()[33:])])
        self.assertEqual(sum(len(data) for _, data in joined), 92 + 15)
        # A record whose fields fill their widths has nothing for this codec.
        filled = space_filled_tag()
        self.assertEqual(codec.decode(filled), {'format': codec.FORMAT, 'fields': {}})
        self.assertEqual(codec.encode(codec.decode(filled), tags.decode(filled)), [])
        # Neither does the metadata fixture: its only remainder is not uniform.
        self.assertEqual(codec.decode(metadata_fixture_tag())['fields'], {})

    def test_fill_edit_changes_exactly_its_extent_and_follows_the_tag_text(self):
        changed = copy.deepcopy(self.record)
        changed['fields']['artist']['character'] = '.'
        expected = bytearray(tag()); expected[48:63] = b'.' * 15
        self.assertEqual(apply(codec.encode(changed, self.tag), tag()), expected)
        self.assertEqual(codec.decode(bytes(expected))['fields'], {'artist': {'kind': 'fill', 'character': '.'}})
        longer = copy.deepcopy(self.tag)
        longer['fields']['artist']['text'] = 'Robin Beanland Jr'
        self.assertEqual(codec.padded_fields(longer)[1], ('artist', 51, 12))
        self.assertEqual(codec.encode(self.record, longer), [(51, b' ' * 12)])
        # A terminator in the last byte, or no terminator, leaves nothing to fill.
        for field in ({'text': 'x' * 29, 'terminated': True}, {'text': 'x' * 30, 'terminated': False}):
            full = copy.deepcopy(self.tag); full['fields']['artist'] = field
            self.assertEqual([name for name, _, _ in codec.padded_fields(full)], ['title'])
            with self.assertRaises(ValueError): codec.encode(self.record, full)
            self.assertEqual(codec.encode({'format': codec.FORMAT, 'fields': {}}, full), [])

    def test_uniform_remainder_of_any_field_is_one_fill_and_a_subset_may_be_named(self):
        both = tag(title=b'untitled\0' + b'#' * 21)
        record = codec.decode(both)
        self.assertEqual(record['fields'], {'title': {'kind': 'fill', 'character': '#'}, 'artist': FILL})
        record_tag = tags.decode(both)
        self.assertEqual(codec.encode(record, record_tag), [(12, b'#' * 21), (48, b' ' * 15)])
        # Naming fewer fields produces fewer ranges; the reviewed manifest decides which are required.
        for names in (('title',), ('artist',), ()):
            subset = {'format': codec.FORMAT, 'fields': {name: record['fields'][name] for name in names}}
            self.assertEqual([at for at, _ in codec.encode(subset, record_tag)],
                             [at for name, at, _ in codec.padded_fields(record_tag) if name in names])

    def test_non_uniform_remainder_is_not_owned(self):
        # One changed byte anywhere in the artist remainder removes the field: no
        # source form exists for it, printable or not.
        for offset in range(48, 63):
            for value in (0, 9, 31, ord('x'), 127, 128, 255):
                changed = bytearray(tag()); changed[offset] = value
                with self.subTest(offset=offset, value=value):
                    self.assertEqual(codec.decode(bytes(changed))['fields'], {})
        # The title residue is never represented, whatever printable bytes it holds.
        for offset in range(12, 33):
            changed = bytearray(tag()); changed[offset] ^= 1
            self.assertEqual(codec.decode(bytes(changed)), self.record)
        # A uniform remainder of a non-printable byte (including NUL) is not owned either.
        for value in (0, 9, 31, 127, 255):
            changed = bytearray(tag()); changed[48:63] = bytes([value]) * 15
            self.assertEqual(codec.decode(bytes(changed))['fields'], {})
        for raw in (tag()[:-1], tag() + b'\0', b'BAD' + tag()[3:], b''):
            with self.assertRaises(ValueError): codec.decode(raw)

    def test_text_entries_overrides_and_malformed_sources_rejected(self):
        residue = TITLE_RESIDUE.decode()
        mutations = [
            # No text or byte form exists, for the non-uniform field or for the uniform one.
            lambda r: r['fields'].update(title={'kind': 'text', 'text': residue}),
            lambda r: r['fields'].update(title={'kind': 'fill', 'character': residue}),
            lambda r: r['fields'].update(title={'kind': 'fill', 'character': ' ', 'text': residue}),
            lambda r: r['fields'].update(title=residue), lambda r: r['fields'].update(title=None),
            lambda r: r['fields'].update(artist={'kind': 'text', 'text': ' ' * 15}),
            lambda r: r['fields'].update(artist={'kind': 'text', 'text': 'abcdefghijklmno'}),
            lambda r: r['fields'].update(artist={'kind': 'text', 'character': ' '}),
            lambda r: r['fields']['artist'].update(kind='bytes'), lambda r: r['fields']['artist'].update(kind=['fill']),
            lambda r: r['fields']['artist'].update(kind=True),
            lambda r: r['fields']['artist'].update(hex='20'), lambda r: r['fields']['artist'].update(raw='20'),
            lambda r: r['fields']['artist'].update(offset=48), lambda r: r['fields']['artist'].update(length=15),
            lambda r: r['fields']['artist'].update(text=' ' * 15),
            lambda r: r['fields']['artist'].update(character='  '), lambda r: r['fields']['artist'].update(character=''),
            lambda r: r['fields']['artist'].update(character='\0'), lambda r: r['fields']['artist'].update(character='\x7f'),
            lambda r: r['fields']['artist'].update(character='é'), lambda r: r['fields']['artist'].update(character=32),
            lambda r: r['fields']['artist'].update(character=[' ']), lambda r: r['fields']['artist'].update(character=b' '),
            lambda r: r['fields'].update(artist={'kind': 'fill'}), lambda r: r['fields'].update(artist={'character': ' '}),
            # Fields without bytes after a terminator cannot be named.
            lambda r: r['fields'].update(album=dict(FILL)), lambda r: r['fields'].update(comment=dict(FILL)),
            lambda r: r['fields'].update(genre=dict(FILL)),
            lambda r: r.update(raw='00'), lambda r: r.update(format='other'), lambda r: r.pop('format'),
            lambda r: r.update(format='id3v1-field-padding-v1'), lambda r: r.update(fields=[['artist', dict(FILL)]])]
        for number, mutate in enumerate(mutations):
            record = copy.deepcopy(self.record); mutate(record)
            with self.subTest(mutation=number), self.assertRaises(ValueError):
                codec.encode(record, self.tag)
        for record in (None, [], 'fill'):
            with self.assertRaises(ValueError): codec.encode(record, self.tag)
        # The tag text source is validated by its own codec first.
        broken = copy.deepcopy(self.tag); broken['fields']['title']['text'] = 'x' * 30
        with self.assertRaises(ValueError): codec.encode(self.record, broken)


class TitleRemainderTests(unittest.TestCase):
    def test_remainder_is_the_constant_and_the_artist_cut_at_the_title_width(self):
        self.assertEqual(len(codec.INFERRED_TAGGER_SWITCHES), 11)
        record = tags.decode(tag())
        self.assertEqual(codec.title_remainder(record), [(12, TITLE_RESIDUE)])
        joined = tags.merge([*tags.encode(record), *codec.encode(codec.decode(tag()), record),
                             *codec.title_remainder(record)])
        self.assertEqual(joined, [(0, tag())])
        # It follows the typed text: another artist, another title length, no terminator.
        other = copy.deepcopy(record); other['fields']['artist']['text'] = 'Someone Else'
        self.assertEqual(codec.title_remainder(other), [(12, b' /c:"" /a:"Someone El')])
        other['fields']['title']['text'] = 'untitled 2'
        self.assertEqual(codec.title_remainder(other), [(14, b' /c:"" /a:"Someone ')])
        other['fields']['title']['text'] = 'x' * 24
        self.assertEqual(codec.title_remainder(other), [(28, b' /c:"')])
        other['fields']['title'] = {'text': 'x' * 29, 'terminated': True}
        self.assertEqual(codec.title_remainder(other), [])
        self.assertEqual(codec.title_remainder(tags.decode(space_filled_tag())), [])
        # Text that does not reach the field width is refused, never padded.
        other = copy.deepcopy(record); other['fields']['artist']['text'] = 'Nine char'
        with self.assertRaisesRegex(ValueError, 'longer than'): codec.title_remainder(other)


class FillBuildTests(unittest.TestCase):
    def stream(self, record):
        original = self.audio + record + b'unknown tail'
        ranges, count, selected = build.codec.reviewed_ranges(original)
        return original, {'entry': 7, 'rom_start': 6, 'rom_end': 6 + len(original),
            'frame_count': count, 'selected_frames': selected,
            'original_sha256': build.sha256(original), 'rom_ranges': [[6 + a, 6 + z] for a, z in ranges]}

    def setUp(self):
        temporary = tempfile.TemporaryDirectory(); self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        # A stream whose terminal stuffing passes its child's checks (report_ranges reviews it);
        # 'unknown tail' is deliberately unexplained, so stay outside the residue inventory.
        from test_mp3_stuffing import fixture as stuffing_fixture
        self.records, original = stuffing_fixture(coded=9, flush=0, cue_frame=0)[:2]
        inventory = patch.object(build.residue, 'ENTRIES', ()); inventory.start(); self.addCleanup(inventory.stop)
        self.offset = metadata.mp3_assets.parse_mp3_cue_stream(original).trailing_offset
        self.audio = original[:self.offset]
        self.original, self.expected = self.stream(tag())
        self.directory = self.root / build.input_directory(7)
        build.texture_build.publish_inputs(self.directory, build.input_files(self.expected, self.records))
        raw = self.directory / build.raw_relative_name(7); raw.parent.mkdir(parents=True)
        raw.write_bytes(self.original)
        metadata.initialize(self.root, self.original, self.expected)
        build.cues.initialize(self.root, self.original, self.expected)
        padding.initialize(self.root, self.original, self.expected)
        self.meta = self.root / metadata.input_directory(7)
        self.pad = self.root / padding.input_directory(7)
        self.contract, self.record, self.tag_contract = padding.reviewed_padding(self.original, self.expected)

    def test_contract_owns_one_artist_range_and_entries_are_pinned(self):
        at = self.offset
        self.assertEqual(self.contract['ranges'], [[at + 48, at + 63]])
        self.assertEqual(self.contract['tag_fields_sha256'], self.tag_contract['fields_sha256'])
        self.assertEqual(self.record, {'format': codec.FORMAT, 'fields': {'artist': FILL}})
        spans, hashes = padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)
        self.assertEqual(spans, [(at + 48, b' ' * 15)])
        self.assertEqual(sorted(hashes), ['manifest.json', 'padding.json'])
        self.assertEqual(json.loads((self.pad / 'padding.json').read_text()), self.record)
        self.assertIsNone(padding.reviewed_padding(self.original, dict(self.expected, entry=118)))
        with self.assertRaisesRegex(ValueError, 'backing differs'):
            padding.reviewed_padding(self.original + b'X', self.expected)
        with self.assertRaises(ValueError): padding.input_directory(118)
        with self.assertRaises(ValueError): padding.input_directory('7')
        self.assertEqual(set(padding.ENTRIES) | {118, 119, 141, 142, 175}, set(metadata.ENTRIES))
        self.assertEqual(len(padding.ENTRIES), 151)
        self.assertEqual((padding.REVIEWED_FIELDS, padding.REVIEWED_FILL_BYTES), (('artist',), 15))

    def test_record_without_uniform_remainder_has_no_source(self):
        for record in (metadata_fixture_tag(), space_filled_tag()):
            original, expected = self.stream(record)
            self.assertIsNone(padding.reviewed_padding(original, expected))
            root = self.root / 'other'
            padding.initialize(root, original, expected)
            self.assertFalse((root / padding.input_directory(7)).exists())
            self.assertEqual(build.report_ranges(original, expected),
                             self.tracked_ranges(original, expected))

    def tracked_ranges(self, original, expected):
        """Report ranges without this child: coefficients, tag text, cues and terminal stuffing."""
        ranges, _, _ = build.codec.reviewed_ranges(original, include_partial=True)
        ranges += metadata.reviewed_tag(original, expected)[0]['ranges']
        reviewed = build.cues.reviewed_stream(original, expected)
        if reviewed is not None:
            ranges += reviewed[0]['ranges']
        ranges += build.stuffing.reviewed_stream(original, expected)['ranges']
        return [[a, a + len(data)] for a, data in tags.merge([(a, original[a:z]) for a, z in ranges])]

    def test_verify_entries_pins_exactly_one_artist_fill_per_entry(self):
        with patch.object(padding, 'ENTRIES', (7,)):
            wanted = {'entries': 1, 'bytes': 15, 'title_bytes': 21}
            self.assertEqual(padding.verify_entries([(self.expected, self.original)]), wanted)
            unrelated = dict(self.expected, entry=8)
            self.assertEqual(padding.verify_entries([(unrelated, self.original), (self.expected, self.original)]),
                             wanted)
            with self.assertRaisesRegex(ValueError, 'missing from the stream set'):
                padding.verify_entries([(unrelated, self.original)])
            for record, reason in ((metadata_fixture_tag(), 'no uniform field fill'),
                                   (space_filled_tag(), 'no uniform field fill'),
                                   (tag(artist=b'Robin Beanland\0' + b' ' * 14 + b'x'), 'no uniform field fill'),
                                   (tag(title=b'untitled\0' + b' ' * 21), 'exactly its artist fill'),
                                   (tag(artist=b'Robin Beanlan\0' + b' ' * 16), 'exactly its artist fill'),
                                   # One changed byte, in the constant or in the artist characters.
                                   (tag(title=b'untitled\0' + b' /d:"" /a:"Robin Bean'), 'outside the reviewed rule'),
                                   (tag(title=b'untitled\0' + b' /c:"" /a:"Robin Beam'), 'outside the reviewed rule'),
                                   (tag(title=b'untitled \0' + b' /c:"" /a:"Robin Bea'), 'outside the reviewed rule')):
                original, expected = self.stream(record)
                with self.assertRaisesRegex(ValueError, reason):
                    padding.verify_entries([(expected, original)])
        with self.assertRaisesRegex(ValueError, 'missing from the stream set'):
            padding.verify_entries([(self.expected, self.original)])

    def test_composition_and_report_credit_the_fill_and_the_derived_title_remainder(self):
        at = self.offset
        packed, spans, hashes = build.packed_stream(self.directory, self.expected,
            include_partial=True, include_metadata=True, include_padding=True)
        self.assertEqual(packed, self.original)
        self.assertEqual(sum(len(data) for _, data in spans), 414 + 128)
        # Text, fill and title remainder close the whole record; the remainder adds no input.
        self.assertTrue(any(start <= at and start + len(data) == at + 128 and data.endswith(tag())
                            for start, data in spans))
        self.assertEqual(len(hashes), 7)
        text_only = build.packed_stream(self.directory, self.expected, include_partial=True, include_metadata=True)
        self.assertEqual(sum(len(data) for _, data in text_only[1]), 414 + 92)
        with self.assertRaisesRegex(ValueError, 'placed by the tag text'):
            build.packed_stream(self.directory, self.expected, include_partial=True, include_padding=True)
        ranges = build.report_ranges(self.original, self.expected)
        self.assertTrue(any(start <= at and end == at + 128 for start, end in ranges))
        self.assertEqual(sum(end - start for start, end in ranges)
                         - sum(end - start for start, end in self.tracked_ranges(self.original, self.expected)), 36)
        from test_objdiff_data_targets import object_file, targets
        linked = self.root / 'build/us/assets/audio/mp3/streams/0007.o'
        linked.parent.mkdir(parents=True); linked.write_bytes(object_file([('.data', 1, 3, packed)]))
        with patch.object(targets, 'ROOT', self.root):
            unit, _ = targets.prepare_mp3_spectral_stream(self.original, self.expected, output=self.root / 'report')
            self.assertEqual(unit['report_data_bytes'], sum(end - start for start, end in ranges))
            self.assertEqual(unit['report_data_bytes'],
                             sum(end - start for start, end in self.tracked_ranges(self.original, self.expected)) + 36)
            self.assertEqual(len(unit['source_inputs']), 9)
            # The whole linked object is compared with the ROM, uncredited tail included.
            for position in (at + 48, at + 62, at + 12, len(packed) - 1):
                changed = bytearray(packed); changed[position] ^= 1
                linked.write_bytes(object_file([('.data', 1, 3, changed)]))
                with self.assertRaisesRegex(ValueError, 'linked candidate differs'):
                    targets.prepare_mp3_spectral_stream(self.original, self.expected, output=self.root / 'report')

    def test_missing_and_changed_inputs_preserved_and_explicit_recovery(self):
        files = padding.input_files(self.contract, self.record)
        for name, value in (('padding.json', None), ('padding.json', b'bad'), ('manifest.json', b'{}')):
            for filename, data in files.items(): (self.pad / filename).write_bytes(data)
            path = self.pad / name
            if value is None: path.unlink()
            else: path.write_bytes(value)
            before = {p.name: p.read_bytes() for p in self.pad.iterdir()}
            padding.initialize(self.root, self.original, self.expected)
            with self.assertRaisesRegex(ValueError, 'recover-metadata-padding'):
                padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)
            with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
                build.prepare_candidate((self.root, self.expected, self.original))
            self.assertEqual({p.name: p.read_bytes() for p in self.pad.iterdir()}, before)
        with patch.object(build, 'reviewed_streams', return_value=(self.original, [(self.expected, self.original)])):
            result = padding.recover_inputs(7, self.root)
            self.assertEqual((Path(result['backup_directory']) / 'manifest.json').read_bytes(), b'{}')
        spans, _ = padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)
        self.assertEqual(sum(len(data) for _, data in spans), 15)
        original, expected = self.stream(metadata_fixture_tag())
        with patch.object(build, 'reviewed_streams', return_value=(original, [(expected, original)])):
            with self.assertRaisesRegex(ValueError, 'no uniform field fill to recover'):
                padding.recover_inputs(7, self.root)

    def test_edits_fail_the_reviewed_contract_and_races_are_detected(self):
        residue = TITLE_RESIDUE.decode()
        edits = [lambda r: r['fields']['artist'].update(character='_'),
                 # Storing the title residue is refused in every form.
                 lambda r: r['fields'].update(title={'kind': 'text', 'text': residue}),
                 lambda r: r['fields'].update(title={'kind': 'fill', 'character': ' '}),
                 lambda r: r['fields'].pop('artist'), lambda r: r.update(raw='00')]
        for edit in edits:
            changed = copy.deepcopy(self.record); edit(changed)
            (self.pad / 'padding.json').write_text(json.dumps(changed))
            with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
                padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)
            self.assertEqual(json.loads((self.pad / 'padding.json').read_text()), changed)
        (self.pad / 'padding.json').write_text(json.dumps(self.record))
        # A tag text edit moves the fill: this child must notice on its own.
        text = json.loads((self.meta / 'tag.json').read_text())
        moved = copy.deepcopy(text); moved['fields']['artist']['text'] = 'Robin Beanlan'
        (self.meta / 'tag.json').write_text(json.dumps(moved))
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)
        (self.meta / 'tag.json').write_text(json.dumps(text))
        contract, tag_contract = padding.reviewed_title(self.original, self.expected)
        self.assertEqual(contract['ranges'], [[self.offset + 12, self.offset + 33]])
        self.assertEqual(padding.packed_title(contract, self.meta, tag_contract), [(self.offset + 12, TITLE_RESIDUE)])
        changed = copy.deepcopy(text); changed['fields']['artist']['text'] = 'Sobin Beanland'
        (self.meta / 'tag.json').write_text(json.dumps(changed))
        with self.assertRaisesRegex(metadata.InputError, 'recover-metadata'):
            padding.packed_title(contract, self.meta, tag_contract)
        (self.meta / 'tag.json').write_text(json.dumps(text))
        derive = codec.title_remainder
        def racing_title(record):
            with (self.meta / 'tag.json').open('a') as stream: stream.write(' ')
            return derive(record)
        with patch.object(codec, 'title_remainder', side_effect=racing_title):
            with self.assertRaisesRegex(ValueError, 'changed during title derivation'):
                padding.packed_title(contract, self.meta, tag_contract)
        (self.meta / 'tag.json').write_text(json.dumps(text))
        encode = codec.encode
        for racing_path in (self.pad / 'padding.json', self.meta / 'tag.json'):
            def racing(record, tag_record, path=racing_path):
                result = encode(record, tag_record)
                with path.open('a') as stream: stream.write(' ')
                return result
            with patch.object(codec, 'encode', side_effect=racing):
                with self.assertRaisesRegex(ValueError, 'changed during packing'):
                    padding.packed_padding(self.pad, self.contract, self.meta, self.tag_contract)

    def test_unreviewed_or_different_title_remainders_are_not_owned(self):
        self.assertIsNone(padding.reviewed_title(self.original, dict(self.expected, entry=118)))
        for record in (metadata_fixture_tag(), space_filled_tag(), tag(title=b'untitled\0' + b' ' * 21)):
            original, expected = self.stream(record)
            self.assertIsNone(padding.reviewed_title(original, expected))


ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class TitleRemainderRomTests(unittest.TestCase):
    def test_all_151_title_remainders_and_their_six_mirrors_are_derived(self):
        from scripts import mp3_assets, mp3_residue_codec
        _, _, _, family = mp3_assets.load_profile_mp3_assets('us', ROM)
        remainders, mirrored = set(), {}
        for stream in family.streams:
            if stream.entry_index not in padding.ENTRIES: continue
            data = stream.data
            at = mp3_assets.parse_mp3_cue_stream(data).trailing_offset
            (start, text), = codec.title_remainder(tags.decode(data[at:at + 128]))
            self.assertEqual((start, data[at + 12:at + 33]), (12, text))
            remainders.add(text)
            # The accepted block rule mirrors six of them. Its positions leave out the nine-byte
            # command records, which all precede the tag.
            frames, _, _, _ = build.codec.scan_stream(data)
            shift = 9 * sum(1 for frame in frames if frame['header']['copyright'])
            positions = mp3_residue_codec.sources(at + 128 - shift, len(data) - shift)
            copies = [at + 128 + n for n, source in enumerate(positions) if 12 <= source - (at - shift) < 33]
            if copies:
                self.assertEqual(bytes(data[n] for n in copies), text[::-1])
                mirrored[stream.entry_index] = len(copies)
        self.assertEqual(remainders, {TITLE_RESIDUE})
        self.assertEqual(mirrored, dict.fromkeys((21, 212, 219, 221, 302, 313), 21))


if __name__ == '__main__':
    unittest.main()
