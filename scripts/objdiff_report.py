#!/usr/bin/env python3
"""Build a US CPU-code and initialized-data project for native objdiff report generation.

References come from independently assembled splat full-disassembly units.
Their linked code bytes must reproduce the original US CPU-code ranges. Missing implementations stay
in the denominator. All bounded font, flat and indexed asset storage is included;
unreconstructed storage has no candidate. BSS, RSP and unassigned ROM regions are excluded.
"""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import time
import zipfile

from build_jobs import job_count
from profile_config import load_profile

import asset_receipts
import compile_c
import data_boundaries
import diff
import font_assets
import main_private_data
try:
    from scripts import rzip_archive
except ModuleNotFoundError:
    import rzip_archive
import objdiff
import objdiff_candidate
import objdiff_game_candidate
import objdiff_data_targets
import objdiff_storage
import objdiff_snapshot
import objdiff_sdk_metadata
import objdiff_sdk_pointers
import objdiff_ownership
import objdiff_padding
import objdiff_targets
import objdiff_original_asm
import objdiff_rsp
import project_state as state

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = ROOT / 'build/us/objdiff-report'


def partition(start: int, end: int, owned: list[dict], boundaries: list[int]) -> list[dict]:
    """Cover a code range exactly once; never let raw gaps disappear."""
    result = []
    cursor = start
    for unit in sorted(owned, key=lambda u: u['start']) + [{'start': end, 'end': end}]:
        left, right = unit['start'], unit['end']
        if left < cursor or right > end or right < left:
            raise ValueError(f'overlapping/out-of-range report unit at {left:#x}:{right:#x}')
        cuts = [cursor] + sorted({x for x in boundaries if cursor < x < left}) + [left]
        for a, b in zip(cuts, cuts[1:]):
            if a != b:
                result.append({'start': a, 'end': b, 'kind': 'unassigned'})
        if left != right:
            result.append(unit)
        cursor = right
    if sum(u['end'] - u['start'] for u in result) != end - start:
        raise ValueError('report plan does not cover code range')
    return result


def plan() -> list[dict]:
    functions = state.load_json(state.FUNCTIONS_FILE)['functions']
    units = state.load_json(state.SOURCE_UNITS_FILE)['source_units']
    by_id = {f['symbol']: f for f in functions}
    ranges = state.validate_code_ranges(state.load_json(state.OVERLAYS_FILE))
    result = []
    for overlay in state.OVERLAYS:
        start, end = ranges[overlay]['us']
        owned = []
        for unit in units:
            members = [by_id[name] for name in unit['functions']]
            if members[0].get('overlay', 'main') != overlay:
                continue
            region = unit['regions']['us']
            # Only a unit with maintained assembly source is a candidate.
            # Debugger units always were; a main unit joins when its source exists.
            retained = all(m['regions']['us']['state'] == 'original_asm' for m in members) and (
                overlay == 'debugger' or (overlay in ('main', 'game') and (
                    ROOT / objdiff_original_asm.maintained_source(unit['source'])).is_file()))
            owned.append({'start': int(region['start'], 0), 'end': int(region['end'], 0),
                          'kind': 'original_asm' if retained else 'source', 'source': unit['source'],
                          'complete': unit['integration'] == 'c',
                          **({'original_asm_members': unit['functions']} if retained else {})})
        entries = state.mapped_subsegments('us', overlay)
        for pos, (offset, kind, name) in enumerate(entries):
            if kind != 'lib' or not start <= offset < end:
                continue
            fields = [field.strip() for field in (name or '').split(',')]
            if len(fields) != 3 or fields[-1] != '.text':
                continue
            following = next((s for s, _, _ in entries[pos + 1:] if s > offset), end)
            if fields[0] == objdiff_rsp.ARCHIVE:
                # The main range ends inside the second RSP member; only the
                # part inside the range is counted and compared.
                owned.append({'start': offset, 'end': min(end, following), 'kind': 'rsp',
                              'archive': fields[0], 'member': fields[1] + '.o', 'complete': True,
                              'assembly_source': objdiff_rsp.member_source(ROOT, fields[1] + '.o')})
                continue
            owned.append({'start': offset, 'end': min(end, following), 'kind': 'sdk',
                          'archive': fields[0], 'member': fields[1] + '.o', 'complete': True})
        for item in partition(start, end, owned, [s for s, _, _ in entries]):
            item['overlay'] = overlay
            item['key'] = f'{overlay}/{item["start"]:06X}'
            result.append(item)
    return result


def symbol_mappings(target: dict, candidates: dict) -> dict:
    """Pair each target function with the member's symbol at the same address.

    A candidate of the same name needs no entry, unless it is a zero-size weak
    alias: bzero.s defines bzero as an alias of _bzero, and objdiff cannot
    compare a function with a symbol of no size.
    """
    mappings = {}
    for name, symbol in target.items():
        if candidates.get(name, {}).get('size') or not symbol['size']:
            continue
        names = [n for n, s in candidates.items() if s['address'] == symbol['address']
                 and s['size'] > 0 and not s['hidden']]
        if len(names) == 1:
            mappings[name] = names[0]
    return mappings


def elf_text_symbols(path: Path) -> dict:
    data = path.read_bytes()
    if data[:6] != b'\x7fELF\x01\x02' or struct.unpack_from('>HH', data, 16) != (1, 8):
        raise ValueError(f'expected ELF32 MIPS object: {path}')
    shoff = struct.unpack_from('>I', data, 32)[0]
    size, count, names_index = struct.unpack_from('>HHH', data, 46)
    if size != 40:
        raise ValueError('unexpected ELF section header size')
    sections = [struct.unpack_from('>10I', data, shoff + i * size) for i in range(count)]
    strings = sections[names_index]
    names = data[strings[4]:strings[4]+strings[5]]
    text_sections = {i for i, s in enumerate(sections) if names[s[0]:].split(b'\0', 1)[0] == b'.text'}
    result = {}
    for section in sections:
        if section[1] != 2:
            continue
        strings = sections[section[6]]
        names = data[strings[4]:strings[4]+strings[5]]
        for offset in range(section[4], section[4] + section[5], 16):
            name, address, length, info, visibility, index = struct.unpack_from('>IIIBBH', data, offset)
            name = names[name:].split(b'\0', 1)[0].decode()
            if index in text_sections and name and info & 15 in (0, 2):
                result[name] = {'address': address, 'size': length, 'type': info & 15,
                                'hidden': visibility & 3 == 2}
    return result


def digest_files(paths: list[Path]) -> str:
    digest = hashlib.sha256()
    for path in sorted(paths):
        digest.update(str(path.relative_to(ROOT)).encode() + b'\0' + path.read_bytes())
    return digest.hexdigest()


def prepare_data() -> tuple[list[dict], list[dict], dict]:
    """Prepare initialized CPU data directly for the artifact CI publishes.

    Independently linked references cover all loaded initialized data.
    Separate data units preserve the existing code denominator.
    Native perfect matches are measured; placement alone grants no completion.
    """
    directory = OUTPUT / 'data'
    directory.mkdir(parents=True, exist_ok=True)
    audit = data_boundaries.audit(ROOT)
    rom = main_private_data.validated_rom(ROOT)
    built, proofs = [], {}
    for overlay in state.OVERLAYS:
        current, proofs[overlay] = objdiff_data_targets.prepare_targets(
            audit['images'][overlay], rom, overlay=overlay, output=directory)
        built.extend(current)
    config = objdiff_data_targets.prepare_candidates(built, output=directory)
    # Zero end padding that a unit's own object produces: docs/objdiff.md.
    scanned = objdiff_padding.prepare(built, config, output=directory, root=ROOT)
    for item, unit in zip(config, built, strict=True):
        unit.update(key='data/' + unit['key'], report_code_bytes=0,
                    report_data_bytes=unit['size'])
        for field in ('target_path', 'base_path'):
            if field in unit:
                unit[field] = 'data/' + unit[field]
                item[field] = unit[field]
        if unit.get('compile_error'):
            unit['compile_error'] = 'data/' + unit['compile_error']
        item['metadata']['progress_categories'] = [unit['overlay'], 'data']
        if unit.get('padding_proof'):
            item['metadata']['progress_categories'].append(objdiff_padding.category(unit['padding_proof']))
        if unit.get('source'):
            item['metadata']['source_path'] = unit['source']
    return built, config, {
        'object_padding': objdiff_padding.summary(built, scanned),
        'expected_data_bytes': sum(i['loaded_bytes'] for i in audit['images'].values()),
        'mapped_data_bytes': sum(i['mapped_bytes'] for i in audit['images'].values()),
        'unassigned_data_bytes': sum(i['unassigned_bytes'] for i in audit['images'].values()),
        'data_target_verification': proofs,
        'data_rom_sha1': audit['rom_sha1'],
    }


def prepare_font() -> tuple[dict, dict]:
    """Credit the editable font only when the actual ROM build input matches."""
    rom = main_private_data.validated_rom(ROOT)
    unit, item = objdiff_data_targets.prepare_font(rom, output=OUTPUT)
    profile = load_profile(ROOT / 'config/profiles/us.yaml')
    segments = profile['segments']
    index = next(i for i, s in enumerate(segments) if isinstance(s, dict) and s.get('name') == 'font_rle')
    following = segments[index + 1]
    end = following['start'] if isinstance(following, dict) else following[0]
    if (segments[index]['type'] != 'group' or segments[index]['start'] != unit['rom_start']
            or end != unit['rom_end']):
        raise ValueError('font report range differs from canonical YAML build placement')
    unit.update(report_code_bytes=0, report_data_bytes=unit['size'],
                complete=unit['literal_payload_matches_rom'])
    item['metadata']['complete'] = unit['complete']
    item['metadata']['progress_categories'] = ['data']
    return unit, item


