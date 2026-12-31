"""Resolve address-label aliases only after full linked-byte and ROM proof.

The normal symbolic differ remains authoritative for all other candidates.
The existing path supports undefined address-bearing bootstrap labels. A separate
debugger SI path also proves literal MMIO operands, retaining natural same-object
call resolution. The debugger also permits one explicitly reviewed empty-return
companion within its unchanged registered span. Reviewed main initialized data uses explicit ROM-backed placement manifests.
GAME also proves terminal alignment padding using complete reviewed units, and
places a unit's own .rodata only at its reviewed external address, proving
those linked bytes against checksum-validated ROM game data. Like main, GAME
attempts the proof for raw literal address pairs, and leaves exact same-unit
callback addresses (lui/addiu) to the linker. A global the GAME unit defines
itself resolves only through the reviewed manifest of scripts/game_defined_globals.py,
which also gives the one address at which the .bss of a unit with statics is linked.
Other paths reject local data relocations; no path rewrites originals.

An external symbol gets its address from its name when the name states one
(D_<address>, func_<address>, jtbl_<address>_game). Any other name is looked up
in the overlay's reviewed symbol file (reviewed_names), and a member of the unit
under proof is placed by its registered address in progress/functions.json.
Neither source decides a match: the linked bytes must still equal the ROM.
"""
from __future__ import annotations

from collections import Counter
import re
import struct
import subprocess
import json
from pathlib import Path
from typing import NamedTuple

from candidate_tables import Object32
import create_bootstrap_symbols
import layout_check
import rom_span

# Splat names low addresses without leading zeros (D_AB1950 is 0x00AB1950),
# so the address may be one to eight hex digits; the name still states it.
ADDRESS = re.compile(r"(?:D|func)_([0-9A-Fa-f]{1,8})")
DATA_ADDRESS = re.compile(r"D_([0-9A-Fa-f]{8})")
# Raw GAME switch dispatches name external original tables by address; the
# integrated build provides each at exactly that address.
GAME_TABLE = re.compile(r"jtbl_([0-9A-Fa-f]{8})_game")
# IDO calls its 64-bit runtime for a u64 shift written with the operator; the
# raw reference names the same libultra ll.o helper by address. The addresses
# follow from ll.o's fixed function order and the reviewed __ull_div/__ll_mul
# entries in config/game/us-sdk.ld. A helper is only ever a jal target of a GAME
# candidate, and the linked bytes still have to equal the ROM.
COMPILER_RUNTIME = {"__ull_rshift": 0x10026800, "__ll_lshift": 0x100268A4}
# The reviewed symbol file of each overlay. The overlay's raw reference is split
# with this file, and its link takes the address of every name that states none
# from it (scripts/create_bootstrap_symbols.py), so such a name means one
# address to the candidate, to the reference and to the built image. The two
# files give main's functions different addresses (0x80000000 for main itself,
# 0x10000000 as GAME calls them), so an overlay never reads the other's file.
SYMBOL_FILES = {"main": "config/symbols/us.txt", "debugger": "config/symbols/us.txt",
                "game": "config/symbols/game-us.txt"}


class ReviewedNames(NamedTuple):
    """What an overlay's reviewed symbol file says of names that state no address."""
    addresses: dict[str, int]  # Each name the file records exactly once.
    functions: frozenset[str]  # Those it records with type:func.
    refused: frozenset[str]  # Recorded twice, or against the inventory: no address.


NO_NAMES = ReviewedNames({}, frozenset(), frozenset())


def states_address(name: str) -> bool:
    """The build takes this name's address from its spelling, never from a symbol file."""
    return create_bootstrap_symbols.SYMBOL_PATTERN.fullmatch(name) is not None


def reviewed_names(root: Path, overlay: str, functions: list[dict] | None = None) -> ReviewedNames:
    """Read the addresses the overlay's reviewed symbol file gives to names.

    Only a name that states no address is taken, and only when the file records
    it once: the build would silently use the later of two records. A name
    whose record differs from the address the inventory registers for that
    function is refused too, and so is a D_/func_/jtbl_ label recorded at
    another address than it spells. The proof has no address for a refused or
    missing name, so definitions() fails closed on it. A missing file admits
    no name.

    The file is trusted for one thing only: which address a name means. A
    wrong record cannot produce a match, since the bytes linked with it must
    still equal the checksum-validated ROM.
    """
    path = root / SYMBOL_FILES[overlay]
    if not path.is_file():
        return NO_NAMES
    text = path.read_text(encoding="utf-8")
    records = []
    # The same record syntax as the build's own reader of this file.
    for match in create_bootstrap_symbols.RECORDED_PATTERN.finditer(text):
        end = text.find("\n", match.end())
        records.append((match["name"], int(match["address"], 16),
                        text[match.end():len(text) if end < 0 else end]))
    counts = Counter(name for name, _, _ in records)
    recorded = {name: address for name, address, _ in records if not states_address(name)}
    refused = {name for name in recorded if counts[name] != 1}
    # A label the file records at another address than its own spelling says
    # means two addresses: splat follows the record, the link the spelling.
    for name, address, _ in records:
        stated = ADDRESS.fullmatch(name) or GAME_TABLE.fullmatch(name)
        if stated is not None and int(stated[1], 16) != address:
            refused.add(name)
    inventory = root / "progress/functions.json"
    if functions is None:
        functions = json.loads(inventory.read_text())["functions"] if inventory.is_file() else []
    for entry in functions:
        region = entry.get("regions", {}).get("us")
        if region is None or SYMBOL_FILES.get(entry.get("overlay", "main")) != SYMBOL_FILES[overlay]:
            continue
        name, address = region.get("symbol"), region.get("vram")
        if name in recorded and (not isinstance(address, str) or recorded[name] != int(address, 16)):
            refused.add(name)
    addresses = {name: address for name, address in recorded.items() if name not in refused}
    typed = frozenset(name for name, _, rest in records
                      if name in addresses and re.search(r"\btype:func\b", rest))
    return ReviewedNames(addresses, typed, frozenset(refused))


def external_address(name: str, names: ReviewedNames | None) -> int | None:
    """The one address an undefined D_/func_ label or reviewed name means, or None."""
    match = ADDRESS.fullmatch(name)
    if names is not None and name in names.refused:
        return None
    if match is not None:
        return int(match[1], 16)
    if names is None or states_address(name):
        return None
    return names.addresses.get(name)


def names_data(relocation, names: ReviewedNames | None) -> bool:
    """The relocation's target is a data address: a D_<address> label, or a
    name the reviewed symbol file records without type:func."""
    name = relocation[1][0]
    return (DATA_ADDRESS.fullmatch(name) is not None
            or (names is not None and name in names.addresses and name not in names.functions))


def runtime_alias(left: str, right: str) -> bool:
    """One name is a compiler runtime helper and the other states its address."""
    for helper, other in ((left, right), (right, left)):
        match = ADDRESS.fullmatch(other)
        if (helper in COMPILER_RUNTIME and other.startswith("func_") and match
                and int(match[1], 16) == COMPILER_RUNTIME[helper]):
            return True
    return False


