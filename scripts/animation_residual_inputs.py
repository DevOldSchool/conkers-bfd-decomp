"""Typed inputs for four clips the bounded partial-animation reconstruction left raw.

This is a child contract of ``animation_clips_build`` in the same way as
``animation_index_inputs``: the accepted parent manifest, ``clips.json`` and
backing file stay unchanged, and an object that contains a reviewed clip gains
``residual/manifest.json`` and ``residual/clips.json`` below its input directory.

Entry 124 pair 36 and entry 146 pair 21 have an ordinary descriptor
(``func_150A8A18``, 0x150A8A18) and fixed-stride frames (``func_1502D824``,
0x1502D824), but their frame segment is longer than the tick limit stored by
``func_1505E0C4`` (0x1505E0C4) reaches.  The game never fetches the stored frames past that limit
(14 of entry 124, 1 of entry 146).  ``CREDIT_UNPLAYED_FRAMES`` credits them and
the segment alignment as well; it is on by the maintainer ruling of 2026-12-23
(docs/evidence/data-layout/us_unreconstructed_storage.md).  The manifest keeps
``stored_frames`` and ``runtime_frames`` apart, so the sources say which frames
are never played.

Entry 82 pair 0 (object 00D3CBA0) is credited by the maintainer ruling of
2026-12-24 with a header variant pinned to this clip: eight bytes, without the
step and reserved bytes.  No route selects the clip.  The layout is derived from
the stored data, and the game's parser ``func_150A8A18`` contradicts it: it would
misread the clip.  ``CREDIT_UNPLAYED_FRAMES`` does not concern this clip; none of
its frames is ever played.

Entry 83 pair 18 of the same object is credited by a second maintainer ruling
of 2026-12-24, with the header variant ``five_bit_root_z_width`` pinned to this
clip.  No route of the two models that use entry 83 selects it, and no game code
parses the layout.  Measured from the stored data: every frame holds 16 bits
more than its channels need; read between root Y and the first rotation, they
make frame 0 equal to frame 0 of the credited clips 83/2 and 83/6 in every
rotation channel that moves in this clip (55) and in root X and Y.  Inferred:
the 16 bits are one root Z (travel) field at that place in every frame, and
byte 7 stores its width in five bits.  The source gives the separate-decode
flag as ``unknown``: the width sets that bit, and whether the flag is also meant
cannot be recovered.  Object 00D3CBA0 is then complete.
"""
from __future__ import annotations

import hashlib
import json

try:
    from scripts import animation_index_inputs as indexes, animation_residual_codec as codec
    from scripts import asset_inputs, model_animation_build, model_assets, rzip_archive
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import animation_index_inputs as indexes
    import animation_residual_codec as codec
    import asset_inputs
    import model_animation_build
    import model_assets
    import rzip_archive
    from model_character_alpha import checked_spans

DIRECTORY = 'residual'
FILES = ('manifest.json', 'clips.json')
# False: credit the descriptor and the frames func_1502D824 can fetch (consumer-reached prefix).
# True: also credit the stored frames past the runtime limit and the derived zero segment
# alignment.  Those frames are in the consumer's format but are never fetched, and three
# accepted records said they stay raw.  Set by the maintainer ruling of 2026-12-23.
CREDIT_UNPLAYED_FRAMES = True
# entry: reviewed pair and the values reviewed() re-derives from the descriptor, the segment
# records and verify_runtime().  ``runtime_duration`` is the tick limit func_1505E0C4 stores
# at state + 0x18; ``runtime_frames`` is the number of leading frames func_1502D824 can fetch
# under that limit; ``stored_frames`` is frame-segment size // stride.
# A row with ``header_variant`` is a clip no route selects: no runtime value exists for it.
REVIEWED = {
    82: {'pair': 0, 'descriptor_size': 64, 'frame_stride': 17, 'stored_frames': 75,
         'logical_indices': [], 'runtime_duration': None, 'runtime_frames': 0,
         'header_variant': codec.SHORT_HEADER},
    # ``start_pose_pairs``: credited clips of the same entry whose frame 0 is the same pose;
    # ``moving_rotation_channels``: rotation channels of this clip with a nonzero width.
    83: {'pair': 18, 'descriptor_size': 248, 'frame_stride': 61, 'stored_frames': 8,
         'logical_indices': [], 'runtime_duration': None, 'runtime_frames': 0,
         'header_variant': codec.WIDE_ROOT_Z, 'start_pose_pairs': [2, 6], 'moving_rotation_channels': 55},
    124: {'pair': 36, 'descriptor_size': 88, 'frame_stride': 42, 'stored_frames': 79,
          'logical_indices': [37], 'runtime_duration': 255, 'runtime_frames': 65},
    146: {'pair': 21, 'descriptor_size': 272, 'frame_stride': 139, 'stored_frames': 294,
          'logical_indices': [23], 'runtime_duration': 585, 'runtime_frames': 293},
}
# Written to the manifest of a clip with a header variant.
VARIANT_NOTE = ('Nothing plays this clip: no route selects it. The eight-byte header, without the step and reserved '
                'bytes, is derived from the stored data; the game\'s parser func_150A8A18 contradicts it and would '
                'misread the clip. That it is an older header version is inference.')
