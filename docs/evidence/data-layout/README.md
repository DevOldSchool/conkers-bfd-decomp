# Data and section layout

[Evidence index](../README.md) · [Documentation](../../README.md)

The [GAME source file names](../names/game_source_files.md) map earlier
object stems to current sources. For example, a recorded `game_981E0.o`
belongs to the unit now built as `actor_animation_events.o`. Check current
section selectors in [the linker script](../../../config/game/us-rodata.ld).

Jump tables, literal pools and private storage have their own proof requirements. These records support placement and extent claims; they do not by themselves prove a C match or an original source boundary. See [reviewed initialized data](../../main-private-data.md) for the manifest contract.

## Records

- [Independent bounded DEFLATE replacement](us_independent_deflate.md)
- [US complete bounded asset storage accounting](us_asset_storage_accounting.md)
- [US decoder read-only symbols](us_decoder_rodata_symbols.md): scalar arrays and candidate-derived compiler constants.

- [US bank-03 and bank-09 model reconstruction](us_model_reconstruction.md)

- [US texture 1063 PNG-to-RZIP build and data credit](us_texture_1063_build.md)
- [US 26-texture CI4 reconstruction batch](us_ci4_texture_batch.md)
- [US CI4 reconstruction: 50 additional textures, 76 total](us_ci4_texture_batch_50.md)
- [US GAME float literals formerly read through extern symbols](game_rodata_extern_float_literals.md): 107 completed units, mechanical conversion and its checks.
- [US jump tables exposed by the September 18 automation batch](automation_jump_tables.md)
- [Recovered US switch table placement](blocked_switch_jump_tables.md)
- [Entrypoint switch table](entrypoint_jump_table.md)
- [US game_2DF70 scene switch tables](game_2df70_jump_tables.md)
- [US game_30E90 collision probe constants](game_30e90_float_constants.md)
- [US game_32740 view reset constants](game_32740_float_constants.md)
- [US game_10BC70 float constant](game_10bc70_float_constant.md)
- [US game_476D0 view angle constants](game_476d0_float_constants.md)
- [US game_487D0 camera smoothing constants](game_487d0_float_constants.md)
- [US game_F21D0 wave constants](game_f21d0_float_constants.md)
- [US game_F2820 trail-width constant](game_f2820_float_constant.md)
- [US game_12C1E0 ray epsilon constant](game_12c1e0_float_constant.md)
- [US game_1DD500 particle and quarter-turn constants](game_1dd500_float_constant.md)
- [US game_2062D0 effect scale constant](game_2062d0_float_constant.md)
- [US game_71820 look-at epsilon constants](game_71820_float_constants.md)
- [US game_1B0740 slot-type switch and scale constants](game_1b0740_jump_table_constants.md)
- [US game_20B0D0 switch tables and literals](game_20b0d0_jump_table.md)
- [US game_215960 float constants](game_215960_float_constants.md)
- [US game_1B1600 shadow projection float constants](game_1b1600_float_constants.md)
- [US game_1AC2F0 camera clamp, letterbox and fade constants](game_1ac2f0_float_constants.md)
- [US game_17CAF0 particle float constants](game_17caf0_float_constants.md)
- [US game_77BE0 actor update loop and fall-state constants](game_77be0_float_constants.md)
- [US game_79F10 player actor update, tilt and drift constants](game_79f10_float_constants.md)
- [US game_1FC5D0 gust constants](game_1fc5d0_float_constants.md)
- [US game_1FC830 impact burst and debris constants](game_1fc830_float_constants.md)
- [US game_1FEA80 trail constants](game_1fea80_float_constants.md)
- [US game_1FF760 emitter constants](game_1ff760_float_constants.md)
- [US game_1368C0 emitter tables and constants](game_1368c0_float_constants.md)
- [US game_11FF10 emitter constants](game_11ff10_float_constants.md)
- [US game_39750 float constants](game_39750_float_constants.md)
- [US game_3DF10 spawn tables and constants](game_3df10_spawn_constants.md)
- [US game_3E890 scene constants](game_3e890_float_constants.md)
- [US game_3F820 impact scale constant](game_3f820_float_constant.md)
- [US game_100810 spawn effect constants](game_100810_float_constants.md)
- [US game_1028F0 particle float constants](game_1028f0_float_constants.md)
- [US game_105FC0 trail float constants](game_105fc0_float_constants.md)
- [US game_EE710 footstep dust constants](game_ee710_float_constants.md)
- [US game_FC9E0 burst spawn constants](game_fc9e0_float_constants.md)
- [US game_10A350 emission threshold constant](game_10a350_float_constant.md)
- [US game_147C70 ripple constants](game_147c70_float_constants.md)
- [US game_1E26F0 beam strip constants](game_1e26f0_float_constants.md)
- [US game_357F0 region sample constants](game_357f0_float_constants.md)
- [US game_360A0 descriptor constants](game_360a0_float_constants.md)
- [US game_113D60 emitter constants](game_113d60_float_constants.md)
- [US game_FD1D0 prompt string and constant](game_fd1d0_prompt_constants.md)
- [US game_1A20A0 float constants](game_1a20a0_float_constants.md)
- [US game_1A48C0 vertex effect constants](game_1a48c0_float_constants.md)
- [US game_1199D0 emitter constants](game_1199d0_float_constants.md)
- [US game_11A680 trajectory and aiming constants](game_11a680_float_constants.md)
- [US game_1DEF60 billboard emitter constants](game_1def60_float_constants.md)
- [US game_128D70 offset tables and float constants](game_128d70_rodata.md)
- [US game_45B80 average frame time constant](game_45b80_float_constant.md)
- [US game_DB750 sway float constants](game_db750_float_constants.md)
- [US game_DBA60 spark burst float constants](game_dba60_float_constants.md)
- [US game_1B9210 trail emitter scale constant](game_1b9210_float_constant.md)
- [US game_EB020 degree-to-angle constant](game_eb020_float_constant.md)
- [US game_F52B0 camera float constants](game_f52b0_float_constants.md)
- [US game_F5D80 radial emitter float constants](game_f5d80_float_constants.md)
- [US game_193130 degree-to-radian constant](game_193130_float_constant.md)
- [US game_1570E0 free camera float constants](game_1570e0_float_constants.md)
- [US game_1104D0 homing projectile float constants](game_1104d0_float_constants.md)
- [US game_157840 depth blend constant](game_157840_float_constant.md)
- [US game_159940 camera orbit constants](game_159940_float_constants.md)
- [US game_15ABA0 envelope wave constants](game_15aba0_float_constants.md)
- [US game_1F3780 trail float constants](game_1f3780_float_constants.md)
- [US game_DC6B0 particle float constants](game_dc6b0_float_constants.md)
- [US game_155C90 camera blend constants](game_155c90_float_constants.md)
- [US game_156160 camera follow constants](game_156160_float_constants.md)
- [US game_1ED0F0 literal pool](game_1ed0f0_float_constant.md)
- [US game_1EB6C0 sway constants](game_1eb6c0_float_constants.md)
- [US game_135D00 billboard constants](game_135d00_float_constants.md)
- [US game_EEB70 motion constants](game_eeb70_float_constants.md)
- [US game_114B80 float constants](game_114b80_float_constant.md) (the unit is now part of `game_113D60`)
- [US game_DDF10 spawn constants](game_ddf10_float_constants.md)
- [US game_E35C0 effect constants](game_e35c0_float_constants.md)
- [US game_E3C90 camera scale constants](game_e3c90_float_constants.md)
- [US holtenrope point constants](holtenrope_float_constants.md)
- [US game_104AE0 actor follow constants](game_104ae0_float_constants.md)
- [US game_10D7B0 float constants](game_10d7b0_float_constants.md)
- [US game_111670 effect literal pool](game_111670_float_constants.md)
- [US game_116D40 emitter scale](game_116d40_float_constant.md)
- [US game_1188E0 burst constants](game_1188e0_float_constant.md)
- [US game_11D830 float constant](game_11d830_float_constant.md)
- [US game_12CCF0 sparkle float constants](game_12ccf0_float_constants.md)
- [US game_12E540 beam length clamp float constant](game_12e540_float_constant.md)
- [US game_131F30 spark float constants](game_131f30_float_constants.md)
- [US game_123D40 spawn float constants](game_123d40_float_constants.md)
- [US game_133190 float constants](game_133190_float_constants.md)
- [US game_1355D0 particle constants](game_1355d0_float_constants.md)
- [US game_135780 timer constants](game_135780_float_constants.md)
- [US game_14D110 camera turn constants](game_14d110_float_constants.md)
- [US game_14EE80 camera bounds constants](game_14ee80_float_constants.md)
- [US game_183640 effect record constants](game_183640_float_constants.md)
- [US game_16DC80 billboard float constants](game_16dc80_float_constants.md)
- [US game_177B50 particle float constants](game_177b50_float_constants.md)
- [US game_1944C0 sprite scale constants](game_1944c0_float_constants.md)
- [US game_197120 float constant](game_197120_float_constant.md)
- [US game_1B81D0 particle float constants](game_1b81d0_float_constants.md)
- [US game_1DBD40 emission float constants](game_1dbd40_float_constants.md)
- [US game_197F20 camera switch table and constants](game_197f20_float_constants.md)
- [US game_1DC150 surface effect float constants](game_1dc150_float_constants.md)
- [US game_200930 effect float constants](game_200930_float_constants.md)
- [US game_1BB950 strip swing float constants](game_1bb950_float_constants.md)
- [US game_1CBE20 float constants](game_1cbe20_float_constant.md)
- [US game_1CC440 trail constants](game_1cc440_float_constant.md)
- [US game_1CE2F0 float constants](game_1ce2f0_float_constants.md)
- [US game_1D4AC0 float constants](game_1d4ac0_float_constants.md)
- [US game_1E58B0 float constants](game_1e58b0_float_constants.md)
- [US game_1E6B40 float constants](game_1e6b40_float_constant.md)
- [US game_1E9820 float constants](game_1e9820_float_constants.md)
- [US game_1EF500 easing float constant](game_1ef500_float_constants.md)
- [US game_E8C10 particle float constants](game_e8c10_float_constants.md)
- [US game_19A8B0 particle lifetime constant](game_19a8b0_float_constant.md)
- [US game_19E040 particle float constants](game_19e040_float_constants.md)
- [US game_61D10 display float constants](game_61d10_float_constants.md)
- [US game_623D0 surface float constants](game_623d0_float_constants.md)
- [US game_40490 angle and effect float constants](game_40490_float_constants.md)
- [US game_33990 slot switch table](game_33990_jump_table.md)
- [US game_19F150 combine switch table](game_19f150_jump_table.md)
- [US game_34F20 level switch table](game_34f20_jump_table.md)
- [US game_36680 point action switch table](game_36680_jump_table.md)
- [US game_64120 float constant](game_64120_float_constant.md)
- [US game_83300 velocity, landing and jump float constants](game_83300_float_constants.md)
- [US game rodata literal sub-pools](game_rodata_literal_sub_pools.md)
- [US game_97AA0 float constants](game_97aa0_float_constants.md)
- [US game_BC510 float constants and switch tables](game_bc510_float_constants.md)
- [US game_1EC390 counter placement scale float constant](game_1ec390_float_constant.md)
- [US game_CDE80 zone constants and switch tables](game_cde80_float_constant.md)
- [US game_DE5A0 float constants](game_de5a0_float_constants.md)
- [US game_DF2D0 particle float constants](game_df2d0_float_constants.md)
- [US effects/pipeexplode burst constants](effects_pipeexplode_rodata.md)
- [US game_F9430 particle constants](game_f9430_float_constants.md)
- [US game_EF410 emitter float constants](game_ef410_float_constants.md)
- [US game_F15D0 burst float constants](game_f15d0_float_constants.md)
- [US game_FA360 drift and particle float constants](game_fa360_float_constants.md)
- [US game_FB600 remap bound float constant](game_fb600_float_constant.md)
- [US game_12BD10 trail float constants](game_12bd10_float_constants.md)
- [US game_13D350 switch tables and float constants](game_13d350_float_constants.md)
- [US game_139410 phase-angle float constant](game_139410_float_constants.md)
- [US game_13AE20 shadow float constants](game_13ae20_float_constants.md)
- [US game_13BB20 surface height constants](game_13bb20_float_constants.md)
- [US game_13F9D0 camera float constants](game_13f9d0_float_constants.md)
- [US game_142560 sway and return-distance float constants](game_142560_float_constants.md)
- [US game_142A70 mover and heading constants](game_142a70_float_constants.md)
- [US game_143870 spinner damping and sound float constants](game_143870_float_constants.md)
- [US game_121A20 streak float constants](game_121a20_float_constants.md)
- [US game_125A50 debris and smoke float constants](game_125a50_float_constants.md)
- [US game_127060 burst and transform float constants](game_127060_float_constants.md)
- [US game_48FD0 switch tables](game_48fd0_jump_tables.md)
- [US game_43D00 switch tables and scale constants](game_43d00_jump_tables.md)
- [US game_50D80 command switch tables and constants](game_50d80_command_tables.md)
- [US game_1C1150 jump tables and literal pool](game_1c1150_jump_tables.md)
- [US game_FFBA0 particle colour table and constants](game_ffba0_literal_pool.md)
- [US game_1FA770 particle constants](game_1fa770_float_constants.md)
- [US game_1D8DE0 particle speed constants](game_1d8de0_float_constants.md)
- [US game_1D9F10 line id table and motion constants](game_1d9f10_line_constants.md)
- [US game_1A89B0 view angle constants](game_1a89b0_float_constants.md)
- [US game_1FBB80 rain emitter constants](game_1fbb80_float_constants.md)
- [US game_68C70 chain float constants](game_68c70_float_constants.md)
- [US game_6B320 particle constants](game_6b320_float_constants.md)
- [US game_188440 smoke emitter constants](game_188440_float_constants.md)
- [US game_179F30 effect setup constants](game_179f30_float_constants.md)
- [US game_179F30 attachment selector switch tables](game_179f30_jump_tables.md)
- [US game_1BA670 spawn kind switch table](game_1ba670_jump_table.md)
- [US game_1A6360 emission state switch table](game_1a6360_jump_table.md)
- [US game_1B8B60 particle constants](game_1b8b60_float_constants.md)
- [US game_1BA1D0 ring burst constants](game_1ba1d0_float_constants.md)
- [US game_1D0840 trail movement threshold float constant](game_1d0840_float_constant.md)
- [US game_1D2B10 effect float constants](game_1d2b10_float_constants.md)
- [US game_1E34C0 wave float constants](game_1e34c0_float_constants.md)
- [US game_1E9A30 burst float constants](game_1e9a30_float_constants.md)
- [US game_E4FF0 debris burst constants](game_e4ff0_float_constants.md)
- [US game_E6A10 splash follow constant](game_e6a10_float_constant.md)
- [US game_B3020 range constants](game_b3020_float_constants.md)
- [US game_10C170 particle constants](game_10c170_float_constants.md)
- [US game_1BFDD0 emitter constants](game_1bfdd0_float_constants.md)
- [US game_1C0B10 smoke packet constants](game_1c0b10_float_constants.md)
- [US game_124260 spawn scale constant](game_124260_float_constant.md)
- [US game_11C2B0 beam constants](game_11c2b0_float_constants.md)
- [US game_20A290 spawn literal pool](game_20a290_float_constant.md)
- [US game_112F90 spawn ring literal pool](game_112f90_float_constants.md)
- [US game_1A5440 heading scale literal](game_1a5440_float_constant.md)
- [US game_1A5C00 emitter culling distance literal](game_1a5c00_float_constant.md)
- [US switch table for game_11F780](game_11f780_jump_table.md)
- [US switch table for game_2D540](game_2d540_jump_table.md)
- [US game_144C70 door-trigger level switch table](game_144c70_jump_table.md)
- [US game_147470 orbit constants](game_147470_float_constants.md)
- [US sound-event selector table](game_1483e0_jump_table.md)
- [US switch table for game_138B40](game_138b40_jump_table.md)
- [US game_10E510 emitter constants](game_10e510_float_constants.md)
- [US game_108320 beam scale constants](game_108320_float_constants.md)
- [US game_109220 switch table and constants](game_109220_rodata.md)
- [US game_80B80 switch tables and constants](game_80b80_rodata.md)
- [US game_EC420 func_150BF21C constants](game_ec420_float_constants.md)
- [US game_173D40 func_15146970 ids and switch table](game_173d40_switch_table.md)
- [US switch table for game_12F400](game_12f400_jump_table.md)
- [US switch table for game_15BD90](game_15bd90_jump_table.md)
- [US switch table for game_1BFCB0](game_1bfcb0_jump_table.md)
- [US switch table for game_CA630](game_ca630_jump_table.md)
- [US kind switch table for game_83300](game_83300_jump_table.md)
- [US switch tables for game_CBDB0](game_cbdb0_jump_table.md)
- [US sound-command switch table for game_CC4A0](game_cc4a0_jump_table.md)
- [US format string and switch table for game_CCD00](game_ccd00_jump_table.md)
- [US switch tables for game_C3E20](game_c3e20_jump_table.md)
- [US game_C4DC0 command switch tables and constants](game_c4dc0_jump_tables.md)
- [US switch table for game_E4070](game_e4070_jump_table.md)
- [US actor size switch tables for game_A9820](game_a9820_jump_tables.md)
- [US display-list opcode switch tables for game_6D800](game_6d800_jump_table.md)
- [US literal and switch tables for game_15D730](game_15d730_jump_tables.md)
- [US switch table for game_1B8F40](game_1b8f40_jump_table.md)
- [US game_1BC650 jump tables](game_1bc650_jump_tables.md)
- [US game_1BF090 literal pool before its switch table](game_1bf090_literal_pool.md)
- [US state-scale switch table](game_3ba70_jump_table.md)
- [US actor command dispatcher table](game_61490_jump_table.md)
- [External jump table for func_1503453C (US)](game_61950_jump_table.md)
- [Glyph switches and floating constants (US)](game_6ea90_glyph_rodata.md)
- [Pending actor action table](game_90840_jump_table.md)
- [Constructor literal pool in game_981E0](game_981e0_constructor_literal_pool.md)
- [Burst velocity literals](game_burst_velocity_literals.md)
- [US switch table for game_A9D90](game_a9d90_jump_table.md)
- [US game_AC030 animation switch and float constants](game_ac030_float_constant.md)
- [US callback switch table](game_c98f0_jump_table.md)
- [Effect helper floating constants (US)](game_effect_constant_pools.md)
- [AI buffer submission private data](main_ai_private_data.md)
- [B1B0 literal-pool integration](main_b1b0_literal_pool.md)
- [VI manager source and private storage](main_init_vi_layout.md)
- [The zero words at main `0x226B0`: SDK `parameters.o`](main_text_zero_tail_226b0.md)
- [Main unit initialized data](main_unit_data.md)
- [US jump tables for the manual matching batch](manual_batch_jump_tables.md)

