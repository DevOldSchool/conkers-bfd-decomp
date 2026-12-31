#include "types.h"
#include "game_functions.h"
#define F3DEX_GBI_2
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_attachments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void display_list_load_textures(s32, s32, s32, s32, void *);
void display_list_relocate(s32, s32 *);
s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);

s32 shared_model_acquire(s32 modelId, void *displayListsOut, void *partCountOut, void **verticesOut, void *arg4,
                         s32 jointsOut, s32 jointCountOut) {
    s32 *header;
    s32 index;

    if (gSharedModelUsers[modelId] == 0) {
        header = (s32 *)asset_load_relocated(0, 0, 0, 2, 9, modelId);
        if (header == 0) {
            return 1;
        }
        *(s32 *)displayListsOut = header[0];
        *(u8 *)partCountOut = (u32)header[1] >> 2;
        for (index = 0; index < *(u8 *)partCountOut; index++) {
            (*(s32 **)displayListsOut)[index] += (s32)header;
            display_list_load_textures((*(s32 **)displayListsOut)[index], 0, 1, 0x3E, &gSharedModelTextures[modelId]);
            display_list_relocate((*(s32 **)displayListsOut)[index], header);
        }
        gSharedModels[modelId] = header;
    } else {
        header = gSharedModels[modelId];
        *(s32 *)displayListsOut = header[0];
        *(u8 *)partCountOut = (u32)header[1] >> 2;
    }
    gSharedModelUsers[modelId] += 1;
    *verticesOut = &header[6];
    if (arg4 != 0) {
        *(s32 *)arg4 = header[4];
    }
    if (jointsOut != 0) {
        *(s32 *)jointsOut = header[2];
        if (jointCountOut != 0) {
            *(u32 *)jointCountOut = (u32)header[3] >> 4;
        }
    }
    return 0;
}

void *memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
void bcopy(void *, void *, s32);
s32 shared_model_acquire(s32, void *, void *, void **, void *, s32, s32);
s32 attached_model_create(s32, s32, void *, void *, void **, void *, AttachedModel **);

s32 attachment_load_model(ActorAttachment *attachment, Actor *actor) {
    void *sharedVertices;
    s32 kind;
    s32 size;

    if (attachment->displayLists == 0) {
        if (attachment->animationSet == -1) {
            if (shared_model_acquire(attachment->type, &attachment->displayLists, &attachment->partCount,
                                     &sharedVertices, &attachment->unk_30, 0, 0) != 0) {
                return 1;
            }
        } else {
            if (attached_model_create(attachment->type, attachment->animationSet, &attachment->displayLists,
                                      &attachment->partCount, &sharedVertices, &attachment->unk_30,
                                      &attachment->model) != 0) {
                return 1;
            }
        }
        kind = actor->drawFlags & 0xC;
        size = (s32)((u32)attachment->displayLists - (u32)sharedVertices);
        if (!(attachment->flags & 0x10) && kind == 8 && attachment->unk_30 != 0) {
            attachment->vertices[0] = memory_alloc(size, 1, 2, 2);
            if (attachment->vertices[0] == 0) {
                return 1;
            }
            attachment->vertices[1] = memory_alloc(size, 1, 2, 2);
            if (attachment->vertices[1] == 0) {
                memory_free((s32)attachment->vertices[0]);
                attachment->vertices[0] = 0;
                return 1;
            }
            bcopy(sharedVertices, attachment->vertices[0], size);
            bcopy(sharedVertices, attachment->vertices[1], size);
            attachment->ownsVertices = 1;
        } else {
            attachment->vertices[0] = sharedVertices;
            attachment->vertices[1] = sharedVertices;
        }
        attachment->loaded = 1;
    }
    return 0;
}
void attachment_clear_actor_effects(ActorAttachment *);
void memory_set_tag(s32, s32);
void shared_model_release(s32);

void attachment_destroy(ActorAttachment *attachment, s32 freeImmediately) {
    if (freeImmediately == 0) {
        attachment_clear_actor_effects(attachment);
    }
    if (attachment->loaded != 0) {
        if (attachment->ownsVertices != 0) {
            if (freeImmediately != 0) {
                memory_free((s32)attachment->vertices[0]);
                memory_free((s32)attachment->vertices[1]);
            } else {
                memory_set_tag((s32)attachment->vertices[0], 4);
                memory_set_tag((s32)attachment->vertices[1], 4);
            }
        }
        if (attachment->model != NULL) {
            attached_model_release(attachment->model);
        }
        shared_model_release(attachment->type);
    }
    // RULE-EXCEPTION: value-neutral casts on matrices and reflections, the reference tests and passes one copy in $a0, but loads placement twice; with pointers all three are loaded once
    if ((s32)attachment->matrices != 0) {
        if (freeImmediately != 0) {
            memory_free((s32)attachment->matrices);
        } else {
            memory_set_tag((s32)attachment->matrices, 4);
        }
    }
    if (attachment->placement != NULL) {
        memory_free((s32)attachment->placement);
    }
    if ((s32)attachment->reflections[0] != 0) {
        if (freeImmediately != 0) {
            memory_free((s32)attachment->reflections[0]);
        } else {
            memory_set_tag((s32)attachment->reflections[0], 4);
        }
    }
    if ((s32)attachment->reflections[1] != 0) {
        if (freeImmediately != 0) {
            memory_free((s32)attachment->reflections[1]);
        } else {
            memory_set_tag((s32)attachment->reflections[1], 4);
        }
    }
    if (attachment == gActorAttachments) {
        gActorAttachments = attachment->next;
    }
    if (attachment->previous != NULL) {
        attachment->previous->next = attachment->next;
    }
    if (attachment->next != NULL) {
        attachment->next->previous = attachment->previous;
    }
    memory_free((s32)attachment);
}
s32 actor_remove_attachment_by_index(Actor *arg0, s32 arg1, s32 arg2);

void actor_remove_attachments_by_id(void *actor, s32 attachmentId) {
    actor_remove_attachment_by_index(actor, attachmentId, 0xFF);
}
/* Call context: attachment_destroy: unique active declaration in the allowed source */
void attachment_destroy(ActorAttachment *, s32);

s32 actor_remove_attachment_by_index(Actor *actor, s32 attachmentId, s32 occurrence) {
    ActorAttachment *ptr;
    ActorAttachment *next;
    s32 found;

    if (actor->unique_id == 0) {
        return 0;
    }
    ptr = gActorAttachments;
    found = 0;
    while (ptr != NULL) {
        next = ptr->next;
        if (ptr->actorId == actor->unique_id && attachmentId == ptr->id) {
            if (occurrence != 0xFF && occurrence != 0) {
                occurrence--;
                ptr = next;
                continue;
            }
            found = 1;
            attachment_destroy(ptr, 0);
            if (occurrence == 0) {
                break;
            }
        }
        ptr = next;
    }
    return found;
}
void attachment_destroy(ActorAttachment *, s32);

s32 actor_remove_all_attachments(Actor *actor) {
    s32 removed;
    ActorAttachment *next;
    ActorAttachment *node;

    if (actor->unique_id == 0) {
        return 0;
    }
    node = gActorAttachments;
    removed = 0;
    if (node != 0) {
        do {
            next = node->next;
            if (node->actorId == actor->unique_id) {
                removed = 1;
                attachment_destroy(node, 0);
            }
            node = next;
        } while (next != 0);
    }
    return removed;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *actor_find_by_id(u8);
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
s32 attachment_resolve_matrices(ActorAttachment *, Actor *, s32 *, s32 *);
void guMtxL2F(void *, s32);
void matrix_set_scaled_rotation(void *, f32, f32, f32, f32, f32, f32);
void matrix_multiply(void *, void *, void *);
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);
void attached_model_build_matrices(AttachedModel *);

