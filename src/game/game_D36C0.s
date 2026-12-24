/* US game: visibility tests and the search for placed objects near a point.
 * Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *           docs/evidence/data-layout/us_visibility_padding.md
 *
 * ROM-relative 0xA6210:0xA6860, five registered routines:
 *
 *   func_150A6210  is a box in view? Uses the global x and y scales
 *   func_150A6354  tail of func_150A6210: restore two registers and return
 *   func_150A6360  is a box in view? Uses the side planes of a view record
 *     func_150A64C8  wrapper round func_150A6568 (same span)
 *   func_150A6500  wrapper round func_150A6568
 *     0x150A6538     another wrapper, no caller found (same span)
 *     func_150A6568  list the placed objects that overlap a range (same span)
 *   func_150A6760  decode one row of the visibility data into the area tree
 *
 * func_150A6210 and func_150A6360 take a matrix of 4x4 singles that turns a
 * world position into a view position, as a row vector on the left:
 *   x' = x*m[0][0] + y*m[1][0] + z*m[2][0] + m[3][0], and so on.
 * The callers of func_150A6360 pass an entry of D_800D9C10, one matrix per
 * view. func_150A6210's only caller, func_15110CFC, passes on a matrix that
 * func_15111AF4 made with func_151102CC. What lies in front of the camera has
 * a negative z'. Both use odd-numbered float registers for singles of their
 * own.
 *
 * func_150A6568 reads PlacedObject records (include/types.h), and
 * func_150A6760 reads what func_150183D0 and func_15018500 build
 * (src/game/game_45880.c) and writes SpatialNode records (include/types.h).
 *
 * Do not change: delay slots, several of which run on both sides of a branch;
 * the absolute j inside the routines; the order of the routines, because
 * func_150A6568 branches back to a return in the span of func_150A6360; the
 * nops after mtc1, mfc1 and mflo, which are the original's.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Stack slots of the fifth to eighth argument, seen from a routine without a
 * frame. func_150A64C8 and func_150A6500 store to all four offsets before
 * their call, the wrapper at 0x150A6538 only to the last two. */
.equ STACK_ARG5,            0x10
.equ STACK_ARG6,            0x14
.equ STACK_ARG7,            0x18
.equ STACK_ARG8,            0x1C

/* Matrix elements: row, column. */
.equ MTX_00,                0x00
.equ MTX_01,                0x04
.equ MTX_02,                0x08
.equ MTX_10,                0x10
.equ MTX_11,                0x14
.equ MTX_12,                0x18
.equ MTX_20,                0x20
.equ MTX_21,                0x24
.equ MTX_22,                0x28
.equ MTX_30,                0x30
.equ MTX_31,                0x34
.equ MTX_32,                0x38

/* GameRenderView: normals of the four side planes, written by func_1501B22C.
 * Each has three components; the ones not named here are 0 and not read. */
.equ VIEW_LEFT_X,           0x88
.equ VIEW_LEFT_Z,           0x90
.equ VIEW_RIGHT_X,          0x94
.equ VIEW_RIGHT_Z,          0x9C
.equ VIEW_TOP_Y,            0xA4
.equ VIEW_TOP_Z,            0xA8
.equ VIEW_BOTTOM_Y,         0xB0
.equ VIEW_BOTTOM_Z,         0xB4

/* Wrappers round func_150A6568. */
.equ WRAP_FRAME,            0x28
.equ WRAP_SHORT_FRAME,      0x20            /* 0x150A6538 */
.equ WRAP_RA,               0x20            /* outside the short frame */
.equ Y_LOWEST,              -0x2710         /* -10000 */
.equ Y_HIGHEST,             0x4E20          /* 20000 */

/* PlacedObject. */
.equ OBJ_X,                 0x10
.equ OBJ_Y,                 0x12
.equ OBJ_Z,                 0x14
.equ OBJ_FLAGS,             0x4F
.equ OBJ_WIDTH,             0x50            /* reach in x and z */
.equ OBJ_DEPTH,             0x52            /* reach in y */
.equ OBJ_DISABLED,          0x6E
.equ OBJ_SIZE,              0xA0
.equ FLAGS_KIND,            0x60            /* two bits of OBJ_FLAGS */
.equ KIND_SKIPPED,          0x20
.equ KIND_SECOND_LIST,      0x40            /* this bit: second list, any height */