These are scoped research records, not a fresh verification of the checkout.
Keep new evidence with its topic and link it from this index; amend an existing
record when extending the same claim.

- [Continuing US texture reconstruction](us_texture_reconstruction.md)
- [US text-icon glyph textures outside the descriptor count byte](us_texture_glyph_selector.md)
- [US CI8 source images without a recovered consumer](us_texture_ci8_sources.md)
- [US tiled-view edge tiles, preload-only](us_tiled_view_edges.md)
- [US unreferenced UI grid artwork, no runtime consumer](us_unreferenced_grid_artwork.md) · [JSON](us_unreferenced_grid_artwork.json)
- [US regenerable SDK mip chains, no recovered consumer](us_texture_mip_chains.md)
- [US small indexed source images without a recovered consumer](us_texture_indexed_sources.md)
- [US unreferenced flat textures with a consumer-proven twin](us_unreferenced_twin_textures.md)
- [US 64x127 CI8 source image without a recovered consumer](us_texture_ci8_factored.md)
- [US flat textures of the flat-referenced remainder (descriptor, twin, heading, split and storage contracts)](us_texture_referenced_sources.md)
- [US mip chains with authored reduced levels: indexed (RULING 6) and RGBA16 flat 890 (ruling of 2026-12-24)](us_texture_authored_chains.md)
- [US flat textures read by their measured row pitch (RULINGS 1, 6 and 7), and the rows of the rulings of 2026-12-24 and 2026-12-25](us_texture_row_pitch.md)
- [US asset storage map of what was and is still unreconstructed, with labels, reasons and the rulings of 2026-12-23, 2026-12-24 and 2026-12-25](us_unreconstructed_storage.md)
- [US unreconstructed storage: run-time read watch of bank 0C, 15, 16 and 17 (documented negative)](us_unreconstructed_runtime_reads.md) · [JSON](us_unreconstructed_runtime_reads.json)
- [US unreconstructed storage: follow-up findings on the flats, bank 0F, bank 16, bank 17 and bank 02 (evidence for the ruling of 2026-12-24)](us_unreconstructed_followup.md)
- [US structured flat source images (storage property plus image review; RULING 7 image-review-only rows; no recovered consumer)](us_texture_structured_sources.md)
- [US flat RGBA textures read from their own TMEM structure (measurement plus image review, no recovered consumer)](us_tmem_structure_textures.md) · [review table](us_tmem_structure_textures_review.md)

