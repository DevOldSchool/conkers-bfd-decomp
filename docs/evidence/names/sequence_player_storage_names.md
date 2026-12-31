# Sequence playback and storage

[Names and their evidence](README.md)

These US names await review.

[audio_init and sequence_load](../../../src/main/init_8180.c) distinguish the sequence file index from the player index. File lengths are shared. Each player keeps an id, a data buffer and an independent stream object.

## Sequence playback

The linked helper [n_alCSPStop](../../../lib/libultrare/src/libultrare/audio/n_cspstop.c) posts event 0x10. In [Conker's event switch](../../../lib/libultrare/src/libultrare/audio/n_csplayer.c), `CONKER_PAUSE_EVT` is 0x10. It saves `pausedDelta` and the play case uses it to resume. Compare the separate 0x12 event from `sequence_stop` and the `pauseMode` checks in the [music driver](../../../src/main/init_B1B0.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_80008F58` | `sequence_pause` | Selects gSequencePlayers[player] and calls 0x80018D50. The dispatched event saves the remaining delay when a playing sequence enters state 3. |
| `D_8003C90C` | `gSequencePlayersEnd` | audio_init compares the next player slot to this address after each allocation. It is three pointers past gSequencePlayers. |
| `D_8003CA58` | `gSequenceStreams` | Three ALCSeq objects passed to n_alCSeqNew, n_alCSPSetSeq, marker lookup and alCSeqSetLoc by player index. |

## File and memory

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8003CD40` | `gSequenceFile` | The ALSeqFile header is read and relocated here. Its seqArray supplies each sequence offset and length. |
| `D_8003C910` | `gSequenceLengths` | The 150 file lengths are copied to halfwords, rounded up to even sizes and used for allocation and transfer. |
| `D_8003CA3C` | `gSequenceLoadedIds` | A per-player id initialized to 0xFFFF. A changed id triggers the buffer replacement in sequence_load. |
| `D_8003CA48` | `gSequenceBuffers` | The per-player allocation result is the ROM read destination and the data pointer passed to n_alCSeqNew. |
| `D_8003E370` | `gAudioHeap` | First argument of alHeapInit, shared by the driver, sequence players, sound player and voice initialization. |
| `D_80044B20` | `gAudioHeapStorage` | [GAME](../../../src/game/system/game_bss_clear.c) clears the same 0x3E000 bytes that alHeapInit takes as storage. |
