# Native event arguments

[Names and their evidence](README.md)

These US names await review.

The [four native tables](../../../src/game/data/game_data_80088420.c)
have fifteen slots each. Follow the class bits in the
[script interpreter](../../../src/game/events/event_script_interpreter.s) and the
[C dispatchers](../../../src/game/events/task_scripts.c). A native receives the
descriptor without its class. The full argument block still starts
with the descriptor word. Queries and commands also receive the
selector from the second word, followed by a pointer to that block.

## Swarms

For class 8, the [creation handler](../../../src/game/events/event_swarm.c) reads
the low bytes of words 1 and 2 as the count and swarm ID. The next three
words give the starting coordinates. Word 6 is passed to an unused
parameter, so its meaning remains open. Word 7 controls sound in
[swarm_create](../../../src/game/effects/scenery/swarm_members.c).

The [targeting routines](../../../src/game/effects/scenery/swarm_control.c) distinguish
a pointer to an actor position from packed coordinates.

| Operation | Word 2 | Word 3 | Words 4 and 5 |
| --- | --- | --- | --- |
| Query 0 | Spawn index with bit 13 removed | Unused | Unused |
| Command 0 | Same lookup, then address of the actor's X position | Signed Y offset in the low half | Unused |
| Command 1 | X | Y | Z and the signed Y offset |

The machine is big-endian, so the low half of word 3 begins at 0xE.
The movement call instead reads the whole word at 0xC.

## Other classes

- Class 10 passes the [music command](../../../src/game/events/event_music.c)
  up to three more words. The last is optional for channel volume and
  marker jumps. A five-word argument count supplies it.
- Class 14 [effect commands](../../../src/game/events/event_effect.c) use word 2
  for the preset or index. Request 0x1D with command 5 converts word 3 to
  a float and packs the index and three color bytes after it. The flame
  jet stop path uses the low twelve bits of word 1 as a spawn index.
- Class 15 [spring initialization](../../../src/game/events/event_match_and_spring.c)
  tests word 1 for type 1 and uses the index and fixed-point value in
  words 2 and 3. The query multiplies the stored float by 65536.
  Other commands reuse the words for match and race operations.
  Query 18 reads the actor at offsets 0x14 and 0x1C to pack X and Z.
