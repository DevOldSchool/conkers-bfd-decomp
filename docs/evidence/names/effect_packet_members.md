# Members of the effect packets

[Names for approval](descriptive_name_candidates.md) · [Recorded names](README.md)

**None is applied.** The constructors below copy the packet that a caller
fills into the effect they make, at a fixed offset, or read every member of it
in one place. A packet member therefore *is* the effect member at that offset
plus the copy offset, and `include/game_effects.h` already names those. The
struct layouts come from the compiler's record dump, not from the names.

2093 members of 188 structs; 119 of them stand in files that hold a pending
function ("waits"). `(!)` marks 26 names that the struct already uses for
another member; those need a look at the existing name first, because one of
the two is wrong or too general.

Members keep their type. Three floats that hold a vector become `positionX`,
`positionY`, `positionZ`; one `Vec3f` becomes `position`.

## `SpriteEffect`

`func_15130280`, `func_15130374` copy 0x70 bytes to 0x10 of a `SpriteEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `CharacterFlamethrowerSmokeParticle` | game/effects/characterflamethrower.c | `unk_C` → `frame`, `unk_10` → `frameSpeed`, `unk_1E` → `fadeTime`, `unk_20` → `fadeRate`, `unk_54` → `gravity`, `unk_5C` → `visibility`, `unk_66` → `viewMask`, `unk_68` → `minSize`, `unk_6C` → `maxSize` |
| `Game1028F0Particle` | game/game_1028F0.c | `unk_0C` → `frame`, `unk_10` → `frameSpeed`, `unk_1E` → `fadeTime`, `unk_20` → `fadeRate`, `unk_54` → `gravity`, `unk_5C` → `visibility`, `unk_66` → `viewMask`, `unk_68` → `minSize`, `unk_6C` → `maxSize` |
| `Game105FC0SparkDescriptor` | game/game_105FC0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocity`, `unk_5C` → `visibility`, `field65` → `callbackSet`, `unk_66` → `viewMask` |
| `Game10E510Descriptor` | game/game_10E510.c | `field8` → `modes`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `field58` → `flags` (!), `field5C` → `visibility`, `field65` → `callbackSet` |
| `GameE8470Descriptor` | game/game_113D60.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet` |
| `Game116D40Spawn` | game/game_116D40.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field3C` → `offset`, `field48` → `velocity`, `field54` → `gravity`, `field58` → `flags`, `field5C` → `visibility` |
| `GameEC6B0Packet` | game/game_1199D0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field65` → `callbackSet` |
| `Game11D830EffectInitPacket` | game/game_11D830.c | `field_C` → `frame`, `field_10` → `frameSpeed`, `field_1E` → `fadeTime`, `field_20` → `fadeRate`, `field_54` → `gravity`, `field_5C` → `visibility`, `field_66` → `viewMask`, `field_68` → `minSize`, `field_6C` → `maxSize` |
| `Game122B60SparkPacket` | game/game_122B60.c | `field_C` → `frame`, `field_10` → `frameSpeed`, `field_1E` → `fadeTime`, `field_20` → `fadeRate`, `field_54` → `gravity`, `field_5C` → `visibility`, `byte66` → `viewMask`, `field_68` → `minSize`, `field_6C` → `maxSize` |
| `Game124260Descriptor` | game/game_124260.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `field58` → `flags` (!), `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask`, `field68` → `minSize`, `field6C` → `maxSize` |
| `Game125A50Smoke` | game/game_125A50.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask`, `field68` → `minSize`, `field6C` → `maxSize` |
| `Game12DAB0ParticleDescriptor` | game/game_12DAB0.c | `field08` → `modes`, `field0C` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `field58` → `flags` (!), `field5C` → `visibility`, `field65` → `callbackSet` |
| `Game130240Descriptor` | game/game_130240.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `field58` → `flags` (!), `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask` |
| `Game133190EndpointDescriptor` | game/game_133190.c | `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask`, `field68` → `minSize`, `field6C` → `maxSize` |
| `Game135780SpawnPacket` | game/game_135780.c | `wordC` → `frame`, `word10` → `frameSpeed`, `byte14` → `red`, `byte15` → `green`, `byte16` → `blue`, `byte17` → `colorAlpha`, `byte18` → `red2`, `byte19` → `green2`, `byte1A` → `blue2`, `byte1B` → `alpha`, `byte1C` → `intensity`, `byte1D` → `texture`, `short1E` → `fadeTime`, `short20` → `fadeRate`, `float3C` → `offsetX`, `float40` → `offsetY`, `float44` → `offsetZ`, `float48` → `velocityX`, `float4C` → `velocityY`, `float50` → `velocityZ`, `float54` → `gravity`, `flags58` → `flags` (!), `word5C` → `visibility`, `mode65` → `callbackSet` |
| `Game1368C0EmitterSpawn` | game/game_1368C0.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field54` → `gravity`, `field58` → `flags`, `field5C` → `visibility` |
| `Game173D40Particle` | game/game_173D40.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `Game1865D0AB88Descriptor` | game/game_1865D0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet` |
| `Game1BA1D0Spawn` | game/game_1BA1D0.c | `word0C` → `frame`, `word10` → `frameSpeed`, `byte1C` → `intensity`, `byte1D` → `texture`, `short1E` → `fadeTime`, `short20` → `fadeRate`, `unused5C` → `visibility`, `byte65` → `callbackSet`, `unused66` → `viewMask` |
| `Game1BF090Spawn` | game/game_1BF090.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1E` → `fadeTime`, `field20` → `fadeRate` |
| `Game1C02A0Particle` | game/game_1C02A0.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `Game1CE2F0Particle` | game/game_1CE2F0.c (waits) | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field54` → `gravity`, `flags58` → `flags` (!), `unk_5C` → `visibility`, `field65` → `callbackSet`, `unk_66` → `viewMask` |
| `Game1D0840EmitterPacket` | game/game_1D0840.c | `field08` → `modes`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `flags58` → `flags` |
| `Game1DCA70Particle` | game/game_1DCA70.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `Game1DEF60Billboard` | game/game_1DEF60.c | `field0C` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offset`, `field54` → `gravity`, `flags58` → `flags` (!), `field5C` → `visibility` |
| `Game1E37D0ParticleSpawn` | game/game_1E37D0.c (waits) | `zeroC` → `frame`, `zero10` → `frameSpeed`, `zero54` → `gravity`, `field5C` → `visibility`, `zero65` → `callbackSet`, `unk_66` → `viewMask` |
| `Game1E58B0ActorDescriptor` | game/game_1E58B0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field30` → `position`, `field3C` → `offset`, `field48` → `velocity`, `field54` → `gravity`, `field58` → `flags`, `field5C` → `visibility`, `field66` → `viewMask` |
| `Game1E9A30Particle` | game/game_1E9A30.c | `zeroC` → `frame`, `zero10` → `frameSpeed`, `unused5C` → `visibility`, `field65` → `callbackSet` |
| `Game1EF500EmitterSpawn` | game/game_1EF500.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field54` → `gravity`, `field58` → `flags`, `field5C` → `visibility` |
| `Game1FC830SparkPacket` | game/game_1FC830.c | `unk_08` → `modes`, `unk_0A` → `timer`, `unk_0C` → `frame`, `unk_10` → `frameSpeed`, `unk_14` → `red`, `unk_15` → `green`, `unk_16` → `blue`, `unk_17` → `colorAlpha`, `unk_18` → `red2`, `unk_19` → `green2`, `unk_1A` → `blue2`, `unk_1B` → `alpha`, `unk_1C` → `intensity`, `unk_1D` → `texture`, `unk_1E` → `fadeTime`, `unk_20` → `fadeRate`, `unk_28` → `halfWidth`, `unk_2C` → `halfHeight`, `unk_58` → `flags` (!), `unk_5C` → `visibility`, `unk_65` → `callbackSet`, `unk_66` → `viewMask`, `unk_68` → `minSize`, `unk_6C` → `maxSize` |
| `Game200930TrailDescriptor` | game/game_200930.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field30` → `positionX`, `field34` → `positionY`, `field38` → `positionZ`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field54` → `gravity`, `field58` → `flags`, `field65` → `callbackSet` |
| `Game1DC034Packet` | game/game_2062D0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask`, `field68` → `minSize`, `field6C` → `maxSize` |
| `Game209B50SpawnPacket` | game/game_209B50.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field65` → `callbackSet` |
| `Game39750Spark` | game/game_39750.c | `wordC` → `frame`, `word10` → `frameSpeed`, `byte1C` → `intensity`, `byte1D` → `texture` |
| `GameAF328Packet` | game/game_DC6B0.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field65` → `callbackSet` |
| `GameDF2D0Descriptor` | game/game_DF2D0.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet` |
| `GameE2E00Spawn` | game/game_E2E00.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field54` → `gravity`, `field58` → `flags`, `field5C` → `visibility` |
| `GameE4FF0Descriptor` | game/game_E4FF0.c | `field8` → `modes`, `fieldA` → `timer`, `fieldC` → `frame`, `field10` → `frameSpeed`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field54` → `gravity`, `field58` → `flags` (!), `field5C` → `visibility`, `field65` → `callbackSet` |
| `GameE8C10Smoke` | game/game_E8C10.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field28` → `halfWidth`, `field2C` → `halfHeight`, `field3C` → `offset`, `field54` → `gravity`, `field5C` → `visibility`, `field65` → `callbackSet`, `field66` → `viewMask`, `field68` → `minSize`, `field6C` → `maxSize` |
| `GameEDE60Packet` | game/game_EDE60.c | `field08` → `modes`, `field0A` → `timer`, `field0C` → `frame`, `field10` → `frameSpeed`, `field14` → `red`, `field15` → `green`, `field16` → `blue`, `field17` → `colorAlpha`, `field18` → `red2`, `field19` → `green2`, `field1A` → `blue2`, `field1B` → `alpha`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field3C` → `offsetX`, `field40` → `offsetY`, `field44` → `offsetZ`, `field48` → `velocityX`, `field4C` → `velocityY`, `field50` → `velocityZ`, `field65` → `callbackSet` |
| `GameF5D80Particle` | game/game_F5D80.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `GameF8590Particle` | game/game_F8590.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `GameF9430Particle` | game/game_F9430.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |
| `GameFB060Particle` | game/game_FB060.c | `fieldC` → `frame`, `field10` → `frameSpeed`, `field1C` → `intensity`, `field1D` → `texture`, `field1E` → `fadeTime`, `field20` → `fadeRate`, `field54` → `gravity`, `flags58` → `flags` (!) |

## `ModelEffect`

`func_1513264C`, `func_15132A4C` copy 0x7C bytes to 0x10 of a `ModelEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `BloodParticlePacket` | game/effects/blood.c (waits) | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `SightSpawnDescriptor` | game/effects/effects_sight.c | `field58` → `callbackSet`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1028F0Fragment` | game/game_1028F0.c | `unk_40` → `rotationSpeedX`, `unk_44` → `rotationSpeedY`, `unk_48` → `rotationSpeedZ`, `unk_4C` → `gravity`, `unk_50` → `flags`, `unk_54` → `timer`, `unk_58` → `callbackSet`, `unk_5C` → `visibility`, `unk_60` → `alpha`, `unk_72` → `fadeTime`, `unk_74` → `fadeRate`, `unk_78` → `soundHandle` |
| `Game10C170Packet` | game/game_10C170.c | `unk_10` → `rotation`, `unk_1C` → `scaleX`, `unk_20` → `scaleY`, `unk_24` → `scaleZ`, `unk_34` → `velocityX`, `unk_38` → `velocityY`, `unk_3C` → `velocityZ`, `unk_40` → `rotationSpeedX`, `unk_44` → `rotationSpeedY`, `unk_48` → `rotationSpeedZ`, `unk_4C` → `gravity`, `unk_50` → `flags`, `unk_54` → `timer`, `unk_58` → `callbackSet`, `unk_5C` → `visibility`, `unk_60` → `alpha`, `unk_6C` → `actor`, `unk_70` → `actorKey`, `unk_72` → `fadeTime`, `unk_74` → `fadeRate`, `unk_78` → `soundHandle` |
| `Game111670Effect` | game/game_111A00.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game115F30Particle` | game/game_113D60.c | `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field58` → `callbackSet`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game116D40Burst` | game/game_116D40.c | `scalar4C` → `gravity`, `byte58` → `callbackSet`, `word5C` → `visibility`, `value72` → `fadeTime`, `value74` → `fadeRate` |
| `Game1188E0Particle` | game/game_1188E0.c | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game125A50Debris` | game/game_125A50.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game150400Particle` | game/game_17CAF0.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game154884Descriptor` | game/game_17CAF0.c | `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1B81D0Particle` | game/game_1B81D0.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1B81D0SplashParticle` | game/game_1B81D0.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1D43B0Desc` | game/game_1D43B0.c | `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1E30A0Spawn` | game/game_1E30A0.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey` |
| `Game1E6260Particle` | game/game_1E6260.c | `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field58` → `callbackSet`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game1E73B0Particle` | game/game_1E73B0.c (waits) | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `Game1EC390Spawn` | game/game_1EC390.c | `zero10` → `rotationX`, `zero18` → `rotationZ`, `zero6C` → `actor`, `zero70` → `actorKey` |
| `Game1FC830ImpactParticle` | game/game_1FC830.c | `unk_1C` → `scale` (!), `unk_72` → `fadeTime`, `unk_74` → `fadeRate` |
| `Game200930TransformPacket` | game/game_200930.c | `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `Game3F670Packet` | game/game_3F670.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameDC6B0Packet` | game/game_DC6B0.c | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `GameE4FF0Particle` | game/game_E4FF0.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameE8710Packet` | game/game_E8710.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameE8C10Particle` | game/game_E8C10.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameE8C10Spawn` | game/game_E8C10.c | `field40` → `rotationSpeed`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate`, `field78` → `soundHandle` |
| `GameEEE70SpawnPacket` | game/game_EEE70.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameF5D80Burst` | game/game_F5D80.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field6C` → `actor`, `field70` → `actorKey` |
| `GameF5D80EffectPacket` | game/game_F5D80.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameF8590EffectPacket` | game/game_F8590.c | `field10` → `rotationX`, `field14` → `rotationY`, `field18` → `rotationZ`, `field1C` → `scaleX`, `field20` → `scaleY`, `field24` → `scaleZ`, `field28` → `positionX`, `field2C` → `positionY`, `field30` → `positionZ`, `field34` → `velocityX`, `field38` → `velocityY`, `field3C` → `velocityZ`, `field40` → `rotationSpeedX`, `field44` → `rotationSpeedY`, `field48` → `rotationSpeedZ`, `field4C` → `gravity`, `field50` → `flags`, `field54` → `timer`, `field58` → `callbackSet`, `field5C` → `visibility`, `field60` → `alpha`, `field6C` → `actor`, `field70` → `actorKey`, `field72` → `fadeTime`, `field74` → `fadeRate` |
| `GameF9430TransformParticle` | game/game_F9430.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field6C` → `actor`, `field70` → `actorKey` |
| `GameFB060TransformParticle` | game/game_FB060.c | `field4C` → `gravity`, `field58` → `callbackSet`, `field5C` → `visibility`, `field6C` → `actor`, `field70` → `actorKey` |

