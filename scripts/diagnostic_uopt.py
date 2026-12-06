#!/usr/bin/env python3
"""Build the diagnostic copy of IDO's uopt that `probe --regalloc` reads.

uopt can list its register-allocation data (`-Wo,-zdbug:5,-l,<file>`): every
live range with its bit position, per-block load and store counts, priority and
assigned register. The statically recompiled uopt in the toolchain image cannot
print that listing, because the recompilation leaves the libc routine that
formats real numbers (`wrapper_ecvt`) as an assert stub and the listing prints
each range's priority as a real.

This module makes a private copy of that uopt under `build/diagnostic-uopt/`
with the stub replaced by `tools/regalloc/uopt_ecvt.c`:

* the copy is built only from a uopt binary this module knows byte for byte
  (whole-file SHA-256, then the stub bytes at the recorded offset); anything
  else is refused, as is a host architecture without a verified entry;
* the replacement is compiled in the toolchain container and must be one
  self-contained function with no relocations;
* its code goes into the unused file bytes that follow the executable segment,
  the segment is extended over it, and the stub's first instruction becomes a
  branch to it. Nothing else in the binary changes.

The copy is a diagnostic. It must never compile an object that is scored,
linked or recorded: `probe`, `finish`, builds and CI keep using `/opt/ido`. Only
`scripts/probe.py --regalloc` runs it, through the real `cc` driver with `-to`
naming this one pass, into its own output directory.

Only the linux/arm64 toolchain image has a verified entry; see `KNOWN_UOPT`.
"""

from __future__ import annotations

import hashlib
import os
import platform
import struct
import subprocess
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
IDO_UOPT = Path("/opt/ido/uopt")
WRAPPER_SOURCE = ROOT / "tools" / "regalloc" / "uopt_ecvt.c"
WRAPPER_SYMBOL = "uopt_ecvt"
OUTPUT_ROOT = ROOT / "build" / "diagnostic-uopt"
# cc appends this to the pass name (-B), so the copy can never be mistaken for `uopt`.
PASS_SUFFIX = "-regalloc-diagnostic"
BUILDER_VERSION = "1"
WRAPPER_FLAGS = (
    "-Os", "-ffreestanding", "-fno-builtin", "-fno-stack-protector", "-fno-unwind-tables",
    "-fno-asynchronous-unwind-tables", "-fno-tree-loop-distribute-patterns",
    "-mpc-relative-literal-loads", "-fPIC", "-Wall", "-Wextra", "-Werror",
)

PT_LOAD = 1
PF_X = 1
SHT_RELA, SHT_REL, SHT_NOBITS, SHT_SYMTAB = 4, 9, 8, 2
SHF_ALLOC = 2


class DiagnosticUoptError(Exception):
    """The diagnostic uopt cannot be built here; the reason is the message."""


@dataclass(frozen=True)
class KnownUopt:
    """One uopt binary whose `wrapper_ecvt` stub has been located and verified."""

    release: str
    machine: str  # platform.machine() of the container the binary runs in
    stub_offset: int  # file offset (and address) of wrapper_ecvt
    stub_size: int
    stub_sha256: str  # of the stub's original bytes


# Keyed by the SHA-256 of the whole uopt file. An entry is added only after the
# stub was disassembled and the patched copy reproduced a known listing.
KNOWN_UOPT: dict[str, KnownUopt] = {
    "38398b0365104a442887130589ecc361538b960ffc060d147311fc600b0ac146": KnownUopt(
        release="ido-static-recomp v1.2, ido-5.3-recomp-linux-arm.tar.gz",
        machine="aarch64",
        stub_offset=0x912A4,
        stub_size=44,
        stub_sha256="b1ed23c10d375484ae64bbb8fc99f8bf9f2f3cf3e2fff51c51de3fd1183c3bd1",
    ),
}


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def identify(binary: bytes, machine: str) -> KnownUopt:
    """The verified entry for ``binary``, or a refusal that names what differs."""

    digest = sha256(binary)
    known = KNOWN_UOPT.get(digest)
    if known is None:
        raise DiagnosticUoptError(
            f"uopt (sha256 {digest[:16]}..., {machine}) is not a binary this tool has a verified "
            "patch for; --regalloc supports only the linux/arm64 toolchain image's "
            "ido-static-recomp v1.2 uopt"
        )
    if known.machine != machine:
        raise DiagnosticUoptError(f"uopt is a {known.machine} binary but this host is {machine}")
    stub = binary[known.stub_offset:known.stub_offset + known.stub_size]
    if len(stub) != known.stub_size or sha256(stub) != known.stub_sha256:
        raise DiagnosticUoptError(
            f"the bytes at uopt+{known.stub_offset:#x} are not the recorded wrapper_ecvt stub"
        )
    return known


