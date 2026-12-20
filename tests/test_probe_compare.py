import io
import sys
import unittest
from contextlib import redirect_stdout, redirect_stderr
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import frame_plan
import probe
import probe_compare as compare
import probe_flow as flow
from probe_report import Instruction


def rows(*ops):
    return [Instruction(4*i, *text.split(" ", 1)) for i, text in enumerate(ops)]


def snap(body="a = b;", asm=None, ops=None, alignment=0):
    plan = frame_plan.analyze("f", [0x27bdffe0, 0xafbf0014, 0xafa70018, 0x0c000123, 0, 0x8fa40018])
    account = frame_plan.account_local_area(plan, [frame_plan.NamedHome("v", 28, 4)],
                                            frame_plan.call_argument_statements(body), alignment)
    return compare.Snapshot("test", 10, asm or [], ops or rows("lw t0,8(sp)"), {}, body, plan, account)


class DifferentialTests(unittest.TestCase):
    def test_no_change_and_comment_noise(self):
        a = snap(asm=[".ent fn", "# 4  a = b;", "lw $8, 8($sp)"])
        b = snap(body="a = b; // no edit", asm=["# 42 a = b;", "lw $8,8($sp)"])
        result = "\n".join(compare.compare(a, b))
        self.assertNotIn("C edit", result)
        self.assertIn("first object change: unchanged", result)
        self.assertIn("first IDO -S change: unchanged", result)

    def test_register_change(self):
        a = snap(asm=["lw $8,8($sp)"])
        b = snap("c = b;", ["# 19 c = b;", "lw $9,8($sp)"], rows("lw t1,8(sp)"))
        result = "\n".join(compare.compare(a, b))
        self.assertIn("first aligned register change", result)
        self.assertIn("near C 19", result)
        self.assertIn("t0->t1", result)

    def test_labels_and_branch_targets(self):
        a = ["b $42", "$40:", "li $8, 1", "$42:"]
        b = ["b $52", "$50:", "li $8, 1", "$52:"]
        self.assertEqual(compare.compiler_rows(a), compare.compiler_rows(b))
        b[0] = "b $50"
        self.assertNotEqual(compare.compiler_rows(a), compare.compiler_rows(b))

    def test_renumbered_exit_before_edit(self):
        a = snap(asm=["b $40", "li $5, 0", "$40:", "jr $31"])
        b = snap(asm=["b $40", "$39:", "li $5, 1", "$40:", "jr $31"])
        result = "\n".join(compare.compare(a, b))
        self.assertIn("ignoring local destinations: #2 li $5,0 -> #2 li $5,1", result)

    def test_same_preassembly_different_schedule(self):
        asm = ["lw $8, 8($sp)", "lh $9, 4($sp)", "move $4,$0"]
        a = snap(asm=asm, ops=rows("lw t0,8(sp)", "lh t1,4(sp)", "move a0,zero"))
        b = snap(asm=asm, ops=rows("move a0,zero", "lw t0,8(sp)", "lh t1,4(sp)"))
        result = "\n".join(compare.compare(a, b))
        self.assertIn("first IDO -S change: unchanged", result)
        self.assertIn("order reversed during assembly", result)
        self.assertIn("base assembler preserved", result)

    def test_insert_at_end(self):
        result = compare.first_change("first", ["a"], ["a","b"], lambda i: "a", lambda j: str(j))
        self.assertIn("(no instruction) -> 1", result)

    def test_argument_evidence(self):
        result = "\n".join(compare.temp_lines(snap(), snap("outer(inner(x));")))
        self.assertIn("argument 0->1", result)
        self.assertIn("nested argument words 1: outer(inner(x))", result)

    def test_unknown_alignment(self):
        result = "\n".join(compare.temp_lines(snap(), snap(alignment=None)))
        self.assertIn("no temporary delta inferred", result)

    def test_missing_symbols(self):
        b = snap()
        b.account = None
        self.assertIn("temporary budget unavailable", "\n".join(compare.compare(snap(), b)))

    def test_expression_and_spill_evidence(self):
        a = snap(asm=["# 33 surface(x);", "sw $7,24($sp)"],
                 ops=rows("addiu sp,sp,-32", "sw ra,20(sp)", "sw a3,24(sp)"))
        output = "\n".join(compare.temp_lines(a, snap()))
        self.assertIn("sp+0x18 from a3", output)
        self.assertIn("near C 33", output)


