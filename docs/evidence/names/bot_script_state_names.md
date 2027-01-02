# Bot state shared with event scripts

[Names and their evidence](README.md)

These US names await review.

[Bot initialization](../../../src/game/levels/path_racing_and_bots.c) takes the state
of the current event script as a `BotTable`. The keys accepted here
are B7, B8, B9, BA, BB, BD and BE. The numbers below are offsets into
that same state, in bytes. The interpreter's indexed reads and writes
(opcodes 29 and 30) step by four bytes per player. The word at offset 4
selects the current player.

### Aim

In B7, BA, BB, BD and BE, opcode 29 reads `aimTicks[currentPlayer]`
from 0x21C. Opcode 19 compares that count with the word at 0xC.
Equality skips the press. Above the threshold the scripts pass
0x2000, command 0x61 and the current actor descriptor to native call
6, then clear the count. BE also tests the word at 0x1EDC. On its
other path it sets a local flag and still clears the count.
[The actor handler](../../../src/game/events/event_actor.c) sets the pressed
and held button masks for this argument. B8 and B9 never read 0xC.

### Player state

All seven scripts pass the indexed word at 0x19C to the number
diagnostic following `INVALID AI-STATE`. Its timer at 0x25C counts
down by the frame ticks. State 3 uses the low five bits to schedule
presses. The separate timer at 0x41C is set around command 0x61 with
0x8000 or its shorthand -1. In one path B7 and B9 test the timer
before pressing A. Zero skips the command. Either way they set
the timer, to 80 in B7 and 100 in B9.

The update clears 0x1C and sets it on placement or a hit.
Death handling, a new exit node and an item pickup can each set
0x5C. Each script adds the two flags. A nonzero result sets 0x1C
and clears the aim target at 0x31C. The script then clears 0x5C.

Team assignments appear at 0x15C. The strategy scripts print names
including `Collector`, `Attacker` and `Sniper` before storing the
choice. B9 instead reports `Old route` and `New route` for that
same array. B9 also starts the countdown at 0x1574 at 5400. Only
that match displays the quotient by 60 above the team zero views.

The ranking loop tracks the least unweighted horizontal distance
at 0x51C, including enemies left out of the sorted list. On the
transition that sets `deathHandled`, the update records the actor's
path node at 0x59C. BA and BB pass that node to actor command 0x5D
to set the first path hint. A newly placed actor can take the same
path. Team totals at 0xDDC fall for the victim and rise for an enemy
attacker. The scripts also adjust those totals by two in B7 and
five in BB.

## Bot skill

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800872F0` | `gBotAimTickThresholds` | The initializer copies the signed byte for the selected skill to offset 0xC. Five scripts compare the current player's aim ticks with that value. |
