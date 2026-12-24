"""Typed B1 control and loader-referenced external sound-bank records."""
from __future__ import annotations
import struct

try:
    from scripts import audio_assets, audio_consumers
except ModuleNotFoundError:
    import audio_assets
    import audio_consumers

SCHEMAS = {
    'bank': ('>HBBII', ('instrument_count','flags','reserved_zero','sample_rate','percussion_offset')),
    'instrument': ('>12Bhh', ('volume','pan','priority','flags','tremolo_type','tremolo_rate','tremolo_depth','tremolo_delay','vibrato_type','vibrato_rate','vibrato_depth','vibrato_delay','bend_range','sound_count')),
    'sound': ('>IIIBBBB', ('envelope_pointer','key_map_pointer','wavetable_pointer','pan','volume','flags','reserved_zero')),
    'envelope': ('>iiiBBH', ('attack_time_us','decay_time_us','release_time_us','attack_volume','decay_volume','reserved_zero')),
    'key_map': ('>BBBBBb', ('velocity_min','velocity_max','key_min','key_max','key_base','detune')),
    'adpcm_wave': ('>IiBBHIII', ('sample_offset','stored_length','wave_type','flags','reserved_zero','loop_pointer','book_pointer','conker_field_0x14')),
    'book': ('>ii', ('order','predictor_count')),
    'adpcm_loop': ('>III', ('start_sample','end_sample','count')),
}
# Marker lists (maintainer ruling of 2026-12-24,
# docs/evidence/data-layout/us_sound_bank_reconstruction.md). A marker is six
# bytes: a halfword position, a byte that is 0x42 in every stored marker, a zero
# byte, a flag byte that is 0 or 1, and a zero byte. A list ends with FFFF 0000.
# Nothing is known to read a list, and the native patcher clears the wave word
# that points at it, so the names claim no meaning. "position" is the only guess
# in them: the values rise within every list, but one (11,488) lies beyond the
# 11,168 samples of its own wave, which speaks against a plain sample position.
MARKER_FORMAT = 'conker-b1-marker-list'
MARKER_FIELDS = ('position', 'unknown_42', 'flag')
MARKER = struct.Struct('>HBxBx')
MARKER_END = struct.pack('>HH', 0xFFFF, 0)
UNKNOWN_42 = 0x42
ZERO_GAPS = (2, 4, 8)
# Zero bytes between the predictor book and a marker list: eight in 25 of 25 lists.
MARKER_GAP = 8
ARRAYS = {'bank': ('instrument_addresses','I','instrument_count'),
          'instrument': ('sound_addresses','I','sound_count'),
          'book': ('coefficients','h',None), 'adpcm_loop': ('state','h',None)}


def encode_record(record):
    if not isinstance(record,dict) or 'kind' not in record or 'offset' not in record:
        raise ValueError('invalid sound-bank record schema')
    if type(record['offset']) is not int or record['offset'] < 0:
        raise ValueError('invalid sound-bank record offset')
    kind=record['kind']
    if not isinstance(kind,str):raise ValueError('invalid sound-bank record kind')
    if kind=='zero_gap':
        if set(record)!={'kind','offset','size'} or type(record['size']) is not int or record['size'] not in ZERO_GAPS:
            raise ValueError('unsupported sound-bank zero gap')
        return bytes(record['size'])
    if kind=='bank_file':
        if set(record)!={'kind','offset','revision','bank_offsets'} or record['revision']!=0x4231:
            raise ValueError('invalid bank-file schema')
        values=record['bank_offsets']
        if not isinstance(values,list) or not values or any(type(v) is not int for v in values):
            raise ValueError('invalid bank pointers')
        try:return struct.pack('>HH',record['revision'],len(values))+struct.pack(f'>{len(values)}I',*values)
        except struct.error as error:raise ValueError('invalid bank-file value') from error
    if kind not in SCHEMAS:
        raise ValueError('unsupported sound-bank record kind')
    fmt,fields=SCHEMAS[kind]
    required={'kind','offset',*fields}
    if kind in ARRAYS:required.add(ARRAYS[kind][0])
    if set(record)!=required or any(type(record[k]) is not int for k in fields):
        raise ValueError('invalid sound-bank native fields')
    if record.get('reserved_zero',0)!=0 or record.get('flags',0)!=0:
        raise ValueError('sound-bank reserved bytes or unpatched flags changed')
    if kind=='adpcm_wave' and (record['wave_type']!=0 or record['stored_length']<=0 or not record['book_pointer']):
        raise ValueError('unsupported ADPCM wave')
    if kind=='bank' and (record['sample_rate']<=0 or record['percussion_offset']):
        raise ValueError('unsupported bank header')
    if kind=='book' and (record['order']<=0 or record['predictor_count']<=0):
        raise ValueError('invalid predictor book dimensions')
    if kind=='adpcm_loop' and record['start_sample']>record['end_sample']:
        raise ValueError('invalid ADPCM loop bounds')
    try:
        result=struct.pack(fmt,*(record[k] for k in fields))
        if kind in ARRAYS:
            name,code,count_field=ARRAYS[kind];values=record[name]
            count=record[count_field] if count_field else 16 if kind=='adpcm_loop' else 8*record['order']*record['predictor_count']
            if not isinstance(values,list) or len(values)!=count or any(type(v) is not int for v in values):
                raise ValueError('sound-bank array count or values changed')
            result+=struct.pack(f'>{len(values)}{code}',*values)
    except struct.error as error:raise ValueError('invalid native sound-bank value') from error
    return result


