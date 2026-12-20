"""Navigation graphs whose header or neighbour bytes fall outside route_codec.

The node record is the reviewed 16-byte navigation record. Two native facts
that `route_codec.decode_graph` deliberately refuses are named here:

* `global_80087294`: the signed header halfword at offset 2. func_15085B70
  copies it to D_80087294 (0x15085BBC..0x15085BC4); no US code reads that
  global (`navigation_variant_inputs.verify_header_global`), so the name
  states the proved destination and nothing else.
* `{'out_of_range': n}`: a neighbour byte that is neither 255 (absent) nor an
  existing node. The neighbour consumers compare only against 255 and never
  against the node count, so the game would use the byte as a node index past
  the end of this graph. The explicit form keeps it apart from a real link.
"""
from __future__ import annotations

import struct

try:
    from scripts import route_codec
except ModuleNotFoundError:
    import route_codec

FORMAT = 'conker-navigation-graph-variant-v1'
NODE_FIELDS = {'position', 'height_band', 'identifier', 'radius', 'neighbors', 'group', 'trigger'}
integer = route_codec.integer


def neighbor_byte(value, count):
    if value is None:
        return 255
    if type(value) is dict and set(value) == {'out_of_range'}:
        return integer(value['out_of_range'], count, 254, 'out-of-range navigation neighbor')
    return integer(value, 0, count - 1, 'navigation neighbor')


def encode(record: dict) -> bytes:
    if (type(record) is not dict or set(record) != {'format', 'global_80087294', 'nodes'}
            or record['format'] != FORMAT or type(record['nodes']) is not list
            or not 1 <= len(record['nodes']) <= 255):
        raise ValueError('unsupported navigation graph variant schema')
    nodes = record['nodes']
    output = bytearray(struct.pack('>Hh', len(nodes), integer(
        record['global_80087294'], -32768, 32767, 'navigation header halfword')))
    for node in nodes:
        if type(node) is not dict or set(node) != NODE_FIELDS:
            raise ValueError('unsupported navigation node schema')
        neighbors = node['neighbors']
        if type(neighbors) is not list or len(neighbors) != 5:
            raise ValueError('navigation node requires five neighbor slots')
        output.extend(struct.pack(
            '>hhh10B', *route_codec.position(node['position']),
            integer(node['height_band'], 0, 5, 'navigation height band'),
            integer(node['identifier'], 0, 255, 'navigation identifier'),
            integer(node['radius'], 0, 255, 'navigation radius'),
            *(neighbor_byte(value, len(nodes)) for value in neighbors),
            integer(node['group'], 0, 255, 'navigation group'),
            integer(node['trigger'], 0, 255, 'navigation trigger')))
    # Same derived alignment as the reviewed graph format.
    output.extend(bytes(-len(output) % 8))
    return bytes(output)


def decode(data: bytes) -> dict:
    if len(data) < 4:
        raise ValueError('navigation graph header is truncated')
    count, stored = struct.unpack_from('>Hh', data)
    if not 1 <= count <= 255 or len(data) < 4 + count * 16:
        raise ValueError('navigation graph has an invalid node count or extent')
    nodes = []
    for at in range(count):
        values = struct.unpack_from('>hhh10B', data, 4 + at * 16)
        nodes.append({'position': list(values[:3]), 'height_band': values[3],
                      'identifier': values[4], 'radius': values[5],
                      'neighbors': [None if v == 255 else v if v < count else {'out_of_range': v}
                                    for v in values[6:11]],
                      'group': values[11], 'trigger': values[12]})
    record = {'format': FORMAT, 'global_80087294': stored, 'nodes': nodes}
    if encode(record) != data:
        raise ValueError('navigation graph alignment or trailing storage is unexplained')
    return record
