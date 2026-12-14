#include "types.h"

// Synthetic fixture for the R4 converter; not project or ROM material.

typedef struct FixtureActor {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 speed;
    /* 0x08 */ s16 counts[4];
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 flags;
} FixtureActor;

extern u8 *D_80001000;
extern u8 *D_80002000;
void fixture_use(void *, f32 *);

typedef struct FixtureParamArg0 {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ u8 unk_32[0x6];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C[0x1];
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[0x1];
    /* 0x40 */ u8 unk_40[0x4];
} FixtureParamArg0;

/* Reads through a byte-pointer parameter. */
s32 fixture_param(u8 *arg0) {
    s32 total;

    total = ((FixtureParamArg0 *)arg0)->unk_2C + ((FixtureParamArg0 *)arg0)->unk_30;
    ((FixtureParamArg0 *)arg0)->unk_38 = 1.0f;
    if (((FixtureParamArg0 *)arg0)->unk_3D != 0 && ((FixtureParamArg0 *)arg0)->unk_3E == 2) {
        fixture_use(((FixtureParamArg0 *)arg0)->unk_40, &((FixtureParamArg0 *)arg0)->unk_38);
    }
    return total + *(u8 *)&((FixtureParamArg0 *)arg0)->unk_2C;
}

typedef struct FixtureTypedOther {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
} FixtureTypedOther;

void fixture_typed(FixtureActor *actor, void *other) {
    actor->speed = 2.0f;
    actor->counts[2] = 1;
    actor->flags = *(u8 *)((u8 *)actor + 0x14);
    ((FixtureTypedOther *)other)->unk_08 = actor->state;
}

typedef struct FixtureNestedArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 unk_14[0xC];
    /* 0x20 */ FixtureActor unk_20;
} FixtureNestedArg0;

typedef struct FixtureNestedArg0Unk10 {
    /* 0x00 */ u8 unk_00[0x9C];
    /* 0x9C */ s32 unk_9C;
} FixtureNestedArg0Unk10;

s32 fixture_nested(u8 *arg0) {
    ((FixtureNestedArg0 *)arg0)->unk_10[4] = 0;
    return ((FixtureNestedArg0Unk10 *)((FixtureNestedArg0 *)arg0)->unk_10)->unk_9C + ((FixtureNestedArg0 *)arg0)->unk_20.state;
}

void fixture_global_a(void) {
    *(s32 *)(D_80001000 + 4) = 1;
    *(s16 *)((u8 *)D_80002000 + 2) = 1;
}

typedef struct FixtureGlobalBD80001000 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} FixtureGlobalBD80001000;

void fixture_global_b(void) {
    ((FixtureGlobalBD80001000 *)D_80001000)->unk_08 = ((FixtureGlobalBD80001000 *)D_80001000)->unk_04;
}

typedef struct FixtureLeftArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} FixtureLeftArg0;

s32 fixture_left(u8 *arg0, s32 word) {
    s32 value = *(s32 *)(arg0 - 4) + *(volatile s32 *)(arg0 + 8);

    value += ((FixtureLeftArg0 *)arg0)->unk_10 + *(s16 *)(arg0 + 0x12);
    value += *(u8 *)arg0 + 5;
    return value + ((u8 *)&word)[3];
}

#if 0 /* CONKER_DEFERRED_CANDIDATE fixture_parked CURRENT (40) */
s32 fixture_parked(u8 *arg0) {
    return *(s32 *)(arg0 + 4);
}
#endif
