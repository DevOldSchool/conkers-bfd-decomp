# MP3 decoder tables

[Names and their evidence](README.md)

These US names await review. The [decoder](../../../lib/libultrare/src/libultrare/mp3/decoder.c)
and its [read-only data layout](../data-layout/us_decoder_rodata_symbols.md)
give the declarations and placements. All addresses below are in the linked
US GAME data image. The array sizes, alignment, scope and order stay fixed.

## Huffman selectors

The loaded pointer table at `0x80091990` agrees slot by slot with
`var8005f670`. Slot zero is null. Several selectors share a pointer, so
the names give the first and last selector using each array. The counts
exclude the terminating record in each book. All 1,410 records still feed
the [editable tables](../data-layout/us_mp3_table_reconstruction.md) under
their original v1 keys.

| Was | Address | Name | Selectors | Records |
| --- | --- | --- | --- | --- |
| `var70054b40` | `0x800ABB20` | `gMp3HuffmanBook1` | 1 | 4 |
| `var70054b68` | `0x800ABB48` | `gMp3HuffmanBook2` | 2 | 9 |
| `var70054bb8` | `0x800ABB98` | `gMp3HuffmanBook3` | 3 | 9 |
| `var70054c08` | `0x800ABBE8` | `gMp3HuffmanBook4To5` | 4 through 5 | 16 |
| `var70054c90` | `0x800ABC70` | `gMp3HuffmanBook6` | 6 | 16 |
| `var70054d18` | `0x800ABCF8` | `gMp3HuffmanBook7` | 7 | 36 |
| `var70054e40` | `0x800ABE20` | `gMp3HuffmanBook8` | 8 | 36 |
| `var70054f68` | `0x800ABF48` | `gMp3HuffmanBook9` | 9 | 36 |
| `var70055090` | `0x800AC070` | `gMp3HuffmanBook10` | 10 | 64 |
| `var70055298` | `0x800AC278` | `gMp3HuffmanBook11` | 11 | 64 |
| `var700554a0` | `0x800AC480` | `gMp3HuffmanBook12` | 12 | 64 |
| `var700556a8` | `0x800AC688` | `gMp3HuffmanBook13` | 13 | 256 |
| `var70055eb0` | `0x800ACE90` | `gMp3HuffmanBook14To15` | 14 through 15 | 256 |
| `var700566b8` | `0x800AD698` | `gMp3HuffmanBook16To23` | 16 through 23 | 256 |
| `var70056ec0` | `0x800ADEA0` | `gMp3HuffmanBook24To31` | 24 through 31 | 256 |
| `var700576c8` | `0x800AE6A8` | `gMp3HuffmanBook32` | 32 | 16 |
| `var70057750` | `0x800AE730` | `gMp3HuffmanBook33` | 33 | 16 |

## Bands and sample ordering

| Was | Address | Name | Evidence in the decoder |
| --- | --- | --- | --- |
| `var700577d8` | `0x800AE7B8` | `gMp3HuffmanLinbits` | The decoder indexes the 34 extension bit counts with table_select before reading each region. The spectral codec uses the same list. |
| `var70057860` | `0x800AE840` | `gMp3LongBandEnds` | The long block path adds one to these inclusive band ends to find its region boundaries. |
| `var70057968` | `0x800AE948` | `gMp3ShortBandEnds` | The short block path converts the inclusive end of the third band to a count across three windows with three times the end plus three. |
| `var700579b8` | `0x800AE998` | `gMp3BandBoundaries` | The scale factor loop steps between adjacent boundaries in the 23-element long list and the 14-element short list. The six records correspond to the version and sample rate pairs. |
| `var70057b74` | `0x800AEB54` | `gMp3ScaleFactorGroupBounds` | The scale factor reader uses adjacent entries as loop bounds. Long bands split at 0, 6, 11, 16 and 21. Short bands split at 0, 6 and 12. |
| `var70057b7c` | `0x800AEB5C` | `gMp3ScaleFactorBitCounts` | The two rows indexed by scalefac_compress supply the widths passed to mp3util_get_bits. A zero width yields a zero value. |
| `var70057b9c` | `0x800AEB7C` | `gMp3ShortBlockReorder` | The short block path scatters successive input values to the indexed destination. Each of the six rows permutes all 576 positions. |
| `var7005969c` | `0x800B067C` | `gMp3AliasSines` | In mp3dec_reduce_aliases these eight signed factors multiply the opposite sample across each subband boundary. |
| `var700596bc` | `0x800B069C` | `gMp3AliasCosines` | The same eight rotations multiply the original sample by these factors. Each sine and cosine pair has squared length within 0.0000001 of one. |