/* SpatialNode. */
.equ AREA_PLAYERS,          0x0             /* one bit per player */
.equ AREA_SIBLING,          0x4             /* byte offset from the node, 0 for none */
.equ AREA_CHILD,            0xC             /* the same */

/* Huffman tree node, as in src/game/game_45880.c. */
.equ TREE_VALUE,            0x0             /* decoded byte, negative in an inner node */
.equ TREE_CHILD_0,          0x2             /* byte offset from the root */
.equ TREE_CHILD_1,          0x4

/* Row start. */
.equ ROW_BYTE,              0x0             /* index of the stream byte in use */
.equ ROW_BITS,              0x2             /* bits of that byte not yet read */
.equ ROW_SIZE_SHIFT,        2


.type func_150A6210, @function
/* func_150A6210: is a box round a point in view? Uses the global scales.
 *   Called from C as s32 func_150A6210(f32 *matrix, f32 x, f32 y, f32 z,
 *   f32 w, f32 h, f32 far) by func_15110CFC (src/done/game/game_13D350.c).
 *   Inputs:   $a0 = matrix, $a1-$a3 = x, y, z as raw singles;
 *             0x10($sp) = w, 0x14($sp) = h, 0x18($sp) = far.
 *             D_800D9B20 = near distance; D_800D35E0 and the word after it =
 *             x and y scale (func_1510B958 sets them for one view);
 *             D_8009F6A0 = 0.70710677, half the square root of 2.
 *   Outputs:  $v0 = 0 when out of view, else the distance in front of the
 *             camera, -z', converted to an integer. It is not forced away
 *             from 0, so a point in view at about distance 0 also gives 0.
 *             It is negative when the box is in view but its centre is
 *             behind the camera.
 *   Keeps:    $f20, $f21 (parked in $t1, $t2), $a0-$a3.
 *   Clobbers: $at, $t0-$t2, $f0-$f18.
 *   Returns:  through func_150A6354; it has no jr $ra of its own.
 *   With d = -z' and k = D_8009F6A0, the box is in view when
 *     d + w >= near  and  d - w <= far,
 *     (|x'| - w*k) * x scale <= d + w*k,
 *     (|y'| - h*k) * y scale <= d + w*k   (w, not h, on the right).
 *   func_1510AEE0 in C makes the same kind of test for a single point.
 */
.globl func_150A6210
func_150A6210:
    or         $t0, $a0, $zero
    mfc1       $t1, $f20                            /* Park $f20 and $f21; func_150A6354 puts them back. */
    mfc1       $t2, $f21
    mtc1       $a1, $f12                            /* x */
    mtc1       $a2, $f14                            /* y */
    mtc1       $a3, $f13                            /* z */
    lwc1       $f15, STACK_ARG5($sp)                /* w */
    lwc1       $f16, STACK_ARG6($sp)                /* h */
    lwc1       $f17, STACK_ARG7($sp)                /* far */
    lui        $at, %hi(D_800D9B20)
    lwc1       $f5, %lo(D_800D9B20)($at)            /* near */
    lui        $at, %hi(D_8009F6A0)
    lwc1       $f8, %lo(D_8009F6A0)($at)            /* k */
    lwc1       $f0, MTX_02($t0)
    lwc1       $f1, MTX_12($t0)
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_22($t0)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_32($t0)
    mul.s      $f11, $f2, $f13
    add.s      $f18, $f4, $f10
    add.s      $f4, $f11, $f3
    neg.s      $f5, $f5                             /* -near */
    add.s      $f18, $f18, $f4                      /* z' */
    neg.s      $f17, $f17                           /* -far */
    sub.s      $f4, $f18, $f15                      /* z' - w: the far side of the box. */
    lwc1       $f0, MTX_00($t0)
    c.ule.s    $f4, $f5
    bc1f       .Lscales_out_of_view                 /* Out of view: all of it is nearer than the near distance. */
     add.s      $f4, $f18, $f15                     /* z' + w: the near side. */
    lwc1       $f1, MTX_10($t0)
    c.olt.s    $f4, $f17
    bc1t       .Lscales_out_of_view                 /* Out of view: all of it is beyond far. */
     neg.s      $f18, $f18                          /* d = -z'; on both sides of the branch. */
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_20($t0)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_30($t0)
    mul.s      $f11, $f2, $f13
    add.s      $f9, $f4, $f10
    add.s      $f4, $f11, $f3
    lui        $at, %hi(D_800D35E0)
    lwc1       $f6, %lo(D_800D35E0)($at)            /* x scale */
    add.s      $f9, $f9, $f4                        /* x' */
    lwc1       $f0, MTX_01($t0)
    mul.s      $f15, $f15, $f8                      /* w * k */
    sub.s      $f4, $f9, $f15
    mul.s      $f4, $f4, $f6
    add.s      $f20, $f18, $f15                     /* Limit for both directions: d + w*k. */
    c.ule.s    $f4, $f20
    bc1f       .Lscales_out_of_view                 /* Out of view: past the limit on the +x side. */
     add.s      $f4, $f9, $f15
    mul.s      $f4, $f4, $f6
    neg.s      $f21, $f20                           /* -limit */
    c.olt.s    $f4, $f21
    bc1t       .Lscales_out_of_view                 /* Out of view: past it on the -x side. */
     lwc1       $f1, MTX_11($t0)
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_21($t0)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_31($t0)
    mul.s      $f11, $f2, $f13
    add.s      $f9, $f4, $f10
    add.s      $f4, $f11, $f3
    lui        $at, %hi(D_800D35E0 + 0x4)
    lwc1       $f7, %lo(D_800D35E0 + 0x4)($at)      /* y scale */
    add.s      $f9, $f9, $f4                        /* y' */
    mul.s      $f16, $f16, $f8                      /* h * k */
    sub.s      $f4, $f9, $f16
    mul.s      $f4, $f4, $f7
    c.ule.s    $f4, $f20
    bc1f       .Lscales_out_of_view                 /* Out of view: past the limit on the +y side. */
     add.s      $f4, $f9, $f16
    mul.s      $f4, $f4, $f7
    c.olt.s    $f4, $f21
    bc1t       .Lscales_out_of_view                 /* Out of view: past it on the -y side. */
     cvt.w.s    $f18, $f18                          /* d as an integer, for the result; harmless when the branch is taken. */
    j          func_150A6354
     mfc1       $v0, $f18
