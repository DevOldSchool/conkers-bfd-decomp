"""Matching and linked completion for maintained original assembly source."""
from pathlib import Path
import subprocess
import re

from candidate_tables import Object32
import linked_aliases
import rom_span

import objdiff_targets
import original_asm
import prepare_nonmatching_asm
import project_state as state


# Overlays whose reviewed original-assembly units may carry maintained source.
MAINTAINED_OVERLAYS = ('debugger', 'main', 'game')


def maintained_source(spec_source: str) -> Path:
    """The maintained assembly beside a unit's inventory scaffold."""
    return Path(spec_source).with_suffix('.s')


def linked_object(spec: dict) -> str:
    """The runtime linker input the canonical map builds for this unit.

    A debugger unit is named in the map; a main unit is the unnamed ``asm``
    entry at its ROM offset, which the build names after that offset; a GAME
    unit is the object the integrated GAME link takes for its source.
    """
    if spec.get('overlay', 'debugger') == 'main':
        return f"build/us/asm/us/{spec['start']:X}.o"
    if spec.get('overlay') == 'game':
        return 'build/game-integrated/us/' + str(maintained_source(spec['source']).with_suffix('.o'))
    return 'build/us/asm/us/' + str(maintained_source(spec['source']).relative_to('src').with_suffix('.o'))


def own_data_placement(root: Path, spec: dict) -> dict[str, int]:
    """Reviewed link address of a GAME unit's own .data and .rodata, from the checked-in link script.

    The integrated link places such a section by name and asserts its size
    (config/game/us-rodata.ld). A maintained file that defines the section is
    linked alone with it at that address, so that the code's references to
    its own data resolve as they do in the image.
    """
    if spec.get('overlay') == 'main':
        # A main unit is linked as the object named after its ROM offset. The
        # canonical map links its data from that object by the same name
        # (`{start: 0x2C0C0, type: .rodata, name: 6240}`), so the address is the
        # map's; the build's ROM comparison checks the bytes.
        profile = root / 'config/profiles/us.yaml'
        found = re.findall(r'^\s*-\s*\{start:\s*(0x[0-9A-Fa-f]+),\s*type:\s*(\.\w+),\s*name:\s*'
                           + f"{spec['start']:X}" + r'\b[^}]*\}\s*$',
                           profile.read_text(), re.M) if profile.is_file() else []
        return {section: 0x80000000 + int(address, 16) for address, section in found}
    if spec.get('overlay') != 'game':
        return {}
    script = root / 'config/game/us-rodata.ld'
    unit = Path(spec['source']).stem
    text = script.read_text() if script.is_file() else ''
    placements = {}
    # The unit's own .data is placed under a name that ends in _data, its own
    # .rodata (the constants a maintained file's routines load) under the
    # unit's name alone. Each is one whole section of the unit's object.
    for section, name in (('.data', r'\w+_data'), ('.rodata', r'\w+')):
        found = re.findall(r'\.game_rodata_' + name + r' (0x[0-9A-Fa-f]+) \(INFO\) : SUBALIGN\(4\) \{ \*'
                           + re.escape(unit) + r'\.o\(' + re.escape(section) + r'\) \}', text)
        if len(found) > 1:
            raise ValueError(f'{unit}: {len(found)} whole-section placements of {section} in {script.name}')
        if found:
            placements[section] = int(found[0], 16)
    return placements


OWNED_TEXT_TAIL = re.compile(
    r'\s*-\s*\{start:\s*(0x[0-9A-Fa-f]+),\s*type:\s*\.data,\s*name:\s*([^,}\s]+),\s*'
    r'linker_section_order:\s*\.text,\s*linker_section:\s*\.text\}\s*')


