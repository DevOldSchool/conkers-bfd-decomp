# Parameter names

[Names for approval](descriptive_name_candidates.md) · [Recorded names](README.md)

**None is applied.** 1420 parameters of 889 functions; 202 are in files that hold
a pending function ("waits").

A parameter is listed when the function passes it on unchanged to a named
parameter or stores it in a named member, and every such use gives the same
name. The rule repeats through chains of calls, so a value that three
constructors hand down to `EffectLink.group` is `group` in all three. The
parentheses say where the value goes: a member, or the function whose parameter
it becomes. Generic names (`value`, `index`, `kind`, `state`, …) are left out:
they would say no more than `argN`.

`level` stands on the other side: every caller passes the current level number.

Prototypes in `include/game_functions.h` have no parameter names, so a rename
stays inside one function.

### game/camera/camera_camera.c

| Function | Parameters |
| --- | --- |
| `func_1512317C` | `arg0` `owner` (`func_1511FC60`) |
| `func_15123934` | `arg1` `movementMode` (`struct108.movementMode`), `arg2` `motion` (`struct108.Motion`), `arg3` `angleOffsetPreset` (`struct108.angleOffsetPreset`) |
| `func_15124770` | `arg1` `secondActorIndex` (`struct108.secondActorIndex`) |
| `func_15126138` | `arg0` `camera` (`func_151247C0`) |
| `func_15126378` | `arg0` `owner` (`func_151C9BA0`) |
| `func_151283B8` | `arg0` `actor` (`func_15129934`) |
| `func_15128540` | `arg0` `owner` (`func_15126378`) |

### game/effects/blood.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1513418C` | `arg3` `group` (`func_15167A68`) |
| `func_15134908` | `arg3` `group` (`func_15167A68`) |
| `func_151356D4` | `arg4` `alpha` (`Blood356D4Particle.alpha`), `arg5` `endAlpha` (`Blood356D4Particle.endAlpha`), `arg6` `owner` (`Blood356D4Motion.owner`), `arg7` `lifetime` (`Blood356D4Particle.lifetime`), `arg8` `duration` (`Blood356D4Particle.duration`), `arg9` `period` (`Blood356D4Particle.period`), `arg11` `group` (`func_1515548C`) |
| `func_15135DD0` | `arg4` `group` (`func_151DA6F8`) |
| `func_15136698` | `arg10` `group` (`func_1513D594`) |
| `func_15136918` | `arg8` `group` (`func_1513C73C`) |
| `func_15136A50` | `arg5` `group` (`func_15134908`) |
| `func_15136C3C` | `arg7` `group` (`func_15150D1C`) |
| `func_15136F50` | `arg5` `group` (`func_151DC034`) |
| `func_15137610` | `arg5` `group` (`func_151C329C`) |
| `func_1513783C` | `arg2` `group` (`func_15136698`) |
| `func_15137C64` | `arg2` `direction` (`func_15146078`) |
| `func_151382E0` | `arg4` `group` (`func_15153F18`) |
| `func_15138424` | `arg0` `parent` (`Blood38424Burst.parent`), `arg5` `group` (`func_15132A4C`) |
| `func_15138BC0` | `arg2` `group` (`func_15138424`) |
| `func_15138C80` | `arg0` `actor` (`func_151380B4`), `arg2` `group` (`func_15138E98`) |
| `func_15138E98` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg5` `group` (`func_1513264C`) |
| `func_15139768` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg5` `group` (`func_1513264C`) |
| `func_15139D74` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg4` `group` (`func_1513264C`) |
| `func_1513A24C` | `arg10` `group` (`func_1515080C`) |
| `func_1513A48C` | `arg2` `group` (`func_15152190`) |
| `func_1513A594` | `arg4` `group` (`func_1513A5E0`) |
| `func_1513A5E0` | `arg2` `group` (`func_15152190`) |
| `func_1513A6E0` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg4` `group` (`func_1513A5E0`) |
| `func_1513ABB8` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg5` `group` (`func_1513A5E0`) |
| `func_1513B0F8` | `arg0` `owner` (`BloodParticlePacket.owner`), `arg4` `group` (`func_1513264C`) |

### game/effects/characterflamethrower.c

| Function | Parameters |
| --- | --- |
| `func_15195AA8` | `arg0` `commands` (`func_15195868`) |
| `func_15196438` | `arg0` `owner` (`CharacterFlamethrowerJet.owner`), `arg3` `group` (`func_15147A80`) |
| `func_15197148` | `arg1` `gdl` (`func_15142FBC`) |
| `func_15197A7C` | `arg0` `actor` (`CharacterFlamethrowerLocal.actor`) |
| `func_151994B8` | `arg3` `group` (`func_15147A80`) |
| `func_15199834` | `arg0` `actor` (`CharacterFlamethrowerLocal.actor`) |
| `func_1519B4B8` | `arg1` `gdl` (`func_1513F4E4`) |
| `func_1519C09C` | `arg2` `range` (`func_151602C0`), `arg7` `group` (`func_151602C0`) |

### game/effects/colourframebuffer.c

| Function | Parameters |
| --- | --- |
| `func_1515FF74` | `arg3` `group` (`func_15167A68`) |

### game/effects/effects_sfx_w1_bee_cavern.c

| Function | Parameters |
| --- | --- |
| `func_150BDE90` | `arg2` `group` (`func_15149130`) |
| `func_150BE494` | `arg2` `group` (`func_1515080C`) |

### game/effects/effects_sight.c

| Function | Parameters |
| --- | --- |
| `func_151C756C` | `arg23` `group` (`func_1513D4B8`) |
| `func_151C87E0` | `arg0` `actor` (`func_1507C3E0`) |
| `func_151C899C` | `arg0` `actor` (`func_1505D024`) |
| `func_151C8FCC` | `arg9` `group` (`func_151407D0`) |
| `func_151C9198` | `arg4` `owner` (`SightSpawnDescriptor.owner`), `arg8` `group` (`func_15132A4C`) |
| `func_151C9740` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151541B8`) |
| `func_151C9AC0` | `arg2` `group` (`func_151ABE40`) |
| `func_151C9BA0` | `arg0` `owner` (`func_151CB5FC`) |
| `func_151C9DE8` | `arg0` `owner` (`func_151CB5FC`), `arg4` `group` (`func_150BDE90`) |
| `func_151C9F38` | `arg0` `owner` (`SightTwinPayload.owner`) |
| `func_151CA6A0` | `arg0` `owner` (`SightTwinPayload.owner`) |
| `func_151CAD28` | `arg0` `owner` (`SightTwinPayload.owner`) |
| `func_151CB5FC` | `arg0` `owner` (`SightCrosshairPayload.owner`) |
| `func_151CC524` | `arg0` `owner` (`SightTwinPayload.owner`), `arg1` `red` (`SightTwinSpawn.red`), `arg2` `green` (`SightTwinSpawn.green`), `arg3` `blue` (`SightTwinSpawn.blue`) |
| `func_151CC840` | `arg0` `owner` (`SightTwinPayload.owner`), `arg1` `red` (`SightTwinSpawn.red`), `arg2` `green` (`SightTwinSpawn.green`), `arg3` `blue` (`SightTwinSpawn.blue`) |
| `func_151CCD1C` | `arg0` `owner` (`SightTwinPayload.owner`), `arg1` `red` (`SightTwinSpawn.red`), `arg2` `green` (`SightTwinSpawn.green`), `arg3` `blue` (`SightTwinSpawn.blue`) |
| `func_151CCF08` | `arg0` `owner` (`SightPanelPayload.owner`) |

### game/effects/holtenrope.c

| Function | Parameters |
| --- | --- |
| `func_151B30B0` | `arg4` `group` (`func_15167A68`) |
| `func_151B32C8` | `arg0` `gdl` (`func_15142FBC`) |

### game/effects/light.c

| Function | Parameters |
| --- | --- |
| `func_151602C0` | `arg2` `range` (`func_1515D5F8`), `arg6` `objectMask` (`func_1515D5F8`), `arg7` `disabled` (`func_1515D5F8`), `arg10` `group` (`func_1516037C`) |
| `func_1516037C` | `arg1` `light` (`LightEffect.light`), `arg4` `group` (`func_15167A68`) |
| `func_15160A58` | `arg0` `actor` (`LightJoint.actor`), `arg1` `joint` (`LightJoint.joint`), `arg3` `flags` (`LightSettings.flags`), `arg4` `timer` (`LightSettings.timer`), `arg5` `range` (`func_151602C0`) |
| `func_15160CDC` | `arg0` `actor` (`LightRay.actor`), `arg1` `joint` (`LightRay.joint`), `arg4` `rangeScale` (`LightRay.rangeScale`), `arg5` `flags` (`LightSettings.flags`), `arg6` `timer` (`LightSettings.timer`), `arg7` `range` (`func_151602C0`), `arg12` `eventCallback` (`LightRay.eventCallback`), `arg15` `group` (`func_151602C0`) |
| `func_1516127C` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_15161334` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_15161408` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_15161494` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_15161540` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_151615F8` | `arg0` `light` (`func_1516037C`), `arg3` `callbackSet` (`LightSettings.callbackSet`), `arg5` `group` (`func_1516037C`) |
| `func_151619A0` | `arg1` `timer` (`LightSettings.timer`), `arg3` `group` (`func_151602C0`) |
| `func_15161E24` | `arg0` `actor` (`LightOwner.actor`), `arg2` `flags` (`LightSettings.flags`), `arg3` `timer` (`LightSettings.timer`), `arg4` `range` (`func_151602C0`), `arg9` `group` (`func_151602C0`) |
| `func_15162034` | `arg0` `light` (`func_1516037C`), `arg2` `group` (`func_1516037C`) |
| `func_151623F4` | `arg0` `light` (`func_1516037C`), `arg2` `callbackSet` (`LightSettings.callbackSet`), `arg3` `flags` (`LightSettings.flags`), `arg4` `updateCallback` (`LightSettings.updateCallback`), `arg5` `timer` (`LightSettings.timer`), `arg7` `group` (`func_1516037C`) |
| `func_15162740` | `arg0` `light` (`func_1516037C`), `arg2` `callbackSet` (`LightSettings.callbackSet`), `arg3` `flags` (`LightSettings.flags`), `arg4` `timer` (`LightSettings.timer`), `arg5` `updateCallback` (`LightSettings.updateCallback`), `arg7` `group` (`func_1516037C`) |
| `func_1516284C` | `arg5` `objectMask` (`func_151602C0`), `arg6` `disabled` (`func_151602C0`), `arg10` `group` (`func_151602C0`) |
| `func_1516295C` | `arg0` `light` (`func_1516037C`), `arg2` `callbackSet` (`LightSettings.callbackSet`), `arg3` `flags` (`LightSettings.flags`), `arg4` `timer` (`LightSettings.timer`), `arg5` `updateCallback` (`LightSettings.updateCallback`), `arg12` `group` (`func_1516037C`) |
| `func_15162FAC` | `arg0` `light` (`func_1516037C`), `arg2` `callbackSet` (`LightSettings.callbackSet`), `arg3` `flags` (`LightSettings.flags`), `arg4` `timer` (`LightSettings.timer`), `arg5` `updateCallback` (`LightSettings.updateCallback`), `arg7` `group` (`func_1516037C`) |
| `func_15163414` | `arg4` `updateCallback` (`LightTarget.updateCallback`), `arg5` `eventCallback` (`LightTarget.eventCallback`), `arg6` `range` (`func_151602C0`), `arg10` `objectMask` (`func_151602C0`), `arg11` `disabled` (`func_151602C0`), `arg14` `group` (`func_151602C0`) |
| `func_15163604` | `arg0` `light` (`func_1516037C`), `arg2` `callbackSet` (`LightSettings.callbackSet`), `arg3` `timer` (`LightSettings.timer`), `arg4` `flags` (`LightSettings.flags`), `arg7` `group` (`func_1516037C`) |
| `func_1516381C` | `arg0` `light` (`func_1516037C`), `arg1` `callbackSet` (`LightSettings.callbackSet`), `arg3` `group` (`func_1516037C`) |
| `func_1516387C` | `arg0` `light` (`func_1516037C`), `arg1` `flags` (`LightSettings.flags`), `arg2` `updateCallback` (`LightSettings.updateCallback`), `arg3` `timer` (`LightSettings.timer`), `arg4` `callbackSet` (`LightSettings.callbackSet`), `arg7` `group` (`func_1516037C`) |
| `func_15163A60` | `arg0` `objectId` (`func_151149AC`), `arg2` `group` (`func_151602C0`) |
| `func_15163BE8` | `arg0` `actor` (`func_15160A58`) |
| `func_15164208` | `arg0` `light` (`func_1516037C`), `arg3` `group` (`func_1516037C`) |

### game/game_100810.c

| Function | Parameters |
| --- | --- |
| `func_150D3360` | `arg0` `actor` (`Game100810Link.actor`), `arg2` `group` (`func_15147A80`) |
| `func_150D4D58` | `arg4` `group` (`func_15130280`) |

### game/game_1028F0.c

| Function | Parameters |
| --- | --- |
| `func_150D5440` | `arg0` `owner` (`Game1028F0D5440Packet.owner`), `arg2` `group` (`func_15149130`) |
| `func_150D5A6C` | `arg0` `owner` (`Game1028F0Fragment.owner`), `arg2` `group` (`func_15132A4C`) |
| `func_150D6388` | `arg2` `group` (`func_151541B8`) |
| `func_150D6434` | `arg2` `group` (`func_15154884`) |
| `func_150D65F0` | `arg3` `group` (`func_151A5D58`) |
| `func_150D66A4` | `arg2` `group` (`func_15182670`) |

### game/game_103BE0.c

| Function | Parameters |
| --- | --- |
| `func_150D6730` | `arg0` `owner` (`Game103BE0LinkA.owner`), `arg2` `group` (`func_15130280`) |

### game/game_1045D0.c

| Function | Parameters |
| --- | --- |
| `func_150D7120` | `arg1` `owner` (`func_1514FCE8`), `arg2` `group` (`func_151C04F8`) |
| `func_150D728C` | `arg3` `owner` (`func_1514FB98`), `arg4` `group` (`func_151C04F8`) |

### game/game_105FC0.c

| Function | Parameters |
| --- | --- |
| `func_150D8B88` | `arg0` `owner` (`Game105FC0Payload.owner`) |
| `func_150D9C7C` | `arg1` `gdl` (`func_1513F4E4`) |

### game/game_108320.c

| Function | Parameters |
| --- | --- |
| `func_150DAE70` | `arg3` `group` (`func_1513D524`) |
| `func_150DB518` | `arg0` `position` (`Game108320Payload.position`), `arg1` `yaw` (`Game108320Payload.yaw`), `arg2` `halfWidth` (`Game108320Payload.halfWidth`), `arg3` `alpha` (`Game108320Payload.alpha`), `arg4` `halfHeight` (`Game108320Payload.halfHeight`), `arg7` `group` (`func_1513D524`) |

### game/game_108E90.c

| Function | Parameters |
| --- | --- |
| `func_150DB9E0` | `arg0` `owner` (`func_15196438`) |

### game/game_10A350.c

| Function | Parameters |
| --- | --- |
| `func_150DD640` | `arg1` `gdl` (`func_15142FBC`) |

### game/game_10B7D0.c

| Function | Parameters |
| --- | --- |
| `func_150DE32C` | `arg1` `groundY` (`func_150A32B4`) |

### game/game_10C170.c

| Function | Parameters |
| --- | --- |
| `func_150DECC0` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151A6F00`) |
| `func_150DF4B8` | `arg4` `group` (`func_15149550`) |

### game/game_10D7B0.c

| Function | Parameters |
| --- | --- |
| `func_150E0348` | `arg2` `group` (`func_1513418C`) |
| `func_150E06D8` | `arg0` `actor` (`func_15102B38`), `arg3` `group` (`func_15102B38`) |

### game/game_10DD20.c

| Function | Parameters |
| --- | --- |
| `func_150E0870` | `arg0` `actor` (`func_151D40D4`), `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151541B8`) |

### game/game_10E510.c

| Function | Parameters |
| --- | --- |
| `func_150E1060` | `arg2` `group` (`func_15149130`) |

### game/game_10EF60.c

