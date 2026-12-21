"""Editable bank-19 navigation graph variants composed into the route bank object."""
from __future__ import annotations

import hashlib
import json
from pathlib import Path
import struct
import zlib

try:
    from scripts import asset_inputs, asset_directory_codec as index_codec
    from scripts import navigation_variant_codec as codec, texture_build
    from scripts.model_character_alpha import checked_spans
except ModuleNotFoundError:
    import asset_inputs
    import asset_directory_codec as index_codec
    import navigation_variant_codec as codec
    import texture_build
    from model_character_alpha import checked_spans

DIRECTORY = Path('graph-variants')
BANK = 0x19
ENTRIES = (26, 38)
# The route family's navigation consumers; func_15085B70 is the header reader.
# func_150891E8 and func_150896EC are pinned because, with func_15085DF8, they
# are the only functions that take the address of D_80087290, the halfword
# stored directly before D_80087294.
CODE_SPANS = ((0x1502AC88, 636, '24f02469c9605e212ed65a4c75b216d50ef8577e'),
              (0x1502B5C8, 244, '9c411ce6bf78e69583215fa8484bfd0f137edc72'),
              (0x15085B70, 120, '83c1be07442824609b2ec549d16fec9431e551e9'),
              (0x15085BE8, 448, '058c1c93e9c9dfb151f404bb64f05b174f444574'),
              (0x15085DF8, 672, '1063907ca86203a445bbc8d76f0880ee885d16f4'),
              (0x15086098, 716, 'f646bbf58e968acdf86cad35cfa983d84c05b4ba'),
              (0x15086364, 2156, '402c0aaef5970cea35f9bc0124eac4d475be88b6'),
              (0x15086D48, 76, 'c67431410646c4fb8cd54ecec6d39f46dfbf56e9'),
              (0x15088A08, 848, 'd84d374ddda6e8dfc76ca2f4835b9e90c04e4dae'),
              (0x150891E8, 1284, 'fbd4286b5706485d2379793b97d41fa4441cf19b'),
              (0x150896EC, 1220, '668937bb99df4b5056747ac533e8f6ee8010712c'),
              (0x1508B2A8, 336, 'd526c4c8169fa772f02d4b39b563dc5f90ad18cf'))
D_80087290 = 0x80087290
D_80087294 = 0x80087294
# The two `sh` stores of func_15085B70: the only direct accesses.
HEADER_STORES = ((0x15085B9C, 0x29), (0x15085BC4, 0x29))
# Every `addiu reg, reg, %lo(D_80087290)` and the end of its pinned function.
HEADER_POINTERS = ((0x15085F34, 0x15085DF8 + 672), (0x15089234, 0x150891E8 + 1284),
                   (0x15089790, 0x150896EC + 1220))
ADDRESS_OPS = (0x08, 0x09, 0x0D)
INTEGER_STORES = (0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x38, 0x3C, 0x3F)
BRANCHES = (0x01, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17)


def after_upper(words, at, register):
    """True when `lui register, 0x8008` is among the 16 instructions before `at`."""
    return any(word >> 16 == 0x3C00 | register and word & 0xFFFF == D_80087294 >> 16
               for word in words[max(0, at - 16):at])


