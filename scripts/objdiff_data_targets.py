"""Independent data and rebuilt-asset targets for the published objdiff report."""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor, ProcessPoolExecutor
from functools import partial
import hashlib
import json
import os
from pathlib import Path
import posixpath
import re
import subprocess
import sys

import binary_object
from build_jobs import job_count
import compile_c
import data_boundaries
import diff
from elf_sections import sections
import font_assets
import font_splits
import texture_build
import trim_game_rodata
import model_build
import model_morph_build
import event_build
import script_build
import sprite_build
import visibility_build
import route_build
import animation_control_build
import asset_directory_build
import bank_index_inputs
import model_alignment_build
import direct_model_build
import duplicate_model_build
import unreferenced_normal_model_build
import save_layout_inputs
import camera_tracks_inputs
import morph_target_inputs
import menu_text_inputs
import dialogue_inputs
import scene_header_inputs
import spawn_record_inputs
import character_defaults_inputs
import chapter_scenes_inputs
import actor_sounds_inputs
import backdrop_tile_inputs
import small_storage_build
import navigation_variant_inputs
import audio_bank17_layout
import audio_bank17_layout_build
import model_placement_inputs
import scene_structure_inputs
import scene_layout_inputs
import collision_control_inputs
import animation_program_inputs
import mp3_layout
import animation_bank_build
import scene_volume_build
import scene_field_build
import animation_clips_build
import sequence_build
import mp3_table_build
import mp3_spectral_build
import objdiff_storage
import sound_bank_build
import adpcm_build
import adpcm_layout
import asset_receipts
import linked_aliases
import normalize_asm
import objdiff
import objdiff_targets
import project_state
import rom_span
import rzip_archive
from candidate_tables import Object32

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = ROOT / 'build/us/objdiff-report/data'
# The MP3 encoders read literal decoder tables from a C source outside scripts/.
MP3_DECODER_SOURCE = mp3_table_build.ENCODER_EXTRA_SOURCES
assert MP3_DECODER_SOURCE == mp3_spectral_build.ENCODER_EXTRA_SOURCES
# ``./conker objdiff report --fresh`` sets this: every rebuilt asset is encoded
# again from its editable sources and build receipts are ignored.
FRESH_ENCODE = False


def family_receipts(family: str, module: str, *, extra: tuple[str, ...] = ()):
    """Load one asset family's build receipts; the fresh audit mode ignores them."""
    if FRESH_ENCODE:
        return asset_receipts.empty(family)
    return asset_receipts.load(ROOT, family, module, extra=extra)


def asset_candidate(receipts, name, *, hashes, extent, encode, ranged=False):
    return asset_receipts.candidate(ROOT, receipts, name, hashes=hashes, extent=extent,
                                    encode=encode, fresh=FRESH_ENCODE, ranged=ranged)


def candidate_provenance(provenance, candidate: bytes) -> dict:
    """Record whether a candidate was encoded now or reused from a build receipt."""
    provenance = provenance or asset_receipts.fresh_provenance()
    if provenance.get('candidate_source') not in asset_receipts.CANDIDATE_SOURCES:
        raise ValueError('rebuilt asset candidate has an unknown origin')
    record = {'candidate_source': provenance['candidate_source'],
              'payload_sha256': hashlib.sha256(candidate).hexdigest()}
    if 'receipt' in provenance:
        record['receipt'] = provenance['receipt']
    return record


# Addresses a GAME data relocation can resolve to, besides the GAME code itself:
# RDRAM through KSEG0 (main and GAME data and BSS, the heap) and the main
# executable's and debugger overlay's code aliases.
# GAME data and BSS follow the data image; values from here up are colours and
# flag words in the ROM (0x802008FF, 0x804000FF), not addresses. The same
# range without its KSEG0 bits is the physical address a display list names
# (`gsSPMatrix(0x00089470, ...)`), which sources reach through a `D_89470` symbol.
GAME_RAM_END = 0x80200000
GAME_ADDRESS_RANGES = [(0x80000000, 0x80800000), (0x10000000, 0x10100000), (0x16000000, 0x16100000)]
MAIN_RUNTIME_BIAS = 0x70000000


def target_config(image: dict, directory: Path, binary: Path, code_start: int, code_end: int,
                  *, overlay: str = 'main', origin: int = 0x80000000,
                  code_vram: int | None = None) -> dict:
    relative = directory.relative_to(ROOT).as_posix()
    segments = []
    if code_start:
        segments.append([0, 'bin', 'prefix'])
    context_vram = origin + code_start if code_vram is None else code_vram
    # Main pointers use the established runtime alias. Code reference objects
    # retain their linker addresses; this context only discovers data pointers.
    if overlay == 'main':
        context_vram -= MAIN_RUNTIME_BIAS
    segments.append({'name': 'context', 'type': 'code', 'start': code_start,
                     'vram': context_vram,
                     'subsegments': [[code_start, 'asm', 'context']]})
    data_start = image['vram_start'] - origin
    if code_end < data_start:
        segments.append([code_end, 'bin', 'rsp-code'])
    elif code_end != data_start:
        raise ValueError('data target overlaps its original code context')
    segments += [{'name': overlay + '_data', 'type': 'code', 'start': data_start,
                  'vram': image['vram_start'],
                  'subsegments': [[s['start'] - origin, s.get('input', '.data').split('.')[1],
                                   f"{s['start']:08X}"] for s in image['ranges']]},
                 [binary.stat().st_size]]
    return {'name': 'US ' + overlay + ' initialized data',
            'sha1': hashlib.sha1(binary.read_bytes()).hexdigest(),
            'options': {'basename': overlay + '-data', 'base_path': os.path.relpath(ROOT, directory.parent),
                        'target_path': binary.relative_to(ROOT).as_posix(),
                        'platform': 'n64', 'compiler': 'IDO',
                        'asm_path': relative + '/asm', 'asset_path': relative + '/assets',
                        'src_path': relative + '/unused-src', 'build_path': relative + '/objects',
                        'ld_script_path': relative + '/splat.ld', 'cache_path': relative + '/splache',
                        'undefined_funcs_auto_path': relative + '/undefined_funcs.txt',
                        'undefined_syms_auto_path': relative + '/undefined_syms.txt',
                        'symbol_addrs_path': ['config/symbols/' + ('game-us' if overlay == 'game' else 'us') + '.txt'],
                        # Combined-buffer offsets; never apply these declarations
                        # to standalone code or another overlay.
                        **({'reloc_addrs_path': ['config/relocs/main-data-us.txt']}
                           if overlay == 'main' else {}),
                        'create_c_files': False, 'asm_emit_size_directive': True,
                        'asm_data_macro': 'glabel', 'asm_jtbl_label_macro': 'glabel',
                        'data_string_guesser_level': 0, 'rodata_string_guesser_level': 0},
            'segments': segments}


def target_extent(path: Path, expected_section: str, expected_size: int) -> None:
    parsed = sections(path.read_bytes(), 1)
    for name, (header, _) in parsed.items():
        if name == expected_section:
            if header[1] != 1 or header[5] != expected_size or not header[2] & 2:
                raise ValueError(f'{path}: data extent/type/flags differ from the audited range')
        elif header[2] & 2 and header[5] and name not in ('.reginfo', '.MIPS.abiflags'):
            raise ValueError(f'{path}: unexpected allocated target section {name}')
    if expected_section not in parsed:
        raise ValueError(f'{path}: missing data target section')


def reference_label_names(assembly: str) -> str:
    """Give generated main and GAME data labels their address-only comparison spelling."""
    return re.sub(r'(?<![\w.$])(\.L[0-9A-Fa-f]{8})_(?:main|game)_data\b', r'\1', assembly)


# Reviewed GAME data words that have the value of an address without being one.
# The offsets are those of the reference's combined code and data buffer. Splat
# does not read this file; `reviewed_plain_words` does, and the functions after
# it check its entries against the ROM, the reference and the linked objects.
GAME_PLAIN_WORDS = ROOT / 'config/relocs/game-data-us.txt'


PLAIN_WORD = re.compile(r'rom:0x([0-9A-Fa-f]+)[ \t]+vram:0x([0-9A-Fa-f]{8})[ \t]+value:0x([0-9A-Fa-f]{8})'
                        r'[ \t]+reloc:MIPS_NONE[ \t]+symbol:([A-Za-z_.$][\w.$]*)[ \t]*')


def reviewed_plain_words(path: Path) -> dict[int, tuple[int, int, str]]:
    """Reviewed data words that are numbers: buffer offset -> (address, value, name).

    Such a word has the value of an address without being one: a byte 0x15
    followed by three zero bytes reads as the first GAME function. Every word
    is listed by itself, with its address and its value; there is no pattern.
    A row listed here is written as its number, whatever name splat or the
    namers would give it. `check_plain_words`, `plain_word_rows` and
    `plain_pointer_conflicts` refuse an entry that the ROM, the reference or
    the linked object contradicts. The file must exist: without it the
    reference would silently go back to the names.
    """
    result = {}
    for line in path.read_text().splitlines():
        if not line.strip() or line.lstrip().startswith('//'):
            continue
        match = PLAIN_WORD.fullmatch(line)
        if match is None:
            raise ValueError('malformed reviewed plain word: ' + line.strip())
        offset = int(match[1], 16)
        if offset in result:
            raise ValueError(f'reviewed plain word listed twice: rom:0x{offset:X}')
        result[offset] = (int(match[2], 16), int(match[3], 16), match[4])
    return result


def check_plain_words(entries: dict[int, tuple[int, int, str]], payload: bytes, origin: int) -> None:
    """Refuse an entry whose buffer offset, address and ROM word disagree with what it states."""
    for offset, (address, value, _) in entries.items():
        if offset % 4 or offset + 4 > len(payload) or origin + offset != address:
            raise ValueError(f'reviewed plain word rom:0x{offset:X} is not at 0x{address:08X}')
        if int.from_bytes(payload[offset:offset + 4], 'big') != value:
            raise ValueError(f'reviewed plain word at 0x{address:08X} does not hold 0x{value:08X}')


def plain_word_rows(assembly: str, entries: dict[int, tuple[int, int, str]]) -> set[int]:
    """Buffer offsets of the entries whose row this reference file holds.

    ``assembly`` is the reference file as it would stand without the list.
    The row must be the one that was named there: same offset, address and
    value in its comment, and the entry's symbol as its operand. An entry
    whose row stays a number, or carries another name, is refused: it would
    change nothing, or it was reviewed against a different reference.
    """
    found = set()
    for offset, (address, value, symbol) in entries.items():
        rows = re.findall(r'/\*\s+%X\s+%08X\s+%08X\s*\*/\s*\.word\s+(\S+)' % (offset, address, value), assembly)
        if not rows:
            continue
        if len(rows) != 1 or rows[0] != symbol:
            raise ValueError(f'reviewed plain word at 0x{address:08X} is not the row `.word {symbol}`')
        found.add(offset)
    return found


def plain_pointer_conflicts(entries: dict[int, tuple[int, int, str]], start: int, size: int,
                            relocated: set[int]) -> list[int]:
    """Addresses of reviewed plain words that the linked object relocates.

    ``relocated`` holds the offsets of the relocated words of the object's
    section placed at ``start``. A word the source initialises with an address
    is a real pointer, whatever the list says.
    """
    return sorted(address for address, _, _ in entries.values()
                  if start <= address < start + size and address - start in relocated)


def plain_non_address_words(assembly: str, ranges: list[tuple[int, int]],
                            plain: frozenset[int] = frozenset()) -> str:
    """Keep a data word plain when its ROM value is no linked address.

    Splat names a word as a symbol whenever any known symbol has that value,
    including low integers (`D_88C` for sprite id 0x88C) and flag words
    (`D_A0000000`). A relocation can only resolve to an address inside a
    linked image, so a symbolic row whose original word lies outside every
    such range is emitted as that word, and so is a row whose buffer offset is
    in ``plain`` (see `reviewed_plain_words`). The rows are independent ROM
    bytes; the linked reference image is still compared with the ROM.
    """
    pattern = re.compile(r'^(\s*/\*\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/\s*\.word\s+)'
                         r'[A-Za-z_.$][\w.$]*(?:\s*[+-]\s*0x[0-9A-Fa-f]+)?[ \t]*$', re.M)

    def row(match):
        value = int(match[3], 16)
        if (int(match[2], 16) not in plain
                and any(start <= value < end for start, end in ranges)):
            return match[0]
        return f'{match[1]}0x{match[3].upper()}'
    return pattern.sub(row, assembly)


def reviewed_pointer_names(root: Path, overlay: str, start: int, end: int, *,
                           functions: bool = False) -> dict[int, str]:
    """Invert the overlay's reviewed map for exact pointer destinations."""
    reviewed = linked_aliases.reviewed_names(root, overlay)
    names = {}
    for name, address in reviewed.addresses.items():
        if not start <= address < end or (name in reviewed.functions) != functions:
            continue
        if address in names:
            raise ValueError(f'conflicting {overlay} pointer names at 0x{address:08X}')
        names[address] = name
    return names


def named_main_callbacks(assembly: str, names: dict[int, str]) -> str:
    """Keep the callback addresses in main-data-us.txt and use their reviewed runtime names."""
    pattern = re.compile(r'^([ \t]*/\*\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/[ \t]*\.word[ \t]+)'
                         r'D_([0-9A-Fa-f]{8})[ \t]*$', re.M)

    def row(match):
        address = int(match[3], 16)
        if address not in names:
            return match[0]
        if int(match[2], 16) != address:
            raise ValueError(f'main callback D_{address:08X} differs from the original pointer word')
        return match[1] + names[address]
    return pattern.sub(row, assembly)


def named_game_ram_words(assembly: str, start: int, end: int,
                         plain: frozenset[int] = frozenset(), *,
                         names: dict[int, str] | None = None) -> str:
    """Name a plain GAME data or BSS pointer by its exact ROM value.

    Splat can leave a pointer numeric even when the symbol file names its
    destination. Use that name for an exact address, otherwise D_<address>.
    Reviewed numeric words stay plain. `reference_definitions` checks the
    original row against the ROM before the reference is linked and compared.
    """
    names = names or {}
    pattern = re.compile(r'^(\s*/\*\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/\s*\.word\s+)'
                         r'0x([0-9A-Fa-f]{8})[ \t]*$', re.M)

    def row(match):
        value = int(match[3], 16)
        if (int(match[4], 16) != value or not start <= value < end
                or int(match[2], 16) in plain):
            return match[0]
        return match[1] + names.get(value, f'D_{value:08X}')
    return pattern.sub(row, assembly)