| Function | Parameters |
| --- | --- |
| `func_150E1AB0` | `arg7` `scale` (`Game10EF60Effect.scale`), `arg8` `speed` (`Game10EF60Effect.speed`), `arg9` `range` (`Game10EF60Effect.range`), `arg10` `rate` (`Game10EF60Effect.rate`), `arg11` `lifetime` (`Game10EF60Effect.lifetime`), `arg12` `material` (`Game10EF60Effect.material`), `arg16` `owner` (`Game10EF60Effect.owner`), `arg19` `timeout` (`Game10EF60Effect.timeout`) |
| `func_150E28DC` | `arg0` `gdl` (`func_15142FBC`) |
| `func_150E2DB4` | `arg0` `owner` (`func_150E1AB0`), `arg3` `timeout` (`func_150E1AB0`), `arg12` `lifetime` (`func_150E1AB0`) |
| `func_150E2EA4` | `arg0` `owner` (`func_150E1AB0`), `arg3` `timeout` (`func_150E1AB0`), `arg12` `lifetime` (`func_150E1AB0`), `arg13` `range` (`func_150E1AB0`), `arg14` `rate` (`func_150E1AB0`), `arg16` `scale` (`func_150E1AB0`) |

### game/game_1104D0.c

| Function | Parameters |
| --- | --- |
| `func_150E3020` | `arg7` `speed` (`SweepEffect.speed`), `arg8` `targetActor` (`SweepEffect.targetActor`), `arg12` `targetPosition` (`SweepEffect.targetPosition`), `arg13` `timer` (`SweepEffect.timer`) |
| `func_150E32D0` | `arg3` `targetActor` (`func_150E3020`), `arg5` `speed` (`func_150E3020`) |
| `func_150E3340` | `arg2` `targetPosition` (`func_150E3020`), `arg3` `timer` (`func_150E3020`) |
| `func_150E3414` | `arg6` `targetActor` (`func_150E3020`), `arg8` `speed` (`func_150E3020`) |

### game/game_111A00.c

| Function | Parameters |
| --- | --- |
| `func_150E4550` | `arg0` `posX` (`func_15171F04`), `arg1` `posY` (`func_15171F04`), `arg2` `posZ` (`func_15171F04`), `arg5` `surface` (`func_15171F04`) |
| `func_150E4928` | `arg0` `placedObject` (`func_1511490C`) |

### game/game_113480.c

| Function | Parameters |
| --- | --- |
| `func_150E5FD0` | `arg6` `group` (`func_1513D524`), `arg9` `life` (`Game113480Packet.life`) |

### game/game_113D60.c

| Function | Parameters |
| --- | --- |
| `func_150E7290` | `arg2` `group` (`func_15164F0C`) |
| `func_150E75A0` | `arg2` `lifetime` (`Game114740Rectangle.lifetime`), `arg11` `group` (`func_1515548C`) |
| `func_150E76D0` | `arg1` `lifetime` (`Game114B80Rectangle.lifetime`), `arg10` `group` (`func_1515548C`) |
| `func_150E7994` | `arg1` `rate` (`Game114B80CurveHeader.rate`), `arg3` `group` (`func_151491F4`) |
| `func_150E7FEC` | `arg11` `group` (`func_1513C650`) |
| `func_150E81A8` | `arg1` `owner` (`func_1514FCE8`), `arg2` `group` (`func_151D3FF4`) |
| `func_150E83AC` | `arg3` `group` (`func_15149130`) |

### game/game_116D40.c

| Function | Parameters |
| --- | --- |
| `func_150E9890` | `arg4` `group` (`func_151602C0`) |

### game/game_1188E0.c

| Function | Parameters |
| --- | --- |
| `func_150EBC80` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151D8868`) |

### game/game_119370.c

| Function | Parameters |
| --- | --- |
| `func_150EBEC0` | `arg3` `group` (`func_151602C0`) |

### game/game_1199D0.c

| Function | Parameters |
| --- | --- |
| `func_150ECA68` | `arg0` `actor` (`Game1199D0SpawnParams.actor`), `arg8` `group` (`func_15149130`) |
| `func_150ECC00` | `arg0` `actor` (`func_150ECA68`), `arg2` `group` (`func_150ECA68`) |

### game/game_11A680.c (waits)

| Function | Parameters |
| --- | --- |
| `func_150ED748` | `arg0` `owner` (`func_15052590`) |
| `func_150EEDA8` | `arg0` `owner` (`func_15052590`) |

### game/game_11C2B0.c

| Function | Parameters |
| --- | --- |
| `func_150EEE00` | `arg1` `slot` (`func_150EEF80`) |
| `func_150EEF80` | `arg1` `slot` (`Game11C2B0Link.slot`), `arg3` `group` (`func_151A7950`) |

### game/game_11D030.c

| Function | Parameters |
| --- | --- |
| `func_150EFEC8` | `arg0` `actor` (`Game11D030SpawnOwner.actor`), `arg7` `group` (`func_151407D0`) |
| `func_150F0198` | `arg0` `range` (`func_151602C0`), `arg6` `group` (`func_151602C0`) |

### game/game_11D830.c

| Function | Parameters |
| --- | --- |
| `func_150F03F8` | `arg3` `group` (`func_151602C0`) |
| `func_150F0938` | `arg0` `actor` (`func_15160A58`) |
| `func_150F0BEC` | `arg0` `actor` (`Game11D830SpawnTail.actor`) |
| `func_150F10D4` | `arg0` `actor` (`Game11D830SpawnPacket.actor`) |
| `func_150F16DC` | `arg0` `actor` (`func_15102B38`), `arg4` `group` (`func_151602C0`) |
| `func_150F1D10` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_15152190`) |

### game/game_11F6E0.c

| Function | Parameters |
| --- | --- |
| `func_150F2230` | `arg2` `group` (`func_151C329C`) |

### game/game_11FF10.c

| Function | Parameters |
| --- | --- |
| `func_150F2C8C` | `arg0` `owner` (`Game11FF10F2C8CPacket.owner`) |

### game/game_120950.c

| Function | Parameters |
| --- | --- |
| `func_150F34F4` | `arg0` `owner` (`func_15052590`) |

### game/game_121A20.c

| Function | Parameters |
| --- | --- |
| `func_150F4570` | `arg9` `group` (`func_1513264C`) |
| `func_150F4D5C` | `arg4` `group` (`func_15149130`) |

### game/game_122B60.c

| Function | Parameters |
| --- | --- |
| `func_150F5C08` | `arg1` `initialTimer` (`func_15149130`), `arg3` `group` (`func_15149130`) |

### game/game_124260.c

| Function | Parameters |
| --- | --- |
| `func_150F6DE4` | `arg0` `owner` (`Game124260Spawn.owner`) |

### game/game_124920.c

| Function | Parameters |
| --- | --- |
| `func_150F7470` | `arg19` `group` (`func_1513264C`) |
| `func_150F7F8C` | `arg2` `group` (`func_151541B8`) |
| `func_150F802C` | `arg3` `group` (`func_1513264C`) |

### game/game_126BD0.c

| Function | Parameters |
| --- | --- |
| `func_150F97EC` | `arg0` `actor` (`func_15102B38`), `arg2` `group` (`func_15102B38`) |
| `func_150F9950` | `arg0` `owner` (`func_151D4408`), `arg2` `group` (`func_151D4408`) |

### game/game_127060.c

| Function | Parameters |
| --- | --- |
| `func_150F9BB0` | `arg2` `group` (`func_151D8868`) |
| `func_150FA520` | `arg3` `group` (`func_151C329C`) |
| `func_150FAA40` | `arg1` `group` (`func_15149130`) |
| `func_150FAE18` | `arg2` `group` (`func_1515548C`) |

### game/game_128790.c

| Function | Parameters |
| --- | --- |
| `func_150FB324` | `arg0` `owner` (`func_151D4408`), `arg2` `group` (`func_151D4408`) |

### game/game_128D70.c

| Function | Parameters |
| --- | --- |
| `func_150FB8C0` | `arg0` `actor` (`func_15102B38`), `arg1` `side` (`Game128D70Target.side`), `arg5` `group` (`func_151602C0`) |
| `func_150FC438` | `arg0` `owner` (`Game128D70Owner.owner`) |

### game/game_12A460.c

| Function | Parameters |
| --- | --- |
| `func_150FCFD4` | `arg0` `actor` (`func_1505D024`), `arg2` `group` (`func_1513D594`) |

### game/game_12B250.c

| Function | Parameters |
| --- | --- |
| `func_150FDDA0` | `arg0` `owner` (`func_151C229C`), `arg2` `group` (`func_151C229C`) |
| `func_150FDF38` | `arg0` `actor` (`func_150FE0B8`), `arg2` `group` (`func_151D3F14`) |
| `func_150FE0B8` | `arg0` `actor` (`func_15102B38`), `arg3` `group` (`func_15102B38`) |

### game/game_12B7D0.c

| Function | Parameters |
| --- | --- |
| `func_150FE320` | `arg0` `owner` (`func_151C229C`), `arg2` `group` (`func_151C229C`) |
| `func_150FE49C` | `arg0` `actor` (`func_150FE604`), `arg2` `group` (`func_151D3F14`) |
| `func_150FE604` | `arg0` `actor` (`func_15102B38`), `arg3` `group` (`func_15102B38`) |

### game/game_12BD10.c

| Function | Parameters |
| --- | --- |
| `func_150FE860` | `arg0` `owner` (`func_151C229C`), `arg2` `group` (`func_151D4408`) |
| `func_150FEC28` | `arg0` `actor` (`func_15102B38`), `arg6` `group` (`func_15102B38`) |

### game/game_12C1E0.c

| Function | Parameters |
| --- | --- |
| `func_150FED30` | `arg0` `owner` (`func_151D4408`), `arg2` `group` (`func_151D4408`) |
| `func_150FF084` | `arg0` `owner` (`func_151D4408`), `arg2` `group` (`func_151D4408`) |
| `func_150FF474` | `arg3` `group` (`func_1513D2F0`) |

### game/game_12CCF0.c

| Function | Parameters |
| --- | --- |
| `func_150FF840` | `arg0` `actor` (`func_15102B38`), `arg4` `group` (`func_15102B38`) |
| `func_150FFD84` | `arg3` `group` (`func_15130280`) |

### game/game_12D630.c

| Function | Parameters |
| --- | --- |
| `func_151001B4` | `arg0` `actor` (`Game12D630EffectPacket.actor`) |

### game/game_12DAB0.c

| Function | Parameters |
| --- | --- |
| `func_15100600` | `arg14` `group` (`func_151602C0`) |

### game/game_12F400.c

| Function | Parameters |
| --- | --- |
| `func_151026BC` | `arg0` `owner` (`func_15100600`), `arg1` `lifetime` (`func_15100600`), `arg3` `aimed` (`func_15100600`), `arg5` `group` (`func_15100600`) |

### game/game_12FDD0.c

| Function | Parameters |
| --- | --- |
| `func_15102920` | `arg4` `lifetime` (`Game12FDD0Particle.lifetime`), `arg9` `group` (`func_1513C650`) |
| `func_15102B38` | `arg0` `actor` (`EffectOwner.actor`), `arg5` `lifetime` (`Game12FDD0Effect.lifetime`), `arg11` `part` (`Game130240Link.part`), `arg13` `group` (`func_1513D2F0`) |

### game/game_130240.c

| Function | Parameters |
| --- | --- |
| `func_15103254` | `arg6` `group` (`func_15130374`) |

### game/game_130B40.c

| Function | Parameters |
| --- | --- |
| `func_151036B4` | `arg2` `group` (`func_15152190`) |

### game/game_1312F0.c

| Function | Parameters |
| --- | --- |
| `func_15103E40` | `arg1` `actor` (`func_151D40D4`), `arg6` `group` (`func_151541B8`) |

### game/game_133190.c

| Function | Parameters |
| --- | --- |
| `func_15105CE0` | `arg3` `group` (`func_15167A68`) |
| `func_15106F98` | `arg7` `group` (`func_15149130`) |
| `func_15107700` | `arg0` `owner` (`Game133190Owner.owner`), `arg5` `width` (`Game133190Beam.width`), `arg6` `scale` (`Game133190Beam.scale`), `arg7` `lower` (`Game133190Beam.lower`), `arg8` `upper` (`Game133190Beam.upper`), `arg11` `group` (`func_15105CE0`) |
| `func_15107B78` | `arg4` `group` (`func_151C329C`) |
| `func_15107C1C` | `arg0` `owner` (`Game133190Attachment.owner`), `arg1` `transform` (`Game133190Attachment.transform`), `arg5` `life` (`Game133190Beam.life`), `arg7` `width` (`Game133190Beam.width`), `arg8` `scale` (`Game133190Beam.scale`), `arg9` `lower` (`Game133190Beam.lower`), `arg10` `upper` (`Game133190Beam.upper`), `arg13` `group` (`func_15105CE0`) |

### game/game_1355D0.c

| Function | Parameters |
| --- | --- |
| `func_15108120` | `arg2` `group` (`func_150E83AC`) |

### game/game_135D00.c

| Function | Parameters |
| --- | --- |
| `func_15108850` | `arg0` `light` (`func_1516037C`) |
| `func_15108FFC` | `arg0` `track` (`Game135D00DispatchMessage.track`), `arg1` `time` (`Game135D00DispatchMessage.time`) |

### game/game_1368C0.c

| Function | Parameters |
| --- | --- |
| `func_15109410` | `arg7` `group` (`func_15149130`) |
| `func_15109ED4` | `arg7` `group` (`func_15149130`) |
| `func_1510A344` | `arg1` `initialTimer` (`func_15149130`), `arg3` `group` (`func_15149130`) |

### game/game_138520.c

| Function | Parameters |
| --- | --- |
| `func_1510B128` | `arg3` `scale` (`func_1510B5F8`) |
| `func_1510B32C` | `arg3` `scale` (`func_1510B128`) |
| `func_1510B458` | `arg1` `near` (`func_1510B5F8`), `arg2` `far` (`func_1510B5F8`) |
| `func_1510B5F8` | `arg1` `perspNorm` (`guPerspectiveF`), `arg2` `fovy` (`guPerspectiveF`), `arg3` `aspect` (`guPerspectiveF`), `arg4` `near` (`guPerspectiveF`), `arg5` `far` (`guPerspectiveF`), `arg6` `scale` (`guPerspectiveF`) |

### game/game_138B40.c

| Function | Parameters |
| --- | --- |
| `func_1510B9D0` | `arg1` `viewport` (`func_1515D914`) |

### game/game_139410.c

| Function | Parameters |
| --- | --- |
| `func_1510C4AC` | `arg0` `texture` (`func_1510BF60`), `arg1` `disabled` (`Game139410Record.disabled`), `arg2` `rate` (`Game139410Record.rate`), `arg3` `amplitude` (`Game139410Record.amplitude`) |

### game/game_139FC0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1510D0EC` | `arg0` `resourceIndex` (`func_1510D374`) |

### game/game_13AAE0.c

| Function | Parameters |
| --- | --- |
| `func_1510D694` | `arg0` `resourceIndex` (`func_1510D608`) |

### game/game_13ABD0.c

| Function | Parameters |
| --- | --- |
| `func_1510D720` | `arg0` `resourceIndex` (`func_1510D608`) |
| `func_1510D874` | `arg1` `pixelBase` (`Game13ABD0Binding.pixelBase`), `arg2` `paletteBase` (`Game13ABD0Binding.paletteBase`), `arg3` `pixelSegment` (`Game13ABD0Binding.pixelSegment`), `arg4` `paletteSegment` (`Game13ABD0Binding.paletteSegment`) |

### game/game_13AE20.c

| Function | Parameters |
| --- | --- |
| `func_1510D970` | `arg2` `texture` (`Game13AE20RenderState.texture`), `arg4` `flags` (`Game13AE20RenderState.flags`) |

### game/game_13D350.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1510FEA0` | `arg1` `level` (callers pass the level number) |
| `func_15110544` | `arg1` `ulx` (`func_1501A6CC`), `arg2` `uly` (`func_1501A6CC`), `arg3` `lrx` (`func_1501A6CC`), `arg4` `lry` (`func_1501A6CC`) |
| `func_1511172C` | `arg0` `selection` (`SceneHeader.selection`) |
| `func_15111AF4` | `arg7` `limit` (`func_15110CFC`) |

### game/game_144C70.c

| Function | Parameters |
| --- | --- |
| `func_151194D4` | `arg3` `group` (`Game144C70Vertex.group`) |

### game/game_147C70.c

| Function | Parameters |
| --- | --- |
| `func_1511A838` | `arg0` `placedObject` (`func_1511490C`) |

### game/game_14D110.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1511FC60` | `arg0` `owner` (`func_151C9BA0`) |

### game/game_14F580.c

| Function | Parameters |
| --- | --- |
| `func_151220D0` | `arg0` `actor` (`func_15122980`) |
| `func_15122170` | `arg0` `actor` (`func_1512E140`) |

### game/game_14F8F0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_15122980` | `arg0` `actor` (`func_1512E140`) |

### game/game_157840.c

| Function | Parameters |
| --- | --- |
| `func_1512BB10` | `arg0` `owner` (`Game1512BB10Probe.owner`) |

### game/game_15BD90.c

| Function | Parameters |
| --- | --- |
| `func_1512E8E0` | `arg0` `actor` (`func_1512DD50`) |

