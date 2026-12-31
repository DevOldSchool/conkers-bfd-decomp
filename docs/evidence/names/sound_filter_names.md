# Sound filter and effects routing

[Names and their evidence](README.md)

These US names await review.

[The filter update](../../../src/main/init_11FA0.c) copies two
[pairs of floats](../data-layout/main_unit_data.md#init_11fa0-selector-pairs).
It chooses a mode from the ordinary request and the camera and scene
flags. A cutscene selection takes priority over an actor selection.
Mode 6 requests the default path. The update clears the ordinary
request at the end.

[The sequence wrappers](../../../src/main/init_8180.c) select a
player by index. [The US library mapping](../libraries/libultrare_us_continued_reconstruction.md)
places the [two-float mix entry](../../../lib/libultrare/src/libultrare/audio/n_cspsetfxmix.c)
at 0x17DF0. Its event stores the fields `major` and `mega`.
The filter sends the scaled level and 1.0 to all three players.
It sends changed gain and frequency values to the first two players
with a matching bus index and section zero.

## Sequence filters

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80008BC0` | `sequence_set_effect_mix` | Selects a sequence player and forwards both floats to the global effect mix routine at 0x80017DF0. |
| `D_8002BA10` | `gSoundFilterDefaultGains` | Copies of the two zeros seed the gain values before the selector switch. |
| `D_8002BA18` | `gSoundFilterDefaultFrequencies` | Both frequencies start at 11025 before per-mode overrides. |
| `D_8004277C` | `gSoundFilterReleaseMode` | Mode 4 persists while the second frequency moves back toward 11000. The default branch clears the mode once the result reaches 9000. |
| `D_80042780` | `gSoundFilterFrequencies` | Two last frequencies, compared and stored around the parameter 9 calls. |
| `D_80042784` | `gSoundFilterSecondFrequency` | Alias of element 1 used by mode 4 and the release interpolation. |
| `D_80042788` | `gSoundFilterGains` | Two last gains, compared and stored around the parameter 8 calls. |
| `D_80042790` | `gSoundFilterMixLevel` | The last level before division by 127. Mode 3 moves this value eight percent toward 52 at each update. |
| `D_80042794` | `gSoundFilterMegaMix` | Cached second argument of the sequence mix pair, compared with and set to 1.0. |
| `D_80042798` | `gSoundFilterTime` | Accumulates the frame time step and drives frequency oscillations for selectors 1 through 3. |

## Sound player routing

[The start routine](../../../src/main/init_EB00.c) passes the
adjusted mix and selected bus as arguments six and seven of
[`sndp_play_sound`](../../../lib/libultrare/src/libultrare/audio/n_sndplayer.c).
The high bit of the mix survives saturation. [Lift Tunnel setup](../../../src/game/levels/level_init_lift_tunnel.c)
sets the offset to 16. [The zone reader](../../../src/game/zones/zone_triggers.c)
can set it from a zone word. The bus is restored to 1 at the end of
the mode 4 release or when replacing a cutscene selection of 3.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80041FD8` | `gSoundFxMixOffset` | Added to the low seven bits of the effect mix at sound start, with saturation at 127. |
| `D_80041FD9` | `gSoundFxBus` | The default bus passed to sound_start. Reset selects bus 1. Selectors 3, 4 and 5 choose bus 0. |
