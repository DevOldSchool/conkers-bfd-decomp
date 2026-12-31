# Actor start callbacks, level selectors and attached effect kinds

[Names and their evidence](README.md)

These US names await review.

[actor_create_start_effects](../../../src/game/effects/actor_start_effects.c)
first checks for an existing effects list. After handling any action
marker it calls slot 23 before testing the actor selectors.
The selector mask uses 4 for a model, 2 for a level row and 1 for
a column within that row. These names distinguish a level slot,
a callback index and the effect kind registered on the actor.

## Level slots

The [stored rows](../../../src/game/data/game_data_800A5E60.c)
use the row order selected by actor_get_start_effects. Most
columns depend on unique_id. Beach instead checks model 0x9C or
0x9D. The Windmill and Barn Outside retain the single-byte
extents inferred from alignment. Neither has a selected column.
Slot 1 in gActorStartEffectsByModel holds callback 13. No byte
value of actor->id selects this slot in the US switch. Preserve
the occupied entry separately from the set of reachable cases.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A5EC0` | `gActorStartEffectLevelDefaults` | One default action per level slot, checked independently of the actor selector. All 22 bytes are zero. |
| `D_800A5E64` | `gStartEffectsBrontoCavern` | Row 0 for LEVEL_W1_BRONTO_CAVERN. Callback indices 1, 2, 8, 11. |
| `D_800A5E68` | `gStartEffectsBoilerRoom` | Row 1 for LEVEL_W2_BOILERROOM. Callback indices 3, 7, 7, 7, 7, 4, 5, 6, 9. |
| `D_800A5E74` | `gStartEffectsTheWindmill` | Row 2 for LEVEL_THE_WINDMILL. The selector never sets a column here. Callback indices 0. |
| `D_800A5E60` | `gStartEffectsBarnOutside` | Row 3 for LEVEL_W1_BARN_OUTSIDE. The selector never sets a column here. Callback indices 0. |
| `D_800A5E78` | `gStartEffectsBarnArena` | Row 4 for LEVEL_W1_BARN_ARENA. Callback indices 12. |
| `D_800A5E7C` | `gStartEffectsDogFish` | Row 5 for LEVEL_W1_DOG_FISH. Callback indices 16. |
| `D_800A5E80` | `gStartEffectsOutsideMolehole` | Row 6 for LEVEL_W2_OUTSIDE_MOLEHOLE. Callback indices 14. |
| `D_800A5E84` | `gStartEffectsTankFactory` | Row 7 for LEVEL_W2_TANK_FACTORY. Callback indices 15, 31. |
| `D_800A5E88` | `gStartEffectsDinoArena` | Row 8 for LEVEL_W1_DINO_ARENA. Callback indices 0. |
| `D_800A5E8C` | `gStartEffectsDogFishNurseryPart1` | Row 9 for LEVEL_W1_DOG_FISH_NURSERY_PART1. Callback indices 21. |
| `D_800A5E90` | `gStartEffectsLiftTunnel` | Row 10 for LEVEL_W2_LIFTTUNNEL. Callback indices 24. |
| `D_800A5E94` | `gStartEffectsFlameTunnel` | Row 11 for LEVEL_W2_FLAMETUNNEL. Callback indices 25. |
| `D_800A5E98` | `gStartEffectsMachineGunNest` | Row 12 for LEVEL_W2_MACHINEGUNNEST. Callback indices 26. |
| `D_800A5E9C` | `gStartEffectsCanyon` | Row 13 for LEVEL_W2_CANYON. Callback indices 27. |
| `D_800A5EA0` | `gStartEffectsTankTunnel` | Row 14 for LEVEL_W2_TANKTUNNEL. Callback indices 32. |
| `D_800A5EA4` | `gStartEffectsWarBoss` | Row 15 for LEVEL_W2_WARBOSS. Callback indices 33. |
| `D_800A5EA8` | `gStartEffectsBullPaddock` | Row 16 for LEVEL_W1_BULL_PADDOCK. Callback indices 34. |
| `D_800A5EAC` | `gStartEffectsPooCabin` | Row 17 for LEVEL_W1_POO_CABIN. Callback indices 35. |
| `D_800A5EB0` | `gStartEffectsLab` | Row 18 for LEVEL_W2_LAB. Callback indices 37. |
| `D_800A5EB4` | `gStartEffectsPooBoss` | Row 19 for LEVEL_W1_POO_BOSS. Callback indices 40. |
| `D_800A5EB8` | `gStartEffectsFrontend` | Row 20 for LEVEL_FRONTEND. Callback indices 44. |
| `D_800A5EBC` | `gStartEffectsMultiplayerBeach` | Row 21 for LEVEL_WMP_BEACH. Callback indices 57. |

## Attached effect kinds

Each row has four signed halfwords. A value of -1 means absent.
The first two index the control and destroy tables. When a
request is for a different kind, actor_control_attached_effects
starts the search at the requested kind's child. The recursive
helper follows the sibling link first, then the child. The table
labels use the index in gAttachedEffectKinds, independent of the
order of the rows in memory.
Kind 10 has a sibling link back to 10. No other row points to
10 and its child is -1. Both external callers in actor_start_effects
and [cutscene_events](../../../src/game/cutscenes/cutscene_events.c) test the kind
itself and start the recursive search at the child. Treating
10 as a search root for a different kind would recurse on itself.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A5FCC` | `gAttachedEffectKind0` | Kind 0, control 0, destroy -1, child 1, sibling -1. |
| `D_800A5FC4` | `gAttachedEffectKind1` | Kind 1, control 1, destroy 0, child 2, sibling 11. |
| `D_800A5FBC` | `gAttachedEffectKind2` | Kind 2, control 1, destroy 0, child 3, sibling 5. |
| `D_800A5FAC` | `gAttachedEffectKind3` | Kind 3, control 1, destroy 0, child -1, sibling 4. |
| `D_800A5FA4` | `gAttachedEffectKind4` | Kind 4, control 1, destroy 0, child -1, sibling -1. |
| `D_800A5FB4` | `gAttachedEffectKind5` | Kind 5, control 1, destroy 0, child 6, sibling -1. |
| `D_800A5F9C` | `gAttachedEffectKind6` | Kind 6, control 2, destroy 0, child -1, sibling 7. |
| `D_800A5F94` | `gAttachedEffectKind7` | Kind 7, control 1, destroy 0, child -1, sibling 8. |
| `D_800A5F2C` | `gAttachedEffectKind8` | Kind 8, control 1, destroy 0, child 9, sibling -1. |
| `D_800A5F34` | `gAttachedEffectKind9` | Kind 9, control 1, destroy 0, child -1, sibling -1. |
| `D_800A5F3C` | `gAttachedEffectKind10` | Kind 10, control 1, destroy 0, child -1, sibling 10. |
| `D_800A5F4C` | `gAttachedEffectKind11` | Kind 11, control 3, destroy 1, child 12, sibling 16. |
| `D_800A5F7C` | `gAttachedEffectKind12` | Kind 12, control 3, destroy 1, child 14, sibling 15. |
| `D_800A5F84` | `gAttachedEffectKind13` | Kind 13, control 4, destroy 1, child -1, sibling -1. |
| `D_800A5F8C` | `gAttachedEffectKind14` | Kind 14, control 3, destroy 1, child -1, sibling 13. |
| `D_800A5F74` | `gAttachedEffectKind15` | Kind 15, control 3, destroy 0, child -1, sibling -1. |
| `D_800A5F54` | `gAttachedEffectKind16` | Kind 16, control 0, destroy 0, child 17, sibling 18. |
| `D_800A5F5C` | `gAttachedEffectKind17` | Kind 17, control 0, destroy 0, child -1, sibling -1. |
| `D_800A5F44` | `gAttachedEffectKind18` | Kind 18, control 0, destroy 0, child -1, sibling 19. |
| `D_800A5F64` | `gAttachedEffectKind19` | Kind 19, control 0, destroy 0, child -1, sibling 20. |
| `D_800A5F6C` | `gAttachedEffectKind20` | Kind 20, control 5, destroy 0, child -1, sibling 21. |
| `D_800A5F24` | `gAttachedEffectKind21` | Kind 21, control 0, destroy 0, child -1, sibling 22. |
| `D_800A5F1C` | `gAttachedEffectKind22` | Kind 22, control 0, destroy 0, child -1, sibling 23. |
| `D_800A5F14` | `gAttachedEffectKind23` | Kind 23, control 0, destroy 0, child -1, sibling -1. |
| `D_800A5F0C` | `gAttachedEffectKind24` | Kind 24, control 0, destroy 2, child -1, sibling 25. |
| `D_800A5F04` | `gAttachedEffectKind25` | Kind 25, control 6, destroy 0, child -1, sibling 26. |
| `D_800A5EFC` | `gAttachedEffectKind26` | Kind 26, control 7, destroy 0, child -1, sibling 27. |
| `D_800A5EF4` | `gAttachedEffectKind27` | Kind 27, control 7, destroy 0, child -1, sibling -1. |

