/* US game: collision triangles above and below a point, and the bounds the
 * tests use. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_handwritten_branch_out_routines.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * Six registered routines, ROM-relative 0xA3A70:0xA50C0:
 *
 *   func_150A3A70  level triangles over or under (x, z)
 *   func_150A3FC4  height of one given triangle at (x, z)
 *   func_150A43E0  triangles of listed placed objects over or under (x, z)
 *   func_150A44F0  world vertices and triangle bounds of listed placed objects
 *   func_150A4B04  world vertices and triangle bounds of one actor's model
 *   func_150A4FA0  triangles of actors' models over or under (x, z)
 *
 * func_150A49F4, a leaf called from C, lies inside the span of func_150A44F0.
 *
 * The three searches share one triangle test, func_150A3BAC, and one record
 * array. They have no stack frame and make no calls:
 *
 *   - $s0-$s7, $fp, $gp are parked in $f0-$f9 and $ra in $f15 as integer
 *     words. func_150A3F5C (or the copy at the end of func_150A4FA0) moves
 *     them back and returns to the caller.
 *   - $ra then holds the address of the caller's own "next triangle" step.
 *     The test ends with jr $ra, so it goes there and not to the C caller.
 *
 * Registers shared with the test at func_150A3BAC:
 *
 *   $a0, $a1  x and z of the point, integers
 *   $s0       index of the triangle to test, within $t3 and $t4
 *   $t0       base added to the three vertex words, 0 if they are addresses
 *   $t2       next free result record       $v0  number of results so far
 *   $t3       triangles, 12 bytes each      $t4  bounds, 8 bytes each
 *   $t8       position of the caller's loop; the test adds 1 to it
 *   $gp       id written to the result      $ra  where to continue
 *   $t1       not touched; three callers keep their end index there
 *   Lost: $at, $v1 (= index), $t5-$t7, $t9, $s0-$s7, $fp, $f10-$f14, HI, LO.
 *
 * Data layouts (field meanings agree with the C declarations in
 * include/types.h and include/globals.h):
 *
 *   triangle  three words: address or byte offset of each vertex
 *   vertex    16 bytes, x, y, z as halfwords at +0, +2, +4
 *   bounds    four halfwords: least x, least z, greatest x, greatest z
 *   heights   two halfwords: least y, greatest y
 *   result    SurfaceCandidate, 16 bytes, in D_800D3300 (40 records)
 *
 *   D_800DBE3C / D_800DBE40 / D_800DBE44  current triangles / bounds / heights
 *   D_800DBE48 / D_800DBE4C  current area tree / triangle count
 *   D_800DBEF4  placed objects            D_800CC2D0  actors
 *   D_800DBEF8  world vertices per placed object, NULL when not made
 *   D_800DBEFC  byte countdown per placed object; C uses it to delay freeing
 *               the vertices of some objects
 *   D_800C5C08 / D_800C5EF8  vertex batches of a model / their number
 *   D_800C57A0 / D_800C5918  vertex / triangle count of a model
 *   D_800C6070  triangles of a model
 *
 * Fixed point: slopes and heights are in 1/256 units; C multiplies the height
 * by 1/256 (0.00390625).
 *
 * Do not change: the delay slots (many hold a load or a move that both paths
 * use), the nops after mtc1/mfc1/mflo, the trapping add/sub, and the jumps
 * between the routines. No div here is followed by a test for a zero divisor.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Result record (SurfaceCandidate). */
.equ HIT_HEIGHT,        0x0             /* 1/256 units */
.equ HIT_TRI,           0x4             /* address of the triangle */
.equ HIT_BASE,          0x8             /* base of its vertices, 0 for the level */
.equ HIT_ID,            0xC             /* index of the placed object or actor; level: 0 from the tree walk, the caller's $gp from .Lall_triangles */
.equ HIT_SIZE,          0x10
.equ HIT_LAST,          0x27            /* index of the last record, 39 */

/* Node of the area tree (SpatialNode). */
.equ NODE_SIBLING,      0x4             /* byte offset to the next node, 0 = none */
.equ NODE_HALF_SIDE,    0x6             /* half the side of the square */
.equ NODE_X,            0x8
.equ NODE_Z,            0xA
.equ NODE_CHILD,        0xC             /* byte offset to the first child, 0 = leaf */
.equ NODE_SIZE,         0xE             /* a leaf's triangle list follows */

/* Vertex, triangle, bounds, heights. */
.equ VTX_X,             0x0
.equ VTX_Y,             0x2
.equ VTX_Z,             0x4
.equ VTX_SIZE,          0x10
.equ TRI_V0,            0x0
.equ TRI_V1,            0x4
.equ TRI_V2,            0x8
.equ TRI_SIZE,          0xC
.equ BOUNDS_MIN_X,      0x0
.equ BOUNDS_MIN_Z,      0x2
.equ BOUNDS_MAX_X,      0x4
.equ BOUNDS_MAX_Z,      0x6
.equ BOUNDS_SIZE,       0x8
.equ BOUNDS_MARGIN,     0x2             /* slack allowed on each side of the bounds */
.equ HEIGHTS_SIZE,      0x4

/* PlacedObject. */
.equ OBJ_ANGLE_X,       0x0             /* degrees */
.equ OBJ_ANGLE_Y,       0x4
.equ OBJ_ANGLE_Z,       0x8
.equ OBJ_X,             0x10
.equ OBJ_Y,             0x12
.equ OBJ_Z,             0x14
.equ OBJ_VTX_COUNT,     0x16
.equ OBJ_Y_OFFSET,      0x18
.equ OBJ_VERTICES,      0x20            /* two pointers, one per frame buffer */
.equ OBJ_SOURCE_VTX,    0x28
.equ OBJ_SCALE_X,       0x2C
.equ OBJ_SCALE_Y,       0x30
.equ OBJ_SCALE_Z,       0x34
.equ OBJ_TRANSFORM,     0x4E            /* transformSource */
.equ OBJ_TRI_COUNT,     0x56
.equ OBJ_FIRST_TRI,     0x58
.equ OBJ_VIEW_MASK,     0x6F
.equ OBJ_FLAGS70,       0x70
.equ OBJ_SIZE,          0xA0
.equ TRANSFORM_LOADED,  0x3             /* named from include/types.h; no load-time matrix is used in this unit */
.equ TRANSFORM_SHARED,  0xFF            /* the matrix at D_800DBF08 */
.equ COUNTDOWN_START,   0x3

/* Actor (struct127). */
.equ ACTOR_STATE,       0x0             /* 0 = unused */
.equ ACTOR_MODEL,       0x4
.equ ACTOR_X,           0x14
.equ ACTOR_Y,           0x18
.equ ACTOR_Z,           0x1C
.equ ACTOR_FLAGS,       0xF8
.equ ACTOR_MATRICES,    0x1D4           /* one 4x4 float matrix per joint */
.equ ACTOR_COL_VTX,     0x264           /* world vertices, made here */
.equ ACTOR_COL_BOUNDS,  0x268           /* triangle bounds, made here */
.equ ACTOR_COL_HEIGHTS, 0x26C           /* triangle heights, made here */
.equ ACTOR_RADIUS,      0x270           /* model radius times its scale */
.equ ACTOR_SIZE,        0x32C
.equ ACTOR_SCAN_BYTES,  0x4F4C          /* 25 actors; the array has 26 */
.equ ACTOR_FLAG_SOLID,  0x4000          /* reads as: collides by its model's triangles; the name is not established */

/* 4x4 float matrix, row vectors: out = x * row0 + y * row1 + z * row2 + row3. */
.equ MTX_00,            0x00
.equ MTX_01,            0x04
.equ MTX_02,            0x08
.equ MTX_10,            0x10
.equ MTX_11,            0x14
.equ MTX_12,            0x18
.equ MTX_20,            0x20
.equ MTX_21,            0x24
.equ MTX_22,            0x28
.equ MTX_30,            0x30
.equ MTX_31,            0x34
.equ MTX_32,            0x38
.equ MTX_SIZE,          0x40

/* Low halves of two addresses whose high half is written as a number. */
.equ FRAME_INDEX_LO,    -0x1640         /* D_800BE9C0, frame buffer index */
.equ BATCH_COUNT_LO,    0x5EF8          /* D_800C5EF8, batches per model */

.equ FLOAT_1_256,       0x3B800000      /* 1/256 as a float */

/* func_150A3FC4: fifth argument in the caller's frame. */
.equ ARG_HEIGHT_OUT,    0x10

/* func_150A44F0: stack frame. */
.equ OBJF_S0,            0x10
.equ OBJF_S1,            0x14
.equ OBJF_S2,            0x18
.equ OBJF_S3,            0x1C
.equ OBJF_S4,            0x20
.equ OBJF_S5,            0x24
.equ OBJF_S6,            0x28
.equ OBJF_S7,            0x2C
.equ OBJF_FP,            0x30
.equ OBJF_GP,            0x34
.equ OBJF_RA,            0x38
.equ OBJF_F20,           0x3C
.equ OBJF_F21,           0x40
.equ OBJF_F22,           0x44
.equ OBJF_F23,           0x48
.equ OBJF_F24,           0x4C
.equ OBJF_F25,           0x50
.equ OBJF_TEMP,         0x54            /* temporary vertex buffer to free, or 0 */
.equ OBJF_SIZE,         0x58

/* func_150A4B04: stack frame. */
.equ ACTF_S0,            0x10
.equ ACTF_S1,            0x14
.equ ACTF_S2,            0x18
.equ ACTF_S3,            0x1C
.equ ACTF_S4,            0x20
.equ ACTF_S5,            0x24
.equ ACTF_S6,            0x28
.equ ACTF_S7,            0x2C
.equ ACTF_FP,            0x30
.equ ACTF_GP,            0x34
.equ ACTF_F20,           0x38
.equ ACTF_F21,           0x3C
.equ ACTF_F22,           0x40
.equ ACTF_F23,           0x44
.equ ACTF_F24,           0x48
.equ ACTF_F25,           0x4C
.equ ACTF_F26,           0x50
.equ ACTF_F27,           0x54
.equ ACTF_F28,           0x58
.equ ACTF_F29,           0x5C
.equ ACTF_F30,           0x60
.equ ACTF_F31,           0x64
.equ ACTF_RA,            0x68
.equ ACTF_SIZE,         0x70


/* func_150A3A70: find the level triangles that lie over or under a point.
 * Called from C as s32 func_150A3A70(s32 x, s32 z), after func_150A49F4 has
 * chosen the layer.
 *   Inputs:   $a0 = x, $a1 = z. Reads $s0-$s7, $fp, $gp only to park them,
 *             except that with no tree the caller's $gp also becomes each
 *             result's id.
 *   Outputs:  $v0 = number of results in D_800D3300, at most 39. With a
 *             tree it also stores 0 in D_800D3584.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra (through $f0-$f9 and $f15); $a0-$a3.
 *   Clobbers: $at, $v1, $t0-$t9, $f0-$f15, HI, LO; $sp is not used.
 *   Returns:  from func_150A3F5C. The jr $ra that ends the triangle test
 *             goes to D_150A3B88, the next step of the list walk.
 *
 * When D_800DBE62 is 0 it branches to .Lall_triangles, inside the span of
 * func_150A44F0, and tests every triangle. Otherwise it walks the area tree
 * to the leaf that holds the point and tests only the leaf's list.
 */
