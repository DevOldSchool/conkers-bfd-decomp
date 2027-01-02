# Pending functions, US source review (2026-12-27)

All 36 functions left by the [previous review](pending_functions_20261226.md)
still need work. The full scan at `65c738a8` and after this pass gives the
same functions, source files and findings. Of 5,415 byte-matched C functions,
5,379 pass the rules. R17 affects 24 functions, NOTE affects 32 and 20 have
both. No rulings or shared headers changed.

## Ring creation and the uninitialized flag

In [projectile_and_linked_trails.c](../../../src/game/effects/trails/projectile_and_linked_trails.c), `func_151B7328` passes
`sp+0xE4` to [trail_effect_create](../../../src/game/effects/trails/trail_effects.c).
The allocator copies 0x1C bytes into the effect starting at its position.
The old type covered only 0x18 bytes. The existing
[TrailEffectParams](../../../include/game_effects.h) fills exactly the
remaining 0x1C bytes of the 0x100 frame. The last word is copied but has
no initializing store in this function.

Changing the type alone grows the frame to 0x108 (score 339). The second
random flag feeds one OR and has no load or store at `sp+0xFC`. Using
its value directly restores the original frame and instructions. The
first random draw remains a separate statement. US saves its flag at
`sp+0x48` across the second draw and reloads it at `0x151B75D8`.

Two more contracts follow from the callers and the callees.

- [func_1506AC0C](../../../src/game/weapons/projectile_effect_dispatch.c) and
  [func_150B0094](../../../src/game/effects/windmill_and_cutscene_effects.c) both pass eight bytes.
  The copy at offset 0x10 now has an eight-byte member. The two private
  callbacks in `D_8008FB90` accept the ring and its `Vec3f` position
  directly. Both `func_151B7328` and `func_151B77F4` call through that type.
- [sprite_effect_create_with_ground](../../../src/game/effects/sprite_effects.c) takes a
  `SpriteEffectParams *`. Its two callers here, `func_151B7144` and
  `func_151B7328`, now use that 0x70-byte type. The three vectors are
  members at 0x30, 0x3C and 0x48. This removes both incompatible argument
  diagnostics and the casts from arrays to vectors.

The earlier empty test still reads `firstFlag` before assignment. Removing it
with the corrected configuration gives 15. At `0x151B73FC`, `0x151B7400`
and `0x151B7404`, IDO uses `$v1` for the state instead of `$a3`. ECTS
`0x15066E18` passes a byte to `0x151A4954`, which tests it at `0x151A4A1C`
after copying the header. US uses that argument to select the callback and
also copies the payload. Substituting the initialized selector in the
empty test still scores 15. ECTS does not establish a US condition.

## Four unsequenced accesses

In [func_151A1010](../../../src/game/effects/particles/sparks_and_particle_streams.c), assignments to
`height`, `depth`, `speed` and `range` have unsequenced reads in other
arguments of the same call. This is undefined behavior in C. Clang's
`-Wunsequenced` identifies all four. The current IDO output alone does
not make the expressions safe.

Compare the 0x1BC-byte wrapper and the first 0x18 bytes of the helper
at US `0x151A1010`, debug `0x151A4340` and ECTS `0x1518DD40`. Only
word offsets 0x6C, 0x94 and 0x1A4 differ, in a constant address and
the call target. This establishes instruction order across builds.
The helper returns without using the arguments.

The three groups share 1.0 in `$f16` at stack offsets 0x10, 0x28 and
0x44. Binding that value explicitly before the four assignments recovers
`$f16` and the four raw integer values in `$t0` through `$t3`. It still
loads the vertical scale before the horizontal one (score 3330). Saving
the radius first also changes scheduling (7454). Do not infer narrow
formals from the empty [helper](game_setup_wrapper_contract.md).

## Other source repairs

| US function | Evidence for the change |
|---|---|
| [15040A78](../../../src/game/rendering/display_list_checker.c) | A nested G_DL can move the cursor to another command list. Compare 32-bit addresses because C pointer ordering requires related objects. |
| [1504CB98](../../../src/game/players/player_movement_and_slopes.c) | With yaw 90 and a negative ledge deviation the signed angle can be negative. Shift its bits as unsigned. |
| [150918EC](../../../src/game/ui/hud_gauges_timer_and_radar.c) | Action 0x40 sets the tile adjustment to -3 at 0x15092208. The scaling at 0x1509231C now uses multiplication by 32. Health and repeated-icon rectangles can also start left of the viewport, so their affected X coordinates use multiplication by four. |
| [15099C14](../../../src/game/events/event_actor.c) | The script and position paths pack signed X into the high half of a word. All four perform the shift on an unsigned word. |
| [1510E950](../../../src/game/collision/ground_queries_and_spatial_tree.c) | Static surfaces use absolute vertex addresses with a null base. Dynamic surfaces supply a base and offsets. Add addresses as unsigned words in both output loops. |
| [1515D914](../../../src/game/rendering/lights_and_zone_actions.c) | The -0x8000 marker selects an address packed in two signed coordinates. US loads the high half at 0x1515DD24 and shifts at 0x1515DD2C. Shift unsigned to preserve the high bit. |
| [15168118](../../../src/game/effects/effect_dispatch_and_lifetime.c) | Multiplication by 256 fits for the entire signed frame range. The table index still uses arithmetic right shift. A negative frame at draw time has not been demonstrated. |
| [8000A420](../../../src/main/init_A420.c) | A distance beyond the limit gives a negative delta. US subtracts and shifts the low word at 0x8000A490 and 0x8000A494, then divides as signed. The C converts back to signed after the unsigned shift. |

