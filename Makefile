BANK_INDEX_DEPS := scripts/bank_index_inputs.py scripts/asset_directory_codec.py
.DEFAULT_GOAL := help
# Every rule here is explicit. Make otherwise tries its built-in suffix and
# RCS/SCCS rules for each of the ~20k editable asset inputs, which costs minutes
# of CPU per invocation. Cancel them locally so sub-makes keep their defaults.
.SUFFIXES:
%: %,v
%: RCS/%,v
%: RCS/%
%: s.%
%: SCCS/s.%
define NEWLINE


endef
# $(call WRITE_WORDS,file,words) in a recipe writes a long word list as one
# short shell command per chunk: one command would exceed the kernel's
# argument limit, and macOS Make 3.81 lacks $(file ...).
WRITE_WORDS = @: >$(1)$(call WRITE_WORD_CHUNKS,$(1),$(2))
WRITE_WORD_CHUNKS = $(if $(2),$(NEWLINE)@printf '%s\n' $(wordlist 1,500,$(2)) >>$(1)$(call WRITE_WORD_CHUNKS,$(1),$(wordlist 501,$(words $(2)),$(2))))
PROFILE ?= us
ASSETS ?= 0
REFRESH ?= 0
ifneq ($(ASSETS),0)
ifneq ($(ASSETS),1)
$(error ASSETS must be 0 or 1)
endif
endif
ASSET_MODE := $(if $(filter 1,$(ASSETS)),rebuilt,original)
ROM_BUILD_DIR := build/$(PROFILE)$(if $(filter 0,$(ASSETS)),/original-assets)
TIMING := python3 scripts/build_timing.py --profile $(PROFILE) --mode $(ASSET_MODE)
SYMBOL ?=
PROFILE_CONFIG := config/profiles/$(PROFILE).yaml
MATERIALIZED_CONFIG := build/config/$(PROFILE)$(if $(filter 0,$(ASSETS)),.original-assets).yaml
BUILD_DIR := build/$(PROFILE)
AS := mips-linux-gnu-as
AR := mips-linux-gnu-ar
CC := /opt/ido/cc
LD := mips-linux-gnu-ld
OBJCOPY := mips-linux-gnu-objcopy
# spimdisasm preserves valid target encodings that GNU as describes as odd-FPR
# double operations. The bootstrap assembler must retain those bytes verbatim.
ASFLAGS := -W -EB -march=vr4300 -mabi=32 -I include
CFLAGS := -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared -Wab,-r4300_mul \
	-D_LANGUAGE_C -D_FINALROM -D_MIPS_SZLONG=32 -I include -I lib/ultralib/include -O2 -g3 -mips2
PROFILE_CFLAGS_us := -DPROFILE_US=1
PROFILE_CFLAGS_eu := -DPROFILE_EU=1
PROFILE_CFLAGS := $(PROFILE_CFLAGS_$(PROFILE))
PROFILE_RODATA_SCRIPT_us := config/debugger/us-rodata.ld
PROFILE_RODATA_SCRIPT := $(PROFILE_RODATA_SCRIPT_$(PROFILE))
PROFILE_RODATA_VERIFY_us := scripts/verify_debugger_rodata.py
PROFILE_RODATA_VERIFY := $(PROFILE_RODATA_VERIFY_$(PROFILE))
ROM_NAME := conker.$(PROFILE).z64
ROM_PATH := roms/baserom.$(PROFILE).z64
ASM_SRCS := $(shell find asm/$(PROFILE) -type f -name '*.s' ! -path '*/nonmatchings/*' 2>/dev/null)
ASM_OBJS := $(patsubst asm/%.s,$(BUILD_DIR)/asm/%.o,$(ASM_SRCS))
REQUESTED_GOALS := $(patsubst ./%,%,$(if $(MAKECMDGOALS),$(MAKECMDGOALS),help))
ifeq ($(ASSETS),0)
ifneq ($(filter $(BUILD_DIR)/assets/flat/% $(BUILD_DIR)/assets/font/% $(BUILD_DIR)/assets/audio/% $(BUILD_DIR)/assets/models/%,$(REQUESTED_GOALS)),)
$(error Reconstructed asset targets require ASSETS=1 or ./conker build --assets)
endif
endif
# Load the US layout by default, including aliases and future aggregate goals.
# Only goals known not to link the ROM may bypass broken asset fragments.
NON_ROM_GOALS := clean help assemble-maintained prepare-reference libultra libultrare profile-libs game-libs \
	game-asm game-asm-prepare game-integrated game-integrated-refresh \
	game-integrated-prepare game-integrated-raw diff \
	build/game-reference/% build/game-integrated/% build/game-libs/%
ifeq ($(PROFILE),us)
ifneq ($(filter-out $(NON_ROM_GOALS),$(REQUESTED_GOALS)),)
PROFILE_PLAN := $(if $(filter 1,$(ASSETS)),make-assets,make-original-assets)
PROFILE_ASSETS := $(shell python3 scripts/profile_config.py $(PROFILE_PLAN) $(PROFILE_CONFIG) || echo __PROFILE_ASSETS_FAILED__)
ifneq ($(filter __PROFILE_ASSETS_FAILED__,$(PROFILE_ASSETS)),)
$(error scripts/profile_config.py $(PROFILE_PLAN) failed; see the error above)
endif
PROFILE_INPUTS := $(patsubst dep=%,%,$(filter dep=%,$(PROFILE_ASSETS)))
FONT_BINS := $(patsubst font=%,%,$(filter font=%,$(PROFILE_ASSETS)))
AUDIO_BANK_BINS := $(patsubst audio=%,%,$(filter audio=%,$(PROFILE_ASSETS)))
SOUND_BANK_BINS := $(filter assets/audio/bank17/sound_bank_control_rzip.bin assets/audio/bank17/sound-bank/regions/%.bin assets/audio/bank17/sound-bank/marker-lists/%.bin,$(AUDIO_BANK_BINS))
ADPCM_BINS := $(filter assets/audio/bank17/samples/%.bin,$(AUDIO_BANK_BINS))
SEQUENCE_BINS := $(filter-out assets/audio/bank17/sequences/index.bin assets/audio/bank17/sequences/padding/%.bin,$(filter assets/audio/bank17/sequences/%.bin,$(AUDIO_BANK_BINS)))
MP3_TABLE_BINS := $(filter assets/audio/bank17/mp3_huffman_offsets.bin assets/audio/bank17/mp3_lookup.bin assets/audio/bank17/mp3_huffman.bin,$(AUDIO_BANK_BINS))
MP3_SPECTRAL_BINS := $(filter assets/audio/mp3/streams/%.bin,$(patsubst mp3=%,%,$(filter mp3=%,$(PROFILE_ASSETS))))
MP3_BANK_BINS := $(patsubst mp3=%,%,$(filter mp3=%,$(PROFILE_ASSETS)))
FLAT_BINS := $(patsubst flat=%,%,$(filter flat=%,$(PROFILE_ASSETS)))
TEXTURE_BINS := $(filter assets/flat/textures/%.bin,$(FLAT_BINS))
MODEL_BANKS := $(patsubst model-bank=%,%,$(filter model-bank=%,$(PROFILE_ASSETS)))
$(foreach bank,$(MODEL_BANKS),$(eval MODEL_BANK_BINS_$(bank) := $(patsubst model$(bank)=%,%,$(filter model$(bank)=%,$(PROFILE_ASSETS)))))
MODEL_BANK_BINS := $(foreach bank,$(MODEL_BANKS),$(MODEL_BANK_BINS_$(bank)))
MODEL_BINS := $(filter $(foreach bank,$(MODEL_BANKS),assets/models/bank$(bank)/%.bin),$(MODEL_BANK_BINS))
ANIMATION_CLIP_BINS := $(filter assets/models/raw/00D3CBA0.bin assets/models/raw/00E86CF8.bin assets/models/raw/00EEC120.bin,$(MODEL_BANK_BINS_02))
DIRECT_MODEL_BINS := $(filter $(addprefix assets/models/raw/,$(addsuffix .bin,00F90626 00F954D8 00F969E2 00F97590 00F9BB68 00F9C0B2)),$(MODEL_BANK_BINS_03))
DUPLICATE_MODEL_BINS := $(filter assets/models/raw/010F8131.bin,$(MODEL_BANK_BINS_04))
UNREFERENCED_NORMAL_MODEL_BINS := $(filter $(addprefix assets/models/raw/,$(addsuffix .bin,00FC1BF3 00FDD7DC 01072C32 0107437E 010845BF)),$(MODEL_BANK_BINS_04))
endif
endif
ifneq ($(PROFILE_ASSETS),)
C_SRCS := $(patsubst source=%,%,$(filter source=%,$(PROFILE_ASSETS)))
else ifneq ($(filter-out $(NON_ROM_GOALS),$(REQUESTED_GOALS)),)
C_SRCS := $(shell python3 scripts/list_integrated_sources.py --overlay main --profile $(PROFILE) 2>/dev/null) \
	$(shell python3 scripts/list_integrated_sources.py --profile-segment debugger --profile $(PROFILE) 2>/dev/null)
endif
C_OBJS := $(patsubst src/%.c,$(BUILD_DIR)/src/%.o,$(C_SRCS))
# Reviewed main tables and literal pools are external to their text units.
PROFILE_MAIN_VI_BSS_SCRIPT_us := $(if $(filter $(BUILD_DIR)/src/main/init_34E0.o,$(C_OBJS)),config/main/us-vi-bss.ld)
PROFILE_MAIN_VI_BSS_SCRIPT := $(PROFILE_MAIN_VI_BSS_SCRIPT_$(PROFILE))
PROFILE_MAIN_VI_BSS_VERIFY := $(if $(PROFILE_MAIN_VI_BSS_SCRIPT),scripts/verify_main_vi_bss.py)
PROFILE_MAIN_SCHED_BSS_SCRIPT_us := $(if $(filter $(BUILD_DIR)/src/main/init_50A0.o,$(C_OBJS)),config/main/us-sched-bss.ld)
PROFILE_MAIN_SCHED_BSS_SCRIPT := $(PROFILE_MAIN_SCHED_BSS_SCRIPT_$(PROFILE))
PROFILE_MAIN_SCHED_BSS_VERIFY := $(if $(PROFILE_MAIN_SCHED_BSS_SCRIPT),scripts/verify_main_sched_bss.py)
PROFILE_MAIN_PRIVATE_DATA_SCRIPT_us := build/us/main-private-data.ld
PROFILE_MAIN_PRIVATE_DATA_SCRIPT := $(PROFILE_MAIN_PRIVATE_DATA_SCRIPT_$(PROFILE))
PROFILE_MAIN_PRIVATE_DATA_VERIFY_us := scripts/main_private_data.py
PROFILE_MAIN_PRIVATE_DATA_VERIFY := $(PROFILE_MAIN_PRIVATE_DATA_VERIFY_$(PROFILE))
MAIN_PRIVATE_DATA_SOURCES := $(foreach source,$(C_SRCS),--source $(source))
LDFLAGS := -m elf32btsmip $(if $(PROFILE_RODATA_SCRIPT),-T $(PROFILE_RODATA_SCRIPT)) $(if $(PROFILE_MAIN_VI_BSS_SCRIPT),-T $(PROFILE_MAIN_VI_BSS_SCRIPT)) $(if $(PROFILE_MAIN_SCHED_BSS_SCRIPT),-T $(PROFILE_MAIN_SCHED_BSS_SCRIPT)) $(if $(PROFILE_MAIN_PRIVATE_DATA_SCRIPT),-T $(PROFILE_MAIN_PRIVATE_DATA_SCRIPT)) -T $(ROM_BUILD_DIR)/conker.$(PROFILE).ld
NORMALIZED_ASM_DIR := $(BUILD_DIR)/normalized-asm
BOOTSTRAP_SYMBOLS := $(BUILD_DIR)/bootstrap-symbols.ld
ifeq ($(PROFILE),us)
FONT_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(FONT_BINS))
AUDIO_BANK_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(AUDIO_BANK_BINS))
SOUND_BANK_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(SOUND_BANK_BINS))
ADPCM_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(ADPCM_BINS))
SEQUENCE_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(SEQUENCE_BINS))
AUDIO_LAYOUT_BINS := $(filter assets/audio/bank17/index.bin assets/audio/bank17/padding/%.bin assets/audio/bank17/sequences/index.bin assets/audio/bank17/sequences/padding/%.bin,$(AUDIO_BANK_BINS))
AUDIO_LAYOUT_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(AUDIO_LAYOUT_BINS))
SPRITE_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_00.o)
SCENE_VOLUME_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_0c.o)
ANIMATION_BANK_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_0a.o)
ANIMATION_CONTROL_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_0f.o)
ROUTE_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_10.o $(BUILD_DIR)/assets/asset_bank_19.o)
VISIBILITY_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_05.o)
SCRIPT_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_06.o)
EVENT_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_14.o)
MORPH_OBJS := $(if $(filter 1,$(ASSETS)),$(BUILD_DIR)/assets/asset_bank_13.o)
MP3_TABLE_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(MP3_TABLE_BINS))
MP3_SPECTRAL_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(MP3_SPECTRAL_BINS))
MP3_BANK_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(MP3_BANK_BINS))
MP3_LAYOUT_OBJS := $(filter $(BUILD_DIR)/assets/audio/mp3/index.o $(BUILD_DIR)/assets/audio/mp3/padding/%.o,$(MP3_BANK_OBJS))
TEXTURE_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(TEXTURE_BINS))
MODEL_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(MODEL_BINS))
DIRECT_MODEL_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(DIRECT_MODEL_BINS))
DUPLICATE_MODEL_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(DUPLICATE_MODEL_BINS))
UNREFERENCED_NORMAL_MODEL_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(UNREFERENCED_NORMAL_MODEL_BINS))
ANIMATION_CLIP_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(ANIMATION_CLIP_BINS))
ifeq ($(ASSETS),1)
DIRECTORY_NAMES := $(shell python3 scripts/asset_directory_build.py list-parts || printf '__INVALID_DIRECTORY_PARTS__')
ifneq ($(filter __INVALID_DIRECTORY_PARTS__,$(DIRECTORY_NAMES)),)
$(error Cannot enumerate reviewed asset directories)
endif
DIRECTORY_OBJS := $(addprefix $(BUILD_DIR)/assets/,$(addsuffix .o,$(DIRECTORY_NAMES)))
MODEL_ALIGNMENT_NAMES := $(shell python3 scripts/model_alignment_build.py list-parts || printf '__INVALID_MODEL_ALIGNMENT_PARTS__')
ifneq ($(filter __INVALID_MODEL_ALIGNMENT_PARTS__,$(MODEL_ALIGNMENT_NAMES)),)
$(error Cannot enumerate standalone model alignment parts)
endif
MODEL_ALIGNMENT_OBJS := $(addprefix $(BUILD_DIR)/assets/,$(addsuffix .o,$(MODEL_ALIGNMENT_NAMES)))
# Raw 1D table, flat archive gap and bank-09 entry-447 alignment; replaces their ROM-slice objects.
SMALL_STORAGE_NAMES := assets_flat_gap models/raw/01259454 asset_raw_1d
SMALL_STORAGE_OBJS := $(addprefix $(BUILD_DIR)/assets/,$(addsuffix .o,$(SMALL_STORAGE_NAMES)))
endif
endif