.type func_150A3A70, @function
.globl func_150A3A70
func_150A3A70:
    lui        $t0, %hi(D_800DBE62)
    lb         $t0, %lo(D_800DBE62)($t0)
    beqz       $t0, .Lall_triangles                 /* No tree yet: test every triangle of the layer. */
     nop
    lui        $at, %hi(D_800D3584)
    sw         $zero, %lo(D_800D3584)($at)          /* Not read in this unit. */
    mtc1       $s0, $f0                             /* Park the callee-saved registers. */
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
    mtc1       $gp, $f9
    nop
    mtc1       $ra, $f15                            /* The caller's return address. */
    nop
    or         $gp, $zero, $zero                    /* Id 0 for level triangles. */
    lui        $t0, %hi(D_800DBE4C)
    lw         $t0, %lo(D_800DBE4C)($t0)            /* Overwritten below before it is used. */
    lui        $ra, %hi(D_150A3B88)
    addiu      $ra, $ra, %lo(D_150A3B88)            /* The triangle test returns to the list walk. */
    lui        $t2, %hi(D_800D3300)
    addiu      $t2, $t2, %lo(D_800D3300)            /* First result record. */
    lui        $t3, %hi(D_800DBE3C)
    lw         $t3, %lo(D_800DBE3C)($t3)
    lui        $t4, %hi(D_800DBE40)
    lw         $t4, %lo(D_800DBE40)($t4)
    addiu      $t5, $zero, 0xC                      /* Not used: overwritten in the walk. */
    or         $v0, $zero, $zero                    /* No results yet. */
    lui        $t8, %hi(D_800DBE48)
    lw         $t8, %lo(D_800DBE48)($t8)            /* Root of the area tree. */
    or         $t0, $zero, $zero                    /* Level vertex words are addresses: base 0. */
/* One step of the tree walk. $t8 = node. A node covers the square of half
 * side $s4 round ($s0, $s1). Inside a node with children: go to the first
 * child. Outside: go to the sibling.
 */
.globl func_150A3B20
func_150A3B20:
    lhu        $s4, NODE_HALF_SIDE($t8)
    lh         $s0, NODE_X($t8)
    subu       $t5, $a0, $s0
    bgtz       $t5, .Ltree_abs_x
     lh         $s1, NODE_Z($t8)
    negu       $t5, $t5
.Ltree_abs_x:
    slt        $at, $s4, $t5
    bnez       $at, .Ltree_sibling                  /* |x - node x| is more than the half side: outside. */
     subu       $t6, $a1, $s1
    bltzl      $t6, .Ltree_abs_z
     negu       $t6, $t6
.Ltree_abs_z:
    slt        $at, $s4, $t6
    bnez       $at, .Ltree_sibling                  /* Outside in z. */
     lh         $t5, NODE_CHILD($t8)
    beqz       $t5, .Ltree_leaf                     /* No children: this is the leaf. */
     nop
    j          func_150A3B20
     addu       $t8, $t8, $t5                       /* Down to the first child. */
.Ltree_sibling:
    lh         $t5, NODE_SIBLING($t8)
    bnez       $t5, .Ltree_next
     nop
    j          func_150A3F5C                        /* No sibling left: return with no results (the walk does not back up). */
     nop
.Ltree_next:
    j          func_150A3B20
     addu       $t8, $t8, $t5                       /* On to the sibling. */
.Ltree_leaf:
    addiu      $t8, $t8, NODE_SIZE                  /* The triangle list follows the node. */
/* The triangle test returns here, with $t8 on the next byte of the list.
 * The list codes one index per entry:
 *   0            end of the list
 *   0x01-0x7F    previous index plus this value
 *   0x80 | hi    followed by a second byte: index = hi << 8 | lo
 * $v1 = previous index. It is not set before the first entry, so the
 * first entry of a non-empty list must be a two-byte one (read from the code;
 * the data was not checked).
 */
.globl D_150A3B88
D_150A3B88:
    lbu        $t5, 0x0($t8)
    beqz       $t5, func_150A3F5C                   /* End of the list: restore and return. */
     andi       $s0, $t5, 0x7F
    beql       $t5, $s0, func_150A3BAC              /* Top bit clear: a step from the previous index. */
     addu       $s0, $s0, $v1
    lbu        $s2, 0x1($t8)
    addiu      $t8, $t8, 0x1
    sll        $s0, $s0, 8
    or         $s0, $s0, $s2                        /* Two-byte index. */
/* Shared triangle test. Entered from the list walk above, by branch for a
 * one-byte entry and by fall-through for a two-byte one, and by jump from
 * func_150A43E0, func_150A4FA0 and .Lall_triangles; registers as listed at
 * the top of the file. Adds a result if (x, z) lies in the triangle as seen
 * from above, then adds 1 to $t8 and continues at $ra.
 */
.globl func_150A3BAC
func_150A3BAC:
    or         $v1, $s0, $zero                      /* Remember the index for the next list entry. */
    sll        $s0, $s0, 3
    addu       $t9, $s0, $t4                        /* The triangle's bounds. */
    lh         $t5, BOUNDS_MIN_X($t9)
    lh         $s2, BOUNDS_MIN_Z($t9)
    addiu      $t5, $t5, -BOUNDS_MARGIN
    slt        $at, $a0, $t5
    bnez       $at, .Ltest_done                     /* Left of the bounds. */
     addiu      $s2, $s2, -BOUNDS_MARGIN
    slt        $at, $a1, $s2
    bnez       $at, .Ltest_done                     /* Before the bounds in z. */
     lh         $s5, BOUNDS_MAX_X($t9)
    lh         $fp, BOUNDS_MAX_Z($t9)
    addiu      $s5, $s5, BOUNDS_MARGIN
    slt        $at, $s5, $a0
    bnez       $at, .Ltest_done                     /* Right of the bounds. */
     addiu      $fp, $fp, BOUNDS_MARGIN
    slt        $at, $fp, $a1
    bnez       $at, .Ltest_done                     /* Beyond the bounds in z. */
     addu       $t9, $s0, $t3
    srl        $s0, $s0, 1
    addu       $t9, $t9, $s0                        /* Triangle = $t3 + index * 12. */
    lw         $s2, TRI_V0($t9)
    lw         $s5, TRI_V1($t9)
    lw         $fp, TRI_V2($t9)
    addu       $s2, $s2, $t0                        /* Vertex word plus base = vertex address. */
    addu       $s5, $s5, $t0
    addu       $fp, $fp, $t0
    lh         $s0, VTX_X($s2)                      /* A = ($s0, $s1, $s2) as x, y, z. */
    lh         $s1, VTX_Y($s2)
    lh         $s2, VTX_Z($s2)
    lh         $s3, VTX_X($s5)                      /* B = ($s3, $s4, $s5). */
    lh         $s4, VTX_Y($s5)
    lh         $s5, VTX_Z($s5)
    lh         $s6, VTX_X($fp)                      /* C = ($s6, $s7, $fp). */
    lh         $s7, VTX_Y($fp)
    lh         $fp, VTX_Z($fp)
/* Order the corners by z so that A.z <= B.z <= C.z. First bring the
 * least z to A.
 */
    slt        $at, $s2, $s5
    beqz       $at, .Ltest_b_or_c                   /* B.z <= A.z. */
     nop
    slt        $at, $fp, $s2
    beqz       $at, func_150A3CBC                   /* A is already the least. */
     nop
.Ltest_swap_a_c:
    or         $t5, $s6, $zero                      /* C is the least: exchange A and C. */
    or         $t6, $fp, $zero
    or         $t7, $s7, $zero
    or         $s6, $s0, $zero
    or         $fp, $s2, $zero
    or         $s7, $s1, $zero
    or         $s0, $t5, $zero
    or         $s2, $t6, $zero
    or         $s1, $t7, $zero
    j          func_150A3CBC
     nop
.Ltest_b_or_c:
    slt        $at, $s5, $fp
    beqz       $at, .Ltest_swap_a_c                 /* C.z <= B.z: C is the least. */
     nop
    or         $t5, $s3, $zero                      /* B is the least: exchange A and B. */
    or         $t6, $s5, $zero
    or         $t7, $s4, $zero
    or         $s3, $s0, $zero
    or         $s5, $s2, $zero
    or         $s4, $s1, $zero
    or         $s0, $t5, $zero
    or         $s2, $t6, $zero
    or         $s1, $t7, $zero
    j          func_150A3CBC
     nop
/* A has the least z. Order B and C, and leave if z is outside A.z..C.z. */
.globl func_150A3CBC
func_150A3CBC:
    slt        $at, $a1, $s2
    bnez       $at, .Ltest_done                     /* The point is before A. */
     nop
    slt        $at, $fp, $s5
    beqz       $at, .Ltest_sorted                   /* B and C are in order. */
     nop
    or         $t5, $s3, $zero                      /* Exchange B and C. */
    or         $t6, $s5, $zero
    or         $t7, $s4, $zero
    or         $s3, $s6, $zero
    or         $s5, $fp, $zero
    or         $s4, $s7, $zero
    or         $s6, $t5, $zero
    or         $fp, $t6, $zero
    or         $s7, $t7, $zero
.Ltest_sorted:
    slt        $at, $fp, $a1
    bnez       $at, .Ltest_done                     /* The point is beyond C. */
     nop
/* Cut the triangle with the line z = point z. First the long edge AC:
 * x = A.x + (z - A.z) * slope, slope = ((C.x - A.x) << 8) / (C.z - A.z + 1).
 */
    sub        $t6, $fp, $s2
    addiu      $t6, $t6, 0x1                        /* $t6 = C.z - A.z + 1. */
    sub        $t7, $s6, $s0
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    sub        $t5, $a1, $s2
    mtc1       $t5, $f10                            /* Keep z - A.z for the heights. */
    nop
    mtc1       $t6, $f11                            /* Keep C.z - A.z + 1. */
    nop
    mflo       $t7                                  /* Slope of AC in x, 1/256 units. */
    nop
    nop
    mult       $t5, $t7
    mflo       $t5
    nop
    nop
    sra        $t5, $t5, 8
    sub        $t6, $fp, $s5
    addu       $fp, $t5, $s0                        /* $fp = x on AC. */
    sub        $t5, $a1, $s5
    mtc1       $t5, $f14                            /* Keep z - B.z: its sign tells which short edge is cut. */
    nop
    bgez       $t5, .Ltest_short_edge               /* At or past B: edge BC. */
     nop
    sub        $t6, $s5, $s2                        /* Before B: edge AB instead. */
    sub        $t5, $a1, $s2
    or         $s6, $s3, $zero
    or         $s3, $s0, $zero
/* The short edge, BC or AB, in the same way. */
.Ltest_short_edge:
    addiu      $t6, $t6, 0x1
    sub        $t7, $s6, $s3
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mtc1       $t5, $f12                            /* Keep z minus the edge's first z. */
    nop
    mtc1       $t6, $f13                            /* Keep the edge's length in z plus 1. */
    nop
    mflo       $t7
    nop
    nop
    mult       $t5, $t7
    mflo       $t5
    nop
    nop
    sra        $t5, $t5, 8
    addu       $s6, $t5, $s3                        /* $s6 = x on the short edge. */
