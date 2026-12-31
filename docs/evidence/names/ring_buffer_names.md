# Ring buffer byte operations

[Names and their evidence](README.md)

These US names await review.

[The ring buffer routines](../../../src/game/ui/hud_layouts_and_ring_buffer.c) keep the storage address, byte capacity, read position and write position at offsets 0, 4, 8 and 12. The two positions start equal. A write that would catch the reader is rejected.

## Byte transfers

ring_buffer_write rounds the byte length up to a multiple of four and stores the padded length followed by that many bytes. ring_buffer_read returns the stored length even when it only copies a prefix. The helpers advance in bytes and can wrap during either transfer.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15043A20` | `ring_buffer_write_bytes` | Copies from the source to storage plus position, wraps at capacity and returns the new position. |
| `func_15043AC8` | `ring_buffer_read_bytes` | Copies in the opposite direction. The record reader uses it first for the length and then for the payload. |
| `func_15043B70` | `ring_buffer_skip_bytes` | Advances without copying. A short destination skips the unread part of the record after writing a terminator. |
