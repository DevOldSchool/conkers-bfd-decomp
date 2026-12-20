"""Editable typed bank-0x11 character-default streams within the preserved bank object.

Strict by default: a stream is selected only when every stored byte is a
natively loaded field, generated structure or a constrained zero lane. No US
stream qualifies, because defaults bytes 0x31 and 0x32 are nonzero in every
record and have no native consumer. `UNCONSUMED_RULING` is true under RULING 3
(maintainer, 2026-12-20), which accepts these as explicitly named unconsumed
bytes; see docs/evidence/data-layout/us_character_defaults.md.
"""
from __future__ import annotations

import hashlib
import json
from pathlib import Path

try:
    from scripts import asset_inputs, asset_directory_codec as index_codec
    from scripts import character_defaults_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import asset_directory_codec as index_codec
    import character_defaults_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('character-defaults')
KEY = 'bank11'
SLOTS = 187
DIRECTORY_SIZE = SLOTS * 8
EMPTY_SLOTS = (85,)
UNCONSUMED_RULING = True  # RULING 3 (maintainer, 2026-12-20)
# Complete native spans: loader chain, every function that loads a defaults
# field through D_800D1C90, and every expression-record reader.
CODE_SPANS = (
    (0x1502460C, 8128, '363af55b580310f7cfa3dee99c50a0065274dffd'),
    (0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
    (0x1502B350, 344, 'd789fbbc29db59a4ea107ebe753587f3774b8d51'),
    (0x1502B4A8, 288, 'd1a82190ae64677a9404302b5a61653a5770a7dc'),
    (0x1502B6BC, 308, '91ed9cccb2168331f871d0b5b3597f9cfc8f558f'),
    (0x1502DB84, 948, 'a2c545e39bfb534f09979e2d431919fedbe62f20'),
    (0x1502E4C4, 1336, 'f216acfb950c4c6f6cb46bb22245ed07d71d8694'),
    (0x1502F01C, 584, 'a9ae1253feb21fae8ecc3c314d949162c3e6afa5'),
    (0x15035714, 244, '3e6812cca00bfae9987ffadddc272078f3dd8cd4'),
    (0x1503A08C, 1408, 'b47124efc211b4e29496c9974453a4c46803e4a8'),
    (0x1503A830, 3800, '0bb4d95a63d17c4da174c04e21e963f87976c468'),
    (0x1503D774, 144, '546821f215679e4d341cd39d98c9a9d6256110d2'),
    (0x15053430, 452, '54e2a6f46e4a4b7142c3146db8bc332a40072bfb'),
    (0x150535F4, 160, 'dfb7c469f206009ba881ec908dc9df9d466662f0'),
    (0x15056B08, 6420, '9622186952c4d8635296d81ab7d1474277e9d970'),
    (0x15060BE0, 372, '56292caccbecda6a7834fc58e2c99dc4cbe30831'),
    (0x150623F4, 760, '4bd9cbeabff8940b64276fef674e0241b5e54c4a'),
    (0x15062BDC, 308, '70ffcf90e215380b02434e2cbf31d5010306dbd3'),
    (0x1506BF5C, 976, '3ee151098bcc3222c301b65d72f21ff3f2a164e4'),
    (0x150768DC, 640, '4cba99063d1a273c6375495b27d1ccde5333da9a'),
    (0x1507E500, 200, 'a2a542a0b6aea78ccbc269507a5ee977e6443ccf'),
    (0x1507E5C8, 240, '77b08fc8d2ec99c73d27527f43df6c9952d0c5fa'),
    (0x1507E7E4, 292, '064a319797f11d4c28456b90634bb51481889bcc'),
    (0x1507E908, 96, 'c602e20a2b335d94feb349539cbdb76d69957d50'),
    (0x1507E968, 128, '94fb99b2aabedd05d7d1404d8013af047b86a5af'),
    (0x15080D20, 876, '2646ac47c7b3826b378449f457ca40e04b76ccae'),
    (0x1508114C, 1064, 'a2019d4a5a2630e152fb7ef38c162a57f035cd14'),
    (0x150837D4, 280, '7bd9c8414be99e3bc26944fe08eb04064933a30d'),
    (0x150839B8, 272, '83514e60fb88c39b8e225ba6b68a54a5094c2dff'),
    (0x15083AC8, 728, '03be5dc12ab3c26e354c7a830572be800c3b9dc6'),
    (0x15084488, 208, '73e99fd512f1d521f6620a98947843257844411d'),
    (0x15184150, 536, '139810a724d00171c2f43e7f1b81cc6edff96019'),
    (0x151C87E0, 444, '4da61168c440b4431fd3dbb9fae55830cfd05e5a'),
)


def verify_consumers(code, base):
    return checked_spans(code, base, CODE_SPANS)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def reviewed(backing, parent, *, unconsumed=None):
    """Return (manifest, source) for every stream the selected policy can rebuild."""
    unconsumed = UNCONSUMED_RULING if unconsumed is None else unconsumed
    if (parent['key'] != KEY or parent['directory_size'] != DIRECTORY_SIZE
            or len(backing) != parent['rom_end'] - parent['rom_start']
            or sha(backing) != parent['original_sha256']):
        raise ValueError('character-default bank differs from reviewed storage')
    outer = index_codec.decode(backing[:DIRECTORY_SIZE])
    if len(outer['entries']) != SLOTS:
        raise ValueError('character-default bank requires 187 slots')
    rows, entries, rejected = [], [], []
    previous = DIRECTORY_SIZE
    for index, entry in enumerate(outer['entries']):
        offset, size, flags = entry['relative_offset'], entry['stored_size'], entry['flags']
        if index in EMPTY_SLOTS:
            if size or flags:
                raise ValueError('reviewed empty character-default slot is populated')
            continue
        if (flags != (9 if index == SLOTS - 1 else 1) or offset < previous
                or not size or offset + size > len(backing)):
            raise ValueError('invalid native character-default stream extent or flags')
        previous = offset + size
        original = backing[offset:previous]
        decoded = codec.unpack(original)
        try:
            record = codec.decode(decoded, unconsumed=unconsumed)
        except ValueError:
            # Unexplained storage: the whole compressed stream stays backing.
            codec.decode(decoded, unconsumed=True)  # layout itself must still be native
            rejected.append(index)
            continue
        if codec.compress(codec.encode(record, unconsumed=unconsumed)) != original:
            raise ValueError('character defaults do not reproduce original compression')
        rows.append({'index': index, 'offset': offset, 'stored_size': size,
                     'decoded_size': len(decoded),
                     'expression_count': len(record['expressions']),
                     'sha256': sha(original)})
        entries.append({'index': index, **record})
    manifest = {'schema_version': 1, 'format': codec.FORMAT,
                'unconsumed_fields': bool(unconsumed),
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'entries': rows, 'excluded': rejected,
                'consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CODE_SPANS]}
    return manifest, {'format': codec.FORMAT, 'entries': entries}


def ensure_inputs(directory, expected, backing):
    manifest, source = reviewed(backing, expected)
    if not (directory / DIRECTORY).exists():
        texture_build.publish_inputs(directory / DIRECTORY, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'defaults.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory, expected, backing):
    manifest, _ = reviewed(backing, expected)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                         ('manifest.json', 'defaults.json'), 'character defaults')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encode_source(source, manifest):
    """Encode editable JSON against a manifest; the ROM is not consulted."""
    if (type(source) is not dict or set(source) != {'format', 'entries'}
            or source['format'] != codec.FORMAT or type(source['entries']) is not list
            or len(source['entries']) != len(manifest['entries'])):
        raise ValueError('invalid character-default bank source')
    unconsumed = manifest['unconsumed_fields']
    if type(unconsumed) is not bool:
        raise ValueError('invalid character-default manifest policy')
    spans = []
    for entry, proof in zip(source['entries'], manifest['entries'], strict=True):
        if (type(entry) is not dict or set(entry) != {'index', 'defaults', 'expressions'}
                or type(entry['index']) is not int or entry['index'] != proof['index']):
            raise ValueError('character-default selection changed')
        decoded = codec.encode({'defaults': entry['defaults'], 'expressions': entry['expressions']},
                               unconsumed=unconsumed)
        fresh = codec.compress(decoded)
        if (len(decoded) != proof['decoded_size']
                or len(entry['expressions']) != proof['expression_count']
                or len(fresh) != proof['stored_size'] or sha(fresh) != proof['sha256']):
            raise ValueError('character defaults no longer reproduce reviewed storage')
        spans.append((proof['offset'], fresh))
    return spans


def encoded(directory, expected, backing):
    manifest, _ = reviewed(backing, expected)
    source = json.loads((directory / DIRECTORY / 'defaults.json').read_text())
    return encode_source(source, manifest)
