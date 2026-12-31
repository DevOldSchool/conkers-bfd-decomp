# Decimal formatting, audio parameters and scale factors

[Names and their evidence](README.md)

These US names await review.

These names identify objects already delimited by the US symbol map.
The addresses in the last column locate the load or address formation.
They distinguish equal constants compiled more than once. The two
format strings occur in a dormant path, with no claim of a runtime hit.

For the storage evidence, see the [formatter](../debugger/debugger_printf_rodata.md),
[SDK literals](../data-layout/us_sdk_literal_symbols.md) and
[sound player](../data-layout/us_sdk_sound_symbols.md).

## Decimal digit generation

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16004950` | `gDebuggerDigitBlockScale` | [0x16002B10](../../../src/debugger/debugger_1AD0.c). The debugger multiplies the fractional remainder by 100,000,000 to extract the next eight decimal digits. |
| `D_8002BF78` | `gPrintDigitBlockScale` | [0x800017D4](../../../lib/libultrare/src/libultrare/libc/xldtob.c). The main `_Ldtob` loop advances by eight digits. This multiplier is separate from its array of decimal powers. |

## Oscillators and pitch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C450` | `gOscDepthCentsBase` | [0x80012D8C](../../../lib/libultrare/src/libultrare/audio/osc.c). In `_depth2Cents`, repeated squaring raises this base to the oscillator depth. |
| `D_8002C454` | `gOscTremoloRadiansPerCycle` | [0x80013060](../../../lib/libultrare/src/libultrare/audio/osc.c). The tremolo arm of `osc_update` scales the phase by 2π before taking the sine used for the amplitude offset. |
| `D_8002C458` | `gOscVibratoRadiansPerCycle` | [0x80013164](../../../lib/libultrare/src/libultrare/audio/osc.c). The vibrato arm does the same for the pitch offset passed to `alCents2Ratio`. |
| `D_8002C760` | `gAudioCentRatioUp` | [0x80019AD0](../../../lib/ultralib/src/audio/cents2ratio.c). For nonnegative cents, `alCents2Ratio` raises the one-cent increase to the supplied count. |
| `D_8002C764` | `gAudioCentRatioDown` | [0x80019AE0](../../../lib/ultralib/src/audio/cents2ratio.c). For negative cents the same loop uses the reciprocal step and the negated count. |
| `D_8002C778` | `gAudioSemitoneRatioUp` | [0x8001CEC4](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). The nonnegative branch of `alSemitones2Ratio` starts with the ratio for one semitone up. |
| `D_8002C77C` | `gAudioSemitoneRatioDown` | [0x8001CED4](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). The negative branch takes the magnitude and starts with the ratio for one semitone down. |

## Sound state and timing

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C6B0` | `gSoundFreedEarlyFormat` | [0x800164E0](../../../lib/libultrare/src/libultrare/audio/n_sndplayer.c). In the stop arm of `_n_handleEvent`, the first dormant diagnostic takes two integer arguments. The reference spans 42 bytes through the terminator. |
| `D_8002C6DC` | `gSoundFreedEarlyMinusTwoFormat` | [0x800164FC](../../../lib/libultrare/src/libultrare/audio/n_sndplayer.c). The following diagnostic starts with a literal −2 and takes one integer argument. Its 44 bytes exclude the gap after the first string. |
| `D_8002C750` | `gAudioMicrosecondsPerSecond` | [0x80019980](../../../lib/libultrare/src/libultrare/audio/n_synthesizer.c). In `_n_timeToSamplesNoRound`, the product of microseconds and sample rate is divided by one million. |

## Filter coefficients and delay

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C770` | `gAudioFilterPi` | [0x8001CC44](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). In `__conker_audio_coefficients`, π scales the first argument to the angle calculation. |
| `D_8002C774` | `gAudioFilterAngleScale` | [0x8001CC70](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). The function multiplies that result by approximately 1.4142 before dividing by its third parameter. |
| `D_8002C780` | `gAudioFilterCoeff0Base` | [0x8001D010](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). In `n_alFxInitlpfilter_mono`, 26768 minus 128 times the amount scales coefficient 0. The halfword store goes to offset 8. |
| `D_8002C784` | `gAudioFilterCoeff1Base` | [0x8001D054](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). The second copy enters the scale for coefficient 1, stored at offset 10. |
| `D_8002C790` | `gAudioOutputFilterAmountScale` | [0x8001DB10](../../../lib/libultrare/src/libultrare/audio/n_synfx.c). Parameter 8 in `n_alSynSetOutputLPParam` sets the amount in tenths. |
| `D_8002C788` | `gAudioDelayDepthDivisor` | [0x8001D4C4](../../../lib/libultrare/src/libultrare/audio/n_drvrNew.c). When initializing a delay, `n_alFxNew` divides the parameter by `CONVERT` and multiplies by the delay length to form `rsgain`. |
| `D_8002C7A0` | `gAudioDelayMixGainScale` | [0x8001EA2C](../../../lib/libultrare/src/libultrare/audio/n_reverb.c). When the bus route is clear, `n_alFxPull` scales the delay gain before limiting it to 0x7FFF for the mix. |
| `D_8002C7C4` | `gAudioDelayGainToDepthScale` | [0x8001F1F0](../../../lib/libultrare/src/libultrare/audio/n_reverb.c). In `n_alFxParamHdl`, the factor multiplies the stored gain divided by the delay length to recover the chorus depth. |
| `D_8002C7C8` | `gAudioDelayDepthToGainDivisor` | [0x8001F258](../../../lib/libultrare/src/libultrare/audio/n_reverb.c). The inverse calculation divides the depth by this copy before multiplying by the delay length. |

## Mixer and resampler

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C814` | `gAudioEnvelopeFractionScale` | [0x80020F70](../../../lib/libultrare/src/libultrare/audio/n_env.c). In `_getRate`, this scales the fractional part of the envelope rate into its low halfword. |
| `D_8002C820` | `gAudioAuxBusGainNumerator` | [0x80021238](../../../lib/libultrare/src/libultrare/audio/n_auxbus.c). In `n_alAuxBusPull`, this is the numerator in the square-root branch of the gain calculation. |
| `D_8002C830` | `gAudioVoiceGainNumerator` | [0x800220DC](../../../lib/libultrare/src/libultrare/audio/n_resample2.c). In `n_alLPFilterPull`, this is the gain numerator when the voice field is at least 6 and below 64. |
| `D_8002C834` | `gAudioVoiceGainFloorTest` | [0x80022130](../../../lib/libultrare/src/libultrare/audio/n_resample2.c). The comparison against 7723 decides whether the voice gain needs clamping. |
| `D_8002C838` | `gAudioVoiceGainFloor` | [0x8002214C](../../../lib/libultrare/src/libultrare/audio/n_resample2.c). The load in the taken arm supplies the replacement value for the scale command. |
| `D_8002C840` | `gAudioResampleRatioLimit` | [0x80022508](../../../lib/libultrare/src/libultrare/audio/n_resample.c). The double in `n_alResamplePull` supplies the comparison with `MAX_RATIO`. |
| `D_8002C848` | `gAudioResampleClampedRatio` | [0x80022528](../../../lib/libultrare/src/libultrare/audio/n_resample.c). The following single supplies the value stored when the input ratio exceeds that limit. |
