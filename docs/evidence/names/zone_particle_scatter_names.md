# Zone scatter callbacks and rising beam presets

[Names and their evidence](README.md)

These US names await review.

[The zone tables](../../../src/game/zones/zone_effect_setup.c)
have two routes to scatter effects. Type 3 subtype 4 chooses a
callback with the word at zone offset 0x18. Type 18 takes its
preset from the low byte of the next word. Its options preserve
the low five bits of the first word with bit 1 inverted.

[The common creation path](../../../src/game/effects/particles/scatter_effect.c)
copies 0x28 bytes to start the scatter state. The rate is
multiplied by area. For a circle this is the square of the
radius times pi. The zone path calls zone_get_area.
The accumulator must exceed one for a sample.

## Scatter zones

The [event handler](../../../src/game/effects/particles/scatter_quads_and_beams.c)
is reached only for event mode 1. The callback index for a
ground quad zone is also its event key. This key is stored
after the scatter state and is distinct from the event key
of the underlying timed effect.

[Ground lookup](../../../src/game/collision/collision_queries_and_triggers.c) writes a
[hit record](../../../include/game_collision.h) starting
at effect offset 0x54. The triangle coordinates begin at 0x58.
The update sets its unavailable byte on a miss or a skipped
test. A successful ground test leaves the byte untouched.
It has no initial value in this function. None of the four
emit callbacks reads the fourth argument.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151A9060` | `zone_dispatch_scatter` | Sets flag 4 before checking the signed callback index. Dispatches indices 0 through 7. |
| `D_8008F984` | `gZoneScatterCallbacks` | Entries 0 to 5 start ground quads. Entry 6 starts the bubble emitter and 7 starts smoke vents. |
| `func_151A90C0` | `zone_create_ground_quad_scatter` | Creates a disabled zone scatter with emit callback zero. The parity of the selector chooses the rates and the payload stores the selector. |
| `func_151A931C` | `scatter_set_enabled_by_key` | Event 0x17 sets emission and 0x18 clears it when the first payload byte equals the event key. |
| `func_151A91AC` | `scatter_emit_ground_quad` | Samples a texture from the three choices, a size from 50 to 100 and an angle. Uses the triangle coordinates after the hit height. |
| `D_8008F9A4` | `gScatterGroundQuadTextures` | The three halfwords 15, 16 and 17 are copied before choosing one modulo three. |
| `func_15012020` | `zone_create_smoke_vent_scatter` | Uses flags 7 and emit callback 3, scatter_effect_emit_smoke_vent. Supplies no extra payload. |

## Rising beams

Creation options 1 and 2 request a visibility check and
a skipped ground test respectively. Bit 4 creates a light
even if scatter allocation fails. Bit 8 forces texture 0x71
in place of a random 0x13 or 0x14. Bit 0x10 clears bit 2 in
the options passed to the beam constructor.

Circle scatters use the supplied position, lower Y and radius.
The two [scene calls](../../../src/game/cutscenes/cutscene_events.c)
use options 5 and preset 1. A zone supplies the owner and
its own area and bounds instead.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15014144` | `zone_create_rising_beam_scatter` | Initialiser 18 starts the emitter with a zone, an indefinite lifetime and group 1. |
| `func_151A9390` | `rising_beam_scatter_create` | Copies a selected preset for emit slot 1 and optionally creates the preset light. It accepts indices below nine. |
| `func_151A9634` | `scatter_emit_rising_beam` | Samples size, two lifetimes, initial alpha and the acceleration for the second phase. Appends eight bytes to the beam. |
| `D_8008F9AC` | `gRisingBeamScatterPresets` | Nine rows of rates, light color, callback set, flicker preset and settings pointer. |

## Beam settings

Read the eight 0x2C-byte arrays and the nine pointers in
[the data unit](../../../src/game/data/game_data_8008F980.c).
The lifetime and alpha ranges are inclusive. The initial
phase uses movement callback 33, second update 35 and expiry 2.
[The expiry routine](../../../src/game/effects/beams/rising_beam_motion.c)
loads the extra acceleration and timer, starts fading and
selects second update 36.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A8DF0` | `gRisingBeamSettings0` | Preset 0. Unit size factors, both lifetimes 50 and alpha 255. |
| `D_800A8E1C` | `gRisingBeamSettings1And2` | Presets 1 and 2 share the settings and the same rates and light fields. |
| `D_800A8E48` | `gRisingBeamSettings3` | Preset 3. First lifetime 10 to 60 and second 50 to 75. |
| `D_800A8E74` | `gRisingBeamSettings4` | Preset 4. First lifetime 10 to 79, fade threshold 16. |
| `D_800A8EA0` | `gRisingBeamSettings5` | Preset 5. Second lifetime 34 to 54, fade threshold 20. |
| `D_800A8ECC` | `gRisingBeamSettings6` | Preset 6. First lifetime 4 to 95 and second 60 to 100. |
| `D_800A8EF8` | `gRisingBeamSettings7` | Preset 7. First lifetime 46 to 120 and second 35 to 60. |
| `D_800A8F24` | `gRisingBeamSettings8` | Preset 8. Second lifetime starts at 49 and the fade multiplier is 17. |