# Written to the manifest of the clip with the five-bit root Z width (ruling of 2026-12-24).
WIDE_ROOT_Z_NOTE = (
    'Nothing plays this clip: no route of the models that use its entry selects it, and no game code parses this '
    'layout. Measured: every frame holds 16 bits more than its channels need; read between root Y and the first '
    'rotation, they make frame 0 equal to frame 0 of the credited clips named in start_pose_pairs in every '
    'rotation channel that moves in this clip and in root X and Y. Inferred: the 16 bits are one root Z '
    '(travel) field at that place in every frame, and header byte 7 stores its width in five bits, for this '
    'clip only; the game\'s parser '
    'func_150A8A18 reads four bits, would take the width as 0 and misread the clip. separate_frame_decode is '
    '"unknown": bit 0x10 of byte 7 is set by the width, and whether the flag is also meant is not recoverable. '
    'The root Z value of frame 6 is 0 as stored; nothing explains it.')
VARIANT_NOTES = {codec.SHORT_HEADER: VARIANT_NOTE, codec.WIDE_ROOT_Z: WIDE_ROOT_Z_NOTE}
# func_15084D00 (0x15084D00) names the model whose bank-02 clips an actor uses: the first
# member of the first of seven groups that contains the actor's model, else the model itself.
CLIP_MODEL_CODE_SPANS = ((0x15084D00, 112, 'ff9dc54618c437070a653923b6cedc81f1484759'),)
CLIP_MODEL_GROUPS = 7
CLIP_MODEL_GROUP_POINTERS = 0x80087240      # gAnimationModelGroups
CLIP_MODEL_GROUP_COUNTS = 0x8009D954        # gAnimationModelGroupSizes
CLIP_MODEL_DATA_SPANS = (
    (0x80087240, 28, '84ecfc713be8012f3e63ba8437fae1204f57d6d0'),
    (0x8009D920, 52, '058e40e623f674f334a570a60ce9abaf4767956f'),
    (0x8009D954, 7, '50e0149100600b5bb40c6987397209f22b5b7c02'),
)
# Route loading, logical-route selection and the two record loaders (in addition to
# model_animation_build.CONSUMER_SPANS, which pins the decoder, frame transfer and
# duration initializer).
CODE_SPANS = (
    (0x1503D5F0, 112, '6b19502694fdcbcee75fc751b4d136adc57685df'),
    (0x1503D660, 276, '698addad07c12e755805e484a22441109dd90252'),
    (0x1505E650, 380, '7ff7faebb700286719b32f4b7390b9c9f772236b'),
)
# D_80099420[23 - 20], the unsigned halfword func_1505E0C4 reads for character 0x92, logical ID 23.
DURATION_SPANS = ((0x80099426, 2, 'a84ff83a4730bab984a037e75f131b74e9c5fcdd'),)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def _reviewed_rows(expected):
    """Entries of the object that hold a reviewed clip; every other entry keeps its raw gap."""
    rows = []
    for entry in expected['entries']:
        row = REVIEWED.get(entry['entry'])
        if row is None:
            continue
        if entry.get('excluded_pair') != row['pair'] or not 0 <= row['pair'] < entry['pair_count']:
            raise ValueError('residual animation clip selection differs from the reviewed entries')
        rows.append((entry, row))
    return rows