# US bin segments mirror the reviewed storage map in config/profiles/us.yaml.
ASSET_BINS_us := \
	assets/boot.bin assets/unassigned_after_main.bin assets/unassigned_before_graphics_data.bin $(FONT_BINS) \
	assets/game_archive_index.bin assets/game_code_rzip.bin assets/game_code_gap.bin \
	assets/game_data_rzip.bin assets/game_data_gap.bin assets/unassigned_after_debugger.bin \
	$(FLAT_BINS) assets/assets_flat_gap.bin assets/asset_bank_index.bin \
	assets/asset_bank_00.bin $(or $(MODEL_BANK_BINS_01),assets/asset_bank_01.bin) $(or $(MODEL_BANK_BINS_02),assets/asset_bank_02.bin) \
	$(or $(MODEL_BANK_BINS_03),assets/asset_bank_03.bin) $(or $(MODEL_BANK_BINS_04),assets/asset_bank_04.bin) assets/asset_bank_05.bin \
	assets/asset_bank_06.bin assets/asset_bank_07.bin assets/asset_bank_08.bin \
	$(or $(MODEL_BANK_BINS_09),assets/asset_bank_09.bin) assets/asset_bank_0a.bin assets/asset_bank_0b.bin \
	assets/asset_bank_0c.bin assets/asset_bank_0d.bin assets/asset_bank_0e.bin \
	assets/asset_bank_0f.bin assets/asset_bank_10.bin assets/asset_bank_11.bin \
	assets/asset_bank_12.bin assets/asset_bank_13.bin assets/asset_bank_14.bin \
	assets/asset_bank_15.bin $(MP3_BANK_BINS) $(AUDIO_BANK_BINS) \
	assets/asset_bank_18.bin assets/asset_bank_19.bin assets/asset_bank_1a.bin \
	assets/asset_bank_1b.bin assets/asset_bank_1c.bin assets/asset_raw_1d.bin \
	assets/unassigned_rom_tail.bin
ASSET_BINS_eu := assets/boot.bin assets/2D810.bin
ASSET_BINS := $(if $(and $(filter us,$(PROFILE)),$(filter 0,$(ASSETS))),$(patsubst original=%,%,$(filter original=%,$(PROFILE_ASSETS))),$(ASSET_BINS_$(PROFILE)))
ASSET_OBJS := $(patsubst assets/%.bin,$(BUILD_DIR)/assets/%.o,$(ASSET_BINS))
# Every rebuilt asset family's link objects in one Make evaluation; the objdiff
# report uses this instead of one Make call per family.
REBUILT_ASSET_OBJS := $(FONT_OBJS) $(SOUND_BANK_OBJS) $(ADPCM_OBJS) $(SEQUENCE_OBJS) $(SPRITE_OBJS) \
	$(SCENE_VOLUME_OBJS) $(ANIMATION_BANK_OBJS) $(ANIMATION_CONTROL_OBJS) $(ROUTE_OBJS) $(VISIBILITY_OBJS) \
	$(SCRIPT_OBJS) $(EVENT_OBJS) $(MORPH_OBJS) $(MP3_TABLE_OBJS) $(MP3_SPECTRAL_OBJS) $(TEXTURE_OBJS) \
	$(MODEL_OBJS) $(ANIMATION_CLIP_OBJS) $(DIRECT_MODEL_OBJS) $(DUPLICATE_MODEL_OBJS) $(UNREFERENCED_NORMAL_MODEL_OBJS) $(DIRECTORY_OBJS) $(MP3_LAYOUT_OBJS) $(MODEL_ALIGNMENT_OBJS) $(SMALL_STORAGE_OBJS) \
	$(AUDIO_LAYOUT_OBJS)
.PHONY: asset-objects
asset-objects: $(REBUILT_ASSET_OBJS)
GAME_PROFILE := us
GAME_REFERENCE_PROFILE ?= us
GAME_REFERENCE_BUILD_DIR := build/game-reference/$(GAME_REFERENCE_PROFILE)
GAME_REFERENCE_CODE := $(GAME_REFERENCE_BUILD_DIR)/game.code.bin
GAME_INTEGRATED_BUILD_DIR := build/game-integrated/$(GAME_PROFILE)
GAME_INTEGRATED_CODE := $(GAME_INTEGRATED_BUILD_DIR)/game.code.bin
GAME_INTEGRATED_DATA := $(GAME_INTEGRATED_BUILD_DIR)/game.data.bin
GAME_INTEGRATED_DATA_MANIFEST := $(GAME_INTEGRATED_BUILD_DIR)/game.data.json
# The GAME data link that emits that image; see scripts/game_data_link.py.
GAME_DATA_LINK_DIR := $(GAME_INTEGRATED_BUILD_DIR)/data-link
GAME_DATA_LINK_ELF := $(GAME_DATA_LINK_DIR)/game.data.linked.elf
GAME_INTEGRATED_PREPARED := $(GAME_INTEGRATED_BUILD_DIR)/.prepared
GAME_INTEGRATED_LD_SCRIPT := $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.ld
GAME_INTEGRATED_PREPARE_INPUTS := Makefile Dockerfile config/game/us.yaml config/symbols/game-us.txt config/relocs/game-us.txt config/overlays.json \
	scripts/compile_c.py scripts/create_bootstrap_symbols.py scripts/extract_game_code.py \
	scripts/normalize_asm.py scripts/prepare_game_integration.py toolchain/tools.lock.json
GAME_INTEGRATED_ASM_SRCS := $(shell find asm/game_integrated/$(GAME_PROFILE) -type f -name '*.s' ! -path '*/nonmatchings/*' 2>/dev/null)
GAME_INTEGRATED_ASM_OBJS := $(patsubst asm/%.s,$(GAME_INTEGRATED_BUILD_DIR)/asm/%.o,$(GAME_INTEGRATED_ASM_SRCS))
GAME_INTEGRATED_C_SRCS := $(shell python3 scripts/list_integrated_sources.py --overlay game --profile $(GAME_PROFILE) 2>/dev/null)
GAME_INTEGRATED_C_OBJS := $(patsubst src/%.c,$(GAME_INTEGRATED_BUILD_DIR)/src/%.o,$(GAME_INTEGRATED_C_SRCS))
GAME_INTEGRATED_NORMALIZED_ASM_DIR := $(GAME_INTEGRATED_BUILD_DIR)/normalized-asm
GAME_INTEGRATED_BOOTSTRAP_SYMBOLS := $(GAME_INTEGRATED_BUILD_DIR)/bootstrap-symbols.ld
GAME_LIB_DIR := build/game-libs/us
GAME_LIB := $(GAME_LIB_DIR)/libultra_2_0G.a
GAME_RARE_LIB := $(GAME_LIB_DIR)/libultrare.a
GAME_LIB_SYMBOLS := config/game/us-sdk.ld
GAME_RODATA_SCRIPT := config/game/us-rodata.ld
# Globals a GAME unit defines itself resolve to their reviewed addresses, and
# the .bss of a unit with reviewed statics links at its reviewed address. The
# compile step weakens the definitions and trims that .bss to its reviewed size
# (scripts/game_defined_globals.py).
GAME_DEFINED_GLOBALS := config/game/us-defined-globals.json
GAME_DEFINED_GLOBALS_SCRIPT := $(GAME_INTEGRATED_BUILD_DIR)/defined-globals.ld
GAME_DEFINED_GLOBAL_OBJS := $(shell python3 scripts/game_defined_globals.py --list)
# Objects whose whole .rodata has a reviewed placement; the compile step trims
# that section to its asserted size with 4-byte alignment (scripts/trim_game_rodata.py).
GAME_TRIM_RODATA_OBJS := $(shell python3 scripts/trim_game_rodata.py --list)
GAME_SPLIT_RODATA_OBJS := path_racing_and_bots.o lightning_beam_and_actor_glow.o ground_effects_and_render_helpers.o actor_animation_events.o effects_sight.o twin_jets_zone_lights_and_million_display.o patch_drips_fade_and_flash.o actor_spawning_and_shots.o placed_object_sound_and_slide.o split_half_and_raptor_nest.o lights_and_zone_actions.o camera_overview.o placed_object_update_and_draw.o projection_footsteps_and_sparks.o camera_swim_and_follow.o shed_pieces_and_edge_trails.o camera_follow_and_face.o respawn_points_and_stats.o cutscene_sprays_and_projectile_effects.o effects_sfx_w1_bee_cavern.o
GAME_LIB_OBJECTS := $(addprefix lib/ultralib/build/G/libultra_rom/src/,\
	gu/random.o gu/ortho.o gu/normalize.o gu/mtxcatl.o gu/mtxcatf.o gu/sqrtf.o \
	gu/mtxutil.o \
	io/visetspecial.o io/piread.o io/sirawdma.o io/crc.o io/controller.o \
	io/pfsinit.o io/contreaddata.o io/pfsisplug.o io/contramread.o io/contramwrite.o \
	os/settimer.o os/gettime.o os/parameters.o libc/sprintf.o io/contpfs.o io/pfschecker.o)
# One data section each of three members, with its symbol made local: the
# overlay image holds these copies, but its code reads main's (config/game/us-sdk.ld).
GAME_LIB_DATA_DIR := $(GAME_LIB_DIR)/data-members
GAME_LIB_DATA_OBJECTS := $(addprefix $(GAME_LIB_DATA_DIR)/,controller_data.o siacs_data.o libm_vals_rodata.o)
GAME_RARE_OBJECTS := $(addprefix lib/libultrare/build/libultrare/io/,\
	conteepread.o conteeplongread.o conteepprobe.o) \
	lib/libultrare/build/libultrare/gu/rotate.o \
	lib/libultrare/build/libultrare/gu/cosf.o \
	lib/libultrare/build/libultrare/gu/sinf.o \
	lib/libultrare/build/libultrare/gu/perspective.o \
	lib/libultrare/build/libultrare/gu/expf.o \
	lib/libultrare/build/libultrare/gu/logf.o \
	lib/libultrare/build/libultrare/io/siacs_game.o \
	lib/libultrare/build/libultrare/mp3/playback.o \
	lib/libultrare/build/libultrare/mp3/main.o \
	lib/libultrare/build/libultrare/mp3/util.o \
	lib/libultrare/build/libultrare/mp3/decoder.o \
	lib/libultrare/build/libultrare/mp3/lib_46650.o \
	lib/libultrare/build/libultrare/mp3/lib_47550.o
ULTRALIB_DIR := lib/ultralib
ULTRALIB_VERSION ?= L
ULTRALIB_TARGET ?= libultra_rom
ULTRALIB_BUILD_DIR := $(ULTRALIB_DIR)/build/$(ULTRALIB_VERSION)/$(ULTRALIB_TARGET)
ULTRALIB_MODERN_LD_STAMP := $(ULTRALIB_BUILD_DIR)/.conker-modern-ld
PROFILE_LIB_DIR_us := build/us/lib
PROFILE_LIB_G_us := $(PROFILE_LIB_DIR_us)/libultra_2_0G.a
PROFILE_LIB_GD_us := $(PROFILE_LIB_DIR_us)/libultra_2_0G_d.a
PROFILE_LIB_RARE_us := $(PROFILE_LIB_DIR_us)/libultrare.a
PROFILE_LIB_RSP_us := $(PROFILE_LIB_DIR_us)/librsp.a
PROFILE_LIB_DEPS_us := $(PROFILE_LIB_RSP_us) $(PROFILE_LIB_G_us) $(PROFILE_LIB_GD_us) $(PROFILE_LIB_RARE_us)
PROFILE_LIB_DEPS_eu :=
PROFILE_LIB_DEPS := $(PROFILE_LIB_DEPS_$(PROFILE))
# Linked SDK objects retain their original symbol names. Bind references to
# raw-only code and data at the independently verified US ROM addresses.
# Overlay JAL aliases use the main link PC region (0x8); runtime execution in
# the 0x1 mapping selects the corresponding 0x15 overlay addresses.
PROFILE_LIB_LDFLAGS_us := \
	--defsym=__osEnqueueAndYield=0x800078B4 \
	--defsym=__osEnqueueThread=0x800079D8 \
	--defsym=__osPopThread=0x80007A24 \
	--defsym=__osDispatchThread=0x80007A38 \
	--defsym=__osExceptionPreamble=0x100071D0 \
	--defsym=osMapTLBRdb=0x80008120 \
	--defsym=__osPiDevMgr=0x8002AB50 \
	--defsym=__osPiTable=0x8002AB6C \
	--defsym=__osHwIntTable=0x8002AC70 \
	--defsym=__osLeoInterruptPhysical=0x10026B10 \
	--defsym=__conker_print_state=0x80035500 \
	--defsym=__conker_runtime_proutSyncPrintf=0x10002070 \
	--defsym=func_800020D0=_Printf \
	--defsym=func_80002718=_Putfld \
	--defsym=func_80022EC0=memcpy \
	--defsym=func_80023060=ldiv \
	--defsym=func_80022F14=strchr \
	--defsym=func_80022EEC=strlen \
	--defsym=func_800230F0=_Litob \
	--defsym=__conker_audio_fault=0x8003C8E0 \
	--defsym=__conker_audio_1263C=0x8001263C \
	--defsym=n_alSynAddSeqPlayer=__conker_audio_add_player_2 \
	--defsym=__conker_runtime_CSPVoiceHandler=__n_CSPVoiceHandler-0x70000000 \
	--defsym=__conker_runtime_cspVolume=__n_cspVolume-0x70000000 \
	--defsym=__conker_runtime_cspPan=__n_cspPan-0x70000000 \
	--defsym=__conker_runtime_cspPriority=__n_cspPriority-0x70000000 \
	--defsym=__conker_runtime_cspNotify=__n_cspNotify-0x70000000 \
	--defsym=__conker_runtime_cspInstrumentMajor=__n_cspInstrumentMajor-0x70000000 \
	--defsym=__conker_runtime_cspFilterEnable=__n_cspFilterEnable-0x70000000 \
	--defsym=__conker_runtime_cspFilterPitch=__n_cspFilterPitch-0x70000000 \
	--defsym=__conker_runtime_cspFilter11=__n_cspFilter11-0x70000000 \
	--defsym=__conker_runtime_cspSustain=__n_cspSustain-0x70000000 \
	--defsym=__conker_runtime_cspSurround=__n_cspSurround-0x70000000 \
	--defsym=__conker_runtime_cspFXMix=__n_cspFXMix-0x70000000 \
	--defsym=__conker_runtime_cspFXBus=__n_cspFXBus-0x70000000 \
	--defsym=__conker_runtime_cspMP3Major=__n_cspMP3Major-0x70000000 \
	--defsym=__conker_runtime_cspMP3Trigger=__n_cspMP3Trigger-0x70000000 \
	--defsym=__conker_runtime_cspFadeStart=__n_cspFadeStart-0x70000000 \
	--defsym=__conker_runtime_cspFadeUpdate=__n_cspFadeUpdate-0x70000000 \
	--defsym=__conker_runtime_cspFadeRate=__n_cspFadeRate-0x70000000 \
	--defsym=__conker_runtime_cspFadeVolume=__n_cspFadeVolume-0x70000000 \
	--defsym=__conker_osc_sinf=0x85047D60 \
	--defsym=__conker_runtime_osc_init=0x10012E04 \
	--defsym=__conker_runtime_osc_update=0x10012F94 \
	--defsym=__conker_runtime_osc_stop=0x100131D8 \
	--defsym=__conker_runtime_sndpVoiceHandler=_n_sndpVoiceHandler-0x70000000 \
	--defsym=__conker_sound_player_storage=0x80042850 \
	--defsym=g_SndpVolumeTable=0x800428B8 \
	--defsym=__conker_audio_fault_handler=0x80007DA0 \
	--defsym=__conker_game_atan2f=0x850484A0 \
	--defsym=__conker_mp3_enabled=0x800E0E04 \
	--defsym=__conker_mp3_make_samples=0x851F2E88 \
	--defsym=__conker_audio_fx_pull=0x1001E530 \
	--defsym=__conker_audio_surround=0x800428C0 \
	--defsym=__conker_audio_mono=0x800428C1 \
	--defsym=__conker_audio_headphone=0x800428C2 \
	-u _bzero \
	-u osInvalICache \
	-u osInvalDCache \
	-u _Litob \
	-u __osPiCreateAccessQueue \
	-u _bcopy \
	-u osWritebackDCache \
	-u osSetIntMask \
	-u osWritebackDCacheAll \
	-u __osSiCreateAccessQueue \
	-u osMapTLB \
	-u __sinf \
	-u __ll_div \
	-u __osProbeTLB \
	-u osViModeMpalLan1 \
	-u osViModeNtscLan1 \
	-u __libm_qnan_f \
	-u __osSetSR \
	-u __osGetSR \
	-u __osSetFpcCsr \
	-u osStartThread \
	-u osSetThreadPri \
	-u osStopThread \
	-u osVirtualToPhysical \
	-u osRecvMesg \
	-u osSendMesg \
	-u osCreateMesgQueue \
	-u osGetThreadPri \
	-u __osSpSetStatus \
	-u osGetCount \
	-u __osDequeueThread \
	-u __osSpGetStatus \
	-u osAiGetStatus \
	-u osSpTaskYield \
	-u osGetTime \
	-u osPiGetStatus \
	-u osUnmapTLB \
	-u sqrtf \
	-u __osSetCompare \
	-u osJamMesg