## `BeamEffect`

`func_1513D2F0`, `func_1513D524`, `func_1513D594`, `func_151407D0` (`arg2`) copy 0x58 bytes to 0x18 of a `BeamEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `CharacterFlamethrowerFlamePacket` | game/effects/characterflamethrower.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field44` → `alpha`, `field45` → `intensity` |
| `Sight8FCCDescriptor` | game/effects/effects_sight.c | `field14` → `width`, `field18` → `height` |
| `Game100810EffectDescriptor` | game/game_100810.c | `field14` → `width`, `field18` → `height`, `field4C` → `viewMask` |
| `Game108320BeamPacket` | game/game_108320.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity` |
| `Game108320SpawnConfig` | game/game_108320.c | `field_00` → `texture`, `field_02` → `modes`, `field_04` → `timer`, `field_08` → `frame`, `field_0C` → `frameSpeed`, `field_40` → `flags`, `field_44` → `alpha`, `field_45` → `intensity` |
| `Game10BC70SpawnPacket` | game/game_10BC70.c | `field0` → `texture`, `field1` → `callbackSet`, `field2` → `modes`, `field4` → `timer`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field40` → `flags`, `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `Game113480Packet` | game/game_113480.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field44` → `alpha`, `field45` → `intensity` |
| `Game11C2B0Spawn` | game/game_11C2B0.c | `unk_00` → `texture`, `unk_01` → `callbackSet`, `unk_02` → `modes`, `unk_04` → `timer`, `unk_08` → `frame`, `unk_0C` → `frameSpeed`, `unk_10` → `red`, `unk_11` → `green`, `unk_12` → `blue`, `unk_13` → `colorAlpha`, `unk_14` → `width`, `unk_18` → `height`, `unk_1C` → `position`, `unk_40` → `flags`, `unk_44` → `alpha`, `unk_45` → `intensity`, `unk_48` → `visibility`, `unk_4C` → `viewMask`, `unk_54` → `fadeTime`, `unk_56` → `fadeRate` |
| `Game11D030SpawnDescriptor` | game/game_11D030.c | `field14` → `width`, `field18` → `height` |
| `Game11FF10Spawn` | game/game_11FF10.c | `field0` → `texture`, `field1` → `callbackSet`, `field2` → `modes`, `field4` → `timer`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field40` → `flags`, `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `GameF81BCPacket` | game/game_124920.c | `field1` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime` |
| `Game127060BurstEffect` | game/game_127060.c | `field08` → `frame`, `field0C` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field1C` → `position`, `field40` → `flags` (!), `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask` |
| `Game12A460Packet` | game/game_12A460.c | `unk_0` → `texture`, `unk_1` → `callbackSet`, `unk_2` → `modes`, `unk_4` → `timer`, `unk_8` → `frame`, `unk_C` → `frameSpeed`, `unk_40` → `flags`, `unk_44` → `alpha`, `unk_45` → `intensity`, `unk_48` → `visibility`, `unk_4C` → `viewMask`, `unk_54` → `fadeTime`, `unk_56` → `fadeRate` |
| `Game12C1E0Particle` | game/game_12C1E0.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask` |
| `Game12DAB0Descriptor` | game/game_12DAB0.c | `field14` → `width`, `field18` → `height` |
| `Game12FDD0Effect` | game/game_12FDD0.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field1C` → `position`, `field40` → `flags` (!), `field44` → `alpha`, `field45` → `intensity`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `Game169510EffectDescriptor` | game/game_169510.c | `unk_01` → `callbackSet`, `unk_04` → `timer`, `unk_14` → `width`, `unk_54` → `fadeTime` |
| `Game176A00Packet` | game/game_176A00.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity` |
| `Game1BA670Packet` | game/game_1BA670.c | `unk_1` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity`, `unk_4C` → `viewMask` |
| `Game1BDC20Packet` | game/game_1BDC20.c | `unk_1` → `callbackSet`, `unk_8` → `frame`, `unk_C` → `frameSpeed`, `unk_44` → `alpha`, `unk_45` → `intensity`, `unk_4C` → `viewMask` |
| `Game1CBE20SpawnPacket` | game/game_1CBE20.c | `field0` → `texture`, `field1` → `callbackSet`, `field2` → `modes`, `field4` → `timer`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field40` → `flags`, `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `Game1D3420Spawn` | game/game_1D2B10.c | `unused50` → `viewMask`, `unk_54` → `fadeTime`, `unk_56` → `fadeRate` |
| `Game1DD500SparkPacket` | game/game_1DD500.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity` |
| `Game1E6260Beam` | game/game_1E6260.c | `field01` → `callbackSet`, `reserved0` → `frame`, `reserved1` → `frameSpeed`, `unk_54` → `fadeTime` |
| `Game1E9A30BurstEffect` | game/game_1E9A30.c | `field08` → `frame`, `field0C` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field1C` → `position`, `field40` → `flags` (!), `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask` |
| `Game1EF500TrailSpawn` | game/game_1EF500.c | `field00` → `texture`, `field01` → `callbackSet`, `field02` → `modes`, `field04` → `timer`, `field08` → `frame`, `field0C` → `frameSpeed`, `field10` → `red`, `field11` → `green`, `field12` → `blue`, `field13` → `colorAlpha`, `field14` → `width`, `field18` → `height`, `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `Game1FBB80Packet` | game/game_1FBB80.c | `field00` → `texture`, `field01` → `callbackSet`, `field02` → `modes`, `field04` → `timer`, `field08` → `frame`, `field0C` → `frameSpeed`, `field10` → `red`, `field11` → `green`, `field12` → `blue`, `field13` → `colorAlpha`, `field14` → `width`, `field18` → `height`, `flags40` → `flags`, `field44` → `alpha`, `field45` → `intensity` |
| `Game1DAB58Packet` | game/game_2062D0.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field40` → `flags` (!), `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `Game39750Effect` | game/game_39750.c | `field08` → `frame`, `field0C` → `frameSpeed`, `field40` → `flags` (!), `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility` |
| `Game3E890Effect` | game/game_3E890.c | `field08` → `frame`, `field0C` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field40` → `flags`, `field44` → `alpha` (!), `field45` → `intensity`, `field48` → `visibility`, `unk_4C` → `viewMask` |
| `Game40490SceneDescriptor` | game/game_40490.c | `field08` → `frame`, `field0C` → `frameSpeed`, `unk_4C` → `viewMask` |
| `GameE5E90Descriptor` | game/game_E5E90.c | `field01` → `callbackSet`, `field08` → `frame`, `field0C` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `GameE6A10Descriptor` | game/game_E6A10.c | `field01` → `callbackSet`, `field08` → `frame`, `field0C` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity`, `field54` → `fadeTime`, `field56` → `fadeRate` |
| `GameFA360Packet` | game/game_FA360.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field44` → `alpha`, `field45` → `intensity` |
| `GameFFBA0Spawn` | game/game_FFBA0.c | `field0` → `texture`, `field1` → `callbackSet`, `field2` → `modes`, `field4` → `timer`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field14` → `width`, `field18` → `height`, `field40` → `flags`, `field44` → `alpha`, `field45` → `intensity`, `field48` → `visibility`, `field4C` → `viewMask`, `field54` → `fadeTime`, `field56` → `fadeRate` |

## `QuadEffect`

`func_1513C350`, `func_1513C650`, `func_1513C73C` copy 0x28 bytes to 0x18 of a `QuadEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `Game115F30Effect` | game/game_113D60.c | `field0` → `flags`, `field4` → `timer`, `field6` → `texture`, `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `Game12FDD0Particle` | game/game_12FDD0.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `Game141F78Packet` | game/game_16EE20.c (waits) | `value` → `timer`, `zero7` → `callbackSet`, `zero8` → `frame`, `zeroC` → `frameSpeed` |
| `Game1D2B10Effect` | game/game_1D2B10.c | `field7` → `callbackSet`, `field8` → `frame`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field20` → `viewMask`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `Game1D6570Particle` | game/game_1D6570.c | `field0` → `flags`, `field4` → `timer`, `field6` → `texture`, `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha` |
| `Game1D6E80GlowDescriptor` | game/game_1D6E80.c | `field0` → `flags`, `field4` → `timer`, `field6` → `texture`, `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `Game1EF500ImpactEffect` | game/game_1EF500.c | `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field20` → `viewMask`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `Game1DBCBCPacket` | game/game_2062D0.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field20` → `viewMask`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `GameE7380Particle` | game/game_E7380.c | `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `GameBABE0Packet` | game/game_E8090.c | `field_0` → `flags`, `field_4` → `timer`, `field_6` → `texture`, `field_7` → `callbackSet`, `field_8` → `frame`, `field_C` → `frameSpeed`, `field_10` → `alpha`, `field_11` → `intensity`, `field_12` → `red`, `field_13` → `green`, `field_14` → `blue`, `field_15` → `colorAlpha`, `field_20` → `viewMask` |
| `GameF3270ParticleDescriptor` | game/game_F3270.c | `field0` → `flags`, `field4` → `timer`, `field6` → `texture`, `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |
| `GameF3BA0ParticleDescriptor` | game/game_F3BA0.c | `field0` → `flags`, `field4` → `timer`, `field6` → `texture`, `field7` → `callbackSet`, `field8` → `frame`, `fieldC` → `frameSpeed`, `field10` → `alpha`, `field11` → `intensity`, `field12` → `red`, `field13` → `green`, `field14` → `blue`, `field15` → `colorAlpha`, `field22` → `fadeTime`, `field24` → `fadeRate` |