### game/game_15D730.c

| Function | Parameters |
| --- | --- |
| `func_15130280` | `arg5` `group` (`func_15167A68`) |
| `func_15130374` | `arg4` `group` (`func_15130280`) |
| `func_15131EE4` | `arg3` `group` (`func_15130280`) |

### game/game_15F680.c

| Function | Parameters |
| --- | --- |
| `func_1513264C` | `arg6` `group` (`func_15167A68`) |
| `func_15132A4C` | `arg0` `src` (`func_1513264C`), `arg5` `group` (`func_1513264C`) |
| `func_15132B80` | `arg0` `gdl` (`func_15142C10`), `arg2` `viewport` (`func_151462C8`) |

### game/game_168A90.c

| Function | Parameters |
| --- | --- |
| `func_1513B5E0` | `arg4` `group` (`func_15167A68`) |

### game/game_169510.c

| Function | Parameters |
| --- | --- |
| `func_1513C350` | `arg2` `updateCallback` (`QuadEffect.updateCallback`), `arg3` `expiredCallback` (`QuadEffect.expiredCallback`), `arg5` `maxLights` (`EffectLights.maxLights`), `arg6` `mask` (`EffectLights.mask`), `arg10` `group` (`func_15167A68`) |
| `func_1513C4EC` | `arg2` `updateCallback` (`func_1513C350`), `arg3` `expiredCallback` (`func_1513C350`), `arg7` `width` (`func_1513E13C`), `arg8` `depth` (`func_1513E13C`), `arg9` `angle` (`func_1513E13C`), `arg11` `maxLights` (`func_1513C350`), `arg12` `mask` (`func_1513C350`), `arg15` `group` (`func_1513C350`) |
| `func_1513C5B0` | `arg2` `updateCallback` (`func_1513C350`), `arg3` `expiredCallback` (`func_1513C350`), `arg7` `width` (`func_1513E13C`), `arg8` `depth` (`func_1513E13C`), `arg9` `angle` (`func_1513E13C`), `arg13` `group` (`func_1513C350`) |
| `func_1513C650` | `arg1` `updateCallback` (`func_1513C350`), `arg2` `expiredCallback` (`func_1513C350`), `arg11` `maxLights` (`func_1513C350`), `arg12` `mask` (`func_1513C350`), `arg15` `group` (`func_1513C350`) |
| `func_1513C73C` | `arg1` `updateCallback` (`func_1513C350`), `arg2` `expiredCallback` (`func_1513C350`), `arg13` `group` (`func_1513C350`) |
| `func_1513C804` | `arg2` `updateCallback` (`func_1513C350`), `arg3` `expiredCallback` (`func_1513C350`), `arg14` `group` (`func_1513C350`) |
| `func_1513D2F0` | `arg7` `maxLights` (`EffectLights.maxLights`), `arg8` `mask` (`EffectLights.mask`), `arg11` `group` (`func_15167A68`) |
| `func_1513D4B8` | `arg9` `group` (`func_1513D2F0`) |
| `func_1513D524` | `arg8` `group` (`func_1513D2F0`) |
| `func_1513D594` | `arg6` `angle` (`func_1513D6FC`), `arg11` `maxLights` (`func_1513D2F0`), `arg12` `mask` (`func_1513D2F0`), `arg16` `group` (`func_1513D2F0`) |
| `func_1513D668` | `arg6` `angle` (`func_1513D594`), `arg14` `group` (`func_1513D594`) |
| `func_1513F680` | `arg1` `updateCallback` (`BeamEffect.updateCallback`), `arg2` `updateCallback2` (`BeamEffect.updateCallback2`), `arg3` `expiredCallback` (`BeamEffect.expiredCallback`), `arg4` `vertexCallback` (`BeamEffect.vertexCallback`) |
| `func_1513F6C0` | `arg1` `updateCallback` (`QuadEffect.updateCallback`), `arg2` `expiredCallback` (`QuadEffect.expiredCallback`) |
| `func_1513FA2C` | `arg0` `owner` (`func_1513FAB4`) |
| `func_1513FA70` | `arg0` `owner` (`func_1513FAB4`) |

### game/game_16DC80.c

| Function | Parameters |
| --- | --- |
| `func_151407D0` | `arg9` `group` (`func_1513D524`) |

### game/game_16EE20.c (waits)

| Function | Parameters |
| --- | --- |
| `func_15141A7C` | `arg0` `actor` (`func_15141C0C`) |
| `func_15141E38` | `arg0` `actor` (`EffectOwner.actor`), `arg1` `handlerIndex` (`Game16EE20ActorTimer.handlerIndex`) |
| `func_151462C8` | `arg0` `gdl` (`func_1515D914`), `arg5` `viewport` (`func_1515D914`) |

### game/game_174BF0.c

| Function | Parameters |
| --- | --- |
| `func_15147A80` | `arg10` `group` (`func_15167A68`) |
| `func_15147C4C` | `arg0` `gdl` (`func_151462C8`), `arg2` `viewport` (`func_151462C8`) |

### game/game_175250.c

| Function | Parameters |
| --- | --- |
| `func_15147DA0` | `arg3` `update` (`TrailMotion.update`), `arg4` `callback` (`TrailMotion.callback`), `arg5` `endCallback` (`TrailMotion.endCallback`), `arg6` `hitCallback` (`TrailMotion.hitCallback`), `arg7` `hitCallback3` (`TrailMotion.hitCallback3`), `arg14` `group` (`func_15147A80`) |
| `func_1514803C` | `arg1` `gdl` (`func_15142FBC`) |
| `func_15148F1C` | `arg8` `angle` (`Game175250PrimaryPacket.angle`) |

### game/game_1765E0.c

| Function | Parameters |
| --- | --- |
| `func_15149130` | `arg8` `group` (`func_15167A68`) |
| `func_151491F4` | `arg7` `group` (`func_15149130`) |

### game/game_176A00.c

| Function | Parameters |
| --- | --- |
| `func_15149550` | `arg5` `group` (`func_1513D524`) |

### game/game_177B50.c

| Function | Parameters |
| --- | --- |
| `func_1514AD9C` | `arg2` `group` (`func_15149550`) |
| `func_1514B034` | `arg2` `group` (`func_15149550`) |
| `func_1514B364` | `arg3` `group` (`func_1513D668`) |
| `func_1514B8E4` | `arg2` `lifetime` (`Game177B50Descriptor.lifetime`), `arg17` `group` (`func_1513D2F0`) |

### game/game_179F30.c

| Function | Parameters |
| --- | --- |
| `func_1514D64C` | `arg0` `actor` (`func_15160A58`) |
| `func_1514D978` | `arg0` `actor` (`func_15158BD0`) |
| `func_1514D9F4` | `arg0` `actor` (`func_1514D978`) |
| `func_1514DA38` | `arg0` `actor` (`func_15158BD0`) |
| `func_1514DAA4` | `arg0` `actor` (`func_15158BD0`) |
| `func_1514DB18` | `arg0` `actor` (`func_15158BD0`) |
| `func_1514DB64` | `arg0` `actor` (`func_151B2060`) |
| `func_1514DBB8` | `arg0` `actor` (`func_15160A58`) |
| `func_1514DC38` | `arg0` `owner` (`func_1500EE18`) |
| `func_1514DD2C` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DD4C` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DD6C` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DD8C` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DDAC` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DDCC` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DDEC` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DE0C` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DE50` | `arg0` `parentActor` (`func_1514DCAC`) |
| `func_1514DE94` | `arg0` `actor` (`func_15160A58`) |
| `func_1514E00C` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514E194` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514E31C` | `arg0` `actor` (`func_15160A58`) |
| `func_1514E508` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514E5B8` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514E668` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514E718` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514E7C8` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514F194` | `arg0` `actor` (`func_15160A58`) |
| `func_1514F308` | `arg0` `actor` (`func_15160CDC`) |
| `func_1514F3CC` | `arg0` `actor` (`Game179F30F3CCPacket.actor`) |
| `func_1514F44C` | `arg0` `owner` (`func_1518D1C0`) |
| `func_1514F4A8` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514F4D8` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514F508` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514F538` | `arg0` `actor` (`func_151D74B0`) |
| `func_1514F568` | `arg0` `owner` (`func_150C4120`) |
| `func_1514F590` | `arg0` `owner` (`func_1501175C`) |
| `func_1514F5CC` | `arg0` `actor` (`AttachedEffectPacket.actor`) |

### game/game_17CAF0.c

| Function | Parameters |
| --- | --- |
| `func_1514F8F8` | `arg5` `owner` (`func_151A2AD4`) |
| `func_1514FB98` | `arg1` `owner` (`func_1514F8F8`) |
| `func_1514FBFC` | `arg1` `owner` (`func_1514F8F8`) |
| `func_1514FCE8` | `arg1` `owner` (`func_151A2A14`) |
| `func_1514FEFC` | `arg4` `group` (`func_1514FF44`) |
| `func_1514FF44` | `arg4` `group` (`func_151D9014`) |
| `func_15150178` | `arg4` `group` (`func_151D9014`) |
| `func_15150400` | `arg3` `group` (`func_1513264C`) |
| `func_1515080C` | `arg14` `group` (`func_1513264C`) |
| `func_15150D1C` | `arg2` `group` (`func_151D9B8C`) |
| `func_15150F90` | `arg3` `group` (`func_1518A3C0`) |
| `func_151511FC` | `arg2` `group` (`func_1513D2F0`) |
| `func_15151670` | `arg2` `group` (`func_15147DA0`) |
| `func_15151A38` | `arg2` `group` (`func_15147DA0`) |
| `func_15151D6C` | `arg5` `group` (`func_15132A4C`) |
| `func_15152190` | `arg7` `group` (`func_15132A4C`) |
| `func_15152520` | `arg2` `group` (`func_15157898`) |
| `func_15152B38` | `arg2` `group` (`func_1515C2F0`) |
| `func_15153298` | `arg2` `group` (`func_15167D84`) |
| `func_15153634` | `arg1` `priority` (`Game153634Packet.priority`), `arg3` `group` (`func_15130280`) |
| `func_15153C84` | `arg4` `group` (`func_15153CCC`) |
| `func_15153CCC` | `arg4` `group` (`func_151DA6F8`) |
| `func_15153F18` | `arg4` `group` (`func_151DA6F8`) |
| `func_151541B8` | `arg1` `duration` (`Game1541B8Extra.duration`), `arg3` `alpha` (`Game1541B8Extra.alpha`), `arg6` `group` (`func_15132A4C`) |
| `func_15154684` | `arg2` `group` (`func_151C5F44`) |
| `func_15154884` | `arg1` `timer` (`Game17CAF0Pulse.timer`), `arg3` `alpha` (`Game17CAF0Pulse.alpha`), `arg5` `group` (`func_15132A4C`) |

### game/game_182140.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1515548C` | `arg6` `group` (`func_15167A68`) |

### game/game_183640.c

| Function | Parameters |
| --- | --- |
| `func_15156190` | `arg4` `group` (`func_15167A68`) |

### game/game_1844C0.c

| Function | Parameters |
| --- | --- |
| `func_15157010` | `arg2` `animationSpeed` (`func_1503F5B8`), `arg3` `maxLights` (`EffectLights.maxLights`), `arg4` `mask` (`EffectLights.mask`), `arg7` `group` (`func_15167A68`) |
| `func_15157420` | `arg0` `gdl` (`func_151462C8`), `arg2` `viewport` (`func_151462C8`) |
| `func_15157898` | `arg3` `animationSpeed` (`func_15157010`), `arg4` `maxLights` (`func_15157010`), `arg5` `mask` (`func_15157010`), `arg8` `group` (`func_15157010`) |

### game/game_185560.c

| Function | Parameters |
| --- | --- |
| `func_151580B0` | `arg1` `maxLights` (`EffectLights.maxLights`), `arg2` `mask` (`EffectLights.mask`), `arg6` `group` (`func_15167A68`) |
| `func_151581D8` | `arg4` `group` (`func_151580B0`) |
| `func_151582C8` | `arg0` `gdl` (`func_151462C8`) |

### game/game_186080.c

| Function | Parameters |
| --- | --- |
| `func_15158BD0` | `arg0` `actor` (`ActorStateEffect.actor`) |

### game/game_1865D0.c

| Function | Parameters |
| --- | --- |
| `func_1515A238` | `arg2` `rotation` (`Game1865D0Particle.rotation`), `arg3` `speed` (`Game1865D0A238Motion.speed`), `arg10` `group` (`func_15130280`) |
| `func_1515A974` | `arg0` `owner` (`Game1865D0A974Descriptor.owner`) |
| `func_1515AA84` | `arg2` `scale` (`Game1865D0Spawn.scale`) |

### game/game_188440.c

| Function | Parameters |
| --- | --- |
| `func_1515B674` | `arg0` `owner` (`Game188440Motion.owner`) |
| `func_1515BA54` | `arg0` `owner` (`func_1515B674`) |

### game/game_1890A0.c

| Function | Parameters |
| --- | --- |
| `func_1515BBF0` | `arg0` `gdl` (`func_15142B7C`) |
| `func_1515BE50` | `arg3` `group` (`func_15167A68`) |

### game/game_1897A0.c

| Function | Parameters |
| --- | --- |
| `func_1515C2F0` | `arg5` `group` (`func_15147A80`) |

### game/game_18A8F0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1515D5AC` | `arg3` `range` (`func_1515D5F8`), `arg7` `objectMask` (`func_1515D5F8`), `arg8` `disabled` (`func_1515D5F8`), `arg9` `group` (`func_1515D5F8`) |
| `func_1515D5F8` | `arg3` `range` (`PointLight.range`), `arg7` `objectMask` (`PointLight.objectMask`), `arg8` `disabled` (`PointLight.disabled`), `arg9` `group` (`PointLight.group`) |
| `func_1515E278` | `arg1` `groundY` (`func_1515EB84`) |
| `func_1515E43C` | `arg1` `groundY` (`func_1515EB84`) |
| `func_1515EB84` | `arg1` `groundY` (`struct127.groundY`) |
| `func_1515F170` | `arg1` `disabled` (`PointLight.disabled`) |
| `func_1515F1B0` | `arg0` `zone` (`WeightedZone.zone`) |
| `func_1515F2B8` | `arg0` `actor` (`func_1505D024`) |
| `func_1515FB94` | `arg0` `actor` (`func_1505D024`) |
| `func_1515FBC4` | `arg0` `actor` (`func_1505D024`) |
| `func_1515FC34` | `arg0` `actor` (`func_1505D024`) |
| `func_1515FC60` | `arg0` `actor` (`func_1505D024`) |

### game/game_191C30.c

| Function | Parameters |
| --- | --- |
| `func_15164780` | `arg3` `group` (`func_15167A68`) |
| `func_15164F0C` | `arg1` `owner` (`func_15165628`), `arg4` `group` (`func_15165628`) |
| `func_15165628` | `arg1` `owner` (`Game191C30Header.owner`), `arg5` `group` (`func_15164780`) |

### game/game_193430.c

| Function | Parameters |
| --- | --- |
| `func_15165F80` | `arg8` `group` (`func_15167A68`) |
| `func_15166118` | `arg9` `group` (`func_15167A68`) |

### game/game_193E50.c

| Function | Parameters |
| --- | --- |
| `func_151669A0` | `arg3` `scale` (`Game193E50Effect.scale`), `arg5` `group` (`func_15167A68`) |

### game/game_1944C0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_15167A68` | `arg1` `group` (`EffectLink.group`) |
| `func_15167AD8` | `arg2` `group` (`func_15167A68`) |
| `func_15167D84` | `arg3` `endCallback` (`Game1944C0MovingEffect.endCallback`), `arg5` `group` (`func_15167A68`) |
| `func_15168800` | `arg2` `group` (`func_15167A68`) |
| `func_15168BE4` | `arg2` `group` (`func_15167A68`) |
| `func_15168C4C` | `arg0` `gdl` (`func_15142FBC`) |

### game/game_196DB0.c

| Function | Parameters |
| --- | --- |
| `func_15169A48` | `arg0` `gdl` (`func_1513F4E4`) |

### game/game_197C20.c

| Function | Parameters |
| --- | --- |
| `func_1516A7B0` | `arg1` `actorIndex` (`TextDescriptor.actorIndex`), `arg3` `callback` (`TextDescriptor.callback`) |

### game/game_197F20.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1516B6BC` | `arg0` `gdl` (`func_1516C934`) |
| `func_1516C934` | `arg0` `gdl` (`func_150417AC`), `arg2` `red` (`func_150417AC`), `arg3` `green` (`func_150417AC`), `arg4` `blue` (`func_150417AC`), `arg5` `alpha` (`func_150417AC`) |