For each short band, visit windows 0 through 2 in order. For each bin
`b` in the band, the destination is `18 * (b / 6) + b % 6 + 6 * window`
using integer division. This reproduces all 3,456 indices.

One long end differs from the corresponding boundary. In row 1,
`gMp3LongBandEnds[0][1][17]` is 331, while the following boundary at
`gMp3BandBoundaries[1].unk00[18]` is 330. All other long and short
ends are one below the next boundary. Both original values are kept.

## Window weights and sine values

These 216 one-word arrays remain distinct symbols. Read each word as a
big-endian float to check the patterns. Suffixes count from zero within
each row in address order. The names describe the stored numbers. No use
of these particular arrays by the running decoder has been established.

| Former first and last names | Start | New first and last names |
| --- | --- | --- |
| `var70059774` to `var70059800` | `0x800B0754` | `gMp3LongWindowWeight00` to `gMp3LongWindowWeight35` |
| `var70059804` to `var70059890` | `0x800B07E4` | `gMp3StartWindowWeight00` to `gMp3StartWindowWeight35` |
| `var70059894` to `var70059920` | `0x800B0874` | `gMp3ShortWindowWeight00` to `gMp3ShortWindowWeight35` |
| `var70059924` to `var700599b0` | `0x800B0904` | `gMp3StopWindowWeight00` to `gMp3StopWindowWeight35` |
| `var700599b4` to `var700599f8` | `0x800B0994` | `gMp3DoubleSineRow0Value00` to `gMp3DoubleSineRow0Value17` |
| `var700599fc` to `var70059a40` | `0x800B09DC` | `gMp3DoubleSineRow1Value00` to `gMp3DoubleSineRow1Value17` |
| `var70059a44` to `var70059a88` | `0x800B0A24` | `gMp3DoubleSineRow2Value00` to `gMp3DoubleSineRow2Value17` |
| `var70059a8c` to `var70059ad0` | `0x800B0A6C` | `gMp3DoubleSineRow3Value00` to `gMp3DoubleSineRow3Value17` |

The four weight rows follow the window shapes in `mp3dec_init` and the
12-sample short window. Let `L(i) = sin(π * (i + 0.5) / 36)` and
`S(i) = sin(π * (i + 0.5) / 12)`.

| Row | Window W(i), in order |
| --- | --- |
| Long | L(i) throughout |
| Start | L(i) for 0–17, one for 18–23, S(i − 18) for 24–29, then zero |
| Short | S(i) for 0–11, then zero |
| Stop | Zero for 0–5, S(i − 6) for 6–11, one for 12–17, then L(i) |

Set `n` to 12 for the short row and 36 elsewhere. At index `i`,
`(-1)^(i + 1) * W(i) * sin(π * ((i + 0.5) / n + 0.25))` reproduces each
weight within 0.0000007.

For the last four rows use `n = 12` in row 2 and 36 in the other rows.
For indices below `n / 2`, let `j = i % (n / 4)`. The absolute value is
`2 * sin(2 * π * (j + 0.5) / n)`, with a negative first quarter and
a positive second quarter. Remaining entries are zero. All differences
are below 0.000004. Three rows coincide, so the names use row numbers.

## Existing editable inputs

The source digest in each table and spectral manifest changes with
`decoder.c`. Save any edits before refreshing these inputs. With the
build stopped, move `build/assets/mp3-tables/us` and
`build/assets/mp3-spectral/us` aside as backups if present, then run
`./conker build --assets`. Compare the regenerated files with the backups
and reapply local edits as needed. For unedited inputs only the
`seed_source_sha256` fields in the manifests change.
