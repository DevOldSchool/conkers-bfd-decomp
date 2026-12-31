# GAME calls into spatial audio

[Names and their evidence](README.md)

These US names await review.

GAME and main link separately. A MIPS `jal` takes the upper four bits
of the destination from the caller's PC. A call assembled in GAME at
0x15xxxxxx therefore uses 0x1000F91C for the function main places at
0x8000F91C. The same rule gives 0x10011BB8 for 0x80011BB8. The low 28
bits of each of the nine call sites select those entries. Both symbols
are already in [the main map](../../../config/symbols/us.txt).

The declarations agree with the two definitions. The position calls
pass a handle, volume, pitch, two control values, three coordinates and
the near and far distances. For example, the [flamethrower sound
callbacks](../../../src/game/effects/characterflamethrower.c) call the
first entry at 0x15198D28 and 0x1519C054. The [start of the game
frame](../../../src/game/system/game_main_loop.c) calls the second at 0x150190F0.

## Sound sources and listeners

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1000F91C` | `sound_update_position` | The [body](../../../src/main/init_EB00.c) at 0x8000F91C derives volume and pan from the position and distance limits, then sets parameters on the supplied sound handle. |
| `func_10011BB8` | `sound_update_listeners` | The [body](../../../src/main/init_EB00.c) at 0x80011BB8 updates `gSoundListeners` for the active views from camera and player positions. |