class FlowTests(unittest.TestCase):
    def test_delayed_branch_and_likely(self):
        items = rows("beql t0,t1,10", "move a0,t0", "move a0,t1", "move a0,t2", "move a0,t3")
        items[0].target = 16
        graph = flow.successors(items)
        self.assertEqual(graph[0], {1,2})
        self.assertEqual(graph[1], {4})
        items[0].mnemonic = "beq"
        graph = flow.successors(items)
        self.assertEqual(graph[0], {1})
        self.assertEqual(graph[1], {2,4})

    def test_loop_carried(self):
        items = rows("addiu s6,sp,188", "addu t1,s6,s0", "bnez t1,4", "addiu s0,s0,1", "jr ra", "move v0,s0")
        items[2].target = 4
        out = "\n".join(flow.trace(items, 0, "s6", flow.successors(items)))
        self.assertIn("loop-carried over +0xc -> +0x4", out)

    def test_register_redefined(self):
        items = rows("addiu s6,sp,188", "move s6,s0", "addu t1,s6,s0")
        out = "\n".join(flow.trace(items, 0, "s6", flow.successors(items)))
        self.assertIn("reads none", out)

    def test_call_and_slot(self):
        for reg, survives in [("a1", False), ("s6", True)]:
            items = rows(f"li {reg},4", "jal fn", f"sw {reg},28(sp)", f"move v1,{reg}")
            out = "\n".join(flow.trace(items, 0, reg, flow.successors(items)))
            self.assertIn("+0x8", out)
            self.assertEqual("live across calls" in out, survives)
            self.assertEqual("+0xc" in out, survives)

    def test_reads(self):
        self.assertEqual(flow.roles(rows("sw a1,0(a0)")[0], "a1"), (True,False))
        self.assertEqual(flow.roles(rows("mtc1 a1,$f4")[0], "f4"), (False,True))
        self.assertEqual(flow.roles(rows("addiu a1,a1,1")[0], "a1"), (True,True))


class CommandTests(unittest.TestCase):
    def test_compare_requires_trial(self):
        with mock.patch.object(sys, "argv", ["probe", "us", "f", "--compare", "a.c"]), \
                redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as error:
            probe.main()
        self.assertEqual(error.exception.code, 2)

    def test_known_invalid_source_is_skipped_before_scoring(self):
        digest = probe.hashlib.sha256(b"bad").hexdigest()
        with mock.patch.object(sys, "argv", ["probe", "us", "f", "bad.c"]), \
                mock.patch.object(probe, "resolve"), mock.patch.object(probe, "score") as score, \
                mock.patch("probe_history.exclusions", return_value={digest: "bad stride"}), \
                mock.patch.object(probe, "build_variant", return_value=Path("bad.o")), \
                mock.patch.object(Path, "read_bytes", return_value=b"bad"), \
                redirect_stderr(io.StringIO()) as errors:
            self.assertEqual(probe.main(), probe.diff.EXIT_FIX_COMPILE)
        score.assert_not_called()
        self.assertIn("bad stride", errors.getvalue())

    def test_baseline_does_not_enter_ranking(self):
        paths = [Path("base.o"), Path("trial.o")]
        with mock.patch.object(sys, "argv", ["probe", "us", "f", "--compare", "a.c", "b.c"]), \
                mock.patch.object(probe, "resolve"), mock.patch.object(probe, "score", side_effect=[0,10]), \
                mock.patch.object(probe, "build_variant", side_effect=paths), \
                mock.patch.object(Path, "read_bytes", return_value=b"control"), \
                mock.patch.object(probe, "snapshot", return_value=snap()), \
                mock.patch.object(probe, "compiler_assembly", return_value=[]), \
                mock.patch.object(probe, "reference_frame_size", return_value=32), \
                mock.patch.object(probe, "object_frame_size", return_value=32), \
                mock.patch.object(probe, "terminal_padding_extent", return_value=None), \
                redirect_stdout(io.StringIO()) as output:
            self.assertEqual(probe.main(), 0)
        self.assertIn("CURRENT (10)", output.getvalue())
        self.assertNotIn("CURRENT (0)", output.getvalue())