## `ScreenEffect`

`func_1515548C` copies 0x58 bytes to 0x10 of a `ScreenEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `SightCrosshairSpawn` | game/effects/effects_sight.c | `arg1` → `env0`, `arg2` → `env1`, `arg3` → `env2`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view`, `field48` → `scaleS`, `field4C` → `scaleT`, `field50` → `offsetS`, `field54` → `offsetT` |
| `SightPanelSpawn` | game/effects/effects_sight.c | `arg1` → `env0`, `arg2` → `env1`, `arg3` → `env2`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view`, `field48` → `scaleS`, `field4C` → `scaleT`, `field50` → `offsetS`, `field54` → `offsetT` |
| `SightTwinSpawn` | game/effects/effects_sight.c | `value_0C` → `halfHeight`, `value_16` → `fadeTime`, `value_18` → `fadeRate`, `value_1E` → `env3`, `value_1F` → `prim0`, `value_20` → `prim1`, `value_21` → `prim2`, `value_22` → `prim3`, `value_24` → `renderFlags`, `value_28` → `geometrySet`, `value_2C` → `geometryClear`, `value_30` → `renderMode`, `value_34` → `combineMode`, `value_38` → `renderFlags2`, `value_3C` → `renderFlags3`, `value_40` → `primMode`, `value_41` → `envMode`, `value_44` → `view`, `value_48` → `scaleS`, `value_4C` → `scaleT`, `value_50` → `offsetS`, `value_54` → `offsetT` |
| `Game114740Rectangle` | game/game_113D60.c | `field16` → `fadeTime`, `field18` → `fadeRate`, `field1B` → `env0`, `field1C` → `env1`, `field1D` → `env2`, `field1E` → `env3`, `field1F` → `prim0`, `field20` → `prim1`, `field21` → `prim2`, `field22` → `prim3`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view` |
| `Game114B80Rectangle` | game/game_113D60.c | `field16` → `fadeTime`, `field18` → `fadeRate`, `field1B` → `env0`, `field1C` → `env1`, `field1D` → `env2`, `field1E` → `env3`, `field1F` → `prim0`, `field20` → `prim1`, `field21` → `prim2`, `field22` → `prim3`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view` |
| `Game128D70Sprite` | game/game_128D70.c | `field10` → `texture`, `field16` → `fadeTime`, `field18` → `fadeRate`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode` |
| `Game182140SpritePacket` | game/game_182140.c (waits) | `unk_16` → `fadeTime` |
| `Game1EC390Sprite` | game/game_1EC390.c | `field16` → `fadeTime`, `field18` → `fadeRate`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view`, `field48` → `scaleS`, `field4C` → `scaleT`, `field50` → `offsetS`, `field54` → `offsetT` |
| `GameDC6B0SmokePacket` | game/game_DC6B0.c | `field16` → `fadeTime`, `field18` → `fadeRate`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view` |
| `GameFC9E0SpawnPacket` | game/game_FC9E0.c | `field16` → `fadeTime`, `field18` → `fadeRate`, `field24` → `renderFlags`, `field28` → `geometrySet`, `field2C` → `geometryClear`, `field30` → `renderMode`, `field34` → `combineMode`, `field38` → `renderFlags2`, `field3C` → `renderFlags3`, `field40` → `primMode`, `field41` → `envMode`, `field44` → `view`, `field48` → `scaleS`, `field4C` → `scaleT`, `field50` → `offsetS`, `field54` → `offsetT` |

