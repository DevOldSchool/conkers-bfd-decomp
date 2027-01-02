# Menu camera routes and page lamps

[Names and their evidence](README.md)

These US names await review.

[Menu camera and title code](../../../src/game/ui/menu_and_match_flow.c) selects paths by mode and stop, then uses the page for the lamp pair. The [camera dispatch](../../../src/game/camera/camera_free_and_menu.c) passes the view index used to select the camera.

## Path nodes, speeds and music

MenuState.turnOnReturn at 0x44 is tested on returning from the first match page. That branch queues a turn at 0x43. The next idle update consumes queuedTurn just like the forward button and clears it. The names describe that behavior without assuming what sets the request.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FF40` | `gMenuStopNodeIds` | With mode zero the path starts at node ID 0 and resolves the current stop through these six IDs. |
| `D_8008FF48` | `gMenuTravelSpeeds` | Main menu travel adds or subtracts the rate for the selected stop each tick. |
| `D_800AB908` | `gMenuStopMusic` | The two halfwords at each main menu stop feed music_change on approach and return. |
| `D_8008FF88` | `gMatchMenuStopNodeIds` | In match setup the home ID is 16 and these eight stop IDs select the next path node. |
| `D_8008FF90` | `gMatchMenuTravelSpeeds` | Mode one takes both signs of travel speed from this eight-entry array. |
| `D_800AB920` | `gMatchMenuStopMusic` | In match setup the same approach and return branches select these cue pairs. |
| `D_800AB570` | `gMatchMenuPages` | Both menu initialization and camera updates translate the nearest match stop into the page through this table. |

## Main menu travel and lamps

The title path uses page zero in match setup and waits for travel of at least 0.8 in the main menu. MenuLamp reads the same state word that the title path addresses through PlacedObject. The meaning of state 2 beyond title setup remains open.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FDD0` | `gMenuInverseFade` | The fade update stores one minus the fraction of 255. Camera travel and lamp checks read it. |
| `D_8008FF60` | `gMenuTravelReductions` | Each page reduces camera travel by this fraction scaled by gMenuInverseFade. |
| `D_8008FFB0` | `gMenuLampIds` | For each page the camera looks up two placed objects by ID, skipping 255. |
| `D_8008FF78` | `gMenuLampOnPercent` | The approaching camera lights a lamp when truncated travel percent exceeds the page threshold. |
| `D_8008FF80` | `gMenuLampOffPercent` | On retreat the lamp clears at or below this percentage. |
| `func_151E7DC0` | `menu_set_title_lamps` | Title initialization finds the same two IDs and writes 2 to their lamp state at offset 0x80. |
