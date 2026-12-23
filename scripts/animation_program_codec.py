"""Native bank-0F animation controls with record-granular behavior storage.

The first animation-control codec treats a behavior program as instructions
plus 0..3 alignment bytes.  The native storage is coarser: every program is
zero-filled to a whole number of five-byte instruction records and then to the
four-byte boundary.  This codec derives that fill, reads the event area as the
consecutive sentinel-terminated streams it is made of (whether or not a route
points at each one), and distinguishes an absent behavior map (header word
zero) from a present, empty one.

Everything else is the reviewed native layout of the animation-control and
collision-control families.  Offsets, sentinels, fill and alignment are
derived; no unknown tail, original compressed byte or per-entry recipe is
retained.

Two rarer native facts are optional keys, present only when nonzero so that
each stored form has one typed form:

* ``unconsumed_33`` on a collision record: byte +33, which no native code
  loads (maintainer ruling 2026-12-20, pointer-flow audit in the collision
  and animation-program evidence records),
* ``event_record`` on a route: the record index inside its stream that the
  route's event pointer names, when that is not the stream's first record.

Two more facts are refused unless the caller names them in ``facts``, which the
inputs module does for three reviewed entries (maintainer ruling 2026-12-24):

* ``unlinked_action_table``: one action record stands where an action table
  would, while header words 2 and 3 are zero.  The typed record then carries
  the key ``unlinked_action_table: true``.
* ``unreferenced_program``: one program that no behavior-map record points to.
  It stands in ``programs`` like the others.  The program before it ends with
  the unconditional jump and nonempty fill, which is what separates the two.

Deliberately unsupported, and rejected by both directions:

* a route event pointer that is not on a record of a stream.
"""
from __future__ import annotations

import math
import struct

try:
    from scripts import collision_control_codec as collision_codec
except ModuleNotFoundError:
    import collision_control_codec as collision_codec

FORMAT = 'animation-control-native-v2'

# func_1507BC14 (0x1507BC14): bytes >= 0xF7 are one-byte markers, every other
# opcode owns four parameter bytes.  func_15075400 (0x15075400) scans the same
# grammar when it resolves a marker operand.
MARKER_BASE = 0xF7
INSTRUCTION_SIZE = 5
JUMP_OPCODE = 8         # func_15075DE8 (0x15075DE8): unconditional jump to another program.
ROUTE_SENTINEL = 999
EVENT_SENTINEL = 999.0
ACTION_SIZE = 24
RECORD_FIELDS = ('format', 'routes', 'events', 'actions', 'collisions', 'programs', 'behaviors')
UNLINKED_ACTION_TABLE = 'unlinked_action_table'
UNREFERENCED_PROGRAM = 'unreferenced_program'
COLLISION_SIZE = 40
UNCONSUMED_COLLISION_BYTE = 33


def integer(value, bits):
    if type(value) is not int or not 0 <= value < 1 << bits:
        raise ValueError(f'animation control requires an unsigned {bits}-bit integer')
    return value


def fields(record, names):
    if type(record) is not dict or set(record) != set(names):
        raise ValueError('animation control record has unknown or missing fields')


def sequence(value):
    if type(value) is not list:
        raise ValueError('animation control requires a list')
    return value


def align(data, boundary):
    data.extend(bytes((-len(data)) % boundary))


def program_extent(length):
    """Stored size of a program whose instructions and markers use ``length`` bytes."""
    records = (length + INSTRUCTION_SIZE - 1) // INSTRUCTION_SIZE
    return (records * INSTRUCTION_SIZE + 3) // 4 * 4


def encode_program(out, program):
    start = len(out)
    for instruction in sequence(program):
        if type(instruction) is not dict:
            raise ValueError('behavior instruction requires a typed record')
        if 'marker' in instruction:
            fields(instruction, ('marker',))
            marker = integer(instruction['marker'], 8)
            if marker < MARKER_BASE:
                raise ValueError('behavior marker is below the native threshold')
            out.append(marker)
        else:
            fields(instruction, ('opcode', 'parameters'))
            opcode = integer(instruction['opcode'], 8)
            parameters = sequence(instruction['parameters'])
            if opcode >= MARKER_BASE or len(parameters) != 4:
                raise ValueError('behavior instruction has invalid opcode or parameters')
            out.extend(bytes([opcode] + [integer(v, 8) for v in parameters]))
    length = len(out) - start
    if not length:
        raise ValueError('empty behavior program')
    # A stored tail that is entirely zero cannot be told from the derived fill.
    last = program[-1]
    if 'opcode' in last and not last['opcode'] and not any(last['parameters']):
        raise ValueError('behavior program ends with instructions indistinguishable from native fill')
    out.extend(bytes(program_extent(length) - length))


