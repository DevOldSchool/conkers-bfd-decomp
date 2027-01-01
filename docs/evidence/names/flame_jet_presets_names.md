# Flame jet presets and trail clipping

[Names and their evidence](README.md)

These US names await review.

[The jet constructor and updates](../../../src/game/effects/characterflamethrower.c) copy selectors from a template into the live jet. The [trail dispatch](../../../src/game/effects/trails/trail_effects.c) separately selects the clip and texture update at slot zero of gTrailEffectUpdateCallbacks3.

## Jet callbacks and presets

Template bytes 0x3C through 0x41 feed jet bytes 0x60 through 0x65 in start, hit, end and three sound callback positions. The start sound result occupies the halfword at 0x66 and feeds the move and stop sound paths. Template byte 0x42 supplies the extra point callback at 0x68. The joint index selects an owner matrix and the power callback indexes gFlameJetPowerCallbacks.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A87A0` | `sFlameJetTemplates` | Creation indexes seven templates and copies joint, intensity, delay, callback selectors and preset indices into the jet. |
| `D_8008F89C` | `gFlameJetPointCallbacks` | flame_jet_update_points indexes this table after its move sound and before its hit callback when the selector is not -1. |
| `func_15198D7C` | `flame_jet_point_noop` | The sole entry in gFlameJetPointCallbacks takes the jet and returns without modifying it. |
| `D_800A8710` | `sFlameJetStyles` | flame_jet_emit_beams indexes two style records by flameStyle. |
| `D_800A8728` | `sFlameJetBurstPresets` | flame_jet_emit_trails reads a burst preset selected by the jet. |
| `D_800A8770` | `sFlameJetEmissionPresets` | flame_jet_emit_moving_effects uses emissionPreset to select one of two records. |
| `D_8008F8A0` | `gFlameJetFlockGroups` | flame_jet_hit_flock_creatures walks effect lists 21, 22 and 23 from this three-entry record. |

## Trails and zones

The zone lookup tests IDs 6 through 11 and leaves the array alone on a miss. These are actor IDs, independent of the effect list numbers used for flock hits. The attack selector at 0x35 can trigger a separate callback after clipping. For two points ten units apart and a limit of five, the last segment retains length five. Its texture coordinate uses the updated texture offset plus five times the texture scale. The release path dispatches the stop sound and end callbacks and checks the light pointer.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1519A9A4` | `flamethrower_trail_clip_and_texture` | Tests the trail against a collision ray, limits its extent and accumulates segment lengths for texture coordinates. |
| `D_800A8A9C` | `sFlamethrowerZoneIds` | Jet and trail enable and disable callbacks compare the actor's unique ID with these six bytes to select an entry of gFlamethrowerZones. |

## Texture scrolling

The scroll hook is called after panel selection. Its other three arguments are unused in this build.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15195A84` | `texture_scroll_keep_tile_index` | The two scroll setup paths pass the tile command index, panel, dimensions and doubling flag through this hook. It returns the same index. |