void attachment_update_all(void) {
    ActorAttachment *node;
    ActorAttachment *next;
    Actor *object;
    ActorAttachment *parent;
    s32 result;
    s32 i;
    s32 j;
    f32 scaled[4][4];
    f32 transform[4][4];
    f32 combined[4][4];
    f32 *matrix;
    s32 dest;
    f32 inv;
    f32 local[4][4];
    s32 pass;
    s32 found;
    u16 timer;
    u8 keep;
    s32 offset;
    s32 parentMatrix;
    f32 rotA[4][4];
    f32 outA[4][4];
    f32 rotB[4][4];
    f32 outB[4][4];

    found = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 1 && found == 0) {
            break;
        }
        node = gActorAttachments;
        while (node != NULL) {
            next = node->next;
            result = 0;
            if (pass == 0) {
                if (node->parentId != 0) {
                    found = 1;
                    node = next;
                    continue;
                }
            } else if (node->parentId == 0) {
                node = next;
                continue;
            }
            object = actor_find_by_id(node->actorId);
            node->matrixReady = 1;
            if (object == NULL) {
                attachment_destroy(node, 0);
                node = next;
                continue;
            }
            if (node->callback != 0) {
                result = gAttachmentCallbacks[node->callback](node, object);
            }
            if (result != 0) {
                attachment_destroy(node, 0);
                node = next;
                continue;
            }
            if (node->matrices != NULL || node->model != NULL) {
                if (object->jointMatrices != NULL) {
                    if (node->parentId) {
                        parent = actor_find_attachment(object, node->parentId, 0);
                        if (parent == NULL) {
                            attachment_destroy(node, 0);
                            node = next;
                            continue;
                        }
                        if (attachment_resolve_matrices(parent, object, &offset, &parentMatrix) == 0) {
                            attachment_destroy(node, 0);
                            node = next;
                            continue;
                        }
                        matrix = local[0];
                        if (parent->model != NULL) {
                            offset += node->parentJoint << 6;
                            guMtxL2F(local, offset);
                            // RULE-EXCEPTION: dead store, the reference copies local into dest here (0x15030670 or $s5,$t7,$zero) although dest is rewritten or unused below
                            dest = (s32)local;
                        } else {
                            guMtxL2F(local, offset);
                        }
                    } else {
                        matrix = object->jointMatrices[node->joint][0];
                    }
                    if (node->matrices != NULL) {
                        // RULE-EXCEPTION: in-place update, dest takes matrices and then adds the buffer offset (0x150306B4 addu $s5,$v1,$t3); one expression scores 4593 and moves dest out of $s5
                        dest = (s32)node->matrices;
                        dest += gFrameBufferIndex << 6;
                        if (node->placement != NULL) {
                            for (i = 0; i < 3; i++) {
                                inv = 1.0f / sqrtf(matrix[i * 4 + 0] * matrix[i * 4 + 0] + matrix[i * 4 + 1] * matrix[i * 4 + 1] + matrix[i * 4 + 2] * matrix[i * 4 + 2]);
                                for (j = 0; j < 3; j++) {
                                    scaled[i][j] = matrix[i * 4 + j] * inv;
                                }
                                scaled[i][3] = 0.0f;
                                scaled[3][i] = matrix[12 + i];
                            }
                            scaled[3][3] = 1.0f;
                            matrix_set_scaled_rotation(transform, node->placement->angleX,
                                                       node->placement->angleY, node->placement->angleZ,
                                                       node->scale, node->scale, node->scale);
                            transform[3][0] = node->placement->x;
                            transform[3][1] = node->placement->y;
                            transform[3][2] = node->placement->z;
                            transform[0][3] = 0.0f;
                            transform[1][3] = 0.0f;
                            transform[2][3] = 0.0f;
                            transform[3][3] = 1.0f;
                            matrix_multiply(transform, scaled, combined);
                            matrix_to_fixed(combined, dest);
                        } else if (node->unk_16 == 4) {
                            for (i = 0; i < 3; i++) {
                                // RULE-EXCEPTION: reuse, inv holds the row length before the scale (0x1503083C sqrt.s $fv0 feeds div.s $fv1); a separate len local scores 358 with a 0x2d8 frame
                                inv = sqrtf(matrix[i * 4 + 0] * matrix[i * 4 + 0] + matrix[i * 4 + 1] * matrix[i * 4 + 1] + matrix[i * 4 + 2] * matrix[i * 4 + 2]);
                                // RULE-EXCEPTION: redundant test, the reference compares the row against 1 (0x15030838 bne $a2,$fp) and both arms divide scale by the length
                                if (i == 1) {
                                    inv = node->scale / inv;
                                } else {
                                    inv = node->scale / inv;
                                }
                                for (j = 0; j < 3; j++) {
                                    scaled[i][j] = matrix[i * 4 + j] * inv;
                                }
                                scaled[i][3] = 0.0f;
                                scaled[3][i] = matrix[12 + i];
                            }
                            scaled[3][3] = 1.0f;
                            if (node->angleZ != 0) {
                                matrix_rotate(rotA, 0.0f, 0.0f, node->angleZ * 0.0054931640625f);
                                matrix_multiply(rotA, scaled, outA);
                                matrix_to_fixed(outA, dest);
                            } else {
                                matrix_to_fixed(scaled, dest);
                            }
                        } else {
                            matrix[3] = 0.0f;
                            matrix[7] = 0.0f;
                            matrix[11] = 0.0f;
                            matrix[15] = 1.0f;
                            if (node->angleZ != 0) {
                                matrix_rotate(rotB, 0.0f, 0.0f, node->angleZ * 0.0054931640625f);
                                matrix_multiply(rotB, matrix, outB);
                                matrix_to_fixed(outB, dest);
                            } else {
                                matrix_to_fixed(matrix, dest);
                            }
                        }
                    }
                } else {
                    matrix = NULL;
                    dest = 0;
                }
            }
            if (node->model != NULL) {
                if (node->matrices != NULL) {
                    node->model->parentMatrix[gFrameBufferIndex] = (f32 *)dest;
                } else {
                    node->model->parentMatrix[gFrameBufferIndex] = matrix;
                }
                attached_model_build_matrices(node->model);
            }
            if (node->animations[0] != 0) {
                keep = 1;
                for (i = 0; i < 3; i++) {
                    if (node->animations[i] != 0 && object->animationId.uh == node->animations[i]) {
                        keep = 0;
                        break;
                    }
                }
                if (keep) {
                    attachment_destroy(node, 0);
                    node = next;
                    continue;
                }
            }
            timer = node->lifetime;
            if (timer != 0xFFFF) {
                if (timer != 0) {
                    if (timer > gFrameTicks) {
                        node->lifetime = timer - gFrameTicks;
                    } else {
                        node->lifetime = 0;
                    }
                } else {
                    attachment_destroy(node, 0);
                }
            }
            node = next;
        }
    }
}

s32 attachment_load_model(ActorAttachment *, Actor *);
void attachment_apply_actor_effects(ActorAttachment *, Actor *);

ActorAttachment *attachment_create(Actor *actor, s32 modelIndex, s32 joint, s32 flags,
                           s32 arg4, s32 arg5, s32 lifetime, s32 setId,
                           s32 callback, u16 *animations, s32 animationSet, s32 parentId,
                           s32 parentJoint) {
    ActorAttachment *node;
    ActorAttachment *next;
    s32 failed;
    s32 owner;

    owner = actor->unique_id;
    if (owner == 0) {
        return 0;
    }
    if (!(flags & 8)) {
        node = gActorAttachments;
        while (node != 0) {
            next = node->next;
            if ((owner == node->actorId) && (setId == node->id) &&
                (modelIndex == node->type)) {
                return 0;
            }
            node = next;
        }
    }
    node = memory_alloc(0x5C, 1, 0, 2);
    if (node == 0) {
        return 0;
    }
    failed = 0;
    if (gActorAttachments != 0) {
        gActorAttachments->previous = node;
    }
    node->next = gActorAttachments;
    node->previous = 0;
    gActorAttachments = node;
    node->actorId = actor->unique_id;
    node->type = modelIndex;
    node->joint = joint;
    node->displayLists = 0;
    node->vertices[0] = 0;
    node->vertices[1] = 0;
    node->unk_30 = 0;
    node->opacity = 0xFF;
    node->placement = 0;
    node->flags = flags;
    node->id = setId;
    node->scale = 1.0f;
    node->callback = callback;
    node->unk_38 = 0;
    node->unk_3C = 0;
    node->ownsVertices = 0;
    node->loaded = 0;
    node->textures[0] = 0;
    node->textures[1] = 0;
    node->animations[0] = animations[0];
    node->animations[1] = animations[1];
    node->animations[2] = animations[2];
    node->animationSet = animationSet;
    node->model = 0;
    node->unk_15 = arg4;
    node->unk_16 = arg5;
    node->parentId = parentId;
    node->parentJoint = parentJoint;
    node->hiddenParts = 0;
    node->reflections[0] = 0;
    node->reflections[1] = 0;
    node->matrixReady = 0;
    node->angleZ = 0;
    if ((arg5 == 4) || (flags & 4)) {
        node->matrices = memory_alloc(0x80, 1, 2, 2);
        if (node->matrices == 0) {
            failed = 1;
        }
    } else {
        node->matrices = 0;
    }
    if (lifetime == 0) {
        node->lifetime = 0xFFFF;
    } else {
        node->lifetime = lifetime;
    }
    if (failed == 0) {
        failed |= attachment_load_model(node, actor);
    }
    if (failed != 0) {
        attachment_destroy(node, 1);
        return 0;
    }
    attachment_apply_actor_effects(node, actor);
    return node;
}
extern void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void attachment_set_placement(ActorAttachment *attachment, f32 x, f32 y, f32 z, f32 angleX, f32 angleY, f32 angleZ) {
    AttachmentPlacement *placement;

    placement = memory_alloc(0x18, 1, 0, 2);
    attachment->placement = placement;
    if (placement != 0) {
        attachment->placement->x = x;
        attachment->placement->y = y;
        attachment->placement->z = z;
        attachment->placement->angleX = angleX;
        attachment->placement->angleY = angleY;
        attachment->placement->angleZ = angleZ;
        if (attachment->matrices == 0) {
            attachment->matrices = memory_alloc(0x80, 1, 2, 2);
        }
    }
}
/* Call context: actor_find_by_id: unique active project prototype */
void * actor_find_by_id(u8);
typedef struct Game5D2C0Command {
    u32 w0;
    u32 w1;
} Game5D2C0Command;
s32 attachment_draw(Game5D2C0Command *, ActorAttachment *, Actor *, s32, s32);