def owned_text_tail(root: Path, spec: dict) -> int | None:
    """Start of the data that ends a GAME unit's own text, when the map records it.

    A hand-written object may end with data in its text section (a table its
    routines index). The checked-in map records that with one entry: the
    unit's own name again, taking the object's ``.text``. It is accepted only
    as the next entry after the unit's ``c`` entry (comment lines may lie
    between). The registered routines then stop at that address and the unit
    runs on to the next map boundary.

    Nothing here can tell data from code behind that address: that the tail
    is data, and not an unregistered routine, rests on the review of the map
    entry. Its bytes are compared with the ROM like the rest of the object.
    """
    if spec.get('overlay') != 'game':
        return None
    name = spec['source'].removeprefix('src/').removesuffix('.c')
    path = root / 'config/game/us.yaml'
    lines = [line for line in (path.read_text(encoding='utf-8') if path.is_file() else '').splitlines()
             if line.strip() and not line.lstrip().startswith('#')]
    found = []
    for index, line in enumerate(lines):
        match = OWNED_TEXT_TAIL.fullmatch(line)
        if not match or match[2] != name:
            continue
        own = re.fullmatch(r'\s*-\s*\[(0x[0-9A-Fa-f]+),\s*c,\s*' + re.escape(name) + r'\]\s*',
                           lines[index - 1]) if index else None
        found.append(int(match[1], 16) if own and int(own[1], 16) == spec['start'] else None)
    if len(found) != 1 or found[0] is None or not spec['start'] < found[0] < spec['end'] or found[0] % 4:
        return None
    return found[0]


def linked_unit_text(path: Path, obj: Object32, members: list[tuple[str, int]], start: int,
                     size: int, symbols: dict[str, int], output: Path,
                     placements: dict[str, int] | None = None, tail: int | None = None) -> bytes:
    """Link a unit of several routines alone at its address and return its text.

    The single-routine proof admits one function and its padding. A unit with
    several members is one text section instead: every member must be defined
    once, in that section, at its registered offset, and the section must be
    exactly the unit.
    """
    text = [index for index, section in enumerate(obj.sections)
            if section[1] == 1 and section[2] & 4 and len(obj.section(index))]
    if len(text) != 1 or len(obj.section(text[0])) != size or size % 4:
        raise ValueError('maintained assembly unit is not one text section of the reviewed extent')
    for name, offset in members:
        found = [s for table in obj.symbols.values() for s in table if s[0] == name]
        if len(found) != 1 or found[0][3] != text[0] or found[0][1] != offset:
            raise ValueError('maintained assembly member is not at its registered address: ' + name)
    if tail is not None:
        # The data that ends the text starts at a label of its own. (Its bytes
        # are compared with the ROM below like the rest of the section; the
        # report's reference may count them in the last routine's symbol.)
        if not any(s[0] and s[3] == text[0] and s[1] == tail
                   for table in obj.symbols.values() for s in table):
            raise ValueError('maintained assembly unit does not label its text data')
    names = obj.section(int.from_bytes(obj.data[50:52], 'big'))
    allocated = {names[section[0]:names.index(b'\0', section[0])].decode('ascii') for section in obj.sections
                 if section[1] in (1, 8) and section[2] & 2 and section[5]} - {'.text', '.reginfo', '.MIPS.abiflags'}
    if allocated != set(placements or {}):
        raise ValueError('maintained assembly unit has an allocated section without a reviewed placement')
    placed = ''.join(f" {name} 0x{address:X} : {{ *({name}) }}" for name, address in sorted((placements or {}).items()))
    script = output.with_suffix('.ld')
    script.write_text(f"SECTIONS {{ .text 0x{start:X} : SUBALIGN(4) {{ *(.text) }}{placed} }}\n"
                      + ''.join(f'{name} = 0x{value:X};\n' for name, value in sorted(symbols.items())))
    subprocess.run(['mips-linux-gnu-ld', '-T', str(script), '-o', str(output.with_suffix('.elf')),
                    str(path)], check=True, capture_output=True, text=True)
    subprocess.run(['mips-linux-gnu-objcopy', '-O', 'binary', '--only-section=.text',
                    str(output.with_suffix('.elf')), str(output.with_suffix('.bin'))],
                   check=True, capture_output=True, text=True)
    payload = output.with_suffix('.bin').read_bytes()
    if len(payload) != size:
        raise ValueError('linked maintained assembly unit is truncated')
    return payload


