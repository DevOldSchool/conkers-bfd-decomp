# Draft PR text: rebuild the last provable asset storage

Branch `feature/asset-storage-39291d`, from main `f8d461e6`. Not pushed.

## What changes

- **59 flat textures (100,819 stored bytes)** build from PNG sources. The stored
  odd-row word exchange measures each texture's row width, which settles the
  round-44 "double width also plausible" refusals
  ([record](us_texture_row_pitch.md)). 49 single images and ten authored mip
  chains; rulings 1, 6 and 7, and the ruling of 2026-12-23 for texture 3425.
- **Five more ranges (2,864 bytes)** build from typed sources under the maintainer
  ruling of 2026-12-23: the bank18 morph target (785), bank09 entry 447 (738),
  the unplayed frames of two bank02 clips (735), bank0E spawn list 14 (374) and
  the bank17 gaps between sequences (232). Each source names what no code reads.
- **A map of all 131,325 bytes** that were unreconstructed, with a label and a
  reason per range ([record](us_unreconstructed_storage.md)). 27,642 bytes
  remain: 18,332 that no code reads, 8,709 blocked, 601 unknown.

Predicted Data gain: +103,683 matched bytes (not yet measured by the report).

## Checks

- Independent adversarial review of the 58 first textures: three passes, two
  formats corrected, three rows refused and left raw.
- `./conker build --assets` at `45c78283` reproduced the ROM (SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`).
- Host test files for every touched family pass.

## Not done yet

- Independent review of the six ruling items (3425 and the five bank ranges).
- At the tip: `./conker build --assets`, the full Docker suite and
  `./conker objdiff report`. Results, if the queued run finished, are in
  `build/us/manual-attempts/asset-storage/gates/status.txt` (not committed).

## Notes for existing checkouts

Input bundles written before this change need recovery for bank0E spawn records
(format v2) and the two bank02 residual clip folders. The bank09 entry 447
bundle migrates by itself when unedited.

🤖 Generated with [Claude Code](https://claude.com/claude-code)