s32 attachment_draw_all(s32 gdl, s32 viewport, s32 arg2) {
    s32 temp_v0_2;
    s32 temp_v1;
    ActorAttachment *temp_s2;
    Actor *temp_v0;
    ActorAttachment *var_s0;

    var_s0 = gActorAttachments;
    while (var_s0 != 0) {
        temp_s2 = var_s0->next;
        if (var_s0->opacity == 0) {
            var_s0 = temp_s2;
            continue;
        }
        temp_v0 = actor_find_by_id(var_s0->actorId);
        if ((temp_v0 == 0) || (temp_v0->jointMatrices == 0) || (temp_v1 = 1 << viewport, (temp_v1 == (temp_v0->hiddenViews & temp_v1)))) {
            var_s0 = temp_s2;
            continue;
        }
        if (arg2 == 2) {
            if (temp_v0->drawType != 7) {
                var_s0 = temp_s2;
                continue;
            }
        } else {
            temp_v0_2 = actor_get_view_opacity(temp_v0, viewport);
            if (arg2 == 1) {
                if (!(var_s0->flags & 2) && (temp_v0_2 == 0xFF) && (temp_v0->drawType != 1)) {
                    var_s0 = temp_s2;
                    continue;
                }
            } else if ((var_s0->flags & 2) || (temp_v0_2 < 0xFF) || (temp_v0->drawType == 1)) {
                var_s0 = temp_s2;
                continue;
            }
        }
        gdl = attachment_draw((Game5D2C0Command *)gdl, var_s0, temp_v0, viewport, 0);
        var_s0 = temp_s2;
    }
    return gdl;
}
/* Call context: attachment_draw: unique active project prototype */

s32 attachment_draw_for_actor(s32 gdl, Actor *arg1, s32 viewport, s32 arg3) {
    ActorAttachment *temp_s1;
    ActorAttachment *var_s0;

    if ((arg1 == 0) || (arg1->jointMatrices == 0) || (arg1->unique_id == 0)) {
        return gdl;
    }
    var_s0 = gActorAttachments;
    while (var_s0 != 0) {
        temp_s1 = var_s0->next;
        if ((var_s0->actorId != arg1->unique_id) || (var_s0->opacity == 0)) {
            var_s0 = temp_s1;
            continue;
        }
        gdl = attachment_draw((Game5D2C0Command *)gdl, var_s0, arg1, viewport, arg3);
        var_s0 = temp_s1;
    }
    return gdl;
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);

s32 attachment_resolve_matrices(ActorAttachment *attachment, Actor *actor, s32 *matrixOut, s32 *parentOut) {
    if (attachment->model != 0) {
        if (attachment->model->matricesReady == 0) {
            return 0;
        }
        *matrixOut = (s32)attachment->model->matrices[gFrameBufferIndex];
        *parentOut = (s32)attachment->model->parentMatrix[gFrameBufferIndex];
    } else if (attachment->matrices != 0) {
        *matrixOut = (s32)attachment->matrices + (gFrameBufferIndex << 6);
        *parentOut = (s32)&actor->jointMatrices[attachment->joint];
    } else if (attachment->parentId) {
        ActorAttachment *object = actor_find_attachment(actor, attachment->parentId, 0);

        if (object == 0) {
            return 0;
        }
        if (attachment_resolve_matrices(object, actor, matrixOut, parentOut) == 0) {
            return 0;
        }
        *matrixOut += attachment->parentJoint << 6;
    } else {
        // RULE-EXCEPTION: byte offset, &jointMatrices[joint] in one step swaps attachment and matrixOut (0x1503107C or $s0,$a2,$zero; 0x15031080 or $s1,$a0,$zero)
        *matrixOut = (s32)actor->jointMatrices;
        *matrixOut += attachment->joint << 6;
        *parentOut = *matrixOut;
    }
    return 1;
}
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
void actor_get_draw_colors(Actor *, s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *,
                           s32 *, s32 *);
void actor_get_draw_rgb(s32, void *);
void actor_set_fog_alpha(void *, s32 *, s32);
void actor_allocate_view_lights(Actor *);
s32 flat_asset_load(s32, s32 *, s32, s32);
struct Game18A8F0LightOutput;
Gfx *lights_draw_nearest(Gfx *, s32, s32, s32, s32, u32, struct Game18A8F0LightOutput *, s32,
                   Ambient *, u8 *, s32, u8 *, s32, PointLight **);
Gfx *lights_write_commands(Gfx *, const struct Game18A8F0LightOutput *, u8, u8, const Ambient *);
Game5D2C0Command *attachment_draw_reflections(Game5D2C0Command *, ActorAttachment *, s32, s32, s32);

s32 attachment_draw(Game5D2C0Command *dl, ActorAttachment *arg1, Actor *arg2, s32 viewport, s32 arg4) {
    s32 matrix;
    s32 parent;
    s32 scale;
    s32 enabled;
    s32 status;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 alpha;
    s32 exceeded;
    s32 color[4];
    s32 created;
    s32 original;
    s32 flags;
    s32 i;
    s32 segment;

    original = (s32)dl;
    if (arg1->matrixReady == 0) {
        return (s32)dl;
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xE7000000; g->w1 = 0; }
    alpha = arg1->opacity;
    scale = actor_get_view_opacity(arg2, viewport);
    if (scale != 0xFF) {
        alpha = (scale * alpha) >> 8;
    }
    if (alpha < 0xFF) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)gActorFadedRenderLists; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)gActorFullAlphaRenderLists; }
    }
    if (attachment_resolve_matrices(arg1, arg2, &matrix, &parent) == 0) {
        return (s32)dl;
    }
    actor_get_draw_rgb(arg2 - gActors, color);
    if (gSceneHeader->fogEnd != 0) {
        actor_set_fog_alpha((u8 *)&gActors[arg2 - gActors], color, viewport);
    } else {
        color[3] = 0xFF;
    }
    actor_get_draw_colors(arg2, viewport, alpha, color, &primR, &primG, &primB, &envR, &envG, &envB, &fogR,
                          &fogG, &fogB, &fogA);
    enabled = 1;
    fogMode = gSceneHeader->fogEnd;
    kind = arg2->drawFlags & 0xC;
    if (kind == 0xC) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x20000; }
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BFFFFF; g->w1 = 0; }
    } else if (kind != 8 && !(arg1->flags & 1)) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    } else if (gAmbientLightChanged != 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x420000; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    }
    if (enabled) {
        // RULE-EXCEPTION: value-neutral casts on the light, the reference keeps the loaded value at 0x50($sp) (0x150314A8, 0x150314C8); with pointer tests it stays in $v1 and gets no stack home
        if (arg2->viewLights[viewport] == NULL) {
            actor_allocate_view_lights(arg2);
            created = 1;
        } else {
            created = 0;
        }
        if (arg2->viewLights[viewport] != NULL) {
            flags = (arg2->snapUpdates != 0 || created) ? 0xA : 2;
            if (arg2->drawType != 5 && arg2->lightCounts[1] != 0 && (arg2->drawFlags & 0xC) && !created) {
                dl = (Game5D2C0Command *)lights_write_commands((Gfx *)dl, arg2->viewLights[viewport],
                    arg2->lightCounts[0], arg2->lightCounts[1], (Ambient *)arg2->ambientLight + gFrameBufferIndex);
            } else {
                dl = (Game5D2C0Command *)lights_draw_nearest((Gfx *)dl, viewport, (s32)arg2->x_position,
                    (s32)arg2->y_position, (s32)arg2->z_position, arg2->groundMaterial,
                    arg2->viewLights[viewport], arg2->lightCounts[0], (Ambient *)arg2->ambientLight + gFrameBufferIndex,
                    &arg2->lightCounts[1], 2, arg2->ambientColor, flags, gLevelLights);
            }
        }
    }
    if (fogMode == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(gFogColor[0], 24, 8) | SHL(gFogColor[1], 16, 8) | SHL(gFogColor[2], 8, 8) | SHL(fogA, 0, 8)); }
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFA00F200; g->w1 = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFB000000; g->w1 = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(alpha, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB06000C; g->w1 = matrix; }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB060004; g->w1 = (u32)arg1->vertices[gFrameBufferIndex]; }
    if (arg1->textures[0]) {
        segment = flat_asset_load(arg1->textures[0], &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060018; g->w1 = segment; }
    }
    if (arg1->textures[1]) {
        segment = flat_asset_load(arg1->textures[1], &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB06001C; g->w1 = segment; }
    }
    if (arg4 == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
        for (i = 0; i < arg1->partCount; i++) {
            if (!(arg1->hiddenParts & (1 << i))) {
                { Game5D2C0Command *g = dl++; g->w0 = 0xDE000000; g->w1 = (u32)arg1->displayLists[i]; }
            }
        }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x200; }
        dl = attachment_draw_reflections(dl, arg1, envR, envG, envB);
    }
    exceeded = (gDisplayListLimit < (Gfx *)dl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return (s32)dl;
}
ActorAttachment *actor_find_attachment(Actor *arg0, s32 arg1, s32 arg2);

void actor_set_attachment_opacity(Actor *actor, s32 attachmentId, s32 opacity, s32 occurrence) {
    ActorAttachment *attachment;

    attachment = actor_find_attachment(actor, attachmentId, occurrence);
    if (attachment != 0) {
        attachment->opacity = (u8) opacity;
    }
}