- [US native character reconstruction](us_character_reconstruction.md)

- [US native character animation reconstruction](us_animation_reconstruction.md)

- [US residual bank-02 animation clips](us_residual_animation_clips.md): two clips whose frame segment outlasts the runtime duration, and the unrouted clips 82/0 and 83/18, each with a header variant pinned to it (maintainer rulings of 2026-12-24); for 83/18 a 16-bit field is measured and its width rule is inferred.

- [Extended US scene-model reconstruction](us_model_extended_reconstruction.md)

- [US MP3 decoder table reconstruction](us_mp3_table_reconstruction.md)

- [Complete US character morph bank reconstruction](us_morph_reconstruction.md)

- [US MPEG-2 spectral reconstruction](us_mp3_spectral_reconstruction.md): semantic coefficient sources, exact physical frame spans and exclusion of opaque cues and tails.

- [US event-program reconstruction](us_event_reconstruction.md): complete bank-14 instructions, labels, constant strings, fresh compression and generated index.

- [US sprite PNG reconstruction](us_sprite_reconstruction.md): RGBA5551 and I4 planes, exact compression and native credit for 51 entries.

- [Bank 0A native-format animations](us_animation_bank_0a.md): 29 typed bundles; runtime owner unconfirmed.
- [Script bank reconstruction](us_script_reconstruction.md): tracks, bindings, commands, text and fresh nested archive storage.