.Lscales_out_of_view:
    j          func_150A6354
     or         $v0, $zero, $zero
.size func_150A6210, . - func_150A6210

.type func_150A6354, @function
/* func_150A6354: the end of func_150A6210, reached only by its two j.
 *   Inputs:   $t1, $t2 = the caller's $f20, $f21, parked by func_150A6210;
 *             $ra = return address of func_150A6210's caller.
 *   Outputs:  $f20, $f21 restored. $v0 passes through as the result.
 *   Clobbers: nothing else.
 */
.globl func_150A6354
func_150A6354:
    mtc1       $t1, $f20
    jr         $ra
     mtc1       $t2, $f21
.size func_150A6354, . - func_150A6354

.type func_150A6360, @function
/* func_150A6360: is a box round a point in view? Uses a view's own planes.
 *   Called from seven places in C as s32 func_150A6360(void *view,
 *   void *matrix, f32 x, f32 y, f32 z, f32 w, f32 h, f32 far), for example
 *   for placed objects in src/done/game/game_13F9D0.c.
 *   Inputs:   $a0 = GameRenderView, $a1 = matrix, $a2, $a3 = x, y as raw
 *             singles; 0x10($sp) = z, 0x14($sp) = w, 0x18($sp) = h,
 *             0x1C($sp) = far. D_800D9B20 = near distance.
 *   Outputs:  $v0 = 0 when out of view, else z' converted to an integer,
 *             or 1 when that is 0. z' is negative in front of the camera;
 *             callers that want the distance negate it.
 *   Keeps:    $a0-$a3.
 *   Clobbers: $at, $t0, $f0-$f18.
 *   Returns:  from func_150A64B8.
 *   In view means: z' - w <= -near, z' + w >= -far, and the point is at most
 *   w outside the left and right planes and at most h outside the top and
 *   bottom planes. func_1501B22C makes the normals from the sine and cosine of
 *   half the view angles; they point into the view.
 */