### game/game_19A8B0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1516D4E8` | `arg8` `alpha` (`Game19A8B0Motion.alpha`), `arg13` `velocityXHigh` (`Game19A8B0Motion.velocityXHigh`), `arg14` `velocityXLow` (`Game19A8B0Motion.velocityXLow`), `arg15` `velocityZHigh` (`Game19A8B0Motion.velocityZHigh`), `arg16` `velocityZLow` (`Game19A8B0Motion.velocityZLow`), `arg17` `xFraction` (`Game19A8B0Motion.xFraction`), `arg18` `zFraction` (`Game19A8B0Motion.zFraction`), `arg23` `scaleX` (`Game19A8B0Motion.scaleX`), `arg24` `scaleY` (`Game19A8B0Motion.scaleY`), `arg25` `active` (`Game19A8B0Motion.active`), `arg26` `velocityY` (`Game19A8B0Motion.velocityY`), `arg28` `action` (`func_150448D0`), `arg30` `group` (`func_15167A68`) |
| `func_1516D738` | `arg0` `gdl` (`func_15142FBC`) |
| `func_1516D99C` | `arg48` `group` (`func_15167A68`) |
| `func_1516E778` | `arg4` `group` (`func_1516D99C`) |
| `func_1516ED68` | `arg3` `group` (`func_1516D99C`) |
| `func_1516EED4` | `arg3` `group` (`func_1516D99C`) |
| `func_1516F1C0` | `arg3` `group` (`func_1516D99C`) |
| `func_1516F2F8` | `arg5` `group` (`func_1516D99C`) |
| `func_1516F548` | `arg16` `group` (`func_1516D99C`) |
| `func_1516FA88` | `arg5` `group` (`func_1516D99C`) |
| `func_1516FE1C` | `arg3` `group` (`func_1516D99C`) |
| `func_151700D8` | `arg9` `group` (`func_1516D4E8`) |
| `func_15170500` | `arg6` `group` (`func_1516D4E8`) |
| `func_151709B4` | `arg6` `group` (`func_1516D4E8`) |

### game/game_19E040.c

| Function | Parameters |
| --- | --- |
| `func_15170B90` | `arg5` `group` (`func_15168BE4`) |
| `func_15170EC4` | `arg2` `group` (`func_15170B90`) |
| `func_15170F4C` | `arg2` `group` (`func_15168BE4`) |
| `func_15171200` | `arg10` `life` (`Game70F4CPacket.life`), `arg13` `group` (`func_15168BE4`) |

### game/game_19EAB0.c

| Function | Parameters |
| --- | --- |
| `func_15171600` | `arg2` `group` (`func_151717FC`) |
| `func_151717FC` | `arg12` `group` (`func_151700D8`) |

### game/game_19EDA0.c

| Function | Parameters |
| --- | --- |
| `func_151718F0` | `arg9` `group` (`func_1516D4E8`) |

### game/game_19F150.c

| Function | Parameters |
| --- | --- |
| `func_15171CA0` | `arg7` `group` (`func_15167A68`) |
| `func_15171D4C` | `arg0` `posX` (`func_15172B20`), `arg2` `posZ` (`func_15172B20`), `arg6` `yaw` (`func_15172B20`), `arg13` `group` (`func_15171CA0`) |
| `func_15171F04` | `arg0` `posX` (`func_151725FC`), `arg1` `posY` (`func_151725FC`), `arg2` `posZ` (`func_151725FC`), `arg3` `surface` (`func_151725FC`), `arg12` `group` (`func_15171CA0`) |
| `func_15172B20` | `arg0` `vtx` (`func_151725FC`), `arg1` `posX` (`func_151725FC`), `arg3` `posZ` (`func_151725FC`), `arg4` `yaw` (`func_151725FC`), `arg7` `format` (`func_151725FC`) |

### game/game_1A0100.c

| Function | Parameters |
| --- | --- |
| `func_15172D28` | `arg0` `actor` (`func_15085430`) |
| `func_15172E7C` | `arg0` `actor` (`func_15172D28`) |

### game/game_1A0790.c (waits)

| Function | Parameters |
| --- | --- |
| `func_151732E0` | `arg0` `level` (callers pass the level number) |
| `func_151738C4` | `arg0` `level` (callers pass the level number) |

### game/game_1A0E60.c

| Function | Parameters |
| --- | --- |
| `func_15173C90` | `arg2` `objectId` (`func_151149AC`) |

### game/game_1A1B40.c

| Function | Parameters |
| --- | --- |
| `func_15174690` | `arg8` `group` (`func_15167D84`) |

### game/game_1A1E50.c

| Function | Parameters |
| --- | --- |
| `func_151749F8` | `arg0` `level` (callers pass the level number) |
| `func_15174AA4` | `arg1` `level` (callers pass the level number) |
| `func_15174B48` | `arg1` `level` (callers pass the level number) |

### game/game_1A20A0.c

| Function | Parameters |
| --- | --- |
| `func_15174BF0` | `arg1` `group` (`Game174BF0Actor.group`) |
| `func_15174FA4` | `arg1` `group` (`Game174BF0Actor.group`), `arg4` `homeZ` (`Game174BF0Actor.homeZ`) |
| `func_15175390` | `arg1` `group` (`Game174BF0Actor.group`), `arg2` `homeX` (`Game174BF0Actor.homeX`), `arg3` `homeY` (`Game174BF0Actor.homeY`), `arg4` `homeZ` (`Game174BF0Actor.homeZ`), `arg5` `range` (`Game174BF0Actor.range`), `arg7` `heightRange` (`Game174BF0Actor.heightRange`), `arg8` `minRange` (`Game174BF0Actor.minRange`), `arg9` `flags` (`Game174BF0Actor.flags`), `arg14` `phase` (`Game174BF0Actor.phase`) |
| `func_1517685C` | `arg0` `actor` (`func_15175958`) |
| `func_15176B84` | `arg0` `actor` (`func_15175958`) |

### game/game_1A48C0.c

| Function | Parameters |
| --- | --- |
| `func_15177410` | `arg8` `phaseSpeed` (`VertexEffect.phaseSpeed`), `arg9` `phaseStep` (`VertexEffect.phaseStep`) |

### game/game_1A5C00.c

| Function | Parameters |
| --- | --- |
| `func_15178750` | `arg0` `gdl` (`func_15168118`) |
| `func_15178BE4` | `arg1` `target` (`Game1A5C00Emitter.target`), `arg2` `offsetY` (`Game1A5C00Emitter.offsetY`) |
| `func_15178C34` | `arg4` `offsetY` (`Game1A5C00Emitter.offsetY`) |

### game/game_1A6300.c

| Function | Parameters |
| --- | --- |
| `func_15178E50` | `arg0` `level` (callers pass the level number) |

### game/game_1A89B0.c

| Function | Parameters |
| --- | --- |
| `func_1517D690` | `arg0` `gdl` (`func_1517D074`) |

### game/game_1AB530.c

| Function | Parameters |
| --- | --- |
| `func_1517E080` | `arg1` `intensity` (`FlareNode.intensity`) |
| `func_1517E28C` | `arg1` `level` (callers pass the level number) |

### game/game_1AC2F0.c

| Function | Parameters |
| --- | --- |
| `func_1517EE40` | `arg0` `red` (`ColorRgb.red`), `arg1` `green` (`ColorRgb.green`), `arg2` `blue` (`ColorRgb.blue`) |
| `func_1517F488` | `arg0` `red` (`ColorRgb.red`), `arg1` `green` (`ColorRgb.green`), `arg2` `blue` (`ColorRgb.blue`) |
| `func_15182670` | `arg4` `initialTimer` (`func_15149130`), `arg7` `group` (`func_15149130`) |

### game/game_1B0740.c

| Function | Parameters |
| --- | --- |
| `func_15183290` | `arg0` `homeX` (`func_15175390`), `arg1` `homeY` (`func_15175390`), `arg2` `homeZ` (`func_15174FA4`), `arg7` `range` (`func_15175390`), `arg8` `heightRange` (`func_15175390`), `arg9` `minRange` (`func_15175390`) |

### game/game_1B1600.c

| Function | Parameters |
| --- | --- |
| `func_15184FA4` | `arg0` `gdl` (`func_1502CCFC`), `arg3` `viewport` (`func_1502CCFC`) |

### game/game_1B4A90.c

| Function | Parameters |
| --- | --- |
| `func_151875E0` | `arg3` `speed` (`Game1B4A90Child.speed`), `arg4` `duration` (`Game1B4A90Owner.duration`), `arg6` `scaleYZ` (`Game1B4A90Owner.scaleYZ`), `arg7` `scaleX` (`Game1B4A90Owner.scaleX`) |

### game/game_1B5370.c

| Function | Parameters |
| --- | --- |
| `func_15187EC0` | `arg1` `rate` (`Game1B5370Fade.rate`) |

### game/game_1B5CC0.c

| Function | Parameters |
| --- | --- |
| `func_15188810` | `arg0` `actor` (`MotionTrail.actor`), `arg1` `timer` (`MotionTrail.timer`), `arg2` `maxStep` (`MotionTrail.maxStep`) |
| `func_1518894C` | `arg1` `timer` (`MotionTrail.timer`), `arg2` `maxStep` (`MotionTrail.maxStep`) |
| `func_151895F4` | `arg0` `gdl` (`func_1502C974`), `arg2` `viewport` (`func_1502C974`) |
| `func_151898C0` | `arg1` `hiddenParts` (`MotionTrail.hiddenParts`) |

### game/game_1B7870.c

| Function | Parameters |
| --- | --- |
| `func_1518A3C0` | `arg2` `scale` (`Game1B7870Payload.scale`), `arg8` `life` (`Game1B7870Descriptor.life`), `arg12` `group` (`func_151580B0`) |

### game/game_1B8B60.c

| Function | Parameters |
| --- | --- |
| `func_1518B6B0` | `arg4` `group` (`func_15132A4C`) |

### game/game_1B8F40.c

| Function | Parameters |
| --- | --- |
| `func_1518BA90` | `arg0` `owner` (`Game1B8F40Spawn.owner`), `arg2` `group` (`func_1518BCD0`) |
| `func_1518BBF4` | `arg0` `owner` (`Game1B8F40Node.owner`) |
| `func_1518BCD0` | `arg2` `group` (`func_15167A68`) |

### game/game_1BA1D0.c

| Function | Parameters |
| --- | --- |
| `func_1518CD20` | `arg2` `group` (`func_15130280`) |

### game/game_1BA670.c

| Function | Parameters |
| --- | --- |
| `func_1518D1C0` | `arg0` `owner` (`Game1BA670Spawn.owner`), `arg2` `duration` (`Game1BA670Spawn.duration`) |
| `func_1518E37C` | `arg1` `table` (`Game1BA670State.table`) |

### game/game_1BC650.c

| Function | Parameters |
| --- | --- |
| `func_1518F51C` | `arg0` `owner` (`func_1518F5D0`), `arg2` `duration` (`func_1518F5D0`), `arg9` `group` (`func_1518F5D0`) |
| `func_1518F5D0` | `arg0` `owner` (`Game1BC650Spawn.owner`), `arg2` `duration` (`Game1BC650Spawn.duration`), `arg9` `group` (`func_151D2F00`) |
| `func_1518F7C4` | `arg0` `parent` (`func_1518F8E0`) |
| `func_1518F89C` | `arg0` `parent` (`func_1518F8E0`) |
| `func_1518F8E0` | `arg0` `parent` (`Game1BC650Motion.parent`) |
| `func_1519021C` | `arg5` `group` (`func_151602C0`) |

### game/game_1BDC20.c

| Function | Parameters |
| --- | --- |
| `func_15190770` | `arg3` `group` (`func_15167A68`) |

### game/game_1BF090.c

| Function | Parameters |
| --- | --- |
| `func_15191BE0` | `arg0` `owner` (`Game1BF090Payload.owner`), `arg3` `start` (`Game1BF090Payload.start`), `arg4` `end` (`Game1BF090Payload.end`), `arg6` `scaleX` (`Game1BF090Payload.scaleX`), `arg7` `scaleY` (`Game1BF090Payload.scaleY`), `arg12` `scaleZ` (`Game1BF090Payload.scaleZ`), `arg17` `group` (`func_15149130`) |
| `func_151925C4` | `arg0` `owner` (`func_15191BE0`), `arg3` `group` (`func_15191BE0`) |

### game/game_1BFDD0.c

| Function | Parameters |
| --- | --- |
| `func_15192920` | `arg0` `owner` (`Game1BFDD0Packet.owner`) |
| `func_15192D48` | `arg0` `owner` (`Game1BFDD0Packet.owner`), `arg1` `initialTimer` (`func_151491F4`), `arg3` `group` (`func_151491F4`) |

### game/game_1C0B10.c

| Function | Parameters |
| --- | --- |
| `func_15193660` | `arg2` `group` (`func_15152520`) |

### game/game_1C1150.c

| Function | Parameters |
| --- | --- |
| `func_15193CA0` | `arg3` `group` (`func_151C329C`) |
| `func_15194320` | `arg1` `owner` (`func_1518D1C0`) |
| `func_15194394` | `arg1` `owner` (`func_1518D1C0`) |
| `func_15194BF0` | `arg1` `actor` (`func_15063B64`) |
| `func_15194D80` | `arg1` `owner` (`func_15194FF4`) |
| `func_15194DA4` | `arg1` `owner` (`func_15194FF4`) |
| `func_15194DC8` | `arg1` `owner` (`func_1518D1C0`) |
| `func_15194EA8` | `arg1` `actor` (`func_15194BF0`) |
| `func_15194FF4` | `arg1` `owner` (`func_1518F51C`) |

### game/game_1CA420.c

| Function | Parameters |
| --- | --- |
| `func_1519D030` | `arg0` `owner` (`Game1CA420TrailData.owner`), `arg2` `lifetime` (`Game1CA420TrailSpawn.lifetime`), `arg5` `group` (`func_15147A80`) |
| `func_1519D9F4` | `arg1` `gdl` (`func_15142FBC`) |
| `func_1519E1F4` | `arg0` `owner` (`Game1CA420TrailData.owner`) |
| `func_1519E3BC` | `arg0` `owner` (`func_1519D030`), `arg1` `initialTimer` (`func_151491F4`), `arg3` `group` (`func_151491F4`) |
| `func_1519E6BC` | `arg0` `actor` (`Game1CA420Link.actor`) |

### game/game_1CBE20.c

| Function | Parameters |
| --- | --- |
| `func_1519E970` | `arg0` `timer` (`Game1CBE20Effect.timer`), `arg1` `owner` (`Game1CBE20Effect.owner`), `arg6` `group` (`func_15167A68`) |
| `func_1519EA78` | `arg4` `group` (`func_15152190`) |
| `func_1519EB8C` | `arg4` `group` (`func_1513264C`) |
| `func_1519ED84` | `arg4` `group` (`func_1513D2F0`) |

### game/game_1CC440.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1519F1C8` | `arg0` `owner` (`Game1CC440Config.owner`) |
| `func_1519F3B8` | `arg0` `owner` (`func_1519F1C8`) |
| `func_1519FE6C` | `arg1` `gdl` (`func_15142FBC`) |

### game/game_1CDEC0.c

| Function | Parameters |
| --- | --- |
| `func_151A0A10` | `arg1` `initialTimer` (`func_151491F4`), `arg3` `group` (`func_151491F4`) |

### game/game_1CE2F0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_151A26EC` | `arg16` `group` (`func_15130374`) |
| `func_151A2A14` | `arg0` `position` (`func_151A2C24`), `arg7` `speed` (`func_151A2C24`), `arg8` `drag` (`func_151A2C24`), `arg11` `lifeBase` (`func_151A2C24`), `arg12` `lifeRange` (`func_151A2C24`), `arg15` `fadeSteps` (`func_151A2C24`), `arg16` `trackSteps` (`func_151A2C24`), `arg17` `eventIndex` (`func_151A2C24`), `arg18` `owner` (`func_151A2C24`) |
| `func_151A2AD4` | `arg0` `position` (`func_151A2C24`), `arg1` `origin` (`func_151A2C24`), `arg5` `speed` (`func_151A2C24`), `arg6` `drag` (`func_151A2C24`), `arg9` `lifeBase` (`func_151A2C24`), `arg10` `lifeRange` (`func_151A2C24`), `arg13` `fadeSteps` (`func_151A2C24`), `arg14` `trackSteps` (`func_151A2C24`), `arg15` `eventIndex` (`func_151A2C24`), `arg16` `owner` (`func_151A2C24`) |
| `func_151A2C24` | `arg9` `drag` (`func_151A26EC`), `arg16` `fadeSteps` (`func_151A26EC`), `arg17` `trackSteps` (`func_151A26EC`) |

### game/game_1D0840.c

| Function | Parameters |
| --- | --- |
| `func_151A3BE4` | `arg1` `gdl` (`func_15142FBC`) |

