# Pending actor action table

`func_150636F0` matches its full 716-byte US span. Raw address relocations identify the table at `0x800996D8`: 46 targets for actions 0x14–0x41. All 184 relocated bytes independently match the checksum-validated US ROM.

The compiler emits a 192-byte section with eight zero alignment bytes. The informational linker mapping consumes only `game_90840.o(.rodata)`, asserts this extent, and exposes the payload size to the existing ROM verifier. Before placement, the image grew by 192 bytes and only the table-address instructions differed. No compiler, assembly, shared types or verification rules changed.

The unit's `.rodata` is now split: `func_15064B94` appends a 0x98-byte literal pool at 0x800997E8. The table keeps object offset 0 and its runtime address; see the [literal sub-pool record](game_rodata_literal_sub_pools.md).

Round-33 `func_150642AC` inserts its own 12-entry switch table (0x800997A0) and six literals (0x800997D0) between the action table and that pool; the pool moves to object offset 0x100 at the same runtime address. See the sub-pool record.

`func_15065A5C` appends its 66-entry action switch table (0x80099880) and 31 literals (0x80099988) after that pool, at object offsets 0x198 and 0x2A0. See the sub-pool record.

Since 2026-12-24 the unit has one whole `.rodata` placement at `0x800996A0` (0x364 bytes: four tables, this action
table at object offset 0x38 and still at `0x800996D8`, the four `func_15063FA0` literals at `0x80099790`, and the
later tables and pools); see [literal sub-pools](game_rodata_literal_sub_pools.md). Section sizes and offsets given
above are those of the layouts at the time each paragraph was written.