def has_clips(expected):
    return bool(_reviewed_rows(expected))


def _clip_gap(expected, entry):
    """The single range of a reviewed entry that the parent and index contracts leave raw."""
    cursor, gaps = entry['rom_start'], []
    for start, end in indexes.owned_ranges(expected):
        if entry['rom_start'] <= start and end <= entry['rom_end']:
            if start > cursor:
                gaps.append([cursor, start])
            cursor = max(cursor, end)
    if cursor < entry['rom_end']:
        gaps.append([cursor, entry['rom_end']])
    if len(gaps) != 1:
        raise ValueError('reviewed animation entry does not have exactly one uncredited clip')
    return gaps[0]


def _whole_segment(row):
    return CREDIT_UNPLAYED_FRAMES or 'header_variant' in row


def _credited_frames(row):
    return row['stored_frames'] if _whole_segment(row) else row['runtime_frames']


def residual_ranges(expected):
    """Credited range of every reviewed clip, derived from the parent contract and REVIEWED."""
    ranges = []
    for entry, row in _reviewed_rows(expected):
        start, end = _clip_gap(expected, entry)
        if _whole_segment(row):
            credited = end
        else:
            credited = start + row['descriptor_size'] + row['runtime_frames'] * row['frame_stride']
        if not start < credited <= end:
            raise ValueError('reviewed animation clip extent leaves its uncredited gap')
        ranges.append([start, credited])
    return sorted(ranges)


def owned_ranges(expected):
    """Index, ordinary-clip and residual-clip ranges of the object, in ROM order."""
    ranges = sorted(indexes.owned_ranges(expected) + residual_ranges(expected))
    if any(a[1] > b[0] for a, b in zip(ranges, ranges[1:])):
        raise ValueError('residual animation ranges overlap previously credited ranges')
    complete = CREDIT_UNPLAYED_FRAMES and len(_reviewed_rows(expected)) == len(expected['entries'])
    if complete and uncredited_ranges(expected, ranges):
        raise ValueError('fully reviewed animation object is not completely regenerated')
    return ranges


def uncredited_ranges(expected, ranges=None):
    """What stays backing storage: raw gaps of unreviewed entries, unplayed tails, object padding."""
    cursor, gaps = expected['rom_start'], []
    for start, end in owned_ranges(expected) if ranges is None else ranges:
        if start > cursor:
            gaps.append([cursor, start])
        cursor = max(cursor, end)
    if cursor < expected['rom_end']:
        gaps.append([cursor, expected['rom_end']])
    return gaps


def _encoded(record, whole, header_variant=None):
    if whole:
        return b''.join(codec.encode_clip(record, header_variant=header_variant))
    return codec.encode_descriptor(record) + codec.encode_frames(record)


def _checked_variant_clip(descriptor, stream, row, segments=()):
    """Re-derive the facts of a clip whose header variant comes from the stored data alone."""
    variant = row['header_variant']
    try:
        codec.decode_descriptor(descriptor)
    except ValueError:
        pass
    else:
        raise ValueError('animation header variant is pinned to a clip the ordinary layout explains')
    head = codec.decode_descriptor(descriptor, header_variant=variant)
    stride = codec.frame_stride(head)
    count = codec.stored_frame_count(len(stream), stride)
    if len(descriptor) != row['descriptor_size'] or stride != row['frame_stride'] or count != row['stored_frames']:
        raise ValueError('residual animation descriptor or frame counts changed')
    # Nothing plays such a clip, and the manifest repeats these three facts from the row.
    if row['runtime_frames'] != 0 or row['runtime_duration'] is not None or row['logical_indices'] != []:
        raise ValueError('animation header variant is pinned to a clip that nothing plays')
    record = codec.decode_clip(descriptor, stream, count, header_variant=variant)
    if variant == codec.WIDE_ROOT_Z:
        _check_wide_root_z_clip(record, row, segments, descriptor, stream)
    else:
        _check_short_header_clip(record, stream)
    return record


