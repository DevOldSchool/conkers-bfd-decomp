import copy
from pathlib import Path
import unittest
from test_audio_assets import sound_bank_graph_fixture
from scripts import sound_bank_codec as codec

class SoundBankCodecTests(unittest.TestCase):
    def setUp(self):
        control,self.external,self.wave=sound_bank_graph_fixture()
        self.control=control[:56]
        self.parts=codec.typed_regions(self.control,self.external,self.wave)

    def test_complete_typed_control_and_external_graph_rebuild_exactly(self):
        self.assertEqual(codec.encode_region(self.parts['control'][0]),self.control)
        self.assertEqual(codec.encode_region(self.parts['external'][0]),self.external)
        self.assertEqual(self.parts['external_unknown_ranges'],[])
        kinds={row['kind'] for part in self.parts['control']+self.parts['external'] for row in part['records']}
        self.assertEqual(kinds,{'bank_file','bank','instrument','sound','envelope','key_map','adpcm_wave','book','adpcm_loop','zero_gap'})

    def test_nonzero_unknown_gap_is_excluded_from_both_candidates(self):
        raw=bytearray(self.external);raw[0x26:0x28]=b'XY'
        parts=codec.typed_regions(self.control,bytes(raw),self.wave)
        self.assertEqual(parts['external_unknown_ranges'],[(0x26,0x28)])
        self.assertEqual([(p['start'],p['end']) for p in parts['external']],[(0,0x26),(0x28,len(raw))])
        for p in parts['external']:
            self.assertEqual(codec.encode_region(p),raw[p['start']:p['end']])

    def test_native_field_edits_change_bytes(self):
        fields={'bank':'sample_rate','instrument':'volume','sound':'volume','envelope':'attack_time_us',
                'key_map':'detune','adpcm_wave':'conker_field_0x14','adpcm_loop':'end_sample'}
        for part in self.parts['control']+self.parts['external']:
            for index,row in enumerate(part['records']):
                kind=row['kind']
                if kind not in fields and kind!='book':continue
                changed=copy.deepcopy(part)
                if kind=='book':changed['records'][index]['coefficients'][0]-=1
                else:changed['records'][index][fields[kind]]+=1
                with self.subTest(kind=kind):
                    self.assertNotEqual(codec.encode_region(changed),codec.encode_region(part))

    def test_arrays_zero_gaps_and_schema_cannot_hide_opaque_bytes(self):
        for part in self.parts['control']+self.parts['external']:
            for row in part['records']:
                changed=dict(row,opaque_bytes='00')
                with self.assertRaises(ValueError):codec.encode_record(changed)
                if row['kind'] in codec.ARRAYS:
                    changed=copy.deepcopy(row);changed[codec.ARRAYS[row['kind']][0]].pop()
                    with self.assertRaises(ValueError):codec.encode_record(changed)
                if 'reserved_zero' in row:
                    with self.assertRaises(ValueError):codec.encode_record(dict(row,reserved_zero=1))
                for field,value in row.items():
                    if type(value) is int and field not in ('offset','revision'):
                        with self.subTest(kind=row['kind'],field=field),self.assertRaises(ValueError):
                            codec.encode_record(dict(row,**{field:True}))
        for size in (0,1,3,16):
            with self.assertRaises(ValueError):codec.encode_record({'kind':'zero_gap','offset':0,'size':size})
        with self.assertRaises(ValueError):codec.encode_record({'kind':[],'offset':0})

    def test_region_overlap_and_missing_records_fail(self):
        region=self.parts['external'][0]
        for change in ('overlap','missing','extent'):
            changed=copy.deepcopy(region)
            if change=='overlap':changed['records'][1]['offset']-=1
            elif change=='missing':changed['records'].pop(1)
            else:changed['end']+=1
            with self.subTest(change=change),self.assertRaises(ValueError):codec.encode_region(changed)

    def test_unexplained_control_tail_and_changed_native_reserved_bytes_fail(self):
        with self.assertRaisesRegex(ValueError,'suffix'):
            codec.typed_regions(self.control+bytes(8),self.external,self.wave)
        raw=bytearray(self.external);raw[0x1f]=1
        with self.assertRaisesRegex(ValueError,'reserved'):
            codec.typed_regions(self.control,bytes(raw),self.wave)

    def test_consumer_proof_requires_complete_matched_spans(self):
        with self.assertRaisesRegex(ValueError,'consumer changed'):
            codec.verify_consumers(b'')


