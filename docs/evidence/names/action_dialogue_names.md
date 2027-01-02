# Player context actions, dialogue and voices

[Names and their evidence](README.md)

These US names await review.

The [player update](../../../src/game/actors/actor_movement_combat_and_animation.c)
picks a requested action. The [dispatcher](../../../src/game/players/player_aim_and_actions.c)
handles 0x1A on a button press and 0x2A automatically. Both call the
same [dialogue code](../../../src/game/players/context_action_dialogue.c). An action number,
a bit saying that dialogue exists in this language and a bit saying
that the action is known are three separate things.

## Action slots and input

The two bytes in PlayerContextActions line up with contextA and
availableAction at 0x74 and 0x75 in [ActorExtension](../../../include/types.h).
The [input copy](../../../src/game/players/player_movement_and_slopes.c) precedes further processing
of the actor buttons.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15080620` | `player_force_context_action` | Scripts and the player loop select a slot. Nonzero values get bit 7, which prevents zone assignment and clearing. Zero releases the slot. |
| `func_150806A8` | `player_clear_zone_actions` | Clears each nonzero slot only if bit 7 is clear. Uses the player index to read the corresponding actor extension. |
| `func_15065A5C` | `player_dispatch_context_action` | Switches on the requested number, updates the current action and animation and returns a handled flag. The caller passes reset when leaving an old action. |
| `func_150642AC` | `player_handle_instant_context` | Runs for instantContext or a B press, suppresses B if the dispatcher handled it, switches on the instant action and clears that byte. |
| `D_800CC5EC` | `gFirstActorExtension` | gActors plus 0x31C, the extension pointer of actor zero. Both the forced slot setter and player update also index from here by 0x32C. |
| `D_800CC28C` | `gActorPadPressed` | The input path copies gControllerPressed at gDebugActorIndex here. The dispatcher can clear the B and Z bits as well as changing its pressed argument. |

## Availability and selection

The [indexer](../../../src/game/players/action_dialogue_setup.c) can reach byte 8 for
nonempty entries 0x40 through 0x42. The original allocation size is
[unresolved](../matching/done_declaration_fixes.md). The eight-byte
declaration and the clear length are unchanged. The separate known
action array has a declared ninth byte.

The [chapter start](../../../src/game/ui/menu_and_match_flow.c) sets the replay
flag just before requesting a change to the selected task entrance.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15016500` | `action_dialogue_reset` | Initializes the ID, active byte, resources, box, placement and voice state. |
| `func_15016588` | `action_dialogue_index_language` | Looks up bank 0x1A for the current language and each index from 0 through 0x42, setting a bit for a nonempty entry. |
| `func_15080718` | `action_dialogue_bit` | Writes the byte index and single-bit mask used by the query. |
| `func_15080738` | `action_has_dialogue` | Tests that bit. The context setter redirects an unknown action with dialogue to 0x1A. |
| `D_800BE580` | `gActionDialogueBits` | Language-dependent availability bits. The indexer clears eight bytes. See the extent caveat below. |
| `D_800D1940` | `gActionDialogueId` | Original action saved before redirection, used as the last component of the asset path. Camera and animation code check for 0x42 with action 0x1A. |
| `D_800D2E68` | `gKnownActionsLastByte` | gKnownActions plus eight bytes. Mask 0x10 suppresses the introduction. The close path sets this bit through index 8 outside the two training levels. |
| `D_800D2E40` | `gChapterReplayMode` | chapter_start sets this byte for a chapter entry. The menus clear it. The skip test, task query and dialogue flags read it. |

## Text box lifetime

The prefix path tests the main resource a second time after requesting
the prefix. The names describe the successful path and preserve that
test. See also [page separators and audio IDs](../data-layout/us_dialogue.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15080828` | `action_dialogue_open` | Loads the selected entry. For an ordinary action with the introduction bit clear it prepends entry 0x43. Sets up a one-string descriptor and creates the box. |
| `func_15080BE8` | `action_dialogue_close` | Clears the active bit, destroys the box and frees the main resource. Having a prefix also means there are two joined buffers to free. |
| `func_15080C64` | `action_dialogue_update` | Waits for state zero on an active box, closes it, updates the introduction bit outside training and disables the stored zone if present. |
| `func_15080CF4` | `action_dialogue_is_closed` | Returns one when the active byte is zero. Both dispatch paths test it before playing their exit animation or restoring the default expression. |
| `D_800D1941` | `gActionDialogueActive` | Set after loading, cleared by reset and close. The update tests it before reading the box. |
| `D_800D1944` | `gActionDialogueResource` | The relocated TextResource at the selected action ID supplies the text and voice IDs. |
| `D_800D1948` | `gActionDialoguePrefix` | The optional TextResource for 0x43. A null pointer distinguishes the single-resource path on close. |
| `D_800D194C` | `gActionDialogueJoinedText` | Allocation for both strings. Byte 0xBD replaces the prefix terminator before the second string is copied. |
| `D_800D1950` | `gActionDialogueBox` | Return value of text_box_create. Update reads the state through TextBoxEffect and close passes the same pointer to text_box_destroy. |
| `D_800D1958` | `gActionDialogueDescriptor` | Receives the text, flags, countdown, coordinates and color passed to the text box. Dispatch also inspects flag 0x20. |
| `D_800D1988` | `gActionDialogueX` | Initial value 78, referenced by descriptor.x. |
| `D_800D198C` | `gActionDialogueY` | Initial value 48, referenced by descriptor.y. |
| `D_800D1990` | `gActionDialogueAnglePercent` | Initial value 9, referenced by descriptor.anglePercent. |
| `D_800D199C` | `gActionDialogueZone` | Actions 0x2B and 0x2C save the zone here when mapped to 0x2A. The completion update sets its disabled byte and drops the pointer. |

## Voice sequence

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15080784` | `action_dialogue_next_voice` | Consumes one 16-bit ID if the list exists and its index differs from the count. Zero advances without calling voice_play. |
| `func_150807F4` | `action_dialogue_text_callback` | Passed to text_box_create. Event 0x20 advances the voice sequence. |
| `D_800D1994` | `gActionDialogueVoiceIndex` | Starts at zero and advances on voice events. The text box update can also reset it to zero. |
| `D_800D1995` | `gActionDialogueVoiceCount` | Resource codeBytes divided by two, plus the prefix count when present. Stored in one byte. |
| `D_800D1998` | `gActionDialogueVoiceIds` | Points into the single resource or to a prefix-first copy of both ID lists. |
