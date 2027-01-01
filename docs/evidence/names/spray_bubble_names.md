# Joint spray timing and two cutscene bubble emitters

[Names and their evidence](README.md)

These US names await review.

[Cutscene commands 0x50 and 0x51](../../../src/game/cutscenes/cutscene_events.c)
compute the interval to the next event. They build different
types in [the blood module](../../../src/game/effects/blood.c).
Both make sprite 0x2F with update slot 4. The [bubble update](../../../src/game/effects/liquids/actor_water_state_and_bubbles.c)
advances four byte phases. The first pair changes size and the
second pair changes the X and Z offsets during ascent.

## Joint spray

The [joint 8 spray](../../../src/game/cutscenes/cutscene_bubble_spray.c) copies
0x3C bytes to offset 0x18 of a type 0x29 effect. A visible joint
advances the cycle timer. The first crossing below minus the off
time loads the on time and calls the cycle hook. Both times are
60 ticks. The optional lifetime uses a separate halfword.
Emission requires strictly more than one unit in the accumulator.

[Power](../../../src/game/effects/liquids/blood_spray_power.c) starts at 0.2 with
amplitude 0.06 and phase step 0x11111. The bubble has a speed
cap of 3.5. Its height limit word is left unset. The flag that
tests that word is clear. The motion copy still spans 0x28 bytes.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E9FE0` | `cutscene_create_bubble_spray` | Command 0x50 selects joint 8 and slot 2 of the cycle, shape and power tables. Supplies 16 bytes for the oscillating power. |
| `func_150EA10C` | `blood_spray_restart_phase` | Cycle slot 2 restarts the phase at zero and returns success. |
| `func_150EA11C` | `blood_spray_emit_bubble` | Shape slot 2 uses the difference between the two points times spray power. The elapsed sample time advances the initial position. |
| `func_150EA490` | `blood_spray_power_sine` | Power slot 2 reads the upper phase halfword shifted by a quarter turn for effect_cos_byte. Advances by phase step times frame ticks. |
| `D_80089B6C` | `gBloodSprayActiveCallbacks` | The single slot calls blood_spray_check_active. The signed selector at 0x51 is separate from cycle, shape and power. |

## Joint drip

The [drip](../../../src/game/cutscenes/cutscene_bubble_drip.c) copies 0x30 bytes
to offset 0x10 of type 0x28. The default 300 written for -1 does
not count down. Flag 2 follows the actor joint. The update computes
displacement as previous minus current position and limits the
accumulator to seven. The rising bubble enables the height check
with flag 0x2000. Its payload follows the same four-phase layout.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EA500` | `cutscene_create_bubble_drip` | Command 0x51 selects joint 1, radius 25 and emitter 7. Only a duration other than -1 enables the timer. |
| `func_150EA5CC` | `blood_drip_emit_rising_bubble` | Emitter 7 takes the opposite of one fifth of the horizontal displacement arguments. It sets a height limit of 1000 and an upward speed cap of 4. |
| `func_151348F0` | `blood_drip_emit_none` | Emitter 0 has a non-null entry but performs no work. |