def prepare_candidate(spec: dict, root: Path, output: Path) -> dict:
    """Freshly assemble maintained source and prove its full allocated ROM span."""
    overlay = spec.get('overlay', 'debugger')
    source = Path(spec['source']).with_suffix('.s')
    if source.is_absolute() or '..' in source.parts or not source.parts or source.parts[0] != 'src':
        raise ValueError('maintained assembly must be a repository source')
    path = root / source
    if not path.is_file() or path.is_symlink():
        raise ValueError('maintained assembly source is missing or indirect')
    directory = output / spec['key']
    directory.mkdir(parents=True, exist_ok=True)
    candidate = directory / 'base.o'
    with (directory / 'maintained-assembly.log').open('w') as log:
        subprocess.run(['make', '--no-print-directory', 'assemble-maintained', 'PROFILE=us',
                        'MAINTAINED_SOURCE=' + str(source),
                        'MAINTAINED_OBJECT=' + str(candidate)],
                       cwd=root, stdout=log, stderr=log, check=True)
    size = spec['end'] - spec['start']
    placements = own_data_placement(root, spec)
    if placements:
        # text_extent refuses any other allocated section. A unit whose own
        # .data has a reviewed link address is measured by its one text
        # section; linked_unit_text then requires exactly the placed sections.
        measured = Object32(candidate.read_bytes())
        text = [index for index, section in enumerate(measured.sections)
                if section[1] == 1 and section[2] & 4 and section[5]]
        extent = len(measured.section(text[0])) if len(text) == 1 else -1
    else:
        extent = objdiff_targets.text_extent(candidate.read_bytes())
    if extent != size:
        raise ValueError('maintained assembly does not cover the full reviewed extent')
    linked = linked_object(spec)
    if candidate.read_bytes() != (root / linked).read_bytes():
        raise ValueError('maintained assembly differs from the actual runtime linker input')
    obj = Object32(candidate.read_bytes())
    code, base, rom_hash = (rom_span.debugger_code(root) if overlay == 'debugger'
                            else rom_span.code_image(root, overlay))
    start = spec['start'] + objdiff_targets.origin(overlay)
    declared = original_asm.declared_symbols(root, False)
    if overlay == 'game':
        game_symbols = root / 'config/symbols/game-us.txt'
        if game_symbols.is_file():
            declared = {**declared, **{name: int(address, 16) for name, address in re.findall(
                r'^([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+);', game_symbols.read_text(), re.M)}}
    undefined = {name for symbols in obj.symbols.values()
                 for name, _, _, section in symbols if name and section == 0}
    definitions = {}
    for name in undefined:
        if name in declared:
            definitions[name] = declared[name]
        elif re.fullmatch(r'D_[0-9A-Fa-f]{8}', name):
            # The canonical debugger C data uses address labels. Resolve the
            # literal address exactly; the complete linked ROM bytes must match.
            definitions[name] = int(name[2:], 16)
        elif overlay == 'game' and re.fullmatch(r'jtbl_[0-9A-Fa-f]{8}(?:_[A-Za-z0-9]+)?', name):
            # The reference's name for a table address; original_asm.verify
            # resolves it the same way.
            definitions[name] = int(name[5:13], 16)
        elif overlay in ('main', 'game') and re.fullmatch(r'func_[0-9A-Fa-f]{8}', name):
            # Main assembly calls and jumps to address-named routines outside
            # its own object. The same rule applies: the linked bytes decide.
            definitions[name] = int(name[5:], 16)
        elif overlay == 'main' and re.fullmatch(r'D_[0-9A-Fa-f]{1,7}', name):
            # The raw main split also names literal constants this way (for
            # example D_63FFFF); original_asm.verify resolves them the same.
            definitions[name] = int(name[2:], 16)
        else:
            raise ValueError('maintained assembly has an unreviewed external symbol: ' + name)
    offsets = spec.get('original_asm_member_offsets')
    tail = owned_text_tail(root, spec)
    if len(spec['original_asm_members']) == 1 and not placements and tail is None:
        payload = linked_aliases.linked_span(candidate, obj, spec['original_asm_members'][0],
            start, size, definitions, directory / 'maintained-linked', reference=False, padding=True)
    else:
        if not offsets or len(offsets) != len(spec['original_asm_members']):
            raise ValueError('maintained assembly unit needs the registered offset of every member')
        payload = linked_unit_text(candidate, obj, list(zip(spec['original_asm_members'], offsets)),
            start, size, definitions, directory / 'maintained-linked', placements=placements,
            tail=None if tail is None else tail - spec['start'])
    expected = code[start - base:start - base + size]
    proof = objdiff_targets.verify_linked_bytes(payload, expected, f'maintained {overlay} assembly')
    data_proof = {}
    if overlay == 'main' and placements:
        # The unit's own data, linked at its reviewed address in the same
        # link, must equal the ROM in every byte.
        import main_private_data
        from elf_sections import sections
        rom = main_private_data.validated_rom(root)
        linked_sections = sections((directory / 'maintained-linked.elf').read_bytes(), 2)
        for name, address in sorted(placements.items()):
            header, linked_data = linked_sections[name]
            offset = address - 0x80000000
            if header[3] != address or not linked_data or linked_data != rom[offset:offset + len(linked_data)]:
                raise ValueError(f'maintained main assembly data differs from the US ROM: {name}')
            data_proof[name] = {'address': address, 'bytes': len(linked_data), 'matches_original': True}
    return {'assembly_source': source.as_posix(),
            'base_path': candidate.relative_to(output).as_posix(),
            'base_sha256': objdiff_targets.sha256(candidate),
            'candidate_origin': 'maintained_original_assembly',
            'maintained_assembly_proof': {**proof, 'rom_sha1': rom_hash},
            **({'maintained_data_proof': data_proof} if data_proof else {}),
            'maintained_source_inputs': {source.as_posix(): objdiff_targets.sha256(path)},
            'maintained_linked_inputs': {linked: objdiff_targets.sha256(root / linked)}}