These use the target's 32-bit addresses and signed conversion behavior.
They leave the existing pending findings in place.

## Two paths to check in play

- [func_1505C7D8](../../../src/game/actors/actor_movement_combat_and_animation.c) skips the X and Z
  assignments for a move with bit 0x80. A successful box hit can still
  publish both. For the six records below, the taken branch at 0x1505CD84
  loads X in its delay slot at 0x1505CD88 and jumps to 0x1505CEE8. It
  skips the X load at 0x1505CEE4. The Z load is at 0x1505CEF8. The stores
  to the globals are at 0x1505CEF0 and 0x1505CF28.
  Of 191 collision records in 49 US bank 0F tables, six have that bit.
  Entries 21 (records 1–3), 43, 96 and 102 (record 1 each) have
  flags 0x81, 0x80, 0x884 and 0x884
  respectively. None sets 0x2000. The 68 default moves have no such bit.
  Verify by comparing the halfword at +0x24 in each 40-byte record with
  the two typed control sets. A matching record does not prove a hit.
- [screen_effect_draw](../../../src/game/effects/screen/screen_effects.c) at 0x15154D80 skips texture setup
  for 0xFF but reads the dimensions after the setup block.
  [Sight](../../../src/game/effects/effects_sight.c) and
  [smoke](../../../src/game/effects/windmill_and_cutscene_effects.c) both construct screen effects
  with that value. The [table](../../../src/game/data/game_data_80090150.c)
  has 207 entries of 12 bytes. For index 255 the two halfwords are at
  0x8009175A and 0x8009175C, inside `D_80091750` and `D_8009175C`.
  The linked US data gives 2 and 0. These are out-of-bounds reads in C.
  Confirm the index after the draw guards before claiming a live hit.

## Verification

The source review based on `65c738a8` covered all 36 functions.
There were 69 compiled whole-unit comparisons across 25 targets.
One additional draft failed to compile
and was corrected. The other eleven had no new supported source form.

The ten edited files contain 221 functions and 111,008 bytes. All match
their US spans. The scoped scan accepts 199 and reports 13 R2 findings
that require the full scan to establish private ownership. The full scan
reports zero R1, R2, R4 and R18 findings.

The 36 pending functions cover 79,144 bytes. Independent full-span linked
comparisons returned `CURRENT (0)` for all 36 and four related functions.
The ordinary focused diffs for the 14 affected functions gave zero except
for the [previously recorded address aliases](pending_functions_20261226.md#linked-addresses-and-focused-scores)
in 15040A78 (10), 1504CB98 (10) and 1510E950 (30). All three matched
byte for byte after linking.

The original-bank US ROM and the GAME image matched, including the
checks on all 772 GAME objects. The clean 14-function
`./conker verify-batch --full-tests` returned `BATCH_COMPLETE`.
The suite ran 4,251 tests with 44 skips. The metadata, progress and
whitespace checks passed.

The first `./conker objdiff report --fresh` encoded all 12,825 assets
but stopped at the SDK pointer check, which reads `build/us/conker.us.elf`.
Running `./conker build --assets` produced that ELF and a ROM identical
to the original-bank build. The subsequent `./conker objdiff report`
verified 11,633 build receipts and freshly encoded 1,192 units. It reported
zero compile errors, 2,246,328 of 2,246,328 code bytes matched and
65,120,512 of 65,120,512 data bytes matched. Complete data remains
65,116,368 bytes (99.994%). The native report is byte-identical to the
one for the previous pass. `./conker progress` confirmed that the report
inputs match this checkout.

## Recheck after the engine names landed

With the names from `50944c62`, the ordinary focused diffs for all 14
affected functions returned `CURRENT (0)`, including the three aliases
above. The linked comparison covered the same 247 distinct US spans
(148,116 bytes). The 36 items have the same rule findings when compared
by work-item ID, including the seven with new function names.

The clean 14-function batch returned `BATCH_COMPLETE` with 4,301 tests
and 47 skips. All 772 GAME objects passed. The original-bank and
reconstructed US ROMs were identical. The native report again matched
all 2,246,328 code bytes and all 65,120,512 data bytes with zero
compile errors. Complete data stayed at 65,116,368 bytes.
