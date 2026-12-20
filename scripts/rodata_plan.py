#!/usr/bin/env python3
"""Read-only placement leads for a US GAME candidate's .rodata, never match proof."""
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
import struct
import subprocess
import sys

from candidate_tables import Object32
import diff
import linked_aliases
import matching_history
import project_state
import rom_span
import split_game_rodata

ROOT = Path(__file__).resolve().parents[1]


def reviewed(root, source):
    """Existing (offset, size, VRAM) ranges, independent of the new object."""
    layout = split_game_rodata.LAYOUTS.get(Path(source).stem)
    if layout:
        rows = linked_aliases.game_rodata_split_placements(root, source, layout[0])
        if not rows:
            raise ValueError("cannot establish existing split placements")
        return [(offset, size, address) for _, address, size, offset in rows]
    single = linked_aliases.game_rodata_placement(root, source)
    if single and (single[3] or single[2]):
        return [(0, single[3] or single[2], single[1])]
    return []


def relocate(obj, rodata, text, origin, size, vram):
    """Resolve only word relocations to this function. Never assume the TU's text base."""
    payload = bytearray(obj.section(rodata))
    cases = set()
    for (section, site), (kind, symbol) in obj.relocations.items():
        if section != rodata:
            continue
        if kind != 2 or symbol[3] != text:
            raise ValueError(f"unsupported .rodata relocation at +{site:#x}")
        relative = symbol[1] + obj.word(rodata, site) - origin
        if relative % 4 or not 0 <= relative < size:
            raise ValueError(f"case target outside candidate at +{site:#x}")
        struct.pack_into(">I", payload, site, vram + relative)
        cases.add(site)
    return bytes(payload), cases


def address(hi, lo):
    return ((hi & 0xffff) << 16) + (lo & 0xffff) - (0x10000 if lo & 0x8000 else 0)


def references(obj, rodata, text, origin, size, raw):
    """Pair REL entries in relocation order, which can differ from instruction order."""
    pairs = []
    pending = None
    for (section, site), (kind, sym) in obj.relocations.items():
        if section != text or sym[3] != rodata or not origin <= site < origin + size:
            continue
        word = obj.word(text, site)
        if kind == 5 and pending is None and word >> 26 == 15:
            pending = (site - origin, word, sym)
            continue
        if kind != 6 or not pending or sym != pending[2] or word >> 26 not in (9, 35, 49, 53):
            raise ValueError(f"unsupported or ambiguous HI16/LO16 at +{site - origin:#x}")
        high, hi, _ = pending
        pending = None
        low = site - origin
        offset = sym[1] + address(hi, word)
        if not 0 <= offset < obj.sections[rodata][5] or offset % 4:
            raise ValueError("unaligned or out-of-range pool reference")
        raw_hi = struct.unpack_from(">I", raw, high)[0]
        raw_lo = struct.unpack_from(">I", raw, low)[0]
        aligned = (raw_hi >> 16, raw_lo >> 16) == (hi >> 16, word >> 16)
        pairs.append((high, low, offset, address(raw_hi, raw_lo) if aligned else None))
    if pending or not pairs:
        raise ValueError("missing complete target HI16/LO16 references")
    return pairs


def propose(payload, cases, pairs, rom, base, existing):
    """Use raw instruction operands and unchanged reviewed sub-pools as anchors.

    No blind first-hit search for repeated float values. A gap or a conflicting
    anchor rejects the plan. Report a short all-zero tail separately.
    """
    anchors = {}
    cuts = {0, len(payload)}
    reviewed_end = 0

    def anchor(offset, addr):
        if addr % 4 or not base <= addr < base + len(rom):
            raise ValueError(f"reference outside GAME data at +{offset:#x}")
        if anchors.setdefault(offset, addr) != addr:
            raise ValueError(f"conflicting pool anchors at +{offset:#x}")

    for _, _, offset, addr in pairs:
        if addr is not None:
            anchor(offset, addr)
    for _, length, addr in existing:
        start = addr - base
        if start < 0 or start + length > len(rom) or length <= 0 or length % 4:
            raise ValueError("invalid reviewed range")
        chunk = rom[start:start + length]
        hits = [i for i in range(0, len(payload) - length + 1, 4) if payload.startswith(chunk, i)]
        if len(hits) == 1:
            pos = hits[0]
            anchor(pos, addr)
            cuts.update((pos, pos + length))
            reviewed_end = max(reviewed_end, pos + length)
    if not anchors:
        raise ValueError("no aligned ROM or reviewed placement anchors")
    for i in cases:
        if i - 4 not in cases:
            cuts.add(i)
        if i + 4 not in cases:
            cuts.add(i + 4)
    # Extrapolate from an anchor only across contiguous matching bytes.
    first = min(anchors)
    delta = anchors[first] - first
    mapping = {}
    for pos in range(0, len(payload), 4):
        if pos in anchors and anchors[pos] != delta + pos:
            cuts.add(pos)
            delta = anchors[pos] - pos
        addr = delta + pos
        index = addr - base
        # A following ROM word may itself be zero. A known payload boundary
        # outranks coincidental equality of the final alignment words.
        differs = index < 0 or rom[index:index + 4] != payload[pos:pos + 4]
        if ((pos == reviewed_end or differs) and len(payload) - pos <= 12
                and not any(payload[pos:]) and pos >= reviewed_end and pos > max(anchors)
                and not any(i >= pos for i in cases)
                and all(offset < pos for _, _, offset, _ in pairs)):
            break
        if differs:
            raise ValueError(f"pool differs from US ROM at +{pos:#x} (proposed {addr:#x})")
        mapping[pos] = addr
    if len(set(mapping.values())) != len(mapping):
        raise ValueError("overlapping proposed ranges")
    end = len(mapping) * 4
    if any(offset >= end for _, _, offset, _ in pairs):
        raise ValueError("reference outside mapped bytes")
    cuts = sorted({pos for pos in cuts if pos < end} | {end})
    return [(start, stop - start, mapping[start]) for start, stop in zip(cuts, cuts[1:])]