def _check_short_header_clip(record, stream):
    count = len(record['frames'])
    # The duration byte equals the frame count; nothing else selects a duration for this clip.
    if record['duration'] != count:
        raise ValueError('residual animation descriptor or frame counts changed')
    # Independent agreement: with a step of one and a zero reserved byte put in, the
    # accepted clip codec must read the same frames from the same frame segment.
    ordinary = {**{key: value for key, value in record.items() if key != 'header_variant'}, 'keyframe_step': 1}
    completed = codec.encode_descriptor(ordinary)
    accepted = model_animation_build.clip_records(completed, stream, runtime_duration=count)
    if (accepted['frames'] != record['frames']
            or model_animation_build.encode_clip(accepted, runtime_duration=count) != (completed, stream)):
        raise ValueError('residual animation frames disagree with the accepted clip codec')


def _without_root_z_field(descriptor, stream, record):
    """The stored clip with the root Z field cut out, by bit arithmetic on the stored bytes.

    Byte 7 keeps its flags 0x80, 0x40 and 0x20 and gets a root Z width of 0; byte 5 gets the
    stride that is left.  Nothing here goes through the residual codec's frame reader.
    """
    stride, width = descriptor[5], record['root_bit_widths'][2]
    translated = 0 if record['translation_joints'] is None else len(record['translation_joints'])
    start = translated * 48 + sum(record['root_bit_widths'][:2])
    channel_bits = sum(codec._channel_widths(record)) - width
    plain_stride = translated * 6 + (channel_bits + 7) // 8
    tail = stride * 8 - start - width                     # bits after the field, alignment included
    drop = stride * 8 - width - plain_stride * 8          # alignment bits the shorter frame loses
    frames = bytearray()
    for index in range(len(record['frames'])):
        bits = int.from_bytes(stream[index * stride:(index + 1) * stride], 'big')
        kept = bits >> (tail + width) << tail | bits & ((1 << tail) - 1)
        if drop < 0 or kept & ((1 << drop) - 1):
            raise ValueError('animation frame cannot lose its root Z field')
        frames.extend((kept >> drop).to_bytes(plain_stride, 'big'))
    plain = bytearray(descriptor)
    plain[5], plain[7] = plain_stride, descriptor[7] & 0xe0
    return bytes(plain), bytes(frames) + bytes(-len(frames) % codec.SEGMENT_ALIGNMENT)


def _check_wide_root_z_clip(record, row, segments, descriptor, stream):
    """What the stored data says about the clip with a five-bit root Z width (entry 83 pair 18)."""
    count = len(record['frames'])
    # The header's own duration and step give the stored frame count.
    if codec.runtime_frame_count(record['duration'], record['keyframe_step']) != count:
        raise ValueError('residual animation descriptor or frame counts changed')
    # The header says the clip travels and gives a total; that is why a root Z field is expected.
    if not record['optional_words'].get('flag_40'):
        raise ValueError('animation with a five-bit root Z width has no travel total')
    # Agreement of a second parser on everything but the field: with the 16 bits cut out of
    # every stored frame, the accepted clip codec reads the same root X, root Y, rotations,
    # scales and translations from the stored bytes.  This does not test where the field lies
    # in the frames after the first; the starting pose below fixes its place in frame 0.
    plain_descriptor, plain_stream = _without_root_z_field(descriptor, stream, record)
    duration = record['duration']
    accepted = model_animation_build.clip_records(plain_descriptor, plain_stream, runtime_duration=duration)
    expected = [{**frame, 'root_offsets': [*frame['root_offsets'][:2], 0]} for frame in record['frames']]
    if (accepted['frames'] != expected or model_animation_build.encode_clip(accepted, runtime_duration=duration)
            != (plain_descriptor, plain_stream)):
        raise ValueError('residual animation frames disagree with the accepted clip codec')
    # The place and width of the field: frame 0 is the starting pose of credited clips of the
    # same entry, in every moving rotation channel and in root X and Y.  The values compared are
    # the ones model_assets.decode_character_animation_frame computes, not stored words.
    moving = [index for index, channel in enumerate(record['rotation_channels']) if channel['bit_width']]
    first = record['frames'][0]
    rotations = [(channel['base'] + (offset << 5)) & 0xffff
                 for channel, offset in zip(record['rotation_channels'], first['rotation_offsets'])]
    root = [base * 0x1000 + (offset << 5) for base, offset in zip(record['root_base'], first['root_offsets'])]
    if len(moving) != row['moving_rotation_channels'] or not row['start_pose_pairs']:
        raise ValueError('animation start pose evidence changed')
    for pair in row['start_pose_pairs']:
        if pair == row['pair'] or not 0 <= pair * 2 + 1 < len(segments):
            raise ValueError('animation start pose evidence changed')
        other, frames = segments[pair * 2].data, segments[pair * 2 + 1].data
        layout = model_assets.parse_character_animation_descriptor(other)
        pose = model_assets.decode_character_animation_frame(other, frames[:layout.frame_byte_size])
        flat = [value for joint in pose.encoded_rotations for value in joint]
        if (len(flat) != len(rotations) or any(flat[index] != rotations[index] for index in moving)
                or list(pose.root_translation[:2]) != root[:2]):
            raise ValueError('animation frame 0 is not the starting pose of its credited sibling clips')