.globl func_150A6360
func_150A6360:
    mtc1       $a2, $f12                            /* x */
    mtc1       $a3, $f14                            /* y */
    lwc1       $f13, STACK_ARG5($sp)                /* z */
    lwc1       $f15, STACK_ARG6($sp)                /* w */
    lwc1       $f16, STACK_ARG7($sp)                /* h */
    lwc1       $f17, STACK_ARG8($sp)                /* far */
    lui        $at, %hi(D_800D9B20)
    lwc1       $f5, %lo(D_800D9B20)($at)            /* near */
    lwc1       $f0, MTX_02($a1)
    lwc1       $f1, MTX_12($a1)
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_22($a1)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_32($a1)
    mul.s      $f11, $f2, $f13
    add.s      $f18, $f4, $f10
    add.s      $f4, $f11, $f3
    neg.s      $f5, $f5                             /* -near */
    add.s      $f18, $f18, $f4                      /* z' */
    neg.s      $f17, $f17                           /* -far */
    sub.s      $f4, $f18, $f15                      /* z' - w: the far side of the box. */
    lwc1       $f0, MTX_00($a1)
    c.ule.s    $f4, $f5
    bc1f       .Lplanes_out_of_view                 /* Out of view: all of it is nearer than the near distance. */
     add.s      $f4, $f18, $f15                     /* z' + w: the near side. */
    lwc1       $f1, MTX_10($a1)
    c.olt.s    $f4, $f17
    bc1t       .Lplanes_out_of_view                 /* Out of view: all of it is beyond far. */
     lwc1       $f6, VIEW_LEFT_X($a0)
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_20($a1)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_30($a1)
    mul.s      $f11, $f2, $f13
    add.s      $f9, $f4, $f10
    add.s      $f4, $f11, $f3
    add.s      $f9, $f9, $f4                        /* x' */
    lwc1       $f0, MTX_01($a1)
    lwc1       $f8, VIEW_LEFT_Z($a0)
    mul.s      $f4, $f9, $f6
    neg.s      $f15, $f15                           /* -w */
    mul.s      $f10, $f18, $f8
    lwc1       $f1, MTX_11($a1)
    add.s      $f4, $f4, $f10                       /* Distance inside the left plane. */
    c.ult.s    $f4, $f15
    bc1t       .Lplanes_out_of_view                 /* Out of view: more than w outside it. */
     lwc1       $f6, VIEW_RIGHT_X($a0)
    mul.s      $f4, $f9, $f6
    lwc1       $f8, VIEW_RIGHT_Z($a0)
    mul.s      $f10, $f18, $f8
    lwc1       $f7, VIEW_TOP_Y($a0)
    add.s      $f4, $f4, $f10                       /* Distance inside the right plane. */
    c.ult.s    $f4, $f15
    bc1t       .Lplanes_out_of_view                 /* Out of view. */
     lwc1       $f8, VIEW_TOP_Z($a0)
    mul.s      $f4, $f0, $f12
    lwc1       $f2, MTX_21($a1)
    mul.s      $f10, $f1, $f14
    lwc1       $f3, MTX_31($a1)
    mul.s      $f11, $f2, $f13
    add.s      $f9, $f4, $f10
    add.s      $f4, $f11, $f3
    mul.s      $f10, $f18, $f8
    add.s      $f9, $f9, $f4                        /* y' */
    mul.s      $f4, $f9, $f7
    neg.s      $f16, $f16                           /* -h */
    add.s      $f4, $f4, $f10                       /* Distance inside the top plane. */
    c.ult.s    $f4, $f16
    bc1t       .Lplanes_out_of_view                 /* Out of view: more than h outside it. */
     lwc1       $f7, VIEW_BOTTOM_Y($a0)
    mul.s      $f4, $f9, $f7
    lwc1       $f8, VIEW_BOTTOM_Z($a0)
    mul.s      $f10, $f18, $f8
    addiu      $t0, $zero, 0x1                      /* Result to use in place of 0. */
    add.s      $f4, $f4, $f10                       /* Distance inside the bottom plane. */
    c.ult.s    $f4, $f16
    bc1t       .Lplanes_out_of_view                 /* Out of view. */
     cvt.w.s    $f18, $f18                          /* z' as an integer; harmless when the branch is taken. */
    mfc1       $v0, $f18
    nop
    bnez       $v0, func_150A64B8                   /* Not 0: return it as it is. */
     nop
    or         $v0, $t0, $zero                      /* In view, so 0 must not be returned: 1. */
    j          func_150A64B8
     nop
.Lplanes_out_of_view:
    or         $v0, $zero, $zero
/* Return with $v0 set; entered only from inside func_150A6360. */
.globl func_150A64B8
func_150A64B8:
    jr         $ra
     nop
/* Return for func_150A6568 when there are no placed objects. Nothing in
 * func_150A6360 reaches it. $v0 is 0 here.
 */