def reviewed_empty_companion(obj: Object32, symbol: str, size: int) -> bool:
    """Recognize only 019A8's reviewed 0xBC body plus 1A64's empty return.

    This establishes symbol coverage, not a match. Both linked objects still
    have to equal the independently ROM-validated complete 0xC4-byte raw span.
    """
    if (symbol, size) != ("debugger_start_si_dma", 0xC4):
        return False
    records = []
    for table, entries in obj.symbols.items():
        for index, entry in enumerate(entries):
            # Object32 deliberately omits st_info/st_other from its public tuple.
            info, other = obj.unpack(">BB", obj.sections[table][4] + index * 16 + 12)
            records.append((entry, info, other))
    primary = [record for record in records if record[0][0] == symbol]
    companion = [record for record in records if record[0][0] == "func_16001A64"]
    if len(primary) != 1 or len(companion) != 1:
        return False
    main, info, other = primary[0]
    tail, tail_info, tail_other = companion[0]
    _, origin, extent, text = main
    if (info != 0x12 or other != 0 or tail_info != 0x12 or tail_other != 0
            or extent != 0xBC or tail != ("func_16001A64", origin + 0xBC, 8, text)
            or not 0 < text < len(obj.sections)
            or obj.sections[text][1:3] != (1, 6)
            or origin % 4 or origin + size > len(obj.section(text))):
        return False
    # Any additional function entry or sized symbol intersecting the reviewed
    # span would make this two-member coverage ambiguous. IDO emits a local
    # STT_SECTION symbol covering all of .text; that is section metadata, not
    # another function. Accept only its canonical zero/full-section extent.
    for entry, kind, visibility in records:
        if entry in (main, tail):
            continue
        name, value, length, section = entry
        if section == text and kind & 15 == 3:
            if (kind != 3 or visibility != 0 or name not in ("", ".text")
                    or value != 0 or length not in (0, len(obj.section(text)))):
                return False
            continue
        if section == text and ((length > 0 and value < origin + size and value + length > origin)
                                or (kind & 15 == 2 and origin <= value < origin + size)):
            return False
    if any(section == text and origin + 0xBC <= offset < origin + size
           for section, offset in obj.relocations):
        return False
    return (obj.word(text, origin + 0xB4), obj.word(text, origin + 0xB8),
            obj.word(text, origin + 0xBC), obj.word(text, origin + 0xC0)) == (0x03E00008, 0, 0x03E00008, 0)


def function(obj: Object32, symbol: str, size: int, *, reference: bool = False,
             padding: bool = False, empty_companion: bool = False):
    matches = [s for symbols in obj.symbols.values() for s in symbols if s[0] == symbol]
    if len(matches) != 1:
        raise ValueError("alias proof requires one function symbol")
    _, origin, extent, section = matches[0]
    if padding:
        valid_extent = 0 < extent <= size
    else:
        valid_extent = (extent in ((0, size) if reference else (size,))
                        or (empty_companion and not reference
                            and reviewed_empty_companion(obj, symbol, size)))
    if not valid_extent:
        raise ValueError("alias proof function extent differs from registered span")
    if (size <= 0 or size % 4 or origin % 4 or extent % 4
            or origin + size > len(obj.section(section))
            or obj.sections[section][1] != 1 or not obj.sections[section][2] & 4):
        raise ValueError("alias proof function exceeds its text section")
    if padding and any(name and name != symbol and index == section
                       and origin + extent <= value < origin + size
                       for symbols in obj.symbols.values()
                       for name, value, _, index in symbols):
        raise ValueError("alias proof padding overlaps the next text symbol")
    return origin, section


def address_alias_present(candidate: Object32, reference: Object32, symbol: str, size: int,
                          *, literals: bool = False, own_rodata: bool = False,
                          empty_companion: bool = False,
                          names: ReviewedNames | None = None) -> bool:
    """Whether the two sides spell one data address in two ways.

    ``names`` is the overlay's reviewed_names(): with it a side may name the
    address by a reviewed data name instead of a D_<address> label.
    """
    origin, section = function(candidate, symbol, size, empty_companion=empty_companion)
    raw_origin, raw_section = function(reference, symbol, size, reference=True)
    rodata = game_rodata(candidate) if own_rodata else None
    # GAME only: a static is reached through the unit's .bss section symbol,
    # and asm-differ does not compare that operand with the reference's name.
    if own_rodata and own_storage_reference(candidate, symbol):
        return True
    for offset in range(0, size, 4):
        left = candidate.relocations.get((section, origin + offset))
        right = reference.relocations.get((raw_section, raw_origin + offset))
        if (left and right and left[0] == right[0] and left[0] in (5, 6)
                and names_data(left, names) and names_data(right, names)
                and left[1][0] != right[1][0]):
            return True
        if (left and right and left[0] == right[0] == 4
                and runtime_alias(left[1][0], right[1][0])):
            return True
        # A literal address has no relocation at all. Eligibility is only a
        # reason to attempt the independent linked-byte proof, never equality.
        if literals and ((left is None) != (right is None)):
            relocation = left or right
            if relocation[0] in (5, 6) and names_data(relocation, names):
                return True
            # GAME only: the candidate reads its unit's own .rodata where the
            # reference spells the address as a bare literal pair. The proof
            # still places that .rodata only at its reviewed address and
            # compares it, and every unit byte, with the ROM.
            if (rodata is not None and right is None and relocation[0] in (5, 6)
                    and relocation[1][3] == rodata):
                return True
    return False


def own_storage_reference(obj: Object32, symbol: str) -> bool:
    """The function reaches uninitialised storage of its own object without a
    name that states an address: a static, through the section symbol."""
    matches = [s for symbols in obj.symbols.values() for s in symbols if s[0] == symbol]
    if len(matches) != 1:
        raise ValueError("static storage check requires one function symbol")
    _, origin, extent, section = matches[0]
    return any(location == section and origin <= offset < origin + extent
               and 0 < target < len(obj.sections) and obj.sections[target][1] == 8
               and not DATA_ADDRESS.fullmatch(name)
               for (location, offset), (_, (name, _, _, target)) in obj.relocations.items())


def require_storage_proof(candidate: Path, symbol: str) -> None:
    """Reject a symbolic zero for a function that reads its unit's statics.

    asm-differ ignores `.bss` operands, so only the linked proof compares the
    address with the ROM. Call this when no such proof was obtained.
    """
    obj = Object32(candidate.read_bytes())
    if own_storage_reference(obj, symbol):
        raise ValueError(
            f"{symbol} reads a static of its unit, and no linked proof covers its address: the unit's "
            ".bss needs a reviewed static_storage entry in config/game/us-defined-globals.json that "
            "links the complete unit to the ROM bytes")


