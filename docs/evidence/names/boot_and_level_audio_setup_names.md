# Boot, voice and level audio setup

[Names and their evidence](README.md)

These US names await review.

[Early startup](../../../src/main/init_1050.c) resets the expansion flag before computing memory limits. The audio setup paths below use a separate convention for pointers to main code, subtracting 0x70000000 from the linked address.

## Boot

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80003920` | `memory_clear_expansion_flag` | After invalidating the caches and before setting memory limits, startup calls this one-store function. It writes zero to gMemoryExpanded. |

## Voice text

See the [transport declaration, setup and both wrappers](../../../src/main/init_12560.c). The callback address denotes code. It adds no storage to the transport.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800427A0` | `gVoiceTextTransport` | voice_init passes this four-word transport alongside its buffer and capacity. voice_queue_text and voice_read_text pass the same object for writing and reading. |
| `D_800427B0` | `gVoiceTextBuffer` | Immediately after the four transport words, this address is the storage argument paired with capacity 0x40. |
| `D_10012560` | `voice_queue_text_runtime` | The callback installed by voice_init points to the entry for voice_queue_text at 0x80012560, taking three arguments including text and length. |

## Level audio

[The early call](../../../src/game/audio/music_init.c) uses music_after_beat_queues_noop_runtime at 0x100085A4. The empty body in [init_8180.c](../../../src/main/init_8180.c) gives no further semantics for the three numbers. [The level sound path](../../../src/main/init_EB00.c) similarly identifies the one argument to the empty sound hook.

[actor_script_fade_music_pair](../../../src/game/actors/actor_script_commands.c) sees music_fade_pair_runtime at 0x1000CBA8 with a u8 argument. [The main definition](../../../src/main/init_B1B0.c) takes s32. Both declarations retain their observed widths.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80011E88` | `sound_level_mode_noop` | sound_init_level forwards the level mode unchanged to this empty hook. |
| `func_800085A4` | `music_after_beat_queues_noop` | The music initializer calls this empty three-argument hook with 0, 6, 1 after setting up beat queues. It appears beside the channel notification wrapper. |
| `func_8000CBA8` | `music_fade_pair` | For each nonempty music player record in slots zero and one, writes the supplied gain to tuneTarget and sets tuneStep to 0x500. The actor script supplies one byte. |
