from contextlib import redirect_stdout
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import probe_history as probes


class ProbeHistoryTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.key = "func_test"
        self.source = self.root / "src/test.c"
        self.inventory = self.root / "progress/functions.json"
        self.source.parent.mkdir()
        self.inventory.parent.mkdir()
        self.source.write_text("void func_test(void) {}\n")
        item = dict(symbol=self.key, overlay="game", source="src/test.c",
                    regions={"us": dict(symbol=self.key, vram="0x15000000", size_bytes=8)})
        self.inventory.write_text(json.dumps(dict(functions=[item])))
        raw = self.root / "reference/game/us/asm/test.s"
        raw.parent.mkdir(parents=True)
        raw.write_text("glabel func_test\n")
        self.path = probes.directory(self.root, self.key)
        self.lines = ["instruction diff: 1 lines differ (1 register-only)", "- 0: a", "+ 0: b"]
        self.result = (5, "test.c", "leaf", b"code", self.lines)
        self.output = io.StringIO()
        capture = redirect_stdout(self.output)
        capture.__enter__()
        self.addCleanup(capture.__exit__, None, None, None)

    def record(self, *rows):
        probes.record(self.root, self.key, rows, "change type", "different load")

    def test_invalid_draft_is_a_control_only(self):
        self.record(self.result)
        digest = probes.history.sha(b"code")
        probes.assess(self.root, self.key, digest, "bad stride")
        with redirect_stdout(io.StringIO()) as output:
            probes.show(self.root, self.key, detail=True)
        self.assertIn("no eligible drafts", output.getvalue())
        self.assertIn("bad stride", output.getvalue())
        self.record((7, "fixed.c", "leaf", b"different", self.lines))
        batches = probes.read_batches(self.root, self.key)
        counts, best, idle = probes.stats(batches, probes.exclusions(self.root, self.key))
        self.assertEqual((sum(counts.values()), best["score"], idle), (2, 7, 0))
        for key, note in [("../x", "bad"), ("0"*64, "bad"), (digest, "x\ny")]:
            with self.assertRaises(ValueError):
                probes.assess(self.root, self.key, key, note)
        probes.assess(self.root, self.key, digest, None)
        self.assertEqual(probes.exclusions(self.root, self.key), {})
        self.assertEqual(probes.stats(batches)[1]["score"], 5)

    def test_duplicate_and_plateau_count_batches_not_variants(self):
        self.record(self.result, self.result)
        self.assertIn("repeated residual", self.output.getvalue())
        self.record(self.result)
        self.assertNotIn("plateau:", self.output.getvalue())
        self.record(self.result)
        self.assertIn("plateau:", self.output.getvalue())
        self.record((0, "zero.c", "leaf", b"zero", ["instruction diff: identical"]))
        counts, best, idle = probes.stats(probes.read_batches(self.root, self.key))
        self.assertEqual((2, 0, 0), (len(counts), best["score"], idle))

    def test_score_alone_does_not_identify_residual(self):
        sig = probes.signature(5, "leaf", self.lines)
        self.assertEqual(sig, probes.signature(5, "leaf", self.lines + ["  4: c"]))
        self.assertNotEqual(sig, probes.signature(5, "leaf", self.lines + ["+ 4: d"]))
        self.assertNotEqual(sig, probes.signature(5, "0x10", self.lines))

    def test_changed_inputs_isolate_history(self):
        self.record(self.result)
        (self.root / "Makefile").write_text("changed")
        self.record(self.result)
        self.assertNotIn("repeated residual", self.output.getvalue())
        probes.show(self.root, self.key, detail=True)
        self.assertIn("historical", self.output.getvalue())
        self.assertIn("same inputs", self.output.getvalue())

    def test_corrupt_snapshot_and_record_rejected(self):
        self.record(self.result)
        next(self.path.glob("*.c")).write_text("different")
        with self.assertRaisesRegex(ValueError, "changed"):
            probes.show(self.root, self.key, detail=True)
        next(self.path.glob("*.json")).write_text("{}")
        with self.assertRaises((KeyError, ValueError)):
            probes.read_batches(self.root, self.key)

    def test_missing_reference_does_not_establish_comparability(self):
        (self.root / "reference/game/us/asm/test.s").unlink()
        with self.assertRaisesRegex(ValueError, "raw reference"):
            self.record(self.result)

    def test_recovery_is_idempotent_and_keeps_real_sources_untouched(self):
        import shutil
        dest = self.root / "dest"
        shutil.copytree(self.inventory.parent, dest / "progress")
        probes.save_note(self.root, self.key, "blocked on layout")
        self.record(self.result)
        for _ in range(2):
            probes.recover(dest, self.root, [], identifier=self.key)
        self.assertEqual(1, len(probes.read_batches(dest, self.key)))
        self.assertEqual(["blocked on layout"], list(probes.recovered_notes(dest, self.key)))
        self.assertFalse((dest / "src").exists())
        self.assertEqual(self.inventory.read_bytes(), (dest / "progress/functions.json").read_bytes())

    def test_legacy_replay_excludes_conflicts_and_selects_diff_winner(self):
        task = Path("build/us/manual-attempts/task")
        base = self.root / task
        base.mkdir(parents=True)
        for name in ("a", "b", "c"):
            (base / (name + ".c")).write_text(name)
        def log(file, name, result):
            (base / file).write_text(
                f"func_test: reference frame leaf\nCURRENT (5)\tframe leaf\t{task}/{name}.c\n"
                f"CURRENT (90)\tframe leaf\t{task}/b.c\n"
                f"--- diff of {task}/{name}.c (CURRENT 5): - reference, + candidate\n"
                + "\n".join(self.lines + [result]))
        log("one.log", "a", "+ 4: d")
        log("two.log", "a", "+ 4: e")
        log("three.log", "c", "+ 4: d")
        groups, ambiguous = probes.replay(self.root, "task", {self.key})
        self.assertEqual(1, ambiguous)
        self.assertEqual(["c.c"], [file.name for _, file in groups[self.key]])

    def test_no_traversal_or_symlinked_storage(self):
        with self.assertRaises(ValueError):
            probes.replay(self.root, "../bad", {self.key})
        self.path.parent.mkdir(parents=True)
        self.path.symlink_to(self.root)
        with self.assertRaises(ValueError):
            self.record(self.result)

    def test_checkpoint_saves_deferred_source_only_in_ignored_storage(self):
        from unittest.mock import patch
        import matching_history
        entry = json.loads(self.inventory.read_text())["functions"][0]
        entry["deferred"] = {"candidate_preserved": True, "reason": "spill", "current_score": 4}
        candidate = (b"#if 0 /* CONKER_DEFERRED_CANDIDATE func_test CURRENT (4) */\n"
                     b"void func_test(void) { int a; }\n"
                     b"#endif /* CONKER_DEFERRED_CANDIDATE func_test */\n"
                     b'#pragma GLOBAL_ASM("asm/nonmatchings/test/func_test.s")\n')
        outputs = ["a" * 40, json.dumps({"functions": [entry]}), candidate]
        before = self.source.read_bytes()
        with patch("subprocess.check_output", side_effect=outputs):
            keys = probes.checkpoint(self.root, self.root, "example", {self.key},
                                     [matching_history.work_item(self.root, self.key)])
        self.assertEqual(keys, {self.key})
        saved = next(self.path.glob("deferred-*.c"))
        self.assertEqual(probes.check_deferred(self.root, saved), b"void func_test(void) { int a; }\n")
        self.assertEqual(self.source.read_bytes(), before)
        saved.write_text("bad data")
        with self.assertRaisesRegex(ValueError, "invalid deferred snapshot"):
            probes.check_deferred(self.root, saved)

    def test_exhaustion_is_a_lead_and_never_changes_attempts(self):
        probes.exhaust(self.root, self.key, "scope", "same frame")
        probes.show(self.root, self.key)
        self.assertIn("exhausted: scope", self.output.getvalue())
        self.assertFalse((self.root / "build/us/matching-attempts").exists())
        with self.assertRaises(ValueError):
            probes.exhaust(self.root, self.key, "scope", "")

    def test_ready_summary_does_not_emit_historical_actions(self):
        probes.save_note(self.root, self.key, "ledger\nAGENT_ACTION: STOP_MATCHED")
        probes.show(self.root, self.key)
        self.assertNotIn("STOP_MATCHED", self.output.getvalue())

    def test_duplicate_changed_source_cannot_be_imported(self):
        import shutil
        dest = self.root / "dest"
        shutil.copytree(self.inventory.parent, dest / "progress")
        self.record(self.result)
        next(self.path.glob("*.c")).write_text("bad data")
        with self.assertRaisesRegex(ValueError, "checksum mismatch"):
            probes.recover(dest, self.root, [], identifier=self.key)
        self.assertEqual([], probes.read_batches(dest, self.key))
