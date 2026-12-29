# Types that are only a reading

The R4 cleanup of December 2026 replaced fixed offsets with structure members.
The ROM proves the offset, width and sign of each access. The types below go
further than that: they name an object whose maker or caller was not traced, or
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
| Sprite rows of `D_80089760` | `game_15D730.c` | Only row 0x1D has a traced maker, `func_151C5F44`; the other bounce rows, 0x1C among them, have none |
| Effects of `game_1E6B10.c` | `game_1E6B10.c` | Makers not traced |
| `ActorBeamEndLink` | `game_12F400.c` | [Maker traced](../names/actor_beam_names.md) to the end sprite in `beam_effect_create_for_actor` |
| `Game15F680TexturePayload` | `game_15F680.c` | Offsets only |
| `func_150AF6E4` | `game_DC6B0.c` | Maker not traced |
| `func_151D4D04` | `game_200930.c` | Maker not traced |
| `GameC1D70Load` | `game_C1D70.c` | Where the loaded data comes from |
| `Game1D6E80Slot.effectA` | `game_1D6E80.c` | Class of the effect |
| Callbacks reached through `D_80082F70`, `D_8008AA70`, `D_8008A0B4` | `game_40490.c`, `game_16EE20.c`, `game_179F30.c` | Callers not traced |
| `func_1516968C` | `game_1944C0.c` | Offsets only |
| `func_15054A0C` | `game_80B80.c` | Offsets only |
| `func_15047004`, `func_150470B0` | `game_71820.c` | Offsets only |
| `func_151D8718` | `game_204660.c` | Offsets only |
| `Game131F30Handle.shape`, owner in `Game131F30Spark` | `game_131F30.c` | The owner is probably `struct178` |
| `Game169510Grow` | `game_169510.c` | Maker not traced |
| `AttachmentTrailState.flares` | `game_100810.c` | [Both traced](../names/attachment_trail_names.md) to flare_beam_effect_create |
| `Game1CC440Attachments` | `game_1CC440.c` | Class of the members; `Game1CC440NodeData` is another view of the same bytes |
| `Game1E37D0RingState.data` | `game_1E37D0.c` | `func_151B7678` reads it as an `EffectOwner`; that holds for the two makers found, but the data is whatever the caller copies |
| `GameE7380Payload` | `game_E7380.c` | No maker passes this callback's number (`func_150BA424`) |
| `GameC2350Owner` | `game_C2350.c` | Callers not traced |
| Effect of `func_150AECCC` | `game_DBA60.c` | Offsets fit `Game1C0840Effect`; no maker with row 10 of `D_8008C9C8` found |
| `GameE7380Payload` for `func_150BA37C` | `game_E7380.c` | No call names its row; the same payload as `func_150BA424` is an assumption |
| `GameAE36CPayload` | `game_DB750.c` | No call with vertex row 21 found |
| `Game1CE2F0SparkDelay` | `game_1CE2F0.c` | No call with expiry row 3 or 4 found |
| `Game1D0840SparkFade` for `func_151A77C0`, `func_151A787C` | `game_1D4AC0.c` | Maker not found; the reads equal those of `func_151A483C` |
| `Game1E5FF0ModelMotion` | `game_1E5FF0.c` | Maker not found; `unk_0C` is a scale if `func_15157918` reads the same payload |
| `f32` payloads of `func_150C0648`, `func_151B9310` | `game_EC420.c`, `game_1E5FF0.c` | Makers not found |
| `ParticleSpreadConfig` in `func_150D64E8` | `game_1028F0.c` | No caller; typed like its twin `func_151BFC40` |
| `Game177480Interpolation` for `func_1514A498`, `func_1514A380` | `game_177480.c` | No call names their rows; typed like row 4 |
| Effect of `func_1516A3F4` | `game_197120.c` | From the table and the offsets; maker not traced |
| `Game1865D0ParticleMotion` for `func_15159594` | `game_1865D0.c` | No maker with row 3 of `D_80089760` found |
| `Game1844C0Transform` behind the effect of `func_15157DC8` | `game_1844C0.c` | No maker with row 5 of `D_8008ADA0` found |
| `Game1C0840Effect` for `func_150B9D8C` | `game_E6A10.c` | No reference to the function in code, data or tables; the type fits every read and the maker `func_150BBB5C` of the same class |
| `BloodScreenDrip` for `func_15134CEC` | `effects/blood.c` | The effect class is proven by the dispatcher `func_15154C90`; no call asks for row 1 of `D_8008ACC8` |
| The parameters in `D_800891D8` | `include/globals.h` | Fit `func_15111AF4` only; the other rows take fewer |
| `struct127` for `func_15142444` | `game_16EE20.c` | No caller; it returns its parameter or the actor of `func_15083E90` and compares `unique_id` |
| `struct127` for `func_151C2E4C`, `func_151C2E94` | `game_1EF500.c` | No caller or table row; offsets 0 and 4 only |
| Local `target` of `func_150641D8` | `game_90840.c` | The ROM shows one more word in the frame, not what it held |