def named_game_code_words(assembly: str, start: int, end: int,
                          code_symbols: dict[str, tuple[int, int]],
                          plain: frozenset[int] = frozenset()) -> str:
    """Spell a plain data word inside the GAME code as the function it addresses.

    Splat leaves a callback pointer plain when no symbol starts at its value.
    A word-aligned ROM value in ``[start, end)`` is a code address: it gets the
    name of the registered function that starts there, else ``func_<address>``,
    the name the build's bootstrap symbols give an unregistered entry. A row
    whose buffer offset is in ``plain`` (see `reviewed_plain_words`) stays a
    number.
    """
    names = {address: name for name, (address, _) in code_symbols.items()}
    pattern = re.compile(r'^(\s*/\*\s+([0-9A-Fa-f]+)\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/\s*\.word\s+)'
                         r'0x([0-9A-Fa-f]{8})[ \t]*$', re.M)

    def row(match):
        value = int(match[3], 16)
        if (int(match[4], 16) != value or value % 4 or not start <= value < end
                or int(match[2], 16) in plain):
            return match[0]
        return match[1] + names.get(value, f'func_{value:08X}')
    return pattern.sub(row, assembly)


def registered_game_function_symbols(root: Path, *, code_start: int,
                                     code_size: int) -> dict[str, tuple[int, int]]:
    """Use registered full US spans, never candidate code, for code anchors."""
    functions = project_state.load_json(root / 'progress/functions.json')['functions']
    units = project_state.load_json(root / 'progress/source_units.json')['source_units']
    sizes = project_state.active_function_sizes(functions, units)
    result = {}
    for entry in functions:
        if entry.get('overlay') != 'game' or 'us' not in entry['regions']:
            continue
        name = entry['symbol']
        address = int(entry['regions']['us']['vram'], 0)
        extent = sizes[name]
        if (address % 4 or extent <= 0 or extent % 4
                or not code_start <= address < address + extent <= code_start + code_size):
            raise ValueError('registered function lies outside original code context')
        if name in result and result[name] != (address, extent):
            raise ValueError('conflicting registered function extents')
        result[name] = (address, extent)
    return result


def game_assembly_callbacks(assembly: str, root: Path,
                            code_symbols: dict[str, tuple[int, int]]) -> str:
    """Use bootstrap function IDs for exact callbacks in assembly-owned tables.

    Splat emits the reviewed US name after a rename. Maintained assembly
    continues to link by address. Derive the alias from the inventory and
    symbol map alone, then check the original word before using that ID.
    """
    functions = project_state.load_json(root / 'progress/functions.json')['functions']
    reviewed = linked_aliases.reviewed_names(root, 'game', functions)
    aliases = {}
    for entry in functions:
        identifier = entry['symbol']
        if entry.get('overlay') != 'game' or identifier not in code_symbols:
            continue
        name = entry['regions']['us']['symbol']
        address, _ = code_symbols[identifier]
        if (name in reviewed.functions and reviewed.addresses[name] == address
                and identifier == f'func_{address:08X}' and identifier not in reviewed.refused):
            aliases[name] = identifier

    pattern = re.compile(r'^(\s*/\*\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s+([0-9A-Fa-f]{8})\s*\*/\s*\.word\s+)'
                         r'([A-Za-z_.$][\w.$]*)[ \t]*$', re.M)

    def row(match):
        identifier = aliases.get(match[3])
        if identifier is None:
            return match[0]
        if int(match[2], 16) != code_symbols[identifier][0]:
            raise ValueError(f'GAME callback {match[3]} differs from the original pointer word')
        return match[1] + identifier

    return pattern.sub(row, assembly)


def reference_definitions(assembly: str, rom: bytes, *, origin: int = 0x80000000,
                          code_symbols: dict[str, tuple[int, int]] | None = None) -> dict[str, int]:
    """Resolve symbolic pointer words from original rows, never candidate names.

    Splat may recognize a jump table through main's 0x10000000 execution alias
    without emitting an undefined-address assignment for its local label.
    Bare symbolic words retain their independently checked ROM addresses.
    Function-plus-hex-offset expressions additionally require a registered full
    code span and an original word equal to that anchor plus the bounded offset.
    Never infer an anchor by subtracting a candidate addend. Other expressions
    and unsupported directives remain linker errors.
    """
    result = {}
    code_symbols = code_symbols or {}
    pattern = (r'/\*\s+([0-9A-Fa-f]+)\s+([0-9A-Fa-f]{8})\s+'
               r'([0-9A-Fa-f]{8})\s*\*/\s*\.word\s+([A-Za-z_.$][\w.$]*)'
               r'(?:\s*\+\s*(0x[0-9A-Fa-f]+))?\s*$')
    for offset, address, word, symbol, addend in re.findall(pattern, reference_label_names(assembly), re.M):
        if addend and symbol not in code_symbols:
            continue
        offset, address, value = int(offset, 16), int(address, 16), int(word, 16)
        if address != origin + offset or rom[offset:offset + 4] != bytes.fromhex(word):
            raise ValueError('symbolic data row differs from original ROM')
        if symbol in code_symbols:
            base, extent = code_symbols[symbol]
            displacement = int(addend, 16) if addend else 0
            if (base % 4 or extent <= 0 or extent % 4 or displacement % 4
                    or not 0 <= displacement < extent or base + displacement != value):
                raise ValueError('symbolic pointer differs from registered function extent')
            value = base
        if symbol in result and result[symbol] != value:
            raise ValueError('conflicting original pointer definitions')
        result[symbol] = value
    return result



def declared_data_symbols(path: Path) -> dict[str, tuple[int, int]]:
    """Read explicit payload extents from the canonical splat symbol file."""
    pattern = (r'^([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+);'
               r'[^\n]*?\bsize:(0x[0-9A-Fa-f]+)')
    return {name: (int(address, 16), int(size, 16))
            for name, address, size in re.findall(pattern, path.read_text(), re.M)}


def anonymous_declared_padding(text: str, declared: dict[str, tuple[int, int]]) -> str:
    """Keep verified zero padding as bytes, without inventing a data variable.

    Only an unreferenced pad emitted immediately after a canonical, explicitly
    sized payload qualifies. Unknown gaps, referenced labels and nonzero bytes
    retain their symbols. The complete assembled section still must match ROM.
    """
    block = re.compile(r'^\.globl (?P<name>[\w.$]+)\n(?P=name):\n'
                       r'(?P<body>.*?)^\.size (?P=name), \. - (?P=name)\n', re.M | re.S)
    rows = re.compile(r'/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+'
                      r'(?:([0-9A-Fa-f]+)\s+)?\*/\s+\.(word|short|byte|float|double)\s+(?:0x0+|0(?:\.0)?)')
    previous = None
    edits = []
    for match in block.finditer(text):
        body = match['body']
        if previous is not None and previous['name'] in declared:
            between = text[previous.end():match.start()].strip()
            marker = re.fullmatch(
                r'/\* Automatically generated and unreferenced pad'
                r'(?: \(generated by the size of [\w.$]+\))? \*/', between)
            address, size = declared[previous['name']]
            original_rows = re.findall(
                r'/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+', previous['body'])
            padding_rows = rows.findall(body)
            cursor = address + size
            valid = bool(marker and original_rows and padding_rows
                         and int(original_rows[0], 16) == address)
            valid = valid and not rows.sub('', body).strip()
            for row_address, raw, directive in padding_rows:
                width = {'word': 4, 'short': 2, 'byte': 1, 'float': 4, 'double': 8}[directive]
                valid = (valid and int(row_address, 16) == cursor
                         and (not raw or (len(raw) == width * 2 and int(raw, 16) == 0)))
                cursor += width
            valid = valid and cursor <= ((address + size + 15) & ~15)
            if valid:
                edits.append((match.start(), match.end(), body))
        previous = match
    for start, end, body in reversed(edits):
        text = text[:start] + body + text[end:]
    return text


def reference_assembly(assembly: str, section: str, *, output_section: str | None = None,
                       declared_symbols: dict[str, tuple[int, int]] | None = None) -> str:
    """Keep original row offsets when a range begins inside an aligned section.

    A double at runtime address 0x...4950 is aligned even when its mapped range
    starts at 0x...494C. GNU as otherwise inserts padding relative to offset zero.
    Disable implicit directive alignment; explicit original rows and the full
    linked-image comparison remain authoritative. Canonically sized payloads
    may leave verified padding anonymous; their symbols and sizes stay intact.
    """
    text = anonymous_declared_padding(normalize_asm.normalize(reference_label_names(assembly)), declared_symbols or {})
    pattern = r'(^\.section\s+' + re.escape(section) + r'(?:,.*)?$)'
    def directive(match):
        return match[1].replace(section, output_section or section, 1) + '\n.align 0'
    text, count = re.subn(pattern, directive, text, flags=re.M)
    if count != 1:
        raise ValueError('expected one data reference section directive')
    return text


def prepare_targets(image: dict, rom: bytes, *, overlay: str = 'main',
                    output: Path | None = None) -> tuple[list[dict], dict]:
    output = OUTPUT if output is None else output
    directory = output / ('targets' if overlay == 'main' else overlay + '-targets')
    directory.mkdir(parents=True, exist_ok=True)
    if overlay == 'main':
        origin = 0x80000000
        payload = rom[:image['vram_end'] - origin]
        code, base, digest = rom_span.main_code(ROOT)
    elif overlay == 'debugger':
        code, data, base, data_base, digest = rom_span.debugger_image(ROOT)
        if data_base != image['vram_start'] or data_base != base + len(code):
            raise ValueError('debugger data disagrees with loader boundaries')
        origin, payload = base, code + data
    elif overlay == 'game':
        layout = json.loads((ROOT / 'config/rzip_layouts.json').read_text())['profiles']['us']
        game = rzip_archive.parse_game_archive(rom[int(layout['game_start'], 0):int(layout['game_end'], 0)])
        code, base, digest = rom_span.game_code(ROOT)
        data_base = int(layout['game_data_vram'], 0)
        if game.code != code or data_base != image['vram_start']:
            raise ValueError('game data disagrees with archive boundaries or code context')
        origin, payload = data_base - len(code), code + game.data
    else:
        raise ValueError('unsupported data target overlay')
    start, end = image['vram_start'] - origin, image['vram_end'] - origin
    expected = payload[start:end]
    if (start < 0 or end != len(payload) or len(expected) != image['loaded_bytes']
            or hashlib.sha256(expected).hexdigest() != image['sha256']):
        raise ValueError(overlay + ' data image changed after boundary audit')
    binary = directory / (overlay + '-input.bin')
    binary.write_bytes(payload)
    code_start = 0 if overlay == 'game' else base - origin
    code_end = code_start + len(code)
    if hashlib.sha1(rom).hexdigest() != digest or payload[code_start:code_end] != code:
        raise ValueError(overlay + ' reference context differs from checked ROM')
    config = output / (overlay + '-targets.yaml')
    objdiff.write_json(config, target_config(image, directory, binary, code_start, code_end,
                                            overlay=overlay, origin=origin, code_vram=base))
    with (directory / 'splat.log').open('w') as log:
        # Spimdisasm defaults to applying explicit sizes only in .data.
        # Honor the same canonical payload extents in .rodata references.
        subprocess.run(['splat', 'split', str(config)], cwd=ROOT, stdout=log, stderr=log,
                       env={**os.environ, 'SPIMDISASM_CREATE_RODATA_PADS': 'True'}, check=True)
    symbol_file = ROOT / "config/symbols" / ("game-us.txt" if overlay == "game" else "us.txt")
    declared = declared_data_symbols(symbol_file)
    code_symbols = (registered_game_function_symbols(ROOT, code_start=base, code_size=len(code))
                    if overlay == 'game' else {})
    if overlay == 'game':
        ram_names = reviewed_pointer_names(ROOT, overlay, image['vram_start'], GAME_RAM_END)
    elif overlay == 'main':
        runtime = base - MAIN_RUNTIME_BIAS
        callbacks = reviewed_pointer_names(ROOT, overlay, runtime, runtime + len(code), functions=True)
    units, objects, lines = [], [], ['SECTIONS {']
    definitions = {}
    plain_entries = reviewed_plain_words(GAME_PLAIN_WORDS) if overlay == 'game' else {}
    check_plain_words(plain_entries, payload, origin)
    plain_words = frozenset(plain_entries)
    named_rows: set[int] = set()
    for index, span in enumerate(image['ranges']):
        key = f"{span['start']:08X}"
        section = span.get('input', '.data')
        assembly_section = '.' + section.split('.')[1]
        source = directory / 'asm' / 'data' / f'{key}{assembly_section}.s'
        normalized, target = directory / f'{key}.s', directory / f'{key}.o'
        assembly = source.read_text()
        if overlay == 'game':
            physical = (image['vram_start'] & 0x00FFFFFF, GAME_RAM_END & 0x00FFFFFF)
            ranges = GAME_ADDRESS_RANGES + [(base, base + len(code)), physical]

            def corrected(text: str, plain: frozenset[int]) -> str:
                text = plain_non_address_words(text, ranges, plain)
                text = named_game_ram_words(text, image['vram_start'], GAME_RAM_END, plain, names=ram_names)
                return named_game_code_words(text, base, base + len(code), code_symbols, plain)

            # The list is checked against the rows as they would stand without
            # it: splat names some of these words, the namers below the others.
            raw, assembly = assembly, corrected(assembly, frozenset())
            rows = plain_word_rows(assembly, plain_entries)
            if rows & named_rows:
                raise ValueError('a reviewed plain word names rows of two reference files')
            named_rows |= rows
            if rows:
                assembly = corrected(raw, plain_words)
            sources = (span.get('owner') or {}).get('sources', [])
            if span['kind'] == 'external_payload' and len(sources) == 1 and sources[0] in GAME_ASSEMBLY_DATA:
                assembly = game_assembly_callbacks(assembly, ROOT, code_symbols)
        elif overlay == 'main':
            assembly = named_main_callbacks(assembly, callbacks)
        for symbol, value in reference_definitions(assembly, payload, origin=origin,
                                                  code_symbols=code_symbols).items():
            if symbol in definitions and definitions[symbol] != value:
                raise ValueError('conflicting original data pointer definitions')
            definitions[symbol] = value
        normalized.write_text(reference_assembly(assembly, assembly_section, output_section=section,
                                                   declared_symbols=declared))
        with (directory / f'{key}.log').open('w') as log:
            subprocess.run(['mips-linux-gnu-as', '-W', '-EB', '-march=vr4300', '-mabi=32', '-no-pad-sections',
                            '-I', 'include', '-o', str(target), str(normalized)],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
        target_extent(target, section, span['size'])
        relative = target.relative_to(ROOT).as_posix()
        objects.append(relative)
        lines += [f'.unit{index} 0x{span["start"]:X} : SUBALIGN(1) {{ "{relative}"({section}) }}',
                  f'ASSERT(SIZEOF(.unit{index}) == {span["size"]}, "data target extent {key}")']
        units.append({**span, 'key': key, 'overlay': overlay, 'section': section,
                      'target_path': target.relative_to(output).as_posix(),
                      'target_sha256': objdiff_targets.sha256(target)})
    if named_rows != set(plain_entries):
        raise ValueError('reviewed plain word names no data word row of the reference: ' + ', '.join(
            f'0x{plain_entries[offset][0]:08X}' for offset in sorted(set(plain_entries) - named_rows)))
    lines += ['/DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.gnu.attributes) *(.comment) }', '}']
    for name in ('undefined_funcs.txt', 'undefined_syms.txt'):
        for symbol, address in re.findall(r'^\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+);',
                                          (directory / name).read_text(), re.M):
            lines.append(f'PROVIDE({symbol} = {address});')
    for symbol, address in sorted(definitions.items()):
        lines.append(f'PROVIDE({symbol} = 0x{address:X});')
    objdiff.write_json(directory / 'rom-pointer-definitions.json', definitions)
    script, elf, linked = directory / 'targets.ld', directory / 'targets.elf', directory / 'targets.bin'
    script.write_text('\n'.join(lines) + '\n')
    with (directory / 'link.log').open('w') as log:
        subprocess.run(['mips-linux-gnu-ld', '-m', 'elf32btsmip', '-T', str(script), '-o', str(elf),
                        *objects], cwd=ROOT, stdout=log, stderr=log, check=True)
        subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', str(elf), str(linked)],
                       cwd=ROOT, stdout=log, stderr=log, check=True)
    proof = objdiff_targets.verify_linked_bytes(linked.read_bytes(), expected, overlay + ' initialized data')
    return units, proof


