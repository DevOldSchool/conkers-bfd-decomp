# Light presets and owner callbacks

[Names and their evidence](README.md)

These US names await review.

The [light effects unit](../../../src/game/effects/light.c)
holds the arrays in preset order. Match their reads in the
constructors to the copied payloads and to the corresponding
range and color updates. The arrays describe inputs to the
updates. They are independent of the range stored on the
original point light.

## Tracking and swinging

The placed object constructor stores a phase, swing parameters
and object pointer. Its update stops if the object is disabled.
It leaves the initial position alone. Another update uses
the local point at 0x800A66B4 to follow a moving object.

[The moving light emitter](../../../src/game/effects/lighting/moving_ground_light_emitter.c)
interpolates between start endpoints with one random fraction
and between end endpoints with another. A random bit chooses
direction. The stored planar second component maps to world Z.
The initial lifetime is length divided by speed. The ground
search uses the two height values as upper and lower bounds.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A66B4` | `gPlacedLightOffset` | Local point transformed by light_effect_follow_placed_object. Its Y is -415. |
| `D_800A6964` | `gLightSwingCenters` | The first float for each of 14 range swings. Both object and joint constructors use index 6. |
| `D_800A699C` | `gLightSwingAmplitudes` | Multiplied by the sine of the phase and added to the range center. |
| `D_800A69D4` | `gLightSwingSpeeds` | Phase increments per time step. |
| `D_800A6A0C` | `gSwingLightJointOffset` | The swing constructor passes this offset with joint 1. |
| `func_15163A60` | `light_effect_create_green_swing_for_object` | Starts a green light at a placed object and keeps its pointer for the disabled test. Returns null when the lookup fails. |
| `func_150EAE24` | `light_effect_move_over_ground` | Update 19 moves on X and Z, uses the hit height or the starting height and stops at a nonpositive remaining lifetime. |

## Fire and flicker

[Character fire](../../../src/game/effects/fire/character_fire.c)
uses the same tables as the ordinary flicker constructors.
It sets duration 5 and initial range zero. The other two
constructors use duration 10 and initial range 127. All choose
a target below the pivot on three out of four selector values
and above it on the remaining one.

The [actor update](../../../src/game/effects/lighting/actor_light_flicker.c)
skips the eight-byte owner before the flicker state. The
[unlink routine](../../../src/game/effects/fire/character_fire_light_unlink.c) uses the
pointer immediately after that state. Both free paths assume
the parent is present.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A6760` | `gLightFlickerLows` | Start of the first target interval for each of 24 presets. |
| `D_800A67C0` | `gLightFlickerPivots` | The shared endpoint of the two target intervals. Stored first in the flicker payload. |
| `D_800A6820` | `gLightFlickerHighs` | Far endpoint of the second target interval. |
| `func_1519021C` | `character_fire_create_light` | Stores the actor, key, flicker values and parent pointer. Uses update 18 and callback set 37. |
| `func_15190454` | `character_fire_unlink_light` | Zeroes the parent word at 0x84, the light pointer in the character fire packet. |
| `func_15190464` | `character_fire_light_free_later` | Callback 37 clears the link before passing the light to light_effect_free_later. |
| `func_15190490` | `character_fire_light_free` | The immediate counterpart clears the same link before light_effect_free. |

## Spark sounds and color

The color update shares a layout with the ambient pulse.
The three base values and three amplitudes occupy the first
six floats. The last two hold the angle and angular step.
The point light update converts each component to a byte.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A66C0` | `gSparkLightPeakRanges` | Nine range presets. Each initializes both peak and current value for the spark update. |
| `D_800A66E4` | `gSparkSoundIds` | Ten sound IDs, 1099 through 1108. spark_play_sound selects one by remainder modulo ten. |
| `D_800A670C` | `gLightPulseBaseColors` | Three RGB triplets. The update adds the sine-scaled amplitude to each component. |
| `D_800A6730` | `gLightPulseAmplitudes` | The second RGB triplet in the pulse payload. |
| `D_800A6754` | `gLightPulseSpeeds` | Multiplied by the frame step and added to the pulse angle. |

## Cycles

The five rows use four phases in order, low, rising,
high and falling. At the exact period the update still uses
the final ramp. The loop subtracts a period only while the
time is strictly greater. The optional phase callback runs
on a change of phase.
The copy in light_effect_create_cycle reads 0x30 bytes from a
local whose declared size is 0x2C. The four trailing bytes are
outside that declaration. The object ID is a separate byte at
payload offset 0x30. Keep the original copy and do not assign
meaning to its extra bytes.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A6880` | `gLightCycleHighRanges` | Range in phase 2 and the upper endpoint of both ramps. |
| `D_800A6894` | `gLightCycleLowRanges` | Range in phase 0 and the lower endpoint of both ramps. |
| `D_800A68A8` | `gLightCycleStartTimes` | The initial time determines the phase at creation. The last two start at 31 and 46.5. |
| `D_800A68BC` | `gLightCycleLowDurations` | First time boundary. Ends the low phase. |
| `D_800A68D0` | `gLightCycleRampDurations` | Used twice in the period. Its reciprocal gives the slope factor for both ramps. |
| `D_800A68E4` | `gLightCycleHighDurations` | Added after the first ramp. Zero in the last four presets. |

