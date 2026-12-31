# Continuous integration

We use automatic public PR checks, local US verification before merge, and the
existing owner-approved ROM build after merge. Public PR jobs never receive a
ROM or private-storage credentials. There is no automated pre-merge ROM status.

## Public PR checks

The **PR validation** workflow exposes separate check rows:

| Check | What it establishes |
| --- | --- |
| Repository metadata | Valid function and source-unit inventories |
| Progress inventory check | Canonical inventories validate and every report renderer runs; nothing is written or compared |
| PR whitespace and prohibited files | Committed changes have clean whitespace; prohibited paths, binary outputs and ROM signatures are absent |
| Python tests and shell syntax | Tooling regression tests and entry-point syntax pass |
| Toolchain image and compiler smoke test | The public image builds and IDO/debugger installations work |
| US C compilation (no ROM) | Active tracked C compiles with pinned IDO; GLOBAL_ASM is omitted only from temporary copies |
| GitHub workflow syntax | Checksum-pinned actionlint validates repository workflows |
| All public PR checks passed | Every public job succeeded; failed, cancelled or skipped jobs fail the aggregate |

The compilation job checks out the pinned public ultralib submodule and mounts
only its headers read-only alongside the project sources. It does not require
ROM inputs or private credentials.

The two test jobs always run the full Python suite (`./conker test --host -v`
on the host and `./conker test -v` in the built image). The matching-relevant
subset that a local C-only `verify-batch` runs never replaces them.

The debugger UI's local glyph/string definitions are omitted only from its
temporary compile copy, using the source's existing typed `extern` declarations.
The allowlist names that exact source and include; other includes remain required.
Runtime builds still require the real generated asset definitions. Public CI
checks the C users, while the local ROM build and asset tests verify the data.

Disabled deferred candidates remain disabled. Compilation and metadata checks
are not instruction-match evidence. File hygiene catches common paths,
extensions and N64 signatures, not deliberately obfuscated data.

## Local US verification before merging

A contributor or maintainer uses their own US ROM and Docker. Contributors
without a ROM can submit a PR and ask a maintainer to perform these checks.
Review host-side scripts, build configuration and dependency changes before
running a contributor's checkout: the Docker wrapper itself runs on the host.

Configure the ROM once with `./conker setup --us /path/to/baserom.us.z64`.
For function changes, use the normal [contribution workflow](../CONTRIBUTING.md):

1. Run `./conker diff <function-id>` for the matched functions the change can
   reach, and `./conker finish <function-id>` for one you match again. Require
   independent full-span `CURRENT (0)`; `finish` adds the layout, progress and
   whitespace gates.
