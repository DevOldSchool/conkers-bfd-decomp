# Frame tables for sprites, beams and surface marks

[Names and their evidence](README.md)

These US names await review.

Each name identifies a use of the frame IDs in
[gTextureSources](../../../src/game/data/game_data_80090150.c).
The source number is the index of a 12-byte record.
[render_load_texture](../../../src/game/effects/ground_effects_and_render_helpers.c) looks up
a cache key using the high 16 bits of the frame. It passes
the frame shifted by eight to
[texture_source_load_with_offset](../../../src/game/rendering/sprite_drawing.c).
The resolver shifts by eight again for indirect images.
The ordinary texture_source_load path supplies the frame
directly to the resolver.

The last argument reaches the minimum user count in
[flat_asset_load](../../../src/game/system/flat_asset_cache_and_tint.c).
Some levels and multiplayer force that argument to three.
The owner check is separate. The store at 0x15142FA4
writes back the old owner key.

## Sprite frames

Follow the packet through
[sprite drawing](../../../src/game/effects/sprite_effects.c) or
[screen drawing](../../../src/game/effects/screen/screen_effects.c).
Two other index spaces matter here. Upright sprite vertices
use [gEffectTextureSources](../../../src/game/effects/effect_dispatch_and_lifetime.c).
The [motion trail](../../../src/game/effects/trails/trail_motion.c) uses
gTrailMotionTextureIds through mode 2. Equal numbers on
those paths do not identify these frames.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090818` | `gBlastDustTextureIds` | Source 22. Both distant_blast_dust_source_update and explosion_burst_create choose 0x16 for a sprite. |
| `D_80090854` | `gImpactRingSpriteTextureIds` | Source 38. impact_ring_emit_sprite requests 0x26 for the sprite. The ring itself uses 67. |
| `D_8009088C` | `gBubbleSpriteTextureIds` | Source 47. bubble_create and the blood drip bubble emitters use 0x2F in the sprite packet. |
| `D_80090910` | `gJointSprayTexture62Ids` | Source 62. actor_create_joint_2_spray passes 0x3E to sprite_effect_create_with_ground. Liquid drop kind 0 can choose it too. |
| `D_800909A4` | `gGunfireScreenTextureIds` | Source 128. actor_gunfire_shoot selects 0x80 for the screen effect. Also the second frame of source 95. |
| `D_80090A50` | `gDamageSmokeTextureIds` | Source 134. damage_stages_advance uses 0x86 for the smoke sprites it spawns with ground checks. |

## Ground marks and beams

[The two draw paths](../../../src/game/effects/quad_and_beam_effects.c) use the
quad texture and the beam descriptor texture respectively.
Both skip 255.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009073C` | `gDebrisGroundTexture4Ids` | Source 4. Used by the ground beams when model 0x0D debris breaks up and by drip_sprite_place_quad_on_frame_minus_one. |
| `D_80090868` | `gHeavyFootstepTextureIds` | Source 42. actor_create_heavy_footstep passes 0x2A to the triangle quad with a random frame speed. Three IDs. |
| `D_8009091C` | `gBulletBeamTextureIds` | Source 65. bullet_create passes 0x41 to beam_effect_create_with_colors. |
| `D_80090940` | `gBugaGroundTexture75Ids` | Source 75. buga_ground_effect selects 0x4B unless the event parameter is one. |
| `D_80090944` | `gBugaGroundTexture76Ids` | Source 76. The other branch selects 0x4C. |
| `D_80090950` | `gScorchMarkTextureIds` | Source 79. scorch_mark_create sets 0x4F on a lit triangle quad. |
| `D_80090954` | `gDinosaurGroundTextureIds` | Source 80. dinosaur_ground_effect passes 0x50 to beam_effect_create_on_ground. |
| `D_80090988` | `gBulletHoleTextureIds` | Source 92. bullet_hole_create starts with 0x5C before the level switch. |
| `D_800909F4` | `gGroundBeamTextureIds` | Source 106. ground_beam_emitter_update puts 0x6A in a colored beam packet. |
| `D_80090A4C` | `gBankBulletHoleTextureIds` | Source 133. In LEVEL_W5_BANK the same code skips material kind 9 and switches to 0x85 otherwise. |
| `D_80090A7C` | `gLightningBeamTextureIds` | Source 148. lightning_beam_create selects 0x94 for a 32 by 4 beam texture. |

## Direct draw selections

Each call to render_load_texture passes the record
address and its index in separate arguments.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090878` | `gElectricArcTextureIds` | Source 44. electric_arc_draw and lightning_bolt_draw both pass its address and 0x2C. |
| `D_800908A8` | `gRopeLineTextureIds` | Source 54. holten_rope_draw, rein_line_draw and tether_line_draw pass this record and 0x36. |
| `D_80090920` | `gColoredTrailTextureIds` | Source 66. colored_trail_draw passes this record and 0x42. |
| `D_8009096C` | `gActorPairStrandTextureIds` | Source 86. actor_pair_strand_draw passes this record and 0x56. |
| `D_80090970` | `gJointStrandTextureIds` | Source 127. joint_strand_draw passes this record and 0x7F. |