def prepare_textures() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_textures(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_models() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_models(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_sprites() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_sprites(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_animation_clips() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_animation_clips(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_scene_fields() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_scene_fields(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_scene_volumes() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_scene_volumes(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_animation_bank() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_animation_bank(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_routes() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_routes(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_visibility() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_visibility(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_animation_controls() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_animation_controls(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_asset_directories() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_asset_directories(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_model_alignment() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_model_alignment(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_save_layout() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_save_layout(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_camera_tracks() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_camera_tracks(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_morph_target() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_morph_target(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_menu_text() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_menu_text(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_scene_headers() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_scene_headers(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_spawn_records() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_spawn_records(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_character_defaults() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_character_defaults(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_chapter_scenes() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_chapter_scenes(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_actor_sounds() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_actor_sounds(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_backdrop_tiles() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_backdrop_tiles(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_small_storage() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_small_storage(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_navigation_variants() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_navigation_variants(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_audio_bank17_layout() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_audio_bank17_layout(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_model_placements() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_model_placements(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_scene_structures() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_scene_structures(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_direct_models() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_direct_models(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_duplicate_models() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_duplicate_models(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_unreferenced_normal_models() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_unreferenced_normal_models(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_bank_indexes() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_bank_indexes(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_dialogue() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_dialogue(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_collision_controls() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_collision_controls(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_animation_programs() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_animation_programs(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_mp3_layout() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_mp3_layout(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_scripts() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_scripts(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_events() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_events(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_morphs() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_morphs(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_mp3_spectral() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_mp3_spectral(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_mp3_tables() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_mp3_tables(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_sequences() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_sequences(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_adpcm() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_adpcm(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_sound_bank() -> tuple[list[dict], list[dict]]:
    return objdiff_data_targets.prepare_sound_bank(main_private_data.validated_rom(ROOT), output=OUTPUT)


def prepare_storage(rebuilt: list[dict], configs: list[dict]) -> tuple[list[dict], list[dict], dict]:
    return objdiff_storage.prepare(main_private_data.validated_rom(ROOT),
                                   font_assets.load_layout('us'),
                                   rebuilt, configs, output=OUTPUT)


def runtime_from_data(units: list[dict], overlay: str = 'debugger') -> dict[str, str]:
    """Reuse the fresh ROM proof of the runtime image established by data preparation.

    Main and the debugger are linked into one image, conker.us.elf. Debugger
    data preparation rebuilds that image, checks it against the ROM and records
    its hash on each of its source placements. A main unit is part of the same
    image, so it reuses exactly that proof; no other overlay has one.
    """
    if overlay == 'game':
        return game_runtime_proof()
    if overlay not in ('debugger', 'main'):
        raise ValueError(f'no runtime image proof exists for {overlay} original assembly')
    path = 'build/us/original-assets/conker.us.elf'
    owners = [u for u in units if u.get('overlay') == 'debugger'
              and u.get('kind') == 'source_placement']
    proofs = {u.get('linked_inputs', {}).get(path) for u in owners}
    if (not owners or any(not u.get('data_completion_verified') for u in owners)
            or None in proofs or len(proofs) != 1):
        raise ValueError(f'original assembly requires the fresh {overlay} data runtime proof')
    return {path: proofs.pop()}


def debugger_runtime_from_data(units: list[dict]) -> dict[str, str]:
    return runtime_from_data(units, 'debugger')


def game_runtime_proof() -> dict[str, str]:
    """Fresh ROM proof of the integrated GAME code image.

    The GAME overlay is its own link. Refresh it through the build, which
    stops unless the linked code equals the ROM's, then compare the linked
    code with the checksum-validated GAME code here as well, so that the proof
    does not rest on the build's message alone.
    """
    import rom_span
    objdiff_data_targets.run_logged(
        ['make', '--silent', '--jobs', str(objdiff_data_targets.job_count()), 'game-integrated', 'PROFILE=us'],
        OUTPUT / 'game-original-asm-runtime-build.log')
    directory = ROOT / 'build/game-integrated/us'
    image, elf = directory / 'conker.game.us.integrated.bin', directory / 'conker.game.us.integrated.elf'
    code, _, _ = rom_span.game_code(ROOT)
    if not image.is_file() or not elf.is_file() or image.read_bytes() != code:
        raise ValueError('original assembly requires the fresh integrated GAME code proof')
    return {path.relative_to(ROOT).as_posix(): objdiff_targets.sha256(path) for path in (elf, image)}


def ensure_reference() -> None:
    """Prepare the raw reference split a fresh or cleaned checkout lacks.

    Original-assembly proofs materialize snippets from it, and the integrated
    GAME build behind linked data completion stages retained nonmatching
    assembly from it. Prepare it once, before the data step and before worker
    threads read it, as the registration commands do.
    """
    if (ROOT / 'reference/us/asm/debugger/debugger.s').is_file():
        return
    OUTPUT.mkdir(parents=True, exist_ok=True)
    with (OUTPUT / 'reference-prepare.log').open('w') as log:
        subprocess.run(['make', 'prepare-reference', 'PROFILE=us'],
                       cwd=ROOT, stdout=log, stderr=log, check=True)
    if not (ROOT / 'reference/us/asm/debugger/debugger.s').is_file():
        raise ValueError('reference preparation did not produce the debugger split')


def canonical_debugger_candidates(units: list[dict], configs: list[dict]) -> None:
    """Expose anonymous IDO switch tables and literals on comparison copies.

    Only completed debugger source owners qualify. Names and table destinations
    come from candidate instructions/relocations and runtime anchors, never the
    reference. The actual linker input stays unchanged; both copies must link to
    the runtime ELF bytes. Owners without anonymous references keep their base.
    """
    runtime_path = 'build/us/original-assets/conker.us.elf'
    for unit, config in zip(units, configs, strict=True):
        if not (unit.get('overlay') == 'debugger' and unit.get('source') and unit.get('data_ranges')
                and unit.get('complete') and unit.get('data_completion_verified')
                and unit.get('base_path')):
            continue
        runtime = (ROOT / runtime_path).read_bytes()
        if unit.get('linked_inputs', {}).get(runtime_path) != hashlib.sha256(runtime).hexdigest():
            raise ValueError('debugger comparison copy requires the fresh runtime ELF proof')
        raw_path = OUTPUT / unit['base_path']
        raw = raw_path.read_bytes()
        bases = objdiff_candidate.linked_section_bases(raw, runtime)
        canonical, proof = objdiff_candidate.canonicalize(raw, bases)
        if canonical == raw:
            continue
        directory = OUTPUT / 'owned' / unit['key']
        directory.mkdir(parents=True, exist_ok=True)
        path = directory / 'base.o'
        path.write_bytes(canonical)
        proof['linked_bytes'] = objdiff_candidate.verify_linked_copies(
            raw_path, path, runtime, bases, directory / 'link-proof')
        unit['comparison_copy'] = {'raw_base_path': unit['base_path'],
                                   'raw_base_sha256': hashlib.sha256(raw).hexdigest(), **proof}
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


def linked_game_placement(span: dict, manifest: dict, linked: str, digest: str) -> bool:
    """The data range is a linked range of the verified GAME data image, taken from this object."""
    placed = manifest['by_placement'].get((span['start'], span.get('output')))
    return not (placed is None or span.get('kind') != 'external_payload' or span.get('linker_mode') != 'INFO'
                or placed.get('kind') != 'source' or placed['size'] != span['size']
                or placed['sha256'] != span['sha256'] or placed['input_selector'] != span['input_selector']
                or placed['object'] != linked or placed['object_sha256'] != digest)


def game_assembly_unit(unit: dict) -> bool:
    """A GAME data unit whose candidate is the object assembled from its maintained file.

    Data that only a maintained assembly file can define (tables of labels
    inside a routine) has no C definition to compile:
    ``objdiff_data_targets.prepare_candidates`` takes the object of the
    integrated link for the sources in ``GAME_ASSEMBLY_DATA``. The routine
    itself is the file's own original-assembly unit, so this unit holds the
    data alone.
    """
    return (unit.get('overlay') == 'game' and unit.get('kind') == 'external_payload'
            and unit.get('candidate_origin') == 'actual_build_object' and bool(unit.get('source'))
            and objdiff_data_targets.maintained_game_object(ROOT / unit['source']) is not None)


def game_assembly_refusal(unit: dict) -> str | None:
    """Why a data unit of a source in ``GAME_ASSEMBLY_DATA`` gets no copy of its assembled object, or None.

    The C scaffold of such a source defines none of the data, so nothing but
    `game_assembly_unit` compares it. A unit of that source that holds data
    and is not selected (another ``kind`` or ``candidate_origin`` than
    ``objdiff_data_targets.prepare_candidates`` and
    ``objdiff_ownership.group_units`` leave today, a ``source`` that still
    names the ``.s`` file, a missing file or candidate) would keep its raw
    candidate with no trace; the caller records this reason instead.

    None for a selected unit, for any other source, and for a unit without
    data ranges: the routine of the file is its own original-assembly unit
    under the same source and has no data to compare.
    """
    source = unit.get('source') or ''
    listed = Path(source).with_suffix('.c').as_posix() if source else ''
    if listed not in objdiff_data_targets.GAME_ASSEMBLY_DATA or not unit.get('data_ranges'):
        return None
    if source != listed:
        reason = f'its source is {source}, not the listed {listed}'
    elif unit.get('overlay') != 'game':
        reason = f"its overlay is {unit.get('overlay')}, not game"
    elif unit.get('kind') != 'external_payload':
        reason = f"its kind is {unit.get('kind')}, not external_payload"
    elif unit.get('candidate_origin') != 'actual_build_object':
        reason = f"its candidate_origin is {unit.get('candidate_origin')}, not actual_build_object"
    elif objdiff_data_targets.maintained_game_object(ROOT / source) is None:
        reason = 'its maintained assembly file is missing'
    elif not unit.get('base_path'):
        reason = 'it has no candidate object'
    else:
        return None
    return 'unit of GAME_ASSEMBLY_DATA is not compared through its assembled object: ' + reason


def game_assembly_layout(unit: dict, raw: bytes, manifest: dict, functions: dict,
                         declared_extents: dict | None = None) -> tuple:
    """Linked pieces of the object assembled from a maintained GAME assembly file.

    The candidate must be the object the data link took: the file on disk has
    the candidate's hash, and every data range of the unit is a ``linked``
    range of the verified image that names this object with this hash. So the
    bytes the image holds at the unit's ranges are what the linker made of this
    object, and the image equals the ROM.

    ``.text`` gets one piece per registered function the object defines, at
    the function's registered address. All of them must give one base: that is
    the unit's linked ``.text`` base, which names each table entry by base
    plus offset. The verifier does not trust it: it requires the image word to
    equal every such address. A unit this cannot describe raises, and the
    caller records the reason and keeps the raw candidate.
    """
    path = objdiff_data_targets.maintained_game_object(ROOT / unit['source'])
    linked = path.relative_to(ROOT).as_posix()
    digest = hashlib.sha256(raw).hexdigest()
    if not path.is_file() or objdiff_targets.sha256(path) != digest:
        raise objdiff_candidate.AnnotationError('candidate is not the assembled object of the integrated link')
    pieces = {}
    for span in unit['data_ranges']:
        if span['section'] not in ('.data', '.rodata') or span['section'] in pieces:
            raise objdiff_candidate.AnnotationError('assembled data needs one whole-section placement per section')
        if not linked_game_placement(span, manifest, linked, digest):
            raise objdiff_candidate.AnnotationError(
                'data range is not a linked range of the GAME data image from the assembled object')
        pieces[span['section']] = [(0, span['size'], span['start'])]
    obj = objdiff_candidate.Elf(raw)
    if '.text' not in obj.names:
        raise objdiff_candidate.AnnotationError('assembled object has no code section')
    text = obj.names.index('.text')
    pieces['.text'] = [(value, functions[name][1], functions[name][0])
                       for name, value, _, info, _, section in obj.symbols
                       if section == text and info & 15 != 3 and name in functions]
    if len({address - value for value, _, address in pieces['.text']}) != 1:
        raise objdiff_candidate.AnnotationError('registered functions do not give the assembled code one linked base')
    return (objdiff_game_candidate.Layout(pieces, declared_extents=declared_extents, assembled=True),
            {linked: digest})


def game_c_only_layout(unit: dict, raw: bytes, manifest: dict, functions: dict,
                       declared_extents: dict | None = None) -> tuple | None:
    """Linked pieces of a C-only GAME candidate, or None when a range is not linked from this source.

    A unit that still holds ``GLOBAL_ASM`` is compared from a compile without
    the assembly. Its ``.rodata`` is unsplit and its ``.text`` lacks the
    assembly functions, so each reviewed placement becomes one piece of the
    candidate section and each registered function one piece of ``.text``.
    The verifier then proves that these candidate bytes equal the linked image.
    ``declared_extents`` are the symbol file's sizes, passed on to the layout.
    """
    linked = 'build/game-integrated/us/' + unit['source'].removesuffix('.c') + '.o'
    if not (ROOT / linked).is_file():
        return None
    digest = objdiff_targets.sha256(ROOT / linked)
    prefix = Path(unit['source']).stem.removeprefix('game_').lower()
    pieces = {}
    for span in unit['data_ranges']:
        if not linked_game_placement(span, manifest, linked, digest):
            return None
        section = span['section']
        if section in ('.data', '.rodata'):
            offset = 0
        else:
            offset = int(section.rsplit('_', 1)[-1], 16) if section.startswith(f'.rodata.{prefix}_') else -1
            if section != f'.rodata.{prefix}_{offset:x}':
                return None
            section = '.rodata'
        pieces.setdefault(section, []).append((offset, span['size'], span['start']))
    obj = objdiff_candidate.Elf(raw)
    if '.text' not in obj.names:
        return None  # every function is still assembly: nothing addresses the data
    text = obj.names.index('.text')
    low, high = objdiff_targets.origin('game') + unit['start'], objdiff_targets.origin('game') + unit['end']
    pieces['.text'] = [(value, functions[name][1], functions[name][0])
                       for name, value, _, info, _, section in obj.symbols
                       if section == text and info & 15 != 3 and name in functions
                       and low <= functions[name][0] < high]
    return objdiff_game_candidate.Layout(pieces, declared_extents=declared_extents), {linked: digest}


def unnamed_section(raw: bytes, names) -> bool:
    """One of the object's named sections holds no named object, such as only string literals."""
    obj = objdiff_candidate.Elf(raw)
    held = {obj.names[shndx] for name, _, _, info, _, shndx in obj.symbols
            if name and info & 15 != 3 and 0 < shndx < len(obj.names)}
    return bool(set(names) & set(obj.names) - held)


def canonical_game_candidates(units: list[dict], configs: list[dict]) -> None:
    """Expose anonymous IDO literals, switch tables and statics of GAME source owners.

    A completed source whose every data range is a linked range of the
    verified GAME data image is compared through a copy of its integrated
    object. A source that still holds ``GLOBAL_ASM`` is compared through a copy
    of its C-only candidate, when every one of its data ranges is linked from
    that source's integrated object. Names are linked placement addresses;
    extents and destinations come from the candidate's own relocations
    (scripts/objdiff_game_candidate.py). Either copy must reproduce the linked
    image bytes. A data-only source gets a copy only if one of its sections
    holds nothing but string literals, which its own pointer words then name;
    all others name every object and match as they are. An owner the discovery cannot describe keeps its actual base
    and earns no native credit; the reason is recorded as
    ``comparison_copy_error``. Completion is not changed.

    The sizes ``config/symbols/game-us.txt`` declares are passed to the copy:
    the reference writes a pointer into a sized symbol as ``symbol + offset``,
    so the copy keeps that spelling of an extern there and respells it as
    ``D_<address>`` everywhere else. Either spelling is checked against the
    linked image. Symbol sizes are not taken from the declarations here.

    A unit whose data only its maintained assembly file defines
    (``game_assembly_unit``) is compared through a copy of the assembled
    object: its table labels get the reference's names and extents and each
    entry that addresses the object's own code is named ``func_<linked
    address>``. The copy is used only after the verifier found every such
    address in the linked image; otherwise the unit keeps the assembled object
    as it is, with the reason in ``comparison_copy_error``. A data unit of a
    listed source that `game_assembly_unit` does not select is recorded the
    same way (`game_assembly_refusal`) and gets no other copy. An assembled
    unit takes this path whether or not it is marked ``complete``: the
    completed-owner path is for compiled objects only.
    """
    image_path = 'build/game-integrated/us/game.data.bin'
    symbol_path = 'config/symbols/game-us.txt'
    image = manifest = functions = declared = symbol_digest = None
    for unit, config in zip(units, configs, strict=True):
        ranges = unit.get('data_ranges') or []
        assembled = game_assembly_unit(unit)
        refusal = game_assembly_refusal(unit)
        if refusal is not None:
            unit['comparison_copy_error'] = refusal
            continue
        completed = bool(not assembled and unit.get('complete') and unit.get('data_completion_verified')
                         and unit.get('candidate_origin') == 'actual_build_object')
        data_only = unit.get('kind') == 'external_payload' and bool(unit.get('source')) and completed
        if not (unit.get('overlay') == 'game' and (unit.get('kind') == 'source' or assembled or data_only)
                and ranges and unit.get('base_path')):
            continue
        if data_only and not unnamed_section((OUTPUT / unit['base_path']).read_bytes(),
                                             {span['section'] for span in ranges}):
            continue
        if not assembled and not completed and (
                unit.get('complete') or unit.get('candidate_origin') != 'C_only_assembly_excluded'):
            continue
        if image is None:
            import link_game_data
            manifest = link_game_data.load_manifest(ROOT)
            manifest['by_placement'] = {(r['start'], r['output']): r for r in manifest['ranges']
                                        if r['provenance'] == 'linked'}
            image = (ROOT / image_path).read_bytes()
            if (manifest['image']['path'] != image_path or not manifest['image']['matches_rom']
                    or hashlib.sha256(image).hexdigest() != manifest['image']['sha256']):
                raise ValueError('GAME comparison copies require the verified linked data image')
            # The file the reference's splat run reads its symbol sizes from.
            declared = objdiff_data_targets.declared_data_symbols(ROOT / symbol_path)
            symbol_digest = objdiff_targets.sha256(ROOT / symbol_path)
        raw_path = OUTPUT / unit['base_path']
        raw = raw_path.read_bytes()
        proof_inputs = {image_path: manifest['image']['sha256'], symbol_path: symbol_digest}
        if completed:
            if unit.get('linked_inputs', {}).get(image_path) != manifest['image']['sha256']:
                raise ValueError('GAME comparison copy requires the fresh linked data image proof')
            linked = 'build/game-integrated/us/' + unit['source'].removesuffix('.c') + '.o'
            if unit['linked_inputs'].get(linked) != hashlib.sha256(raw).hexdigest():
                raise ValueError('GAME comparison copy requires the actual integrated object')
            bases = {} if data_only else {'.text': objdiff_targets.origin('game') + unit['start']}
            extents = {}
            for span in ranges:
                if (span['section'] in bases or span.get('kind') != 'external_payload'
                        or span.get('linker_mode') != 'INFO' or not span.get('data_completion_verified')):
                    raise ValueError('GAME comparison copy requires one verified placement per section')
                bases[span['section']] = span['start']
                extents[span['section']] = span['size']
            layout = objdiff_game_candidate.Layout.placed(bases, extents, declared_extents=declared)
            origin = 'integrated_object'
        else:
            if functions is None:
                functions = objdiff_data_targets.registered_game_function_symbols(
                    ROOT, code_start=objdiff_targets.origin('game'), code_size=0x1000000)
            try:
                described = (game_assembly_layout if assembled else game_c_only_layout)(
                    unit, raw, manifest, functions, declared)
            except objdiff_candidate.AnnotationError as error:
                unit['comparison_copy_error'] = str(error)
                continue
            if described is None:
                continue
            layout, source_proof = described
            proof_inputs.update(source_proof)
            origin = 'maintained_assembly_object' if assembled else 'c_only_candidate'
        try:
            canonical, proof = objdiff_game_candidate.canonicalize(raw, layout)
            if canonical == raw:
                continue
            proof['semantic_verification'] = objdiff_game_candidate.verify(
                raw, canonical, layout, image, manifest['image']['vram_start'])
        except objdiff_candidate.AnnotationError as error:
            unit['comparison_copy_error'] = str(error)
            continue
        directory = OUTPUT / 'owned' / unit['key']
        directory.mkdir(parents=True, exist_ok=True)
        path = directory / 'base.o'
        path.write_bytes(canonical)
        unit['comparison_copy'] = {'raw_base_path': unit['base_path'], 'candidate': origin,
                                   'raw_base_sha256': hashlib.sha256(raw).hexdigest(),
                                   'proof_inputs': proof_inputs, **proof}
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


def canonical_game_sdk_candidates(units: list[dict], configs: list[dict]) -> None:
    """Name the unnamed statics and constants of linked GAME SDK members.

    Runs after the reviewed SDK literal owners got their copies and leaves
    those alone. A member qualifies when its data ranges are verified linked
    ranges of the GAME data image; its archive object is copied and checked
    against that image exactly as a completed source's object is.
    """
    image_path = 'build/game-integrated/us/game.data.bin'
    image = manifest = None
    for unit, config in zip(units, configs, strict=True):
        ranges = unit.get('data_ranges') or []
        if not (unit.get('overlay') == 'game' and unit.get('kind') == 'sdk' and ranges
                and unit.get('complete') and unit.get('data_completion_verified')
                and unit.get('base_path') and 'comparison_copy' not in unit):
            continue
        if image is None:
            import link_game_data
            manifest = link_game_data.load_manifest(ROOT)
            image = (ROOT / image_path).read_bytes()
            if (manifest['image']['path'] != image_path or not manifest['image']['matches_rom']
                    or hashlib.sha256(image).hexdigest() != manifest['image']['sha256']):
                raise ValueError('GAME comparison copies require the verified linked data image')
        if unit.get('linked_inputs', {}).get(image_path) != manifest['image']['sha256']:
            raise ValueError('GAME comparison copy requires the fresh linked data image proof')
        raw = (OUTPUT / unit['base_path']).read_bytes()
        bases = {'.text': objdiff_targets.origin('game') + unit['start']}
        extents = {}
        try:
            for span in ranges:
                if (span['section'] in bases or span.get('linker_mode') != 'INFO'
                        or not span.get('data_completion_verified')):
                    raise objdiff_candidate.AnnotationError('SDK member needs one verified placement per section')
                bases[span['section']] = span['start']
                extents[span['section']] = span['size']
            layout = objdiff_game_candidate.Layout.placed(bases, extents)
            canonical, proof = objdiff_game_candidate.canonicalize(raw, layout)
            if canonical == raw:
                continue
            proof['semantic_verification'] = objdiff_game_candidate.verify(
                raw, canonical, layout, image, manifest['image']['vram_start'])
        except objdiff_candidate.AnnotationError as error:
            unit['comparison_copy_error'] = str(error)
            continue
        directory = OUTPUT / 'owned' / unit['key']
        directory.mkdir(parents=True, exist_ok=True)
        path = directory / 'base.o'
        path.write_bytes(canonical)
        unit['comparison_copy'] = {'raw_base_path': unit['base_path'], 'candidate': 'archive_member',
                                   'raw_base_sha256': hashlib.sha256(raw).hexdigest(),
                                   'proof_inputs': {image_path: manifest['image']['sha256']}, **proof}
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


def canonical_main_candidates(units: list[dict], configs: list[dict]) -> None:
    """Expose anonymous IDO switch tables and statics of completed main sources.

    A completed main source (no ``GLOBAL_ASM``) is compared through a copy of
    its actual build object, named as for GAME owners. Its reviewed data ranges
    lie in the main image, which is the ROM itself (vram = 0x80000000 + ROM
    offset), so the copy must reproduce the checksum-validated ROM bytes at
    those ranges; switch tables hold the 0x10000000 execution alias of the
    code. Completion is not changed: ROM-backed main data stays incomplete.
    """
    rom = declared = None
    for unit, config in zip(units, configs, strict=True):
        ranges = unit.get('data_ranges') or []
        if not (unit.get('overlay') == 'main' and unit.get('kind') == 'source' and ranges
                and unit.get('source', '').startswith('src/done/main/')
                and unit.get('candidate_origin') == 'actual_build_object' and unit.get('base_path')):
            continue
        if rom is None:
            rom = main_private_data.validated_rom(ROOT)
        raw = (OUTPUT / unit['base_path']).read_bytes()
        bases = {'.text': 0x10000000 + unit['start']}
        extents = {}
        try:
            for span in ranges:
                if span['section'] in bases:
                    raise objdiff_candidate.AnnotationError('two main data ranges share a section')
                bases[span['section']] = span['start']
                extents[span['section']] = span['size']
            # The main link stores switch-table addends for the 0x10000000 alias.
            if declared is None:
                declared = frozenset(objdiff_data_targets.declared_data_symbols(ROOT / 'config/symbols/us.txt'))
            layout = objdiff_game_candidate.Layout.placed(bases, extents, code_bias=0x90000000,
                                                          declared=declared)
            canonical, proof = objdiff_game_candidate.canonicalize(raw, layout)
            if canonical == raw:
                continue
            proof['semantic_verification'] = objdiff_game_candidate.verify(raw, canonical, layout, rom, 0x80000000)
        except objdiff_candidate.AnnotationError as error:
            unit['comparison_copy_error'] = str(error)
            continue
        directory = OUTPUT / 'owned' / unit['key']
        directory.mkdir(parents=True, exist_ok=True)
        path = directory / 'base.o'
        path.write_bytes(canonical)
        unit['comparison_copy'] = {'raw_base_path': unit['base_path'], 'candidate': 'actual_build_object',
                                   'raw_base_sha256': hashlib.sha256(raw).hexdigest(),
                                   'proof_inputs': {'rom_sha1': hashlib.sha1(rom).hexdigest()}, **proof}
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


# Each owner has a full literal-section ROM proof and candidate-only instruction
# evidence. Unsupported branch-crossing loads and coefficient-array addressing
# remain outside this list; see docs/evidence/data-layout/us_sdk_literal_symbols.md.
SDK_LITERAL_OWNERS = frozenset({
    ('game', 'libultrare', 'decoder.o'),
    ('game', 'libultrare', 'perspective.o'),
    ('main', 'libultrare', 'xldtob.o'),
    ('main', 'libultrare', 'osc.o'),
    ('main', 'libultrare', 'n_synthesizer.o'),
    ('main', 'libultra_2_0G_d', 'cents2ratio.o'),
    ('main', 'libultrare', 'n_drvrNew.o'),
    ('main', 'libultrare', 'n_synfx.o'),
    ('main', 'libultrare', 'n_auxbus.o'),
    ('main', 'libultrare', 'n_resample2.o'),
    ('main', 'libultrare', 'n_resample.o'),
})


def annotate_sdk_literal_candidates(units: list[dict], configs: list[dict]) -> None:
    """Name proved SDK literals on invariant copies of actual archive members.

    Reviewed SDK placements supply addresses, never inferred extents.
    Object instructions supply every anonymous size. ROM equality of the whole
    read-only section is checked independently; completion status is preserved.
    """
    for unit, config in zip(units, configs, strict=True):
        identity = (unit.get('overlay'), unit.get('archive'), unit.get('member'))
        if unit.get('kind') != 'sdk' or identity not in SDK_LITERAL_OWNERS:
            continue
        overlay, archive_name, member = identity
        spans = [s for s in unit.get('data_ranges', []) if s.get('section') == '.rodata']
        if len(spans) != 1 or not unit.get('base_path'):
            raise ValueError('SDK literal comparison copy requires one reviewed rodata placement')
        span = spans[0]
        placement_ok = (
            (overlay == 'game' and span.get('kind') == 'external_payload'
             and span.get('linker_mode') == 'INFO'
             and span.get('evidence_reference') == 'config/game/us-sdk.ld')
            or (overlay == 'main' and span.get('kind') == 'sdk_placement'
                and span.get('evidence_reference') == 'config/profiles/us.yaml'))
        if (not placement_ok or span.get('owner') != {'archive': archive_name, 'member': member}
                or span.get('candidate_data_relocations') != 0
                or span.get('literal_payload_matches_rom') is not True):
            raise ValueError('SDK literal comparison copy requires the whole independent ROM proof')
        archive = ROOT / ('build/game-libs/us' if overlay == 'game' else 'build/us/lib') / (archive_name + '.a')
        raw = subprocess.check_output(['mips-linux-gnu-ar', 'p', str(archive), member])
        raw_path = OUTPUT / unit['base_path']
        if raw_path.read_bytes() != raw:
            raise ValueError('SDK literal candidate differs from the actual archive member')
        obj = objdiff_candidate.Elf(raw)
        rodata = obj.names.index('.rodata')
        payload = obj.payload(rodata)
        if (len(payload) != span['size'] or hashlib.sha256(payload).hexdigest() != span['sha256']
                or any(section == rodata for section, _ in obj.relocations)):
            raise ValueError('SDK literal rodata changed after independent ROM verification')
        annotated, proof = objdiff_candidate.annotate(raw, {'.rodata': span['start']})
        if annotated == raw:
            continue
        path = OUTPUT / 'owned' / unit['key'] / 'base.o'
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(annotated)
        unit['comparison_copy'] = {'raw_base_path': unit['base_path'],
                                   'raw_base_sha256': hashlib.sha256(raw).hexdigest(), **proof}
        unit.setdefault('linked_inputs', {})[archive.relative_to(ROOT).as_posix()] = objdiff_targets.sha256(archive)
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


# Main SDK members with data objects the SDK source defines `static`. The
# archive member has no symbol for such an object, the reference names every
# object, and objdiff then matches none of the section. Listed members only.
SDK_STATIC_OWNERS = frozenset({
    ('main', 'libultra_2_0G', 'vi.o'),        # static __OSViContext vi[2]
    ('main', 'libultra_2_0G', 'sinf.o'),      # static const P[], rpi, pihi, pilo, zero
    ('main', 'libultra_2_0G', 'xlitob.o'),    # static char ldigs[], udigs[]
    ('main', 'libultrare', 'n_drvrNew.o'),    # static s32 NULL_PARAMS[10]
})


def canonical_main_sdk_candidates(units: list[dict], configs: list[dict]) -> None:
    """Name the unnamed statics of listed main SDK members on a copy of the archive member.

    The same derivation as for completed main sources: an object starts where
    the member's own instructions and pointer words address its data section,
    reaches the next object or the end of the reviewed placement, and is named
    by its linked address. Names an earlier step gave (SDK literals) keep
    their sizes. No reference object or ROM byte is read to make the copy; the
    copy is then checked against the ROM at its placement. Completion is not
    changed.
    """
    rom = declared = None
    for unit, config in zip(units, configs, strict=True):
        identity = (unit.get('overlay'), unit.get('archive'), unit.get('member'))
        if unit.get('kind') != 'sdk' or identity not in SDK_STATIC_OWNERS:
            continue
        overlay, archive_name, member = identity
        ranges = unit.get('data_ranges') or []
        if not ranges or not unit.get('base_path') or any(
                span.get('kind') != 'sdk_placement' or span.get('evidence_reference') != 'config/profiles/us.yaml'
                or span.get('owner') != {'archive': archive_name, 'member': member} for span in ranges):
            raise ValueError('SDK static comparison copy requires reviewed archive placements')
        archive = ROOT / 'build/us/lib' / (archive_name + '.a')
        member_bytes = subprocess.check_output(['mips-linux-gnu-ar', 'p', str(archive), member])
        raw = (OUTPUT / unit['base_path']).read_bytes()
        earlier = unit.get('comparison_copy')
        if (earlier['raw_base_sha256'] if earlier else hashlib.sha256(raw).hexdigest()) \
                != hashlib.sha256(member_bytes).hexdigest():
            raise ValueError('SDK static candidate differs from the actual archive member')
        if rom is None:
            rom = main_private_data.validated_rom(ROOT)
            declared = frozenset(objdiff_data_targets.declared_data_symbols(ROOT / 'config/symbols/us.txt'))
        keep = declared | frozenset(s['name'] for s in (earlier or {}).get('symbols', []))
        bases, extents = {'.text': 0x80000000 + unit['start']}, {}
        for span in ranges:
            if span['section'] in bases:
                raise ValueError('two SDK data ranges share a section')
            bases[span['section']] = span['start']
            extents[span['section']] = span['size']
        layout = objdiff_game_candidate.Layout.placed(bases, extents, declared=keep)
        canonical, proof = objdiff_game_candidate.canonicalize(raw, layout)
        if canonical == raw:
            continue
        proof['semantic_verification'] = objdiff_game_candidate.verify(raw, canonical, layout, rom, 0x80000000)
        path = OUTPUT / 'owned' / unit['key'] / 'base.o'
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(canonical)
        unit['comparison_copy'] = {**(earlier or {'raw_base_path': unit['base_path'],
                                                  'raw_base_sha256': hashlib.sha256(member_bytes).hexdigest()}),
                                   'static_data': {'candidate': 'actual_archive_member',
                                                   'proof_inputs': {'rom_sha1': hashlib.sha1(rom).hexdigest()}, **proof}}
        unit.setdefault('linked_inputs', {})[archive.relative_to(ROOT).as_posix()] = objdiff_targets.sha256(archive)
        unit['base_path'] = config['base_path'] = path.relative_to(OUTPUT).as_posix()
        unit['base_sha256'] = objdiff_targets.sha256(path)


# Report unit order; functions are looked up by name when the report runs.
ASSET_FAMILIES = (
    ('asset directories', 'prepare_asset_directories'),
    ('model alignment', 'prepare_model_alignment'),
    ('small storage', 'prepare_small_storage'),
    ('save layout', 'prepare_save_layout'),
    ('camera tracks', 'prepare_camera_tracks'),
    ('morph target', 'prepare_morph_target'),
    ('menu text', 'prepare_menu_text'),
    ('dialogue', 'prepare_dialogue'),
    ('chapter scenes', 'prepare_chapter_scenes'), ('actor sounds', 'prepare_actor_sounds'),
    ('backdrop tiles', 'prepare_backdrop_tiles'),
    ('scene headers', 'prepare_scene_headers'),
    ('spawn records', 'prepare_spawn_records'),
    ('character defaults', 'prepare_character_defaults'),
    ('model placements', 'prepare_model_placements'),
    ('scene structures', 'prepare_scene_structures'),
    ('bank indexes and alignment', 'prepare_bank_indexes'),
    ('direct auxiliary models', 'prepare_direct_models'),
    ('duplicate normal models', 'prepare_duplicate_models'),
    ('unreferenced normal models', 'prepare_unreferenced_normal_models'),
    ('collision controls', 'prepare_collision_controls'),
    ('animation programs', 'prepare_animation_programs'),
    ('MP3 directory/alignment', 'prepare_mp3_layout'),
    ('animation controls', 'prepare_animation_controls'), ('scripts', 'prepare_scripts'),
    ('animation bank', 'prepare_animation_bank'), ('scene fields', 'prepare_scene_fields'),
    ('scene volumes', 'prepare_scene_volumes'), ('animation clips', 'prepare_animation_clips'),
    ('routes', 'prepare_routes'), ('navigation variants', 'prepare_navigation_variants'),
    ('visibility', 'prepare_visibility'), ('sprites', 'prepare_sprites'),
    ('events', 'prepare_events'), ('MP3 spectral', 'prepare_mp3_spectral'), ('morphs', 'prepare_morphs'),
    ('font', 'prepare_font'), ('textures', 'prepare_textures'), ('models', 'prepare_models'),
    ('sequences', 'prepare_sequences'), ('audio bank layout', 'prepare_audio_bank17_layout'),
    ('sound bank', 'prepare_sound_bank'),
    ('ADPCM', 'prepare_adpcm'), ('MP3 tables', 'prepare_mp3_tables'))


def candidate_source_counts(units: list[dict]) -> dict[str, int]:
    counts = {source: 0 for source in asset_receipts.CANDIDATE_SOURCES}
    for unit in units:
        if unit.get('kind') == 'rebuilt_asset':
            counts[unit.get('candidate_source', 'unknown')] = counts.get(unit.get('candidate_source', 'unknown'), 0) + 1
    return counts


def prepare_rebuilt_assets(*, fresh: bool) -> tuple[list[dict], list[dict], dict]:
    """Prepare every rebuilt asset family, logging one line per family instead of its parts."""
    objdiff_data_targets.FRESH_ENCODE = fresh
    rebuilt, configs, families = [], [], {}
    started = time.perf_counter()
    objdiff_data_targets.prebuild_asset_objects(OUTPUT)
    link_seconds = round(time.perf_counter() - started, 3)
    print(f'objdiff report assets: link objects refreshed in one Make call, {link_seconds:.1f}s', flush=True)
    for label, name in ASSET_FAMILIES:
        started = time.perf_counter()
        units, items = globals()[name]()
        if name == 'prepare_font':
            units, items = [units], [items]
        counts = candidate_source_counts(units)
        families[label] = {'units': len(units), 'seconds': round(time.perf_counter() - started, 3), **counts}
        print(f'objdiff report assets: {label}: {len(units)} units, '
              f'{counts[asset_receipts.REUSED_RECEIPT]} reused receipts, '
              f'{counts[asset_receipts.FRESH_ENCODE]} fresh encodes, '
              f'{families[label]["seconds"]:.1f}s', flush=True)
        rebuilt.extend(units)
        configs.extend(items)
    return rebuilt, configs, {'mode': 'fresh' if fresh else 'receipt_reuse',
                              **candidate_source_counts(rebuilt), 'link_objects_seconds': link_seconds,
                              'families': families}


@rzip_archive.reference_session()
def prepare(*, fresh: bool = False) -> None:
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for name in ('objdiff.json', 'coverage.json'):
        (OUTPUT / name).unlink(missing_ok=True)
    specs = plan()
    targets, target_verification = objdiff_targets.prepare(specs, OUTPUT)
    ensure_reference()
    # Data preparation refreshes the full runtime build. Do it before copying
    # code objects: main's phony alias-preparation rules rebuild those objects.
    data_built, data_config, data_coverage = prepare_data()
    original_runtime = {overlay: runtime_from_data(data_built, overlay)
                        for overlay in sorted({s['overlay'] for s in specs if s['kind'] == 'original_asm'})}
    linked = {overlay: (OUTPUT / 'targets' / overlay / 'targets.bin').read_bytes()
              for overlay in state.OVERLAYS}
    origins = {overlay: min(s['start'] for s in specs if s['overlay'] == overlay)
               for overlay in linked}
    common = digest_files([p for p in (ROOT / 'include').rglob('*') if p.is_file()] + [Path(__file__),
                          ROOT / 'Dockerfile', ROOT / 'scripts/normalize_asm.py', ROOT / 'scripts/objdiff_targets.py',
                          ROOT / 'scripts/compile_c.py', ROOT / 'scripts/diff.py', ROOT / 'scripts/objdiff_rsp.py',
                          ROOT / 'toolchain/tools.lock.json'])

    def build_unit(spec):
        directory = OUTPUT / spec['key']
        directory.mkdir(parents=True, exist_ok=True)
        target = targets[spec['key']]
        target_path = OUTPUT / target['path']
        target_symbols = elf_text_symbols(target_path)
        original = linked[spec['overlay']][spec['start'] - origins[spec['overlay']]:
                                          spec['end'] - origins[spec['overlay']]]
        symbol_coverage = objdiff_targets.symbol_coverage(original, target_symbols)
        base_source = ROOT / spec['source'] if spec['kind'] == 'source' else None
        archive = None
        if spec['kind'] in ('sdk', 'rsp'):
            libdir = 'build/game-libs/us' if spec['overlay'] == 'game' else 'build/us/lib'
            archive = ROOT / libdir / (spec['archive'] + '.a')
        digest = hashlib.sha256((common + target['sha256'] + json.dumps(spec, sort_keys=True)).encode())
        if base_source:
            digest.update(base_source.read_bytes())
        if archive:
            digest.update(archive.read_bytes())
        linked_object = None
        if base_source and spec.get('complete') and not compile_c.GLOBAL_ASM_PRAGMA.search(base_source.read_text()):
            prefix = 'build/game-integrated/us/' if spec['overlay'] == 'game' else 'build/us/'
            linked_object = ROOT / (prefix + spec['source'].removesuffix('.c') + '.o')
            with (directory / 'linked-build.log').open('w') as log:
                subprocess.run(['make', '--silent', str(linked_object.relative_to(ROOT)), 'PROFILE=us'],
                               cwd=ROOT, stdout=log, stderr=log, check=True)
            digest.update(linked_object.read_bytes())
        retained = {}
        if spec['kind'] == 'original_asm':
            retained = objdiff_original_asm.qualify(spec, original_runtime[spec['overlay']], ROOT, output=OUTPUT)
            digest.update(json.dumps(retained, sort_keys=True).encode())
        key = digest.hexdigest()
        cache = directory / 'unit.json'
        if cache.exists():
            previous = json.loads(cache.read_text())
            outputs = [directory / 'base.o'] if previous.get('base_path') else []
            if not previous.get('compile_error') and previous.get('cache_key') == key and all(
                    p.is_file() and hashlib.sha256(p.read_bytes()).hexdigest() ==
                    previous.get('object_sha256', {}).get(p.name) for p in outputs):
                return previous
        with (directory / 'build.log').open('w') as log:
            unit = {**spec, 'cache_key': key, 'target_path': target['path'],
                    'target_source': target['source'], 'target_sha256': target['sha256'],
                    'symbol_count': len(target_symbols),
                    'code_bytes': target['text_bytes'], **symbol_coverage, **retained}
            if linked_object:
                (directory / 'base.o').write_bytes(linked_object.read_bytes())
                unit['base_path'] = spec['key'] + '/base.o'
                unit['linked_inputs'] = {linked_object.relative_to(ROOT).as_posix(): objdiff_targets.sha256(linked_object)}
                unit['candidate_origin'] = 'actual_build_object'
            elif base_source:
                unit['candidate_origin'] = 'C_only_assembly_excluded'
                focused = diff.GLOBAL_ASM_LINE.sub('', base_source.read_text())
                focused_path = directory / 'base.c'
                focused_path.write_text(focused)
                # No activation of deferred #if 0 candidates in a public report.
                result = compile_c.run_compile('us', focused_path, directory / 'base.o',
                                        cwd=ROOT, stdout=log, stderr=log)
                if result.returncode:
                    unit['compile_error'] = f'{spec["key"]}/build.log'
                    unit['complete'] = False
                else:
                    unit['base_path'] = spec['key'] + '/base.o'
            elif spec['kind'] == 'rsp':
                unit['candidate_origin'] = 'actual_archive_member'
                unit['comparison_copy'] = objdiff_rsp.prepare(
                    archive, spec['member'], objdiff_targets.origin(spec['overlay']) + spec['start'],
                    spec['end'] - spec['start'], target_symbols, directory)
                unit['base_path'] = spec['key'] + '/base.o'
                unit['source_inputs'] = {spec['assembly_source']: objdiff_targets.sha256(ROOT / spec['assembly_source'])}
                unit['linked_inputs'] = {archive.relative_to(ROOT).as_posix(): objdiff_targets.sha256(archive)}
            elif archive:
                result = subprocess.run(['mips-linux-gnu-ar', 'p', str(archive), spec['member']],
                                        cwd=ROOT, capture_output=True, check=True)
                if not result.stdout:
                    raise ValueError(f'missing archive member: {archive}/{spec["member"]}')
                (directory / 'base.o').write_bytes(result.stdout)
                unit['base_path'] = spec['key'] + '/base.o'
                # Canonical archive placement supplies the symbol-address mapping.
                # Names are mapped only at the identical within-object address.
                candidates = elf_text_symbols(directory / 'base.o')
                unit['symbol_mappings'] = symbol_mappings(target_symbols, candidates)
            files = [directory/'base.o'] if unit.get('base_path') else []
            unit['object_sha256'] = {p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in files}
            objdiff.write_json(cache, unit)
            return unit

    built = []
    with ThreadPoolExecutor(max_workers=job_count()) as pool:
        futures = {pool.submit(build_unit, spec): spec for spec in specs}
        for future in as_completed(futures):
            spec = futures[future]
            try:
                built.append(future.result())
            except Exception as error:
                raise ValueError(f'{spec["key"]}: {error}; see {OUTPUT/spec["key"]}/build.log') from error
            if len(built) % 100 == 0 or len(built) == len(specs):
                print(f'objdiff report objects: {len(built)}/{len(specs)}', flush=True)
    built.sort(key=lambda u: u['key'])
    units = []
    for item in built:
        category = 'sdk' if item['kind'] == 'sdk' else 'project'
        metadata = {'complete': item.get('complete', False),
                    'progress_categories': [item['overlay'], category]}
        if item['kind'] in ('original_asm', 'rsp'):
            metadata['progress_categories'].append('original_assembly')
        source = item.get('assembly_source') or item.get('source', '')
        if source:
            metadata['source_path'] = source
        name = source.removeprefix('src/') or (
            f'{item["overlay"]}/sdk/{item["archive"]}/{item["member"]}' if item['kind'] == 'sdk'
            else f'{item["overlay"]}/unassigned/{item["start"]:06X}')
        unit = {'name': name, 'target_path': item['target_path'], 'metadata': metadata}
        for field in ('base_path', 'symbol_mappings'):
            if field in item:
                unit[field] = item[field]
        units.append(unit)
    rebuilt, rebuilt_configs, asset_candidates = prepare_rebuilt_assets(fresh=fresh)
    storage, storage_configs, storage_proof = prepare_storage(rebuilt, rebuilt_configs)
    data_built.extend([*rebuilt, *storage])
    data_config.extend([*rebuilt_configs, *storage_configs])
    stored_bytes = storage_proof['stored_asset_bytes']
    data_coverage['storage_verification'] = storage_proof
    data_coverage['loaded_data_bytes'] = data_coverage.get('expected_data_bytes', 0)
    data_coverage['expected_data_bytes'] = data_coverage.get('expected_data_bytes', 0) + stored_bytes
    data_coverage['mapped_data_bytes'] = data_coverage.get('mapped_data_bytes', 0) + stored_bytes
    data_coverage['stored_asset_bytes'] = stored_bytes
    data_coverage['asset_candidates'] = asset_candidates
    grouped, grouped_config = objdiff_ownership.group_units(built + data_built, units + data_config, ROOT, OUTPUT)
    canonical_debugger_candidates(grouped, grouped_config)
    canonical_game_candidates(grouped, grouped_config)
    canonical_main_candidates(grouped, grouped_config)
    annotate_sdk_literal_candidates(grouped, grouped_config)
    canonical_main_sdk_candidates(grouped, grouped_config)
    objdiff_sdk_metadata.repair_vi_candidates(grouped, grouped_config, ROOT, OUTPUT)
    objdiff_sdk_pointers.prepare_candidates(grouped, grouped_config, ROOT, OUTPUT)
    canonical_game_sdk_candidates(grouped, grouped_config)
    coverage = {'scope': 'US main/game/debugger CPU code, initialized data and all bounded font/flat/indexed asset storage; unassigned ROM regions, CPU archive backing, BSS and RSP excluded, except the 544 RSP bytes inside the main code range',
                'mapped_code_bytes': sum(u['code_bytes'] for u in built),
                'expected_code_bytes': sum(u['report_code_bytes'] for u in built),
                'excluded_zero_bytes': sum(u['excluded_zero_bytes'] for u in built),
                'target_method': 'splat make_full_disasm_for_code',
                'target_verification': target_verification,
                'compile_errors': [u['compile_error'] for u in built + data_built if 'compile_error' in u]
                    + [u['key'] + ': ' + u['candidate_error'] for u in data_built if u.get('candidate_error')],
                'units': grouped, **data_coverage}
    objdiff.write_json(OUTPUT / 'coverage.json', coverage)
    objdiff.write_json(OUTPUT / 'objdiff.json', {'build_target': False, 'build_base': False,
        'units': grouped_config, 'progress_categories': [{'id': k, 'name': n} for k,n in
            [('main','Main executable'),('game','Game overlay'),('debugger','Debugger overlay'),
             ('project','Project code'),('sdk','SDK libraries'),('data','Data'),
             ('original_assembly','Original assembly'),
             *objdiff_padding.CATEGORIES]]})


def validate_candidate_source(spec: dict, root: Path | None) -> None:
    """A rebuilt asset's candidate is a fresh encode or a receipt the checkout re-derives.

    A reused receipt must name the same editable inputs the unit hashed and the same
    output bytes the report compared. With ``root``, those inputs, the encoder and
    the built output are re-hashed from disk too.
    """
    source = spec.get('candidate_source')
    if source not in asset_receipts.CANDIDATE_SOURCES:
        raise ValueError(f'{spec.get("key")}: rebuilt asset candidate origin is not recorded')
    if source != asset_receipts.REUSED_RECEIPT:
        return
    receipt = spec.get('receipt')
    if (not isinstance(receipt, dict) or not receipt.get('encoder_sha256')
            or not receipt.get('encoder_module') or not receipt.get('output')
            or receipt.get('source_inputs') != spec.get('source_inputs')
            or not spec.get('source_inputs')
            or receipt.get('output_sha256') != spec.get('payload_sha256')
            or not spec.get('payload_sha256')):
        raise ValueError(f'{spec.get("key")}: reused receipt does not match the compared candidate inputs or bytes')
    if root is not None:
        asset_receipts.verify_reused(root, spec)


def validate_report(report: dict, coverage: dict, config: dict, *, root: Path | None = None) -> None:
    """Check each unit, not just a total where opposite errors could cancel.

    ``root`` additionally re-derives reused asset receipts from that checkout.
    """
    if report.get('version') != 2:
        raise ValueError('unexpected objdiff report format version')
    planned = {u['name']: (s['report_code_bytes'], s.get('report_data_bytes', 0))
               for u, s in zip(config['units'], coverage['units'])}
    reported = {u['name']: (int(u['measures'].get('total_code', 0)),
                             int(u['measures'].get('total_data', 0))) for u in report['units']}
    if len(planned) != len(config['units']) or len(reported) != len(report['units']):
        raise ValueError('duplicate report unit names')
    if len(config['units']) != len(coverage['units']) or reported != planned:
        raise ValueError('objdiff unit coverage differs from the complete code/data plan')
    if int(report['measures'].get('total_code', 0)) != coverage['expected_code_bytes']:
        raise ValueError('objdiff total differs from audited target symbol denominator')
    if coverage['expected_code_bytes'] + coverage['excluded_zero_bytes'] != coverage['mapped_code_bytes']:
        raise ValueError('target symbols and verified zero gaps do not cover all mapped code')

    data_total = coverage.get('expected_data_bytes', 0)
    if (int(report['measures'].get('total_data', 0)) != data_total
            or sum(size[1] for size in planned.values()) != data_total
            or coverage.get('mapped_data_bytes', 0) + coverage.get('unassigned_data_bytes', 0) != data_total):
        raise ValueError('native data total differs from audited data and storage ranges')
    by_name = {u['name']: u['measures'] for u in report['units']}
    padding = {label: 0 for label, _ in objdiff_padding.CATEGORIES}
    placed = {part['end']: part for spec in coverage['units'] for part in spec.get('data_ranges', [spec])
              if part.get('overlay') == 'game' and part.get('kind') == 'external_payload'}
    for item, spec in zip(config['units'], coverage['units']):
        measures = by_name[item['name']]
        if 'complete' in item:
            raise ValueError('use metadata.complete; legacy completion can override native matching')
        total = spec.get('report_data_bytes', 0)
        matched = int(measures.get('matched_data', 0))
        if not 0 <= matched <= total or (not item.get('base_path') and matched):
            raise ValueError('data without a matching candidate earned native credit')
        if spec.get('kind') == 'unassigned' or padding.keys() & set(item.get(
                'metadata', {}).get('progress_categories', [])):
            objdiff_padding.check_recorded(spec, item)
            if spec.get('padding_proof'):
                if matched != total:
                    raise ValueError('object padding differs from the independent ROM reference')
                if root is not None:
                    objdiff_padding.verify_recorded(spec, item, root, OUTPUT, placed)
                padding[objdiff_padding.category(spec['padding_proof'])] += total
        if spec.get('kind') == 'unreconstructed_asset' and (item.get('base_path') or
                spec.get('base_path') or spec.get('complete') or item.get('metadata', {}).get('complete')):
            raise ValueError('unreconstructed storage cannot have a candidate or completion')
        if spec.get('kind') == 'original_asm':
            if (not spec.get('base_path') or item.get('base_path') != spec['base_path']
                    or spec.get('candidate_origin') != 'maintained_original_assembly'
                    or not spec.get('original_asm_completion_verified') or not spec.get('original_asm_proofs')
                    or not spec.get('maintained_assembly_proof', {}).get('matches_original')
                    or spec.get('maintained_assembly_proof', {}).get('bytes') != spec['end'] - spec['start']
                    or not spec.get('linked_inputs') or not spec.get('source_inputs')
                    or spec.get('assembly_source') not in spec['source_inputs']
                    or item.get('metadata', {}).get('source_path') != spec.get('assembly_source')
                    or 'original_assembly' not in item.get('metadata', {}).get('progress_categories', [])):
                raise ValueError('original assembly requires a maintained candidate, label and fresh full-span proofs')
            expected_code = spec['report_code_bytes'] if spec.get('complete') else 0
            if (int(measures.get('complete_code', 0)) != expected_code
                    or int(measures.get('matched_code', 0)) != spec['report_code_bytes']):
                raise ValueError('original assembly must match natively and agree with verified linked bytes')
        if spec.get('kind') == 'rebuilt_asset':
            validate_candidate_source(spec, root)
        complete = bool(item.get('metadata', {}).get('complete'))
        expected_complete = total if spec.get('complete') else 0
        if total and complete:
            if not item.get('base_path'):
                raise ValueError('fully linked data requires a candidate')
            if not ((spec.get('data_completion_verified') and spec.get('linked_inputs')) or
                    (spec.get('kind') == 'rebuilt_asset' and spec.get('complete')
                    and spec.get('literal_payload_matches_rom') is True
                    and spec.get('source_inputs') and spec.get('linked_inputs')
                    and spec.get('target_verification', {}).get('matches_original') is True)):
                raise ValueError('data placement cannot award fully linked completion')
        if total and (complete != bool(expected_complete)
                      or int(measures.get('complete_data', 0)) != expected_complete):
            raise ValueError('data placement cannot award fully linked completion')
    for field in ('matched_data', 'complete_data'):
        if int(report['measures'].get(field, 0)) != sum(int(m.get(field, 0)) for m in by_name.values()):
            raise ValueError('native data measures do not reconcile')
    if padding != objdiff_padding.recorded_bytes(coverage.get('object_padding', {})):
        raise ValueError('object padding total differs from the proved ranges')


def padding_bytes(coverage: dict) -> int:
    """All proved padding, under every label."""
    return sum(objdiff_padding.recorded_bytes(coverage.get('object_padding', {})).values())


def data_completion_notes(report: dict, coverage: dict, config: dict) -> list[dict]:
    """Explain independently verified completion without changing native measures.

    Linked completion describes the actual build inputs and ROM proofs. Native
    matching describes objdiff's comparison, which may omit anonymous IDO data.
    Neither result substitutes for the other.
    """
    validate_report(report, coverage, config)
    measures = {unit['name']: unit['measures'] for unit in report['units']}
    notes = []
    for item, spec in zip(config['units'], coverage['units'], strict=True):
        total = spec.get('report_data_bytes', 0)
        matched = int(measures[item['name']].get('matched_data', 0))
        if total and spec.get('complete') and matched != total:
            notes.append({'name': item['name'], 'data_bytes': total,
                          'matched_data_bytes': matched,
                          'code_bytes': spec['report_code_bytes'],
                          'reason': 'Linked completion verified independently against the ROM; '
                                    'native data symbols are not fully matched.'})
    return notes


def input_fingerprint() -> str:
    return objdiff_snapshot.input_fingerprint(ROOT)


def verify_input_files(unit: dict) -> None:
    # Generated references are checked for changes during generation, but are
    # deliberately absent from the persistent editable-source freshness check.
    for path, digest in (unit.get('source_inputs', {}) | unit.get('linked_inputs', {})
                         | unit.get('reference_inputs', {})).items():
        if objdiff_targets.sha256(ROOT / path) != digest:
            raise ValueError('source or ROM build input changed during report generation: ' + path)


def summary_lines(validation: dict, coverage: dict, report: dict) -> list[str]:
    """A few lines for the log; validation.json keeps every detail."""
    measures = report.get('measures', {})
    units = coverage.get('units', [])
    kinds = {}
    for unit in units:
        kinds[unit.get('kind', 'unknown')] = kinds.get(unit.get('kind', 'unknown'), 0) + 1
    candidates = coverage.get('asset_candidates', {})
    padding = coverage.get('object_padding', {})
    uncounted = padding.get('uncounted', {})
    labelled = {key: padding.get(key, {}) for key in objdiff_padding.TOTALS.values()}
    after_files, literals, assembly = (labelled[objdiff_padding.TOTALS[label]] for label in (
        objdiff_padding.DATA_FILE_CATEGORY, objdiff_padding.POOL_CATEGORY, objdiff_padding.ASSEMBLY_CATEGORY))
    code_units = sum(1 for unit in units if unit.get('report_code_bytes'))
    lines = [f"objdiff report: profile {validation['profile']}, revision {validation['git_revision'][:12]}"
             f"{' (modified inputs)' if validation.get('source_dirty') else ''}, "
             f"objdiff-cli {validation['native_toolchain'].get('version', '?')}",
             f"  units: {len(units)} total, {code_units} with code; " +
             ', '.join(f'{count} {kind}' for kind, count in sorted(kinds.items())),
             f"  rebuilt assets: {candidates.get(asset_receipts.REUSED_RECEIPT, 0)} reused build receipts, "
             f"{candidates.get(asset_receipts.FRESH_ENCODE, 0)} fresh encodes "
             f"(mode: {candidates.get('mode', 'unknown')})",
             f"  code: matched {int(measures.get('matched_code', 0))} / {int(measures.get('total_code', 0))} bytes, "
             f"complete {int(measures.get('complete_code', 0))} ({float(measures.get('complete_code_percent', 0)):.3f}%)",
             f"  data: matched {int(measures.get('matched_data', 0))} / {int(measures.get('total_data', 0))} bytes, "
             f"of which object padding {padding.get('bytes', 0)}, padding after data-only files "
             f"{after_files.get('bytes', 0)}, padding behind literals {literals.get('bytes', 0)} and alignment "
             f"in maintained assembly {assembly.get('bytes', 0)} (without all four "
             f"{int(measures.get('matched_data', 0)) - padding_bytes(coverage)}), "
             f"complete {int(measures.get('complete_data', 0))} ({float(measures.get('complete_data_percent', 0)):.3f}%)",
             f"  object padding: {padding.get('bytes', 0)} bytes in {padding.get('ranges', 0)} ranges, zeros the units' "
             f"own objects end with (matched, not fully linked); under labels of their own: "
             f"{after_files.get('bytes', 0)} bytes in {after_files.get('ranges', 0)} ranges after data-only files, "
             f"{literals.get('bytes', 0)} in {literals.get('ranges', 0)} behind literals, "
             f"{assembly.get('bytes', 0)} in {assembly.get('ranges', 0)} in maintained assembly; "
             f"not counted: {uncounted.get('sdk_member', {}).get('bytes', 0)} after SDK members",
             f"  timings: preparation {validation['preparation_seconds']:.1f}s, "
             f"report and validation {validation['report_and_validation_seconds']:.1f}s"]
    errors = validation.get('compile_errors', [])
    lines.append(f"  compile errors: {len(errors)}" + (':' if errors else ''))
    lines.extend(f'    {error}' for error in errors)
    lines.append(f"  report sha256 {validation['report_sha256']}; details in build/us/objdiff-report/validation.json")
    return lines


def generate(binary: Path, *, fresh: bool = False) -> int:
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for name in ('report.json', 'us_report.zip', 'validation.json'):
        (OUTPUT / name).unlink(missing_ok=True)
    before = input_fingerprint()
    revision = subprocess.check_output(['git','rev-parse','HEAD'], cwd=ROOT, text=True).strip()
    source_dirty = bool(objdiff_snapshot.git(ROOT, 'status', '--porcelain', '--untracked-files=normal',
                                             '--', *objdiff_snapshot.INPUTS))
    started = time.perf_counter()
    subprocess.run([str(ROOT / 'conker'), 'objdiff-report-prepare', *(['--fresh'] if fresh else [])],
                   cwd=ROOT, check=True)
    prepared = time.perf_counter()
    subprocess.run([str(binary), 'report', 'generate', '-p', str(OUTPUT), '-o', str(OUTPUT/'report.json')],
                   cwd=ROOT, check=True)
    coverage = json.loads((OUTPUT / 'coverage.json').read_text())
    report = json.loads((OUTPUT / 'report.json').read_text())
    config = json.loads((OUTPUT / 'objdiff.json').read_text())
    completion_notes = data_completion_notes(report, coverage, config)
    measured = int(report['measures'].get('total_code', 0))
    expected = coverage['expected_code_bytes']
    # Reused asset receipts are re-derived from this checkout here, after objdiff ran.
    validate_report(report, coverage, config, root=ROOT)
    for unit in coverage['units']:
        verify_input_files(unit)
        if objdiff_targets.sha256(OUTPUT / unit['target_path']) != unit['target_sha256']:
            raise ValueError(f'validated target changed during report generation: {unit["key"]}')
        if unit.get('base_path'):
            digest = unit.get('base_sha256') or unit['object_sha256']['base.o']
            if objdiff_targets.sha256(OUTPUT / unit['base_path']) != digest:
                raise ValueError(f'validated base changed during report generation: {unit["key"]}')
    if (before != input_fingerprint()
            or revision != subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()):
        raise ValueError('source inputs changed during report generation')
    # Round-trip through the native parser as an independent format smoke test.
    subprocess.run([str(binary), 'report', 'changes', str(OUTPUT/'report.json'), str(OUTPUT/'report.json'),
                    '-o', str(OUTPUT/'self-changes.json')], check=True, cwd=ROOT)
    with zipfile.ZipFile(OUTPUT/'us_report.zip', 'w', zipfile.ZIP_DEFLATED) as archive:
        archive.write(OUTPUT/'report.json', 'report.json')
    validation = {'snapshot_schema': 1, 'profile': 'us', 'source_dirty': source_dirty,
                  'git_revision': revision, 'source_fingerprint': before,
                  'scope': coverage['scope'], 'format_version': report['version'],
                  'expected_code_bytes': expected, 'reported_code_bytes': measured,
                  'mapped_code_bytes': coverage['mapped_code_bytes'],
                  'excluded_zero_bytes': coverage['excluded_zero_bytes'],
                  'per_unit_coverage_verified': True,
                  'target_method': coverage['target_method'],
                  'target_verification': coverage['target_verification'],
                  'expected_data_bytes': coverage.get('expected_data_bytes', 0),
                  'reported_data_bytes': int(report['measures'].get('total_data', 0)),
                  'data_target_verification': coverage.get('data_target_verification', {}),
                  'loaded_data_bytes': coverage.get('loaded_data_bytes', 0),
                  'stored_asset_bytes': coverage.get('stored_asset_bytes', 0),
                  'storage_verification': coverage.get('storage_verification', {}),
                  'data_coverage': 'Initialized CPU data plus bounded asset storage; unreconstructed spans have no candidate or credit',
                  'asset_candidates': coverage.get('asset_candidates', {}),
                  'asset_verification': {u['key']: {k: u.get(k) for k in (
                      'literal_payload_matches_rom', 'source_inputs', 'linked_inputs', 'target_verification',
                      'candidate_source', 'payload_sha256', 'receipt')}
                      for u in coverage['units'] if u.get('kind') == 'rebuilt_asset'},
                  'editable_source_inputs': {path: digest for u in coverage['units']
                      for path, digest in u.get('source_inputs', {}).items()},
                  'native_toolchain': json.loads((ROOT / 'toolchain/tools.lock.json').read_text())['objdiff_cli'],
                  'report_sha256': hashlib.sha256((OUTPUT/'report.json').read_bytes()).hexdigest(),
                  'preparation_seconds': prepared-started, 'report_and_validation_seconds': time.perf_counter()-prepared,
                  'completion_notes': completion_notes,
                  'comparison_copies': {u['key']: u['comparison_copy'] for u in coverage['units']
                                        if 'comparison_copy' in u},
                  'comparison_copy_errors': {u['key']: u['comparison_copy_error'] for u in coverage['units']
                                             if 'comparison_copy_error' in u},
                  'compile_errors': coverage['compile_errors'],
                  'object_padding': coverage.get('object_padding', {}),
                  'matched_data_without_padding': int(report['measures'].get('matched_data', 0))
                      - padding_bytes(coverage),
                  'existing_progress': state.summary(state.validate_project()[1])['code_bytes']['regions']['us'],
                  'measures': report['measures']}
    objdiff.write_json(OUTPUT/'validation.json', validation)
    print('\n'.join(summary_lines(validation, coverage, report)))
    print('Saved build/us/objdiff-report/report.json, validation.json and us_report.zip (local only).')
    return 2 if coverage['compile_errors'] else 0


if __name__ == '__main__':
    if sys.argv[1:] not in (['prepare'], ['prepare', '--fresh']):
        raise SystemExit('Use ./conker objdiff report [--fresh]')
    prepare(fresh=sys.argv[2:] == ['--fresh'])
