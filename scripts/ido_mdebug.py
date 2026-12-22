"""Reader for the .mdebug symbol table IDO writes at -g3.

The table names every parameter, local and static of a unit, with its type.
The ELF symbol table has none of them: a static is reached through its section
symbol. Offsets in the table are absolute file offsets.
"""
from __future__ import annotations

import struct
from dataclasses import dataclass

# mdebug symbol types and storage classes used by IDO's -g3 symbol table.
ST_STATIC = 2
ST_PROC = 6
ST_STATIC_PROC = 14
ST_LOCAL = 4
ST_PARAM = 3
ST_BLOCK = 7
ST_END = 8
SC_BSS = 3
SC_ABS = 5
# mdebug auxiliary type records (TIR basic types and type qualifiers).
BT_SIZES = {1: 4, 2: 1, 3: 1, 4: 2, 5: 2, 6: 4, 7: 4, 8: 4, 9: 4, 10: 4, 11: 8, 27: 8, 28: 8}
BT_STRUCT, BT_UNION, BT_ENUM, BT_TYPEDEF = 12, 13, 14, 15
TQ_PTR, TQ_PROC, TQ_ARRAY = 1, 2, 3
RFD_ESCAPE = 0xFFF
MAGIC = 0x7009


class MdebugError(ValueError):
    """The object has no readable .mdebug table."""


def _section(data: bytes, name: str) -> tuple[int, int]:
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        raise MdebugError("expected a 32-bit big-endian ELF object")
    shoff = struct.unpack(">I", data[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", data[0x2E:0x34])
    headers = [
        struct.unpack(">IIIIIIIIII", data[shoff + i * shentsize : shoff + i * shentsize + 40])
        for i in range(shnum)
    ]
    strtab = headers[shstrndx][4]
    for header in headers:
        start = strtab + header[0]
        if data[start : data.index(b"\0", start)].decode() == name:
            return header[4], header[5]
    raise MdebugError(f"object has no {name} section; compile with -g3")


def _signed(value: int) -> int:
    return value - (1 << 32) if value & 0x80000000 else value


@dataclass(frozen=True)
class File:
    string_base: int
    symbol_base: int
    symbol_count: int
    aux_base: int
    rfd_base: int
    rfd_count: int


@dataclass
class Mdebug:
    files: list[File]
    symbols: list[tuple[str, int, int, int, int]]  # name, value, st, sc, aux index
    aux: list[int]
    rfds: list[int]

    def file_of(self, file: int, rfd: int) -> int | None:
        """File index a relative file descriptor of ``file`` names."""

        entry = self.files[file]
        if not entry.rfd_count:
            return rfd if 0 <= rfd < len(self.files) else None
        position = entry.rfd_base + rfd
        return self.rfds[position] if 0 <= rfd < entry.rfd_count and position < len(self.rfds) else None

    def type_size(self, file: int, index: int, depth: int = 0) -> tuple[int, bool] | None:
        """(bytes, aggregate) of ``file``'s type record ``index``, or None when unreadable.

        The record is a TIR word, an optional bitfield width, a symbol reference
        for struct, union, enum and typedef types, then bounds and element width
        for each array qualifier. The last qualifier is the outermost declarator.
        """

        if depth > 8:
            return None
        aux = self.aux
        try:
            position = self.files[file].aux_base + index
            tir = aux[position]
            basic = (tir >> 24) & 0x3F
            qualifiers = [(tir >> shift) & 0xF for shift in (12, 8, 4, 0, 20, 16)]
            qualifiers = qualifiers[: qualifiers.index(0)] if 0 in qualifiers else qualifiers
            position += 1 + (tir >> 31)
            referenced = None
            if basic in (BT_STRUCT, BT_UNION, BT_ENUM, BT_TYPEDEF):
                word = aux[position]
                rfd = word >> 20
                position += 1
                if rfd == RFD_ESCAPE:
                    rfd = aux[position]
                    position += 1
                target = self.file_of(file, rfd)
                if target is None:
                    return None
                referenced = (target, self.files[target].symbol_base + (word & 0xFFFFF))
            arrays = []
            for qualifier in qualifiers:
                if qualifier != TQ_ARRAY:
                    continue
                position += 2 if aux[position] >> 20 == RFD_ESCAPE else 1
                low, high, width = _signed(aux[position]), _signed(aux[position + 1]), aux[position + 2]
                position += 3
                arrays.append((high - low + 1) * width // 8)
            if qualifiers:
                if qualifiers[-1] in (TQ_PTR, TQ_PROC):
                    return 4, False
                if qualifiers[-1] == TQ_ARRAY:
                    return arrays[-1], True
                return None
            if basic in BT_SIZES:
                return BT_SIZES[basic], False
            if basic == BT_ENUM:
                return 4, False
            if referenced is None:
                return None
            target, symbol = referenced
            if basic in (BT_STRUCT, BT_UNION):
                return self.symbols[symbol][1], True
            return self.type_size(target, self.symbols[symbol][4], depth + 1)
        except (IndexError, TypeError, ValueError):
            return None

    def bss_statics(self) -> list[tuple[str, int, int | None]]:
        """(name, .bss offset, bytes) of every static in .bss; None for an unreadable type.

        File-scope and function-local statics are both here, referenced or not,
        in every source file and header the unit was compiled from.
        """

        found = []
        for index, file in enumerate(self.files):
            for name, value, kind, storage, aux in self.symbols[file.symbol_base:file.symbol_base + file.symbol_count]:
                if storage != SC_BSS:
                    continue
                if kind != ST_STATIC:
                    raise MdebugError(f"{name}: .bss symbol of unsupported type {kind}")
                typed = self.type_size(index, aux)
                found.append((name, value, typed[0] if typed is not None else None))
        return found


def read(data: bytes) -> Mdebug:
    """Read the symbolic header, file descriptors, local symbols, types and file map."""

    offset, _size = _section(data, ".mdebug")
    header = struct.unpack(">hh" + "i" * 23, data[offset : offset + 0x60])
    if header[0] != MAGIC:
        raise MdebugError("unsupported .mdebug symbolic header")
    symbol_count, symbol_offset = header[9], header[10]
    aux_count, aux_offset = header[13], header[14]
    string_offset = header[16]
    file_count, file_offset, rfd_count, rfd_offset = header[19], header[20], header[21], header[22]

    def words(count: int, start: int) -> list[int]:
        if count <= 0 or start + 4 * count > len(data):
            return []
        return list(struct.unpack(f">{count}I", data[start : start + 4 * count]))

    files = []
    for index in range(max(file_count, 0)):
        fields = struct.unpack(">IIIIIIIIIIhhIIIIIII", data[file_offset + 72 * index : file_offset + 72 * index + 72])
        files.append(File(fields[2], fields[4], fields[5], fields[12], fields[14], fields[15]))
    if not files:
        files = [File(0, 0, symbol_count, 0, 0, 0)]
    symbols: list[tuple[str, int, int, int, int]] = [("", 0, 0, 0, 0)] * symbol_count
    for file in files:
        for index in range(file.symbol_base, min(file.symbol_base + file.symbol_count, symbol_count)):
            entry = symbol_offset + index * 12
            iss, value, bits = struct.unpack(">iiI", data[entry : entry + 12])
            name = ""
            if iss >= 0:
                start = string_offset + file.string_base + iss
                name = data[start : data.index(b"\0", start)].decode(errors="replace")
            symbols[index] = (name, value, bits >> 26, (bits >> 21) & 0x1F, bits & 0xFFFFF)
    return Mdebug(files, symbols, words(aux_count, aux_offset), words(rfd_count, rfd_offset))