def encode(record, facts=()):
    """Native bytes of one typed record; rejects anything decode would not return.

    ``facts`` names the reviewed facts of the entry; see the module docstring.
    """
    unlinked = type(record) is dict and UNLINKED_ACTION_TABLE in record
    if unlinked and (UNLINKED_ACTION_TABLE not in facts or record[UNLINKED_ACTION_TABLE] is not True):
        raise ValueError('unlinked animation action table is not a reviewed fact of this entry')
    fields(record, RECORD_FIELDS + ((UNLINKED_ACTION_TABLE,) if unlinked else ()))
    if record['format'] != FORMAT:
        raise ValueError('unsupported animation control format')
    routes, events, actions, collisions, programs = [sequence(record[k]) for k in
        ('routes', 'events', 'actions', 'collisions', 'programs')]
    behaviors = record['behaviors']
    if behaviors is not None:
        sequence(behaviors)
    out = bytearray(16 + (len(routes) + 1) * 8)
    event_offsets = []
    for stream in events:
        event_offsets.append(len(out) - 16)
        for event in sequence(stream):
            fields(event, ('frame', 'opcode', 'argument'))
            frame = event['frame']
            if type(frame) not in (float, int) or not math.isfinite(frame) or not 0 <= frame < 900:
                raise ValueError('animation event frame is outside the native range')
            # func_1506AD30 reads the float at +0, the byte at +7 and the word at +8.
            out.extend(struct.pack('>fII', frame, integer(event['opcode'], 8), integer(event['argument'], 32)))
        out.extend(struct.pack('>fII', EVENT_SENTINEL, 0, 0))
    # Without a header link only the next section bounds the record, so there must be one.
    if unlinked and (len(actions) != 1 or behaviors is None):
        raise ValueError('unlinked animation action table requires one record before a linked section')
    action_offset = len(out) if actions and not unlinked else 0
    for action in actions:
        fields(action, ('selector', 'sound', 'response', 'phases'))
        phases = sequence(action['phases'])
        if len(phases) != 3:
            raise ValueError('animation action requires three native phases')
        out.extend(struct.pack('>B3xIBx', integer(action['selector'], 8),
                               integer(action['sound'], 32), integer(action['response'], 8)))
        for phase in phases:
            fields(phase, ('animation', 'speed_percent', 'flags'))
            out.extend(struct.pack('>HBB', integer(phase['animation'], 16),
                                   integer(phase['speed_percent'], 8), integer(phase['flags'], 8)))
        out.extend(bytes(2))
    collision_offset = 0
    if collisions:
        if behaviors is None:
            raise ValueError('collision records require a behavior map boundary')
        collision_offset = len(out)
        out.extend(encode_collisions(collisions))
    if programs and behaviors is None:
        raise ValueError('behavior programs require a behavior map')
    unreferenced = 0
    program_offsets = []
    for program in programs:
        program_offsets.append(len(out) - 16)
        encode_program(out, program)
    behavior_offset = 0
    if behaviors is not None:
        behavior_offset = len(out)
        used_programs = set()
        for binding in behaviors:
            fields(binding, ('selector', 'program'))
            index = integer(binding['program'], 32)
            if index >= len(programs):
                raise ValueError('behavior program reference is outside the table')
            used_programs.add(index)
            out.extend(struct.pack('>IB3x', program_offsets[index], integer(binding['selector'], 8)))
        out.extend(bytes(8))
        # Only a map pointer locates a program in native storage.
        unreferenced = len(programs) - len(used_programs)
        if unreferenced and (UNREFERENCED_PROGRAM not in facts or unreferenced != 1):
            raise ValueError('unreferenced behavior program')
    for index, route in enumerate(routes):
        if type(route) is not dict or 'event_record' not in route:
            fields(route, ('descriptor', 'duration_index', 'event'))
            position = 0
        else:
            fields(route, ('descriptor', 'duration_index', 'event', 'event_record'))
            position = integer(route['event_record'], 32)
            if not position:
                raise ValueError('animation route event_record is written only when nonzero')
        descriptor = integer(route['descriptor'], 16)
        if descriptor & 1 or descriptor == ROUTE_SENTINEL:
            raise ValueError('animation route descriptor is not an even native segment')
        event = route['event']
        pointer = 0
        if event is None:
            if position:
                raise ValueError('animation route has an event record without a stream')
        else:
            if integer(event, 32) >= len(events):
                raise ValueError('animation event reference is outside the table')
            # The sentinel is a record of the stream too, so it may be named.
            if position > len(events[event]):
                raise ValueError('animation route event record is outside its stream')
            pointer = event_offsets[event] + position * 12
        struct.pack_into('>HHI', out, 16 + index * 8, descriptor,
                         integer(route['duration_index'], 16), pointer)
    struct.pack_into('>HHI', out, 16 + len(routes) * 8, ROUTE_SENTINEL, 0, 0)
    struct.pack_into('>4I', out, 0, behavior_offset, collision_offset,
                     action_offset, len(actions) * ACTION_SIZE if action_offset else 0)
    align(out, 16)
    # The stored bytes alone must separate the program from its neighbour again, and
    # every value must survive the round trip.
    if unreferenced and decode_record(bytes(out), facts) != record:
        raise ValueError('animation entry with an unreferenced program does not round-trip '
                         '(the program cannot be located in its region, or a value is not exact)')
    return bytes(out)