def definitions(obj: Object32, *, text_addresses: dict[str, int] | None = None,
                text_section: int | None = None, text_base: int = 0,
                private_sections: frozenset[int] = frozenset(),
                game_tables: bool = False, function_addresses: bool = False,
                relocations=None, runtime_helpers: bool = False,
                defined_section: int | None = None,
                defined_globals: dict[str, int] | None = None,
                names: ReviewedNames | None = None) -> dict[str, int] | None:
    """Give every external symbol the object refers to its one address, or None.

    A name that states its address (D_<address>, func_<address>, and for GAME
    jtbl_<address>_game) resolves to it. Any other name resolves only through
    ``names``, the overlay's reviewed_names(); one that is missing or refused
    there fails closed. ``text_addresses`` are the registered addresses of the
    unit's own members: a defined callee is left to the linker, and only when
    it stands exactly where the inventory registers it.
    """
    result = {}
    for kind, (name, value, extent, section) in (obj.relocations.values()
                                                 if relocations is None else relocations):
        if section in private_sections:
            # Preserve natural linker resolution of actual reviewed storage.
            # Do not assign an address to an individual variable or section symbol.
            if (kind not in (2, 5, 6) or not 0 < section < len(obj.sections)
                    or value < 0 or value >= obj.sections[section][5]
                    or extent < 0 or value + extent > obj.sections[section][5]):
                return None
            continue
        if defined_section is not None and section == defined_section:
            # A reviewed unit-defined global: the assignment written from this
            # result replaces the object's own .bss definition at link time.
            if kind not in (5, 6) or name not in (defined_globals or {}):
                return None
            result[name] = defined_globals[name]
            continue
        if names is not None and name in names.refused:
            return None
        match = ADDRESS.fullmatch(name)
        if runtime_helpers and name in COMPILER_RUNTIME:
            # Only ever a jal target, at the helper's one address. A record of
            # the reviewed symbol file may confirm that address, never move it.
            if (kind != 4 or section or value != 0 or names is not None
                    and names.addresses.get(name, COMPILER_RUNTIME[name]) != COMPILER_RUNTIME[name]):
                return None
            result[name] = COMPILER_RUNTIME[name]
            continue
        if match is None and game_tables and kind in (5, 6) and not section:
            match = GAME_TABLE.fullmatch(name)
        # A spelling that states an address in a form this proof does not read
        # (a jtbl_ label outside a GAME HI16/LO16 pair, a suffixed label) stays
        # unsupported: the build would take its address from the spelling.
        if kind not in (2, 4, 5, 6) or (match is None and states_address(name)):
            return None
        if section:
            # Only real, uniquely defined, reviewed same-unit callees (or, for
            # GAME, their HI16/LO16 addresses). Leave them to the linker:
            # assigning their address in the script would conceal a
            # compressed or stale candidate's incorrect offsets. The inventory
            # registers where the member stands; a name that states an address
            # must state that one, and the reviewed symbol file must not
            # record another.
            matches = [s for syms in obj.symbols.values() for s in syms if s[0] == name]
            registered = None if text_addresses is None else text_addresses.get(name)
            if (kind not in ((4, 5, 6) if function_addresses else (4,))
                    or section != text_section or registered is None
                    or len(matches) != 1 or registered != text_base + value
                    or (match is not None and (not name.startswith("func_")
                                               or int(match[1], 16) != registered))
                    or (names is not None and names.addresses.get(name, registered) != registered)):
                return None
            continue
        if value != 0:
            return None
        # A name that states no address: only the reviewed symbol file knows it.
        address = int(match[1], 16) if match is not None else external_address(name, names)
        # A jal encodes a word address, so an unaligned target would link to
        # the same bytes as the aligned one below it.
        if address is None or (kind == 4 and address % 4):
            return None
        result[name] = address
    return result


SI_REGISTERS = frozenset({"D_A4800000", "D_A4800004", "D_A4800010", "D_A4800018"})


def si_literal_equivalent(candidate: Object32, reference: Object32,
                          symbol: str, size: int, *, empty_companion: bool = False) -> bool:
    """Recognize only the reviewed SI LUI plus word-load/store literal forms.

    This is eligibility for full linked-byte proof, never acceptance by itself.
    Repeated or ambiguous HI/LO uses and symbol addends deliberately fall back.
    """
    origin, section = function(candidate, symbol, size, empty_companion=empty_companion)
    raw_origin, raw_section = function(reference, symbol, size, reference=True)
    pairs = {}
    for (rel_section, offset), (kind, target) in reference.relocations.items():
        if rel_section != raw_section or not raw_origin <= offset < raw_origin + size:
            continue
        name, value, _, target_section = target
        if name not in SI_REGISTERS:
            continue
        if kind not in (5, 6) or target_section != 0 or value != 0:
            return False
        pairs.setdefault(name, []).append((kind, offset))
    if not pairs:
        return False
    for name, entries in pairs.items():
        if len(entries) != 2 or sorted(kind for kind, _ in entries) != [5, 6]:
            return False
        locations = dict(entries)
        upper_offset, lower_offset = locations[5], locations[6]
        if upper_offset >= lower_offset:
            return False
        upper = reference.word(raw_section, upper_offset)
        lower = reference.word(raw_section, lower_offset)
        base = (upper >> 16) & 31
        if (upper >> 26 != 15 or (upper >> 21) & 31 or base == 0
                or lower >> 26 not in (35, 43) or (lower >> 21) & 31 != base):
            return False
        # Original SI references have no symbol addend. Do not generalize this
        # path to arbitrary aliases or signed-low carry schedules.
        if upper & 0xFFFF or lower & 0xFFFF:
            return False
        current_upper = origin + upper_offset - raw_origin
        current_lower = origin + lower_offset - raw_origin
        if ((section, current_upper) in candidate.relocations
                or (section, current_lower) in candidate.relocations):
            return False
        literal_upper = candidate.word(section, current_upper)
        literal_lower = candidate.word(section, current_lower)
        if ((upper & 0xFFFF0000) != (literal_upper & 0xFFFF0000)
                or (lower & 0xFFFF0000) != (literal_lower & 0xFFFF0000)):
            return False
        low = literal_lower & 0xFFFF
        address = ((literal_upper & 0xFFFF) << 16) + (low if low < 0x8000 else low - 0x10000)
        if (address & 0xFFFFFFFF) != int(name[2:], 16):
            return False
    return True


def si_definitions(obj: Object32, symbol: str, start: int, size: int,
                   *, reference: bool = False, empty_companion: bool = False,
                   names: ReviewedNames | None = None) -> dict[str, int] | None:
    """Resolve undefined labels only; never rebind compacted C definitions.

    An undefined name that states no address resolves through ``names``, the
    debugger's reviewed_names(); a defined callee must be named func_<address>.
    """
    origin, text = function(obj, symbol, size, reference=reference, empty_companion=empty_companion)
    text_start = start - origin
    if text_start < 0:
        return None
    defined = {}
    for table in obj.symbols.values():
        for entry in table:
            if entry[0]:
                defined.setdefault(entry[0], set()).add(entry)
    result = {}
    for (rel_section, offset), (kind, target) in obj.relocations.items():
        name, value, _, section = target
        match = ADDRESS.fullmatch(name)
        if len(defined.get(name, ())) != 1:
            return None
        if section == 0:
            address = external_address(name, names)
            if kind not in (2, 4, 5, 6) or value != 0 or address is None or (kind == 4 and address % 4):
                return None
            result[name] = address
            continue
        if (match is None or kind != 4 or rel_section != text or section != text
                or not name.startswith("func_") or value % 4
                or not 0 <= value < len(obj.section(text))):
            return None
        word = obj.word(text, offset)
        if word >> 26 != 3:
            return None
        # Calls in unrelated compacted C can retain their natural resolution.
        # Calls in this span must already land at the canonical address. Do not
        # override a definition to hide omitted GLOBAL_ASM bytes in its prefix.
        if origin <= offset < origin + size:
            if (word & 0x03FFFFFF
                    or text_start + value != int(match[1], 16)):
                return None
    return result


def comparison_object(payload: bytes, symbol: str) -> bytes:
    """Package already verified linked bytes for bounded object-mode display."""
    strings = b"\0" + symbol.encode("ascii") + b"\0"
    names = b"\0.text\0.symtab\0.strtab\0.shstrtab\0"
    symbols = bytes(16) + struct.pack(">IIIBBH", 1, 0, len(payload), 0x12, 0, 1)
    sections = [(0, 0, 0, b"", 0, 0, 0), (1, 1, 6, payload, 0, 0, 0),
                (7, 2, 0, symbols, 3, 1, 16), (15, 3, 0, strings, 0, 0, 0),
                (23, 3, 0, names, 0, 0, 0)]
    body = bytearray(52)
    headers = []
    for name, kind, flags, data, link, info, entsize in sections:
        body.extend(bytes(-len(body) % 4))
        headers.append(struct.pack(">10I", name, kind, flags, 0, len(body), len(data), link, info, 4, entsize))
        body.extend(data)
    body.extend(bytes(-len(body) % 4))
    offset = len(body)
    body.extend(b"".join(headers))
    body[:52] = struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + bytes(9),
                            1, 8, 1, 0, 0, offset, 0x10001000, 52, 0, 0, 40, len(sections), 4)
    return bytes(body)