.Lobjects_none:
    jr         $ra
     nop

/* func_150A64C8: list the placed objects at a point, up to a given height.
 *   Called from C as void func_150A64C8(s16 x, s16 z, void *count, s32 y) by
 *   func_1510F648 (src/done/game/game_13BB20.c), and from the assembly of
 *   func_150AB1F0 (unit game_D86A0), which uses $v0.
 *   Inputs:   $a0 = x, $a1 = z, $a2 = where to store the length of the
 *             second list, $a3 = upper end of the y range.
 *   Outputs:  as func_150A6568, with x and z ranges of one point, y from
 *             -10000 to $a3, and no object left out.
 *   Keeps, clobbers: as func_150A6568, and $a3 becomes 0.
 */
.globl func_150A64C8
func_150A64C8:
    addiu      $sp, $sp, -WRAP_FRAME
    addiu      $t0, $zero, Y_LOWEST
    sw         $a0, STACK_ARG5($sp)                 /* x again, as the other end of the x range. */
    sw         $a1, STACK_ARG6($sp)                 /* z again. */
    sw         $ra, WRAP_RA($sp)
    sw         $t0, STACK_ARG7($sp)                 /* Lower end of the y range. */
    sw         $a3, STACK_ARG8($sp)                 /* Upper end of the y range. */
    or         $a3, $zero, $zero                    /* Leave no object out. */
    jal        func_150A6568
     nop
    lw         $ra, WRAP_RA($sp)
    addiu      $sp, $sp, WRAP_FRAME
    jr         $ra
     nop
.size func_150A6360, . - func_150A6360

.type func_150A6500, @function
/* func_150A6500: list the placed objects at a point, with y from
 * -10000 to 20000.
 *   Called from C as s32 func_150A6500(s16 x, s16 z, s32 count, u16 skip) by
 *   func_15045714 (src/done/game/game_71820.c); count is an address.
 *   Inputs:   $a0 = x, $a1 = z, $a2 = where to store the length of the
 *             second list, $a3 = 1 + index of an object to leave out, or 0.
 *   Outputs:  as func_150A6568, with x and z ranges of one point and y from
 *             -10000 to 20000.
 *   Keeps, clobbers: as func_150A6568.
 */
.globl func_150A6500
func_150A6500:
    addiu      $sp, $sp, -WRAP_FRAME
    addiu      $t0, $zero, Y_LOWEST
    addiu      $t1, $zero, Y_HIGHEST
    sw         $a0, STACK_ARG5($sp)                 /* x again, as the other end of the x range. */
    sw         $a1, STACK_ARG6($sp)                 /* z again. */
    sw         $ra, WRAP_RA($sp)
    sw         $t0, STACK_ARG7($sp)                 /* Lower end of the y range. */
    sw         $t1, STACK_ARG8($sp)                 /* Upper end of the y range. */
    jal        func_150A6568
     nop
    lw         $ra, WRAP_RA($sp)
    addiu      $sp, $sp, WRAP_FRAME
    jr         $ra
     nop

/* 0x150A6538: a third wrapper, with the same y range. No jump to it and no
 * word holding its address was found in the GAME code.
 *   Inputs:   $a0-$a3 as func_150A6568.
 *   It sets only the y range. The other ends of the x and z ranges, at
 *   0x10 and 0x14 of its frame, are never written, so func_150A6568 would
 *   read whatever the stack holds there. $ra is saved just above the frame,
 *   in the first word of the caller's.
 */
    addiu      $sp, $sp, -WRAP_SHORT_FRAME
    addiu      $t0, $zero, Y_LOWEST
    addiu      $t1, $zero, Y_HIGHEST
    sw         $ra, WRAP_RA($sp)
    sw         $t0, STACK_ARG7($sp)
    sw         $t1, STACK_ARG8($sp)
    jal        func_150A6568
     nop
    lw         $ra, WRAP_RA($sp)
    addiu      $sp, $sp, WRAP_SHORT_FRAME
    jr         $ra
     nop