PROFILE_LIB_LDFLAGS_eu :=
PROFILE_LIB_INPUTS_us := --whole-archive $(PROFILE_LIB_RSP_us) $(PROFILE_LIB_G_us) $(PROFILE_LIB_GD_us) $(PROFILE_LIB_RARE_us) --no-whole-archive
PROFILE_LIB_INPUTS_eu :=
PROFILE_LIB_INPUTS := $(PROFILE_LIB_INPUTS_$(PROFILE))
LDFLAGS += $(PROFILE_LIB_LDFLAGS_$(PROFILE))

.PHONY: help prepare prepare-reference build raw-build diff clean game-asm game-asm-prepare game-integrated game-integrated-refresh game-integrated-prepare game-integrated-raw libultra libultrare profile-libs game-libs

help:
	@printf '%s\n' 'Use ./conker help for the supported contributor commands.'

prepare:
	@test "$(PROFILE)" = us -o "$(PROFILE)" = eu
	@test -f "$(PROFILE_CONFIG)"
	$(TIMING) --stage prepare -- python3 scripts/prepare_rom.py $(PROFILE) $(if $(filter 1,$(ASSETS)),--assets) $(if $(filter 1,$(REFRESH)),--refresh)

prepare-reference:
	@test "$(PROFILE)" = us -o "$(PROFILE)" = eu
	rm -rf "reference/$(PROFILE)"
	python3 scripts/prepare_profile.py "$(PROFILE)" --reference
	splat split "build/config/reference/$(PROFILE).yaml"

build: prepare
	+$(TIMING) --stage compile-link-verify -- $(MAKE) --no-print-directory raw-build PROFILE=$(PROFILE) ASSETS=$(ASSETS)

raw-build: $(ROM_BUILD_DIR)/$(ROM_NAME) $(PROFILE_RODATA_VERIFY) $(PROFILE_MAIN_VI_BSS_VERIFY) $(PROFILE_MAIN_SCHED_BSS_VERIFY) $(PROFILE_MAIN_PRIVATE_DATA_VERIFY)
ifneq ($(PROFILE_RODATA_VERIFY),)
	python3 $(PROFILE_RODATA_VERIFY) "$(ROM_BUILD_DIR)/conker.$(PROFILE).elf"
endif
ifneq ($(PROFILE_MAIN_VI_BSS_VERIFY),)
	python3 $(PROFILE_MAIN_VI_BSS_VERIFY) "$(ROM_BUILD_DIR)/conker.$(PROFILE).elf"
endif
ifneq ($(PROFILE_MAIN_SCHED_BSS_VERIFY),)
	python3 $(PROFILE_MAIN_SCHED_BSS_VERIFY) "$(ROM_BUILD_DIR)/conker.$(PROFILE).elf"
endif
ifneq ($(PROFILE_MAIN_PRIVATE_DATA_VERIFY),)
	python3 $(PROFILE_MAIN_PRIVATE_DATA_VERIFY) verify --elf "$(ROM_BUILD_DIR)/conker.$(PROFILE).elf" $(MAIN_PRIVATE_DATA_SOURCES)
endif
	@cmp -s "$(ROM_BUILD_DIR)/$(ROM_NAME)" "$(ROM_PATH)" || { \
		printf '%s\n' "build mismatch: $(ROM_BUILD_DIR)/$(ROM_NAME)" >&2; exit 1; \
	}
	@printf '%s\n' "$(ROM_BUILD_DIR)/$(ROM_NAME): OK"

$(ROM_BUILD_DIR)/$(ROM_NAME): $(ROM_BUILD_DIR)/conker.$(PROFILE).elf
	$(OBJCOPY) -O binary $< $@

# The link uses these files in place of split assembly. They keep their
# address labels when a fresh split and the C callers use names.
MAIN_MAINTAINED_ASM := src/main/init_71D0.s
ifeq ($(PROFILE),us)
MAIN_MAINTAINED_ASM += src/main/init_5AB0.s src/main/init_6240.s src/main/init_8120.s src/debugger/tlb.s
endif
$(BOOTSTRAP_SYMBOLS): $(ASM_SRCS) $(C_SRCS) $(MAIN_MAINTAINED_ASM) config/symbols/$(PROFILE).txt scripts/create_bootstrap_symbols.py
	python3 scripts/create_bootstrap_symbols.py --output $@ --symbols config/symbols/$(PROFILE).txt asm/$(PROFILE) $(C_SRCS) $(MAIN_MAINTAINED_ASM)

# Selection can change through supported integration; regenerate cheaply and
# preserve the file timestamp when the reviewed active mappings are unchanged.
.PHONY: main-private-data-refresh
main-private-data-refresh:

build/us/main-private-data.ld: config/main/private-data.json scripts/main_private_data.py progress/source_units.json main-private-data-refresh
	python3 scripts/main_private_data.py linker --output $@ $(MAIN_PRIVATE_DATA_SOURCES)

$(ROM_BUILD_DIR)/conker.$(PROFILE).elf: $(ROM_BUILD_DIR)/conker.$(PROFILE).ld $(BOOTSTRAP_SYMBOLS) $(ASM_OBJS) $(C_OBJS) $(ASSET_OBJS) $(PROFILE_LIB_DEPS) $(PROFILE_RODATA_SCRIPT) $(PROFILE_MAIN_VI_BSS_SCRIPT) $(PROFILE_MAIN_SCHED_BSS_SCRIPT) $(PROFILE_MAIN_PRIVATE_DATA_SCRIPT) scripts/link_groups.py
	$(call WRITE_WORDS,$(ROM_BUILD_DIR)/link-inputs.txt,$(ASM_OBJS) $(C_OBJS) $(ASSET_OBJS))
	python3 scripts/link_groups.py $(ROM_BUILD_DIR)/conker.$(PROFILE).ld \
		--output $(ROM_BUILD_DIR)/conker.$(PROFILE).grouped.ld --group-dir $(ROM_BUILD_DIR)/link-groups \
		--inputs $(ROM_BUILD_DIR)/link-inputs.txt --responses $(ROM_BUILD_DIR)/link-inputs.rsp --linker "$(LD)"
	$(LD) $(subst -T $(ROM_BUILD_DIR)/conker.$(PROFILE).ld,-T $(ROM_BUILD_DIR)/conker.$(PROFILE).grouped.ld,$(LDFLAGS)) \
		-T $(BOOTSTRAP_SYMBOLS) -o $@ @$(ROM_BUILD_DIR)/link-inputs.rsp $(PROFILE_LIB_INPUTS)

$(NORMALIZED_ASM_DIR)/%.s: asm/%.s scripts/normalize_asm.py
	python3 scripts/normalize_asm.py $< $@

$(BUILD_DIR)/asm/%.o: $(NORMALIZED_ASM_DIR)/%.s
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

# Report candidates use the same assembler settings as the runtime rule.
.PHONY: assemble-maintained
assemble-maintained:
	@test -n "$(MAINTAINED_SOURCE)" && test -n "$(MAINTAINED_OBJECT)"
	@mkdir -p "$(dir $(MAINTAINED_OBJECT))"
	$(AS) $(ASFLAGS) -o "$(MAINTAINED_OBJECT)" "$(MAINTAINED_SOURCE)"

ifeq ($(PROFILE),us)
# Canonical placement stays fixed; generated disassembly is only a reference.
$(BUILD_DIR)/asm/$(PROFILE)/debugger/tlb.o: src/debugger/tlb.s include/macro.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

# Maintained assembly source for reviewed original-assembly units of main.
# The object keeps the name the canonical map gives it (its ROM offset).
$(BUILD_DIR)/asm/$(PROFILE)/8120.o: src/main/init_8120.s include/macro.inc include/cp0.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/asm/$(PROFILE)/5AB0.o: src/main/init_5AB0.s include/macro.inc include/cp0.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/asm/$(PROFILE)/6240.o: src/main/init_6240.s include/macro.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/asm/$(PROFILE)/71D0.o: src/main/init_71D0.s include/macro.inc include/cp0.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

# Only the include is disposable. Editable inputs live under .conker/.
.PHONY: debugger-assets-refresh
debugger-assets-refresh:

$(BUILD_DIR)/debugger-assets/ui.inc.c: debugger-assets-refresh scripts/debugger_assets.py scripts/debugger_asset_inputs.py scripts/debugger_layout.py
	python3 scripts/debugger_assets.py --output "$@"

$(BUILD_DIR)/src/debugger/debugger_0000.o: src/debugger/debugger_0000.c $(BUILD_DIR)/debugger-assets/ui.inc.c scripts/compile_c.py Makefile
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile $(PROFILE) --generated-dir $(BUILD_DIR) --inputs-prepared --output $@ $<
endif

$(BUILD_DIR)/asm/$(PROFILE)/header.o: src/header.c
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile $(PROFILE) --output $@ $<

# Focused checks can overwrite this object with physical-address table addends.
# Refresh its compiler output before applying the runtime alias on every build.
.PHONY: main-queue-thread-object-refresh
main-queue-thread-object-refresh:

build/us/src/main/init_2E50.o: src/main/init_2E50.c scripts/compile_c.py scripts/prepare_main_library_object.py Makefile main-queue-thread-object-refresh
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile us --output $@.unprepared $<
	python3 scripts/prepare_main_library_object.py $@.unprepared $@ --delta=-0x70000000 --expected-relocations 7

# The scheduler dispatch table has seven pointers using the same runtime alias.
# Refresh before preparation so focused builds cannot leave physical addends.
.PHONY: main-scheduler-object-refresh
main-scheduler-object-refresh:

build/us/src/main/init_49E0.o: src/main/init_49E0.c scripts/compile_c.py scripts/prepare_main_library_object.py Makefile main-scheduler-object-refresh
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile us --output $@.unprepared $<
	python3 scripts/prepare_main_library_object.py $@.unprepared $@ --delta=-0x70000000 --expected-relocations 7

# The selector table has five code pointers using the 0x10000000 runtime alias.
# Rebase their link addresses by -0x70000000; leave float literals unchanged.
# Always compile afresh: focused checks overwrite this object, and rebasing twice
# would corrupt the table. The linker retains its pool for ROM verification.
.PHONY: main-selector-object-refresh
main-selector-object-refresh:

build/us/src/main/init_11FA0.o: src/main/init_11FA0.c scripts/compile_c.py scripts/prepare_main_library_object.py Makefile main-selector-object-refresh
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile us --output $@.unprepared $<
	python3 scripts/prepare_main_library_object.py $@.unprepared $@ --delta=-0x70000000 --expected-relocations 5

$(BUILD_DIR)/src/%.o: src/%.c
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile $(PROFILE) --output $@ $<

# Pack only when an asset target is reached. These are ordinary prerequisites,
# not included makefiles (which Make would refresh even for unrelated goals).
# Packing preserves unchanged parts' mtimes. The object recipes compare the
# fresh on-disk timestamps because Make may cache a part's mtime before packing.
ifeq ($(PROFILE),us)
ASSET_PACK_DEPS := Makefile $(PROFILE_INPUTS) scripts/profile_config.py config/rzip_layouts.json \
	scripts/build_files.py scripts/asset_receipts.py scripts/rzip_archive.py scripts/rzip_extract.py \
	toolchain/python-requirements.txt $(ROM_PATH)
FONT_PARTS := $(patsubst assets/%,$(BUILD_DIR)/fonts/parts/%,$(FONT_BINS))
MP3_TABLE_PARTS := $(patsubst assets/%,$(BUILD_DIR)/mp3-tables/parts/%,$(MP3_TABLE_BINS))
MP3_SPECTRAL_PARTS := $(patsubst assets/%,$(BUILD_DIR)/mp3-spectral/parts/%,$(MP3_SPECTRAL_BINS))
MP3_BANK_PARTS := $(patsubst assets/%,$(BUILD_DIR)/audio/parts/%,$(MP3_BANK_BINS))
SOUND_BANK_PARTS := $(patsubst assets/%,$(BUILD_DIR)/sound-bank/parts/%,$(SOUND_BANK_BINS))
ADPCM_PARTS := $(patsubst assets/%,$(BUILD_DIR)/adpcm/parts/%,$(ADPCM_BINS))
SEQUENCE_PARTS := $(patsubst assets/%,$(BUILD_DIR)/sequences/parts/%,$(SEQUENCE_BINS))
MODEL_PARTS := $(patsubst assets/%,$(BUILD_DIR)/models/parts/%,$(MODEL_BINS))
ANIMATION_CLIP_PARTS := $(patsubst assets/%,$(BUILD_DIR)/animation-clips/parts/%,$(ANIMATION_CLIP_BINS))
TEXTURE_PARTS := $(patsubst assets/%,$(BUILD_DIR)/textures/parts/%,$(TEXTURE_BINS))
.PHONY: asset-parts-missing
asset-parts-missing:

