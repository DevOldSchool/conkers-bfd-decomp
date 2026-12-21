from collections import Counter
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import ugen_trace

FIXTURES = Path(__file__).resolve().parent / "fixtures" / "ugen_trace"


def stores() -> list[ugen_trace.TraceProcedure]:
    # tests/fixtures/ugen_trace/stores.c compiled with the US flags through the
    # traced ugen (./conker ugen-trace trace FILE).
    return ugen_trace.parse_trace((FIXTURES / "stores.trace").read_text(encoding="utf-8"))


class InstrumentTests(unittest.TestCase):
    def test_wraps_every_hook_and_keeps_other_functions(self):
        definitions = []
        for name, (kinds, result, _announce) in ugen_trace.HOOKS.items():
            result_type = "uint32_t" if result else "void"
            parameters = "".join(f", uint32_t a{index}" for index in range(len(kinds)))
            definitions.append(f"static {result_type} f_{name}(uint8_t *mem, uint32_t sp{parameters}) {{\n}}\n")
        definitions.append("static void f_other(uint8_t *mem, uint32_t sp, uint32_t a0) {\n}\n")
        text = ugen_trace.instrument("".join(definitions))
        self.assertIn("static uint32_t f_new_tree__orig(uint8_t *mem, uint32_t sp) {", text)
        self.assertIn("static void f_other(uint8_t *mem, uint32_t sp, uint32_t a0) {", text)
        self.assertIn("    ugt_new_node(mem, result);", text)
        self.assertIn("    ugt_flushed(mem, a1);", text)
        # Without UGEN_TRACE every wrapper calls the original and nothing else.
        self.assertIn("    if (!ugt_active()) { f_free_reg__orig(mem, sp, a0); return; }", text)
        with self.assertRaisesRegex(ugen_trace.TraceError, "already instrumented"):
            ugen_trace.instrument(text)
        with self.assertRaisesRegex(ugen_trace.TraceError, "defines no"):
            ugen_trace.instrument(definitions[0])


class TraceTests(unittest.TestCase):
    def test_procedures_and_nodes(self):
        procedures = stores()
        self.assertEqual([(item.line, item.nodes_built, item.rewinds) for item in procedures],
                         [(5, 33, 0), (11, 45, 0), (19, 30, 0)])
        names = ugen_trace.definition_lines((FIXTURES / "stores.c").read_text(encoding="utf-8"))
        self.assertEqual(names, [(5, "through_global"), (11, "through_param"), (19, "sum")])
        # Node memory is reused: the second procedure's first nodes were the first's.
        first, second = procedures[0], procedures[1]
        self.assertEqual(second.addresses[min(second.addresses)], first.addresses[min(first.addresses)])

    def test_temporaries_come_from_the_head_of_the_free_list(self):
        procedure = stores()[2]
        allocations = [allocation for record in procedure.records for allocation in record.allocations]
        self.assertEqual([allocation.register for allocation in allocations],
                         ["f4", "f6", "f8", "f10", "f16", "f18", "f4", "f6"])
        self.assertTrue(all(allocation.free_before[0] == allocation.register for allocation in allocations))
        # Operands are freed before the result is allocated, so add.s sees every
        # float temporary free, in the order they were freed: f4 and f6 by the
        # first mul.s, f10 and f16 by the second, then f8 and f18 by add.s itself.
        self.assertEqual(allocations[6].free_before, ["f4", "f6", "f10", "f16", "f8", "f18"])
        self.assertEqual(procedure.records[6].text(), "add.s f4,f8,f18")

    def test_rules(self):
        totals: Counter[str] = Counter()
        cache: dict[str, list[int]] = {}
        examples: list[str] = []
        ugen_trace.check_trace((FIXTURES / "stores.trace").read_text(encoding="utf-8"), totals, cache, examples)
        self.assertEqual((totals["gp_not_head"], totals["fp_not_head"], totals["free_other"]), (0, 0, 0))
        self.assertEqual(totals["gp_head"] + totals["fp_head"], 13)
        self.assertEqual(totals["stale_checked"], totals["stale_from_last_writer"])
        self.assertEqual(totals["fp_initial_f4_f6_f8_f10_f16_f18"], 3)
        # A store through a pointer clears the load cache unless the address is M or P.
        self.assertEqual(cache["istr addr lod/S store-mtype R"], [1, 1])
        self.assertEqual(cache["istr addr lod/P store-mtype P"], [0, 1])


class ComparisonTests(unittest.TestCase):
    def record(self, seq: int, name: str, registers: tuple[str, str, str], immediate: int = 0,
               allocated: str | None = None) -> ugen_trace.Record:
        record = ugen_trace.Record(seq, name, 0, registers, immediate)
        if allocated:
            record.allocations.append(ugen_trace.Allocation(allocated, "gp", [allocated], "-"))
        return record

    def test_mapping_and_renaming(self):
        records = [
            self.record(1, "lw", ("t6", "a0", "zero"), 4, "t6"),
            self.record(2, "lw", ("t7", "a0", "zero"), 8, "t7"),
            self.record(3, "addu", ("t8", "t6", "t7"), 0, "t8"),
            self.record(4, "sw", ("t8", "a1", "zero"), 0),
        ]
        procedure = ugen_trace.TraceProcedure(0, records=records)
        # as1 scheduled the second load first; the reference has t7/t8/t9.
        candidate = [ugen_trace.Instruction("lw", "t7,8(a0)"), ugen_trace.Instruction("lw", "t6,4(a0)"),
                     ugen_trace.Instruction("addu", "t8,t6,t7"), ugen_trace.Instruction("sw", "t8,0(a1)")]
        reference = [ugen_trace.Instruction("lw", "t8,8(a0)"), ugen_trace.Instruction("lw", "t7,4(a0)"),
                     ugen_trace.Instruction("addu", "t9,t7,t8"), ugen_trace.Instruction("sw", "t9,0(a1)")]
        mapping = ugen_trace.map_records(records, candidate)
        self.assertEqual(mapping, {0: 1, 1: 0, 2: 2, 3: 3})
        rows = ugen_trace.register_rows(candidate, reference)
        self.assertEqual(rows, [(0, 0), (1, 1), (2, 2), (3, 3)])
        wrong = {mapping[final]: (final, ref) for final, ref in rows}
        text = ugen_trace.relabel_break(procedure, wrong, reference, mapping, candidate)
        self.assertEqual(text, "gp: one renaming explains every mapped temporary: t6->t7 t7->t8 t8->t9")
        reference[3] = ugen_trace.Instruction("sw", "t6,0(a1)")
        text = ugen_trace.relabel_break(procedure, wrong, reference, mapping, candidate)
        self.assertTrue(text.startswith("gp: renaming breaks at record 3 sw t8,a1 (our t8, reference t6)"), text)

    def test_definition_lines(self):
        text = (
            "static int helper(int);\n"
            "void first(int a,\n"
            "           int b) {\n"
            "    if (a) {\n"
            "        b = helper(b);\n"
            "    }\n"
            "}\n"
            '#pragma GLOBAL_ASM("asm/nonmatchings/unit/func_15000000.s")\n'
            "s32 *second(void) { return 0; }\n"
        )
        self.assertEqual(ugen_trace.definition_lines(text),
                         [(2, "first"), (8, "func_15000000"), (9, "second")])


if __name__ == "__main__":
    unittest.main()