def encode_region(region):
    if (not isinstance(region,dict) or set(region)!={'format','start','end','records'}
            or region['format']!='conker-b1-region' or type(region['start']) is not int
            or type(region['end']) is not int or not 0<=region['start']<region['end']
            or not isinstance(region['records'],list) or not region['records']):
        raise ValueError('invalid sound-bank region schema')
    cursor=region['start'];chunks=[]
    for record in region['records']:
        raw=encode_record(record)
        if record['offset']!=cursor:
            raise ValueError('sound-bank records overlap or leave an uncovered gap')
        chunks.append(raw);cursor+=len(raw)
    if cursor!=region['end']:raise ValueError('sound-bank records disagree with region extent')
    return b''.join(chunks)


def marker_reference(control, region):
    """Where the typed records before a marker list say that it starts and ends.

    The one wave record in ``region`` with a nonzero word at +0x14 belongs to a
    sound that ``control`` addresses. The word is relative to that sound, like
    the sound's other pointers. The low byte of the control address is the fetch
    size of the whole sound minus one, and the rest is its offset (matched code:
    src/done/main/init_8F90.c, ``(value & 0xFF) + 1`` and ``(value >> 5) & ~7``).
    """
    waves = [row for row in region['records'] if row['kind'] == 'adpcm_wave' and row['conker_field_0x14']]
    if len(waves) != 1:
        raise ValueError('a marker list needs exactly one wave record that points at it')
    wave = waves[0]
    sounds = [row['offset'] for row in region['records'] if row['kind'] == 'sound'
              and row['offset'] + row['wavetable_pointer'] == wave['offset']]
    sizes = [(address & 0xFF) + 1 for row in control['records'] if row['kind'] == 'instrument'
             for address in row['sound_addresses']
             if len(sounds) == 1 and audio_assets.decode_external_bank_offset(address) == sounds[0]]
    if len(sizes) != 1:
        raise ValueError('a marker list needs one sound that the control addresses with its size')
    return {'start': region['end'], 'list': sounds[0] + wave['conker_field_0x14'],
            'end': sounds[0] + sizes[0]}


def encode_marker_list(source, reference):
    """Encode one list: zero gap, markers, terminator and zero alignment.

    Only the markers are stored. The gap runs from the last typed record to the
    offset that the wave's +0x14 word gives. The alignment runs to the next
    eight-byte boundary, which must be where the sound's size byte ends.
    """
    if (type(source) is not dict or set(source) != {'format', 'markers'} or source['format'] != MARKER_FORMAT
            or type(source['markers']) is not list or not source['markers']):
        raise ValueError('invalid marker-list schema')
    last = -1
    chunks = []
    for row in source['markers']:
        if (type(row) is not dict or set(row) != set(MARKER_FIELDS) or any(type(row[k]) is not int for k in MARKER_FIELDS)
                or not last < row['position'] < 0xFFFF or row['unknown_42'] != UNKNOWN_42
                or row['flag'] not in (0, 1)):
            raise ValueError('invalid marker record')
        last = row['position']
        chunks.append(MARKER.pack(*(row[k] for k in MARKER_FIELDS)))
    body = b''.join(chunks) + MARKER_END
    gap = reference['list'] - reference['start']
    if gap != MARKER_GAP:
        raise ValueError('the wave word at +0x14 does not reach this marker list')
    finish = reference['list'] + len(body)
    if finish + -finish % 8 != reference['end']:
        raise ValueError('the size of the sound does not end where its marker list ends')
    return bytes(gap) + body + bytes(-finish % 8)


def decode_marker_list(raw, reference):
    """Read one stored list; anything the typed form cannot reproduce is refused."""
    at = reference['list'] - reference['start']
    markers = []
    while 0 <= at and raw[at:at + 2] != MARKER_END[:2]:
        if at + MARKER.size > len(raw):
            raise ValueError('marker list has no terminator')
        markers.append(dict(zip(MARKER_FIELDS, MARKER.unpack_from(raw, at))))
        at += MARKER.size
    source = {'format': MARKER_FORMAT, 'markers': markers}
    if encode_marker_list(source, reference) != raw:
        raise ValueError('marker list does not reproduce its stored bytes')
    return source


def marker_lists(control, regions, unknown, raw):
    """Split the unexplained ranges into typed marker lists and the rest."""
    lists, rest = [], []
    before = {region['end']: region for region in regions}
    for start, end in unknown:
        try:
            if start not in before:
                raise ValueError('no typed region before this range')
            source = decode_marker_list(raw[start:end], marker_reference(control, before[start]))
        except ValueError:
            rest.append((start, end))
        else:
            lists.append({'start': start, 'end': end, 'region': before[start]['start'], 'source': source})
    return lists, rest