def marker_fixture(positions=((100, 1), (200, 0)), word=0x70):
    """One sound at 0x20 with a wave that points at a list, and the control that addresses it."""
    sound = 0x20
    body = b''.join(p.to_bytes(2, 'big') + bytes((0x42, 0, f, 0)) for p, f in positions) + b'\xff\xff\0\0'
    raw = bytes(8) + body + bytes(-len(body) % 8)
    size = 0x70 + len(raw) - 8
    control = {'records': [{'kind': 'instrument', 'sound_addresses': [sound << 5 | size - 1, 0x40 << 5 | 7]}]}
    region = {'end': sound + 0x68, 'records': [
        {'kind': 'sound', 'offset': sound, 'wavetable_pointer': 0x28},
        {'kind': 'adpcm_wave', 'offset': sound + 0x28, 'conker_field_0x14': word},
        {'kind': 'adpcm_wave', 'offset': 0, 'conker_field_0x14': 0}]}
    return control, region, raw


class MarkerListTests(unittest.TestCase):
    def test_gap_terminator_and_alignment_are_derived(self):
        for count in (2, 4, 6):
            control, region, raw = marker_fixture(tuple((100 * i + 5, 1 - i % 2) for i in range(count)))
            reference = codec.marker_reference(control, region)
            self.assertEqual(reference, {'start': 0x88, 'list': 0x90, 'end': 0x88 + len(raw)})
            source = codec.decode_marker_list(raw, reference)
            self.assertEqual(set(source), {'format', 'markers'})
            self.assertEqual(len(source['markers']), count)
            self.assertEqual(source['markers'][1], {'position': 105, 'unknown_42': 0x42, 'flag': 0})
            self.assertEqual(codec.encode_marker_list(source, reference), raw)

    def test_credited_offset_and_size_must_locate_the_list(self):
        control, region, raw = marker_fixture()
        source = codec.decode_marker_list(raw, codec.marker_reference(control, region))
        for word in (0x68, 0x6C, 0x6E, 0x78, 0x60, 0x90):
            changed = copy.deepcopy(region); changed['records'][1]['conker_field_0x14'] = word
            with self.subTest(word=word), self.assertRaises(ValueError):
                codec.encode_marker_list(source, codec.marker_reference(control, changed))
        for step in (-8, -1, 1, 8):
            changed = copy.deepcopy(control); changed['records'][0]['sound_addresses'][0] += step
            with self.subTest(step=step), self.assertRaisesRegex(ValueError, 'size of the sound'):
                codec.encode_marker_list(source, codec.marker_reference(changed, region))
        for edit in (lambda c, r: r['records'][1].update(conker_field_0x14=0),
                     lambda c, r: r['records'][2].update(conker_field_0x14=0x70),
                     lambda c, r: r['records'].pop(0),
                     lambda c, r: c['records'][0]['sound_addresses'].pop(0),
                     lambda c, r: c['records'][0]['sound_addresses'].append(c['records'][0]['sound_addresses'][0])):
            c, r = copy.deepcopy(control), copy.deepcopy(region); edit(c, r)
            with self.assertRaises(ValueError): codec.marker_reference(c, r)

    def test_nonzero_zero_members_and_malformed_lists_are_refused(self):
        control, region, raw = marker_fixture(((5, 1), (9, 0), (12, 1), (40, 0)))
        reference = codec.marker_reference(control, region)
        codec.decode_marker_list(raw, reference)
        # Gap, both zero members, marker value, flag range, terminator and alignment.
        for at in (0, 7, 11, 13, 10, 12, 34, 35, 36, len(raw) - 1):
            changed = bytearray(raw); changed[at] ^= 4
            with self.subTest(at=at), self.assertRaises(ValueError):
                codec.decode_marker_list(bytes(changed), reference)
        with self.assertRaises(ValueError): codec.decode_marker_list(raw[:32], reference)
        source = codec.decode_marker_list(raw, reference)
        for edit in (lambda s: s['markers'][1].update(position=5), lambda s: s['markers'][3].update(position=0xFFFF),
                     lambda s: s['markers'][0].update(position=-1), lambda s: s['markers'][0].update(flag=True),
                     lambda s: s['markers'][0].update(zero=0), lambda s: s['markers'][0].pop('flag'),
                     lambda s: s['markers'].pop(), lambda s: s.update(markers=[]), lambda s: s.update(raw='00')):
            changed = copy.deepcopy(source); edit(changed)
            with self.assertRaises(ValueError): codec.encode_marker_list(changed, reference)

    def test_only_lists_that_reproduce_leave_the_unexplained_ranges(self):
        control, region, raw = marker_fixture()
        start, end = region['end'], region['end'] + len(raw)
        region['start'] = 0
        external = bytes(start) + raw + b'XY'
        lists, rest = codec.marker_lists(control, [region], [(start, end), (end, end + 2)], external)
        self.assertEqual([(row['start'], row['end'], row['region']) for row in lists], [(start, end, 0)])
        self.assertEqual(rest, [(end, end + 2)])
        self.assertEqual(codec.marker_lists(control, [region], [(start, end)], external.replace(b'\x42', b'\x43')),
                         ([], [(start, end)]))