def verify_header_global(code, base):
    """Fail unless D_80087294 is written by func_15085B70 and read by nothing.

    Two routes to the global are checked over the whole GAME code:

    * a direct access: `lui r, 0x8008` followed by any load, store or address
      formation whose low half is 0x7291..0x7297. Only the two `sh` stores of
      func_15085B70 may exist;
    * a pointer to the preceding halfword D_80087290 used with an offset: only
      the three reviewed `addiu` formations may exist, and from each formation
      to the end of its function the register may be used for nothing but
      `lh x, 0(reg)`. It may not be the base of any other access, an operand
      of an arithmetic, logical, shift or branch instruction, or stored, and
      no branch may return to code before the formation.
    """
    error = ValueError('D_80087294 is no longer a write-only navigation header copy')
    words = struct.unpack(f'>{len(code) // 4}I', code[:len(code) // 4 * 4])
    low = D_80087290 & 0xFFFF
    direct, pointers = [], []
    for at, word in enumerate(words):
        operation, register, value = word >> 26, word >> 21 & 31, word & 0xFFFF
        if not (operation in ADDRESS_OPS or operation >= 0x20) or not low <= value < low + 8:
            continue
        if not after_upper(words, at, register):
            continue
        if value > low:
            direct.append((base + 4 * at, operation))
        elif operation in ADDRESS_OPS:
            pointers.append(base + 4 * at)
    if tuple(direct) != HEADER_STORES or tuple(pointers) != tuple(site for site, _ in HEADER_POINTERS):
        raise error
    for site, end in HEADER_POINTERS:
        first = (site - base) // 4
        pointer = words[first] >> 16 & 31
        for at in range(first + 1, (end - base) // 4):
            word = words[at]
            operation, source, target, value = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 0xFFFF
            if operation >= 0x20 and source == pointer:
                if (operation, value) != (0x21, 0):
                    raise error
            elif operation in INTEGER_STORES and target == pointer:
                raise error
            elif 0x08 <= operation <= 0x0E and source == pointer:
                raise error
            elif operation == 0 and word and pointer in (source, target):
                raise error
            elif operation in (0x04, 0x05, 0x14, 0x15) and pointer in (source, target):
                raise error
            elif operation in BRANCHES and source == pointer:
                raise error
            branch = operation in BRANCHES or operation == 0x11 and source == 8
            if branch and at + 1 + value - (0x10000 if value & 0x8000 else 0) <= first:
                raise error
            if operation == 0x02 and (word & 0x03FFFFFF) << 2 <= (site & 0x0FFFFFFF):
                raise error


def verify_consumers(code, base):
    """Check the consumer spans and that D_80087294 still has no reader."""
    spans = checked_spans(code, base, CODE_SPANS)
    verify_header_global(code, base)
    return spans


def sha(data):
    return hashlib.sha256(data).hexdigest()


def compress(data: bytes) -> bytes:
    compressor = zlib.compressobj(level=6, wbits=-15)
    return struct.pack('>I', len(data)) + compressor.compress(data) + compressor.flush()


def unpack(blob: bytes) -> bytes:
    if len(blob) < 5:
        raise ValueError('truncated navigation graph stream')
    size = struct.unpack_from('>I', blob)[0]
    if not 24 <= size <= 4 + 255 * 16 + 4 or size % 8:
        raise ValueError('invalid navigation graph decoded size')
    decoder = zlib.decompressobj(wbits=-15)
    try:
        data = decoder.decompress(blob[4:], size + 1)
    except zlib.error as error:
        raise ValueError('invalid navigation graph compressed stream') from error
    if (len(data) != size or not decoder.eof or decoder.unused_data
            or decoder.unconsumed_tail):
        raise ValueError('navigation graph stream has an invalid extent')
    return data


def reviewed(backing: bytes, parent: dict) -> tuple[dict, dict]:
    if (parent.get('bank') != BANK or len(backing) != parent['rom_end'] - parent['rom_start']
            or sha(backing) != parent['original_sha256'] or len(backing) < 8):
        raise ValueError('navigation variant backing differs from reviewed bank')
    size = struct.unpack_from('>I', backing)[0]
    if not 8 <= size <= len(backing) or size % 8:
        raise ValueError('invalid navigation bank index extent')
    rows = index_codec.decode(backing[:size])['entries']
    graphs, entries = {}, []
    for entry in ENTRIES:
        if entry >= len(rows) or rows[entry]['flags'] != 1:
            raise ValueError('navigation variant entry is not a compressed graph')
        offset, stored = rows[entry]['relative_offset'], rows[entry]['stored_size']
        if offset + stored > len(backing):
            raise ValueError('navigation variant exceeds the bank')
        original = backing[offset:offset + stored]
        decoded = unpack(original)
        record = codec.decode(decoded)
        if compress(codec.encode(record)) != original:
            raise ValueError('navigation variant does not reproduce original compression')
        graphs[str(entry)] = record
        entries.append({'entry': entry, 'offset': offset, 'stored_size': stored,
                        'decoded_size': len(decoded), 'node_count': len(record['nodes']),
                        'sha256': sha(original)})
    manifest = {'schema_version': 1, 'format': codec.FORMAT, 'bank': BANK,
                'rom_start': parent['rom_start'], 'rom_end': parent['rom_end'],
                'entries': entries,
                'consumers': [{'start': a, 'size': n, 'sha1': h} for a, n, h in CODE_SPANS]}
    return manifest, graphs


def ensure_inputs(directory: Path, parent: dict, backing: bytes) -> None:
    manifest, source = reviewed(backing, parent)
    if not (directory / DIRECTORY).exists():
        texture_build.publish_inputs(directory / DIRECTORY, {
            'manifest.json': (json.dumps(manifest, indent=2) + '\n').encode(),
            'graphs.json': (json.dumps(source, indent=2) + '\n').encode()})


def input_hashes(directory: Path, parent: dict, backing: bytes) -> dict:
    manifest, _ = reviewed(backing, parent)
    hashes = asset_inputs.manifest_hashes(directory / DIRECTORY, manifest,
                                          ('manifest.json', 'graphs.json'), 'navigation variants')
    return {(DIRECTORY / name).as_posix(): digest for name, digest in hashes.items()}


def encoded(directory: Path, parent: dict, backing: bytes) -> list[tuple[int, bytes]]:
    manifest, _ = reviewed(backing, parent)
    source = json.loads((directory / DIRECTORY / 'graphs.json').read_text())
    if type(source) is not dict or set(source) != {str(entry) for entry in ENTRIES}:
        raise ValueError('navigation variant source entry set changed')
    spans = []
    for entry in manifest['entries']:
        record = source[str(entry['entry'])]
        decoded = codec.encode(record)
        fresh = compress(decoded)
        if (len(record['nodes']) != entry['node_count'] or len(decoded) != entry['decoded_size']
                or len(fresh) != entry['stored_size'] or sha(fresh) != entry['sha256']):
            raise ValueError('navigation variants no longer reproduce reviewed storage')
        spans.append((entry['offset'], fresh))
    return spans
