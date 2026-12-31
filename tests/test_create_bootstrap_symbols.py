from __future__ import annotations

import importlib.util
import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location(
    "bootstrap_symbols", ROOT / "scripts" / "create_bootstrap_symbols.py"
)
assert SPEC is not None and SPEC.loader is not None
bootstrap_symbols = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(bootstrap_symbols)


class BootstrapSymbolsTests(unittest.TestCase):
    def test_main_bootstrap_keeps_the_labels_used_by_maintained_assembly(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            (root / "scripts").mkdir()
            generator = Path("scripts/create_bootstrap_symbols.py")
            (root / generator).write_bytes((ROOT / generator).read_bytes())
            (root / "config/symbols").mkdir(parents=True)
            (root / "config/symbols/us.txt").write_text("gPagePool = 0x8003BE74;\n")
            (root / "asm/us").mkdir(parents=True)
            (root / "asm/us/5AB0.s").write_text("lw $t0, %lo(gPagePool)($t0)\n")

            # Only the maintained files still mention these address labels.
            labels = {"main/init_5AB0": "8003BE74", "main/init_6240": "8003BE90",
                      "main/init_71D0": "80042910", "debugger/tlb": "160038AC"}
            for unit, address in labels.items():
                source = root / f"src/{unit}.s"
                source.parent.mkdir(parents=True, exist_ok=True)
                source.write_text(f"lui $t0, %hi(D_{address})\n")
            (root / "src/main/init_8120.s").touch()

            output = "build/us/bootstrap-symbols.ld"
            result = subprocess.run(["make", "-f", str(ROOT / "Makefile"), "PROFILE=us",
                                     f"NON_ROM_GOALS={output}", output],
                                    cwd=root, capture_output=True, text=True)
            self.assertEqual(0, result.returncode, result.stderr)
            script = (root / output).read_text()
            self.assertIn("PROVIDE(gPagePool = 0x8003BE74);", script)
            for address in labels.values():
                self.assertIn(f"PROVIDE(D_{address} = 0x{address});", script)

    def test_collects_explicit_completed_sources_alongside_assembly_directory(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            assembly = root / "asm"
            assembly.mkdir()
            (assembly / "main.s").write_text("jal func_80001050\n")
            source = root / "src/platform/system.c"
            source.parent.mkdir(parents=True)
            source.write_text("extern int D_8002D4B0;\n")
            (source.parent / "unmapped.c").write_text("extern int D_8002FFFF;\n")

            symbols = bootstrap_symbols.collect_symbols([assembly, source])

        self.assertEqual({"func_80001050": 0x80001050, "D_8002D4B0": 0x8002D4B0}, symbols)

    def test_collects_only_address_bearing_reference_labels(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            source = Path(temporary_directory) / "main.s"
            source.write_text("jal func_80001050\nlui $a0, %hi(D_8002D4B0)\n", encoding="utf-8")
            symbols = bootstrap_symbols.collect_symbols(Path(temporary_directory))

        self.assertEqual(symbols, {"D_8002D4B0": 0x8002D4B0, "func_80001050": 0x80001050})
        self.assertIn("PROVIDE(D_8002D4B0 = 0x8002D4B0);", bootstrap_symbols.render(symbols))

    def test_collects_suffixed_jump_table_label(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            source = Path(temporary_directory) / "main.s"
            source.write_text(".word jtbl_800A811C_game\n", encoding="utf-8")
            symbols = bootstrap_symbols.collect_symbols(Path(temporary_directory))

        self.assertEqual(symbols, {"jtbl_800A811C_game": 0x800A811C})

    def test_takes_the_address_of_a_recorded_name_from_the_symbol_file(self) -> None:
        with tempfile.TemporaryDirectory() as temporary_directory:
            root = Path(temporary_directory)
            recorded = root / "us.txt"
            recorded.write_text("// D_80001000 = 0x80001000;\nosUsed = 0x80002000; // type:func size:0x10\n"
                                "osUnused = 0x80003000;\nD_80004000 = 0x80004000;\n")
            source = root / "unit.c"
            source.write_text("void osUsed(void);\nextern int D_80004000, osUsedLater;\n")
            symbols = bootstrap_symbols.named_symbols([recorded], [source])

        # a placeholder states its own address, so collect_symbols provides it
        self.assertEqual({"osUsed": 0x80002000}, symbols)
        self.assertIn("PROVIDE(osUsed = 0x80002000);", bootstrap_symbols.render(symbols))
