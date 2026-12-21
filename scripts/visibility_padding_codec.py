"""Visibility node sets whose rows keep set flags in their skipped padding bytes.

A visibility row is `stride` Huffman-coded flag bytes, `stride` being
align16(ceil(node_count / 8)) (func_150025FC).  func_150A6760 applies one
flag per quadtree node and stops at the last node, so it decodes only the
first ceil(node_count / 8) bytes of a row.  The remaining whole bytes are
walked by the row locator func_150183D0, which discards their values.  Three
US row sets carry non-zero flags in those skipped bytes; this format names
them instead of rejecting them.  Flags in the last applied byte beyond the
node count stay rejected: they are zero in every reviewed stream.
"""
from __future__ import annotations

try:
    from scripts import visibility_codec
except ModuleNotFoundError:
    import visibility_codec

FORMAT = 'conker-visibility-padded-node-sets-v1'
FIELDS = {'format', 'node_count', 'visible_nodes', 'row_padding'}


def dimensions(node_count):
    """Rows, row stride, first skipped flag and flag end of one row."""
    row_count, stride = visibility_codec.bitmap_dimensions(node_count)
    return row_count, stride, (node_count + 7) // 8 * 8, stride * 8


def _sorted_unique(values, low, high):
    return (isinstance(values, list) and all(type(v) is int and low <= v < high for v in values)
            and values == sorted(set(values)))


def _padding(records, row_count, first, end):
    if not isinstance(records, list) or not records:
        raise ValueError('padded visibility bitmap requires at least one row padding record')
    result, previous = {}, -1
    for item in records:
        if not isinstance(item, dict) or set(item) != {'row', 'set_flags'}:
            raise ValueError('unsupported visibility row padding record')
        row, flags = item['row'], item['set_flags']
        if type(row) is not int or not previous < row < row_count:
            raise ValueError('visibility padding rows must be increasing in-range row indices')
        if not flags or not _sorted_unique(flags, first, end):
            raise ValueError('visibility padding flags must be sorted unique skipped-byte flag indices')
        result[row], previous = flags, row
    return result


def encode_bitmap(record, codebook):
    """LSB-first row flags, MSB-first Huffman codes, zero 64-bit alignment."""
    if not isinstance(record, dict) or set(record) != FIELDS or record['format'] != FORMAT:
        raise ValueError('unsupported padded visibility bitmap schema')
    node_count = record['node_count']
    row_count, stride, first, end = dimensions(node_count)
    rows = record['visible_nodes']
    if not isinstance(rows, list) or len(rows) != row_count:
        raise ValueError('visibility rows differ from quadtree leaves')
    padding = _padding(record['row_padding'], row_count, first, end)
    visibility_codec.encode_codebook(codebook)
    codes = codebook['codes']
    output, pending, width = bytearray(), 0, 0
    for index, visible in enumerate(rows):
        if not _sorted_unique(visible, 0, node_count):
            raise ValueError('visibility nodes must be sorted unique in-range indices')
        flags = bytearray(stride)
        for flag in visible + padding.get(index, []):
            flags[flag // 8] |= 1 << (flag % 8)
        for symbol in flags:
            bits = codes[symbol]
            if bits is None:
                raise ValueError('visibility byte has no Huffman symbol')
            pending = (pending << len(bits)) | int(bits, 2)
            width += len(bits)
            while width >= 8:
                width -= 8
                output.append((pending >> width) & 255)
            pending &= (1 << width) - 1
    if width:
        output.append(pending << (8 - width))
    output.extend(bytes((-len(output)) % 8))
    return bytes(output)


def decode_bitmap(data, node_count, codebook):
    row_count, stride, first, _ = dimensions(node_count)
    visibility_codec.encode_codebook(codebook)
    symbols = {bits: symbol for symbol, bits in enumerate(codebook['codes']) if bits is not None}
    prefixes = {bits[:end] for bits in symbols for end in range(1, len(bits))}
    rows, padding, bit = [], [], 0
    for row in range(row_count):
        visible, skipped = [], []
        for byte in range(stride):
            prefix = ''
            while prefix not in symbols:
                if bit >= len(data) * 8:
                    raise ValueError('visibility Huffman stream is truncated')
                prefix += str((data[bit // 8] >> (7 - bit % 8)) & 1)
                bit += 1
                if prefix not in symbols and prefix not in prefixes:
                    raise ValueError('visibility Huffman stream has an absent branch')
            value = symbols[prefix]
            for shift in range(8):
                if value & (1 << shift):
                    flag = byte * 8 + shift
                    if flag < node_count:
                        visible.append(flag)
                    elif flag < first:
                        raise ValueError('visibility bitmap has unexplained unused node bits')
                    else:
                        skipped.append(flag)
        rows.append(visible)
        if skipped:
            padding.append({'row': row, 'set_flags': skipped})
    if not padding:
        raise ValueError('visibility bitmap has no row padding flags; use the node-set format')
    record = {'format': FORMAT, 'node_count': node_count, 'visible_nodes': rows, 'row_padding': padding}
    if encode_bitmap(record, codebook) != data:
        raise ValueError('visibility Huffman stream has unexplained alignment or trailing bytes')
    return record