/* $t6 and $t7 = the two cuts relative to the point. Move them apart by one
 * unit each; the point is inside if their signs then differ.
 */
    sub        $t6, $s6, $a0
    sub        $t7, $fp, $a0
    slt        $at, $t6, $t7
    addiu      $t5, $zero, -0x1
    bnel       $at, $zero, .Ltest_widen
     addiu      $t5, $zero, 0x1
.Ltest_widen:
    subu       $t6, $t6, $t5
    addu       $t7, $t7, $t5
    xor        $t5, $t7, $t6
    bgez       $t5, .Ltest_done                     /* Same sign: the point is outside. */
     nop
    sw         $t9, HIT_TRI($t2)
/* Greatest corner height in $t9, scaled to 1/256 units below. */
    or         $t9, $s1, $zero
    slt        $at, $t9, $s4
    beqz       $at, .Ltest_max_c
     nop
    or         $t9, $s4, $zero
.Ltest_max_c:
    slt        $at, $t9, $s7
    beqz       $at, .Ltest_have_max
     nop
    or         $t9, $s7, $zero
/* Height on AC at the cut: A.y * 256 + (z - A.z) * slope. The least corner
 * height is worked out while the divide and the multiply run; it is finished
 * after the mult, before the product is read.
 */
.Ltest_have_max:
    sll        $t9, $t9, 8
    sub        $t7, $s7, $s1
    mfc1       $t6, $f11                            /* C.z - A.z + 1. */
    nop
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mfc1       $t5, $f10                            /* z - A.z. */
    nop
    or         $s3, $s1, $zero
    slt        $at, $s4, $s3
    beqz       $at, .Ltest_min_ab
     nop
    or         $s3, $s4, $zero
.Ltest_min_ab:
    mflo       $t7                                  /* Slope of AC in y. */
    nop
    nop
    mult       $t5, $t7
    or         $t7, $s3, $zero                      /* $t7 is free again: the product is already started. */
    slt        $at, $s7, $t7
    beqz       $at, .Ltest_have_min
     nop
    or         $t7, $s7, $zero
.Ltest_have_min:
    mflo       $t5
    nop
    nop
    sll        $s3, $s1, 8
    addu       $s3, $s3, $t5                        /* $s3 = height on AC. */
    mfc1       $t6, $f14                            /* z - B.z again. */
    nop
    bgez       $t6, .Ltest_short_height             /* Edge BC: from B.y to C.y. */
     nop
    or         $s7, $s4, $zero                      /* Edge AB: from A.y to B.y. */
    or         $s4, $s1, $zero
.Ltest_short_height:
    sll        $s1, $t7, 8                          /* $s1 = least corner height, 1/256 units. */
    sub        $t7, $s7, $s4
    mfc1       $t6, $f13                            /* The short edge's length in z plus 1. */
    nop
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mfc1       $t5, $f12                            /* z minus its first z. */
    nop
    mflo       $t7
    nop
    nop
    mult       $t5, $t7
    mflo       $t5
    nop
    nop
    sll        $s4, $s4, 8
    addu       $s5, $t5, $s4                        /* $s5 = height on the short edge. */
/* Between the two cuts: height = short edge height + (x - short edge x)
 * (height difference / x difference). The x difference may be 0; the
 * quotient is used unchecked and the result is limited below.
 */
    sub        $fp, $fp, $s6
    sub        $s3, $s3, $s5
    sll        $s3, $s3, 8
    div        $zero, $s3, $fp
    sub        $s0, $a0, $s6
    mflo       $fp
    nop
    nop
    mult       $s0, $fp
    mflo       $s0
    nop
    nop
    sra        $s0, $s0, 8
    addu       $s5, $s5, $s0                        /* $s5 = height at the point. */
/* Keep the height within the least and greatest corner heights. */
    slt        $at, $t9, $s5
    beqz       $at, .Ltest_limit_low
     nop
    or         $s5, $t9, $zero
.Ltest_limit_low:
    slt        $at, $s5, $s1
    beqz       $at, .Ltest_store
     nop
    or         $s5, $s1, $zero
.Ltest_store:
    sw         $s5, HIT_HEIGHT($t2)
    sw         $t0, HIT_BASE($t2)
    sw         $gp, HIT_ID($t2)
    addiu      $at, $zero, HIT_LAST
    beq        $v0, $at, .Ltest_done                /* On the last record: do not count it. The next hit overwrites it. */
     nop
    addiu      $v0, $v0, 0x1
    addiu      $t2, $t2, HIT_SIZE
.Ltest_done:
    addiu      $t8, $t8, 0x1                        /* Step the caller's loop. */
    jr         $ra                                  /* Continue at the caller's next step, not at its caller. */
     nop
/* Common exit of the searches: move the parked registers back and return to
 * the C caller with $v0 = number of results. Entered by branch from
 * func_150A43E0 and .Lall_triangles as well as from above.
 */
.globl func_150A3F5C
func_150A3F5C:
    mfc1       $s0, $f0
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
    mfc1       $gp, $f9
    nop
    mfc1       $ra, $f15                            /* The caller's return address. */
    nop
    jr         $ra
     nop
/* Return used by func_150A3FC4 when the copied corners are taken as empty;
 * $v0 is 0.
 */
.Lheight_none:
    jr         $ra
     nop
.size func_150A3A70, . - func_150A3A70

/* func_150A3FC4: height of one triangle at a point. Called from C as
 * s32 func_150A3FC4(f32 x, f32 z, s32 triangle, void *corners, f32 *height).
 *   Inputs:   $f12 = x, $f14 = z, $a2 = triangle whose three words are vertex
 *             addresses, $a3 = nine halfwords, the corners copied as x, y, z,
 *             or NULL to use $a2; 0x10($sp) = where to store the height.
 *   Outputs:  $v0 = 0 if the point is outside the triangle or the copied
 *             corners are taken as empty; otherwise nonzero (it is the height
 *             pointer) and the height is stored as a float.
 *   Keeps:    $s5-$s7, $fp (parked in $f1-$f4). It makes no calls.
 *   Clobbers: $at, $v0, $a0, $a1, $t0-$t9, $f1-$f4, $f10-$f14, HI, LO.
 *   Returns:  jr $ra, or the jr $ra at .Lheight_none before anything is parked.
 * The arithmetic is that of func_150A3BAC, without the bounds test and with
 * A in $t0-$t2 and B in $t3, $t4, $s5.
 */
.type func_150A3FC4, @function
.globl func_150A3FC4
func_150A3FC4:
    or         $v0, $zero, $zero                    /* Result if the point is outside. */
    cvt.w.s    $f12, $f12                           /* Rounded in the current FPU mode, not cut off as a C cast is. */
    mfc1       $a0, $f12
    nop
    cvt.w.s    $f14, $f14
    mfc1       $a1, $f14
    nop
    bnez       $a3, .Lheight_by_value               /* Corners given by value. */
     nop
/* Corners through the triangle's three addresses. */
    mtc1       $s5, $f1
    nop
    lw         $t2, TRI_V0($a2)
    mtc1       $s6, $f2
    nop
    lw         $s5, TRI_V1($a2)
    mtc1       $s7, $f3
    nop
    mtc1       $fp, $f4
    nop
    lw         $fp, TRI_V2($a2)
    lh         $t0, VTX_X($t2)                      /* A = ($t0, $t1, $t2) as x, y, z. */
    lh         $t1, VTX_Y($t2)
    lh         $t2, VTX_Z($t2)
    or         $v0, $zero, $zero
    lh         $t3, VTX_X($s5)                      /* B = ($t3, $t4, $s5). */
    lh         $t4, VTX_Y($s5)
    lh         $s5, VTX_Z($s5)
    lh         $s6, VTX_X($fp)                      /* C = ($s6, $s7, $fp). */
    lh         $s7, VTX_Y($fp)
    lh         $fp, VTX_Z($fp)
    j          func_150A40A8
     nop
/* Copied corners. If the first eight bytes or the second eight bytes are
 * all zero, the copy is taken as empty. Only 16 of the 18 bytes are tested:
 * C.z is not looked at, and A = (0, 0, 0) with B.x = 0 is enough to reject.
 */
.Lheight_by_value:
    ldl        $t0, 0x0($a3)
    ldr        $t0, 0x7($a3)
    beqz       $t0, .Lheight_none                   /* Return 0. */
     nop
    ldl        $t0, 0x8($a3)
    ldr        $t0, 0xF($a3)
    beqz       $t0, .Lheight_none                   /* Return 0. */
     nop
    mtc1       $s5, $f1
    nop
    mtc1       $s6, $f2
    nop
    mtc1       $s7, $f3
    nop
    mtc1       $fp, $f4
    nop
    lh         $t0, 0x0($a3)                        /* A. */
    lh         $t1, 0x2($a3)
    lh         $t2, 0x4($a3)
    lh         $t3, 0x6($a3)                        /* B. */
    lh         $t4, 0x8($a3)
    lh         $s5, 0xA($a3)
    lh         $s6, 0xC($a3)                        /* C. */
    lh         $s7, 0xE($a3)
    lh         $fp, 0x10($a3)
/* Order the corners by z, least first: first bring the least z to A. */
.globl func_150A40A8
func_150A40A8:
    slt        $at, $t2, $s5
    beqz       $at, .Lheight_b_or_c                 /* B.z <= A.z. */
     nop
    slt        $at, $fp, $t2
    beqz       $at, func_150A411C                   /* A is already the least. */
     nop
.Lheight_swap_a_c:
    or         $t5, $s6, $zero                      /* C is the least: exchange A and C. */
    or         $t6, $fp, $zero
    or         $t7, $s7, $zero
    or         $s6, $t0, $zero
    or         $fp, $t2, $zero
    or         $s7, $t1, $zero
    or         $t0, $t5, $zero
    or         $t2, $t6, $zero
    or         $t1, $t7, $zero
    j          func_150A411C
     nop
.Lheight_b_or_c:
    slt        $at, $s5, $fp
    beqz       $at, .Lheight_swap_a_c               /* C.z <= B.z: C is the least. */
     nop
    or         $t5, $t3, $zero                      /* B is the least: exchange A and B. */
    or         $t6, $s5, $zero
    or         $t7, $t4, $zero
    or         $t3, $t0, $zero
    or         $s5, $t2, $zero
    or         $t4, $t1, $zero
    or         $t0, $t5, $zero
    or         $t2, $t6, $zero
    or         $t1, $t7, $zero
/* A has the least z. Order B and C, and leave if z is outside A.z..C.z. */
.globl func_150A411C
func_150A411C:
    slt        $at, $a1, $t2
    bnez       $at, .Lheight_exit                   /* The point is before A. */
     nop
    slt        $at, $fp, $s5
    beqz       $at, .Lheight_sorted                 /* B and C are in order. */
     nop
    or         $t5, $t3, $zero                      /* Exchange B and C. */
    or         $t6, $s5, $zero
    or         $t7, $t4, $zero
    or         $t3, $s6, $zero
    or         $s5, $fp, $zero
    or         $t4, $s7, $zero
    or         $s6, $t5, $zero
    or         $fp, $t6, $zero
    or         $s7, $t7, $zero
.Lheight_sorted:
    slt        $at, $fp, $a1
    bnez       $at, .Lheight_exit                   /* The point is beyond C. */
     nop
