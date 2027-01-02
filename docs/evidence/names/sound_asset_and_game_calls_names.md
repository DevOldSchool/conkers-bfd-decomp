# Audio calls into GAME

[Names and their evidence](README.md)

These US names await review.

Each call below executes in main. The target's low 28 bits match
the [GAME entry](../../../config/symbols/game-us.txt) at the same
offset. The high four bits come from the caller's PC, giving the
0x85 addresses in the [main map](../../../config/symbols/us.txt).

[Voice playback](../../../src/main/init_12560.c) passes the ring at
0x800427A0 to all three text operations. Its first word points to
0x800427B0, followed by the capacity of 64 bytes and then the read
and write positions. The [GAME routines](../../../src/game/ui/hud_layouts_and_ring_buffer.c)
prefix each message with its rounded length and advance those two
positions independently.

## Voice text

| Was | Name | Evidence |
| --- | --- | --- |
| `func_85043A00` | `ring_buffer_init` | The call at 0x800125A8 supplies the state, storage address and byte capacity. The GAME entry at 0x15043A00 stores them and clears both positions. |
| `func_85043BB8` | `ring_buffer_write` | The callback passes its text and length at 0x80012570 to 0x15043BB8. The writer reserves space for the length and payload before moving the write position. |
| `func_85043CA4` | `ring_buffer_read` | The call at 0x80012700 supplies the destination and capacity to 0x15043CA4. Even when the destination is short, the reader consumes the entire record. |

## ROM paths

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8502B020` | `asset_find_rom_address` | [Audio initialization](../../../src/main/init_8180.c) passes two-component paths for the wave, bank and sequence data. Voice playback uses the same [lookup](../../../src/game/system/asset_directory.c) at 0x1502B020 with a size destination. |
| `func_8502B8E0` | `asset_load_path_into` | The call at 0x80008280 passes the bank buffer and size followed by the two path components. The [loader](../../../src/game/system/asset_directory.c) at 0x1502B8E0 walks the path and reads the result into that buffer. |

## Game state and geometry

| Was | Name | Evidence |
| --- | --- | --- |
| `func_850A29C8` | `zone_test_actor_by_index` | [Harbour music](../../../src/main/init_B1B0.c) calls 0x150A29C8 with zero and 0x4041. The [test](../../../src/game/zones/zone_triggers.c) takes the actor index from the first argument and masks the second argument to zone 0x41. |
| `func_8507E7E4` | `actor_set_timed_expression` | The [beat update](../../../src/main/init_B1B0.c) requests expression 0x44 for the first actor. The [setter](../../../src/game/actors/actor_expressions.c) at 0x1507E7E4 takes the actor, expression, priority, timer and morph duration. |
| `func_85049148` | `vector_scale` | [Path attenuation](../../../src/main/init_A420.c) at 0x8000AF34 supplies the same vector for input and output. The [scale operation](../../../src/game/math/vector_math.c) at 0x15049148 multiplies all three components. |
| `func_85083E0C` | `spawn_find_index_by_id` | [Dynamic sound setup](../../../src/main/init_EB00.c) passes the low byte of x to the [spawn lookup](../../../src/game/actors/actor_spawning_and_shots.c) at 0x15083E0C and narrows its return to a halfword. |
