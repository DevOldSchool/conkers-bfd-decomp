# US flat textures read by their measured row pitch

Evidence record for `scripts/texture_row_pitch.py` and the `PITCH_FORCED` rows of
`scripts/texture_authored_chains.py` (2026-12-23). US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. IDs are runtime resource IDs.

59 flat resources, **100,819 stored bytes**, are rebuilt from PNG sources: 49 single
images (90,630 bytes) and ten authored mip chains (10,189 bytes). No code that
selects any of them was found, so the claim is the complete stored source image
only. Single images rest on maintainer RULING 1 (reviewed format contract) or
RULING 7 (image review); the chains rest on RULING 6.

## What was missing

Every stream already re-encoded with zlib level 9 or GNU gzip 1.12. Earlier
rounds refused these resources because two widths looked plausible. They compared
vertical smoothness, which cannot reject a double-width reading of a tiling picture.

## Row pitch

Stored odd rows have the two halves of each 64-bit TMEM word exchanged (each
128-bit pair for RGBA32). For every stored word the joins inside it, and to the
next word, cost less either as stored or exchanged. That sign alternates exactly
once per row, so its period is the row pitch.

`row_pitch` admits a committed width only if:

- its agreement (signed share of all join evidence) is the strict best of every
  other pitch and of linear storage;
- the agreement is at least 2/5;
- the row-by-row sign test has probability at most 2^-10.

**It proves width, not format.** 19 of the 23 image-review payloads of the first
draft also pass in another format of the same row bytes.

Calibration on consumer-proven textures (every third CI8, all others): 1,803
widths right, 1 wrong, no verdict for the rest. The wrong one is 4497
(`cpu-grid-storage`, IA8 24x64, measured as width 8). It ran before the 2/5 floor
was added. An independent reviewer's sample of the landed tables gave 98 of 104
true widths and no wrong one; random noise reached at most 0.362 in 1,200 trials.

## Format

| Kind | Rule | Limits |
| --- | --- | --- |
| `rgba16-opaque-alpha`, `rgba32-opaque-alpha` | landed storage properties of `texture_structured_sources` | as recorded there |
| `ci8-palette-domain` | N pixel values, N distinct words in the used TLUT slots, one filler word in all unused slots | holds for 3,518 of 3,535 classified CI8 textures and for none of 108,166 windows cut from other formats; it also holds for 834, classified `rgba16-proven` 32x16, which may itself be CI8 |
| `image-review` | RULING 7: an independent reviewer found every alternative reading visibly wrong | per resource, bound to the payload SHA-1 and to a sealed table in the tests |

I4, I8 and IA8 rows must also pass `nibble_evidence`, which measures the mean
low-nibble change where the high nibble changes, and how well the low nibble fits
midway between its neighbours compared with its own high nibble. Consumer-proven,
single-level textures with at least 64 steps:

| Format | Images | Step | Lowest midpoint ratio | Admitted when |
| --- | ---: | --- | ---: | --- |
| I8 | 98 | 3.93 to 9.53 | 0.901 | step at least 5, ratio above 0.8 |
| IA8 | 101 | 0 to 4.79 | 0.97 | step at most 3, ratio above 0.8 |
| I4 | 61 | 0.52 to 9.03 | 0.64 | ratio at most 0.8 |

The check only contradicts readings. An I8 image posterised to 16 levels, or I4
texels read as bytes, can look like IA8; the image review excludes those.

## Review

An independent adversarial reviewer rendered each reading against RGBA32,
RGBA16, IA16, I8, IA8, I4 and IA4, plus indexed ones where the size allows.

- 2655 and 3303 were first committed as I8. The reviewer showed they are IA8
  and they were corrected. The nibble check exists because of this.
- 97 and 356 look coherent as half-width I8; the midpoint ratio (0.646, 0.711)
  shows separate 4-bit texels.