def typed_regions(control,external,wavetable):
    graph=audio_assets.parse_sound_bank_graph(control,external,wavetable).manifest
    summary=audio_assets.parse_sound_bank_control(control)
    bank=summary.bank_offsets[0]
    control_records=[{'kind':'bank_file','offset':0,'revision':summary.revision,'bank_offsets':list(summary.bank_offsets)}]
    fields=struct.unpack_from(SCHEMAS['bank'][0],control,bank)
    control_records.append(dict(kind='bank',offset=bank,**dict(zip(SCHEMAS['bank'][1],fields)),instrument_addresses=list(struct.unpack_from(f'>{summary.instrument_count}I',control,bank+12))))
    external_records=[]
    for row in graph['instruments']:
        values={k:row[k] for k in ('volume','pan','priority','flags','bend_range','sound_count')}
        for name in ('tremolo','vibrato'):
            values.update({name+'_'+k:row[name][k] for k in ('type','rate','depth','delay')})
        values['sound_addresses']=[int(graph['sounds'][i]['pointer_value'],16) for i in row['sound_indices']]
        target=control_records if row['storage']=='control' else external_records
        target.append(dict(kind='instrument',offset=int(row['offset'],16),**values))
    for family,kind in [('sounds','sound'),('envelopes','envelope'),('key_maps','key_map'),('wavetables','adpcm_wave'),('adpcm_books','book'),('loops','adpcm_loop')]:
        for row in graph[family]:
            if family in ('wavetables','loops') and row['kind']!='adpcm':raise ValueError('only reviewed ADPCM records are supported')
            values={}
            for field in SCHEMAS[kind][1]:
                source={'reserved_zero':'padding','sample_offset':'base'}.get(field,field)
                value=0 if field=='wave_type' else row[source]
                values[field]=int(value,16) if isinstance(value,str) else value
            if kind in ARRAYS:
                name=ARRAYS[kind][0];values[name]=list(row[name])
            external_records.append(dict(kind=kind,offset=int(row['offset'],16),**values))

    def regions(records,raw,allow_unknown):
        parts=[];unknown=[];current=[];cursor=0;start=0
        for record in sorted(records,key=lambda r:r['offset']):
            offset=record['offset']
            if offset<cursor:raise ValueError('native sound-bank records overlap')
            if offset>cursor:
                gap=raw[cursor:offset]
                if len(gap) in ZERO_GAPS and not any(gap):
                    current.append({'kind':'zero_gap','offset':cursor,'size':len(gap)})
                elif allow_unknown:
                    if current:parts.append({'format':'conker-b1-region','start':start,'end':cursor,'records':current})
                    unknown.append((cursor,offset));current=[];start=offset
                else:raise ValueError('unexplained sound-bank control gap')
            encoded=encode_record(record)
            if encoded!=raw[offset:offset+len(encoded)]:raise ValueError('native record bytes disagree with independent source')
            current.append(record);cursor=offset+len(encoded)
        if cursor<len(raw):
            gap=raw[cursor:]
            if len(gap) in ZERO_GAPS and not any(gap):
                current.append({'kind':'zero_gap','offset':cursor,'size':len(gap)});cursor=len(raw)
            elif allow_unknown:unknown.append((cursor,len(raw)))
            else:raise ValueError('unexplained sound-bank suffix')
        if current:parts.append({'format':'conker-b1-region','start':start,'end':cursor,'records':current})
        for part in parts:
            if encode_region(part)!=raw[part['start']:part['end']]:raise ValueError('sound-bank region reconstruction differs')
        return parts,unknown
    control_parts,control_unknown=regions(control_records,control,False)
    external_parts,unknown=regions(external_records,external,True)
    markers,unknown=marker_lists(control_parts[0],external_parts,unknown,external)
    return {'control':control_parts,'external':external_parts,'external_marker_lists':markers,
            'external_unknown_ranges':unknown}


def verify_consumers(rom):
    audio_consumers.verify_spans(rom, audio_consumers.SOUND_BANK, 'sound-bank')


def external_partition(asset, regions):
    rows = [(asset.rom_start + row['start'], asset.rom_start + row['end'],
             f"audio/bank17/sound-bank/regions/{row['start']:08X}") for row in regions['external']]
    rows.extend((asset.rom_start + row['start'], asset.rom_start + row['end'],
                 f"audio/bank17/sound-bank/marker-lists/{row['start']:08X}")
                for row in regions.get('external_marker_lists', ()))
    rows.extend((asset.rom_start + start, asset.rom_start + end,
                 f'audio/bank17/sound-bank/unreconstructed/{start:08X}')
                for start, end in regions['external_unknown_ranges'])
    cursor = asset.rom_start
    for start, end, _ in sorted(rows):
        if start != cursor or not start < end <= asset.rom_end:
            raise ValueError('sound-bank partition overlaps or leaves unexplained storage')
        cursor = end
    if cursor != asset.rom_end:
        raise ValueError('sound-bank partition does not reach its original end')
    return sorted(rows)