### game/game_1D2480.c

| Function | Parameters |
| --- | --- |
| `func_151A5170` | `arg0` `gdl` (`func_15142FBC`) |

### game/game_1D2B10.c

| Function | Parameters |
| --- | --- |
| `func_151A5D58` | `arg8` `group` (`func_1513C650`) |
| `func_151A6068` | `arg0` `owner` (`Game1D3420Extension.owner`), `arg1` `control` (`Game1D3420Spawn.control`), `arg3` `enabled` (`Game1D3420Extension.enabled`), `arg5` `group` (`func_1513D2F0`) |

### game/game_1D3FC0.c

| Function | Parameters |
| --- | --- |
| `func_151A6B68` | `arg0` `actor` (`func_1505D024`) |

### game/game_1D4140.c

| Function | Parameters |
| --- | --- |
| `func_151A6C90` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151541B8`) |

### game/game_1D43B0.c

| Function | Parameters |
| --- | --- |
| `func_151A6F00` | `arg3` `group` (`func_15134908`) |

### game/game_1D4E00.c

| Function | Parameters |
| --- | --- |
| `func_151A7950` | `arg3` `group` (`func_15167A68`) |
| `func_151A8624` | `arg0` `owner` (`Game1D4E00OwnerData.owner`), `arg2` `style` (`Game1D4E00OwnerData.style`), `arg3` `lifetime` (`Game1D4E00Descriptor.lifetime`), `arg14` `group` (`func_151A7950`) |

### game/game_1D5FD0.c

| Function | Parameters |
| --- | --- |
| `func_151A8B20` | `arg4` `group` (`func_15149130`) |

### game/game_1D6570.c

| Function | Parameters |
| --- | --- |
| `func_151A9390` | `arg8` `group` (`func_151A8B20`) |

### game/game_1D6E80.c

| Function | Parameters |
| --- | --- |
| `func_151AA17C` | `arg0` `owner` (`func_1519F3B8`) |
| `func_151AA210` | `arg0` `owner` (`func_1519F3B8`) |
| `func_151AA48C` | `arg1` `link` (`Game1D6E80SpawnLocals.link`) |
| `func_151AAABC` | `arg0` `link` (`func_151AA48C`) |
| `func_151AADF8` | `arg0` `owner` (`Game1D6E80GlowState.owner`) |

### game/game_1D92F0.c

| Function | Parameters |
| --- | --- |
| `func_151ABE40` | `arg1` `surface` (`Game1D92F0Payload.surface`), `arg4` `group` (`func_151DBE80`) |
| `func_151AC078` | `arg3` `height` (`Game1D92F0Motion.height`) |

### game/game_1D9F10.c

| Function | Parameters |
| --- | --- |
| `func_151AE06C` | `arg0` `rider` (`func_151AE0E4`) |
| `func_151AE0E4` | `arg0` `rider` (`Game1D9F10Line.rider`) |

### game/game_1DBC60.c

| Function | Parameters |
| --- | --- |
| `func_151AE7B0` | `arg4` `group` (`func_1513418C`) |

### game/game_1DC150.c (waits)

| Function | Parameters |
| --- | --- |
| `func_151AECA0` | `arg2` `group` (`func_15136698`) |

### game/game_1DC720.c

| Function | Parameters |
| --- | --- |
| `func_151AF270` | `arg2` `group` (`func_1513418C`) |

### game/game_1DC980.c

| Function | Parameters |
| --- | --- |
| `func_151AF4D0` | `arg3` `group` (`func_15135DD0`) |

### game/game_1DD500.c

| Function | Parameters |
| --- | --- |
| `func_151B03B8` | `arg2` `group` (`func_15136698`) |
| `func_151B09BC` | `arg4` `group` (`func_151491F4`) |

### game/game_1DEF60.c

| Function | Parameters |
| --- | --- |
| `func_151B1AB0` | `arg0` `owner` (`Game1DEF60B1AB0Packet.owner`) |

### game/game_1DF510.c

| Function | Parameters |
| --- | --- |
| `func_151B2060` | `arg0` `actor` (`Game1DF510Grip.actor`) |
| `func_151B2100` | `arg0` `owner` (`func_151B2348`) |
| `func_151B2348` | `arg0` `owner` (`Game1DF510Pair.owner`) |
| `func_151B2690` | `arg0` `owner` (`Game1DF510Line.owner`) |

### game/game_1DFE00.c

| Function | Parameters |
| --- | --- |
| `func_151B2974` | `arg0` `gdl` (`func_15142FBC`) |

### game/game_1E2180.c

| Function | Parameters |
| --- | --- |
| `func_151B4CD0` | `arg2` `group` (`func_1513418C`) |

### game/game_1E2490.c

| Function | Parameters |
| --- | --- |
| `func_151B4FE0` | `arg2` `group` (`func_1513418C`) |

### game/game_1E26F0.c

| Function | Parameters |
| --- | --- |
| `func_151B5240` | `arg0` `initialTimer` (`func_15149130`), `arg2` `group` (`func_15149130`) |

### game/game_1E30A0.c

| Function | Parameters |
| --- | --- |
| `func_151B5BF0` | `arg13` `group` (`func_15132A4C`) |

### game/game_1E34C0.c

| Function | Parameters |
| --- | --- |
| `func_151B6010` | `arg13` `group` (`func_15132A4C`) |

### game/game_1E37D0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_151B6320` | `arg2` `group` (`func_15147A80`) |
| `func_151B6928` | `arg1` `gdl` (`func_15142FBC`) |
| `func_151B7144` | `arg2` `group` (`func_15130280`) |
| `func_151B7328` | `arg4` `group` (`func_15130280`) |
| `func_151B7C38` | `arg1` `gdl` (`func_1513F4E4`) |

### game/game_1E58B0.c

| Function | Parameters |
| --- | --- |
| `func_151B863C` | `arg0` `owner` (`func_1513FA70`) |
| `func_151B8668` | `arg2` `group` (`func_15134908`) |

### game/game_1E6260.c

| Function | Parameters |
| --- | --- |
| `func_151B8DB0` | `arg0` `light` (`func_1516037C`), `arg3` `group` (`func_151407D0`) |

### game/game_1E6B40.c

| Function | Parameters |
| --- | --- |
| `func_151B9690` | `arg16` `group` (`func_15167D84`) |
| `func_151B9BF0` | `arg0` `resource` (`Game1E6B40Controller.resource`), `arg5` `fall` (`Game1E6B40Controller.fall`), `arg6` `fallRange` (`Game1E6B40Controller.fallRange`), `arg7` `speed` (`Game1E6B40Controller.speed`), `arg8` `speedRange` (`Game1E6B40Controller.speedRange`), `arg9` `targetScale` (`Game1E6B40Controller.targetScale`), `arg10` `scale` (`Game1E6B40Controller.scale`), `arg12` `lifetime` (`Game1E6B40Controller.lifetime`), `arg13` `position` (`Game1E6B40Controller.position`), `arg15` `group` (`func_15167A68`) |

### game/game_1E73B0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_151B9F00` | `arg0` `actor` (`Game1E73B0Bound.actor`), `arg2` `group` (`func_1513B5E0`) |
| `func_151BA518` | `arg2` `group` (`func_1513264C`) |
| `func_151BB61C` | `arg3` `owner` (`func_1514FBFC`), `arg4` `group` (`func_15151D6C`) |
| `func_151BBA9C` | `arg3` `owner` (`func_1514FCE8`), `arg4` `group` (`func_15152190`) |
| `func_151BBEE4` | `arg2` `group` (`func_151602C0`) |
| `func_151BC074` | `arg0` `actor` (`func_15160CDC`) |
| `func_151BC104` | `arg0` `owner` (`Game1E73B0Track.owner`), `arg2` `group` (`func_15147A80`) |

### game/game_1E9A30.c

| Function | Parameters |
| --- | --- |
| `func_151BCA90` | `arg1` `gdl` (`func_15142FBC`) |
| `func_151BD828` | `arg0` `owner` (`Game127060BurstSpark.owner`), `arg2` `group` (`func_151407D0`) |

### game/game_1EB6C0.c

| Function | Parameters |
| --- | --- |
| `func_151BE4B8` | `arg0` `owner` (`func_1513FAB4`) |

### game/game_1EBD00.c

| Function | Parameters |
| --- | --- |
| `func_151BE850` | `arg1` `rate` (`Game1EBD00Trail.rate`) |

### game/game_1EC390.c

| Function | Parameters |
| --- | --- |
| `func_151BEEE0` | `arg0` `amount` (`Game1EC390Spawn.amount`), `arg6` `owner` (`Game1EC390Spawn.owner`), `arg8` `group` (`func_15132A4C`) |
| `func_151BF340` | `arg1` `group` (`func_1515548C`) |

### game/game_1ED0F0.c

| Function | Parameters |
| --- | --- |
| `func_151BFDA0` | `arg3` `owner` (`func_1514FB98`), `arg4` `group` (`func_151C04F8`) |
| `func_151BFE84` | `arg4` `owner` (`func_1514FB98`), `arg5` `group` (`func_151C04F8`) |
| `func_151C0098` | `arg3` `owner` (`func_1514FCE8`), `arg4` `group` (`func_151C04F8`) |
| `func_151C0418` | `arg2` `group` (`func_151602C0`) |
| `func_151C04F8` | `arg2` `group` (`func_151541B8`) |
| `func_151C05A4` | `arg2` `group` (`func_151D5334`) |
| `func_151C0644` | `arg2` `group` (`func_150E83AC`) |
| `func_151C0698` | `arg0` `actor` (`func_15102B38`), `arg5` `group` (`func_151B8668`) |
| `func_151C1860` | `arg2` `group` (`func_151602C0`) |

### game/game_1EF500.c

| Function | Parameters |
| --- | --- |
| `func_151C229C` | `arg6` `scale` (`Game1EF500TrailExt.scale`), `arg12` `owner` (`Game1EF500TrailExt.owner`), `arg26` `group` (`func_1513D2F0`) |
| `func_151C2EF0` | `arg0` `actor` (`func_151D4DAC`) |
| `func_151C329C` | `arg2` `group` (`func_15130280`) |
| `func_151C36D8` | `arg2` `group` (`func_15130280`) |
| `func_151C3B0C` | `arg6` `priority` (`func_15153634`) |

### game/game_1F2730.c

| Function | Parameters |
| --- | --- |
| `func_151C5280` | `arg0` `owner` (`func_151C229C`), `arg2` `group` (`func_151C229C`) |
| `func_151C5588` | `arg0` `actor` (`func_15102B38`), `arg2` `part` (`func_15102B38`), `arg4` `group` (`func_15102B38`) |
| `func_151C56A4` | `arg2` `group` (`func_151602C0`) |
| `func_151C577C` | `arg7` `group` (`func_15130280`) |
| `func_151C5F44` | `arg5` `lifetime` (`Game1F2730SpawnInit.lifetime`), `arg10` `group` (`func_15130280`) |
| `func_151C61A0` | `arg3` `group` (`func_15154684`) |

### game/game_1F3780.c

| Function | Parameters |
| --- | --- |
| `func_151C62D0` | `arg0` `owner` (`func_151C229C`), `arg4` `part` (`func_151C6D70`), `arg6` `group` (`func_151C229C`) |
| `func_151C6A28` | `arg3` `group` (`func_150F7470`) |
| `func_151C6D70` | `arg0` `actor` (`func_15102B38`), `arg3` `part` (`func_15102B38`), `arg5` `group` (`func_15102B38`) |

### game/game_1F4350.c

| Function | Parameters |
| --- | --- |
| `func_151C6EA0` | `arg2` `group` (`func_1513264C`) |

### game/game_1FA770.c

| Function | Parameters |
| --- | --- |
| `func_151CD2C0` | `arg2` `group` (`func_15149130`) |
| `func_151CD4C0` | `arg1` `shade` (`Game1CD4C0Data.shade`), `arg4` `group` (`func_15147A80`) |
| `func_151CE51C` | `arg0` `actor` (`func_1505D024`) |

### game/game_1FBED0.c

| Function | Parameters |
| --- | --- |
| `func_151CEAAC` | `arg0` `owner` (`Game1FBED0Link.owner`), `arg4` `group` (`func_15147A80`) |

### game/game_1FC830.c

| Function | Parameters |
| --- | --- |
| `func_151CF380` | `arg1` `gdl` (`func_15142C10`) |
| `func_151CFA4C` | `arg0` `owner` (`Game1FC830ImpactParticle.owner`), `arg2` `group` (`func_15151A38`) |
| `func_151D0058` | `arg0` `owner` (`Game1FC830Beam.owner`), `arg3` `group` (`func_15149130`) |
| `func_151D09A8` | `arg2` `group` (`func_15130280`) |
| `func_151D0F60` | `arg3` `group` (`func_15149130`) |

### game/game_1FEA80.c

| Function | Parameters |
| --- | --- |
| `func_151D1C98` | `arg1` `gdl` (`func_1513F4E4`) |

### game/game_1FF760.c

| Function | Parameters |
| --- | --- |
| `func_151D22B0` | `arg2` `group` (`func_1515080C`) |

### game/game_1FFF60.c

| Function | Parameters |
| --- | --- |
| `func_151D2BA4` | `arg4` `group` (`func_15167A68`) |
| `func_151D2F00` | `arg3` `group` (`func_15167A68`) |
| `func_151D3308` | `arg0` `tail` (`ParticleListEffect.tail`) |

### game/game_200930.c

| Function | Parameters |
| --- | --- |
| `func_151D3480` | `arg5` `group` (`func_15132A4C`) |
| `func_151D3F14` | `arg2` `group` (`func_151602C0`) |
| `func_151D3FF4` | `arg2` `group` (`func_151602C0`) |
| `func_151D40D4` | `arg3` `actor` (`func_1507C3E0`) |
| `func_151D4408` | `arg3` `owner` (`Game200930TransformPacket.owner`), `arg6` `group` (`func_15132A4C`) |
| `func_151D469C` | `arg0` `owner` (`Game200930SpawnPacket.owner`), `arg1` `subtype` (`Game200930SpawnPacket.subtype`), `arg2` `initialTimer` (`func_15149130`), `arg4` `group` (`func_15149130`) |
| `func_151D4D58` | `arg0` `owner` (`func_151D469C`) |
| `func_151D4DAC` | `arg0` `actor` (`func_15138C80`), `arg8` `group` (`func_15137610`) |
| `func_151D5334` | `arg6` `group` (`func_15164F0C`) |
| `func_151D5514` | `arg1` `owner` (`func_1514FCE8`) |
| `func_151D5648` | `arg1` `owner` (`func_151D5514`), `arg2` `group` (`func_151541B8`) |
| `func_151D5714` | `arg0` `owner` (`func_151D4408`), `arg6` `group` (`func_151D4408`) |

### game/game_203E20.c

| Function | Parameters |
| --- | --- |
| `func_151D6970` | `arg0` `owner` (`func_150D6730`) |
| `func_151D6BFC` | `arg0` `owner` (`Game203E20Spawn.owner`), `arg2` `group` (`func_15157010`) |

### game/game_204660.c

| Function | Parameters |
| --- | --- |
| `func_151D71B0` | `arg0` `initialTimer` (`func_15149130`), `arg1` `flags` (`func_15149130`), `arg6` `group` (`func_15149130`) |
| `func_151D7264` | `arg0` `owner` (`func_151D7830`) |
| `func_151D74B0` | `arg0` `actor` (`Game204660FollowOwner.actor`), `arg1` `point` (`Game204660FollowOwner.point`), `arg4` `group` (`func_151D71B0`) |
| `func_151D7830` | `arg0` `owner` (`Game204660Link.owner`) |

### game/game_205C90.c

| Function | Parameters |
| --- | --- |
| `func_151D8868` | `arg3` `group` (`func_15167A68`) |

### game/game_2062D0.c