/* func_150A6568: list the placed objects whose box overlaps a range.
 *   Called from C as s32 func_150A6568(s16 x1, s16 z1, s32 *count, u16 skip,
 *   s32 x2, s32 z2, s32 y1, s32 y2) by func_1510E950
 *   (src/done/game/game_13BB20.c), and by the three wrappers.
 *   Inputs:   $a0, $a1 = lower ends x1, z1; 0x10($sp), 0x14($sp) = upper ends
 *             x2, z2; 0x18($sp), 0x1C($sp) = y1, y2; $a2 = where to store the
 *             length of the second list; $a3 = 1 + index of an object to
 *             leave out, or 0. D_800DBEF4 = PlacedObject records,
 *             D_800DBEF0 = how many. Reads $s0-$s7, $fp only to park them.
 *   Outputs:  D_800D37E0 = indices (halfwords) of the objects with both bits
 *             of FLAGS_KIND clear, $v0 = how many; D_800D3830 = indices of
 *             those with KIND_SECOND_LIST set, how many at ($a2).
 *             func_150A44F0 and func_150A43E0 take these lists.
 *   Keeps:    $s0-$s7, $fp (parked in $f0-$f8), $a0, $a2, $a3.
 *   Clobbers: $at, $v1, $a1, $t0-$t9, $f0-$f8, HI, LO. No frame.
 *   Returns:  from .Lobjects_none, in the span of func_150A6360, when there
 *             are no objects; else from its own jr $ra.
 *   An object at the end of a range does not count: all tests are strict.
 *   The lengths of the lists are not checked. D_800D3830 begins 40
 *   halfwords after D_800D37E0.
 */
.globl func_150A6568
func_150A6568:
    or         $v0, $zero, $zero                    /* Length of the first list. */
    sw         $zero, 0x0($a2)                      /* Length of the second list, for the early return. */
    lui        $t6, %hi(D_800DBEF0)
    lw         $t6, %lo(D_800DBEF0)($t6)            /* Number of placed objects. */
    beqz       $t6, .Lobjects_none                  /* None: return through the preceding routine. */
     nop
    mtc1       $s0, $f0                             /* Park $s0-$s7 and $fp in $f0-$f8. */
    nop
    mtc1       $s1, $f1
    nop
    mtc1       $s2, $f2
    nop
    mtc1       $s3, $f3
    nop
    mtc1       $s4, $f4
    nop
    mtc1       $s5, $f5
    nop
    mtc1       $s6, $f6
    nop
    mtc1       $s7, $f7
    nop
    mtc1       $fp, $f8
    nop
    lw         $s5, STACK_ARG5($sp)                 /* x2 */
    lw         $s6, STACK_ARG6($sp)                 /* z2 */
    addiu      $s2, $zero, FLAGS_KIND               /* Not used below. */
    addiu      $s3, $zero, KIND_SKIPPED
    lui        $t9, %hi(D_800D37E0)
    addiu      $t9, $t9, %lo(D_800D37E0)            /* Next entry of the first list. */
    lui        $v1, %hi(D_800D3830)
    addiu      $v1, $v1, %lo(D_800D3830)            /* Next entry of the second list. */
    addiu      $s1, $a3, -0x1                       /* Index to leave out; -1 matches none. */
    or         $t8, $s6, $zero                      /* z2 */
    or         $t7, $a1, $zero                      /* z1 */
    or         $a1, $s5, $zero                      /* x2 */
    lw         $s5, STACK_ARG7($sp)                 /* y1 */
    lw         $s6, STACK_ARG8($sp)                 /* y2 */
    or         $t3, $zero, $zero                    /* Index of the current object. */
    addiu      $t5, $zero, OBJ_SIZE
    mult       $t5, $t6
    lui        $t4, %hi(D_800DBEF4)
    lw         $t4, %lo(D_800DBEF4)($t4)            /* Current object. */
    mflo       $t6
    nop
    nop
    addu       $t6, $t6, $t4                        /* End of the records. */
    or         $s0, $zero, $zero                    /* Length of the second list. */