def linked_span(path: Path, obj: Object32, symbol: str, start: int, size: int,
                symbols: dict[str, int], output: Path, *, reference: bool,
                padding: bool = False, empty_companion: bool = False,
                section_placements: dict[str, tuple[int, int]] | None = None) -> bytes:
    origin, _ = function(obj, symbol, size, reference=reference, padding=padding,
                         empty_companion=empty_companion)
    if start < origin:
        raise ValueError("alias proof has an invalid text address")
    script = output.with_suffix(".ld")
    # ld puts the object's own orphan .bss after the last of these sections, so
    # they are written by address: by name, a later pool can follow a lower one
    # (.rodata.x_128 sorts before .rodata.x_30) and the orphan then overlaps it.
    placed = sorted((section_placements or {}).items(), key=lambda item: (item[1][0], item[0]))
    private_data = "".join(f" {name} 0x{address:X} : SUBALIGN({alignment}) {{ *({name}) }}"
                            for name, (address, alignment) in placed)
    # Comparison-only ABI metadata is not ROM storage. Its automatic orphan
    # placement can overlap explicitly mapped small data. No GP-relative
    # relocations are admitted by the private-data proof.
    metadata = " /DISCARD/ : { *(.reginfo .MIPS.abiflags) }" if section_placements else ""
    script.write_text(f"SECTIONS {{ .text 0x{start - origin:X} : SUBALIGN(4) {{ *(.text) }}{private_data}{metadata} }}\n"
                      + "".join(f"{name} = 0x{value:X};\n" for name, value in sorted(symbols.items())))
    subprocess.run(["mips-linux-gnu-ld", "-T", str(script), "-o", str(output.with_suffix(".elf")),
                    str(path)], check=True, capture_output=True, text=True)
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "--only-section=.text",
                    str(output.with_suffix(".elf")), str(output.with_suffix(".bin"))],
                   check=True, capture_output=True, text=True)
    payload = output.with_suffix(".bin").read_bytes()[origin:origin + size]
    if len(payload) != size:
        raise ValueError("linked alias proof is truncated")
    return payload


def prepare(root: Path, candidate: Path, reference: Path, assembly: Path,
            symbol: str, start: int, size: int, *, overlay: str = "game") -> tuple[Path, Path] | None:
    current = Object32(candidate.read_bytes())
    raw = Object32(reference.read_bytes())
    # This is an explicit reviewed debugger composition, never a generic smaller
    # function extent exception. The canonical start and full size cannot change.
    data_layout = None
    empty_companion = (overlay, symbol, start, size) == (
        "debugger", "debugger_start_si_dma", 0x160019A8, 0xC4)
    # Ordinary size mismatches remain useful symbolic diagnostics, not tooling failures.
    names = reviewed_names(root, overlay)
    try:
        eligible = address_alias_present(current, raw, symbol, size, empty_companion=empty_companion,
                                         names=names)
        if eligible and overlay != "debugger":
            # Preserve the existing game path and its restrictions unchanged.
            # Compiler runtime helpers are resolved for GAME candidates only.
            current_symbols = definitions(current, runtime_helpers=True, names=names)
            raw_symbols = definitions(raw, names=names)
        elif overlay == "debugger" and (eligible or si_literal_equivalent(
                current, raw, symbol, size, empty_companion=empty_companion)):
            import linked_debugger_data
            current_symbols = None
            raw_symbols = si_definitions(raw, symbol, start, size, reference=True, names=names)
        else:
            return None
    except ValueError:
        return None
    if overlay == 'debugger':
        try:
            data_layout = linked_debugger_data.context(root, current, symbol, start, names)
        except linked_debugger_data.CandidateMismatch:
            return None
        if data_layout:
            current_symbols = data_layout['definitions']
        else:
            try:
                current_symbols = si_definitions(
                    current, symbol, start, size, empty_companion=empty_companion, names=names)
            except ValueError:
                return None
    if current_symbols is None or raw_symbols is None:
        return None
    code, base, _ = rom_span.code_image(root, overlay)
    expected = rom_span.raw_span(assembly.read_text(), start, size, code, base)
    output = root / "build/us/linked-aliases" / symbol
    output.mkdir(parents=True, exist_ok=True)
    raw_bytes = linked_span(reference, raw, symbol, start, size, raw_symbols,
                            output / "reference", reference=True)
    if raw_bytes != expected:
        raise ValueError("linked raw-reference span differs from the US ROM")
    current_bytes = linked_span(candidate, current, symbol, start, size, current_symbols,
                                output / "candidate", reference=False, empty_companion=empty_companion,
                                section_placements=data_layout['placements'] if data_layout else None)
    if data_layout and not linked_debugger_data.verify(root, output / "candidate.elf", data_layout):
        return None
    if current_bytes != raw_bytes:
        return None
    paths = output / "candidate.o", output / "reference.o"
    for path, payload in zip(paths, (current_bytes, raw_bytes)):
        path.write_bytes(comparison_object(payload, symbol))
    return paths


def main_eligible(candidate: Path, reference: Path, symbol: str, size: int,
                  names: ReviewedNames | None = None) -> bool:
    """Keep the mixed-context path restricted to aliases and short extents.

    ``names`` is reviewed_names(root, "main"); without it only D_<address>
    labels count as data addresses.
    """
    current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
    matches = [s for syms in current.symbols.values() for s in syms if s[0] == symbol]
    if len(matches) != 1:
        raise ValueError("main comparison requires one candidate function symbol")
    if 0 < matches[0][2] < size:
        return True
    try:
        return address_alias_present(current, raw, symbol, size, literals=True, names=names)
    except ValueError:
        return False


def game_eligible(candidate: Path, reference: Path, symbol: str, size: int,
                  names: ReviewedNames | None = None) -> bool:
    """Attempt full-unit proof for aliases or a short terminal-padding extent.

    The focused object can lack section padding. Eligibility never supplies
    those bytes: prepare_game requires them in the freshly built complete unit.
    ``names`` is reviewed_names(root, "game"); without it only D_<address>
    labels count as data addresses.
    """
    current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
    try:
        function(raw, symbol, size, reference=True)
        if game_padding_extent(current, symbol, size) is not None:
            return True
        return address_alias_present(current, raw, symbol, size, literals=True, own_rodata=True,
                                     names=names)
    except ValueError:
        return False


def game_padding_extent(obj: Object32, symbol: str, size: int) -> int | None:
    """Recognize at most three words of possible 16-byte terminal alignment."""
    matches = [s for symbols in obj.symbols.values() for s in symbols if s[0] == symbol]
    if len(matches) != 1:
        raise ValueError("game padding proof requires one function symbol")
    _, _, extent, _ = matches[0]
    if size % 4 or extent % 4 or not 0 < size - extent < 16 or extent <= 0:
        return None
    # Require the complete payload even in the reduced focused object.
    function(obj, symbol, extent)
    return extent


class ShortInteriorExtent(Exception):
    """A short non-terminal GAME candidate; never a proof and never a match.

    Callers keep the symbolic focused diff but must score only `extent` bytes:
    the focused object lacks the real neighbor, so alignment can fill the gap.
    """

    def __init__(self, symbol: str, extent: int):
        super().__init__(f"{symbol} candidate extent {extent:#x} is short of a non-terminal span")
        self.extent = extent


