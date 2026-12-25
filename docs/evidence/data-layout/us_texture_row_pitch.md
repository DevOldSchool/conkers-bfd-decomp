# US flat textures read by their measured row pitch

Evidence record for `scripts/texture_row_pitch.py` and the `PITCH_FORCED` rows of
`scripts/texture_authored_chains.py` (2026-12-23). US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. IDs are runtime resource IDs.
It also covers `scripts/texture_pinned_sources.py` and `scripts/texture_pinned_storage.py`:
the [rows of the ruling of 2026-12-24](#rows-of-the-ruling-of-2026-12-24),
[1692](#flat-1692-ruling-of-2026-12-25) and the
[eight resources](#eight-more-resources-ruling-of-2026-12-25) of 2026-12-25.

61 flat resources, **101,594 stored bytes**, are rebuilt from PNG sources by the
measured row pitch: 51 single
images (91,405 bytes) and ten authored mip chains (10,189 bytes). No code that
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
  ([remaining consumers](us_texture_remaining_consumers.md)). Approved 2026-12-24;
  this reverses that refusal ([below](#rows-of-the-ruling-of-2026-12-24)).
- 4179 was held because only 185 rim texels separate I8 from IA8 or IA16. That
  understated the evidence: it meets the rules above as they stand (61 of 61 rows,
  low-nibble step 6.67). The landed rules do not test IA16; against it speak that
  none of the 148 byte pairs holding a rim value has two equal bytes, and that as
  IA16 32x64 the round disc would be squeezed to half its width. Approved 2026-12-24.
- 4245 was held because its image, scattered soft specks, is no recognisable
  picture. It also meets the rules as they stand. Approved 2026-12-24; "star field"
  is a judgement, and I4 over IA4 rests on the smooth peaks.
- 3580: `row_pitch` and `nibble_evidence` together accept I8 32x64, which is wrong,
  and refuse I4 64x64. It is held here, and `record_contract` refuses every reading
  of a held resource. Approved 2026-12-24 as I4 64x64 ([below](#rows-of-the-ruling-of-2026-12-24)).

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
| 4179 | 486 | I8 64x64 | image-review | 61/61 | 1.000 | linear: 0.030 | zlib | black disc with a soft rim on white |
| 4194 | 1,179 | I8 64x64 | image-review | 63/64 | 0.993 | 256: 0.005 | gzip | white square with soft dark edges |
| 4245 | 289 | I4 128x64 | image-review | 22/23 | 0.708 | 256: 0.221 | gzip | scattered soft dim specks |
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

1706 has no measured pitch: its size admits three tables and `row_pitch` refuses its
level-0 rows. Approved 2026-12-24 on a near-twin basis, which reverses the exclusion
recorded here ([record](us_texture_authored_chains.md#rows-of-the-ruling-of-2026-12-24)).

## Rows of the ruling of 2026-12-24

On 2026-12-24 the maintainer approved these resources one by one. Each is
refused by a check of a flat family or cannot be judged by it, so
`texture_pinned_sources` holds one row per resource with the check it misses and
the basis used instead. A basis covers only the resources `KINDS` lists for it.
**No limit or check of another module changed.** `load` recomputes every number
below and raises when one differs.

Pictures are described in stored row order. The PNGs of all rows but the six
glyphs use the family's bottom-left origin, so the built files show the same
pictures turned over (in `3773.i4.png` the canopy is at the bottom). No consumer
is known for any of these resources except 2873, which two draw functions read,
and 3775, whose descriptor covers its first 64 rows.

| ID | Stored | Reading | Basis | Encoder | Picture |
| ---: | ---: | --- | --- | --- | --- |
| 2 | 97 | I8 8x15 | halfword-glyph | zlib | capital A, grave |
| 3 | 96 | I8 8x15 | halfword-glyph | zlib | capital A, acute |
| 4 | 100 | I8 8x15 | halfword-glyph | zlib | capital A, circumflex |
| 5 | 98 | I8 8x15 | halfword-glyph | zlib | capital A, tilde |
| 6 | 94 | I8 8x15 | halfword-glyph | zlib | capital A, dieresis |
| 184 | 88 | I8 8x11 | halfword-glyph | gzip | capital C, cedilla |
| 304 | 1,519 | RGBA32 32x32 | image-review | zlib | opening between two grey posts above an orange plank floor |
| 2873 | 100 | I4 256x1 | descriptor | zlib | grey ramp up and down |
| 2951 | 306 | CI8 16x32 | near-twin | zlib | green vertical gradient |
| 3352 | 51 | CI4 16x16 | image-review | gzip | small green grenade or bottle with a grey top |
| 3580 | 346 | I4 64x64 | nibble-order-and-rim | zlib | white aeroplane silhouette |
| 3775 | 632 | I4 64x128 | descriptor | zlib | parachutist below an open parachute |
| 4679 | 441 | CI8 32x16 | image-review | zlib | green panel, dark slot, five rivets |

**2-6 and 184.** Earlier records called these 16-byte record tables that fit no
layout. That was wrong. Odd rows exchange the 16-bit halves of each 32-bit word,
not the 32-bit halves of a 64-bit word. The layout has its own name,
`odd-row-16bit-swap`; only the I8 codec knows it, and `texture_build` refuses it
for any other resource. Of the linear, 32-bit and 16-bit readings it has the
smallest difference between rows in all six, and it is the only one in which
column 7 repeats column 6 in every row. No consumer is known. The PNGs are
upright (top-left origin) and named by letter and accent.

**304.** It passes on the picture after missing two numeric gates. `row_pitch`
returns None: 32 texels is the best pitch (0.803, next 0.109) but only 23 of 32
rows agree, probability 0.010. Earlier, `texture_tmem_structure` dropped it on a
layout margin of 1.267, below 1.3
([review](us_tmem_structure_textures_review.md)). The PNG keeps colour under low
alpha: 567 of 1,024 texels have alpha below 32 and a colour.

**2873.** CPU texture descriptor `80091100` names it; `func_150D4300` and
`func_151B7C38` draw that descriptor (their code is hash-checked). The descriptor
declares I8 256x1 and uploads 256 bytes, past the 128-byte payload; the game
samples the 128 stored bytes as I8 128x1. Read as 256 four-bit texels the payload
is an exact palindrome, as bytes it is not. The PNG is the I4 256x1 image. That it
was authored this way is inference.

**2951.** The geometry is taken from its twin, consumer-proven 3064 (`ci8-proven`,
CI8 16x32): equal colour in place at 405 of 512 texels, at most 315 when the twin is
moved by one texel. The picture cannot decide the width, because 8, 16 and 32 wide all
look like the same gradient, and `row_pitch` refuses it (0.649, next 0.188, 14 of 18
rows). `load` needs the contract of 3064 and compares it. This is a weaker basis than
any other row here.

**3352.** RULING 7. The indices are exactly 0-4, the eleven other palette slots hold
one filler, and the non-zero texels form one connected shape at 16x16, ten at 32x8
and 64x4. The CI4 palette-order test cannot judge a palette with eleven empty slots
and is unchanged.

**3580.** The basis is the nibble order and the rim test, not the landed nibble check,
which refuses this reading (ratio 0.930, limit 0.8). Nibble order: at 118 bytes the
two nibbles continue their neighbours as stored, at none exchanged, so the
texels are four bits wide; I8 4179 gives 71 to 1,134. Rim test: 135 texels are neither 0
nor 15. Read as IA4, 18 of them would be black and opaque and 29 light ones (values 12
and 14) transparent, which breaks the outline into dots; as I4 they are a soft edge.
The IA4 picture is still recognisable, so I4 is a judgement. The width measures 64 (49
of 51 rows, 0.934).

**3775.** Descriptor `80091858`, entry `D_8008CA4C[66]`, declares I4 64x64 and
uploads only the first 64 stored rows. The stored image is 64x128 (121 of 122 rows,
0.986). The lower half has no known reader. IA4 also gives a clean silhouette, so I4
rests on the descriptor's format field; the nibble check does not support it (ratio
0.832, limit 0.8). The nibbles are in four-bit order in 247 places and exchanged in
none.

**4679.** RULING 7. 32 texels is the best pitch (0.482, next 0.068) but 14 of 16
rows give probability 0.002, above the limit. The CI8 palette rule holds (48
indices, one filler). The review found 16 and 64 wide visibly torn.

## Flat 1692 (ruling of 2026-12-25)

466 stored bytes, IA4 64x128, zlib, `1692.ia4.png`: a black hooded figure with a
scythe. The ruling of 2026-12-24 had left it out, because its nibbles are only 0 and 1
and nothing chose between I4 and IA4. A trace of the scene that shows this figure then
found the textures the game draws it with, and the maintainer counted 1692 as IA4 on
that evidence. The row is in `texture_pinned_sources`, basis `drawn-silhouette`, which
covers 1692 only.

**Measured, and checked by `load`:**

- Width 64: 126 of 126 rows agree (0.896, next 0.023). Four-bit texels: 202 bytes in
  nibble order, none exchanged.
- 4035 and 4036 are IA8 64x64 under contracts of their own (`native-proven` and
  `model-material`). Every texel of both has intensity 0; the shape is in the alpha.
- Stacked and mirrored left to right they are the picture of 1692. It has 3,682 texels
  set. 3,394 of them are at least half opaque in the drawn pair, and the drawn pair has no
  such texel outside them (92.2%). No move by one texel gives more.
- Read as IA4, nibble 1 is intensity 0 with the alpha bit set, so 1692 is built like the
  pair the game draws. Read as I4 it would be a grey of 1 in 15 on black.

**Trace (2026-12-25).** On the pinned emulator, with a local copy of
`scripts/asset_read_watch.py` that also logs every inflated flat and can store at a given
frame what `func_1501C730(1, 0x22, 0, 0, 0)` stores. That is the call `func_1507D4F8`
makes when a first death leads to scene 34. Scene 41 was forced at interrupt 2200 and the
change to scene 34 made at 2900.

| Observation | Result |
| --- | --- |
| 4035 and 4036 | inflated at interrupt 2922, both in scene 34 |
| screen | the hooded shadow crosses the ground at about 3450 to 4250 |
| display list at 4050 | both drawn as IA8 64x64 (load `FD700000`, tile `F5681000`), one quad each |
| 1692 | never inflated up to interrupt 18,343, the last one logged; at 4050 its slot in `D_800B0E58` was `FFFFFFFF` and RAM held no copy of its bytes |

**Not known.** Nothing is known to load 1692, so no load command states its format: IA4
is strongly supported, not proven. That it is an earlier version of 4035 and 4036 which
was left in the ROM is inference. The trace covers one run of one scene.

## Eight more resources (ruling of 2026-12-25)

The maintainer counted these eight, 1,249 stored bytes, after seeing the evidence for and
against each. All use zlib level 9. **No consumer is known for any of them in the US
build.** Each form is limited to the IDs named here; every other ID or reading is refused.

| ID | Stream | Stored | Decoded | Form |
| ---: | ---: | ---: | ---: | --- |
| 1586 | 1586 | 59 | 512 | RGBA16 16x16 (format and size inferred) |
| 1759 | 1759 | 240 | 1,984 | I4 64x62 |
| 2687 | 2685 | 915 | 3,072 | five CI8 levels, IA4 16x16 detail plane, 1,040 zeros, zero palette |
| 1035, 1036, 1208, 3062, 4018 | 1035, 1036, 1208, 3060, 4016 | 7 each | 1 each | `empty_texture_slot` |

### 1759 and 1586: supported, not proven

Both are rows of `texture_pinned_sources`; `load` recomputes the evidence marked "checked".

**1759**, basis `single-step-discs`: a soft spot of two discs, one and two steps darker
than the white ground.

- Checked: four-bit order in 74 bytes, exchanged in none; 64 texels wide in 50 of 50 rows.
- Checked: the only values are 15, 14 and 13. Neighbouring texels differ 322 times, 204 times
  from 15 to 14 and 118 times from 14 to 13. Every edge is one step, a brightness ramp in I4.
- In IA4 the step from 15 to 14 would switch the alpha alone, and the step from 14 to 13 intensity
  and alpha at once: 118 of 322 edges, 36.6%. Measured over the credited images, levels included, as
  the share of edges between neighbouring texels where the stored value moves by exactly one and
  both fields change: at most 9.1% in 25 IA4 images and 5.0% in 164 IA8 images, while 44 of the 82
  other I4 images reach 30% when read as IA4. No IA4 image with more than two values moves by
  single steps only; IA8 2632 does, but only its alpha changes. (The table the maintainer saw had
  the claim without numbers. An earlier version of this record gave 3.2% and 27.9%, which no single
  definition reproduces.) Without the single-step condition the comparison shows nothing: a shape on
  clear ground changes both fields at its rim, up to 100% of the edges in IA8.
- Checked: the discs span 6 to 55 and 17 to 44 in both directions, so they are centred in a
  picture of 62x62. That the last two columns are padding is inference.
- Against it: no other credited I4 texture stays at 8 or above.

**1586**, basis `uniform-row-band`: a band of dark blue, lighter towards its middle.
**The RGBA16 format is inferred and the 16x16 size is inferred.** No consumer was found, and
other widths are not excluded. The maintainer counted it on the condition that this is stated.

- Checked: 16 blocks of 32 bytes, each one RGBA16 colour, and no channel moves by more than one
  step from a block to the next. At 16 wide each block is a row.
- Read as 8x32 every row is doubled. One of 6,967 credited images (3316) does that; 33 credited
  images are RGBA16 16x16.
- `texture_structured_sources` refuses the row, because its guard prefers 8 wide, and still does.

### 2687: the layout is known from the ECTS build

`texture_pinned_storage`, kind `unshipped-consumer-detail`. Flat 2622 of the ECTS build has the same stored and
decoded bytes. Entry 3 of ECTS model bank 5 (stream at `0xFDBD90`) loads it at `0x15C0..0x1640`:
1,648 bytes with `F3000000 07337000`, a 256-colour TLUT, and six tiles.

| Tile | SetTile | Plane | Payload offset | Bytes |
| ---: | --- | --- | ---: | ---: |
| 1 | `F5480800 01014050` | CI8 32x32 | 0 | 1,024 |
| 2 | `F5480480 02010441` | CI8 16x16 | 1,024 | 256 |
| 3 | `F54802A0 0300C832` | CI8 8x8 | 1,280 | 64 |
| 4 | `F54802A8 04008C23` | CI8 4x4, stored 8 wide | 1,344 | 32 |
| 5 | `F54802AC 05005014` | CI8 2x2, stored 8 wide | 1,376 | 16 |
| 0 | `F56002AE 00013C4F` | IA4 16x16, detail | 1,392 | 128 |

The module derives the planes from these words, which are constants in it. The ECTS ROM is not a
build input, so nothing checks them against it. US 2689 is stored the same way and
[its layout is proven by US models](../assets/materials/us_detail_indexed_textures.md).

**Not explained or against it:**

- Levels 1 to 4 hold one index only, 57, and zeros in the unused row ends. Level 0 uses 57 different
  indices, so the lower levels are no reduced picture of it.
- Behind the planes stand 1,040 zero bytes. The load covers the first 128; the other 912 have no
  explanation. The builder generates them, for this ID, offset and size only. The gate for all
  other textures still allows fewer than 64 (128 for RGBA32).
- The palette is 512 zero bytes, so the colours are not known.
- The 128 bytes of the detail plane show no 16x16 picture by themselves; its size rests on the tile.
- Entry 9 of the same ECTS bank loads the resource as RGBA16. Its tiles give the same geometry.

### The five one-byte resources: `empty_texture_slot`

Each is `00000001 630000`: the size 1 and a deflate stream of one zero byte. The bundle in
`build/assets` holds a manifest and no picture; the builder generates the byte and the pinned encoder
gives the seven bytes.

An earlier rebuild of 1035 and 1036 was
[withdrawn](us_texture_ci8_factored.md#runtime-ids-1035-and-1036-7-stored-bytes-each-0x33a57b0x33a589),
because nothing gave the byte a meaning. **This ruling reverses that**, on evidence that was not
known then:

- The five resources have these seven bytes in all four builds. The ECTS build has five more.
- Five stubs of the ECTS build stand where a texture descriptor declares a whole picture: 1162 (IA8 64x64,
  the counterpart of US 1208), 2902 and 2904 (RGBA16 32x64), 2913 and 2914 (RGBA32 32x32). US
  descriptor `0x80090CE0` still names 1208 as IA8 64x64. So the stub stands for a picture that is
  not there.

**Not known:** no reference to those descriptors was found, so no draw of a stub is shown. That
1035, 1036, 3062 and 4018 were pictures too is inference from the same bytes. Against
the reading: slots 1767 and 1768 are empty in another way, with a stored size of 0.

### Check (2026-12-25)

`texture_build.reviewed_textures` accepts the YAML with 7,757 textures. `initialize_inputs` and
`packed_texture` rebuilt all eight stored streams byte for byte on the host. The full asset build
was not part of this check.

## Two resources in an inferred form (third ruling of 2026-12-25)

The maintainer read the state of the last 109 open bytes and answered "All but 2647": 3811 and 3312
count, marked as inferred. Each form is limited to its ID. **Neither reading is proven.** No model
command, no word of the GAME data and no literal of the GAME code names either ID in the US build;
the IDs of the same bytes in the EU build (3813, 3314), the debug build (3845, 3347) and the ECTS build
(3735, 3224) stand behind no texture load either.

| ID | Stream | Stored | Decoded | Form |
| ---: | ---: | ---: | ---: | --- |
| 3811 | 3809 | 53 | 1,216 | CI8 32x16 with four levels (format, size and number of levels inferred) |
| 3312 | 3310 | 28 | 256 | RGBA16 8x16 (format and size inferred) |

### 3811: CI8 32x16 with four levels, inferred

`texture_pinned_storage`, kind `inferred-level-chain`: four CI8 PNGs with one palette, and the 16 zeros
that align the pixels to 64 bytes. The payload holds 704 bytes of texels, all 0 or 1, and a
512-byte palette.

For it:

- The palette is byte for byte that of credited 3264 (CI8 64x32) and 3436 (CI8 32x16), and no other flat
  has it. Both are white drawings of one index on a clear ground, as this is.
- All 22 other flats of 1,216 bytes are CI8 chains: 18 at 16x32 with three levels, four at 32x16
  with four (615, 1614, 2336 and 2727).
- Seven CI8 layouts with sides that are powers of two have this size: 16x32 with three levels,
  32x16 with three, four or five, 64x8 with three or four, 128x4 with three. The common 16x32
  has two non-zero texels in the row padding of its lower levels, where every credited chain has none.
- At 32x16 level 0 is three straight lines at stored rows 3, 8 and 13, two with a gap of one texel. At
  64x8 and 128x4 they lie beside each other and break off: 7 and 8 changes along the rows against 4.

Against it:

- Level 0 is another picture than level 1, which shows two small blobs. No credited chain has levels
  that agree so little ([numbers](us_unreconstructed_followup.md#flats-1759-1586-3312-3811-and-2647)).
- Level 2 only resembles level 1 reduced. Of eight simple filters (at least one, two, three or
  four of the four texels set; each of the four corners) none gives it; the nearest differs in one
  texel of 32. So the levels are kept as authored.
- The number of levels is not measured: level 3 and the 16 bytes behind it are zero, so
  three, four and five levels read the same bytes. The four credited 32x16 chains of this size have
  four; six others (761, 1706, 1707, 1922, 3125, 3521) have three and hold 1,184 bytes, without the 32 zeros
  that three levels would need here.

### 3312: RGBA16 8x16, inferred

A row of `texture_pinned_sources`, basis `uniform-row-strip`; `load` recomputes the bands.

For it:

- 16 blocks of 16 equal bytes: one transparent row (`39CE`), then green, lime, yellow, orange
  and red (`05C1`, `4F81`, `F781`, `FD01`, `F801`), three rows each and opaque. As RGBA5551 the
  alpha bit and the order of the colours both make sense.
- Read wider than 8, two colours share a row, because the first band is one block and the others three.
- Read as 4x32 every row is doubled. Of 7,703 other credited textures with at least four different
  rows one does that (3316, IA8 32x32).
- It stands in front of the HUD pictures 3313 to 3315.

Against it:

- No other credited RGBA16 texture is 8 wide or less, apart from the reduced levels of nine chains
  (890 and 1112 to 1119).
- No consumer is known. The number 3312 stands once in the GAME data, at `0x800ADC1C`, in a table of
  8-byte rows that [does not name textures](us_unreferenced_grid_artwork.md). In the model banks it
  occurs as an offset or a size, never in a texture load.

## 2647: an unidentified resource (fourth ruling of 2026-12-25)

Asked "Count flat 2647 as an unidentified texture?", the maintainer answered "Count as unidentified".
Its 24 stored bytes at `0x56D126` count since. **This is not a recovered picture: the format and the
purpose are unknown.**

`texture_pinned_storage`, kind `unidentified_data`: 1,024 bytes, all zero except 5 at offset
979, 14 at 988 and 3 at 1000. The source has no PNG, no width, no height and no format. The builder
generates the bytes from this description and the pinned GNU gzip encoder gives the stored ones. Other
content and other IDs are refused, and the report calls the unit `assets/flat/textures/2645-unidentified`
(2645 is the stream number).

What was looked for:

- No texture load, no word of the GAME data and no literal of the GAME code names it in the US build. The
  same bytes are 2649 in the EU build, 2681 in the debug build and 2582 in the ECTS build, and no model
  there loads them either.
- The resources in front of it belong to one model, attachment 25 (bank 9). Its display list loads 2641, 2642 and
  2643, in all four builds, and segment 6. The frame list at `0x800902BC` holds 2644, 2645 and 2646, and
  goes on with 1956.
- It is not like the credited blank CI8 pictures 1525, 2784 and 4747. As CI8 16x32 its three values
  would be the palette words 233 (`0005`), 238 (`0E00`) and 244 (`0300`); those palettes are empty after
  word 0. No other stream of the four builds has the three values at these distances from its end.
- I8 and IA8 at 32x32 and I4 and IA4 at 64x32 are all possible. Three credited I8 32x32 grid tiles are nearly as
  empty (2484 has 8 non-zero texels, 2490 has 3, 2491 has 1), but theirs lie together in a corner, where a
  neighbouring tile continues, and those of 2647 lie apart.

No flat resource is left without a source.

## Validation (2026-12-23)

Tested at `45c78283` (the commits after it change documentation only).

- `./conker build --assets`: the rebuilt US ROM has SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`, equal to the original (688 s).
- Texture, objdiff, asset-build and archive test files pass on the host.
- `./conker progress check` and `git diff --check` pass.
- Later the same day, with 3425 added: the full suite and `./conker objdiff report`
  pass at `a3f88670`; flat unreconstructed is 7,627 bytes
  ([validation](us_unreconstructed_storage.md)).
- 2026-12-24, the 17 approved resources (5,807 bytes, 1706 and 890 included): in the
  pinned container, `texture_build.initialize_inputs` and `packed_texture` rebuilt each
  stored stream from its PNGs byte for byte, 13 with zlib and 4 (184, 890, 3352, 4245)
  with GNU gzip 1.12 level 9. The full asset build was not part of this check.
