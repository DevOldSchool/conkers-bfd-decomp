from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
import c_dependencies as deps


def tree(root: Path, files: dict[str, str]) -> None:
    for name, text in files.items():
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)


class HeaderListTests(unittest.TestCase):
    FILES = {
        "src/main/a.c": '#include "types.h"\n#include "local.h"\n#  include <PR/os.h>\n#if 0\n#include "unused.h"\n#endif\n',
        "src/main/b.c": '#include "types.h"\n// #include "local.h" is only named here\nint x;\n',
        "src/main/local.h": '#include "types.h"\n',
        "include/types.h": '#include "types.h"\n#include <missing/system.h>\n',
        "include/unused.h": "",
        "include/local.h": "/* shadowed for a quoted include from src/main */\n",
        "lib/ultralib/include/PR/os.h": '#include "os_thread.h"\n#include <PR/ultratypes.h>\n',
        "lib/ultralib/include/PR/os_thread.h": "",
        "lib/ultralib/include/PR/ultratypes.h": "",
    }

    def headers(self, source, files=None):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            tree(root, self.FILES if files is None else files)
            return [h.as_posix() for h in deps.headers(root, Path(source))]

    def test_quoted_includes_prefer_the_including_directory_and_nest(self):
        self.assertEqual(self.headers("src/main/a.c"), [
            "include/types.h", "include/unused.h",
            "lib/ultralib/include/PR/os.h", "lib/ultralib/include/PR/os_thread.h",
            "lib/ultralib/include/PR/ultratypes.h", "src/main/local.h"])

    def test_conditional_includes_count_and_comments_do_not(self):
        # No condition is evaluated: `#if 0` still lists the header (too many
        # is safe, too few is not). A directive must start its line.
        self.assertIn("include/unused.h", self.headers("src/main/a.c"))
        self.assertEqual(self.headers("src/main/b.c"), ["include/types.h"])

    def test_cycles_missing_files_and_paths_outside_the_tree(self):
        files = {"src/a.c": '#include "h1.h"\n#include "../../outside.h"\n#include <nowhere.h>\n',
                 "include/h1.h": '#include "h2.h"\n', "include/h2.h": '#include "h1.h"\n'}
        self.assertEqual(self.headers("src/a.c", files), ["include/h1.h", "include/h2.h"])

    def test_angle_includes_do_not_look_beside_the_source(self):
        files = {"src/a.c": "#include <beside.h>\n", "src/beside.h": ""}
        self.assertEqual(self.headers("src/a.c", files), [])