- 1819 has a marginal step (2.95). It is admitted because, of 222 texels at 0x10
  or above, the low nibble is below the high one in 2 and is F in 73: a saturated
  alpha mask around a dimmer drop. The tests pin these counts.
- 3775 was refused: its descriptor `80091858` declares and uploads 64x64 only
  ([remaining consumers](us_texture_remaining_consumers.md)).
- 3580 and 4179 are likely I4 and I8, but only 135 and 185 texels decide it.

This supersedes the "double width also plausible" refusals of 739, 795, 797, 865,
3185, 3379-3382, 4262, 4642, 4643 and 7220-7222 in earlier records. 3425 was
held by maintainer RULING 5 for the same reason; the maintainer ruling of
2026-12-23 lifts that hold for this texture on its measured width (63 of 63
rows, agreement 0.842, next pitch 0.011) and it was added after the validation below.

## Single images

Next pitch is the best other width. Pictures are described up to vertical
orientation; the PNGs use the family's bottom-left origin.

| ID | Stored | Reading | Kind | Rows agreeing | Agreement | Next pitch | Encoder | Picture |
| ---: | ---: | --- | --- | ---: | ---: | --- | --- | --- |
| 1 | 2,202 | RGBA32 64x16 | image-review | 16/16 | 0.606 | 128: 0.122 | zlib | grey streaks with one red, one blue, one black and one yellow marker texel block |
| 97 | 2,389 | I4 128x64 | image-review | 64/64 | 0.966 | 32: 0.043 | zlib | carved wooden drawer front |
| 356 | 2,881 | I4 64x128 | image-review | 116/121 | 0.788 | 1024: 0.040 | zlib | horned stone relief |
| 470 | 2,186 | RGBA32 32x32 | image-review | 32/32 | 0.804 | 4: 0.068 | zlib | white concentric motion arcs with soft alpha |
| 734 | 971 | RGBA16 32x30 | image-review | 30/30 | 0.945 | 96: 0.270 | zlib | blue controller A button (upright in stored row order, inverted in the PNG) |
| 739 | 1,536 | IA16 32x32 | image-review | 29/29 | 1.000 | 128: 0.032 | zlib | soft white cloud puff |
| 752 | 960 | I8 32x44 | image-review | 43/43 | 0.931 | 8: 0.059 | zlib | three soft dim grey crescents and a vertical band |
| 794 | 2,933 | RGBA16 64x32 | rgba16-opaque-alpha | 31/31 | 0.488 | 256: 0.041 | zlib | orange-brown wall with a dark dripping edge |
| 795 | 3,062 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.848 | 16: 0.040 | zlib | lamp glow on the 794 wall with three dark arches |
| 796 | 2,596 | RGBA16 64x32 | rgba16-opaque-alpha | 31/32 | 0.477 | 256: 0.029 | zlib | the 794 wall without the glow |
| 797 | 2,742 | RGBA16 64x32 | rgba16-opaque-alpha | 30/32 | 0.724 | 32: 0.045 | zlib | the 795 arches without the glow |
| 865 | 3,600 | RGBA16 32x64 | rgba16-opaque-alpha | 61/64 | 0.758 | 64: 0.024 | zlib | brown bark with grass along one short edge |
| 899 | 1,570 | CI8 48x44 | ci8-palette-domain | 44/44 | 0.805 | 96: 0.065 | zlib | brass gong, 44 visible columns |
| 979 | 1,660 | CI8 48x44 | ci8-palette-domain | 44/44 | 0.819 | 16: 0.495 | gzip | riveted steel plate, 44 visible columns |
| 1354 | 621 | RGBA16 44x44 | image-review | 44/44 | 0.975 | 4: 0.250 | zlib | red crosshair in a circle, clean alpha bit |
| 1532 | 2,170 | CI8 48x44 | ci8-palette-domain | 44/44 | 0.952 | 16: 0.153 | zlib | orange and purple snail shell, 44 visible columns |
| 1819 | 335 | IA8 16x64 | image-review | 46/46 | 0.969 | 32: 0.006 | gzip | dim drop under a brighter, saturated alpha mask (pinned nibble counts) |
| 1877 | 496 | CI8 16x32 | ci8-palette-domain | 32/32 | 1.000 | 64: 0.126 | zlib | dark turned metal post |
| 2655 | 1,206 | IA8 64x64 | image-review | 64/64 | 0.993 | 8: 0.038 | zlib | corner glow; its alpha is separate diagonal streaks |
| 2656 | 2,346 | I8 64x64 | image-review | 64/64 | 0.979 | 8: 0.014 | zlib | smooth diagonal light streaks |
| 2658 | 1,497 | IA8 64x64 | image-review | 61/63 | 0.855 | linear: 0.040 | zlib | dark opaque bars over translucent broken glass |
| 2832 | 1,206 | RGBA32 32x32 | image-review | 13/13 | 0.968 | linear: 0.123 | zlib | gold crown-shaped splash ring; alpha follows the ring |
| 2986 | 1,657 | RGBA16 32x44 | image-review | 43/43 | 0.984 | 352: 0.079 | gzip | brown leaf with veins |
| 2987 | 1,696 | RGBA16 32x44 | image-review | 43/43 | 0.984 | 352: 0.080 | zlib | green leaf with the 2986 veins |
| 3079 | 970 | CI8 32x64 | ci8-palette-domain | 64/64 | 0.999 | 8: 0.028 | zlib | pink fold with one red edge |
| 3185 | 3,141 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.745 | 16: 0.055 | zlib | grey-green metal panel between a light edge and a dark groove |
| 3300 | 2,854 | RGBA32 32x32 | image-review | 32/32 | 0.999 | 128: 0.067 | zlib | white streaks with soft alpha |
| 3303 | 366 | IA8 32x32 | image-review | 32/32 | 0.968 | linear: 0.063 | zlib | white streaks like 3300, separate intensity and alpha |
| 3379 | 2,455 | RGBA16 64x32 | rgba16-opaque-alpha | 31/32 | 0.598 | 8: 0.014 | zlib | grey stone tiles with square joints |
| 3380 | 2,530 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.707 | 4: 0.031 | zlib | grey stone tiles, continues 3379 |
| 3381 | 2,402 | RGBA16 64x32 | rgba16-opaque-alpha | 31/32 | 0.476 | 128: 0.020 | zlib | the 3379 tiles in orange light |
| 3382 | 2,412 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.574 | 4: 0.023 | zlib | the 3380 tiles in orange light |
| 3425 | 2,673 | RGBA16 32x64 | rgba16-opaque-alpha | 63/63 | 0.842 | 4: 0.011 | zlib | vertical wood grain |
| 3568 | 1,363 | CI8 48x44 | ci8-palette-domain | 44/44 | 0.926 | 16: 0.512 | zlib | orange field with a black hole and a diagonal slit, 44 visible columns |
| 3738 | 283 | CI8 16x16 | ci8-palette-domain | 16/16 | 1.000 | 128: 0.039 | zlib | blue-grey tube |
| 3739 | 545 | CI8 32x16 | ci8-palette-domain | 16/16 | 0.812 | linear: 0.005 | zlib | the 3738 tube with a blue end |
| 4033 | 707 | CI8 32x32 | ci8-palette-domain | 32/32 | 1.000 | 64: 0.015 | zlib | grey ribbed barrel shape on transparent black |
| 4102 | 882 | I8 32x32 | image-review | 32/32 | 0.836 | 512: 0.052 | zlib | grey plaster with a light left edge |
| 4194 | 1,179 | I8 64x64 | image-review | 63/64 | 0.993 | 256: 0.005 | gzip | white square with soft dark edges |
| 4262 | 2,908 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.894 | linear: 0.052 | zlib | round yellow pebbles in shadow |
| 4642 | 2,766 | RGBA32 32x32 | rgba32-opaque-alpha | 32/32 | 0.896 | 8: 0.044 | zlib | curled brown fur |
| 4643 | 1,240 | RGBA16 32x32 | rgba16-opaque-alpha | 32/32 | 0.792 | 256: 0.043 | zlib | rippled sand |
| 7220 | 2,477 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.917 | 8: 0.038 | zlib | blue veined surface |
| 7221 | 2,412 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.913 | 256: 0.052 | zlib | the 7220 surface, second section |
| 7222 | 2,434 | RGBA16 64x32 | rgba16-opaque-alpha | 32/32 | 0.892 | 4: 0.074 | zlib | the 7220 surface, third section |
| 7258 | 1,565 | IA8 64x64 | image-review | 64/64 | 0.931 | 128: 0.046 | zlib | cobweb corner; transparent background |
| 7259 | 1,002 | RGBA32 16x16 | image-review | 16/16 | 0.940 | 8: 0.093 | zlib | yellow swirl, soft alpha |
| 7694 | 2,078 | RGBA32 32x32 | image-review | 32/32 | 0.953 | 4: 0.064 | gzip | wire mesh, alpha follows the wires |
| 7704 | 2,468 | RGBA32 32x32 | image-review | 32/32 | 0.949 | 4: 0.061 | zlib | pink and red gore; alpha follows the shapes |

