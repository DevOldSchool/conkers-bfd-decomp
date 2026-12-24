#!/usr/bin/env python3
"""Generate splat full-disassembly targets and prove their linked CPU-code bytes."""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess

from build_jobs import job_count
import extract_game_code
import debugger_layout
import normalize_asm
import rom_span

ROOT = Path(__file__).resolve().parent.parent
OVERLAYS = ('main', 'game', 'debugger')

# Addresses the US link gives a symbol, besides the main image itself: libultra's
# absolute boot parameters (leoBootID, and osTvType up to the 0x40-byte
# osAppNMIBuffer; lib/ultralib/src/os/parameters.s), and the main, GAME and
# debugger execution windows (a marker may lie one past the end of the code).
LINKED_WINDOWS = ((0x800001A0, 0x800001A4), (0x80000300, 0x8000035C),
                  (0x10000000, 0x10100000), (0x15000000, 0x15200000), (0x16000000, 0x16100000))
RDRAM_END = 0x80800000
OPERAND_ROW = re.compile(
    r'^(?P<head>[ \t]*/\*[ \t]+[0-9A-Fa-f]+[ \t]+[0-9A-Fa-f]{8}[ \t]+(?P<word>[0-9A-Fa-f]{8})[ \t]*\*/'
    r'[^\n%]*)%(?P<half>hi|lo)\(D_(?P<address>[0-9A-F]{8})\)(?P<tail>[^\n]*)$', re.M)


def origin(overlay: str) -> int:
    if overlay == 'debugger':
        return debugger_layout.load(ROOT)['origin']
    return {'main': 0x80000000, 'game': 0x15000000}[overlay]


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def config_document(specs: list[dict], directory: Path, binary: Path, sha1: str) -> dict:
    """Use reviewed range ownership; all outputs stay in the report directory."""
    overlay = specs[0]['overlay']
    relative = directory.relative_to(ROOT).as_posix()
    options = {
        'basename': overlay, 'base_path': os.path.relpath(ROOT, directory.parent),
        'target_path': binary.relative_to(ROOT).as_posix(),
        'platform': 'n64', 'compiler': 'IDO',
        'asm_path': relative + '/asm', 'src_path': relative + '/unused-src',
        'asset_path': relative + '/assets', 'build_path': relative + '/objects',
        'ld_script_path': relative + '/splat.ld', 'cache_path': relative + '/splache',
        'undefined_funcs_auto_path': relative + '/undefined_funcs.txt',
        'undefined_syms_auto_path': relative + '/undefined_syms.txt',
        'create_c_files': False, 'make_full_disasm_for_code': True,
        'disassemble_all': True, 'asm_emit_size_directive': True,
        'asm_function_macro': 'glabel', 'asm_data_macro': 'glabel',
        'asm_jtbl_label_macro': 'glabel' if overlay == 'debugger' else 'jlabel', 'mips_abi_float_regs': 'o32',
        'symbol_addrs_path': ['config/symbols/' + ('game-us' if overlay == 'game' else 'us') + '.txt'],
        # Match the canonical US profiles' relocation overrides.
        'reloc_addrs_path': ['config/relocs/' + ('game-us' if overlay == 'game' else 'us') + '.txt'],
    }
    segments = []
    if specs[0]['start']:
        segments.append([0, 'bin', 'prefix'])
    segments.append({
        'name': overlay, 'type': 'code', 'start': specs[0]['start'],
        'vram': origin(overlay) + specs[0]['start'],
        **({'align': 8} if overlay == 'debugger' else {}),
        'subsegments': [[s['start'], 'c' if s['kind'] == 'source' else 'asm', f"{s['start']:06X}"]
                        for s in specs],
    })
    suffix = specs[-1]['end']
    if overlay == 'debugger':
        layout = debugger_layout.load(ROOT)
        if specs[-1]['end'] != layout['code_end'] or binary.stat().st_size < layout['rom_end']:
            raise ValueError('debugger target layout differs from complete reference context')
        # Original data context identifies switch destinations in the independent
        # text disassembly. It is not assembled into the text target objects.
        segments[-1]['subsegments'] += [[part['rom_start'], part['section'][1:], part['name']]
                                        for part in layout['context']]
        suffix = layout['rom_end']
    if suffix < binary.stat().st_size:
        segments.append([suffix, 'bin', 'suffix'])
    segments.append([binary.stat().st_size])
    return {'name': overlay + ' objdiff targets', 'sha1': sha1, 'options': options, 'segments': segments}


