# Camera shake effects, envelopes and event 27

[Names and their evidence](README.md)

These US names await review.

[Camera shake effects](../../../src/game/camera/camera_shake_effect.c)
allocate effect class 0x39 with a 0x68-byte prefix. The
0x38-byte descriptor starts at 0x10. It carries the view, two
callback indices and four vectors. Vectors 0 and 1 give the
translation and rotation amplitudes. The componentwise phase
increments are in vectors 2 and 3.

[Camera matrices](../../../src/game/camera/camera_view_animation.c)
consume the resulting translation and rotation separately.
The sky uses the angular vector. The camera code also has a
separate gCameraShakes array.

## Shake lifecycle

Bit 0 enables the duration check. Bit 1 requests a stop at
a change in the phase comparison with pi. Bit 2 permits the
optional distance scale callback. For instance,
[gunfire](../../../src/game/weapons/actor_gunfire.c) sets flags to
4 but has both callback indices at -1. With an envelope,
the second set of velocities is stored and read in order
1, 0, 3, 2. The two permutations cancel.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15164780` | `camera_shake_effect_allocate` | Checks the selected camera actor's aim state. Creates a shake, copies the descriptor, zeros six phases and marks their starting halves. |
| `func_15164888` | `camera_shake_effect_request_stop` | Sets mask 0x02 at offset 0x10. Each axis stops the next time its phase crosses a half-cycle boundary. |
| `func_1516489C` | `camera_shake_effect_update` | Updates duration and the envelope, scales the two sine vectors and adds them to the view. Destroys the effect once all six phase speeds are zero. |
| `func_15164EE4` | `camera_shake_effect_clear_offsets` | Frame callback 0 clears both vectors for all four views. |
| `func_151658DC` | `camera_shake_effect_update_envelope` | Advances elapsed time and applies the rising, steady or falling part of the envelope to all four vectors. Returns zero at the end. |
| `D_800DCDE0` | `gViewShakeOffsets` | Two Vec3f values per view. Translation comes first, followed by pitch, yaw and roll deltas. |
| `D_8008B390` | `gCameraShakeEffectUpdateCallbacks` | Slot 0 selects the envelope update for camera_shake_effect_create_from. |
| `D_8008B394` | `gCameraShakeEffectScaleCallbacks` | Scale index 0 uses zone 0 and index 1 uses extra parameters at offset 0x108. |

## Distance and event 27

[Event 27](../../../src/game/events/event_effect.c) uses
[three zone slots](../../../src/game/events/event_27_zone_burst.c)
written by [the zone callback](../../../src/game/zones/zone_effect_setup.c).
The spread packet starts with four halfwords of angle data.
The fields after those match ParticleSpreadConfig.
The shake uses the unadjusted center of slot zero, while the
expanding model uses a height offset.

Preset 4 selects the zone scale callback. Presets 5 and 6 copy
24 more bytes for the other callback. Its C wrapper retains a
void return type. The US call leaves the distance routine's
floating result in the return register.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15165BB0` | `camera_shake_distance_scale` | Measures from the selected camera. Returns one inside the inner radius, then applies a supplied falloff slope, then zero beyond the radius plus range. |
| `func_15165B80` | `camera_shake_scale_from_payload` | Passes the center, inner radius, range and slope stored after the envelope to camera_shake_distance_scale. Scale callback slot 1. |
| `func_150FCF1C` | `camera_shake_scale_from_zone` | Scale slot 0 reads position from the first registered zone. No zone gives full strength. |
| `func_150142AC` | `zone_register_event_27` | Zone type 3 entry 19 marks the record and stores it when the byte at offset 0x1B is below 3. |
| `func_150FCA30` | `event_27_create_effects` | Called by event_create_effect case 27. Attempts all three zones, starts three sounds, creates shake preset 4 per view and queues rumble. |
| `func_150FCBC0` | `event_27_emit_zone_burst` | Centers an expanding model halfway up the zone. Three or four particle spreads start at the zone radius and varying heights. |
| `D_800D9AA0` | `gEvent27Zones` | Three registered zone pointers cleared on level setup. Each feeds one burst. Zone 0 also sets the origin of shake preset 4. |
| `D_800A1EE0` | `gEvent27ZoneAngles` | Three pairs of base angle and inclusive random range indexed by zone number. |
