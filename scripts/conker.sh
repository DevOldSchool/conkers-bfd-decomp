#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail

repo_root="$(CDPATH= cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
state_tool="$repo_root/scripts/project_state.py"
toolchain_lock="$repo_root/toolchain/tools.lock.json"
locked_image="$(python3 -c 'import json, sys; lock = json.load(open(sys.argv[1], encoding="utf-8")); image = lock["container_image"]; print(f"{image['"'"'repository'"'"']}@{image['"'"'digest'"'"']}")' "$toolchain_lock")"
image_name="${CONKER_IMAGE:-$locked_image}"
# Run the image natively on ARM hosts (Apple Silicon, ARM Linux, Windows on
# ARM); both architectures build identical ROMs. CONKER_PLATFORM overrides.
case "$(uname -m)" in
    arm64|aarch64) default_platform=linux/arm64 ;;
    *) default_platform=linux/amd64 ;;
esac
conker_platform="${CONKER_PLATFORM:-$default_platform}"
case "$conker_platform" in
    linux/amd64|linux/arm64) ;;
    *) printf 'error: CONKER_PLATFORM must be linux/amd64 or linux/arm64\n' >&2; exit 2 ;;
esac
# A local build stands in for the locked image only while that lock is current.
locked_digest="${locked_image##*sha256:}"
local_image_name="conkers-bfd-decomp-toolchain:local-${conker_platform#linux/}-${locked_digest:0:12}"
workspace_id="$(python3 -c 'import hashlib, sys; print(hashlib.sha256(sys.argv[1].encode()).hexdigest()[:12])' "$repo_root")"
warm_container_name="conker-toolchain-$workspace_id$([[ "$conker_platform" == linux/amd64 ]] || printf -- '-%s' "${conker_platform#linux/}")"
warm_container_schema="2"
mips_to_c_revision="$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1], encoding="utf-8"))["tools"]["mips_to_c"]["revision"])' "$toolchain_lock")"
host_mips_to_c="$repo_root/build/host-tools/mips_to_c-$mips_to_c_revision"

container_run_args=(
    --platform "$conker_platform"
    --network none
    --read-only
    --cap-drop ALL
    --security-opt no-new-privileges
    --pids-limit 512
    --user "$(id -u):$(id -g)"
    --tmpfs /tmp:rw,nosuid,nodev,size=1g
)

die() {
    printf 'error: %s\n' "$*" >&2
    exit 1
}

[[ "$mips_to_c_revision" =~ ^[0-9a-f]{40}$ ]] || die "invalid pinned mips_to_c revision"

usage() {
    cat <<'EOF'
Usage: ./conker <command> [options]

Getting started
  host-setup                     Install pinned host dependencies in build/host-python:
                                 PyYAML for host helpers, the rest for host-mode tests.
  host-check                     Check host Python package pins and imports.
  test [--host] [--matching] [unittest options]
                                 Run the Python test suite in the toolchain container;
                                 --host or CONKER_TEST_RUNNER=host runs it on the host.
                                 --matching runs only the matching-relevant modules.
  test-selection [classify|modules --explain]
                                 Show how verify-batch classifies this checkout's changes
                                 and which test modules a C-only batch runs.
  doctor                         Check Docker and local prerequisites.
  toolchain-inputs-check [--quiet]
                                 Exit 0 when toolchain/tools.lock.json records the published
                                 image as built from this checkout's toolchain inputs, 1 when
                                 they changed (post-merge CI then rebuilds instead of pulling).
  rom-info <path>                Print a ROM's SHA-1 and file size.
  setup --us <path> [--eu <path>]
                                 Validate the active US ROM; EU/PAL is optional future setup.
  progress [show|render] [--inventory-only]
                                 Read local US objdiff progress and inventory; never build.
  progress check                Validate inventory/rendering without build snapshots.
  progress match <work-item-id>
                                 Verify and record a zero-difference function match.
  progress integrate <work-item-id>
                                 Verify and record a byte-identical source-unit integration.
  progress integrate --all-reviewed
                                 Integrate or finalize eligible reviewed units with one build per image.
  normalize-source-headers       Move reviewed source-unit comments below includes.
  normalize-done-sources         Move completed sources into src/done/<overlay>/.
  relocate-evidence --map <json> [--apply]
                                 Preview or apply evidence moves and update tracked references.
  next [--one [--details]]       List functions ready to claim; optionally show one with local context.
  next --ready                   Select one function, prewarm Docker, and include its m2c starter.
    [--function ID]              With --ready or --one, select one known eligible item; no fallback.
    [--exclude-source PATH]      With --ready or --one, skip exact source paths (repeatable).
  siblings <work-item-id> [--level 0|1|2] [--limit N]
                                 Show matched twins whose normalised US reference assembly is
                                 identical (0: symbols/labels, 1: +registers, 2: +immediates).
  siblings --all-deferred [--unmatched] [--level 0|1|2] [--limit N]
                                 Queue every raw/deferred item with a matched twin (read-only).
  data-owners [--status S] [--matched] [--json]
                                 List GAME units whose .data extent the reference code fixes
                                 (ready, placed, start-/end-ambiguous, shared, split; read-only).
  historical-benchmark plan|report  Allocate blinded pairs or check a timed US run.
  typed-starter ID INPUT         Prepare a typed C draft or check byte strides and storage.
  ido-lab [--json]               Verify paired compiler idioms under the US flags.
  uopt-listing build | verify [PATH...] | show <id|file.c> [--function NAME] [--variant FILE]
               [--name M-8=s]... [--section itab|ranges|units|order]... [--json]
                                 Explain uopt register allocation from its own listings: build
                                 a listing-only uopt (never used by the build), then print the
                                 expression table, live-range priorities and colouring order.
  ugen-trace build | verify [PATH...] | show <id|file.c> [--function NAME] [--variant FILE]
             | nodes <id|file.c> [--variant FILE]
                                 Explain ugen's scratch registers: build a traced ugen (never
                                 used by the build), then print per instruction the temporaries,
                                 free lists and load/store cache, and per-function node counts.
  matching-history reject-probe ID SHA256 --reason TEXT | restore-probe ID SHA256
  matching-history <command>     Show, annotate, export, import or recover local matching evidence.
  matching-history recover --from PATH [--task NAME]... [--revision REF] [--function ID]
  rodata-plan <work-item-id> [--variant FILE | --object FILE]
                                 Compare GAME candidate pools and switch entries with the US ROM.
  matching-context <id>          Retrieve bounded contract/storage matching hypotheses.
  matching-callers <callee>...   List possible matched direct callers needing review.
  blockers [--limit N] [--json]  Rank saved declaration and placeholder blockers (read-only).
  declaration-conflicts [--out DIR] [--limit N] [--json]
                                 Report symbols declared differently across compiled C files
                                 (read-only; writes build/reports/declaration-conflicts.*).
  struct-layouts [--out DIR] [--min-copies N] [--limit N] [--json]
                                 Cluster recurring struct layouts across game C and include/
                                 (read-only; writes build/reports/struct-layouts.*).
  type-audit [path...] [--all] [--out DIR] [--json] [--verbose] [--write-variants DIR]
                                 Compare declared field/global signedness, prototypes and externs
                                 with the US reference loads and callee definitions, per unit with
                                 unmatched functions (read-only; writes build/reports/type-audit.*).
  rules [--findings | --advisory] [--pending] [--strict-padding] [--fail-on-pending]
        [--max-lines N] [path...]
                                 Grade matched C against the code-rule profile (docs/code-rules.md):
                                 matched under the rules vs MATCH-PENDING (read-only).
  hoist-externs [--apply]        Move unit-local extern globals that every unit declares
                                 alike into include/globals.h (R2); reports without --apply.
  unify-externs [--apply] [--choices N]
                                 Give type-conflicting extern globals one declaration where
                                 every retyped unit compiles to identical object code.
  r4-convert [path|function...] [--apply] [--no-compile] [--json] [--verbose]
             [--skip FUNCTION] [--include-type TYPE] [--jobs N] [--no-cache]
                                 Turn fixed-offset accesses into members of the shared structures
                                 (R4). Reports what passes the byte and warning gate and why the
                                 rest stays; only --apply edits src/ and include/. Needs host clang.
  automate [--limit N | --all | --function ID] [--max-attempts N] [--rewrite-budget N]
           [--exhaustive] [--stack-shapes] (opt-in storage-shape pilot)
           [--defer-best] [--skip-final-build] [--report PATH] [--restart] [--verbose] [--model-tokens N]
           [--analyze]
                                 Process raw and deferred ASM-to-C candidates. --function runs one
                                 eligible work item; --all considers the complete active US inventory
                                 with compact output. --analyze performs a non-mutating preflight.
  defer <work-item-id> --reason <text>
                                 Measure and record its score, preserve its C candidate,
                                 restore GLOBAL_ASM, and skip selection.
  block-raw <work-item-id> --reason <text>
                                 Skip a raw item that cannot enter the C candidate loop;
                                 retain its GLOBAL_ASM and record the blocker.
  unblock-raw <work-item-id>     Return a blocked raw item to manual selection.
  verify-original-asm <id> [--check | --reason <text> --evidence-reference <path>]
                                 Verify retained handwritten ASM against the full US ROM span;
                                 classify separately from C matches. --check revalidates it.
  verify-original-asm <id>... --refresh
                                 Re-verify regenerated text for one or more classified items.
  resume <work-item-id>          Restore its C candidate and return it to automatic selection.
  reopen-match <work-item-id> --reason <text>
                                 Preserve an invalidated match and restore its GLOBAL_ASM safely.
  diagnose-diff <work-item-id>   Classify a live or deferred candidate's focused differences.
  permute <work-item-id> [--budget N] [--exhaustive] [--stack-shapes]
                                 Search safe declaration/lifetime and expression-form variants.
  permute <work-item-id> --randomized [--seconds N] [--seed S] [--natural] [--variant FILE]
                                 Drive the pinned decomp-permuter instead; improvements are
                                 rescored with the project differ and applied through finish.
                                 --natural drops the passes the code rules reject; --variant
                                 searches a saved probe variant and never applies a result.
  probe <work-item-id> [<variant.c>...] [--record] [--layout | [--diff [--context N]] [--unit] [--asm] [--explain] [--compare BASE.c]]
                                 Score function variants in one pass without editing source;
                                 --record retains probe history; --hypothesis TEXT and --expected TEXT
                                 also enable recording and document the batch.
                                 --compare BASE.c contrasts each trial with an unrecorded baseline.
                                 --explain traces stack, register and scheduling differences.
                                 --layout prints frame size and named-local stack offsets,
                                 plus a local-area word account when the frames differ.
                                 --diff prints the best variant's instruction diff against the
                                 reference with a register map; --unit reports what each variant
                                 changes besides the target (other functions, .rodata/.data/.bss);
                                 --asm prints the compiler's own assembly (cc -S) per source line.
  sweep <unchanged|literals|literals-inline> [--max-score N] [--source PATH]... [--function ID]...
        [--reason REGEX] [--batched | --probe-baseline] [--output PATH]
                                 Rescore every deferred candidate under one transform in one
                                 process without editing source; scores equal probe's. --batched
                                 compiles one unit per source as a screen (zeros rechecked).
                                 TSV (zeros first) on stdout and in build/us/sweep/<transform>.tsv.
  finish [--profile us] <work-item-id>
                                 Record CURRENT (0), then check progress and whitespace.
  verify-batch [--incremental] [--host-tests] [--full-tests] <work-item-id> [<work-item-id>...]
                                 Run end-of-batch gates; incremental is for local iteration only.
                                 --host-tests (or CONKER_TEST_RUNNER=host) runs tests on the host.
                                 C-only batches run the matching test subset; --full-tests
                                 (or a tooling/asset/build-input change) runs the full suite.
  stop                           Stop and remove this checkout's warm toolchain container.

After the raw base split map is available
  prepare [--profile us] [--assets] [--refresh] [--jobs N]
                                 Cache generated sources; --refresh forces a new split.
  build [--profile us|--all] [--assets] [--refresh] [--jobs N]
                                 Default: C with original ROM assets. --assets rebuilds assets.
                                 Timings: build/timings/*.jsonl. Jobs default to 4 (CONKER_JOBS).
                                 CONKER_JOBS also controls batch, integration and objdiff workers.
  diff [--profile us] <work-item-id>
  diff --record [--profile us] <work-item-id>
                                 Show a focused diff and record it immediately when CURRENT (0).
  diff --watch [--profile us] <work-item-id>
                                 Keep an auto-rebuilding focused diff open while editing.
  objdiff install               Install the checksum-pinned host objdiff CLI.
  objdiff compare <id> [<id>...] Compare US candidates with objdiff and asm-differ.
  objdiff data-audit             Audit US loaded data boundaries; no build or progress credit.
  objdiff report [--fresh]      Build/validate the US code/data/asset report (ROM/toolchain needed).
                                 --fresh re-encodes every asset instead of reusing build receipts.
  objdiff view <id>             Open an interactive objdiff after preparing both objects.
  first-diff [--profile us] [--assets]
                                 Report the first difference in a rebuilt ROM.
  mupen [mupen64plus-options]    Run the pinned headless Mupen64Plus debugger on the US ROM.
  mupen-trace --spec <path> --output <build-path> [options]
                                 Record versioned model draw-state evidence from debugger stops.
  asset-read-watch --output <build-path> [options]
                                 Watch run-time CPU reads of uncredited asset storage.
  m2c [--profile us] <work-item-id>
                                 Generate a starter; CONKER_MIPS_TO_C may select a local m2c.py.
  m2c-context [--profile us] <source.c>
                                 Inspect context recovered with the pinned IDO preprocessor.
                                 Generate a C starter; auto-detects main versus game overlay.
  game-asm [--profile us]        Export decompressed game-code reference assembly.
  game-index                     List reviewable US game-function proposals.
  register-game --id <id> --us <symbol> --source <path>
                                 Register one US game-overlay function for matching work.
  register-main --id <id> --us <symbol> --source <path>
                                 Register one US main-executable function for matching work.
  register-debugger --id <id> --us <symbol> --source <path>
                                 Register one US debugger function for matching work.
  record-region-size <id> --profile <region> --size <bytes>
                                 Preserve a reviewed legacy function span as function metadata.
  split-game-function --parent <id> --id <id> --us <symbol>
                                 Register an interior US game symbol as its own function and shorten its parent span.
  correct-game-span <id>         Shorten a US game span that overlaps the next member of its source unit.
  register-source-unit [--overlay main|game|debugger] --source <path> (--function <id>...|--register-members) --us-start <offset>
                       [--replace-unreviewed-source <path>]
      --us-end <offset> --evidence-kind <kind> --evidence-reference <reference>
                                 Register a separately reviewed source/object boundary.
  withdraw-source-unit --source <path>
                                 Withdraw a raw game boundary while retaining function work.
  split-source-unit --source <path> --new-source <path> --us-split <offset>
      [--completed-evidence <docs/evidence/...md> [--rodata-start <address>]]
                                 Split a reviewed raw-ASM unit at a proven original object boundary.
                                 With --completed-evidence, split a completed GAME C unit: recorded
                                 only if each half, compiled alone, equals the ROM as a whole object.
  merge-source-units --source <first> --merge-source <next> [--merge-source <next>...]
      --evidence-reference <docs/evidence/...md>
                                 Merge adjacent reviewed units proven to be one original object.
  retire-library-units --evidence-reference <path> [--source <path>...]
                                 Remove untouched raw-ASM units after exact archive mapping.
      --source <path> --preserved-source <library-path>
                                 Retire matched Rare work only after verifying an identical library source copy.
  game-m2c [--profile us] <work-item-id>
                                 Compatibility alias for the auto-detecting m2c command.
  game-diff [--profile us] <work-item-id>
                                 Compatibility alias for the auto-detecting diff command.
  game-build [--profile us] [--refresh]
                                 Incrementally build and byte-verify game units; --refresh rebuilds the cache.
  rzip-extract [--profile us|debug|ects] [--rom <path>] [--output <dir>]
                                 Separate game code/data and indexed asset files.
  rzip-pack --profile us --input <packed-assets> [--output <rom>] [--force]
                                 Rebuild the fixed US flat RZIP region into a ROM.
  font-assets <extract|pack|build|preview|verify> [options]
                                 Extract, rebuild, preview, or byte-verify the RLE font table.
  sprite-assets <build|recover>
      Reconstruct reviewed sprite PNG ranges or recover their editable inputs.
  direct-models <build|recover> [--part ID]
      Rebuild reviewed direct-model ranges and alignment or recover their inputs.
  duplicate-models <build|recover>
      Rebuild the reviewed bank-04 duplicate-normal bundle or recover its inputs.
  unreferenced-normal-models <build|recover --entry N>
      Rebuild bank-04 entries 5, 8, 32 and 37 (all-zero normal tables) or recover one entry's inputs.
  animation-clips <build|recover> [--part ID]
      Rebuild reviewed clip ranges within partial animation objects or recover inputs.
  scene-fields <build|recover>
                     Rebuild reviewed model, group, spawn, view and sprite fields.
  scene-volumes <build|recover>
      Reconstruct reviewed scene trigger volumes and collision spheres.
  animation-bank <build|recover> [--bank 0A]
    Rebuild the native-format animation bundles in bank 0A.
  animation-control <build|recover --bank 0F>
    Rebuild reviewed animation routes, events and behavior programs.
  asset-directories <build|recover --part ID>
    Rebuild reviewed outer and inner asset directories from typed records.
  route-assets <build|recover> [--bank 10|19]
      Rebuild reviewed actor paths and navigation graphs or recover their inputs.
  visibility-assets <build|recover>
      Rebuild reviewed visibility codes and node sets or recover their inputs.
  script-assets <build|recover>
    Rebuild native script tracks, bindings, commands and text.
  event-assets <build|recover>
                                 Rebuild the complete US event bank from typed instructions and strings.
  mp3-assets <build-spectral|recover-spectral|recover-metadata|recover-metadata-padding|recover-cues|recover-stuffing|recover-layout|build-tables|recover-tables|extract|pack|build-bank|verify|cue-extract|cue-verify> [options]
                                 Extract or verify US MP3 streams, tables, and embedded cues.
  audio-assets <build-adpcm|recover-adpcm|build-sound-bank|recover-sound-bank|build-sequences|recover-sequence|build-layout|recover-layout|survey|extract|preview|sample-preview|soundtrack-preview|verify> [options]
                                 Survey, extract, preview, or byte-verify US non-MP3 audio assets.
  texture-assets <extract|pack|build|verify|survey> [options]
                                 Survey, extract, rebuild, or verify proven US textures.
  model-assets <build-morphs|recover-morphs|build|recover|appearance|event-activation|alpha-frontier|batch|embedded-geometry|survey|extract|preview|atlas|activity|compose|materials|collision|coverage|scene-consumers|scene-assemblies|verify|validate|inspect|submitted|discover-submitted> [options]
                                 Export model banks or run cached ROM, glTF, Blender and image checks.
  hud-assets <survey|extract|preview|verify> [options]
                                 Extract, preview, or verify US HUD/menu metadata and sprites.
  asset-correlate [--base us] [--compare debug|ects] [--output <path>] [--force]
                                 Correlate manifest-only asset fingerprints across profiles.
  beta-index [--refresh]         Correlate beta functions/source paths with retail US.
  library-audit [--json]        Scan raw US main ranges for complete I-L libultra sections.
  libultra [--version G|I|J|K|L]
                                 Build a pinned 2.0 libultra ROM archive (default: L).
  rsp                          Assemble and byte-verify the configured US RSP payloads.
  libultrare                    Build and verify the pinned Rare-modified archive.

All build commands run inside the pinned Docker environment, natively on
amd64 and arm64 hosts (CONKER_PLATFORM=linux/amd64|linux/arm64 overrides).
US is the default profile; pass --profile explicitly only to override it.
EOF
}

require_docker() {
    if ! command -v docker >/dev/null 2>&1; then
        printf '%s\n' 'error: Docker is required. Install Docker Desktop or Docker Engine, then rerun ./conker doctor.' >&2
        return 1
    fi
}

require_docker_access() {
    require_docker || return 1
    if ! docker info --format '{{.ServerVersion}}' >/dev/null 2>&1; then
        printf '%s\n' 'error: Docker is installed, but this process cannot access the Docker daemon. Start Docker or grant Docker socket permission, then rerun the command.' >&2
        return 1
    fi
}

image_is_healthy() {
    docker run --rm "${container_run_args[@]}" \
        --mount "type=bind,source=$repo_root/tests/fixtures/ido_smoke.c,target=/tmp/ido-smoke.c,readonly" \
        "$image_name" sh -c \
        'test -x /opt/ido/cc && test -f /opt/tools/asm-processor/build.py && test -x /usr/local/bin/conker-mupen64plus && test -f /opt/mupen64plus/lib/libmupen64plus.so.2 && test -f /opt/mupen64plus/lib/mupen64plus/mupen64plus-rsp-hle.so && command -v wget >/dev/null && command -v less >/dev/null && /usr/local/bin/conker-mupen64plus --help 2>&1 | grep -q "Console User-Interface Version 2.6.0" && /opt/ido/cc -c -32 -G 0 -non_shared -O2 -mips2 -o /tmp/ido-smoke.o /tmp/ido-smoke.c && test -s /tmp/ido-smoke.o' \
        >/dev/null 2>&1
}

watch_image_is_compatible() {
    [[ "$(docker image inspect --format '{{ index .Config.Labels "org.devoldschool.conker.diff-watch" }}' "$image_name" 2>/dev/null)" == "1" ]]
}

image_has_platform() {
    local platform
    if platform="$(docker image inspect --format '{{.Os}}/{{.Architecture}}' "$1" 2>/dev/null)"; then
        [[ "$platform" == "$conker_platform" ]]
        return
    fi
    # Docker-compatible adapters installed before platform reporting (such as
    # an older cloud runtime) serve only amd64; accept an image they hold.
    [[ "$conker_platform" == linux/amd64 ]] && docker image inspect "$1" >/dev/null 2>&1
}

ensure_cpu_image() {
    require_docker || return 1
    if image_has_platform "$image_name"; then
        return
    fi
    # The locked digest may not publish this platform; reuse this checkout's
    # local build of it instead of pulling and rebuilding on every command.
    if [[ "$image_name" == "$locked_image" ]] && image_has_platform "$local_image_name"; then
        image_name="$local_image_name"
        return
    fi
    require_docker_access || return 1
    printf 'Fetching the published toolchain image (%s)...\n' "$image_name"
    if ! docker pull --platform "$conker_platform" "$image_name"; then
        printf 'Published image unavailable; building it locally...\n'
        docker build --platform "$conker_platform" --tag "$local_image_name" "$repo_root"
        image_name="$local_image_name"
    fi
    if ! image_is_healthy; then
        printf 'Toolchain image is missing a required pinned dependency; rebuilding it locally...\n'
        docker build --platform "$conker_platform" --tag "$local_image_name" "$repo_root"
        image_name="$local_image_name"
        image_is_healthy || die "toolchain image failed the IDO compilation smoke test"
    fi
}

ensure_image() {
    if [[ "${rsp_image_ready:-0}" == 1 ]]; then return; fi
    ensure_cpu_image || return 1
    local armips_revision
    local rsp_image
    local rsp_key
    armips_revision="$(python3 -c 'import json, sys; print(json.load(open(sys.argv[1]))["tools"]["armips"]["revision"])' "$toolchain_lock")"
    [[ "$armips_revision" =~ ^[0-9a-f]{40}$ ]] || die "invalid pinned armips revision"
    rsp_key="$(python3 -c 'import hashlib, pathlib, sys; print(hashlib.sha256(pathlib.Path(sys.argv[1]).read_bytes() + sys.argv[2].encode() + sys.argv[3].encode()).hexdigest()[:16])' "$repo_root/toolchain/rsp.Dockerfile" "$(docker image inspect --format '{{.Id}}' "$image_name")" "$armips_revision")"
    rsp_image="conkers-bfd-rsp:$rsp_key"
    if ! docker image inspect "$rsp_image" >/dev/null 2>&1; then
        docker build --platform "$conker_platform" --tag "$rsp_image" \
            --build-arg "BASE_IMAGE=$image_name" --build-arg "ARMIPS_REV=$armips_revision" \
            -f "$repo_root/toolchain/rsp.Dockerfile" "$repo_root/toolchain"
    fi
    image_name="$rsp_image"
    rsp_image_ready=1
}

image_has_mupen_software_renderer() {
    docker run --rm --platform "$conker_platform" --network none --entrypoint /bin/sh "$image_name" -c \
        'test -f /opt/mupen64plus/lib/mupen64plus/mupen64plus-rsp-cxd4-sse2.so && test -f /opt/mupen64plus/lib/mupen64plus/mupen64plus-video-angrylion-plus.so && command -v xvfb-run >/dev/null'
}

ensure_mupen_image() {
    ensure_image
    if image_is_healthy; then
        return
    fi
    if docker image inspect "$local_image_name" >/dev/null 2>&1; then
        image_name="$local_image_name"
        rsp_image_ready=0
        ensure_image
        if image_is_healthy; then
            return
        fi
    fi
    printf 'Toolchain image predates pinned Mupen tracing; rebuilding it locally...\n'
    docker build --platform "$conker_platform" --tag "$local_image_name" "$repo_root"
    image_name="$local_image_name"
    rsp_image_ready=0
    ensure_image
    image_is_healthy || die "toolchain image failed the Mupen debugger smoke test"
}

ensure_mupen_software_image() {
    local software_base_image="$image_name"
    local software_key
    software_key="$(python3 -c 'import hashlib, pathlib, sys; print(hashlib.sha256(pathlib.Path(sys.argv[1]).read_bytes() + sys.argv[2].encode()).hexdigest()[:16])' "$repo_root/toolchain/Dockerfile.mupen-software" "$(docker image inspect --format '{{.Id}}' "$software_base_image")")"
    local software_image_name="conkers-bfd-mupen-software:$software_key"
    if docker image inspect "$software_image_name" >/dev/null 2>&1; then
        image_name="$software_image_name"
        if image_has_mupen_software_renderer; then
            return
        fi
    fi
    printf 'Building the optional software graphics tracing image...\n'
    docker build --platform "$conker_platform" --file toolchain/Dockerfile.mupen-software \
        --build-arg "CONKER_BASE_IMAGE=$software_base_image" \
        --tag "$software_image_name" "$repo_root"
    image_name="$software_image_name"
    image_has_mupen_software_renderer || die "software tracing image lacks its renderer plugins"
}

add_workspace_mount() {
    local relative_path="$1"
    local access="${2:-readonly}"
    local mount="type=bind,source=$repo_root/$relative_path,target=/workspace/$relative_path"
    if [[ ! -e "$repo_root/$relative_path" ]]; then
        return 0
    fi
    if [[ "$access" == "readonly" ]]; then
        mount="$mount,readonly"
    fi
    workspace_mounts+=(--mount "$mount")
}

workspace_mount_args() {
    local mode="${1:-build}"
    local path
    local access

    mkdir -p "$repo_root/asm" "$repo_root/assets" "$repo_root/build" "$repo_root/reference" \
        "$repo_root/.conker/debugger-assets"
    workspace_mounts=(--tmpfs /workspace:rw,nosuid,nodev,size=256m,mode=1777)

    add_workspace_mount Makefile
    add_workspace_mount Dockerfile
    for path in config docs include lib progress scripts src tests toolchain tools; do
        access=readonly
        if [[ "$mode" == "integrate" ]]; then
            case "$path" in
                config|docs|progress|src) access=readwrite ;;
            esac
        elif [[ "$mode" == "libultra" && "$path" == "lib" ]]; then
            access=readwrite
        fi
        add_workspace_mount "$path" "$access"
    done
    for path in asm assets build reference; do
        add_workspace_mount "$path" readwrite
    done
    add_workspace_mount roms
    add_workspace_mount .private-rom-assets
    # Editable debugger inputs are untracked and must persist on the host.
    add_workspace_mount .conker/debugger-assets readwrite
}

remove_warm_container() {
    if docker container inspect "$warm_container_name" >/dev/null 2>&1; then
        docker rm --force "$warm_container_name" >/dev/null
    fi
}

warm_file_mount_fingerprint() {
    # A Git checkout can replace a file's inode while its bind mount still
    # exposes the old file (or stale size metadata). Directory mounts follow
    # their children; these two individually mounted files need a refresh.
    python3 - "$repo_root" <<'PYTHON'
import hashlib
from pathlib import Path
import sys

root = Path(sys.argv[1])
digest = hashlib.sha256()
for name in ("Makefile", "Dockerfile"):
    path = root / name
    stat = path.stat()
    digest.update(f"{name}:{stat.st_dev}:{stat.st_ino}:".encode())
    digest.update(hashlib.sha256(path.read_bytes()).digest())
print(digest.hexdigest())
PYTHON
}

ensure_warm_container() {
    local desired_image_id
    local desired_file_mounts
    local current_file_mounts
    local current_image_id
    local current_schema
    local running

    ensure_image
    desired_file_mounts="$(warm_file_mount_fingerprint)" || return
    desired_image_id="$(docker image inspect --format '{{.Id}}' "$image_name")"
    if docker container inspect "$warm_container_name" >/dev/null 2>&1; then
        current_image_id="$(docker container inspect --format '{{.Image}}' "$warm_container_name")"
        current_schema="$(docker container inspect --format '{{index .Config.Labels "org.devoldschool.conker.warm-schema"}}' "$warm_container_name")"
        current_file_mounts="$(docker container inspect --format '{{index .Config.Labels "org.devoldschool.conker.file-mounts"}}' "$warm_container_name")"
        if [[ "$current_image_id" != "$desired_image_id" || "$current_schema" != "$warm_container_schema" ||
              "$current_file_mounts" != "$desired_file_mounts" ]]; then
            remove_warm_container
        fi
    fi

    if ! docker container inspect "$warm_container_name" >/dev/null 2>&1; then
        workspace_mount_args
        docker run --detach \
            --name "$warm_container_name" \
            --label "org.devoldschool.conker.warm-schema=$warm_container_schema" \
            --label "org.devoldschool.conker.file-mounts=$desired_file_mounts" \
            "${container_run_args[@]}" \
            "${workspace_mounts[@]}" \
            --workdir /workspace \
            "$image_name" sleep infinity >/dev/null
        return
    fi

    running="$(docker container inspect --format '{{.State.Running}}' "$warm_container_name")"
    if [[ "$running" != "true" ]]; then
        docker start "$warm_container_name" >/dev/null
    fi
}

ensure_host_mips_to_c() {
    local cache_parent="$repo_root/build/host-tools"
    local temporary_cache="$cache_parent/.mips_to_c-$mips_to_c_revision.tmp.$$"

    if [[ -f "$host_mips_to_c/m2c.py" && -d "$host_mips_to_c/m2c" ]]; then
        return
    fi
    ensure_warm_container
    mkdir -p "$cache_parent"
    [[ "$temporary_cache" == "$cache_parent/"* ]] || die "refusing unsafe host-tool cache path"
    [[ "$host_mips_to_c" == "$cache_parent/mips_to_c-"* ]] || die "refusing unsafe host-tool cache path"
    rm -rf "$temporary_cache"
    mkdir -p "$temporary_cache"
    docker cp "$warm_container_name:/opt/tools/mips_to_c/." "$temporary_cache"
    [[ -f "$temporary_cache/m2c.py" && -d "$temporary_cache/m2c" ]] || die "pinned mips_to_c cache is incomplete"
    # Until a pin update's image is published, the locked image still carries
    # the previous m2c; cache it under its own revision, never the pinned one.
    local copied_revision
    copied_revision="$(git -C "$temporary_cache" rev-parse HEAD 2>/dev/null || true)"
    if [[ "$copied_revision" != "$mips_to_c_revision" ]]; then
        [[ "$copied_revision" =~ ^[0-9a-f]{40}$ ]] || die "toolchain image mips_to_c has no recorded revision"
        printf 'warning: toolchain image provides mips_to_c %s, not pinned %s; using it until the image digest is updated\n' \
            "$copied_revision" "$mips_to_c_revision" >&2
        host_mips_to_c="$cache_parent/mips_to_c-$copied_revision"
        if [[ -f "$host_mips_to_c/m2c.py" && -d "$host_mips_to_c/m2c" ]]; then
            rm -rf "$temporary_cache"
            return
        fi
    fi
    rm -rf "$host_mips_to_c"
    mv "$temporary_cache" "$host_mips_to_c"
}

run_host_mips_to_c() {
    local selected_m2c="${CONKER_MIPS_TO_C:-}"
    local selected_directory
    if [[ -n "$selected_m2c" ]]; then
        [[ -f "$selected_m2c" ]] || die "CONKER_MIPS_TO_C must name an existing m2c.py"
        selected_directory="$(CDPATH= cd -- "$(dirname -- "$selected_m2c")" && pwd)"
        selected_m2c="$selected_directory/$(basename -- "$selected_m2c")"
        [[ -d "$selected_directory/m2c" ]] || die "CONKER_MIPS_TO_C must belong to an m2c checkout"
    else
        ensure_host_mips_to_c
        selected_directory="$host_mips_to_c"
        selected_m2c="$host_mips_to_c/m2c.py"
    fi
    CONKER_HOST_M2C=1 \
        CONKER_MIPS_TO_C="$selected_m2c" \
        PYTHONPATH="$selected_directory${PYTHONPATH:+:$PYTHONPATH}" \
        python3 scripts/m2c.py "$@"
}

configure_build_jobs() {
    build_jobs="$(python3 "$repo_root/scripts/build_jobs.py" "$@")" || return
    export CONKER_JOBS="$build_jobs"
}

run_in_container() {
    configure_build_jobs || return
    ensure_warm_container
    run_in_warm_container "$@"
}

run_in_warm_container() {
    configure_build_jobs || return
    docker exec --env "CONKER_JOBS=$build_jobs" --workdir /workspace "$warm_container_name" "$@"
}

run_in_ephemeral_container() {
    configure_build_jobs || return
    ensure_image
    workspace_mount_args
    docker run --rm "${container_run_args[@]}" \
        "${workspace_mounts[@]}" \
        --env "CONKER_JOBS=$build_jobs" \
        --workdir /workspace \
        "$image_name" "$@"
}

run_in_container_integrating() {
    configure_build_jobs || return
    ensure_image
    workspace_mount_args integrate
    docker run --rm "${container_run_args[@]}" \
        "${workspace_mounts[@]}" \
        --env "CONKER_JOBS=$build_jobs" \
        --workdir /workspace \
        "$image_name" "$@"
}

run_in_container_libultra() {
    configure_build_jobs || return
    ensure_image
    workspace_mount_args libultra
    docker run --rm "${container_run_args[@]}" \
        "${workspace_mounts[@]}" \
        --env "CONKER_JOBS=$build_jobs" \
        --workdir /workspace \
        "$image_name" "$@"
}

select_test_runner() {
    test_runner="${CONKER_TEST_RUNNER:-docker}"
    case "$test_runner" in
        docker|host) ;;
        *) die "CONKER_TEST_RUNNER must be 'docker' or 'host'" ;;
    esac
}

# Matching-relevant test modules for run_python_tests; empty means the full
# suite. Bash 3.2 cannot expand an empty array under set -u, so callers and the
# runner always check the count first.
python_test_modules=()
python_test_scope="full suite"

# Fill python_test_modules from scripts/test_selection.py. Prints the module
# count; returns non-zero when the selector fails.
select_matching_test_modules() {
    local selected_modules
    local module
    selected_modules="$(python3 "$repo_root/scripts/test_selection.py" modules)" || return 1
    python_test_modules=()
    while IFS= read -r module; do
        [[ -n "$module" ]] && python_test_modules+=("$module")
    done <<< "$selected_modules"
    [[ ${#python_test_modules[@]} -gt 0 ]] || return 1
    python_test_scope="matching subset (${#python_test_modules[@]} modules)"
}

# Classify the checkout's changes for verify-batch: C-only batches (sources,
# headers, inventories, game source map, docs, nonmatching assembly) run the
# matching subset; any other change runs the full suite. Prints the decision.
classify_batch_tests() {
    local classification
    local test_scope_kind
    local test_scope_reason
    classification="$(python3 "$repo_root/scripts/test_selection.py" classify)" || return 1
    { IFS= read -r test_scope_kind; IFS= read -r test_scope_reason; } <<< "$classification"
    if [[ "$test_scope_kind" == "c-only" ]]; then
        select_matching_test_modules || return 1
        printf 'tests: C-only batch -> %s (%s)\n' "$python_test_scope" "$test_scope_reason"
    else
        printf 'tests: full suite (%s)\n' "$test_scope_reason"
    fi
}

# Docker is the default and never falls back to the host silently. Tests read
# the whole checkout (wrapper, workflows, docs), so mount it read-only with only
# build/ writable. Tests run fixture scripts from temporary directories, and some
# require those directories to be outside any Git checkout, so /tmp stays a
# tmpfs outside /workspace but permits execution.
run_python_tests() {
    local status=0
    local argument
    local replace_next=0
    local test_run_args=()
    local test_mount_args=()
    if [[ "$test_runner" == "host" ]]; then
        python3 "$repo_root/scripts/host_environment.py" check || return 2
        printf 'tests: host runner (%s); CI runs the full suite in Docker\n' "$(python3 --version 2>&1)"
        # macOS /var and /tmp aliases must agree with resolved fixture paths.
        host_test_tmpdir="$(python3 -c 'import os, tempfile; print(os.path.realpath(tempfile.gettempdir()))')"
        if [[ ${#python_test_modules[@]} -eq 0 ]]; then
            TMPDIR="$host_test_tmpdir" python3 -m unittest discover -s tests "$@" || status=$?
        else
            TMPDIR="$host_test_tmpdir" python3 "$repo_root/scripts/test_selection.py" run "$@" "${python_test_modules[@]}" || status=$?
        fi
        return "$status"
    fi
    if ! require_docker_access; then
        printf '%s\n' 'error: Docker-mode tests need Docker; use --host (or CONKER_TEST_RUNNER=host) after ./conker host-setup.' >&2
        return 2
    fi
    ensure_image || return 2
    # Match workspace_mount_args: a disposable /workspace tmpfs takes stray
    # root-level outputs (splat's undefined_*_auto.txt), every top-level
    # checkout entry is mounted read-only, and the generated output roots that
    # ROM-enabled tests may populate are writable.
    mkdir -p "$repo_root/asm" "$repo_root/assets" "$repo_root/build" "$repo_root/reference"
    test_mount_args=(--tmpfs /workspace:rw,nosuid,nodev,size=256m,mode=1777)
    for argument in "$repo_root"/* "$repo_root"/.[!.]*; do
        [[ -e "$argument" ]] || continue
        case "${argument##*/}" in
            asm|assets|build|reference)
                test_mount_args+=(--mount "type=bind,source=$argument,target=/workspace/${argument##*/}") ;;
            *)
                test_mount_args+=(--mount "type=bind,source=$argument,target=/workspace/${argument##*/},readonly") ;;
        esac
    done
    for argument in "${container_run_args[@]}"; do
        if [[ "$replace_next" == 1 && "$argument" == /tmp:* ]]; then
            argument="${argument/,nosuid/,exec,nosuid}"
        fi
        replace_next=0
        [[ "$argument" == --tmpfs ]] && replace_next=1
        test_run_args+=("$argument")
    done
    # Forward explicit test opt-ins; the container does not inherit host env.
    if [[ -n "${CONKER_ROM_TESTS:-}" ]]; then
        test_run_args+=(--env "CONKER_ROM_TESTS=$CONKER_ROM_TESTS")
    fi
    printf 'tests: docker runner (%s)\n' "$image_name"
    if [[ ${#python_test_modules[@]} -eq 0 ]]; then
        docker run --rm "${test_run_args[@]}" \
            "${test_mount_args[@]}" \
            --env CONKER_IN_CONTAINER=1 \
            --env HOME=/tmp \
            --env PYTHONDONTWRITEBYTECODE=1 \
            --workdir /workspace \
            "$image_name" python3 -m unittest discover -s tests "$@" || status=$?
    else
        docker run --rm "${test_run_args[@]}" \
            "${test_mount_args[@]}" \
            --env CONKER_IN_CONTAINER=1 \
            --env HOME=/tmp \
            --env PYTHONDONTWRITEBYTECODE=1 \
            --workdir /workspace \
            "$image_name" python3 scripts/test_selection.py run "$@" "${python_test_modules[@]}" || status=$?
    fi
    return "$status"
}

run_in_container_interactive() {
    configure_build_jobs || return
    ensure_image
    if ! watch_image_is_compatible; then
        printf 'Toolchain image predates diff-watch support; rebuilding it locally...\n'
        docker build --platform "$conker_platform" --tag "$local_image_name" "$repo_root"
        image_name="$local_image_name"
        image_is_healthy || die "toolchain image failed the diff-watch smoke test"
    fi
    ensure_warm_container
    exec docker exec --env "CONKER_JOBS=$build_jobs" --interactive --tty --workdir /workspace "$warm_container_name" "$@"
}

require_profile() {
    case "$1" in
        us) ;;
        eu) die "profile 'eu' is preserved as a future goal; the active target is 'us'" ;;
        *) die "profile must be 'us'" ;;
    esac
}