def linked_address_ranges(specs: list[dict]) -> list[tuple[int, int]]:
    """Every address range an instruction operand of the US images can relocate to.

    Main's code runs, and is addressed, through its 0x10000000 window, so its
    KSEG0 image starts counting at the end of that code: RSP text, main data and
    BSS, GAME data and BSS, and the heap up to the end of RDRAM.
    """
    code_end = max(s['end'] for s in specs if s['overlay'] == 'main')
    return [*LINKED_WINDOWS, (origin('main') + code_end, RDRAM_END)]


def plain_non_address_operands(assembly: str, ranges: list[tuple[int, int]]) -> str:
    """Keep a code operand plain when the value splat named is no linked address.

    Splat pairs any ``lui`` with a later 16-bit immediate and names the sum, so
    device registers (``D_A4600010``), exception vectors (``D_80000004``) and
    arithmetic such as ``(x + 0x80000000) - 0x4000`` (``D_7FFFC000``) become
    ``%hi``/``%lo`` relocations against invented symbols. No linked object can
    relocate there; the compiled operand is a constant. Such an operand is
    emitted as the immediate of its own original instruction word, which makes
    objdiff compare the number itself. Names inside a linked range, reviewed
    names and symbol-plus-offset operands stay as they are. Only ROM words and
    the link map decide this, never a candidate, and the linked reference is
    still compared with every original byte.
    """
    def row(match):
        address = int(match['address'], 16)
        if any(start <= address < end for start, end in ranges):
            return match[0]
        immediate = int(match['word'], 16) & 0xFFFF
        expected = (address + 0x8000) >> 16 if match['half'] == 'hi' else address
        if immediate != expected & 0xFFFF:
            raise ValueError(f'symbolic operand differs from its original word: D_{match["address"]}')
        if match['half'] == 'lo' and immediate >= 0x8000:
            return f'{match["head"]}-0x{0x10000 - immediate:X}{match["tail"]}'
        return f'{match["head"]}0x{immediate:X}{match["tail"]}'
    return OPERAND_ROW.sub(row, assembly)


def text_extent(data: bytes) -> int:
    """Reject unexpected allocated target sections instead of dropping their bytes."""
    if len(data) < 52 or data[:7] != b'\x7fELF\x01\x02\x01':
        raise ValueError('expected big-endian ELF32 target')
    if struct.unpack_from('>HH', data, 16) != (1, 8):
        raise ValueError('expected relocatable MIPS target')
    shoff = struct.unpack_from('>I', data, 32)[0]
    size, count, names_index = struct.unpack_from('>HHH', data, 46)
    if size != 40 or shoff + size * count > len(data) or names_index >= count:
        raise ValueError('invalid target section table')
    sections = [struct.unpack_from('>10I', data, shoff + i * size) for i in range(count)]
    names_section = sections[names_index]
    names = data[names_section[4]:names_section[4] + names_section[5]]
    extent = None
    for section in sections:
        name = names[section[0]:].split(b'\0', 1)[0]
        if name == b'.text':
            if extent is not None or section[1] != 1 or section[2] & 6 != 6:
                raise ValueError('invalid target text section')
            extent = section[5]
        elif section[2] & 2 and section[5] and name not in (b'.reginfo', b'.MIPS.abiflags'):
            raise ValueError(f'unmapped allocated target section: {name.decode()}')
        if section[1] != 8 and section[4] + section[5] > len(data):
            raise ValueError('truncated target section')
    if extent is None:
        raise ValueError('missing target text section')
    return extent


def reviewed_relocation_symbols(text: str) -> str:
    """Definitions of the address-named symbols a config/relocs file refers to.

    splat lists the unresolved symbols it finds itself. A table that only
    reviewed relocations name, such as one indexed from 1, is not among them.
    The linked target must still equal the ROM.
    """
    rows = [line.split('//', 1)[0] for line in text.splitlines()]
    names = sorted(set(re.findall(r'\bsymbol:(D_[0-9A-F]{8})\b', '\n'.join(rows))))
    return '\n'.join(f'{name} = 0x{name[2:]};' for name in names)


def linker_script(specs: list[dict], objects: list[Path], externals: str) -> str:
    lines = ['SECTIONS {']
    for i, (spec, path) in enumerate(zip(specs, objects, strict=True)):
        address = origin(spec['overlay']) + spec['start']
        lines += [f'.unit{i} 0x{address:X} : SUBALIGN(4) {{ "{path}"(.text) }}',
                  f'ASSERT(SIZEOF(.unit{i}) == {spec["end"] - spec["start"]}, "target extent {spec["key"]}")']
    lines += ['/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.gnu.attributes) *(.comment) }', '}']
    # These are splat's ROM-derived unresolved-address definitions. PROVIDE
    # preserves actual definitions in targets for cross-object relocations.
    for name, address in re.findall(r'(\w+)\s*=\s*(0x[0-9A-Fa-f]+);', externals):
        lines.append(f'PROVIDE({name} = {address});')
    return '\n'.join(lines) + '\n'