ActorAttachment *actor_find_attachment(Actor *arg0, s32 arg1, s32 arg2) {
    s32 key;
    ActorAttachment *var_v1;
    ActorAttachment *next;

    key = arg0->unique_id;
    if (key == 0) {
        return 0;
    }
    var_v1 = gActorAttachments;
    while (var_v1 != 0) {
        next = var_v1->next;
        if ((key == var_v1->actorId) && (arg1 == var_v1->id)) {
            if (arg2 != 0) {
                arg2--;
                var_v1 = next;
                continue;
            }
            return var_v1;
        }
        var_v1 = next;
    }
    return 0;
}
ActorAttachment *attachment_find_by_id(s32 attachmentId, Actor *preferredActor) {
    u8 key;
    ActorAttachment *next;
    ActorAttachment *cursor;

    if (preferredActor != 0) {
        cursor = gActorAttachments;
        if (cursor != 0) {
            key = preferredActor->unique_id;
            do {
                next = cursor->next;
                if ((cursor->actorId == key) && (attachmentId == cursor->id)) {
                    return cursor;
                }
                cursor = next;
            } while (next != 0);
        }
    }
    cursor = gActorAttachments;
    if (cursor != 0) {
        do {
            next = cursor->next;
            if (attachmentId == cursor->id) {
                return cursor;
            }
            cursor = next;
        } while (next != 0);
    }
    return 0;
}
s32 player_get_stat(s16, s16);
void actor_ground_spray_create(Actor *, u8, s32);
void attachment_trail_create(Actor *, u8, s32);
void actor_view_timer_create();
void twin_jets_create(void *, u8, s32);

void attachment_apply_actor_effects(ActorAttachment *attachment, Actor *actor) {
    s32 type = attachment->type;
    ActorExtension *node;

    switch (type) {
    case 0x37:
        actor_view_timer_create(actor);
        break;
    case 0x5A:
        node = actor->extension;
        if (node != 0) {
            node->extraHeight += 0xAA;
        }
        break;
    case 0x90:
        actor->hiddenJoints |= 0x70;
        break;
    case 0x8F:
        actor->hiddenJoints |= 0xE00;
        break;
    case 0x49:
        light_effect_create_swing_at_joint(actor, 0xFF, 1);
        break;
    case 0x5D:
        attachment_trail_create(actor, 0xFF, 1);
        actor_ground_spray_create(actor, 0xFF, 1);
        break;
    case 0x3D:
        twin_jets_create(actor, 0xFF, 1);
        break;
    case 0x1D:
        actor_point_trail_create(actor, 0, 2, 0xFF, 1);
        break;
    case 0x5E:
    case 0x85:
        actor->hiddenJoints |= 0x6000;
        break;
    case 0x8D:
        if (player_get_stat(0, 6) < 0x64) {
            attachment->textures[0] = gAttachment8DBelow100Texture;
        } else {
            attachment->textures[0] = gAttachment8DAtLeast100Texture;
        }
        break;
    case 0x82:
        actor_point_trail_create(actor, 6, -1, 0xFF, 1);
        break;
    }
}
typedef struct {
    void *object;
    u8 id;
} GameCoreMessage;

void sound_stop_dynamic(void *, void *, s32);
s32 attachment_update_dynamic_sound();
void actor_view_timer_send_cancel(void *);
void beam_effect_send_owner_event(void *);
void trail_effect_send_event(void *, u8);
void twin_jets_request_removal(void *);
void gun_smoke_stop(void *);
void actor_point_trails_send_stop(void *);

void attachment_clear_actor_effects(ActorAttachment *attachment) {
    Actor *object;
    GameCoreMessage first;
    GameCoreMessage second;

    object = actor_find_by_id(attachment->actorId);
    if (object != 0) {
        switch (attachment->type) {
        case 0x5A:
            if (object->extension != 0) {
                object->extension->extraHeight -= 0xAA;
            }
            break;
        case 0x90:
            object->hiddenJoints &= ~0x70;
            break;
        case 0x8F:
            object->hiddenJoints &= ~0xE00;
            break;
        case 0x37:
        case 0x4B:
        case 0x4C:
            sound_stop_dynamic((void *)&attachment_update_dynamic_sound, attachment, (s32)object);
            if (attachment->type == 0x37) {
                actor_view_timer_send_cancel(object);
            }
            break;
        case 0x49:
            first.object = object;
            first.id = object->unique_id;
            light_effect_send_event(0x10, 0x29, (s32)&first);
            break;
        case 0x5D:
            second.object = object;
            second.id = object->unique_id;
            trail_effect_send_event((s32 *)(s32)&second, 0x2E);
            timed_effect_send_event((s32 *)(s32)&second, 0x2F);
            break;
        case 0x3D:
            twin_jets_request_removal(object);
            break;
        case 0x1A:
        case 0x1B:
        case 0x5F:
        case 0x65:
        case 0x66:
            gun_smoke_stop(object);
            break;
        case 0x1D:
        case 0x82:
            actor_point_trails_send_stop(object);
            break;
        case 0x5E:
        case 0x85:
            object->hiddenJoints &= ~0x6000;
            break;
        }
        switch (attachment->id) {
        case 0x16:
        case 0x63:
        case 0x89:
            beam_effect_send_owner_event(object);
            gun_smoke_stop(object);
            break;
        }
    }
}
s32 attachment_cycle_texture(ActorAttachment *attachment, Actor *actor) {
    s32 frame;

    frame = attachment->unk_38;
    if (frame >= 3) {
        frame = 5 - frame;
    }
    attachment->textures[0] = (s16)gSharedTextureIds[frame + 9];
    attachment->unk_38 = attachment->unk_38 + 1;
    if (attachment->unk_38 >= 6) {
        attachment->unk_38 = 0;
    }
    return 0;
}

s32 attachment_animate_fourth_tile(ActorAttachment *attachment, Actor *actor) {
    AnimationPlayback *object;
    Game5D2C0Command *commands;
    f32 factor;
    u32 index;
    s32 count;

    object = actor->animation;
    if (object == 0) {
        return 0;
    }
    commands = (Game5D2C0Command *)*attachment->displayLists;
    if (commands == 0) {
        return 0;
    }
    if (actor->animationId.uh == 0x55) {
        factor = 1.0f;
    } else if (actor->animationId.uh == 0x56) {
        factor = 0.0f;
    } else {
        if ((object->animationTime >= 0.0f) && (object->animationTime <= 120.0f)) {
            factor = object->animationTime * 0.008333334f;
            factor = 1.0f - factor;
        } else {
            factor = 0.0f;
        }
    }
    index = 0;
    count = 4;
    do {
        count--;
        while (*(s8 *)&commands[index].w0 != -14) {
            index++;
        }
        if (count != 0) {
            index++;
        }
    } while (count != 0);
    commands[index].w0 = (((s32)(25.0f * factor + 2.0f)) & 0xFFF) | 0xF2002000;
    return 0;
}

void animation_save_for_blend(AnimationPlayback *);