## Flash bursts

The flash update first publishes the old range to the point
light, then applies the fractional decay once per frame tick.
After the loop one delay loses the frame step. The burst delay
runs only with no pending flashes. A disabled light with value 1
skips both the range write and the timer updates.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A68F8` | `gLightFlashDecay` | Fraction of current range subtracted at the start of every iteration. |
| `D_800A6904` | `gLightBurstDelays` | Base time between bursts. |
| `D_800A6910` | `gLightBurstDelayRanges` | Multiplied by a random fraction before adding the base burst delay. |
| `D_800A691C` | `gLightBurstCounts` | Minimum number of flashes scheduled per burst. |
| `D_800A6928` | `gLightBurstCountRanges` | Inclusive additional count. The last two presets can schedule one through five flashes. |
| `D_800A6934` | `gLightFlashDelays` | Base time until the next flash within a burst. |
| `D_800A6940` | `gLightFlashDelayRanges` | Random interval added to the base flash delay. |
| `D_800A694C` | `gLightFlashBaseRanges` | Range set on a flash before adding the random amount. |
| `D_800A6958` | `gLightFlashRangeSpans` | Multiplied by a random fraction and added to the base range. |

## Zone lights and the spark model

The [zone light table](../../../src/game/zones/zone_lights_and_ground_sprites.c)
passes the table index as the second argument. The constructors
subtract the first slot of each group. The cycle rising and
falling callbacks set and clear bit 0 of the placed object word
and send beam events 0x24 and 0x25 even if lookup failed.

The [spark model](../../../src/game/effects/lighting/spark_light_model.c) uses model
index 33 and writes an identity into each of two matrices.
[Its callbacks](../../../src/game/effects/lighting/spark_alpha_and_model_identity.c) also use the
identity and fetch alpha from the linked light. The fixed leaf
point is for visibility. The model packet starts at the origin.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80095B60` | `gZoneLightCyclePresets` | Calls the four cycle presets at phases offset by a quarter period. |
| `D_80095B64` | `gZoneLightCycleCallbackSets` | Sets 23 to 26. The beam event subtracts 21 from this byte. |
| `D_80095B68` | `gZoneLightCycleObjectIds` | The byte copied after each cycle. Both phase callbacks pass it to placed_object_find_by_id. |
| `D_80095B6C` | `gZoneLightOwnedCallbackSets` | Sets 27 to 30. The light is freed on destruction and has no update. |
| `D_80095B70` | `gZoneSwingingLampPresets` | A packed word read as four bytes for slots 51 to 54. |
| `D_80095B74` | `gZoneLightFadePresets` | A packed halfword for slots 56 and 57. |
| `func_15009A38` | `zone_light_start_owned_without_update` | Slots 69 to 72 give the effect ownership of the light with flag 2 and set update to -1. |
| `func_15009EC8` | `zone_light_start_without_update_32` | Slot 39 calls light_effect_create_without_update with callback set 32 and flags zero. |
| `D_80096550` | `gSparkModelLeafPoint` | The model spawned from the light looks up a fixed visibility leaf by the X and Z components. |
| `func_150121C0` | `spark_light_create_model` | Zone light 16 creates sparks with preset 2 then this model. Stores the light effect after the model. |
| `func_150C7670` | `spark_model_alpha_from_light` | Second update table, slot 6. Reads the saved pointer and scales the light range by 2.2970002. |
| `func_150C773C` | `model_effect_set_identity_matrix` | Matrix slot 3. Copies the identity to the destination matrix and returns one. |