def _arm64_branch(source: int, target: int) -> bytes:
    delta = target - source
    if delta % 4 or not -(1 << 27) <= delta < (1 << 27):
        raise DiagnosticUoptError("the replacement is out of branch range of the stub")
    return struct.pack("<I", 0x14000000 | ((delta >> 2) & 0x03FFFFFF))


BRANCHES = {"aarch64": _arm64_branch}


def patched(binary: bytes, code: bytes, known: KnownUopt) -> bytes:
    """``binary`` with ``code`` placed after its executable segment and the stub branching to it.

    Refuses unless the stub bytes are the recorded ones, the bytes that follow
    the executable segment in the file are unused zero padding large enough for
    ``code``, and the extended segment stays clear of the next one.
    """

    stub = binary[known.stub_offset:known.stub_offset + known.stub_size]
    if len(stub) != known.stub_size or sha256(stub) != known.stub_sha256:
        raise DiagnosticUoptError(
            f"the bytes at uopt+{known.stub_offset:#x} are not the recorded wrapper_ecvt stub"
        )
    branch = BRANCHES.get(known.machine)
    if branch is None:
        raise DiagnosticUoptError(f"no branch encoding for {known.machine}")
    if binary[:6] != b"\x7fELF\x02\x01":
        raise DiagnosticUoptError("uopt is not a 64-bit little-endian ELF file")
    phoff, = struct.unpack_from("<Q", binary, 0x20)
    phentsize, phnum = struct.unpack_from("<HH", binary, 0x36)
    loads = []
    for index in range(phnum):
        position = phoff + index * phentsize
        kind, flags, offset, vaddr, _paddr, filesz, memsz, align = struct.unpack_from("<IIQQQQQQ", binary, position)
        if kind == PT_LOAD:
            loads.append((position, flags, offset, vaddr, filesz, memsz, align))
    executable = [load for load in loads if load[1] & PF_X]
    if len(executable) != 1:
        raise DiagnosticUoptError("expected exactly one executable segment in uopt")
    position, _flags, offset, vaddr, filesz, memsz, _align = executable[0]
    if filesz != memsz or not offset <= known.stub_offset < offset + filesz or offset != vaddr:
        raise DiagnosticUoptError("the executable segment of uopt has an unexpected layout")
    end = offset + filesz
    later = [load for load in loads if load[2] >= end]
    if not later:
        raise DiagnosticUoptError("no segment follows the executable segment of uopt")
    following = min(later, key=lambda load: load[2])
    start = (end + 15) & ~15
    stop = start + len(code)
    page = max(following[6], 1)
    if stop > following[2] or any(binary[end:following[2]]):
        raise DiagnosticUoptError("the padding after uopt's executable segment cannot hold the replacement")
    if vaddr + (stop - offset) > following[3] - following[3] % page:
        raise DiagnosticUoptError("the extended executable segment would overlap the next segment")
    output = bytearray(binary)
    output[start:stop] = code
    output[known.stub_offset:known.stub_offset + 4] = branch(known.stub_offset, start)
    struct.pack_into("<QQ", output, position + 0x20, stop - offset, stop - offset)
    return bytes(output)