s32 attachment_select_animation(ActorAttachment *attachment, Actor *actor) {
    AnimationPlayback *linked;
    s32 id;
    s32 kind;
    s32 anim;
    AttachedModel *head;
    s32 current;
    AttachedModel *link;
    f32 end;
    s32 copy;

    linked = actor->animation;
    id = -1;
    head = attachment->model;
    if (head == NULL) {
        return 0;
    }
    current = head->animation.animationId & ~0x8000;
    copy = 1;
    anim = actor->animationId.uh;
    switch (actor->id) {
    case 0x58:
        if (attachment->type == 0x9B) {
            attachment->joint = 0x12;
        }
        switch (anim) {
        case 0x27:
            id = 3;
            break;
        case 0x28:
            id = 4;
            break;
        case 2:
            id = 1;
            break;
        case 3:
            id = 0;
            break;
        default:
            id = 0;
            if (attachment->type == 0x9B) {
                id = 3;
            }
            break;
        }
        break;
    case 0x5B:
        id = 0;
        break;
    case 0x5A:
    case 0x74:
    case 0x7A:
        if (actor->unk2E8 != 0) {
            attachment->textures[0] = gSharedTextureIds[15];
        } else {
            attachment->textures[0] = gSharedTextureIds[14];
        }
        switch (anim) {
        case 6:
            id = 7;
            break;
        case 38:
        case 39:
            id = 0xF;
            break;
        case 1:
        case 42:
            id = 3;
            break;
        case 0:
            id = 5;
            break;
        case 3:
            id = 6;
            break;
        case 7:
            id = 2;
            break;
        case 10:
            id = 4;
            break;
        case 15:
        case 30:
            id = 8;
            break;
        case 19:
            id = 0xD;
            break;
        case 4:
            id = 9;
            break;
        case 5:
            id = 0xA;
            break;
        case 16:
            id = 0xB;
            break;
        case 8:
            id = 0x10;
            break;
        case 20:
            id = 0xE;
            break;
        case 21:
            id = 0xE;
            break;
        case 0x50:
            id = 0x13;
            break;
        case 0x51:
            id = 0x14;
            break;
        default:
            id = 6;
            break;
        }
        break;
    default:
        switch (attachment->type) {
        case 0x9E:
            attachment->joint = 9;
            attachment->parentId = 0x41;
            attachment->parentJoint = 1;
            switch (anim) {
            case 0x1D6:
                id = 1;
                break;
            case 0x1D7:
                id = 2;
                attachment->joint = 0x13;
                break;
            case 0x257:
                id = 4;
                attachment->joint = 0x13;
                break;
            case 0x275:
                id = 5;
                attachment->joint = 0x13;
                break;
            case 0x1D8:
                id = 3;
                break;
            }
            copy = 0;
            if (attachment->joint == 0x13) {
                attachment->parentId = 0;
            }
            break;
        case 0x9B:
            id = 0;
            if (actor->drawType == 5) {
                attachment->joint = 0;
            } else if (actor->id == 0x8B) {
                attachment->joint = 6;
                switch (anim) {
                case 12:
                    id = 6;
                    break;
                case 19:
                    id = 7;
                    break;
                }
            } else {
                attachment->joint = 9;
                switch (anim) {
                case 0x22E:
                    id = 5;
                    break;
                case 0x1B7:
                    id = 1;
                    break;
                case 0x1B8:
                    id = 2;
                    break;
                }
            }
            break;
        case 0x9F:
            id = 0;
            if (actor->drawType == 5) {
                attachment->joint = 0;
            } else if (actor->id == 0xB5) {
                attachment->joint = 0x12;
                switch (anim) {
                case 0x34:
                    id = 1;
                    break;
                case 0x35:
                    id = 2;
                    break;
                case 0x36:
                    id = 3;
                    break;
                case 0x37:
                    id = 4;
                    break;
                }
            } else {
                attachment->joint = 9;
            }
            break;
        case 0x9C:
            id = 8;
            break;
        case 0x9D:
            id = 0;
            if (actor->drawType == 5) {
                attachment->joint = 0;
            } else if (actor->id == 0x8B) {
                attachment->joint = 6;
                switch (anim) {
                case 0x13:
                case 0x20:
                    id = 4;
                    break;
                case 0x22:
                    id = 3;
                    break;
                }
            } else {
                attachment->joint = 9;
                switch (anim) {
                case 0x21C:
                    id = 1;
                    break;
                case 0x241:
                    id = 2;
                    break;
                }
            }
            break;
        case 0x9A:
            kind = actor->id;
            switch (kind) {
            case 0x87:
                attachment->joint = 0x12;
                switch (anim) {
                default:
                    id = 0;
                    break;
                case 1:
                    id = 1;
                    break;
                case 5:
                    id = 2;
                    break;
                }
                break;
            case 0x99:
                attachment->joint = 0x15;
                switch (anim) {
                case 20:
                    id = 3;
                    break;
                case 21:
                    id = 4;
                    break;
                case 22:
                    id = 5;
                    break;
                case 23:
                    id = 6;
                    break;
                case 24:
                    id = 7;
                    break;
                case 26:
                    id = 8;
                    break;
                case 27:
                    id = 9;
                    break;
                case 28:
                    id = 0xA;
                    break;
                case 29:
                    id = 0xB;
                    break;
                case 30:
                    id = 0xC;
                    break;
                case 31:
                    id = 0xD;
                    break;
                case 32:
                    id = 0xE;
                    break;
                case 33:
                    id = 0xF;
                    break;
                case 34:
                    id = 0x10;
                    break;
                case 35:
                    id = 0x11;
                    break;
                default:
                    id = 0;
                    break;
                }
                break;
            }
            break;
        case 0x8D:
            switch (anim) {
            default:
                id = 0;
                break;
            case 0x323:
                id = 1;
                break;
            case 0x324:
                id = 2;
                break;
            }
            break;
        case 0x8E:
            switch (anim) {
            case 0xB4:
                id = 0;
                break;
            case 0xB6:
                id = 1;
                break;
            case 0xB5:
                id = 2;
                break;
            case 0xDD:
                id = 3;
                break;
            case 0xDE:
                id = 3;
                break;
            default:
                return 1;
            }
            break;
        case 0x8F:
        case 0x90:
            switch (anim) {
            case 0xB9:
                id = 1;
                break;
            case 0xAE:
                id = 2;
                break;
            case 0xDA:
                id = 3;
                break;
            case 0x104:
                id = 4;
                break;
            case 0x107:
                id = 5;
                break;
            case 0x10B:
                id = 6;
                break;
            case 0x11E:
                id = 7;
                break;
            case 0x11F:
                id = 8;
                break;
            case 0x134:
                id = 9;
                break;
            case 0x135:
                id = 0xA;
                break;
            case 0x136:
                id = 0xB;
                break;
            case 0x13B:
                id = 0xD;
                break;
            case 0x13C:
                id = 0xE;
                break;
            case 0x145:
                id = 0xF;
                break;
            case 0x146:
                id = 0x10;
                break;
            case 0x141:
                id = 0x11;
                break;
            case 0x147:
                id = 0x12;
                break;
            case 0x14B:
                id = 0x16;
                break;
            case 0x14A:
                id = 0x15;
                break;
            case 0x149:
                id = 0x14;
                break;
            case 0x148:
                id = 0x13;
                break;
            case 0x151:
                id = 0x18;
                break;
            case 0x17F:
                id = 0x1A;
                break;
            case 0x180:
                id = 0x1B;
                break;
            case 0x181:
                id = 0x1C;
                break;
            case 0x182:
                id = 0x1D;
                break;
            case 0x186:
                id = 0x1E;
                break;
            case 0x187:
                id = 0x1F;
                break;
            case 0x189:
                id = 0x20;
                break;
            case 0x18C:
                id = 0x21;
                break;
            case 0x18D:
                id = 0x22;
                break;
            case 0x18E:
                id = 0x23;
                break;
            case 0x1A0:
                id = 0x24;
                break;
            case 0x1A3:
                id = 0x25;
                break;
            case 0x1B3:
                id = 0x26;
                break;
            case 0x1B4:
                id = 0x27;
                break;
            case 0x1B5:
                id = 0x28;
                break;
            case 0x1B6:
                id = 0x29;
                break;
            case 0x1B7:
                id = 0x2A;
                break;
            case 0x1B8:
                id = 0x2B;
                break;
            case 0x1BD:
                id = 0x2C;
                break;
            case 0x1BE:
                id = 0x2D;
                break;
            case 0x1BF:
                id = 0x2E;
                break;
            case 0x1C0:
                id = 0x2F;
                break;
            case 0x1C1:
                id = 0x30;
                break;
            case 0x1C2:
                id = 0x31;
                break;
            case 0x1C3:
                id = 0x32;
                break;
            case 0x1C4:
                id = 0x33;
                break;
            case 0x1C5:
                id = 0x34;
                break;
            case 0x1C6:
                id = 0x35;
                break;
            case 0x1C7:
                id = 0x36;
                break;
            case 0x1C8:
                id = 0x37;
                break;
            case 0x1C9:
                id = 0x38;
                break;
            case 0x1CA:
                id = 0x39;
                break;
            case 0x1D1:
                id = 0x3A;
                break;
            case 0x1D2:
                id = 0x3B;
                break;
            case 0x1D3:
                id = 0x3C;
                break;
            case 0x1D5:
                id = 0x3D;
                break;
            case 0x1D9:
                id = 0x3E;
                break;
            case 0x1DA:
                id = 0x3F;
                break;
            case 0x1DB:
                id = 0x40;
                break;
            case 0x1E3:
                id = 0x41;
                break;
            case 0x1E4:
                id = 0x42;
                break;
            case 0x1E5:
                id = 0x43;
                break;
            case 0x1E6:
                id = 0x44;
                break;
            case 0x1E7:
                id = 0x45;
                break;
            case 0x1E8:
                id = 0x47;
                break;
            case 0x1E9:
                id = 0x44;
                break;
            case 0x1F0:
                id = 0x48;
                break;
            case 0x1F1:
                id = 0x49;
                break;
            case 0x1F2:
                id = 0x4A;
                break;
            case 0x201:
                id = 0x4B;
                break;
            case 0x202:
                id = 0x4D;
                break;
            case 0x203:
                id = 0x4E;
                break;
            case 0x204:
                id = 0x4F;
                break;
            case 0x200:
                id = 0x50;
                break;
            case 0x205:
                id = 0x51;
                break;
            case 0x208:
                id = 0x52;
                break;
            case 0x209:
                id = 0x53;
                break;
            case 0x20A:
                id = 0x54;
                break;
            case 0x20B:
                id = 0x55;
                break;
            case 0x20C:
                id = 0x56;
                break;
            case 0x211:
                id = 0x57;
                break;
            case 0x212:
                id = 0x58;
                break;
            case 0x216:
                id = 0x59;
                break;
            case 0x217:
                id = 0x5A;
                break;
            case 0x218:
                id = 0x5B;
                break;
            case 0x219:
                id = 0x5C;
                break;
            case 0x21A:
                id = 0x5D;
                break;
            case 0x21B:
                id = 0x5E;
                break;
            case 0xA8:
                id = 0x5F;
                break;
            case 0x1FD:
                id = 0x4C;
                break;
            case 0x228:
                id = 0x62;
                break;
            case 0x22E:
                id = 0x63;
                break;
            case 0x22F:
                id = 0x64;
                break;
            case 0x232:
                id = 0x61;
                break;
            case 0x220:
                id = 0x60;
                break;
            case 0x23A:
                id = 0x65;
                break;
            case 0x23B:
                id = 0x66;
                break;
            case 0x24D:
                id = 0x6E;
                break;
            case 0x21C:
                id = 0x6F;
                break;
            case 0x241:
                id = 0x70;
                break;
            case 0x23C:
                id = 0x67;
                break;
            case 0x24B:
                id = 0x6D;
                break;
            case 0x24A:
                id = 0x6C;
                break;
            case 0x249:
                id = 0x6B;
                break;
            case 0x248:
                id = 0x6A;
                break;
            case 0x246:
                id = 0x69;
                break;
            case 0x245:
                id = 0x68;
                break;
            case 0x25C:
                id = 0x71;
                break;
            case 0x25D:
                id = 0x72;
                break;
            case 0x25E:
                id = 0x73;
                break;
            case 0x260:
                id = 0x74;
                break;
            case 0x266:
                id = 0x77;
                break;
            case 0x267:
                id = 0x78;
                break;
            case 0x268:
                id = 0x79;
                break;
            case 0x26A:
                id = 0x7A;
                break;
            case 0x26B:
                id = 0x7B;
                break;
            case 0x26C:
                id = 0x7C;
                break;
            case 0x26D:
                id = 0x7D;
                break;
            case 0x275:
                id = 0x7E;
                break;
            case 0x1D6:
                id = 0x7F;
                break;
            case 0x1D7:
                id = 0x86;
                break;
            case 0x1D8:
                id = 0x85;
                break;
            case 0x276:
                id = 0x80;
                break;
            case 0x277:
                id = 0x81;
                break;
            case 0x278:
                id = 0x82;
                break;
            case 0x265:
                id = 0x76;
                break;
            case 0x27F:
                id = 0x83;
                break;
            case 0x280:
                id = 0x84;
                break;
            case 0x281:
                id = 0x87;
                break;
            case 0x282:
                id = 0x88;
                break;
            case 0x290:
                id = 0x89;
                break;
            case 0x291:
                id = 0x8A;
                break;
            case 0x292:
                id = 0x8B;
                break;
            case 0x293:
                id = 0x8C;
                break;
            case 0x294:
                id = 0x8D;
                break;
            case 0x295:
                id = 0x8E;
                break;
            case 0x298:
                id = 0x8F;
                break;
            case 0x29A:
                id = 0x90;
                break;
            case 0x29B:
                id = 0x91;
                break;
            case 0x29C:
                id = 0x92;
                break;
            case 0x29D:
                id = 0x93;
                break;
            case 0x2A9:
                id = 0x94;
                break;
            case 0x2AA:
                id = 0x95;
                break;
            case 0x2AC:
                id = 0x96;
                break;
            case 0x2AD:
                id = 0x97;
                break;
            case 0x2AE:
                id = 0x98;
                break;
            case 0x2AF:
                id = 0x99;
                break;
            case 0x2B0:
                id = 0x9A;
                break;
            case 0x2B2:
                id = 0x9B;
                break;
            case 0x2B3:
                id = 0x9C;
                break;
            case 0x2B4:
                id = 0x9D;
                break;
            case 0x2B5:
                id = 0x9E;
                break;
            case 0x2B6:
                id = 0x9F;
                break;
            case 0x2B8:
                id = 0xA0;
                break;
            case 0x2B9:
                id = 0xA1;
                break;
            case 0x2BA:
                id = 0xA2;
                break;
            case 0x2BB:
                id = 0xA3;
                break;
            case 0x2BC:
                id = 0xA4;
                break;
            case 0x2BD:
                id = 0xA5;
                break;
            case 0x2BE:
                id = 0xA6;
                break;
            case 0x2BF:
                id = 0xA7;
                break;
            case 0x2C0:
                id = 0xA8;
                break;
            case 0x2C1:
                id = 0xA9;
                break;
            case 0x2C4:
                id = 0xAA;
                break;
            case 0x2CF:
                id = 0xAB;
                break;
            case 0x2DA:
                id = 0xAC;
                break;
            case 0x2DB:
                id = 0xAD;
                break;
            case 0x2DD:
                id = 0xAE;
                break;
            case 0x2DC:
                id = 0xAF;
                break;
            case 0x2D9:
                id = 0xB0;
                break;
            case 0x2DF:
                id = 0xB1;
                break;
            case 0x2E0:
                id = 0xB2;
                break;
            case 0x2E1:
                id = 0xB3;
                break;
            case 0x2E2:
                id = 0xB4;
                break;
            case 0x2E3:
                id = 0xB5;
                break;
            case 0x2EC:
                id = 0xB6;
                break;
            case 0x2ED:
                id = 0xB7;
                break;
            case 0x2EE:
                id = 0xB8;
                break;
            case 0x2EF:
                id = 0xB9;
                break;
            case 0x2F0:
                id = 0xBA;
                break;
            case 0x2F1:
                id = 0xBB;
                break;
            case 0x2F8:
                id = 0xBC;
                break;
            case 0x2F9:
                id = 0xBD;
                break;
            case 0x301:
                id = 0xBE;
                break;
            case 0x304:
                id = 0xBF;
                break;
            case 0x305:
                id = 0xC0;
                break;
            case 0x306:
                id = 0xC1;
                break;
            case 0x307:
                id = 0xC2;
                break;
            case 0x308:
                id = 0xC3;
                break;
            case 0x309:
                id = 0xC4;
                break;
            case 0x30A:
                id = 0xC5;
                break;
            case 0x30B:
                id = 0xC6;
                break;
            case 0x30C:
                id = 0xC7;
                break;
            case 0x30D:
                id = 0xC8;
                break;
            case 0x30E:
                id = 0xC9;
                break;
            case 0x30F:
                id = 0xCA;
                break;
            case 0x314:
                id = 0xCB;
                break;
            case 0x315:
                id = 0xCC;
                break;
            case 0x316:
                id = 0xCD;
                break;
            case 0x317:
                id = 0xCE;
                break;
            case 0x318:
                id = 0xCF;
                break;
            case 0x319:
                id = 0xD0;
                break;
            case 0x31C:
                id = 0xD1;
                break;
            case 0x31D:
                id = 0xD2;
                break;
            case 0x31E:
                id = 0xD3;
                break;
            case 0x320:
                id = 0xD4;
                break;
            case 0x31F:
                id = 0xD5;
                break;
            case 0x321:
                id = 0xD6;
                break;
            case 0x322:
                id = 0xD7;
                break;
            case 0x323:
                id = 0xD8;
                break;
            case 0x324:
                id = 0xD9;
                break;
            case 0x326:
                id = 0xDA;
                break;
            case 0x327:
                id = 0xDB;
                break;
            case 0x328:
                id = 0xDC;
                break;
            case 0x32B:
                id = 0xDD;
                break;
            case 0x32C:
                id = 0xDE;
                break;
            case 0x32D:
                id = 0xDF;
                break;
            case 0x32E:
                id = 0xE0;
                break;
            case 0x32F:
                id = 0xE1;
                break;
            case 0x330:
                id = 0xE2;
                break;
            case 0x331:
                id = 0xE3;
                break;
            case 0x332:
                id = 0xE4;
                break;
            case 0x333:
                id = 0xE5;
                break;
            case 0x334:
                id = 0xE6;
                break;
            case 0x335:
                id = 0xE7;
                break;
            case 0x345:
                id = 0xE8;
                break;
            case 0x347:
                id = 0xEA;
                break;
            case 0x348:
                id = 0xEB;
                break;
            case 0x349:
                id = 0xEC;
                break;
            case 0x34A:
                id = 0xED;
                break;
            case 0x34B:
                id = 0xEE;
                break;
            case 0x34C:
                id = 0xEF;
                break;
            case 0x34D:
                id = 0xF0;
                break;
            case 0x240:
                id = 0xE9;
                break;
            default:
                id = 0;
                break;
            }
            break;
        case 0x83:
            switch (anim) {
            case 0x5E:
                id = 0;
                break;
            case 0x5F:
            case 0xFA:
                id = 1;
                break;
            case 0x60:
                id = 2;
                break;
            case 0xB3:
                id = 3;
                break;
            default:
                return 1;
            }
            break;
        case 0x85:
            if (anim == 0x13E) {
                id = 5;
            } else if (anim == 0x13F) {
                id = 4;
            } else if (anim == 0x7C) {
                id = 2;
            } else if (actor->xz_velocity > 0.0f) {
                id = 1;
            } else {
                id = 0;
            }
            break;
        case 0x88:
            switch (anim) {
            default:
                id = 2;
                break;
            case 0x11:
                id = 0;
                break;
            case 0x26:
                id = 1;
                break;
            }
            break;
        case 0x98:
            if (actor->id == 0x8B) {
                attachment->joint = 6;
                id = 5;
                break;
            }
            switch (anim) {
            case 0x12C:
                id = 0;
                break;
            case 0x12D:
                id = 3;
                break;
            case 0x142:
                id = 4;
                break;
            case 0x12E:
            case 0x358:
                id = 2;
                break;
            case 0x2AA:
                id = 6;
                break;
            default:
                return 1;
            }
            break;
        case 0x87:
            switch (anim) {
            case 0x172:
                id = 0;
                break;
            case 0x174:
                id = 2;
                break;
            case 0x17A:
                id = 3;
                break;
            case 0x171:
            case 0x173:
                id = 1;
                break;
            default:
                return 1;
            }
            break;
        case 0x89:
            if (actor->drawType == 5) {
                id = 3;
                attachment->joint = 0;
                break;
            }
            switch (anim) {
            case 0x49:
                id = 0;
                attachment->joint = 9;
                break;
            case 0x47:
                id = 1;
                attachment->joint = 9;
                break;
            case 0x81:
                id = 2;
                attachment->joint = 0x13;
                break;
            default:
                return 1;
            }
            break;
        case 0x91:
            if (actor->drawType == 5) {
                attachment->joint = 0;
                if (actor->gravity == 0.0f) {
                    id = 3;
                } else {
                    id = 0;
                }
            } else {
                attachment->joint = 0xE;
                switch (anim) {
                default:
                    id = 4;
                    break;
                case 0x12:
                    id = 2;
                    break;
                case 0x10:
                    id = 1;
                    break;
                }
            }
            break;
        }
        break;
    }
    if (id != -1) {
        link = attachment->model;
        attached_model_start_animation(link, 0, id, 0.0f, 0.0f, 1);
    }
    if (linked != NULL) {
        head = attachment->model;
        if (id == current && linked->blendRemaining == 0x3FF) {
            animation_save_for_blend(&head->animation);
            head = attachment->model;
        }
        head->animation.animationTime = linked->animationTime;
        head = attachment->model;
        // rom-evidence: beqz t1 at 0x15033144 tests copy before the unk_39/previousFrameStride tests
        if (!copy) { // RULE-EXCEPTION: empty test, the ROM keeps id in a2 and head in a3; 2903 with `copy && (...)`
        } else if (head->animation.previousNextFrameOffset != 0 || head->animation.previousFrameStride == 0) {
            head->animation.blendStep = linked->blendStep;
            attachment->model->animation.blendRemaining = linked->blendRemaining;
            head = attachment->model;
        }
        end = head->animation.duration - 1.0f;
        if (end <= head->animation.animationTime) {
            head->animation.animationTime = end;
        }
    }
    return 0;
}

