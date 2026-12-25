"""Prove the zero tails that no single C object of ours emits.

`objdiff_padding` counts a tail when the unit's own compiled object produces it
at its place. Two kinds of open range fail that and can still be shown to be
toolchain padding. This module proves them at every report run. They count under
labels of their own (maintainer ruling of 2026-12-25), only while the proof holds.

`maintained_assembly`: the piece before the range is data of a maintained
assembly file. The object the GAME link takes holds the zeros, but a `.balign`
directive wrote them, not a compiler. The proof is the linked object itself and
a second assembly: extra words in front of the closing `.balign 16` fill the
whole tail without the section growing, so the file declares nothing there.

`literal_pool_end`: the original source files divide differently from ours, so
our object ends elsewhere and pads differently. What decides is the last thing
before the range: a literal or switch table of the unit. IDO writes a unit's
constants and strings first and the literals and switch tables behind them, and
it never puts an all-zero entry into that pool (`0.0f` comes from register zero). Behind a
pool entry an object therefore holds more pool or zeros the assembler wrote:
alignment in front of an eight-byte entry, or the end padding to 16. The proof
requires

- the piece to be linked from the verified object of a complete C unit, and to
  equal a fresh compile of that unit;
- the piece to end inside the pool: the same source with one more constant
  compiles to the same section with the constant in front of the pool, and
  the piece's last byte lies behind that place;
- the compiled section to hold nothing but alignment between the piece and its
  next reviewed piece, or its own end;
- fewer than 16 zero bytes in a row up to the end of the range, those at the
  end of the piece included.

Both kinds also need every condition on the range itself: shorter than 16
bytes, zero in the ROM, ending on the 16-byte address where the next placement
starts, and no reference to an address inside.

What this cannot show: whether the zeros of a pool end the original object or
stand in front of an eight-byte literal (`0x8009D9EC` does), and that the
original source had a literal where ours has one. An assembly file may have
declared a zero that nothing reads. A piece that ends in a constant or string
stays unproved here, because an unread zero constant could follow it.
"""
from __future__ import annotations

import hashlib
from pathlib import Path
import re
import subprocess

import objdiff_padding as padding
from objdiff_padding import ALIGNMENT, Refused

ASSEMBLY = 'maintained_assembly'
POOL = 'literal_pool_end'
SECTION_LINE = re.compile(r'^[ \t]*\.section[ \t]+(\S+)[ \t]*$|^[ \t]*\.(text|data|rodata)[ \t]*$', re.M)
CLOSING_ALIGN = re.compile(r'^[ \t]*\.balign 16[ \t]*$', re.M)


def pool_start(fresh: bytes, probed: bytes, words: list[int]) -> int:
    """Where the literals and switch tables of a compiled `.rodata` start.

    `probed` is the same unit with the constant `words`, 16 bytes, defined last.
    It lands behind the unit's constants and moves the whole pool by 16.
    """
    before, after = (padding.section_index(data, '.rodata')[2] for data in (fresh, probed))
    marker = b''.join(word.to_bytes(4, 'big') for word in words)
    at = after.find(marker)
    if at < 0 or after[:at] != before[:at] or after[at + len(marker):] != before[at:]:
        raise Refused('one more constant does not leave the section as it was')
    return at


def only_alignment_behind(piece: dict, payload: bytes, end: int) -> None:
    """Require zeros, fewer than 16, up to the next reviewed piece of the section or its end."""
    following = len(payload)
    if piece['section'].startswith('.rodata.'):
        import split_game_rodata
        starts = [item[0] for item in split_game_rodata.LAYOUTS[Path(piece['source']).stem][1] if item[0] >= end]
        following = min(starts, default=following)
    if following - end >= ALIGNMENT or any(payload[end:following]):
        raise Refused('the compiled section holds more than alignment behind the piece')


def ends_in_pool(piece: dict, fresh: bytes, probed: bytes, offset: int, words: list[int]) -> None:
    """Require the piece at `offset` to end in the pool, with alignment alone behind it."""
    end = offset + piece['size']
    only_alignment_behind(piece, padding.section_index(fresh, '.rodata')[2], end)
    # Without a pool the end padding moves like one, so the piece must hold an entry of it.
    payload = padding.section_index(fresh, '.rodata')[2]
    if not any(payload[pool_start(fresh, probed, words):end]):
        raise Refused('the piece before ends in a constant or string, not in the literal pool')