def wrapper_code(obj: bytes) -> bytes:
    """Machine code of the replacement from its relocatable object.

    The object must hold nothing but one function at the start of ``.text``:
    no relocations against allocated sections and no data, so the bytes run
    wherever they are placed.
    """

    if obj[:6] != b"\x7fELF\x02\x01":
        raise DiagnosticUoptError("the replacement object is not a 64-bit little-endian ELF file")
    shoff, = struct.unpack_from("<Q", obj, 0x28)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", obj, 0x3A)
    headers = [struct.unpack_from("<IIQQQQIIQQ", obj, shoff + index * shentsize) for index in range(shnum)]
    names = headers[shstrndx][4]

    def name_of(header: tuple[int, ...]) -> str:
        begin = names + header[0]
        return obj[begin:obj.index(b"\0", begin)].decode()

    text = None
    for index, header in enumerate(headers):
        name, kind, flags, size = name_of(header), header[1], header[2], header[5]
        if name == ".text":
            text = (index, header)
        elif kind in (SHT_RELA, SHT_REL):
            if size and headers[header[7]][2] & SHF_ALLOC and name_of(headers[header[7]]) != ".eh_frame":
                raise DiagnosticUoptError(f"the replacement has relocations ({name}); it must be self-contained")
        elif flags & SHF_ALLOC and size and name != ".eh_frame":
            raise DiagnosticUoptError(f"the replacement has a non-empty {name} section; it must be code only")
    if text is None or not text[1][5]:
        raise DiagnosticUoptError("the replacement object has no code")
    entry = None
    for header in headers:
        if header[1] != SHT_SYMTAB:
            continue
        strings = headers[header[6]][4]
        for position in range(header[4], header[4] + header[5], 24):
            name, _info, _other, section, value, _size = struct.unpack_from("<IBBHQQ", obj, position)
            begin = strings + name
            if obj[begin:obj.index(b"\0", begin)].decode() == WRAPPER_SYMBOL and section == text[0]:
                entry = value
    if entry != 0:
        raise DiagnosticUoptError(f"{WRAPPER_SYMBOL} is not at the start of the replacement's code")
    return obj[text[1][4]:text[1][4] + text[1][5]]


def compile_wrapper(directory: Path) -> bytes:
    output = directory / "uopt_ecvt.o"
    try:
        result = subprocess.run(["gcc", *WRAPPER_FLAGS, "-c", str(WRAPPER_SOURCE), "-o", str(output)],
                                capture_output=True, text=True)
    except OSError as error:
        raise DiagnosticUoptError(f"could not run gcc to build the replacement: {error}") from error
    if result.returncode:
        raise DiagnosticUoptError(f"gcc failed on {WRAPPER_SOURCE.name}: {result.stderr.strip()}")
    return wrapper_code(output.read_bytes())


def ensure(uopt: Path = IDO_UOPT) -> Path:
    """Directory holding the diagnostic pass, built on first use and cached by its inputs.

    Pass it to the real driver as ``-to -h<directory>/ -B<PASS_SUFFIX>``.
    """

    try:
        binary = uopt.read_bytes()
        source = WRAPPER_SOURCE.read_bytes()
    except OSError as error:
        raise DiagnosticUoptError(f"cannot read the diagnostic uopt inputs: {error}") from error
    known = identify(binary, platform.machine())
    key = sha256(sha256(binary).encode() + sha256(source).encode() + BUILDER_VERSION.encode())[:16]
    directory = OUTPUT_ROOT / key
    target = directory / f"uopt{PASS_SUFFIX}"
    if target.is_file() and os.access(target, os.X_OK):
        return directory
    directory.mkdir(parents=True, exist_ok=True)
    data = patched(binary, compile_wrapper(directory), known)
    temporary = directory / f".uopt{PASS_SUFFIX}.{os.getpid()}"
    temporary.write_bytes(data)
    temporary.chmod(0o755)
    temporary.replace(target)
    (directory / "README").write_text(
        "Diagnostic copy of IDO uopt for `./conker probe --regalloc` (scripts/diagnostic_uopt.py).\n"
        "Never use it to compile objects that are scored, linked or recorded.\n", encoding="utf-8")
    return directory
