# US game_1CE2F0 float constants

Two matched twin functions in game_1CE2F0 pass the same scale three times to `func_151A11CC`, and each function loads its own copy of the constant:

- `func_151A0E40` loads `D_800A8D20` once, before the prologue's argument homes, and stores it to three outgoing argument slots.
- `func_151A0F28` loads `D_800A8D24` the same way.

With extern symbols IDO schedules the load after the argument homes and the narrowed `u8` argument (CURRENT 180 each); the float literal `2.019f` reproduces the raw entry-block order in both. The checksum-validated US game-data archive contains big-endian `4001374C 4001374C` at 0x800A8D20, exactly 2.0190000534057617 twice, reproduced by `2.019f`. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

The generated `build/us/src/game/game_1CE2F0.o` has rodata `4001374c4001374c44bb80003da43fe6`: four four-byte constants in function order with no alignment padding and no data relocations, equal to the 16 ROM bytes at 0x800A8D20..0x800A8D2F. Each function has one HI16/LO16 pair referencing its own constant.

The INFO mapping retains linked bytes for verification without appending to the code-only payload. A size assertion detects unexpected constant-pool growth. Both functions reached full registered CURRENT (0) with focused layout, progress and whitespace checks passed; the clean linked verify-batch result is recorded in the commit that adds this mapping. No reference assembly, compiler flag or verifier changes are involved.

## func_151A1010 speed literal

`func_151A1010` loads the word at 0x800A8D28 once (HI16 at 0x151A107C, LO16 at 0x151A10A4) and multiplies the horizontal scale by it. The checksum-validated archive holds `44BB8000` there, exactly `1500.0f`, which the source writes as a literal in place of the former extern `D_800A8D28`.

## func_151A2C24 emitter probability literal

`func_151A2C24` loads `D_800A8D2C` once with a HI16/LO16 pair and compares a random fraction against it. The same checksum-validated archive (read with `rom_game_data` from `scripts/verify_game_rodata.py`) holds `3DA43FE6` at 0x800A8D2C, exactly the single-precision value of `0.0802f`, which the matched source writes as a literal.

While `func_151A1010` was raw, its extern word separated the scales from this literal and the object rodata was split into two ranges. With the `1500.0f` literal the object order equals the linked order, so the unit now has one ordinary `.rodata` mapping at 0x800A8D20: `config/game/us-rodata.ld` asserts the 0x10-byte extent and `config/data/us.json` records one owner. No instruction, reference assembly, compiler flag or verifier change is involved.