/* x on the long edge AC at the point's z. */
    sub        $t6, $fp, $t2
    addiu      $t6, $t6, 0x1                        /* $t6 = C.z - A.z + 1. */
    sub        $t7, $s6, $t0
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    sub        $t5, $a1, $t2
    mtc1       $t5, $f10                            /* Keep z - A.z for the heights. */
    nop
    mtc1       $t6, $f11                            /* Keep C.z - A.z + 1. */
    nop
    mflo       $t7                                  /* Slope of AC in x, 1/256 units. */
    nop
    nop
    mult       $t5, $t7
    mflo       $t5
    nop
    nop
    sra        $t5, $t5, 8
    sub        $t6, $fp, $s5
    addu       $fp, $t5, $t0                        /* $fp = x on AC. */
    sub        $t5, $a1, $s5
    mtc1       $t5, $f14                            /* Keep z - B.z: its sign tells which short edge is cut. */
    nop
    bgez       $t5, .Lheight_short_edge             /* At or past B: edge BC. */
     nop
    sub        $t6, $s5, $t2                        /* Before B: edge AB instead. */
    sub        $t5, $a1, $t2
    or         $s6, $t3, $zero
    or         $t3, $t0, $zero
/* x on the short edge, BC or AB. */
.Lheight_short_edge:
    addiu      $t6, $t6, 0x1
    sub        $t7, $s6, $t3
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mtc1       $t5, $f12                            /* Keep z minus the edge's first z. */
    nop
    mtc1       $t6, $f13                            /* Keep the edge's length in z plus 1. */
    nop
    mflo       $t7
    nop
    nop
    mult       $t5, $t7
    mflo       $t5
    nop
    nop
    sra        $t5, $t5, 8
    addu       $s6, $t5, $t3                        /* $s6 = x on the short edge. */
/* The two cuts relative to the point, moved apart by one unit each. The
 * point is inside if their signs then differ.
 */
    sub        $t6, $s6, $a0
    sub        $t7, $fp, $a0
    slt        $at, $t6, $t7
    addiu      $t5, $zero, -0x1
    bnel       $at, $zero, .Lheight_widen
     addiu      $t5, $zero, 0x1
.Lheight_widen:
    subu       $t6, $t6, $t5
    addu       $t7, $t7, $t5
    xor        $t5, $t7, $t6
    bgez       $t5, .Lheight_exit                   /* Same sign: the point is outside. */
     nop
/* Greatest corner height in $t9, scaled to 1/256 units below. */
    or         $t9, $t1, $zero
    slt        $at, $t9, $t4
    beqz       $at, .Lheight_max_c
     nop
    or         $t9, $t4, $zero
.Lheight_max_c:
    slt        $at, $t9, $s7
    beqz       $at, .Lheight_have_max
     nop
    or         $t9, $s7, $zero
/* Height on AC at the cut; the least corner height goes to $t8 meanwhile. */
.Lheight_have_max:
    sll        $t9, $t9, 8
    sub        $t7, $s7, $t1
    mfc1       $t6, $f11                            /* C.z - A.z + 1. */
    nop
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mfc1       $t5, $f10                            /* z - A.z. */
    nop
    or         $t8, $t1, $zero
    slt        $at, $t4, $t8
    beqz       $at, .Lheight_min_c
     nop
    or         $t8, $t4, $zero
.Lheight_min_c:
    mflo       $t7                                  /* Slope of AC in y. */
    nop
    nop
    mult       $t5, $t7
    slt        $at, $s7, $t8
    beqz       $at, .Lheight_have_min
     nop
    or         $t8, $s7, $zero
.Lheight_have_min:
    mflo       $t5
    nop
    nop
    sll        $t3, $t1, 8
    addu       $t3, $t3, $t5                        /* $t3 = height on AC. */
    mfc1       $t6, $f14                            /* z - B.z again. */
    nop
    bgez       $t6, .Lheight_short_height           /* Edge BC: from B.y to C.y. */
     nop
    or         $s7, $t4, $zero                      /* Edge AB: from A.y to B.y. */
    or         $t4, $t1, $zero
.Lheight_short_height:
    sub        $t7, $s7, $t4
    mfc1       $t6, $f13                            /* The short edge's length in z plus 1. */
    nop
    sll        $t7, $t7, 8
    div        $zero, $t7, $t6
    mfc1       $t5, $f12                            /* z minus its first z. */
    nop
    mflo       $t7
    nop
    nop
    mult       $t5, $t7
    sll        $t8, $t8, 8                          /* $t8 = least corner height, 1/256 units. */
    mflo       $t5
    nop
    nop
    sll        $t4, $t4, 8
    addu       $s5, $t5, $t4                        /* $s5 = height on the short edge. */
/* Between the two cuts, as in func_150A3BAC; the x difference may be 0. */
    sub        $fp, $fp, $s6
    sub        $t3, $t3, $s5
    sll        $t3, $t3, 8
    div        $zero, $t3, $fp
    sub        $t0, $a0, $s6
    mflo       $fp
    nop
    nop
    mult       $t0, $fp
    mflo       $t0
    nop
    nop
    sra        $t0, $t0, 8
    addu       $v0, $s5, $t0                        /* $v0 = height at the point. */
/* Keep the height within the least and greatest corner heights. */
    slt        $at, $t9, $v0
    beqz       $at, .Lheight_limit_low
     nop
    or         $v0, $t9, $zero
.Lheight_limit_low:
    slt        $at, $v0, $t8
    beqz       $at, .Lheight_store
     nop
    or         $v0, $t8, $zero
.Lheight_store:
    mtc1       $v0, $f11
    nop
    cvt.s.w    $f11, $f11
    lui        $at, (FLOAT_1_256 >> 16)
    mtc1       $at, $f10
    nop
    mul.s      $f10, $f10, $f11                     /* From 1/256 units to a float height. */
    nop
    lw         $v0, ARG_HEIGHT_OUT($sp)             /* Also the nonzero return value. */
    swc1       $f10, 0x0($v0)
.Lheight_exit:
    mfc1       $s5, $f1                             /* Restore the parked registers. */
    nop
    mfc1       $s6, $f2
    nop
    mfc1       $s7, $f3
    nop
    mfc1       $fp, $f4
    nop
    jr         $ra
     nop
/* Return used by func_150A43E0 when its list is empty; $v0 is 0. */
.Llisted_none:
    jr         $ra
     nop
.size func_150A3FC4, . - func_150A3FC4

/* func_150A43E0: find the triangles of listed placed objects that lie over
 * or under a point. Called from C as
 * s32 func_150A43E0(s32 x, s32 z, s32 count, void *list), normally after
 * func_150A44F0 has prepared the same list.
 *   Inputs:   $a0 = x, $a1 = z, $a2 = number of entries, $a3 = halfword
 *             indices into the placed objects. Reads $s0-$s7, $fp, $gp only
 *             to park them.
 *   Outputs:  $v0 = number of results in D_800D3300, at most 39; each result's
 *             id is the index of the placed object.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra (through $f0-$f9 and $f15); $a0, $a1.
 *   Clobbers: $at, $v1, $a2, $a3, $t0-$t9, $f0-$f15, HI, LO; $sp is not used.
 *   Returns:  from func_150A3F5C, or from .Llisted_none for an empty list. It
 *             has no jr $ra of its own. The triangle test returns to
 *             D_150A44DC.
 */
.type func_150A43E0, @function
.globl func_150A43E0
func_150A43E0:
    or         $v0, $zero, $zero
    beqz       $a2, .Llisted_none                   /* Empty list: return 0. */
     nop
    mtc1       $s0, $f0                             /* Park the callee-saved registers. */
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
    mtc1       $gp, $f9
    nop
    mtc1       $ra, $f15                            /* The caller's return address. */
    nop
    lui        $ra, %hi(D_150A44DC)
    addiu      $ra, $ra, %lo(D_150A44DC)            /* The triangle test returns to the triangle loop below. */
    lui        $t2, %hi(D_800D3300)
    addiu      $t2, $t2, %lo(D_800D3300)            /* First result record. */
    or         $v0, $zero, $zero
    sll        $a2, $a2, 1
    addu       $a2, $a2, $a3                        /* $a2 = end of the list. */
/* One pass per listed object. */
.Llisted_next_object:
    beq        $a2, $a3, func_150A3F5C              /* List done: restore and return. */
     nop
    lhu        $gp, 0x0($a3)                        /* Object index, also the id of its results. */
    addiu      $a3, $a3, 0x2
    lui        $s1, %hi(D_800DBEF4)
    lw         $s1, %lo(D_800DBEF4)($s1)
    addiu      $s2, $zero, OBJ_SIZE
    mult       $gp, $s2
    mflo       $s2
    nop
    nop
    addu       $s1, $s1, $s2                        /* $s1 = the placed object. */
    lhu        $s3, OBJ_FIRST_TRI($s1)              /* Its first triangle in the current tables. */
    sll        $s3, $s3, 3
    lui        $t4, %hi(D_800DBE40)
    lw         $t4, %lo(D_800DBE40)($t4)
    addu       $t4, $t4, $s3                        /* Its bounds. */
    lui        $t3, %hi(D_800DBE3C)
    lw         $t3, %lo(D_800DBE3C)($t3)
    addu       $t3, $t3, $s3
    srl        $s3, $s3, 1
    addu       $t3, $t3, $s3                        /* Its triangles. */
    lui        $t0, %hi(D_800DBEF8)
    lw         $t0, %lo(D_800DBEF8)($t0)
    sll        $s0, $gp, 2
    addu       $t0, $t0, $s0
    lw         $t0, 0x0($t0)                        /* World vertices: the base for its vertex offsets. */
    beqz       $t0, .Llisted_next_object            /* None made: skip the object. */
     nop
    lhu        $t1, OBJ_TRI_COUNT($s1)              /* Number of triangles. */
    or         $t8, $zero, $zero
/* The triangle test returns here. $t8 = triangle within the object,
 * $t1 = their number.
 */
.globl D_150A44DC
D_150A44DC:
    beq        $t8, $t1, .Llisted_next_object       /* All tested: next object. */
     nop
    or         $s0, $t8, $zero
    j          func_150A3BAC                        /* Test triangle $t8. */
     nop
.size func_150A43E0, . - func_150A43E0

/* func_150A44F0: make the world vertices of listed placed objects and the
 * bounds of their triangles. Called from C as
 * void func_150A44F0(s32 count, void *list, s32 boundsOnly); the last name is
 * a reading of what the code does with it.
 *   Inputs:   $a0 = number of entries, $a1 = halfword indices into the placed
 *             objects, $a2 = 0 to keep the vertices in D_800DBEF8, nonzero to
 *             transform into a temporary buffer, write the bounds also when
 *             view mask bit 7 is set, and free the buffer.
 *   Outputs:  none in registers. Sets the countdown of every listed object to
 *             3. Writes the world vertices, their D_800DBEF8 slot (third
 *             argument 0 only), and the bounds (D_800DBE40) and heights
 *             (D_800DBE44) of the triangles. With flags70 bit 0 set and
 *             third argument 0, the slot gets the object's own buffer for
 *             this frame, not transformed here. An object that already has
 *             world vertices is left as it is.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra, $f20-$f25 (stack frame of 0x58 bytes).
 *   Clobbers: the other caller-saved registers, itself and through the calls.
 *   Calls:    func_10003C40 (allocate), func_10004074 (free), func_150AD780
 *             (cosine) and func_150AD78C (sine).
 * Values kept for the whole loop:
 *   $s0 list position   $s1 last entry       $s4 bounds      $s5 heights
 *   $s6 triangles       $s7 world vertices   $fp placed objects
 *   $gp frame buffer index * 4
 *   $f20 angle factor   $f23 countdown bytes (address)   $f24 third argument
 * The span also holds func_150A49F4 and .Lall_triangles, which belong to
 * other callers.
 */
