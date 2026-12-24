# Types that are only a reading

The R4 cleanup of December 2026 replaced fixed offsets with structure members.
The ROM proves the offset, width and sign of each access. The types below go
further than that: they name an object whose maker or caller was not found, or
a member whose meaning is open. Treat them as readings, and correct them when
the maker turns up. The byte comparison cannot show that such a type is wrong.

"Offsets only" means that the members fit the accesses and nothing more is known.

## Object or parameter type

| Type or function | Source | What is open |
| --- | --- | --- |
| Beam destroy row 10 | `game_1D3AB0.c` | No maker found for this row |
| `func_1515F338`, first argument | `game_18A8F0.c` | Offsets only |
| `func_150EC3D4`, actor | `game_119370.c` | Offsets only |
| `AttachedEffect.object` | `include/game_effects.h` | Which kinds of object it may hold |
| `func_15194FF4`, second argument | `game_1C1150.c` | `game_83300.c` declares it with another type |
| Sprite rows of `D_80089760` | `game_15D730.c` | Makers of the bounce rows not found |
| `Game15D730FallPayload` | `game_15D730.c` | Maker not found |
| Effects of `game_1E6B10.c` | `game_1E6B10.c` | Makers not found |
| `Game12F400PuffPayload` | `game_12F400.c` | Offsets only |
| `Game15F680TexturePayload` | `game_15F680.c` | Offsets only |
| `func_150AF6E4` | `game_DC6B0.c` | Maker not found |
| `func_151D4D04` | `game_200930.c` | Maker not found |
| `GameC1D70Load` | `game_C1D70.c` | Where the loaded data comes from |
| `Game1D6E80Slot.effectA` | `game_1D6E80.c` | Class of the effect |
| Callbacks reached through `D_80082F70`, `D_8008AA70`, `D_8008A0B4` | `game_40490.c`, `game_16EE20.c`, `game_179F30.c` | Callers not traced |
| `func_1516968C` | `game_1944C0.c` | Offsets only |
| `func_15054A0C` | `game_80B80.c` | Offsets only |
| `func_15047004`, `func_150470B0` | `game_71820.c` | Offsets only |
| `func_151D8718` | `game_204660.c` | Offsets only |
| `Game131F30Handle.shape`, owner in `Game131F30Spark` | `game_131F30.c` | The owner is probably `struct178` |
| `Game169510Grow` | `game_169510.c` | Maker not found |
| `Game100810Link.effects` | `game_100810.c` | Class of the effects |
| `Game1CC440Attachments` | `game_1CC440.c` | Class of the members; `Game1CC440NodeData` is another view of the same bytes |
| `Game1E37D0RingState.data` | `game_1E37D0.c` | `func_151B7678` reads it as an `EffectOwner`; that holds for the two makers found, but the data is whatever the caller copies |
| `GameE7380Payload` | `game_E7380.c` | No maker passes this callback's number (`func_150BA424`) |
| `GameC2350Owner` | `game_C2350.c` | Callers not traced |
| Payload read by `func_151A1E34`, `func_150DE2C4` | `game_1CE2F0.c`, `game_10B380.c` | The effect is proven, the payload's maker not found |

## Meaning of a member

| Member | Source | What is open |
| --- | --- | --- |
| `FlatQuadEffect.unk_20`, `unk_24` | `include/game_effects.h` | Meaning |
| `GameA28B0RouteHeader.unk_04` and its records | `game_A28B0.c` | Meaning |
| `struct126.unk_1B1`, `unk_56`, `unk_7A` | `include/types.h` | Meaning |
| `Game71820Hit` flags in `func_151AA264` | `game_1D6E80.c` | Meaning of the bits |
| `Game131F30Spark.unk_70` | `game_131F30.c` | Which event sends it (`func_15105548`) |
| `Game1AC2F0Tint`, "drawn in this view only" | `game_1AC2F0.c` | Fits the comparison in `func_15182768`; maker not found |
| `Game1BC650CreatePacket.zero` | `include/game_effects.h` | The accumulator, not a zero; the older name stays for now |

## Structures that are probably one

These describe the same bytes in more than one place. They were left apart
because one of the units is in use elsewhere, or because the maker does not
prove that they are the same object.

- `Game1BBFC0Motion` and `Game1BA670Motion`: likely one.
- `Game16DC80Reach`, `Game36680LightAttachment` and `LightPendulum`
  (`effects/light.c`), and `Game40490ObjectExtra`.
- `GameE4070Effect` and `Game196DB0RenderEffect`: the same picture.
- `Game1114C0Payload` and `Game1F1F60Payload`: parts of
  `Game1EF500TrailExt`.
- `SoundSource`, `SoundArrayRecord`, `Game1E73B0SoundRecord` and
  `CameraCameraSoundRecord`: one sound record.
- `Game12F400Animation` and `Game12DAB0BeamState`: one beam payload.
- `Game11CC60Link` and `Game11C2B0Link`: one beam payload.
- `Game144C70VertexState`: a view of `PlacedObject`.
- The `Burst` structures of `game_1E9A30.c` repeat the shared
  `Game127060Burst` types.