def encode_collisions(collisions):
    plain, unconsumed = [], []
    for original in sequence(collisions):
        if type(original) is not dict:
            raise ValueError('collision response requires a typed record')
        value = 0
        if 'unconsumed_33' in original:
            value = integer(original['unconsumed_33'], 8)
            if not value:
                raise ValueError('collision unconsumed_33 is written only when nonzero')
        plain.append({key: item for key, item in original.items() if key != 'unconsumed_33'})
        unconsumed.append(value)
    out = bytearray(collision_codec.encode(plain))
    for index, value in enumerate(unconsumed):
        out[index * COLLISION_SIZE + UNCONSUMED_COLLISION_BYTE] = value
    return bytes(out)


def decode_collisions(data):
    if not data or len(data) % COLLISION_SIZE:
        raise ValueError('invalid collision response extent')
    plain = bytearray(data)
    values = []
    for start in range(0, len(data), COLLISION_SIZE):
        values.append(plain[start + UNCONSUMED_COLLISION_BYTE])
        plain[start + UNCONSUMED_COLLISION_BYTE] = 0
    records = collision_codec.decode(bytes(plain))
    for record, value in zip(records, values):
        if value:
            record['unconsumed_33'] = value
    return records


def decode_stream(data, cursor, limit):
    stream = []
    while cursor + 12 <= limit:
        frame, opcode, argument = struct.unpack_from('>fII', data, cursor)
        cursor += 12
        if frame == EVENT_SENTINEL:
            if opcode or argument:
                raise ValueError('animation event sentinel has payload')
            return stream, cursor
        if not math.isfinite(frame) or not 0 <= frame < 900 or opcode > 255:
            raise ValueError('animation event fields are outside native limits')
        stream.append({'frame': frame, 'opcode': opcode, 'argument': argument})
    raise ValueError('animation event sentinel is missing')


def decode_actions(data, start, size):
    actions = []
    for at in range(start, start + size, ACTION_SIZE):
        selector, sound, response = struct.unpack_from('>B3xIBx', data, at)
        phases = [{'animation': a, 'speed_percent': b, 'flags': c}
                  for a, b, c in struct.iter_unpack('>HBB', data[at + 10:at + 22])]
        actions.append({'selector': selector, 'sound': sound, 'response': response, 'phases': phases})
    return actions


def decode_program(data, start, end):
    """The one program stored between a map-referenced start and the next one."""
    program = []
    cursor = start
    while cursor < end and any(data[cursor:end]):
        opcode = data[cursor]
        if opcode >= MARKER_BASE:
            program.append({'marker': opcode})
            cursor += 1
        else:
            if cursor + INSTRUCTION_SIZE > end:
                raise ValueError('behavior program has an unexplained instruction tail')
            program.append({'opcode': opcode, 'parameters': list(data[cursor + 1:cursor + 5])})
            cursor += INSTRUCTION_SIZE
    if not program or start + program_extent(cursor - start) != end:
        raise ValueError('behavior program fill differs from the native record rule')
    return program


def decode_program_pair(data, start, end):
    """Two programs in one map-bounded region; the map names only the first.

    The only accepted boundary is the nonempty fill after an unconditional jump,
    and exactly one position may satisfy it with both halves decoding.
    """
    pairs, cursor = [], start
    while cursor < end:
        opcode = data[cursor]
        cursor += 1 if opcode >= MARKER_BASE else INSTRUCTION_SIZE
        split = start + program_extent(cursor - start)
        if opcode != JUMP_OPCODE or not cursor < split < end:
            continue
        try:
            pairs.append((decode_program(data, start, split), decode_program(data, split, end)))
        except ValueError:
            continue
    if len(pairs) != 1:
        raise ValueError('behavior region does not hold exactly one unreferenced program')
    return pairs[0]


def decode(data, facts=()):
    """Typed record of one decoded entry; fails unless it re-encodes to exactly ``data``."""
    record = decode_record(data, facts)
    if encode(record, facts) != data:
        raise ValueError('animation control contains unexplained padding or storage')
    return record