.type func_150A44F0, @function
.globl func_150A44F0
func_150A44F0:
    beqz       $a0, .Lprep_return                   /* Empty list. */
     nop
    addiu      $sp, $sp, -OBJF_SIZE
    sw         $s0, OBJF_S0($sp)
    sw         $s1, OBJF_S1($sp)
    sw         $s2, OBJF_S2($sp)
    sw         $s3, OBJF_S3($sp)
    sw         $s4, OBJF_S4($sp)
    sw         $s5, OBJF_S5($sp)
    sw         $s6, OBJF_S6($sp)
    sw         $s7, OBJF_S7($sp)
    sw         $fp, OBJF_FP($sp)
    sw         $gp, OBJF_GP($sp)
    sw         $ra, OBJF_RA($sp)
    swc1       $f20, OBJF_F20($sp)
    swc1       $f21, OBJF_F21($sp)
    swc1       $f22, OBJF_F22($sp)
    swc1       $f23, OBJF_F23($sp)
    swc1       $f24, OBJF_F24($sp)
    swc1       $f25, OBJF_F25($sp)
    or         $a3, $a2, $zero
    mtc1       $a3, $f24                            /* Third argument, kept as an integer word. */
    nop
    or         $s0, $a1, $zero
    sll        $a0, $a0, 1
    addu       $s1, $s0, $a0
    lui        $gp, (0x800C0000 >> 16)
    lbu        $gp, FRAME_INDEX_LO($gp)
    addiu      $s1, $s1, -0x2                       /* Last entry of the list. */
    sll        $gp, $gp, 2
    lui        $s4, %hi(D_800DBE40)
    lw         $s4, %lo(D_800DBE40)($s4)
    lui        $s5, %hi(D_800DBE44)
    lw         $s5, %lo(D_800DBE44)($s5)
    lui        $s6, %hi(D_800DBE3C)
    lw         $s6, %lo(D_800DBE3C)($s6)
    lui        $s7, %hi(D_800DBEF8)
    lw         $s7, %lo(D_800DBEF8)($s7)
    lui        $fp, %hi(D_800DBEF4)
    lw         $fp, %lo(D_800DBEF4)($fp)
    lui        $t0, %hi(D_800DBEFC)
    lw         $t0, %lo(D_800DBEFC)($t0)
    mtc1       $t0, $f23                            /* An address, kept as an integer word. */
    nop
    lui        $at, %hi(D_8009F680)
    lwc1       $f20, %lo(D_8009F680)($at)           /* pi/180: degrees to radians, for the cosine and sine. */
/* One pass per listed object. $s2 = index, then the object; $t1 = its slot
 * in D_800DBEF8.
 */
.Lprep_next_object:
    sw         $zero, OBJF_TEMP($sp)                /* No temporary buffer yet. */
    lhu        $s2, 0x0($s0)
    mfc1       $t2, $f23
    addu       $t2, $t2, $s2
    sll        $t0, $s2, 2
    addu       $t1, $s7, $t0
    lw         $t0, 0x0($t1)
    addiu      $t3, $zero, COUNTDOWN_START
    bnez       $t0, .Lprep_free                     /* World vertices exist: only the countdown is renewed. */
     sb         $t3, 0x0($t2)
    addiu      $t0, $zero, OBJ_SIZE
    mult       $t0, $s2
    mflo       $s2
    mfc1       $a3, $f24
    bnez       $a3, .Lprep_transform                /* Bounds only: temporary buffer. */
     addu       $s2, $s2, $fp                       /* $s2 = the placed object. */
    lbu        $t3, OBJ_FLAGS70($s2)
    andi       $t3, $t3, 0x1
    beqz       $t3, .Lprep_transform                /* Bit 0 clear: the vertices have to be transformed. */
     addu       $t3, $gp, $s2
    lw         $s3, OBJ_VERTICES($t3)               /* Bit 0 set: use the object's own buffer for this frame as it is. */
    j          func_150A4898                        /* Straight to the bounds. */
     sw         $s3, 0x0($t1)
/* Temporary buffer of 16 bytes per vertex. The result is not tested for NULL. */
.Lprep_temporary:
    lhu        $a0, OBJ_VTX_COUNT($s2)
    addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x0
    addiu      $a3, $zero, 0x2
    sll        $a0, $a0, 4
    jal        func_10003C40
     nop
    sw         $v0, OBJF_TEMP($sp)                  /* To be freed at the end of the pass. */
    or         $s3, $v0, $zero
    j          func_150A4670
     nop
.Lprep_transform:
    bnez       $a3, .Lprep_temporary                /* Back to the temporary case; the slot address goes to $s3. */
     or         $s3, $t1, $zero
    lbu        $a0, OBJ_TRANSFORM($s2)
    addiu      $at, $zero, TRANSFORM_LOADED
    bne        $a0, $at, .Lprep_allocate
     lw         $a1, 0x0($s3)
    bnez       $a1, .Lprep_free                     /* Never taken: the slot was found to be 0 above. */
.Lprep_allocate:
     lhu        $a0, OBJ_VTX_COUNT($s2)
    addiu      $a1, $zero, 0x1
    sll        $a0, $a0, 4
    addiu      $a2, $zero, 0x0
    jal        func_10003C40
     addiu      $a3, $zero, 0x2
    sw         $v0, 0x0($s3)                        /* Publish the buffer in D_800DBEF8. */
    beqz       $v0, .Lprep_free                     /* No memory: skip the object. */
     or         $s3, $v0, $zero
/* $s3 = destination. Build the matrix: $f2 $f6 $f5 = row 0, $f14 $f10 $f15 =
 * row 1, $f16 $f12 $f17 = row 2, $f3 $f4 $f7 = translation.
 */
.globl func_150A4670
func_150A4670:
    lbu        $t9, OBJ_TRANSFORM($s2)
    addiu      $at, $zero, TRANSFORM_SHARED
    bne        $t9, $at, .Lprep_own_matrix
     lui        $t9, %hi(D_800DBF08)
    addiu      $t9, $t9, %lo(D_800DBF08)
    bnel       $gp, $zero, .Lprep_shared_matrix     /* One matrix per frame buffer. */
     addiu      $t9, $t9, MTX_SIZE
.Lprep_shared_matrix:
    lwc1       $f2, MTX_00($t9)
    lwc1       $f6, MTX_01($t9)
    lwc1       $f5, MTX_02($t9)
    lwc1       $f14, MTX_10($t9)
    lwc1       $f10, MTX_11($t9)
    lwc1       $f15, MTX_12($t9)
    lwc1       $f16, MTX_20($t9)
    lwc1       $f12, MTX_21($t9)
    lwc1       $f17, MTX_22($t9)
    lwc1       $f3, MTX_30($t9)
    lwc1       $f4, MTX_31($t9)
    j          func_150A47E8
     lwc1       $f7, MTX_32($t9)
/* Matrix from the object's own angles, scale and position: rotate about x,
 * then z, then y. c and s below are the cosine and sine of each angle.
 */
.Lprep_own_matrix:
    lwc1       $f4, OBJ_ANGLE_X($s2)
    lwc1       $f6, OBJ_ANGLE_Y($s2)
    lwc1       $f8, OBJ_ANGLE_Z($s2)
    mul.s      $f4, $f4, $f20
    jal        func_150AD780
     mov.s      $f12, $f4
    mov.s      $f1, $f0                             /* cx */
    jal        func_150AD78C
     mov.s      $f12, $f4
    mov.s      $f3, $f0                             /* sx */
    neg.s      $f2, $f0                             /* -sx */
    mul.s      $f6, $f6, $f20
    jal        func_150AD780
     mov.s      $f12, $f6
    mov.s      $f7, $f0                             /* cy */
    jal        func_150AD78C
     mov.s      $f12, $f6
    mov.s      $f13, $f0                            /* sy */
    mul.s      $f6, $f8, $f20
    neg.s      $f8, $f0                             /* -sy */
    jal        func_150AD780
     mov.s      $f12, $f6
    mov.s      $f4, $f0                             /* cz */
    jal        func_150AD78C
     mov.s      $f12, $f6
    mul.s      $f10, $f1, $f4                       /* cx cz */
    mov.s      $f6, $f0                             /* sz */
    mul.s      $f12, $f2, $f4                       /* -sx cz */
    neg.s      $f5, $f0                             /* -sz */
    mul.s      $f9, $f1, $f5                        /* -cx sz */
    lh         $t3, OBJ_X($s2)
    mul.s      $f11, $f2, $f5                       /* sx sz */
    lh         $t5, OBJ_Y($s2)
    mul.s      $f2, $f4, $f7                        /* cz cy */
    lh         $t6, OBJ_Z($s2)
    mul.s      $f5, $f4, $f8                        /* -cz sy */
    lwc1       $f0, OBJ_SCALE_X($s2)
    mul.s      $f18, $f9, $f7
    lwc1       $f21, OBJ_SCALE_Y($s2)
    mul.s      $f15, $f3, $f13
    lwc1       $f22, OBJ_SCALE_Z($s2)
    mul.s      $f19, $f9, $f8
    add.s      $f14, $f18, $f15                     /* Row 1, x: sx sy - cx sz cy. */
    mul.s      $f16, $f3, $f7
    mtc1       $t3, $f3
    mul.s      $f18, $f11, $f7
    add.s      $f15, $f19, $f16                     /* Row 1, z: cx sz sy + sx cy. */
    mul.s      $f16, $f1, $f13
    lwc1       $f25, OBJ_Y_OFFSET($s2)
    mtc1       $t5, $f4
    mul.s      $f19, $f11, $f8
    add.s      $f16, $f18, $f16                     /* Row 2, x: sx sz cy + cx sy. */
    mul.s      $f1, $f1, $f7
    mtc1       $t6, $f7
    mul.s      $f2, $f2, $f0                        /* Row 0 is scaled by scaleX, row 1 by scaleY, row 2 by scaleZ. */
    add.s      $f17, $f19, $f1                      /* Row 2, z: cx cy - sx sz sy. */
    mul.s      $f6, $f6, $f0
    cvt.s.w    $f3, $f3
    mul.s      $f5, $f5, $f0
    cvt.s.w    $f4, $f4
    add.s      $f4, $f4, $f25                       /* Translation y = object y + its offset. */
    mul.s      $f14, $f14, $f21
    cvt.s.w    $f7, $f7
    mul.s      $f10, $f10, $f21
    lhu        $t1, OBJ_VTX_COUNT($s2)
    mul.s      $f15, $f15, $f21
    lw         $t2, OBJ_SOURCE_VTX($s2)
    mul.s      $f16, $f16, $f22
    sll        $t1, $t1, 4
    mul.s      $f12, $f12, $f22
    addu       $t1, $t1, $s3                        /* End of the destination. */
    mul.s      $f17, $f17, $f22
    j          func_150A47FC
     or         $t4, $s3, $zero
/* Entered with the ready-made matrix: set up the vertex loop. */
.globl func_150A47E8
func_150A47E8:
    lhu        $t1, OBJ_VTX_COUNT($s2)
    lw         $t2, OBJ_SOURCE_VTX($s2)             /* Source vertices. */
    sll        $t1, $t1, 4
    addu       $t1, $t1, $s3                        /* End of the destination. */
    or         $t4, $s3, $zero
