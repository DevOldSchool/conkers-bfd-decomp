# Level, menu and player input resets

[Names and their evidence](README.md)

These US names await review.

The level loader clears several pieces of state before play resumes.
The call order and the operations in the earlier builds help identify
resets whose US bodies store a single zero.

## Horizontal box dimensions

[The US initializer](../../../src/game/game_71820.c) only clears this
word. Its use survives in the [ECTS build](../../beta-evidence.md).
The names describe that use without adding a read to US code.

The reset is short enough to have several similar candidates. Its position
in the level load and the strongly correlated matrix routine immediately
before its definition identify 0x150403D0 in ECTS.

The [tripwire test](../../../src/game/effects/effects_sight.c) calls
[actor_get_size](../../../src/game/game_A9820.c) at 0x151C8850.
The corresponding ECTS call at 0x151B4234 targets 0x15077A00.
The call to that same entry at 0x15040738 passes a pointer to the width
halfword at stack offset 0x20C as the third argument.
The routine adds the signed word to this width and doubles the sum.
It passes the result as both X and Z extents to
[collision_set_box_size](../../../src/game/game_76710.c) at 0x15040790.
The height comes from a separate load. This is evidence from the body
of the earlier routine. No in-game execution of that path is claimed.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15044370` | `collision_reset_actor_width_offset` | [level_load](../../../src/game/game_34F20.c) calls the reset at 0x15007DC8 just after `ground_sprites_reset`. The corresponding ECTS calls are at 0x15006D10 and 0x15006D18. The reset also immediately follows `matrix_translate_local` in both builds. |
| `D_800CBD9C` | `gActorCollisionWidthOffset` | The US store at 0x15044374 clears a word. Its ECTS counterpart at 0x150403D4 clears 0x800B393C. The load at 0x15040748 supplies a signed addition to actor width before doubling the result for the horizontal box dimensions. |

## Text state

[Level loading](../../../src/game/game_34F20.c) calls the
[reset](../../../src/game/game_42DC0.c) after lip sync and before
the actor joint chains. The call at 0x15007FE4 sets the frame tick
count to two in its delay slot. The [debug and ECTS builds](../../beta-evidence.md)
do the same at 0x15007F4C and 0x15006F40.

The icon phase and control code bracket that pointer in ECTS.
The phase at 0x800B38DA advances in the scenery update. The control
code at 0x800B38E0 is used in the text loop at 0x1503D57C. That loop
calls 0x1503EA88, which allocates 200 bytes on first use and saves
the result at 0x800B38DC. In US the control code immediately follows
the phase, and the reset no longer clears a pointer.

The remaining byte at 0x800CBD4C has no known reader. Its address
label stays until its particular role is clear.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15015910` | `text_reset_level_state` | The US and debug versions clear one byte two bytes before the [text icon phase](text_icons_names.md). The ECTS version at 0x150135C0 clears the corresponding byte at 0x800B38D8 and the text renderer's pointer at 0x800B38DC. |

## Title menu

[US title code](../../../src/game/game_20B0D0.c) clears the idle timer
during a cutscene. The [ECTS build](../../beta-evidence.md) also counts
ticks without controller input. The timer name describes that earlier
use. US retains just the reset.

A separate byte is reset in two places. The level load call at
0x15008094 follows zone initialization and the optional respawn cutscene.
The other store, at 0x151DE7F8, sits between the pulse resets and the
input delay in `menu_start_title`. In the debug build the corresponding
call and store are at 0x15008014 and 0x151E0A50. In ECTS they are at
0x15006FC4 and 0x151C4338. All three builds test a byte before clearing
it on level load and clear it unconditionally at title startup.
[gMenuTitleAndLevelResetByte](empty_entries_and_reset_state.md) records
both resets. The source of a nonzero value remains unknown.

The ECTS loop at 0x151CA1CC checks the first controller's buttons and
both stick axes. Any input or cutscene state 1 clears the counter.
Otherwise it adds the frame ticks at 0x800A6794. Both 0x151C3B0C and
0x151C4684 test for a count below 1,801. When it reaches that threshold
the menu changes state and clears the counter.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FE24` | `gMenuIdleTicks` | The store at 0x151DEDCC sits between the cutscene test and the `gMenuTicks < 0x546` skip check. The corresponding ECTS store at 0x151C4A1C clears 0x80077168. The earlier menu loop adds frame ticks there while the controller is idle. |
| `func_151E562C` | `menu_reset_on_level_load` | [Level loading](../../../src/game/game_34F20.c) calls this before deciding whether to open the wipe. It clears the same byte as `menu_start_title`, and only if the byte is nonzero. |

## Z input

The [SDK controller header](../../../lib/ultralib/include/PR/os_cont.h)
defines Z as `CONT_G`, mask 0x2000. The three tests concern
movement. They do not disable other uses of the button.

In US the only direct store found clears the byte when the
player input is selected. The name describes the branch tests.
It does not imply that a nonzero value occurs in normal play.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC2B1` | `gPlayerBlockZMovement` | In [player_update_movement_animation](../../../src/game/game_77BE0.c) a nonzero value takes the no-Z path instead of selecting animation 0x16 or a tunnel walk. It also blocks the 0x21 to 0x16 transition. [player_update](../../../src/game/game_79F10.c) requires zero before aligning the move angle to the facing angle while Z is held on the ground. |