s32 attachment_sync_animation_time(ActorAttachment *attachment, Actor *actor) {
    AnimationPlayback *animation;
    AttachedModel *state;
    s32 temp_t7;
    f32 duration;

    animation = actor->animation;
    state = attachment->model;
    if (state == NULL) {
        return 0;
    }
    temp_t7 = actor->unk2E4.w & 0xFF;
    if (temp_t7 != 0xFF) {
        attached_model_start_animation(state, 0, temp_t7, 1.0f, 0.0f, 1);
    }
    if (animation != NULL) {
        attachment->model->animation.animationTime = animation->animationTime;
        state = attachment->model;
        duration = state->animation.duration;
        if (duration <= state->animation.animationTime) {
            state->animation.animationTime = duration - 1.0f;
        }
    }
    return 0;
}

s32 attachment_play_until_animation_end(ActorAttachment *attachment, Actor *actor) {
    AttachedModel *model;

    model = attachment->model;
    if (model == 0) {
        return 0;
    }
    if ((model->animation.animationId & 0x8000) != 0x8000) {
        attached_model_start_animation(model, 0, 0, 1.0f, 0.0f, 1);
        model = attachment->model;
    }
    if ((model->animation.duration - 1.0f) <= model->animation.animationTime) {
        return 1;
    }
    return 0;
}

