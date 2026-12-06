# Documentation

This index separates newcomer setup, contribution rules, operational workflows,
asset research, and historical evidence. Start with the shortest guide that
matches the work you intend to do.

## Getting started

- [Project overview and quick start](../README.md) introduces the active target
  and the minimum local setup.
- [Contributing](../CONTRIBUTING.md) defines the clean-room, review, and
  verification requirements for accepted changes.
- [Clean-room bootstrap](bootstrap.md) documents ROM validation, the raw
  byte-identical baseline, and the active and future regional profiles.
- [Cloud matching and reset recovery](cloud-matching.md) gives dot and other
  contributors a reproducible cloud setup, isolated parallel workflow, and
  verified checkpoint/push procedure.
- [Continuous integration](ci.md) explains public checks and protected
  full-ROM verification.

## Code decompilation

- [Decompilation workflow](decompilation-workflow.md) is the command guide for
  selecting functions, producing C candidates, running focused diffs,
  registering source units, integrating them, and verifying a batch.
- [IDO register allocation reference](ido-register-allocation.md) gives the
  compiler-source citations and experiments behind the workflow's register
  allocation model and the `probe --regalloc` report.
- [Code rules](code-rules.md) is the code-rule profile: what matched C must look
  like to count as matched under the rules, and the `./conker rules` checker.
- [Matching automation](automation.md) covers authorized bounded runs, saved outcomes,
  full scans, recovery and maintainer validation.
- [Unattended matching rounds](automation-routines.md) covers the scheduled round driver,
  the independent review and the auto-merge policy.
- [Objdiff comparison](objdiff.md) documents the optional comparison pilot and its limits.
- [Runtime tracing](runtime-tracing.md) covers the pinned Mupen64Plus debugger
  used when static code or display-list evidence cannot identify a consumer.
- [Library track](library-track.md) records Nintendo 64 library boundary work,
  archive integration, and the associated commands.
- [Decompilation progress](progress.md) defines the progress metric and how to
  read it locally.

## Assets and research

- [Research evidence index](evidence/README.md) groups boundary, matching, library,
  asset and runtime proof records into topic folders with complete indexes.
- [Asset evidence](evidence/assets/README.md) routes model, material, naming,
  audio and interface research. [Naming confidence](evidence/assets/naming/model_name_confidence_review.md)
  separates exact ROM source identity from unconfirmed semantic labels.
- [Local soundtrack listening and naming](soundtrack-preview.md) renders game-sample
  music previews with stable IDs, qualified album comparison leads and naming drafts.
  The [album correspondence review](evidence/assets/audio/us_album_correspondences.md)
  retains all 45 supplied entries, qualified candidates and unresolved reasons.
- [RZIP and asset extraction](rzip-assets.md) documents the ROM asset layout,
  extraction commands, proven audio, texture, interface, and model formats, and
  their evidence boundaries.
- [Model appearance extraction](model-appearance.md) covers guarded ROM materials,
  explicit capture-scoped presets, diagnostics, coverage and their proof limits.
- [Resumable model batches](model-batches.md) coordinates corpus refresh, review
  and current blocker reporting.
- [Future asset editing and recomp integration](asset-editing.md) describes the
  reversible editing commands and what can or cannot yet be inserted safely.
- [Asset extraction roadmap](asset-roadmap.md) tracks completed format work and
  the unresolved research frontier.
- [Retail debugger overlay](evidence/debugger/us_debugger_overlay.md) records the
  loader-proven US image, provisional C bases, and unresolved runtime storage.
- [Beta evidence](beta-evidence.md) explains how debug and ECTS material may be
  used without treating it as US match or source-boundary proof.

## Keeping guides focused

Keep contributor rules in `CONTRIBUTING.md`, agent-specific operating instructions
in `AGENTS.md`, and command behavior in the relevant workflow/reference guide.
Link to those owners instead of copying whole procedures. Keep claim-specific
proofs in `docs/evidence/` and per-task progress/retry logs in local attempt ledgers.
Active guides should explain how to use a capability and link to its proof.
The asset roadmap owns the dated asset-status summary. Keep general guides here;
put claim-specific records and companion data in the relevant evidence topic.
Follow the [evidence filing and relocation rules](evidence/README.md#maintaining-the-collection)
when adding or moving research.

## Sources of truth

- `progress/functions.json` is the canonical function-match inventory.
- `progress/source_units.json` records reviewed source boundaries and
  integration state.
- `build/progress/` holds ignored generated reports; do not commit them.
  Public progress comes from the decomp.dev US objdiff report.
- `docs/evidence/` contains scoped research records. Evidence documents support
  a claim but do not themselves mark a function or source unit complete.
- Generated assembly, extracted assets, and build products are ignored local
  output and are not completion markers.

Use the supported `./conker` commands for inventory and generated-document
changes instead of editing generated files or canonical JSON by hand.
