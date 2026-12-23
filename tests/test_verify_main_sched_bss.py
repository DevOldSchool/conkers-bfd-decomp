from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import verify_main_sched_bss as scheduler
import verify_main_vi_bss as shared

NAME, VRAM, SIZE, TEXT_VRAM, TEXT_ROM, TEXT_SIZE = scheduler.SCHEDULER
CODE = bytes(i * 7 & 0xFF for i in range(TEXT_SIZE))


def image(*, name=NAME, flags=1, address=VRAM, size=SIZE, main_address=TEXT_VRAM,
          bss_size=shared.BSS_SIZE, fill=0):
    names = b"\0.shstrtab\0" + name.encode() + b"\0.main_bss\0.main\0"
    storage = 52 + len(names)
    code = storage + SIZE
    def index(text):
        return names.index(text.encode() + b"\0")
    sections = [(0,) * 10, (1, 3, 0, 0, 52, len(names), 0, 0, 1, 0),
                (index(name), 1, flags, address, storage, size, 0, 0, 16, 0),
                (index(".main_bss"), 8, 3, shared.BSS_VRAM, 0, bss_size, 0, 0, 16, 0),
                (index(".main"), 1, 7, main_address, code, TEXT_SIZE, 0, 0, 16, 0)]
    header = struct.pack(">16sHHIIIIIHHHHHH", b"\x7fELF\x01\x02\x01" + bytes(9),
                         2, 8, 1, 0, 0, code + len(CODE), 0, 52, 0, 0, 40, len(sections), 1)
    return (header + names + bytes([fill]) + bytes(SIZE - 1) + CODE
            + b"".join(struct.pack(">10I", *s) for s in sections))


class SchedulerBssTests(unittest.TestCase):
    def test_mapping_inside_the_original_bss_returns_the_unit_code(self):
        self.assertEqual(shared.linked_text(image(), scheduler.SCHEDULER), CODE)
        self.assertLessEqual(VRAM + SIZE, shared.BSS_VRAM + shared.BSS_SIZE)

    def test_wrong_mapping_is_rejected(self):
        for kwargs in ({"flags": 3}, {"address": VRAM + 16}, {"size": SIZE + 16}, {"fill": 1},
                       {"name": ".main_sched_other"}, {"name": ".main_vi_bss"},
                       {"bss_size": shared.BSS_SIZE + SIZE}, {"main_address": TEXT_VRAM + 4}):
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):
                shared.linked_text(image(**kwargs), scheduler.SCHEDULER)

    def test_the_vi_mapping_does_not_accept_the_scheduler_image(self):
        with self.assertRaises(ValueError):
            shared.linked_text(image())

    def test_all_code_bytes_are_compared_with_the_rom(self):
        rom = bytes(TEXT_ROM) + CODE
        shared.verify_bytes(CODE, rom, scheduler.SCHEDULER)
        for at in (0, 0x50C0 - TEXT_ROM, len(CODE) - 1):
            changed = bytearray(CODE); changed[at] ^= 1
            with self.subTest(at=at), self.assertRaisesRegex(ValueError, "differ"):
                shared.verify_bytes(bytes(changed), rom, scheduler.SCHEDULER)
        with self.assertRaises(ValueError):
            shared.verify_bytes(CODE[:-4], rom, scheduler.SCHEDULER)


if __name__ == "__main__":
    unittest.main()
