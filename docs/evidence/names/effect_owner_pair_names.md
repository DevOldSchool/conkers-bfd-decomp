# Effect owner pairs

[Names and their evidence](README.md)

These US names await review.

[The wrapper](../../../src/game/effects/effect_follow_two_owners.c) forwards the same event, event type and effect address twice. It supplies different address and key pointers at 0x150 and 0x154, then 0x164 and 0x168.

[The callee](../../../src/game/effects/effect_dispatch_and_lifetime.c) reads the address as a word and the key as a byte. Event 0 can destroy the effect on either match. Event 0x2D updates the owner and its key together. These two calls identify the wrapper's work. They do not establish which effect uses it.

## Owner events

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B3040` | `effect_follow_two_owners` | Sends the event to effect_follow_owner_event for the owner at 0x150 and again for the owner at 0x164. |
