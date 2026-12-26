from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import declaration_facts as facts


class DeclarationFactsTests(unittest.TestCase):
    def test_active_text_drops_disabled_candidates_and_nested_conditionals(self) -> None:
        source = ("void kept(void);\n#if 0\nvoid hidden(void);\n#ifdef INNER\n"
                  "void nested(void);\n#endif\nvoid still_hidden(void);\n#endif\nvoid after(void);\n")
        active = facts.active_text(source)
        self.assertIn("void kept(void);", active)
        self.assertIn("void after(void);", active)
        self.assertNotIn("hidden", active)
        self.assertNotIn("nested", active)

    def test_split_arguments_keeps_nested_commas_together(self) -> None:
        self.assertEqual(["a", "f(b, c)", "d[1]"], facts.split_arguments("a, f(b, c), d[1]"))
        self.assertEqual([], facts.split_arguments(""))

    def test_file_scope_matches_skip_comments_disabled_and_local_declarations(self) -> None:
        source = ("extern s32 D_1;\n/* extern s32 D_2; */\n// extern s32 D_3;\n"
                  "#if 0\nextern s32 D_4;\n#endif\n"
                  "void f(void) {\n    extern s32 D_5;\n}\nextern u8 *D_6[4];\n")
        found = [m["symbol"] for m in facts.file_scope_matches(facts.OBJECT_EVIDENCE, source)]
        self.assertEqual(["D_1", "D_6"], found)

    def test_evidence_files_are_sources_and_headers_in_order(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for name in ("src/b.c", "src/a.h", "src/a.s", "include/c.h", "include/d.c"):
                path = root / name
                path.parent.mkdir(exist_ok=True)
                path.write_text("")
            self.assertEqual(["include/c.h", "src/a.h", "src/b.c"],
                             [str(p.relative_to(root)) for p in facts.evidence_files(root)])


if __name__ == "__main__":
    unittest.main()
