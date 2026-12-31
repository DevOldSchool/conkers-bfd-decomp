# Debugger pages and formatting routines

[Names and their evidence](README.md)

These US names await review.

In [debugger_0000.c](../../../src/debugger/debugger_0000.c), the loop
at 0x16000B14 uses the same page index in `gDebuggerDrawCallbacks`
and `gDebuggerInputCallbacks`. The two tables have four entries each.
The input callbacks select a page and return the action to the loop.

## Page callbacks

The introductory renderer also sits at the base of the overlay.
The [exception code](../../../src/main/init_71D0.s) uses that same address
as the load destination and in cache operations.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16000000` | `debugger_draw_intro` | The first draw callback sends `gDebuggerButtonPrompt` to the text renderer. |
| `func_16000028` | `debugger_input_intro` | The first input callback goes to the menu and returns 3 if either button in mask 0xC000 was pressed. |
| `func_16000058` | `debugger_draw_menu` | The second draw callback highlights the selected item, chooses a label for the third item from the fault state and displays the build information. |
| `func_16000224` | `debugger_input_menu` | The second input callback wraps the selection among three items. Confirming selects the register page, selects the stack page or returns action 4. |
| `func_16000314` | `debugger_draw_registers` | The third draw callback sends the current thread to the exception and integer register views on subpage 0 or the floating-point view on subpages 1 and 2. |
| `func_16000384` | `debugger_input_registers` | The third input callback cycles among the three register subpages. Button 0x4000 returns to page 1. |
| `func_1600078C` | `debugger_draw_stack` | The last draw callback takes the saved stack pointer from the thread, adds `gDebuggerStackWordOffset` and displays addresses and words under `gDebuggerStackTitle`. |
| `func_16000A5C` | `debugger_input_stack` | The last input callback scrolls by a word on stick Y past ±40 or a direction press, clamps the offset to 0 through 200 and handles return to the menu. |

## Register views

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16000424` | `debugger_draw_exception` | Draws PC, cause, the indexed exception name, status, bad address and thread information from the saved context. |
| `func_16000590` | `debugger_draw_fp_registers` | Reads the floating-point status and the register values, drawing cause names and numbered FP register labels. |
| `func_160006CC` | `debugger_draw_cpu_registers` | Uses the register descriptors to pick saved thread words and draws each beside its label on subpage 0. |

## Framebuffer and text

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16001044` | `debugger_draw_word` | Selects hex digits, signed decimal digits or a floating-point rendering according to the mode. The register and stack views both call it. |
| `func_160012B0` | `debugger_draw_text` | Checks the row bounds and the text pointer, resolves the initial screen position and passes successive bytes to the glyph writer. |
| `func_16001338` | `debugger_set_color` | Packs the high five bits of red, green and blue with a low bit of one into `gDebuggerColor`. |
| `func_160014F0` | `debugger_draw_glyph` | Uses eight bytes per glyph in `gDebuggerGlyphAtlas`. Writes an eight by eight block of 16-bit pixels and returns the destination advanced by eight pixels. |
| `func_1600160C` | `debugger_text_address` | Splits a position into the low five column bits and the row. Converts these to a byte address in the selected framebuffer, allowing for both line spacings. |
| `func_16001678` | `debugger_clear_framebuffer` | Fills words in the selected buffer with 0x00010001, using a height selected by `gDebuggerFrameWidth`. |

## Controller reads

| Was | Name | Evidence |
| --- | --- | --- |
| `func_160016F4` | `debugger_keep_wait_value` | This identity function returns its argument unchanged in both count-based waiting loops. The caller does the timing. |
| `func_16001700` | `debugger_poll_controllers` | Packs and sends the read command if needed, starts the reply transfer and waits on count deadlines. The page loop then unpacks the pad data. |
| `func_16001830` | `debugger_unpack_controllers` | Copies each reply's error bits to `OSContPad.errno` and copies the buttons and stick axes for successful replies. |
| `func_160018BC` | `debugger_pack_controller_read` | Writes one eight-byte PIF command per controller with transmit size 1, receive size 4 and command 1. Appends 0xFE and sets the status word. |
| `func_16001984` | `debugger_si_busy` | Tests the two busy bits of the serial interface status at 0xA4800018 before the DMA routine starts a transfer. See `SI_STATUS_REG` in [the SDK](../../../lib/ultralib/include/PR/rcp.h). |
| `func_160019A8` | `debugger_start_si_dma` | Rejects unaligned buffers and a busy interface. Sets the physical buffer address and starts the transfer through the read or write register with the corresponding 64-byte cache operation. The [registered span](../debugger/debugger_si_span.md) also covers the following empty return. |

## Writing the result

[The debugger code](../../../src/debugger/debugger_1AD0.c) is a separate
copy linked at 0x16000000. The main library and the debugger coexist.
These names follow `debugger_sprintf` to distinguish the debugger entries
from the library functions. The [overlay comparison](../debugger/us_debugger_overlay.md)
identifies five bodies by matching 1,533 words after relocation.
The integer converter has a different prologue.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_16001AD0` | `debugger_memcpy` | Copies the requested number of bytes forward and returns the original destination. The output callback and the two digit builders use it. |
| `func_16001B00` | `debugger_strlen` | Counts bytes before the first zero. The string conversion then limits that count by the precision. |
| `func_16001B8C` | `debugger_append_bytes` | `debugger_sprintf` supplies this output callback. It adds the byte count to the destination returned by the copy routine. |
| `func_16001BB4` | `debugger_format_output` | The `_Printf` body scans literal runs, flags, width, precision and length. It calls the writer for text, padding and digits. The final run includes the terminating zero in the count. |

## Conversions

| Was | Name | Evidence |
| --- | --- | --- |
| `func_160021FC` | `debugger_format_field` | The `_Putfld` switch fetches the appropriate argument and fills a `ConkerPft` descriptor. It selects the integer or float converter for numeric fields. |
| `func_1600288C` | `debugger_format_float` | The `_Ldtob` body handles special values, scales the magnitude with `gDebuggerDecimalScalePowers` and sends significant digits and a decimal exponent to the output builder. |
| `func_16002D2C` | `debugger_unscale_double` | The `_Ldunscale` body extracts the exponent. It sets the characteristic of a normal input to 0x3FF and distinguishes infinity from NaN using all fraction bits. |
| `func_16002DE4` | `debugger_format_decimal` | The `_Genld` body places the decimal point and any exponent and records the zero runs on either side of the digits. |
| `func_160033A8` | `debugger_format_integer` | Selects base 8, 10 or 16 and the digit alphabet. It builds digits from the remainders and copies the resulting run. Its last 600 bytes agree with `_Litob` apart from a call address. |
