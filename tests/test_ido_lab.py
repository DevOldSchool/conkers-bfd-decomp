from pathlib import Path
import shutil
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import ido_lab


class LabTests(unittest.TestCase):
    def test_delay_slot_and_calls(self):
        dump = """0000 <a>:
 0: 0c000000 jal 0
            R_MIPS_26 produce
 4: 03e00008 jr ra
 8: 00000000 nop
 c: 00000000 nop
"""
        records = ido_lab.parse(dump)
        self.assertEqual(len(records["a"]["words"]), 3)
        records.update(ido_lab.parse(dump.replace("<a>", "<b>").replace("produce", "consume")))
        with self.assertRaises(ValueError):
            ido_lab.compare(records, "a", "b")
        with self.assertRaises(ValueError):
            ido_lab.parse(dump.split(" 8:")[0])

    @unittest.skipUnless(shutil.which("mips-linux-gnu-objdump") and sys.platform == "linux"
                         and Path(ido_lab.compile_c.IDO_CC).is_file(), "requires US IDO container")
    def test_us_idioms(self):
        _, records = ido_lab.measure()
        for (a, b), expected in ido_lab.PAIRS.items():
            with self.subTest(left=a, right=b):
                self.assertEqual(expected, ido_lab.compare(records, a, b))
