/* Queue table evidence: docs/evidence/data-layout/main_init_2e50_integration_proposal.json.
 * The selector pool at ROM 0x2C410 contains five runtime-aliased switch pointers,
 * nine float literals and eight padding bytes (64 bytes total). Keep both pools
 * as non-allocated INFO so original raw data supplies ROM bytes without shifting
 * BSS. Scheduler table evidence:
 * docs/evidence/data-layout/main_init_49e0_switch_table.md (32 bytes at 0x2C0A0).
 * verify_main_rodata.py checks every linked byte, including padding, against
 * the checksum-validated US ROM.
 * The last two entries are the data of two maintained assembly objects (the
 * inflate tables of init_6240.s, and the interrupt table, font and messages
 * of init_71D0.s): docs/evidence/boundaries/main/main_maintained_assembly.md.
 */
SECTIONS
{
    __main_rodata_saved_dot = ABSOLUTE(.);
    .main_rodata_init_2e50 0x8002C080 (INFO) : SUBALIGN(4)
    {
        *init_2E50.o(.rodata)
    }
    .main_rodata_init_49e0 0x8002C0A0 (INFO) : SUBALIGN(4)
    {
        *init_49E0.o(.rodata)
    }
    .main_rodata_init_11fa0 0x8002C410 (INFO) : SUBALIGN(4)
    {
        *init_11FA0.o(.rodata)
    }
    .main_rodata_asm_6240 0x8002C0C0 (INFO) : SUBALIGN(4)
    {
        *6240.o(.rodata)
    }
    .main_rodata_asm_71d0 0x8002AC70 (INFO) : SUBALIGN(4)
    {
        *71D0.o(.data)
    }
    . = __main_rodata_saved_dot;
}
ASSERT(SIZEOF(.main_rodata_asm_6240) == 0xF0,
       "main inflate tables extent changed")
ASSERT(SIZEOF(.main_rodata_asm_71d0) == 0x1D0,
       "main exception data extent changed")
ASSERT(SIZEOF(.main_rodata_init_2e50) == 0 || SIZEOF(.main_rodata_init_2e50) == 0x20,
       "main queue-thread switch table extent changed")
ASSERT(SIZEOF(.main_rodata_init_11fa0) == 0 || SIZEOF(.main_rodata_init_11fa0) == 0x40,
       "main selector switch table and literal pool extent changed")
ASSERT(SIZEOF(.main_rodata_init_49e0) == 0 || SIZEOF(.main_rodata_init_49e0) == 0x20,
       "main scheduler switch table extent changed")