| Function | Parameters |
| --- | --- |
| `func_151D9014` | `arg9` `scaleY` (`Game1D9014Motion.scaleY`), `arg15` `group` (`func_15130280`) |
| `func_151D93F4` | `arg0` `actor` (`func_151D9534`) |
| `func_151D9B8C` | `arg2` `color` (`Game2062D0Particle.color`), `arg5` `lifetime` (`Game2062D0Particle.lifetime`), `arg10` `group` (`func_1513C650`) |
| `func_151D9FC0` | `arg6` `group` (`func_151DBCBC`) |
| `func_151DA08C` | `arg2` `decay` (`Game1DA368Motion.decay`), `arg4` `duration` (`Game1DBE80Packet.duration`) |
| `func_151DA6F8` | `arg2` `scale` (`Game1DA6F8Config.scale`), `arg5` `magnitude` (`Game1DA6F8Config.magnitude`), `arg8` `scaleX` (`Game1DA6F8Extension.scaleX`), `arg9` `scaleY` (`Game1DA6F8Extension.scaleY`), `arg17` `group` (`func_15147DA0`) |
| `func_151DAB58` | `arg6` `group` (`func_1513D2F0`) |
| `func_151DB5D0` | `arg5` `scale` (`Game1DB5D0Extension.scale`), `arg13` `group` (`func_15130280`) |
| `func_151DBAA8` | `arg4` `group` (`func_15153F18`) |
| `func_151DBBD4` | `arg4` `group` (`func_151D9B8C`) |
| `func_151DBCBC` | `arg6` `group` (`func_1513C73C`) |
| `func_151DBE80` | `arg2` `magnitude` (`Game1DBE80Packet.magnitude`), `arg3` `duration` (`Game1DBE80Packet.duration`), `arg9` `group` (`func_1513D668`) |
| `func_151DC034` | `arg6` `group` (`func_15130280`) |
| `func_151DC260` | `arg4` `group` (`func_15150178`) |
| `func_151DC484` | `arg4` `group` (`func_15150178`) |

### game/game_209B50.c

| Function | Parameters |
| --- | --- |
| `func_151DC6A0` | `arg2` `group` (`func_15182670`) |
| `func_151DC8BC` | `arg1` `initialTimer` (`func_15149130`), `arg5` `group` (`func_15149130`) |

### game/game_20A290.c

| Function | Parameters |
| --- | --- |
| `func_151DCDE0` | `arg2` `group` (`func_15152190`) |

### game/game_215960.c

| Function | Parameters |
| --- | --- |
| `func_151EB06C` | `arg0` `gdl` (`func_150900F0`) |
| `func_151ED90C` | `arg1` `animationSet` (`func_1503F62C`), `arg3` `animationSpeed` (`func_1503F5B8`) |

### game/game_2D540.c

| Function | Parameters |
| --- | --- |
| `func_150006E0` | `arg0` `level` (callers pass the level number) |

### game/game_2DF70.c

| Function | Parameters |
| --- | --- |
| `func_15000AD0` | `arg0` `level` (callers pass the level number) |
| `func_15002F40` | `arg0` `level` (callers pass the level number) |
| `func_15002FB4` | `arg0` `level` (callers pass the level number) |

### game/game_305D0.c

| Function | Parameters |
| --- | --- |
| `func_15003668` | `arg0` `level` (callers pass the level number) |
| `func_150039B0` | `arg0` `level` (callers pass the level number) |

### game/game_30E90.c

| Function | Parameters |
| --- | --- |
| `func_150039E0` | `arg0` `level` (callers pass the level number) |
| `func_150045C4` | `arg0` `level` (callers pass the level number) |

### game/game_34F20.c

| Function | Parameters |
| --- | --- |
| `func_15008248` | `arg0` `level` (callers pass the level number) |

### game/game_36600.c

| Function | Parameters |
| --- | --- |
| `func_15009150` | `arg0` `level` (callers pass the level number) |

### game/game_36680.c

| Function | Parameters |
| --- | --- |
| `func_150095D8` | `arg0` `light` (`func_1516127C`) |
| `func_15009600` | `arg0` `light` (`func_15161334`) |
| `func_15009628` | `arg0` `light` (`func_1516037C`) |
| `func_1500969C` | `arg0` `light` (`func_15161408`) |
| `func_150096C4` | `arg0` `light` (`func_1516037C`) |
| `func_15009740` | `arg0` `light` (`func_15161494`) |
| `func_15009768` | `arg0` `light` (`func_151615F8`) |
| `func_150097A4` | `arg0` `light` (`func_15161540`) |
| `func_150097CC` | `arg0` `light` (`func_151615F8`) |
| `func_15009818` | `arg0` `light` (`func_151B8DB0`) |
| `func_15009844` | `arg0` `light` (`func_151B8DB0`) |
| `func_15009870` | `arg0` `light` (`func_15108850`) |
| `func_15009894` | `arg0` `light` (`func_151615F8`) |
| `func_150098D0` | `arg0` `light` (`func_15162034`) |
| `func_150098F8` | `arg0` `light` (`func_151623F4`) |
| `func_15009944` | `arg0` `light` (`func_15162740`) |
| `func_15009990` | `arg0` `light` (`func_1516295C`) |
| `func_15009A38` | `arg0` `light` (`func_1516037C`) |
| `func_15009AA0` | `arg0` `light` (`func_15162FAC`) |
| `func_15009AEC` | `arg0` `light` (`func_15162740`) |
| `func_15009B38` | `arg0` `light` (`func_15162740`) |
| `func_15009B84` | `arg0` `light` (`func_15162740`) |
| `func_15009BD0` | `arg0` `light` (`func_1516387C`) |
| `func_15009C7C` | `arg0` `light` (`func_1516387C`) |
| `func_15009D28` | `arg0` `light` (`func_15163604`) |
| `func_15009D6C` | `arg0` `light` (`func_15163604`) |
| `func_15009DB0` | `arg0` `light` (`func_15162740`) |
| `func_15009DFC` | `arg0` `light` (`func_15162740`) |
| `func_15009E48` | `arg0` `light` (`func_151615F8`) |
| `func_15009E84` | `arg0` `light` (`func_15163604`) |
| `func_15009EC8` | `arg0` `light` (`func_1516381C`) |
| `func_15009EF4` | `arg0` `light` (`func_151615F8`) |
| `func_15009F30` | `arg0` `light` (`func_15163604`) |
| `func_15009F74` | `arg0` `light` (`func_1516387C`) |
| `func_1500A028` | `arg0` `light` (`func_15163604`) |
| `func_1500A06C` | `arg0` `light` (`func_15163604`) |
| `func_1500A0B0` | `arg0` `light` (`func_15162740`) |
| `func_1500A0FC` | `arg0` `light` (`func_15162740`) |
| `func_1500A148` | `arg0` `light` (`func_15162740`) |
| `func_1500A194` | `arg0` `light` (`func_15162740`) |
| `func_1500A1E0` | `arg0` `light` (`func_151615F8`) |
| `func_1500A21C` | `arg0` `light` (`func_15163604`) |
| `func_1500A260` | `arg0` `light` (`func_15162FAC`) |
| `func_1500A2AC` | `arg0` `light` (`func_151B8DB0`) |
| `func_1500A2F4` | `arg0` `light` (`func_15164208`) |
| `func_1500A33C` | `arg0` `light` (`func_15163604`) |
| `func_1500A380` | `arg0` `light` (`func_15163604`) |
| `func_1500A3C4` | `arg0` `light` (`func_15162740`) |
| `func_1500A410` | `arg0` `light` (`func_15163604`) |
| `func_1500A454` | `arg0` `light` (`func_151615F8`) |
| `func_1500A490` | `arg0` `light` (`func_15163604`) |
| `func_1500A4D4` | `arg0` `light` (`func_15163604`) |
| `func_1500A518` | `arg0` `light` (`func_15163604`) |
| `func_1500A55C` | `arg0` `light` (`func_151623F4`) |
| `func_1500A5A8` | `arg0` `light` (`func_15162740`) |
| `func_1500A5F4` | `arg0` `light` (`func_15162740`) |
| `func_1500A640` | `arg0` `light` (`func_15162740`) |
| `func_1500A68C` | `arg0` `light` (`func_15162740`) |
| `func_1500A6D8` | `arg0` `light` (`func_1516037C`) |
| `func_1500A79C` | `arg0` `light` (`func_15162740`) |
| `func_1500A7E8` | `arg0` `light` (`func_1516037C`) |
| `func_1500A8C8` | `arg0` `light` (`func_151615F8`) |
| `func_1500A904` | `arg0` `light` (`func_151615F8`) |

### game/game_3B920.c

| Function | Parameters |
| --- | --- |
| `func_1500E470` | `arg0` `level` (callers pass the level number) |

### game/game_3BA70.c

| Function | Parameters |
| --- | --- |
| `func_1500E70C` | `arg0` `level` (callers pass the level number) |

### game/game_3C230.c

| Function | Parameters |
| --- | --- |
| `func_1500EE18` | `arg0` `owner` (`Game3C230Packet.owner`) |
| `func_1500EE94` | `arg0` `owner` (`Game3C230PacketWithValue.owner`) |

### game/game_3E890.c

| Function | Parameters |
| --- | --- |
| `func_1501175C` | `arg0` `owner` (`Game3E890Motion.owner`), `arg2` `group` (`func_1513D2F0`) |
| `func_15011A78` | `arg0` `owner` (`Game3E890Packet.owner`), `arg2` `group` (`func_15149130`) |

### game/game_3F1F0.c

| Function | Parameters |
| --- | --- |
| `func_15011D60` | `arg0` `owner` (`Game3F1F0State.owner`) |

### game/game_3F560.c

| Function | Parameters |
| --- | --- |
| `func_1501214C` | `arg0` `actor` (`Game3F560Descriptor.actor`) |

### game/game_40490.c

| Function | Parameters |
| --- | --- |
| `func_15014094` | `arg0` `owner` (`Game4049014094Packet.owner`) |
| `func_15014220` | `arg0` `owner` (`Game4049014210Packet.owner`) |
| `func_150142EC` | `arg0` `owner` (`Game40490ScaledPacket.owner`) |
| `func_150144B8` | `arg0` `owner` (`Game40490144B8Packet.owner`) |
| `func_15014B60` | `arg0` `owner` (`Game4049014B60Packet.owner`) |
| `func_150150A4` | `arg0` `zone` (`func_1515F1B0`) |
| `func_15015354` | `arg0` `owner` (`Game15354Packet.owner`) |

### game/game_42DD0.c

| Function | Parameters |
| --- | --- |
| `func_15015920` | `arg0` `bank` (`func_15015A38`) |

### game/game_43880.c

| Function | Parameters |
| --- | --- |
| `func_150163D0` | `arg0` `level` (callers pass the level number) |

### game/game_43B20.c

| Function | Parameters |
| --- | --- |
| `func_15016690` | `arg0` `level` (callers pass the level number) |

### game/game_43D00.c

| Function | Parameters |
| --- | --- |
| `func_150169A0` | `arg0` `level` (callers pass the level number) |

### game/game_447B0.c

| Function | Parameters |
| --- | --- |
| `func_15017578` | `arg0` `level` (callers pass the level number) |

### game/game_44C40.c

| Function | Parameters |
| --- | --- |
| `func_15017930` | `arg0` `level` (callers pass the level number) |

### game/game_45B80.c

| Function | Parameters |
| --- | --- |
| `func_15019464` | `arg1` `viewport` (`func_1510B9D0`) |
| `func_150195A0` | `arg1` `view` (`func_15186794`) |
| `func_150198FC` | `arg0` `gdl` (`func_1508FD38`) |
| `func_15019BB8` | `arg0` `gdl` (`func_15180580`) |
| `func_15019CC8` | `arg0` `commands` (`func_1502BAD0`), `arg1` `viewport` (`func_1502BAD0`) |

### game/game_49BE0.c

| Function | Parameters |
| --- | --- |
| `func_1501C730` | `arg1` `level` (callers pass the level number) |

### game/game_49D30.c

| Function | Parameters |
| --- | --- |
| `func_1501D258` | `arg0` `level` (callers pass the level number) |
| `func_1501D2C4` | `arg0` `level` (callers pass the level number) |
| `func_1501D348` | `arg0` `level` (callers pass the level number), `arg2` `owner` (`func_150242F8`) |
| `func_1501DE18` | `arg0` `owner` (`func_1501E81C`) |
| `func_1501DF04` | `arg0` `owner` (`func_1501DE18`) |
| `func_1501E1B4` | `arg0` `owner` (`func_1501DF04`) |
| `func_1501E2F8` | `arg0` `owner` (`func_1501E81C`) |
| `func_1501E400` | `arg0` `owner` (`func_1501E1B4`) |
| `func_1501E81C` | `arg1` `owner` (`func_1501D348`) |
| `func_150234A4` | `arg0` `owner` (`TextSlot.owner`) |

### game/game_50D80.c

| Function | Parameters |
| --- | --- |
| `func_15024130` | `arg1` `owner` (`func_1502A8A0`) |
| `func_1502460C` | `arg1` `owner` (`func_150234A4`) |
| `func_150265CC` | `arg1` `track` (`func_15108FFC`), `arg8` `owner` (`func_151D5648`) |
| `func_15029BB8` | `arg4` `owner` (`Game50D80Fade.owner`), `arg5` `actor` (`func_15188810`) |
| `func_1502A8A0` | `arg4` `owner` (`func_15029BB8`) |

### game/game_57FA0.c

| Function | Parameters |
| --- | --- |
| `func_1502AAF8` | `arg0` `level` (callers pass the level number) |

### game/game_58F80.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1502BAD0` | `arg2` `viewport` (`func_1502C974`) |
| `func_1502BD84` | `arg0` `actor` (`func_1502FBE8`) |
| `func_1502C974` | `arg0` `gdl` (`func_1502CCFC`), `arg2` `viewport` (`func_1502CCFC`) |
| `func_1502CCFC` | `arg2` `viewport` (`func_1515D914`) |

### game/game_5D2C0.c

| Function | Parameters |
| --- | --- |
| `func_15030AF4` | `arg2` `joint` (`ActorAttachment.joint`), `arg3` `flags` (`ActorAttachment.flags`), `arg6` `lifetime` (`ActorAttachment.lifetime`), `arg8` `callback` (`ActorAttachment.callback`), `arg10` `animationSet` (`ActorAttachment.animationSet`), `arg11` `parentId` (`ActorAttachment.parentId`), `arg12` `parentJoint` (`ActorAttachment.parentJoint`) |
| `func_15030D54` | `arg4` `angleX` (`AttachmentPlacement.angleX`), `arg5` `angleY` (`AttachmentPlacement.angleY`), `arg6` `angleZ` (`AttachmentPlacement.angleZ`) |
| `func_15030E08` | `arg0` `gdl` (`func_150311C4`), `arg1` `viewport` (`func_150311C4`) |
| `func_15030F94` | `arg0` `gdl` (`func_150311C4`), `arg2` `viewport` (`func_150311C4`) |
| `func_150311C4` | `arg3` `viewport` (`func_1515D914`) |
| `func_1503192C` | `arg2` `opacity` (`ActorAttachment.opacity`) |
| `func_150335C8` | `arg3` `joint` (`ActorAttachment.joint`) |
| `func_15033838` | `arg1` `owner` (`func_151026BC`) |

### game/game_623D0.c

| Function | Parameters |
| --- | --- |
| `func_15034F30` | `arg4` `jointMatrices` (`struct127.jointMatrices`) |
| `func_15035FE8` | `arg1` `viewport` (`func_1502CCFC`) |

### game/game_64120.c (waits)

| Function | Parameters |
| --- | --- |
| `func_150379DC` | `arg0` `output` (`func_150380C0`), `arg3` `ownerIndex` (`func_150380C0`), `arg5` `preferredType` (`func_150380C0`) |
| `func_1503A08C` | `arg0` `actor` (`func_1507C3E0`) |
| `func_1503B708` | `arg0` `output` (`func_150380C0`), `arg3` `ownerIndex` (`func_150380C0`), `arg5` `preferredType` (`func_150380C0`), `arg6` `bestDistance` (`func_150380C0`) |

### game/game_6A3D0.c

| Function | Parameters |
| --- | --- |
| `func_1503CF20` | `arg0` `model` (`func_1503D984`) |
| `func_1503D368` | `arg1` `baseAddress` (`func_1503D438`) |
| `func_1503D660` | `arg0` `modelIndex` (`func_1503D484`) |
| `func_1503DA9C` | `arg1` `model` (`func_1503CF20`) |

### game/game_6C960.c

| Function | Parameters |
| --- | --- |
| `func_1503F4B0` | `arg0` `model` (`func_1502D824`) |
| `func_1503F5B8` | `arg3` `animationSpeed` (`func_1505E0C4`) |
| `func_1503F62C` | `arg1` `animationSet` (`AttachedModel.animationSet`) |

### game/game_71820.c

| Function | Parameters |
| --- | --- |
| `func_15044380` | `arg3` `actor` (`func_15044660`) |
| `func_15044660` | `arg0` `actor` (`func_1507C3E0`) |
| `func_150448D0` | `arg0` `timer` (`func_15044964`), `arg1` `delay` (`func_15044964`), `arg2` `action` (`func_15044964`), `arg3` `depth` (`TriggerVolume.depth`), `arg4` `width` (`TriggerVolume.width`), `arg5` `height` (`TriggerVolume.height`), `arg6` `yaw` (`TriggerVolume.yaw`), `arg8` `sourceSize` (`TriggerVolume.sourceSize`) |
| `func_15044964` | `arg2` `timer` (`TriggerVolume.timer`), `arg3` `delay` (`TriggerVolume.delay`), `arg4` `action` (`TriggerVolume.action`) |
| `func_15047B80` | `arg2` `xEye` (`func_15047700`), `arg3` `yEye` (`func_15047700`), `arg4` `zEye` (`func_15047700`), `arg5` `xAt` (`func_15047700`), `arg6` `yAt` (`func_15047700`), `arg7` `zAt` (`func_15047700`), `arg8` `xUp` (`func_15047700`), `arg9` `yUp` (`func_15047700`), `arg10` `zUp` (`func_15047700`) |

