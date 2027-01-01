# Body drip points, attached beams and landing

[Names and their evidence](README.md)

These US names await review.

[body_drip_update](../../../src/game/effects/liquids/body_drips.c) transforms
points by the actor's joint matrices. Each slot can hold a beam
with 0x60 bytes of extra state. The slot timer is the attachment
time. A negative value transfers horizontal joint velocity and
starts a separate beam timer. Freeing the whole effect skips
that velocity transfer.

If no joint matrices are available, a timed effect keeps
the 12-byte request behind its header. It can recreate the
owner when the actor still has the same key and has matrices
again.

## Beam callbacks

[The beam tables](../../../src/game/effects/quad_and_beam_effects.c) select
the two updates, the second update and the vertex builder.
The beam's vector at 0x40 receives the previous attachment
position. The tilt depends on its difference from position.
The hit at offset 0x38 of the payload matches the height,
start of triangle data and active byte of
[CollisionSurfaceHit](../../../include/game_collision.h).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15190F9C` | `body_drip_update_attached` | Beam update 12. Steps the width and height phases and moves each dimension halfway to its oscillating target. |
| `func_1519108C` | `body_drip_build_vertices` | Beam vertex callback 13. Projects the change in position onto the view axis and tilts four vertices by at most a quarter turn. |
| `func_15191400` | `body_drip_release_all` | Both free paths switch attached particles to the falling callbacks with zero velocity, then clear all sixty slots. |
| `func_15191520` | `body_drip_update_falling` | Beam update 13. Integrates horizontal drag and gravity. Contact dispatches a ripple, splat or splash sprite according to the hit and one random bit. |
| `func_1519187C` | `body_drip_fade` | Second beam update 18. Below the fade threshold, caps alpha at remaining time times fade rate. |

## Joint emitters

Compare the [four emitter records](../../../src/game/data/game_data_8008FA70.c)
with the separate point arrays. The suffix follows the emitter index
for each point table. The two dimension
pairs are the base size and amplitude, as the attached
callback multiplies the second pair by cosines.


The active count is tested at the end of the emission loop.
A synthetic run on emitter 2 with 20 attached, free points and
more than one pending unit reached 21. The value 20 is a loop
threshold. This test does not establish the pending count during
ordinary play.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008FA70` | `gBodyDripEmitters` | Four records selected by the spawn packet. Each supplies a point count and pointer, emission rate, limit, attachment lifetime and shape. |
| `D_800A92A0` | `gBodyDripPoints0` | The first record reads 51 points from a 52-element array. The count excludes the last point. |
| `D_800A9840` | `gBodyDripPoints1` | Record 1 uses 54 joint offsets and the first shape. |
| `D_800A9BA0` | `gBodyDripPoints2` | Record 2 uses 26 points and the second shape. Its emission loop tests the active count against 20. |
| `D_800A95E0` | `gBodyDripPoints3` | Record 3 uses 38 joint offsets and the first shape. |
| `D_800A9D40` | `gBodyDripShapes` | The two size and lifetime presets. Release chooses a timer from 20 through 40 or 30 through 50 inclusive. |
| `D_800A8010` | `gBodyDripEventType` | The single type 32 in body_drip_send_event. body_drip_create requests the same type. |

## Liquid frames

Both the body drip and the [bite effect](../../../src/game/effects/actors/bite_blood_and_splatter.c)
index [gLiquidDripBeamTextures](../../../src/game/data/game_data_800AB310.c)
by liquid kind. It selects 16 by 64 images in
[gTextureSources](../../../src/game/data/game_data_80090150.c).
Kind 11 selects 171, also used for a view drop.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090AB0` | `gDripBeamTexture164Ids` | Source 164 for liquid kinds 1 and 8. |
| `D_80090AC0` | `gDripBeamTexture168Ids` | Source 168 for kind 4. |
| `D_80090AC4` | `gDripBeamTexture169Ids` | Source 169 for kind 3. |
| `D_80090AC8` | `gDripBeamTexture170Ids` | Source 170 for kind 5. |
| `D_80090AD0` | `gDripBeamTexture172Ids` | Source 172 for kind 2. |
| `D_80090AD4` | `gDripBeamTexture173Ids` | Source 173 for kind 12. |
| `D_80090AD8` | `gDripBeamTexture174Ids` | Source 174 for kind 6. |
| `D_80090ADC` | `gDripBeamTexture175Ids` | Source 175 for kind 7. |
| `D_80090AE0` | `gDripBeamTexture176Ids` | Source 176 for kind 0. |
| `D_80090AE4` | `gDripBeamTexture177Ids` | Source 177 for kind 9. |
| `D_80090AE8` | `gDripBeamTexture178Ids` | Source 178 for kind 10. |
