# Members that name the same data twice

[Names for approval](descriptive_name_candidates.md) · [Recorded names](README.md)

**None is applied.** 506 members in two groups.

1. A function receives a full record (`struct127` the actor, `struct108` the
   camera, `PlacedObject`, …) and the source reads it through a partial struct
   of its own. The offset and the width of the member are the same, so it is
   the member that the full record already names. A view is listed only when at
   least half of its members have a counterpart in the full record.
2. A member is copied from or to a named member, or passed to a named
   parameter, and every such use gives the same name.

`(!)` marks a name that the view already uses for another member. "waits":
the declaring file holds a pending function.

## Views of `struct127`

| View | Declared in | Members |
| --- | --- | --- |
| `Blood36C3CActor` | game/effects/blood.c (waits) | `unk4` → `id`, `unk14C` → `xz_scale`, `unk150` → `y_scale` |
| `Game103BE0Owner` | game/game_103BE0.c | `unk_3B` → `unique_id` |
| `Game105FC0Owner` | game/game_105FC0.c | `unk_0` → `interaction_state`, `unk_4` → `id`, `unk_3B` → `unique_id`, `unk_1CA` → `health` |
| `Game12D630Actor` | game/game_12D630.c | `field3B` → `unique_id` |
| `Game145AD8Actor` | game/game_16EE20.c (waits) | `unk_DC` → `hitRadiusOverHeight`, `unk_E0` → `hitHeightOverRadius` |
| `Game1512A390Target` | game/game_157840.c | `unk_18` → `y_position`, `unk_AD` → `in_water`, `unk_118` → `waterY`, `unk_17C` → `ceilingY`, `unk_180` → `groundY` |
| `Game1512BB10Probe` | game/game_157840.c | `field20` → `y_velocity`, `field28` → `heightAboveGround`, `field40` → `yaw`, `field188` → `groundTriangle` |
| `Game1890A0State` | game/game_1890A0.c | `field2F4` → `attachedEffects` |
| `Game1BFCB0Record` | game/game_1BFCB0.c | `field_4` → `id` |
| `Game1C1150Actor` | game/game_1C1150.c | `unk_20` → `y_velocity`, `unk_24` → `gravity`, `unk_3C` → `xz_velocity`, `unk_40` → `yaw`, `unk_4C` → `animation_speed`, `unk_68` → `textureIndex`, `unk_6E` → `blinkTimer`, `unk_76` → `moveAngle`, `unk_7A` → `facingAngle`, `unk_84` → `animationId`, `unk_9C` → `hiddenJoints`, `unk_B8` → `pitch`, `unk_104` → `stunned`, `unk_105` → `actionPhase`, `unk_125` → `immune`, `unk_126` → `homingTarget`, `unk_14C` → `xz_scale`, `unk_150` → `y_scale`, `unk_1CA` → `health` |
| `Game1DC720Actor` | game/game_1DC720.c | `field3B` → `unique_id` |
| `Game1E2180Actor` | game/game_1E2180.c | `field3B` → `unique_id` |
| `Game1E3050Data` | game/game_1E3050.c | `field_4` → `id` |
| `Game1FF760Owner` | game/game_1FF760.c | `unk_14C` → `xz_scale`, `unk_150` → `y_scale` |
| `Game204310Object` | game/game_204310.c | `unk_00` → `interaction_state`, `unk_04` → `id`, `unk_3B` → `unique_id` |
| `Game49D30PlacedActor` | game/game_49D30.c | `unk_4` → `id`, `field28` → `heightAboveGround`, `fieldAD` → `in_water`, `fieldB8` → `pitch`, `fieldC4` → `roll`, `fieldCC` → `rootOffsetY`, `fieldD0` → `attackMoveIndexPlusOne`, `field1CC` → `fallStartY` |
| `Game64120ControllerView` | game/game_64120.c (waits) | `field3C` → `xz_velocity`, `fieldAD` → `in_water`, `field1CA` → `health` |
| `Game68C70Status` | game/game_68C70.c | `field_0` → `interaction_state`, `field_84` → `animationId` |
| `Game7F710MotionObject` | game/game_7F710.c | `field24` → `gravity`, `fieldAD` → `in_water` |
| `Game83300State585F0` | game/game_83300.c (waits) | `field20` → `y_velocity`, `field24` → `gravity`, `field28` → `heightAboveGround`, `field3C` → `xz_velocity`, `fieldB8` → `pitch`, `field1CA` → `health`, `field1E8` → `faceTurnStepLow`, `field1EA` → `maxTurnStepChange`, `field1EC` → `lastTurnStep` |
| `Game981E0EventObject` | game/game_981E0.c (waits) | `field125` → `immune` |
| `Game981E0SightActor` | game/game_981E0.c (waits) | `field_239` → `hitRuleSet` |
| `GameFE850State` | game/game_FE850.c | `field_3C` → `xz_velocity`, `field_B8` → `pitch`, `field_C4` → `roll` |