### game/game_77BE0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1504BE2C` | `arg0` `actor` (`func_1507EB2C`) |
| `func_1504C9E4` | `arg1` `aimPitch` (`struct127.aimPitch`) |

### game/game_7FA40.c

| Function | Parameters |
| --- | --- |
| `func_15052590` | `arg0` `owner` (`func_150535F4`) |

### game/game_803A0.c

| Function | Parameters |
| --- | --- |
| `func_15052F58` | `arg1` `scriptKey` (`struct127.scriptKey`) |
| `func_15052F9C` | `arg2` `parentJoint` (`struct127.parentJoint`), `arg5` `scriptKey` (`struct127.scriptKey`), `arg6` `immune` (`struct127.immune`), `arg7` `hitRuleSet` (`struct127.hitRuleSet`) |
| `func_1505327C` | `arg2` `gravity` (`struct127.gravity`), `arg3` `scriptKey` (`struct127.scriptKey`) |

### game/game_808E0.c

| Function | Parameters |
| --- | --- |
| `func_15053430` | `arg0` `owner` (`func_1507D754`) |
| `func_150535F4` | `arg0` `owner` (`func_15053430`) |

### game/game_80B80.c

| Function | Parameters |
| --- | --- |
| `func_150538CC` | `arg0` `actor` (`func_15058898`) |
| `func_15054A94` | `arg0` `actor` (`func_15188810`) |
| `func_15055260` | `arg2` `joint` (`func_150335C8`) |
| `func_1505528C` | `arg0` `actor` (`func_15058898`) |

### game/game_83300.c (waits)

| Function | Parameters |
| --- | --- |
| `func_15059B54` | `arg1` `lastTurnStep` (`struct127.lastTurnStep`) |
| `func_1505B5F8` | `arg1` `fallStartY` (`struct127.fallStartY`) |
| `func_1505D024` | `arg0` `actor` (`func_1505C1E4`) |
| `func_1505E0C4` | `arg7` `animationSpeed` (`struct197.animationSpeed`), `arg9` `animationTime` (`struct197.animationTime`) |
| `func_1505E650` | `arg2` `animationSpeed` (`func_1505E0C4`), `arg4` `animationTime` (`func_1505E0C4`) |
| `func_1505F298` | `arg0` `actor` (`func_1506045C`) |
| `func_1506045C` | `arg0` `actor` (`func_15065A5C`), `arg1` `held` (`func_15065A5C`), `arg2` `pressed` (`func_15065A5C`), `arg3` `delay` (`func_15065A5C`) |
| `func_1506160C` | `arg1` `fadeMode` (`struct127.fadeMode`), `arg3` `opacityStep` (`struct127.opacityStep`) |
| `func_15063254` | `arg2` `interactionState` (`SpawnRecord.interactionState`) |

### game/game_90840.c

| Function | Parameters |
| --- | --- |
| `func_15063B64` | `arg0` `actor` (`Game90840ActionPacket.actor`) |
| `func_15063E84` | `arg3` `currentAction` (`struct126.currentAction`) |

### game/game_97AA0.c

| Function | Parameters |
| --- | --- |
| `func_1506A83C` | `arg0` `owner` (`func_151BC104`) |
| `func_1506AA48` | `arg0` `actor` (`EffectOwner.actor`) |

### game/game_97F90.c

| Function | Parameters |
| --- | --- |
| `func_1506AC58` | `arg0` `owner` (`func_151CEAAC`) |

### game/game_981E0.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1506B100` | `arg1` `animationSpeed` (`func_1505E650`) |
| `func_1506C460` | `arg3` `gravity` (`struct127.gravity`) |
| `func_1506F8F0` | `arg0` `owner` (`func_150E2EA4`) |
| `func_1506F9C0` | `arg0` `owner` (`func_150E2EA4`) |
| `func_1506FA90` | `arg0` `owner` (`func_150E2EA4`) |
| `func_15073118` | `arg9` `gravity` (`struct127.gravity`) |
| `func_15074E04` | `arg1` `owner` (`func_1518D1C0`) |

### game/game_A9D90.c

| Function | Parameters |
| --- | --- |
| `func_1507C8E0` | `arg1` `deathStageTicks` (`struct126.deathStageTicks`) |
| `func_1507D1D8` | `arg0` `actor` (`func_15085430`) |
| `func_1507D754` | `arg0` `owner` (`func_151BA518`) |

### game/game_AB760.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1507E73C` | `arg0` `actor` (`func_1507EABC`) |
| `func_1507EB4C` | `arg0` `actor` (`func_1507EABC`), `arg1` `defaultExpression` (`struct127.defaultExpression`) |

### game/game_AD6B0.c

| Function | Parameters |
| --- | --- |
| `func_15080430` | `arg0` `actor` (`func_1507E500`), `arg1` `expressionIndex` (`func_1507E500`), `arg2` `morphDurationOverride` (`func_1507E500`) |

### game/game_AD9B0.c

| Function | Parameters |
| --- | --- |
| `func_15080500` | `arg3` `availableAction` (`struct126.availableAction`) |
| `func_15080620` | `arg2` `availableAction` (`struct126.availableAction`) |

### game/game_AEB40.c

| Function | Parameters |
| --- | --- |
| `func_1508295C` | `arg0` `level` (callers pass the level number) |
| `func_15082A44` | `arg0` `spawnRecord` (`struct127.spawnRecord`) |
| `func_15083568` | `arg2` `animationSpeed` (`func_15083AC8`), `arg3` `lifetime` (`func_15030AF4`) |
| `func_150838EC` | `arg3` `animationSpeed` (`func_1505E650`) |
| `func_15083AC8` | `arg1` `parentJoint` (`struct127.parentJoint`), `arg2` `modelIndex` (`func_1503D660`), `arg8` `animationSpeed` (`func_150838EC`) |

### game/game_B2220.c

| Function | Parameters |
| --- | --- |
| `func_15085430` | `arg0` `actor` (`func_1507C3E0`) |

### game/game_B4080.c

| Function | Parameters |
| --- | --- |
| `func_15087DCC` | `arg1` `group` (`RaceEntry.group`) |
| `func_15087FC4` | `arg1` `actor` (`RaceEntry.actor`) |
| `func_1508802C` | `arg2` `scriptKey` (`struct127.scriptKey`) |
| `func_150880F8` | `arg1` `scriptKey` (`func_1508802C`) |

### game/game_BC510.c (waits)

| Function | Parameters |
| --- | --- |
| `func_1508FD38` | `arg0` `gdl` (`func_150900F0`) |
| `func_150916B4` | `arg3` `flagsRaw` (`func_15042D94`) |

### game/game_C3E20.c

| Function | Parameters |
| --- | --- |
| `func_15096D78` | `arg0` `actor` (`GameC3E20Command.actor`) |

### game/game_C8950.c

| Function | Parameters |
| --- | --- |
| `func_1509B810` | `arg0` `tail` (`EventScriptList.tail`) |

### game/game_CBDB0.c

| Function | Parameters |
| --- | --- |
| `func_1509E900` | `arg0` `objectId` (`func_151149AC`) |
| `func_1509ED74` | `arg0` `objectId` (`func_151149AC`) |

### game/game_CC4A0.c

| Function | Parameters |
| --- | --- |
| `func_1509F47C` | `arg3` `objectId` (`func_151149AC`) |

### game/game_CDE80.c

| Function | Parameters |
| --- | --- |
| `func_150A11C4` | `arg0` `actor` (`func_150A1DA0`) |
| `func_150A278C` | `arg0` `actor` (`func_150A1DA0`) |
| `func_150A2864` | `arg1` `disabled` (`struct178.disabled`) |
| `func_150A3058` | `arg2` `groundY` (`struct127.groundY`) |
| `func_150A3194` | `arg3` `groundY` (`struct127.groundY`) |
| `func_150A32B4` | `arg0` `zone` (`func_150A1DA0`), `arg2` `groundY` (`struct127.groundY`) |

### game/game_DBA60.c

| Function | Parameters |
| --- | --- |
| `func_150AEB9C` | `arg0` `owner` (`GameDBA60Link.owner`) |

### game/game_DC6B0.c

| Function | Parameters |
| --- | --- |
| `func_150AF738` | `arg2` `group` (`func_1515FF74`) |
| `func_150AFC68` | `arg5` `group` (`func_1516D99C`) |
| `func_150AFE64` | `arg0` `owner` (`func_150E2DB4`) |
| `func_150B0094` | `arg3` `group` (`func_151B7328`) |
| `func_150B0348` | `arg2` `group` (`func_15152190`) |
| `func_150B060C` | `arg0` `objectId` (`func_151149AC`) |

### game/game_DDB60.c

| Function | Parameters |
| --- | --- |
| `func_150B06B0` | `arg3` `group` (`func_15152190`) |

### game/game_DDF10.c

| Function | Parameters |
| --- | --- |
| `func_150B0C34` | `arg0` `owner` (`func_150B0C58`) |
| `func_150B0C58` | `arg0` `owner` (`GameDDF10B0C58Packet.owner`), `arg2` `group` (`func_15149130`) |

### game/game_DE5A0.c

| Function | Parameters |
| --- | --- |
| `func_150B12FC` | `arg0` `owner` (`func_150535F4`) |
| `func_150B1484` | `arg0` `owner` (`func_150535F4`) |

### game/game_E1280.c

| Function | Parameters |
| --- | --- |
| `func_150B3F5C` | `arg2` `color` (`GameE1280Packet.color`) |
| `func_150B4710` | `arg1` `gdl` (`func_15142FBC`) |

### game/game_E2880.c

| Function | Parameters |
| --- | --- |
| `func_150B53D0` | `arg3` `group` (`func_15149130`) |

### game/game_E2E00.c

| Function | Parameters |
| --- | --- |
| `func_150B5A3C` | `arg2` `group` (`func_15152B38`) |
| `func_150B5C38` | `arg2` `group` (`func_15152B38`) |
| `func_150B5E34` | `arg2` `group` (`func_15130280`) |
| `func_150B6000` | `arg2` `group` (`func_151602C0`) |

### game/game_E3900.c

| Function | Parameters |
| --- | --- |
| `func_150B6754` | `arg1` `group` (`func_15182670`) |

### game/game_E4FF0.c

| Function | Parameters |
| --- | --- |
| `func_150B7B40` | `arg2` `group` (`func_15151A38`) |
| `func_150B85C0` | `arg4` `group` (`func_15130374`) |

### game/game_E7380.c

| Function | Parameters |
| --- | --- |
| `func_150B9ED0` | `arg4` `group` (`func_1513C650`) |

### game/game_E7970.c

| Function | Parameters |
| --- | --- |
| `func_150BA4C0` | `arg2` `group` (`func_15149130`) |

### game/game_E8C10.c

| Function | Parameters |
| --- | --- |
| `func_150BD954` | `arg3` `height` (`GameE8C10Emission.height`) |

### game/game_EB020.c

| Function | Parameters |
| --- | --- |
| `func_150BDB70` | `arg0` `owner` (`func_15052590`) |

### game/game_EC420.c

| Function | Parameters |
| --- | --- |
| `func_150C04C0` | `arg5` `group` (`func_15150400`) |

### game/game_EDE60.c

| Function | Parameters |
| --- | --- |
| `func_150C0AC0` | `arg2` `group` (`func_15167A68`) |

### game/game_EE710.c

| Function | Parameters |
| --- | --- |
| `func_150C1260` | `arg0` `owner` (`FootParticle.owner`) |

### game/game_EEE70.c

| Function | Parameters |
| --- | --- |
| `func_150C1A40` | `arg0` `owner` (`GameEEE70SpawnPacket.owner`) |

### game/game_EF410.c

| Function | Parameters |
| --- | --- |
| `func_150C2804` | `arg5` `group` (`func_15134908`) |
| `func_150C3230` | `arg0` `actor` (`func_15058898`) |
| `func_150C3994` | `arg0` `actor` (`func_15188810`) |

### game/game_F15D0.c

| Function | Parameters |
| --- | --- |
| `func_150C4120` | `arg0` `owner` (`GameF15D0State.owner`), `arg3` `group` (`func_15130280`) |

### game/game_F3270.c

| Function | Parameters |
| --- | --- |
| `func_150C5DC0` | `arg0` `owner` (`func_150C6460`) |
| `func_150C5F94` | `arg0` `owner` (`GameF3270SpawnPacket.owner`) |
| `func_150C6460` | `arg0` `owner` (`GameF3270ParticleState.owner`) |

### game/game_F3BA0.c

| Function | Parameters |
| --- | --- |
| `func_150C68C4` | `arg0` `owner` (`GameF3BA0SpawnPacket.owner`) |
| `func_150C6D90` | `arg0` `owner` (`GameF3BA0ParticleState.owner`) |

### game/game_F5800.c

| Function | Parameters |
| --- | --- |
| `func_150C851C` | `arg0` `target` (`TextureSwing.target`) |

### game/game_F5D80.c

| Function | Parameters |
| --- | --- |
| `func_150C88D0` | `arg3` `group` (`func_15167A68`) |

### game/game_F9430.c

| Function | Parameters |
| --- | --- |
| `func_150CBF80` | `arg2` `group` (`func_1513D668`) |

### game/game_FA360.c

| Function | Parameters |
| --- | --- |
| `func_150CCEB0` | `arg2` `group` (`func_1513D524`) |

### game/game_FB600.c

| Function | Parameters |
| --- | --- |
| `func_150CE150` | `arg3` `group` (`func_1515FF74`) |

### game/game_FBBF0.c

| Function | Parameters |
| --- | --- |
| `func_150CE740` | `arg0` `owner` (`func_15052590`) |

### game/game_FC9E0.c

| Function | Parameters |
| --- | --- |
| `func_150CF680` | `arg2` `group` (`func_1515548C`) |

### game/game_FD1D0.c

| Function | Parameters |
| --- | --- |
| `func_150CFF10` | `arg2` `initialTimer` (`func_15149130`), `arg7` `group` (`func_15149130`) |
| `func_150D0134` | `arg2` `initialTimer` (`func_150CFF10`), `arg4` `group` (`func_150CFF10`) |
| `func_150D02B4` | `arg2` `initialTimer` (`func_150CFF10`), `arg4` `group` (`func_150CFF10`) |
| `func_150D04C4` | `arg2` `initialTimer` (`func_150CFF10`), `arg4` `group` (`func_150CFF10`) |

### game/game_FF5C0.c

| Function | Parameters |
| --- | --- |
| `func_150D2110` | `arg0` `initialTimer` (`func_15149130`), `arg6` `group` (`func_15149130`) |

### game/game_FFBA0.c

| Function | Parameters |
| --- | --- |
| `func_150D278C` | `arg3` `group` (`func_15149130`) |

### main/init_12560.c

| Function | Parameters |
| --- | --- |
| `func_80012718` | `arg2` `volume` (`func_8001263C`), `arg3` `otherLimit` (`func_800114D0`), `arg4` `flaggedLimit` (`func_800114D0`) |

### main/init_8180.c

| Function | Parameters |
| --- | --- |
| `func_80008790` | `arg2` `volume` (`func_80008660`) |

### main/init_8F90.c

| Function | Parameters |
| --- | --- |
| `func_80009CBC` | `arg0` `ownerSlot` (`AudioBufferState.ownerSlot`) |

### main/init_B1B0.c

| Function | Parameters |
| --- | --- |
| `func_8000E40C` | `arg1` `target` (`SequenceRecordState.target`) |
| `func_8000E46C` | `arg1` `volume` (`func_80008790`), `arg3` `duration` (`func_80008790`) |
| `func_8000E654` | `arg1` `jumpPoint` (`SequenceRecordState.jumpPoint`), `arg2` `jumpSync` (`SequenceRecordState.jumpSync`) |

### main/init_EB00.c