ifneq ($(FONT_PARTS),)
FONT_PART_INPUTS := $(wildcard build/fonts/us build/fonts/us/*)
FONT_PARTS_MISSING := $(filter-out $(wildcard $(FONT_PARTS)),$(FONT_PARTS))
ifeq ($(wildcard build/fonts/us/manifest.json),)
FONT_PARTS_MISSING += manifest
endif
$(BUILD_DIR)/fonts/parts.stamp: $(ASSET_PACK_DEPS) scripts/font_splits.py scripts/font_assets.py $(FONT_PART_INPUTS) $(if $(FONT_PARTS_MISSING),asset-parts-missing)
	$(TIMING) --stage fonts -- python3 scripts/font_splits.py build-parts
	@touch $@
$(FONT_PARTS): $(BUILD_DIR)/fonts/parts.stamp ;
endif

BOUNDED_DEFLATE_DEPS := scripts/rzip_bounded.py scripts/deflate_encoder.py

ifneq ($(ANIMATION_CLIP_PARTS),)
ANIMATION_CLIP_DIRS := $(patsubst assets/models/raw/%.bin,build/assets/animation-clips/us/%,$(ANIMATION_CLIP_BINS))
# Every partial-animation object holds a reviewed residual clip (entries 82, 124 and 146).
ANIMATION_RESIDUAL_DIRS := $(ANIMATION_CLIP_DIRS)
ANIMATION_CLIP_INPUTS := $(wildcard $(ANIMATION_CLIP_DIRS) $(addsuffix /*,$(ANIMATION_CLIP_DIRS)) $(addsuffix /indexes/*,$(ANIMATION_CLIP_DIRS)) $(addsuffix /residual/*,$(ANIMATION_RESIDUAL_DIRS)))
ANIMATION_CLIP_REQUIRED := $(foreach dir,$(ANIMATION_CLIP_DIRS),$(addprefix $(dir)/,manifest.json backing.bin clips.json indexes/manifest.json indexes/indexes.json)) \
	$(foreach dir,$(ANIMATION_RESIDUAL_DIRS),$(addprefix $(dir)/residual/,manifest.json clips.json))
ANIMATION_CLIP_MISSING := $(filter-out $(wildcard $(ANIMATION_CLIP_PARTS) $(ANIMATION_CLIP_REQUIRED)),$(ANIMATION_CLIP_PARTS) $(ANIMATION_CLIP_REQUIRED))
ANIMATION_CLIP_DEPS := scripts/animation_clips_build.py scripts/animation_index_inputs.py scripts/animation_residual_inputs.py scripts/animation_residual_codec.py scripts/asset_directory_codec.py scripts/asset_inputs.py scripts/model_animation_build.py scripts/model_assets.py scripts/model_build.py scripts/model_character_alpha.py scripts/texture_build.py scripts/profile_config.py
$(BUILD_DIR)/animation-clips/parts.stamp: $(ASSET_PACK_DEPS) $(ANIMATION_CLIP_DEPS) $(ANIMATION_CLIP_INPUTS) $(if $(ANIMATION_CLIP_MISSING),asset-parts-missing)
	$(TIMING) --stage animation-clips -- python3 scripts/animation_clips_build.py build
	@touch $@
$(ANIMATION_CLIP_PARTS): $(BUILD_DIR)/animation-clips/parts.stamp ;
endif

ifneq ($(MODEL_PARTS),)
# A model target validates only its own bank; receipts and stamps cannot race.
MODEL_CODEC_DEPS := $(BOUNDED_DEFLATE_DEPS) scripts/model_extended_build.py scripts/model_animation_build.py scripts/model_character_build.py scripts/rzip_gzip.py scripts/model_build.py scripts/model_assets.py scripts/model_attachment_format.py scripts/model_bundle_build.py scripts/model_color_build.py scripts/model_aux_build.py scripts/model_effect_format.py scripts/model_emission_points.py scripts/texture_build.py scripts/rzip_pack.py
define MODEL_BANK_RULES
MODEL_PARTS_$(1) := $(patsubst assets/%,$(BUILD_DIR)/models/parts/%,$(filter assets/models/bank$(1)/%.bin,$(MODEL_BINS)))
MODEL_INPUTS_$(1) := $(wildcard build/assets/model-build/us/$(1) build/assets/model-build/us/$(1)/* build/assets/model-build/us/$(1)/*/*)
MODEL_MANIFESTS_$(1) := $(patsubst assets/models/bank$(1)/%.bin,build/assets/model-build/us/$(1)/%/manifest.json,$(filter assets/models/bank$(1)/%.bin,$(MODEL_BINS)))
MODEL_REQUIRED_INPUTS_$(1) = $$(MODEL_MANIFESTS_$(1)) $$(patsubst %/manifest.json,%/model.json,$$(MODEL_MANIFESTS_$(1)))
MODEL_PARTS_MISSING_$(1) = $$(filter-out $$(wildcard $$(MODEL_PARTS_$(1))),$$(MODEL_PARTS_$(1))) $$(filter-out $$(wildcard $$(MODEL_REQUIRED_INPUTS_$(1))),$$(MODEL_REQUIRED_INPUTS_$(1)))
$(BUILD_DIR)/models/bank$(1)/parts.stamp: $(ASSET_PACK_DEPS) $(MODEL_CODEC_DEPS) config/model_build.us.json $$(MODEL_INPUTS_$(1)) $$(if $$(strip $$(MODEL_PARTS_MISSING_$(1))),asset-parts-missing)
	$(TIMING) --stage models-$(1) -- python3 scripts/model_build.py build-parts --bank $(1)
	@mkdir -p "$$(@D)"
	@touch $$@
$$(MODEL_PARTS_$(1)): $(BUILD_DIR)/models/bank$(1)/parts.stamp ;
endef
$(foreach bank,$(MODEL_BANKS),$(eval $(call MODEL_BANK_RULES,$(bank))))
endif

ifneq ($(TEXTURE_PARTS),)
TEXTURE_INPUTS := $(wildcard build/assets/texture-build/us build/assets/texture-build/us/* build/assets/texture-build/us/*/* build/assets/texture-build/us/*/*/*)
TEXTURE_PARTS_MISSING := $(filter-out $(wildcard $(TEXTURE_PARTS)),$(TEXTURE_PARTS))
ifeq ($(wildcard build/assets/texture-build/us/1063/manifest.json),)
TEXTURE_PARTS_MISSING += manifest
endif
TEXTURE_CODEC_DEPS := scripts/rzip_gzip.py $(wildcard scripts/texture_*.py) $(wildcard scripts/model_*.py) scripts/hud_assets.py scripts/hud_additional_artwork.py scripts/rzip_pack.py config/texture_encoders.us.json
$(BUILD_DIR)/textures/parts.stamp: $(ASSET_PACK_DEPS) scripts/texture_build.py $(TEXTURE_CODEC_DEPS) $(TEXTURE_INPUTS) $(if $(TEXTURE_PARTS_MISSING),asset-parts-missing)
	$(TIMING) --stage textures -- python3 scripts/texture_build.py build-parts
	@touch $@
$(TEXTURE_PARTS): $(BUILD_DIR)/textures/parts.stamp ;
endif

ifneq ($(SOUND_BANK_PARTS),)
SOUND_BANK_INPUTS := $(wildcard build/assets/sound-bank-build/us build/assets/sound-bank-build/us/* build/assets/sound-bank-build/us/*/*)
SOUND_BANK_MANIFESTS := $(if $(filter assets/audio/bank17/sound_bank_control_rzip.bin,$(SOUND_BANK_BINS)),build/assets/sound-bank-build/us/control/manifest.json) $(patsubst assets/audio/bank17/sound-bank/regions/%.bin,build/assets/sound-bank-build/us/%/manifest.json,$(filter assets/audio/bank17/sound-bank/regions/%.bin,$(SOUND_BANK_BINS))) $(patsubst assets/audio/bank17/sound-bank/marker-lists/%.bin,build/assets/sound-bank-build/us/marker-%/manifest.json,$(filter assets/audio/bank17/sound-bank/marker-lists/%.bin,$(SOUND_BANK_BINS)))
SOUND_BANK_REQUIRED_INPUTS := $(SOUND_BANK_MANIFESTS) $(patsubst %/manifest.json,%/records.json,$(SOUND_BANK_MANIFESTS))
SOUND_BANK_MISSING := $(filter-out $(wildcard $(SOUND_BANK_PARTS) $(SOUND_BANK_REQUIRED_INPUTS)),$(SOUND_BANK_PARTS) $(SOUND_BANK_REQUIRED_INPUTS))
SOUND_BANK_CODEC_DEPS := scripts/asset_inputs.py scripts/audio_consumers.py scripts/sound_bank_build.py scripts/sound_bank_codec.py scripts/audio_assets.py scripts/audio_boundaries.py scripts/texture_build.py scripts/rzip_pack.py
$(BUILD_DIR)/sound-bank/parts.stamp: $(ASSET_PACK_DEPS) $(SOUND_BANK_CODEC_DEPS) $(SOUND_BANK_INPUTS) $(if $(SOUND_BANK_MISSING),asset-parts-missing)
	$(TIMING) --stage sound-bank -- python3 scripts/sound_bank_build.py build-parts
	@touch $@
$(SOUND_BANK_PARTS): $(BUILD_DIR)/sound-bank/parts.stamp ;
endif

ifneq ($(ADPCM_PARTS),)
ADPCM_INPUTS := $(wildcard build/assets/adpcm-build/us build/assets/adpcm-build/us/* build/assets/adpcm-build/us/*/*)
ADPCM_SAMPLE_IDS := $(sort $(foreach part,$(patsubst assets/audio/bank17/samples/%,%,$(ADPCM_BINS)),$(firstword $(subst /, ,$(part)))))
ADPCM_MANIFESTS := $(foreach sample,$(ADPCM_SAMPLE_IDS),build/assets/adpcm-build/us/$(sample)/manifest.json)
ADPCM_REQUIRED_INPUTS := $(ADPCM_MANIFESTS) $(patsubst %/manifest.json,%/encoding.json,$(ADPCM_MANIFESTS)) $(patsubst %/manifest.json,%/sample.wav,$(ADPCM_MANIFESTS))
ADPCM_MISSING := $(filter-out $(wildcard $(ADPCM_PARTS) $(ADPCM_REQUIRED_INPUTS)),$(ADPCM_PARTS) $(ADPCM_REQUIRED_INPUTS))
ADPCM_CODEC_DEPS := scripts/build_jobs.py scripts/rzip_gzip.py scripts/asset_inputs.py scripts/audio_consumers.py scripts/adpcm_build.py scripts/adpcm_codec.py scripts/adpcm_headroom.py scripts/adpcm_layout.py scripts/audio_assets.py scripts/audio_boundaries.py scripts/sound_bank_codec.py scripts/texture_build.py config/adpcm_reconstruction.us.json
# One atomic batch checks all sources; its verified per-sample receipts encode only changed inputs.
$(BUILD_DIR)/adpcm/parts.stamp: $(ASSET_PACK_DEPS) $(ADPCM_CODEC_DEPS) $(ADPCM_INPUTS) $(if $(ADPCM_MISSING),asset-parts-missing)
	$(TIMING) --stage adpcm -- python3 scripts/adpcm_build.py build-parts
	@touch $@
$(ADPCM_PARTS): $(BUILD_DIR)/adpcm/parts.stamp ;
endif

ifneq ($(SEQUENCE_PARTS),)
SEQUENCE_INPUTS := $(wildcard build/assets/sequence-build/us build/assets/sequence-build/us/* build/assets/sequence-build/us/*/*)
SEQUENCE_MANIFESTS := $(patsubst assets/audio/bank17/sequences/%.bin,build/assets/sequence-build/us/%/manifest.json,$(SEQUENCE_BINS))
SEQUENCE_REQUIRED_INPUTS := $(SEQUENCE_MANIFESTS) $(patsubst %/manifest.json,%/sequence.json,$(SEQUENCE_MANIFESTS))
SEQUENCE_MISSING := $(filter-out $(wildcard $(SEQUENCE_PARTS) $(SEQUENCE_REQUIRED_INPUTS)),$(SEQUENCE_PARTS) $(SEQUENCE_REQUIRED_INPUTS))
SEQUENCE_CODEC_DEPS := scripts/asset_inputs.py scripts/audio_consumers.py scripts/sequence_build.py scripts/sequence_codec.py scripts/audio_assets.py scripts/audio_boundaries.py scripts/texture_build.py
$(BUILD_DIR)/sequences/parts.stamp: $(ASSET_PACK_DEPS) $(SEQUENCE_CODEC_DEPS) $(SEQUENCE_INPUTS) $(if $(SEQUENCE_MISSING),asset-parts-missing)
	$(TIMING) --stage sequences -- python3 scripts/sequence_build.py build-parts
	@touch $@
$(SEQUENCE_PARTS): $(BUILD_DIR)/sequences/parts.stamp ;
endif