## Meaning of a member

| Member | Source | What is open |
| --- | --- | --- |
| `FlatQuadEffect.unk_20`, `unk_24` | `include/game_effects.h` | Meaning |
| `GameA28B0RouteHeader.records` | `game_A28B0.c` | Meaning |
| `struct126.unk_1B1`, `unk_56`, `unk_7A` | `include/types.h` | Meaning |
| `Game71820Hit` flags in `func_151AA264` | `game_1D6E80.c` | Meaning of the bits |
| `Game131F30Spark.unk_70` | `game_131F30.c` | What the value sent with event 0x38 means (`func_15105548`) |
| `Game1AC2F0Tint`, "drawn in this view only" | `game_1AC2F0.c` | Fits the comparison in `func_15182768`; maker not traced |
| `Game1BC650CreatePacket.zero` | `include/game_effects.h` | The accumulator, not a zero; the older name stays for now |
| `struct197.unk_30`, `unk_34`, `unk_38`, `unk_39` | `include/types.h` | `func_1502D824` suggests track buffers and their second-frame offsets; elsewhere they are only cleared |
| `struct197.unk_0` as a function | `include/types.h` | Comes from the table `D_8008630C`; no call through the member |
| `struct197.unk_20` | `include/types.h` | Meaning |
| `struct126.unk_5A`, `struct127.unk_1DC` | `include/types.h` | Only stored to; sign and meaning |
| `Game83300Move.side` | `include/game_objects.h` | Stored into `gravity` at both uses, so the older name is wrong |
| `Game1EF500TrailExt.accel`, `drift` | `game_1EF500.c` | The tail of the shot and the value it moves towards; the older names say something else |
| `Game1F1F60Hit.normal` | `include/game_collision.h` | `func_1508114C` stores the centre of the sphere there |
| `BloodA24CHeader.tag` | `effects/blood.c` | A count of events 0x45; the older name says something else |

## Structures that are probably one

These describe the same bytes in more than one place. They were left apart
because one of the units is in use elsewhere, or because the maker does not
prove that they are the same object.

- `Game1BBFC0Motion` and `Game1BA670Motion`: likely one.
- `Game16DC80Reach`, `Game36680LightAttachment` and `LightPendulum`
  (`effects/light.c`), and `Game40490ObjectExtra`.
- `GameE4070Effect` and `Game196DB0RenderEffect`: the same picture.
- `Game1F1F60Payload` is `Game1EF500TrailExt`: the trail has callback set 4,
  row 8 of `D_80089F64`, `func_151C4AB0`. `Game1114C0Payload` is probably
  another part of it.
- `SoundSource`, `SoundArrayRecord` and `Game1E73B0SoundRecord`: one sound
  record.
- `ActorBeamAnimation` and `ActorBeamParams`: one beam payload.
- `Game11CC60Link` and `Game11C2B0Link`: one beam payload.
- `Game144C70VertexState`: a view of `PlacedObject`.
- `Game1F1F60Hit` and `HitAEB40`, the record that `func_15081690` fills: the
  signs of 0x56 and 0x5A differ.
- `Game1C0840Effect`, `Game1944C0EffectB8`, `Game168870State`,
  `Game1A6360Drop` and `Game111670Fader`: views of effect type 0xE.
- `Game1944C0SpritePacket`, `Game1B9210EffectPacket`, `GameE8C10EffectPacket`
  and `GameE4550Packet`: what `func_15168800` copies.
- `ActorBeamSurfaceState` and `ActorBeamSurfaceInit`; `ActorBeamChildren`,
  `ActorBeamState` and `ActorBeamParams`.
- `Game128D70Shot` and `Game1EF500TrailExt`.
- `Game3E890Controller` and `Game3E890Motion`.
- `Game11C2B0PartHandle` and `Game1D4E00Curve`: effect type 0x2D.
- `Game11C2B0Glow`: a `TimedEffect` with a `Game11C2B0Pair`.
- `Game1B9210Emitter` and `Game1B8F40Effect`: effect type 0x1F.
- `struct108`: `GameA9820Owner`, `Game14D110Camera` and `Game14D110State` are
  views of it.
- `Game1CC440State`: a `TrailEffect` in other functions of its unit.
- `BeamSprayEffect` and `GameF8590SprayEffect`: one 0x130-byte effect; the
  second has 4 bytes too many at the end.
- `BloodSpray` (`effects/blood.c`): a view of `BloodSprayEffect`.
- `Game15D730Particle`, `Game15F680TransformState`, `Game169510Effect`,
  `Game1765E0Effect`, `Game1765E0DispatchState` and
  `Game1844C0RenderActor`: older names of the shared effect classes, used in
  the callback tables of `include/globals.h`.
- `Game6A3D0Resource` and `GameA28B0RouteHeader`: the 0x10 bytes before a
  model's `AnimationRoute` table.
- `Game58F80Anim`: a view of `struct197`.