- [US animation-control records](us_animation_control_reconstruction.md): 82 bank-0F entries with typed routes, events, action phases and behavior instructions.

- [US scene structures](us_scene_structures.md): native directories, generated alignment and bounded collision-cylinder groups.
- [US scene cylinder terminators](us_scene_cylinder_terminators.md): count and identifier of each cylinder-table terminator record, derived from the typed group lists.
- [US scene record alignment, group slot 1 and word 4](us_scene_record_layout.md): RULING 4 credits in bank 0C: generated zero alignment gaps (children 2/6) and slot 1 of one-member groups, plus the typed group field `unconsumed_state_04` (6,216 bytes); the ruling of 2026-12-24 adds derived group halfword 0, group slots 2 to 7 and named unread members of children 2 and 8 (11,220 bytes).
- [US model placements](us_model_placements.md): compressed prop records and additional typed scene parameters with disjoint ownership.
- [US spawn records](us_spawn_records.md): typed compressed scene lists with an explicitly excluded unresolved record stream.
- [US character defaults](us_character_defaults.md): all 186 bank-11 defaults and expression streams (12,271 bytes) from typed native fields and the named `unconsumed_u8_16/31/32` bytes (RULING 3, 2026-12-20).
- [US scene headers and lookup lists](us_scene_headers.md): typed native fields, generated indexes and alignment, and twelve unread header bytes as named `unconsumed_XX` fields (ruling of 2026-12-24).
- [US standalone model-bank alignment](us_model_alignment.md): padding derived from typed directory boundaries.
- [US small storage remainders](us_small_storage_remainders.md): raw block 1D flat-texture ID table, bank-0D backdrop tile formats, bank-0A outer directory, the flat archive gap and bank-09 entry-447 alignment (773 bytes); the bank-18 morph target awaits a ruling.
- [US native asset directories](us_asset_directory_reconstruction.md): typed offsets, sizes and flags; backing excluded from credit.
- [US MP3 source metadata fields](us_mp3_metadata_fields.md): bounded text fields; non-uniform post-terminator residue excluded.
- [US MP3 source metadata field fill](us_mp3_metadata_fill.md): uniform fill after 151 artist terminators from one typed character (RULING 4); title residue excluded.
- [US save-field widths](us_save_field_widths.md): 69 native save/load bit widths, with trailing storage excluded.
- [US camera tracks](us_camera_tracks.md): four native six-float delta streams with fresh compression.
- [US collision-control subset](us_collision_controls.md): 16 bank-0F entries with 42 typed response records; unresolved byte 33 is constrained to zero, and other entries remain excluded.
- [US animation programs](us_animation_programs.md): the other 54 bank-0F entries (61,224 bytes) with record-granular behavior fill, present empty behavior maps, unreferenced event streams, interior event records, the unconsumed collision byte `+33` (maintainer ruling 2026-12-20), the unlinked action record of entry 21 and the unreferenced program of entries 40 and 119 (maintainer ruling 2026-12-24).
- [US MP3 directory and alignment](us_mp3_layout.md): 462 typed index records and 368 generated minimal alignment spans, compared through their actual linker objects.
- [US audio bank 17 layout](us_audio_bank17_layout.md): bank index, three entry-alignment bytes and the S1 sequence descriptor table (1,255 bytes); the 232 bytes between sequences remain excluded.
- [US navigation graph variants](us_navigation_variants.md): bank-19 route graphs 26 and 38 with the header halfword named by its write-only global and an explicit out-of-range neighbour (1,940 bytes).
- [US menu text](us_menu_text.md): 438 editable strings, four named inline icon codes, derived string alignment and a typed nested directory.
- [US dialogue](us_dialogue.md): language directories, pages with native renderer controls and 16-bit audio IDs, with fresh compression and separate external gaps.
- [US chapter scene tables](us_chapter_scenes.md): bank-08 nested directory, nine compressed chapter tables of starting scores and resource descriptors, and their alignment (856 bytes).
- [US actor sound slots](us_actor_sounds.md): all 17 bank-12 sound-slot tables as typed native fields (1,632 bytes).
- [US MP3 animation-command fields](us_mp3_cue_fields.md): native action and duration fields, the named `unconsumed_delimiter` (RULING 3, 2026-12-20) and `unconsumed_subtype` (RULING 4, 2026-12-20).
- [US MP3 terminal zero stuffing and fill window](us_mp3_terminal_stuffing.md): alignment bits and unaddressable main data after the last granule, regenerated as zero from the typed frames (19,722 bytes); the fill window within reach of a further frame, generated from one typed `fill_word` rule under RULING 4 (110,463 bytes; nonzero, no consumer, no specification).
- [US MP3 block residue](us_mp3_block_residue.md): 140,211 derived bytes in 459 ranges after the runtime stream end (125,653 before the terminal-stuffing child, 129,930 before the fill window, 140,121 before the ID3v1 artist fill), reflected from credited bytes; credited under the 2026-12-20 ruling (ROM-fitted rule, no consumer).
- [US visibility row padding](us_visibility_padding.md): bank-05 bitmaps 24, 46 and 58 with the set flags of skipped row padding as a typed `row_padding` field (13,372 bytes; RULING 4, 2026-12-20).
- [US duplicated model normals](us_duplicate_model_normals.md): bank-04 model 58, whose unexplained child prefix duplicates the primary model's 28 typed normal tables.
- [US unreferenced model normals](us_unreferenced_model_normals.md): bank-04 models 5, 8, 32 and 37 whose declared normal table is unselected and all zero (1,520 bytes), and model 34, whose 38 unselected pairs with no located consumer are the named `unconsumed_normal_xy_s8` field (9,938 bytes; RULING 4, 2026-12-20).
- [US short model normals](us_short_model_normals.md): bank-03 model 66, with an explicit 16-pair normal table verified against every loaded cache slot.

- [Light nested switch tables](effects_light_jump_tables.md): both ROM-backed dispatch tables for `func_151604A0`.
- [US SDK literal and VI symbol metadata](us_sdk_literal_symbols.md): candidate-instruction literal widths and a compiled 80-byte video-mode layout, with comparison-only metadata repairs.

- [US SDK runtime pointer metadata](us_sdk_pointer_symbols.md): candidate-bounded switches, existing callback aliases, preserved runtime inputs and independent full-span link proofs.

- [US sound strings and declared SDK globals](us_sdk_sound_symbols.md): two bounded format literals, a 16-entry switch and source-proven sound/timer/thread data.
- [US game_185560 unit-owned initialized data](game_185560_data.md)
- [US GAME unit-owned initialized data](game_unit_data.md)
- [US GAME unit-owned constant tables](game_rodata_tables.md)
- [US GAME data files of unknown origin](game_data_files.md)
- [US GAME data that no code reads](game_unread_data.md)
- [US GAME complete literal pools](game_rodata_complete_pools.md)
- [US GAME unit-defined globals](game_unit_defined_globals.md): reviewed addresses for uninitialised globals and statics a unit defines itself.
- [US GAME .rodata word packing](game_rodata_word_packing.md)
