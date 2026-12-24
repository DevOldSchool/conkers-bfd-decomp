"""Derived block residue: independent buffer model, explicit holes, no input of its own.

The family is credited under the maintainer ruling of 2026-12-20 (derived fill);
see docs/evidence/data-layout/us_mp3_block_residue.md.
"""
import copy
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
from scripts import mp3_residue_codec as codec, mp3_residue_build as residue, mp3_spectral_build as build
from scripts import mp3_spectral_codec as spectral, mp3_metadata_codec, mp3_cue_codec
from test_mp3_spectral_build import fixture

COMMAND = b'L:\x01\x05\x80\x80\x87\xe8\0'
# The title remainder is that of the real US tags, derived since the ruling of 2026-12-24;
# the artist remainder is the uniform fill the metadata fill child owns (RULING 4).
TAG = (b'TAG' + b'untitled\0' + b' /c:"" /a:"Robin Bean' + b'Robin Beanland\0'.ljust(30, b' ')
       + bytes(30) + b'2000' + bytes(30) + b'\x0c')


def block_tool(real, total, lead=4, block=1020):
    """Independent authoring model: one block buffer, reversed after each complete block."""
    out, buffer, at = bytearray(real[:lead]), bytearray(block), lead
    while len(out) < total:
        chunk = real[at:at + block]; at += block
        buffer[:len(chunk)] = chunk
        out += buffer[:min(block, total - len(out))]
        if len(chunk) == block:
            buffer.reverse()
    return bytes(out)


def noise(count, seed=1):
    state, out = seed, bytearray()
    for _ in range(count):
        state = (state * 1103515245 + 12345) & 0x7FFFFFFF
        out.append(state >> 16 & 0xFF)
    return bytes(out)


