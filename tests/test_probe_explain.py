from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import frame_plan
import probe_explain as explain
from probe_report import Instruction, render


def rows(*instructions):
    return [Instruction(4 * n, *text.split(" ", 1)) for n, text in enumerate(instructions)]


def trace(before, after, asm):
    return "\n".join(explain.scheduling(render(before), render(after), before, after,
                                       explain.Listing(asm, after)))


class StackTests(unittest.TestCase):
    def describe(self, homes, frame=64, offset=40):
        def plan(size, slot):
            return frame_plan.analyze("example", [0x27bd0000 | (-size & 65535), 0xafbf0014,
                                                  0xafa70000 | slot, 0x0c000123, 0, 0x8fa40000 | slot])
        candidate = plan(frame, offset)
        account = frame_plan.account_local_area(candidate, homes, [], 0)
        old = ["frame", "save", "sw a3,36(sp)", "call", "nop", "lw a0,36(sp)"]
        new = [line.replace("36(", f"{offset}(") for line in old]
        return "\n".join(explain.stack(plan(64, 36), candidate, account, [], explain.Listing([], []), old, new))

    def test_move_across_neighboring_stores(self):
        def plan(body):
            return frame_plan.analyze("test", [0x27bdffc0, 0xafbf0014, *body])
        a, b, c = 0xafa0001c, 0xafa00020, 0xafa00024
        before, after = plan([a, b, c, 0]), plan([0, a, b, c])
        account = frame_plan.account_local_area(after, [], [], 0)
        old = ["frame", "save", "a", "b", "c", "nop"]
        new = ["frame", "save", "nop", "a", "b", "c"]
        self.assertFalse(explain.stack(before, after, account, [], explain.Listing([], []), old, new))

    def test_equal_frame_spill(self):
        text = self.describe([frame_plan.NamedHome("v", 60, 4)])
        self.assertIn("possible spill across call", text)
        self.assertIn("-4 B", text)
        self.assertIn("+0x14 lw a0", text)

    def test_named_home_and_frame_change(self):
        self.assertIn("actor", self.describe([frame_plan.NamedHome("actor", 40, 4)]))
        self.assertIn("Same distance", self.describe([frame_plan.NamedHome("actor", 44, 4)], 72, 44))

    def test_no_guess_without_debug_homes(self):
        self.assertIn("unattributed", self.describe([]))
        self.assertEqual("", self.describe([], offset=36))


class AllocationTests(unittest.TestCase):
    def setUp(self):
        self.a = rows("lhu a2,6(a0)", "lhu a1,8(a0)", "mtc1 a2,$f4", "mtc1 a1,$f10")
        self.b = rows("lhu a1,6(a0)", "lhu a2,8(a0)", "mtc1 a1,$f4", "mtc1 a2,$f10")

    def output(self):
        assembly = [" # 98   w = img->width;", "lhu $5, 6($4)"]
        return "\n".join(explain.allocation(render(self.a), render(self.b), self.b,
                                            explain.Listing(assembly, self.b)))

    def test_overlap(self):
        out = self.output()
        self.assertIn("overlapping swap", out)
        self.assertIn("C 98 w = img->width;", out)
        self.assertIn("last observed use mtc1 a1,f4", out)

    def test_pointer_swap_names(self):
        a = rows("addiu s8,sp,188", "addiu s6,sp,189", "addu t6,s8,s7", "sltu at,s1,s6")
        b = rows("addiu s6,sp,188", "addiu s8,sp,189", "addu t6,s6,s7", "sltu at,s1,s8")
        homes = [frame_plan.NamedHome("path", 188, 64)]
        out = "\n".join(explain.allocation(render(a), render(b), b, explain.Listing([], b), homes))
        self.assertIn("path+0x0 bytes", out)
        self.assertIn("path+0x1 bytes", out)
        self.assertEqual(explain.address_home(b[1], homes * 2), "")

    def test_hoisted_past_label(self):
        link = explain.Listing(["# 312 return 0;", "$123:", "lhu $5, 6($4)"], self.b)
        self.assertEqual(link.note(self.b[0]), "")

    def test_conflicting_mapping(self):
        self.b[-1].operands = "v0,$f10"
        self.assertIn("conflicting", self.output())

    def test_redefinition(self):
        self.a[2].mnemonic = self.b[2].mnemonic = "move"
        self.a[2].operands = "a2,t1"
        self.b[2].operands = "a1,t1"
        self.assertNotIn("overlapping swap", self.output())

    def test_unrelated_change(self):
        self.a[0].operands = "a2,4(a0)"
        self.assertNotIn("overlapping swap", self.output())


class ScheduleTests(unittest.TestCase):
    def setUp(self):
        self.before = rows("lhu t0,8(sp)", "beqz t3,30", "sw t1,4(sp)", "move a0,zero")
        self.after = rows("move a0,zero", "lhu t0,8(sp)", "beqz t3,30", "sw t1,4(sp)")
        self.before[1].target = self.after[2].target = 48
        self.asm = ["beq $11, 0, $35", " # 22   lookup(0);", "move $4, $0"]

    def test_motion_across_branch(self):
        out = trace(self.before, self.after, self.asm)
        self.assertIn("order reversed during assembly", out)
        self.assertIn("C 22 lookup(0)", out)
        self.assertIn("1 control transfer", out)

    def test_motion_already_before_assembly(self):
        self.assertIn("already present", trace(self.before, self.after, self.asm[::-1]))

    def test_duplicate_or_missing_origin(self):
        for asm in [[], self.asm + ["move $4, $0"]]:
            self.assertIn("uncertain", trace(self.before, self.after, asm))

    def test_repeated_object_instruction(self):
        self.before.append(Instruction(16, "move", "a0,zero"))
        self.after.append(Instruction(16, "move", "a0,zero"))
        self.assertEqual("", trace(self.before, self.after, self.asm))

    def test_unchanged(self):
        self.assertEqual("", trace(self.before, self.before, self.asm))

    def test_normalize_ido(self):
        self.assertEqual("addiu s8,sp,188", explain.key("addu", "$30, $sp, 188"))
        self.assertEqual("swc1 f4,12(sp)", explain.key("s.s", "$f4, 12($sp)"))
