#ifndef CONKER_GAME_VEC_H
#define CONKER_GAME_VEC_H

/* types.h includes this header after the base types; include types.h first. */

/* Three-float vector shared by the game overlay.
 * Promoted from 115 identical source-local copies (f32 x, y, z at 0x0, 0x4,
 * 0x8; size 0xC) under docs/decompilation-workflow.md, Shared type
 * definitions. Matched bodies keep using the same field names.
 */
typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* Three-word integer vector shared by the game overlay.
 * Promoted from 33 identical source-local copies (s32 x, y, z at 0x0, 0x4,
 * 0x8; size 0xC) under docs/decompilation-workflow.md, Shared type
 * definitions. Matched bodies keep using the same field names.
 */
typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

#endif