2. Run one `./conker verify-batch <function-ids...>` for the finished group.
   This checks clean integration, tests, metadata and progress; require
   `BATCH_COMPLETE`. It does not replace the individual focused checks.
   A batch whose only changes are C sources, headers, inventories, the game
   source map, docs or nonmatching assembly runs the matching-relevant test
   subset locally (see the [batch test scope](decompilation-workflow.md#test-scope-for-a-batch));
   tooling, asset or build-input changes and `--full-tests` run the full suite.
3. Record the tested commit, commands and concise results in the PR. Recheck
   relevant evidence after source, header, build-input or base changes.

For shared build/layout changes, also verify the applicable complete images:
`./conker build --all --assets` and `./conker game-build --profile us --refresh`.
Changes affecting asset reconstruction require local `./conker build --assets`
verification even when they only change tooling: this includes selectors,
packers, encoder contracts, asset layouts and shared build dependencies. Follow
[asset acceptance](../CONTRIBUTING.md#asset-and-build-changes), and record the
tested commit, command and byte-identical US ROM result. Default builds,
`finish`, `verify-batch` and public PR checks do not verify full ROM reconstruction.
If the contributor cannot run this check, a maintainer must complete it before
merge; the post-merge main workflow is not a substitute.

Other tooling-only changes need their relevant tests; documentation-only changes
do not require an empty function batch or asset build. US is active; EU/PAL does
not gate work.

Local evidence is a maintainer review requirement, not a GitHub-enforced ROM
check or an uploaded attestation. Do not attach ROMs, generated assembly,
objects or raw private build logs to a PR.

## Required checks and reviews

The main ruleset requires **All public PR checks passed** from GitHub Actions
and an up-to-date branch. This aggregate still depends on every public job.
No private verifier status is required. Workflow changes do not change the
repository ruleset.

Keep the current zero-required-review policy until another eligible maintainer
joins. Then add another appropriate code owner and enable the desired fresh
second-person and code-owner reviews. Authors cannot approve their own PR.

CODEOWNERS assigns reviewers; it does not prevent contributors or tools from
editing or committing progress inventories. Review requests use the base
branch's CODEOWNERS. See [GitHub's documentation](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-code-owners).

## Approved main ROM verification

The existing **Post-merge US verification and progress** workflow runs on main
pushes or manual dispatch from main. Its check is **Approved main — US build and
decomp.dev report**. It checks out the event's exact commit and uses the
`rom-verification` environment, restricted to main with owner approval.
The approval trusts that commit's workflow, scripts and dependencies; it does
not turn arbitrary contributor code into safe code. Do not extend this job to
PR refs or add a privileged `pull_request_target` trigger.

Configure these environment secrets without committing private repository names:

- `ROM_ASSETS_REPOSITORY`: the private ROM storage repository's owner/name.
- `ROM_ASSETS_READ_TOKEN`: an expiring token with Contents: read on that storage only.

Runs share the `protected-rom-verification` concurrency group with
`cancel-in-progress` enabled: a newer push to main cancels an earlier run that
is still queued, waiting for the environment approval or already building.
After a burst of merges only the latest main commit is verified, so the
decomp.dev report reflects the newest commit rather than every merge in turn,
and a superseded commit never produces its own report. A manual dispatch from
main joins the same group. Re-run the workflow for an intermediate commit only
by dispatching it while no newer push is pending.

The workflow prepares the public toolchain before fetching private inputs.
When `./conker toolchain-inputs-check` passes, that is, the lock's
`container_image.inputs_sha256` matches the checkout's hashed toolchain inputs,
it pulls the pinned `repository@digest` image for linux/amd64 and tags it as
`$CONKER_IMAGE`; otherwise (inputs changed since the published image, no hash
recorded, or the registry unavailable) it builds the image locally from the
checkout as before. The step log states which path it took. The job then checks
out only the US ROM without persisting credentials, and runs `./conker build --all --assets`
and `./conker objdiff report`. Report preparation validates linked targets for
the tracked main/game/debugger US CPU-code and initialized-data ranges, plus the
rebuilt assets; it reuses the build's verified asset receipts instead of encoding
every asset a second time (see [rebuilt asset receipts](objdiff.md#rebuilt-asset-receipts)). Only
`build/us/objdiff-report/report.json` is
uploaded as `us_report`, retained for 90 days. No ROM, assembly or object file is
an artifact. Cleanup stops the toolchain and removes the private checkout and
copied ROM; remaining generated files disappear with the disposable hosted runner.

Build/report failures block report publication. They occur after merge and
cannot retroactively prevent it; maintainers must handle the failure promptly.
See the [objdiff guide](objdiff.md#scope) for coverage limits.

This workflow needs only `contents: read` and makes no repository commits.
decomp.dev imports `us_report` from completed default-branch push runs and
attributes it to that run's source SHA; a manual `workflow_dispatch` is not
guaranteed to refresh it.

## Naming badges

The **Naming badges** workflow runs on main pushes, or by hand from main. It runs
`scripts/naming_progress.py` and replaces the `badges` branch with one commit that holds
the three JSON files for functions, globals and GAME files. The README badges
read them through shields.io. The publishing job has
`contents: write`, the only workflow job that does, because it pushes that branch. It
uses no ROM, no secret beyond the run's own token and no pull request code. Do not add a
pull request trigger to it. The badges can lag main by a few minutes of caching.

## Toolchain and reporting

**Publish toolchain** runs only on main and records the immutable registry
digest in its job summary, together with the hash of the toolchain inputs it
built (`scripts/toolchain_inputs.py hash`: the files that trigger the workflow,
sorted, each as path, NUL and contents; the lock itself is hashed without its
`container_image` record so recording a new image never changes the hash). To
pin the new image, run the `record` command from the summary in a checkout with
the same toolchain inputs; it writes `container_image.digest`, `repository` and
`inputs_sha256` to `toolchain/tools.lock.json` and refuses a hash the checkout
does not reproduce. `./conker toolchain-inputs-check` reports whether the lock
still matches the checkout; a mismatch (or a lock without the hash) only makes
post-merge verification rebuild the image locally until the pin is updated.
Verify anonymous availability and compiler/build
compatibility before changing `toolchain/tools.lock.json`. A local Docker image
ID is not necessarily a retrievable registry digest. Runtime containers disable
networking, use a read-only root, drop capabilities and mount ROM inputs read-only.
The build context allowlist excludes private inputs and generated outputs.

After the approved-main report succeeds, a repository administrator can register
the US report at [decomp.dev project management](https://decomp.dev/manage/new).
Uploading the artifact alone does not register the project. Report coverage is
tracked US CPU code, initialized CPU data and the rebuilt font, excluding other
stored assets, BSS,
other boot code and RSP microcode; see the
[official integration guide](https://decomp.wiki/tools/decomp-dev).
