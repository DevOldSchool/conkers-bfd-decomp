from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import uopt_listing

FIXTURES = Path(__file__).resolve().parent / "fixtures" / "uopt_listing"


def loop_call() -> uopt_listing.Procedure:
    # tests/fixtures/uopt_listing/loop_call.c compiled with the US flags and
    # -Wo,-l,FILE,-zdbug:5 (ranges) or -zdbug:6 (colouring order).
    return uopt_listing.parse_procedure(
        "f",
        (FIXTURES / "loop_call.level5.lst").read_text(encoding="utf-8"),
        (FIXTURES / "loop_call.level6.lst").read_text(encoding="utf-8"),
    )


class ParserTests(unittest.TestCase):
    def test_sets(self):
        self.assertEqual(uopt_listing.parse_set("(  1) [   1..   2,   4]"), [1, 2, 4])
        self.assertEqual(uopt_listing.parse_set("forbidden: [  1  3 14]"), [1, 3, 14])
        self.assertEqual(uopt_listing.parse_set("[]"), [])

    def test_expression_table(self):
        procedure = loop_call()
        by_bit = {entry.bit: entry for entry in procedure.entries}
        self.assertEqual((by_bit[0].memtype, by_bit[0].offset, by_bit[0].extra_bits), ("M", -8, [1]))
        self.assertEqual((by_bit[10].memtype, by_bit[10].offset), ("P", 0))
        self.assertEqual(by_bit[13].opcode, "uixa")
        namer = uopt_listing.Namer(procedure.entries, uopt_listing.parse_names(["-4=i", "P0=p"]))
        self.assertEqual(namer.describe(by_bit[13].key), "uixa(p, umpy(i, {4|0}))")

    def test_ranges_priorities_and_registers(self):
        procedure = loop_call()
        self.assertEqual(procedure.loop_depth, {0: 1, 1: 1, 2: 2, 3: 2, 4: 1, 5: 1})
        ranges = procedure.ranges
        self.assertEqual({index: uopt_listing.register_name(live.colour) for index, live in ranges.items()},
                         {0: "s2", 3: "s1", 6: "s3", 10: "a0", 13: "s0", 17: "-"})
        accumulator = ranges[0]
        self.assertEqual(accumulator.forbidden, [1, 3, 4, 14, 15])
        self.assertEqual(accumulator.interferes, [13, 10, 6, 3])
        self.assertEqual(accumulator.through, [1, 2, 4])
        self.assertTrue(accumulator.units[-1].deadout)
        for live in ranges.values():
            register_value = uopt_listing.is_register_value(procedure, live)
            recomputed, _total, _divisor, notes = uopt_listing.recompute_priority(
                live, procedure.loop_depth, register_value)
            self.assertAlmostEqual(recomputed, live.priority, places=3, msg=live.index)
            self.assertEqual(notes, ["register value"] if live.index == 17 else [])
        # i: 1 store in block 0, 2 uses + 1 store at loop depth 2, live through
        # blocks 1-2: (1 + 30) / (2 + (4 - 2) div 4) = 15.5.
        self.assertAlmostEqual(ranges[3].priority, 15.5)

    def test_colouring_order_checks(self):
        checks = uopt_listing.colour_checks(loop_call())
        self.assertEqual([check["range"] for check in checks], [13, 3, 0, 6, 10])
        self.assertTrue(all(check.get("priority_order", "ok") == "ok" for check in checks))
        self.assertEqual(checks[0]["choice"], "callee-saved over free caller-saved (call cost)")
        self.assertEqual(checks[-1]["status"], "assigned (constrained)")

    def test_float_register_save_classes(self):
        # f0-f18 are caller-saved and f20-f30 callee-saved: colours 24-29 and 30-35.
        def choice(colour: int, interferes_with: int | None = None) -> str:
            procedure = uopt_listing.Procedure("f")
            live = uopt_listing.LiveRange("1|0", 1, colour, units=[uopt_listing.LiveUnit(0, 1, 0, 0)])
            procedure.ranges[1] = live
            if interferes_with is not None:
                procedure.ranges[2] = uopt_listing.LiveRange("2|0", 2, interferes_with)
                live.interferes = [2]
                procedure.order.append(uopt_listing.ColourEvent(2, 2, "assigned (constrained)", interferes_with))
            procedure.order.append(uopt_listing.ColourEvent(1, 1, "assigned (constrained)", colour))
            return str(uopt_listing.colour_checks(procedure)[-1]["choice"])

        self.assertEqual(choice(24), "lowest free")
        self.assertEqual(choice(25), "caller-saved, not lowest free")  # f2 past free f0
        self.assertEqual(choice(30), "callee-saved over free caller-saved (call cost)")  # f20
        self.assertEqual(choice(25, interferes_with=24), "lowest free")

    def test_report_and_missing_function(self):
        text = "\n".join(uopt_listing.report(loop_call(), {"M-8": "s"}, {"itab", "ranges", "units", "order"}))
        self.assertIn("Colouring order", text)
        self.assertIn(" s ", text)
        with self.assertRaisesRegex(uopt_listing.ListingError, "optimised procedures: f"):
            uopt_listing.parse_procedure("g", (FIXTURES / "loop_call.level5.lst").read_text(), None)

    def test_names_and_registers(self):
        self.assertEqual(uopt_listing.parse_names(["M-8=s", "-12=t", "P4=n"]), {"M-8": "s", "M-12": "t", "P4": "n"})
        with self.assertRaises(uopt_listing.ListingError):
            uopt_listing.parse_names(["s"])
        self.assertEqual([uopt_listing.register_name(colour) for colour in (1, 12, 13, 14, 22, 23, 24, 26, -1)],
                         ["v0", "t5", "ra", "s0", "s8", "ra", "f0", "f12", "mem"])


if __name__ == "__main__":
    unittest.main()