s32 attachment_expire_on_dry_ground(ActorAttachment *attachment, Actor *actor) {
    if (gCutsceneState[0] == 1) {
        return 0;
    }
    if ((actor->in_water == 0) && (actor->waterY < actor->groundY)) {
        if (attachment->unk_38 > gFrameTicks) {
            attachment->unk_38 = (s32) (attachment->unk_38 - gFrameTicks);
            return 0;
        }
        return 1;
    }
    attachment->unk_38 = 0x1E;
    return 0;
}

s32 attachment_hide_near_water(ActorAttachment *attachment, Actor *actor) {
    ActorExtension *extension;

    if (gCutsceneState[0] == 1) {
        return 0;
    }
    if (actor->in_water != 0) {
        extension = actor->extension;
        if (extension != 0) {
            extension->actionStage = 0;
        }
        return 1;
    }
    if ((actor->waterY != -10000.0f) && (actor->y_position < (actor->waterY + 300.0f))) {
        attachment->opacity = 0;
    } else {
        attachment->opacity = 0xFF;
    }
    return 0;
}

s32 attachment_update_joint_and_spin(ActorAttachment *attachment, Actor *actor) {
    u8 type;

    type = attachment->type;
    switch (type) {
    case 0x27:
    case 0x35:
        if (actor->drawType == 5) {
            attachment->joint = 0;
            attachment->angleZ = (s16)(attachment->angleZ + (gFrameTicks * 0xAAA));
        }
        break;
    case 0x29:
        if (actor->drawType == 5) {
            attachment->joint = 0;
        }
        break;
    }
    return 0;
}
s32 attachment_scroll_tile(ActorAttachment *attachment, Actor *actor) {
    s32 w1;
    s32 width;
    s32 startS;
    s32 startT;
    s32 height;
    s32 commandIndex;
    s32 stepS;
    s32 s;
    s32 t;
    u8 *commands;
    s32 var_v1;
    Gfx *tile;

    commands = 0;
    var_v1 = 0;
    stepS = 0;
    if (attachment->type == 0x37) {
        var_v1 = 4;
        stepS = -0x64;
        commands = (u8 *)attachment->displayLists[0];
    }
    if (commands != 0) {
        commandIndex = 0;
        if (var_v1 != 0) {
            do {
                var_v1 -= 1;
                if (*(s8 *)((commandIndex << 3) + (s32)commands) != -0xE) {
                    do {
                        commandIndex += 1;
                    } while (*(s8 *)((commandIndex << 3) + (s32)commands) != -0xE);
                }
                if (var_v1 != 0) {
                    commandIndex += 1;
                }
            } while (var_v1 != 0);
        }
        tile = (Gfx *)commands + commandIndex;
        var_v1 = tile->words.w0;
        w1 = tile->words.w1;
        width = ((w1 >> 0xC) & 0xFFF) + 2;
        startS = s = ((var_v1 >> 0xC) & 0xFFF) + stepS;
        startT = t = var_v1 & 0xFFF;
        if (startS >= width) {
            s = startS - width;
        }
        if (s < 0) {
            s += width;
        }
        height = (w1 & 0xFFF) + 2;
        if (startT >= height) {
            t = startT - height;
        }
        if (t < 0) {
            t += height;
        }
        tile->words.w0 = (((s & 0xFFF) << 0xC) | 0xF2000000 | (t & 0xFFF));
    }
    return 0;
}
void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_invert_rigid(u8 *, void *);
void matrix_multiply(void *, void *, void *);
void matrix_set_scaled_rotation(void *, f32, f32, f32, f32, f32, f32);
void guMtxL2F(void *, s32);
s32 actor_add_attachment_set(s32, s32, f32, s32);

void *attachment_create_from_actor_transform(Actor *sourceActor, Actor *targetActor, s32 setId, s32 joint,
                                             s32 arg4, s32 arg5) {
    ActorAttachment *sp164;
    u8 sp124[0x40];
    f32 spE4[16];
    f32 spA4[16];
    u8 sp64[0x40];
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    u32 sp54;
    u32 sp50;
    u32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 temp_fv0;
    ActorAttachment *temp_v0;

    if (targetActor->jointMatrices == NULL) {
        return 0;
    }
    temp_v0 = (ActorAttachment *)actor_add_attachment_set((s32)targetActor, setId, 1.0f, 0);
    sp164 = temp_v0;
    if (temp_v0 != 0) {
        temp_v0->joint = (s8) joint;
        temp_v0->scale = sourceActor->xz_scale;
        if (arg4 != 0) {
            temp_v0->unk_16 = temp_v0->unk_16 & 0xFFFB;
        } else {
            temp_v0->unk_16 = temp_v0->unk_16 | 4;
        }
        guMtxL2F(sp124, (s32)&targetActor->jointMatrices[joint]);
        matrix_invert_rigid(sp124, spE4);
        temp_fv0 = sourceActor->xz_scale;
        matrix_set_scaled_rotation(spA4, sourceActor->pitch, sourceActor->yaw, sourceActor->roll, temp_fv0,
                      sourceActor->y_scale, temp_fv0);
        spA4[12] = sourceActor->x_position;
        spA4[13] = sourceActor->y_position;
        spA4[14] = sourceActor->z_position;
        spA4[3] = 0.0f;
        spA4[7] = 0.0f;
        spA4[11] = 0.0f;
        spA4[15] = 1.0f;
        matrix_multiply(spA4, spE4, sp64);
        matrix_decompose(sp64, (s32) &sp60, (s32) &sp5C, (s32) &sp58, (s32) &sp48, (s32) &sp44, (s32) &sp40, (s32) &sp54, (s32) &sp50, (s32) &sp4C);
        if (arg5 != 0) {
            sp58 = 0.0f;
            sp5C = 0.0f;
            sp60 = 0.0f;
        }
        attachment_set_placement(sp164, sp60, sp5C, sp58, sp48, sp44, sp40);
        return sp164;
    }
    return 0;
}
s32 attachment_check_allowed_animation(ActorAttachment *attachment, Actor *actor) {
    u16 animationId;

    animationId = actor->animationId.uh;
    if ((attachment->type == 0x11) && ((animationId == 0x3E) || (animationId == 0x3D) || (animationId == 0x41) ||
        (animationId == 0xD9) || (animationId == 0x138) || (animationId == 0x139))) {
        return 0;
    }
    return 1;
}

s32 attachment_toggle_texture(ActorAttachment *attachment, Actor *actor) {
    attachment->unk_38 += gFrameTicks;
    if (attachment->unk_38 >= 0x10) {
        attachment->unk_38 = 0;
        attachment->unk_3C ^= 1;
    }
    attachment->textures[0] = gSharedTextureIds[attachment->unk_3C + 25];
    return 0;
}
void beam_effect_send_owner_event(void *);
s32 beam_effect_create_preset(void *, s16, s32, u8, u8, s32);