def _checked_runtime_clip(descriptor, stream, row, segments=()):
    """Re-derive the facts of an ordinary clip that stores more frames than the game fetches."""
    head = codec.decode_descriptor(descriptor)
    stride = codec.frame_stride(head)
    # Stored frames follow from the eight-byte segment record and descriptor byte 5 alone.
    count = codec.stored_frame_count(len(stream), stride)
    reach = codec.runtime_frame_count(row['runtime_duration'], head['keyframe_step'])
    if (len(descriptor) != row['descriptor_size'] or stride != row['frame_stride'] or count != row['stored_frames']
            or reach != row['runtime_frames'] or head['duration'] != 255):
        raise ValueError('residual animation descriptor or frame counts changed')
    if not reach < count:
        # A clip whose runtime frames cover its segment belongs to the ordinary clip codec.
        raise ValueError('stored animation frames do not extend the reviewed runtime view')
    # The whole segment must be this descriptor's frames plus zero alignment, whatever is credited.
    record = codec.decode_clip(descriptor, stream, count)
    # Independent agreement with the accepted clip codec over the whole stored extent.
    extent_duration = (count - 1) * record['keyframe_step'] + 1
    accepted = model_animation_build.clip_records(descriptor, stream, runtime_duration=extent_duration)
    if (accepted['frames'] != record['frames']
            or model_animation_build.encode_clip(accepted, runtime_duration=extent_duration) != (descriptor, stream)):
        raise ValueError('residual animation frames disagree with the accepted clip codec')
    return record


def reviewed(backing, expected):
    """Derive the child contract and typed records from the hash-checked parent backing."""
    if len(backing) != expected['rom_end'] - expected['rom_start'] or sha(backing) != expected['original_sha256']:
        raise ValueError('residual animation backing changed')
    credited_ranges = residual_ranges(expected)
    owned_ranges(expected)
    clips, records = [], {}
    for entry, row in _reviewed_rows(expected):
        raw = backing[entry['rom_start'] - expected['rom_start']:entry['rom_end'] - expected['rom_start']]
        segments = model_animation_build.animation_segments(raw)
        if len(segments) != entry['pair_count'] * 2:
            raise ValueError('residual animation pair count changed')
        descriptor, stream = segments[row['pair'] * 2], segments[row['pair'] * 2 + 1]
        start, end = entry['rom_start'] + descriptor.offset, entry['rom_start'] + stream.offset + stream.size
        if [start, end] != _clip_gap(expected, entry):
            raise ValueError('residual animation clip is not the uncredited gap of its entry')
        variant = row.get('header_variant')
        check = _checked_runtime_clip if variant is None else _checked_variant_clip
        record = check(descriptor.data, stream.data, row, segments)
        # Both checks compared these with the values derived from the segments.
        stride, count, reach = row['frame_stride'], row['stored_frames'], row['runtime_frames']
        credited = _credited_frames(row)
        record['frames'] = record['frames'][:credited]
        fresh = _encoded(record, credited == count, variant)
        finish = start + len(fresh)
        if [start, finish] not in credited_ranges or finish > end or (credited == count) != (finish == end):
            raise ValueError('residual animation credited range changed')
        if fresh != backing[start - expected['rom_start']:finish - expected['rom_start']]:
            raise ValueError('residual animation fields do not reproduce original clip')
        records.setdefault(str(entry['entry']), {})[str(row['pair'])] = record
        clips.append({'entry': entry['entry'], 'pair': row['pair'], 'rom_start': start, 'rom_end': finish,
                      'descriptor_size': descriptor.size, 'frame_stride': stride, 'stream_size': stream.size,
                      'stored_frames': count, 'runtime_frames': reach, 'credited_frames': credited,
                      'uncredited_tail': None if finish == end else [finish, end],
                      'logical_indices': row['logical_indices'], 'runtime_duration': row['runtime_duration'],
                      'original_sha256': sha(fresh),
                      **({} if variant is None else {'header_variant': variant, 'note': VARIANT_NOTES[variant]}),
                      **({} if 'start_pose_pairs' not in row else {
                          'start_pose_pairs': row['start_pose_pairs'],
                          'moving_rotation_channels': row['moving_rotation_channels']})})
    manifest = {'schema_version': 2, 'profile': 'us', 'part': expected['part'], 'format': codec.FORMAT,
                'parent_sha256': expected['original_sha256'], 'credit_unplayed_frames': CREDIT_UNPLAYED_FRAMES,
                'clips': clips}
    return manifest, records