def candidate_source(unit: dict) -> Path | None:
    if unit.get('owner') and 'sources' in unit['owner']:
        return ROOT / data_boundaries.active_source(ROOT, unit['owner']['sources'])
    if unit['kind'] == 'private_section':
        sources = [ROOT / path for path in unit['sources'] if (ROOT / path).is_file()]
    elif unit['kind'] == 'external_payload':
        match = re.fullmatch(r'\*(\w+)\.o\(\.[\w.]+\)', unit['input_selector'])
        if match is None:
            if candidate_archive(unit) is not None:
                return None
            raise ValueError('unsupported data candidate selector')
        overlay = unit.get('overlay', 'main')
        if overlay not in ('main', 'game', 'debugger'):
            raise ValueError('unsupported data candidate overlay')
        sources = list((ROOT / 'src' / overlay).rglob(match[1] + '.c'))
    else:
        return None
    if len(sources) != 1:
        raise ValueError(f"{unit['key']}: expected one active candidate source")
    return sources[0]


def candidate_archive(unit: dict) -> tuple[Path, str] | None:
    if unit['kind'] == 'sdk_placement':
        return ROOT / 'build/us/lib' / (unit['archive'] + '.a'), unit['member']
    if unit['kind'] == 'external_payload':
        match = re.fullmatch(r'(build/game-libs/us/[\w]+\.a):([\w]+\.o)\((\.[\w.]+)\)',
                             unit['input_selector'])
        if match and unit.get('overlay') == 'game' and match[3] == unit['section']:
            return ROOT / match[1], match[2]
    return None


def candidate_section(unit: dict, base: Path) -> tuple[bytes, int]:
    """Retain emitted sections while accounting only for the reviewed payload."""
    parsed = sections(base.read_bytes(), 1)
    if unit['section'] not in parsed:
        raise ValueError('missing candidate data section')
    header, payload = parsed[unit['section']]
    size, emitted = unit['size'], unit.get('emitted_size', unit['size'])
    if header[1] != 1 or not header[2] & 2 or header[5] != emitted:
        raise ValueError('candidate section differs from mapped extent/type/flags')
    obj = Object32(base.read_bytes())
    index = obj.sections.index(header)
    padding = emitted - size
    if padding:
        if (unit.get('compiler_padding_bytes') != padding or not 0 < padding < 16
                or size % 4 or emitted != ((size + 15) & ~15) or any(payload[size:])
                or any(section == index and offset >= size for section, offset in obj.relocations)
                or any(section == index and (value >= size or value + extent > size)
                       for _, value, extent, section in obj.non_section_symbols)):
            raise ValueError('candidate compiler padding violates the reviewed payload contract')
    unit['candidate_section_size'] = header[5]
    unit['candidate_compiler_padding_bytes'] = padding
    # Keep the full base object unchanged. Objdiff decides how its actual
    # symbols compare with the shorter independent target. The padding is no
    # part of this unit; objdiff_padding may count it as a range of its own.
    return payload[:size], sum(section == index for section, _ in obj.relocations)


def relocated_offsets(unit: dict, base: Path) -> set[int]:
    """Offsets of the relocated words in the candidate section a data unit maps."""
    obj = Object32(base.read_bytes())
    index = obj.sections.index(sections(base.read_bytes(), 1)[unit['section']][0])
    return {offset for section, offset in obj.relocations if section == index}


def run_logged(command: list[str], log_path: Path, tail: int = 40) -> None:
    """Run a build step into its log; on failure show the log tail, not just the exit status."""
    try:
        with log_path.open('w') as log:
            subprocess.run(command, cwd=ROOT, stdout=log, stderr=log, check=True)
    except subprocess.CalledProcessError:
        lines = log_path.read_text(errors='replace').splitlines()[-tail:]
        print(f'{" ".join(command)} failed; last lines of {log_path}:',
              *lines, sep='\n', file=sys.stderr)
        raise


def allocated_debugger_inputs(units: list[dict], output: Path) -> dict[str, str]:
    """Refresh the actual runtime link before considering source-data completion."""
    mapped = [u for u in units if linked_from_source(u)]
    if not mapped:
        return {}
    if any(u.get('overlay', 'main') not in ('debugger', 'main') for u in mapped):
        raise ValueError('unsupported allocated source-data overlay')
    # The build ends with the comparison of the whole image with the ROM, so
    # a build that succeeds proves every section the link took from an object.
    run_logged(['make', '--silent', '--jobs', str(job_count()), 'build', 'PROFILE=us', 'ASSETS=0'],
               output / 'debugger-runtime-build.log')
    import verify_debugger_rodata
    elf = ROOT / 'build/us/original-assets/conker.us.elf'
    verify_debugger_rodata.verify(elf)
    return {elf.relative_to(ROOT).as_posix(): objdiff_targets.sha256(elf)}


def linked_from_source(unit: dict) -> bool:
    """A data range the canonical map links from its owner's own object."""
    return (unit['kind'] == 'source_placement'
            or (unit['kind'] == 'private_section' and unit.get('linker_mode') == 'allocated'))


def main_linked_object(unit: dict) -> Path:
    """The object the main link takes for a source: a C unit's, or a maintained assembly file's."""
    source = unit['source']
    if source.endswith('.s'):
        return ROOT / 'build/us/asm/us' / (data_boundaries.object_stem(source) + '.o')
    return ROOT / ('build/us/' + source.removesuffix('.c') + '.o')


def main_image_range(unit: dict, runtime: dict[str, str]) -> None:
    """Require one main data range in the image the successful build wrote, with the audited bytes."""
    if not runtime:
        raise ValueError('linked main data needs the verified runtime image')
    header, image = sections((ROOT / next(iter(runtime))).read_bytes(), 2)['.main']
    offset = unit['start'] - header[3]
    payload = image[offset:offset + unit['size']]
    if offset < 0 or len(payload) != unit['size'] or hashlib.sha256(payload).hexdigest() != unit['sha256']:
        raise ValueError(f"{unit['key']}: linked main data differs from the audited range")


def main_archive_range(unit: dict, runtime: dict[str, str], archive: Path, member: Path) -> dict[str, str]:
    """Linked inputs of an SDK data section whose words the link relocates.

    A relocation-free section is proven by its own bytes. One with pointer
    words can only be compared after the link: the canonical map places the
    archive member's section at the range, the build's whole-ROM comparison
    proves the image, and the range must hold the audited bytes there.
    ``member`` is the member as extracted from the archive; it must hold a
    section of that name and extent, as a unit's object must.
    """
    main_image_range(unit, runtime)
    parsed = sections(member.read_bytes(), 1)
    if unit['section'] not in parsed or parsed[unit['section']][0][5] != unit['size']:
        raise ValueError(f"{unit['key']}: archive member has no section of the linked extent")
    return {**runtime, archive.relative_to(ROOT).as_posix(): objdiff_targets.sha256(archive)}


def main_linked_range(unit: dict, runtime: dict[str, str]) -> tuple[dict[str, str], dict[str, str]]:
    """Inputs that link one main data range from its owner's object, or an error.

    The range must be in the image the successful build wrote, with the
    audited bytes, and the owner's object must hold a section of that name and
    extent. Which object the linker took is the canonical map's statement;
    the build's ROM comparison is what proves the bytes.

    Returns the linked inputs (the proven image) and a record of the object's
    section. The object file's own hash is not an input: IDO writes the time
    of the compile into ``.mdebug``, and three main objects are recompiled on
    every build, so only the section's bytes are stable.
    """
    main_image_range(unit, runtime)
    linked = main_linked_object(unit)
    parsed = sections(linked.read_bytes(), 1)
    if unit['section'] not in parsed or parsed[unit['section']][0][5] != unit['size']:
        raise ValueError(f"{unit['key']}: owner object has no section of the linked extent")
    return dict(runtime), {'object': linked.relative_to(ROOT).as_posix(), 'section': unit['section'],
                           'section_sha256': hashlib.sha256(parsed[unit['section']][1]).hexdigest()}


def integrated_game_object(unit: dict) -> Path | None:
    """Return the actual integrated linker input for a completed GAME source owner.

    Completed C without GLOBAL_ASM is compared from the object the integrated
    game link consumes, as completed code units are. That object carries any
    reviewed rodata split, so split tables need no separate C-only partition.
    """
    if unit.get('overlay') != 'game' or unit['kind'] != 'external_payload':
        return None
    owner = unit.get('owner') or {}
    if 'sources' not in owner:
        return None
    source = data_boundaries.active_source(ROOT, owner['sources'])
    if (not source.startswith('src/game/')
            or compile_c.GLOBAL_ASM_PRAGMA.search((ROOT / source).read_text())):
        return None
    return ROOT / ('build/game-integrated/us/' + source.removesuffix('.c') + '.o')


# GAME units whose data only their maintained assembly file can define (tables
# of labels inside a routine): the C scaffold named in the owner row holds no
# definition to compare, so the candidate is the object the integrated link
# takes, assembled from src/game/<unit>.s. Units whose scaffold repeats the
# data in C (animation_joint_matrices, random_and_approximate_length) keep the C comparison.
GAME_ASSEMBLY_DATA = frozenset({'src/game/events/event_script_interpreter.c'})


def maintained_game_object(source: Path) -> Path | None:
    """Integrated object of a GAME unit of GAME_ASSEMBLY_DATA, or None for any other source."""
    try:
        relative = source.relative_to(ROOT).as_posix()
    except ValueError:
        return None
    if relative not in GAME_ASSEMBLY_DATA or not source.with_suffix('.s').is_file():
        return None
    return ROOT / 'build/game-integrated/us' / (relative.removesuffix('.c') + '.o')


def integrated_game_data(units: list[dict], output: Path) -> dict | None:
    """Refresh the integrated game link and read its verified data-image proof."""
    if not any(integrated_game_object(u) is not None or (
            u.get('overlay') == 'game' and u['kind'] == 'external_payload'
            and 'archive' in (u.get('owner') or {})) for u in units):
        return None
    run_logged(['make', '--silent', '--jobs', str(job_count()), 'game-integrated', 'PROFILE=us'],
               output / 'game-integrated-build.log')
    import link_game_data
    manifest = link_game_data.load_manifest(ROOT)
    manifest['by_placement'] = {(r['start'], r['output']): r for r in manifest['ranges']
                                if r['provenance'] == 'linked'}
    return manifest


def game_data_completion(unit: dict, manifest: dict | None, base: Path) -> dict | None:
    """Linked inputs proving a GAME data placement came from the integrated link.

    The placement's payload must be a linked range of the verified GAME data
    image, built from the same object or archive this report compares, with
    the whole image equal to the ROM. Placement or ROM-equal bytes alone are
    not enough.
    """
    if manifest is None or unit.get('overlay') != 'game' or unit['kind'] != 'external_payload':
        return None
    placed = manifest['by_placement'].get((unit['start'], unit.get('output')))
    if (placed is None or placed['sha256'] != unit['sha256'] or placed['size'] != unit['size']
            or placed['input_selector'] != unit['input_selector']):
        return None
    owner = unit.get('owner') or {}
    proof = {manifest['elf']: manifest['elf_sha256'],
             manifest['image']['path']: manifest['image']['sha256']}
    if 'sources' in owner:
        linked = integrated_game_object(unit)
        if (linked is None or placed['kind'] != 'source'
                or placed['object'] != linked.relative_to(ROOT).as_posix()
                or placed['object_sha256'] != objdiff_targets.sha256(linked)
                or objdiff_targets.sha256(base) != placed['object_sha256']):
            return None
        return {**proof, placed['object']: placed['object_sha256']}
    if owner and placed['kind'] == 'sdk':
        archive = candidate_archive(unit)
        if (archive is None or archive[0].relative_to(ROOT).as_posix() != placed['archive']
                or archive[1] != placed['member'] or owner.get('member') != placed['member']
                or owner.get('archive') != Path(placed['archive']).stem
                or objdiff_targets.sha256(archive[0]) != placed['archive_sha256']):
            return None
        return {**proof, placed['archive']: placed['archive_sha256']}
    return None