parse_profile_and_value() {
    local usage_text="$1"
    shift
    selected_profile=us
    selected_value=""
    if [[ $# -eq 1 ]]; then
        selected_value="$1"
    elif [[ $# -eq 3 && "$1" == "--profile" ]]; then
        selected_profile="$2"
        selected_value="$3"
    else
        die "$usage_text"
    fi
    require_profile "$selected_profile"
}

parse_profile_only() {
    local usage_text="$1"
    shift
    selected_profile=us
    if [[ $# -eq 0 ]]; then
        :
    elif [[ $# -eq 2 && "$1" == "--profile" ]]; then
        selected_profile="$2"
    else
        die "$usage_text"
    fi
    require_profile "$selected_profile"
}

parse_game_build_options() {
    local usage_text="$1"
    shift
    selected_profile=us
    refresh_game_build=false
    while [[ $# -gt 0 ]]; do
        case "$1" in
            --profile)
                [[ $# -ge 2 ]] || die "$usage_text"
                selected_profile="$2"
                shift 2
                ;;
            --refresh)
                refresh_game_build=true
                shift
                ;;
            *) die "$usage_text" ;;
        esac
    done
    require_profile "$selected_profile"
}

verify_and_record_match() {
    if ! python3 "$state_tool" setup-check --profile "$selected_profile"; then
        return 3
    fi
    if ! ensure_warm_container; then
        return 3
    fi
    diff_status=0
    run_in_warm_container python3 scripts/diff.py "$selected_profile" "$selected_value" --auto-overlay --require-match "$@" || diff_status=$?
    if [[ "$diff_status" -ne 0 ]]; then
        return "$diff_status"
    fi
    if ! run_in_warm_container python3 scripts/prepare_nonmatching_asm.py \
        --profile "$selected_profile" --identifier "$selected_value"; then
        return 3
    fi
    if ! run_in_warm_container python3 scripts/layout_check.py "$selected_profile" "$selected_value"; then
        return 1
    fi
    if ! python3 "$state_tool" mark-matched --profile "$selected_profile" "$selected_value"; then
        return 3
    fi
}

prepare_next_work() {
    local details
    local first_line
    local identifier
    local -a selectors=("$@")
    while [[ $# -gt 0 ]]; do
        [[ ( "$1" == "--exclude-source" || "$1" == "--function" ) && $# -ge 2 ]] \
            || die "usage: ./conker next --ready [--function ID] [--exclude-source PATH]..."
        shift 2
    done
    # project_state imports PyYAML; report it before the first host helper fails.
    if ! python3 "$repo_root/scripts/host_environment.py" check --core >/dev/null; then
        printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
        exit 2
    fi
    # Bash 3 treats an empty array as unset under nounset.
    details="$(python3 "$state_tool" next --one --details ${selectors[@]+"${selectors[@]}"})"
    if [[ "$details" == "No unclaimed raw-ASM functions are registered yet." ]]; then
        printf '%s\n' "$details"
        return
    fi
    first_line="${details%%$'\n'*}"
    [[ "$first_line" == "work-item: "* ]] || die "next --one --details did not emit a work-item"
    identifier="${first_line#work-item: }"
    printf '%s\n' "$details"
    # Read-only lead; prints none quickly when reference assembly is absent.
    python3 scripts/siblings.py "$identifier" --hint || printf 'sibling-twin: unavailable\n'
    python3 scripts/matching_history.py prepare "$identifier"
    python3 "$state_tool" setup-check --profile us
    python3 "$repo_root/scripts/matching_prerequisites.py"
    ensure_warm_container
    printf 'toolchain: warm (%s)\n' "$warm_container_name"
    run_host_mips_to_c us "$identifier" --auto-overlay --ready-output
    python3 scripts/matching_context.py "$identifier" --limit 2
}

command="${1:-help}"
shift || true

case "$command" in
    relocate-evidence)
        python3 "$repo_root/scripts/evidence_paths.py" "$@"
        ;;
    host-setup|host-check)
        [[ $# -eq 0 ]] || die "usage: ./conker $command"
        python3 "$repo_root/scripts/host_environment.py" "${command#host-}"
        ;;
    toolchain-inputs-check)
        # Exit 0 when the published image was built from this checkout's
        # toolchain inputs, 1 when they changed (CI then builds locally).
        python3 "$repo_root/scripts/toolchain_inputs.py" check "$@"
        ;;
    test)
        select_test_runner
        while [[ $# -gt 0 ]]; do
            case "$1" in
                --host) test_runner=host ;;
                --matching)
                    select_matching_test_modules || die "scripts/test_selection.py selected no test modules"
                    printf 'tests: %s\n' "$python_test_scope" ;;
                *) break ;;
            esac
            shift
        done
        run_python_tests "$@"
        ;;
    test-selection)
        python3 "$repo_root/scripts/test_selection.py" "$@"
        ;;
    help|-h|--help)
        usage
        ;;
    historical-benchmark)
        python3 scripts/historical_benchmark.py "$@"
        ;;
    matching-history)
        python3 scripts/matching_history.py "$@"
        ;;
    matching-context)
        python3 scripts/matching_context.py "$@"
        ;;
    matching-callers)
        python3 scripts/matching_callers.py "$@"
        ;;
    data-owners)
        python3 scripts/data_owners.py "$@"
        ;;
    siblings)
        [[ $# -ge 1 ]] || die "usage: ./conker siblings <work-item-id> [--level 0|1|2] [--limit N] | --all-deferred [--unmatched] [--level 0|1|2] [--limit N]"
        python3 scripts/siblings.py "$@"
        ;;
    doctor)
        python3 "$repo_root/scripts/host_environment.py" check --core
        ensure_image
        if ! image_is_healthy; then
            printf 'Toolchain image failed its smoke tests; rebuilding it locally...\n'
            docker build --platform "$conker_platform" --tag "$local_image_name" "$repo_root"
            image_name="$local_image_name"
            image_is_healthy || die "toolchain image failed its smoke tests"
        fi
        docker version --format 'Docker client: {{.Client.Version}}'
        printf 'Required container platform: %s\n' "$conker_platform"
        printf 'IDO compilation smoke test: OK\n'
        printf 'Mupen64Plus debugger smoke test: OK\n'
        python3 "$state_tool" validate
        ;;
    rom-info)
        [[ $# -eq 1 ]] || die "usage: ./conker rom-info <path>"
        python3 "$state_tool" rom-info "$1"
        ;;
    setup)
        python3 "$state_tool" setup "$@"
        ;;
    progress)
        action="${1:-show}"
        if [[ "$action" == "--inventory-only" ]]; then
            action=show
        elif [[ $# -gt 0 ]]; then
            shift
        fi
        case "$action" in
            show|render)
                [[ $# -eq 0 || ( $# -eq 1 && "$1" == "--inventory-only" ) ]] || die "usage: ./conker progress [show|render] [--inventory-only]"
                python3 "$state_tool" progress "--$action" "$@"
                ;;
            check)
                [[ $# -eq 0 ]] || die "usage: ./conker progress check"
                python3 "$state_tool" progress --check
                ;;
            match)
                parse_profile_and_value "usage: ./conker progress match [--profile us] <work-item-id>" "$@"
                verify_and_record_match
                ;;
            integrate)
                configure_build_jobs || exit $?
                parse_profile_and_value "usage: ./conker progress integrate [--profile us] <work-item-id>|--all-reviewed" "$@"
                python3 "$state_tool" setup-check --profile "$selected_profile"
                integration_overlays="$(python3 "$state_tool" integration-plan "$selected_value")"
                if [[ " $integration_overlays " == *" main "* || " $integration_overlays " == *" debugger "* ]]; then
                    run_in_container_libultra make --silent --jobs "$build_jobs" profile-libs PROFILE="$selected_profile"
                fi
                if [[ " $integration_overlays " == *" game "* ]]; then
                    run_in_container_libultra make --silent --jobs "$build_jobs" game-libs
                fi
                if [[ "$selected_value" == "--all-reviewed" ]]; then
                    run_in_container_integrating python3 scripts/integrate.py --profile "$selected_profile" --all-reviewed
                else
                    run_in_container_integrating python3 scripts/integrate.py --profile "$selected_profile" "$selected_value"
                fi
                ;;
            *) die "usage: ./conker progress [render|check] | ./conker progress match [--profile us] <work-item-id> | ./conker progress integrate [--profile us] <work-item-id>|--all-reviewed" ;;
        esac
        ;;
    normalize-source-headers)
        [[ $# -eq 0 ]] || die "usage: ./conker normalize-source-headers"
        python3 "$state_tool" normalize-source-headers
        ;;
    normalize-done-sources)
        [[ $# -eq 0 ]] || die "usage: ./conker normalize-done-sources"
        python3 "$state_tool" normalize-done-sources
        ;;
    next)
        if [[ "${1:-}" == "--ready" ]]; then
            shift
            prepare_next_work "$@"
        else
            python3 "$state_tool" next "$@"
        fi
        ;;
    blockers)
        python3 scripts/matching_blockers.py "$@"
        ;;
    declaration-conflicts)
        python3 scripts/declaration_conflicts.py "$@"
        ;;
    struct-layouts)
        python3 scripts/struct_layouts.py "$@"
        ;;
    type-audit)
        python3 scripts/type_audit.py "$@"
        ;;
    rules)
        # The checker is a single C file; build it on demand with the host C
        # compiler, or inside the toolchain image when the host has none.
        rules_source="tools/rules/rules_check.c"
        rules_cflags=(-std=c99 -D_POSIX_C_SOURCE=200809L -O2 -Wall)
        if command -v cc >/dev/null 2>&1; then
            rules_binary="build/tools/rules_check"
            if [[ ! -x "$repo_root/$rules_binary" || "$repo_root/$rules_source" -nt "$repo_root/$rules_binary" ]]; then
                mkdir -p "$repo_root/build/tools"
                cc "${rules_cflags[@]}" -o "$repo_root/$rules_binary" "$repo_root/$rules_source" \
                    || die "cannot build $rules_binary"
            fi
            (cd "$repo_root" && "./$rules_binary" "$@")
        else
            run_in_ephemeral_container sh -c \
                'mkdir -p build/tools-container && cc "$@" -o build/tools-container/rules_check tools/rules/rules_check.c' \
                rules "${rules_cflags[@]}" || die "cannot build the rule checker in the toolchain image"
            run_in_ephemeral_container build/tools-container/rules_check "$@"
        fi
        ;;
    hoist-externs)
        # Edits src/ and include/, so both tools run on the host.
        command -v cc >/dev/null 2>&1 || die "hoist-externs needs a host C compiler (cc)"
        hoist_cflags=(-std=c99 -D_POSIX_C_SOURCE=200809L -O2 -Wall)
        mkdir -p "$repo_root/build/tools"
        for hoist_tool in rules_check hoist_externs; do
            if [[ ! -x "$repo_root/build/tools/$hoist_tool" \
                || "$repo_root/tools/rules/$hoist_tool.c" -nt "$repo_root/build/tools/$hoist_tool" ]]; then
                cc "${hoist_cflags[@]}" -o "$repo_root/build/tools/$hoist_tool" "$repo_root/tools/rules/$hoist_tool.c" \
                    || die "cannot build build/tools/$hoist_tool"
            fi
        done
        (cd "$repo_root" && ./build/tools/rules_check --list-globals > build/tools/globals.tsv \
            && ./build/tools/hoist_externs "$@" build/tools/globals.tsv)
        ;;
    unify-externs)
        # Retypes on the host, compiles each retyped unit in the warm toolchain
        # container (game units need the GLOBAL_ASM inputs of a prior game-build).
        command -v cc >/dev/null 2>&1 || die "unify-externs needs a host C compiler (cc)"
        ensure_warm_container
        (cd "$repo_root" && CONKER_WARM_CONTAINER="$warm_container_name" bash tools/rules/unify_externs.sh "$@")
        ;;
    r4-convert)
        # Reads the sources with the host's clang and compiles converted copies
        # under build/ in the warm toolchain container.
        r4_gate=1
        for r4_argument in "$@"; do
            case "$r4_argument" in --no-compile|--help|-h) r4_gate=0 ;; esac
        done
        command -v "${CONKER_CLANG:-clang}" >/dev/null 2>&1 || r4_gate=0  # the script says so
        if command -v cc >/dev/null 2>&1; then
            r4_checker="$repo_root/build/tools/rules_check"
            if [[ ! -x "$r4_checker" || "$repo_root/tools/rules/rules_check.c" -nt "$r4_checker" ]]; then
                mkdir -p "$repo_root/build/tools"
                cc -std=c99 -D_POSIX_C_SOURCE=200809L -O2 -Wall -o "$r4_checker" "$repo_root/tools/rules/rules_check.c" \
                    || die "cannot build build/tools/rules_check"
            fi
        fi
        if [[ "$r4_gate" == 1 ]]; then
            ensure_warm_container
        fi
        (cd "$repo_root" && CONKER_WARM_CONTAINER="$warm_container_name" python3 scripts/r4_convert.py "$@")
        ;;
    automate)
        python3 scripts/automate.py "$@"
        ;;
    defer)
        [[ $# -ge 3 ]] || die "usage: ./conker defer <work-item-id> --reason <text>"
        deferred_symbol="$1"
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        deferred_score="$(run_in_warm_container python3 scripts/diff.py us "$deferred_symbol" --auto-overlay --score-only)"
        [[ "$deferred_score" =~ ^[0-9]+$ ]] || die "focused diff did not return a numeric score"
        python3 scripts/matching_history.py summary "$deferred_symbol" --current-score "$deferred_score"
        deferred_extra=()
        if [[ "$deferred_score" -eq 0 ]]; then
            mkdir -p "$repo_root/build/us/deferred-layout"
            deferred_archive="$(mktemp -d "$repo_root/build/us/deferred-layout/candidate.XXXXXXXX")"
            deferred_relative="${deferred_archive#"$repo_root/"}"
            layout_status=0
            run_in_warm_container python3 scripts/layout_check.py us "$deferred_symbol" \
                --failure-archive "$deferred_relative" || layout_status=$?
            [[ "$layout_status" -ne 0 ]] || die "cannot defer an exact candidate with preserved layout; run finish instead"
            [[ "$layout_status" -eq 1 && -f "$deferred_archive/proof.json" ]] || \
                die "exact candidate deferral requires archived, verified layout failure"
            deferred_extra=(--layout-failure-proof "$deferred_archive/proof.json")
        fi
        # Bash 3 treats an empty array as unset under nounset.
        python3 "$state_tool" defer "$@" --score "$deferred_score" ${deferred_extra[@]+"${deferred_extra[@]}"}
        ;;
    block-raw|unblock-raw)
        python3 "$state_tool" "$command" "$@"
        ;;
    verify-original-asm)
        [[ $# -gt 0 ]] || die "usage: ./conker verify-original-asm <id> [--check | --reason TEXT --evidence-reference PATH] | <id>... --refresh"
        original_refresh_flag=""
        original_ids=()
        for original_argument in "$@"; do
            if [[ "$original_argument" == "--refresh" ]]; then
                original_refresh_flag="--refresh"
            else
                original_ids+=("$original_argument")
            fi
        done
        if [[ -n "$original_refresh_flag" ]]; then
            # Refresh several stale items together; only the named items may be stale.
            original_reverify=()
            for original_id in "${original_ids[@]}"; do
                [[ "$original_id" != -* ]] || die "--refresh accepts only work-item IDs"
                original_reverify+=(--reverify-original-asm "$original_id")
            done
            python3 "$state_tool" setup-check --profile us "${original_reverify[@]}"
            for original_id in "${original_ids[@]}"; do
                original_with=()
                for original_other in "${original_ids[@]}"; do
                    [[ "$original_other" == "$original_id" ]] || original_with+=(--refresh-with "$original_other")
                done
                original_proof="build/us/original-asm/$original_id/proof.json"
                run_in_container python3 scripts/project_state.py verify-original-asm "$original_id" --refresh ${original_with[@]+"${original_with[@]}"} --proof-output "$original_proof"
                python3 "$state_tool" verify-original-asm "$original_id" --refresh ${original_with[@]+"${original_with[@]}"} --proof "$repo_root/$original_proof"
            done
        else
            python3 "$state_tool" setup-check --profile us
            run_in_container python3 scripts/prepare_nonmatching_asm.py --profile us --identifier "$1"
            original_proof="build/us/original-asm/$1/proof.json"
            run_in_container python3 scripts/project_state.py verify-original-asm "$1" --proof-output "$original_proof"
            python3 "$state_tool" verify-original-asm "$@" --proof "$repo_root/$original_proof"
        fi
        ;;
    resume)
        [[ $# -eq 1 ]] || die "usage: ./conker resume <work-item-id>"
        python3 "$state_tool" resume "$1"
        ;;
    reopen-match)
        [[ $# -ge 3 ]] || die "usage: ./conker reopen-match <work-item-id> --reason <text>"
        reopened_symbol="$1"
        python3 "$state_tool" reopen-match "$@"
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        run_in_warm_container python3 scripts/prepare_nonmatching_asm.py \
            --profile us --identifier "$reopened_symbol"
        ;;
    rodata-plan)
        for option in "$@"; do
            case "$option" in
                --object|--object=*|--help|-h) exec python3 scripts/rodata_plan.py "$@" ;;
            esac
        done
        [[ $# -gt 0 ]] || die "usage: ./conker rodata-plan <id> [--variant FILE | --object FILE]"
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        run_in_warm_container python3 scripts/rodata_plan.py "$@"
        ;;
    typed-starter)
        python3 scripts/starter_types.py "$@"
        ;;
    ido-lab)
        ensure_warm_container
        run_in_warm_container python3 scripts/ido_lab.py "$@"
        ;;
    uopt-listing)
        [[ $# -ge 1 ]] || die "usage: ./conker uopt-listing build | verify [PATH...] | show <id|file.c> [options]"
        if [[ "$1" == "build" ]]; then
            python3 scripts/uopt_listing.py fetch
        fi
        if [[ "$1" == "show" ]]; then
            python3 "$state_tool" setup-check --profile us
        fi
        ensure_warm_container
        run_in_warm_container python3 scripts/uopt_listing.py "$@"
        ;;
    ugen-trace)
        [[ $# -ge 1 ]] || die "usage: ./conker ugen-trace build | verify [PATH...] | show <id|file.c> [options] | nodes <id|file.c>"
        if [[ "$1" == "build" ]]; then
            python3 scripts/ugen_trace.py fetch
        fi
        if [[ "$1" == "show" || "$1" == "nodes" ]]; then
            python3 "$state_tool" setup-check --profile us
        fi
        ensure_warm_container
        run_in_warm_container python3 scripts/ugen_trace.py "$@"
        ;;
    probe)
        [[ $# -ge 1 ]] || die "usage: ./conker probe <work-item-id> [<variant.c>...] [--layout | [--diff [--context N]] [--unit] [--asm] [--explain] [--compare BASE.c]]"
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        run_in_warm_container python3 scripts/probe.py us "$@"
        ;;
    sweep)
        [[ $# -ge 1 ]] || die "usage: ./conker sweep <unchanged|literals|literals-inline> [--max-score N] [--source PATH]..."
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        run_in_warm_container python3 scripts/sweep.py "$@"
        ;;
    diagnose-diff)
        parse_profile_and_value "usage: ./conker diagnose-diff [--profile us] <work-item-id>" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        ensure_warm_container
        run_in_warm_container python3 scripts/diff.py "$selected_profile" "$selected_value" --auto-overlay --diagnose
        ;;
    permute)
        [[ $# -ge 1 ]] || die "usage: ./conker permute <work-item-id> [--budget N] [--randomized [--seconds N] [--seed S] [--natural] [--variant FILE]]"
        permute_symbol="$1"
        shift
        python3 "$state_tool" setup-check --profile us
        ensure_warm_container
        permute_status=0
        run_in_warm_container python3 scripts/permute.py us "$permute_symbol" "$@" || permute_status=$?
        if [[ "$permute_status" -eq 0 ]]; then
            if ! python3 "$state_tool" apply-permutation "$permute_symbol" \
                --candidate "build/us/permute/$permute_symbol/best.c"; then
                printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                exit 2
            fi
            finish_status=0
            "$repo_root/conker" finish "$permute_symbol" || finish_status=$?
            if [[ "$finish_status" -eq 0 ]]; then
                python3 "$state_tool" clear-permutation "$permute_symbol"
            else
                if ! python3 "$state_tool" rollback-permutation "$permute_symbol"; then
                    printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                    exit 2
                fi
                exit "$finish_status"
            fi
        elif [[ "$permute_status" -eq 1 ]]; then
            printf 'AGENT_ACTION: CONTINUE_MISMATCH\n'
            exit 1
        else
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit "$permute_status"
        fi
        ;;
    finish)
        parse_profile_and_value "usage: ./conker finish [--profile us] <work-item-id>" "$@"
        if [[ "${CONKER_MATCHING_RECORD_ACTIVE:-}" != "1" ]]; then
            exec python3 scripts/matching_history.py record "$selected_value"
        fi
        match_status=0
        verify_and_record_match --compact-mismatch || match_status=$?
        if [[ "$match_status" -eq 1 ]]; then
            printf 'AGENT_ACTION: CONTINUE_MISMATCH\n'
            exit 1
        elif [[ "$match_status" -eq 2 ]]; then
            printf 'AGENT_ACTION: FIX_COMPILE\n'
            exit 2
        elif [[ "$match_status" -ne 0 ]]; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit "$match_status"
        fi
        if ! python3 "$state_tool" progress --check; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        if ! git -C "$repo_root" -c core.whitespace=cr-at-eol diff --check; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        printf '%s: per-function gate passed (match, progress, whitespace).\n' "$selected_value"
        printf 'AGENT_ACTION: STOP_MATCHED\n'
        ;;
    verify-batch)
        configure_build_jobs || exit $?
        batch_mode="clean"
        batch_full_tests=0
        select_test_runner
        while [[ $# -gt 0 ]]; do
            case "$1" in
                --incremental) batch_mode="incremental" ;;
                --host-tests) test_runner=host ;;
                --full-tests) batch_full_tests=1 ;;
                *) break ;;
            esac
            shift
        done
        [[ $# -gt 0 ]] || die "usage: ./conker verify-batch [--incremental] [--host-tests] [--full-tests] <work-item-id> [<work-item-id>...]"
        # Host helpers always need the core pins; host-mode tests need them all.
        # Fail before the long build when either is missing.
        host_check_scope=--core
        [[ "$test_runner" == "host" ]] && host_check_scope=--all
        if ! python3 "$repo_root/scripts/host_environment.py" check "$host_check_scope"; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 2
        fi
        # Decide the test scope before the long build so the decision is visible
        # early; --full-tests and CI always run everything.
        if [[ "$batch_full_tests" == 1 ]]; then
            printf 'tests: full suite (--full-tests)\n'
        elif ! classify_batch_tests; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 2
        fi
        batch_failure_stamp="$repo_root/build/verify-batch/clean-integration-failure.sha256"
        batch_fingerprint="$(python3 "$state_tool" batch-fingerprint)"
        if [[ "$batch_mode" == "clean" && -f "$batch_failure_stamp" ]]; then
            previous_batch_fingerprint=""
            IFS= read -r previous_batch_fingerprint < "$batch_failure_stamp" || true
            if [[ "$previous_batch_fingerprint" == "$batch_fingerprint" ]]; then
                printf '%s\n' 'error: this exact worktree already failed clean integration; change the source before rerunning verify-batch.' >&2
                printf 'AGENT_ACTION: FIX_INTEGRATION\n'
                exit 1
            fi
        fi
        batch_overlays=""
        if ! batch_overlays="$(python3 "$state_tool" batch-plan "$@")"; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        if ! python3 "$state_tool" setup-check --profile us; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        if [[ " $batch_overlays " == *" main "* || " $batch_overlays " == *" debugger "* ]]; then
            if ! run_in_container_libultra make --silent --jobs "$build_jobs" profile-libs PROFILE=us; then
                printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                exit 1
            fi
            if ! run_in_container make --silent --jobs "$build_jobs" build PROFILE=us; then
                printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                exit 1
            fi
        fi
        if [[ " $batch_overlays " == *" game "* ]]; then
            if ! run_in_container_libultra make --silent --jobs "$build_jobs" game-libs; then
                printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                exit 1
            fi
            game_batch_target="game-integrated-refresh"
            if [[ "$batch_mode" == "incremental" ]]; then
                game_batch_target="game-integrated"
            fi
            if ! run_in_container make --silent --jobs "$build_jobs" "$game_batch_target" GAME_PROFILE=us; then
                integrated_binary="$repo_root/build/game-integrated/us/conker.game.us.integrated.bin"
                integrated_reference="$repo_root/build/game-integrated/us/game.code.bin"
                if [[ -f "$integrated_binary" && -f "$integrated_reference" ]] && ! cmp -s "$integrated_binary" "$integrated_reference"; then
                    if [[ "$batch_mode" == "clean" ]]; then
                        mkdir -p "$(dirname "$batch_failure_stamp")"
                        printf '%s\n' "$batch_fingerprint" > "$batch_failure_stamp"
                    fi
                    printf 'AGENT_ACTION: FIX_INTEGRATION\n'
                else
                    printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                fi
                exit 1
            fi
        fi
        original_asm_items="$(python3 "$state_tool" original-asm-items "$@")"
        while IFS= read -r original_symbol; do
            [[ -n "$original_symbol" ]] || continue
            if ! "$repo_root/conker" verify-original-asm "$original_symbol" --check; then
                printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
                exit 1
            fi
        done <<< "$original_asm_items"
        batch_tests_started=$SECONDS
        if ! run_python_tests -q -b; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        printf 'tests: %s passed in %ds\n' "${python_test_scope:-full suite}" "$((SECONDS - batch_tests_started))"
        if ! python3 "$state_tool" validate; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        if ! python3 "$state_tool" progress --check; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        if ! git -C "$repo_root" -c core.whitespace=cr-at-eol diff --check; then
            printf 'AGENT_ACTION: BLOCKED_TOOLING\n'
            exit 1
        fi
        rm -f "$batch_failure_stamp"
        printf 'Verified batch (%s): %s\n' "$batch_mode" "$*"
        printf 'AGENT_ACTION: BATCH_COMPLETE\n'
        ;;
    stop)
        require_docker_access
        if docker container inspect "$warm_container_name" >/dev/null 2>&1; then
            remove_warm_container
            printf 'Removed warm toolchain container %s.\n' "$warm_container_name"
        else
            printf 'No warm toolchain container is running for this checkout.\n'
        fi
        ;;
    prepare|build)
        build_started=$SECONDS
        build_assets=0
        build_refresh=0
        build_jobs="${CONKER_JOBS:-4}"
        profile_arguments=()
        while [[ $# -gt 0 ]]; do
            case "$1" in
                --assets) build_assets=1; shift ;;
                --refresh) build_refresh=1; shift ;;
                --jobs)
                    [[ $# -ge 2 ]] || die '--jobs requires a positive integer'
                    build_jobs="$2"; shift 2 ;;
                *) profile_arguments+=("$1"); shift ;;
            esac
        done
        configure_build_jobs "$build_jobs"
        if [[ ${#profile_arguments[@]} -eq 1 && "${profile_arguments[0]}" == "--all" ]]; then
            selected_profile=us
            python3 "$state_tool" setup-check --all
        else
            parse_profile_only "usage: ./conker $command [--profile us|--all] [--assets] [--refresh] [--jobs N]" ${profile_arguments[@]+"${profile_arguments[@]}"}
            python3 "$state_tool" setup-check --profile "$selected_profile"
        fi
        build_mode=original
        [[ "$build_assets" == 0 ]] || build_mode=rebuilt
        timing=(python3 scripts/build_timing.py --profile "$selected_profile" --mode "$build_mode")
        if [[ "$command" == "build" && "$selected_profile" == "us" ]]; then
            run_in_container_libultra "${timing[@]}" --stage sdk -- make --jobs "$build_jobs" profile-libs PROFILE=us
        fi
        run_in_container "${timing[@]}" --stage "$command" -- make --jobs "$build_jobs" "$command" PROFILE="$selected_profile" ASSETS="$build_assets" REFRESH="$build_refresh"
        printf 'TIMING %s/%s %s including setup, SDK and Docker: %ss\n' "$selected_profile" "$build_mode" "$command" "$((SECONDS - build_started))"
        ;;
    m2c-context)
        parse_profile_and_value "usage: ./conker m2c-context [--profile us] <source.c>" "$@"
        ensure_warm_container >&2
        run_in_warm_container python3 scripts/m2c_context.py "$selected_profile" "$selected_value"
        ;;
    m2c)
        parse_profile_and_value "usage: ./conker m2c [--profile us] <work-item-id>" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_host_mips_to_c "$selected_profile" "$selected_value" --auto-overlay
        ;;
    diff)
        if [[ "${1:-}" == "--watch" ]]; then
            shift
            parse_profile_and_value "usage: ./conker diff --watch [--profile us] <work-item-id>" "$@"
            if [[ ! -t 0 || ! -t 1 ]]; then
                printf '%s\n' 'error: diff --watch requires an interactive terminal; use finish for a noninteractive edit loop.' >&2
                printf 'AGENT_ACTION: USE_FINISH_LOOP\n'
                exit 2
            fi
            python3 "$state_tool" setup-check --profile "$selected_profile"
            run_in_container_interactive python3 scripts/diff.py "$selected_profile" "$selected_value" --auto-overlay --watch
        elif [[ "${1:-}" == "--record" ]]; then
            shift
            parse_profile_and_value "usage: ./conker diff --record [--profile us] <work-item-id>" "$@"
            verify_and_record_match
        else
            parse_profile_and_value "usage: ./conker diff [--profile us] <work-item-id>" "$@"
            python3 "$state_tool" setup-check --profile "$selected_profile"
            run_in_container python3 scripts/diff.py "$selected_profile" "$selected_value" --auto-overlay
        fi
        ;;
    objdiff)
        python3 scripts/objdiff.py "$@"
        ;;
    objdiff-report-prepare)
        configure_build_jobs || exit $?
        python3 "$state_tool" setup-check --profile us
        python3 "$state_tool" progress --check
        run_in_container_libultra make --silent --jobs "$build_jobs" profile-libs PROFILE=us
        run_in_container_libultra make --silent --jobs "$build_jobs" game-libs
        run_in_container python3 scripts/objdiff_report.py prepare "$@"
        ;;
    objdiff-prepare)
        python3 "$state_tool" setup-check --profile us
        run_in_container python3 scripts/objdiff.py prepare "$@"
        ;;
    first-diff)
        diff_assets=()
        profile_arguments=()
        for argument in "$@"; do
            if [[ "$argument" == "--assets" ]]; then diff_assets=(--assets)
            else profile_arguments+=("$argument"); fi
        done
        parse_profile_only "usage: ./conker first-diff [--profile us] [--assets]" ${profile_arguments[@]+"${profile_arguments[@]}"}
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_in_container python3 scripts/first_diff.py "$selected_profile" ${diff_assets[@]+"${diff_assets[@]}"}
        ;;
    mupen)
        ensure_mupen_image
        if [[ $# -eq 1 && "$1" == "--help" ]]; then
            run_in_container /usr/local/bin/conker-mupen64plus --help || {
                status=$?
                # Mupen64Plus 2.6.0 reports help with status 1.
                [[ $status -eq 1 ]] || exit "$status"
            }
            exit 0
        fi
        [[ -t 0 && -t 1 ]] || die "mupen requires an interactive terminal"
        python3 "$state_tool" setup-check --profile us
        run_in_container_interactive /usr/local/bin/conker-mupen64plus \
            --noosd --nospeedlimit --debug --emumode 1 \
            --gfx dummy --audio dummy --input dummy --rsp mupen64plus-rsp-hle \
            "$@" roms/baserom.us.z64
        ;;
    mupen-trace)
        [[ $# -ge 1 ]] || die "usage: ./conker mupen-trace --spec <path> --output <build-path> [options]"
        python3 "$state_tool" setup-check --profile us
        trace_software_renderer=0
        for trace_argument in "$@"; do
            [[ "$trace_argument" == -- ]] && break
            [[ "$trace_argument" == --software-renderer ]] && trace_software_renderer=1
        done
        ensure_mupen_image
        if [[ "$trace_software_renderer" == 1 ]]; then
            ensure_mupen_software_image
        fi
        run_in_ephemeral_container python3 scripts/mupen_trace.py record "$@"
        ;;
    asset-read-watch)
        [[ $# -ge 1 ]] || die "usage: ./conker asset-read-watch --output <build-path> [options]"
        python3 "$state_tool" setup-check --profile us
        watch_headless=0
        for watch_argument in "$@"; do
            [[ "$watch_argument" == --headless ]] && watch_headless=1
        done
        ensure_mupen_image
        if [[ "$watch_headless" == 0 ]]; then
            ensure_mupen_software_image
        fi
        run_in_ephemeral_container python3 scripts/asset_read_watch.py "$@"
        ;;
    game-asm)
        parse_profile_only "usage: ./conker game-asm [--profile us]" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_in_container make game-asm GAME_REFERENCE_PROFILE="$selected_profile"
        ;;
    game-index)
        [[ $# -eq 0 ]] || die "usage: ./conker game-index"
        python3 "$state_tool" setup-check --all
        run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        python3 "$state_tool" game-index
        ;;
    register-game)
        [[ $# -eq 6 ]] || die "usage: ./conker register-game --id <id> --us <symbol> --source <path>"
        python3 "$state_tool" setup-check --all
        run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        python3 "$state_tool" register-game "$@"
        ;;
    register-main)
        [[ $# -eq 6 ]] || die "usage: ./conker register-main --id <id> --us <symbol> --source <path>"
        python3 "$state_tool" setup-check --profile us
        if [[ ! -d "$repo_root/reference/us/asm" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        fi
        python3 "$state_tool" register-main "$@"
        ;;
    register-debugger)
        [[ $# -eq 6 ]] || die "usage: ./conker register-debugger --id <id> --us <symbol> --source <path>"
        python3 "$state_tool" setup-check --profile us
        if [[ ! -f "$repo_root/reference/us/asm/debugger/debugger.s" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        fi
        python3 "$state_tool" register-debugger "$@"
        ;;
    split-game-function)
        [[ $# -eq 6 ]] || die "usage: ./conker split-game-function --parent <id> --id <id> --us <symbol>"
        python3 "$state_tool" setup-check --all
        run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        python3 "$state_tool" split-game-function "$@"
        ;;
    correct-game-span)
        [[ $# -eq 1 ]] || die "usage: ./conker correct-game-span <id>"
        python3 "$state_tool" setup-check --all
        run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        python3 "$state_tool" correct-game-span "$@"
        ;;
    record-region-size)
        [[ $# -eq 5 ]] || die "usage: ./conker record-region-size <id> --profile <region> --size <bytes>"
        python3 "$state_tool" record-region-size "$@"
        ;;
    register-source-unit)
        [[ $# -gt 0 ]] || die "usage: ./conker register-source-unit [--overlay main|game|debugger] --source <path> (--function <id>...|--register-members) --us-start <offset> --us-end <offset> --evidence-kind <kind> --evidence-reference <reference> [--replace-unreviewed-source <path>]"
        python3 "$state_tool" setup-check --profile us
        registration_overlay=game
        previous_argument=""
        for argument in "$@"; do
            if [[ "$previous_argument" == "--overlay" ]]; then
                registration_overlay="$argument"
                break
            fi
            previous_argument="$argument"
        done
        if [[ "$registration_overlay" == "debugger" && ! -f "$repo_root/reference/us/asm/debugger/debugger.s" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        elif [[ "$registration_overlay" != "game" && ! -d "$repo_root/reference/us/asm" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        elif [[ "$registration_overlay" == "game" && ! -d "$repo_root/reference/game/us/asm" ]]; then
            run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        fi
        python3 "$state_tool" register-source-unit "$@"
        ;;
    withdraw-source-unit)
        [[ $# -eq 2 ]] || die "usage: ./conker withdraw-source-unit --source <path>"
        python3 "$state_tool" withdraw-source-unit "$@"
        ;;
    split-source-unit)
        [[ $# -eq 6 || $# -eq 8 || $# -eq 10 ]] || die "usage: ./conker split-source-unit --source <path> --new-source <path> --us-split <offset> [--completed-evidence <docs/evidence/...md> [--rodata-start <address>]]"
        python3 "$state_tool" setup-check --profile us
        split_source=""
        previous_argument=""
        for argument in "$@"; do
            if [[ "$previous_argument" == "--source" ]]; then
                split_source="$argument"
                break
            fi
            previous_argument="$argument"
        done
        if [[ ( "$split_source" == src/game/* || "$split_source" == src/done/game/* ) \
              && ! -d "$repo_root/reference/game/us/asm" ]]; then
            run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
        elif [[ "$split_source" != src/game/* && "$split_source" != src/done/game/* \
                && ! -d "$repo_root/reference/us/asm" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        fi
        if [[ " $* " == *" --completed-evidence "* ]]; then
            # A completed unit is split only when each half, compiled alone,
            # equals the ROM: that needs the project compiler.
            run_in_container_integrating python3 scripts/project_state.py split-source-unit "$@"
        else
            python3 "$state_tool" split-source-unit "$@"
        fi
        ;;
    merge-source-units)
        [[ $# -ge 6 && $(( $# % 2 )) -eq 0 ]] || die "usage: ./conker merge-source-units --source <first> --merge-source <next> [--merge-source <next>...] --evidence-reference <docs/evidence/...md>"
        python3 "$state_tool" setup-check --profile us
        merge_source=""
        previous_argument=""
        for argument in "$@"; do
            if [[ "$previous_argument" == "--source" ]]; then
                merge_source="$argument"
                break
            fi
            previous_argument="$argument"
        done
        if [[ "$merge_source" == src/game/* || "$merge_source" == src/done/game/* ]]; then
            if [[ ! -d "$repo_root/reference/game/us/asm" ]]; then
                run_in_container make game-asm GAME_REFERENCE_PROFILE=us >&2
            fi
        elif [[ ! -d "$repo_root/reference/us/asm" ]]; then
            run_in_container make prepare-reference PROFILE=us >&2
        fi
        python3 "$state_tool" merge-source-units "$@"
        ;;
    retire-library-units)
        [[ $# -gt 0 ]] || die "usage: ./conker retire-library-units --evidence-reference <path> [--source <path>...]"
        # The guarded migration validates metadata against the new archive map;
        # ordinary setup-check still expects the old mixed units to map as C.
        python3 "$state_tool" retire-library-units "$@"
        ;;
    game-m2c)
        parse_profile_and_value "usage: ./conker game-m2c [--profile us] <work-item-id>" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_host_mips_to_c "$selected_profile" "$selected_value" --auto-overlay
        ;;
    _prepare-reference)
        parse_profile_only "internal usage: ./conker _prepare-reference [--profile us]" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_in_container make prepare-reference PROFILE="$selected_profile"
        ;;
    game-diff)
        parse_profile_and_value "usage: ./conker game-diff [--profile us] <work-item-id>" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_in_container python3 scripts/diff.py "$selected_profile" "$selected_value" --auto-overlay
        ;;
    game-build)
        configure_build_jobs || exit $?
        parse_game_build_options "usage: ./conker game-build [--profile us] [--refresh]" "$@"
        python3 "$state_tool" setup-check --profile "$selected_profile"
        run_in_container_libultra make --silent --jobs "$build_jobs" game-libs
        game_build_target=game-integrated
        if [[ "$refresh_game_build" == "true" ]]; then
            game_build_target=game-integrated-refresh
        fi
        run_in_container make --silent --jobs "$build_jobs" "$game_build_target" GAME_PROFILE="$selected_profile"
        ;;
    rzip-extract)
        profile_supplied=false
        for argument in "$@"; do
            if [[ "$argument" == "--profile" || "$argument" == --profile=* ]]; then
                profile_supplied=true
                break
            fi
        done
        if [[ "$profile_supplied" == "false" ]]; then
            set -- --profile us "$@"
        fi
        python3 scripts/rzip_extract.py "$@"
        ;;
    rzip-pack)
        python3 scripts/rzip_pack.py "$@"
        ;;
    font-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker font-assets <extract|pack|build|preview|verify> [options]"
        python3 scripts/font_assets.py "$@"
        ;;
    sprite-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker sprite-assets <build|recover>"
        run_in_container python3 scripts/sprite_build.py "$@"
        ;;
    duplicate-models)
        [[ $# -ge 1 ]] || die "usage: ./conker duplicate-models <build|recover>"
        run_in_container python3 scripts/duplicate_model_build.py "$@"
        ;;
    unreferenced-normal-models)
        [[ $# -ge 1 ]] || die "usage: ./conker unreferenced-normal-models <build|recover --entry N>"
        run_in_container python3 scripts/unreferenced_normal_model_build.py "$@"
        ;;
    direct-models)
        [[ $# -ge 1 ]] || die "usage: ./conker direct-models <build|recover> [--part ID]"
        run_in_container python3 scripts/direct_model_build.py "$@"
        ;;
    animation-clips)
        [[ $# -ge 1 ]] || die "usage: ./conker animation-clips <build|recover> [--part ID]"
        run_in_container python3 scripts/animation_clips_build.py "$@"
        ;;
    scene-volumes)
        [[ $# -ge 1 ]] || die "usage: ./conker scene-volumes <build|recover>"
        run_in_container python3 scripts/scene_volume_build.py "$@"
        ;;
    scene-fields)
        [[ $# -ge 1 ]] || die "usage: ./conker scene-fields <build|recover>"
        run_in_container python3 scripts/scene_field_build.py "$@"
        ;;
    animation-bank)
        [[ $# -ge 1 ]] || die "usage: ./conker animation-bank <build|recover> [--bank 0A]"
        run_in_container python3 scripts/animation_bank_build.py "$@"
        ;;
    animation-control)
        [[ $# -ge 1 ]] || die "usage: ./conker animation-control <build|recover --bank 0F>"
        run_in_container python3 scripts/animation_control_build.py "$@"
        ;;
    asset-directories)
        [[ $# -ge 1 ]] || die "usage: ./conker asset-directories <build|recover --part ID>"
        run_in_container python3 scripts/asset_directory_build.py "$@"
        ;;
    route-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker route-assets <build|recover> [--bank 10|19]"
        run_in_container python3 scripts/route_build.py "$@"
        ;;
    visibility-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker visibility-assets <build|recover>"
        run_in_container python3 scripts/visibility_build.py "$@"
        ;;
    script-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker script-assets <build|recover>"
        run_in_container python3 scripts/script_build.py "$@"
        ;;
    event-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker event-assets <build|recover>"
        run_in_container python3 scripts/event_build.py "$@"
        ;;
    mp3-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker mp3-assets <build-spectral|recover-spectral|recover-metadata|recover-metadata-padding|recover-cues|recover-stuffing|recover-layout|build-tables|recover-tables|extract|pack|build-bank|verify|cue-extract|cue-verify> [options]"
        if [[ "$1" == "build-tables" ]]; then
            shift
            run_in_container python3 scripts/mp3_table_build.py build-parts "$@"
        elif [[ "$1" == "build-spectral" ]]; then
            shift
            run_in_container python3 scripts/mp3_spectral_build.py build-parts "$@"
        elif [[ "$1" == "recover-spectral" ]]; then
            shift
            run_in_container python3 scripts/mp3_spectral_build.py recover "$@"
        elif [[ "$1" == "recover-cues" ]]; then
            shift
            run_in_container python3 scripts/mp3_cue_build.py recover "$@"
        elif [[ "$1" == "recover-metadata-padding" ]]; then
            shift
            run_in_container python3 scripts/mp3_metadata_padding_build.py recover "$@"
        elif [[ "$1" == "recover-metadata" ]]; then
            shift
            run_in_container python3 scripts/mp3_metadata_build.py recover "$@"
        elif [[ "$1" == "recover-stuffing" ]]; then
            shift
            run_in_container python3 scripts/mp3_stuffing_build.py recover "$@"
        elif [[ "$1" == "recover-layout" ]]; then
            shift
            run_in_container python3 scripts/mp3_layout.py recover "$@"
        elif [[ "$1" == "recover-tables" ]]; then
            shift
            run_in_container python3 scripts/mp3_table_build.py recover "$@"
        else
            python3 scripts/mp3_assets.py "$@"
        fi
        ;;
    audio-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker audio-assets <build-adpcm|recover-adpcm|build-sound-bank|recover-sound-bank|build-sequences|recover-sequence|build-layout|recover-layout|survey|extract|preview|sample-preview|soundtrack-preview|verify> [options]"
        if [[ "$1" == "build-adpcm" ]]; then
            shift
            run_in_container python3 scripts/adpcm_build.py build-parts "$@"
        elif [[ "$1" == "recover-adpcm" ]]; then
            shift
            run_in_container python3 scripts/adpcm_build.py recover "$@"
        elif [[ "$1" == "build-sound-bank" ]]; then
            shift
            run_in_container python3 scripts/sound_bank_build.py build-parts "$@"
        elif [[ "$1" == "recover-sound-bank" ]]; then
            shift
            run_in_container python3 scripts/sound_bank_build.py recover "$@"
        elif [[ "$1" == "build-sequences" ]]; then
            shift
            run_in_container python3 scripts/sequence_build.py build-parts "$@"
        elif [[ "$1" == "recover-sequence" ]]; then
            shift
            run_in_container python3 scripts/sequence_build.py recover "$@"
        elif [[ "$1" == "build-layout" ]]; then
            shift
            run_in_container python3 scripts/audio_bank17_layout_build.py build-parts "$@"
        elif [[ "$1" == "recover-layout" ]]; then
            shift
            run_in_container python3 scripts/audio_bank17_layout_build.py recover "$@"
        else
            python3 scripts/audio_assets.py "$@"
        fi
        ;;
    texture-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker texture-assets <extract|pack|build|verify|survey> [options]"
        if [[ "$1" == "build" ]]; then
            run_in_container python3 scripts/texture_assets.py "$@"
        else
            python3 scripts/texture_assets.py "$@"
        fi
        ;;
    model-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker model-assets <build-morphs|recover-morphs|build|recover|appearance|event-activation|alpha-frontier|batch|embedded-geometry|survey|extract|preview|atlas|activity|compose|materials|collision|coverage|scene-consumers|scene-assemblies|verify|validate|inspect|submitted|discover-submitted> [options]"
        if [[ "$1" == "build" ]]; then
            shift
            run_in_container python3 scripts/model_build.py build-parts "$@"
        elif [[ "$1" == "recover" ]]; then
            shift
            run_in_container python3 scripts/model_build.py recover "$@"
        elif [[ "$1" == "build-morphs" ]]; then
            shift
            run_in_container python3 scripts/model_morph_build.py build-parts "$@"
        elif [[ "$1" == "recover-morphs" ]]; then
            shift
            run_in_container python3 scripts/model_morph_build.py recover "$@"
        elif [[ "$1" == "alpha-frontier" ]]; then
            shift
            python3 scripts/model_character_alpha.py "$@"
        elif [[ "$1" == "event-activation" ]]; then
            shift
            python3 -m scripts.model_event_activation "$@"
        elif [[ "$1" == "appearance" ]]; then
            shift
            python3 -m scripts.model_appearance "$@"
        else
            python3 scripts/model_assets.py "$@"
        fi
        ;;
    hud-assets)
        [[ $# -ge 1 ]] || die "usage: ./conker hud-assets <survey|extract|preview|verify> [options]"
        python3 scripts/hud_assets.py "$@"
        ;;
    asset-correlate)
        python3 scripts/asset_correlate.py "$@"
        ;;
    beta-index)
        [[ $# -eq 0 || ( $# -eq 1 && "$1" == "--refresh" ) ]] || die "usage: ./conker beta-index [--refresh]"
        run_in_container python3 scripts/beta_index.py "$@"
        ;;
    library-audit)
        [[ $# -eq 0 || ( $# -eq 1 && "$1" == "--json" ) ]] || die "usage: ./conker library-audit [--json]"
        run_in_container python3 scripts/audit_library_boundaries.py "$@"
        ;;
    libultra)
        libultra_version=L
        if [[ $# -eq 2 && "$1" == "--version" ]]; then
            libultra_version="$2"
        elif [[ $# -ne 0 ]]; then
            die "usage: ./conker libultra [--version G|I|J|K|L]"
        fi
        case "$libultra_version" in
            G|I|J|K|L) ;;
            *) die "libultra version must be G, I, J, K, or L" ;;
        esac
        run_in_container_libultra make libultra ULTRALIB_VERSION="$libultra_version"
        ;;
    rsp)
        [[ $# -eq 0 ]] || die "usage: ./conker rsp"
        python3 "$state_tool" setup-check --profile us
        run_in_container make rsp
        ;;
    libultrare)
        [[ $# -eq 0 ]] || die "usage: ./conker libultrare"
        run_in_container_libultra make libultrare
        ;;
    *)
        die "unknown command '$command'. Run ./conker help."
        ;;
esac
