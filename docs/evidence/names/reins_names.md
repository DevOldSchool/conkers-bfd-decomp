# Dino Arena reins and Holten rope callbacks

[Names and their evidence](README.md)

These US names await review.

[actor_start_effect_reins](../../../src/game/effects/actor_start_effects.c) checks for Dino Arena. The [reins controller](../../../src/game/effects/actors/reins.c) pairs the initiating actor with actor key 1. State 1 requires the latter to be attached to joint 1 of the former. Changing state destroys the old pieces and builds the held or loose set.

Each call copies 0x38 bytes to offset 0x10 in the [rope](../../../src/game/effects/holtenrope.c). The width at 0x30 is 5. The radius at 0x38 sets the limit for the sag calculation. The two floats after it are gain and stiffness. The extra 0x30 bytes at 0x150 hold two 0x14 byte anchors, the controller address and a slot byte. The joint resolver and the [free callback](../../../src/game/effects/actors/rein_line_draw_and_events.c) read those same fields. The resolver sets both wait bits when either matrix array is missing. Once matrices are available it rejects an inactive actor or a stale key and otherwise clears the bit for the end it resolves.

The end callback table reads a result even though the wrapper at 151B2FA0 is declared void. In the original US instructions the joint resolver leaves 1 or 0 in v0 and the wrapper preserves that result. This observation is specific to the US build.

The render callback's first four color outputs go to render_set_prim_color and the next four to render_set_env_color. The held ropes use the white preset. The loose pair use the actor preset. The remaining shapes and the fixed endpoint are identified by their table entries and behavior. The two reins constructors select only the joint ends and the spring update.

## Endpoints and ownership

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B3F28` | `holten_rope_resolve_actor_or_fixed_end` | End callback 0 validates an actor and copies its XYZ for the first end. The second end always sits at (0, 3000, 0). |
| `func_151B2FA0` | `reins_resolve_rope_end` | End callback 1 passes the anchor pair at 0x150 to the joint resolver. |
| `func_151B47D8` | `holten_rope_resolve_joint_end` | Checks both joint arrays and actor keys, then transforms the selected offset through its joint matrix. |
| `func_151B2950` | `reins_clear_rope_slot` | Free callback 0 uses the owner and slot after the two anchors to clear one of the three pointers in the reins. |

## Shape callbacks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B3CF0` | `holten_rope_build_semicircle` | Update 1 uses half the endpoint distance as the radius. The angle increases by 20 degrees for nine intervals from the first end to the second. |
| `func_151B3FDC` | `holten_rope_build_sagging_arc` | Update 2 draws the points from the second end to the first. Sag comes from the radius term and the squared half distance. It switches to straight points if the term is too small. |
| `func_151B42A4` | `holten_rope_update_spring_arc` | Update 3 uses the same sag formula with per-point velocity. The initial update and a camera snap both reset the velocity. Every reins request uses this row. |
| `func_151B48DC` | `holten_rope_build_x_steps` | Update 4 starts at the primary X and advances by a tenth of the X difference. Point nine stops one step short of the other end. Y and Z stay zero. |
| `func_151B4B78` | `holten_rope_build_fixed_x_span` | Update 5 writes ten points along X from -1000 to about 1000, independent of either end. |

## Draw parameters

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B498C` | `holten_rope_set_white_material` | Render callback 0 sets all eight color channels to 255. It selects render mode 5 and combiner 0x2B. |
| `func_151B4A14` | `holten_rope_set_actor_material` | Render callback 1 uses the first actor's tint and combiner 0x2F if bit 0 at 0xA4 is set. Otherwise it calls the white preset. |

## Joint offsets

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AA320` | `gReinSlot1RootOffset` | First anchor, owner joint 5, in both held and loose slot 1. |
| `D_800AA32C` | `gReinSlot0RootOffset` | First anchor, owner joint 5, in both held and loose slot 0. |
| `D_800AA338` | `gReinSlot1HeldOffset` | Second anchor of held slot 1 on joint 5 of the actor with key 1. |
| `D_800AA344` | `gReinSlot0HeldOffset` | Second anchor of held slot 0 on joint 10 of that actor. |
| `D_800AA350` | `gReinSlot2StartOffset` | First anchor of the held crosspiece on joint 5 of the actor with key 1. |
| `D_800AA35C` | `gReinSlot2EndOffset` | Second anchor of the held crosspiece on joint 10 of the same actor. |
| `D_800AA368` | `gReinSlot1LooseOffset` | Second anchor of loose slot 1 and start of the separate line on joint 2 of the owner. |
| `D_800AA374` | `gReinSlot0LooseOffset` | Second anchor of loose slot 0 and end of that line on joint 2 of the owner. |
