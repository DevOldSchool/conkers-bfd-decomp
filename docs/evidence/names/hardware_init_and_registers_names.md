# Hardware initialization and reset handling

[Names and their evidence](README.md)

These US names await review.

The [US initializer](../../../src/main/init_38E0.c) retains an address
and a value for one halfword write. The
[comparison with two earlier builds](../boundaries/main/main_boundary_beta_comparison.md)
identifies the pair of routines by their operations, call sites and neighbors.
The signatures and the device itself have no established names here. The
short US stub performs no hardware detection.

## Startup hardware pair

| Was | Name | Evidence |
| --- | --- | --- |
| `func_800038E0` | `hardware_init_register` | This stores a register address and a halfword, then writes the same value to the volatile register. The earlier builds call the corresponding routine during startup. |
| `D_80038070` | `gHardwareInitRegister` | The pointer assigned here and the destination of the store both have the value 0xBC000C02. |
| `D_80038074` | `gHardwareInitValue` | The halfword is 0x4040, the value of the store to the register. |
| `func_8000390C` | `hardware_probe_stub` | The zero return and the position 44 bytes into the pair agree with the earlier probes. Their callers tested the result. The US routine only returns zero. |

## Lockup detection

These names use the [earlier builds](../../beta-evidence.md) to
identify fields that US still initializes. The corresponding
scheduler paths are absent in US.

In ECTS the level loop writes a byte and a halfword at 0x8006D33C
and 0x8006D340. On receiving a message the scheduler counts down
unless paused. A negative result selects the diagnostic
`CPU LOCKUP (PC RA)` at 0x80084AF0. In the debug build the pair
moves to 0x8005FA4C and 0x8005FA50, and the text to 0x80076D50.
The reset value is 800 in both. ECTS also uses 800 on leaving
the level loop, where the debug build and US write 3500.

ECTS registers [OS_EVENT_PRENMI](../../../lib/ultralib/include/PR/os_message.h)
as message 5 on the scheduler queue at 0x15015360. Its dispatch
table at 0x80084B04 sends case 5 to 0x1508A4F0. The halfword
sent on to clients contains 4. The debug build registers the event
at 0x15017278 and sends the same notice at 0x1508E8C8 and 0x1508E8E8.
In US the [reset thread](../../../src/main/init_50A0.c) has a
separate queue for event 14. [Game message 4](../../../src/game/system/game_main_loop.c)
still waits for EEPROM writes before stopping.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AC60` | `gSchedulerLockupCountdownPaused` | [game_run_level](../../../src/game/system/game_main_loop.c) sets this byte on leaving the message loop. `game_update_message` clears it after receiving a message. In ECTS the same two writes go to 0x8006D33C. The test at 0x1508A1C8 skips the decrement when it is set. |
| `D_8002AC64` | `gSchedulerLockupCountdown` | The signed halfword starts at 800. The US stores at 0x15018750 and 0x150187D4 set 3500 and 800. The debug build makes the same stores at 0x15018444 and 0x150184C8. Its scheduler checks the result at 0x1508E33C and reloads 800 before reporting a lockup. |

## Reset notification

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8003A5C8` | `gSchedulerPreNmiMessage` | [scheduler_thread](../../../src/main/init_49E0.c) initializes the halfword to 4 after setting up the retrace message. In ECTS the second halfword is at 0x800B9E48. Scheduler case 5 passes its address to `osSendMesg` at 0x1508A508 and 0x1508A528, first for each client and then for the game. |

## Absolute device addresses

These KSEG1 values stay as absolute operands. Entering them in the
main symbol file introduces relocations in the reference disassembly
of SDK code that uses ordinary immediates. To check each address, apply
`PHYS_TO_K1` from `PR/R4300.h` to the physical register in `PR/rcp.h`.

[Interrupt dispatch](../../../src/main/init_71D0.s) and the
[page transfer](../../../src/main/init_5AB0.s) use absolute addresses.
The serial transfers in the [debugger](../../../src/debugger/debugger_0000.c)
use the addresses directly.

| Address | SDK register and use |
| --- | --- |
| `0xA4040010` | `SP_STATUS_REG` is read to check signal processor status and written to clear the interrupt. |
| `0xA4300000` | `MI_MODE_REG` receives the display processor interrupt clear mask. |
| `0xA4300008` | `MI_INTR_REG` identifies the pending RCP interrupt sources. |
| `0xA430000C` | `MI_INTR_MASK_REG` is read during interrupt handling and written from the thread's mask on dispatch. |
| `0xA4400010` | The video interrupt handler acknowledges the interrupt by writing to `VI_CURRENT_REG`. |
| `0xA450000C` | The audio interrupt handler writes `AI_STATUS_REG`. |
| `0xA4600000` | The page loader writes the transfer's physical destination address to `PI_DRAM_ADDR_REG`. |
| `0xA4600010` | `PI_STATUS_REG` is read for the transfer state and written to clear the interrupt. |
| `0xA4800000` | The debugger converts the buffer address to a physical address for `SI_DRAM_ADDR_REG`. |
| `0xA4800004` | Writing the PIF RAM address to `SI_PIF_ADDR_RD64B_REG` requests a 64-byte transfer into RDRAM. |
| `0xA4800010` | Writing the PIF RAM address to `SI_PIF_ADDR_WR64B_REG` requests the opposite transfer. |
| `0xA4800018` | The debugger reads `SI_STATUS_REG` to test the busy flags. The interrupt handler writes zero to acknowledge the interrupt. |