## Views of `struct108`

| View | Declared in | Members |
| --- | --- | --- |
| `Game131620Camera` | game/game_131620.c | `field674` → `targetFocusFollowFraction` |
| `Game14D110Camera` | game/game_14D110.c (waits) | `unk_134` → `angleOffsetPreset`, `unk_18C` → `verticalOffset`, `unk_190` → `targetVerticalOffset`, `unk_194` → `sideOffset`, `unk_198` → `targetSideOffset`, `unk_23C` → `snapUpdates`, `unk_23D` → `viewIndex`, `unk_2BC` → `lookAt`, `unk_2F8` → `position`, `unk_304` → `previousPosition`, `unk_344` → `height`, `unk_348` → `targetHeight`, `unk_354` → `baseY`, `unk_360` → `waterY`, `unk_370` → `distance`, `unk_374` → `targetDistance`, `unk_37C` → `yaw`, `unk_39C` → `yawRadians`, `unk_3D0` → `actor`, `unk_3E8` → `collisionFree`, `unk_600` → `distanceBlocked`, `unk_604` → `freeDistance`, `unk_7B4` → `timeStep`, `unk_7D0` → `sideOffsetVelocity`, `unk_7D4` → `verticalOffsetVelocity`, `unk_8B4` → `LastGunRecoil`, `unk_92C` → `pathActive` |
| `Game14F8F0Actor` | game/game_14F8F0.c (waits) | `field344` → `height`, `field348` → `targetHeight`, `field354` → `baseY`, `field36A` → `pressedButtons`, `field36C` → `controller`, `field374` → `targetDistance`, `field37C` → `yaw` (!), `field390` → `relativeYaw`, `field39C` → `yawRadians`, `field3E8` → `collisionFree`, `field5E8` → `yawOffset`, `field5EC` → `roll`, `field7B4` → `timeStep`, `field86C` → `pitchOverride`, `field8D4` → `targetYawTurnFraction`, `field8D8` → `yawTurnFractionVelocity`, `field8DC` → `yawTurnFraction` |
| `Game1512A390Camera` | game/game_157840.c | `unk_2C` → `movementMode`, `unk_23C` → `snapUpdates`, `unk_2A8` → `focusY`, `unk_2B4` → `previousActorPositionY`, `unk_2F8` → `positionX`, `unk_2FC` → `positionY`, `unk_300` → `positionZ`, `unk_308` → `previousPositionY`, `unk_348` → `targetHeight`, `unk_34C` → `defaultHeight`, `unk_354` → `baseY`, `unk_360` → `waterY`, `unk_364` → `waterYOverride`, `unk_3D0` → `actor`, `unk_640` → `Attributes`, `unk_644` → `floorTriangle`, `unk_648` → `floorVertices`, `unk_674` → `targetFocusFollowFraction`, `unk_6C8` → `zoneCommandApplied`, `unk_730` → `zoneCameraHeight`, `unk_7B4` → `timeStep`, `unk_7F4` → `blend`, `unk_8C4` → `targetBaseYOffset`, `unk_8C8` → `baseYOffsetVelocity`, `unk_8CC` → `baseYOffset`, `unk_8D0` → `RopeDirection`, `unk_928` → `RailMagY`, `unk_92C` → `pathActive` |
| `Game155C90Camera` | game/game_155C90.c | `valueA` → `pitchOffset`, `valueB` → `yawOffset` |
| `Game157840Owner` | game/game_157840.c | `unk_02C` → `movementMode`, `unk_1B4` → `distancePreset`, `unk_23C` → `snapUpdates`, `unk_23D` → `viewIndex`, `unk_240` → `SpecialMove`, `unk_26C` → `SlackenK`, `unk_2BC` → `lookAt`, `unk_2F8` → `position`, `unk_348` → `targetHeight`, `unk_36C` → `controller`, `unk_374` → `targetDistance`, `unk_3D0` → `actor`, `unk_3EC` → `swingAngle`, `unk_3F0` → `closeUpTicks`, `unk_3F4` → `distanceBeforeCloseUp`, `unk_3F8` → `heightBeforeCloseUp`, `unk_3FC` → `swingVelocity`, `unk_5F8` → `SideHitsClear`, `unk_5FE` → `blockedTicksLeft`, `unk_600` → `distanceBlocked`, `unk_60C` → `depthScanRadius`, `unk_7B4` → `timeStep`, `unk_8B8` → `depthRowValid`, `unk_8BA` → `depthRow`, `unk_8BC` → `rowDepths` |
| `Game159940Motion` | game/game_159940.c | `unk_18C` → `verticalOffset`, `unk_190` → `targetVerticalOffset`, `unk_194` → `sideOffset`, `unk_198` → `targetSideOffset`, `unk_264` → `rollVelocity`, `unk_2A4` → `focus`, `unk_2BC` → `lookAt`, `unk_2E0` → `savedLookAt`, `unk_2EC` → `savedPosition`, `unk_2F8` → `position`, `unk_388` → `pitch`, `unk_38C` → `AddOnPitch`, `unk_398` → `pitchRadians`, `unk_3A0` → `viewYawRadians`, `unk_3A8` → `pitchOffset`, `unk_5D0` → `ClampYAngle`, `unk_5E8` → `yawOffset`, `unk_5EC` → `roll`, `unk_74C` → `offsetX`, `unk_754` → `offsetZ`, `unk_7D0` → `sideOffsetVelocity`, `unk_7D4` → `verticalOffsetVelocity`, `unk_84D` → `viewAnimationStage`, `unk_84E` → `viewAnimationFrame`, `unk_850` → `viewAnimation`, `unk_854` → `animationRoll`, `unk_858` → `animationPitch`, `unk_85C` → `animationYaw`, `unk_860` → `DeltaX`, `unk_864` → `DeltaY`, `unk_868` → `DeltaZ` |
| `Game159940Object` | game/game_159940.c | `field_84D` → `viewAnimationStage`, `field_84E` → `viewAnimationFrame`, `field_850` → `viewAnimation` |
| `Game15BD90Actor` | game/game_15BD90.c | `field134` → `angleOffsetPreset`, `field190` → `targetVerticalOffset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets`, `unk23C` → `snapUpdates`, `unk23D` → `viewIndex`, `unk272` → `cameraPointIndex`, `unk274` → `FToFromStatus`, `unk278` → `fixedMaxDistance`, `unk288` → `fixedPosition`, `unk2A4` → `focus`, `unk2F8` → `position`, `unk348` → `targetHeight`, `unk34C` → `defaultHeight`, `unk36C` → `controller`, `unk370` → `distance`, `unk374` → `targetDistance`, `unk37C` → `yaw`, `unk384` → `controlYaw`, `unk39C` → `yawRadians`, `unk5DC` → `PanButtonAddOn`, `unk614` → `activeFacedPoint`, `unk618` → `facedPoint`, `unk670` → `focusFollowFraction`, `unk6C8` → `zoneCommandApplied`, `unk734` → `heldZone`, `unk738` → `LastMagsZoneConsider`, `unk7B4` → `timeStep`, `unk8F0` → `RailWantedX`, `unk8F4` → `pathVelocityX`, `unk8F8` → `RailWantedY`, `unk8FC` → `pathVelocityY`, `unk900` → `RailWantedZ`, `unk904` → `pathVelocityZ`, `unk908` → `pathFollowRate`, `unk90C` → `pathFollowResponse`, `unk910` → `targetPathFollowRate`, `unk914` → `targetPathFollowResponse`, `unk918` → `pathFollowRateVelocity`, `unk91C` → `pathFollowResponseVelocity`, `unk920` → `pathFlags`, `unk924` → `pathDistance`, `unk928` → `RailMagY`, `unk92C` → `pathActive`, `unk948` → `keepOutActive` |
| `Game32FC0State` | game/game_32FC0.c | `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game330E0State` | game/game_330E0.c | `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game33210State` | game/game_33210.c | `unk134` → `angleOffsetPreset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game33260Object` | game/game_33260.c | `field_134` → `angleOffsetPreset`, `field_348` → `targetHeight`, `field_34C` → `defaultHeight`, `field_374` → `targetDistance` |
| `Game332E0State` | game/game_332E0.c | `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game33320State` | game/game_33320.c | `unk134` → `angleOffsetPreset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets`, `unk23C` → `snapUpdates` |
| `Game33390State` | game/game_33390.c | `unk134` → `angleOffsetPreset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game333D0State` | game/game_333D0.c | `unk134` → `angleOffsetPreset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `Game33410State` | game/game_33410.c | `unk1B4` → `distancePreset` |
| `Game334C0State` | game/game_334C0.c | `unk18C` → `verticalOffset`, `unk190` → `targetVerticalOffset`, `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets`, `unk348` → `targetHeight`, `unk34C` → `defaultHeight`, `unk374` → `targetDistance` |
| `Game33620State` | game/game_33620.c | `unk1B4` → `distancePreset`, `unk1E0` → `allowedPresets` |
| `GameDBA60Camera` | game/game_DBA60.c | `field134` → `angleOffsetPreset` |
| `GameFE9E0Actor` | game/game_FE9E0.c | `unk_134` → `angleOffsetPreset`, `unk_190` → `targetVerticalOffset`, `unk_1B4` → `distancePreset`, `unk_1E0` → `allowedPresets`, `unk_23D` → `viewIndex`, `unk_348` → `targetHeight`, `unk_34C` → `defaultHeight`, `unk_374` → `targetDistance` |
| `Unk1512E140Actor` | game/game_15B5F0.c | `unk2C` → `movementMode`, `unk23C` → `snapUpdates`, `unk25C` → `heightVelocity`, `unk2FC` → `positionY`, `unk344` → `height`, `unk348` → `targetHeight`, `unk354` → `baseY`, `unk360` → `waterY`, `unk36C` → `controller`, `unk3B4` → `followRate`, `unk3B8` → `followResponse`, `unk3D0` → `actor`, `unk6F0` → `minHeight`, `unk6F4` → `maxHeight`, `unk7B4` → `timeStep`, `unk7F4` → `blend`, `unk920` → `pathFlags`, `unk92C` → `pathActive` |

## Views of `PlacedObject`

| View | Declared in | Members |
| --- | --- | --- |
| `Game10E510Object1060` | game/game_10E510.c | `field_10` → `x`, `field_14` → `z` |
| `Game144C70MotionState` | game/game_144C70.c | `unk74` → `sound` |
| `Game14CE30Actor` | game/game_14CE30.c | `value04` → `angleY` |

## Views of `struct178`

| View | Declared in | Members |
| --- | --- | --- |
| `Game357F0Region` | game/game_357F0.c | `byte14` → `disabled` |

## Views of `TrailEffect`

| View | Declared in | Members |
| --- | --- | --- |
| `Game1D0840TimedObject` | game/game_1D0840.c | `field25` → `capacity`, `field2C` → `count`, `field2D` → `tail`, `field2E` → `head` |
| `Game1FEA80Object` | game/game_1FEA80.c | `field_98` → `data` |

## Views of `AnimatedModelEffect`

| View | Declared in | Members |
| --- | --- | --- |
| `Game127060State` | game/game_127060.c | `field54` → `positionX`, `field58` → `positionY`, `field5C` → `positionZ` |

## Views of `ModelEffect`

| View | Declared in | Members |
| --- | --- | --- |
| `Game15F680TransformState` | game/game_15F680.c | `field20` → `rotationX`, `field24` → `rotationY`, `field28` → `rotationZ`, `field2C` → `scaleX`, `field30` → `scaleY`, `field34` → `scaleZ`, `field38` → `positionX`, `field3C` → `positionY`, `field40` → `positionZ`, `field50` → `rotationSpeedX`, `field54` → `rotationSpeedY`, `field58` → `rotationSpeedZ`, `field6C` → `visibility`, `field7C` → `actor`, `field80` → `actorKey`, `field128` → `ground` |

## Members named by where the value goes

### Offset 1 of the effect header

`EffectLink.group` is the byte at offset 1 of every effect. These views call it
by offset and pass it on as the `group` argument of an effect constructor:
`CharacterFlamethrowerActor.unk1`, `Fx150D1204.unk1`, `Game100810Trail.unk_01`, `Game1028F0Effect.unk_01`, `Game104C44Actor.unk_1`, `Game105FC0State.unk_1`, `Game109220Actor.field1`, `Game10A350Actor.field1`, `Game115F30Emitter.unk_1`, `Game115F30Owner.field1`, `Game117FC0Actor.field1`, `Game11FF10Owner.field1`, `Game124260Root.unk_1`, `Game127060Emitter.unk_1`, `Game135780Emitter.unk_1`, `Game1368C0EmitterOwner.field1`, `Game1897A0EmitterOwner.field1`, `Game197120Debris.field_1`, `Game1B6DB0Effect.field01`, `Game1B81D0Splash.field1`, `Game1B9210Emitter.unk_1`, `Game1BDC20Particle.unk_1`, `Game1CE2F0EmitterOwner.field1`, `Game1D0600Owner.field1`, `Game1D6570Actor.field1`, `Game1D6570ParticleOwner.field1`, `Game1DEF60Emitter.field01`, `Game1FA770DispatchOwner.field_1`, `Game200930TrailEmitter.unk_1`, `Game78B4Actor.field1`, `GameF81BCOwner.unk_1`, `GameDBA60Emitter.field01`, `GameE2E00Owner5950.field_1`, `GameE5E90Object.field01`, `GameE6A10Splash.field01`, `GameEDE60Emitter.field01`, `GameEF410Emitter.field1`, `GameFC9E0Actor.unk_1`, `GameFF5C0Controller.field1`.

### Others

| Struct | Declared in | Member | Proposed | Same value as |
| --- | --- | --- | --- | --- |
| `AnimatedModelEffect` | game_effects.h | `unk_1C` | `animationSet` | `arg1` of `func_1503F62C` |
| `BeeCavernEffectPacket` | game/effects/effects_sfx_w1_bee_cavern.c | `value` | `owner` | `BeeCavernPayload.owner` |
| `BeeCavernSpawn` | game/effects/effects_sfx_w1_bee_cavern.c | `field44` | `sightRange` | `struct127.sightRange` |
| `CameraPacket` | types.h | `unk_20` | `roll` | `CameraPoint.roll`, `struct108.roll` |
| `CameraPacket` | types.h | `unk_24` | `pitch` | `CameraPoint.pitch`, `struct108.pitch` |
| `CharacterFlamethrowerFlame` | game/effects/characterflamethrower.c | `unk_94` | `downVertices` | `ModelSlot.downVertices` |
| `CharacterFlamethrowerJet` | game/effects/characterflamethrower.c | `unk50` | `texture` | `CharacterFlamethrowerRibbonNode.texture` |
| `CharacterFlamethrowerJet` | game/effects/characterflamethrower.c | `unk53` | `intensity` | `CharacterFlamethrowerRibbonNode.intensity` |
| `CharacterFlamethrowerJet` | game/effects/characterflamethrower.c | `unk54` | `delay` | `CharacterFlamethrowerRibbonNode.delay` |
| `Game105FC0Hit` | game/game_105FC0.c | `unk_44` | `blob` | `Game105FC0DebrisSpray.blob` |
| `Game105FC0Payload` | game/game_105FC0.c | `value3C` | `length` | `Game105FC0LengthEvent.length` |
| `Game109220Data` | game/game_109220.c | `fieldE4` | `lifetime` | `Game109220Emission.lifetime` |
| `Game109220Data` | game/game_109220.c | `fieldF4` | `texture` | `Game109220Emission.texture` |
| `Game109220Data` | game/game_109220.c | `fieldFC` | `callback` | `Game109220Emission.callback` |
| `Game127060BurstSpark` | game_effects.h | `field3C` | `alpha` | `BeamEffect.alpha` |
| `Game128D70Owner` | game/game_128D70.c | `fieldC` | `side` | `arg1` of `func_150FB8C0` |
| `Game13D350Panel` | game/game_13D350.c (waits) | `unk_0` | `width` | `width` of `func_15110CFC` |
| `Game13D350Panel` | game/game_13D350.c (waits) | `unk_2` | `height` | `height` of `func_15110CFC` |
| `Game14D110Player` | game/game_14D110.c (waits) | `unk_16C` | `angle` | `Game14D110State.angle` |
| `Game14D110State` | game/game_14D110.c (waits) | `field2C` | `angleOffsetPreset` | `struct108.angleOffsetPreset` |
| `Game1511FCConfig` | game/game_17CAF0.c | `field60` | `maxLights` | `arg7` of `func_1513D2F0` |
| `Game1511FCConfig` | game/game_17CAF0.c | `field64` | `mask` | `arg8` of `func_1513D2F0` |
| `Game179400Payload` | game/game_179400.c | `unk_54` | `timer` | `BeamEffect.timer` |
| `Game179F30D64CSetup` | game/game_179F30.c | `sp6C` | `actor` | `arg0` of `func_1514D64C` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field3C` | `speed` | `arg7` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field40` | `drag` | `arg8` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field4C` | `lifeBase` | `arg11` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field4E` | `lifeRange` | `arg12` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field54` | `fadeSteps` | `arg15` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field56` | `trackSteps` | `arg16` of `func_151A2A14` |
| `Game17CAF0RangeConfig` | game/game_17CAF0.c | `field58` | `eventIndex` | `arg17` of `func_151A2A14` |
| `Game1865D0A974Descriptor` | game/game_1865D0.c | `field08` | `rate` | `Game1865D0EmitterPreset.rate` |
| `Game1865D0A974Descriptor` | game/game_1865D0.c | `field0C` | `randomRate` | `Game1865D0EmitterPreset.randomRate` |
| `Game1865D0Arg` | game/game_1865D0.c | `value1` | `group` | `arg8` of `func_15149130` |
| `Game18A8F0LightOutput` | game/game_18A8F0.c (waits) | `unk_C` | `range` | `PointLight.range` |
| `Game1A0790Output` | game/game_1A0790.c (waits) | `field4` | `fogStart` | `SceneHeader.fogStart` |
| `Game1A0790Output` | game/game_1A0790.c (waits) | `field8` | `fogEnd` | `SceneHeader.fogEnd` |
| `Game1A89B0Record` | game/game_1A89B0.c | `unk8` | `radius` | `radius` of `func_1517D074` |
| `Game1A89B0Record` | game/game_1A89B0.c | `unkA` | `height` | `height` of `func_1517D074` |
| `Game1A89B0Record` | game/game_1A89B0.c | `unkC` | `angle` | `angle` of `func_1517D074` |
| `Game1AC2F0Tint` | game/game_1AC2F0.c | `unk_00` | `red` | `red` of `func_1517F08C` |
| `Game1AC2F0Tint` | game/game_1AC2F0.c | `unk_01` | `green` | `green` of `func_1517F08C` |
| `Game1AC2F0Tint` | game/game_1AC2F0.c | `unk_02` | `blue` | `blue` of `func_1517F08C` |
| `Game1AC2F0Tint` | game/game_1AC2F0.c | `unk_03` | `alpha` | `alpha` of `func_1517F08C` |
| `Game1B9210Emitter` | game/game_1B9210.c (waits) | `unk_29` | `color` | `Game1B9210Motion.color` |
| `Game1CA420TrailData` | game/game_1CA420.c | `field42` | `fade` | `Game1CA420Particle.fade` |
| `Game1CA420TrailData` | game/game_1CA420.c | `field44` | `delay` | `Game1CA420Particle.delay` |
| `Game1CA420TrailData` | game/game_1CA420.c | `pad7` | `shade` | `Game1CA420Particle.shade` |
| `Game1CC440Config` | game/game_1CC440.c (waits) | `field2E` | `life` | `Game1CC440TrailPoint.life` |
| `Game1CC440Config` | game/game_1CC440.c (waits) | `field32` | `delay` | `Game1CC440TrailPoint.delay` |
| `Game1CDEC0Packet` | game/game_1CDEC0.c | `field_4` | `groundY` | `struct127.groundY` |
| `Game1CE2F0CopyParams` | game/game_1CE2F0.c (waits) | `value14` | `rate` | `Game1CE2F0SparkDelay.rate` |
| `Game1CE2F0CopyParams` | game/game_1CE2F0.c (waits) | `valueC` | `radius` | `Game1CE2F0SparkDelay.radius` |
| `Game1CE2F0SparkFade` | game/game_1CE2F0.c (waits) | `unk_1A` | `gravity` | `Game1944C0MovingEffect.gravity` |
| `Game1D6570Preset` | game_effects.h | `fieldB` | `callbackSet` | `LightSettings.callbackSet` |
| `Game1D9F10Line` | game/game_1D9F10.c | `unk_51` | `frame` | `Game1D9F10NestedState.frame` |
| `Game1EBFD0Owner` | game/game_1EBFD0.c | `field60` | `owner` | `arg6` of `func_151BEEE0` |
| `Game1FA770DispatchState` | game/game_1FA770.c | `field_C` | `shade` | `arg1` of `func_151CD4C0` |
| `Game30E90Entry` | game/game_30E90.c | `unk_06` | `angleX` | `PlacedObject.angleX` |
| `Game30E90Entry` | game/game_30E90.c | `unk_08` | `angleY` | `PlacedObject.angleY` |
| `Game30E90Entry` | game/game_30E90.c | `unk_0A` | `angleZ` | `PlacedObject.angleZ` |
| `Game30E90Entry` | game/game_30E90.c | `unk_0C` | `commands` | `PlacedObject.commands` |
| `Game30E90Entry` | game/game_30E90.c | `unk_20` | `scaleX` | `PlacedObject.scaleX` |
| `Game30E90Entry` | game/game_30E90.c | `unk_24` | `scaleY` | `PlacedObject.scaleY` |
| `Game30E90Entry` | game/game_30E90.c | `unk_28` | `scaleZ` | `PlacedObject.scaleZ` |
| `Game30E90Entry` | game/game_30E90.c | `unk_2C` | `hasShadow` | `PlacedObject.hasShadow` |
| `Game30E90Entry` | game/game_30E90.c | `unk_2D` | `shadowSize` | `PlacedObject.shadowSize` |
| `Game30E90Entry` | game/game_30E90.c | `unk_2E` | `width` | `PlacedObject.width` |
| `Game30E90Entry` | game/game_30E90.c | `unk_30` | `depth` | `PlacedObject.depth` |
| `Game30E90Entry` | game/game_30E90.c | `unk_32` | `flags` | `PlacedObject.flags` |
| `Game30E90Entry` | game/game_30E90.c | `unk_34` | `disabled` | `PlacedObject.disabled` |
| `Game30E90Entry` | game/game_30E90.c | `unk_38` | `material` | `PlacedObject.material` |
| `Game30E90Entry` | game/game_30E90.c | `unk_3E` | `effectFlags` | `PlacedObject.effectFlags` |
| `Game30E90Entry` | game/game_30E90.c | `unk_40` | `range` | `PlacedObject.range` |
| `Game79F10ActorState` | game/game_79F10.c (waits) | `unk_34` | `wantedHeading` | `struct126.wantedHeading` |
| `Game83300Rule` | game_objects.h | `param` | `scriptKey` | `struct127.scriptKey` |
| `GameA9D90Spawn` | game/game_A9D90.c | `field_0` | `pitch` | `struct127.pitch` |
| `GameA9D90Spawn` | game/game_A9D90.c | `field_4` | `yaw` | `struct127.yaw` |
| `GameA9D90Spawn` | game/game_A9D90.c | `field_8` | `roll` | `struct127.roll` |
| `GameCB1C0WordPair` | game/game_CB1C0.c | `unk2` | `offsetY` | `arg2` of `func_15178BE4` |
| `GameDBA60Entry` | game/game_DBA60.c | `field_0` | `attachPoint` | `GameDBA60Link.attachPoint` |
| `GameDBA60Entry` | game/game_DBA60.c | `field_2` | `initialTimer` | `initialTimer` of `func_151491F4` |
| `GameE4FF0Packet` | game/game_E4FF0.c | `field84` | `groundMaterial` | `struct127.groundMaterial` |
| `GameE5E90Object` | game/game_E5E90.c | `field14C` | `maxLights` | `arg11` of `func_1513D594` |
| `GameE5E90Object` | game/game_E5E90.c | `field168` | `mask` | `arg12` of `func_1513D594` |
| `GameE6A10Splash` | game/game_E6A10.c | `field14C` | `maxLights` | `arg11` of `func_1513D594` |
| `GameE6A10Splash` | game/game_E6A10.c | `field168` | `mask` | `arg12` of `func_1513D594` |
| `GameE8C10EffectPacket` | game/game_E8C10.c | `field96` | `groundY` | `struct127.groundY` |
| `GameFD1D0ValuePacket` | game/game_FD1D0.c | `field_4` | `width` | `GameFD1D0TextCursor.width` |
| `GameFF5C0Params` | game/game_FF5C0.c | `field_3C` | `alpha` | `alpha` of `func_1517F08C` |
| `GameFF5C0Params` | game/game_FF5C0.c | `field_3D` | `alpha` | `alpha` of `func_1517F08C` |
| `GameRenderView` | game_render_view.h | `field84` | `scale` | `arg3` of `func_1510B128`, `arg6` of `func_1510B5F8` |
| `HitAEB40` | game/game_AEB40.c | `field_56` | `joint` | `arg3` of `func_150335C8` |
| `Light62FACPayload` | game/effects/light.c | `field_0` | `range` | `PointLight.range` |
| `LightFade` | game/effects/light.c | `value` | `range` | `PointLight.range` |
| `LightFlicker` | game_effects.h | `value` | `range` | `PointLight.range` |
| `ModelExpression` | game_objects.h | `unk_04` | `actionSelector` | `actionSelector` of `func_1507EA44` |
| `ModelExpression` | game_objects.h | `unk_06` | `actionParameterRaw` | `actionParameterRaw` of `func_1507EA44` |
| `PlacedObjectBehavior` | game_objects.h | `unk_08` | `contactForAllActors` | `PlacedObject.contactForAllActors` |
| `SoundArrayRecord` | main/init_EB00.c | `valueC` | `volume` | `volume` of `func_8000FA64` |
| `SoundDelayedState` | main/init_EB00.c | `value` | `sound` | `arg0` of `func_80010F30` |
| `SoundHandleEntry` | main/init_EB00.c | `value` | `sound` | `sound` of `func_80010BE8` |
| `SoundOwnerState` | main/init_EB00.c | `field3B` | `key` | `key` of `func_8000FA64`, `key` of `func_8000FEF0` |
| `SoundQueuedState` | main/init_EB00.c | `field8` | `farDistance` | `arg4` of `func_80010630`, `farDistance` of `func_80010344` |
| `SoundQueuedState` | main/init_EB00.c | `fieldA` | `nearDistance` | `arg3` of `func_80010630`, `nearDistance` of `func_80010344` |
| `SoundQueuedState` | main/init_EB00.c | `valueC` | `volume` | `volume` of `func_80010344`, `volume` of `func_80010630` |
| `Sub150FD514` | game/game_12A460.c | `unk0` | `actor` | `arg0` of `func_150FCFD4` |
| `Sub150FD514` | game/game_12A460.c | `unk8` | `width` | `BeamEffect.width` |
| `TextBoxEffect` | game_objects.h | `unk_16` | `countdownStart` | `TextDescriptor.countdownStart` |
| `TextBoxEffect` | game_objects.h | `unk_24` | `text` | `text` of `func_150428D4` |
| `struct108` | types.h | `unk_716` | `halfDepth` | `struct178.halfDepth` |
| `struct126` | types.h | `unk_160` | `position` | `struct108.position` |
| `struct126` | types.h | `unk_18C` | `yaw` | `struct108.yaw` |
| `struct126` | types.h | `unk_1B1` | `immune` | `struct127.immune` |
| `struct127` | types.h | `unk_1C4` | `events` | `AnimationRoute.events` |
| `struct127` | types.h | `unk_66` | `drawFlags` | `SpawnRecord.drawFlags` |
| `struct197` | types.h | `unk_14` | `animationSpeed` | `struct197.animationSpeed` |
| `struct197` | types.h | `unk_1C` | `duration` | `struct197.duration` |
| `struct197` | types.h | `unk_43` | `duration` | `struct197.duration` |
| `struct197` | types.h | `unk_4B` | `animationEndTurn` | `struct127.animationEndTurn` |
| `struct215` | game/game_CB1C0.c | `unk14` | `offsetY` | `arg4` of `func_15178C34` |
