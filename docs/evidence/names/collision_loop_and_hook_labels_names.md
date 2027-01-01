# Internal addresses in collision tests

[Names and their evidence](README.md)

These US names await review.

These US symbols label positions **inside** retained routines. An
instruction builds each address and puts it in a return register or a
hook slot in the stack frame. The labels keep their positions inside the
same registered spans. The maintained assembly keeps its address names.

The US GAME map marks each address as `type:label`. Without that
annotation the splitter would start another function at the address.
The generated reference prints the named target with a trailing colon
inside the existing routine. The linked definitions still come from the
original global labels in the two assembly files.

## Triangle loops

In [the surface tests](../../../src/game/collision/collision_surfaces.s), each caller
saves its outer return address in $f15 and constructs a new $ra for
the shared triangle test. The code reached on return distinguishes
the four ways of choosing the next triangle.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_150A3B88` | `collision_next_level_triangle` | Loads the next list byte at $t8. Zero ends the list and the high bit selects how to update the triangle number. |
| `D_150A44DC` | `collision_next_placed_triangle` | Compares the triangle index in the current placed object with its count in $t1 before going back to the shared test. |
| `D_150A5070` | `collision_next_actor_triangle` | The actor surface path sets $ra here before walking the triangles in the transformed actor buffers. |

## Push-out and ledge hooks

[The collision routines](../../../src/game/collision/actor_triangle_push_and_ledge.s) share a stack
frame layout. The push-out entry at 0x150AB1F0 and the ledge search at
0x150AC3E4 supply different setup, start, triangle and finish addresses.
The common path jumps through those slots.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_150AB40C` | `ledge_setup_actor_box` | The ledge entry stores this at `HOOK_SETUP`. The box extends around the actor without adding the horizontal length of the move. |
| `D_150AB4A8` | `push_out_setup_swept_box` | The push-out entry uses this at `HOOK_SETUP`. It lengthens the box to cover the horizontal movement. |
| `D_150AB5C8` | `collision_after_move_direction` | The common path saves this return address before going to 0x150AC1C4 for the direction and search bounds. |
| `D_150AB60C` | `ledge_start_facing_search` | The ledge entry stores this at `HOOK_START`. It orients the frame using the actor's facing direction. |
| `D_150AB988` | `push_out_test_triangle` | The push-out entry stores this at `HOOK_TRIANGLE`. The label shares the indirect jump's delay slot. Its first instruction can run twice. |
| `D_150AC2AC` | `push_out_finish_move` | The push-out entry uses this at `HOOK_FINISH`. It writes the final frame position back to the actor. |
