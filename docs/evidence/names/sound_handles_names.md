# Sound handles, dynamic volume slots and variant masks

[Names and their evidence](README.md)

These US names await review.

The [sound player](../../../lib/libultrare/src/libultrare/audio/n_sndplayer.c)
defines `SNDSTATEFLAG_NO_DECAY` as 2 and sets it on states without
decay. [The US library mapping](../libraries/libultrare_us_sound_player_reconstruction.md)
locates `sndp_play_sound` at 0x17438. Its final argument points
to the state field of a slot in [the handle array](../../../src/main/init_EB00.c).
The no-decay test reads flags at state offset 0x53 and requires the
full handle ID to match. It restores the saved mask on both paths.

## Playback and selection

[The bank loader](../../../src/main/init_8180.c) takes the first bank
from the bank file. Level sound initialization allocates 0x6E2 bytes
for variant history and clears them. For two through seven choices,
exhausting the range stores the mask from before the last pick XOR
the range mask. This restores all choices except the most recent
one, so the next cycle starts without an immediate repeat. With
eight or more choices the byte holds the selected index plus one.

Each handle entry stores its next ID at +2. Reset initializes that
field to index + 16. Starting a sound copies it to the current ID
and advances by 16, skipping values below 16 on wrap. The scan bound
describes the lookup loop. The reset clears 0x180 bytes.

Inside the dynamic record, the start routine writes volume at +0xC,
far distance at +8 and near distance at +0xA. The updater saves the
mix byte at +0x23 and the last volume and distance at +0x26 and +0x28.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000F44C` | `sound_handle_has_no_decay` | Selects the slot with the low four bits, checks the state and exact ID and tests SNDSTATEFLAG_NO_DECAY. Used before stopping the two actor channels. |
| `D_8003E368` | `gSoundBank` | Receives bankArray[0] and supplies the first argument to sndp_play_sound. |
| `D_80041F5C` | `gSoundVariantMasks` | One byte per base sound. For counts from two to seven sound_pick_variant clears the bit for each choice until the range is exhausted. |
| `D_800426A0` | `gSoundHandleScanEnd` | The sound ID search stops at this address, 16 entries of 12 bytes from gSoundHandles at 0x800425E0. |
| `D_80041FEC` | `gSoundDynamicVolumeSlots` | Starting 12 bytes into gSoundDynamicSounds, the channel 2 volume setter writes a word at each record's 0x30-byte stride. |
