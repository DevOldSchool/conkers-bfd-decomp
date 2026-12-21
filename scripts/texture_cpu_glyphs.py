"""Complete glyph images in the native text-icon selector's own frame domain.

`0x150417AC` maps the control bytes 0xA8..0xBB to one literal twelve-byte
descriptor and to a frame index kept in s1: a constant zero, a masked or a
modulo-reduced phase of the free-running halfword at `0x800CBD4E`. It passes
both to `0x15094F70`. `0x15095060` then reads `frame_array[frame]` and never
compares the frame with the descriptor's count byte; `0x150950D4` uses that
byte only to gate a pixel-frame offset which this caller supplies as zero.

The frame domain is therefore decoded from the selector's instructions, not
taken from the count byte. That admits the nine descriptors whose count is
zero (frame 0) and the fourth word of the four arrays selected with `& 3`
although their count is three. Storage checks are those of the CPU descriptor
family. These are complete storage contracts; no runtime activation is claimed.
"""
from __future__ import annotations

import hashlib
import struct
from pathlib import Path

try:
    from scripts import hud_assets as h, texture_cpu_descriptors as cpu
except ModuleNotFoundError:
    import hud_assets as h
    import texture_cpu_descriptors as cpu


SELECTOR = 0x150417AC
CONSUMERS = (
    (SELECTOR, 4392, 'a778546ac55048b14f49c93aa0016b5771218e39'),
    (0x15094F70, 120, 'feaf43a9d43b1baf9c70caf21784a0a4a3cd8a28'),
    (0x15095060, 116, '29ae9b967b84e38fc29b3ae88ecfc3d3bed7ed83'),
    (0x150950D4, 1384, 'd8a2113e6fa9599a3110d2f404dadee24165ef7a'),
    (0x1510D0EC, 648, '47b67aab9ed8a4eb1706ced5424981ff21373aba'),
    # Advances the phase halfword by (frame delta << 6) every update.
    (0x151749F8, 172, '8749405317b70ff18a55471aad596dcfd5a57404'),
)
JUMP_TABLE = 0x80098B14
JUMP_COUNT = 27
JUMP_SHA1 = 'bb82701baa65290c194dbfd69518d35c414cecca'
FIRST_CONTROL = 0xA1  # 0x15041C10: addiu t7, t6, -0xA1; sltiu at, t7, 0x1B
GLYPH_CONTROLS = tuple(range(0xA8, 0xBC))
JOIN = 0x15041E9C
PHASE = 0x800CBD4E
# Fixed instructions outside the switch arms: s7 = &phase, a2 = s1 << 8,
# a1 = s2, jal 0x15094F70; and the bounds test in front of the jump table.
FIXED_WORDS = (
    (0x15041958, 0x3C17800D), (0x1504195C, 0x26F7BD4E),
    (0x15041C10, 0x25CFFF5F), (0x15041C14, 0x2DE1001B),
    (0x15041FC0, 0x00113200), (0x15041FD0, 0x02402825), (0x150420E4, 0x0D4253DC),
)
DESCRIPTORS_SHA1 = 'efd08f0c1dfb1caef5482ba6056fc46920b11a29'
FRAMES_SHA1 = '57c197652d246b340a03a8e3868c834b85421206'
SCOPE = 'complete-declared-storage-in-native-frame-domain; no-runtime-activation-claim'