ROM = Path(__file__).resolve().parents[1] / 'roms/baserom.us.z64'


@unittest.skipUnless(ROM.exists(), 'US ROM not available')
class MarkerListRomTests(unittest.TestCase):
    def test_all_25_lists_are_located_by_credited_records(self):
        import collections, hashlib
        from scripts import sound_bank_build as build
        rom, selected = build.reviewed_parts(ROM.parents[1])
        records = {expected['part']: value for expected, value in selected}
        waves = [row for part, value in records.items() if not part.startswith('marker-')
                 for row in value['records'] if row['kind'] == 'adpcm_wave']
        self.assertEqual(collections.Counter(row['conker_field_0x14'] for row in waves), {0: 2761, 112: 25})
        lists = [(expected, value) for expected, value in selected if expected['encoder'] == 'marker-list']
        stored = b''
        for expected, value in lists:
            reference = codec.marker_reference(records['control'], records[expected['sound_region']])
            self.assertEqual(reference['list'] - reference['start'], 8)
            self.assertEqual(reference['end'] - reference['start'], expected['decoded_size'])
            raw = codec.encode_marker_list(value, reference)
            self.assertEqual(raw, rom[expected['rom_start']:expected['rom_end']])
            self.assertEqual([row['flag'] for row in value['markers']], [1, 0] * (len(value['markers']) // 2))
            stored += raw
        counts = collections.Counter(len(value['markers']) for _, value in lists)
        self.assertEqual(counts, {2: 22, 4: 2, 6: 1})
        self.assertEqual((len(lists), len(stored), sum(n * (6 * k + 4) for k, n in counts.items())), (25, 656, 448))
        self.assertEqual(hashlib.sha256(stored).hexdigest(), '4436141dfdd8c3a0f0dfabbcc911e209b77a582d99cb30fc74957956c7e0c0fd')
        # Record 1355: the last position lies beyond the end of its own wave.
        self.assertEqual(records['marker-00029B38']['markers'][-1]['position'], 11488)
        wave = next(row for row in records['00029AD0']['records']
                    if row['kind'] == 'adpcm_wave' and row['conker_field_0x14'])
        self.assertEqual(wave['stored_length'] // 9 * 16, 11168)