def verify_linked_bytes(actual: bytes, expected: bytes, overlay: str) -> dict:
    if actual != expected:
        offset = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
                      min(len(actual), len(expected)))
        raise ValueError(f'{overlay} linked target differs from original bytes at +0x{offset:X} '
                         f'(actual {len(actual)}, expected {len(expected)} bytes)')
    return {'bytes': len(actual), 'sha256': hashlib.sha256(actual).hexdigest(), 'matches_original': True}


def symbol_coverage(original: bytes, symbols: dict) -> dict:
    """Account for native function bytes and independently verified zero gaps."""
    spans = sorted((s['address'], s['address'] + s['size']) for s in symbols.values()
                   if s['size'] and not s['hidden'])
    cursor, total, gaps = 0, 0, []
    for start, end in spans + [(len(original), len(original))]:
        if start < cursor or end < start or end > len(original) or start % 4 or end % 4:
            raise ValueError('overlapping, unaligned or out-of-range target symbols')
        if start > cursor:
            if any(original[cursor:start]):
                raise ValueError(f'nonzero original bytes outside target symbols at +0x{cursor:X}')
            gaps.append({'start': cursor, 'end': start})
        total += end - start
        cursor = end
    return {'report_code_bytes': total, 'excluded_zero_bytes': len(original) - total,
            'excluded_zero_ranges': gaps}


def debugger_target_bytes(specs: list[dict], rom: bytes, digest: str) -> bytes:
    """Keep the complete checked debugger text, including its raw TLB tail."""
    code, base, checked_digest = rom_span.debugger_code(ROOT)
    units = [s for s in specs if s['overlay'] == 'debugger']
    start = debugger_layout.load(ROOT)['rom_start']
    end = start + len(code)
    if (base != origin('debugger') + start or checked_digest != digest
            or rom[start:end] != code):
        raise ValueError('debugger target input differs from the checked ROM image')
    if (not units or units[0]['start'] != start or units[-1]['end'] != end
            or any(s['end'] <= s['start'] for s in units)
            or any(a['end'] != b['start'] for a, b in zip(units, units[1:]))):
        raise ValueError('debugger target plan does not cover the complete checked text interval')
    return code


def debugger_context_objects(directory: Path) -> tuple[list[Path], list[str]]:
    """Assemble original analysis context for reference linking only.

    Context establishes symbols that no longer appear in splat's undefined list.
    It is never copied into candidate objects or counted as another report unit.
    """
    objects, placements = [], []
    for part in debugger_layout.load(ROOT)['context']:
        name, section, start = part['name'], part['section'], part['start']
        size = part['end'] - start
        source = directory / 'asm/data' / (name + section + '.s')
        normalized = directory / (name + '.s')
        obj = directory / (name + '.o')
        normalized.write_text(normalize_asm.normalize(source.read_text()))
        with (directory / (name + '.log')).open('w') as log:
            subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                            '-I', 'include', '-o', str(obj), str(normalized)],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
        output = '.' + name
        placements += [f'{output} 0x{start:X} : SUBALIGN(1) {{ "{obj.relative_to(ROOT)}"({section}) }}',
                       f'ASSERT(SIZEOF({output}) == {size}, "original data context extent")']
        objects.append(obj.relative_to(ROOT))
    return objects, placements