def _signed(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def _descriptor_address(high: int, low: int) -> int:
    # lui s2, hi; addiu s2, s2, lo
    if high >> 16 != 0x3C12 or low >> 16 != 0x2652:
        raise ValueError('glyph selector arm does not load a literal descriptor')
    return (((high & 0xFFFF) << 16) + _signed(low & 0xFFFF)) & 0xFFFFFFFF


def _joins(pc: int, word: int) -> bool:
    # beq zero, zero, JOIN
    return word >> 16 == 0x1000 and pc + 4 + (_signed(word & 0xFFFF) << 2) == JOIN


def _shift(word: int) -> tuple[int, int]:
    # sra rd, s1, sa
    if word >> 21 or (word >> 16) & 31 != 17 or word & 63 != 3:
        raise ValueError('glyph selector arm has no phase shift')
    return (word >> 11) & 31, (word >> 6) & 31


def decode_arm(code: bytes, base: int, address: int) -> tuple[int, dict]:
    """Return the descriptor address and exact frame rule of one switch arm."""
    w = struct.unpack('>8I', h.data_slice(code, base, address, address + 32))
    if w[3] == 0x00008825 and _joins(address + 8, w[2]):  # or s1, zero, zero
        return _descriptor_address(w[0], w[1]), {'kind': 'constant', 'frames': [0]}
    if w[0] != 0x96F10000:  # lhu s1, 0(s7)
        raise ValueError('glyph selector arm reads no reviewed frame source')
    if _joins(address + 16, w[4]):
        register, shift = _shift(w[3])
        mask = w[5] & 0xFFFF
        # andi s1, rd, mask
        if (w[5] >> 26 != 12 or (w[5] >> 21) & 31 != register or (w[5] >> 16) & 31 != 17
                or mask & (mask + 1) or not 0 < mask < 16):
            raise ValueError('glyph selector arm has no reviewed phase mask')
        return _descriptor_address(w[1], w[2]), {
            'kind': 'phase-mask', 'shift': shift, 'mask': mask, 'frames': list(range(mask + 1))}
    register, shift = _shift(w[3])
    modulus = w[1] & 0xFFFF
    # addiu at, zero, n; div zero, rd, at; mfhi s1; fall through to JOIN.
    if (w[1] >> 16 != 0x2401 or not 0 < modulus < 0x8000
            or w[4] != (register << 21 | 1 << 16 | 0x1A) or w[5] != 0x00008810
            or w[7] or address + 32 != JOIN):
        raise ValueError('glyph selector arm has no reviewed phase modulus')
    return _descriptor_address(w[2], w[6]), {
        'kind': 'phase-modulo', 'shift': shift, 'modulus': modulus,
        'frames': list(range(modulus))}


def verified_glyphs(code: bytes, code_base: int, data: bytes, data_base: int):
    for address, size, digest in CONSUMERS:
        raw = h.data_slice(code, code_base, address, address + size)
        if hashlib.sha1(raw).hexdigest() != digest:
            raise ValueError(f'glyph texture consumer changed: 0x{address:08X}')
    for address, expected in FIXED_WORDS:
        if struct.unpack('>I', h.data_slice(code, code_base, address, address + 4))[0] != expected:
            raise ValueError(f'glyph selector instruction changed: 0x{address:08X}')
    if h.data_slice(data, data_base, cpu.SIZE_TABLE, cpu.SIZE_TABLE + 16) != cpu.SIZE_BYTES:
        raise ValueError('glyph transfer-size tables changed')
    table = h.data_slice(data, data_base, JUMP_TABLE, JUMP_TABLE + JUMP_COUNT * 4)
    if hashlib.sha1(table).hexdigest() != JUMP_SHA1:
        raise ValueError('glyph selector jump table changed')
    arms = struct.unpack(f'>{JUMP_COUNT}I', table)
    records, descriptor_bytes, frame_bytes = [], [], []
    for control in GLYPH_CONTROLS:
        arm = arms[control - FIRST_CONTROL]
        if not SELECTOR <= arm < JOIN:
            raise ValueError('glyph selector arm lies outside the reviewed switch')
        address, rule = decode_arm(code, code_base, arm)
        raw = h.data_slice(data, data_base, address, address + 12)
        pointer, count, flags, width, height, fmt, size = struct.unpack('>IBBHHBB', raw)
        if pointer >= 0x80000000:
            # 0x15095060: D_800D2C90.data = ((u32 *)data)[frame >> 8].
            words = h.data_slice(data, data_base, pointer, pointer + 4 * len(rule['frames']))
            resources = list(struct.unpack(f'>{len(rule["frames"])}I', words))
        elif 0 < pointer < 0x10000000:
            # 0x15095060 takes a small word as the resource for every frame.
            words, resources = b'', [pointer] * len(rule['frames'])
        else:
            raise ValueError('glyph descriptor has no resource source')
        if any(not 0 < resource < 0x10000000 for resource in resources):
            raise ValueError('glyph frame word is not a flat resource ID')
        descriptor_bytes.append(raw)
        frame_bytes.append(words)
        records.append({'control_byte': control, 'arm': f'0x{arm:08X}',
                        'address': f'0x{address:08X}', 'sha1': hashlib.sha1(raw).hexdigest(),
                        'pointer': pointer, 'count': count, 'flags': flags,
                        'width': width, 'height': height, 'format': fmt, 'size': size,
                        'frame_rule': rule, 'resources': resources,
                        'frame_sha1': hashlib.sha1(words).hexdigest()})
    if hashlib.sha1(b''.join(descriptor_bytes)).hexdigest() != DESCRIPTORS_SHA1:
        raise ValueError('glyph descriptors changed')
    if hashlib.sha1(b''.join(frame_bytes)).hexdigest() != FRAMES_SHA1:
        raise ValueError('glyph frame words changed')
    return records


def storage_contract(record: dict, payload: bytes) -> dict | None:
    """The count byte bounds nothing on this route; every other field must hold."""
    if record['flags']:
        return None
    return cpu.storage_contract(dict(record, count=1), payload)


def load(root: Path, rom: bytes, entries, excluded_ids=()) -> dict[int, dict]:
    _, layout = h.resolve_rom('us', root / 'roms/baserom.us.z64')
    if hashlib.sha1(rom).hexdigest() not in layout['normalized_sha1']:
        raise ValueError('glyph texture reference ROM changed')
    game = h.parse_game_archive(rom[layout['game_start']:layout['game_end']])
    records = verified_glyphs(game.code, layout['game_vram'], game.data, layout['game_data_vram'])
    payloads, excluded, result = {e.index: e.data for e in entries}, set(excluded_ids), {}
    consumers = {f'func_{address:08X}': digest for address, _, digest in CONSUMERS}
    for record in records:
        for frame, resource in zip(record['frame_rule']['frames'], record['resources']):
            if resource in excluded or resource in result or resource not in payloads:
                continue
            payload = payloads[resource]
            contract = storage_contract(record, payload)
            if contract is None or not cpu.reversible(contract, payload):
                continue
            result[resource] = dict(contract, family='cpu-glyph-selector', consumer={
                'descriptor': record, 'selected_frame': frame,
                'frame_beyond_count_byte': frame >= record['count'],
                'phase_address': f'0x{PHASE:08X}', 'jump_table_sha1': JUMP_SHA1,
                'descriptors_sha1': DESCRIPTORS_SHA1, 'frame_words_sha1': FRAMES_SHA1,
                'size_table_bytes': cpu.SIZE_BYTES.hex(), 'native_consumers': consumers,
                'pixel_offset': 0, 'tmem_origin': 0, 'dxt': 0, 'scope': SCOPE})
    return result