def game_interior_short_extent(obj: Object32, symbol: str, size: int,
                               start: int, unit_end: int) -> int | None:
    """Return a short non-terminal extent, which is an ordinary mismatch.

    Another text symbol starts inside the registered span, so the shortfall
    cannot be terminal alignment and no padding proof applies.
    """
    extent = game_padding_extent(obj, symbol, size)
    if extent is None or start + size == unit_end:
        return None
    origin, section = function(obj, symbol, extent)
    if any(name and name != symbol and index == section
           and origin + extent <= value < origin + size
           for symbols in obj.symbols.values()
           for name, value, _, index in symbols):
        return extent
    return None


def game_terminal_padding(obj: Object32, symbol: str, size: int,
                          start: int, unit_end: int) -> bool:
    """Validate physical terminal padding; ROM/unit equality is still required."""
    extent = game_padding_extent(obj, symbol, size)
    if extent is None:
        return False
    origin, section = function(obj, symbol, size, padding=True)
    end = origin + size
    if start + size != unit_end or unit_end % 16 or end != len(obj.section(section)):
        raise ValueError("game padding proof requires the complete terminal text span")
    tail_start = origin + extent
    if any(obj.section(section)[tail_start:end]):
        raise ValueError("game padding proof requires zero terminal alignment bytes")
    if any(index == section and tail_start <= offset < end for index, offset in obj.relocations):
        raise ValueError("game padding proof cannot relocate terminal alignment bytes")
    if any(target == section and name != symbol
           and (tail_start <= value < end or length > 0 and value < end and value + length > tail_start)
           for name, value, length, target in obj.non_section_symbols):
        raise ValueError("game padding proof overlaps another text symbol")
    return True


def game_unit_registered(root: Path, source: str, symbol: str) -> bool:
    """Registered units cannot fall back to a focused-only alias proof."""
    path = root / "progress/source_units.json"
    if not path.is_file():
        return False
    units = json.loads(path.read_text())["source_units"]
    return any(unit["source"] == source or symbol in unit["functions"] for unit in units)


def game_context(root: Path, source: str, symbol: str, start: int, size: int,
                 names: ReviewedNames | None = None):
    """Resolve one complete, contiguous, reviewed US GAME source unit.

    Every member's address is its registered ``vram``; the unit is accepted
    only when those addresses and spans tile its reviewed interval exactly. A
    member named func_<address> must be named for that address, and a member
    with any other name must not be refused by ``names`` (reviewed_names(root,
    "game"), read here when not given).
    """
    inventory = json.loads((root / "progress/functions.json").read_text())["functions"]
    if names is None:
        names = reviewed_names(root, "game", inventory)
    matches = [entry for entry in inventory
               if entry.get("regions", {}).get("us", {}).get("symbol") == symbol]
    if len(matches) != 1:
        raise ValueError("game comparison requires one registered function")
    entry = matches[0]
    if (entry.get("overlay") != "game" or entry["source"] != source
            or Path(source).as_posix() != source or Path(source).is_absolute()
            or ".." in Path(source).parts
            or int(entry["regions"]["us"]["vram"], 16) != start):
        raise ValueError("game comparison source, address or full span differs from registration")
    units = json.loads((root / "progress/source_units.json").read_text())["source_units"]
    owners = [unit for unit in units
              if unit["source"] == source or entry["symbol"] in unit["functions"]]
    if (len(owners) != 1 or owners[0]["source"] != source
            or entry["symbol"] not in owners[0]["functions"]
            or owners[0].get("boundary_evidence", {}).get("us", {}).get("reviewed") is not True):
        raise ValueError("game comparison requires one reviewed source-unit owner")
    unit = owners[0]
    identifiers = unit["functions"]
    if len(set(identifiers)) != len(identifiers) or not identifiers:
        raise ValueError("game comparison has ambiguous source-unit membership")
    members = []
    for identifier in identifiers:
        found = [member for member in inventory if member["symbol"] == identifier]
        if (len(found) != 1 or found[0]["source"] != source
                or found[0].get("overlay") != "game" or "us" not in found[0]["regions"]
                or any(other is not unit and identifier in other["functions"] for other in units)):
            raise ValueError("game comparison has an ambiguous or foreign source-unit member")
        members.append(found[0])
    if {member["symbol"] for member in inventory if member.get("source") == source} != set(identifiers):
        raise ValueError("game comparison omits a registered source-unit member")
    bounds = unit["regions"]["us"]
    boundary_start, boundary_end = int(bounds["start"], 16), int(bounds["end"], 16)
    extent = boundary_end - boundary_start
    game_identifiers = {member["symbol"] for member in inventory
                        if member.get("overlay") == "game" and "us" in member.get("regions", {})}
    for other in units:
        region = other.get("regions", {}).get("us")
        if other is unit or region is None or not game_identifiers.intersection(other["functions"]):
            continue
        other_start, other_end = int(region["start"], 16), int(region["end"], 16)
        if other_start < 0 or other_end <= other_start:
            raise ValueError("game comparison has invalid foreign source-unit bounds")
        # Ownership comes from registered unit intervals even when a foreign
        # final member has no size_bytes. Touching half-open boundaries are safe.
        if boundary_start < other_end and other_start < boundary_end:
            raise ValueError("game comparison overlaps another registered GAME source unit")
    unit_start = int(members[0]["regions"]["us"]["vram"], 16)
    cursor = unit_start
    addresses = {}
    spans = {}
    for index, member in enumerate(members):
        region = member["regions"]["us"]
        address = int(region["vram"], 16)
        end = (int(members[index + 1]["regions"]["us"]["vram"], 16)
               if index + 1 < len(members) else unit_start + extent)
        span = region.get("size_bytes", end - address)
        name = region["symbol"]
        if (address != cursor or not isinstance(span, int) or span <= 0 or span % 4
                or name in addresses
                or (name != f"func_{address:08X}" if states_address(name)
                    else name in names.refused or names.addresses.get(name, address) != address)):
            raise ValueError("game comparison member spans are not contiguous and unambiguous")
        addresses[region["symbol"]] = address
        spans[region["symbol"]] = span
        cursor += span
    if spans[symbol] != size:
        raise ValueError("game comparison does not cover the full registered span")
    if unit_start % 16 or extent <= 0 or extent % 16 or cursor != unit_start + extent:
        raise ValueError("game comparison has an invalid complete unit extent or alignment")
    for member in inventory:
        region = member.get("regions", {}).get("us")
        if member.get("overlay") != "game" or region is None or member in members:
            continue
        address = int(region["vram"], 16)
        if (region["symbol"] in addresses or unit_start <= address < cursor
                or address < unit_start < address + int(region.get("size_bytes", 0))):
            raise ValueError("game comparison unit overlaps another registered function")
    return entry, unit, members, addresses, unit_start, extent, spans


GAME_RODATA_SCRIPT = "config/game/us-rodata.ld"


def game_rodata(obj: Object32) -> int | None:
    """Return the object's one read-only, allocated, nonempty .rodata section.

    A .rodata with other flags stays unsupported; see game_data for .data.
    """
    header = obj.unpack(">16sHHIIIIIHHHHHH", 0)
    names = obj.section(header[13])
    found = [index for index, section in enumerate(obj.sections)
             if names[section[0]:].split(b"\0", 1)[0] == b".rodata"]
    if len(found) != 1:
        return None
    _, kind, flags, _, _, size, _, _, alignment, _ = obj.sections[found[0]]
    if kind != 1 or flags != 2 or size <= 0 or size % 4 or alignment > 16:
        return None
    return found[0]


