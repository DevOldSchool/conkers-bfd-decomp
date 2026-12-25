#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Watch run-time CPU reads of asset storage that is not reconstructed yet.

This is an in-process Mupen64Plus front-end (ctypes on the core's debugger API).  It
hooks the routines through which the game loads asset data (the two raw DMA routines
that the PI manager calls and the game's programmed-I/O reader), maps every transfer
onto the uncredited ROM ranges of
``docs/evidence/data-layout/us_unreconstructed_storage.json`` and places a read
breakpoint on each loaded copy that holds a watched range.  Each CPU load from such a
copy is decoded from its instruction to the exact bytes it reads.  Loads of credited
neighbours are the positive control; loads of uncredited bytes are reported with their
instruction, registers and the state of the buffer.

The console debugger of Mupen64Plus 2.6.0 cannot do this: it translates the address of
a read breakpoint through the guest TLB when the breakpoint is added, which raises a
TLB refill exception in the game for a physical RDRAM address.

Run it through ``./conker asset-read-watch``; see docs/runtime-tracing.md.
"""

from __future__ import annotations

import argparse
import bisect
import collections
import ctypes as C
import json
import os
import struct
import sys
import threading
import time
import traceback
from pathlib import Path
from typing import Any

CORE_LIBRARY = "/opt/mupen64plus/lib/libmupen64plus.so.2"
PLUGIN_DIRECTORY = "/opt/mupen64plus/lib/mupen64plus/"
DATA_DIRECTORY = b"/opt/mupen64plus/share/mupen64plus"
DEFAULT_MAP = "docs/evidence/data-layout/us_unreconstructed_storage.json"
# The one group without an explanation: 2647, counted as unidentified.  The traces of 2026-12-23 also watched
# bank0C-child2-1C, bank0C-child4-00, bank0C-child4-0C, bank0C-child8-06, bank15-header,
# bank17-marker, bank16-title and both clips of bank02-unrouted; the ruling of 2026-12-24
# credited those without a reader, and --include-credited brings them back.  A second
# ruling of 2026-12-24 credited the last clip of bank02-unrouted (83/18) the same way, and
# the second ruling of 2026-12-25 bank0C-child7 and flat-placeholder.  The third ruling of
# that day credited flat-unknown (3312) and 3811.
DEFAULT_WATCH_GROUPS = "flat-blank"

# Debugger addresses in the US game.  Main code runs at 0x10000000 + ROM offset.
PI_RAW_START_DMA = 0x10023850    # osPiRawStartDma(direction, rom, ram, size)
EPI_RAW_START_DMA = 0x10023930   # osEPiRawStartDma(handle, direction, rom, ram, size)
PROGRAMMED_READ = 0x1000480C     # func_1000480C(rom, ram, size): func_10004514 uses it under 200 bytes
CONTROLLER_READ = 0x1501BC10     # after osContGetReadData in func_1501BBB8; OSContPad at sp+0x38
SCENE_LOAD = 0x15007B3C          # func_15007B3C entry; the next scene is D_800BE9F4
FLAT_MISS = 0x1510D1D8           # jal func_1510D374 in func_1510D0EC: a flat is read and inflated, a0 = ID
NEXT_SCENE = 0x800BE9F4

REGISTERS = [
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra",
]
LOADS = {
    0x20: ("lb", 1), 0x24: ("lbu", 1), 0x21: ("lh", 2), 0x25: ("lhu", 2), 0x23: ("lw", 4),
    0x27: ("lwu", 4), 0x22: ("lwl", -1), 0x26: ("lwr", -2), 0x31: ("lwc1", 4), 0x35: ("ldc1", 8),
    0x37: ("ld", 8), 0x1A: ("ldl", -3), 0x1B: ("ldr", -4),
}


def decode_load(word: int, base_value: int) -> tuple[str, int, int] | None:
    """Return (text, first byte, end) of the bytes a MIPS load instruction reads."""
    operation = word >> 26
    if operation not in LOADS:
        return None
    name, width = LOADS[operation]
    base = (word >> 21) & 31
    offset = word & 0xFFFF
    if offset & 0x8000:
        offset -= 0x10000
    address = (base_value + offset) & 0xFFFFFFFF
    if width == -1:
        low, high = address, (address | 3) + 1
    elif width == -2:
        low, high = address & ~3, address + 1
    elif width == -3:
        low, high = address, (address | 7) + 1
    elif width == -4:
        low, high = address & ~7, address + 1
    else:
        low, high = address, address + width
    target = (word >> 16) & 31
    text = "%s %s,%d(%s)" % (name, "f%d" % target if name.endswith("c1") else REGISTERS[target], offset, REGISTERS[base])
    return text, low, high


def under_build(path: str, what: str) -> Path:
    """Return the path if it really lies under the checkout's build/ directory.

    The path is resolved first, so ``build/../docs/x`` and a link that leaves build/ are
    refused; a name that merely contains a part called ``build`` is not enough.
    """
    root = (Path.cwd() / "build").resolve()
    resolved = Path(path).resolve()
    if resolved != root and root not in resolved.parents:
        raise SystemExit("%s must be under build/: %s" % (what, path))
    return resolved


def checked_outputs(args: argparse.Namespace) -> None:
    """Refuse every path this run would write outside build/ before anything is written."""
    under_build(args.output, "summary output" if args.summarise else "trace output")
    if args.save_state:
        when, _, path = args.save_state.partition(":")
        if not when.isdigit() or not path:
            raise SystemExit("--save-state takes vi:path")
        under_build(path, "save state")
    if args.eeprom_directory:
        under_build(args.eeprom_directory, "EEPROM directory")


def load_ranges(map_path: str, include_credited: bool = False) -> tuple[list[tuple[int, int, str, int]], set[int]]:
    """Read the ROM ranges and flat resource IDs of the map that are uncredited or unidentified.

    With ``include_credited`` the groups that a maintainer ruling credited are read too.
    Several of them were credited although no code is known to read them, so the negative
    can be repeated on them.
    """
    store = json.loads(Path(map_path).read_text(encoding="utf-8"))
    ranges: list[tuple[int, int, str, int]] = []
    flats: set[int] = set()
    for name, group in store["groups"].items():
        if group["label"] == "explained and rebuildable" and not (include_credited and "ruling" in group):
            continue
        flats.update(group.get("resources", []))
        for index, (start, end) in enumerate(group["ranges"]):
            ranges.append((start, end, name, index))
    ranges.sort()
    return ranges, flats


def ranges_in_transfer(
    ranges: list[tuple[int, int, str, int]], starts: list[int], longest: int, rom: int, size: int
) -> list[tuple[int, int, str, int]]:
    """Return every uncredited range that overlaps a cartridge transfer."""
    found = []
    index = bisect.bisect_left(starts, rom - longest)
    while index < len(ranges) and ranges[index][0] < rom + size:
        if ranges[index][1] > rom:
            found.append(ranges[index])
        index += 1
    return found


# Tables of these banks are loaded per scene and freed with it; other watched buffers (audio
# stream and sound bank data) live until a later transfer overwrites them.
SCENE_BANKS = ("bank0C", "bank15")

# Record stride of each watched table; a bank 15 container is not an array of records.
RECORD_STRIDE = {"bank0C-child2-1C": 68, "bank0C-child4-00": 24, "bank0C-child4-0C": 24, "bank0C-child8-06": 24}


def summarise(paths: list[str], map_path: str, include_credited: bool = False) -> dict[str, Any]:
    """Reduce traces to coverage per group and the instructions that read each table."""
    ranges, _flats = load_ranges(map_path, include_credited)
    starts = [item[0] for item in ranges]
    longest = max(item[1] - item[0] for item in ranges)
    totals = collections.Counter(item[2] for item in ranges)
    loaded: dict[str, set[int]] = collections.defaultdict(set)
    touched: dict[str, set[int]] = collections.defaultdict(set)
    scenes: dict[str, set[int]] = collections.defaultdict(set)
    numbers: dict[str, collections.Counter[str]] = collections.defaultdict(collections.Counter)
    readers: dict[str, dict[tuple[str, str], dict[str, Any]]] = collections.defaultdict(dict)
    runs, hangs, flat_targets, fixed, uncredited, flats = [], [], [], [], [], set()
    refused_breakpoints: list[dict[str, Any]] = []
    refused_watches: list[dict[str, Any]] = []
    errors: list[dict[str, Any]] = []
    unwatched: dict[str, set[int]] = collections.defaultdict(set)
    scene_loads: collections.Counter[int] = collections.Counter()
    for path in paths:
        run: dict[str, Any] = {"trace": Path(path).name, "scenes": [], "forced": []}
        for line in Path(path).read_text(encoding="utf-8").splitlines():
            try:
                record = json.loads(line)
            except json.JSONDecodeError:
                continue   # a run that was killed can end in a partial line
            event = record["ev"]
            if event == "start":
                run["presses"] = len(record.get("presses", []))
            elif event == "scene-load":
                run["scenes"].append(record["scene"])
                scene_loads[record["scene"]] += 1
            elif event == "forced-scene":
                run["forced"].append(record["scene"])
            elif event == "transfer":
                for start, end, group, index in ranges_in_transfer(ranges, starts, longest, record["rom"], record["size"]):
                    touched[group].add(index)
                    if start >= record["rom"] and end <= record["rom"] + record["size"]:
                        loaded[group].add(index)
            elif event == "watch-closed" and record["fixed"] is None:
                table = "+".join(record["groups"])
                stride = RECORD_STRIDE.get(record["groups"][0])
                for group in record["groups"]:
                    numbers[group]["watches"] += 1
                    numbers[group]["vi_watched"] += record["vi_to"] - record["vi_from"]
                    numbers[group]["reads_of_other_bytes"] += record["reads"] - record["uncredited_reads"]
                    numbers[group]["reads_of_uncredited_bytes"] += record["uncredited_reads"]
                    numbers[group]["undecoded_reads"] += record["undecoded"]
                    scenes[group].add(record["scene"])
                for row in record["by_pc"]:
                    entry = readers[table].setdefault((row["pc"], row["insn"]), {"count": 0, "offsets": set()})
                    entry["count"] += row["count"]
                    entry["offsets"].update(offset % stride if stride else offset for offset in row["offsets"])
            elif event == "watch-closed":
                fixed.append({"label": record["fixed"], "trace": run["trace"], "readers": record["by_pc"]})
            elif event == "uncredited-read":
                uncredited.append({key: record[key] for key in ("pc", "insn", "ea", "width", "ra", "ranges", "scene", "vi",
                                                              "buffer_equal_bytes", "buffer_size")} | {"trace": run["trace"]})
            elif event == "breakpoint-refused":
                # Also written by traces older than "watch-refused", which name only the address.
                refused_breakpoints.append({"trace": run["trace"], "low": record["low"]})
            elif event == "watch-refused":
                refused_watches.append({key: record.get(key) for key in ("rom", "ram", "size", "scene", "vi", "fixed",
                                                                         "groups")} | {"trace": run["trace"]})
                for group in record.get("groups") or {}:
                    numbers[group]["watches_refused"] += 1
                if record.get("fixed") is None:
                    for start, end, group, index in ranges_in_transfer(ranges, starts, longest, record["rom"],
                                                                       record["size"]):
                        if group in record["groups"] and start >= record["rom"] and end <= record["rom"] + record["size"]:
                            unwatched[group].add(index)
            elif event == "error":
                errors.append({"trace": run["trace"], "text": record.get("text", "")})
            elif event == "hang":
                hangs.append({"trace": run["trace"], "kind": record["kind"], "scene": record["scene"], "vi": record["vi"]})
            elif event == "flat-target-load":
                flat_targets.append({"id": record["id"], "scene": record["scene"], "vi": record["vi"], "ra": record["ra"],
                                     "trace": run["trace"]})
            elif event == "flat-loads":
                flats.update(record["ids"])
            elif event == "end":
                run["end"], run["vi"] = record["why"], record["vi"]
        runs.append(run)
    groups = {}
    for group in sorted(totals):
        groups[group] = {"ranges": totals[group], "ranges_loaded": len(loaded[group]),
                         "ranges_partly_loaded": sorted(touched[group] - loaded[group]),
                         "ranges_never_touched": [index for index in range(totals[group]) if index not in touched[group]],
                         "scenes_watched": len(scenes[group]),
                         # A range loaded in a copy whose read breakpoint was refused was never observed there.
                         "ranges_loaded_in_a_refused_watch": sorted(unwatched[group]),
                         **{key: numbers[group][key] for key in (
                             "watches", "watches_refused", "vi_watched", "reads_of_other_bytes",
                             "reads_of_uncredited_bytes", "undecoded_reads")}}
    tables = {table: [{"pc": pc, "insn": text, "count": entry["count"], "offsets": sorted(entry["offsets"])}
                      for (pc, text), entry in sorted(found.items())] for table, found in sorted(readers.items())}
    # "scenes_loaded" lists every scene for which func_15007B3C was entered, including a forced
    # load that stopped before it requested any table.  "complete" is false when a breakpoint was
    # refused or a run logged an error: a negative from such traces is not a clean one.
    return {"schema_version": 1, "profile": "us", "map": map_path, "runs": runs, "hangs": hangs,
            "complete": not (refused_breakpoints or refused_watches or errors),
            "refused_breakpoints": refused_breakpoints, "refused_watches": refused_watches, "errors": errors,
            "scenes_loaded": sorted(scene_loads), "groups": groups, "readers": tables,
            "uncredited_reads": uncredited, "flat_target_loads": flat_targets, "fixed_watch_readers": fixed,
            "distinct_flats_inflated": len(flats)}


def parse_arguments(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--output", required=True, help="JSON Lines trace under build/, or the summary with --summarise")
    parser.add_argument("--summarise", nargs="+", metavar="TRACE", help="reduce recorded traces instead of running the game")
    parser.add_argument("--map", default=DEFAULT_MAP)
    parser.add_argument("--headless", action="store_true", help="dummy video; the game stalls after its first frame")
    parser.add_argument("--seconds", type=int, default=600, help="wall-clock limit")
    parser.add_argument("--max-vi", type=int, default=0, help="stop after this many vertical interrupts")
    parser.add_argument("--press", default="", help="start_vi:length:hexbuttons[:stick_x:stick_y],...")
    parser.add_argument("--force-scenes", default="", help="scene indices loaded in turn, as func_1501C730(6, scene, 0, 0, 1) stores them")
    parser.add_argument("--scene-ticks", type=int, default=600)
    parser.add_argument("--force-start", type=int, default=400)
    parser.add_argument("--hang-ticks", type=int, default=400)
    parser.add_argument("--screenshot-every", type=int, default=0)
    parser.add_argument("--save-state", default="", help="vi:path")
    parser.add_argument("--load-state", default="")
    parser.add_argument("--eeprom-directory", default="")
    parser.add_argument("--watch-groups", default=DEFAULT_WATCH_GROUPS)
    parser.add_argument("--include-credited", action="store_true",
                        help="also map the ranges a maintainer ruling credited; name their groups with --watch-groups")
    parser.add_argument("--watch-ram", action="append", default=[], help="label:address:size of fixed RAM to watch")
    parser.add_argument("--detail-limit", type=int, default=40)
    return parser.parse_args(argv)


class Watch:
    def __init__(self, rom: int, ram: int, size: int, via: str, fixed: str | None = None) -> None:
        self.rom, self.ram, self.size, self.via, self.fixed = rom, ram, size, via, fixed
        self.low = (ram & 0x1FFFFFFF) & ~3
        self.high = (((ram & 0x1FFFFFFF) + size + 3) & ~3) - 1
        self.by_pc: dict[tuple[int, str], collections.Counter[int]] = {}
        self.uncredited: list[tuple[int, int, str, int]] = []
        self.uncredited_reads = 0
        self.reads = 0
        self.undecoded = 0
        self.scene: int | None = None
        self.first_vi = 0


class Breakpoint(C.Structure):
    _fields_ = [("address", C.c_uint32), ("endaddr", C.c_uint32), ("flags", C.c_uint)]


def run(args: argparse.Namespace) -> int:
    checked_outputs(args)
    output = Path(args.output)
    output.parent.mkdir(parents=True, exist_ok=True)
    rom = Path("roms/baserom.us.z64").read_bytes()
    ranges, flat_targets = load_ranges(args.map, args.include_credited)
    starts = [item[0] for item in ranges]
    longest = max(item[1] - item[0] for item in ranges)
    watch_groups = set(filter(None, args.watch_groups.split(",")))
    stream = output.open("w", encoding="utf-8")
    began = time.time()

    def log(**record: Any) -> None:
        record["t"] = round(time.time() - began, 2)
        stream.write(json.dumps(record, sort_keys=True) + "\n")
        stream.flush()

    core = C.CDLL(CORE_LIBRARY, mode=C.RTLD_GLOBAL)
    debug_type = C.CFUNCTYPE(None, C.c_void_p, C.c_int, C.c_char_p)
    state_type = C.CFUNCTYPE(None, C.c_void_p, C.c_int, C.c_int)
    messages: collections.Counter[str] = collections.Counter()

    def on_message(_context: Any, level: int, text: bytes) -> None:
        if level <= 2:
            decoded = (text or b"").decode("utf-8", "replace")
            messages[decoded[:80]] += 1

    message_callback = debug_type(on_message)
    state_callback = state_type(lambda _context, _parameter, _value: None)
    core.CoreStartup.argtypes = [C.c_int, C.c_char_p, C.c_char_p, C.c_void_p, debug_type, C.c_void_p, state_type]
    core.CoreDoCommand.argtypes = [C.c_int, C.c_int, C.c_void_p]
    core.CoreAttachPlugin.argtypes = [C.c_int, C.c_void_p]
    core.ConfigOpenSection.argtypes = [C.c_char_p, C.POINTER(C.c_void_p)]
    core.ConfigSetParameter.argtypes = [C.c_void_p, C.c_char_p, C.c_int, C.c_void_p]
    core.DebugGetCPUDataPtr.restype = C.c_void_p
    core.DebugMemGetPointer.restype = C.c_void_p
    core.DebugMemRead32.argtypes = [C.c_uint]
    core.DebugMemRead32.restype = C.c_uint
    core.DebugMemWrite8.argtypes = [C.c_uint, C.c_ubyte]
    core.DebugMemWrite16.argtypes = [C.c_uint, C.c_ushort]
    core.DebugMemWrite32.argtypes = [C.c_uint, C.c_uint]
    core.DebugBreakpointCommand.argtypes = [C.c_int, C.c_uint, C.POINTER(Breakpoint)]
    core.DebugBreakpointTriggeredBy.argtypes = [C.POINTER(C.c_uint32), C.POINTER(C.c_uint32)]

    def check(status: int, what: str) -> None:
        if status != 0:
            raise SystemExit("%s failed with Mupen64Plus error %d" % (what, status))

    configuration = b"/tmp/asset-read-watch-config"
    os.makedirs(configuration, exist_ok=True)
    check(core.CoreStartup(0x020001, configuration, DATA_DIRECTORY, None, message_callback, None, state_callback), "CoreStartup")
    section = C.c_void_p()
    check(core.ConfigOpenSection(b"Core", C.byref(section)), "ConfigOpenSection")

    def configure(name: bytes, kind: int, value: Any) -> None:
        pointer = C.c_char_p(value) if kind == 4 else C.byref(C.c_int(value))
        check(core.ConfigSetParameter(section, name, kind, pointer), name.decode())

    configure(b"R4300Emulator", 1, 1)       # cached interpreter: memory breakpoints need an interpreter
    configure(b"EnableDebugger", 3, 1)
    configure(b"OnScreenDisplay", 3, 0)
    if args.screenshot_every:
        shots = output.with_suffix("").as_posix() + "-screenshots"
        os.makedirs(shots, exist_ok=True)
        configure(b"ScreenshotPath", 4, os.path.abspath(shots).encode())
    if args.eeprom_directory:
        configure(b"SaveSRAMPath", 4, args.eeprom_directory.encode())
        configure(b"SaveFilenameFormat", 1, 0)
    rom_buffer = C.create_string_buffer(rom, len(rom))
    check(core.CoreDoCommand(1, len(rom), rom_buffer), "ROM open")
    plugins = []

    def attach(kind: int, name: str | None, label: bytes) -> None:
        if name is None:
            check(core.CoreAttachPlugin(kind, None), "dummy plugin")
            return
        library = C.CDLL(PLUGIN_DIRECTORY + name)
        library.PluginStartup.argtypes = [C.c_void_p, C.c_void_p, debug_type]
        check(library.PluginStartup(C.c_void_p(core._handle), label, message_callback), name)
        check(core.CoreAttachPlugin(kind, C.c_void_p(library._handle)), name)
        plugins.append(library)

    attach(2, None if args.headless else "mupen64plus-video-angrylion-plus.so", b"Video")
    attach(3, None, b"Audio")
    attach(4, None, b"Input")
    attach(1, "mupen64plus-rsp-hle.so" if args.headless else "mupen64plus-rsp-cxd4-sse2.so", b"RSP")
    core.CoreDoCommand(17, 5, C.byref(C.c_int(0)))   # speed limiter off

    guest: dict[str, Any] = {"registers": None, "rdram": None}

    def register(index: int) -> int:
        return guest["registers"][index] & 0xFFFFFFFF

    def memory(address: int, length: int) -> bytes:
        physical = address & 0x1FFFFFFF
        first = physical & ~3
        last = (physical + length + 3) & ~3
        words = b"".join(struct.pack(">I", guest["rdram"][index >> 2]) for index in range(first, last, 4))
        return words[physical - first: physical - first + length]

    order: list[tuple[int, int, int]] = []   # mirrors the core's breakpoint array

    def add_breakpoint(low: int, high: int, flags: int) -> bool:
        if core.DebugBreakpointCommand(2, 0, C.byref(Breakpoint(low, high, flags | 1))) < 0:
            log(ev="breakpoint-refused", low="%08X" % low)
            return False
        order.append((low, high, flags))
        return True

    def remove_breakpoint(low: int, high: int, flags: int) -> None:
        index = order.index((low, high, flags))
        core.DebugBreakpointCommand(5, index, None)
        order.pop(index)

    presses = []
    for item in filter(None, args.press.split(",")):
        fields = item.split(":")
        presses.append((int(fields[0]), int(fields[1]), int(fields[2], 16),
                        int(fields[3]) if len(fields) > 3 else 0, int(fields[4]) if len(fields) > 4 else 0))
    forced = [int(item) for item in args.force_scenes.split(",") if item != ""]
    hooks = {PI_RAW_START_DMA, EPI_RAW_START_DMA, PROGRAMMED_READ, CONTROLLER_READ, SCENE_LOAD, FLAT_MISS}
    watches: list[Watch] = []
    counts: collections.Counter[str] = collections.Counter()
    flat_loads: collections.Counter[int] = collections.Counter()
    state: dict[str, Any] = dict(vi=0, scene=None, scene_vi=0, forced=0, transfers=0, done=False, pad=None,
                                 beat=0, poked=None, noted=time.time(), loaded=False)

    def close_watch(watch: Watch, why: str, remove: bool = True) -> None:
        if remove:
            remove_breakpoint(watch.low, watch.high, 2)
            watches.remove(watch)
        rows = [dict(pc="%08X" % pc, insn=text, count=sum(offsets.values()), offsets=sorted(offsets)[:4096])
                for (pc, text), offsets in sorted(watch.by_pc.items())]
        log(ev="watch-closed", why=why, rom=watch.rom, ram="%08X" % watch.ram, size=watch.size, via=watch.via,
            fixed=watch.fixed, scene=watch.scene, vi_from=watch.first_vi, vi_to=state["vi"], reads=watch.reads,
            uncredited_reads=watch.uncredited_reads, undecoded=watch.undecoded,
            uncredited_ranges=len(watch.uncredited), groups=sorted({item[2] for item in watch.uncredited}), by_pc=rows)

    def on_transfer(rom_offset: int, ram: int, size: int, caller: int, via: str) -> None:
        state["transfers"] += 1
        if rom_offset >= 0x10000000:
            rom_offset &= 0x0FFFFFFF   # a cartridge bus address instead of a ROM offset
        ram |= 0x80000000
        low = ram & 0x1FFFFFFF
        for watch in watches[:]:
            if watch.fixed is None and (watch.ram & 0x1FFFFFFF) < low + size and low < (watch.ram & 0x1FFFFFFF) + watch.size:
                close_watch(watch, "overwritten by a later transfer")
        found = ranges_in_transfer(ranges, starts, longest, rom_offset, size)
        counts["transfers-" + via] += 1
        if not found:
            return
        inside = [item for item in found if item[0] >= rom_offset and item[1] <= rom_offset + size]
        log(ev="transfer", n=state["transfers"], rom=rom_offset, size=size, ram="%08X" % ram, ra="%08X" % caller,
            via=via, scene=state["scene"], vi=state["vi"],
            whole_ranges=dict(collections.Counter(item[2] for item in inside)),
            partial_ranges=dict(collections.Counter(item[2] for item in found if item not in inside)))
        selected = [item for item in inside if item[2] in watch_groups]
        if not selected:
            return
        watch = Watch(rom_offset, ram, size, via)
        watch.uncredited, watch.scene, watch.first_vi = selected, state["scene"], state["vi"]
        if add_breakpoint(watch.low, watch.high, 2):
            watches.append(watch)
            log(ev="watch", rom=rom_offset, ram="%08X" % ram, size=size, scene=state["scene"], active=len(watches),
                groups=dict(collections.Counter(item[2] for item in selected)))
        else:
            # The copy is in RAM but unwatched: a read of it would go unseen, so the summary must show it.
            log(ev="watch-refused", rom=rom_offset, ram="%08X" % ram, size=size, scene=state["scene"], vi=state["vi"],
                fixed=None, groups=dict(collections.Counter(item[2] for item in selected)))

    def on_read(pc: int) -> None:
        flags, accessed = C.c_uint32(), C.c_uint32()
        core.DebugBreakpointTriggeredBy(C.byref(flags), C.byref(accessed))
        physical = accessed.value & 0x1FFFFFFC
        watch = next((item for item in watches if item.low <= physical <= item.high), None)
        if watch is None:
            counts["read-outside-watch"] += 1
            return
        watch.reads += 1
        word = core.DebugMemRead32(pc)
        decoded = decode_load(word, register((word >> 21) & 31))
        if decoded is None or not (decoded[1] & 0x1FFFFFFC) <= physical < ((decoded[2] + 3) & 0x1FFFFFFC):
            # Not a load this tool decodes: count the whole accessed word, so that it cannot hide a read.
            watch.undecoded += 1
            if watch.undecoded <= 10:
                log(ev="read-undecoded", pc="%08X" % pc, access="%08X" % accessed.value, word="%08X" % word,
                    scene=state["scene"], vi=state["vi"])
            decoded = ("undecoded %08X" % word, 0x80000000 | physical, (0x80000000 | physical) + 4)
        text, low, high = decoded
        low_physical, high_physical = low & 0x1FFFFFFF, high & 0x1FFFFFFF
        relative = low_physical - (watch.ram & 0x1FFFFFFF)
        offsets = watch.by_pc.setdefault((pc, text), collections.Counter())
        first = relative not in offsets
        offsets[relative] += 1
        if watch.fixed is not None:
            if first:
                log(ev="fixed-read", label=watch.fixed, pc="%08X" % pc, insn=text, offset=relative,
                    ra="%08X" % register(31), scene=state["scene"], vi=state["vi"])
            return
        rom_low, rom_high = watch.rom + relative, watch.rom + relative + (high_physical - low_physical)
        overlap = [item for item in watch.uncredited if item[0] < rom_high and rom_low < item[1]]
        if not overlap:
            return
        watch.uncredited_reads += 1
        counts["uncredited-read"] += 1
        if first or watch.uncredited_reads <= args.detail_limit:
            current = memory(watch.ram, watch.size)
            original = rom[watch.rom: watch.rom + watch.size]
            log(ev="uncredited-read", pc="%08X" % pc, insn=text, ea="%08X" % low, width=high_physical - low_physical,
                ra="%08X" % register(31), rom_from=rom_low, rom_to=rom_high,
                ranges=[[item[2], item[3], item[0], item[1]] for item in overlap], scene=state["scene"], vi=state["vi"],
                buffer_equal_bytes=sum(1 for left, right in zip(current, original) if left == right),
                buffer_size=watch.size, watch_rom=watch.rom,
                regs={REGISTERS[index]: "%08X" % register(index) for index in range(1, 32)})

    def on_hook(pc: int) -> None:
        if pc == CONTROLLER_READ:
            state["beat"] = state["vi"]
            if state["pad"] is None:
                state["pad"] = register(29) + 0x38
            buttons = stick_x = stick_y = 0
            held = False
            for start, length, mask, x, y in presses:
                if start <= state["vi"] < start + length:
                    buttons |= mask
                    stick_x, stick_y, held = x or stick_x, y or stick_y, True
            if held:
                core.DebugMemWrite16(state["pad"], buttons)
                core.DebugMemWrite8(state["pad"] + 2, stick_x & 0xFF)
                core.DebugMemWrite8(state["pad"] + 3, stick_y & 0xFF)
                core.DebugMemWrite8(state["pad"] + 4, 0)   # OSContPad.errno: the controller answered
        elif pc == PI_RAW_START_DMA:
            if register(4) == 0:
                on_transfer(register(5), register(6), register(7), register(31), "pi-dma")
        elif pc == EPI_RAW_START_DMA:
            if register(5) == 0:
                size = int.from_bytes(memory(register(29) + 0x10, 4), "big")
                on_transfer(register(6), register(7), size, register(31), "epi-dma")
        elif pc == PROGRAMMED_READ:
            on_transfer(register(4), register(5), (register(6) + 1) & ~1, register(31), "programmed-io")
        elif pc == FLAT_MISS:
            identifier = register(4)
            flat_loads[identifier] += 1
            if identifier in flat_targets:
                log(ev="flat-target-load", id=identifier, scene=state["scene"], vi=state["vi"], ra="%08X" % register(31),
                    stack_words=["%08X" % value for value in struct.unpack(">32I", memory(register(29), 0x80))])
        elif pc == SCENE_LOAD:
            scene = int.from_bytes(memory(NEXT_SCENE, 4), "big")
            for watch in watches[:]:
                if watch.fixed is None and all(item[2].startswith(SCENE_BANKS) for item in watch.uncredited):
                    close_watch(watch, "next scene load")
            state.update(scene=scene, scene_vi=state["vi"], poked=None, beat=state["vi"])
            log(ev="scene-load", scene=scene, vi=state["vi"], transfers=state["transfers"])

    def finish(why: str) -> None:
        if state["done"]:
            return
        state["done"] = True
        for watch in watches[:]:
            close_watch(watch, "end of run")
        log(ev="flat-loads", distinct=len(flat_loads), ids=sorted(flat_loads))
        log(ev="end", why=why, vi=state["vi"], scene=state["scene"], counts=dict(counts), core_messages=dict(messages.most_common(12)))
        core.CoreDoCommand(6, 0, None)

    def on_init() -> None:
        guest["registers"] = (C.c_int64 * 32).from_address(core.DebugGetCPUDataPtr(2))
        guest["rdram"] = (C.c_uint32 * (0x800000 // 4)).from_address(core.DebugMemGetPointer(1))
        for address in sorted(hooks):
            add_breakpoint(address, address, 8)
        for item in args.watch_ram:
            label, address, size = item.split(":")
            watch = Watch(0, int(address, 0), int(size, 0), "fixed", fixed=label)
            if add_breakpoint(watch.low, watch.high, 2):
                watches.append(watch)
            else:
                log(ev="watch-refused", rom=0, ram="%08X" % watch.ram, size=watch.size, scene=None, vi=0, fixed=label,
                    groups={})
        log(ev="start", headless=args.headless, hooks=["%08X" % address for address in sorted(hooks)], forced_scenes=forced,
            presses=presses, map=args.map, watch_groups=sorted(watch_groups))

    def on_update(pc: int) -> None:
        try:
            if not state["done"]:
                counts["callbacks"] += 1
                if pc in hooks:
                    on_hook(pc)
                elif guest["registers"] is not None and order:
                    on_read(pc)
        except Exception:   # the emulator thread must keep its state consistent
            log(ev="error", text=traceback.format_exc()[-1500:])
            finish("error")
        core.DebugSetRunState(2)

    def on_vi() -> None:
        try:
            state["vi"] += 1
            vi = state["vi"]
            if args.load_state and not state["loaded"] and vi == 2:
                state["loaded"] = True
                log(ev="load-state", path=args.load_state, status=core.CoreDoCommand(10, 0, C.c_char_p(args.load_state.encode())))
            if args.save_state:
                when, path = args.save_state.split(":", 1)
                if vi == int(when):
                    log(ev="save-state", path=path, vi=vi, status=core.CoreDoCommand(11, 1, C.c_char_p(path.encode())))
            if args.screenshot_every and vi % args.screenshot_every == 0:
                core.CoreDoCommand(16, 0, None)
            if forced and not state["done"]:
                if state["forced"] < len(forced):
                    if vi >= args.force_start and vi - state["scene_vi"] >= args.scene_ticks:
                        scene = forced[state["forced"]]
                        state["forced"] += 1
                        state["scene_vi"] = vi
                        core.DebugMemWrite32(0x800BEA00, 1)      # D_800BEA00 = arg4
                        core.DebugMemWrite32(0x800BEA04, 0)      # D_800BEA04 = arg3
                        core.DebugMemWrite32(NEXT_SCENE, scene)  # D_800BE9F4 = arg1
                        core.DebugMemWrite8(0x800DD2C0, 0)       # D_800DD2C0[0] = arg2
                        core.DebugMemWrite8(0x800BE615, 2)       # D_800BE615 = 2
                        core.DebugMemWrite16(0x800D2132, 0)      # D_800D2132 = 0; func_1501C53C() is not called
                        state["poked"] = (scene, vi)
                        log(ev="forced-scene", scene=scene, vi=vi)
                elif vi - state["scene_vi"] >= args.scene_ticks:
                    finish("forced scenes done")
            if not state["done"] and vi > 600:
                if state["poked"] and vi - state["poked"][1] > args.hang_ticks:
                    log(ev="hang", kind="forced scene did not load", scene=state["poked"][0], vi=vi)
                    finish("hang")
                elif vi - max(state["beat"], state["scene_vi"]) > args.hang_ticks:
                    log(ev="hang", kind="no controller read", scene=state["scene"], vi=vi, since=state["beat"])
                    finish("hang")
            now = time.time()
            if now - state["noted"] > 30:
                state["noted"] = now
                log(ev="progress", vi=vi, scene=state["scene"], transfers=state["transfers"], watches=len(watches), counts=dict(counts))
            if now - began > args.seconds or (args.max_vi and vi >= args.max_vi):
                finish("limit")
        except Exception:
            log(ev="error", text=traceback.format_exc()[-1500:])
            finish("error")

    def watchdog() -> None:
        # The frame-based checks cannot run when the emulator stops producing vertical interrupts.
        last = (-1, time.time())
        while not state["done"]:
            time.sleep(5)
            if state["vi"] != last[0]:
                last = (state["vi"], time.time())
            elif time.time() - last[1] > 90:
                state["done"] = True
                log(ev="hang", kind="no vertical interrupt for 90 s", scene=state["scene"], vi=state["vi"])
                for watch in watches[:]:
                    close_watch(watch, "watchdog", remove=False)
                log(ev="flat-loads", distinct=len(flat_loads), ids=sorted(flat_loads))
                log(ev="end", why="hang", vi=state["vi"], scene=state["scene"], counts=dict(counts))
                stream.flush()
                os._exit(0)

    threading.Thread(target=watchdog, daemon=True).start()
    callbacks = (C.CFUNCTYPE(None)(on_init), C.CFUNCTYPE(None, C.c_uint)(on_update), C.CFUNCTYPE(None)(on_vi))
    check(core.DebugSetCallbacks(*callbacks), "DebugSetCallbacks")
    status = core.CoreDoCommand(5, 0, None)
    if not state["done"]:
        state["done"] = True
        log(ev="end", why="emulator stopped", status=status, vi=state["vi"], counts=dict(counts))
    return 0


def main(argv: list[str] | None = None) -> int:
    args = parse_arguments(sys.argv[1:] if argv is None else argv)
    if os.environ.get("HOME", "/") == "/":
        # The ephemeral container is read-only apart from /tmp; the core wants a data directory.
        os.environ["HOME"] = "/tmp/asset-read-watch-home"
        os.makedirs(os.environ["HOME"], exist_ok=True)
    if args.summarise:
        checked_outputs(args)
        Path(args.output).write_text(json.dumps(summarise(args.summarise, args.map, args.include_credited), indent=1, sort_keys=True) + "\n",
                                     encoding="utf-8")
        return 0
    if not args.headless and not os.environ.get("DISPLAY"):
        # Angrylion needs a presentation surface; xvfb-run must not be the container's first process.
        import subprocess
        command = ["xvfb-run", "--auto-servernum", "--server-args=-screen 0 640x480x24 -nolisten tcp",
                   "env", "LIBGL_ALWAYS_SOFTWARE=1", sys.executable, os.path.abspath(__file__), *sys.argv[1:]]
        return subprocess.call(command)
    return run(args)


if __name__ == "__main__":
    raise SystemExit(main())