def stream_fixture(frame_count=14, commands=(2, 9), tag=False, flush=2, extra=0, total=None):
    """Typed frames, then the authoring order: block tool first, L-command pass second."""
    template = fixture()[0]['frames'][1]
    frames = []
    for index in range(frame_count):
        frame = copy.deepcopy(template)
        if index >= frame_count - flush:
            # Empty granules start where the last coded one ended, as in the real flush frames.
            frame['side_info'].update(part2_3_length=0, main_data_begin=65 * (index - frame_count + flush))
            frame['count1_quads'] = []
        else:
            picks = {(index * 37 + step * 29) % 128 for step in range(8)}
            frame['count1_quads'] = [[0, 0, 0, 0] for _ in range(128)]
            for order, pick in enumerate(sorted(picks)):
                frame['count1_quads'][pick][(index + order) % 4] = -1 if (index + order) % 3 else 1
        frames.append(frame)
    plain = bytearray()
    for index, frame in enumerate(frames):
        bits = spectral.encode_granule(frame)
        main = int(bits, 2).to_bytes(len(bits) // 8, 'big') if bits else b' \0' * 32 + b'\0'
        plain += spectral.encode_header(frame['header']) + spectral.encode_side(frame['side_info']) + main
    if tag:
        plain += TAG
    if total is None:
        total = 4 + 1020 * ((len(plain) - 4) // 1020 + 1) + extra
    written = block_tool(bytes(plain), total)
    original, size = bytearray(), spectral.frame_size(template['header'])
    for index, frame in enumerate(frames):
        chunk = bytearray(written[index * size:(index + 1) * size])
        if index in commands:
            frame['header']['copyright'] = 1
            chunk[3] |= 0x08
            chunk += COMMAND
        original += chunk
    original += written[frame_count * size:]
    return {'format': spectral.FORMAT, 'frames': frames}, bytes(original), bytes(plain)


def sibling_spans(records, original, tag):
    """Fresh spectral, tag and command spans, encoded from typed sources only."""
    spans = list(spectral.encode_stream(records, include_partial=True))
    frames = residue.stored_frames(records['frames'])
    end = frames[-1][0] + frames[-1][1] + (9 if frames[-1][2] else 0)
    if tag:
        spans += [(end + at, data) for at, data in mp3_metadata_codec.encode(mp3_metadata_codec.decode(TAG))]
    for offset, size, has_command in frames:
        if has_command:
            spans += [(offset + size + at, data) for at, data in mp3_cue_codec.encode(mp3_cue_codec.decode(COMMAND))]
    return codec.merge(spans)


class ResidueCodecTests(unittest.TestCase):
    def test_rule_equals_independent_block_buffer(self):
        for real, total in [(1025, 2044), (1500, 1501), (1500, 2044), (1500, 2045), (1500, 2200),
                            (2043, 3064), (2045, 2046), (2045, 4084), (5000, 5104), (5000, 6124)]:
            image = noise(real, real)
            written = block_tool(image, total)
            with self.subTest(real=real, total=total):
                self.assertEqual(written[:real], image)
                self.assertEqual(codec.encode(image, total), [(real, written[real:])])
                self.assertEqual(codec.decode(image, written[real:]), codec.plan(real, total))
        self.assertEqual(codec.encode(noise(300), 300), [])
        self.assertEqual(codec.decode(noise(300), b'')['reflected_bytes'], 0)
        self.assertEqual((codec.LEAD_BYTES, codec.BLOCK_BYTES), (4, 1020))

    def test_plan_names_the_reflected_and_repeated_parts(self):
        self.assertEqual(codec.plan(1500, 2200), {'block_index': 1, 'boundary': 1024,
            'real_in_block': 476, 'reflected_bytes': 544, 'repeated_bytes': 156})
        positions = codec.sources(1500, 2200)
        self.assertEqual(positions[:3], [547, 546, 545])           # 2 * 1024 - 1 - 1500 downward
        self.assertEqual(positions[543], 4)
        self.assertEqual(positions[544:547], [1024, 1025, 1026])    # repeat of the block before
        self.assertEqual(positions[-1], 1024 + 155)
        # A repeat that reaches past the real end follows the reflection again.
        self.assertEqual(codec.sources(1030, 2052)[-3:], [1029, 1017, 1016])

    def test_unregenerated_sources_leave_explicit_holes(self):
        image, total = noise(1500), 2200
        known = bytearray(b'\x01' * 1500)
        for hole in (4, 300, 301, 546, 1024, 1030):
            known[hole] = 0
        spans = codec.encode(image, total, bytes(known))
        written = block_tool(image, total)
        missing = sorted(set(range(1500, 2200)) - {at + i for at, data in spans for i in range(len(data))})
        self.assertEqual(missing, [1501, 1746, 1747, 2043, 2044, 2050])
        for at, data in spans:
            self.assertEqual(written[at:at + len(data)], data)
        self.assertEqual(codec.encode(image, total, bytes(1500)), [])
        with self.assertRaises(ValueError):
            codec.encode(image, total, bytes(1499))

    def test_every_tail_byte_and_undefined_layout_fails_closed(self):
        image = noise(1500); tail = block_tool(image, 2200)[1500:]
        for offset in range(len(tail)):
            changed = bytearray(tail); changed[offset] ^= 1
            with self.assertRaisesRegex(ValueError, 'not the reviewed block residue'):
                codec.decode(image, bytes(changed))
        for real, total, reason in [(1024, 1100, 'block start'), (2044, 2050, 'block start'),
                                    (900, 1000, 'no complete previous block'),
                                    (1500, 3065, 'beyond one repeated block'), (1500, 1499, 'precedes')]:
            with self.subTest(real=real, total=total), self.assertRaisesRegex(ValueError, reason):
                codec.plan(real, total)
        self.assertEqual(codec.plan(1500, 3064)['repeated_bytes'], 1020)
        self.assertEqual(codec.plan(900, 900)['reflected_bytes'], 0)
        with self.assertRaises(ValueError):
            codec.decode(image, tail + b'\0' * 900)

    def test_other_block_geometries_do_not_reproduce_the_tail(self):
        # Negative controls only: the builder cannot pass a geometry.
        image = noise(4000); wanted = codec.encode(image, 4084)
        self.assertEqual(wanted, [(4000, block_tool(image, 4084)[4000:])])
        for lead, block in [(3, 1020), (5, 1020), (4, 1019), (4, 1021), (0, 1024), (4, 2040)]:
            with self.subTest(lead=lead, block=block):
                self.assertNotEqual(codec.encode(image, 4084, lead=lead, block=block), wanted)
                self.assertEqual(codec.encode(image, 4084, lead=lead, block=block),
                                 [(4000, block_tool(image, 4084, lead, block)[4000:])])
        for lead, block in [(-1, 1020), (4, 0), (4.0, 1020), (4, '1020')]:
            with self.assertRaisesRegex(ValueError, 'geometry'):
                codec.plan(1500, 2200, lead=lead, block=block)
        with self.assertRaises(TypeError):
            codec.encode(image, 4084, None, 4, 1020)       # geometry is keyword-only

    def test_source_image_drops_commands_and_clears_their_flag(self):
        records, original, plain = stream_fixture(tag=True)
        frames = residue.stored_frames(records['frames'])
        end = frames[-1][0] + frames[-1][1]
        image, known, real_end = codec.source_image(frames, end, [(0, original)])
        self.assertEqual((image, real_end, set(known)), (plain, len(plain) + 18, {1}))
        self.assertEqual(original[frames[2][0] + 3] & 0x08, 0x08)
        self.assertEqual(image[2 * 78 + 3] & 0x08, 0)
        partial, known, _ = codec.source_image(frames, end, [(80, original[80:90]), (frames[3][0] - 9, COMMAND + b'\xff')])
        self.assertEqual([i for i, flag in enumerate(known) if flag], [*range(80, 90), 3 * 78])
        self.assertEqual(partial[80:90], plain[80:90])
        for bad_frames, bad_tag in [(frames[1:], end), ([(0, 78, 1)], None), ([], None), (frames, end + 1),
                                    ([(0, 3, False)], None)]:
            with self.assertRaises(ValueError):
                codec.source_image(bad_frames, bad_tag, [(0, original)])

    def test_native_reader_stop_rule(self):
        for tail, wanted in [(b'T', 1), (b'\x20\0', 1), (b'\xf3\xff\x00', 3), (b'\xf3\xf3\x01', 3),
                             (b'\xff\x20', 2), (b'\xff', 1), (b'\xf3\xff', 2), (b'', 0),
                             (b'\xff\xf3\x60', None), (b'\xff\xff', None), (b'\xf3\xff\xf3', None)]:
            with self.subTest(tail=tail):
                self.assertEqual(residue.runtime_stop(tail), wanted)


class ResidueBuildTests(unittest.TestCase):
    ENTRY = 7     # reviewed in the metadata, cue and residue inventories

    def prepare(self, entry=ENTRY, **options):
        self.tagged = options.setdefault('tag', True)
        self.records, self.original, self.plain = stream_fixture(**options)
        self.stream = {'entry': entry, 'original_sha256': build.sha256(self.original)}
        self.spans = sibling_spans(self.records, self.original, self.tagged)
        self.covered = [[at, at + len(data)] for at, data in self.spans]
        self.expected = residue.reviewed_stream(self.original, self.stream, self.covered)

    def setUp(self):
        self.prepare()

    def pack(self, records=None, spans=None):
        return residue.packed_residue(self.expected, (records or self.records)['frames'],
                                      self.spans if spans is None else spans)

    def test_fresh_spans_rebuild_the_tail_and_report_its_shape(self):
        spans = self.pack()
        real_end = len(self.plain) + 18
        self.assertEqual(spans, [(real_end, self.original[real_end:])])
        self.assertEqual({k: self.expected[k] for k in ('stored_bytes', 'tag_offset', 'real_end', 'command_bytes',
            'block_index', 'real_in_block', 'reflected_bytes', 'repeated_bytes')},
            {'stored_bytes': 2062, 'tag_offset': 1110, 'real_end': 1238, 'command_bytes': 18,
             'block_index': 1, 'real_in_block': 196, 'reflected_bytes': 824, 'repeated_bytes': 0})
        for at, data in self.spans:
            self.assertEqual(self.original[at:at + len(data)], data)
        with self.assertRaisesRegex(ValueError, 'backing differs'):
            residue.reviewed_stream(self.original + b'X', self.stream, self.covered)
        self.assertIsNone(residue.reviewed_stream(self.original, dict(self.stream, entry=81), self.covered))

    def test_the_family_has_no_input_of_its_own(self):
        # No directory, file, format name or recovery command: nothing a user could edit or lose.
        for name in ('input_directory', 'relative_directory', 'input_files', 'input_hashes', 'initialize',
                     'recover_inputs', 'main', 'InputError'):
            self.assertFalse(hasattr(residue, name), name)
        self.assertFalse(hasattr(codec, 'FORMAT'))
        self.assertFalse(hasattr(codec, 'geometry'))
        self.assertEqual(set(self.expected), {'entry', 'stream_sha256', 'stored_bytes', 'tag_offset', 'real_end',
            'command_bytes', 'block_index', 'real_in_block', 'reflected_bytes', 'repeated_bytes', 'ranges',
            'fields_sha256'})
        self.assertTrue(all(type(value) in (int, str, type(None)) for key, value in self.expected.items()
                            if key != 'ranges'))

    def test_stuffing_and_tag_holes_are_not_mirrored_into_credit(self):
        # Untagged, real end 68 bytes into block 1: the reflection reaches the flush frames.
        self.prepare(entry=0, tag=False)
        spans = self.pack()
        real_end = len(self.plain) + 18
        self.assertEqual([[at, at + len(data)] for at, data in spans], [[real_end + 7, len(self.original)]])
        self.assertEqual(self.original[real_end:real_end + 7], self.plain[949:956][::-1])
        # Two blocks: the repeat copies a header tail, skips the stuffing after it and
        # the seven reflected holes, then continues with reflected coefficient bytes.
        self.prepare(entry=0, tag=False, extra=120)
        spans = self.pack()
        ranges = [[at - real_end, at + len(data) - real_end] for at, data in spans]
        self.assertEqual(ranges, [[7, 952 + 3], [952 + 68 + 7, 952 + 120]])
        # Tagged: the repeat copies regenerated tag text; bytes after a field terminator stay holes.
        self.prepare(tag=True, extra=196)
        spans = self.pack()
        real_end = self.expected['real_end']
        ranges = [[at - real_end, at + len(data) - real_end] for at, data in spans]
        self.assertEqual(ranges, [[0, 824 + 3], [892, 904], [925, 940], [955, 956], [985, 990], [1019, 1020]])
        self.assertEqual(self.original[real_end + 892:real_end + 904], b'TAGuntitled\0')
        self.assertEqual(self.original[real_end + 925:real_end + 940], b'Robin Beanland\0')
        for at, data in spans:
            self.assertEqual(self.original[at:at + len(data)], data)

    def test_contract_follows_the_children_it_is_given(self):
        # The caller owns the list of sibling ranges; the residue grows and shrinks with it.
        self.prepare(entry=0, tag=False)
        real_end, stored = self.expected['real_end'], len(self.original)
        narrow = self.expected['ranges']
        self.assertEqual(narrow, [[real_end + 7, stored]])
        # A further child that regenerates the flush-frame stuffing closes the seven holes.
        everything = [(0, self.original[:real_end])]
        wide = residue.reviewed_stream(self.original, self.stream, [[0, real_end]])
        self.assertEqual(wide['ranges'], [[real_end, stored]])
        self.assertEqual(residue.packed_residue(wide, self.records['frames'], everything),
                         [(real_end, self.original[real_end:])])
        # Contract and fresh spans must describe the same children, in either direction.
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            residue.packed_residue(wide, self.records['frames'], self.spans)
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            residue.packed_residue(self.expected, self.records['frames'], everything)
        # Fewer children: only frame headers regenerated.
        headers = [[offset, offset + 4] for offset, _, _ in residue.stored_frames(self.records['frames'])]
        few = residue.reviewed_stream(self.original, self.stream, headers)
        self.assertLess(sum(z - a for a, z in few['ranges']), stored - real_end - 7)
        self.assertIsNone(residue.reviewed_stream(self.original, self.stream, []))
        for bad in ([[0, real_end + 1]], [[5, 5]], [[-1, 4]], [[0, 4.0]]):
            with self.assertRaisesRegex(ValueError, 'outside the real stream'):
                residue.reviewed_stream(self.original, self.stream, bad)

    def test_coefficient_command_and_tag_changes_reach_the_residue(self):
        wanted = self.pack()
        records = copy.deepcopy(self.records)
        quads = records['frames'][8]['count1_quads']
        first = next(i for i, quad in enumerate(quads) if any(quad))
        quads[first] = [-value for value in quads[first]]
        changed = sibling_spans(records, self.original, True)
        self.assertNotEqual(changed, self.spans)
        fresh = residue.generated(records['frames'], self.expected['tag_offset'],
                                  self.expected['stored_bytes'], changed)[1]
        self.assertEqual(sum(a != b for a, b in zip(fresh[0][1], wanted[0][1])), 1)
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            self.pack(records, changed)
        # Moving the copyright flag moves an L record and shifts the real end.
        moved = copy.deepcopy(self.records)
        moved['frames'][2]['header']['copyright'] = 0
        with self.assertRaisesRegex(ValueError, 'real stream end moved|ID3v1 record'):
            self.pack(moved, self.spans)
        # Without the regenerated frames nothing can be derived.
        with self.assertRaisesRegex(ValueError, 'no longer reproduces'):
            self.pack(spans=[])
        # The stored length is the only extent: one byte more or fewer changes the output.
        for delta in (-3, 3):
            other = residue.generated(self.records['frames'], self.expected['tag_offset'],
                                      self.expected['stored_bytes'] + delta, self.spans)[1]
            self.assertEqual(sum(len(d) for _, d in other), sum(len(d) for _, d in wanted) + delta)
        with self.assertRaisesRegex(ValueError, 'beyond one repeated block'):
            residue.generated(self.records['frames'], self.expected['tag_offset'],
                              self.expected['stored_bytes'] + 3000, self.spans)

    def test_unreviewed_tails_fail_closed(self):
        real_end = self.expected['real_end']
        for offset in (real_end, real_end + 400, len(self.original) - 1):
            changed = bytearray(self.original); changed[offset] ^= 0x40
            stream = dict(self.stream, original_sha256=build.sha256(changed))
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, 'not the reviewed block residue'):
                residue.reviewed_stream(bytes(changed), stream, self.covered)
        # A tail the native reader would accept as another frame is not residue.
        records, original, _ = stream_fixture(tag=False)
        end = 14 * 78 + 18
        # (0xF0 is the invalid bitrate index, so the frame scanners stop here too.)
        forged = original[:end] + b'\xff\xf3\xf0\x00' + original[end + 4:]
        with self.assertRaisesRegex(ValueError, 'frame reader would accept'):
            residue.reviewed_stream(forged, {'entry': 0, 'original_sha256': build.sha256(forged)}, [])
        # An ID3v1 record outside the reviewed metadata inventory is not silently skipped.
        with self.assertRaisesRegex(ValueError, 'not a reviewed metadata entry'):
            residue.reviewed_stream(self.original, dict(self.stream, entry=0), self.covered)
        self.assertEqual(residue.ENTRIES[:3] + residue.ENTRIES[-1:], (0, 1, 2, 461))
        self.assertEqual(len(residue.ENTRIES), 453)


class ResidueReportTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(); self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.records, self.original, self.plain = stream_fixture(tag=True, extra=196)
        ranges, count, selected = spectral.reviewed_ranges(self.original)
        self.expected = {'entry': 7, 'rom_start': 6, 'rom_end': 6 + len(self.original),
                         'frame_count': count, 'selected_frames': selected,
                         'original_sha256': build.sha256(self.original),
                         'rom_ranges': [[6 + a, 6 + z] for a, z in ranges]}
        self.directory = self.root / build.input_directory(7)
        build.texture_build.publish_inputs(self.directory, build.input_files(self.expected, self.records))
        raw = self.directory / build.raw_relative_name(7); raw.parent.mkdir(parents=True)
        raw.write_bytes(self.original)
        build.metadata.initialize(self.root, self.original, self.expected)
        build.cues.initialize(self.root, self.original, self.expected)
        build.padding.initialize(self.root, self.original, self.expected)
        self.options = dict(include_partial=True, include_metadata=True, include_cues=True, include_padding=True)

    def test_composed_stream_and_report_credit_only_generated_residue(self):
        packed, spans, hashes = build.packed_stream(self.directory, self.expected, include_residue=True, **self.options)
        legacy = build.packed_stream(self.directory, self.expected, **self.options)
        self.assertEqual((packed, legacy[0]), (self.original, self.original))
        contract = residue.reviewed_stream(self.original, self.expected, [[a, a + len(d)] for a, d in legacy[1]])
        added = sum(len(d) for _, d in spans) - sum(len(d) for _, d in legacy[1])
        self.assertEqual(added, sum(z - a for a, z in contract['ranges']))
        # The 21 title-remainder copies and the 15 artist-fill copies follow the metadata fill
        # child (rulings of 2026-12-24 and 2026-12-20) through sibling coverage, with no residue change.
        self.assertEqual(added, 1020 - (65 + 29 + 29))
        self.assertEqual(hashes, legacy[2])                    # no input of its own
        self.assertFalse((self.root / 'build/assets/mp3-residue').exists())
        self.assertEqual([[a, a + len(d)] for a, d in spans], build.report_ranges(self.original, self.expected))
        with self.assertRaisesRegex(ValueError, 'derived from the regenerated'):
            build.packed_stream(self.directory, self.expected, include_residue=True)
        # Fewer children composed: fewer residue bytes, still equal to the report for that set.
        fewer = build.packed_stream(self.directory, self.expected, include_partial=True, include_residue=True)
        self.assertEqual(fewer[0], self.original)
        self.assertLess(sum(len(d) for _, d in fewer[1]), sum(len(d) for _, d in spans))
        from test_objdiff_data_targets import object_file, targets
        linked = self.root / 'build/us/assets/audio/mp3/streams/0007.o'
        linked.parent.mkdir(parents=True); linked.write_bytes(object_file([('.data', 1, 3, packed)]))
        with patch.object(targets, 'ROOT', self.root):
            unit, _ = targets.prepare_mp3_spectral_stream(self.original, self.expected, output=self.root / 'report')
            self.assertEqual(unit['rom_ranges'], [[6 + a, 6 + a + len(d)] for a, d in spans])
            self.assertEqual(unit['report_data_bytes'], sum(len(d) for _, d in spans))
            self.assertEqual(len(unit['source_inputs']), 9)  # + the fill child's manifest and padding.json
            self.assertTrue(unit['complete'])
            # A changed residue byte, credited or not, fails the linked-object agreement.
            for at in (contract['real_end'], contract['real_end'] + 830, len(packed) - 1):
                changed = bytearray(packed); changed[at] ^= 1
                linked.write_bytes(object_file([('.data', 1, 3, changed)]))
                with self.assertRaisesRegex(ValueError, 'linked candidate differs'):
                    targets.prepare_mp3_spectral_stream(self.original, self.expected, output=self.root / 'report')

    def test_coefficient_edit_in_the_mirrored_window_fails_the_composed_build(self):
        records = copy.deepcopy(self.records)
        quads = records['frames'][8]['count1_quads']
        first = next(i for i, quad in enumerate(quads) if any(quad))
        quads[first] = [-value for value in quads[first]]
        (self.directory / 'stream.json').write_bytes(build.input_files(self.expected, records)['stream.json'])
        with self.assertRaisesRegex(ValueError, 'Inputs were preserved'):
            build.packed_stream(self.directory, self.expected, include_residue=True, **self.options)
        # The message names the edited coefficient source, the only thing a user can restore.
        with self.assertRaisesRegex(ValueError, 'recover-spectral'):
            build.packed_stream(self.directory, self.expected, include_residue=True, **self.options)
        (self.directory / 'stream.json').write_bytes(build.input_files(self.expected, self.records)['stream.json'])
        self.assertEqual(build.packed_stream(self.directory, self.expected, include_residue=True, **self.options)[0],
                         self.original)


if __name__ == '__main__':
    unittest.main()