/* One pass transforms one vertex. Only x, y and z of the destination are
 * written. The count is not tested for 0.
 */
.globl func_150A47FC
func_150A47FC:
    lh         $t3, VTX_X($t2)
    lh         $t5, VTX_Y($t2)
    lh         $t6, VTX_Z($t2)
    mtc1       $t3, $f0
    mtc1       $t5, $f1
    cvt.s.w    $f0, $f0
    cvt.s.w    $f1, $f1
    mul.s      $f8, $f0, $f2
    mtc1       $t6, $f19
    mul.s      $f9, $f1, $f14
    cvt.s.w    $f19, $f19
    add.s      $f8, $f8, $f9
    mul.s      $f11, $f19, $f16
    add.s      $f8, $f8, $f3
    mul.s      $f18, $f0, $f6
    add.s      $f13, $f8, $f11                      /* New x. */
    mul.s      $f9, $f1, $f10
    cvt.w.s    $f13, $f13                           /* Rounded in the current FPU mode. */
    add.s      $f8, $f18, $f9
    mul.s      $f11, $f19, $f12
    add.s      $f8, $f8, $f4
    mul.s      $f0, $f0, $f5
    add.s      $f18, $f8, $f11                      /* New y. */
    mul.s      $f9, $f1, $f15
    cvt.w.s    $f18, $f18
    add.s      $f8, $f0, $f9
    mul.s      $f11, $f19, $f17
    add.s      $f8, $f8, $f7
    mfc1       $t0, $f13
    add.s      $f19, $f8, $f11                      /* New z. */
    sh         $t0, VTX_X($t4)
    cvt.w.s    $f19, $f19
    mfc1       $t0, $f18
    sh         $t0, VTX_Y($t4)
    mfc1       $t0, $f19
    sh         $t0, VTX_Z($t4)
    addiu      $t4, $t4, VTX_SIZE
    bne        $t4, $t1, func_150A47FC
     addiu      $t2, $t2, VTX_SIZE
/* $s3 = world vertices. Write the bounds and heights of the object's
 * triangles.
 */
.globl func_150A4898
func_150A4898:
    mfc1       $a3, $f24
    bnez       $a3, .Lprep_bounds                   /* Third argument set: always write them. */
     lhu        $t1, OBJ_TRI_COUNT($s2)
    lbu        $t0, OBJ_VIEW_MASK($s2)
    andi       $t0, $t0, 0x80
    bnez       $t0, .Lprep_free                     /* View mask bit 7 set: the bounds are left as they are. */
.Lprep_bounds:
     lhu        $t0, OBJ_FIRST_TRI($s2)
    sll        $t0, $t0, 3
    addu       $t2, $s4, $t0                        /* First bounds entry. */
    addu       $t9, $s6, $t0
    srl        $t0, $t0, 1
    addu       $t3, $s5, $t0                        /* First heights entry. */
    addu       $t9, $t9, $t0                        /* First triangle. */
    sll        $t1, $t1, 3
    addu       $t1, $t1, $t2                        /* End of the bounds. */
/* One pass per triangle; the count is not tested for 0. Least x, y, z in
 * $t4, $t5, $t6 and greatest in $t7, $t8, $t0, started from vertex 0.
 */
.Lprep_next_triangle:
    lw         $t6, TRI_V0($t9)
    lw         $a0, TRI_V1($t9)
    lw         $a2, TRI_V2($t9)
    add        $t6, $t6, $s3                        /* Vertex offset plus base; a trapping add. */
    lh         $t4, VTX_X($t6)
    lh         $t5, VTX_Y($t6)
    lh         $t6, VTX_Z($t6)
    or         $t7, $t4, $zero
    or         $t8, $t5, $zero
    or         $t0, $t6, $zero
    add        $a0, $a0, $s3
    add        $a2, $a2, $s3
/* Vertex 1, then vertex 2. */
.Lprep_next_corner:
    lh         $a1, VTX_X($a0)
    lh         $s2, VTX_Y($a0)
    lh         $v0, VTX_Z($a0)
    slt        $at, $a1, $t4
    bnel       $at, $zero, .Lprep_corner_y
     or         $t4, $a1, $zero
    slt        $at, $t7, $a1
    bnel       $at, $zero, .Lprep_corner_y
     or         $t7, $a1, $zero
.Lprep_corner_y:
    slt        $at, $s2, $t5
    bnel       $at, $zero, .Lprep_corner_z
     or         $t5, $s2, $zero
    slt        $at, $t8, $s2
    bnel       $at, $zero, .Lprep_corner_z
     or         $t8, $s2, $zero
.Lprep_corner_z:
    slt        $at, $v0, $t6
    bnel       $at, $zero, .Lprep_corner_done
     or         $t6, $v0, $zero
    slt        $at, $t0, $v0
    bnel       $at, $zero, .Lprep_corner_done
     or         $t0, $v0, $zero
.Lprep_corner_done:
    bne        $a0, $a2, .Lprep_next_corner         /* Second pass with vertex 2. */
     or         $a0, $a2, $zero
    sh         $t4, BOUNDS_MIN_X($t2)
    sh         $t7, BOUNDS_MAX_X($t2)
    sh         $t6, BOUNDS_MIN_Z($t2)
    sh         $t0, BOUNDS_MAX_Z($t2)
    addiu      $t2, $t2, BOUNDS_SIZE
    sh         $t5, 0x0($t3)                        /* Least y. */
    addiu      $t3, $t3, HEIGHTS_SIZE
    sh         $t8, -0x2($t3)                       /* Greatest y. */
    bne        $t2, $t1, .Lprep_next_triangle
     addiu      $t9, $t9, TRI_SIZE
.Lprep_free:
    lw         $s3, OBJF_TEMP($sp)
    beqz       $s3, .Lprep_step                     /* No temporary buffer in this pass. */
     or         $a0, $s3, $zero
    jal        func_10004074                        /* Free it. */
     nop
.Lprep_step:
    bne        $s0, $s1, .Lprep_next_object         /* Until the last entry is done. */
     addiu      $s0, $s0, 0x2
    lw         $s0, OBJF_S0($sp)
    lw         $s1, OBJF_S1($sp)
    lw         $s2, OBJF_S2($sp)
    lw         $s3, OBJF_S3($sp)
    lw         $s4, OBJF_S4($sp)
    lw         $s5, OBJF_S5($sp)
    lw         $s6, OBJF_S6($sp)
    lw         $s7, OBJF_S7($sp)
    lw         $fp, OBJF_FP($sp)
    lw         $gp, OBJF_GP($sp)
    lw         $ra, OBJF_RA($sp)
    lwc1       $f20, OBJF_F20($sp)
    lwc1       $f21, OBJF_F21($sp)
    lwc1       $f22, OBJF_F22($sp)
    lwc1       $f23, OBJF_F23($sp)
    lwc1       $f24, OBJF_F24($sp)
    lwc1       $f25, OBJF_F25($sp)
    addiu      $sp, $sp, OBJF_SIZE
.Lprep_return:
    jr         $ra
     nop
/* func_150A49F4: make one collision layer the current one. Called from C as
 * void func_150A49F4(s32 layer), by func_1510F800.
 *   Inputs:   $a0 = layer index.
 *   Outputs:  D_800DBE3C, D_800DBE40, D_800DBE44, D_800DBE48 and D_800DBE4C
 *             copied from the layer's entries; D_800DBE50 = the index.
 *   Clobbers: $t0-$t3.
 */
.globl func_150A49F4
func_150A49F4:
    sll        $t0, $a0, 2
    lui        $t1, %hi(D_800DBDD8)
    addiu      $t1, $t1, %lo(D_800DBDD8)
    addu       $t1, $t1, $t0
    lw         $t2, 0x0($t1)                        /* Triangles. */
    lui        $t3, %hi(D_800DBE3C)
    addiu      $t3, $t3, %lo(D_800DBE3C)
    sw         $t2, 0x0($t3)
    lui        $t1, %hi(D_800DBDE8)
    addiu      $t1, $t1, %lo(D_800DBDE8)
    addu       $t1, $t1, $t0
    lw         $t2, 0x0($t1)                        /* Bounds. */
    lui        $t3, %hi(D_800DBE40)
    addiu      $t3, $t3, %lo(D_800DBE40)
    sw         $t2, 0x0($t3)
    lui        $t1, %hi(D_800DBDF8)
    addiu      $t1, $t1, %lo(D_800DBDF8)
    addu       $t1, $t1, $t0
    lw         $t2, 0x0($t1)                        /* Heights. */
    lui        $t3, %hi(D_800DBE44)
    addiu      $t3, $t3, %lo(D_800DBE44)
    sw         $t2, 0x0($t3)
    lui        $t1, %hi(D_800DBE08)
    addiu      $t1, $t1, %lo(D_800DBE08)
    addu       $t1, $t1, $t0
    lw         $t2, 0x0($t1)                        /* Area tree. */
    lui        $t3, %hi(D_800DBE48)
    addiu      $t3, $t3, %lo(D_800DBE48)
    sw         $t2, 0x0($t3)
    lui        $t1, %hi(D_800DBE18)
    addiu      $t1, $t1, %lo(D_800DBE18)
    addu       $t1, $t1, $t0
    lw         $t2, 0x0($t1)                        /* Triangle count. */
    lui        $t3, %hi(D_800DBE4C)
    addiu      $t3, $t3, %lo(D_800DBE4C)
    sw         $t2, 0x0($t3)
    lui        $t0, %hi(D_800DBE50)
    addiu      $t0, $t0, %lo(D_800DBE50)
    jr         $ra
     sw         $a0, 0x0($t0)                       /* Current layer. */
/* The other body of func_150A3A70, entered from its first branch when
 * D_800DBE62 is 0: test every triangle of the current layer in turn.
 * $a0 = x, $a1 = z. $gp is parked but not cleared here, so the id of these
 * results is whatever the caller had in $gp. Returns from func_150A3F5C.
 */
.Lall_triangles:
    mtc1       $s0, $f0
    mtc1       $s1, $f1
    mtc1       $s2, $f2
    mtc1       $s3, $f3
    mtc1       $s4, $f4
    mtc1       $s5, $f5
    mtc1       $s6, $f6
    mtc1       $s7, $f7
    mtc1       $fp, $f8
    mtc1       $gp, $f9
    mtc1       $ra, $f15                            /* The caller's return address. */
    lui        $ra, %hi(D_150A4AF4)
    addiu      $ra, $ra, %lo(D_150A4AF4)            /* The triangle test returns to the loop below. */
    lui        $t2, %hi(D_800D3300)
    addiu      $t2, $t2, %lo(D_800D3300)
    or         $v0, $zero, $zero
    lui        $t4, %hi(D_800DBE40)
    lw         $t4, %lo(D_800DBE40)($t4)
    lui        $t3, %hi(D_800DBE3C)
    lw         $t3, %lo(D_800DBE3C)($t3)
    lui        $t1, %hi(D_800DBE4C)
    lw         $t1, %lo(D_800DBE4C)($t1)            /* Number of triangles. */
    or         $t8, $zero, $zero
    or         $t0, $zero, $zero                    /* Vertex words are addresses: base 0. */
