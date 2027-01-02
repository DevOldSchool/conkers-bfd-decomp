# Title, chapter and pause menu navigation

[Names and their evidence](README.md)

These US names await review.

The [menu updates](../../../src/game/ui/menu_and_match_flow.c) use separate input history for the pause screen, title pages and chapter list. The [save code](../../../src/game/system/save_slots_and_settings.c) supplies the options flag and the extra chapter entry.

## Title and options

The title counter controls the alpha for gMenuTexts[0x8F]. The index and button test establish its timing without requiring a translation of the string.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800E0AF0` | `gMenuStateStorage` | menu_init points gMenuState at this MenuState before setting up the page. |
| `D_8008FE30` | `gOptionsLoaded` | options_load sets this after checking the loaded data. The title sequence gates the initial options request on it. |
| `D_8008FEFC` | `sTitlePromptTicks` | The title update counts down from 240, fades text 0x8F, holds at 140 and resumes at 120 on button 0x10. |
| `D_8008FDDC` | `gMenuStickXBlockMask` | The match settings page sets bit zero. The title loop blocks horizontal repeat by player bit until centering clears it. |
| `D_800E0BE3` | `gMatchTimeLimitMinutes` | This aliases gOptions at offset 3. The settings record calls it timeLimit and match_start multiplies it by 3600 to set gMatchTicksLeft. |
| `D_800E0BE9` | `gSoundOption` | At offset 9 of gOptions this selection goes to music_play_sound_option. |

## Chapter navigation

Chapter and task numbers here are zero based. The scan clears the extra flag with the save selection state and can set it while keeping a save with at least as many tasks as the current best.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE3DE` | `gChapter8Task3Unlocked` | The save scan sets this flag on known action bit 0x20. The chapter list adds bit 3 of chapter index 8 when it is set. |
| `D_8008FF08` | `sChapterColors` | The selected chapter indexes nine RGB triples. Glow scales each channel. |
| `D_8008FF24` | `sSubChapterScrollY` | Moving the cursor sets a signed offset of ten. It approaches zero in steps of two and shifts the list vertically. |
| `D_8008FF28` | `sPreviousSubChapter` | The cursor is saved before movement and used to fade the old row. |
| `D_8008FF2C` | `sChapterStep` | When a chapter has no available entries the scan continues in the last direction, either -1 or 1. |
| `D_8008FF30` | `sSubChapterPulseTicks` | The selected row uses twice this counter folded into a triangular brightness wave. Frame ticks advance it. |

## Pause controls

On a pause request the initial value of sPausePrevStickX comes from stick Y. The paused update subsequently compares it against stick X and stores stick X. The name reflects the repeated use and leaves that first assignment intact.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FDB8` | `gPauseSingleChoice` | The pause code copies this flag and forces it on in the frontend hell level. When set it fixes the choice at zero. |
| `D_8008FEF4` | `sPausePrevStickX` | The horizontal edge detector tests this sample at -30 and 31 and then copies stick X into it. |
| `D_800E0A85` | `gPausePrevStickY` | The three-choice pause menu uses this saved Y sample to switch between choices 1 and 2. |