def same_source_object(candidate: Path, linked: Path) -> bool:
    """Compare actual storage and relocations, ignoring only debug/file metadata."""
    left, right = Object32(candidate.read_bytes()), Object32(linked.read_bytes())
    def storage(obj):
        parsed = sections(obj.data, 1)
        return {name: (header[1:4], header[5], header[8], payload)
                for name, (header, payload) in parsed.items()
                if header[2] & 2 and name not in ('.reginfo', '.MIPS.abiflags')}
    return (storage(left) == storage(right)
            and left.relocations == right.relocations
            and sorted(left.non_section_symbols) == sorted(right.non_section_symbols))


def prepare_candidates(units: list[dict], *, output: Path | None = None) -> list[dict]:
    output = OUTPUT if output is None else output
    config = []
    runtime_inputs = allocated_debugger_inputs(units, output)
    game_data = integrated_game_data(units, output)
    plain_entries = reviewed_plain_words(GAME_PLAIN_WORDS)
    for unit in units:
        directory = output / unit['key']
        directory.mkdir(parents=True, exist_ok=True)
        base = directory / 'base.o'
        base.unlink(missing_ok=True)
        source = candidate_source(unit)
        archive = candidate_archive(unit)
        integrated = integrated_game_object(unit)
        # These physical tables use a build-time split tied to mixed text
        # offsets. A reduced C-only object's partition has not been proved.
        # Keep their independent targets without borrowing GLOBAL_ASM tables.
        # A completed unit's integrated object carries the reviewed split.
        if unit['section'].startswith('.rodata.') and integrated is None:
            unit['candidate_unavailable'] = 'split rodata requires a proved C-only table partition'
            source = None
        with (directory / 'build.log').open('w') as log:
            if integrated is not None:
                if not integrated.is_file():
                    raise ValueError(f"{unit['key']}: missing integrated object {integrated}")
                base.write_bytes(integrated.read_bytes())
                unit['source'] = source.relative_to(ROOT).as_posix()
                unit['candidate_origin'] = 'actual_build_object'
            elif source and source.suffix == '.s':
                # Data of a maintained assembly file of main: the candidate is
                # the object the link takes, never a compile of the file as C.
                relative = source.relative_to(ROOT).as_posix()
                linked = ROOT / 'build/us/asm/us' / (data_boundaries.object_stem(relative) + '.o')
                if unit.get('overlay', 'main') != 'main' or not linked.is_file():
                    raise ValueError(f"{unit['key']}: missing maintained assembly object {linked}")
                base.write_bytes(linked.read_bytes())
                unit['source'] = relative
                unit['candidate_origin'] = 'actual_build_object'
            elif source and maintained_game_object(source) is not None:
                # Data that only the unit's maintained assembly file defines.
                linked = maintained_game_object(source)
                if not linked.is_file():
                    raise ValueError(f"{unit['key']}: missing maintained assembly object {linked}")
                base.write_bytes(linked.read_bytes())
                unit['source'] = source.with_suffix('.s').relative_to(ROOT).as_posix()
                unit['candidate_origin'] = 'actual_build_object'
            elif source:
                focused = directory / 'base.c'
                focused.write_text(diff.GLOBAL_ASM_LINE.sub('', source.read_text()))
                result = compile_c.run_compile('us', focused, base,
                                        cwd=ROOT, stdout=log, stderr=log)
                unit['source'] = source.relative_to(ROOT).as_posix()
                if result.returncode:
                    unit['compile_error'] = unit['key'] + '/build.log'
                    base.unlink(missing_ok=True)
                elif unit.get('overlay') == 'game':
                    # Match the integrated compile step's .rodata word packing.
                    try:
                        trim_game_rodata.trim_object(base, source.stem + '.o')
                    except ValueError as error:
                        unit['candidate_error'] = f'rodata trim: {error}'
                        base.unlink(missing_ok=True)
            elif archive:
                archive_path, member = archive
                result = subprocess.run(['mips-linux-gnu-ar', 'p', str(archive_path), member],
                                        cwd=ROOT, stdout=subprocess.PIPE, stderr=log, check=True)
                if not result.stdout:
                    raise ValueError(f"missing SDK member {member}")
                base.write_bytes(result.stdout)
        overlay = unit.get('overlay', 'main')
        item = {'name': overlay + '/data/' + unit['key'], 'target_path': unit['target_path'],
                'metadata': {'complete': False, 'progress_categories': [overlay + '-data']}}
        if base.is_file():
            try:
                payload, relocations = candidate_section(unit, base)
            except ValueError as error:
                unit['candidate_error'] = str(error)
            else:
                if overlay == 'game' and plain_entries:
                    pointers = plain_pointer_conflicts(plain_entries, unit['start'], unit['size'],
                                                       relocated_offsets(unit, base))
                    if pointers:
                        raise ValueError('reviewed plain word is a pointer in the linked object: '
                                         + ', '.join(f'0x{address:08X}' for address in pointers))
                unit['candidate_data_relocations'] = relocations
                if not relocations:
                    unit['literal_payload_matches_rom'] = hashlib.sha256(payload).hexdigest() == unit['sha256']
                unit['base_path'] = base.relative_to(output).as_posix()
                unit['base_sha256'] = objdiff_targets.sha256(base)
                item['base_path'] = unit['base_path']
                if (unit.get('owner') and unit['kind'] == 'sdk_placement' and overlay == 'main'
                        and unit.get('literal_payload_matches_rom') is True):
                    archive_path, _ = candidate_archive(unit)
                    unit.update(complete=True, data_completion_verified=True,
                                linked_inputs={archive_path.relative_to(ROOT).as_posix(): objdiff_targets.sha256(archive_path)})
                    item['metadata']['complete'] = True
                elif (unit.get('owner') and unit['kind'] == 'sdk_placement' and overlay == 'main'
                      and relocations and runtime_inputs):
                    archive_path, _ = candidate_archive(unit)
                    unit.update(complete=True, data_completion_verified=True,
                                linked_inputs=main_archive_range(unit, runtime_inputs, archive_path, base))
                    item['metadata']['complete'] = True
                elif linked_from_source(unit) and overlay == 'main':
                    linked_inputs, linked_section = main_linked_range(unit, runtime_inputs)
                    unit.update(complete=True, data_completion_verified=True,
                                linked_inputs=linked_inputs, linked_section=linked_section)
                    item['metadata']['complete'] = True
                elif unit['kind'] == 'source_placement':
                    linked = ROOT / ('build/us/' + unit['source'].removesuffix('.c') + '.o')
                    if not same_source_object(base, linked):
                        raise ValueError('debugger data candidate differs from actual linker input')
                    if unit['source'] == 'src/debugger/debugger_0000.c':
                        import debugger_assets
                        unit['source_inputs'] = {
                            (debugger_assets.DIRECTORY / name).as_posix():
                            objdiff_targets.sha256(ROOT / debugger_assets.DIRECTORY / name)
                            for name in ('glyphs.pgm', 'strings.json')}
                    unit.update(complete=True, data_completion_verified=True,
                                linked_inputs={**runtime_inputs,
                                    linked.relative_to(ROOT).as_posix(): objdiff_targets.sha256(linked)})
                    item['metadata']['complete'] = True
                elif (linked_inputs := game_data_completion(unit, game_data, base)) is not None:
                    unit.update(complete=True, data_completion_verified=True,
                                linked_inputs=linked_inputs)
                    item['metadata']['complete'] = True
        config.append(item)
    return config


def font_input_hashes(directory: Path) -> dict[str, str]:
    manifest = json.loads((directory / 'manifest.json').read_text())
    paths = [directory / 'manifest.json'] + [font_assets.safe_manifest_file(directory, item['file'])
                                            for item in manifest['glyphs']]
    return {path.relative_to(ROOT).as_posix(): objdiff_targets.sha256(path) for path in paths}


