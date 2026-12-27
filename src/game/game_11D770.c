#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_11D770.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct Game11D770Inner {
    u8 pad0[0x134];
    s32 field_134;
} Game11D770Inner;

typedef struct Game11D770Object {
    u8 pad0[0x28];
    Game11D770Inner *inner;
} Game11D770Object;

Game11D770Inner *func_150F0318(Game11D770Object *arg0);

void func_150F02C0(Game11D770Object *arg0) {
    func_150F0318(arg0);
    timed_effect_free_later(arg0);
}
void func_150F02EC(Game11D770Object *arg0) {
    func_150F0318(arg0);
    timed_effect_free(arg0);
}
Game11D770Inner *func_150F0318(Game11D770Object *arg0) {
    Game11D770Inner *inner = arg0->inner;

    inner->field_134 = 0;
    return inner;
}
void func_150F0328(void *arg0) {
    func_150F0380(arg0);
    flare_beam_free_later(arg0);
}
void func_150F0354(void *arg0) {
    func_150F0380(arg0);
    flare_beam_free(arg0);
}