/* One pass tests one object. */
.Lobjects_next:
    lbu        $s4, OBJ_DISABLED($t4)
    bnez       $s4, func_150A66FC                   /* Disabled. */
     nop
    lbu        $s4, OBJ_FLAGS($t4)
    andi       $s4, $s4, FLAGS_KIND
    beq        $s4, $s3, func_150A66FC              /* This kind is in neither list. */
     nop
    lhu        $t1, OBJ_WIDTH($t4)
    lh         $t0, OBJ_X($t4)
    subu       $t2, $t0, $t1
    slt        $at, $t2, $a1
    beqz       $at, func_150A66FC                   /* x - width >= x2 */
     nop
    addu       $t2, $t0, $t1
    slt        $at, $a0, $t2
    beqz       $at, func_150A66FC                   /* x + width <= x1 */
     nop
    lh         $t0, OBJ_Z($t4)
    subu       $t2, $t0, $t1
    slt        $at, $t2, $t8
    beqz       $at, func_150A66FC                   /* z - width >= z2 */
     nop
    addu       $t2, $t0, $t1
    slt        $at, $t7, $t2
    beqz       $at, func_150A66FC                   /* z + width <= z1 */
     nop
    lbu        $t0, OBJ_FLAGS($t4)
    addiu      $t1, $zero, KIND_SECOND_LIST
    and        $t0, $t0, $t1
    beq        $t0, $t1, .Lobjects_in_range         /* Objects for the second list are taken at any height. */
     nop
    lhu        $t1, OBJ_DEPTH($t4)
    lh         $t0, OBJ_Y($t4)
    subu       $t2, $t0, $t1
    slt        $at, $t2, $s6
    beqz       $at, func_150A66FC                   /* y - depth >= y2 */
     nop
    addu       $t2, $t0, $t1
    slt        $at, $s5, $t2
    beqz       $at, func_150A66FC                   /* y + depth <= y1 */
     nop
.Lobjects_in_range:
    beq        $t3, $s1, func_150A66FC              /* The object to leave out. */
     nop
    beqz       $s4, .Lobjects_first_list            /* Neither bit of FLAGS_KIND set: first list. */
     nop
    addiu      $s0, $s0, 0x1
    sh         $t3, 0x0($v1)                        /* Second list. */
    addiu      $v1, $v1, 0x2
    j          func_150A66FC
     nop
.Lobjects_first_list:
    addiu      $v0, $v0, 0x1
    sh         $t3, 0x0($t9)
    addiu      $t9, $t9, 0x2
/* Next object; entered only from inside func_150A6568. */
.globl func_150A66FC
func_150A66FC:
    addu       $t4, $t4, $t5
    addiu      $t3, $t3, 0x1
    bne        $t4, $t6, .Lobjects_next
     nop
    sw         $s0, 0x0($a2)                        /* Length of the second list. */
    mfc1       $s0, $f0                             /* Restore $s0-$s7 and $fp. */
    nop
    mfc1       $s1, $f1
    nop
    mfc1       $s2, $f2
    nop
    mfc1       $s3, $f3
    nop
    mfc1       $s4, $f4
    nop
    mfc1       $s5, $f5
    nop
    mfc1       $s6, $f6
    nop
    mfc1       $s7, $f7
    nop
    mfc1       $fp, $f8
    nop
    jr         $ra
     nop
.size func_150A6500, . - func_150A6500

.type func_150A6760, @function
/* func_150A6760: decode a player's row of visibility data into the area tree.
 *   Called from C as void func_150A6760(s32 player) by func_1510FC34
 *   (src/done/game/game_13BB20.c), when the row in D_800DBE30 has changed.
 *   Inputs:   $a0 = player. D_800DBE30 = row number of each player
 *             (halfwords); D_800BE5D0 = Huffman stream, or 0 when there is
 *             none; D_800BE5D4 = row starts; D_800BE5D8 = Huffman tree;
 *             D_800DBE48 = first node of the area tree, or 0.
 *   Outputs:  bit $a0 of the first halfword of every area node = the node's
 *             bit in the row. No return value.
 *   Keeps:    $a0, $a3, $v1, $t8, $s0-$s7.
 *   Clobbers: $at, $v0, $a1, $a2, $t0-$t7, $t9. No frame.
 *   A row starts with one bit per area node, lowest bit of each byte first,
 *   in the order in which the list is walked: to the child if there is one,
 *   else to the sibling. The walk ends at a node that has neither. The rest
 *   of the row, up to a multiple of 16 bytes (func_150025FC), is padding
 *   that is not used here.
 *   The first row's byte index is stored as -1 but read here as 0xFFFF, so
 *   for row 0 the bytes come from 0x10000 past the start of the stream.
 */