class MakefileTests(unittest.TestCase):
    def text(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            tree(root, HeaderListTests.FILES)
            return deps.makefile(root, [Path("src/main/b.c"), Path("src/main/a.c")],
                                 Path("build/us"), Path("build/us/c-headers.d"))

    def test_one_rule_per_object_one_for_the_list_and_empty_rules_for_headers(self):
        lines = self.text().splitlines()
        self.assertTrue(lines[1].startswith("build/us/src/main/a.o: include/types.h include/unused.h "))
        self.assertEqual(lines[2], "build/us/src/main/b.o: include/types.h")
        # The list is remade when a listed header changes. It names no source:
        # a renamed or deleted source would stop Make from remaking it.
        self.assertTrue(lines[3].startswith("build/us/c-headers.d: "))
        for name in ("include/types.h", "src/main/local.h"):
            self.assertIn(" " + name, lines[3] + " ")
        self.assertNotIn(".c", lines[3])
        # A deleted header must not stop Make.
        self.assertIn("include/unused.h:", lines)
        self.assertIn("lib/ultralib/include/PR/os_thread.h:", lines)
        # The sources the list was made from, for the Makefile's comparison.
        self.assertEqual(lines[-1], "C_HEADER_SOURCES := src/main/a.c src/main/b.c")

    def test_an_object_outside_the_mirrored_tree_and_the_variable_name(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            tree(root, HeaderListTests.FILES)
            text = deps.makefile(root, [Path("src/main/b.c")], Path("build/us"), Path("build/us/c-headers.d"),
                                 variable="GAME_C_HEADER_SOURCES",
                                 objects={Path("src/main/b.c"): Path("build/us/asm/us/header.o")})
        self.assertIn("build/us/asm/us/header.o: include/types.h", text.splitlines())
        self.assertEqual(text.splitlines()[-1], "GAME_C_HEADER_SOURCES := src/main/b.c")

    def test_unsupported_source_paths_are_refused(self):
        for source in ("src/a.s", "/abs/a.c", "../a.c"):
            with self.subTest(source=source), self.assertRaisesRegex(ValueError, "unsupported C source"):
                deps.makefile(ROOT, [Path(source)], Path("build/us"), Path("out.d"))

    def test_include_directories_follow_the_compiler(self):
        import compile_c
        flags = compile_c.compiler_flags("us")
        given = [flags[i + 1] for i, flag in enumerate(flags) if flag == "-I"]
        self.assertEqual(tuple(given), deps.INCLUDE_DIRECTORIES)

    def test_the_build_reads_the_lists_for_main_and_game(self):
        makefile = (ROOT / "Makefile").read_text()
        # `include`, so that a failing scanner stops the build.
        self.assertIn("\ninclude $(C_HEADER_DEPS)\n", makefile)
        self.assertIn("\ninclude $(GAME_C_HEADER_DEPS)\n", makefile)
        self.assertNotIn("-include $(C_HEADER_DEPS)", makefile)
        self.assertIn("--object-dir $(BUILD_DIR) --variable C_HEADER_SOURCES", makefile)
        self.assertIn("--object-dir $(GAME_INTEGRATED_BUILD_DIR) --variable GAME_C_HEADER_SOURCES", makefile)
        # A changed set of sources remakes the list whatever the timestamps.
        self.assertIn("ifneq ($(sort $(C_SRCS) $(wildcard src/header.c)),$(sort $(C_HEADER_SOURCES)))", makefile)
        self.assertIn("ifneq ($(sort $(GAME_C_HEADER_SRCS)),$(sort $(GAME_C_HEADER_SOURCES)))", makefile)
        # Every goal that compiles GAME objects reads the GAME list; the step
        # that deletes the build directory does not write one first.
        self.assertIn("$(filter game-integrated-raw game-data-link build/game-integrated/%,$(MAKECMDGOALS))", makefile)
        self.assertIn("$(filter-out $(GAME_INTEGRATED_PREPARED),", makefile)
        # Scaffolds of maintained assembly are not compiled: no header rule for their objects.
        self.assertIn("$(filter-out $(patsubst %,src/game/%.c,$(GAME_MAINTAINED_ASM)),$(GAME_INTEGRATED_C_SRCS))", makefile)

    def test_real_units_name_the_headers_they_include(self):
        text = deps.makefile(ROOT, [Path("src/done/main/init_1050.c"), Path("src/done/main/init_38C0.c")],
                             Path("build/us"), Path("build/us/c-headers.d"))
        first = next(line for line in text.splitlines() if line.startswith("build/us/src/done/main/init_1050.o:"))
        for header in ("include/globals.h", "include/rom_range.h", "include/types.h"):
            self.assertIn(" " + header, first + " ")
        other = next(line for line in text.splitlines() if line.startswith("build/us/src/done/main/init_38C0.o:"))
        self.assertNotIn("rom_range.h", other)


class MakeBehaviourTests(unittest.TestCase):
    """The generated rules do what they are for, in a small real Make run wired as the Makefile is."""

    MAKEFILE = (
        "SRCS := $(wildcard src/*.c)\n"
        "OBJS := $(patsubst src/%.c,build/src/%.o,$(SRCS))\n"
        "all: $(OBJS)\n"
        "build/src/%.o: src/%.c\n\t@mkdir -p $(@D)\n\t@echo $* >> log\n\t@touch $@\n"
        "build/c-headers.d: $(SRCS) scan.py\n"
        "\t@python3 scan.py --output $@ --object-dir build --variable C_HEADER_SOURCES $(SRCS)\n"
        ".PHONY: c-header-sources-changed\n"
        "include build/c-headers.d\n"
        "ifneq ($(sort $(SRCS)),$(sort $(C_HEADER_SOURCES)))\n"
        "build/c-headers.d: c-header-sources-changed\n"
        "endif\n")

    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        tree(self.root, {"src/a.c": '#include "one.h"\n', "src/b.c": '#include "two.h"\n', "src/c.c": "int c;\n",
                         "include/one.h": '#include "shared.h"\n', "include/two.h": "", "include/shared.h": "",
                         "Makefile": self.MAKEFILE})
        # The scanner resolves against its own checkout; give the fixture a copy rooted here.
        script = (ROOT / "scripts/c_dependencies.py").read_text().replace(
            "ROOT = Path(__file__).resolve().parent.parent", f"ROOT = Path({str(self.root)!r})")
        (self.root / "scan.py").write_text(script)
        self.clock = 1_000_000_000.0   # every file starts in the past and moves forward in steps
        self.age()

    def tearDown(self):
        self.directory.cleanup()

    def age(self):
        """Give every existing file the same time, then move the clock on."""
        import os
        for path in self.root.rglob("*"):
            if path.is_file():
                os.utime(path, (self.clock, self.clock))
        self.clock += 100

    def stamp(self, name, text=None):
        import os
        path = self.root / name
        if text is not None:
            path.write_text(text)
        os.utime(path, (self.clock, self.clock))
        self.clock += 100

    def build(self, expect=0):
        (self.root / "log").write_text("")
        result = subprocess.run(["make", "all"], cwd=self.root, capture_output=True, text=True)
        self.assertEqual(result.returncode != 0, bool(expect), result.stderr[-400:])
        compiled = sorted((self.root / "log").read_text().split())
        self.age()
        return compiled

    @unittest.skipUnless(subprocess.run(["sh", "-c", "command -v make"], capture_output=True).returncode == 0,
                         "needs make")
    def test_touching_a_header_rebuilds_exactly_its_includers(self):
        self.assertEqual(self.build(), ["a", "b", "c"])
        self.assertEqual(self.build(), [])
        for header, expected in (("include/shared.h", ["a"]), ("include/two.h", ["b"]), ("include/one.h", ["a"])):
            with self.subTest(header=header):
                self.stamp(header)
                self.assertEqual(self.build(), expected)
                self.assertEqual(self.build(), [])

    @unittest.skipUnless(subprocess.run(["sh", "-c", "command -v make"], capture_output=True).returncode == 0,
                         "needs make")
    def test_changed_includes_and_changed_source_sets_remake_the_list(self):
        self.build()
        # A source gains an include.
        self.stamp("src/c.c", '#include "two.h"\nint c;\n')
        self.assertEqual(self.build(), ["c"])
        self.assertIn("build/src/c.o: include/two.h", (self.root / "build/c-headers.d").read_text())
        # A header gains an include: its includers follow the new header from then on.
        self.stamp("include/two.h", '#include "shared.h"\n')
        self.assertEqual(self.build(), ["b", "c"])
        self.stamp("include/shared.h")
        self.assertEqual(self.build(), ["a", "b", "c"])
        # A source is deleted: the list is remade without it, and Make goes on.
        (self.root / "src/b.c").unlink()
        self.assertEqual(self.build(), [])
        self.assertNotIn("src/b.c", (self.root / "build/c-headers.d").read_text())
        # A source joins with an old timestamp (a rename keeps the time): it
        # still gets its rule, and its own header rebuilds it.
        import os
        tree(self.root, {"src/d.c": '#include "d.h"\n', "include/d.h": ""})
        for name in ("src/d.c", "include/d.h"):
            os.utime(self.root / name, (1.0, 1.0))
        self.assertEqual(self.build(), ["d"])
        self.assertIn("build/src/d.o: include/d.h", (self.root / "build/c-headers.d").read_text())
        self.stamp("include/d.h")
        self.assertEqual(self.build(), ["d"])
        # A deleted header does not stop Make.
        self.stamp("src/d.c", "int d;\n")
        (self.root / "include/d.h").unlink()
        self.assertEqual(self.build(), ["d"])

    @unittest.skipUnless(subprocess.run(["sh", "-c", "command -v make"], capture_output=True).returncode == 0,
                         "needs make")
    def test_a_failing_scanner_stops_the_build(self):
        self.build()
        (self.root / "scan.py").write_text("raise SystemExit('scanner failed')\n")
        self.stamp("scan.py")
        self.build(expect=1)

    @unittest.skipUnless(subprocess.run(["sh", "-c", "command -v make"], capture_output=True).returncode == 0,
                         "needs make")
    def test_a_header_dated_in_the_future_does_not_loop(self):
        import os, time
        self.build()
        ahead = time.time() + 3600
        os.utime(self.root / "include/two.h", (ahead, ahead))
        (self.root / "log").write_text("")
        result = subprocess.run(["make", "all"], cwd=self.root, capture_output=True, text=True, timeout=60)
        self.assertEqual(result.returncode, 0, result.stderr[-300:])
        self.assertGreaterEqual((self.root / "build/c-headers.d").stat().st_mtime, ahead)


if __name__ == "__main__":
    unittest.main()
