"""Compile fixed, paired US IDO controls and check their object-level effects."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import tempfile

import compile_c

PAIRS = {
    ("split", "reuse"): (48, 32, False),
    ("split_reg", "reuse_reg"): (24, 24, True),
    ("nested", "staged"): (24, 24, True),
    ("base_first", "next_first"): (24, 24, True),
    ("branch", "branch_local"): (24, 24, True),
    ("nested_out", "staged_out"): (40, 32, False),
    ("pressure_split", "pressure_reuse"): (40, 32, False),
    ("join_split", "join_reuse"): (40, 40, False),
    ("word_step", "byte_step"): (40, 40, False),
}


def parse(dump):
    records = {}
    sections = re.findall(r"(?m)^[0-9a-f]+ <(\w+)>:\n([\s\S]*?)(?=^[0-9a-f]+ <|\Z)", dump)
    for name, section in sections:
        words = re.findall(r"(?m)^\s*[0-9a-f]+:\s+([0-9a-f]{8})\s", section)
        end = words.index("03e00008") + 2
        if end > len(words) or any(word != "00000000" for word in words[end:]):
            raise ValueError(f"{name}: expected a single terminal return and delay slot")
        frame = re.search(r"addiu\s+sp,sp,-(\d+)", section)
        calls = re.findall(r"R_MIPS_26\s+(\w+)", section)
        records[name] = dict(frame=int(frame[1]) if frame else 0, calls=calls, words=words[:end],
                             slots=re.findall(r"addiu\s+a0,sp,(\d+)", section))
    return records


def measure():
    source = Path(__file__).resolve().with_name("ido_idioms.c")
    flags = compile_c.compiler_flags("us", source.read_text())
    with tempfile.TemporaryDirectory() as scratch:
        obj = Path(scratch) / "idioms.o"
        subprocess.run([compile_c.IDO_CC, *flags, source, "-o", obj], check=True)
        dump = subprocess.check_output(["mips-linux-gnu-objdump", "-drz", obj], text=True)
    return flags, parse(dump)


def compare(records, a, b):
    x, y = records[a], records[b]
    if not x["calls"] or x["calls"] != y["calls"]:
        raise ValueError(f"{a}/{b}: call targets or order changed")
    return x["frame"], y["frame"], x["words"] == y["words"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    flags, records = measure()
    results = []
    for (a, b), expected in PAIRS.items():
        observed = compare(records, a, b)
        results.append(dict(left=a, right=b, observed=observed, expected=expected, ok=observed == expected))
        if not args.json:
            print(f"{a} / {b}: frames {observed[0]} -> {observed[1]}, "
                  f"{'same' if observed[2] else 'different'} words"
                  + ("" if observed == expected else f", expected {expected}"))
    if args.json:
        print(json.dumps(dict(flags=flags, records=records, results=results), indent=2))
    return int(any(not row["ok"] for row in results))


if __name__ == "__main__":
    raise SystemExit(main())