def prepare_texture(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    """Compare an actual PNG-built ROM link object with independent stored bytes."""
    index = expected['flat_index']
    name = texture_build.part_name(index)
    source = texture_build.input_directory(index, expected)
    inputs = ROOT / source
    if receipts is None:
        receipts = family_receipts('textures', 'scripts/texture_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, name, hashes=texture_build.input_hashes(inputs, expected), extent=expected,
        encode=lambda: texture_build.packed_texture(inputs, expected))
    unit, item = prepare_rebuilt_asset(
        rom, key=f'texture-{index:04d}', name=name, extent=expected, packed=packed, hashes=hashes,
        source_directory=source, read_hashes=partial(texture_build.input_hashes, inputs, expected),
        label=f'texture {index} RZIP storage', output=output, provenance=provenance)
    if expected.get('source_contract', {}).get('form') == 'unidentified_data':
        # The report must not show described bytes as a recovered picture.
        unit['content'] = 'unidentified: format and purpose unknown'
        item['name'] += '-unidentified'
    return unit, item


def prepare_textures(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """Validate selection once and rebuild all selected linker inputs in one Make call."""
    checked_rom, selected = texture_build.reviewed_textures(ROOT)
    if checked_rom != rom:
        raise ValueError('texture reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + texture_build.part_name(e['flat_index']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'texture', output)
    receipts = family_receipts('textures', 'scripts/texture_build.py')
    # Each reference has its own directory. Preserve catalog order and retain
    # all per-object checks; the report also rechecks every source hash at end.
    with ThreadPoolExecutor(max_workers=job_count()) as workers:
        pairs = list(workers.map(partial(prepare_texture, rom, output=output, receipts=receipts),
                                 (expected for expected, _ in selected)))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_rebuilt_asset(rom, *, key, name, extent, packed, hashes,
                          source_directory, read_hashes, label, output, provenance=None):
    """Compare one actual linker object with source-derived bytes and an independent target.

    ``packed`` comes from a fresh encode or from a build receipt whose inputs,
    encoder and output hashes re-derive from the checkout; ``provenance`` says
    which. Either way the candidate is compared against the ROM bytes here.
    """
    directory = output / key
    directory.mkdir(parents=True, exist_ok=True)
    linked = ROOT / ('build/us/assets/' + name + '.o')
    start, end = extent['rom_start'], extent['rom_end']
    original = rom[start:end]
    base, target = directory / 'base.o', directory / 'target.o'
    linked_bytes = linked.read_bytes()
    base.write_bytes(linked_bytes)
    relative = name + '.bin'
    reference = directory / relative
    reference.parent.mkdir(parents=True, exist_ok=True)
    reference.write_bytes(original)
    # Byte-identical to `ld -r -b binary` from this directory, without a process per asset.
    target.write_bytes(binary_object.binary_object(original, relative))
    for path in (base, target):
        target_extent(path, '.data', end - start)
    candidate = sections(base.read_bytes(), 1)['.data'][1]
    if (candidate != packed or hashes != read_hashes()
            or linked.read_bytes() != linked_bytes):
        raise ValueError(f'{label} candidate differs from current editable inputs')
    proof = objdiff_targets.verify_linked_bytes(sections(target.read_bytes(), 1)['.data'][1],
                                              original, label)
    unit = {'key': key, 'kind': 'rebuilt_asset', 'section': '.data',
            'size': end - start, 'rom_start': start, 'rom_end': end,
            # Normalised like a build receipt's inputs: a part may name a sibling's records with '..'.
            'source_inputs': {posixpath.normpath((source_directory / p).as_posix()): h for p, h in hashes.items()},
            'linked_inputs': {linked.relative_to(ROOT).as_posix(): hashlib.sha256(linked_bytes).hexdigest()},
            'target_path': key + '/target.o', 'target_sha256': objdiff_targets.sha256(target),
            'base_path': key + '/base.o', 'base_sha256': objdiff_targets.sha256(base),
            'literal_payload_matches_rom': candidate == original, 'target_verification': proof,
            'report_code_bytes': 0, 'report_data_bytes': end - start, 'complete': candidate == original,
            **candidate_provenance(provenance, candidate)}
    item = {'name': 'assets/' + name, 'target_path': unit['target_path'],
            'base_path': unit['base_path'],
            'metadata': {'complete': unit['complete'], 'progress_categories': ['data']}}
    return unit, item


def model_receipts(banks) -> list:
    """Whole-catalog and per-bank model builds write separate receipt files."""
    return [family_receipts('models', 'scripts/model_build.py'),
            *(family_receipts(f'models/bank{bank:02d}', 'scripts/model_build.py') for bank in sorted(banks))]


def prepare_model(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    index, bank = expected['entry'], expected['bank']
    source = model_build.input_directory(index, bank)
    name = model_build.part_name(index, bank)
    if receipts is None:
        receipts = model_receipts({bank})
    packed, hashes, provenance = asset_candidate(
        receipts, name, hashes=model_build.input_hashes(ROOT / source, expected), extent=expected,
        encode=lambda: model_build.packed_model(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key=f'model-{bank:02d}-{index:04d}', name=name,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(model_build.input_hashes, ROOT / source, expected),
        label=f'model {bank:02d}:{index:04d}', output=output, provenance=provenance)


# Set once the report refreshed every asset link object in one Make call.
_PREBUILT_ASSET_OBJECTS = False


def prebuild_asset_objects(output: Path) -> None:
    """Refresh all rebuilt asset link objects in one Make evaluation.

    Each later per-family request only checks that its objects exist. Make still
    decides what is stale; this removes one Makefile evaluation per family.
    """
    global _PREBUILT_ASSET_OBJECTS
    _PREBUILT_ASSET_OBJECTS = False
    output.mkdir(parents=True, exist_ok=True)
    log_path = output / 'asset-objects-build.log'
    with log_path.open('w') as log:
        try:
            subprocess.run(['make', '--silent', '--jobs', str(job_count()), 'asset-objects', 'PROFILE=us', 'ASSETS=1'],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
        except subprocess.CalledProcessError as error:
            raise ValueError(f'asset link-object build failed (exit {error.returncode}); see {log_path}') from error
    _PREBUILT_ASSET_OBJECTS = True


def build_rebuilt_objects(paths, label, output):
    if _PREBUILT_ASSET_OBJECTS:
        missing = [path for path in paths if not (ROOT / path).is_file()]
        if missing:
            raise ValueError(f'{label}: {len(missing)} linker inputs missing after the asset-objects build, '
                             f'for example {missing[0]}')
        return
    log_path = output / (label + '-build.log')
    with log_path.open('w') as log:
        try:
            subprocess.run(['make', '--silent', '--jobs', str(job_count()), *paths, 'PROFILE=us', 'ASSETS=1'],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
        except subprocess.CalledProcessError as error:
            raise ValueError(f'{label} linker-input build failed (exit {error.returncode}); see {log_path}') from error


def prepare_models(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """Validate selection once and rebuild all selected linker inputs in one Make call."""
    checked_rom, selected = model_build.reviewed_models(ROOT)
    if checked_rom != rom:
        raise ValueError('model reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + model_build.part_name(e['entry'], e['bank']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'model', output)
    receipts = model_receipts({e['bank'] for e, _ in selected})
    # Each reference has its own directory. Preserve catalog order and retain
    # all per-object checks; the report also rechecks every source hash at end.
    with ThreadPoolExecutor(max_workers=job_count()) as workers:
        pairs = list(workers.map(partial(prepare_model, rom, output=output, receipts=receipts),
                                 (expected for expected, _ in selected)))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_sequence(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    index = expected['entry']
    source = sequence_build.input_directory(index)
    name = sequence_build.part_name(index)
    if receipts is None:
        receipts = family_receipts('sequences', 'scripts/sequence_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, name, hashes=sequence_build.input_hashes(ROOT / source, expected), extent=expected,
        encode=lambda: sequence_build.packed_sequence(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key=f'sequence-{index:04d}', name=name,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(sequence_build.input_hashes, ROOT / source, expected),
        label=f'sequence {index:04d} compact-sequence storage', output=output, provenance=provenance)


def prepare_sequences(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """Validate selection once and rebuild all selected linker inputs in one Make call."""
    checked_rom, selected = sequence_build.reviewed_sequences(ROOT)
    if checked_rom != rom:
        raise ValueError('sequence reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + sequence_build.part_name(e['entry']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'sequence', output)
    receipts = family_receipts('sequences', 'scripts/sequence_build.py')
    # Each reference has its own directory. Preserve catalog order and retain
    # all per-object checks; the report also rechecks every source hash at end.
    with ThreadPoolExecutor(max_workers=job_count()) as workers:
        pairs = list(workers.map(partial(prepare_sequence, rom, output=output, receipts=receipts),
                                 (expected for expected, _ in selected)))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_sound_part(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    index = expected['part']
    source = sound_bank_build.input_directory(index)
    name = sound_bank_build.part_name(index)
    if receipts is None:
        receipts = family_receipts('sound-bank', 'scripts/sound_bank_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, name, hashes=sound_bank_build.input_hashes(ROOT / source, expected), extent=expected,
        encode=lambda: sound_bank_build.packed_part(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key=f'sound-bank-{index}', name=name,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(sound_bank_build.input_hashes, ROOT / source, expected),
        label=f'sound-bank part {index} sound-bank storage', output=output, provenance=provenance)


def prepare_sound_bank(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """Validate selection once and rebuild all selected linker inputs in one Make call."""
    checked_rom, selected = sound_bank_build.reviewed_parts(ROOT)
    if checked_rom != rom:
        raise ValueError('sound-bank reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + sound_bank_build.part_name(e['part']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'sound-bank', output)
    receipts = family_receipts('sound-bank', 'scripts/sound_bank_build.py')
    # Each reference has its own directory. Preserve catalog order and retain
    # all per-object checks; the report also rechecks every source hash at end.
    with ThreadPoolExecutor(max_workers=job_count()) as workers:
        pairs = list(workers.map(partial(prepare_sound_part, rom, output=output, receipts=receipts),
                                 (expected for expected, _ in selected)))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_adpcm_sample(rom: bytes, expected: dict, *, output: Path, receipts=None) -> list[tuple[dict, dict]]:
    """Encode the complete sample unless every part's build receipt re-derives from the checkout.

    Reuse needs the receipt's input hashes, encoder hash and output hash to match the
    current inputs, encoder and built part; otherwise the whole sample is encoded
    again. Either way each part is compared against the ROM bytes here.
    """
    sample = expected['sample']
    source = adpcm_build.input_directory(sample)
    if receipts is None:
        receipts = family_receipts('adpcm', 'scripts/adpcm_build.py')
    hashes = adpcm_build.input_hashes(ROOT / source, expected)
    reused = [asset_receipts.reusable(ROOT, receipts, adpcm_layout.part_name(sample, part['first_frame']),
                                      hashes=hashes, extent=part, fresh=FRESH_ENCODE)
              for part in expected['parts']]
    if reused and all(item is not None for item in reused):
        parts = [((part, item.packed), item.provenance) for part, item in zip(expected['parts'], reused)]
    else:
        encoded, hashes = adpcm_build.packed_sample(ROOT / source, expected)
        parts = [(pair, asset_receipts.fresh_provenance()) for pair in encoded]
    return [prepare_rebuilt_asset(
        rom, key=f'adpcm-{sample:04d}-{part["first_frame"]:08X}',
        name=adpcm_layout.part_name(sample, part['first_frame']), extent=part,
        packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(adpcm_build.input_hashes, ROOT / source, expected),
        label=f'ADPCM sample {sample}', output=output, provenance=provenance)
        for (part, packed), provenance in parts]


def initialize_adpcm_report_worker(root, rom, output, receipts=None, fresh=False):
    # Pass the ROM and receipts once per process, not once per sample. Explicit
    # initialization works with spawn as well as fork, including a caller's isolated checkout.
    global ROOT, FRESH_ENCODE, _ADPCM_REPORT_ROM, _ADPCM_REPORT_OUTPUT, _ADPCM_REPORT_RECEIPTS
    ROOT, FRESH_ENCODE, _ADPCM_REPORT_ROM, _ADPCM_REPORT_OUTPUT = root, fresh, rom, output
    _ADPCM_REPORT_RECEIPTS = receipts


def prepare_adpcm_report_worker(expected):
    return prepare_adpcm_sample(_ADPCM_REPORT_ROM, expected, output=_ADPCM_REPORT_OUTPUT,
                                receipts=_ADPCM_REPORT_RECEIPTS)


def prepare_adpcm(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, selected = adpcm_build.reviewed_samples(ROOT)
    if checked_rom != rom:
        raise ValueError('ADPCM reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + adpcm_layout.part_name(e['sample'], p['first_frame']) + '.o'
             for e, _, _ in selected for p in e['parts']]
    build_rebuilt_objects(paths, 'adpcm', output)
    receipts = family_receipts('adpcm', 'scripts/adpcm_build.py')
    with ProcessPoolExecutor(max_workers=job_count(),
                             initializer=initialize_adpcm_report_worker,
                             initargs=(ROOT, rom, output, receipts, FRESH_ENCODE)) as workers:
        groups = list(workers.map(prepare_adpcm_report_worker,
                                  (expected for expected, _, _ in selected), chunksize=8))
    pairs = [pair for group in groups for pair in group]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_font(rom: bytes, *, output: Path | None = None) -> tuple[dict, dict]:
    directory = (OUTPUT if output is None else output) / 'font'
    directory.mkdir(parents=True, exist_ok=True)
    layout = font_assets.load_layout('us')
    ranges = font_splits.verify_splits(ROOT / 'config/profiles/us.yaml', rom, layout)
    paths = [ROOT / ('build/us/assets/' + name + '.o') for _, _, name in ranges]
    if _PREBUILT_ASSET_OBJECTS:
        build_rebuilt_objects([str(p.relative_to(ROOT)) for p in paths], 'font', directory)
    else:
        with (directory / 'build.log').open('w') as log:
            subprocess.run(['make', '--silent', '--jobs', str(job_count()), *[str(p.relative_to(ROOT)) for p in paths], 'PROFILE=us', 'ASSETS=1'],
                           cwd=ROOT, stdout=log, stderr=log, check=True)
    layout = font_assets.load_layout('us')
    start, end = layout['font_start'], layout['font_storage_end']
    original = rom[start:end]
    inputs = ROOT / 'build/fonts/us'
    hashes = font_input_hashes(inputs)
    packed = font_assets.packed_font_bytes(inputs)
    base, target = directory / 'base.o', directory / 'target.o'
    linked_inputs = {}
    chunks = []
    for (begin, stop, _), path in zip(ranges, paths, strict=True):
        target_extent(path, '.data', stop - begin)
        chunks.append(sections(path.read_bytes(), 1)['.data'][1])
        linked_inputs[path.relative_to(ROOT).as_posix()] = objdiff_targets.sha256(path)
    base_input = directory / 'base-input'
    base_input.mkdir(exist_ok=True)
    (base_input / 'font_rle.bin').write_bytes(b''.join(chunks))
    subprocess.run(['mips-linux-gnu-ld', '-r', '-b', 'binary', '-m', 'elf32btsmip',
                    '-o', '../base.o', 'font_rle.bin'], cwd=base_input, check=True)
    (directory / 'font_rle.bin').write_bytes(original)
    subprocess.run(['mips-linux-gnu-ld', '-r', '-b', 'binary', '-m', 'elf32btsmip',
                    '-o', 'target.o', 'font_rle.bin'], cwd=directory, check=True)
    for path in (base, target):
        target_extent(path, '.data', end - start)
    candidate = sections(base.read_bytes(), 1)['.data'][1]
    if candidate != packed or hashes != font_input_hashes(inputs):
        raise ValueError('font candidate differs from current editable inputs')
    proof = objdiff_targets.verify_linked_bytes(sections(target.read_bytes(), 1)['.data'][1],
                                              original, 'font storage')
    unit = {'key': 'font', 'kind': 'rebuilt_asset', 'section': '.data', 'size': end - start,
            'rom_start': start, 'rom_end': end, 'source_inputs': hashes,
            'linked_inputs': linked_inputs,
            'target_path': 'font/target.o', 'target_sha256': objdiff_targets.sha256(target),
            'base_path': 'font/base.o', 'base_sha256': objdiff_targets.sha256(base),
            'literal_payload_matches_rom': candidate == original, 'target_verification': proof,
            **candidate_provenance(None, candidate)}
    item = {'name': 'assets/font_rle', 'target_path': unit['target_path'], 'base_path': unit['base_path'],
            'metadata': {'complete': False, 'progress_categories': ['data']}}
    return unit, item


def prepare_mp3_table(rom: bytes, expected: dict, part: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    source = mp3_table_build.INPUT_DIRECTORY
    name = mp3_table_build.part_name(part['name'])
    if receipts is None:
        receipts = family_receipts('mp3-tables', 'scripts/mp3_table_build.py', extra=MP3_DECODER_SOURCE)
    packed, hashes, provenance = asset_candidate(
        receipts, name, hashes=mp3_table_build.input_hashes(ROOT / source, expected), extent=part,
        encode=lambda: _packed_mp3_table(part['name'], expected, source))
    return prepare_rebuilt_asset(
        rom, key=part['name'], name=name,
        extent=part, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(mp3_table_build.input_hashes, ROOT / source, expected),
        label=f"MP3 decoder {part['name']} storage", output=output, provenance=provenance)


def _packed_mp3_table(name, expected, source):
    packed, hashes = mp3_table_build.packed_tables(ROOT / source, expected)
    return packed[name], hashes


def prepare_mp3_tables(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = mp3_table_build.reviewed_tables(ROOT)
    if checked_rom != rom:
        raise ValueError('MP3 table reference ROM differs from the validated report ROM')
    paths = ['build/us/assets/' + mp3_table_build.part_name(p['name']) + '.o' for p in expected['parts']]
    build_rebuilt_objects(paths, 'mp3-tables', output)
    receipts = family_receipts('mp3-tables', 'scripts/mp3_table_build.py', extra=MP3_DECODER_SOURCE)
    pairs = [prepare_mp3_table(rom, expected, part, output=output, receipts=receipts) for part in expected['parts']]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_mp3_layout_part(rom, expected, part, packed, *, output):
    source = mp3_layout.INPUT_DIRECTORY
    directory = ROOT / source
    hashes = mp3_layout.part_hashes(directory, expected, part)
    start = expected['rom_start'] + part['offset']
    return prepare_rebuilt_asset(
        rom, key='mp3-layout-' + part['name'].replace('/', '-'),
        name='audio/mp3/' + part['name'], extent={'rom_start': start, 'rom_end': start + part['size']},
        packed=packed, hashes=hashes, source_directory=source,
        read_hashes=lambda: mp3_layout.part_hashes(directory, expected, part),
        label='MP3 directory/alignment', output=output)


def prepare_mp3_layout(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    # The bank's stream payloads have separate spectral/metadata units.
    from mp3_bank import describe_bank
    from mp3_assets import load_profile_mp3_assets, resolve_rom
    path, checked_rom, _, family = load_profile_mp3_assets('us', None)
    if checked_rom != rom:
        raise ValueError('MP3 layout reference differs from validated report ROM')
    _, layout = resolve_rom('us', path)
    mp3_layout.verify_consumers(rom, layout)
    expected = describe_bank(rom, family)
    source = ROOT / mp3_layout.INPUT_DIRECTORY
    manifest, _ = mp3_layout.reviewed(expected)
    paths = ['build/us/assets/audio/mp3/' + part['name'] + '.o' for part in manifest['parts']]
    build_rebuilt_objects(paths, 'mp3-layout', output)
    before = mp3_layout.input_hashes(source, expected)
    parts = mp3_layout.encoded(source, expected)
    pairs = [prepare_mp3_layout_part(rom, expected, part, data, output=output) for part, data in parts]
    if mp3_layout.input_hashes(source, expected) != before:
        raise ValueError('MP3 layout source changed during report preparation')
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_audio_bank17_layout(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, expected = audio_bank17_layout_build.reviewed_layout(ROOT)
    if checked != rom:
        raise ValueError('audio layout reference differs from validated report ROM')
    directory = ROOT / audio_bank17_layout.INPUT_DIRECTORY
    packed = audio_bank17_layout_build.packed_parts(ROOT, expected)
    names = [audio_bank17_layout_build.part_name(part['name']) for part, _, _ in packed]
    build_rebuilt_objects(['build/us/assets/' + name + '.o' for name in names], 'audio layout', output)
    pairs = []
    for (part, data, hashes), name in zip(packed, names):
        start = expected['rom_start'] + part['offset']
        pairs.append(prepare_rebuilt_asset(
            rom, key='audio-bank17-layout-' + part['name'].replace('/', '-'), name=name,
            extent={'rom_start': start, 'rom_end': start + part['size']}, packed=data, hashes=hashes,
            source_directory=audio_bank17_layout.INPUT_DIRECTORY,
            read_hashes=lambda part=part: audio_bank17_layout_build.part_hashes(ROOT, expected, part),
            label='audio bank layout', output=output))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_morph_bank(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    source = model_morph_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('morphs', 'scripts/model_morph_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, model_morph_build.PART_NAME, hashes=model_morph_build.input_hashes(ROOT / source, expected),
        extent=expected, encode=lambda: model_morph_build.packed_bank(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key='morph-bank', name=model_morph_build.PART_NAME,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(model_morph_build.input_hashes, ROOT / source, expected),
        label='character morph bank storage', output=output, provenance=provenance)


def prepare_morphs(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = model_morph_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('morph reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + model_morph_build.PART_NAME + '.o'], 'morph', output)
    unit, item = prepare_morph_bank(rom, expected, output=output)
    return [unit], [item]

def prepare_rebuilt_ranges(original_bank, expected, *, source, packed, fresh_spans, hashes,
                           key, name, linked, ranges, read_hashes, output, provenance=None):
    """Credit only disjoint regenerated slices of an independently checked linked object.

    ``packed`` and ``fresh_spans`` come from a fresh encode or from a build receipt
    that re-derives from the checkout; ``provenance`` records which. The slices are
    compared against the original ROM bytes here in both cases.
    """
    if len(original_bank) != expected['rom_end'] - expected['rom_start']:
        raise ValueError('asset reference extent differs from reviewed object')
    directory = output / key
    directory.mkdir(parents=True, exist_ok=True)
    linked_bytes = linked.read_bytes()
    target_extent(linked, '.data', expected['rom_end'] - expected['rom_start'])
    actual = sections(linked_bytes, 1)['.data'][1]
    if actual != packed:
        raise ValueError('asset linked candidate differs from current semantic and backing inputs')
    fresh_ranges = [[expected['rom_start'] + start, expected['rom_start'] + start + len(payload)]
                    for start, payload in fresh_spans]
    size = sum(end - start for start, end in ranges)
    objdiff_storage.rebuilt_ranges({'rom_ranges': ranges, 'size': size})
    if (ranges != fresh_ranges
            or any(not expected['rom_start'] <= start < end <= expected['rom_end'] for start, end in ranges)):
        raise ValueError('asset report ranges differ from the generated bank')
    candidate = b''.join(actual[start - expected['rom_start']:end - expected['rom_start']]
                         for start, end in ranges)
    fresh = b''.join(payload for _, payload in fresh_spans)
    original = b''.join(original_bank[start - expected['rom_start']:end - expected['rom_start']] for start, end in ranges)
    if candidate != fresh or candidate != original:
        raise ValueError('asset ranges differ from fresh semantic sources or original ROM')
    # Native objects contain only the proved slices, in physical ROM order.
    # Index, padding and nonmatching entries remain in the raw-storage target.
    relative = name + '.bin'
    base, target = directory / 'base.o', directory / 'target.o'
    base.write_bytes(binary_object.binary_object(candidate, relative))
    target.write_bytes(binary_object.binary_object(original, relative))
    for path in (base, target):
        target_extent(path, '.data', size)
    proof = objdiff_targets.verify_linked_bytes(sections(target.read_bytes(), 1)['.data'][1],
                                              original, 'asset semantic ranges')
    if (hashes != read_hashes()
            or linked.read_bytes() != linked_bytes):
        raise ValueError('asset source or ROM linker object changed during report preparation')
    sources = {(ROOT / source / path).resolve().relative_to(ROOT.resolve()).as_posix(): digest
               for path, digest in hashes.items()}
    unit = {'key': key, 'kind': 'rebuilt_asset', 'section': '.data', 'size': size,
            'rom_ranges': ranges, 'linked_rom_start': expected['rom_start'], 'linked_rom_end': expected['rom_end'],
            'source_inputs': sources, 'linked_inputs': {linked.relative_to(ROOT).as_posix(): hashlib.sha256(linked_bytes).hexdigest()},
            'target_path': key + '/target.o', 'target_sha256': objdiff_targets.sha256(target),
            'base_path': key + '/base.o', 'base_sha256': objdiff_targets.sha256(base),
            'literal_payload_matches_rom': True, 'target_verification': proof,
            'report_code_bytes': 0, 'report_data_bytes': size, 'complete': True,
            **candidate_provenance(provenance, actual)}
    item = {'name': 'assets/' + name, 'target_path': unit['target_path'], 'base_path': unit['base_path'],
            'metadata': {'complete': True, 'progress_categories': ['data']}}
    return unit, item



def prepare_visibility_bank(rom: bytes, expected: dict, *, output: Path, receipts=None, include_directory=False) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = visibility_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('visibility', 'scripts/visibility_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, visibility_build.PART_NAME, hashes=visibility_build.input_hashes(ROOT / source, expected, include_directory=include_directory),
        extent=expected, encode=lambda: visibility_build.packed_bank(ROOT / source, expected, include_directory=include_directory), ranged=True)
    key = 'visibility-bank'
    name = 'visibility/bank05'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + visibility_build.PART_NAME + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: visibility_build.input_hashes(ROOT / source, expected, include_directory=include_directory), output=output,
        provenance=provenance)



def prepare_visibility(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = visibility_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('visibility reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + visibility_build.PART_NAME + '.o'], 'visibility', output)
    unit, item = prepare_visibility_bank(rom, expected, output=output, include_directory=True)
    return [unit], [item]


def prepare_sprite_bank(rom: bytes, expected: dict, *, output: Path, receipts=None, include_directory=False) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = sprite_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('sprites', 'scripts/sprite_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, sprite_build.PART_NAME, hashes=sprite_build.input_hashes(ROOT / source, expected, include_directory=include_directory),
        extent=expected, encode=lambda: sprite_build.packed_bank(ROOT / source, expected, include_directory=include_directory), ranged=True)
    key = 'sprite-bank'
    name = 'sprites/bank00'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + sprite_build.PART_NAME + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: sprite_build.input_hashes(ROOT / source, expected, include_directory=include_directory), output=output,
        provenance=provenance)



def prepare_sprites(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = sprite_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('sprite reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + sprite_build.PART_NAME + '.o'], 'sprites', output)
    unit, item = prepare_sprite_bank(rom, expected, output=output, include_directory=True)
    return [unit], [item]


def prepare_mp3_spectral_stream(original: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    index = expected['entry']
    source = mp3_spectral_build.input_directory(index)
    if receipts is None:
        receipts = family_receipts('mp3-spectral', 'scripts/mp3_spectral_build.py', extra=MP3_DECODER_SOURCE)
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, mp3_spectral_build.part_name(index),
        hashes=mp3_spectral_build.input_hashes(ROOT / source, expected, include_metadata=True, include_cues=True,
                                               include_stuffing=True, include_padding=True),
        extent={'rom_start': expected['rom_start'], 'rom_end': expected['rom_end']},
        encode=lambda: mp3_spectral_build.packed_stream(
            ROOT / source, expected, include_partial=True, include_metadata=True, include_cues=True,
            include_stuffing=True,
            include_residue=True, include_padding=True,
            # The audit mode re-encodes from coefficients; the span cache is
            # another receipt-like shortcut it must not take.
            cache_directory=None if FRESH_ENCODE else ROOT / 'build/us/mp3-spectral/cache'), ranged=True)
    ranges = mp3_spectral_build.report_ranges(original, expected)
    return prepare_rebuilt_ranges(
        original, expected, source=source, packed=packed, fresh_spans=fresh_spans, hashes=hashes,
        key=f'mp3-spectral-{index:04d}', name=f'audio/mp3/spectral/{index:04d}',
        linked=ROOT / ('build/us/assets/' + mp3_spectral_build.part_name(index) + '.o'),
        ranges=[[expected['rom_start'] + a, expected['rom_start'] + z] for a, z in ranges],
        read_hashes=lambda: mp3_spectral_build.input_hashes(ROOT / source, expected, include_metadata=True, include_cues=True,
                                                            include_stuffing=True, include_padding=True), output=output,
        provenance=provenance)


def initialize_mp3_spectral_report_worker(root, output, receipts=None, fresh=False):
    global ROOT, FRESH_ENCODE, _SPECTRAL_OUTPUT, _SPECTRAL_RECEIPTS
    ROOT, FRESH_ENCODE, _SPECTRAL_OUTPUT, _SPECTRAL_RECEIPTS = root, fresh, output, receipts


def prepare_mp3_spectral_report_worker(task):
    expected, original = task
    return prepare_mp3_spectral_stream(original, expected, output=_SPECTRAL_OUTPUT,
                                       receipts=_SPECTRAL_RECEIPTS)


def prepare_mp3_spectral(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    mp3_spectral_build.prune_legacy_cache(ROOT / 'build/us/mp3-spectral/cache')
    checked_rom, selected = mp3_spectral_build.reviewed_streams(ROOT)
    if checked_rom != rom:
        raise ValueError('spectral reference ROM differs from validated report ROM')
    paths = ['build/us/assets/' + mp3_spectral_build.part_name(e['entry']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'mp3-spectral', output)
    receipts = family_receipts('mp3-spectral', 'scripts/mp3_spectral_build.py', extra=MP3_DECODER_SOURCE)
    with ProcessPoolExecutor(max_workers=job_count(), initializer=initialize_mp3_spectral_report_worker,
                             initargs=(ROOT, output, receipts, FRESH_ENCODE)) as workers:
        pairs = list(workers.map(prepare_mp3_spectral_report_worker, selected, chunksize=4))
    return [unit for unit, _ in pairs], [item for _, item in pairs]



def prepare_script_bank(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    source = script_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('scripts', 'scripts/script_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, script_build.PART_NAME, hashes=script_build.input_hashes(ROOT / source, expected),
        extent=expected, encode=lambda: script_build.packed_bank(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key='script-bank', name=script_build.PART_NAME,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(script_build.input_hashes, ROOT / source, expected),
        label='script program bank storage', output=output, provenance=provenance)


def prepare_scripts(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = script_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('script reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + script_build.PART_NAME + '.o'], 'scripts', output)
    unit, item = prepare_script_bank(rom, expected, output=output)
    return [unit], [item]

def prepare_event_bank(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    source = event_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('events', 'scripts/event_build.py')
    packed, hashes, provenance = asset_candidate(
        receipts, event_build.PART_NAME, hashes=event_build.input_hashes(ROOT / source, expected),
        extent=expected, encode=lambda: event_build.packed_bank(ROOT / source, expected))
    return prepare_rebuilt_asset(
        rom, key='event-bank', name=event_build.PART_NAME,
        extent=expected, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=partial(event_build.input_hashes, ROOT / source, expected),
        label='event program bank storage', output=output, provenance=provenance)


def prepare_events(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = event_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('event reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + event_build.PART_NAME + '.o'], 'events', output)
    unit, item = prepare_event_bank(rom, expected, output=output)
    return [unit], [item]

def prepare_scene_volume_bank(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = scene_volume_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('scene-volumes', 'scripts/scene_volume_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, scene_volume_build.PART, hashes=scene_volume_build.input_hashes(ROOT / source, expected),
        extent=expected, encode=lambda: scene_volume_build.packed_bank(ROOT / source, expected), ranged=True)
    key = 'scene-volumes'
    name = 'scenes/volumes'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + scene_volume_build.PART + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: scene_volume_build.input_hashes(ROOT / source, expected), output=output,
        provenance=provenance)


def prepare_scene_volumes(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = scene_volume_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('scene reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + scene_volume_build.PART + '.o'], 'scene volumes', output)
    unit, item = prepare_scene_volume_bank(rom, expected, output=output)
    return [unit], [item]

def prepare_scene_field_bank(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = scene_field_build.INPUT_DIRECTORY
    if receipts is None:
        receipts = family_receipts('scene-fields', 'scripts/scene_field_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, scene_field_build.PART, hashes=scene_field_build.input_hashes(ROOT / source, expected, include_model_placements=True, include_scene_structures=True),
        extent=expected, encode=lambda: scene_field_build.packed_bank(ROOT / source, expected, include_model_placements=True, include_scene_structures=True), ranged=True)
    key = 'scene-fields'
    name = 'scenes/fields'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + scene_field_build.PART + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: scene_field_build.input_hashes(ROOT / source, expected, include_model_placements=True, include_scene_structures=True), output=output,
        provenance=provenance)


def prepare_scene_fields(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = scene_field_build.reviewed_bank(ROOT)
    if checked_rom != rom:
        raise ValueError('scene reference ROM differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + scene_field_build.PART + '.o'], 'scene fields', output)
    unit, item = prepare_scene_field_bank(rom, expected, output=output)
    return [unit], [item]


def prepare_animation_bank_object(rom: bytes, expected: dict, *, output: Path, receipts=None, include_directory=False) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = animation_bank_build.input_directory(expected['bank'])
    if receipts is None:
        receipts = family_receipts('animation-bank', 'scripts/animation_bank_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, animation_bank_build.part_name(expected['bank']), hashes=animation_bank_build.input_hashes(ROOT / source, expected, include_directory=include_directory),
        extent=expected, encode=lambda: animation_bank_build.packed_bank(ROOT / source, expected, include_directory=include_directory), ranged=True)
    key = f'animation-bank{expected["bank"]:02X}'
    name = f'animations/bank{expected["bank"]:02X}'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + animation_bank_build.part_name(expected['bank']) + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: animation_bank_build.input_hashes(ROOT / source, expected, include_directory=include_directory), output=output,
        provenance=provenance)



def prepare_animation_bank(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    units, configs = [], []
    for bank in animation_bank_build.BANKS:
        checked_rom, expected, _ = animation_bank_build.reviewed_bank(bank, ROOT)
        if checked_rom != rom:
            raise ValueError('animation reference ROM differs from validated report ROM')
        build_rebuilt_objects(['build/us/assets/' + animation_bank_build.part_name(bank) + '.o'], 'animation bank', output)
        unit, item = prepare_animation_bank_object(rom, expected, output=output, include_directory=True)
        units.append(unit); configs.append(item)
    return units, configs


def prepare_animation_control_bank(rom: bytes, expected: dict, *, output: Path, receipts=None, include_collisions=False, include_directory=False, include_programs=False) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = animation_control_build.input_directory(expected['bank'])
    if receipts is None:
        receipts = family_receipts('animation-control', 'scripts/animation_control_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, animation_control_build.part_name(expected['bank']), hashes=animation_control_build.input_hashes(ROOT / source, expected, include_collisions=include_collisions, include_directory=include_directory, include_programs=include_programs),
        extent=expected, encode=lambda: animation_control_build.packed_bank(ROOT / source, expected, include_collisions=include_collisions, include_directory=include_directory, include_programs=include_programs), ranged=True)
    key = f'animation-control-bank{expected["bank"]:02X}'
    name = f'animation-controls/bank{expected["bank"]:02X}'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + animation_control_build.part_name(expected['bank']) + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: animation_control_build.input_hashes(ROOT / source, expected, include_collisions=include_collisions, include_directory=include_directory, include_programs=include_programs), output=output,
        provenance=provenance)



def prepare_asset_directory(rom: bytes, expected: dict, *, output: Path, receipts=None, include_alignment=False) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory(expected['key'])
    if receipts is None:
        receipts = family_receipts('asset-directories', 'scripts/asset_directory_build.py')
    packed, spans, hashes, provenance = asset_candidate(
        receipts, expected['part'], hashes=asset_directory_build.input_hashes(ROOT / source, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True, include_alignment=include_alignment),
        extent=expected, encode=lambda: asset_directory_build.packed_directory(ROOT / source, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True, include_alignment=include_alignment), ranged=True)
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes, key='asset-directory-' + expected['key'],
        name='directories/' + expected['key'],
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: asset_directory_build.input_hashes(ROOT / source, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True, include_alignment=include_alignment),
        output=output, provenance=provenance)


def prepare_asset_directories(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('asset directory reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + r['part'] + '.o' for r, _ in reviewed], 'asset directories', output)
    receipts = family_receipts('asset-directories', 'scripts/asset_directory_build.py')
    pairs = [prepare_asset_directory(rom, expected, output=output, receipts=receipts, include_alignment=True) for expected, _ in reviewed]
    return [unit for unit, _ in pairs], [item for _, item in pairs]



def prepare_bank_index_object(rom, expected, *, module, source, part, options, alignment=False, output):
    directory = ROOT / source
    read_hashes = lambda: module.input_hashes(directory, expected, **options)
    pack = module.packed_directory if alignment else module.packed_bank
    packed, _, hashes = pack(directory, expected, **options)
    if alignment:
        spans = bank_index_inputs.existing_alignment(directory, expected)
        key = expected['key']
    else:
        spans = bank_index_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
        key = f"bank{expected['bank']:02X}"
    family = 'directory-alignment' if alignment else 'bank-index'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes, key=family + '-' + key,
        name=family + '/' + key, linked=ROOT / ('build/us/assets/' + part + '.o'),
        ranges=[[expected['rom_start'] + a, expected['rom_start'] + a + len(data)] for a, data in spans],
        read_hashes=read_hashes, output=output)


def prepare_bank_indexes(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    # Independently pin the native index consumers before publishing ownership.
    path, layout = sprite_build.model_assets.resolve_rom('us', ROOT / 'roms/baserom.us.z64')
    game = rzip_archive.game_archive(rom, layout['game_start'], layout['game_end'])
    bank_index_inputs.verify_consumers(game.code, layout['game_vram'])
    tasks = []
    for bank, module in ((0, sprite_build), (5, visibility_build), (10, animation_bank_build),
                         (15, animation_control_build), (16, route_build), (25, route_build)):
        if bank in (0, 5):
            checked, expected, _ = module.reviewed_bank(ROOT)
            source, part = module.INPUT_DIRECTORY, module.PART_NAME
        else:
            checked, expected, _ = module.reviewed_bank(bank, ROOT)
            source, part = module.input_directory(bank), module.part_name(bank)
        if checked != rom:
            raise ValueError('bank index reference differs from validated report ROM')
        options = {'include_directory': True}
        if module is route_build:
            options['include_variants'] = True
        if bank == 15:
            options['include_collisions'] = True
            options['include_programs'] = True
        tasks.append((expected, module, source, part, options, False))
    checked, parents = asset_directory_build.reviewed_directories(ROOT)
    if checked != rom:
        raise ValueError('directory alignment reference differs from validated report ROM')
    options = dict(include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True,
                   include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True,
                   include_model_placements=True, include_alignment=True)
    for expected, _ in parents:
        if expected['key'] in bank_index_inputs.ALIGNMENT_KEYS:
            tasks.append((expected, asset_directory_build, asset_directory_build.input_directory(expected['key']),
                          expected['part'], options, True))
    build_rebuilt_objects(['build/us/assets/' + part + '.o' for _, _, _, part, _, _ in tasks],
                          'bank indexes and alignment', output)
    pairs = [prepare_bank_index_object(rom, expected, module=module, source=source, part=part,
             options=options, alignment=alignment, output=output)
             for expected, module, source, part, options, alignment in tasks]
    return [unit for unit, _ in pairs], [item for _, item in pairs]

def prepare_direct_model_object(rom, expected, *, output, receipts=None):
    if receipts is None:
        receipts = family_receipts('direct-models', 'scripts/direct_model_build.py')
    part = expected['part']; name = direct_model_build.part_name(part)
    read_hashes = lambda: direct_model_build.input_hashes(ROOT, expected)
    packed, spans, hashes, provenance = asset_candidate(receipts, name, hashes=read_hashes(),
        extent=expected, encode=lambda: direct_model_build.packed_object(ROOT, expected), ranged=True)
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=direct_model_build.SOURCE_ROOT,
        packed=packed, fresh_spans=spans, hashes=hashes, key='direct-model-' + part,
        name='models/direct-aux/' + part, linked=ROOT / ('build/us/assets/' + name + '.o'),
        ranges=direct_model_build.owned_ranges(expected), read_hashes=read_hashes, output=output, provenance=provenance)


def prepare_direct_models(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, selected = direct_model_build.reviewed_objects(ROOT)
    if checked != rom:
        raise ValueError('direct-model reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + direct_model_build.part_name(e['part']) + '.o'
                          for e, _ in selected], 'direct models', output)
    receipts = family_receipts('direct-models', 'scripts/direct_model_build.py')
    pairs = [prepare_direct_model_object(rom, expected, output=output, receipts=receipts)
             for expected, _ in selected]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_duplicate_model_object(rom, expected, *, output, receipts=None):
    module = duplicate_model_build
    if receipts is None:
        receipts = family_receipts('duplicate-models', 'scripts/duplicate_model_build.py')
    read_hashes = lambda: module.input_hashes(ROOT, expected)
    packed, hashes, provenance = asset_candidate(receipts, module.PART, hashes=read_hashes(),
        extent=expected, encode=lambda: module.packed_part(ROOT, expected))
    return prepare_rebuilt_asset(rom, key='duplicate-model-58', name=module.PART, extent=expected,
        packed=packed, hashes=hashes, source_directory=module.SOURCE_ROOT, read_hashes=read_hashes,
        label='duplicate normal model', output=output, provenance=provenance)


def prepare_duplicate_models(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, expected, _ = duplicate_model_build.reviewed(ROOT)
    if checked != rom:
        raise ValueError('duplicate-model reference differs from validated ROM')
    build_rebuilt_objects(['build/us/assets/' + duplicate_model_build.PART + '.o'], 'duplicate model', output)
    unit, item = prepare_duplicate_model_object(rom, expected, output=output)
    return [unit], [item]


def prepare_unreferenced_normal_model_object(rom, expected, *, output, receipts=None):
    module = unreferenced_normal_model_build
    if receipts is None:
        receipts = family_receipts('unreferenced-normal-models', 'scripts/unreferenced_normal_model_build.py')
    read_hashes = lambda: module.input_hashes(ROOT, expected)
    packed, hashes, provenance = asset_candidate(receipts, expected['part'], hashes=read_hashes(),
        extent=expected, encode=lambda: module.packed_part(ROOT, expected))
    return prepare_rebuilt_asset(rom, key=f"unreferenced-normal-model-{expected['entry']:02d}",
        name=expected['part'], extent=expected, packed=packed, hashes=hashes,
        source_directory=module.SOURCE_ROOT, read_hashes=read_hashes,
        label='unreferenced normal model', output=output, provenance=provenance)


def prepare_unreferenced_normal_models(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, selected = unreferenced_normal_model_build.reviewed(ROOT)
    if checked != rom:
        raise ValueError('unreferenced-normal model reference differs from validated ROM')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o' for expected, _ in selected],
                          'unreferenced normal models', output)
    receipts = family_receipts('unreferenced-normal-models', 'scripts/unreferenced_normal_model_build.py')
    pairs = [prepare_unreferenced_normal_model_object(rom, expected, output=output, receipts=receipts)
             for expected, _ in selected]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_small_storage(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """Two whole raw objects and bank-09 entry 447 with the alignment around it."""
    module = small_storage_build
    checked, parts = module.reviewed(ROOT)
    if checked != rom:
        raise ValueError('small storage reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + name + '.o' for name in module.PARTS], 'small storage', output)
    pairs = []
    for name, key, label in ((module.RAW_PART, 'texture-table-raw1D', 'flat texture ID table'),
                             (module.GAP_PART, 'flat-gap', 'flat archive gap')):
        part = parts[name]
        original = rom[part['rom_start']:part['rom_end']]
        packed, _, hashes = module.packed_part(ROOT, part, original)
        pairs.append(prepare_rebuilt_asset(
            rom, key=key, name=name, extent=part, packed=packed, hashes=hashes,
            source_directory=module.SOURCE_ROOT,
            read_hashes=lambda part=part, original=original: module.input_hashes(ROOT, part, original),
            label=label, output=output))
    part = parts[module.MIXED_PART]
    original = rom[part['rom_start']:part['rom_end']]
    packed, spans, hashes = module.packed_part(ROOT, part, original)
    pairs.append(prepare_rebuilt_ranges(
        original, part, source=module.SOURCE_ROOT, packed=packed, fresh_spans=spans, hashes=hashes,
        key='emission-points-01259454', name='emission-points/01259454',
        linked=ROOT / ('build/us/assets/' + module.MIXED_PART + '.o'), ranges=part['rom_ranges'],
        read_hashes=lambda: module.input_hashes(ROOT, part, original), output=output))
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_model_alignment_part(rom, part, *, output):
    source = asset_directory_build.input_directory(part['parent']['key'])
    packed, hashes = model_alignment_build.packed_part(ROOT, part)
    return prepare_rebuilt_asset(
        rom, key='model-alignment-' + f'{part["rom_start"]:08X}', name=part['part'],
        extent=part, packed=packed, hashes=hashes, source_directory=source,
        read_hashes=lambda: model_alignment_build.input_hashes(ROOT, part),
        label='model alignment', output=output)


def prepare_model_alignment(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, parts = model_alignment_build.reviewed(ROOT)
    if checked_rom != rom:
        raise ValueError('model alignment reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/' + p['part'] + '.o' for p in parts],
                         'model alignment', output)
    pairs = [prepare_model_alignment_part(rom, part, output=output) for part in parts]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_save_layout_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank07')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    fresh = save_layout_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + 8, expected['rom_start'] + 8 + len(fresh)]]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=[(8, fresh)], hashes=hashes,
        key='save-layout-bank07', name='save-layout/field-widths',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_save_layout(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('save layout reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank07')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'save layout', output)
    unit, config = prepare_save_layout_object(rom, expected, output=output)
    return [unit], [config]


def prepare_camera_tracks_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank1B')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = camera_tracks_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='camera-tracks-bank1B', name='camera-tracks/frame-deltas',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_morph_target(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    """The bank-18 morph target stream (maintainer ruling of 2026-12-23)."""
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('morph target reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank18')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'morph target', output)
    source = asset_directory_build.input_directory('bank18')
    directory = ROOT / source
    options = dict(include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True,
                   include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True,
                   include_model_placements=True, include_alignment=True)
    packed, _, hashes = asset_directory_build.packed_directory(directory, expected, **options)
    spans = morph_target_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    unit, config = prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='morph-target-bank18', name='morph-target/bank18',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(directory, expected, **options),
        output=output)
    return [unit], [config]


def prepare_camera_tracks(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('camera track reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank1B')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'camera tracks', output)
    unit, config = prepare_camera_tracks_object(rom, expected, output=output)
    return [unit], [config]


def prepare_menu_text_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank1C')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = menu_text_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='menu-text-bank1C', name='menu-text/bank1C',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_menu_text(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('menu text reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank1C')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'menu text', output)
    unit, config = prepare_menu_text_object(rom, expected, output=output)
    return [unit], [config]


def prepare_dialogue_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank1A')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = dialogue_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='dialogue-bank1A', name='dialogue/bank1A',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_dialogue(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('dialogue reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank1A')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'dialogue', output)
    unit, config = prepare_dialogue_object(rom, expected, output=output)
    return [unit], [config]


def prepare_animation_controls(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    units, configs = [], []
    for bank in animation_control_build.BANKS:
        checked_rom, expected, _ = animation_control_build.reviewed_bank(bank, ROOT)
        if checked_rom != rom:
            raise ValueError('animation control reference ROM differs from validated report ROM')
        build_rebuilt_objects(['build/us/assets/' + animation_control_build.part_name(bank) + '.o'], 'animation controls', output)
        unit, item = prepare_animation_control_bank(rom, expected, output=output, include_collisions=True, include_directory=True, include_programs=True)
        units.append(unit); configs.append(item)
    return units, configs


def prepare_collision_control_bank(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = animation_control_build.input_directory(expected['bank'])
    directory = ROOT / source
    packed, _, hashes = animation_control_build.packed_bank(directory, expected, include_collisions=True)
    spans = collision_control_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + at, expected['rom_start'] + at + len(data)] for at, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='collision-controls-bank0F', name='collision-controls/bank0F',
        linked=ROOT / 'build/us/assets/asset_bank_0f.o', ranges=ranges,
        read_hashes=lambda: animation_control_build.input_hashes(directory, expected, include_collisions=True), output=output)


def prepare_collision_controls(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = animation_control_build.reviewed_bank(15, ROOT)
    if checked_rom != rom:
        raise ValueError('collision control reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/asset_bank_0f.o'], 'collision controls', output)
    unit, config = prepare_collision_control_bank(rom, expected, output=output)
    return [unit], [config]


def prepare_animation_program_bank(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = animation_control_build.input_directory(expected['bank'])
    directory = ROOT / source
    packed, _, hashes = animation_control_build.packed_bank(
        directory, expected, include_collisions=True, include_programs=True)
    spans = animation_program_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + at, expected['rom_start'] + at + len(data)] for at, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='animation-programs-bank0F', name='animation-programs/bank0F',
        linked=ROOT / 'build/us/assets/asset_bank_0f.o', ranges=ranges,
        read_hashes=lambda: animation_control_build.input_hashes(
            directory, expected, include_collisions=True, include_programs=True), output=output)


def prepare_animation_programs(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, expected, _ = animation_control_build.reviewed_bank(15, ROOT)
    if checked_rom != rom:
        raise ValueError('animation program reference differs from validated report ROM')
    build_rebuilt_objects(['build/us/assets/asset_bank_0f.o'], 'animation programs', output)
    unit, config = prepare_animation_program_bank(rom, expected, output=output)
    return [unit], [config]


def prepare_route_bank(rom: bytes, expected: dict, *, output: Path, receipts=None, include_directory=False, include_variants=False) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = route_build.input_directory(expected['bank'])
    if receipts is None:
        receipts = family_receipts('routes', 'scripts/route_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, route_build.part_name(expected['bank']), hashes=route_build.input_hashes(ROOT / source, expected, include_directory=include_directory, include_variants=include_variants),
        extent=expected, encode=lambda: route_build.packed_bank(ROOT / source, expected, include_directory=include_directory, include_variants=include_variants), ranged=True)
    key = f'route-bank{expected["bank"]:02X}'
    name = f'routes/bank{expected["bank"]:02X}'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + route_build.part_name(expected['bank']) + '.o'), ranges=expected['rom_ranges'],
        read_hashes=lambda: route_build.input_hashes(ROOT / source, expected, include_directory=include_directory, include_variants=include_variants), output=output,
        provenance=provenance)



def prepare_routes(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    units, configs = [], []
    for bank in route_build.BANKS:
        checked_rom, expected, _ = route_build.reviewed_bank(bank, ROOT)
        if checked_rom != rom:
            raise ValueError('route reference ROM differs from validated report ROM')
        build_rebuilt_objects(['build/us/assets/' + route_build.part_name(bank) + '.o'], 'routes', output)
        unit, item = prepare_route_bank(rom, expected, output=output, include_directory=True, include_variants=True)
        units.append(unit); configs.append(item)
    return units, configs


def prepare_animation_clips_object(rom: bytes, expected: dict, *, output: Path, receipts=None) -> tuple[dict, dict]:
    """Report only regenerated physical ranges of the actual linked object."""
    source = animation_clips_build.input_directory(expected['part'])
    if receipts is None:
        receipts = family_receipts('animation-clips', 'scripts/animation_clips_build.py')
    packed, fresh_spans, hashes, provenance = asset_candidate(
        receipts, animation_clips_build.part_name(expected['part']), hashes=animation_clips_build.input_hashes(ROOT / source, expected),
        extent=expected, encode=lambda: animation_clips_build.packed_object(ROOT / source, expected), ranged=True)
    key = f'animation-clips-{expected["part"]}'
    name = f'animations/partial/{expected["part"]}'
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=fresh_spans, hashes=hashes, key=key, name=name,
        linked=ROOT / ('build/us/assets/' + animation_clips_build.part_name(expected['part']) + '.o'),
        ranges=animation_clips_build.residual.owned_ranges(expected),
        read_hashes=lambda: animation_clips_build.input_hashes(ROOT / source, expected), output=output,
        provenance=provenance)


def prepare_animation_clips(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, selected = animation_clips_build.reviewed_objects(ROOT)
    if checked_rom != rom:
        raise ValueError('partial animation reference ROM differs from validated report ROM')
    paths = ['build/us/assets/' + animation_clips_build.part_name(e['part']) + '.o' for e, _ in selected]
    build_rebuilt_objects(paths, 'animation clips', output)
    pairs = [prepare_animation_clips_object(rom, expected, output=output) for expected, _ in selected]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_scene_headers_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank15')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = scene_header_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='scene-headers-bank15', name='scene-headers/bank15',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_scene_headers(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('scene header reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank15')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'scene headers', output)
    unit, config = prepare_scene_headers_object(rom, expected, output=output)
    return [unit], [config]


def prepare_spawn_records_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank0E')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = spawn_record_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='spawn-records-bank0E', name='spawn-records/bank0E',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_spawn_records(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('spawn record reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank0E')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'spawn records', output)
    unit, config = prepare_spawn_records_object(rom, expected, output=output)
    return [unit], [config]


def prepare_character_defaults_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank11')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = character_defaults_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='character-defaults-bank11', name='character-defaults/bank11',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_character_defaults(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('character defaults reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank11')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'character defaults', output)
    unit, config = prepare_character_defaults_object(rom, expected, output=output)
    return [unit], [config]


def prepare_chapter_scenes_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank08')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = chapter_scenes_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='chapter-scenes-bank08', name='chapter-scenes/bank08',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_chapter_scenes(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('chapter scenes reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank08')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'chapter scenes', output)
    unit, config = prepare_chapter_scenes_object(rom, expected, output=output)
    return [unit], [config]


def prepare_actor_sounds_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank12')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = actor_sounds_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='actor-sounds-bank12', name='actor-sounds/bank12',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_actor_sounds(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('actor sounds reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank12')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'actor sounds', output)
    unit, config = prepare_actor_sounds_object(rom, expected, output=output)
    return [unit], [config]


def prepare_backdrop_tiles_object(rom: bytes, expected: dict, *, output: Path) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank0D')
    directory = ROOT / source
    packed, _, hashes = asset_directory_build.packed_directory(
        directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
        include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
    spans = backdrop_tile_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + offset, expected['rom_start'] + offset + len(data)]
              for offset, data in spans]
    return prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes,
        key='backdrop-tiles-bank0D', name='backdrop-tiles/bank0D',
        linked=ROOT / ('build/us/assets/' + expected['part'] + '.o'), ranges=ranges,
        read_hashes=lambda: asset_directory_build.input_hashes(
            directory, expected, include_save_layout=True, include_camera_tracks=True, include_morph_target=True,
            include_menu_text=True, include_dialogue=True, include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True),
        output=output)


def prepare_backdrop_tiles(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    if checked_rom != rom:
        raise ValueError('backdrop tiles reference differs from validated report ROM')
    expected, _ = next(row for row in reviewed if row[0]['key'] == 'bank0D')
    build_rebuilt_objects(['build/us/assets/' + expected['part'] + '.o'], 'backdrop tiles', output)
    unit, config = prepare_backdrop_tiles_object(rom, expected, output=output)
    return [unit], [config]


def prepare_navigation_variants(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, expected, _ = route_build.reviewed_bank(navigation_variant_inputs.BANK, ROOT)
    if checked != rom:
        raise ValueError('navigation variant reference differs from validated report ROM')
    bank = navigation_variant_inputs.BANK
    source, part = route_build.input_directory(bank), route_build.part_name(bank)
    directory = ROOT / source
    options = {'include_directory': True, 'include_variants': True}
    build_rebuilt_objects(['build/us/assets/' + part + '.o'], 'navigation variants', output)
    packed, _, hashes = route_build.packed_bank(directory, expected, **options)
    spans = navigation_variant_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    unit, item = prepare_rebuilt_ranges(
        rom[expected['rom_start']:expected['rom_end']], expected, source=source,
        packed=packed, fresh_spans=spans, hashes=hashes, key=f'navigation-variants-bank{bank:02X}',
        name=f'routes/graph-variants/bank{bank:02X}', linked=ROOT / ('build/us/assets/' + part + '.o'),
        ranges=[[expected['rom_start'] + a, expected['rom_start'] + a + len(data)] for a, data in spans],
        read_hashes=lambda: route_build.input_hashes(directory, expected, **options), output=output)
    return [unit], [item]


def prepare_model_placement_object(rom: bytes, expected: dict, *, output: Path, props: bool) -> tuple[dict, dict]:
    source = asset_directory_build.input_directory('bank0B') if props else scene_field_build.INPUT_DIRECTORY
    directory = ROOT / source
    if props:
        def hashes_now():
            return asset_directory_build.input_hashes(directory, expected, include_save_layout=True,
                include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True,
                include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
        packed, _, hashes = asset_directory_build.packed_directory(directory, expected,
            include_save_layout=True, include_camera_tracks=True, include_morph_target=True, include_menu_text=True, include_dialogue=True,
            include_scene_headers=True, include_spawn_records=True, include_character_defaults=True, include_chapter_scenes=True, include_actor_sounds=True, include_backdrop_tiles=True, include_model_placements=True)
        bank, part = 'bank0B', expected['part']
    else:
        def hashes_now():
            return scene_field_build.input_hashes(directory, expected, include_model_placements=True, include_scene_structures=True)
        packed, _, hashes = scene_field_build.packed_bank(directory, expected, include_model_placements=True, include_scene_structures=True)
        bank, part = 'bank0C', scene_field_build.PART
    spans = model_placement_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes())
    ranges = [[expected['rom_start'] + a, expected['rom_start'] + a + len(data)] for a, data in spans]
    return prepare_rebuilt_ranges(rom[expected['rom_start']:expected['rom_end']], expected,
        source=source, packed=packed, fresh_spans=spans, hashes=hashes,
        key='model-placements-' + bank, name='model-placements/' + bank,
        linked=ROOT / ('build/us/assets/' + part + '.o'), ranges=ranges,
        read_hashes=hashes_now, output=output)


def prepare_model_placements(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    prop_rom, reviewed = asset_directory_build.reviewed_directories(ROOT)
    scene_rom, scene, _ = scene_field_build.reviewed_bank(ROOT)
    if prop_rom != rom or scene_rom != rom:
        raise ValueError('model placement reference differs from validated ROM')
    props, _ = next(row for row in reviewed if row[0]['key'] == 'bank0B')
    build_rebuilt_objects(['build/us/assets/' + props['part'] + '.o',
                          'build/us/assets/' + scene_field_build.PART + '.o'], 'model placements', output)
    pairs = [prepare_model_placement_object(rom, props, output=output, props=True),
             prepare_model_placement_object(rom, scene, output=output, props=False)]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_scene_structure_object(rom: bytes, expected: dict, *, output: Path, family: str) -> tuple[dict, dict]:
    source = scene_field_build.INPUT_DIRECTORY
    directory = ROOT / source
    def hashes_now():
        return scene_field_build.input_hashes(directory, expected, include_model_placements=True, include_scene_structures=True)
    packed, _, hashes = scene_field_build.packed_bank(directory, expected, include_model_placements=True, include_scene_structures=True)
    spans = scene_structure_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes(), family)
    ranges = [[expected['rom_start'] + a, expected['rom_start'] + a + len(data)] for a, data in spans]
    return prepare_rebuilt_ranges(rom[expected['rom_start']:expected['rom_end']], expected,
        source=source, packed=packed, fresh_spans=spans, hashes=hashes,
        key='scene-' + family, name='scenes/' + family,
        linked=ROOT / ('build/us/assets/' + scene_field_build.PART + '.o'), ranges=ranges,
        read_hashes=hashes_now, output=output)


def prepare_scene_structures(rom: bytes, *, output: Path) -> tuple[list[dict], list[dict]]:
    checked, expected, _ = scene_field_build.reviewed_bank(ROOT)
    if checked != rom:
        raise ValueError('scene structure reference differs from validated ROM')
    build_rebuilt_objects(['build/us/assets/' + scene_field_build.PART + '.o'], 'scene structures', output)
    pairs = [prepare_scene_structure_object(rom, expected, output=output, family=family)
             for family in scene_structure_inputs.FAMILIES]
    pairs += [prepare_scene_layout_object(rom, expected, output=output, family=family)
              for family in scene_layout_inputs.FAMILIES]
    return [unit for unit, _ in pairs], [item for _, item in pairs]


def prepare_scene_layout_object(rom: bytes, expected: dict, *, output: Path, family: str) -> tuple[dict, dict]:
    """A unit derived from the scene structure sources; it owns ranges but no source file."""
    source = scene_field_build.INPUT_DIRECTORY
    directory = ROOT / source
    def hashes_now():
        return scene_field_build.input_hashes(directory, expected, include_model_placements=True, include_scene_structures=True)
    packed, _, hashes = scene_field_build.packed_bank(directory, expected, include_model_placements=True, include_scene_structures=True)
    spans = scene_layout_inputs.encoded(directory, expected, (directory / 'backing.bin').read_bytes(), family)
    ranges = [[expected['rom_start'] + a, expected['rom_start'] + a + len(data)] for a, data in spans]
    return prepare_rebuilt_ranges(rom[expected['rom_start']:expected['rom_end']], expected,
        source=source, packed=packed, fresh_spans=spans, hashes=hashes,
        key='scene-' + family, name='scenes/' + family,
        linked=ROOT / ('build/us/assets/' + scene_field_build.PART + '.o'), ranges=ranges,
        read_hashes=hashes_now, output=output)