ifneq ($(AUDIO_LAYOUT_OBJS),)
# Bank-17 index, entry alignment, S1 descriptor table and the gaps derived from each typed sequence.
AUDIO_LAYOUT_PARTS := $(patsubst assets/%,$(BUILD_DIR)/audio-bank17-layout/parts/%,$(AUDIO_LAYOUT_BINS))
AUDIO_LAYOUT_INPUTS := $(wildcard build/assets/audio-bank17/us/layout build/assets/audio-bank17/us/layout/*) $(SEQUENCE_INPUTS)
AUDIO_LAYOUT_REQUIRED_INPUTS := $(addprefix build/assets/audio-bank17/us/layout/,manifest.json index.json sequence-table.json)
AUDIO_LAYOUT_DEPS := $(SEQUENCE_CODEC_DEPS) scripts/audio_bank17_layout_build.py scripts/audio_bank17_layout.py scripts/sequence_table_codec.py scripts/asset_directory_codec.py scripts/model_character_alpha.py scripts/model_assets.py scripts/rzip_archive.py
endif

# Family variables retain explicit inputs/dependencies; stamp behavior is shared.
# $(1): variable prefix, $(2): output family, $(3): dependency variable,
# $(4): builder command, $(5): additional prerequisites.
define ASSET_FAMILY_RULES
$(BUILD_DIR)/$(2)/parts.stamp: $(ASSET_PACK_DEPS) $($(3)) $($(1)_INPUTS) $(5) $(if $(filter-out $(wildcard $($(1)_PARTS) $($(1)_REQUIRED_INPUTS)),$($(1)_PARTS) $($(1)_REQUIRED_INPUTS)),asset-parts-missing)
	$(TIMING) --stage $(2) -- python3 $(4)
	@touch $$@
$($(1)_PARTS): $(BUILD_DIR)/$(2)/parts.stamp ;
endef

ifneq ($(DIRECTORY_OBJS),)
DIRECTORY_PARTS := $(addprefix $(BUILD_DIR)/asset-directories/parts/,$(addsuffix .bin,$(DIRECTORY_NAMES)))
DIRECTORY_INPUTS := $(wildcard build/assets/asset-directories/us build/assets/asset-directories/us/* build/assets/asset-directories/us/*/*)
DIRECTORY_INPUTS += $(wildcard build/assets/asset-directories/us/bank07/save-layout/* build/assets/asset-directories/us/bank1B/camera-tracks/* build/assets/asset-directories/us/bank18/morph-target/* build/assets/asset-directories/us/bank1C/menu-text/* build/assets/asset-directories/us/bank1A/dialogue/* build/assets/asset-directories/us/bank15/scene-headers/* build/assets/asset-directories/us/bank0E/spawn-records/* build/assets/asset-directories/us/bank11/character-defaults/* build/assets/asset-directories/us/bank0B/model-placements/* build/assets/asset-directories/us/bank08/chapter-scenes/* build/assets/asset-directories/us/bank12/actor-sounds/* build/assets/asset-directories/us/bank0D/backdrop-tiles/*)
DIRECTORY_KEYS := outer bank01 bank02 bank03 bank04 bank09 bank07 bank08 bank0B bank0D bank0E bank11 bank12 bank15 bank18 bank1A bank1B bank1C
DIRECTORY_REQUIRED_INPUTS := $(foreach key,$(DIRECTORY_KEYS),$(addprefix build/assets/asset-directories/us/$(key)/,manifest.json directory.json backing.bin))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_07,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank07/save-layout/,manifest.json widths.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_1b,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank1B/camera-tracks/,manifest.json tracks.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_18,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank18/morph-target/,manifest.json target.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_1c,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank1C/menu-text/,manifest.json text.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_1a,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank1A/dialogue/,manifest.json dialogue.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_15,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank15/scene-headers/,manifest.json scenes.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_0e,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank0E/spawn-records/,manifest.json spawns.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_11,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank11/character-defaults/,manifest.json defaults.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_0b,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank0B/model-placements/,manifest.json placements.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_08,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank08/chapter-scenes/,manifest.json chapters.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_12,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank12/actor-sounds/,manifest.json sounds.json))
DIRECTORY_REQUIRED_INPUTS += $(if $(filter asset_bank_0d,$(DIRECTORY_NAMES)),$(addprefix build/assets/asset-directories/us/bank0D/backdrop-tiles/,manifest.json backdrops.json))
DIRECTORY_DEPS := $(BANK_INDEX_DEPS) $(BOUNDED_DEFLATE_DEPS) scripts/morph_target_codec.py scripts/morph_target_inputs.py scripts/backdrop_tile_codec.py scripts/backdrop_tile_inputs.py scripts/chapter_scenes_codec.py scripts/chapter_scenes_inputs.py scripts/actor_sounds_codec.py scripts/actor_sounds_inputs.py scripts/model_placement_codec.py scripts/model_placement_inputs.py scripts/scene_field_codec.py scripts/scene_volume_codec.py scripts/spawn_record_codec.py scripts/spawn_record_inputs.py scripts/character_defaults_codec.py scripts/character_defaults_inputs.py scripts/scene_header_codec.py scripts/scene_header_inputs.py scripts/dialogue_codec.py scripts/dialogue_inputs.py scripts/menu_text_codec.py scripts/menu_text_inputs.py scripts/camera_tracks_codec.py scripts/camera_tracks_inputs.py scripts/asset_directory_codec.py scripts/asset_directory_build.py scripts/save_layout_codec.py scripts/save_layout_inputs.py scripts/asset_inputs.py scripts/rzip_archive.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,DIRECTORY,asset-directories,DIRECTORY_DEPS,scripts/asset_directory_build.py build,))
endif

ifneq ($(AUDIO_LAYOUT_OBJS),)
$(eval $(call ASSET_FAMILY_RULES,AUDIO_LAYOUT,audio-bank17-layout,AUDIO_LAYOUT_DEPS,scripts/audio_bank17_layout_build.py build-parts,$(BUILD_DIR)/sequences/parts.stamp))
endif

ifneq ($(DIRECT_MODEL_OBJS),)
DIRECT_MODEL_PARTS := $(patsubst assets/%,$(BUILD_DIR)/direct-models/parts/%,$(DIRECT_MODEL_BINS))
DIRECT_MODEL_DIRS := $(patsubst assets/models/raw/%.bin,build/assets/direct-models/us/%,$(DIRECT_MODEL_BINS))
DIRECT_MODEL_INDEX_DIR := build/assets/asset-directories/us/bank03
DIRECT_MODEL_SHORT_DIR := $(if $(filter assets/models/raw/00F954D8.bin,$(DIRECT_MODEL_BINS)),build/assets/direct-models/us/00F954D8/short-normals)
DIRECT_MODEL_INPUTS := $(wildcard $(DIRECT_MODEL_DIRS) $(addsuffix /*,$(DIRECT_MODEL_DIRS)) $(addsuffix /*,$(DIRECT_MODEL_SHORT_DIR)) $(DIRECT_MODEL_INDEX_DIR) $(DIRECT_MODEL_INDEX_DIR)/*)
DIRECT_MODEL_REQUIRED_INPUTS := $(foreach dir,$(DIRECT_MODEL_DIRS),$(addprefix $(dir)/,manifest.json backing.bin models.json)) $(addprefix $(DIRECT_MODEL_INDEX_DIR)/,manifest.json backing.bin directory.json)
DIRECT_MODEL_REQUIRED_INPUTS += $(foreach dir,$(DIRECT_MODEL_SHORT_DIR),$(addprefix $(dir)/,manifest.json model.json))
DIRECT_MODEL_DEPS := $(BOUNDED_DEFLATE_DEPS) $(DIRECTORY_DEPS) scripts/direct_model_build.py scripts/model_short_normals.py scripts/model_extended_build.py scripts/model_build.py scripts/model_bundle_build.py scripts/model_color_build.py scripts/profile_config.py
$(eval $(call ASSET_FAMILY_RULES,DIRECT_MODEL,direct-models,DIRECT_MODEL_DEPS,scripts/direct_model_build.py build,$(if $(DIRECTORY_OBJS),$(BUILD_DIR)/asset-directories/parts.stamp)))
endif

ifneq ($(DUPLICATE_MODEL_OBJS),)
DUPLICATE_MODEL_PARTS := $(patsubst assets/%,$(BUILD_DIR)/duplicate-models/parts/%,$(DUPLICATE_MODEL_BINS))
DUPLICATE_MODEL_DIR := build/assets/duplicate-models/us/58
DUPLICATE_MODEL_INDEX_DIR := build/assets/asset-directories/us/bank04
DUPLICATE_MODEL_INPUTS := $(wildcard $(DUPLICATE_MODEL_DIR) $(DUPLICATE_MODEL_DIR)/* $(DUPLICATE_MODEL_INDEX_DIR) $(DUPLICATE_MODEL_INDEX_DIR)/*)
DUPLICATE_MODEL_REQUIRED_INPUTS := $(addprefix $(DUPLICATE_MODEL_DIR)/,manifest.json model.json) $(addprefix $(DUPLICATE_MODEL_INDEX_DIR)/,manifest.json backing.bin directory.json)
DUPLICATE_MODEL_DEPS := $(BOUNDED_DEFLATE_DEPS) $(DIRECTORY_DEPS) scripts/duplicate_model_build.py scripts/model_duplicate_normals.py scripts/model_build.py scripts/model_bundle_build.py scripts/model_extended_build.py scripts/model_color_build.py scripts/profile_config.py
$(eval $(call ASSET_FAMILY_RULES,DUPLICATE_MODEL,duplicate-models,DUPLICATE_MODEL_DEPS,scripts/duplicate_model_build.py build,$(if $(DIRECTORY_OBJS),$(BUILD_DIR)/asset-directories/parts.stamp)))
endif

ifneq ($(UNREFERENCED_NORMAL_MODEL_OBJS),)
UNREFERENCED_NORMAL_MODEL_PARTS := $(patsubst assets/%,$(BUILD_DIR)/unreferenced-normal-models/parts/%,$(UNREFERENCED_NORMAL_MODEL_BINS))
UNREFERENCED_NORMAL_MODEL_DIRS := $(addprefix build/assets/unreferenced-normal-models/us/,05 08 32 34 37)
UNREFERENCED_NORMAL_MODEL_INDEX_DIR := build/assets/asset-directories/us/bank04
UNREFERENCED_NORMAL_MODEL_INPUTS := $(wildcard $(UNREFERENCED_NORMAL_MODEL_DIRS) $(addsuffix /*,$(UNREFERENCED_NORMAL_MODEL_DIRS)) $(UNREFERENCED_NORMAL_MODEL_INDEX_DIR) $(UNREFERENCED_NORMAL_MODEL_INDEX_DIR)/*)
UNREFERENCED_NORMAL_MODEL_REQUIRED_INPUTS := $(foreach dir,$(UNREFERENCED_NORMAL_MODEL_DIRS),$(addprefix $(dir)/,manifest.json model.json)) $(addprefix $(UNREFERENCED_NORMAL_MODEL_INDEX_DIR)/,manifest.json backing.bin directory.json)
UNREFERENCED_NORMAL_MODEL_DEPS := $(BOUNDED_DEFLATE_DEPS) $(DIRECTORY_DEPS) scripts/unreferenced_normal_model_build.py scripts/model_unreferenced_normals.py scripts/model_build.py scripts/model_bundle_build.py scripts/model_extended_build.py scripts/model_color_build.py scripts/profile_config.py
$(eval $(call ASSET_FAMILY_RULES,UNREFERENCED_NORMAL_MODEL,unreferenced-normal-models,UNREFERENCED_NORMAL_MODEL_DEPS,scripts/unreferenced_normal_model_build.py build,$(if $(DIRECTORY_OBJS),$(BUILD_DIR)/asset-directories/parts.stamp)))
endif

ifneq ($(MODEL_ALIGNMENT_OBJS),)
MODEL_ALIGNMENT_PARTS := $(addprefix $(BUILD_DIR)/model-alignment/parts/,$(addsuffix .bin,$(MODEL_ALIGNMENT_NAMES)))
MODEL_ALIGNMENT_KEYS := bank01 bank03 bank04 bank09
MODEL_ALIGNMENT_INPUTS := $(foreach key,$(MODEL_ALIGNMENT_KEYS),$(wildcard build/assets/asset-directories/us/$(key) build/assets/asset-directories/us/$(key)/*))
MODEL_ALIGNMENT_REQUIRED_INPUTS := $(foreach key,$(MODEL_ALIGNMENT_KEYS),$(addprefix build/assets/asset-directories/us/$(key)/,manifest.json directory.json backing.bin))
MODEL_ALIGNMENT_DEPS := scripts/model_alignment_build.py $(DIRECTORY_DEPS)
$(eval $(call ASSET_FAMILY_RULES,MODEL_ALIGNMENT,model-alignment,MODEL_ALIGNMENT_DEPS,scripts/model_alignment_build.py build,$(BUILD_DIR)/asset-directories/parts.stamp))
endif

ifneq ($(SMALL_STORAGE_OBJS),)
SMALL_STORAGE_PARTS := $(addprefix $(BUILD_DIR)/small-storage/parts/,$(addsuffix .bin,$(SMALL_STORAGE_NAMES)))
SMALL_STORAGE_DIRS := $(addprefix build/assets/small-storage/us/,raw1D flat-gap bank09-entry447)
SMALL_STORAGE_INDEX_DIR := build/assets/asset-directories/us/bank09
SMALL_STORAGE_INPUTS := $(wildcard $(SMALL_STORAGE_DIRS) $(addsuffix /*,$(SMALL_STORAGE_DIRS)) $(SMALL_STORAGE_INDEX_DIR) $(SMALL_STORAGE_INDEX_DIR)/*)
SMALL_STORAGE_REQUIRED_INPUTS := $(addprefix build/assets/small-storage/us/raw1D/,manifest.json table.json) \
	$(addprefix build/assets/small-storage/us/flat-gap/,manifest.json layout.json) \
	$(addprefix build/assets/small-storage/us/bank09-entry447/,manifest.json points.json) \
	$(addprefix $(SMALL_STORAGE_INDEX_DIR)/,manifest.json directory.json backing.bin)
SMALL_STORAGE_DEPS := $(DIRECTORY_DEPS) scripts/small_storage_build.py scripts/model_aux_build.py scripts/model_emission_points.py scripts/rzip_bounded.py scripts/storage_gap_inputs.py scripts/texture_table_inputs.py scripts/texture_table_codec.py scripts/asset_receipts.py scripts/build_files.py
$(eval $(call ASSET_FAMILY_RULES,SMALL_STORAGE,small-storage,SMALL_STORAGE_DEPS,scripts/small_storage_build.py build,$(BUILD_DIR)/asset-directories/parts.stamp))
endif

ifneq ($(SPRITE_OBJS),)
SPRITE_PARTS := $(BUILD_DIR)/sprites/parts/asset_bank_00.bin
SPRITE_INPUTS := $(wildcard build/assets/sprites/us build/assets/sprites/us/*)
SPRITE_REQUIRED_INPUTS := build/assets/sprites/us/manifest.json build/assets/sprites/us/backing.bin
SPRITE_MANIFEST_IMAGES := $(shell test ! -f build/assets/sprites/us/manifest.json || python3 -c 'import json; m=json.load(open("build/assets/sprites/us/manifest.json")); print(" ".join("build/assets/sprites/us/%02d-%02d.%s.png" % (r["entry"], f, fmt) for r in m["entries"] for f in range(r["frames"]) for fmt in ("rgba16", "i4")))' || printf '__INVALID_SPRITE_MANIFEST__')
ifneq ($(filter __INVALID_SPRITE_MANIFEST__,$(SPRITE_MANIFEST_IMAGES)),)
$(error Invalid sprite manifest; restore it or run ./conker sprite-assets recover)
endif
SPRITE_REQUIRED_INPUTS += $(SPRITE_MANIFEST_IMAGES)
SPRITE_INPUTS += $(wildcard build/assets/sprites/us/bank-index/*)
SPRITE_REQUIRED_INPUTS += $(addprefix build/assets/sprites/us/bank-index/,manifest.json index.json)
SPRITE_CODEC_DEPS := $(BANK_INDEX_DEPS) $(BOUNDED_DEFLATE_DEPS) scripts/texture_assets.py scripts/asset_inputs.py scripts/sprite_build.py scripts/sprite_codec.py scripts/texture_rgba16.py scripts/texture_native.py scripts/rzip_gzip.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,SPRITE,sprites,SPRITE_CODEC_DEPS,scripts/sprite_build.py build,))
endif

ifneq ($(SCENE_VOLUME_OBJS),)
SCENE_VOLUME_PARTS := $(BUILD_DIR)/scene-fields/parts/asset_bank_0c.bin
SCENE_VOLUME_INPUTS := $(wildcard build/assets/scene-volumes/us build/assets/scene-volumes/us/* build/assets/scene-fields/us build/assets/scene-fields/us/*)
SCENE_VOLUME_REQUIRED_INPUTS := $(foreach family,scene-volumes scene-fields,$(addprefix build/assets/$(family)/us/,manifest.json backing.bin records.json))
SCENE_VOLUME_INPUTS += $(wildcard build/assets/scene-fields/us/model-placements/*)
SCENE_VOLUME_REQUIRED_INPUTS += $(addprefix build/assets/scene-fields/us/model-placements/,manifest.json placements.json)
SCENE_VOLUME_INPUTS += $(wildcard build/assets/scene-fields/us/scene-directories/* build/assets/scene-fields/us/scene-cylinders/*)
SCENE_VOLUME_REQUIRED_INPUTS += $(addprefix build/assets/scene-fields/us/scene-directories/,manifest.json directories.json) $(addprefix build/assets/scene-fields/us/scene-cylinders/,manifest.json cylinders.json)
SCENE_VOLUME_DEPS := scripts/scene_structure_codec.py scripts/scene_structure_inputs.py scripts/scene_layout_codec.py scripts/scene_layout_inputs.py scripts/model_placement_codec.py scripts/model_placement_inputs.py scripts/asset_directory_codec.py scripts/scene_field_build.py scripts/scene_field_codec.py scripts/scene_volume_build.py scripts/scene_volume_codec.py scripts/asset_inputs.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,SCENE_VOLUME,scene-fields,SCENE_VOLUME_DEPS,scripts/scene_field_build.py build,))
endif

ifneq ($(ANIMATION_BANK_OBJS),)
ANIMATION_BANK_PARTS := $(BUILD_DIR)/animation-bank/parts/asset_bank_0a.bin
ANIMATION_BANK_INPUTS := $(wildcard build/assets/animation-bank/us/bank0A build/assets/animation-bank/us/bank0A/*)
ANIMATION_BANK_REQUIRED_INPUTS := $(addprefix build/assets/animation-bank/us/bank0A/,manifest.json backing.bin animations.json)
ANIMATION_BANK_INPUTS += $(wildcard build/assets/animation-bank/us/bank0A/bank-index/*)
ANIMATION_BANK_REQUIRED_INPUTS += $(addprefix build/assets/animation-bank/us/bank0A/bank-index/,manifest.json index.json)
ANIMATION_BANK_DEPS := $(BANK_INDEX_DEPS) scripts/asset_inputs.py scripts/animation_bank_build.py scripts/model_animation_build.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,ANIMATION_BANK,animation-bank,ANIMATION_BANK_DEPS,scripts/animation_bank_build.py build,))
endif

ifneq ($(ANIMATION_CONTROL_OBJS),)
ANIMATION_CONTROL_PARTS := $(BUILD_DIR)/animation-control/parts/asset_bank_0f.bin
ANIMATION_CONTROL_INPUTS := $(wildcard build/assets/animation-control/us/bank0F build/assets/animation-control/us/bank0F/* build/assets/animation-control/us/bank0F/collision-controls/*)
ANIMATION_CONTROL_REQUIRED_INPUTS := $(addprefix build/assets/animation-control/us/bank0F/,manifest.json backing.bin controls.json collision-controls/manifest.json collision-controls/controls.json)
ANIMATION_CONTROL_INPUTS += $(wildcard build/assets/animation-control/us/bank0F/bank-index/*)
ANIMATION_CONTROL_REQUIRED_INPUTS += $(addprefix build/assets/animation-control/us/bank0F/bank-index/,manifest.json index.json)
ANIMATION_CONTROL_INPUTS += $(wildcard build/assets/animation-control/us/bank0F/animation-programs/*)
ANIMATION_CONTROL_REQUIRED_INPUTS += $(addprefix build/assets/animation-control/us/bank0F/animation-programs/,manifest.json controls.json)
ANIMATION_CONTROL_DEPS := $(BANK_INDEX_DEPS) $(BOUNDED_DEFLATE_DEPS) scripts/animation_program_codec.py scripts/animation_program_inputs.py scripts/collision_control_codec.py scripts/collision_control_inputs.py scripts/asset_inputs.py scripts/animation_control_build.py scripts/animation_control_codec.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,ANIMATION_CONTROL,animation-control,ANIMATION_CONTROL_DEPS,scripts/animation_control_build.py build,))
endif

ifneq ($(ROUTE_OBJS),)
ROUTE_PARTS := $(BUILD_DIR)/routes/parts/asset_bank_10.bin $(BUILD_DIR)/routes/parts/asset_bank_19.bin
ROUTE_INPUTS := $(wildcard build/assets/routes/us/bank10 build/assets/routes/us/bank10/* build/assets/routes/us/bank19 build/assets/routes/us/bank19/*)
ROUTE_REQUIRED_INPUTS := $(foreach bank,10 19,$(addprefix build/assets/routes/us/bank$(bank)/,manifest.json backing.bin routes.json))
ROUTE_INPUTS += $(wildcard build/assets/routes/us/bank10/bank-index/* build/assets/routes/us/bank19/bank-index/*)
ROUTE_REQUIRED_INPUTS += $(addprefix build/assets/routes/us/bank10/bank-index/,manifest.json index.json) $(addprefix build/assets/routes/us/bank19/bank-index/,manifest.json index.json)
ROUTE_INPUTS += $(wildcard build/assets/routes/us/bank19/graph-variants/*)
ROUTE_REQUIRED_INPUTS += $(addprefix build/assets/routes/us/bank19/graph-variants/,manifest.json graphs.json)
ROUTE_CODEC_DEPS := $(BANK_INDEX_DEPS) scripts/navigation_variant_codec.py scripts/navigation_variant_inputs.py scripts/asset_inputs.py scripts/route_build.py scripts/route_codec.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,ROUTE,routes,ROUTE_CODEC_DEPS,scripts/route_build.py build,))
endif

ifneq ($(VISIBILITY_OBJS),)
VISIBILITY_PARTS := $(BUILD_DIR)/visibility/parts/asset_bank_05.bin
VISIBILITY_INPUTS := $(wildcard build/assets/visibility/us build/assets/visibility/us/*)
VISIBILITY_REQUIRED_INPUTS := build/assets/visibility/us/backing.bin build/assets/visibility/us/manifest.json build/assets/visibility/us/codebooks.json build/assets/visibility/us/bitmaps.json build/assets/visibility/us/padded_bitmaps.json
VISIBILITY_INPUTS += $(wildcard build/assets/visibility/us/bank-index/*)
VISIBILITY_REQUIRED_INPUTS += $(addprefix build/assets/visibility/us/bank-index/,manifest.json index.json)
VISIBILITY_CODEC_DEPS := $(BANK_INDEX_DEPS) $(BOUNDED_DEFLATE_DEPS) scripts/visibility_geometry.py scripts/asset_inputs.py scripts/visibility_build.py scripts/visibility_codec.py scripts/visibility_padding_codec.py scripts/visibility_padding_inputs.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,VISIBILITY,visibility,VISIBILITY_CODEC_DEPS,scripts/visibility_build.py build,))
endif

ifneq ($(SCRIPT_OBJS),)
SCRIPT_PARTS := $(BUILD_DIR)/scripts/parts/asset_bank_06.bin
SCRIPT_INPUTS := $(wildcard build/assets/script-build/us build/assets/script-build/us/*)
SCRIPT_REQUIRED_INPUTS := $(addprefix build/assets/script-build/us/,manifest.json scripts.json)
SCRIPT_DEPS := scripts/asset_inputs.py scripts/script_build.py scripts/script_codec.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,SCRIPT,scripts,SCRIPT_DEPS,scripts/script_build.py build,))
endif

ifneq ($(EVENT_OBJS),)
EVENT_PARTS := $(BUILD_DIR)/events/parts/asset_bank_14.bin
EVENT_INPUTS := $(wildcard build/assets/event-build/us build/assets/event-build/us/*)
EVENT_REQUIRED_INPUTS := build/assets/event-build/us/manifest.json build/assets/event-build/us/programs.json
EVENT_CODEC_DEPS := scripts/asset_inputs.py scripts/event_build.py scripts/event_codec.py scripts/model_event_activation.py scripts/model_character_alpha.py scripts/model_assets.py scripts/texture_build.py
$(eval $(call ASSET_FAMILY_RULES,EVENT,events,EVENT_CODEC_DEPS,scripts/event_build.py build,))
endif

ifneq ($(MORPH_OBJS),)
MORPH_PARTS := $(BUILD_DIR)/morphs/parts/asset_bank_13.bin
MORPH_INPUTS := $(wildcard build/assets/morph-build/us build/assets/morph-build/us/*)
MORPH_REQUIRED_INPUTS := build/assets/morph-build/us/manifest.json build/assets/morph-build/us/morphs.json
MORPH_CODEC_DEPS := scripts/asset_inputs.py scripts/model_morph_build.py scripts/model_morphs.py scripts/model_assets.py scripts/texture_build.py scripts/rzip_pack.py
$(eval $(call ASSET_FAMILY_RULES,MORPH,morphs,MORPH_CODEC_DEPS,scripts/model_morph_build.py build-parts,))
endif

ifneq ($(MP3_TABLE_PARTS),)
MP3_TABLE_INPUTS := $(wildcard build/assets/mp3-tables/us build/assets/mp3-tables/us/*)
MP3_TABLE_REQUIRED_INPUTS := build/assets/mp3-tables/us/manifest.json build/assets/mp3-tables/us/tables.json
MP3_TABLE_CODEC_DEPS := scripts/asset_inputs.py scripts/mp3_table_build.py scripts/mp3_table_codec.py scripts/mp3_assets.py scripts/audio_boundaries.py scripts/model_assets.py scripts/texture_build.py lib/libultrare/src/libultrare/mp3/decoder.c
$(eval $(call ASSET_FAMILY_RULES,MP3_TABLE,mp3-tables,MP3_TABLE_CODEC_DEPS,scripts/mp3_table_build.py build-parts,))
endif

ifneq ($(MP3_SPECTRAL_PARTS),)
MP3_SPECTRAL_INPUTS := $(wildcard build/assets/mp3-spectral/us build/assets/mp3-spectral/us/* build/assets/mp3-spectral/us/*/*)
MP3_SPECTRAL_MANIFESTS := $(patsubst assets/audio/mp3/streams/%.bin,build/assets/mp3-spectral/us/%/manifest.json,$(MP3_SPECTRAL_BINS))
MP3_SPECTRAL_REQUIRED_INPUTS := $(MP3_SPECTRAL_MANIFESTS) $(patsubst %/manifest.json,%/stream.json,$(MP3_SPECTRAL_MANIFESTS))
MP3_METADATA_ENTRIES := $(shell python3 scripts/mp3_metadata_build.py list-entries || printf '__INVALID_METADATA_ENTRIES__')
ifneq ($(filter __INVALID_METADATA_ENTRIES__,$(MP3_METADATA_ENTRIES)),)
$(error Cannot enumerate reviewed MP3 metadata entries)
endif
MP3_METADATA_SELECTED := $(filter $(patsubst assets/audio/mp3/streams/%.bin,%,$(MP3_SPECTRAL_BINS)),$(MP3_METADATA_ENTRIES))
MP3_SPECTRAL_REQUIRED_INPUTS += $(foreach entry,$(MP3_METADATA_SELECTED),$(addprefix build/assets/mp3-metadata/us/$(entry)/,manifest.json tag.json))
MP3_SPECTRAL_INPUTS += $(wildcard build/assets/mp3-metadata/us build/assets/mp3-metadata/us/* build/assets/mp3-metadata/us/*/*)
MP3_SPECTRAL_CODEC_DEPS := scripts/asset_inputs.py scripts/build_jobs.py scripts/mp3_spectral_build.py scripts/mp3_spectral_codec.py scripts/mp3_table_build.py scripts/mp3_table_codec.py scripts/mp3_assets.py scripts/mp3_bank.py scripts/audio_boundaries.py scripts/model_assets.py scripts/texture_build.py lib/libultrare/src/libultrare/mp3/decoder.c
MP3_SPECTRAL_CODEC_DEPS += scripts/mp3_metadata_build.py scripts/mp3_metadata_codec.py
MP3_CUE_ENTRIES := $(shell python3 scripts/mp3_cue_build.py list-entries || printf '__INVALID_CUE_ENTRIES__')
ifneq ($(filter __INVALID_CUE_ENTRIES__,$(MP3_CUE_ENTRIES)),)
$(error Cannot enumerate reviewed MP3 cue entries)
endif
MP3_CUE_SELECTED := $(filter $(patsubst assets/audio/mp3/streams/%.bin,%,$(MP3_SPECTRAL_BINS)),$(MP3_CUE_ENTRIES))
MP3_SPECTRAL_REQUIRED_INPUTS += $(foreach entry,$(MP3_CUE_SELECTED),$(addprefix build/assets/mp3-cues/us/$(entry)/,manifest.json commands.json))
MP3_SPECTRAL_INPUTS += $(wildcard build/assets/mp3-cues/us build/assets/mp3-cues/us/* build/assets/mp3-cues/us/*/*)
MP3_SPECTRAL_CODEC_DEPS += scripts/mp3_cue_build.py scripts/mp3_cue_codec.py scripts/model_character_alpha.py scripts/rzip_archive.py
MP3_METADATA_PADDING_ENTRIES := $(shell python3 scripts/mp3_metadata_padding_build.py list-entries || printf '__INVALID_METADATA_PADDING_ENTRIES__')
ifneq ($(filter __INVALID_METADATA_PADDING_ENTRIES__,$(MP3_METADATA_PADDING_ENTRIES)),)
$(error Cannot enumerate reviewed MP3 metadata padding entries)
endif
MP3_METADATA_PADDING_SELECTED := $(filter $(patsubst assets/audio/mp3/streams/%.bin,%,$(MP3_SPECTRAL_BINS)),$(MP3_METADATA_PADDING_ENTRIES))
MP3_SPECTRAL_REQUIRED_INPUTS += $(foreach entry,$(MP3_METADATA_PADDING_SELECTED),$(addprefix build/assets/mp3-metadata-padding/us/$(entry)/,manifest.json padding.json))
MP3_SPECTRAL_INPUTS += $(wildcard build/assets/mp3-metadata-padding/us build/assets/mp3-metadata-padding/us/* build/assets/mp3-metadata-padding/us/*/*)
MP3_SPECTRAL_CODEC_DEPS += scripts/mp3_metadata_padding_build.py scripts/mp3_metadata_padding_codec.py
MP3_SPECTRAL_CODEC_DEPS += scripts/mp3_stuffing_build.py scripts/mp3_stuffing_codec.py
MP3_SPECTRAL_REQUIRED_INPUTS += $(addprefix build/assets/mp3-stuffing/us/,manifest.json reservoir.json)
MP3_SPECTRAL_INPUTS += $(wildcard build/assets/mp3-stuffing/us build/assets/mp3-stuffing/us/*)
# The block residue is derived from the spans of the children above; it has no input tree.
MP3_SPECTRAL_CODEC_DEPS += scripts/mp3_residue_build.py scripts/mp3_residue_codec.py
$(eval $(call ASSET_FAMILY_RULES,MP3_SPECTRAL,mp3-spectral,MP3_SPECTRAL_CODEC_DEPS,scripts/mp3_spectral_build.py build-parts,$(BUILD_DIR)/audio/parts.stamp))
endif

ifneq ($(MP3_BANK_PARTS),)
MP3_PART_INPUTS := $(wildcard build/assets/mp3-bank/us build/assets/mp3-bank/us/* build/assets/mp3-bank/us/streams/* build/assets/mp3-bank/us/padding/* build/assets/mp3-bank/us/layout/*)
MP3_PARTS_MISSING := $(filter-out $(wildcard $(MP3_BANK_PARTS)),$(MP3_BANK_PARTS))
ifneq ($(MP3_LAYOUT_OBJS),)
MP3_LAYOUT_REQUIRED := build/assets/mp3-bank/us/layout/manifest.json build/assets/mp3-bank/us/layout/index.json
MP3_PARTS_MISSING += $(filter-out $(wildcard $(MP3_LAYOUT_REQUIRED)),$(MP3_LAYOUT_REQUIRED))
endif
ifeq ($(wildcard build/assets/mp3-bank/us/manifest.json),)
MP3_PARTS_MISSING += manifest
endif
$(BUILD_DIR)/audio/parts.stamp: $(ASSET_PACK_DEPS) scripts/mp3_bank.py scripts/mp3_assets.py scripts/mp3_layout.py scripts/asset_directory_codec.py scripts/asset_inputs.py scripts/texture_build.py scripts/model_character_alpha.py $(MP3_PART_INPUTS) $(if $(MP3_PARTS_MISSING),asset-parts-missing)
	$(TIMING) --stage mp3 -- python3 scripts/mp3_bank.py build-parts
	@touch $@
$(MP3_BANK_PARTS): $(BUILD_DIR)/audio/parts.stamp ;
endif
endif

# Write each family's link objects in one process. scripts/binary_object.py
# reproduces `ld -r -b binary` byte for byte; spawning ld per asset cost minutes
# under emulation. It rewrites only objects older than their part and replaces
# an object only when its bytes change.
BINARY_OBJECT_DEPS := scripts/binary_object.py
# Bank-17 objects must not be written before their checked-in splits verify.
AUDIO_OBJECT_ORDER := $(if $(AUDIO_BANK_OBJS),audio-boundaries-check)
# $(1): stamp, $(2): parts directory, $(3): object list, $(4): order-only prerequisite.
define BINARY_OBJECT_RULES
ifneq ($(strip $(3)),)
$(1): $(patsubst $(BUILD_DIR)/assets/%.o,$(2)/%.bin,$(3)) $(BINARY_OBJECT_DEPS) $$(if $$(filter-out $$(wildcard $(3)),$(3)),asset-parts-missing) $(if $(4),| $(4))
	@mkdir -p "$$(@D)"
	$$(call WRITE_WORDS,$$@.names,$(patsubst $(BUILD_DIR)/assets/%.o,%.bin,$(3)))
	python3 scripts/binary_object.py --root $(2) --output-root $(BUILD_DIR)/assets --names-from $$@.names
	@touch $$@
$(3): $(1) ;
endif
endef
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/fonts/objects.stamp,$(BUILD_DIR)/fonts/parts,$(FONT_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/asset-directories/objects.stamp,$(BUILD_DIR)/asset-directories/parts,$(DIRECTORY_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/direct-models/objects.stamp,$(BUILD_DIR)/direct-models/parts,$(DIRECT_MODEL_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/duplicate-models/objects.stamp,$(BUILD_DIR)/duplicate-models/parts,$(DUPLICATE_MODEL_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/unreferenced-normal-models/objects.stamp,$(BUILD_DIR)/unreferenced-normal-models/parts,$(UNREFERENCED_NORMAL_MODEL_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/model-alignment/objects.stamp,$(BUILD_DIR)/model-alignment/parts,$(MODEL_ALIGNMENT_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/small-storage/objects.stamp,$(BUILD_DIR)/small-storage/parts,$(SMALL_STORAGE_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/sound-bank/objects.stamp,$(BUILD_DIR)/sound-bank/parts,$(SOUND_BANK_OBJS),$(AUDIO_OBJECT_ORDER)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/adpcm/objects.stamp,$(BUILD_DIR)/adpcm/parts,$(ADPCM_OBJS),$(AUDIO_OBJECT_ORDER)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/sequences/objects.stamp,$(BUILD_DIR)/sequences/parts,$(SEQUENCE_OBJS),$(AUDIO_OBJECT_ORDER)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/audio-bank17-layout/objects.stamp,$(BUILD_DIR)/audio-bank17-layout/parts,$(AUDIO_LAYOUT_OBJS),$(AUDIO_OBJECT_ORDER)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/sprites/objects.stamp,$(BUILD_DIR)/sprites/parts,$(SPRITE_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/scene-fields/objects.stamp,$(BUILD_DIR)/scene-fields/parts,$(SCENE_VOLUME_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/animation-bank/objects.stamp,$(BUILD_DIR)/animation-bank/parts,$(ANIMATION_BANK_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/animation-control/objects.stamp,$(BUILD_DIR)/animation-control/parts,$(ANIMATION_CONTROL_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/routes/objects.stamp,$(BUILD_DIR)/routes/parts,$(ROUTE_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/animation-clips/objects.stamp,$(BUILD_DIR)/animation-clips/parts,$(ANIMATION_CLIP_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/visibility/objects.stamp,$(BUILD_DIR)/visibility/parts,$(VISIBILITY_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/scripts/objects.stamp,$(BUILD_DIR)/scripts/parts,$(SCRIPT_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/events/objects.stamp,$(BUILD_DIR)/events/parts,$(EVENT_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/morphs/objects.stamp,$(BUILD_DIR)/morphs/parts,$(MORPH_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/mp3-spectral/objects.stamp,$(BUILD_DIR)/mp3-spectral/parts,$(MP3_SPECTRAL_OBJS)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/mp3-tables/objects.stamp,$(BUILD_DIR)/mp3-tables/parts,$(MP3_TABLE_OBJS),$(AUDIO_OBJECT_ORDER)))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/audio/objects.stamp,$(BUILD_DIR)/audio/parts,$(filter-out $(MP3_SPECTRAL_OBJS),$(MP3_BANK_OBJS))))
$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/textures/objects.stamp,$(BUILD_DIR)/textures/parts,$(TEXTURE_OBJS)))
# Each model bank packs and fails independently, so its objects do too.
$(foreach bank,$(MODEL_BANKS),$(eval $(call BINARY_OBJECT_RULES,$(BUILD_DIR)/models/bank$(bank)/objects.stamp,$(BUILD_DIR)/models/parts,$(filter $(BUILD_DIR)/assets/models/bank$(bank)/%.o,$(MODEL_OBJS)))))

.PHONY: data-splits-check
data-splits-check:
	python3 scripts/data_boundaries.py

ifeq ($(PROFILE),us)
raw-build: data-splits-check
endif

# Require checked-in bank-17 splits to agree with the loader and sequence descriptors.
.PHONY: audio-boundaries-check
audio-boundaries-check:
	python3 scripts/audio_boundaries.py verify

$(AUDIO_BANK_OBJS): | audio-boundaries-check

$(BUILD_DIR)/assets/%.o: assets/%.bin
	@mkdir -p "$(@D)"
	$(LD) -r -b binary -m elf32btsmip -o $@ $<

clean:
	python3 "$(dir $(firstword $(MAKEFILE_LIST)))scripts/debugger_asset_inputs.py"
	rm -rf build asm assets reference .splache undefined_funcs_auto.txt undefined_syms_auto.txt

diff:
	@test -n "$(SYMBOL)"
	python3 scripts/diff.py "$(PROFILE)" "$(SYMBOL)"

libultra:
	@test -f "$(ULTRALIB_DIR)/Makefile" || { printf '%s\n' 'lib/ultralib is missing; run git submodule update --init --recursive' >&2; exit 1; }
	@if test -d "$(ULTRALIB_BUILD_DIR)" && test ! -f "$(ULTRALIB_MODERN_LD_STAMP)"; then \
		$(MAKE) --no-print-directory -C "$(ULTRALIB_DIR)" VERSION=$(ULTRALIB_VERSION) TARGET=$(ULTRALIB_TARGET) clean; \
	fi
	# The container supplies IDO and binutils; upstream setup downloads unused tools.
	$(MAKE) --no-print-directory -C "$(ULTRALIB_DIR)" COMPILER_DIR=/opt/ido VERSION=$(ULTRALIB_VERSION) TARGET=$(ULTRALIB_TARGET) COMPARE=0 MODERN_LD=1
	@test -f "$(ULTRALIB_MODERN_LD_STAMP)" || touch "$(ULTRALIB_MODERN_LD_STAMP)"

libultrare:
	$(MAKE) --no-print-directory -C lib/libultrare verify

profile-libs:
	@test "$(PROFILE)" = us
	$(MAKE) --no-print-directory libultra ULTRALIB_VERSION=G
	$(MAKE) --no-print-directory -C "$(ULTRALIB_DIR)" COMPILER_DIR=/opt/ido VERSION=G TARGET=libultra_d COMPARE=0 MODERN_LD=1 \
		$(addprefix build/G/libultra_d/src/audio/,$(addsuffix .marker,cents2ratio cspgetstate cspgettempo))
	$(MAKE) --no-print-directory libultrare
	@mkdir -p "$(PROFILE_LIB_DIR_us)"
	@mkdir -p "$(PROFILE_LIB_DIR_us)/libultra-members"
	$(OBJCOPY) --redefine-sym __osLeoInterrupt=__osLeoInterruptPhysical \
		$(ULTRALIB_DIR)/build/G/libultra_rom/src/os/initialize.o \
		"$(PROFILE_LIB_DIR_us)/libultra-members/initialize.o"
	rm -f "$(PROFILE_LIB_G_us)"
	$(AR) crs "$(PROFILE_LIB_G_us)" \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_rom/src/io/,$(addsuffix .o,ai aigetstat aisetfreq contpfs contramread contramwrite contreaddata controller crc epirawdma leodiskinit leointerrupt pfschecker pfsinit pfsisplug piacs pidma pigetcmdq pigetstat pirawdma pirawread si siacs sirawdma sirawread sirawwrite sp spgetstat sprawdma spsetpc spsetstat sptaskyield sptaskyielded vi viblack vigetcurrcontext vigetcurrframebuf vigetnextframebuf visetevent visetmode viswapbuf viswapcontext)) \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_rom/src/libc/,$(addsuffix .o,bcopy bzero ldiv ll string xlitob)) \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_rom/src/gu/,$(addsuffix .o,libm_vals sinf sqrtf)) \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_rom/src/os/,$(addsuffix .o,createmesgqueue destroythread getcount getsr getthreadpri gettime interrupt invaldcache invalicache jammesg maptlb parameters probetlb recvmesg sendmesg setcompare seteventmesg setfpccsr sethwinterrupt setintmask setsr setthreadpri settimer startthread stopthread thread timerintr unmaptlb virtualtophysical writebackdcache writebackdcacheall)) \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_rom/src/vimodes/,$(addsuffix .o,vimodepallan1 vimodempallan1 vimodentsclan1)) \
		"$(PROFILE_LIB_DIR_us)/libultra-members/initialize.o"
	rm -f "$(PROFILE_LIB_GD_us)"
	$(AR) crs "$(PROFILE_LIB_GD_us)" \
		$(addprefix $(ULTRALIB_DIR)/build/G/libultra_d/src/audio/,$(addsuffix .o,cents2ratio cspgetstate cspgettempo))
	@mkdir -p "$(PROFILE_LIB_DIR_us)/libultrare-members"
	python3 scripts/prepare_main_library_object.py \
		lib/libultrare/build/libultrare/audio/n_reverb.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_reverb.o" \
		--delta=-0x70000000 --expected-relocations 8
	python3 scripts/prepare_main_library_object.py \
		lib/libultrare/build/libultrare/audio/n_env.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_env.o" \
		--delta=-0x70000000 --expected-relocations 17
	python3 scripts/prepare_main_library_object.py \
		lib/libultrare/build/libultrare/audio/n_csplayer.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_csplayer.o" \
		--delta=-0x70000000 --expected-relocations 145
	python3 scripts/prepare_main_library_object.py \
		lib/libultrare/build/libultrare/audio/n_sndplayer.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_sndplayer.o" \
		--delta=-0x70000000 --expected-relocations 16
	python3 scripts/prepare_main_library_object.py \
		lib/libultrare/build/libultrare/libc/xprintf.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/xprintf.o" \
		--delta=-0x70000000 --expected-relocations 52
	rm -f "$(PROFILE_LIB_RARE_us)"
	$(AR) crs "$(PROFILE_LIB_RARE_us)" \
		lib/libultrare/build/libultrare/libc/syncprintf.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/xprintf.o" \
		lib/libultrare/build/libultrare/audio/n_synthesizer.o \
		lib/libultrare/build/libultrare/audio/n_drvrNew.o \
		lib/libultrare/build/libultrare/audio/n_mainbus.o \
		lib/libultrare/build/libultrare/audio/n_load.o \
		lib/libultrare/build/libultrare/audio/alsurround.o \
		lib/libultrare/build/libultrare/audio/n_csq.o \
		lib/libultrare/build/libultrare/audio/n_seqplayer.o \
		lib/libultrare/build/libultrare/audio/n_cspctrl.o \
		lib/libultrare/build/libultrare/audio/n_cspsetbank.o \
		lib/libultrare/build/libultrare/audio/heap.o \
		lib/libultrare/build/libultrare/audio/bnkf.o \
		lib/libultrare/build/libultrare/audio/osc.o \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_reverb.o" \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_env.o" \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_csplayer.o" \
		"$(PROFILE_LIB_DIR_us)/libultrare-members/n_sndplayer.o" \
		lib/libultrare/build/libultrare/audio/n_cspchan.o \
		lib/libultrare/build/libultrare/audio/n_cspsetfxmix.o \
		lib/libultrare/build/libultrare/audio/n_cspsetfxparam.o \
		lib/libultrare/build/libultrare/audio/n_cspevent12.o \
		lib/libultrare/build/libultrare/audio/n_auxbus.o \
		lib/libultrare/build/libultrare/audio/n_resample.o \
		lib/libultrare/build/libultrare/audio/n_resample2.o \
		lib/libultrare/build/libultrare/libc/xldtob.o \
		$(addprefix lib/libultrare/build/libultra/os/,$(addsuffix .o,exceptasm_data)) \
		$(addprefix lib/libultrare/build/libultrare/audio/,$(addsuffix .o,n_synaddplayer n_synsetpriority n_cspplay n_cspstop n_synstopvoice n_synfreevoice n_synsetvol n_synsetpitch n_cspsetpan n_cspsetseq n_cspsetvol n_syndelete n_sl n_cspsendmidi n_synallocfx n_synfx n_synfilter11 n_synfilter12 n_synfilter13 n_synsetpan n_synstartvoiceparam n_event n_synallocvoice n_cseqnextdelta))

game-libs:
	$(MAKE) --no-print-directory libultra ULTRALIB_VERSION=G ULTRALIB_TARGET=libultra_rom
	$(MAKE) --no-print-directory libultrare
	$(MAKE) --no-print-directory "$(GAME_LIB)" "$(GAME_RARE_LIB)"

$(GAME_LIB): $(GAME_LIB_OBJECTS) $(GAME_LIB_DATA_OBJECTS) Makefile
	@mkdir -p "$(@D)"
	rm -f "$@"
	$(AR) crs "$@" $(GAME_LIB_OBJECTS) $(GAME_LIB_DATA_OBJECTS)

$(GAME_LIB_DATA_DIR)/controller_data.o: lib/ultralib/build/G/libultra_rom/src/io/controller.o Makefile
	@mkdir -p "$(@D)"
	$(OBJCOPY) -j .data --redefine-sym __osContinitialized=__conker_game_osContinitialized $< $@
	$(OBJCOPY) -S -K __conker_game_osContinitialized -L __conker_game_osContinitialized $@

$(GAME_LIB_DATA_DIR)/siacs_data.o: lib/ultralib/build/G/libultra_rom/src/io/siacs.o Makefile
	@mkdir -p "$(@D)"
	$(OBJCOPY) -j .data --redefine-sym __osSiAccessQueueEnabled=__conker_game_osSiAccessQueueEnabled $< $@
	$(OBJCOPY) -S -K __conker_game_osSiAccessQueueEnabled -L __conker_game_osSiAccessQueueEnabled $@

$(GAME_LIB_DATA_DIR)/libm_vals_rodata.o: lib/ultralib/build/G/libultra_rom/src/gu/libm_vals.o Makefile
	@mkdir -p "$(@D)"
	$(OBJCOPY) -j .rodata --redefine-sym __libm_qnan_f=__conker_game_libm_qnan_f $< $@
	$(OBJCOPY) -S -K __conker_game_libm_qnan_f -L __conker_game_libm_qnan_f $@

$(GAME_RARE_LIB): $(GAME_RARE_OBJECTS) Makefile
	@mkdir -p "$(@D)"
	rm -f "$@"
	$(AR) crs "$@" $(GAME_RARE_OBJECTS)

game-asm: game-asm-prepare
	@printf '%s\n' "$(GAME_REFERENCE_PROFILE) game reference assembly: reference/game/$(GAME_REFERENCE_PROFILE)/asm"

game-asm-prepare:
	rm -rf "reference/game/$(GAME_REFERENCE_PROFILE)" "$(GAME_REFERENCE_BUILD_DIR)"
	python3 scripts/extract_game_code.py "$(GAME_REFERENCE_PROFILE)" --output "$(GAME_REFERENCE_CODE)"
	python3 scripts/prepare_game_reference.py "$(GAME_REFERENCE_PROFILE)"
	@splat split "build/config/game-reference.$(GAME_REFERENCE_PROFILE).yaml" > "$(GAME_REFERENCE_BUILD_DIR)/splat.log" 2>&1 || { cat "$(GAME_REFERENCE_BUILD_DIR)/splat.log"; exit 1; }
	@printf '%s\n' "Game reference split generated; details: $(GAME_REFERENCE_BUILD_DIR)/splat.log"

game-integrated: game-integrated-prepare
	$(MAKE) --no-print-directory game-integrated-raw

game-integrated-refresh:
	rm -f "$(GAME_INTEGRATED_PREPARED)"
	$(MAKE) --no-print-directory game-integrated GAME_PROFILE="$(GAME_PROFILE)" PRUNE_NONMATCHING=1

game-integrated-prepare: $(GAME_INTEGRATED_PREPARED)
	@if ! test -d "reference/game/$(GAME_PROFILE)/asm" || ! test -f "$(GAME_INTEGRATED_CODE)" || ! test -f "$(GAME_INTEGRATED_LD_SCRIPT)"; then \
		rm -f "$(GAME_INTEGRATED_PREPARED)"; \
		$(MAKE) --no-print-directory "$(GAME_INTEGRATED_PREPARED)" GAME_PROFILE="$(GAME_PROFILE)"; \
	fi
	python3 scripts/prepare_nonmatching_asm.py --profile "$(GAME_PROFILE)" $(if $(filter 1,$(PRUNE_NONMATCHING)),--prune-stale,)

$(GAME_INTEGRATED_PREPARED): $(GAME_INTEGRATED_PREPARE_INPUTS)
	rm -rf "asm/game_integrated/$(GAME_PROFILE)" "$(GAME_INTEGRATED_BUILD_DIR)"
	@if ! test -d "reference/game/$(GAME_PROFILE)/asm"; then $(MAKE) --no-print-directory game-asm-prepare GAME_REFERENCE_PROFILE=$(GAME_PROFILE); fi
	python3 scripts/extract_game_code.py "$(GAME_PROFILE)" --output "$(GAME_INTEGRATED_CODE)"
	python3 scripts/prepare_game_integration.py
	@splat split "build/config/game-integrated.us.yaml" > "$(GAME_INTEGRATED_BUILD_DIR)/splat.log" 2>&1 || { cat "$(GAME_INTEGRATED_BUILD_DIR)/splat.log"; exit 1; }
	@printf '%s\n' "Integrated game split generated; details: $(GAME_INTEGRATED_BUILD_DIR)/splat.log"
	@touch "$(GAME_INTEGRATED_PREPARED)"

game-integrated-raw: $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.bin $(GAME_INTEGRATED_DATA)
	python3 scripts/verify_game_rodata.py "$(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.elf"
	@python3 scripts/game_defined_globals.py --verify $(GAME_INTEGRATED_C_OBJS) --references $(GAME_INTEGRATED_ASM_OBJS)
	@cmp -s "$(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.bin" "$(GAME_INTEGRATED_CODE)" || { \
		printf '%s\n' "integrated game mismatch: $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.bin" >&2; exit 1; \
	}
	@printf '%s\n' "$(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.bin: OK"

$(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.bin: $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.elf
	$(OBJCOPY) -O binary $< $@

# The GAME data image is link output: reviewed placements become allocated
# sections, unowned ranges become gap sections of preserved bytes, and objcopy
# writes the image in address order. link_game_data.py verifies it against the
# ROM and writes the manifest recording each range's provenance.
$(GAME_DATA_LINK_DIR)/layout.json: $(GAME_LIB_SYMBOLS) $(GAME_RODATA_SCRIPT) scripts/game_data_link.py \
		scripts/link_game_data.py scripts/data_boundaries.py scripts/rom_span.py
	python3 scripts/game_data_link.py --output-dir $(GAME_DATA_LINK_DIR)

$(GAME_DATA_LINK_ELF): $(GAME_DATA_LINK_DIR)/layout.json $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.ld $(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS) $(GAME_DEFINED_GLOBALS_SCRIPT) $(GAME_INTEGRATED_ASM_OBJS) $(GAME_INTEGRATED_C_OBJS) $(GAME_LIB) $(GAME_RARE_LIB)
	$(LD) -m elf32btsmip -T $(GAME_DATA_LINK_DIR)/sdk.ld -T $(GAME_DATA_LINK_DIR)/rodata.ld -T $(GAME_DATA_LINK_DIR)/gaps.ld -T $(GAME_DEFINED_GLOBALS_SCRIPT) -T $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.ld -T $(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS) -o $@ $(GAME_INTEGRATED_ASM_OBJS) $(GAME_INTEGRATED_C_OBJS) --whole-archive $(GAME_LIB) $(GAME_RARE_LIB) --no-whole-archive

$(GAME_INTEGRATED_DATA): $(GAME_DATA_LINK_ELF) scripts/link_game_data.py scripts/data_boundaries.py \
		scripts/elf_sections.py scripts/rom_span.py scripts/list_integrated_sources.py
	$(OBJCOPY) -O binary @$(GAME_DATA_LINK_DIR)/sections.args $< $@.linked
	python3 scripts/link_game_data.py $< --image $@.linked --output $@ --manifest $(GAME_INTEGRATED_DATA_MANIFEST)

.PHONY: game-data-link
game-data-link: $(GAME_INTEGRATED_DATA)

# The maintained assembly keeps its address labels when config/symbols names them.
$(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS): $(GAME_INTEGRATED_ASM_SRCS) $(GAME_INTEGRATED_C_SRCS) config/symbols/game-us.txt scripts/create_bootstrap_symbols.py
	python3 scripts/create_bootstrap_symbols.py --output $@ --symbols config/symbols/game-us.txt asm/game_integrated/$(GAME_PROFILE) $(GAME_INTEGRATED_C_SRCS) $(GAME_MAINTAINED_ASM:%=src/game/%.s)

$(GAME_DEFINED_GLOBALS_SCRIPT): $(GAME_DEFINED_GLOBALS) scripts/game_defined_globals.py
	python3 scripts/game_defined_globals.py --linker-script $@

$(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.elf: $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.ld $(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS) $(GAME_INTEGRATED_ASM_OBJS) $(GAME_INTEGRATED_C_OBJS) $(GAME_LIB) $(GAME_RARE_LIB) $(GAME_LIB_SYMBOLS) $(GAME_RODATA_SCRIPT) $(GAME_DEFINED_GLOBALS_SCRIPT)
	$(LD) -m elf32btsmip -T $(GAME_LIB_SYMBOLS) -T $(GAME_RODATA_SCRIPT) -T $(GAME_DEFINED_GLOBALS_SCRIPT) -T $(GAME_INTEGRATED_BUILD_DIR)/conker.game.us.integrated.ld -T $(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS) -o $@ $(GAME_INTEGRATED_ASM_OBJS) $(GAME_INTEGRATED_C_OBJS) --whole-archive $(GAME_LIB) $(GAME_RARE_LIB) --no-whole-archive

# Maintained assembly source for reviewed original-assembly units of the GAME.
# The unit's map entry and object name are unchanged; only this object is
# assembled from src/game/<unit>.s instead of compiled from the C scaffold.
GAME_MAINTAINED_ASM := rendering/sky_visible_points rendering/visibility_row_index collision/collision_surfaces rendering/visibility_triangle_filter rendering/shadow_receivers rendering/view_box_and_visibility rendering/upright_sprite_draw rendering/vertex_waves system/memory_fill_bytes math/matrix_to_fixed math/matrix_points_and_multiply math/matrix_identity_fixed math/matrix_identity math/matrix_scale_fixed math/matrix_translate_fixed math/matrix_translate math/matrix_rotate_fixed math/matrix_rotate animation/animation_joint_matrices collision/collision_box_face_outcode collision/collision_box_and_triangle_tests collision/actor_triangle_push_and_ledge collision/collision_raycast system/game_raise_syscall math/math_sin_cos math/vector_cross math/vector_dot_and_magnitude math/approximate_distance math/random_and_approximate_length events/event_script_interpreter effects/screen/grayscale_from_green
GAME_MAINTAINED_ASM_OBJS := $(patsubst %,$(GAME_INTEGRATED_BUILD_DIR)/src/game/%.o,$(GAME_MAINTAINED_ASM))
$(GAME_INTEGRATED_BOOTSTRAP_SYMBOLS): $(GAME_MAINTAINED_ASM:%=src/game/%.s)
$(GAME_MAINTAINED_ASM_OBJS): $(GAME_INTEGRATED_BUILD_DIR)/src/game/%.o: src/game/%.s include/macro.inc Makefile
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

$(GAME_INTEGRATED_BUILD_DIR)/src/%.o: src/%.c
	@mkdir -p "$(@D)"
	python3 scripts/compile_c.py --profile $(GAME_PROFILE) --output $@ $<
	$(if $(filter $(GAME_SPLIT_RODATA_OBJS),$(notdir $@)),python3 scripts/split_game_rodata.py $@)
	$(if $(filter $(GAME_TRIM_RODATA_OBJS),$(notdir $@)),python3 scripts/trim_game_rodata.py $@)
	$(if $(filter $(GAME_DEFINED_GLOBAL_OBJS),$(notdir $@)),python3 scripts/game_defined_globals.py $@)

$(filter $(addprefix %/,$(GAME_SPLIT_RODATA_OBJS)),$(GAME_INTEGRATED_C_OBJS)): scripts/split_game_rodata.py
$(filter $(addprefix %/,$(GAME_TRIM_RODATA_OBJS)),$(GAME_INTEGRATED_C_OBJS)): scripts/trim_game_rodata.py $(GAME_RODATA_SCRIPT)
$(filter $(addprefix %/,$(GAME_DEFINED_GLOBAL_OBJS)),$(GAME_INTEGRATED_C_OBJS)): scripts/game_defined_globals.py $(GAME_DEFINED_GLOBALS)

$(GAME_INTEGRATED_NORMALIZED_ASM_DIR)/%.s: asm/%.s scripts/normalize_asm.py
	python3 scripts/normalize_asm.py $< $@

$(GAME_INTEGRATED_BUILD_DIR)/asm/%.o: $(GAME_INTEGRATED_NORMALIZED_ASM_DIR)/%.s
	@mkdir -p "$(@D)"
	$(AS) $(ASFLAGS) -o $@ $<

-include $(C_OBJS:.o=.asmproc.d) $(GAME_INTEGRATED_C_OBJS:.o=.asmproc.d)

# C objects also depend on the headers their sources include. IDO cannot list
# them, so scripts/c_dependencies.py reads the #include lines. One generated
# makefile per build directory holds the rules; Make remakes it when a source
# or a listed header changes, or when the set of sources differs from the one
# it records, and then reads the new list. A scanner that fails stops the
# build (`include`, not `-include`). The GAME list is read only by the goals
# that compile GAME objects; the sources of maintained assembly are scaffolds
# that no object is compiled from.
C_HEADER_DEPS := $(if $(strip $(C_SRCS)),$(BUILD_DIR)/c-headers.d)
GAME_C_HEADER_GOALS := $(filter-out $(GAME_INTEGRATED_PREPARED),$(filter game-integrated-raw game-data-link build/game-integrated/%,$(MAKECMDGOALS)))
GAME_C_HEADER_DEPS := $(if $(GAME_C_HEADER_GOALS),$(GAME_INTEGRATED_BUILD_DIR)/c-headers.d)
GAME_C_HEADER_SRCS := $(filter-out $(patsubst %,src/game/%.c,$(GAME_MAINTAINED_ASM)),$(GAME_INTEGRATED_C_SRCS))
C_HEADER_EXTRA := $(if $(wildcard src/header.c),--object src/header.c $(BUILD_DIR)/asm/$(PROFILE)/header.o)

$(BUILD_DIR)/c-headers.d: $(C_SRCS) $(wildcard src/header.c) scripts/c_dependencies.py
	python3 scripts/c_dependencies.py --output $@ --object-dir $(BUILD_DIR) --variable C_HEADER_SOURCES $(C_HEADER_EXTRA) $(C_SRCS)

$(GAME_INTEGRATED_BUILD_DIR)/c-headers.d: $(GAME_C_HEADER_SRCS) scripts/c_dependencies.py
	python3 scripts/c_dependencies.py --output $@ --object-dir $(GAME_INTEGRATED_BUILD_DIR) --variable GAME_C_HEADER_SOURCES $(GAME_C_HEADER_SRCS)

.PHONY: c-header-sources-changed
ifneq ($(C_HEADER_DEPS),)
include $(C_HEADER_DEPS)
ifneq ($(sort $(C_SRCS) $(wildcard src/header.c)),$(sort $(C_HEADER_SOURCES)))
$(BUILD_DIR)/c-headers.d: c-header-sources-changed
endif
endif
ifneq ($(GAME_C_HEADER_DEPS),)
include $(GAME_C_HEADER_DEPS)
ifneq ($(sort $(GAME_C_HEADER_SRCS)),$(sort $(GAME_C_HEADER_SOURCES)))
$(GAME_INTEGRATED_BUILD_DIR)/c-headers.d: c-header-sources-changed
endif
endif

# RSP source is assembled independently of the R4300 compiler. Verification is
# mandatory before the archive is replaced, including on an incremental build.
.PHONY: rsp
rsp:
	python3 scripts/build_rsp.py

RSP_GFX_INCLUDES := $(addprefix src/rsp/gfx/,clip.inc vertices.inc tri4.inc triangle.inc task.inc lighting.inc)
$(PROFILE_LIB_RSP_us): $(wildcard src/rsp/*.s) $(RSP_GFX_INCLUDES) scripts/build_rsp.py config/rsp/us.json toolchain/tools.lock.json
	python3 scripts/build_rsp.py

# Splat emits dependencies for the generated GLOBAL_ASM bodies in C scaffolds.
-include $(C_OBJS:.o=.asmproc.d)