/* The triangle test returns here. $t8 = next triangle. */
.globl D_150A4AF4
D_150A4AF4:
    beq        $t8, $t1, func_150A3F5C              /* All tested: restore and return. */
     or         $s0, $t8, $zero
    j          func_150A3BAC                        /* Test triangle $t8. */
     nop
.size func_150A44F0, . - func_150A44F0

/* func_150A4B04: make the world vertices of an actor's model and the bounds
 * of its triangles, or free them. Called from C as void func_150A4B04(void *),
 * for actors with flag 0x4000.
 *   Inputs:   $a0 = the actor.
 *   Outputs:  none in registers. The actor's three buffers (vertices, bounds,
 *             heights) are allocated if absent and filled.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra, $f20-$f31 (stack frame of 0x70 bytes).
 *   Clobbers: the other caller-saved registers, itself and through the calls.
 *   Calls:    func_10003C40 (allocate) and func_10004074 (free).
 * The buffers are freed instead (func_150A4F5C) when the actor is unused, has
 * no joint matrices, lacks the flag or its model has no batches, when no other
 * actor among the first 25 is within its radius, or when memory runs out.
 */
.type func_150A4B04, @function
.globl func_150A4B04
func_150A4B04:
    addiu      $sp, $sp, -ACTF_SIZE
    sw         $s0, ACTF_S0($sp)
    sw         $s1, ACTF_S1($sp)
    sw         $s2, ACTF_S2($sp)
    sw         $s3, ACTF_S3($sp)
    sw         $s4, ACTF_S4($sp)
    sw         $s5, ACTF_S5($sp)
    sw         $s6, ACTF_S6($sp)
    sw         $s7, ACTF_S7($sp)
    sw         $fp, ACTF_FP($sp)
    sw         $gp, ACTF_GP($sp)
    swc1       $f20, ACTF_F20($sp)
    swc1       $f21, ACTF_F21($sp)
    swc1       $f22, ACTF_F22($sp)
    swc1       $f23, ACTF_F23($sp)
    swc1       $f24, ACTF_F24($sp)
    swc1       $f25, ACTF_F25($sp)
    swc1       $f26, ACTF_F26($sp)
    swc1       $f27, ACTF_F27($sp)
    swc1       $f28, ACTF_F28($sp)
    swc1       $f29, ACTF_F29($sp)
    swc1       $f30, ACTF_F30($sp)
    swc1       $f31, ACTF_F31($sp)
    sw         $ra, ACTF_RA($sp)
    or         $s0, $a0, $zero
    lw         $s7, ACTOR_STATE($s0)
    beqz       $s7, func_150A4F5C                   /* Unused actor. */
     lw         $s7, ACTOR_MATRICES($s0)
    beqz       $s7, func_150A4F5C                   /* No joint matrices. */
     lw         $s7, ACTOR_FLAGS($s0)
    andi       $s7, $s7, ACTOR_FLAG_SOLID
    beqz       $s7, func_150A4F5C                   /* Not an actor whose model is tested. */
     lui        $s2, %hi(D_800C5C08)
    addiu      $s2, $s2, %lo(D_800C5C08)
    lbu        $s1, ACTOR_MODEL($s0)                /* Model index. */
    sll        $fp, $s1, 2
    addu       $s2, $s2, $fp
    lw         $s2, 0x0($s2)
    beqz       $s2, func_150A4F5C                   /* The model has no vertex batches. */
     lui        $t0, %hi(D_800CC2D0)
    addiu      $t0, $t0, %lo(D_800CC2D0)
    addiu      $t1, $t0, ACTOR_SCAN_BYTES
    lwc1       $f12, ACTOR_X($s0)
    lwc1       $f13, ACTOR_Y($s0)                   /* Not used. */
    lwc1       $f14, ACTOR_Z($s0)
    lwc1       $f3, ACTOR_RADIUS($s0)
    mul.s      $f3, $f3, $f3                        /* Radius squared. */
/* Look for another actor in use within the radius, measured in x and z only. */
.Lactor_near_next:
    beq        $s0, $t0, .Lactor_near_step          /* Not the actor itself. */
     lw         $s7, ACTOR_STATE($t0)
    beqz       $s7, .Lactor_near_step               /* Unused. */
     nop
    lwc1       $f0, ACTOR_X($t0)
    lwc1       $f2, ACTOR_Z($t0)
    sub.s      $f0, $f0, $f12
    sub.s      $f2, $f2, $f14
    mul.s      $f0, $f0, $f0
    nop
    mul.s      $f2, $f2, $f2
    add.s      $f0, $f0, $f2
    c.ole.s    $f0, $f3
    bc1t       .Lactor_near_found                   /* Found one. */
.Lactor_near_step:
     addiu      $t0, $t0, ACTOR_SIZE
    bne        $t0, $t1, .Lactor_near_next
     nop
    j          func_150A4F5C                        /* Nobody near: free the buffers. */
.Lactor_near_found:
     lui        $s3, (0x800C0000 >> 16)
    addiu      $s3, $s3, BATCH_COUNT_LO
    sll        $s7, $s1, 1
    addu       $s3, $s3, $s7
    lhu        $s3, 0x0($s3)
    addiu      $s3, $s3, -0x1                       /* Batches left after the first. */
    lui        $fp, %hi(D_800C57A0)
    addiu      $fp, $fp, %lo(D_800C57A0)
    addu       $fp, $fp, $s7
    lhu        $fp, 0x0($fp)                        /* Number of vertices. */
    lw         $s5, ACTOR_COL_VTX($s0)
    sll        $a0, $fp, 4                          /* 16 bytes per vertex. */
    bnez       $s5, .Lactor_have_vertices           /* The buffer exists. */
     addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x1
    jal        func_10003C40
     addiu      $a3, $zero, 0x2
    beqz       $v0, func_150A4F5C                   /* No memory. */
     or         $s5, $v0, $zero
    sw         $v0, ACTOR_COL_VTX($s0)
.Lactor_have_vertices:
    mtc1       $s5, $f31                            /* Keep the start of the vertices. */
    lui        $fp, %hi(D_800C5918)
    addiu      $fp, $fp, %lo(D_800C5918)
    addu       $fp, $fp, $s7
    lhu        $fp, 0x0($fp)                        /* Number of triangles. */
    lw         $s6, ACTOR_COL_BOUNDS($s0)
    sll        $a0, $fp, 3                          /* 8 bytes of bounds per triangle. */
    bnez       $s6, .Lactor_have_bounds             /* The buffer exists. */
     addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x1
    jal        func_10003C40
     addiu      $a3, $zero, 0x2
    beqz       $v0, func_150A4F5C                   /* No memory. */
     or         $s6, $v0, $zero
    sw         $v0, ACTOR_COL_BOUNDS($s0)
.Lactor_have_bounds:
    lw         $a3, ACTOR_COL_HEIGHTS($s0)
    sll        $a0, $fp, 2                          /* 4 bytes of heights per triangle. */
    bnez       $a3, .Lactor_next_batch              /* The buffer exists. */
     addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x1
    jal        func_10003C40
     addiu      $a3, $zero, 0x2
    beqz       $v0, func_150A4F5C                   /* No memory. */
     or         $a3, $v0, $zero
    sw         $v0, ACTOR_COL_HEIGHTS($s0)
/* One pass per batch: consecutive vertices moved by one joint matrix. The
 * output of all batches is written end to end.
 */
.Lactor_next_batch:
    lw         $t4, 0x0($s2)                        /* Source vertices. */
    lw         $s4, 0x4($s2)                        /* Their number. */
    lw         $t3, 0x8($s2)                        /* Joint index. */
    lw         $s7, ACTOR_MATRICES($s0)
    sll        $t3, $t3, 6
    addu       $t3, $t3, $s7                        /* The joint's matrix. */
    addiu      $s2, $s2, 0xC
    beqz       $s4, .Lactor_batch_done              /* Empty batch. */
     addiu      $s4, $s4, -0x1
    lwc1       $f0, MTX_00($t3)                     /* Row 0 in $f0-$f2, row 1 in $f3-$f5, */
    lwc1       $f1, MTX_01($t3)
    lwc1       $f2, MTX_02($t3)
    lwc1       $f3, MTX_10($t3)
    lwc1       $f4, MTX_11($t3)
    lwc1       $f5, MTX_12($t3)
    lwc1       $f6, MTX_20($t3)                     /* row 2 in $f6-$f8, translation in $f9-$f11. */
    lwc1       $f7, MTX_21($t3)
    lwc1       $f8, MTX_22($t3)
    lwc1       $f9, MTX_30($t3)
    lwc1       $f10, MTX_31($t3)
    lwc1       $f11, MTX_32($t3)
/* One pass per vertex. Only x, y and z of the destination are written. */
.Lactor_next_vertex:
    lh         $t0, VTX_X($t4)
    lh         $t1, VTX_Y($t4)
    mtc1       $t0, $f12
    mtc1       $t1, $f13
    cvt.s.w    $f12, $f12
    cvt.s.w    $f13, $f13
    lh         $t2, VTX_Z($t4)
    mul.s      $f15, $f0, $f12
    mtc1       $t2, $f14
    mul.s      $f16, $f3, $f13
    cvt.s.w    $f14, $f14
    add.s      $f15, $f15, $f16
    mul.s      $f20, $f6, $f14
    add.s      $f20, $f20, $f9
    mul.s      $f21, $f1, $f12
    add.s      $f17, $f15, $f20                     /* New x. */
    mul.s      $f22, $f4, $f13
    cvt.w.s    $f17, $f17                           /* Rounded in the current FPU mode. */
    mul.s      $f23, $f7, $f14
    add.s      $f21, $f21, $f22
    mul.s      $f15, $f2, $f12
    add.s      $f23, $f23, $f10
    mul.s      $f16, $f5, $f13
    add.s      $f18, $f21, $f23                     /* New y. */
    mul.s      $f20, $f8, $f14
    add.s      $f15, $f15, $f16
    add.s      $f20, $f20, $f11
    cvt.w.s    $f18, $f18
    add.s      $f19, $f15, $f20                     /* New z. */
    mfc1       $t0, $f17
    cvt.w.s    $f19, $f19
    sh         $t0, VTX_X($s5)
    mfc1       $t1, $f18
    mfc1       $t2, $f19
    sh         $t1, VTX_Y($s5)
    addiu      $t4, $t4, VTX_SIZE
    sh         $t2, VTX_Z($s5)
    addiu      $s5, $s5, VTX_SIZE
    bnez       $s4, .Lactor_next_vertex
     addiu      $s4, $s4, -0x1
.Lactor_batch_done:
    bnez       $s3, .Lactor_next_batch
     addiu      $s3, $s3, -0x1
    lui        $t9, %hi(D_800C6070)
    addiu      $t9, $t9, %lo(D_800C6070)
    sll        $s7, $s1, 2
    addu       $t9, $t9, $s7
    lw         $t9, 0x0($t9)                        /* Triangles of the model. */
    lui        $v1, %hi(D_800C5918)
    addiu      $v1, $v1, %lo(D_800C5918)
    sll        $s7, $s1, 1
    addu       $v1, $v1, $s7
    lhu        $v1, 0x0($v1)                        /* Their number. */
    sll        $s7, $v1, 3
    sll        $v1, $v1, 2
    addu       $v1, $v1, $s7
    addu       $v1, $v1, $t9                        /* End of the triangles. */
    mfc1       $s5, $f31                            /* Start of the world vertices. */