def qualify(spec: dict, runtime_inputs: dict, root: Path, *, output: Path | None = None) -> dict:
    overlay = spec.get('overlay')
    if spec.get('kind') != 'original_asm' or overlay not in MAINTAINED_OVERLAYS or not runtime_inputs:
        raise ValueError('original assembly completion needs a verified runtime image of its overlay')
    functions = state.load_json(state.FUNCTIONS_FILE)['functions']
    by_id = {f['symbol']: f for f in functions}
    members = [by_id[name] for name in spec['original_asm_members']]
    start, end = spec['start'], spec['end']
    cursor = start + objdiff_targets.origin(overlay)
    offsets = []
    for member in members:
        offsets.append(cursor - start - objdiff_targets.origin(overlay))
        original_asm.validate_metadata(member)
        region = member['regions']['us']
        if (member.get('overlay') != overlay or member['source'] != spec['source']
                or region['state'] != 'original_asm' or int(region['vram'], 0) != cursor):
            raise ValueError('original assembly members do not cover the complete unit')
        cursor += region['size_bytes']
    if cursor != end + objdiff_targets.origin(overlay) and (
            owned_text_tail(root, spec) != cursor - objdiff_targets.origin(overlay)):
        # The routines must reach the end of the unit, or stop exactly where
        # the map records the data that ends the unit's own text.
        raise ValueError('original assembly members do not cover the complete unit')
    entries = state.mapped_subsegments('us', overlay)
    position = next((i for i, (offset, _, _) in enumerate(entries) if offset == start), None)
    # A main unit is an unnamed asm entry; a debugger unit is an asm entry named
    # after its source; a GAME unit is the c entry of its own source, whose
    # object the integrated link builds from the maintained file instead.
    name = None if overlay == 'main' else spec['source'].removeprefix('src/').removesuffix('.c')
    kind = 'c' if overlay == 'game' else 'asm'
    following = None
    if position is not None:
        following = (entries[position + 1][0] if position + 1 < len(entries)
                     else state.validate_code_ranges(state.load_json(state.OVERLAYS_FILE))[overlay]['us'][1])
    if (position is None or tuple(entries[position][1:]) != (kind, name) or following != end):
        raise ValueError('original assembly completion needs its exact canonical ASM placement')
    prepare_nonmatching_asm.materialize('us', spec['source'])
    proofs = {}
    reference_inputs = {}
    source_inputs = {spec['source']: objdiff_targets.sha256(root / spec['source'])}
    for member in members:
        proof = original_asm.verify(root, member)
        original_asm.require_unchanged_span(member, proof)
        proofs[member['symbol']] = proof
        path = state.nonmatching_asm_path(member['source'], member['regions']['us']['symbol'])
        reference_inputs[Path(path).as_posix()] = objdiff_targets.sha256(root / path)
    candidate = prepare_candidate({**spec, 'original_asm_member_offsets': offsets}, root,
                                  output or root / 'build/us/objdiff-report')
    source_inputs.update(candidate.pop('maintained_source_inputs'))
    linked_inputs = candidate.pop('maintained_linked_inputs')
    return {**candidate, 'complete': True, 'original_asm_completion_verified': True,
            'original_asm_proofs': proofs,
            'completion_reason': 'Maintained original assembly matches the full ROM span and actual runtime input',
            'source_inputs': source_inputs,
            'reference_inputs': reference_inputs,
            'linked_inputs': {**runtime_inputs, **linked_inputs}}