s32 attachment_update_beam(ActorAttachment *attachment, Actor *owner) {
    s32 mode;
    s32 valid;
    ActorExtension *object;
    ActorExtension *object2;

    valid = 0;
    if (attachment->id == 0x16) {
        mode = 4;
        if (owner->animationId.uh == 0x165) {
            valid = 1;
        }
    } else if (attachment->id == 0x89) {
        mode = 6;
        if ((owner->animationId.uh == 0x221 || owner->animationId.uh == 0x223 ||
             owner->animationId.uh == 0x31B) &&
            owner->extension->aimState == 2) {
            valid = 1;
        }
    } else {
        mode = 5;
        if (owner->animationId.uh == 0x157) {
            valid = 1;
        }
    }
    if (attachment->unk_38 == 0) {
        if ((valid != 0) &&
            ((object = owner->extension, object->firstPersonView != 0) || (mode == 6)) &&
            ((object->heldButtons & 0x2000) == 0x2000) &&
            (object->attackDelay == 0)) {
            attachment->unk_38 = 1;
            beam_effect_create_preset(owner, -1, mode, 1, 0xFF, 1);
        }
    } else if ((valid == 0) ||
               (object2 = owner->extension,
                ((object2->heldButtons & 0x2000) == 0)) ||
               ((object2->firstPersonView == 0) && (mode != 6))) {
        attachment->unk_38 = 0;
        beam_effect_send_owner_event(owner);
    }
    return 0;
}
s32 attachment_scroll_tile(ActorAttachment *, Actor *);
void sound_stop_dynamic(void *, void *, s32);
s32 attachment_update_dynamic_sound();

s32 attachment_scroll_tile_and_update_sound(ActorAttachment *attachment, Actor *actor) {
    attachment_scroll_tile(attachment, actor);
    if (gCutsceneState[0] != 1) {
        if (gFrameTimeDivisor != 0) {
            if (attachment->unk_3C != 0) {
                sound_stop_dynamic((void *)&attachment_update_dynamic_sound, attachment, (s32)actor);
            }
            attachment->unk_3C = 0;
        } else if (attachment->unk_3C == 0) {
            attachment->unk_3C = sound_start_dynamic(
                0x448, (s16)(s32)actor->x_position,
                (s16)(s32)actor->y_position,
                (s16)(s32)actor->z_position,
                0x7D00, 0x3E8, 0x1F4, (void *)&attachment_update_dynamic_sound,
                attachment, actor, 0, 0) | 0x80000000;
        }
    }
    return 0;
}
void bot_add_danger_area(f32, f32, f32, s32);
s32 attachment_update_dynamic_sound();

s32 attachment_update_fuse_sound(ActorAttachment *attachment, Actor *actor) {
    s32 temp_v0;

    if (gMultiplayer != 0) {
        bot_add_danger_area(actor->x_position,
                      actor->y_position,
                      actor->z_position, 0x44610000);
    }
    if (attachment->unk_38 == 0) {
        temp_v0 = attachment->unk_3C;
        if (temp_v0 < 0x1E) {
            attachment->unk_3C = temp_v0 + gFrameTicks;
        } else {
            attachment->unk_3C = sound_start_dynamic(
                0x513, (s16)(s32)actor->x_position,
                (s16)(s32)actor->y_position,
                (s16)(s32)actor->z_position,
                0x7D00, 0x3E8, 0x1F4, &attachment_update_dynamic_sound,
                attachment, (s32)actor, 0, 0);
            attachment->unk_38 = 0x513;
        }
    }
    return 0;
}
typedef struct {
    u8 pad_0[2];
    s16 x;
    s16 y;
    s16 z;
    u8 pad_8[0x10];
    ActorAttachment *owner;
    Actor *actor;
    u8 pad_20[4];
    u16 sound;
} GameCoreSoundHandle;

void sound_start_at_actor(s32, s32, s32, s32, s32, void *);
void sound_stop(s32, void *);

s32 attachment_update_dynamic_sound(GameCoreSoundHandle *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4,
                                    s32 arg5, s16 *arg6) {
    ActorAttachment *owner;
    Actor *actor;
    ActorExtension *child;
    s32 sound;
    s32 previousSound;
    u16 handle;

    owner = arg0->owner;
    actor = arg0->actor;
    if ((owner != 0) && (actor != 0) && (actor->interaction_state != 0)) {
        arg0->x = (s16)(s32)actor->x_position;
        arg0->y = (s16)(s32)actor->y_position;
        arg0->z = (s16)(s32)actor->z_position;
        if (*arg2 != 0) {
            if (owner->type == 0x37) {
                u16 kind;

                previousSound = owner->unk_38;
                kind = actor->animationId.uh;
                sound = -1;
                if ((kind != (previousSound & 0xFFFF)) && (kind == 0x15F)) {
                    sound = (random_u32() & 3) + 0x444;
                }
                if (sound != -1) {
                    sound_start_at_actor(0, sound, 0x5DC0, 0, 0, actor);
                }
                owner->unk_38 = actor->animationId.uh;
            } else {
                child = actor->extension;
                if ((child != 0) && (child->grenadeFuse < 0x78) && (owner->unk_38 == 0x513)) {
                    owner->unk_38 = 0x3A1;
                    owner->unk_3C = sound_start_dynamic(
                        0x3A1, (s16)(s32)actor->x_position, (s16)(s32)actor->y_position,
                        (s16)(s32)actor->z_position, 0x7D00, 0x3E8, 0x1F4,
                        (void *)&attachment_update_dynamic_sound, owner, actor, 0, 0);
                    return 1;
                }
            }
            return 0;
        }
        if (owner->type == 0x37) {
            handle = arg0->sound;
            if (handle != 0) {
                sound_stop(handle, arg0);
                arg0->sound = 0;
            }
            *arg6 = 0;
            return 0;
        }
    }
    return 1;
}
s32 attachment_expire_on_draw_type_3(ActorAttachment *attachment, Actor *actor) {
    if (actor->drawType == 3) {
        return 1;
    }
    return 0;
}

s32 actor_collect_attachments(Actor *actor, ActorAttachment **attachmentsOut) {
    s32 count;
    ActorAttachment *next;
    ActorAttachment *node;

    count = 0;
    if (gActorAttachments == 0) {
        return 0;
    }
    node = gActorAttachments;
    if (gActorAttachments != 0) {
        do {
            next = node->next;
            if (node->actorId == actor->unique_id) {
                attachmentsOut[count] = node;
                count += 1;
            }
            node = next;
        } while (next != 0);
    }
    return count;
}

ActorAttachment *actor_first_attachment(Actor *actor) {
    ActorAttachment *next;
    ActorAttachment *node;

    node = gActorAttachments;
    while (node != 0) {
        next = node->next;
        if (node->actorId == actor->unique_id) {
            return node;
        }
        node = next;
    }
    return 0;
}
void attachment_swap_actor_ids(s32 firstId, s32 secondId) {
    ActorAttachment *next;
    ActorAttachment *node;

    node = gActorAttachments;
    if (node != NULL) {
        do {
            next = node->next;
            if (firstId == node->actorId) {
                node->actorId = secondId;
            } else if (secondId == node->actorId) {
                node->actorId = firstId;
            }
            node = next;
        } while (next != NULL);
    }
}

s32 attachment_check_action_9(ActorAttachment *attachment, Actor *actor) {
    ActorExtension *extension;

    if (gCutsceneState[0] == 1) {
        return 0;
    }
    extension = actor->extension;
    if ((extension != 0) && (extension->currentAction != 9) && (extension->actionStage != 3)) {
        extension->actionStage = 0U;
        return 1;
    }
    return 0;
}
s32 attachment_check_actions_12_and_22(ActorAttachment *attachment, Actor *actor) {
    u8 currentAction;
    ActorExtension *extension;

    if (gCutsceneState[0] == 1) {
        return 0;
    }
    extension = actor->extension;
    if (extension != 0) {
        currentAction = extension->currentAction;
        if ((currentAction != 0xC) && (currentAction != 0x16) && (extension->actionStage != 3)) {
            extension->actionStage = 0U;
            return 1;
        }
    }
    return 0;
}

/*
 * This unit's .data section from 0x800841C0 to 0x80084224 plus end-of-object padding to
 * 0x80084230 (one end fixed): the node callbacks attachment_update_all calls by a node's
 * non-zero callback byte (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
AttachmentCallback gAttachmentCallbacks[] = {
    NULL, attachment_update_texture_and_tile, attachment_cycle_texture,
    attachment_animate_fourth_tile, attachment_update_texture_frame,
    attachment_select_animation, attachment_play_until_animation_end,
    attachment_expire_on_dry_ground, attachment_update_light_brightness,
    attachment_sync_animation_time, attachment_throw_sprite,
    attachment_update_joint_and_spin, attachment_update_timed_tile,
    attachment_scroll_tile, attachment_check_allowed_animation,
    attachment_toggle_texture, attachment_update_beam,
    attachment_scroll_tile_and_update_sound, attachment_update_fuse_sound,
    attachment_ramp_tile_offset, attachment_expire_on_draw_type_3,
    attachment_animate_first_tile, attachment_hide_near_water,
    attachment_check_action_9, attachment_check_actions_12_and_22,
};
