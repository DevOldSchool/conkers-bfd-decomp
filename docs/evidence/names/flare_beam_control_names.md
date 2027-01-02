# Flare beam visibility, events and depth samples

[Names and their evidence](README.md)

These US names await review.

The [flare beam unit](../../../src/game/effects/beams/flare_beams.c)
uses a signed visibility selector at 0x169. Minus one
bypasses the test. When the test succeeds, bit 1 of the
beam flags must also be set before the start is projected.
The event and release callbacks use a separate byte at 0x168.
The beam constructor sets its own callback set to 3.

## Visibility and events

[The effect command handler](../../../src/game/events/event_effect.c)
sends 0x53 and 0x54 for subcommands 2 and 3 of 0x32.
[The canyon path](../../../src/game/effects/lighting/canyon_lights.c)
instead uses the two-type list to remove matching effects
with event 0x22.

The vertex routine stores a sample position per view.
With flags 0x2000 and 0x10 the depth pass reads a
halfword there, using 0x7FFF outside the screen. The
vertex routine decodes this packed depth and adjusts
per-view alpha. A linked flare node receives the product
of the beam's alpha bytes shifted right by eight.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008A074` | `gFlareBeamEventTypes` | The two IDs 28 and 86 passed to effect_send_event with a one-byte selector. These are two of the four beam types. |
| `func_15141818` | `flare_beam_hide_in_all_views` | Visibility slot 2 always returns zero. Event 0x25 installs it for a matching selector. Event 0x24 restores the bypass value. |
| `func_150FADC8` | `flare_beam_switch_event` | Flare event slot 17. Events 0x53 and 0x54 set and clear the bit that gates projection. |
| `func_150F6478` | `flare_beam_release_noop` | Empty step shared by the two release wrappers in slot 16. |
| `func_150F6484` | `flare_beam_set_16_free_later` | Calls the empty step and forwards the beam to flare_beam_free_later. |
| `func_150F64B0` | `flare_beam_set_16_free` | The immediate version of the same release. |

## Color stages

Command 0x1F with subcommand 5 sends the value byte
through beam event 0x36. [All three handlers](../../../src/game/effects/beams/flare_beam_stages.c)
ignore other events. The stage names describe when each
slot first enables its beam. They make no assumption
about a particular level.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150D7420` | `flare_beam_first_stage_event` | Slot 12. Red for values 1 and 2, green for 3. Other values hide the beam. |
| `func_150D74DC` | `flare_beam_second_stage_event` | Slot 13. Red only for 2, green for 3. Other values hide it. |
| `func_150D758C` | `flare_beam_third_stage_event` | Slot 14. Green for 3. All other values hide it. |

## Unused colors

Compare the [unread data inventory](../data-layout/game_unread_data.md)
and the [separate copy](../../../src/game/data/game_data_800A6470.c).
Each row has four 255 values and a zero. Neither copy
has been assigned a new use.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A51D0` | `gFlareBeamUnusedColors` | The flare unit's 40-byte copy of gBeamDefaultColors immediately before the first float literal. |
| `D_800A6470` | `gBeamUnusedColorCopy` | A separate 40-byte copy with the same four rows. The data-only unit has no known reader. |