def prepare(specs: list[dict], output: Path) -> tuple[dict, dict]:
    """Fresh split, independent assembly, and whole-overlay link validation."""
    if {s['overlay'] for s in specs} != set(OVERLAYS):
        raise ValueError('target plan must include every US CPU overlay')
    directory = output / 'targets'
    directory.mkdir(parents=True, exist_ok=True)
    rom = ROOT / 'roms/baserom.us.z64'
    rom_bytes = rom.read_bytes()
    profile = json.loads((ROOT / 'config/roms.json').read_text())['profiles']['us']
    if len(rom_bytes) != profile['size_bytes'] or hashlib.sha1(rom_bytes).hexdigest() != profile['sha1']:
        raise ValueError('US ROM checksum/size mismatch')
    game_bytes = extract_game_code.extract_code(rom_bytes, 'us')
    game_sha1 = json.loads((ROOT / 'config/overlays.json').read_text())['overlays']['game']['profiles']['us']['sha1']
    if hashlib.sha1(game_bytes).hexdigest() != game_sha1:
        raise ValueError('decompressed game code checksum mismatch')
    debugger_bytes = debugger_target_bytes(specs, rom_bytes, profile['sha1'])
    game = directory / 'game.code.bin'
    game.write_bytes(game_bytes)
    targets, verification = {}, {}
    address_ranges = linked_address_ranges(specs)
    for overlay, binary, original, origin, digest in (
        ('main', rom, rom_bytes, 0, profile['sha1']),
        ('game', game, game_bytes, 0, game_sha1),
        ('debugger', rom, debugger_bytes, debugger_layout.load(ROOT)['rom_start'], profile['sha1'])
    ):
        units = [s for s in specs if s['overlay'] == overlay]
        dest = directory / overlay
        dest.mkdir(parents=True, exist_ok=True)
        config = directory / f'{overlay}.yaml'
        config.write_text(json.dumps(config_document(units, dest, binary, digest), indent=2) + '\n')
        print(f'objdiff targets: splat full disassembly for {overlay}', flush=True)
        with (dest / 'splat.log').open('w') as log:
            subprocess.run(['splat', 'split', str(config)], cwd=ROOT, stdout=log, stderr=log, check=True)

        def assemble(spec):
            name = f"{spec['start']:06X}"
            source = dest / 'asm' / f'{name}.s'
            normalized = dest / f'{name}.s'
            obj = dest / f'{name}.o'
            # Only GNU-as syntax normalization and plain immediates for values
            # outside the link. Preserve splat's full translation unit, symbols,
            # sizes, padding and every relocation to a linked address.
            normalized.write_text(normalize_asm.normalize(
                plain_non_address_operands(source.read_text(), address_ranges)))
            with (dest / f'{name}.log').open('w') as log:
                subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32',
                                '-I', 'include', '-o', str(obj), str(normalized)],
                               cwd=ROOT, stdout=log, stderr=log, check=True)
            extent = text_extent(obj.read_bytes())
            if extent != spec['end'] - spec['start']:
                raise ValueError(f'{spec["key"]}: splat target extent differs from mapped range')
            return spec['key'], {'path': obj.relative_to(output).as_posix(),
                                  'source': source.relative_to(output).as_posix(),
                                  'sha256': sha256(obj), 'text_bytes': extent}

        with ThreadPoolExecutor(max_workers=job_count()) as pool:
            prepared = dict(pool.map(assemble, units))
        objects = [(output / prepared[s['key']]['path']).relative_to(ROOT) for s in units]
        externals = '\n'.join((dest / name).read_text() for name in ('undefined_funcs.txt', 'undefined_syms.txt'))
        relocations = 'config/relocs/' + ('game-us' if overlay == 'game' else 'us') + '.txt'
        externals += '\n' + reviewed_relocation_symbols((ROOT / relocations).read_text())
        script = dest / 'targets.ld'
        content = linker_script(units, objects, externals)
        context_objects = []
        if overlay == 'debugger':
            layout = debugger_layout.load(ROOT)
            if units[-1]['end'] != layout['code_end'] or len(rom_bytes) < layout['rom_end']:
                raise ValueError('debugger target layout differs from complete reference context')
            context_objects, placements = debugger_context_objects(dest)
            content = content.replace('/DISCARD/', '\n'.join(placements) + '\n/DISCARD/', 1)
        script.write_text(content)
        elf, linked = dest / 'targets.elf', dest / 'targets.bin'
        with (dest / 'link.log').open('w') as log:
            subprocess.run(['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', str(script), '-o', str(elf),
                            *map(str, objects + context_objects)], cwd=ROOT, stdout=log, stderr=log, check=True)
            selected = ['--only-section=.unit*'] if context_objects else []
            subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', *selected, str(elf), str(linked)],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
        verification[overlay] = verify_linked_bytes(linked.read_bytes(),
            original[units[0]['start'] - origin:units[-1]['end'] - origin], overlay)
        if context_objects:
            from elf_sections import sections
            parsed = sections(elf.read_bytes(), 2)
            context_data = parsed['.context_data'][1] + parsed['.context_rodata'][1]
            verification[overlay]['data_context'] = verify_linked_bytes(
                context_data, rom_bytes[layout['code_end']:layout['rom_end']], 'debugger original data context')
        verification[overlay].update({'unit_count': len(units), 'input_sha1': digest,
                                      'config_sha256': sha256(config)})
        targets.update(prepared)
        print(f'objdiff targets: {overlay} linked bytes match ({verification[overlay]["bytes"]} bytes)', flush=True)
    return targets, verification
