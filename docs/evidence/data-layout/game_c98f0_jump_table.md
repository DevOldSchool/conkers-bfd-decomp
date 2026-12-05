# US callback switch tables

func_1509C440 and func_1509C7C8 each own one six-entry switch table. The full
game_C98F0.o has twelve R_MIPS_32 targets at rodata offset 0: func_1509C440's
table (jtbl_8009E440_game, 24 bytes) followed by func_1509C7C8's (24 bytes).
Resolving them at source text base 0x1509C440 reproduces all twelve
checksum-validated ROM words at 0x8009E440..0x8009E46F
(0x1509C478 0x1509C680 0x1509C5D0 0x1509C538 0x1509C73C 0x1509C7A8, then
0x1509C7F0 0x1509C840 0x1509C874 0x1509C8A8 0x1509C8BC 0x1509C8C8).
The preceding word (0x8009E43C) belongs to an earlier object; following ROM
bytes are nonzero.

Approved INFO placement starts at 0x8009E440, consumes only this object's
rodata and asserts the 0x30-byte payload; scripts/trim_game_rodata.py drops
the assembler's zero alignment tail.
