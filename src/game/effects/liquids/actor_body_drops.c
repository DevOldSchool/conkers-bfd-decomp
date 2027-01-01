#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_body_drops.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct GameFC5F0Surface {
    f32 height;
    s16 vertices[9];
    u8 pad16[2];
    s32 value18;
    u8 flags, kind, pad1E[2];
    void *object;
} GameFC5F0Surface;

void collision_get_actor_ground(GameFC5F0Surface *, void *);
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

typedef struct GameFC5F0Payload {
    EffectOwner owner;
    f32 pending;            // particles still to make
} GameFC5F0Payload;

void actor_body_drops_update(u8 *arg0) {
    u8 angle;
    Actor *owner;
    Vec3f origin;
    f32 radius;
    GameFC5F0Surface surface;
    f32 upper, lower;
    Vec3f position, direction;
    GameFC5F0Payload *state;

    owner = ((GameFC5F0Payload *)((TimedEffect *)arg0 + 1))->owner.actor;
    state = (GameFC5F0Payload *)((TimedEffect *)arg0 + 1);
    if (owner->interaction_state == 0 || owner->unique_id != state->owner.actorKey) {
        ((TimedEffect *)arg0)->timer = -1;
        return;
    }
    if (owner->jointMatrices != NULL) {
        state->pending += (0.06f + random_fraction() * 0.0704f) * gFrameTimeStep;
        actor_get_collision_cylinder(owner, &origin, &upper, &lower);
        radius = (upper + lower) * 0.5f;
        collision_get_actor_ground(&surface, owner);
        while (state->pending > 1.0f) {
            angle = random_u32() & 0xFF;
            math_spherical_to_vector(angle, (s16)((random_u32() % 76U) - 0x40), radius, &position);
            position.x += origin.x;
            position.y += origin.y;
            position.z += origin.z;
            math_spherical_to_vector(angle, (s16)((random_u32() % 54U) - 0x38),
                           random_fraction() * 1.4430001f + 2.2680001f, &direction);
            liquid_drop_create(&position.x, &direction.x, 5, random_fraction() * 0.286f + -0.78700006f,
                           (random_u32() % 21U) + 0x1E, (random_u32() % 156U) + 0x64,
                           random_fraction() * 50.0f + 48.0f, 1, 1.0f, 1.0f,
                           0, &surface, 1, 0, arg0[0xC], arg0[1]);
            state->pending -= 1.0f;
        }
    }
}


void actor_body_drops_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    EffectOwner *owner;
    s32 first;

    owner = (EffectOwner *)(effect + 1);
    if (eventId == 0) {
        first = payload->subject.address;
        if ((first == (s32)owner->actor) || (payload->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        if ((s32)owner->actor == payload->subject.address) {
            owner->actor = (struct Actor *)payload->unk_04.address;
            owner->actorKey = payload->unk_09;
        } else if ((s32)owner->actor == payload->unk_04.address) {
            owner->actor = (struct Actor *)payload->subject.address;
            owner->actorKey = payload->unk_08;
        }
    }
}
