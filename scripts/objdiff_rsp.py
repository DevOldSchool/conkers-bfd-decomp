"""Report candidates for the RSP code inside the main CPU code range.

The main range of the progress report ends at 0x292F0, after 544 bytes of RSP
code. ``build_rsp.py`` assembles those bytes from ``src/rsp`` and the canonical
link takes them from ``librsp.a``. The report disassembles the range as CPU
code, so its target has function symbols and jump relocations that a raw RSP
member lacks. The candidate made here holds the member's own words: symbols
only name offsets, and a jump is written against the address its own word
encodes. Relinking must give back the member's bytes. Nothing is read from the
target except symbol names and extents.
"""
from __future__ import annotations

import json
from pathlib import Path
import re
import subprocess

from elf_sections import sections

ARCHIVE = 'librsp'
TOOL_ARGS = ['-W', '-EB', '-march=vr4300', '-mabi=32']


def member_source(root: Path, member: str) -> str:
    """Return the maintained source that assembles one archive member."""
    config = json.loads((root / 'config/rsp/us.json').read_text())
    payloads = [p for p in config['payloads'] if p['name'] + '.o' == member and p['kind'] == 'code']
    if len(payloads) != 1:
        raise ValueError(f'RSP code member is not reviewed: {member}')
    sources = [s['path'] for s in config['sources'] if s['code'] == payloads[0]['file']]
    if len(sources) != 1:
        raise ValueError(f'RSP code member has no single source: {member}')
    return sources[0]


def member_text(archive: Path, member: str) -> bytes:
    raw = subprocess.check_output(['mips-linux-gnu-ar', 'p', str(archive), member])
    text = sections(raw, 1).get('.text')
    if text is None or not text[1]:
        raise ValueError(f'RSP member has no code: {member}')
    return text[1]


def assembly(payload: bytes, start: int, symbols: dict) -> tuple[str, dict[str, int]]:
    """Write the payload's words with the report's symbol names and jump relocations."""
    if len(payload) % 4 or not payload:
        raise ValueError('RSP payload must be whole instructions')
    opening, closing = {}, {}
    for name, symbol in symbols.items():
        if symbol['hidden'] or not symbol['size']:
            continue
        first, last = symbol['address'], symbol['address'] + symbol['size']
        if first % 4 or last % 4 or last > len(payload) or name != f'func_{start + first:08X}':
            raise ValueError(f'unexpected RSP report symbol: {name}')
        if first in opening or last in closing:
            raise ValueError(f'overlapping RSP report symbol: {name}')
        opening[first] = closing[last] = name
    own = set(opening.values())
    lines = ['.set noat', '.set noreorder', '.section .text, "ax"']
    externals: dict[str, int] = {}
    for offset in range(0, len(payload) + 1, 4):
        if offset in closing:
            lines.append(f'.size {closing[offset]}, . - {closing[offset]}')
        if offset == len(payload):
            break
        if offset in opening:
            lines += [f'.globl {opening[offset]}', f'{opening[offset]}:']
        word = int.from_bytes(payload[offset:offset + 4], 'big')
        if word >> 26 in (2, 3):
            address = (start + offset + 4) & 0xF0000000 | (word & 0x3FFFFFF) << 2
            name = f'func_{address:08X}'
            if name not in own:
                externals[name] = address
            lines.append(f'{"j" if word >> 26 == 2 else "jal"} {name}')
        else:
            lines.append(f'.word 0x{word:08X}')
    return '\n'.join(lines) + '\n', externals


def prepare(archive: Path, member: str, start: int, size: int, symbols: dict,
            directory: Path) -> dict:
    """Write ``base.o`` for one report range and prove it relinks to the member's bytes."""
    text = member_text(archive, member)
    if size > len(text):
        raise ValueError(f'RSP report range exceeds its member: {member}')
    payload = text[:size]
    source, externals = assembly(payload, start, symbols)
    (directory / 'base.s').write_text(source)
    base = directory / 'base.o'
    subprocess.run(['mips-linux-gnu-as', *TOOL_ARGS, '-o', str(base), str(directory / 'base.s')],
                   check=True, capture_output=True)
    script = directory / 'rsp.ld'
    script.write_text(f'SECTIONS {{ .text 0x{start:X} : SUBALIGN(4) {{ *(.text) }}\n'
                      '/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .gnu.attributes) } }\n'
                      + ''.join(f'{name} = 0x{address:X};\n' for name, address in sorted(externals.items())))
    elf = directory / 'rsp.elf'
    subprocess.run(['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', str(script), '-o', str(elf), str(base)],
                   check=True, capture_output=True)
    if sections(elf.read_bytes(), 2)['.text'][1] != payload:
        raise ValueError(f'RSP comparison object does not reproduce its archive member: {member}')
    return {'member_text_bytes': len(text), 'compared_bytes': size,
            'jump_relocations': len(re.findall(r'^(?:j|jal) ', source, re.M)), 'relinks_to_member': True}
