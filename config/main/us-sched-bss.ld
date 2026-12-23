/* Storage of the scheduler unit, backed by the existing main BSS allocation.
 * See docs/evidence/boundaries/main/main_unassigned_code_owners.md. INFO prevents duplicate allocation.
 */
SECTIONS
{
    __main_sched_saved_dot = ABSOLUTE(.);
    .main_sched_bss 0x8003B260 (INFO) : SUBALIGN(16)
    {
        *init_50A0.o(.bss)
    }
    . = __main_sched_saved_dot;
}
ASSERT(SIZEOF(.main_sched_bss) == 0x9D0,
       "Scheduler private BSS extent changed")