def decode_record(data, facts=()):
    if len(data) < 32 or len(data) % 16:
        raise ValueError('animation control extent is invalid')
    behavior_offset, collision_offset, action_offset, action_size = struct.unpack_from('>4I', data)
    if bool(action_offset) != bool(action_size) or action_size % ACTION_SIZE:
        raise ValueError('animation action table extent is invalid')
    routes, pointers, cursor = [], [], 16
    while cursor + 8 <= len(data):
        descriptor, duration, event = struct.unpack_from('>HHI', data, cursor)
        cursor += 8
        if descriptor == ROUTE_SENTINEL:
            if duration or event:
                raise ValueError('animation route sentinel has payload')
            break
        routes.append({'descriptor': descriptor, 'duration_index': duration})
        pointers.append(event)
    else:
        raise ValueError('animation route sentinel is missing')
    raw_bindings, program_starts = [], []
    if behavior_offset:
        if behavior_offset < cursor or behavior_offset % 4 or behavior_offset + 8 > len(data):
            raise ValueError('behavior map extent is invalid')
        at = behavior_offset
        while at + 8 <= len(data):
            offset, selector = struct.unpack_from('>IB3x', data, at)
            if any(data[at + 5:at + 8]):
                raise ValueError('behavior map alignment bytes are nonzero')
            at += 8
            if not offset:
                if selector:
                    raise ValueError('behavior map sentinel has payload')
                break
            start = offset + 16
            if start < cursor or start >= behavior_offset or start % 4:
                raise ValueError('behavior program offset is invalid')
            raw_bindings.append((selector, start))
        else:
            raise ValueError('behavior map sentinel is missing')
        program_starts = sorted({start for _, start in raw_bindings})
    program_area = program_starts[0] if program_starts else behavior_offset
    for offset in (action_offset, collision_offset):
        if offset and not cursor <= offset < (program_area or len(data)):
            raise ValueError('animation control section offset is invalid')
    after_actions = collision_offset or program_area
    event_limit = action_offset or after_actions or len(data)
    # A reviewed unlinked table is the one record directly before the next linked
    # section; the event streams must then end exactly where it starts.
    unlinked = UNLINKED_ACTION_TABLE in facts and not action_offset and bool(after_actions)
    if unlinked:
        event_limit -= ACTION_SIZE
    # The event area is consecutive streams, each closed by the 999.0 record
    # func_1506AD30 stops at; a route may or may not point at a given stream.
    events, stream_ids = [], {}
    while cursor < event_limit:
        if event_limit == len(data) and len(data) - cursor < 16 and not any(data[cursor:]):
            break
        start = cursor
        stream, cursor = decode_stream(data, cursor, event_limit)
        for position in range(len(stream) + 1):
            stream_ids[start - 16 + position * 12] = (len(events), position)
        events.append(stream)
    for route, pointer in zip(routes, pointers):
        if not pointer:
            route['event'] = None
        elif pointer in stream_ids:
            route['event'], position = stream_ids[pointer]
            if position:
                route['event_record'] = position
        else:
            raise ValueError('animation route event pointer is not a record of an event stream')
    actions = []
    if action_offset:
        if action_offset != cursor or cursor + action_size > (after_actions or len(data)):
            raise ValueError('animation action table is not contiguous')
        actions = decode_actions(data, cursor, action_size)
        cursor += action_size
    elif unlinked:
        if cursor != event_limit:
            raise ValueError('unlinked animation action table does not follow the event streams')
        actions = decode_actions(data, cursor, ACTION_SIZE)
        cursor += ACTION_SIZE
    collisions = []
    if collision_offset:
        if collision_offset != cursor or not program_area or cursor >= program_area:
            raise ValueError('collision table is not contiguous or has no behavior boundary')
        collisions = decode_collisions(data[cursor:program_area])
        cursor = program_area
    programs, program_ids, unreferenced = [], {}, False
    for index, start in enumerate(program_starts):
        if start != cursor:
            raise ValueError('behavior programs have unexplained gaps')
        end = program_starts[index + 1] if index + 1 < len(program_starts) else behavior_offset
        program_ids[start] = len(programs)
        try:
            programs.append(decode_program(data, start, end))
        except ValueError:
            if UNREFERENCED_PROGRAM not in facts or unreferenced:
                raise
            programs.extend(decode_program_pair(data, start, end))
            unreferenced = True
        cursor = end
    behaviors = None
    if behavior_offset:
        if cursor != behavior_offset:
            raise ValueError('behavior map is not contiguous')
        behaviors = [{'selector': selector, 'program': program_ids[start]} for selector, start in raw_bindings]
    record = {'format': FORMAT, 'routes': routes, 'events': events, 'actions': actions,
              'collisions': collisions, 'programs': programs, 'behaviors': behaviors}
    if unlinked:
        record[UNLINKED_ACTION_TABLE] = True
    return record