def game_rodata_placement(root: Path, source: str) -> tuple[str, int, int | None, int | None] | None:
    """Read the unit's single reviewed external .rodata placement.

    Returns the section name, its reviewed address, the asserted section size
    and the reviewed payload size. A missing, split or shared placement fails
    closed: the proof never chooses an address for unreviewed rodata.
    """
    path = root / GAME_RODATA_SCRIPT
    if not path.is_file():
        return None
    script = path.read_text()
    stem = re.escape(Path(source).stem)
    if len(re.findall(r"\*" + stem + r"\.o\(\.rodata", script)) != 1:
        return None
    placements = re.findall(r"(\.game_rodata_\w+)\s+0x([0-9A-Fa-f]+)\s+\(INFO\)\s*:\s*SUBALIGN\(4\)\s*"
                            r"\{\s*\*" + stem + r"\.o\(\.rodata\)\s*\}", script)
    if len(placements) != 1:
        return None
    name, address = placements[0][0], int(placements[0][1], 16)
    sizes = re.findall(r"ASSERT\(SIZEOF\(" + re.escape(name) + r"\)\s*==\s*0x([0-9A-Fa-f]+)\s*,", script)
    payloads = re.findall(r"__" + re.escape(name[1:]) + r"_payload_size\s*=\s*0x([0-9A-Fa-f]+)\s*;", script)
    if len(sizes) > 1 or len(payloads) > 1 or address % 4:
        return None
    return (name, address, int(sizes[0], 16) if sizes else None,
            int(payloads[0], 16) if payloads else None)


def game_data(obj: Object32) -> int | None:
    """Return the object's one writable, allocated, nonempty .data section.

    An object without initialized data, or whose .data has any other shape,
    returns None; game_definitions then rejects the unsupported section.
    """
    header = obj.unpack(">16sHHIIIIIHHHHHH", 0)
    names = obj.section(header[13])
    found = [index for index, section in enumerate(obj.sections)
             if names[section[0]:].split(b"\0", 1)[0] == b".data" and section[5]]
    if len(found) != 1:
        return None
    _, kind, flags, _, _, size, _, _, alignment, _ = obj.sections[found[0]]
    if kind != 1 or flags != 3 or size % 4 or alignment > 16:
        return None
    return found[0]


def game_data_placement(root: Path, source: str) -> tuple[str, int, int | None, int | None] | None:
    """Read the unit's single reviewed external .data placement.

    Returns the section name, its reviewed address, the asserted section size
    and the reviewed payload size. A missing, shared or unasserted placement
    fails closed: the proof never chooses an address for unreviewed data.
    """
    path = root / GAME_RODATA_SCRIPT
    if not path.is_file():
        return None
    script = path.read_text()
    stem = re.escape(Path(source).stem)
    if len(re.findall(r"\*" + stem + r"\.o\(\.data", script)) != 1:
        return None
    placements = re.findall(r"(\.game_rodata_\w+_data)\s+0x([0-9A-Fa-f]+)\s+\(INFO\)\s*:\s*SUBALIGN\(4\)\s*"
                            r"\{\s*\*" + stem + r"\.o\(\.data\)\s*\}", script)
    if len(placements) != 1:
        return None
    name, address = placements[0][0], int(placements[0][1], 16)
    sizes = re.findall(r"ASSERT\(SIZEOF\(" + re.escape(name) + r"\)\s*==\s*0x([0-9A-Fa-f]+)\s*,", script)
    payloads = re.findall(r"__" + re.escape(name[1:]) + r"_payload_size\s*=\s*0x([0-9A-Fa-f]+)\s*;", script)
    if len(sizes) != 1 or len(payloads) > 1 or address % 16:
        return None
    return name, address, int(sizes[0], 16), int(payloads[0], 16) if payloads else None


def game_rodata_split_placements(root: Path, source: str,
                                 extent: int) -> list[tuple[str, int, int, int]] | None:
    """Read every reviewed sub-pool placement of a split-rodata unit.

    Returns (input section, address, size, object offset) for each range of
    the unit's ``split_game_rodata.LAYOUTS`` entry. Every range needs exactly
    one placement, one exact size assertion and the linker base symbol the
    build uses; no two placements overlap; and the runs of named ``const``
    objects stand in the ROM in the order of the source. Anything else fails
    closed.
    """
    import split_game_rodata

    stem = Path(source).stem
    layout = split_game_rodata.LAYOUTS.get(stem)
    path = root / GAME_RODATA_SCRIPT
    if layout is None or layout[0] != extent or not path.is_file():
        return None
    script = path.read_text()
    if re.search(r"\*" + re.escape(stem) + r"\.o\(\.rodata\)", script):
        return None
    prefix = split_game_rodata.section_prefix(stem)
    placements = []
    for item in layout[1]:
        offset, size = item[0], item[1]
        section = f".rodata.{prefix}_{offset:x}"
        name = f".game_rodata_{prefix}_{offset:x}"
        found = re.findall(re.escape(name) + r"\s+0x([0-9A-Fa-f]+)\s+\(INFO\)\s*:\s*SUBALIGN\(4\)\s*"
                           r"\{\s*\*" + re.escape(stem) + r"\.o\(" + re.escape(section) + r"\)\s*\}", script)
        sizes = re.findall(r"ASSERT\(SIZEOF\(" + re.escape(name) + r"\)\s*==\s*0x([0-9A-Fa-f]+)\s*,", script)
        adjust = f"\\s*-\\s*0x0*{offset:X}" if offset else ""
        bases = re.findall(r"__" + re.escape(name[1:]) + r"_base\s*=\s*ADDR\(" + re.escape(name) + r"\)"
                           + adjust + r"\s*;", script, flags=re.IGNORECASE)
        if (len(found) != 1 or len(sizes) != 1 or int(sizes[0], 16) != size or len(bases) != 1
                or len(re.findall(re.escape(section) + r"\)", script)) != 1):
            return None
        address = int(found[0], 16)
        if address % 4:
            return None
        placements.append((section, address, size, offset))
    spans = sorted((address, address + size) for _, address, size, _ in placements)
    if any(first[1] > second[0] for first, second in zip(spans, spans[1:])):
        return None  # two pieces would stand on the same ROM bytes
    named = [address for item, (_, address, _, _) in zip(layout[1], placements) if len(item) == 3]
    if named != sorted(named):
        return None  # const objects stand in the ROM in the order the source defines them
    return placements


