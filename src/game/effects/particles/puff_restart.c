#include "types.h"

/*
 * Reviewed source unit: src/game/effects/particles/puff_restart.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_units_up_to_64_bytes.md
 */

typedef struct Game1BFC70State {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x20];
    s16 unk38;
    s8 unk3A;
    s8 unk3B;
} Game1BFC70State;

void puff_restart_half_step(s8 *puff)
{
  s16 step;

  step = (s16) (((s32) ((*((s32 *) (((s8 *) puff) + 0x14))) & 0xFF)) >> 1);
  *((s16 *) (((s8 *) puff) + 0x38)) = 0x12C;
  *((s8 *) (((s8 *) puff) + 0x3A)) = 0xA;
  *((s32 *) (((s8 *) puff) + 0x14)) = (s32) ((step << 16) + step);
  *((s8 *) (((s8 *) puff) + 0x3B)) = 0;
}
