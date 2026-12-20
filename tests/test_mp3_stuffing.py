"""Terminal MPEG zero stuffing: alignment bits, unreachable bytes, and nothing else."""
import copy
import unittest
from scripts import mp3_spectral_codec as spectral
from scripts import mp3_metadata_codec, mp3_stuffing_codec as codec, mp3_stuffing_build as stuffing

CUE = b'L:\x01\x05\x80\x80\x87\xe8\0'


def noise(count, seed=0):
    """Deliberately rule-free bytes for the main data a further frame could reach."""
    return bytes(0xA1 + (seed + 5 * i) % 89 for i in range(count))


def fixture(coded=3, flush=5, dropped_quads=1, cue_frame=4, window=noise):
    """``coded`` coded frames and ``flush`` empty ones, assembled without the codec.

    Each frame stores 65 main-data bytes; a coded granule needs only 33, so the
    reservoir grows. Dropping count1 quads from the last coded granule leaves
    its final byte partly used. Every granule starts at the earliest byte an
    8-bit main_data_begin can address. Main data that a further frame could
    still address (at most the last 255 bytes) is filled by ``window``: no
    rule describes it, and the codec must neither produce nor inspect it.
    Returns ``(records, stream, end_bit, stop)``.
    """
    header = dict(sync=0x7ff, version=2, layer=1, protection=1, bitrate=3, sample_rate=0,
                  padding=0, private=0, mode=3, mode_extension=0, copyright=0, original=1, emphasis=0)
    side = dict(main_data_begin=0, private_bit=0, part2_3_length=264, big_values=0,
                global_gain=200, scalefac_compress=0, window_switching=0, block_type=0,
                mixed_block_flag=0, table_select=[0, 0, 0], region0_count=0, region1_count=0,
                scalefac_scale=0, count1table_select=1)
    frame = {'header': header, 'side_info': side, 'scalefactors': [0] * 21, 'big_pairs': [],
             'count1_quads': [[-1, 0, 0, 0] if i < 8 else [0, 0, 0, 0] for i in range(64)]}
    frames = [copy.deepcopy(frame) for _ in range(coded)]
    for _ in range(dropped_quads):
        frames[-1]['count1_quads'].pop()
    frames[-1]['side_info']['part2_3_length'] -= 4 * dropped_quads
    for _ in range(flush):
        empty = copy.deepcopy(frame)
        empty['count1_quads'] = []
        empty['side_info']['part2_3_length'] = 0
        frames.append(empty)
    if cue_frame is not None and cue_frame < len(frames):
        frames[cue_frame]['header']['copyright'] = 1
    total = 65 * len(frames)
    bits, end_bit = ['0'] * (total * 8), 0
    for index, item in enumerate(frames):
        item['side_info']['main_data_begin'] = min(255, 65 * index - (end_bit + 7) // 8)
        begin = (65 * index - item['side_info']['main_data_begin']) * 8
        granule = spectral.encode_granule(item)
        bits[begin:begin + len(granule)] = granule
        end_bit = begin + len(granule)
    main = bytearray(int(''.join(bits), 2).to_bytes(total, 'big'))
    stop = max((end_bit + 7) // 8, total - 255)
    main[stop:] = window(total - stop)
    data = bytearray()
    for index, item in enumerate(frames):
        data += spectral.encode_header(item['header']) + spectral.encode_side(item['side_info'])
        data += main[65 * index:65 * index + 65]
        if item['header']['copyright']:
            data += CUE
    data += b'unexplained tail'
    return {'format': spectral.FORMAT, 'frames': frames}, bytes(data), end_bit, stop


def physical(records, at):
    """Stream offset of main-data byte ``at`` in a fixture (65 bytes per frame)."""
    index = at // 65
    cues = sum(9 for item in records['frames'][:index] if item['header']['copyright'])
    return 78 * index + cues + 13 + at % 65


def ranges(spans):
    return [[start, start + len(payload)] for start, payload in spans]


def flat(spans):
    return b''.join(payload for _, payload in spans)


class StuffingCodecTests(unittest.TestCase):
    def test_unreachable_bytes_after_flush_frames_are_zero_and_the_reach_is_left_alone(self):
        records, original, end_bit, stop = fixture()
        # The last empty granule sits 255 bytes back, at byte 200. A further
        # frame would start at byte 520 and reach back to 265 at most.
        self.assertEqual([f['side_info']['main_data_begin'] for f in records['frames']],
                         [0, 32, 64, 96, 161, 226, 255, 255])
        self.assertEqual((end_bit, stop), (200 * 8, 520 - 255))
        spans = codec.encode(records)
        # Frame 3 holds main bytes 195-259, frame 4 the rest. The 13-byte
        # prefixes stay outside, and nothing reaches the cue after frame 4.
        self.assertEqual(ranges(spans), [[252, 312], [325, 330]])
        self.assertEqual(codec.review(original), ranges(spans))
        self.assertEqual(flat(spans), bytes(65))
        self.assertTrue(all(original[a:a + len(b)] == b for a, b in spans))
        # The 255 addressable bytes follow no rule here and are not produced.
        self.assertEqual(original[330:390] + original[412:477] + original[490:555] + original[568:633], noise(255))
        self.assertNotIn(0, noise(255))
        self.assertNotIn(0x20, noise(255))

    def test_shared_byte_alignment_bits_without_flush_frames(self):
        records, original, end_bit, stop = fixture(flush=0, cue_frame=1)
        self.assertEqual((end_bit, stop), (98 * 8 + 4, 99))
        spans = codec.encode(records)
        self.assertEqual(ranges(spans), [[124, 125]])
        self.assertEqual(codec.review(original), [[124, 125]])
        # Four coefficient bits from the typed granule, four zero alignment bits.
        self.assertEqual(spans[0][1][0], int(spectral.encode_granule(records['frames'][2])[-4:] + '0000', 2))
        self.assertEqual(spans[0][1], original[124:125])
        # Everything after it is within reach of a further frame: 96 bytes
        # that cross frame 1's cue, none generated.
        self.assertEqual(original[125:156] + original[178:243], noise(96))

    def test_shared_byte_followed_by_unreachable_bytes(self):
        records, original, end_bit, stop = fixture(coded=9, flush=0, cue_frame=None)
        # Frame 8 is saturated: its granule starts 255 bytes back at byte 265
        # and ends in byte 297; a further frame at 585 reaches back to 330.
        self.assertEqual(records['frames'][8]['side_info']['main_data_begin'], 255)
        self.assertEqual((end_bit, stop), (297 * 8 + 4, 330))
        spans = codec.encode(records)
        self.assertEqual(ranges(spans), [[physical(records, 297), physical(records, 324) + 1],
                                         [physical(records, 325), physical(records, 329) + 1]])
        self.assertEqual(flat(spans), bytes([0xF0]) + bytes(32))
        self.assertEqual(codec.review(original), ranges(spans))
        self.assertTrue(all(original[a:a + len(b)] == b for a, b in spans))

    def test_extent_cases(self):
        # (coded, flush, dropped quads) -> shared bytes, unreachable zero bytes, bytes left in reach
        cases = {(3, 0, 0): (0, 0, 96), (3, 0, 2): (0, 0, 97), (3, 0, 3): (1, 0, 97), (3, 1, 1): (0, 0, 161),
                 (3, 2, 0): (0, 0, 226), (3, 3, 0): (0, 36, 255), (3, 5, 1): (0, 65, 255),
                 (8, 0, 1): (1, 1, 255), (9, 0, 0): (0, 32, 255), (9, 0, 1): (1, 32, 255), (9, 2, 1): (0, 65, 255)}
        for (coded, flush, dropped), (shared, zero_bytes, reach) in cases.items():
            with self.subTest(coded=coded, flush=flush, dropped=dropped):
                records, original, end_bit, stop = fixture(coded, flush, dropped, cue_frame=None)
                total = 65 * (coded + flush)
                self.assertEqual((bool(end_bit % 8), stop - (end_bit + 7) // 8, total - stop),
                                 (bool(shared), zero_bytes, reach))
                spans = codec.encode(records)
                self.assertEqual(len(flat(spans)), shared + zero_bytes)
                self.assertEqual(flat(spans)[shared:], bytes(zero_bytes))
                self.assertEqual(codec.review(original), ranges(spans))
                self.assertTrue(all(original[a:a + len(b)] == b for a, b in spans))
                self.assertEqual(sum(z - a for a, z in codec.review(original)), shared + zero_bytes)

    def test_composes_with_the_bounded_spectral_output_and_never_enters_the_reach(self):
        for arguments, wanted, reach_bytes in (
                (dict(), [[0, 330], [399, 412], [477, 490], [555, 568]], 255),
                (dict(flush=0, cue_frame=1), [[0, 125], [165, 178]], 96),
                (dict(coded=9, flush=0, cue_frame=0), [[0, 78], [87, 417], [477, 490], [555, 568], [633, 646]], 255)):
            with self.subTest(arguments=arguments):
                records, original, end_bit, stop = fixture(**arguments)
                partial = spectral.encode_stream(records, include_partial=True)
                merged = mp3_metadata_codec.merge([*partial, *codec.encode(records)])
                self.assertEqual(ranges(merged), wanted)
                self.assertTrue(all(original[a:a + len(b)] == b for a, b in merged))
                total = 65 * len(records['frames'])
                reach = {physical(records, at) for at in range(stop, total)}
                self.assertEqual(len(reach), reach_bytes)
                covered = {at for a, z in ranges(merged) for at in range(a, z)}
                self.assertFalse(reach & covered)
                self.assertEqual(bytes(original[at] for at in sorted(reach)), noise(reach_bytes))

    def test_bytes_within_reach_are_neither_generated_nor_inspected(self):
        fills = {'noise': noise, 'zero': bytes, 'ones': lambda n: b'\xff' * n,
                 'other noise': lambda n: noise(n, 40), 'space words': lambda n: (b' \0' * n)[:n]}
        for arguments in (dict(), dict(flush=0, cue_frame=1), dict(coded=9, flush=0)):
            records, original, _, _ = fixture(**arguments)
            reviewed = codec.review(original)
            fresh = codec.encode(records)
            for name, window in fills.items():
                with self.subTest(arguments=arguments, window=name):
                    other_records, other, _, _ = fixture(window=window, **arguments)
                    # The typed frames do not change with the window, so the
                    # encoder cannot produce it; review reports the same ranges.
                    self.assertEqual(other_records, records)
                    self.assertEqual(codec.review(other), reviewed)
                    self.assertEqual(codec.encode(other_records), fresh)
                    self.assertTrue(all(other[a:a + len(b)] == b for a, b in fresh))
        self.assertNotEqual(fixture(window=bytes)[1], fixture()[1])

    def test_typed_field_edits_reach_output(self):
        records, _, _, _ = fixture()
        fresh = codec.encode(records)
        # Moving the last empty granule one byte later shortens the zero run.
        moved = copy.deepcopy(records)
        moved['frames'][-1]['side_info']['main_data_begin'] -= 1
        self.assertEqual(ranges(codec.encode(moved)), [[253, 312], [325, 330]])
        # One padding byte in the last frame moves the reach of a further frame.
        longer = copy.deepcopy(records)
        longer['frames'][-1]['header']['padding'] = 1
        self.assertEqual(ranges(codec.encode(longer)), [[252, 312], [325, 331]])
        self.assertEqual(ranges(fresh), [[252, 312], [325, 330]])
        # The shared byte's high bits are coefficient bits from the typed frame.
        records, _, _, _ = fixture(flush=0)
        quads = records['frames'][2]['count1_quads']
        fresh = flat(codec.encode(records))
        quads[0], quads[-1] = [0, 0, 0, 0], [0, 0, 0, 1]
        self.assertEqual((fresh, flat(codec.encode(records))), (b'\xf0', b'\xc0'))

    def test_invalid_sources_and_planted_fields_are_rejected(self):
        records, _, _, _ = fixture(flush=0)
        mutations = {
            'opaque record field': lambda r: r.update(tail_hex='00'),
            'opaque frame field': lambda r: r['frames'][-1].update(tail_hex='2000'),
            'opaque frame field in an earlier frame': lambda r: r['frames'][0].update(reservoir='AAAA'),
            'opaque side field': lambda r: r['frames'][-1]['side_info'].update(fill_word=32),
            'opaque header field': lambda r: r['frames'][-1]['header'].update(window_bytes=255),
            'format': lambda r: r.update(format='other'),
            'empty': lambda r: r['frames'].clear(),
            'frame type': lambda r: r['frames'].append('00'),
            'missing side': lambda r: r['frames'][0].pop('side_info'),
            'missing coefficients': lambda r: r['frames'][0].pop('count1_quads'),
            'channels': lambda r: r['frames'][0]['header'].update(mode=0),
            'width': lambda r: r['frames'][1]['side_info'].update(main_data_begin=256),
            'type': lambda r: r['frames'][1]['side_info'].update(main_data_begin=32.0),
            'overlap': lambda r: r['frames'][1]['side_info'].update(main_data_begin=33),
            'beyond': lambda r: r['frames'][2]['side_info'].update(part2_3_length=4095),
            'granule length': lambda r: r['frames'][2]['side_info'].update(part2_3_length=259),
            'coefficient domain': lambda r: r['frames'][2]['count1_quads'][0].__setitem__(0, 2)}
        for name, mutate in mutations.items():
            changed = copy.deepcopy(records); mutate(changed)
            with self.subTest(change=name), self.assertRaises(ValueError):
                codec.encode(changed)
        self.assertEqual(ranges(codec.encode(records)), [[124, 125]])

    def test_review_rejects_every_nonzero_stuffing_bit(self):
        for arguments, count in ((dict(), 65), (dict(flush=0), 1), (dict(coded=9, flush=0), 33)):
            records, original, end_bit, _ = fixture(**arguments)
            offsets = [at for a, z in codec.review(original) for at in range(a, z)]
            self.assertEqual(len(offsets), count)
            for index, at in enumerate(offsets):
                # In a shared byte only the alignment bits belong to this rule.
                shared = index == 0 and end_bit % 8
                for bit in range(8 - end_bit % 8 if shared else 8):
                    changed = bytearray(original); changed[at] ^= 1 << bit
                    message = 'alignment bit' if shared else 'beyond every frame reach'
                    with self.subTest(arguments=arguments, at=at, bit=bit), self.assertRaisesRegex(ValueError, message):
                        codec.review(bytes(changed))

    def test_review_rejects_foreign_placement_and_framing(self):
        records, original, _, _ = fixture()
        # A granule that does not start at the earliest addressable byte.
        placed = copy.deepcopy(records['frames'][5]['side_info'])
        placed['main_data_begin'] -= 1
        moved = bytearray(original); moved[403:412] = spectral.encode_side(placed)
        self.assertEqual(original[399:403], spectral.encode_header(records['frames'][5]['header']))
        with self.assertRaisesRegex(ValueError, 'placement'): codec.review(bytes(moved))
        with self.assertRaisesRegex(ValueError, 'no reviewed frames'): codec.review(b'not an MPEG stream')
        with self.assertRaises(ValueError): codec.review(original[:300])
        # A stream that uses all of its main data has nothing to regenerate.
        full = copy.deepcopy(fixture(flush=0, dropped_quads=0, cue_frame=None)[0])
        for item in full['frames']:
            item['count1_quads'] = [[-1, 0, 0, 0] if i < 8 else [0, 0, 0, 0] for i in range(128)]
            item['side_info'].update(part2_3_length=520, main_data_begin=0)
        packed = flat(spectral.encode_stream(full))
        self.assertEqual(len(packed), 3 * 78)
        self.assertEqual(codec.review(packed + b'tail'), [])
        self.assertEqual(codec.encode(full), [])


class StuffingBuildTests(unittest.TestCase):
    def contract(self, **arguments):
        records, original, _, _ = fixture(**arguments)
        stream = {'entry': 7, 'original_sha256': stuffing.sha256(original)}
        return records, original, stream, stuffing.reviewed_stream(original, stream)

    def test_contract_ranges_digest_and_backing_checks(self):
        records, original, stream, expected = self.contract(coded=9, flush=0)
        self.assertEqual(sorted(expected), ['entry', 'fields_sha256', 'ranges', 'stream_sha256'])
        self.assertEqual((expected['entry'], expected['stream_sha256']), (7, stream['original_sha256']))
        self.assertEqual(sum(z - a for a, z in expected['ranges']), 33)
        spans = stuffing.packed_tail(expected, records)
        self.assertEqual(ranges(spans), expected['ranges'])
        self.assertTrue(all(original[a:a + len(b)] == b for a, b in spans))
        with self.assertRaisesRegex(ValueError, 'backing differs'):
            stuffing.reviewed_stream(original + b'X', stream)

    def test_typed_edits_fail_exact_reconstruction(self):
        records, original, stream, expected = self.contract(flush=0)
        changed = copy.deepcopy(records)
        quads = changed['frames'][2]['count1_quads']
        quads[0], quads[-1] = [0, 0, 0, 0], [0, 0, 0, 1]
        # Same ranges, different coefficient bits in the shared byte.
        self.assertEqual(ranges(codec.encode(changed)), expected['ranges'])
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            stuffing.packed_tail(expected, changed)
        records, original, stream, expected = self.contract()
        changed = copy.deepcopy(records)
        changed['frames'][-1]['side_info']['main_data_begin'] -= 1
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            stuffing.packed_tail(expected, changed)
        changed = copy.deepcopy(records)
        changed['frames'][-1]['tail_hex'] = '00'
        with self.assertRaisesRegex(ValueError, 'frame source fields'):
            stuffing.packed_tail(expected, changed)

    def test_a_changed_coefficient_bit_of_the_original_shared_byte_is_not_reproduced(self):
        records, original, stream, _ = self.contract(flush=0)
        # Review reads framing only, so it accepts the byte; the fresh encode
        # from typed coefficients then disagrees with the reviewed digest.
        damaged = bytearray(original); damaged[124] ^= 0x80
        other = {'entry': 7, 'original_sha256': stuffing.sha256(bytes(damaged))}
        expected = stuffing.reviewed_stream(bytes(damaged), other)
        self.assertEqual(expected['ranges'], [[124, 125]])
        with self.assertRaisesRegex(ValueError, 'no longer reproduce'):
            stuffing.packed_tail(expected, records)

    def test_streams_without_stuffing_have_an_empty_contract(self):
        records, original, stream, expected = self.contract(flush=1, cue_frame=0)
        self.assertEqual(expected['ranges'], [])
        self.assertEqual(stuffing.packed_tail(expected, records), [])

    def test_consumer_pins_are_whole_native_functions(self):
        self.assertEqual([hex(address) for address, _, _ in stuffing.GAME_SPANS],
                         ['0x151f63c4', '0x151f6fd0', '0x151f78b4', '0x151f7f60', '0x151f8088'])
        self.assertTrue(all(size % 4 == 0 and len(digest) == 40 for _, size, digest in stuffing.GAME_SPANS))


if __name__ == '__main__':
    unittest.main()