.globl func_150A6760
func_150A6760:
    lui        $t0, %hi(D_800BE5D0)
    lw         $t0, %lo(D_800BE5D0)($t0)
    beqz       $t0, .Lrow_done                      /* No visibility data: leave the nodes alone. */
     addiu      $a2, $zero, 0x1
    sllv       $a2, $a2, $a0
    not        $a2, $a2                             /* Mask that clears the player's bit. */
    lui        $t1, %hi(D_800DBE48)
    lw         $t1, %lo(D_800DBE48)($t1)            /* Current area node. */
    addiu      $t3, $zero, 0x0                      /* Bit of the decoded byte to use next; 0 means decode a new one. */
    lui        $v0, %hi(D_800DBE30)
    addiu      $v0, $v0, %lo(D_800DBE30)
    addu       $v0, $v0, $a0
    addu       $v0, $v0, $a0
    lh         $v0, 0x0($v0)                        /* Row number. */
    lui        $a1, %hi(D_800BE5D4)
    lw         $a1, %lo(D_800BE5D4)($a1)
    sll        $v0, $v0, ROW_SIZE_SHIFT
    addu       $v0, $v0, $a1
    lhu        $a1, ROW_BYTE($v0)
    lh         $t5, ROW_BITS($v0)                   /* Bits of the current stream byte not yet read. */
    addu       $t0, $t0, $a1
    lbu        $t4, 0x0($t0)                        /* Current stream byte. */
    lui        $t7, %hi(D_800BE5D8)
    lw         $t7, %lo(D_800BE5D8)($t7)            /* Root of the tree. */
    beqz       $t1, .Lrow_done                      /* No area tree. */
     addiu      $t9, $zero, 0x7                     /* Last bit of a byte. */
/* One pass sets the player's bit in one area node. */
.Lrow_next_node:
    bnez       $t3, .Lrow_have_byte                 /* Bits left in the decoded byte $t2. */
     or         $t6, $t7, $zero                     /* Start at the root; not used when the branch is taken. */
/* Look at one node of the Huffman tree, the same walk as in func_150183D0;
 * entered only from inside func_150A6760.
 */
.globl func_150A67D0
func_150A67D0:
    lh         $t2, TREE_VALUE($t6)
    bgez       $t2, .Lrow_have_byte                 /* Leaf: $t2 is the decoded byte. */
     nop
    bnez       $t5, .Lrow_take_bit                  /* Bits left in the current stream byte. */
     addiu      $t5, $t5, -0x1                      /* Runs on both sides; replaced below after a new byte. */
    addiu      $t0, $t0, 0x1
    lbu        $t4, 0x0($t0)                        /* Next stream byte, highest bit first. */
    addiu      $t5, $zero, 0x7
.Lrow_take_bit:
    srlv       $v0, $t4, $t5
    andi       $v0, $v0, 0x1
    bnel       $v0, $zero, .Lrow_descend            /* Bit 1; the load below runs only when the branch is taken. */
     lh         $v0, TREE_CHILD_1($t6)
    lh         $v0, TREE_CHILD_0($t6)               /* Bit 0. */
.Lrow_descend:
    j          func_150A67D0
     addu       $t6, $v0, $t7                       /* Offset from the root to the child's address. */
.Lrow_have_byte:
    lh         $v0, AREA_PLAYERS($t1)
    srlv       $a1, $t2, $t3
    and        $v0, $v0, $a2                        /* Clear the player's bit. */
    andi       $a1, $a1, 0x1                        /* This node's bit of the decoded byte. */
    sllv       $a1, $a1, $a0                        /* Move it to the player's position. */
    or         $v0, $v0, $a1
    sh         $v0, AREA_PLAYERS($t1)
    slt        $at, $t3, $t9
    bnel       $at, $zero, .Lrow_advance            /* Not the last bit: step on in the delay slot. */
     addiu      $t3, $t3, 0x1
    addiu      $t3, $zero, 0x0                      /* Byte used up. */
.Lrow_advance:
    lh         $v0, AREA_CHILD($t1)
    lh         $a1, AREA_SIBLING($t1)
    bnel       $v0, $zero, .Lrow_next_node          /* Go to the child if there is one. */
     addu       $t1, $t1, $v0
    bnel       $a1, $zero, .Lrow_next_node          /* Else to the sibling; with neither, done. */
     addu       $t1, $t1, $a1
.Lrow_done:
    jr         $ra
     nop
.size func_150A6760, . - func_150A6760

/* Original alignment. */
    nop
    nop

/* The unit's .rodata, 0x8009F6A0-0x8009F6A4 and padding to 0x8009F6B0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F6A0
D_8009F6A0:
    .float 0.70710677                           /* 0.70710677, half the square root of 2; func_150A6210 loads it at 0x150A6240. */
.balign 16
