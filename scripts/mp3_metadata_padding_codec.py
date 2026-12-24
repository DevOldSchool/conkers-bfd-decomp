"""Typed uniform fill after terminated ID3v1 text fields.

An ID3v1 record is 128 bytes: a three-byte marker, 125 bytes of data in four
30-byte text fields, one four-byte field and a one-byte genre code
(https://www.loc.gov/preservation/digital/formats/fdd/fdd000107.shtml; the
30-byte title, artist, album and comment are named in
https://en.wikipedia.org/wiki/ID3#ID3v1). A text field has a fixed width, so a
field whose text ends with a NUL before that width still occupies all of it.

This codec owns the remaining bytes of such a field only when they are one
repeated printable character:

``{"kind": "fill", "character": " "}``

Nothing else is a source form. A remainder with two or more distinct byte
values, or with a non-printable byte, is not owned: ``decode`` leaves the field
absent and no source can describe it. There is no text, byte or override form.
The text, its NUL, the marker and the genre stay with ``mp3_metadata_codec``.

No byte values, offsets or lengths are stored. The extent of a fill is derived
from the field table and from the text length in the tag source, so a text
edit moves and resizes the fill that follows it.

``title_remainder`` is a separate, closed rule for the bytes after a title's
terminator (maintainer ruling of 2026-12-24). It has no source of its own: one
shared constant is followed by characters of the typed artist text.
"""
try:
    from scripts import mp3_metadata_codec as tags
except ModuleNotFoundError:
    import mp3_metadata_codec as tags

FORMAT = 'id3v1-field-fill-v1'
RECORD_SIZE = 128
FILL_KEYS = {'kind', 'character'}
# Transcribed from the ROM, not derived: the same 11 characters follow the title's
# terminator in all 151 reviewed tags. INFERENCE from one distinct sample: they look
# like the rest of a tagging tool's command line, an empty /c: switch and the opening
# of an /a: switch whose value is the artist. No tool is identified.
INFERRED_TAGGER_SWITCHES = ' /c:"" /a:"'


def printable(text):
    return type(text) is str and all(32 <= ord(character) < 127 for character in text)


def padded_fields(tag):
    """Return ``[(name, offset, length)]`` for fields with bytes after their NUL.

    ``tag`` is a ``mp3_metadata_codec`` record. It is validated by that codec
    first, so widths and terminator rules have a single definition.
    """
    tags.encode(tag)
    extents = []
    for name, offset, width in tags.FIELDS:
        field = tag['fields'][name]
        used = len(field['text']) + 1
        if field['terminated'] and used < width:
            extents.append((name, offset + used, width - used))
    return extents


def title_remainder(tag):
    """Return ``[(offset_in_tag, bytes)]`` for the bytes after the title's terminator.

    The constant and then the artist text, cut at the width of the title field.
    """
    extents = [(offset, length) for name, offset, length in padded_fields(tag) if name == 'title']
    text = INFERRED_TAGGER_SWITCHES + tag['fields']['artist']['text']
    if any(length > len(text) for _, length in extents):
        raise ValueError('ID3v1 title remainder is longer than the switches and the artist text')
    return [(offset, text[:length].encode('ascii')) for offset, length in extents]


def fill_bytes(fill, length):
    if (type(fill) is not dict or set(fill) != FILL_KEYS
            or type(fill['kind']) is not str or fill['kind'] != 'fill'):
        raise ValueError('ID3v1 field fill must be exactly a fill kind and one character')
    character = fill['character']
    if not printable(character) or len(character) != 1:
        raise ValueError('ID3v1 field fill must be one printable character')
    return character.encode('ascii') * length


def encode(record, tag):
    """Return ``[(offset_in_tag, bytes)]`` for the fields ``record`` names.

    ``record`` may name any subset of the terminated short fields of ``tag``;
    a field it does not name is not produced. Which fields a reviewed source
    must name is pinned by its manifest ranges, not here.
    """
    extents = padded_fields(tag)
    if (type(record) is not dict or set(record) != {'format', 'fields'}
            or type(record['format']) is not str or record['format'] != FORMAT
            or type(record['fields']) is not dict
            or not set(record['fields']) <= {name for name, _, _ in extents}):
        raise ValueError('ID3v1 fill source may name only terminated short fields')
    return [(offset, fill_bytes(record['fields'][name], length))
            for name, offset, length in extents if name in record['fields']]


def decode(data):
    """Decode the uniform fills of one 128-byte record.

    A field is present only when every byte after its terminator is the same
    printable character. Any other remainder is left out, never represented.
    """
    tag = tags.decode(data)
    record = {'format': FORMAT, 'fields': {}}
    for name, offset, length in padded_fields(tag):
        raw = data[offset:offset + length]
        if len(set(raw)) == 1 and 32 <= raw[0] < 127:
            record['fields'][name] = {'kind': 'fill', 'character': chr(raw[0])}
    for offset, fresh in encode(record, tag):
        if data[offset:offset + len(fresh)] != fresh:
            raise ValueError('ID3v1 field fill does not reproduce original fields')
    return record
