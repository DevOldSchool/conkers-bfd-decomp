# US call-connected and cross-version source groups

Evidence kind: `structural_analysis`. These three still-raw ranges are complete
working source families recovered from internal calls, owned selections, and
cross-version order. Generic source names derive from retail-ROM offsets and do
not claim historical filenames. All functions remain raw assembly.

The raw assembly index and independent US function CSV agree on all entries and
spans. Every outer endpoint is 16-byte aligned and no conditional branch crosses
it. The beta comparisons support preserved function order; they do not by
themselves establish a boundary.

| Source | US range | Entries | Bytes | Range SHA-1 |
| --- | --- | ---: | ---: | --- |
| `src/game/players/player_movement_and_slopes.c` | `0x4CA60:0x52260` | 5 | 22,528 | `33b9ec9e6a80b2eaba3a742919cd15b892e9ef51` |
| `src/game/levels/path_node_search.c` | `0x85B70:0x86BD0` | 6 | 4,192 | `3756789894a0620771cf7e16a823ab676aaf55f7` |
| `src/game/effects/particles/sparks_and_particle_streams.c` | `0x1A0E40:0x1A3150` | 21 | 8,976 | `8c7f83ce16ad3f545931e115980b1805a9754596` |

## `0x4CA60:0x52260`

Owned word `0x80086018` selects the central 18,000-byte controller
`func_1504CB98`. That controller calls all four other members, directly or
through the closing helper chain: it calls opening `func_1504CA60`,
`func_15051558`, and `func_1505210C`; `func_150511E8` also calls
`func_1505210C`. The five entries therefore form one connected range rather
than a size-based guess. Three members retain beta correlations.

The original object was compiled with a raised `uopt` size limit. At IDO 5.3's
default `-Olimit` of 1000, `uopt` refuses to optimise the 18,000-byte
`func_1504CB98` ("uopt: Warning: func_1504CB98: this procedure not optimized
because it exceeds size threshold; to optimize this procedure, use -Olimit
option"), yet the raw body is optimised code: a 0x1C0-byte frame with only
`$s0` (the argument, `or $s0, $a0, $zero` at `0x4CBB8`) and `$f20`
(`sdc1 $fs0, 0x48($sp)`) callee-saved, constants and addresses held in
registers across blocks (`$a1` = `D_800BE710`, `$t1` = `D_800CC284` from
`0x4CBA4`), and no per-statement reloads of locals. The first typed candidate
(2026-12-17) scored 372,077 built at the default limit and 77,835 with
`-Olimit 2000`, with the reference frame; `func_1504CB98` now matches with it. `src/game/players/player_movement_and_slopes.c` therefore carries a
`CONKER_COMPILE_WITH: -Olimit 2000` directive (approved 2026-12-17); the unit's
other functions are below the default limit and stay byte-identical.

## `0x85B70:0x86BD0`

The opening pair is a direct local relationship:
`func_15085B70` -> `func_15085BE8`. In the remaining group,
`func_15086098` calls `func_15085DA8`, `func_15085DF8`, and
`func_15086364`; the closing function is part of that same local chain. Five
of the six functions correlate strongly and in order with both beta images.
The uncorrelated middle controller accounts for the local links between the
otherwise preserved members.

## `0x1A0E40:0x1A3150`

This range supersedes the narrower raw-only `0x1A2960:0x1A3150` boundary. The
opening four functions form a complete helper family: three wrappers call
`func_151A11CC`. Eight consecutive owned selections at
`0x8008A4CC:0x8008A4F8` and `0x8008CA08:0x8008CA14` cover the following
callback sequence through `func_151A25E0`.

The final family has owned selections for `func_151A2960` at `0x800897A4`
and `func_151A2F0C` at `0x8008F8E0`. `func_151A2A14` and
`func_151A2AD4` call `func_151A2C24`; that function calls the intervening
`func_151A26EC`. It also chooses locally constructed pointers to
`func_151A2B84` and `func_151A2BD0` at `0x1A2C7C:0x1A2C9C`. This backward
call is why the earlier split at `0x1A2960` is not retained.

Twenty of the 21 members correlate with the debug beta, 17 strongly. Nineteen
correlate with ECTS, 16 strongly. The complete pointer and call coverage,
preserved order, exact membership, and existing aligned end establish the
working boundary.