def plan(root, entry, path):
    if entry.get("overlay") != "game":
        raise ValueError("rodata-plan supports US GAME functions only")
    region = entry["regions"]["us"]
    vram = int(region["vram"], 0)
    obj = Object32(path.read_bytes())
    rodata = linked_aliases.game_rodata(obj)
    funcs = [s for s in obj.non_section_symbols if s[0] == region["symbol"]]
    if rodata is None or len(funcs) != 1:
        raise ValueError("need one target definition and one allocated .rodata section")
    _, origin, size, text = funcs[0]
    expected = diff.expected_function_size("us", region["symbol"])
    if (size <= 0 or size % 4 or origin % 4 or size > expected
            or origin + size > len(obj.section(text)) or not obj.sections[text][2] & 4):
        raise ValueError("unsupported function extent or non-executable section")
    game, layout, digest = rom_span.game_archive(root)
    pos = vram - int(layout["game_vram"], 0)
    if pos < 0 or pos + size > len(game.code):
        raise ValueError("function outside GAME text")
    payload, cases = relocate(obj, rodata, text, origin, size, vram)
    pairs = references(obj, rodata, text, origin, size, game.code[pos:pos + size])
    existing = reviewed(root, entry["source"])
    ranges = propose(payload, cases, pairs, game.data, int(layout["game_data_vram"], 0), existing)
    length = sum(n for _, n, _ in ranges)
    aligned = sum(addr is not None for _, _, _, addr in pairs)
    if any(section == rodata and (value >= length or value + extent > length)
           for _, value, extent, section in obj.non_section_symbols):
        raise ValueError("proposed tail includes a non-section symbol")
    print(f"{entry['symbol']} {entry['source']} US SHA1 {digest}")
    print(f"object .rodata {len(payload):#x}, ROM bytes equal {length}, "
          f"unmapped zero tail {len(payload) - length}, R_MIPS_32 cases {len(cases)}")
    print(f"target HI16/LO16 anchors aligned {aligned}/{len(pairs)}")
    for high, low, offset, addr in pairs:
        label = f"{addr:#010x}" if addr is not None else "unaligned instructions; unresolved"
        print(f"  text +{high:#x}/+{low:#x} -> pool +{offset:#x} {label}")
    for offset, size, addr in existing:
        print(f"existing +{offset:#x} size {size:#x} at {addr:#010x}")
    for offset, size, addr in ranges:
        kind = "table" if offset in cases else "data"
        checksum = hashlib.sha256(payload[offset:offset + size]).hexdigest()
        print(f"proposed {kind} +{offset:#x} size {size:#x} at {addr:#010x} sha256 {checksum}")

    def expand(rows):
        return [(i + offset, addr + i) for offset, size, addr in rows for i in range(0, size, 4)]

    if expand(existing) != expand(ranges):
        print("placement differs or is unknown; shared layout review and approval required")
    else:
        print("proposed bytes follow existing placement")
    print("Planning evidence only. Review ownership, padding and dispatch bounds. "
          "No match credit or changes to layout, inventory or source.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("identifier")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--object", type=Path, help="saved IDO ELF object; no compiler required")
    group.add_argument("--variant", type=Path, help="probe-compatible source variant")
    args = parser.parse_args()
    try:
        entry = matching_history.work_item(ROOT, args.identifier)
        path = args.object
        if path is None:
            import probe
            try:
                target = probe.resolve(args.identifier, "us")
                path = probe.build_variant(target, args.variant, 1)
                for line in probe.unit_report(target, probe.build_base(target), path):
                    print(line)
            except probe.ProbeError as error:
                raise ValueError(str(error)) from error
        plan(ROOT, entry, path)
    except (ValueError, OSError, KeyError, IndexError, struct.error,
            project_state.ProjectStateError, subprocess.CalledProcessError) as error:
        print(f"error: rodata plan: {error}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