def few_zeros_in_a_row(piece_payload: bytes, size: int) -> None:
    """Require the zeros at the end of the piece and the range together to be fewer than 16."""
    if len(piece_payload) - len(piece_payload.rstrip(b'\0')) + size >= ALIGNMENT:
        raise Refused('the zeros up to the end of the range are more than alignment')


def same_pool_piece(piece: dict, proof: dict, compiled: bytes, probed: bytes, linked: bytes) -> None:
    """Repeat the object side of a recorded `literal_pool_end` proof."""
    section, offset = padding.piece_in_object(piece)
    if ((section, offset) != (proof['section'], proof['piece_offset']) or section != '.rodata'
            or len(padding.section_index(compiled, section)[2]) != proof['section_size']):
        raise Refused('the recorded piece is not the placed one')
    padding.same_placed_piece(compiled, section, offset, piece['size'], linked, piece['section'])
    ends_in_pool(piece, compiled, probed, offset, proof['probe_words'])
    few_zeros_in_a_row(padding.section_index(compiled, section)[2][offset:offset + piece['size']],
                       proof['bytes'])


def prove_pool_end(units: list[dict], index: int, limit: int, image: bytes, base: int, *, output: Path,
                   root: Path, directory: Path, steps: dict) -> dict:
    """The object side of the proof for a range behind a literal or switch table of a C unit."""
    unit, piece = units[index], units[index - 1]
    name = piece.get('source') or ''
    if (not name.startswith('src/done/game/') or name.startswith(padding.DATA_ONLY_DIRECTORY)
            or not piece.get('base_path') or not piece.get('complete')
            or not piece.get('data_completion_verified')):
        raise Refused('the piece before is not linked from a verified C unit')
    section, offset = padding.piece_in_object(piece)
    if section != '.rodata':
        raise Refused('only .rodata holds a literal pool')
    text, source = padding.c_source(piece, root), Path(name)
    stem = directory / f'{source.stem}.{unit["key"]}.pool.o'
    linked = (output / piece['base_path']).read_bytes()
    fresh = padding.compile_unit(source, text, stem, root)
    if fresh is None:
        raise Refused('the unit before does not compile alone')
    if not padding.same_linked_storage(padding.built_object(fresh, source.stem, **steps), linked):
        raise Refused('the fresh compile does not reproduce the linked object')
    padding.same_placed_piece(fresh, section, offset, piece['size'], linked, piece['section'])
    payload = padding.section_index(fresh, section)[2]
    words = padding.probe_words(payload, ALIGNMENT // 4)
    probe = stem.with_suffix('.constant.c')
    probe.write_text(f'{text}\nconst unsigned int conker_padding_constant[{len(words)}] = '
                     f'{{ {", ".join(f"0x{word:08X}" for word in words)} }};\n')
    probed = padding.compile_unit(probe.relative_to(root), probe.read_text(), probe.with_suffix('.o'), root)
    if probed is None:
        raise Refused('the source does not compile with one more constant')
    ends_in_pool(piece, fresh, probed, offset, words)

    few_zeros_in_a_row(image[piece['start'] - base:piece['end'] - base], unit['size'])
    padding.prove_range(piece_start=piece['start'], piece_size=piece['size'], start=unit['start'],
                        end=unit['end'], limit=limit, tail=bytes(unit['size']),
                        rom=image[unit['start'] - base:unit['end'] - base], referenced=set())
    return record(POOL, unit, piece, name, section, offset, stem, fresh, probe.with_suffix('.o'), probed, words,
                  root, len(payload))


def record(group: str, unit: dict, piece: dict, source: str, section: str, offset: int, path: Path,
           compiled: bytes, probe: Path, probed: bytes, words: list[int], root: Path, section_size: int) -> dict:
    """What report validation needs to repeat the object side of the proof."""
    return {'group': group, 'bytes': unit['size'], 'owner': piece['key'], 'owner_source': source,
            'owner_input_selector': piece['input_selector'], 'section': section,
            'piece_offset': offset, 'piece_size': piece['size'], 'section_size': section_size,
            'object': path.relative_to(root).as_posix(), 'object_sha256': hashlib.sha256(compiled).hexdigest(),
            'probe': probe.relative_to(root).as_posix(), 'probe_sha256': hashlib.sha256(probed).hexdigest(),
            'probe_words': words}


def probe_assembly(text: str, section: str, words: list[int]) -> str:
    """The file with extra words in front of the `.balign 16` that closes `section`."""
    found = [(match.start(), match[1] or '.' + match[2]) for match in SECTION_LINE.finditer(text)]
    spans = [(start, following) for (start, name), (following, _) in
             zip(found, found[1:] + [(len(text), '')]) if name == section]
    if len(spans) != 1:
        raise Refused(f'the assembly file does not have one {section} section')
    start, end = spans[0]
    closing = list(CLOSING_ALIGN.finditer(text, start, end))
    if not closing or re.sub(r'/\*.*?\*/', '', text[closing[-1].end():end], flags=re.S).strip():
        raise Refused(f'the {section} section does not end with .balign 16')
    at = closing[-1].start()
    lines = ''.join(f'.word 0x{word:08X}\n' for word in words)
    return text[:at] + lines + text[at:]


def assemble(source: Path, target: Path, root: Path) -> bytes:
    result = subprocess.run(['make', '--silent', 'assemble-maintained', 'PROFILE=us',
                             f'MAINTAINED_SOURCE={source.relative_to(root)}',
                             f'MAINTAINED_OBJECT={target.relative_to(root)}'],
                            cwd=root, capture_output=True, text=True)
    if result.returncode or not target.is_file():
        raise Refused('the assembly file does not assemble')
    return target.read_bytes()


def linked_ranges(root: Path) -> dict[tuple, dict]:
    """The ranges the last GAME data link took from objects, by address and output section."""
    import link_game_data
    return {(item['start'], item['output']): item
            for item in link_game_data.load_manifest(root)['ranges'] if item['provenance'] == 'linked'}


def linked_piece(piece: dict, ranges: dict[tuple, dict]) -> dict:
    """The record of the GAME data link for a placed piece."""
    placed = ranges.get((piece['start'], piece.get('output')))
    if placed is None or any(placed[key] != piece[key] for key in ('sha256', 'size', 'input_selector')):
        raise Refused('the piece before is not a verified range of the linked GAME data')
    return placed


def prove_assembly(units: list[dict], index: int, limit: int, image: bytes, base: int, *,
                   root: Path, directory: Path, ranges: dict) -> dict:
    """The object side of the proof for a range behind maintained assembly data."""
    unit, piece = units[index], units[index - 1]
    source = (root / piece['source']).with_suffix('.s')
    placed = linked_piece(piece, ranges)
    linked = (root / placed['object']).read_bytes()
    if hashlib.sha256(linked).hexdigest() != placed['object_sha256']:
        raise Refused('the linked object changed after the GAME data link')
    name = piece['section']
    path = directory / f'{source.stem}.{unit["key"]}.asm.o'
    fresh = assemble(source, path, root)
    if fresh != linked:
        raise Refused('the assembly file does not reproduce the linked object')
    tail = padding.section_tail(linked, name, 0, piece['size'])
    padding.prove_range(piece_start=piece['start'], piece_size=piece['size'], start=unit['start'],
                        end=unit['end'], limit=limit, tail=tail,
                        rom=image[unit['start'] - base:unit['end'] - base], referenced=set())
    payload = padding.section_index(linked, name)[2]
    words = padding.probe_words(payload, len(tail) // 4)
    probe = directory / f'{source.stem}.{unit["key"]}.probe.s'
    probe.write_text(probe_assembly(source.read_text(), name, words))
    probed = assemble(probe, probe.with_suffix('.o'), root)
    padding.tail_is_free(linked, probed, name, piece['size'], words)
    return record(ASSEMBLY, unit, piece, source.relative_to(root).as_posix(), name, 0, path, fresh,
                  probe.with_suffix('.o'), probed, words, root, len(payload))


def prove(units: list[dict], index: int, limit: int, image: bytes, base: int, *, output: Path,
          root: Path, directory: Path, steps: dict, ranges: dict, referenced: set[int]) -> dict:
    """Prove one range as padding of either kind, or refuse it."""
    unit, piece = units[index], units[index - 1]
    if unit['size'] >= ALIGNMENT:
        raise Refused('the range is not shorter than the alignment')
    hits = [address for address in range(unit['start'], unit['end']) if address in referenced]
    if hits:
        raise Refused(f'address 0x{hits[0]:08X} inside the range is referenced')
    if piece.get('source') and (root / piece['source']).with_suffix('.s').is_file():
        return prove_assembly(units, index, limit, image, base, root=root, directory=directory,
                              ranges=ranges)
    return prove_pool_end(units, index, limit, image, base, output=output, root=root,
                          directory=directory, steps=steps)