def linked_section(path: Path, name: str, *, storage: bool = False) -> tuple[int, bytes]:
    """Read one allocated section's address and bytes from a linked ELF32.

    ``storage`` reads a NOBITS section, which holds no bytes in the file.
    """
    data = path.read_bytes()
    header = struct.unpack_from(">16sHHIIIIIHHHHHH", data, 0)
    if header[0][:7] != b"\x7fELF\x01\x02\x01" or header[11] != 40:
        raise ValueError("linked alias proof requires a big-endian ELF32 image")
    sections = [struct.unpack_from(">10I", data, header[6] + 40 * index) for index in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    found = [section for section in sections
             if strings[section[0]:].split(b"\0", 1)[0] == name.encode("ascii")]
    if storage and len(found) == 1 and found[0][1] == 8:
        return found[0][3], bytes(found[0][5])
    if storage or len(found) != 1 or found[0][1] != 1 or found[0][4] + found[0][5] > len(data):
        raise ValueError(f"linked alias proof requires one {name} payload")
    return found[0][3], data[found[0][4]:found[0][4] + found[0][5]]


def game_definitions(obj: Object32, addresses: dict[str, int], section: int,
                     base: int, *, data: int | None = None,
                     defined: tuple[int, dict[str, int]] | None = None,
                     static_bss: int | None = None,
                     names: ReviewedNames | None = None) -> dict[str, int] | None:
    """Inspect the entire object, including dependencies outside the target.

    ``addresses`` are the registered addresses of the unit's members and
    ``names`` the reviewed names of GAME (reviewed_names); see definitions().

    ``data`` is the object's .data section when the unit has a reviewed
    placement for it; without one any initialized data stays unsupported.
    ``defined`` is the object's .bss section and the reviewed address of each
    global it defines there (game_defined_globals.reviewed_definitions);
    without it any storage of the object's own stays unsupported.
    ``static_bss`` is instead the .bss section of a unit with reviewed static
    storage; the linker resolves its globals and statics from the one reviewed
    section address, so nothing in it is assigned by name.
    """
    bss, defined_globals = defined if defined is not None else (None, None)
    defined_names = [name for symbols in obj.symbols.values() for name, _, _, _ in symbols if name]
    if len(defined_names) != len(set(defined_names)):
        return None
    rodata = game_rodata(obj)
    private = frozenset(index for index in (rodata, data, static_bss) if index is not None)
    text_relocations = []
    for (location_section, offset), relocation in obj.relocations.items():
        kind, (_, value, _, defined_section) = relocation
        if data is not None and location_section == data:
            # Initialized pointers are whole words to this unit's own text or
            # reviewed storage, or to an external that definitions() resolves.
            # The linked .data is still compared with the ROM before any proof.
            if kind != 2 or offset % 4:
                return None
            target = value + obj.word(data, offset)
            if defined_section == section:
                if target % 4 or not 0 <= target < len(obj.section(section)):
                    return None
                continue
            if defined_section and (defined_section not in private
                                    or not 0 <= target < obj.sections[defined_section][5]):
                return None
            text_relocations.append(relocation)
            continue
        if rodata is not None and location_section == rodata:
            # Jump-table words may only point into this unit's own text. The
            # linked rodata is still compared with the ROM before any proof.
            if kind != 2 or defined_section != section or offset % 4:
                return None
            target = value + obj.word(rodata, offset)
            if target % 4 or not 0 <= target < len(obj.section(section)):
                return None
            continue
        if location_section != section:
            return None
        text_relocations.append(relocation)
        if defined_section in private:
            # Literal, table and variable addresses resolve to the reviewed placement.
            if kind not in (5, 6):
                return None
            continue
        if bss is not None and defined_section == bss:
            # Accesses to a reviewed unit-defined global may carry an addend.
            if kind not in (5, 6):
                return None
            continue
        word = obj.word(location_section, offset)
        if defined_section and not (kind == 4 and word >> 26 == 3 and not word & 0x03FFFFFF
                                    or kind == 5 and word >> 21 == 0x1E0 and not word & 0xFFFF
                                    or kind == 6 and word >> 26 == 9 and not word & 0xFFFF):
            # A same-unit function is either a jal target or an exact
            # lui/addiu address (a callback), with no in-place addend.
            return None
    if any(index not in (section, rodata, data, bss, static_bss) and header[1] in (1, 8) and header[2] & 6 and header[5]
           for index, header in enumerate(obj.sections)):
        return None
    return definitions(obj, text_addresses=addresses, text_section=section, text_base=base,
                       private_sections=private,
                       game_tables=True, function_addresses=True, relocations=text_relocations,
                       runtime_helpers=True, defined_section=bss, defined_globals=defined_globals,
                       names=names)


def game_rodata_matches(root: Path, elf: Path, obj: Object32, rodata: int,
                        placement: tuple[str, int, int | None, int | None],
                        section: str = ".rodata") -> bool:
    """Compare the unit's linked .rodata (or .data) with ROM game data at its reviewed address."""
    import verify_game_rodata

    name, address, asserted, payload = placement
    linked_address, linked = linked_section(elf, section)
    if (linked_address != address or len(linked) != len(obj.section(rodata))
            or (asserted is not None and len(linked) != asserted)):
        return False
    data, data_vram, _ = rom_span.game_data(root)
    try:
        verify_game_rodata.verify_bytes(name, linked, len(linked), address, data, data_vram, payload)
    except ValueError:
        return False
    return True


def game_split_rodata_matches(root: Path, elf: Path,
                              placements: list[tuple[str, int, int, int]]) -> bool:
    """Compare each linked sub-pool with ROM game data at its reviewed address."""
    import verify_game_rodata

    data, data_vram, _ = rom_span.game_data(root)
    for section, address, size, _ in placements:
        linked_address, linked = linked_section(elf, section)
        if linked_address != address or len(linked) != size:
            return False
        try:
            verify_game_rodata.verify_bytes(section, linked, size, address, data, data_vram)
        except ValueError:
            return False
    return True


def prepare_game(root: Path, source: str, candidate: Path, reference: Path, assembly: Path,
                 symbol: str, start: int, size: int) -> tuple[Path, Path] | None:
    """Prove the target and every physical byte of its freshly built GAME unit."""
    names = reviewed_names(root, "game")
    entry, unit, members, addresses, unit_start, extent, spans = game_context(
        root, source, symbol, start, size, names)
    current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
    short = game_interior_short_extent(current, symbol, size, start, unit_start + extent)
    if short is not None:
        raise ShortInteriorExtent(symbol, short)
    padding = game_terminal_padding(current, symbol, size, start, unit_start + extent)
    if not padding and not address_alias_present(current, raw, symbol, size, literals=True,
                                                 own_rodata=True, names=names):
        return None
    measured, text_size, alignment = layout_check.archived_object_layout(current.data)
    layout_check.validate_layout(entry, unit, measured, text_size, alignment, "us", root=root)
    origin, section = function(current, symbol, size, padding=padding)
    if alignment != 16 or text_size != extent or start - origin != unit_start:
        raise layout_check.LayoutMismatch("game comparison needs the exact unit extent, origin and alignment")
    # Initialized data is admitted only at its reviewed whole-unit placement.
    data = game_data(current)
    data_placement = game_data_placement(root, source) if data is not None else None
    # Storage of the unit's own is admitted only as reviewed defined globals,
    # or as the complete reviewed .bss of a unit that owns statics.
    import game_defined_globals

    try:
        pins = game_defined_globals.manifest(root)
        reviewed_storage = game_defined_globals.static_storage(root, pins)
        bss, defined_globals, _ = game_defined_globals.reviewed_definitions(
            current, Path(source).stem, pins, reviewed_storage)
    except ValueError:
        return None
    statics = reviewed_storage.get(Path(source).stem)
    current_symbols = game_definitions(current, addresses, section, unit_start,
                                       data=data if data_placement is not None else None,
                                       defined=((bss, defined_globals)
                                                if bss is not None and statics is None else None),
                                       static_bss=bss if statics is not None else None, names=names)
    raw_origin, raw_section = function(raw, symbol, size, reference=True)
    # A raw reference that spans the unit defines its same-unit callees too;
    # they resolve only at the registered member addresses, as for the candidate.
    raw_symbols = game_definitions(raw, addresses, raw_section, start - raw_origin, names=names)
    if current_symbols is None or raw_symbols is None:
        return None
    if game_rodata(raw) is not None:
        return None  # Raw GAME references name external tables; never place their rodata.
    rodata, placement, split = game_rodata(current), None, None
    if rodata is not None:
        placement = game_rodata_placement(root, source)
        if placement is None:
            split = game_rodata_split_placements(root, source, len(current.section(rodata)))
            if split is None:
                return None
    for member in members:
        region = member["regions"]["us"]
        try:
            position, member_section = function(current, region["symbol"], spans[region["symbol"]],
                                                padding=True)
        except ValueError:
            # A member span that cannot be proven (for example an unregistered
            # symbol inside it) leaves the conservative symbolic comparison.
            return None
        if member_section != section or position != addresses[region["symbol"]] - unit_start:
            raise layout_check.LayoutMismatch("game comparison member has an incorrect text position")
    code, base, _ = rom_span.game_code(root)
    if unit_start != base + int(unit["regions"]["us"]["start"], 16):
        raise ValueError("game comparison unit base differs from the US ROM")
    expected = rom_span.raw_span(assembly.read_text(), start, size, code, base)
    unit_offset = unit_start - base
    expected_unit = code[unit_offset:unit_offset + extent]
    if unit_offset < 0 or len(expected_unit) != extent:
        raise ValueError("game comparison unit exceeds the US ROM")
    output = root / "build/us/linked-aliases" / symbol
    output.mkdir(parents=True, exist_ok=True)
    raw_bytes = linked_span(reference, raw, symbol, start, size, raw_symbols,
                            output / "reference", reference=True)
    if raw_bytes != expected:
        raise ValueError("linked raw-reference span differs from the US ROM")
    linked_path, linked_object, placements = candidate, current, None
    if placement is not None:
        placements = {".rodata": (placement[1], 4)}
    elif split is not None:
        # Split exactly as the build does; the splitter rejects any text
        # reference outside the reviewed table sites and literal pools.
        import split_game_rodata

        try:
            split_bytes = split_game_rodata.split(current.data, Path(source).stem)
        except (ValueError, KeyError, struct.error):
            return None
        linked_path = output / "candidate-split.o"
        linked_path.write_bytes(split_bytes)
        linked_object = Object32(split_bytes)
        placements = {section: (address, 4) for section, address, _, _ in split}
        prefix = split_game_rodata.section_prefix(Path(source).stem)
        current_symbols = dict(current_symbols)
        for _, address, _, offset in split:
            name = f"__game_rodata_{prefix}_{offset:x}_base"
            if name in current_symbols:
                return None
            current_symbols[name] = address - offset
    if data_placement is not None:
        placements = {**(placements or {}), ".data": (data_placement[1], 4)}
    if statics is not None:
        placements = {**(placements or {}), ".bss": (statics.address, game_defined_globals.BSS_ALIGNMENT)}
    current_bytes = linked_span(linked_path, linked_object, symbol, start, size, current_symbols,
                                output / "candidate", reference=False, padding=padding,
                                section_placements=placements)
    # linked_span writes the whole real .text section before extracting the
    # bounded display span. No fabricated alignment or cropped unit is accepted.
    complete = (output / "candidate.bin").read_bytes()
    if candidate.read_bytes() != current.data or reference.read_bytes() != raw.data:
        raise ValueError("game comparison objects changed during proof")
    if current_bytes != expected or complete != expected_unit:
        return None
    if placement is not None and not game_rodata_matches(
            root, output / "candidate.elf", current, rodata, placement):
        return None
    if split is not None and not game_split_rodata_matches(root, output / "candidate.elf", split):
        return None
    if data_placement is not None and not game_rodata_matches(
            root, output / "candidate.elf", current, data, data_placement, ".data"):
        return None
    if statics is not None:
        address, linked = linked_section(output / "candidate.elf", ".bss", storage=True)
        if address != statics.address or len(linked) != current.sections[bss][5]:
            return None
    paths = output / "candidate.o", output / "reference.o"
    for path, payload in zip(paths, (current_bytes, raw_bytes)):
        path.write_bytes(comparison_object(payload, symbol))
    return paths


def prepare_main(root: Path, source: str, candidate: Path, reference: Path, assembly: Path,
                 symbol: str, start: int, size: int) -> tuple[Path, Path] | None:
    """Prove a freshly compiled mixed main object, without altering its layout."""
    inventory = json.loads((root / "progress/functions.json").read_text())["functions"]
    matches = [entry for entry in inventory
               if entry.get("regions", {}).get("us", {}).get("symbol") == symbol]
    if len(matches) != 1:
        raise ValueError("main comparison requires one registered function")
    entry = matches[0]
    if (entry.get("overlay", "main") != "main" or entry["source"] != source
            or int(entry["regions"]["us"]["vram"], 16) != start):
        raise ValueError("main comparison source or address differs from registration")
    units = json.loads((root / "progress/source_units.json").read_text())["source_units"]
    units = [unit for unit in units if unit["source"] == source
             and entry["symbol"] in unit["functions"]]
    if (len(units) != 1
            or units[0].get("boundary_evidence", {}).get("us", {}).get("reviewed") is not True):
        return None
    unit = units[0]
    names = reviewed_names(root, "main", inventory)
    current, raw = Object32(candidate.read_bytes()), Object32(reference.read_bytes())
    measured, extent, alignment = layout_check.archived_object_layout(current.data)
    layout_check.validate_layout(entry, unit, measured, extent, alignment, "us", root=root)
    origin, section = function(current, symbol, size, padding=True)
    addresses = {}
    for identifier in unit["functions"]:
        members = [member for member in inventory if member["symbol"] == identifier]
        if len(members) != 1 or members[0]["source"] != source:
            raise ValueError("main comparison has an ambiguous source-unit member")
        region = members[0]["regions"].get("us")
        if region:
            # The registered address places a member, whatever it is called.
            if region["symbol"] in names.refused or region["symbol"] in addresses:
                raise ValueError("main comparison has an ambiguous source-unit member")
            addresses[region["symbol"]] = int(region["vram"], 16)
    registered_size = entry["regions"]["us"].get("size_bytes")
    if registered_size is None:
        bounds = unit["regions"]["us"]
        unit_end = min(addresses.values()) + int(bounds["end"], 16) - int(bounds["start"], 16)
        registered_size = min([address for address in addresses.values() if address > start]
                              + [unit_end]) - start
    following = [int(member["regions"]["us"]["vram"], 16) for member in inventory
                 if member.get("overlay", "main") == "main" and "us" in member["regions"]
                 and int(member["regions"]["us"]["vram"], 16) > start]
    registered_size = min([int(registered_size)] + [address - start for address in following])
    if size != registered_size:
        raise ValueError("main comparison does not cover the full registered span")
    # A registered span cannot consume any neighbor, even if its bytes happen
    # to agree. The full tail must already exist in the real mixed object.
    if any(start < address < start + size for address in addresses.values()):
        raise ValueError("main comparison span overlaps the next function")
    import main_private_data

    if main_private_data.mapping(root, source) is not None:
        return main_private_data.prepare(root, source, candidate, reference, assembly,
                                         symbol, start, size, addresses, names)
    current_symbols = definitions(current, text_addresses=addresses,
                                  text_section=section, text_base=start - origin, names=names)
    raw_symbols = definitions(raw, names=names)
    if current_symbols is None or raw_symbols is None:
        return None
    code, base, _ = rom_span.main_code(root)
    expected = rom_span.raw_span(assembly.read_text(), start, size, code, base)
    output = root / "build/us/linked-aliases" / symbol
    output.mkdir(parents=True, exist_ok=True)
    raw_bytes = linked_span(reference, raw, symbol, start, size, raw_symbols,
                            output / "reference", reference=True)
    if raw_bytes != expected:
        raise ValueError("linked raw-reference span differs from the US ROM")
    current_bytes = linked_span(candidate, current, symbol, start, size, current_symbols,
                                output / "candidate", reference=False, padding=True)
    if current_bytes != expected:
        return None
    paths = output / "candidate.o", output / "reference.o"
    for path, payload in zip(paths, (current_bytes, raw_bytes)):
        path.write_bytes(comparison_object(payload, symbol))
    return paths