def input_files(backing, expected):
    """Files of the ``residual/`` child; empty for an object without a reviewed clip."""
    if not has_clips(expected):
        return {}
    manifest, records = reviewed(backing, expected)
    return {name: (json.dumps(value, indent=2) + '\n').encode()
            for name, value in [('manifest.json', manifest), ('clips.json', records)]}


def input_hashes(directory, expected):
    if not has_clips(expected):
        if (directory / DIRECTORY).exists():
            raise ValueError('animation object has residual inputs but no reviewed residual clip')
        return {}
    manifest, _ = reviewed((directory / 'backing.bin').read_bytes(), expected)
    return asset_inputs.manifest_hashes(directory / DIRECTORY, manifest, FILES, 'residual animation clips')


def _unique_keys(pairs):
    """A source object states each field once; a second value for a key would be read past."""
    keys = [key for key, _ in pairs]
    if len(keys) != len(set(keys)):
        raise ValueError('residual animation source repeats a field')
    return dict(pairs)


def packed_spans(directory, expected):
    """Encode every reviewed clip from clips.json only; offsets are relative to the object."""
    before = input_hashes(directory, expected)
    if not has_clips(expected):
        return []
    manifest, _ = reviewed((directory / 'backing.bin').read_bytes(), expected)
    records = json.loads((directory / DIRECTORY / 'clips.json').read_text(), object_pairs_hook=_unique_keys)
    if type(records) is not dict or set(records) != {str(c['entry']) for c in manifest['clips']}:
        raise ValueError('residual animation source entry set changed')
    spans = []
    for clip in manifest['clips']:
        pairs = records[str(clip['entry'])]
        if type(pairs) is not dict or set(pairs) != {str(clip['pair'])}:
            raise ValueError('residual animation source clip selection changed')
        record = pairs[str(clip['pair'])]
        if (type(record) is not dict or type(record.get('frames')) is not list
                or len(record['frames']) != clip['credited_frames']):
            raise ValueError('residual animation credited frame count changed')
        fresh = _encoded(record, clip['uncredited_tail'] is None, clip.get('header_variant'))
        if len(fresh) != clip['rom_end'] - clip['rom_start'] or sha(fresh) != clip['original_sha256']:
            raise ValueError('residual animation fields no longer reproduce reviewed storage')
        spans.append((clip['rom_start'] - expected['rom_start'], fresh))
    if input_hashes(directory, expected) != before:
        raise ValueError('residual animation inputs changed during packing')
    return sorted(spans)


def _route_payload(rom, entry):
    raw = rom[entry.start:entry.end]
    if not entry.compressed:
        return raw
    chunk = rzip_archive.decode_rzip_chunk(raw)
    if chunk.consumed != len(raw):
        raise ValueError('animation route has unexplained compressed trailing bytes')
    return chunk.data