| Function | Parameters |
| --- | --- |
| `func_8000F85C` | `arg2` `cents` (`alCents2Ratio`) |
| `func_8000F91C` | `arg2` `cents` (`func_8000F85C`), `arg8` `nearDistance` (`func_8000F6B8`), `arg9` `farDistance` (`func_8000F6B8`) |
| `func_80010154` | `arg3` `nearDistance` (`func_8000FA64`) |
| `func_80010558` | `arg3` `nearDistance` (`func_80010344`), `arg4` `farDistance` (`func_80010344`) |
| `func_80010630` | `arg3` `nearDistance` (`func_8000FA64`), `arg4` `farDistance` (`func_8000FA64`) |
| `func_80010720` | `arg0` `sound` (`func_80010630`), `arg3` `nearDistance` (`func_80010630`), `arg4` `farDistance` (`func_8000FA64`) |
| `func_80010E78` | `arg1` `sound` (`func_80010BE8`), `arg9` `nearDistance` (`func_8000F6B8`), `arg10` `farDistance` (`func_8000F6B8`) |
| `func_80010F30` | `arg0` `sound` (`func_80010BE8`), `arg1` `volume` (`func_80010BE8`), `arg2` `pan` (`func_80010BE8`), `arg3` `cents` (`func_80010BE8`) |
| `func_80010F88` | `arg0` `sound` (`func_80010E78`), `arg8` `nearDistance` (`func_80010E78`), `arg9` `farDistance` (`func_80010E78`) |
| `func_80010FFC` | `arg1` `sound` (`func_80010E78`), `arg2` `volume` (`func_80010BE8`), `arg3` `cents` (`func_80010BE8`) |
| `func_800112BC` | `arg1` `operation` (`SoundQueueEntry.operation`) |
| `func_800114D0` | `arg4` `flaggedLimit` (`func_8000A420`), `arg5` `otherLimit` (`func_8000A420`), `arg6` `panOut` (`func_8000A420`), `arg8` `distanceOut` (`func_8000A420`) |

## Locals

221 placeholder locals only ever hold the value of one named member.

- game/camera/camera_camera.c: `func_15125394` `temp_v1` → `movementMode`, `func_15125594` `temp_fv0` → `yaw`, `func_15125594` `temp_fv1` → `yawOffset`, `func_151284C4` `temp_v1` → `snapUpdates`, `func_15128540` `temp_v0` → `movementMode`
- game/effects/blood.c (waits): `func_1513416C` `temp_v0` → `timer`, `func_1513418C` `temp_a0` → `flags`, `func_1513418C` `temp_v0_2` → `actor`, `func_1513418C` `temp_v1` → `jointMatrices`, `func_15136A1C` `temp_v0` → `timer`
- game/effects/characterflamethrower.c: `func_15197BBC` `temp_fa0` → `width`, `func_15197BBC` `temp_fv0` → `height`, `func_151993E4` `temp_v1` → `identity`, `func_1519944C` `temp_v1` → `identity`, `func_1519BEB8` `temp_v1` → `identity`, `func_1519BF20` `temp_v1` → `identity`, `func_1519C910` `temp_v1` → `identity`, `func_1519CD64` `temp_v0` → `actor`
- game/effects/effects_sight.c: `func_151C87AC` `temp_v0` → `owner`, `func_151C9B30` `temp_v0` → `actor`, `func_151C9B64` `temp_v0` → `target`, `func_151CB510` `temp_v0` → `owner`, `func_151CC77C` `temp_a3` → `owner`, `func_151CC77C` `temp_v0` → `extension`, `func_151CC77C` `temp_v1` → `actor`
- game/effects/light.c: `func_15163F50` `temp_v1` → `actor`, `func_15163FEC` `temp_v1` → `actor`, `func_15164134` `temp_v1` → `actor`, `func_151644A8` `temp_fv0` → `angleScale`
- game/game_103BE0.c: `func_150D6F0C` `temp_a3` → `owner`
- game/game_105FC0.c: `func_150DA484` `temp_a1` → `sound`
- game/game_111A00.c: `func_150E5810` `value` → `bounce`
- game/game_1136E0.c: `func_150E679C` `temp_v0` → `timer`
- game/game_117D90.c: `func_150EA944` `temp_fv1` → `angleX`, `func_150EA944` `temp_fv1_2` → `angleY`, `func_150EA944` `temp_fv1_3` → `angleZ`, `func_150EA944` `temp_v0` → `alpha`
- game/game_11A680.c (waits): `func_150ED578` `temp_v0` → `extension`, `func_150ED578` `temp_v0_2` → `camera`, `func_150EEC84` `temp_s0` → `camera`
- game/game_128D70.c: `func_150FC368` `temp_v0` → `owner`, `func_150FC368` `temp_v1` → `extension`, `func_150FC368` `temp_v1_2` → `camera`
- game/game_12D630.c: `func_151002BC` `temp_v1` → `actor`
- game/game_12F400.c: `func_1510281C` `temp_v1` → `linked`, `func_151028AC` `temp_v1` → `linked`
- game/game_1319D0.c: `func_15104520` `temp_a1` → `actor`, `func_15104520` `temp_fv0` → `targetDistance`
- game/game_131F30.c: `func_15105BC8` `temp_v0` → `shape`
- game/game_133190.c: `func_151078E4` `temp_a2` → `holder`, `func_15107F98` `temp_a2` → `holder`
- game/game_135D00.c: `func_15108BC0` `temp_v1` → `track`
- game/game_13F9D0.c (waits): `func_15114CC4` `temp_v1` → `owner`
- game/game_142A70.c: `func_15115EDC` `temp_fa0` → `f`, `func_15115EDC` `temp_fa1` → `f`, `func_15115EDC` `temp_fv0` → `f`, `func_15115EDC` `temp_fv1` → `f`
- game/game_14BC30.c: `func_1511EC50` `temp_fa0_2` → `f`
- game/game_157840.c: `func_1512C068` `temp_v0` → `movementMode`
- game/game_15D6E0.c: `func_15130230` `temp_v0` → `cameraUpdateCallback`
- game/game_15D730.c: `func_15131DEC` `temp_fv1` → `elapsed`
- game/game_15F680.c: `func_15133A94` `temp_v0` → `actor`, `func_15133A94` `temp_v1` → `jointMatrices`
- game/game_169510.c: `func_1513F6E8` `temp_fv0` → `rate`
- game/game_16EE20.c (waits): `func_15143E24` `temp_v1` → `extension`, `func_15144598` `temp_v0` → `halfWidth`, `func_15144AA8` `var_fv1` → `viewYaw`, `func_15145A50` `temp_v0_2` → `extension`
- game/game_1765E0.c: `func_15149490` `temp_v0` → `drawCallbackIndex`
- game/game_176A00.c: `func_15149C58` `temp_fa0` → `height`, `func_15149C58` `temp_fv0` → `width`
- game/game_177480.c: `func_1514A498` `temp_fa0` → `width`, `func_1514A498` `temp_fv0` → `height`
- game/game_177B50.c: `func_1514B844` `temp_v1` → `timer`, `func_1514B8B0` `temp_v0` → `timer`, `func_1514BC08` `temp_fv0` → `width`, `func_1514BC08` `temp_fv0_2` → `height`
- game/game_179F30.c: `func_1514DCF4` `temp_v0` → `extension`, `func_1514E89C` `temp_v0` → `flags`
- game/game_17CAF0.c: `func_1515452C` `temp_fv0` → `elapsed`
- game/game_183640.c: `func_151563B8` `value` → `lifetime`
- game/game_185560.c: `func_15158AFC` `temp_v0` → `timer`
- game/game_188F90.c: `func_1515BAE0` `temp_v0` → `updateCallback`, `func_1515BAE0` `temp_v0_2` → `expiredCallback`
- game/game_1890A0.c: `func_1515BFA8` `temp_v0` → `actor`
- game/game_1944C0.c (waits): `func_15168BAC` `temp_v0` → `callback`
- game/game_196DB0.c: `func_15169988` `temp_v0` → `callback`, `func_15169988` `temp_v1` → `timer`, `func_15169988` `var_v0` → `frame`
- game/game_19A8B0.c (waits): `func_1516F984` `temp_v0` → `velocityY`
- game/game_19F150.c: `func_15171FC0` `temp_v0_2` → `frames`
- game/game_1A0100.c: `func_15172D28` `temp_v0` → `extension`
- game/game_1A0790.c (waits): `func_151732E0` `temp_a0` → `fogPreset`
- game/game_1A5C00.c: `func_15178750` `temp_v0` → `emitter`
- game/game_1A6360.c: `func_15179AB8` `temp_a1` → `flags`
- game/game_1AB530.c: `func_1517E1AC` `temp_fv0` → `screenX`, `func_1517E1AC` `temp_fv1` → `screenY`
- game/game_1B0740.c: `func_15184118` `temp_v0` → `extension`
- game/game_1BA670.c: `func_1518E298` `temp_v1` → `key`
- game/game_1BBFC0.c: `func_1518F058` `temp_fv0` → `drag`, `func_1518F108` `temp_fa0` → `width`, `func_1518F108` `temp_fv0` → `height`, `func_1518F15C` `temp_fv0` → `height`
- game/game_1BD8B0.c: `func_15190400` `temp_a2` → `actorKey`, `func_15190400` `temp_a3` → `key`
- game/game_1BDA00.c: `func_151905BC` `temp_v0` → `period`, `func_151905BC` `temp_v0_2` → `extension`
- game/game_1BDC20.c: `func_1519187C` `temp_v0` → `delay`, `func_151918BC` `temp_v1` → `actor`
- game/game_1CA420.c: `func_1519E1F4` `temp_v1` → `owner`
- game/game_1CC440.c (waits): `func_151A09B4` `temp_v0` → `actor`
- game/game_1D0840.c: `func_151A4E34` `temp_v1` → `jointMatrices`
- game/game_1D3AB0.c: `func_151A6AB8` `temp_a0` → `effect`
- game/game_1D9A00.c: `func_151ACA20` `temp_v1` → `timer`
- game/game_1D9F10.c: `func_151AE264` `temp_v0` → `model`
- game/game_1DC980.c: `func_151AF4D0` `temp_v1` → `jointMatrices`
- game/game_1DCA70.c: `func_151AFBD4` `temp_v0` → `timer`
- game/game_1DD500.c: `func_151B1478` `temp_v0` → `timer`
- game/game_1DF510.c: `func_151B2100` `temp_v0` → `actor`
- game/game_1DFE00.c: `func_151B2950` `temp_v0` → `owner`, `func_151B2F04` `temp_a2` → `actor`
- game/game_1E30A0.c: `func_151B5FCC` `temp_v0` → `soundHandle`
- game/game_1E37D0.c (waits): `func_151B7678` `temp_a2` → `actor`
- game/game_1E9A30.c: `func_151BC5A4` `temp_v1` → `actor`, `func_151BD2BC` `temp_v0` → `actor`
- game/game_1ED0F0.c: `func_151C110C` `temp_v1` → `owner`
- game/game_1FC830.c: `func_151D0128` `temp_v0` → `owner`, `func_151D08F0` `temp_v1` → `actor`
- game/game_1FFB70.c: `func_151D275C` `temp_v0` → `step`
- game/game_1FFF60.c: `func_151D33FC` `temp_a2` → `actorKey`, `func_151D33FC` `temp_a3` → `key`, `func_151D33FC` `temp_v0` → `actor`
- game/game_200930.c: `func_151D3E04` `temp_v0` → `jointMatrices`, `func_151D3E6C` `value` → `moveAngle`, `func_151D5148` `temp_v0` → `extension`
- game/game_204660.c: `func_151D7770` `temp_v0` → `actor`, `func_151D779C` `temp_v0` → `actor`
- game/game_205C90.c: `func_151D8A24` `temp_v0` → `updateCallback`
- game/game_20B0D0.c (waits): `func_151E530C` `temp_fv0` → `travel`
- game/game_2DF70.c: `func_15002560` `var_v0` → `child`, `func_15002FB4` `temp_v1` → `lookupCount`
- game/game_32F10.c: `func_15005A60` `temp_v0` → `cameraInitCallback`
- game/game_3B920.c: `func_1500E470` `temp_v0` → `initializer`
- game/game_49D30.c: `func_150235DC` `temp_a0` → `extension`
- game/game_58F80.c (waits): `func_1502E4C4` `value` → `minDrawDistance`
- game/game_5D2C0.c: `func_150331B8` `temp_fv0` → `duration`, `func_150331B8` `temp_v0` → `animation`, `func_1503327C` `var_s0` → `model`, `func_150333A8` `temp_v0` → `extension`, `func_150334B8` `temp_a3` → `w1`, `func_15033F0C` `temp_v1` → `extension`, `func_15033F70` `temp_v0` → `currentAction`, `func_15033F70` `temp_v1` → `extension`
- game/game_61D10.c: `func_15034EB4` `temp_v1` → `jointMatrices`
- game/game_623D0.c: `func_15035714` `var_fv0` → `radius`
- game/game_6B320.c: `func_1503EEC0` `temp_v0` → `timer`
- game/game_6D800.c (waits): `func_150403C8` `value` → `w1`, `func_15040A78` `value` → `w1`
- game/game_77BE0.c (waits): `func_1504C078` `temp_v0` → `extension`, `func_1504C8BC` `temp_v1` → `extension`
- game/game_7F710.c: `func_15052490` `temp_v0` → `facingAngle`, `func_1505250C` `temp_v1` → `rootOffsetY`
- game/game_7FC10.c: `func_15052760` `temp_fv1` → `roll`, `func_15052760` `temp_v1_2` → `moveTurnStep`
- game/game_808E0.c: `func_150535F4` `temp_v0` → `flags`
- game/game_80B80.c: `func_15054A0C` `temp_v0` → `animation`
- game/game_83300.c (waits): `func_1505DFDC` `sp18` → `animation`, `func_1505E0C4` `sp8C` → `descriptor`, `func_1505E7CC` `temp_a0` → `records`, `func_1505E7CC` `temp_v0_2` → `recordsSize`, `func_15060BA4` `temp_v0` → `health`, `func_15060BE0` `temp_a2` → `jointMatrices`, `func_15062AC4` `temp_v0` → `collisionHalfHeight`, `func_15062AC4` `temp_v1` → `collisionRadius`, `func_15062B84` `temp_v0` → `hitHalfHeight`, `func_15062B84` `temp_v1` → `hitRadius`, `func_15063254` `sp50` → `spawnIndex`
- game/game_90840.c: `func_150636A4` `temp_a1` → `extension`, `func_150636A4` `temp_v0` → `actor`
- game/game_981E0.c (waits): `func_1506B520` `temp_v0` → `extension`, `func_1506B634` `temp_a1` → `extension`, `func_1506B740` `temp_v0` → `extension`, `func_1506B9C0` `temp_a0` → `extension`, `func_1506D6B4` `temp_f0` → `waterY`, `func_1506DD6C` `temp_v0` → `extension`, `func_150706F8` `var_v0` → `hiddenParts`, `func_15072DD8` `temp_v0` → `extension`, `func_15072E38` `temp_v0` → `extension`, `func_15072E98` `temp_v0` → `animation`, `func_15072EC0` `temp_v0` → `animation`, `func_15074840` `temp_v0` → `extension`, `func_15074A44` `temp_v0` → `extension`
- game/game_A28B0.c (waits): `func_15075A50` `temp_v0` → `pathPointIndex`, `func_150766D0` `temp_fv0` → `heightAboveGround`, `func_150774B4` `temp_v1` → `goalPathNode`, `func_1507879C` `value` → `animationTime`, `func_15078A08` `temp_v0` → `animation`, `func_1507B630` `temp_v1` → `extension`, `func_1507B8F4` `temp_v0` → `extension`, `func_1507B974` `temp_a0` → `parentIndexPlusOne`
- game/game_A9260.c: `func_1507C22C` `temp_a0` → `animation`, `func_1507C324` `temp_v0` → `animation`, `func_1507C324` `temp_v1` → `animation`
- game/game_A9D90.c: `func_1507E1D0` `var_a2` → `jointMatrices`
- game/game_AD9B0.c: `func_15080500` `temp_v0` → `extension`
- game/game_AEB40.c: `func_150832AC` `temp` → `maxLights`
- game/game_B4080.c: `func_15088218` `temp_a2` → `steps`, `func_150885EC` `sp24` → `actor`
- game/game_C1D70.c: `func_1509499C` `temp_v1` → `range`, `func_1509499C` `var_v0` → `vertices`
- game/game_E4070.c: `func_150B71A8` `temp_v0_2` → `height`
- game/game_E7DE0.c: `func_150BA930` `value` → `groundY`
- game/game_E8710.c: `func_150BB450` `temp_v0` → `timer`
- game/game_F2820.c: `func_150C5BD4` `temp_t0` → `jointMatrices`, `func_150C5BD4` `temp_v1` → `actor`
- game/game_F3270.c: `func_150C5EFC` `temp_v0` → `owner`
- game/game_F4B20.c: `func_150C7670` `value` → `range`
- game/game_F5D80.c: `func_150CA9D0` `temp_v0` → `timer`
- game/game_F8590.c: `func_150CB7CC` `temp_v0` → `timer`, `func_150CBA30` `temp_v0` → `timer`
- game/game_FBBF0.c: `func_150CE740` `sp40` → `facingAngle`