## Start callbacks

The eight level wrappers have the same body but distinct entries.
The three state starters below use effect selector 1 and attach
kind 19. Their payload sizes differ. The 28-byte local has no
explicit write to the word at offset 0x10 before the copy.

The [body drip](../../../src/game/effects/lighting/switched_light_and_body_drip.c) uses the actor
key, life, flags and emitter offsets read in
[the receiver](../../../src/game/effects/liquids/body_drips.c). The
[model 0x7B dual lights](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c)
use the offsets at 0x800A1674 and 0x800A1680.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514DD2C` | `actor_start_effect_w2_lifttunnel_attachments` | Slot 24 for LEVEL_W2_LIFTTUNNEL requests attachment actions 35 and 68. |
| `func_1514DD4C` | `actor_start_effect_w2_flametunnel_attachments` | Slot 25 for LEVEL_W2_FLAMETUNNEL requests attachment actions 35 and 68. |
| `func_1514DD6C` | `actor_start_effect_w2_machinegunnest_attachments` | Slot 26 for LEVEL_W2_MACHINEGUNNEST requests attachment actions 35 and 68. |
| `func_1514DD8C` | `actor_start_effect_w2_canyon_attachments` | Slot 27 for LEVEL_W2_CANYON requests attachment actions 35 and 68. |
| `func_1514DDAC` | `actor_start_effect_w2_tank_factory_attachments` | Slot 31 for LEVEL_W2_TANK_FACTORY requests attachment actions 35 and 68. |
| `func_1514DDCC` | `actor_start_effect_w2_tanktunnel_attachments` | Slot 32 for LEVEL_W2_TANKTUNNEL requests attachment actions 35 and 68. |
| `func_1514DDEC` | `actor_start_effect_w2_warboss_attachments` | Slot 33 for LEVEL_W2_WARBOSS requests attachment actions 35 and 68. |
| `func_1514DE0C` | `actor_start_effect_w2_lab_attachments` | Slot 37 for LEVEL_W2_LAB requests attachment actions 35 and 68. |
| `func_1514DA38` | `actor_start_effect_state_28_bytes` | Slot 17 for model 8 requests 0x1C bytes and copies the local packet to the new effect at 0x58. |
| `func_1514DAA4` | `actor_start_effect_state_8_bytes` | Slot 18 for model 10 sets mask 2 in hiddenParts and copies two zero words to the new effect at 0x58. |
| `func_1514DB18` | `actor_start_effect_state_empty` | Slot 19 for models 41 and 42 requests no payload and attaches a nonzero return. |
| `func_150F0938` | `actor_start_effect_dual_lights` | Slot 30 for model 0x7B creates a light on joint 37 and one on joint 2. |
| `D_800A1674` | `gStartLightJoint37Offset` | First position in the dual light callback. The Y component is -29. |
| `D_800A1680` | `gStartLightJoint2Offset` | Second position in the dual light callback. Y is 62 and Z is 98. |
| `func_150B0C34` | `actor_start_effect_transport_spray` | Slot 51 calls transport_spray_create with the owner, 0xFF and 1. |
| `func_1501214C` | `actor_start_effect_body_drip` | Slot 54 skips the Throne Room and otherwise passes emitter 2 to body_drip_create. |

## Attachment and lighting helpers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514DCF4` | `actor_attach_set_23` | Sets byte 0x94 in an extension if present, then adds attachment set 0x17. |
| `func_1514DE94` | `actor_attach_set_60_lights` | A script calls this to make a ray on joint 12, add set 0x3C and register the joint 0 light as kind 25. |
| `D_800A58AC` | `gSet60RayStartOffset` | The first offset passed to light_effect_create_ray, with Z at 50. |
| `D_800A58B8` | `gSet60RayEndOffset` | The second ray offset has the same X and Y with Z at 274. |
| `D_800A58C4` | `gSet60JointLightOffset` | The joint 0 light uses this point at Y 31 and Z 73. |

## Attached effect control

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514E9DC` | `attached_effect_control_kind_6_beam` | Control slot 2 forwards the three arguments to attached_effect_control_flare_beam. Only kind 6 selects this wrapper. |
| `func_1514E9FC` | `attached_effect_control_group_active` | Control slot 3 forwards to effect_control_active for kinds 11, 12, 14 and 15. |
| `func_1514EB6C` | `attached_effect_control_kind_20_active` | Control slot 5 forwards to effect_control_active for kind 20 alone. |
| `func_1514EB8C` | `attached_effect_control_success` | Control slot 7 for kinds 26 and 27 always returns one. |
