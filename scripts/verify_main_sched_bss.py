#!/usr/bin/env python3
"""Verify the scheduler unit's private storage mapping and its linked US code.

The checks are those of the VI unit; error messages keep its wording.
See docs/evidence/boundaries/main/main_unassigned_code_owners.md.
"""
from __future__ import annotations

import argparse
from pathlib import Path
import struct

import verify_main_vi_bss as shared

# init_50A0: stacks, threads, queues and the reset time at 0x8003B260:0x8003BC30.
SCHEDULER = (".main_sched_bss", 0x8003B260, 0x9D0, 0x800050A0, 0x50A0, 0x4D0)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path)
    args = parser.parse_args()
    try:
        shared.verify(args.elf, storage=SCHEDULER, label="Scheduler")
    except (ValueError, OSError, KeyError, struct.error) as error:
        parser.exit(1, f"error: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