/* One pass per triangle; the count is not tested for 0. Least x, y, z in
 * $t5, $a1, $t7 and greatest in $t6, $a2, $t8, started from vertex 0.
 */
.Lactor_next_triangle:
    lw         $t4, TRI_V0($t9)
    lw         $s1, TRI_V1($t9)
    lw         $s2, TRI_V2($t9)
    addu       $t4, $t4, $s5                        /* Vertex offset plus base. */
    lh         $t5, VTX_X($t4)
    lh         $a1, VTX_Y($t4)
    lh         $t7, VTX_Z($t4)
    or         $t6, $t5, $zero
    or         $a2, $a1, $zero
    or         $t8, $t7, $zero
    addu       $s1, $s1, $s5                        /* Vertex 1. */
    lh         $t0, VTX_X($s1)
    lh         $t1, VTX_Y($s1)
    lh         $t2, VTX_Z($s1)
    slt        $at, $t0, $t5
    bnel       $at, $zero, .Lactor_v1_y
     or         $t5, $t0, $zero
    slt        $at, $t6, $t0
    bnel       $at, $zero, .Lactor_v1_y
     or         $t6, $t0, $zero
.Lactor_v1_y:
    slt        $at, $t1, $a1
    bnel       $at, $zero, .Lactor_v1_z
     or         $a1, $t1, $zero
    slt        $at, $a2, $t1
    bnel       $at, $zero, .Lactor_v1_z
     or         $a2, $t1, $zero
.Lactor_v1_z:
    slt        $at, $t2, $t7
    bnel       $at, $zero, .Lactor_v2
     or         $t7, $t2, $zero
    slt        $at, $t8, $t2
    bnel       $at, $zero, .Lactor_v2
     or         $t8, $t2, $zero
.Lactor_v2:
    addu       $s2, $s2, $s5                        /* Vertex 2, in the order x, z, y with the stores between. */
    lh         $t0, VTX_X($s2)
    lh         $t1, VTX_Y($s2)
    lh         $t2, VTX_Z($s2)
    slt        $at, $t0, $t5
    bnel       $at, $zero, .Lactor_v2_z
     or         $t5, $t0, $zero
    slt        $at, $t6, $t0
    bnel       $at, $zero, .Lactor_v2_z
     or         $t6, $t0, $zero
.Lactor_v2_z:
    sh         $t5, BOUNDS_MIN_X($s6)
    slt        $at, $t2, $t7
    bnel       $at, $zero, .Lactor_v2_y
     or         $t7, $t2, $zero
    slt        $at, $t8, $t2
    bnel       $at, $zero, .Lactor_v2_y
     or         $t8, $t2, $zero
.Lactor_v2_y:
    sh         $t6, BOUNDS_MAX_X($s6)
    slt        $at, $t1, $a1
    bnel       $at, $zero, .Lactor_store
     or         $a1, $t1, $zero
    slt        $at, $a2, $t1
    bnel       $at, $zero, .Lactor_store
     or         $a2, $t1, $zero
.Lactor_store:
    sh         $t7, BOUNDS_MIN_Z($s6)
    sh         $t8, BOUNDS_MAX_Z($s6)
    addiu      $t9, $t9, TRI_SIZE
    sh         $a1, 0x0($a3)                        /* Least y. */
    sh         $a2, 0x2($a3)                        /* Greatest y. */
    addiu      $a3, $a3, HEIGHTS_SIZE
    bne        $t9, $v1, .Lactor_next_triangle
     addiu      $s6, $s6, BOUNDS_SIZE
/* Restore and return. Entered from above and from func_150A4F5C. */
.globl func_150A4EF4
func_150A4EF4:
    lw         $s0, ACTF_S0($sp)
    lw         $s1, ACTF_S1($sp)
    lw         $s2, ACTF_S2($sp)
    lw         $s3, ACTF_S3($sp)
    lw         $s4, ACTF_S4($sp)
    lw         $s5, ACTF_S5($sp)
    lw         $s6, ACTF_S6($sp)
    lw         $s7, ACTF_S7($sp)
    lw         $fp, ACTF_FP($sp)
    lw         $gp, ACTF_GP($sp)
    lwc1       $f20, ACTF_F20($sp)
    lwc1       $f21, ACTF_F21($sp)
    lwc1       $f22, ACTF_F22($sp)
    lwc1       $f23, ACTF_F23($sp)
    lwc1       $f24, ACTF_F24($sp)
    lwc1       $f25, ACTF_F25($sp)
    lwc1       $f26, ACTF_F26($sp)
    lwc1       $f27, ACTF_F27($sp)
    lwc1       $f28, ACTF_F28($sp)
    lwc1       $f29, ACTF_F29($sp)
    lwc1       $f30, ACTF_F30($sp)
    lwc1       $f31, ACTF_F31($sp)
    lw         $ra, ACTF_RA($sp)
    addiu      $sp, $sp, ACTF_SIZE
    jr         $ra
     nop
/* Free the actor's three buffers, clear their fields and leave. Entered by
 * every test above that fails; $s0 = the actor.
 */
.globl func_150A4F5C
func_150A4F5C:
    lw         $s7, ACTOR_COL_VTX($s0)
    beqz       $s7, .Lactor_free_bounds
     sw         $zero, ACTOR_COL_VTX($s0)
    jal        func_10004074
     or         $a0, $s7, $zero
.Lactor_free_bounds:
    lw         $s7, ACTOR_COL_BOUNDS($s0)
    beqz       $s7, .Lactor_free_heights
     sw         $zero, ACTOR_COL_BOUNDS($s0)
    jal        func_10004074
     or         $a0, $s7, $zero
.Lactor_free_heights:
    lw         $s7, ACTOR_COL_HEIGHTS($s0)
    beqz       $s7, .Lactor_free_done
     sw         $zero, ACTOR_COL_HEIGHTS($s0)
    jal        func_10004074
     or         $a0, $s7, $zero
.Lactor_free_done:
    j          func_150A4EF4
     nop
.size func_150A4B04, . - func_150A4B04

/* func_150A4FA0: find the triangles of actors' models that lie over or under
 * a point. Called from C as s32 func_150A4FA0(s32 x, s32 z).
 *   Inputs:   $a0 = x, $a1 = z; D_800D35DC = index plus 1 of an actor to leave
 *             out, 0 for none. Reads $s0-$s7, $fp, $gp only to park them.
 *   Outputs:  $v0 = number of results in D_800D3300, at most 39; each result's
 *             id is the index of the actor.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra (through $f0-$f9 and $f15); $a0, $a1.
 *   Clobbers: $at, $v1, $a2, $a3, $t0-$t9, $f0-$f16, HI, LO; $sp is not used.
 *   Returns:  jr $ra after its own restore. The triangle test returns to
 *             D_150A5070.
 * Uses the buffers that func_150A4B04 made; an actor without them is skipped.
 */
.type func_150A4FA0, @function
.globl func_150A4FA0
func_150A4FA0:
    mtc1       $s0, $f0                             /* Park the callee-saved registers. */
    mtc1       $s1, $f1
    mtc1       $s2, $f2
    mtc1       $s3, $f3
    mtc1       $s4, $f4
    mtc1       $s5, $f5
    mtc1       $s6, $f6
    mtc1       $s7, $f7
    mtc1       $fp, $f8
    mtc1       $gp, $f9
    mtc1       $ra, $f15                            /* The caller's return address. */
    lui        $ra, %hi(D_150A5070)
    addiu      $ra, $ra, %lo(D_150A5070)            /* The triangle test returns to the triangle loop below. */
    lui        $t2, %hi(D_800D3300)
    addiu      $t2, $t2, %lo(D_800D3300)            /* First result record. */
    lui        $a2, %hi(D_800CC2D0)
    addiu      $a2, $a2, %lo(D_800CC2D0)
    addiu      $a3, $a2, ACTOR_SCAN_BYTES           /* End of the scan. */
    or         $v0, $zero, $zero
    addiu      $gp, $zero, -0x1                     /* Actor index, raised at the top of the loop. */
    lui        $t9, %hi(D_800D35DC)
    lbu        $t9, %lo(D_800D35DC)($t9)
    addiu      $t9, $t9, -0x1                       /* Index to leave out, -1 for none. */
    mtc1       $t9, $f16                            /* Kept as an integer word; the test does not use $f16. */
/* One pass per actor. $gp = its index; $a2 is moved on in the second delay
 * slot, so the fields are read one actor size back.
 */
.Lactors_next:
    addiu      $gp, $gp, 0x1
    beq        $a3, $a2, .Lactors_done              /* All actors done. */
     mfc1       $t9, $f16
    beq        $gp, $t9, .Lactors_next              /* The actor to leave out. */
     addiu      $a2, $a2, ACTOR_SIZE
    lw         $t9, ACTOR_STATE-ACTOR_SIZE($a2)
    beqz       $t9, .Lactors_next                   /* Unused. */
     nop
    lw         $t9, ACTOR_FLAGS-ACTOR_SIZE($a2)
    lw         $t0, ACTOR_COL_VTX-ACTOR_SIZE($a2)   /* World vertices: the base for the vertex offsets. */
    andi       $t9, $t9, ACTOR_FLAG_SOLID
    beqz       $t9, .Lactors_next
     lw         $t4, ACTOR_COL_BOUNDS-ACTOR_SIZE($a2)/* Triangle bounds. */
    lbu        $t8, ACTOR_MODEL-ACTOR_SIZE($a2)
    beqz       $t0, .Lactors_next                   /* No vertices made. */
     lui        $t9, %hi(D_800C5918)
    addiu      $t9, $t9, %lo(D_800C5918)
    sll        $t1, $t8, 1
    addu       $t1, $t1, $t9
    lhu        $t1, 0x0($t1)                        /* Number of triangles of the model. */
    lui        $t3, %hi(D_800C6070)
    addiu      $t3, $t3, %lo(D_800C6070)
    sll        $t9, $t8, 2
    addu       $t3, $t3, $t9
    lw         $t3, 0x0($t3)                        /* Triangles of the model. */
    or         $t8, $zero, $zero
    beqz       $t4, .Lactors_next                   /* No bounds made. */
     nop
/* The triangle test returns here. $t8 = next triangle, $t1 = their number. */
.globl D_150A5070
D_150A5070:
    beq        $t8, $t1, .Lactors_next              /* All tested: next actor. */
     nop
    j          func_150A3BAC                        /* Test triangle $t8. */
     or         $s0, $t8, $zero
/* Restore and return, as func_150A3F5C does. */
.Lactors_done:
    mfc1       $s0, $f0
    mfc1       $s1, $f1
    mfc1       $s2, $f2
    mfc1       $s3, $f3
    mfc1       $s4, $f4
    mfc1       $s5, $f5
    mfc1       $s6, $f6
    mfc1       $s7, $f7
    mfc1       $fp, $f8
    mfc1       $gp, $f9
    mfc1       $ra, $f15                            /* The caller's return address. */
    jr         $ra
     nop
.size func_150A4FA0, . - func_150A4FA0

/* Original alignment. */
    nop
    nop
    nop

/* The unit's .rodata, 0x8009F680-0x8009F684 and padding to 0x8009F690. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F680
D_8009F680:
    .float 0.017453292                          /* pi/180, degrees to radians; func_150A44F0 loads it at 0x150A45A4. */
.balign 16
