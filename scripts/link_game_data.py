#!/usr/bin/env python3
"""Verify the linked GAME initialized-data image and record its provenance.

The GAME data link (scripts/game_data_link.py, `make game-data-link`) emits
the whole image as link output: every reviewed unit and SDK placement in
config/game/us-rodata.ld and config/game/us-sdk.ld is an allocated section at
its original address, and every range no object owns yet is a gap section of
preserved ROM bytes. `objcopy -O binary` of those sections is the image.

This step checks that image against the checksum-validated ROM before it is
used: each placement's section holds its reviewed extent at its address, its
payload equals the ROM and its compiler padding is zero; each gap holds the
ROM bytes; the sections tile the image with no hole; and the image is their
contents in address order and equals the original decoded GAME data byte for
byte. The manifest records, per range, whether the bytes are a linked payload,
compiler padding or preserved, and which actual link input supplied them, so
reports can credit linked data without trusting placement alone.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import sys

import data_boundaries
from elf_sections import sections
import rom_span

ROOT = Path(__file__).resolve().parent.parent
PLACEMENT_SCRIPTS = ("config/game/us-rodata.ld", "config/game/us-sdk.ld")
BUILD_DIR = "build/game-integrated/us"
SCHEMA = 2
GAP_PREFIX = ".game_data_gap_"
SHF_ALLOC = 2


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def placements(root: Path, base: int, size: int) -> list[dict]:
    """Return reviewed initialized placements backed by the GAME data image."""
    result = []
    for path in PLACEMENT_SCRIPTS:
        for mapping in data_boundaries.external_mappings((root / path).read_text(), path):
            if mapping["input"] in (".bss", ".sbss"):
                continue
            inside = base <= mapping["start"] < mapping["end"] <= base + size
            if not inside:
                if mapping["start"] < base + size and mapping["end"] > base:
                    raise ValueError(f"{mapping['output']}: placement crosses a GAME data image boundary")
                continue  # e.g. SDK objects bound to main's initialized storage
            if mapping["linker_mode"] != "INFO":
                raise ValueError(f"{mapping['output']}: GAME data placements must be INFO "
                                 "in the code link; the data link allocates them")
            result.append(mapping)
    result.sort(key=lambda item: item["start"])
    for left, right in zip(result, result[1:]):
        if right["start"] < left["end"]:
            raise ValueError(f"{left['output']} and {right['output']} overlap")
    return result


def linked_objects(root: Path, sources: list[str]) -> dict[str, Path]:
    """Map each actual integrated C object by stem, as the linker selectors do."""
    result: dict[str, Path] = {}
    for source in sources:
        stem = Path(source).stem
        if stem in result:
            raise ValueError(f"ambiguous integrated object stem: {stem}")
        result[stem] = root / BUILD_DIR / (source.removesuffix(".c") + ".o")
    return result


def link_input(root: Path, mapping: dict, objects: dict[str, Path]) -> dict:
    """Name the one actual link input a reviewed selector consumes."""
    selector = mapping["input_selector"]
    match = re.fullmatch(r"\*(\w+)\.o\((\.[\w.]+)\)", selector)
    if match:
        path = objects.get(match[1])
        if path is None or not path.is_file():
            raise ValueError(f"{mapping['output']}: selector {selector} has no integrated C object")
        relative = path.relative_to(root).as_posix()
        return {"kind": "source", "object": relative,
                "source": relative.removeprefix(BUILD_DIR + "/").removesuffix(".o") + ".c",
                "object_sha256": sha256(path.read_bytes())}
    match = re.fullmatch(r"(build/game-libs/us/\w+\.a):(\w+\.o)\((\.[\w.]+)\)", selector)
    if match:
        archive = root / match[1]
        if not archive.is_file():
            raise ValueError(f"{mapping['output']}: missing SDK archive {match[1]}")
        return {"kind": "sdk", "archive": match[1], "member": match[2],
                "archive_sha256": sha256(archive.read_bytes())}
    raise ValueError(f"{mapping['output']}: unsupported selector {selector}")


def verify(elf: bytes, image: bytes, original: bytes, base: int, mappings: list[dict],
           inputs: list[dict]) -> list[dict]:
    """Check the linked image section by section and return its ranges."""
    linked = sections(elf, 2)
    expected = [(m["start"], m["start"] + m["emitted_size"], m["output"], m, origin)
                for m, origin in zip(mappings, inputs, strict=True)]
    for name, (header, _) in linked.items():
        if name.startswith(GAP_PREFIX):
            expected.append((header[3], header[3] + header[5], name, None, None))
    expected.sort(key=lambda item: item[0])
    ranges, contents, cursor = [], [], base
    for start, end, name, mapping, origin in expected:
        if start < cursor:
            raise ValueError(f"{name}: overlaps the previous linked section")
        if start > cursor:
            raise ValueError(f"{name}: no linked section covers 0x{cursor:X}-0x{start:X}")
        if name not in linked:
            raise ValueError(f"{name}: placement is missing from the GAME data link")
        header, payload = linked[name]
        # PROGBITS and allocated: the bytes are part of the linked image.
        if (header[1] != 1 or not header[2] & SHF_ALLOC or header[3] != start
                or header[5] != end - start):
            raise ValueError(f"{name}: linked section differs from its reviewed address, type or extent")
        rom = original[start - base:end - base]
        if mapping is None:
            if payload != rom:
                raise ValueError(f"{name}: gap bytes differ from US ROM GAME data")
            ranges.append(preserved(original, base, start, end) | {"output": name})
        else:
            size = mapping["end"] - start
            if payload[:size] != rom[:size]:
                raise ValueError(f"{name}: linked payload differs from US ROM GAME data at 0x{start:X}")
            if any(payload[size:]):
                raise ValueError(f"{name}: compiler padding beyond the payload is not zero")
            ranges.append({"start": start, "end": mapping["end"], "size": size,
                           "provenance": "linked", "output": name, "input": mapping["input"],
                           "input_selector": mapping["input_selector"], **origin,
                           "sha256": sha256(payload[:size])})
            if end > mapping["end"]:
                ranges.append({"start": mapping["end"], "end": end, "size": end - mapping["end"],
                               "provenance": "padding", "output": name})
        contents.append(payload)
        cursor = end
    if cursor != base + len(original):
        raise ValueError(f"linked sections end at 0x{cursor:X}, not at the GAME data image end")
    if image != b"".join(contents):
        raise ValueError("GAME data image is not the linked sections in address order")
    if image != original:
        raise ValueError("linked GAME data image differs from the US ROM")
    return ranges


def preserved(original: bytes, base: int, start: int, end: int) -> dict:
    payload = original[start - base:end - base]
    return {"start": start, "end": end, "size": end - start, "provenance": "preserved",
            "sha256": sha256(payload)}


def build(elf_path: Path, image_path: Path, output: Path, manifest_path: Path, *,
          root: Path = ROOT, sources: list[str] | None = None) -> dict:
    original, base, digest = rom_span.game_data(root)
    if sources is None:
        import list_integrated_sources
        sources = list_integrated_sources.mapped_sources("us", overlay="game")
    mappings = placements(root, base, len(original))
    objects = linked_objects(root, sources)
    inputs = [link_input(root, mapping, objects) for mapping in mappings]
    elf = elf_path.read_bytes()
    image = image_path.read_bytes()
    ranges = verify(elf, image, original, base, mappings, inputs)
    totals = {kind: sum(r["size"] for r in ranges if r["provenance"] == kind)
              for kind in ("linked", "padding", "preserved")}
    manifest = {
        "schema": SCHEMA,
        "rom_sha1": digest,
        "elf": elf_path.resolve().relative_to(root.resolve()).as_posix(),
        "elf_sha256": sha256(elf),
        "image": {"vram_start": base, "vram_end": base + len(image), "size": len(image),
                  "sha256": sha256(image), "matches_rom": True},
        "linked_bytes": totals["linked"],
        "padding_bytes": totals["padding"],
        "preserved_bytes": totals["preserved"],
        "ranges": ranges,
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    if image_path.resolve() != output.resolve():
        image_path.replace(output)
    manifest["image"]["path"] = output.resolve().relative_to(root.resolve()).as_posix()
    text = json.dumps(manifest, indent=2) + "\n"
    temporary = manifest_path.with_suffix(manifest_path.suffix + ".tmp")
    temporary.write_text(text)
    temporary.replace(manifest_path)
    return manifest


def load_manifest(root: Path = ROOT) -> dict:
    """Read the manifest only while its ELF and image still match the files on disk."""
    path = root / BUILD_DIR / "game.data.json"
    manifest = json.loads(path.read_text())
    if manifest.get("schema") != SCHEMA or manifest["image"].get("matches_rom") is not True:
        raise ValueError("GAME data image manifest has an unsupported schema or failed proof")
    if sha256((root / manifest["elf"]).read_bytes()) != manifest["elf_sha256"]:
        raise ValueError("GAME data image manifest is stale: the GAME data link ELF changed")
    if sha256((root / manifest["image"]["path"]).read_bytes()) != manifest["image"]["sha256"]:
        raise ValueError("GAME data image changed after its proof")
    return manifest


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("elf", type=Path, help="the GAME data link ELF")
    parser.add_argument("--image", type=Path, required=True,
                        help="objcopy output of the linked sections; moved to --output once verified")
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--manifest", type=Path, required=True)
    arguments = parser.parse_args()
    try:
        manifest = build(arguments.elf, arguments.image, arguments.output, arguments.manifest)
    except (ValueError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    print(f"{arguments.output}: linked GAME data image matches US ROM; "
          f"{manifest['linked_bytes']} linked payload bytes, {manifest['padding_bytes']} padding, "
          f"{manifest['preserved_bytes']} preserved")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
