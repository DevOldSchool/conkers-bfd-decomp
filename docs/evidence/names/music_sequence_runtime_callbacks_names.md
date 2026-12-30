# Music sequence runtime callbacks

[Names and their evidence](README.md)

These US names await review.

[gMusicTuneInfo and music_update_player](../../../src/main/init_B1B0.c) provide both sides of this dispatch. Each 16-byte record holds the callback at byte eight. The update uses the sequence ID as the index, calls the function when present and stores its result as callbackState.

The 150 records contain 16 nonzero entries pointing at 15 functions. Sequence IDs below are decimal. Each runtime address plus 0x70000000 is the [US main symbol](../../../config/symbols/us.txt) shown in the last column. The runtime labels refer to code, with no additional data objects.

## Sequence callbacks

| Was | Name | Evidence |
| --- | --- | --- |
| `D_1000B638` | `music_update_cue_and_cavern_runtime` | Sequence 1 points to the entry for music_update_cue_and_cavern at 0x8000B638. |
| `D_1000B830` | `music_update_underwater_volume_runtime` | Sequence 16 points to the entry for music_update_underwater_volume at 0x8000B830. |
| `D_1000B8B8` | `music_update_molehole_runtime` | Sequence 19 points to the entry for music_update_molehole at 0x8000B8B8. |
| `D_1000BBE8` | `music_init_channel_control_runtime` | Sequence 20 points to the entry for music_init_channel_control at 0x8000BBE8. |
| `D_1000BC28` | `music_update_texture_swings_runtime` | Sequence 25 points to the entry for music_update_texture_swings at 0x8000BC28. |
| `D_1000BCBC` | `music_update_harbour_runtime` | Sequence 33 points to the entry for music_update_harbour at 0x8000BCBC. |
| `D_1000BF60` | `music_update_frontend_runtime` | Sequence 34 points to the entry for music_update_frontend at 0x8000BF60. |
| `D_1000C350` | `music_update_frontend_cue_runtime` | Sequence 35 points to the entry for music_update_frontend_cue at 0x8000C350. |
| `D_1000C530` | `music_update_cue_channels_runtime` | Sequences 36 and 133 both point to the entry for music_update_cue_channels at 0x8000C530. |
| `D_1000C7E8` | `music_update_rock_solid_runtime` | Sequence 62 points to the entry for music_update_rock_solid at 0x8000C7E8. |
| `D_1000C934` | `music_update_underwater_runtime` | Sequence 76 points to the entry for music_update_underwater at 0x8000C934. |
| `D_1000BA18` | `music_update_near_cue_channels_runtime` | Sequence 77 points to the entry for music_update_near_cue_channels at 0x8000BA18. |
| `D_1000CA18` | `music_update_u_bend_runtime` | Sequence 84 points to the entry for music_update_u_bend at 0x8000CA18. |
| `D_1000CAE4` | `music_update_bronto_throat_runtime` | Sequence 88 points to the entry for music_update_bronto_throat at 0x8000CAE4. |
| `D_1000BAFC` | `music_update_far_cue_channels_runtime` | Sequence 147 points to the entry for music_update_far_cue_channels at 0x8000BAFC. |