def clip_model_users(game_data, data_base, entry, models):
    """Models whose actors take their bank-02 clips from ``entry``, as func_15084D00 selects them."""
    def data(address, size):
        offset = address - data_base
        if offset < 0 or offset + size > len(game_data):
            raise ValueError('animation model group lies outside game data')
        return game_data[offset:offset + size]
    counts = data(CLIP_MODEL_GROUP_COUNTS, CLIP_MODEL_GROUPS)
    groups = [list(data(int.from_bytes(data(CLIP_MODEL_GROUP_POINTERS + 4 * index, 4), 'big'), counts[index]))
              for index in range(CLIP_MODEL_GROUPS)]

    def clip_model(model):
        return next((group[0] for group in groups if model in group), model)
    return [model for model in sorted(models) if clip_model(model) == entry]


def verify_runtime(rom, layout, game):
    """Check REVIEWED against the route tables, duration data and consumers of the given ROM."""
    code_base, data_base = int(layout['game_vram']), int(layout['game_data_vram'])
    model_animation_build.verify_consumers(game.code, code_base)
    consumers = checked_spans(game.code, code_base,
                              (*model_animation_build.CONSUMER_SPANS, *CODE_SPANS, *CLIP_MODEL_CODE_SPANS))
    tables = checked_spans(game.data, data_base, (*DURATION_SPANS, *CLIP_MODEL_DATA_SPANS))
    banks = {bank.index: bank for bank in rzip_archive.parse_asset_banks(rom, layout['asset_table'])}
    animations = {e.index: e for e in rzip_archive.parse_asset_entries(rom, banks[2])}
    routes = {e.index: e for e in rzip_archive.parse_asset_entries(rom, banks[model_assets.CHARACTER_ANIMATION_ROUTE_BANK])}
    _, representatives = model_assets.character_animation_group_routes(game.data, data_base)
    evidence = []
    for entry, row in REVIEWED.items():
        if any(member != entry and representative == entry for member, representative in representatives.items()):
            raise ValueError('reviewed animation entry became a shared route representative')
        route_entry = routes.get(representatives.get(entry, entry))
        if route_entry is None:
            raise ValueError('reviewed animation entry has no route table')
        table = model_assets.parse_character_animation_route_table(_route_payload(rom, route_entry))
        logical = [r['logical_animation_index'] for r in table if r['pair_index'] == row['pair']]
        if 'header_variant' in row:
            # Every model whose actors use this entry's clips has its own route table.
            users = clip_model_users(game.data, data_base, entry, routes)
            if entry not in users:
                raise ValueError('reviewed animation entry no longer uses its own clips')
            for user in users:
                user_entry = routes.get(representatives.get(user, user))
                if user_entry is None:
                    raise ValueError('a model that uses the reviewed animation entry has no route table')
                user_table = model_assets.parse_character_animation_route_table(_route_payload(rom, user_entry))
                if logical or any(r['pair_index'] == row['pair'] for r in user_table):
                    raise ValueError('a route selects the animation clip reviewed as unplayed')
            evidence.append({'entry': entry, 'pair': row['pair'], 'route_entry': route_entry.index,
                             'clip_users': users, 'logical_indices': [], 'runtime_duration': None,
                             'runtime_frames': 0})
            continue
        if not logical or logical != row['logical_indices']:
            raise ValueError('reviewed animation logical routes changed')
        payload = rom[animations[entry].start:animations[entry].end]
        segments = model_animation_build.animation_segments(payload)
        descriptor = segments[row['pair'] * 2].data
        duration = descriptor[3]
        if duration == 255:
            duration, _ = model_assets.resolve_character_animation_runtime_duration(
                entry, tuple(logical), game.data, data_base)
        frames = codec.runtime_frame_count(duration, descriptor[8] + 1)
        if duration != row['runtime_duration'] or frames != row['runtime_frames']:
            raise ValueError('reviewed animation runtime duration changed')
        evidence.append({'entry': entry, 'pair': row['pair'], 'route_entry': route_entry.index,
                         'logical_indices': logical, 'runtime_duration': duration, 'runtime_frames': frames})
    return {'consumers': consumers, 'runtime_tables': tables, 'clips': evidence}
