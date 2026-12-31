# Placed object defaults and motion callbacks

[Names and their evidence](README.md)

These US names await review.

[placed_objects_load](../../../src/game/placed_objects/placed_object_loading.c) copies the [type defaults](../../../src/game/data/game_data_800A26C0.c), clearing bit 3 of flags70. The type selects the same model from bank 03. The row count follows that bank and does not imply a bounds check in the loader. placed_object_fit_radius measures scaled vertices and uses the three counts to distinguish the dimension cases.

Each [behavior row](../../../src/game/data/game_data_80088C90.c) has an update, a contact callback and an all-actors flag. The updates in [rows 22 and 55](../../../src/game/placed_objects/placed_object_spin_and_drop.c) and [row 71](../../../src/game/placed_objects/placed_object_spinner.c) all return immediately. Only row 22 has a separate address check in placed_objects_init.

The [cavern helper](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) reads state bits 0 and 1 at offset 0x73 and a target at 0x3E. Its [caller](../../../src/game/levels/bronto_cavern_and_impact_debris.c) also turns the following object. The flame mesh helper in the same unit loads 22000.0 from 0x800A31F4. It writes the same base Z for every object.

## Type and extent data

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A26C0` | `gPlacedObjectTypeDefaults` | The loader indexes this table by level model type for shadow, dimensions, range, object flags and effect flags. Its 114 rows each occupy twelve bytes. |
| `D_800BE2A0` | `gPlacedObjectUndersizeCount` | The width was nonzero and either width or depth fell below the computed radius. |
| `D_800BE2A2` | `gPlacedObjectAutoSizeCount` | A zero width caused both width and depth to be set from the radius. |
| `D_800BE2A4` | `gPlacedObjectSizeFitCount` | Both preset dimensions covered the radius. All three counts are cleared at load and skip a zero maximum squared distance. |

## Placed object callbacks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151150B0` | `placed_object_update_marker` | The empty update in behavior row 22 is a marker. Initialization tests for this exact address and replaces it with NULL after checking for static transforms. |
| `func_1511529C` | `placed_object_update_55_noop` | Behavior row 55 selects this empty update with no contact callback. |
| `func_15116924` | `placed_object_update_71_noop` | Behavior row 71 selects this other empty update with no contact callback. |
| `func_1511B51C` | `placed_object_update_cavern_angle` | The cavern rotation and scroll update calls this helper. It moves angleZ between zero and the signed target in settings and feeds the remaining fraction to pulse tracking and level color blending. |
| `func_1511CB2C` | `placed_object_get_flame_base_z` | Writes the constant 22000.0 through the second argument. The flame mesh updater subtracts the object Z and each source vertex Z to compute a weight. |