## Authored mip chains

The width of level 0 is measured with the same test; with it, the payload size
admits exactly one level table. "Size alone" counts the tables without it. The
levels do not regenerate, so each is its own PNG ([RULING 6 record](us_texture_authored_chains.md)).

| ID | Stored | Format | Level 0 | Levels | Rows agreeing | Agreement | Next pitch | Size alone | Encoder |
| ---: | ---: | --- | --- | ---: | ---: | ---: | --- | ---: | --- |
| 980 | 1,174 | CI8 | 64x16 | 3 | 16/16 | 0.980 | linear: 0.063 | 4 | zlib |
| 981 | 1,167 | CI8 | 64x16 | 3 | 16/16 | 0.996 | 32: 0.025 | 4 | zlib |
| 982 | 1,037 | CI8 | 64x16 | 3 | 16/16 | 0.996 | 512: 0.060 | 4 | zlib |
| 1181 | 1,431 | CI8 | 32x32 | 4 | 32/32 | 0.968 | 64: 0.036 | 1 | zlib |
| 1258 | 304 | CI4 | 32x32 | 4 | 27/30 | 0.774 | 64: 0.085 | 1 | zlib |
| 1630 | 1,208 | CI4 | 32x64 | 4 | 61/62 | 0.893 | 128: 0.037 | 1 | zlib |
| 1696 | 597 | CI8 | 16x32 | 3 | 27/32 | 0.853 | 128: 0.136 | 7 | zlib |
| 1860 | 818 | CI8 | 8x64 | 2 | 46/63 | 0.456 | 64: 0.057 | 4 | zlib |
| 1971 | 1,134 | CI8 | 64x16 | 3 | 16/16 | 0.977 | linear: 0.067 | 4 | zlib |
| 7663 | 1,319 | CI4 | 32x64 | 5 | 52/62 | 0.764 | 16: 0.007 | 1 | zlib |

1706 stays raw: its size admits three tables and its level-0 rows give no pitch.

## Not rebuilt

29 flat resources (7,627 bytes) remain; see
[us_unreconstructed_storage.md](us_unreconstructed_storage.md).

## Validation (2026-12-23)

Tested at `45c78283` (the commits after it change documentation only).

- `./conker build --assets`: the rebuilt US ROM has SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`, equal to the original (688 s).
- Texture, objdiff, asset-build and archive test files pass on the host.
- `./conker progress check` and `git diff --check` pass.
- Later the same day, with 3425 added: the full suite and `./conker objdiff report`
  pass at `a3f88670`; flat unreconstructed is 7,627 bytes
  ([validation](us_unreconstructed_storage.md)).