## `TrailEffect`

`func_15147A80`, `func_15147DA0`, `func_1515C2F0` copy 0x1C bytes to 0x10 of a `TrailEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `CharacterFlamethrowerJetSpawn` | game/effects/characterflamethrower.c | `unkC` → `timer`, `unkE` → `flags`, `unk10` → `callbackSet`, `unk15` → `capacity` |
| `Game11D030Emission` | game/game_11D030.c | `fieldE` → `flags`, `field10` → `callbackSet` |
| `Game1B6DB0Spawn` | game/game_1B6DB0.c | `field0E` → `flags`, `field10` → `callbackSet` |
| `Game1CC440Spawn` | game/game_1CC440.c (waits) | `field15` → `capacity` |
| `Game1E73B0Spawn` | game/game_1E73B0.c (waits) | `field15` → `capacity` |
| `Game204660Spawn` | game/game_204660.c | `fieldC` → `timer`, `fieldE` → `flags`, `field10` → `callbackSet`, `field15` → `capacity` |
| `GameDBA60Spawn` | game/game_DBA60.c | `field0E` → `flags`, `field10` → `callbackSet` |
| `GameDC360Spawn` | game/game_DC360.c | `field0E` → `flags`, `field10` → `callbackSet` |

## `TrailMotion`

`func_15147DA0` (`arg1`) copies 0x20 bytes to 0x0 of a `TrailMotion`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `Game175250SecondaryPacket` | game/game_175250.c | `value0` → `width`, `value1` → `velocityX`, `value2` → `velocityY`, `value3` → `velocityZ`, `value4` → `gravity` |
| `Game1B6DB0Motion` | game/game_1B6DB0.c | `field18` → `flags`, `field19` → `texture`, `field1A` → `intensity`, `field1C` → `fadeOutStart`, `field1E` → `fadeOutRate` |
| `GameDBA60Motion` | game/game_DBA60.c | `field18` → `flags`, `field19` → `texture`, `field1A` → `intensity` |
| `GameDC360Motion` | game/game_DC360.c | `field18` → `flags`, `field19` → `texture`, `field1A` → `intensity` |
| `GameE1280TrailParameters` | game/game_E1280.c | `unused1C` → `fadeOutStart` |

## `TrailMotion` render flags

`func_15147DA0` (`arg11`) copies 0x20 bytes to 0x28 of a `TrailMotion`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `Game1B6DB0Options` | game/game_1B6DB0.c | `field00` → `renderFlags`, `field04` → `geometrySet`, `field08` → `geometryClear`, `field0C` → `renderMode`, `field10` → `combineMode`, `field14` → `renderFlags2`, `field18` → `renderFlags3`, `field1C` → `primMode`, `field1D` → `envMode` |
| `GameDBA60Options` | game/game_DBA60.c | `field00` → `renderFlags`, `field04` → `geometrySet`, `field08` → `geometryClear`, `field0C` → `renderMode`, `field10` → `combineMode`, `field14` → `renderFlags2`, `field18` → `renderFlags3`, `field1C` → `primMode`, `field1D` → `envMode` |
| `GameDC360Options` | game/game_DC360.c | `field00` → `renderFlags`, `field04` → `geometrySet`, `field08` → `geometryClear`, `field0C` → `renderMode`, `field10` → `combineMode`, `field14` → `renderFlags2`, `field18` → `renderFlags3`, `field1C` → `primMode`, `field1D` → `envMode` |

## `Game1944C0MovingEffect`

`func_15167D84` copies 0x38 bytes to 0x10 of a `Game1944C0MovingEffect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `GameE4E04Packet` | game/game_111A00.c | `field0C` → `frame`, `field0E` → `step`, `field1F` → `callback`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field28` → `lifetime`, `field2A` → `fade`, `field34` → `flags` |
| `EffectDescriptor193E50` | game/game_193E50.c | `field0C` → `frame`, `field0E` → `step`, `field16` → `vx`, `field18` → `vz`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field28` → `lifetime`, `field2A` → `fade`, `field34` → `flags` |
| `Game1A1B40Effect` | game/game_1A1B40.c | `fieldC` → `frame`, `fieldE` → `step`, `field16` → `vx`, `field18` → `vz`, `field20` → `vy`, `field22` → `gravity`, `field28` → `lifetime`, `field2A` → `fade`, `field34` → `flags` |
| `Game1B9F30Packet` | game/game_1B9F30.c | `fieldC` → `frame`, `fieldE` → `step`, `field16` → `vx`, `field18` → `vz`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field28` → `lifetime`, `field34` → `flags` |
| `Game1CE2F0SparkEmit` | game/game_1CE2F0.c (waits) | `fieldC` → `frame`, `field16` → `vx`, `field18` → `vz`, `unk_1F` → `callback`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field2A` → `fade`, `field2C` → `red`, `field2D` → `green`, `field2E` → `blue`, `field2F` → `alpha`, `field30` → `env0`, `field31` → `env1`, `field32` → `env2`, `flags34` → `flags` (!) |
| `Game1CE2F0SparkTrailEmit` | game/game_1CE2F0.c (waits) | `fieldC` → `frame`, `field16` → `vx`, `field18` → `vz`, `unk_1F` → `callback`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field2A` → `fade`, `field2C` → `red`, `field2D` → `green`, `field2E` → `blue`, `field2F` → `alpha`, `field30` → `env0`, `field31` → `env1`, `field32` → `env2`, `flags34` → `flags` (!) |
| `GameDBA60Particle` | game/game_DBA60.c | `field0C` → `frame`, `field0E` → `step`, `field16` → `vx`, `field18` → `vz`, `field1C` → `fx`, `field1D` → `fz`, `field1E` → `fy`, `field20` → `vy`, `field22` → `gravity`, `field24` → `scaleX`, `field26` → `scaleY`, `field28` → `lifetime`, `field2A` → `fade`, `field30` → `env0`, `field31` → `env1`, `field32` → `env2`, `field34` → `flags` |

## `Game205C90Effect`

`func_151D8868` copies 8 bytes to 0xE of a `Game205C90Effect`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `CharacterFlamethrowerFlashEvent` | game/effects/characterflamethrower.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |
| `Game114740Event` | game/game_113D60.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |
| `Game1188E0Event` | game/game_1188E0.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |
| `Game125A50Event` | game/game_125A50.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |
| `Game127060Event` | game/game_127060.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |
| `Game1F3780EventPacket` | game/game_1F3780.c | `field4` → `strength`, `field5` → `viewMask`, `field6` → `updateCallback` |

## `Game152190Config`

`func_15152190` reads each member as `rand % (range + 1) + base`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `BeeCavernSecondary` | game/effects/effects_sfx_w1_bee_cavern.c | `field24` → `gravityBase`, `field28` → `gravityRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange` |
| `GameF1D10Burst` | game/game_11D830.c | `field1C` → `speedBase`, `field20` → `speedRange`, `field24` → `gravityBase`, `field28` → `gravityRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange` |
| `Game130B40Params` | game/game_130B40.c | `field_0` → `countBase`, `field_4` → `countRange`, `field_8` → `position`, `field_14` → `yawBase`, `field_16` → `yawRange`, `field_18` → `pitchBase`, `field_1A` → `pitchRange`, `field_1C` → `speedBase`, `field_20` → `speedRange`, `field_24` → `gravityBase`, `field_28` → `gravityRange`, `field_2C` → `lifeBase`, `field_2E` → `lifeRange`, `field_30` → `sizeBase`, `field_34` → `sizeRange`, `field_38` → `spinRange` |
| `Game1355D0Packet` | game/game_1355D0.c | `field00` → `countBase`, `field04` → `countRange`, `field14` → `yawBase`, `field16` → `yawRange`, `field18` → `pitchBase`, `field1A` → `pitchRange`, `field1C` → `speedBase`, `field20` → `speedRange`, `field24` → `gravityBase`, `field28` → `gravityRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange` |
| `Game1CBE20ParticleConfig` | game/game_1CBE20.c | `field_00` → `countBase`, `field_04` → `countRange`, `field_14` → `yawBase`, `field_16` → `yawRange`, `field_18` → `pitchBase`, `field_1A` → `pitchRange`, `field_1C` → `speedBase`, `field_20` → `speedRange`, `field_24` → `gravityBase`, `field_28` → `gravityRange`, `field_2C` → `lifeBase`, `field_2E` → `lifeRange`, `field_30` → `sizeBase`, `field_34` → `sizeRange`, `field_38` → `spinRange` |
| `Game981E0SmokeConfig` | game/game_981E0.c (waits) | `zero14` → `yawBase`, `value0` → `sizeBase`, `value1` → `sizeRange`, `value2` → `spinRange` |
| `GameDC6B0Emission` | game/game_DC6B0.c | `field24` → `gravityBase`, `field28` → `gravityRange` |
| `GameDDB60Emitter` | game/game_DDB60.c | `field1C` → `speedBase`, `field20` → `speedRange`, `field24` → `gravityBase`, `field28` → `gravityRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange` |
| `GameEC420Burst` | game/game_EC420.c | `field00` → `countBase`, `field04` → `countRange`, `field14` → `yawBase`, `field16` → `yawRange`, `field18` → `pitchBase`, `field1A` → `pitchRange`, `field1C` → `speedBase`, `field20` → `speedRange`, `field24` → `gravityBase`, `field28` → `gravityRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange` |

## `Game152B38Config`

`func_15152B38` reads each member as `rand % (range + 1) + base`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `Game11D830EffectPacket` | game/game_11D830.c | `field_0` → `countBase`, `field_4` → `countRange`, `field_14` → `sizeBase`, `field_18` → `sizeRange`, `field_1C` → `spreadBase`, `field_20` → `spreadRange`, `field_24` → `speedBase`, `field_28` → `speedRange`, `field_2C` → `yawBase`, `field_2E` → `yawRange`, `field_30` → `pitchBase`, `field_32` → `pitchRange`, `field_34` → `burstBase`, `field_38` → `burstRange`, `field_3C` → `lifeBase`, `field_3E` → `lifeRange`, `field_40` → `kind`, `field_5C` → `flags`, `field_60` → `mode`, `field_64` → `duration`, `field_66` → `period`, `field_68` → `repeat`, `field_6C` → `scale` |
| `Game125A50Particle` | game/game_125A50.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1368C0EmitterParticle` | game/game_1368C0.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1897A0EmitterParticle` | game/game_1897A0.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1CE2F0EmitterParticle` | game/game_1CE2F0.c (waits) | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1D0600Particle` | game/game_1D0600.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `Game1EF500EmitterParticle` | game/game_1EF500.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |
| `GameE2E00Particle` | game/game_E2E00.c | `field0` → `countBase`, `field4` → `countRange`, `field14` → `sizeBase`, `field18` → `sizeRange`, `field1C` → `spreadBase`, `field20` → `spreadRange`, `field24` → `speedBase`, `field28` → `speedRange`, `field2C` → `yawBase`, `field2E` → `yawRange`, `field30` → `pitchBase`, `field32` → `pitchRange`, `field34` → `burstBase`, `field38` → `burstRange`, `field3C` → `lifeBase`, `field3E` → `lifeRange`, `field40` → `kind`, `field5C` → `flags`, `field60` → `mode`, `field64` → `duration`, `field66` → `period`, `field68` → `repeat`, `field6C` → `scale` |

## `Game153CCCConfig`

`func_15153F18` (`arg1`) reads each member as `rand % (range + 1) + base`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `BeeCavernParticles` | game/effects/effects_sfx_w1_bee_cavern.c | `fieldC` → `magnitudeBase`, `field10` → `magnitudeRange`, `field14` → `scaleBase`, `field18` → `scaleRange`, `field1C` → `directionBase`, `field20` → `directionRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `modeBase`, `field32` → `modeRange`, `field38` → `chance` |
| `GameDDB60Particles` | game/game_DDB60.c | `field0C` → `magnitudeBase`, `field10` → `magnitudeRange`, `field14` → `scaleBase`, `field18` → `scaleRange`, `field1C` → `directionBase`, `field20` → `directionRange`, `field24` → `countBase`, `field26` → `countRange`, `field28` → `variantBase`, `field2A` → `variantRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `modeBase`, `field32` → `modeRange`, `field38` → `chance` |

## `Game151D6CConfig`

`func_15151D6C` reads each member as `rand * range + base`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `Game131F30Descriptor` | game/game_131F30.c | `field34` → `spread` (!), `field38` → `speedBase`, `field3C` → `speedRange`, `field40` → `gravityBase`, `field44` → `gravityRange`, `field4C` → `sizeBase`, `field50` → `sizeRange`, `field54` → `spinRange` |
| `Game1E73B0Spray` | game/game_1E73B0.c (waits) | `field00` → `countBase`, `field04` → `countRange`, `field34` → `spread`, `field38` → `speedBase`, `field3C` → `speedRange`, `field40` → `gravityBase`, `field44` → `gravityRange`, `field48` → `lifeBase`, `field4A` → `lifeRange`, `field4C` → `sizeBase`, `field50` → `sizeRange`, `field54` → `spinRange` |

## `Game15080CConfig`

`func_1515080C` reads each member as `rand % (range + 1) + base`.

| Struct | Declared in | Members |
| --- | --- | --- |
| `BloodA24CDescriptor` | game/effects/blood.c (waits) | `field24` → `gravityBase`, `field28` → `gravityRange` |
| `BeeCavernPrimary` | game/effects/effects_sfx_w1_bee_cavern.c | `field24` → `gravityBase`, `field28` → `gravityRange`, `field34` → `sizeRange`, `field38` → `spinRange`, `field3C` → `chance` |
| `GameF1D10ExtendedBurst` | game/game_11D830.c | `field3C` → `chance` |
| `Game15080CConfig` | game/game_17CAF0.c | `field24` → `gravityBase`, `field28` → `gravityRange`, `field2C` → `lifeBase`, `field2E` → `lifeRange`, `field30` → `sizeBase`, `field34` → `sizeRange`, `field38` → `spinRange`, `field3C` → `chance` |
| `Game1FF760Burst` | game/game_1FF760.c | `unk_24` → `gravityBase`, `unk_28` → `gravityRange`, `unk_2C` → `lifeBase`, `unk_2E` → `lifeRange`, `unk_30` → `sizeBase`, `unk_34` → `sizeRange`, `unk_38` → `spinRange`, `unk_3C` → `chance` |

## Existing names that differ from the effect member

These packet members already have a name, but not the one of the effect member they become. Many are fair synonyms (`lifetime` for `timer`); others describe the wrong thing, such as `color` names on the fade steps of a `ScreenEffect` or `duration` on the gravity of a `ModelEffect`. Nothing is proposed per struct: one shared packet type per constructor would settle all of them, which is a design choice.

| Effect | Packet offset | Effect member | Names in the packets |
| --- | ---: | --- | --- |
| `BeamEffect` | 0x0 | `texture` | `kind` x25 |
| `BeamEffect` | 0x1 | `callbackSet` | `mode` x12, `subtype` |
| `BeamEffect` | 0x2 | `modes` | `flags` x18, `mode` x3, `texture` x2, `resource`, `identifier` |
| `BeamEffect` | 0x4 | `timer` | `lifetime` x14, `life` x9, `duration`, `count` |
| `BeamEffect` | 0x8 | `frame` | `callback0` x4 |
| `BeamEffect` | 0xC | `frameSpeed` | `callback1` x4, `speed`, `rate` |
| `BeamEffect` | 0x10 | `red` | `color` x16, `colors` x5, `colour` x4, `colors10` x2, `r` |
| `BeamEffect` | 0x11 | `green` | `g` |
| `BeamEffect` | 0x12 | `blue` | `b` |
| `BeamEffect` | 0x13 | `colorAlpha` | `alpha` x3, `a`, `intensity` |
| `BeamEffect` | 0x14 | `width` | `range` x5, `scale` x3, `scale14` x2, `size` x2, `values`, `scaleX`, `sizes`, `sizeX`, `radius` |
| `BeamEffect` | 0x18 | `height` | `scale18` x2, `sizeY`, `magnitude`, `rate`, `scaleY` |
| `BeamEffect` | 0x1C | `position` | `first` x2, `position1C` x2, `x`, `pos`, `start` |
| `BeamEffect` | 0x20 | `position` | `y` |
| `BeamEffect` | 0x24 | `position` | `z` |
| `BeamEffect` | 0x40 | `flags` | `mode` x8, `options` x5, `tag` |
| `BeamEffect` | 0x44 | `alpha` | `channels` x5, `variant`, `brightness`, `color0` |
| `BeamEffect` | 0x45 | `intensity` | `color`, `blend`, `alpha`, `color1` |
| `BeamEffect` | 0x48 | `visibility` | `parameter` x4, `region` x4, `owner` x2, `control` |
| `BeamEffect` | 0x4C | `viewMask` | `kind2`, `viewportMask` |
| `Game15080CConfig` | 0x0 | `countBase` | `count` x2, `base` |
| `Game15080CConfig` | 0x14 | `yawBase` | `angle`, `yaw` |
| `Game15080CConfig` | 0x16 | `yawRange` | `angleRange` |
| `Game15080CConfig` | 0x18 | `pitchBase` | `pitch` x2 |
| `Game15080CConfig` | 0x1C | `speedBase` | `speed`, `magnitude` |
| `Game15080CConfig` | 0x20 | `speedRange` | `magnitudeRange` |
| `Game15080CConfig` | 0x2C | `lifeBase` | `timer`, `lifetime` |
| `Game15080CConfig` | 0x2E | `lifeRange` | `timerRange`, `lifetimeRange` |
| `Game15080CConfig` | 0x30 | `sizeBase` | `radius`, `size` |
| `Game15080CConfig` | 0x38 | `spinRange` | `spread` |
| `Game15080CConfig` | 0x3C | `chance` | `probability` |
| `Game151D6CConfig` | 0x0 | `countBase` | `count` |
| `Game151D6CConfig` | 0x4 | `countRange` | `spread` |
| `Game151D6CConfig` | 0x14 | `normal` | `velocity`, `direction` |
| `Game151D6CConfig` | 0x20 | `triangle` | `surface` x2 |
| `Game151D6CConfig` | 0x40 | `gravityBase` | `durationBase` |
| `Game151D6CConfig` | 0x44 | `gravityRange` | `durationRange` |
| `Game151D6CConfig` | 0x48 | `lifeBase` | `duration` |
| `Game151D6CConfig` | 0x4A | `lifeRange` | `durationRange` |
| `Game151D6CConfig` | 0x54 | `spinRange` | `jitter` |
| `Game152190Config` | 0x0 | `countBase` | `count` x4, `kind` |
| `Game152190Config` | 0x4 | `countRange` | `count` |
| `Game152190Config` | 0x14 | `yawBase` | `yaw` x4 |
| `Game152190Config` | 0x16 | `yawRange` | `alpha` |
| `Game152190Config` | 0x18 | `pitchBase` | `pitch` x4, `minimum` |
| `Game152190Config` | 0x1A | `pitchRange` | `maximum` |
| `Game152190Config` | 0x1C | `speedBase` | `speed` x2, `size0` |
| `Game152190Config` | 0x20 | `speedRange` | `size1` |
| `Game152190Config` | 0x24 | `gravityBase` | `durationBase` x3, `range0` |
| `Game152190Config` | 0x28 | `gravityRange` | `durationRange` x3, `range1` |
| `Game152190Config` | 0x2C | `lifeBase` | `timer` x2, `lifetime` x2 |
| `Game152190Config` | 0x2E | `lifeRange` | `timerRange` x2, `lifetimeRange`, `rate` |
| `Game152190Config` | 0x30 | `sizeBase` | `scale` |
| `Game152190Config` | 0x34 | `sizeRange` | `scaleRange` |
| `Game152190Config` | 0x38 | `spinRange` | `jitter` x3, `radius` |
| `Game153CCCConfig` | 0x24 | `countBase` | `count` |
| `Game153CCCConfig` | 0x28 | `variantBase` | `timer` |
| `Game153CCCConfig` | 0x2A | `variantRange` | `timerRange` |
| `Game153CCCConfig` | 0x34 | `kind` | `mode` |
| `Game1944C0MovingEffect` | 0x0 | `source` | `resource` x5, `texture` x3, `data` x3 |
| `Game1944C0MovingEffect` | 0xC | `frame` | `flags` |
| `Game1944C0MovingEffect` | 0xE | `step` | `frame_rate` x3, `delay` x2, `scale` |
| `Game1944C0MovingEffect` | 0x10 | `x` | `position` x3, `pos` |
| `Game1944C0MovingEffect` | 0x16 | `vx` | `velocity_x` x3, `velocityX` x2 |
| `Game1944C0MovingEffect` | 0x18 | `vz` | `velocity_z` x3, `velocityZ` x2 |
| `Game1944C0MovingEffect` | 0x1C | `fx` | `fraction_x` x4, `fracX`, `frac` |
| `Game1944C0MovingEffect` | 0x1D | `fz` | `fraction_y` x3, `fraction_z`, `fracZ` |
| `Game1944C0MovingEffect` | 0x1E | `fy` | `fraction_z` x3, `fraction_y`, `fracY` |
| `Game1944C0MovingEffect` | 0x1F | `callback` | `kind` x4, `reserved` |
| `Game1944C0MovingEffect` | 0x20 | `vy` | `velocity_y` x3, `velocityY`, `fall` |
| `Game1944C0MovingEffect` | 0x22 | `gravity` | `acceleration` x4 |
| `Game1944C0MovingEffect` | 0x24 | `scaleX` | `width` x3 |
| `Game1944C0MovingEffect` | 0x26 | `scaleY` | `height` x3 |
| `Game1944C0MovingEffect` | 0x28 | `lifetime` | `scale` x2, `contact` |
| `Game1944C0MovingEffect` | 0x2A | `fade` | `enabled`, `callback` |
| `Game1944C0MovingEffect` | 0x2C | `red` | `color0` |
| `Game1944C0MovingEffect` | 0x30 | `env0` | `environment` x3, `color1` |
| `Game1944C0MovingEffect` | 0x34 | `flags` | `trailing` |
| `Game205C90Effect` | 0x0 | `flags` | `type` x7, `active`, `kind` |
| `Game205C90Effect` | 0x2 | `timer` | `duration` x8, `lifetime` |
| `Game205C90Effect` | 0x4 | `strength` | `size` x2 |
| `Game205C90Effect` | 0x5 | `viewMask` | `players`, `one`, `enabled` |
| `Game205C90Effect` | 0x6 | `updateCallback` | `negative`, `sentinel`, `end` |
| `ModelEffect` | 0x10 | `rotation` | `angles` x11, `angle`, `angle0`, `pitch` |
| `ModelEffect` | 0x14 | `rotation` | `yaw`, `angle1`, `amount` |
| `ModelEffect` | 0x18 | `rotation` | `angle2`, `roll` |
| `ModelEffect` | 0x1C | `scale` | `stretch`, `scale1C` |
| `ModelEffect` | 0x34 | `velocity` | `motion` x2, `direction`, `zeros` |
| `ModelEffect` | 0x40 | `rotationSpeed` | `acceleration` x4, `rotationRate` x3, `spin`, `angularVelocity`, `jitter` |
| `ModelEffect` | 0x54 | `timer` | `lifetime` x9, `life` x4, `duration` |
| `ModelEffect` | 0x58 | `callbackSet` | `selector`, `mode` |
| `ModelEffect` | 0x5C | `visibility` | `owner` x4, `surface` |
| `ModelEffect` | 0x60 | `alpha` | `channels` x3, `values`, `bytes60`, `color0`, `colors`, `color` |
| `ModelEffect` | 0x6C | `actor` | `owner` x6, `parent` |
| `ModelEffect` | 0x70 | `actorKey` | `ownerKind`, `layer`, `owner_type`, `type`, `parentKind` |
| `ModelEffect` | 0x72 | `fadeTime` | `threshold` x3, `one72`, `step` |
| `ModelEffect` | 0x74 | `fadeRate` | `rate` x4, `maximum` |
| `QuadEffect` | 0x0 | `flags` | `code`, `command` |
| `QuadEffect` | 0x4 | `timer` | `duration` x3, `lifetime` x3 |
| `QuadEffect` | 0x6 | `texture` | `kind` x5, `type` x2 |
| `QuadEffect` | 0x7 | `callbackSet` | `mode` x3, `zero` |
| `QuadEffect` | 0x8 | `frame` | `clear0` |
| `QuadEffect` | 0xC | `frameSpeed` | `clear1`, `step` |
| `QuadEffect` | 0x10 | `alpha` | `color` x2, `selector` |
| `QuadEffect` | 0x11 | `intensity` | `alpha` |
| `QuadEffect` | 0x15 | `colorAlpha` | `flag15` |
| `QuadEffect` | 0x20 | `viewMask` | `ff` |
| `QuadEffect` | 0x22 | `fadeTime` | `size` x2 |
| `QuadEffect` | 0x24 | `fadeRate` | `count` x2 |
| `ScreenEffect` | 0x0 | `x` | `position` x2 |
| `ScreenEffect` | 0x8 | `halfWidth` | `width` x5, `scaleX` x3, `z` |
| `ScreenEffect` | 0xC | `halfHeight` | `height` x5, `scaleY` x3 |
| `ScreenEffect` | 0x10 | `texture` | `kind` x4, `selector` x2, `type` x2 |
| `ScreenEffect` | 0x12 | `timer` | `lifetime` x6, `angle` x2, `id` |
| `ScreenEffect` | 0x16 | `fadeTime` | `count` x2 |
| `ScreenEffect` | 0x18 | `fadeRate` | `color` x2 |
| `ScreenEffect` | 0x1B | `env` | `color1` x2, `color`, `colors`, `red` |
| `ScreenEffect` | 0x1C | `env` | `color2` x2, `green` |
| `ScreenEffect` | 0x1D | `env` | `color3` x2, `blue` |
| `ScreenEffect` | 0x1E | `env` | `time` x2, `color4` x2 |
| `ScreenEffect` | 0x1F | `prim` | `color5` x2, `color0` x2 |
| `ScreenEffect` | 0x20 | `prim` | `color1` x2, `color6` x2 |
| `ScreenEffect` | 0x21 | `prim` | `color2` x2, `color7` x2 |
| `ScreenEffect` | 0x22 | `prim` | `color8` x2, `color3` x2 |
| `ScreenEffect` | 0x44 | `view` | `player` |
| `ScreenEffect` | 0x48 | `scaleS` | `scaleX` x2 |
| `ScreenEffect` | 0x4C | `scaleT` | `scaleY` x2 |
| `ScreenEffect` | 0x50 | `offsetS` | `offsetX` x2 |
| `ScreenEffect` | 0x54 | `offsetT` | `offsetY` x2 |
| `SpriteEffect` | 0x8 | `modes` | `kind` x15, `type` x3, `texture` x2, `options`, `renderFlags` |
| `SpriteEffect` | 0xA | `timer` | `lifetime` x13, `duration` x9, `life` x3 |
| `SpriteEffect` | 0xC | `frame` | `callback0` |
| `SpriteEffect` | 0x10 | `frameSpeed` | `callback1`, `frameStep` |
| `SpriteEffect` | 0x14 | `red` | `color0` x8, `colors` x6, `color` x4, `color14` x4, `colors14` x4, `fields14`, `primary`, `bytes14`, `primaryR` |
| `SpriteEffect` | 0x15 | `green` | `primaryG` |
| `SpriteEffect` | 0x16 | `blue` | `primaryB` |
| `SpriteEffect` | 0x17 | `colorAlpha` | `primaryA`, `alpha0` |
| `SpriteEffect` | 0x18 | `red2` | `color1` x8, `color18` x4, `secondary` x2, `color2`, `bytes18`, `secondaryR` |
| `SpriteEffect` | 0x19 | `green2` | `secondaryG` |
| `SpriteEffect` | 0x1A | `blue2` | `secondaryB` |
| `SpriteEffect` | 0x1B | `alpha` | `mode`, `secondaryA` |
| `SpriteEffect` | 0x1C | `intensity` | `alpha` x5, `group`, `opacity`, `channel`, `maximum` |
| `SpriteEffect` | 0x1D | `texture` | `kind` x9, `callback`, `effect`, `amount` |
| `SpriteEffect` | 0x1E | `fadeTime` | `duration`, `fadeSteps`, `fadeStart`, `half1E`, `width` |
| `SpriteEffect` | 0x20 | `fadeRate` | `period`, `half20`, `height` |
| `SpriteEffect` | 0x28 | `halfWidth` | `width` x9, `size0` x8, `scaleX` x7, `scaleY` x4, `sizeX` x2, `size1` |
| `SpriteEffect` | 0x2C | `halfHeight` | `height` x9, `size1` x8, `scaleY` x7, `scaleX` x4, `sizeY` x2, `size2` |
| `SpriteEffect` | 0x30 | `position` | `x` x2, `vector30` |
| `SpriteEffect` | 0x34 | `position` | `y` x2 |
| `SpriteEffect` | 0x38 | `position` | `z` x2 |
| `SpriteEffect` | 0x3C | `offset` | `velocity` x8, `vector1` x4, `x3C` x3, `vector3C` x2, `rotation`, `base`, `axis0`, `originX`, `origin` |
| `SpriteEffect` | 0x40 | `offset` | `y40` x3, `originY` |
| `SpriteEffect` | 0x44 | `offset` | `z44` x3, `originZ` |
| `SpriteEffect` | 0x48 | `velocity` | `direction` x10, `acceleration` x5, `x48` x3, `vector2` x2, `vector48` x2, `axis1`, `vx`, `angle` |
| `SpriteEffect` | 0x4C | `velocity` | `y4C` x3, `vy`, `height` |
| `SpriteEffect` | 0x50 | `velocity` | `z50` x3, `vz`, `speed` |
| `SpriteEffect` | 0x54 | `gravity` | `speed` x7, `acceleration` x2, `rotation`, `radius` |
| `SpriteEffect` | 0x58 | `flags` | `spriteFlags`, `mode`, `behavior`, `motionFlags`, `flips` |
| `SpriteEffect` | 0x5C | `visibility` | `attachment`, `surface` |
| `SpriteEffect` | 0x65 | `callbackSet` | `callback`, `channel5` |
| `SpriteEffect` | 0x66 | `viewMask` | `fields66` x4, `tail66`, `visibility` |
| `SpriteEffect` | 0x68 | `minSize` | `minimumSize` |
| `SpriteEffect` | 0x6C | `maxSize` | `maximumSize` |
| `TrailEffect` | 0x0 | `position` | `x` x4 |
| `TrailEffect` | 0x4 | `position` | `y` x4 |
| `TrailEffect` | 0x8 | `position` | `z` x4 |
| `TrailEffect` | 0xC | `timer` | `lifetime` x7, `life` x5, `duration` x3, `angle` |
| `TrailEffect` | 0xE | `flags` | `count` x3, `enabled` x2, `kind` |
| `TrailEffect` | 0x10 | `callbackSet` | `mode` x5, `kind` x3, `active` x2, `flags` x2 |
| `TrailEffect` | 0x15 | `capacity` | `kind` x6, `rate` x2, `type` x2, `mode`, `count`, `fade` |
| `TrailMotion` | 0x0 | `width` | `size` x3 |
| `TrailMotion` | 0x4 | `velocityX` | `vx` x3 |
| `TrailMotion` | 0x8 | `velocityY` | `vy` x3 |
| `TrailMotion` | 0xC | `velocityZ` | `vz` x3 |
| `TrailMotion` | 0x10 | `gravity` | `scale` x3 |
| `TrailMotion` | 0x18 | `flags` | `size` |
| `TrailMotion` | 0x19 | `texture` | `type` |
| `TrailMotion` | 0x1A | `intensity` | `color0`, `color` |
| `TrailMotion` | 0x1B | `alpha` | `color1` |
| `TrailMotion` | 0x0 | `renderFlags` | `mode` |
| `TrailMotion` | 0x4 | `geometrySet` | `first` |
| `TrailMotion` | 0x8 | `geometryClear` | `second` |
| `TrailMotion` | 0xC | `renderMode` | `texture` |
| `TrailMotion` | 0x10 | `combineMode` | `scale` |
| `TrailMotion` | 0x14 | `renderFlags2` | `primary` |
| `TrailMotion` | 0x18 | `renderFlags3` | `secondary` |
| `TrailMotion` | 0x1C | `primMode` | `colorMode` |
| `TrailMotion` | 0x1D | `envMode` | `alphaMode` |
