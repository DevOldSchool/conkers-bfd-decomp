/* US game: collision of a moving actor with triangles, and the search for a
 * ledge to catch. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * Three routines, ROM-relative 0xAB1F0:0xAC9C0:
 *
 *   func_150AB1F0  move the actor out of the triangles its box touches
 *   func_150AC3E4  look for an upward-facing triangle edge near a falling actor
 *   func_150AC9B0  finish step of func_150AC3E4: leave without moving the actor
 *
 * The first two are called from C in func_15044380 (game_71820.c), once per
 * triangle set: func_150AB1F0 for sets 3 to 0, and func_150AC3E4 for sets 0 to
 * 2, and only when that C routine's last argument is not 0. Sets whose switch
 * byte (from D_80089120 on) is not 1 are left out, and so are sets for which
 * D_800DBE62 is 0. func_1510F800 has then selected the set: it stores the
 * set's number in D_800DBE50 and its tables in D_800DBE3C-D_800DBE4C.
 *
 * Both share one body, the code of func_150AB1F0 from func_150AB228 on. Each
 * first stores four addresses in the frame, and the body jumps through them:
 *
 *   slot           func_150AB1F0   func_150AC3E4   when
 *   HOOK_SETUP     D_150AB4A8      D_150AB40C      choose the size of the box
 *   HOOK_START     func_150AB644   D_150AB60C      before the first triangle
 *   HOOK_TRIANGLE  D_150AB988      D_150AC480      a triangle passed the coarse tests
 *   HOOK_FINISH    D_150AC2AC      func_150AC9B0   no triangles left
 *
 * A triangle step ends by going back to func_150AB6F0, the next triangle.
 *
 * Registers of the shared body:
 *   $s0       current node of the area tree, later the node to go on with
 *             (0 = none)
 *   $s1       number of placed objects to test (set 2), otherwise 0
 *   $s2, $s3  lowest and highest x of the search area, integers
 *   $s4, $s5  lowest and highest z
 *   $s6       index of the current triangle
 *   $s7       next byte of the current node's triangle list
 *   $fp       current y of the actor, integer
 *   $gp       number of entries in the list of triangles already met
 *
 * Box space: the triangle is tested in a frame whose origin is the centre of
 * the box and that is turned about y so that the direction of the move is
 * -z. With s = FRAME_SIN and c = FRAME_COS (which holds MINUS the z part of
 * the direction):
 *   to box space:    x' = x*c + z*s     z' = z*c - x*s
 *   back to world:   x  = x'*c - z'*s   z  = z'*c + x'*s
 *
 * Data (names kept from the reference; meanings read from this code and from C):
 *   D_800DBE3C  triangles, three words each: address of a vertex, or its
 *               offset when the vertices belong to an object or actor
 *   D_800DBE40  per triangle four halfwords: lowest x, lowest z, highest x,
 *               highest z
 *   D_800DBE44  per triangle two halfwords: lowest y, highest y
 *   D_800DBE48  root of the area tree
 *   D_800DBE50  number of the selected set; 2 = placed objects, 3 = actors
 *   D_800DBE5C  surface flags, one word per triangle; may be null
 *   D_800DBEF4  placed objects, 0xA0 bytes each
 *   D_800DBEF8  per placed object the address of its vertices
 *   D_800DBF94  per placed object one bit per actor that touched it
 *   D_800D37E0  halfwords: the placed objects found by func_150A64C8
 *   D_800CC2D0  actors, 0x32C bytes each
 *   D_800C6070, D_800C5918  per model: triangles, and how many
 *   D_800CBDD8, D_800CBDDC  height of the box and height of its centre above
 *               the actor's position (set by func_15044660)
 *   D_800CC22C, D_800CC230, D_800CC234  half the box size in x, y, z (set by
 *               func_150492CC)
 *   D_800CC210-D_800CC21C  plane of the triangle func_150AAA20 tested last,
 *               certain only when that triangle touched the box: normal n (not
 *               unit length), then d; n.p = d on the plane
 *   D_800CBDD2, D_800CBDD3, D_800CBDD4  byte switches set by the C callers;
 *               see where D_150AB988 reads them
 *   D_800CBDA0  one halfword per actor, written by func_150AC3E4
 *   D_800CBDFC, D_800CBD90  x and z the actor would hang at
 *   D_800CBDF4, D_800CBD94  height and angle of an edge ahead of the actor
 *   D_800CBDF8, D_800CBD98  height and angle of an edge behind the actor
 *               Both angles are in degrees, relative to the way the actor
 *               faces: C uses yaw + D_800CBD94 - 90 and yaw + D_800CBD98 + 90.
 *   D_8009F6F0  pi/180, then 0.9, 90000, 441 and 180/pi
 *
 * Odd-numbered FPRs hold single floats of their own. Several values live in
 * registers across the private calls, and one hook address (D_150AB988) is
 * the delay slot of the jump just before it. Keep every delay slot, the nops
 * after mtc1, mfc1, mflo and mul.s, and the trapping add and sub as in the
 * original.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* The frame. Both entry routines allocate it. */
.equ FRAME_SIZE,            0x268
.equ FRAME_SURFACE_MASK,    0x028           /* surface flags a triangle must have, 0 = any */
.equ FRAME_COS,             0x02C           /* minus the z part of the direction */
.equ FRAME_SIN,             0x030           /* x part of the direction */
.equ FRAME_POS_X,           0x034           /* current position; the first routine corrects it */
.equ FRAME_POS_Y,           0x038
.equ FRAME_POS_Z,           0x03C
.equ FRAME_PREV_X,          0x040           /* position before the move */
.equ FRAME_PREV_Y,          0x044
.equ FRAME_PREV_Z,          0x048
.equ FRAME_KEEP_RISE,       0x04C           /* starts as y velocity; 0 = stop the vertical speed at the end */
.equ FRAME_RISE,            0x050           /* starts as y velocity; current y minus previous y once a triangle has moved the actor */
.equ FRAME_BOX_Y,           0x054           /* height of the box centre above the position */
.equ FRAME_HALF_X,          0x058           /* half the box size */
.equ FRAME_HALF_Y,          0x05C
.equ FRAME_HALF_Z,          0x060
.equ FRAME_LAST_TRI,        0x064           /* triangle the next list byte counts from */
.equ FRAME_SEEN_COUNT,      0x068           /* $gp between two nodes */
.equ FRAME_SEEN,            0x06C           /* halfwords: triangles already met */
.equ SEEN_MAX,              100
.equ FRAME_MID_X,           0x134           /* middle of the move */
.equ FRAME_MID_Y,           0x138           /* func_150AC3E4 keeps the box centre's y here */
.equ FRAME_MID_Z,           0x13C
.equ FRAME_ACTOR,           0x140           /* the moving actor */
.equ FRAME_OTHER_NUMBER,    0x144           /* set 3: index + 1 of the actor being tested */
.equ FRAME_OBJECT,          0x148           /* set 2: index of the placed object; set 3: the other actor; else 0 */
.equ FRAME_OBJECT_FIRST,    0x14C           /* set 2: first triangle of the object; set 3: end of the actors */
.equ FRAME_VERTICES,        0x150           /* added to the vertex words of a triangle */
.equ FRAME_OBJECT_POS,      0x154           /* set 2: position in D_800D37E0; set 3: number of triangles */
.equ FRAME_WIDTH,           0x158           /* halfword from func_1507C3E0, then a word */
.equ FRAME_DEPTH,           0x15C           /* halfword from func_1507C3E0, then a word */
.equ FRAME_RADIUS,          0x160           /* the depth as a float: distance to keep from a triangle */
.equ FRAME_RESULT,          0x164           /* return value: 1 when a triangle pushed the actor */
.equ FRAME_MARK_OBJECTS,    0x168           /* fifth argument */
.equ FRAME_SURFACE_BIT,     0x16C           /* the triangle's SURFACE_SOLID bit */
.equ FRAME_SAVED_S0,        0x170           /* $s0-$s7 at 0x170-0x18C */
.equ FRAME_SAVED_FP,        0x190
.equ FRAME_SAVED_GP,        0x194
.equ FRAME_SAVED_F20,       0x198           /* $f20-$f31 at 0x198-0x1C4 */
.equ FRAME_ARG_Z,           0x1C8           /* third argument, as FRAME_PREV_Z */
.equ FRAME_HEIGHT,          0x1CC           /* halfword from func_1507C3E0; then func_150A64C8's third output */
.equ HOOK_SETUP,            0x1D0
.equ HOOK_START,            0x1D4
.equ HOOK_TRIANGLE,         0x1D8
.equ HOOK_FINISH,           0x1DC
.equ FRAME_LEDGE_ABOVE,     0x1E0           /* 64.0: least height of a ledge above the current position */
.equ FRAME_LEDGE_LIMIT,     0x1E4           /* 65.0: its height above the previous position must be less */
.equ FRAME_FOOT_X,          0x1E8           /* point of the edge's line nearest the box axis */
.equ FRAME_FOOT_Z,          0x1EC
.equ FRAME_SLOPE,           0x1F0           /* the edge as z' = slope*x' + intercept */
.equ FRAME_INTERCEPT,       0x1F4
.equ FRAME_END_A,           0x1F8           /* x' of the two ends of the edge */
.equ FRAME_END_B,           0x200
.equ FRAME_BEST,            0x208           /* squared distance of the nearest edge so far */
.equ FRAME_VERTEX0,         0x20C           /* the triangle in box space, three floats per vertex */
.equ FRAME_VERTEX1,         0x218
.equ FRAME_VERTEX2,         0x224
.equ FRAME_CROSS,           0x230           /* three cross products, three floats each */
.equ FRAME_NEAR,            0x254           /* distance to the nearest point of the outline ... */
.equ FRAME_NEAR_X,          0x258           /* ... and that point */
.equ FRAME_NEAR_Y,          0x25C
.equ FRAME_NEAR_Z,          0x260
.equ FRAME_SAVED_RA,        0x264
.equ ARG_MARK_OBJECTS,      0x278           /* fifth argument, in the caller's frame */

/* An actor (struct127). */
.equ ACTOR_SIZE,            0x32C
.equ ACTOR_MODEL,           0x4             /* byte: model index */
.equ ACTOR_X,               0x14
.equ ACTOR_Y,               0x18
.equ ACTOR_Z,               0x1C
.equ ACTOR_Y_VELOCITY,      0x20
.equ ACTOR_HEIGHT_ABOVE,    0x28            /* heightAboveGround */
.equ ACTOR_YAW,             0x40            /* degrees */
.equ ACTOR_FLAGS,           0xF8
.equ ACTOR_VERTICES,        0x264           /* vertices of its triangles, or 0 */
.equ ACTOR_BOUNDS_XZ,       0x268           /* as D_800DBE40, for its own triangles */
.equ ACTOR_BOUNDS_Y,        0x26C           /* as D_800DBE44 */
.equ ACTOR_TOUCHED,         0x275           /* byte: index + 1 of the last actor touched */

/* A placed object. */
.equ OBJECT_SIZE,           0xA0
.equ OBJECT_MATERIAL,       0x40            /* surface flags for the whole object */
.equ OBJECT_FLAGS,          0x4F            /* byte */
.equ OBJECT_TRI_COUNT,      0x56            /* halfword */
.equ OBJECT_FIRST_TRI,      0x58            /* halfword */

/* A node of the area tree; offsets are from the node itself. */
.equ NODE_NEXT,             0x4             /* node to go on with, 0 = none */
.equ NODE_HALF_SIZE,        0x6             /* half the side of its square */
.equ NODE_X,                0x8
.equ NODE_Z,                0xA
.equ NODE_CHILD,            0xC             /* first child, 0 for a leaf */
.equ NODE_TRIANGLES,        0xE             /* triangle list of a leaf */

.equ SURFACE_SOLID,         0x1000000       /* surface flag: block the actor whatever the slope */
.equ SURFACE_LEDGE,         0xE000000       /* surface flags that func_150AC3E4 requires */




























/* func_150AB1F0: move the actor out of the triangles its box touches.
 *   Called from C as s32 func_150AB1F0(f32 x, f32 y, f32 z, actor, s32 mark).
 *   Inputs:   $f12, $f14, $a2 (float bits) = position before the move;
 *             $a3 = actor, whose own position is the one after the move;
 *             0x10($sp) = nonzero to mark the placed objects it touches.
 *   Outputs:  $v0 = 1 when a triangle pushed the actor, else 0.
 *             The finish step D_150AC2AC writes the actor's position, and
 *             clears its y velocity when it met a ceiling. 0 does not mean
 *             the position is unchanged: a move over 60 may have been cut to
 *             60. The two early exits of set 2 (no objects, no vertices)
 *             write nothing to the actor.
 *             ACTOR_TOUCHED (touchedIndexPlusOne in C) of the actor may be
 *             written, see .Lnote_actor. When asked for, touched placed
 *             objects get flag 0x80 and the actor's bit in D_800DBF94.
 *             Set 3 leaves D_800DBE3C pointing at the triangles of the last
 *             actor model it selected.
 *   Keeps:    $s0-$s7, $gp, $fp, $ra, $f20-$f31 (saved in the frame).
 *   Clobbers: the other registers.
 */
.type func_150AB1F0, @function
.globl func_150AB1F0
func_150AB1F0:
    addiu      $sp, $sp, -FRAME_SIZE
    lui        $t1, %hi(D_150AB4A8)                 /* The four steps of this routine. */
    addiu      $t1, $t1, %lo(D_150AB4A8)
    sw         $t1, HOOK_SETUP($sp)
    lui        $t1, %hi(func_150AB644)
    addiu      $t1, $t1, %lo(func_150AB644)
    sw         $t1, HOOK_START($sp)
    lui        $t1, %hi(D_150AB988)
    addiu      $t1, $t1, %lo(D_150AB988)
    sw         $t1, HOOK_TRIANGLE($sp)
    lui        $t1, %hi(D_150AC2AC)
    addiu      $t1, $t1, %lo(D_150AC2AC)
    sw         $t1, HOOK_FINISH($sp)
    sw         $zero, FRAME_SURFACE_MASK($sp)       /* Any surface will do. */
/* func_150AB228: the shared body. func_150AC3E4 jumps here with the frame
 * allocated and its own hooks and surface mask stored. $f12, $f14, $a2, $a3 are
 * still the arguments.
 */
.globl func_150AB228
func_150AB228:
    sw         $a3, FRAME_ACTOR($sp)
    sw         $s0, FRAME_SAVED_S0($sp)
    sw         $s1, FRAME_SAVED_S0+0x4($sp)
    sw         $s2, FRAME_SAVED_S0+0x8($sp)
    sw         $s3, FRAME_SAVED_S0+0xC($sp)
    sw         $s4, FRAME_SAVED_S0+0x10($sp)
    sw         $s5, FRAME_SAVED_S0+0x14($sp)
    sw         $s6, FRAME_SAVED_S0+0x18($sp)
    sw         $s7, FRAME_SAVED_S0+0x1C($sp)
    sw         $fp, FRAME_SAVED_FP($sp)
    sw         $gp, FRAME_SAVED_GP($sp)
    swc1       $f20, FRAME_SAVED_F20($sp)           /* Odd and even FPRs are saved singly. */
    swc1       $f21, FRAME_SAVED_F20+0x4($sp)
    swc1       $f22, FRAME_SAVED_F20+0x8($sp)
    swc1       $f23, FRAME_SAVED_F20+0xC($sp)
    swc1       $f24, FRAME_SAVED_F20+0x10($sp)
    swc1       $f25, FRAME_SAVED_F20+0x14($sp)
    swc1       $f26, FRAME_SAVED_F20+0x18($sp)
    swc1       $f27, FRAME_SAVED_F20+0x1C($sp)
    swc1       $f28, FRAME_SAVED_F20+0x20($sp)
    swc1       $f29, FRAME_SAVED_F20+0x24($sp)
    swc1       $f30, FRAME_SAVED_F20+0x28($sp)
    swc1       $f31, FRAME_SAVED_F20+0x2C($sp)
    sw         $ra, FRAME_SAVED_RA($sp)
    sw         $zero, FRAME_VERTICES($sp)           /* Vertex words are full addresses unless this is set. */
    sw         $zero, FRAME_RESULT($sp)
    sw         $a2, FRAME_ARG_Z($sp)
    lw         $t0, ARG_MARK_OBJECTS($sp)           /* Fifth argument. */
    sw         $t0, FRAME_MARK_OBJECTS($sp)
    sw         $zero, FRAME_OBJECT($sp)             /* Neither a placed object nor an actor yet. */
    swc1       $f12, FRAME_PREV_X($sp)
    swc1       $f14, FRAME_PREV_Y($sp)
    sw         $a2, FRAME_PREV_Z($sp)
    lw         $a0, FRAME_ACTOR($sp)
    addiu      $a1, $sp, FRAME_HEIGHT               /* Outputs: height, width, depth of the actor (halfwords). */
    addiu      $a2, $sp, FRAME_WIDTH
    addiu      $a3, $sp, FRAME_DEPTH
    jal        func_1507C3E0
     nop
    addiu      $s1, $zero, 0x0                      /* No placed objects. */
    lui        $t0, %hi(D_800DBE50)
    lw         $t0, %lo(D_800DBE50)($t0)
    lw         $a2, FRAME_ARG_Z($sp)
    addiu      $at, $zero, 0x2                      /* Set 2: the triangles of placed objects. */
    bne        $t0, $at, .Lset_not_objects
     nop
/* Set 2: list the placed objects near the previous position. */
    mtc1       $a2, $f1
    nop
    cvt.w.s    $f0, $f12                            /* $f12 and $f14 are used after the call of func_1507C3E0 without a reload. */
    cvt.w.s    $f1, $f1
    mfc1       $a0, $f0                             /* x and z as integers. */
    nop
    mfc1       $a1, $f1
    nop
    addiu      $a2, $sp, FRAME_HEIGHT               /* The slot of the height is reused as an output of the call. */
    cvt.w.s    $f0, $f14
    mfc1       $a3, $f0
    nop
    lh         $t0, FRAME_HEIGHT($sp)               /* Highest y: previous y plus the actor's height. */
    add        $a3, $a3, $t0
    jal        func_150A64C8
     nop
    beqz       $v0, func_150AC2D8                   /* No objects: leave with result 0. */
     nop
    or         $s1, $v0, $zero                      /* Number of objects in D_800D37E0. */
    or         $a0, $s1, $zero
    lui        $a1, %hi(D_800D37E0)
    addiu      $a1, $a1, %lo(D_800D37E0)
    addiu      $a2, $zero, 0x0
    jal        func_150A44F0                        /* Make the listed objects' world vertices and triangle bounds. */
     nop
/* Start with the first object of the list. */
    lui        $t0, %hi(D_800D37E0)
    lhu        $t0, %lo(D_800D37E0)($t0)
    sw         $t0, FRAME_OBJECT($sp)
    lui        $t1, %hi(D_800DBEF4)
    lw         $t1, %lo(D_800DBEF4)($t1)
    addiu      $t2, $zero, OBJECT_SIZE
    mult       $t2, $t0
    mflo       $t2
    nop
    nop
    addu       $t2, $t2, $t1
    lhu        $t2, OBJECT_FIRST_TRI($t2)           /* Its first triangle. */
    sw         $t2, FRAME_OBJECT_FIRST($sp)
    sll        $t3, $t0, 2
    lui        $t1, %hi(D_800DBEF8)
    lw         $t1, %lo(D_800DBEF8)($t1)
    addu       $t1, $t1, $t3
    lw         $t3, 0x0($t1)                        /* Its vertices. */
    sw         $t3, FRAME_VERTICES($sp)
    bnez       $t3, .Lobjects_ready
     nop
    addiu      $v0, $zero, 0x0                      /* No vertices: leave. func_150AC2D8 loads $v0 again. */
    j          func_150AC2D8
     nop
.Lobjects_ready:
    sw         $zero, FRAME_OBJECT_POS($sp)         /* First entry of the list. */
    lw         $a2, FRAME_ARG_Z($sp)
    lw         $a3, FRAME_ACTOR($sp)
    j          func_150AB3E8
     nop
.Lset_not_objects:
    addiu      $at, $zero, 0x3                      /* Set 3: the triangles of the actors. */
    bne        $t0, $at, func_150AB3E8
     nop
/* Set 3: put the search one actor before the first, with no triangles left,
 * so that func_150AB6F0 begins by looking for an actor.
 */
    lui        $t0, %hi(D_800CC2D0)
    addiu      $t0, $t0, %lo(D_800CC2D0)
    addiu      $t1, $t0, 0x4F4C                     /* End of the actors: 25 records on. */
    sw         $t1, FRAME_OBJECT_FIRST($sp)
    addiu      $t0, $t0, -ACTOR_SIZE
    sw         $t0, FRAME_OBJECT($sp)
    addiu      $s6, $zero, -0x1                     /* Raised to 0, the number of triangles, at once. */
    sw         $zero, FRAME_OBJECT_POS($sp)
    sw         $zero, FRAME_OTHER_NUMBER($sp)
/* func_150AB3E8: all sets meet here. Hands HOOK_SETUP the actor's depth in $t0
 * and as a float in $f0, and its width in $t2.
 */
.globl func_150AB3E8
func_150AB3E8:
    lh         $t0, FRAME_DEPTH($sp)
    mtc1       $t0, $f0
    nop
    cvt.s.w    $f0, $f0
    lh         $t2, FRAME_WIDTH($sp)
    lw         $t1, HOOK_SETUP($sp)
    sw         $zero, FRAME_SURFACE_BIT($sp)        /* No surface bit yet; set 3 never writes it. */
    jr         $t1                                  /* D_150AB4A8 or D_150AB40C. */
     nop
/* D_150AB40C: HOOK_SETUP of func_150AC3E4. The box is a little larger than the
 * actor and does not grow with the length of the move.
 */
.globl D_150AB40C
D_150AB40C:
    lw         $t1, FRAME_ACTOR($sp)
    lw         $t1, ACTOR_HEIGHT_ABOVE($t1)         /* Not used: $t1 is loaded again before it is read. */
    lui        $at, (0x42800000 >> 16)              /* 64.0 */
    mtc1       $at, $f1
    nop
    lui        $at, (0x42820000 >> 16)              /* 65.0 */
    mtc1       $at, $f2
    nop
    mtc1       $zero, $f3
    nop
    addiu      $t0, $t0, 0xA                        /* 10 more on each side in x and z; not in y. */
    addiu      $t2, $t2, 0xA
    sw         $t0, FRAME_DEPTH($sp)
    sw         $t2, FRAME_WIDTH($sp)
    swc1       $f1, FRAME_LEDGE_ABOVE($sp)
    swc1       $f2, FRAME_LEDGE_LIMIT($sp)
    lui        $at, %hi(D_800CBDDC)                 /* Height of the box centre. */
    lwc1       $f0, %lo(D_800CBDDC)($at)
    swc1       $f0, FRAME_BOX_Y($sp)
    lui        $at, (0x40000000 >> 16)              /* 2.0 */
    mtc1       $at, $f2
    nop
    lwc1       $f12, FRAME_DEPTH($sp)
    cvt.s.w    $f12, $f12
    mul.s      $f12, $f12, $f2
    nop
    mfc1       $a2, $f12                            /* Size in z: twice the depth. */
    nop
    lwc1       $f12, FRAME_WIDTH($sp)
    cvt.s.w    $f12, $f12
    mul.s      $f12, $f12, $f2                      /* Size in x: twice the width. */
    nop
    lui        $at, %hi(D_800CBDD8)
    lwc1       $f14, %lo(D_800CBDD8)($at)           /* Size in y; the 0.0 added changes nothing. */
    add.s      $f14, $f14, $f3
    jal        func_150492CC
     nop
    j          func_150AB540
     nop
/* D_150AB4A8: HOOK_SETUP of func_150AB1F0. The box is lengthened by the
 * horizontal length of the move, so that it covers the whole way.
 */
.globl D_150AB4A8
D_150AB4A8:
    mov.s      $f1, $f0
    swc1       $f1, FRAME_RADIUS($sp)               /* Distance to keep from a triangle: the depth. */
    sw         $t0, FRAME_DEPTH($sp)
    sw         $t2, FRAME_WIDTH($sp)
    lui        $at, %hi(D_800CBDDC)
    lwc1       $f0, %lo(D_800CBDDC)($at)
    swc1       $f0, FRAME_BOX_Y($sp)
    lui        $at, (0x40000000 >> 16)              /* 2.0 */
    mtc1       $at, $f2
    nop
    lwc1       $f12, FRAME_DEPTH($sp)
    cvt.s.w    $f12, $f12
    mul.s      $f12, $f12, $f2
    nop
    lwc1       $f0, FRAME_PREV_X($sp)
    lwc1       $f1, FRAME_PREV_Z($sp)
    lw         $t0, FRAME_ACTOR($sp)
    lwc1       $f4, ACTOR_X($t0)
    lwc1       $f3, ACTOR_Z($t0)
    sub.s      $f0, $f0, $f4                        /* Previous minus current x. */
    mul.s      $f0, $f0, $f0
    nop
    sub.s      $f1, $f1, $f3                        /* Previous minus current z. */
    mul.s      $f1, $f1, $f1
    nop
    add.s      $f0, $f0, $f1
    sqrt.s     $f0, $f0
    add.s      $f12, $f12, $f0                      /* Size in z: twice the depth plus the way moved. */
    mfc1       $a2, $f12
    nop
    lwc1       $f12, FRAME_WIDTH($sp)
    cvt.s.w    $f12, $f12
    mul.s      $f12, $f12, $f2                      /* Size in x: twice the width. */
    nop
    lui        $at, %hi(D_800CBDD8)
    lwc1       $f14, %lo(D_800CBDD8)($at)
    jal        func_150492CC                        /* Stores the box size and its halves. */
     nop
/* func_150AB540: both setups go on here. Empties the list of triangles already
 * met and works out the direction and the search area.
 */
.globl func_150AB540
func_150AB540:
    lw         $a2, FRAME_ARG_Z($sp)
    lw         $a3, FRAME_ACTOR($sp)
    addiu      $t0, $zero, -0x1
    addiu      $t1, $sp, FRAME_SEEN
    addiu      $t2, $t1, (2 * SEEN_MAX)
.Lclear_seen:
    sh         $t0, 0x0($t1)                        /* One pass sets one entry to -1. */
    addiu      $t1, $t1, 0x2
    bne        $t1, $t2, .Lclear_seen
     nop
    sw         $zero, FRAME_SEEN_COUNT($sp)
    lwc1       $f12, FRAME_PREV_X($sp)
    lwc1       $f14, FRAME_PREV_Y($sp)
    lw         $a2, FRAME_PREV_Z($sp)
    sw         $zero, FRAME_SIN($sp)                /* Direction when the actor did not move sideways: +z. */
    lui        $at, (0xBF800000 >> 16)              /* -1.0 */
    mtc1       $at, $f0
    nop
    swc1       $f0, FRAME_COS($sp)
    mov.s      $f29, $f12                           /* $f29-$f31 = previous position for func_150AC1C4. */
    mov.s      $f30, $f14
    mtc1       $a2, $f31
    nop
    lwc1       $f6, ACTOR_X($a3)                    /* $f6-$f8 = current position. */
    lwc1       $f7, ACTOR_Y($a3)
    lwc1       $f8, ACTOR_Z($a3)
    swc1       $f6, FRAME_POS_X($sp)
    swc1       $f7, FRAME_POS_Y($sp)
    swc1       $f8, FRAME_POS_Z($sp)
    lui        $t0, %hi(D_150AB5C8)                 /* func_150AC1C4 returns through $t0. */
    addiu      $t0, $t0, %lo(D_150AB5C8)
    mtc1       $zero, $f18
    nop
    jal        func_150AC1C4
     nop
/* D_150AB5C8: func_150AC1C4 comes back here. */
.globl D_150AB5C8
D_150AB5C8:
    lw         $t0, ACTOR_Y_VELOCITY($a3)           /* Bits of the y velocity. */
    sw         $t0, FRAME_KEEP_RISE($sp)
    sw         $t0, FRAME_RISE($sp)
    lui        $t0, %hi(D_800CC22C)                 /* Half the size of the box. */
    lw         $t0, %lo(D_800CC22C)($t0)
    lui        $t1, %hi(D_800CC230)
    lw         $t1, %lo(D_800CC230)($t1)
    lui        $t2, %hi(D_800CC234)
    lw         $t2, %lo(D_800CC234)($t2)
    sw         $t0, FRAME_HALF_X($sp)
    sw         $t1, FRAME_HALF_Y($sp)
    sw         $t2, FRAME_HALF_Z($sp)
    lui        $s0, %hi(D_800DBE48)
    lw         $s0, %lo(D_800DBE48)($s0)            /* Root of the area tree. */
    lw         $t1, HOOK_START($sp)                 /* func_150AB644 or D_150AB60C. */
    jr         $t1
     nop
/* D_150AB60C: HOOK_START of func_150AC3E4. Uses the way the actor faces in place
 * of the way it moved: FRAME_SIN = sin(yaw), FRAME_COS = -cos(yaw).
 */
.globl D_150AB60C
D_150AB60C:
    lwc1       $f20, ACTOR_YAW($a3)
    lui        $at, %hi(D_8009F6F0)                 /* pi/180: degrees to radians. */
    lwc1       $f21, %lo(D_8009F6F0)($at)
    mul.s      $f20, $f20, $f21
    nop
    mov.s      $f12, $f20
    jal        func_15047D60                        /* Sine. */
     nop
    swc1       $f0, FRAME_SIN($sp)
    mov.s      $f12, $f20
    jal        func_15047C00                        /* Cosine. */
     nop
    neg.s      $f0, $f0
    swc1       $f0, FRAME_COS($sp)
/* func_150AB644: test one node of the area tree, at $s0. */
.globl func_150AB644
func_150AB644:
    bnez       $s1, .Lnode_test
     lw         $t0, FRAME_OBJECT($sp)
    bnez       $t0, func_150AB6F0                   /* Actors (set 3) have no tree: straight to their triangles. */
     nop
.Lnode_test:
    lh         $t0, NODE_X($s0)
    lh         $t1, NODE_Z($s0)
    lhu        $t2, NODE_HALF_SIZE($s0)
    subu       $t3, $t0, $t2
    slt        $at, $s3, $t3                        /* Is the search area outside the node's square? */
    bnez       $at, .Lnode_next
     addu       $t3, $t0, $t2
    slt        $at, $t3, $s2
    bnez       $at, .Lnode_next
     subu       $t3, $t1, $t2
    slt        $at, $s5, $t3
    bnez       $at, .Lnode_next
     addu       $t3, $t1, $t2
    slt        $at, $t3, $s4
    bnez       $at, .Lnode_next
     nop
    j          func_150AB6B0
     nop
.Lnode_next:
    lh         $t0, NODE_NEXT($s0)
    bnez       $t0, func_150AB644                   /* Outside: go on with the next node, if there is one. */
     addu       $s0, $s0, $t0
    j          func_150AC2A0
     nop
/* func_150AB6B0: the search area meets the node. */
.globl func_150AB6B0
func_150AB6B0:
    lh         $t0, NODE_CHILD($s0)
    bnez       $t0, func_150AB644                   /* Not a leaf: test its first child. */
     add        $s0, $s0, $t0
    addiu      $s7, $s0, NODE_TRIANGLES
    lh         $t0, NODE_NEXT($s0)                  /* Leaf: note the node to go on with after its triangles. */
    bnez       $t0, .Lleaf_next_set
     nop
    addiu      $s0, $zero, 0x0
.Lleaf_next_set:
    addu       $s0, $s0, $t0
    beqz       $s1, .Lleaf_begin
     nop
/* Placed objects: skip to the first triangle of the current object. This takes
 * every list byte before it as one triangle.
 */
    lw         $t0, FRAME_OBJECT_FIRST($sp)
    addu       $s7, $s7, $t0
    addiu      $t0, $t0, -0x1                       /* The next byte counts from the triangle before it. */
    sw         $t0, FRAME_LAST_TRI($sp)
.Lleaf_begin:
    lw         $gp, FRAME_SEEN_COUNT($sp)
/* func_150AB6F0: take the next triangle. Every triangle step comes back here,
 * also those of func_150AC3E4.
 */
.globl func_150AB6F0
func_150AB6F0:
    bnez       $s1, .Llist_next
     lw         $t0, FRAME_OBJECT($sp)
    beqz       $t0, .Llist_next
     addiu      $s6, $s6, 0x1                       /* Set 3: next triangle of this actor. */
    lw         $t1, FRAME_OBJECT_POS($sp)
    bne        $s6, $t1, .Lactor_triangle
     lw         $t2, FRAME_OBJECT($sp)              /* Its last one is done: look for another actor. */
    lw         $t3, FRAME_OBJECT_FIRST($sp)
    lw         $t4, FRAME_ACTOR($sp)
    lw         $t5, FRAME_OTHER_NUMBER($sp)
.Lactor_next:
    addiu      $t2, $t2, ACTOR_SIZE
    beq        $t2, $t3, func_150AC2A0              /* No actors left. */
     addiu      $t5, $t5, 0x1                       /* Index + 1 of the actor at $t2. */
    beq        $t2, $t4, .Lactor_next               /* Not the moving actor itself. */
     lw         $t0, 0x0($t2)
    beqz       $t0, .Lactor_next                    /* First word 0: skipped, reads as an unused record. */
     lw         $t0, ACTOR_FLAGS($t2)
    andi       $t0, $t0, 0x4000                     /* Only actors with flag 0x4000 ... */
    beqz       $t0, .Lactor_next
     lw         $t0, ACTOR_VERTICES($t2)
    beqz       $t0, .Lactor_next                    /* ... and with vertices to test. */
     nop
    sw         $t2, FRAME_OBJECT($sp)
    sw         $t5, FRAME_OTHER_NUMBER($sp)
    sw         $t0, FRAME_VERTICES($sp)             /* Vertex words are offsets from here. */
    lui        $t0, %hi(D_800C6070)
    addiu      $t0, $t0, %lo(D_800C6070)
    lbu        $t1, ACTOR_MODEL($t2)                /* Select the triangles of its model. */
    sll        $t1, $t1, 2
    addu       $t0, $t0, $t1
    lw         $t0, 0x0($t0)
    lui        $at, %hi(D_800DBE3C)
    sw         $t0, %lo(D_800DBE3C)($at)
    lui        $t0, %hi(D_800C5918)
    addiu      $t0, $t0, %lo(D_800C5918)
    srl        $t1, $t1, 1
    addu       $t0, $t0, $t1
    lhu        $t0, 0x0($t0)
    sw         $t0, FRAME_OBJECT_POS($sp)           /* Number of triangles. */
    addiu      $s6, $zero, 0x0
.Lactor_triangle:
    lui        $t0, %hi(D_800CC2D0)
    addiu      $t0, $t0, %lo(D_800CC2D0)
    subu       $t0, $t2, $t0                        /* Not used. */
    lw         $t4, ACTOR_BOUNDS_XZ($t2)
    sll        $t0, $s6, 3
    addu       $t4, $t4, $t0                        /* Bounds of the triangle. */
    addiu      $t7, $zero, 0x0                      /* Not used: the surface tests are skipped. */
    j          func_150AB8DC
     lw         $a3, ACTOR_BOUNDS_Y($t2)
/* Sets with a tree: read the next entry of the leaf's list. 0 ends the list;
 * 1-0x7F is the distance from the last triangle; with 0x80 set, the low seven
 * bits and the next byte are the index itself.
 */
.Llist_next:
    lui        $a2, %hi(D_800DBE40)
    lw         $a2, %lo(D_800DBE40)($a2)
    lui        $a3, %hi(D_800DBE44)
    lw         $a3, %lo(D_800DBE44)($a3)
    lw         $t8, FRAME_LAST_TRI($sp)
    lbu        $t4, 0x0($s7)
    addiu      $s7, $s7, 0x1
    beqz       $t4, .Llist_end
     andi       $s6, $t4, 0x7F
    beql       $s6, $t4, .Lindex_ready
     addu       $s6, $s6, $t8                       /* One byte: count on. */
    lbu        $t4, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sll        $s6, $s6, 8                          /* Two bytes. */
    or         $s6, $s6, $t4
.Lindex_ready:
    beqz       $s1, .Lsurface_lookup
     lw         $t9, FRAME_SURFACE_MASK($sp)        /* Surface flags the triangle must have. */
/* Placed objects: has the index run past the current object? */
    lw         $t2, FRAME_OBJECT($sp)
    addiu      $t3, $zero, OBJECT_SIZE
    mult       $t2, $t3
    lw         $t0, FRAME_OBJECT_FIRST($sp)
    lui        $t1, %hi(D_800DBEF4)
    lw         $t1, %lo(D_800DBEF4)($t1)
    mflo       $t5
    addu       $t5, $t5, $t1
    lhu        $t5, OBJECT_TRI_COUNT($t5)
    addu       $t6, $t5, $t0                        /* First triangle after this object. */
    slt        $at, $s6, $t6
    bnez       $at, .Lsurface_lookup
     nop
    lw         $t7, FRAME_OBJECT_POS($sp)
    addiu      $t7, $t7, 0x1
    beq        $t7, $s1, func_150AC2A0              /* That was the last object of the list. */
     sw         $t7, FRAME_OBJECT_POS($sp)
    lui        $t6, %hi(D_800D37E0)
    addiu      $t6, $t6, %lo(D_800D37E0)
    addu       $t6, $t6, $t7
    addu       $t7, $t7, $t6                        /* Address of its halfword in D_800D37E0. */
    lhu        $t2, 0x0($t7)
    mult       $t2, $t3
    sw         $t2, FRAME_OBJECT($sp)
    nop
    mflo       $t7
    addu       $t7, $t7, $t1
    lhu        $t3, OBJECT_FIRST_TRI($t7)
    or         $s6, $t3, $zero                      /* Go on with the first triangle of the new object. */
    sw         $t3, FRAME_OBJECT_FIRST($sp)
    lui        $t1, %hi(D_800DBEF8)
    lw         $t1, %lo(D_800DBEF8)($t1)
    sll        $t2, $t2, 2
    addu       $t1, $t1, $t2
    lw         $t1, 0x0($t1)                        /* Vertices of the new object. */
    sw         $t1, FRAME_VERTICES($sp)
    addu       $s7, $s7, $t3                        /* Move the list pointer by the triangles in between. */
    subu       $s7, $s7, $t0
    subu       $s7, $s7, $t5
    j          func_150AB8B8
     lw         $t7, OBJECT_MATERIAL($t7)           /* Flags of the whole object; only this first triangle takes them. */
.Lsurface_lookup:
    lui        $t8, %hi(D_800DBE5C)
    lw         $t8, %lo(D_800DBE5C)($t8)
    beqz       $t8, func_150AB8B8                   /* No table: the flags count as 0. */
     or         $t7, $zero, $zero
    sll        $t7, $s6, 2
    addu       $t7, $t7, $t8
    lw         $t7, 0x0($t7)
/* func_150AB8B8: $t7 = surface flags, $t9 = flags the triangle must have, $s6 =
 * triangle, $a2 = bounds in x and z.
 */
.globl func_150AB8B8
func_150AB8B8:
    or         $t8, $s6, $zero
    sw         $t8, FRAME_LAST_TRI($sp)
    sll        $t4, $s6, 3
    addu       $t4, $t4, $a2
    and        $t8, $t7, $t9
    bne        $t8, $t9, func_150AB6F0              /* Not every required flag is set: next triangle. */
     lui        $t8, (SURFACE_SOLID >> 16)
    and        $t7, $t7, $t8
    sw         $t7, FRAME_SURFACE_BIT($sp)
/* func_150AB8DC: coarse test of the bounds; actors come in here too.
 * $t4 = bounds in x and z of this triangle, $a3 = table of bounds in y.
 */
.globl func_150AB8DC
func_150AB8DC:
    lh         $t8, 0x0($t4)
    lh         $t9, 0x4($t4)
    slt        $at, $t8, $s3                        /* Lowest x under the highest searched ... */
    beqz       $at, func_150AB6F0
     slt        $at, $s2, $t9                       /* ... and highest x over the lowest? */
    beqz       $at, func_150AB6F0
     lh         $t8, 0x2($t4)
    lh         $t9, 0x6($t4)
    slt        $at, $t8, $s5                        /* The same for z. */
    beqz       $at, func_150AB6F0
     slt        $at, $s4, $t9
    beqz       $at, func_150AB6F0
     sll        $t4, $s6, 2
    addu       $t4, $t4, $a3
    lh         $t8, 0x0($t4)
    addiu      $t5, $fp, 0xC8                       /* y may be up to 200 away from the actor's. */
    slt        $at, $t8, $t5
    beqz       $at, func_150AB6F0
     lh         $t8, 0x2($t4)
    addiu      $t5, $fp, -0xC8
    slt        $at, $t5, $t8
    beqz       $at, func_150AB6F0
     nop
/* Sets 0 and 1 (stage geometry) only: a triangle can be in the list of several leaves.
 * Skip it if it is among those already met, otherwise add it.
 */
    lw         $t1, FRAME_OBJECT($sp)
    addiu      $t2, $sp, FRAME_SEEN
    bnez       $t1, .Ltriangle_step
     addu       $t1, $t2, $gp                       /* End of the list: $gp halfwords. */
    bnez       $s1, .Ltriangle_step
     addu       $t1, $t1, $gp
.Lseen_next:
    beq        $t2, $t1, .Lseen_add
     lhu        $t3, 0x0($t2)
    bne        $t3, $s6, .Lseen_next
     addiu      $t2, $t2, 0x2
    j          func_150AB6F0                        /* Already met. */
     nop
.Lseen_add:
    addiu      $t0, $zero, SEEN_MAX
    beq        $gp, $t0, .Ltriangle_step            /* List full: test it without a record. */
     sll        $t0, $gp, 1
    addu       $t0, $t0, $sp
    sh         $s6, FRAME_SEEN($t0)
    addiu      $gp, $gp, 0x1
.Ltriangle_step:
    lw         $t0, HOOK_TRIANGLE($sp)
    jr         $t0
/* D_150AB988: HOOK_TRIANGLE of func_150AB1F0. The label is the delay slot of the
 * jump above, so when the jump comes here this lui runs twice (harmless), and
 * it also runs, without effect, on the way to D_150AC480.
 */
.globl D_150AB988
D_150AB988:
     lui        $t0, %hi(D_800DBE3C)
    lw         $t0, %lo(D_800DBE3C)($t0)
    sll        $t2, $s6, 3
    addu       $t0, $t0, $t2
    sll        $t2, $s6, 2
    addu       $t0, $t0, $t2                        /* Triangle: 12 bytes each. */
    lwc1       $f18, FRAME_SIN($sp)
    lwc1       $f19, FRAME_COS($sp)
    lui        $at, (0x3F000000 >> 16)              /* 0.5 */
    mtc1       $at, $f3
    lwc1       $f0, FRAME_POS_X($sp)
    lwc1       $f1, FRAME_POS_Y($sp)
    lwc1       $f2, FRAME_POS_Z($sp)
    lwc1       $f20, FRAME_PREV_X($sp)
    lwc1       $f21, FRAME_PREV_Y($sp)
    lwc1       $f22, FRAME_PREV_Z($sp)
/* Centre of the box: the middle of the move, raised by FRAME_BOX_Y. */
    add.s      $f20, $f20, $f0
    add.s      $f21, $f21, $f1
    add.s      $f22, $f22, $f2
    mul.s      $f20, $f20, $f3
    lwc1       $f0, FRAME_BOX_Y($sp)
    mul.s      $f21, $f21, $f3
    swc1       $f20, FRAME_MID_X($sp)
    swc1       $f21, FRAME_MID_Y($sp)
    add.s      $f21, $f21, $f0
    mul.s      $f22, $f22, $f3
    jal        func_150AC344                        /* Vertices to box space, in $f23-$f31. */
     swc1       $f22, FRAME_MID_Z($sp)
    lwc1       $f0, FRAME_HALF_X($sp)               /* Half the size of the box. */
    lwc1       $f1, FRAME_HALF_Y($sp)
    jal        func_150AAA20                        /* Does the triangle touch the box? $v0 = 0 when it does. */
     lwc1       $f2, FRAME_HALF_Z($sp)
    bnez       $v0, func_150AB6F0                   /* No: next triangle. */
     nop
    beqz       $s1, .Lnote_actor
     nop
    lw         $t0, FRAME_MARK_OBJECTS($sp)         /* Is the caller asking for marks? */
    beqz       $t0, .Lnote_actor
     nop
/* Mark the placed object and add the actor's bit to its mask. */
    lw         $t0, FRAME_OBJECT($sp)
    addiu      $t1, $zero, OBJECT_SIZE
    mult       $t0, $t1
    lui        $t2, %hi(D_800DBEF4)
    lw         $t2, %lo(D_800DBEF4)($t2)
    mflo       $t1
    addu       $t1, $t1, $t2
    lbu        $t2, OBJECT_FLAGS($t1)
    ori        $t2, $t2, 0x80
    sb         $t2, OBJECT_FLAGS($t1)
    lui        $t3, %hi(D_800DBF94)
    lw         $t3, %lo(D_800DBF94)($t3)
    sll        $t4, $t0, 2
    addu       $t3, $t3, $t4
    lw         $t4, 0x0($t3)
    lw         $t5, FRAME_ACTOR($sp)
    lui        $t6, %hi(D_800CC2D0)
    addiu      $t6, $t6, %lo(D_800CC2D0)
    subu       $t5, $t5, $t6
    addiu      $t6, $zero, ACTOR_SIZE               /* Index of the moving actor. */
    div        $zero, $t5, $t6
    nop
    addiu      $t6, $zero, 0x1
    mflo       $t5
    sllv       $t6, $t6, $t5                        /* Its bit. */
    or         $t4, $t4, $t6
    j          func_150ABAA8
     sw         $t4, 0x0($t3)
/* Set 3: note the other actor. FRAME_OTHER_NUMBER is only set for set 3, yet this
 * also runs for a placed object with a nonzero index when no marks were asked
 * for; the byte stored is then from an unset stack word.
 */
.Lnote_actor:
    lw         $t0, FRAME_OBJECT($sp)
    lw         $t1, FRAME_ACTOR($sp)
    beqz       $t0, func_150ABAA8
     lw         $t2, FRAME_OTHER_NUMBER($sp)
    sb         $t2, ACTOR_TOUCHED($t1)
/* func_150ABAA8: exact test. $f19-$f21 = normal n, $f22 = d, all in box space. */
.globl func_150ABAA8
func_150ABAA8:
    lui        $at, %hi(D_800CC210)
    lwc1       $f19, %lo(D_800CC210)($at)
    lui        $at, %hi(D_800CC214)
    lwc1       $f20, %lo(D_800CC214)($at)
    lui        $at, %hi(D_800CC218)
    lwc1       $f21, %lo(D_800CC218)($at)
    mul.s      $f3, $f19, $f19
    lui        $at, %hi(D_800CC21C)
    lwc1       $f22, %lo(D_800CC21C)($at)
    mul.s      $f4, $f20, $f20
    add.s      $f3, $f3, $f4
    mul.s      $f4, $f21, $f21
    add.s      $f14, $f3, $f4                       /* $f14 = length of n, squared. */
    mtc1       $zero, $f18
    c.eq.s     $f14, $f18
    bc1f       .Lnormal_length
     nop
    lui        $at, (0x3F800000 >> 16)              /* 1.0 in place of 0. */
    mtc1       $at, $f14
.Lnormal_length:
    sqrt.s     $f15, $f14                           /* $f15 = length of n. */
    swc1       $f23, FRAME_VERTEX0($sp)             /* Keep the triangle; $f23-$f31 are needed. */
    swc1       $f24, FRAME_VERTEX0+0x4($sp)
    swc1       $f25, FRAME_VERTEX0+0x8($sp)
    swc1       $f26, FRAME_VERTEX1($sp)
    swc1       $f27, FRAME_VERTEX1+0x4($sp)
    swc1       $f28, FRAME_VERTEX1+0x8($sp)
    swc1       $f29, FRAME_VERTEX2($sp)
    swc1       $f30, FRAME_VERTEX2+0x4($sp)
    swc1       $f31, FRAME_VERTEX2+0x8($sp)
    lwc1       $f29, FRAME_PREV_X($sp)              /* $f29-$f31 = previous position from here on. */
    lwc1       $f30, FRAME_PREV_Y($sp)
    lwc1       $f31, FRAME_PREV_Z($sp)
    lwc1       $f6, FRAME_MID_X($sp)
    lwc1       $f7, FRAME_MID_Y($sp)
    lwc1       $f8, FRAME_MID_Z($sp)
    sub.s      $f3, $f6, $f29
    sub.s      $f4, $f7, $f30
    sub.s      $f5, $f8, $f31
    lwc1       $f12, FRAME_SIN($sp)                 /* $f12 = s, $f13 = c until the end of this triangle. */
    lwc1       $f13, FRAME_COS($sp)
/* First vertex relative to the box centre at the previous position. */
    mul.s      $f9, $f3, $f13
    add.s      $f9, $f9, $f23
    mul.s      $f10, $f5, $f12
    add.s      $f9, $f9, $f10
    mul.s      $f11, $f3, $f12
    sub.s      $f11, $f25, $f11
    mul.s      $f10, $f5, $f13
    add.s      $f11, $f11, $f10
    add.s      $f10, $f24, $f4
    mul.s      $f3, $f19, $f9
    nop
    mul.s      $f4, $f20, $f10
    add.s      $f3, $f3, $f4
    mul.s      $f5, $f21, $f11
    add.s      $f3, $f3, $f5
    c.ult.s    $f3, $f18                            /* Below 0: the actor came from the front of the triangle. */
    bc1f       func_150AB6F0                        /* From behind, or in the plane: next triangle. */
     lw         $t2, FRAME_SURFACE_BIT($sp)
    lui        $t0, (0x3F000000 >> 16)              /* 0.5 */
    bnez       $t2, .Llimit_move                    /* Surfaces with SURFACE_SOLID block at any slope, */
     lui        $t1, %hi(D_800CBDD2)
    lbu        $t1, %lo(D_800CBDD2)($t1)
    bnez       $t1, .Llimit_move                    /* and so does everything while D_800CBDD2 is set. */
     mtc1       $t0, $f10
    div.s      $f4, $f20, $f15                      /* y part of the unit normal. */
    c.ult.s    $f4, $f10
    bc1f       func_150AB6F0                        /* 0.5 or more, within 60 degrees of level: ignored here. */
/* Unless D_800CBDD4 is set, a move of more than 60 is cut to 60: the current
 * position is brought closer and the middle is worked out again.
 */
.Llimit_move:
     lui        $t0, %hi(D_800CBDD4)
    lbu        $t0, %lo(D_800CBDD4)($t0)
    lwc1       $f6, FRAME_POS_X($sp)
    bnez       $t0, .Lprevious_side
     lwc1       $f7, FRAME_POS_Y($sp)
    lwc1       $f8, FRAME_POS_Z($sp)
    sub.s      $f9, $f6, $f29
    mul.s      $f3, $f9, $f9
    sub.s      $f10, $f7, $f30
    mul.s      $f4, $f10, $f10
    sub.s      $f11, $f8, $f31
    mul.s      $f5, $f11, $f11
    add.s      $f3, $f3, $f4
    lui        $at, %hi(D_800CBDD4)
    sb         $zero, %lo(D_800CBDD4)($at)          /* It is 0 already on this path. */
    add.s      $f3, $f3, $f5
    sqrt.s     $f3, $f3                             /* Length of the move. */
    c.eq.s     $f3, $f18
    bc1t       .Lprevious_side
     lui        $at, (0x42700000 >> 16)             /* 60.0 */
    mtc1       $at, $f4
    c.ole.s    $f3, $f4
    bc1t       .Lprevious_side
     lui        $at, (0x3F000000 >> 16)             /* 0.5 */
    mtc1       $at, $f5
    div.s      $f3, $f4, $f3                        /* Factor for the move. */
    mul.s      $f9, $f9, $f3
    add.s      $f9, $f9, $f29
    swc1       $f9, FRAME_POS_X($sp)
    add.s      $f9, $f9, $f29
    mul.s      $f9, $f9, $f5
    swc1       $f9, FRAME_MID_X($sp)
    mul.s      $f10, $f10, $f3
    add.s      $f10, $f10, $f30
    swc1       $f10, FRAME_POS_Y($sp)
    add.s      $f10, $f10, $f30
    mul.s      $f10, $f10, $f5
    swc1       $f10, FRAME_MID_Y($sp)
    mul.s      $f11, $f11, $f3
    add.s      $f11, $f11, $f31
    swc1       $f11, FRAME_POS_Z($sp)
    add.s      $f11, $f11, $f31
    mul.s      $f11, $f11, $f5
    swc1       $f11, FRAME_MID_Z($sp)
/* First point to test: previous minus current position, in box space.
 * $f6-$f8 hold the position from before the cut above. When the branch at
 * 0x150ABBC0 was taken, $f8 was not loaded there and is still the z of the
 * middle.
 */
.Lprevious_side:
    sub.s      $f3, $f29, $f6
    sub.s      $f27, $f30, $f7
    sub.s      $f5, $f31, $f8
    mul.s      $f6, $f3, $f13
    nop
    mul.s      $f8, $f5, $f12
    add.s      $f26, $f6, $f8
    mul.s      $f3, $f3, $f12
    nop
    mul.s      $f5, $f5, $f13
    sub.s      $f28, $f5, $f3
    jal        func_150ABD20                        /* $t0 = 1 when it is over the triangle; kept for the test below. */
     nop
/* Second point: current position relative to the middle of the move, in box
 * space: the box centre once the actor has arrived.
 */
    lwc1       $f9, FRAME_POS_X($sp)
    lwc1       $f10, FRAME_POS_Y($sp)
    lwc1       $f11, FRAME_POS_Z($sp)
    lwc1       $f6, FRAME_MID_X($sp)
    lwc1       $f7, FRAME_MID_Y($sp)
    lwc1       $f8, FRAME_MID_Z($sp)
    sub.s      $f3, $f9, $f6
    sub.s      $f27, $f10, $f7
    sub.s      $f5, $f11, $f8
    mul.s      $f6, $f3, $f13
    lui        $t1, %hi(D_800CBDD3)
    lbu        $t1, %lo(D_800CBDD3)($t1)
    mul.s      $f8, $f5, $f12
    add.s      $f26, $f6, $f8
    mul.s      $f3, $f3, $f12
    nop
    mul.s      $f5, $f5, $f13
/* With D_800CBDD3 set, $f4 at or under 0.8 also leads to the push. $f4 is what
 * func_150ABE90 left in it: the cross product of the edge from vertex 1 to 2, on
 * the axis picked there. The purpose of this test is not established.
 */
    beqz       $t1, .Lfirst_point_result            /* Is D_800CBDD3 set? */
     lui        $t1, (0x3F4CCCCD >> 16)
    ori        $t1, $t1, (0x3F4CCCCD & 0xFFFF)      /* 0.8 */
    mtc1       $t1, $f28
    c.ole.s    $f4, $f28
    bc1t       .Lpush_from_plane
.Lfirst_point_result:
     sub.s      $f28, $f5, $f3
    addiu      $at, $zero, 0x1
    beq        $t0, $at, .Lpush_from_plane          /* The first point is over the triangle. */
     nop
    jal        func_150ABD20
     nop
    addiu      $at, $zero, 0x1
    beq        $t0, $at, .Lpush_from_plane          /* The second point is over the triangle. */
     nop
    j          func_150ABEEC
     nop

/* func_150ABD20: does a point, dropped onto the triangle's plane, fall inside
 * the triangle? Private; called twice from above.
 *   Inputs:   $f26-$f28 = point; $f19-$f21, $f22 = plane; the triangle at
 *             FRAME_VERTEX0. The caller's frame is used in place.
 *   Outputs:  $t0 = 1 inside, 0 outside.
 *   Clobbers: $at, $t1, $f3-$f11, $f16, $f17.
 */
.globl func_150ABD20
func_150ABD20:
    mul.s      $f3, $f19, $f26                      /* (d - n.p) / n.n */
    nop
    mul.s      $f4, $f20, $f27
    nop
    mul.s      $f5, $f21, $f28
    sub.s      $f3, $f22, $f3
    sub.s      $f3, $f3, $f4
    sub.s      $f3, $f3, $f5
    mul.s      $f4, $f19, $f19
    nop
    mul.s      $f5, $f20, $f20
    add.s      $f4, $f4, $f5
    mul.s      $f5, $f21, $f21
    add.s      $f4, $f4, $f5
    div.s      $f3, $f3, $f4
    mul.s      $f9, $f3, $f19                       /* $f9-$f11 = the point moved onto the plane. */
    add.s      $f9, $f9, $f26
    mul.s      $f10, $f3, $f20
    add.s      $f10, $f10, $f27
    mul.s      $f11, $f3, $f21
    add.s      $f11, $f11, $f28
/* One pass per edge: 0 to 1, 1 to 2, 2 to 0. Stores the cross product of the
 * edge with the vector from its start to the point.
 */
    addiu      $t0, $zero, 0x0
    or         $t1, $sp, $zero
.Linside_edge:
    bnez       $t0, .Linside_edge_1
     nop
    lwc1       $f3, FRAME_VERTEX1($sp)
    lwc1       $f4, FRAME_VERTEX1+0x4($sp)
    lwc1       $f5, FRAME_VERTEX1+0x8($sp)
    lwc1       $f6, FRAME_VERTEX0($sp)
    lwc1       $f7, FRAME_VERTEX0+0x4($sp)
    j          func_150ABDE0
     lwc1       $f8, FRAME_VERTEX0+0x8($sp)
.Linside_edge_1:
    addiu      $at, $zero, 0x1
    bne        $t0, $at, .Linside_edge_2
     nop
    lwc1       $f3, FRAME_VERTEX2($sp)
    lwc1       $f4, FRAME_VERTEX2+0x4($sp)
    lwc1       $f5, FRAME_VERTEX2+0x8($sp)
    lwc1       $f6, FRAME_VERTEX1($sp)
    lwc1       $f7, FRAME_VERTEX1+0x4($sp)
    j          func_150ABDE0
     lwc1       $f8, FRAME_VERTEX1+0x8($sp)
.Linside_edge_2:
    lwc1       $f3, FRAME_VERTEX0($sp)
    lwc1       $f4, FRAME_VERTEX0+0x4($sp)
    lwc1       $f5, FRAME_VERTEX0+0x8($sp)
    lwc1       $f6, FRAME_VERTEX2($sp)
    lwc1       $f7, FRAME_VERTEX2+0x4($sp)
    lwc1       $f8, FRAME_VERTEX2+0x8($sp)
/* func_150ABDE0: $f3-$f5 = end of the edge, $f6-$f8 = its start. */
.globl func_150ABDE0
func_150ABDE0:
    sub.s      $f3, $f3, $f6
    sub.s      $f4, $f4, $f7
    sub.s      $f5, $f5, $f8
    sub.s      $f6, $f9, $f6                        /* Start to point. */
    sub.s      $f7, $f10, $f7
    sub.s      $f8, $f11, $f8
    mul.s      $f16, $f4, $f8
    nop
    mul.s      $f17, $f5, $f7
    sub.s      $f16, $f16, $f17
    swc1       $f16, FRAME_CROSS($t1)
    mul.s      $f16, $f5, $f6
    nop
    mul.s      $f17, $f3, $f8
    sub.s      $f16, $f16, $f17
    swc1       $f16, FRAME_CROSS+0x4($t1)
    mul.s      $f16, $f3, $f7
    nop
    mul.s      $f17, $f4, $f6
    sub.s      $f16, $f16, $f17
    swc1       $f16, FRAME_CROSS+0x8($t1)
    addiu      $t1, $t1, 0xC                        /* Next cross product. */
    addiu      $at, $zero, 0x2
    bne        $t0, $at, .Linside_edge
     addiu      $t0, $t0, 0x1
/* Pick the axis on which the first cross product is largest. */
    lwc1       $f3, FRAME_CROSS($sp)
    lwc1       $f4, FRAME_CROSS+0x4($sp)
    lwc1       $f5, FRAME_CROSS+0x8($sp)
    abs.s      $f6, $f3
    abs.s      $f7, $f4
    abs.s      $f8, $f5
    c.ole.s    $f6, $f7
    bc1t       .Linside_y_or_z
     nop
    c.ule.s    $f8, $f6
    bc1fl      func_150ABE90
     addiu      $t0, $zero, 0x8                     /* z */
    addiu      $t0, $zero, 0x0                      /* x */
    j          func_150ABE90
     nop
.Linside_y_or_z:
    c.ule.s    $f8, $f7
    bc1fl      func_150ABE90
     addiu      $t0, $zero, 0x8                     /* z */
    addiu      $t0, $zero, 0x4                      /* y */
/* func_150ABE90: collect the signs of the three products on that axis. All
 * alike means the point is on the same side of every edge.
 */
.globl func_150ABE90
func_150ABE90:
    add        $t0, $t0, $sp
    addiu      $t1, $zero, 0x0
    mtc1       $zero, $f6
    lwc1       $f3, FRAME_CROSS($t0)
    lwc1       $f4, FRAME_CROSS+0xC($t0)
    lwc1       $f5, FRAME_CROSS+0x18($t0)
    c.olt.s    $f3, $f6
    bc1tl      .Lsign_1
     ori        $t1, $t1, 0x1
.Lsign_1:
    c.olt.s    $f4, $f6
    bc1tl      .Lsign_2
     ori        $t1, $t1, 0x2
.Lsign_2:
    c.olt.s    $f5, $f6
    bc1tl      .Lsigns_done
     ori        $t1, $t1, 0x4
.Lsigns_done:
    beqz       $t1, .Linside_yes
     addiu      $at, $zero, 0x7
    beq        $t1, $at, .Linside_yes
     nop
    jr         $ra
     addiu      $t0, $zero, 0x0
.Linside_yes:
    jr         $ra
     addiu      $t0, $zero, 0x1
/* func_150ABEEC: neither point is over the triangle. Find the point of its
 * outline nearest the second point, $f26-$f28.
 */
.globl func_150ABEEC
func_150ABEEC:
    addiu      $t0, $zero, 0x0
    lui        $at, (0x47800000 >> 16)              /* 65536.0: nothing found yet. */
    mtc1       $at, $f3
    swc1       $f3, FRAME_NEAR($sp)
.Loutline_edge:
    bnez       $t0, .Loutline_edge_1
     nop
    lwc1       $f3, FRAME_VERTEX1($sp)
    lwc1       $f4, FRAME_VERTEX1+0x4($sp)
    lwc1       $f5, FRAME_VERTEX1+0x8($sp)
    lwc1       $f6, FRAME_VERTEX0($sp)
    lwc1       $f7, FRAME_VERTEX0+0x4($sp)
    j          func_150ABF60
     lwc1       $f8, FRAME_VERTEX0+0x8($sp)
.Loutline_edge_1:
    addiu      $at, $zero, 0x1
    bne        $t0, $at, .Loutline_edge_2
     nop
    lwc1       $f3, FRAME_VERTEX2($sp)
    lwc1       $f4, FRAME_VERTEX2+0x4($sp)
    lwc1       $f5, FRAME_VERTEX2+0x8($sp)
    lwc1       $f6, FRAME_VERTEX1($sp)
    lwc1       $f7, FRAME_VERTEX1+0x4($sp)
    j          func_150ABF60
     lwc1       $f8, FRAME_VERTEX1+0x8($sp)
.Loutline_edge_2:
    lwc1       $f3, FRAME_VERTEX0($sp)
    lwc1       $f4, FRAME_VERTEX0+0x4($sp)
    lwc1       $f5, FRAME_VERTEX0+0x8($sp)
    lwc1       $f6, FRAME_VERTEX2($sp)
    lwc1       $f7, FRAME_VERTEX2+0x4($sp)
    lwc1       $f8, FRAME_VERTEX2+0x8($sp)
/* func_150ABF60: $f3-$f5 = start of the edge, $f6-$f8 = its end. */
.globl func_150ABF60
func_150ABF60:
    sub.s      $f9, $f6, $f3                        /* $f9-$f11 = e, along the edge. */
    sub.s      $f10, $f7, $f4
    sub.s      $f11, $f8, $f5
    mul.s      $f16, $f9, $f26
    nop
    mul.s      $f17, $f10, $f27
    add.s      $f16, $f16, $f17
    mul.s      $f17, $f11, $f28
    add.s      $f16, $f16, $f17
    mul.s      $f17, $f9, $f3
    sub.s      $f16, $f16, $f17
    mul.s      $f17, $f10, $f4
    sub.s      $f16, $f16, $f17
    mul.s      $f17, $f11, $f5
    sub.s      $f16, $f16, $f17
    mul.s      $f17, $f9, $f9
    nop
    mul.s      $f6, $f10, $f10
    add.s      $f17, $f17, $f6
    mul.s      $f6, $f11, $f11
    add.s      $f17, $f17, $f6
    div.s      $f16, $f16, $f17                     /* Place on the edge: e.(point - start) / e.e */
    mtc1       $zero, $f17
    c.olt.s    $f16, $f17
    bc1tl      .Loutline_clamped                    /* Keep it between 0 and 1. */
     mtc1       $zero, $f16
    lui        $at, (0x3F800000 >> 16)
    mtc1       $at, $f17
    c.ule.s    $f16, $f17
    bc1fl      .Loutline_clamped
     mov.s      $f16, $f17
.Loutline_clamped:
    mul.s      $f17, $f16, $f9                      /* $f3-$f5 = nearest point of this edge. */
    add.s      $f3, $f3, $f17
    mul.s      $f17, $f16, $f10
    add.s      $f4, $f4, $f17
    mul.s      $f17, $f16, $f11
    add.s      $f5, $f5, $f17
    sub.s      $f16, $f3, $f26
    mul.s      $f16, $f16, $f16
    sub.s      $f17, $f4, $f27
    mul.s      $f17, $f17, $f17
    add.s      $f16, $f16, $f17
    sub.s      $f17, $f5, $f28
    mul.s      $f17, $f17, $f17
    add.s      $f16, $f16, $f17
    sqrt.s     $f16, $f16                           /* Its distance. */
    lwc1       $f17, FRAME_NEAR($sp)
    c.ult.s    $f16, $f17
    bc1f       .Loutline_next
     nop
    swc1       $f16, FRAME_NEAR($sp)                /* The nearest so far. */
    swc1       $f3, FRAME_NEAR_X($sp)
    swc1       $f4, FRAME_NEAR_Y($sp)
    swc1       $f5, FRAME_NEAR_Z($sp)
.Loutline_next:
    addiu      $at, $zero, 0x2
    bne        $t0, $at, .Loutline_edge
     addiu      $t0, $t0, 0x1
/* Push straight away from that point until the actor is FRAME_RADIUS from it. */
    lwc1       $f3, FRAME_NEAR($sp)
    lwc1       $f4, FRAME_RADIUS($sp)
    c.ult.s    $f3, $f4
    bc1f       func_150AB6F0                        /* Far enough already: next triangle. */
     nop
    lwc1       $f5, FRAME_NEAR_X($sp)
    lwc1       $f6, FRAME_NEAR_Y($sp)
    lwc1       $f7, FRAME_NEAR_Z($sp)
    sub.s      $f9, $f26, $f5
    sub.s      $f10, $f27, $f6
    sub.s      $f11, $f28, $f7
    mul.s      $f5, $f9, $f9
    nop
    mul.s      $f6, $f10, $f10
    add.s      $f5, $f5, $f6
    mul.s      $f6, $f11, $f11
    add.s      $f5, $f5, $f6
    sqrt.s     $f5, $f5
    sub.s      $f6, $f4, $f3
    div.s      $f5, $f6, $f5                        /* (radius - distance) / distance */
    mul.s      $f9, $f9, $f5
    nop
    mul.s      $f10, $f10, $f5
    nop
    mul.s      $f11, $f11, $f5
    nop
    mul.s      $f5, $f9, $f13                       /* Back to world space. */
    nop
    mul.s      $f6, $f11, $f12
    sub.s      $f5, $f5, $f6
    mul.s      $f6, $f9, $f12
    nop
    mul.s      $f11, $f11, $f13
    add.s      $f11, $f11, $f6
    lwc1       $f6, FRAME_POS_X($sp)
    lwc1       $f7, FRAME_POS_Y($sp)
    lwc1       $f8, FRAME_POS_Z($sp)
    add.s      $f6, $f6, $f5                        /* Correct the current position. */
    add.s      $f7, $f7, $f10
    add.s      $f8, $f8, $f11
    swc1       $f6, FRAME_POS_X($sp)
    swc1       $f7, FRAME_POS_Y($sp)
    swc1       $f8, FRAME_POS_Z($sp)
    j          func_150AC1B4
     nop
/* Over the triangle, or the D_800CBDD3 test passed: push along the normal until
 * the second point is FRAME_RADIUS in front of the plane.
 */
.Lpush_from_plane:
    lwc1       $f9, FRAME_POS_X($sp)
    lwc1       $f10, FRAME_POS_Y($sp)
    lwc1       $f11, FRAME_POS_Z($sp)
    lwc1       $f6, FRAME_RADIUS($sp)
    mul.s      $f6, $f6, $f15
    add.s      $f22, $f22, $f6                      /* d of the plane moved out by the radius. */
    mul.s      $f8, $f19, $f26
    sub.s      $f6, $f22, $f8
    mul.s      $f8, $f20, $f27
    sub.s      $f6, $f6, $f8
    mul.s      $f8, $f21, $f28
    sub.s      $f6, $f6, $f8
    mtc1       $zero, $f18
    c.ole.s    $f6, $f18
    bc1t       func_150AB6F0                        /* In front of that already: next triangle. */
     div.s      $f7, $f20, $f15                     /* y part of the unit normal. */
    lui        $t0, (0xBE4CCCCD >> 16)              /* -0.2 */
    ori        $t0, $t0, (0xBE4CCCCD & 0xFFFF)
    mtc1       $t0, $f3
    c.ult.s    $f7, $f3
    bc1f       .Lpush_apply                         /* Not a ceiling. */
     lwc1       $f4, FRAME_RISE($sp)
    c.ole.s    $f4, $f18
    bc1t       .Lpush_apply                         /* The actor is not rising. */
     nop
    sw         $zero, FRAME_KEEP_RISE($sp)          /* Rising into a ceiling: stop the vertical speed at the end. */
.Lpush_apply:
    div.s      $f14, $f6, $f14                      /* Factor for n. */
    mul.s      $f3, $f19, $f13                      /* n back to world space: $f3 = x, $f20 = y, $f4 = z. */
    nop
    mul.s      $f4, $f21, $f12
    sub.s      $f3, $f3, $f4
    mul.s      $f4, $f19, $f12
    nop
    mul.s      $f5, $f21, $f13
    add.s      $f4, $f5, $f4
    mul.s      $f6, $f14, $f3
    nop
    mul.s      $f7, $f14, $f20
    nop
    mul.s      $f8, $f14, $f4
    nop
    add.s      $f6, $f6, $f9
    add.s      $f7, $f7, $f10
    add.s      $f8, $f8, $f11
    swc1       $f6, FRAME_POS_X($sp)
    swc1       $f7, FRAME_POS_Y($sp)
    swc1       $f8, FRAME_POS_Z($sp)
/* func_150AC1B4: the actor was moved. Work out the direction and the search area
 * again for the new position ($f6-$f8), then take the next triangle.
 */
.globl func_150AC1B4
func_150AC1B4:
    addiu      $t1, $zero, 0x1
    sw         $t1, FRAME_RESULT($sp)
    lui        $t0, %hi(func_150AB6F0)              /* Return point for the code below. */
    addiu      $t0, $t0, %lo(func_150AB6F0)

/* func_150AC1C4: direction and search area of the move.
 *   Inputs:   $f6-$f8 = current position, $f29-$f31 = previous position,
 *             $f18 = 0.0, $t0 = address to go back to; FRAME_WIDTH.
 *   Outputs:  $fp = current y; $s2-$s5 = search area; FRAME_RISE; FRAME_SIN and
 *             FRAME_COS, left alone when the actor did not move sideways.
 *   Clobbers: $t1, $f3-$f6, $f9-$f11.
 *   Returns through $t0, not $ra.
 */
.globl func_150AC1C4
func_150AC1C4:
    cvt.w.s    $f3, $f7
    mfc1       $fp, $f3
    sub.s      $f9, $f6, $f29
    sub.s      $f10, $f7, $f30
    sub.s      $f11, $f8, $f31
    swc1       $f10, FRAME_RISE($sp)                /* Rise since the previous position. */
    mul.s      $f3, $f9, $f9
    nop
    mul.s      $f4, $f11, $f11
    add.s      $f3, $f3, $f4
    c.eq.s     $f3, $f18
    bc1t       .Larea_x
     nop
    sqrt.s     $f3, $f3
    neg.s      $f11, $f11
    lui        $t1, (0x3F800000 >> 16)              /* 1.0, not used. */
    mtc1       $t1, $f4
    div.s      $f9, $f9, $f3
    swc1       $f9, FRAME_SIN($sp)                  /* x part of the unit direction. */
    div.s      $f11, $f11, $f3
    swc1       $f11, FRAME_COS($sp)                 /* Minus its z part. */
.Larea_x:
    c.ult.s    $f29, $f6                            /* $f3 = lower x, $f4 = higher x. */
    bc1f       .Larea_x_swapped
     nop
    mov.s      $f3, $f29
    j          func_150AC238
     mov.s      $f4, $f6
.Larea_x_swapped:
    mov.s      $f3, $f6
    mov.s      $f4, $f29
/* func_150AC238: $f5 = lower z, $f6 = higher z. */
.globl func_150AC238
func_150AC238:
    c.ult.s    $f31, $f8
    bc1f       .Larea_z_swapped
     nop
    mov.s      $f5, $f31
    j          func_150AC258
     mov.s      $f6, $f8
.Larea_z_swapped:
    mov.s      $f5, $f8
    mov.s      $f6, $f31
/* func_150AC258: to integers, and widen by the actor's width on every side. */
.globl func_150AC258
func_150AC258:
    trunc.w.s  $f3, $f3
    trunc.w.s  $f4, $f4
    trunc.w.s  $f5, $f5
    trunc.w.s  $f6, $f6
    mfc1       $s2, $f3
    mfc1       $s3, $f4
    mfc1       $s4, $f5
    mfc1       $s5, $f6
    lw         $t1, FRAME_WIDTH($sp)
    sub        $s2, $s2, $t1
    add        $s3, $s3, $t1
    sub        $s4, $s4, $t1
    jr         $t0
     add        $s5, $s5, $t1
/* End of a leaf's triangles: go on with the next node, if there is one. */
.Llist_end:
    beqz       $s0, func_150AC2A0
     sw         $gp, FRAME_SEEN_COUNT($sp)
    j          func_150AB644
     nop
/* func_150AC2A0: no triangles left. Run the finish step. */
.globl func_150AC2A0
func_150AC2A0:
    lw         $t0, HOOK_FINISH($sp)                /* D_150AC2AC or func_150AC9B0. */
    jr         $t0
     nop
/* D_150AC2AC: HOOK_FINISH of func_150AB1F0. Write FRAME_POS back to the actor,
 * whether or not a triangle pushed it; the 60 limit may have changed it too.
 */
.globl D_150AC2AC
D_150AC2AC:
    lwc1       $f0, FRAME_POS_X($sp)
    lwc1       $f1, FRAME_POS_Y($sp)
    lwc1       $f2, FRAME_POS_Z($sp)
    lw         $t0, FRAME_ACTOR($sp)
    swc1       $f0, ACTOR_X($t0)
    swc1       $f1, ACTOR_Y($t0)
    swc1       $f2, ACTOR_Z($t0)
    lw         $t1, FRAME_KEEP_RISE($sp)
    bnez       $t1, func_150AC2D8                   /* Zero: the actor met a ceiling, or had no vertical speed. */
     nop
    sw         $zero, ACTOR_Y_VELOCITY($t0)
/* func_150AC2D8: restore and return. func_150AC9B0 jumps here as well. */
.globl func_150AC2D8
func_150AC2D8:
    lw         $s0, FRAME_SAVED_S0($sp)
    lw         $s1, FRAME_SAVED_S0+0x4($sp)
    lw         $s2, FRAME_SAVED_S0+0x8($sp)
    lw         $s3, FRAME_SAVED_S0+0xC($sp)
    lw         $s4, FRAME_SAVED_S0+0x10($sp)
    lw         $s5, FRAME_SAVED_S0+0x14($sp)
    lw         $s6, FRAME_SAVED_S0+0x18($sp)
    lw         $s7, FRAME_SAVED_S0+0x1C($sp)
    lw         $fp, FRAME_SAVED_FP($sp)
    lw         $gp, FRAME_SAVED_GP($sp)
    lwc1       $f20, FRAME_SAVED_F20($sp)
    lwc1       $f21, FRAME_SAVED_F20+0x4($sp)
    lwc1       $f22, FRAME_SAVED_F20+0x8($sp)
    lwc1       $f23, FRAME_SAVED_F20+0xC($sp)
    lwc1       $f24, FRAME_SAVED_F20+0x10($sp)
    lwc1       $f25, FRAME_SAVED_F20+0x14($sp)
    lwc1       $f26, FRAME_SAVED_F20+0x18($sp)
    lwc1       $f27, FRAME_SAVED_F20+0x1C($sp)
    lwc1       $f28, FRAME_SAVED_F20+0x20($sp)
    lwc1       $f29, FRAME_SAVED_F20+0x24($sp)
    lwc1       $f30, FRAME_SAVED_F20+0x28($sp)
    lwc1       $f31, FRAME_SAVED_F20+0x2C($sp)
    lw         $ra, FRAME_SAVED_RA($sp)
    lw         $v0, FRAME_RESULT($sp)               /* 1 when a triangle pushed the actor. */
    addiu      $sp, $sp, FRAME_SIZE
    jr         $ra
     nop

/* func_150AC344: bring the three vertices of a triangle to box space. Private;
 * called by both triangle steps.
 *   Inputs:   $t0 = triangle; $f18 = s, $f19 = c; $f20-$f22 = box centre;
 *             FRAME_VERTICES in the caller's frame, which it uses in place.
 *   Outputs:  $f23-$f25, $f26-$f28, $f29-$f31 = vertices 0, 1, 2 (x', y', z').
 *   Clobbers: $t1-$t6, $f0-$f6.
 */
.globl func_150AC344
func_150AC344:
    lw         $t6, FRAME_VERTICES($sp)
    or         $t5, $t0, $zero
    addiu      $t4, $t5, 0x8                        /* Its last word. */
/* func_150AC350: one pass per vertex. */
.globl func_150AC350
func_150AC350:
    lw         $t3, 0x0($t5)
    addu       $t3, $t3, $t6
    lh         $t1, 0x0($t3)                        /* Vertex x, y, z are halfwords. */
    lh         $t2, 0x2($t3)
    lh         $t3, 0x4($t3)
    mtc1       $t1, $f0
    mtc1       $t2, $f1
    mtc1       $t3, $f2
    cvt.s.w    $f0, $f0
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    sub.s      $f0, $f0, $f20                       /* Relative to the box centre. */
    sub.s      $f1, $f1, $f21
    sub.s      $f2, $f2, $f22
    mul.s      $f3, $f0, $f19                       /* Turn about y. */
    nop
    mul.s      $f4, $f2, $f18
    nop
    mul.s      $f5, $f0, $f18
    nop
    mul.s      $f6, $f2, $f19
    beql       $t5, $t0, .Lvertex_0
     mov.s      $f24, $f1
    beql       $t5, $t4, .Lvertex_2
     mov.s      $f30, $f1
    mov.s      $f27, $f1                            /* Vertex 1. */
    add.s      $f26, $f3, $f4
    sub.s      $f28, $f6, $f5
    j          func_150AC350
     addiu      $t5, $t5, 0x4
.Lvertex_0:
    add.s      $f23, $f3, $f4
    sub.s      $f25, $f6, $f5
    j          func_150AC350
     addiu      $t5, $t5, 0x4
.Lvertex_2:
    add.s      $f29, $f3, $f4
    jr         $ra
     sub.s      $f31, $f6, $f5
.size func_150AB1F0, . - func_150AB1F0

/* func_150AC3E4: look for an edge the falling actor can catch.
 *   Called from C as void func_150AC3E4(f32 x, f32 y, f32 z, actor, 0).
 *   Inputs:   as func_150AB1F0; the fifth argument has no effect here.
 *   Outputs:  when an edge is found, D_800CBDFC and D_800CBD90 (x and z to hang
 *             at) and the height and angle in D_800CBDF4 and D_800CBD94 (edge
 *             ahead) or D_800CBDF8 and D_800CBD98 (edge behind). The caller sets
 *             the two heights to -32768 before. The actor's entry in D_800CBDA0
 *             is 1 when an edge was found, else 0.
 *             The actor itself is not changed. C ignores $v0.
 *   Keeps, clobbers: as func_150AB1F0, whose exit restores the registers.
 *   A rising actor returns at once, with no frame and nothing written.
 */
.type func_150AC3E4, @function
.globl func_150AC3E4
func_150AC3E4:
    lw         $t0, ACTOR_Y_VELOCITY($a3)
    blez       $t0, .Lledge_begin                   /* Float bits: above 0 means rising. */
     nop
    jr         $ra
     nop
.Lledge_begin:
    addiu      $sp, $sp, -FRAME_SIZE
    lui        $t1, %hi(D_150AB40C)                 /* The four steps of this routine. */
    addiu      $t1, $t1, %lo(D_150AB40C)
    sw         $t1, HOOK_SETUP($sp)
    lui        $t1, %hi(D_150AB60C)
    addiu      $t1, $t1, %lo(D_150AB60C)
    sw         $t1, HOOK_START($sp)
    lui        $t1, %hi(D_150AC480)
    addiu      $t1, $t1, %lo(D_150AC480)
    sw         $t1, HOOK_TRIANGLE($sp)
    lui        $t1, %hi(func_150AC9B0)
    addiu      $t1, $t1, %lo(func_150AC9B0)
    sw         $t1, HOOK_FINISH($sp)
    lui        $at, (0x47800000 >> 16)              /* 65536.0: no edge yet. */
    mtc1       $at, $f0
    nop
    swc1       $f0, FRAME_BEST($sp)
    lui        $t0, %hi(D_800CC2D0)
    addiu      $t0, $t0, %lo(D_800CC2D0)
    subu       $t0, $a3, $t0
    addiu      $t1, $zero, ACTOR_SIZE
    div        $zero, $t0, $t1
    mflo       $t0
    nop
    nop
    sll        $t0, $t0, 1                          /* Index of the actor, times 2. */
    lui        $t1, %hi(D_800CBDA0)
    addiu      $t1, $t1, %lo(D_800CBDA0)
    addu       $t0, $t0, $t1
    sh         $zero, 0x0($t0)                      /* Nothing found yet. */
    lui        $t0, (SURFACE_LEDGE >> 16)
    sw         $t0, FRAME_SURFACE_MASK($sp)
    j          func_150AB228                        /* The shared body. */
     nop
/* D_150AC480: HOOK_TRIANGLE of func_150AC3E4. Here the box stands at the current x
 * and z, at the middle height of the move, and -z is the way the actor faces.
 */
.globl D_150AC480
D_150AC480:
    lui        $t0, %hi(D_800DBE3C)
    lw         $t0, %lo(D_800DBE3C)($t0)
    sll        $t2, $s6, 3
    addu       $t0, $t0, $t2
    sll        $t2, $s6, 2
    addu       $t0, $t0, $t2
    lwc1       $f18, FRAME_SIN($sp)
    lwc1       $f19, FRAME_COS($sp)
    lui        $at, (0x3F000000 >> 16)              /* 0.5 */
    mtc1       $at, $f3
    lwc1       $f20, FRAME_POS_X($sp)
    lwc1       $f1, FRAME_POS_Y($sp)
    lwc1       $f22, FRAME_POS_Z($sp)
    lwc1       $f21, FRAME_PREV_Y($sp)
    add.s      $f21, $f21, $f1
    lwc1       $f0, FRAME_BOX_Y($sp)
    mul.s      $f21, $f21, $f3
    add.s      $f21, $f21, $f0
    jal        func_150AC344                        /* Vertices to box space, in $f23-$f31. */
     swc1       $f21, FRAME_MID_Y($sp)              /* Height of the box centre. */
    lwc1       $f0, FRAME_HALF_X($sp)
    lwc1       $f1, FRAME_HALF_Y($sp)
    lwc1       $f2, FRAME_HALF_Z($sp)
    jal        func_150AAA20                        /* $v0 = 0 when the triangle touches the box. */
     nop
    bnez       $v0, func_150AB6F0
     nop
    lui        $at, %hi(D_800CC210)                 /* The plane, as in func_150ABAA8. */
    lwc1       $f19, %lo(D_800CC210)($at)
    lui        $at, %hi(D_800CC214)
    lwc1       $f20, %lo(D_800CC214)($at)
    lui        $at, %hi(D_800CC218)
    lwc1       $f21, %lo(D_800CC218)($at)
    mul.s      $f0, $f19, $f19
    lui        $at, %hi(D_800CC21C)
    lwc1       $f22, %lo(D_800CC21C)($at)
    mul.s      $f1, $f20, $f20
    add.s      $f0, $f0, $f1
    mul.s      $f1, $f21, $f21
    add.s      $f5, $f0, $f1
    mtc1       $zero, $f18
    sqrt.s     $f6, $f5                             /* Length of n. */
    c.eq.s     $f6, $f18
    bc1t       func_150AB6F0
     lui        $at, %hi(D_8009F6F0 + 0x4)          /* The word after D_8009F6F0: 0.9. */
    lwc1       $f2, %lo(D_8009F6F0 + 0x4)($at)
    div.s      $f1, $f20, $f6                       /* y part of the unit normal. */
    c.ole.s    $f1, $f2
    bc1t       func_150AB6F0                        /* Not level enough: next triangle. */
     nop
/* Height of the plane at the box axis. It must be more than 64 above the
 * current position and less than 65 above the previous one.
 */
    div.s      $f0, $f22, $f20
    lwc1       $f1, FRAME_PREV_Y($sp)
    lwc1       $f2, FRAME_POS_Y($sp)
    sub.s      $f1, $f1, $f2                        /* What the actor has dropped. */
    lui        $at, (0x3F000000 >> 16)              /* 0.5 */
    mtc1       $at, $f2
    mul.s      $f1, $f1, $f2                        /* Half of the drop. */
    lwc1       $f2, FRAME_BOX_Y($sp)
    add.s      $f0, $f0, $f2
    lwc1       $f3, FRAME_LEDGE_ABOVE($sp)
    lwc1       $f4, FRAME_LEDGE_LIMIT($sp)
    add.s      $f2, $f0, $f1                        /* Height above the current position. */
    c.ole.s    $f2, $f3
    bc1t       func_150AB6F0
     sub.s      $f2, $f0, $f1                       /* Height above the previous position. */
    c.ult.s    $f2, $f4
    bc1f       func_150AB6F0
     nop
/* One pass per edge, 0 to 1, 1 to 2, 2 to 0, seen from above. Keeps the edge
 * that comes nearest the box axis. $f15 = its squared distance.
 */
    addiu      $t0, $zero, 0x1                      /* 1 until an edge has been kept. */
    addiu      $t1, $zero, 0x0                      /* Number of the edge. */
    lui        $at, (0x40800000 >> 16)              /* 4.0 */
    mtc1       $at, $f13
    lui        $at, (0x3F800000 >> 16)              /* 1.0 */
    mtc1       $at, $f14
.Lledge_edge:
    bnez       $t1, .Lledge_edge_1
     nop
    mov.s      $f2, $f23                            /* $f2, $f3 = x', z' of one end; $f4, $f5 = the other. */
    mov.s      $f3, $f25
    mov.s      $f4, $f26
    mov.s      $f5, $f28
    j          func_150AC5FC
     nop
.Lledge_edge_1:
    addiu      $at, $zero, 0x1
    bne        $t1, $at, .Lledge_edge_2
     nop
    mov.s      $f2, $f26
    mov.s      $f3, $f28
    mov.s      $f4, $f29
    mov.s      $f5, $f31
    j          func_150AC5FC
     nop
.Lledge_edge_2:
    mov.s      $f2, $f29
    mov.s      $f3, $f31
    mov.s      $f4, $f23
    mov.s      $f5, $f25
/* func_150AC5FC: skip an edge under 4 long in both x' and z', except the last
 * one when none has been kept.
 */
.globl func_150AC5FC
func_150AC5FC:
    sub.s      $f6, $f4, $f2
    abs.s      $f0, $f6
    c.ult.s    $f0, $f13
    bc1f       .Lledge_line
     nop
    sub.s      $f1, $f5, $f3
    abs.s      $f1, $f1
    c.ult.s    $f1, $f13
    bc1f       .Lledge_line
     nop
    beqz       $t0, .Lledge_edge_next
     slti       $at, $t1, 0x2
    bnez       $at, .Lledge_edge_next
     nop
/* The edge's line as z' = slope*x' + intercept ($f7, $f8), and the point of
 * the line nearest the axis ($f9, $f10).
 */
.Lledge_line:
    c.eq.s     $f6, $f18
    bc1f       .Lline_not_along_z
     mov.s      $f9, $f4
    mtc1       $zero, $f10                          /* Constant x': the nearest point is (x', 0). */
    lui        $at, %hi(D_8009F6F8)
    lwc1       $f7, %lo(D_8009F6F8)($at)            /* 90000 stands for an endless slope. */
    j          func_150AC694
     mov.s      $f8, $f9                            /* The intercept slot gets x' here. */
.Lline_not_along_z:
    sub.s      $f7, $f5, $f3
    div.s      $f7, $f7, $f6                        /* Slope. */
    c.eq.s     $f7, $f18
    bc1f       .Lline_sloping
     mov.s      $f8, $f5
    mtc1       $zero, $f9                           /* Constant z': the nearest point is (0, z'). */
    j          func_150AC694
     mov.s      $f10, $f5
.Lline_sloping:
    mul.s      $f8, $f7, $f2
    sub.s      $f8, $f3, $f8                        /* Intercept. */
    mul.s      $f0, $f7, $f7
    neg.s      $f9, $f8
    mul.s      $f9, $f9, $f7
    add.s      $f0, $f0, $f14
    div.s      $f9, $f9, $f0                        /* x' = -intercept*slope / (1 + slope^2) */
    div.s      $f10, $f8, $f0                       /* z' = intercept / (1 + slope^2) */
/* func_150AC694: hold the nearest point between the two ends, first by x', then
 * by z'. $f11, $f12 keep the point of the endless line.
 */
.globl func_150AC694
func_150AC694:
    mov.s      $f11, $f9
    mov.s      $f12, $f10
    c.ole.s    $f2, $f4
    bc1t       .Lclamp_x_low                        /* Put the end with the lower x' first. */
     mov.s      $f0, $f2
    mov.s      $f2, $f4
    mov.s      $f4, $f0
    mov.s      $f0, $f3
    mov.s      $f3, $f5
    mov.s      $f5, $f0
.Lclamp_x_low:
    c.ole.s    $f2, $f9
    bc1t       .Lclamp_x_high
     nop
    mov.s      $f9, $f2
    j          func_150AC738
     mov.s      $f10, $f3
.Lclamp_x_high:
    c.ult.s    $f4, $f9
    bc1f       .Lclamp_z_order
     nop
    mov.s      $f9, $f4
    j          func_150AC738
     mov.s      $f10, $f5
.Lclamp_z_order:
    c.ole.s    $f3, $f5
    bc1t       .Lclamp_z_low                        /* Put the end with the lower z' first. */
     mov.s      $f0, $f2
    mov.s      $f2, $f4
    mov.s      $f4, $f0
    mov.s      $f0, $f3
    mov.s      $f3, $f5
    mov.s      $f5, $f0
.Lclamp_z_low:
    c.ole.s    $f3, $f10
    bc1t       .Lclamp_z_high
     nop
    mov.s      $f9, $f2
    j          func_150AC738
     mov.s      $f10, $f3
.Lclamp_z_high:
    c.ult.s    $f5, $f10
    bc1f       func_150AC738
     nop
    mov.s      $f9, $f4
    mov.s      $f10, $f5
/* func_150AC738: keep this edge if it is the first or the nearest. */
.globl func_150AC738
func_150AC738:
    mul.s      $f0, $f9, $f9
    nop
    mul.s      $f16, $f10, $f10
    add.s      $f0, $f0, $f16                       /* Squared distance from the axis. */
    bnez       $t0, .Lledge_keep
     c.ult.s    $f0, $f15
    bc1f       .Lledge_edge_next
     nop
.Lledge_keep:
    swc1       $f11, FRAME_FOOT_X($sp)
    swc1       $f12, FRAME_FOOT_Z($sp)
    mov.s      $f15, $f0
    swc1       $f7, FRAME_SLOPE($sp)
    swc1       $f8, FRAME_INTERCEPT($sp)
    addiu      $t0, $zero, 0x0                      /* An edge has been kept. */
    swc1       $f2, FRAME_END_A($sp)
    swc1       $f4, FRAME_END_B($sp)
.Lledge_edge_next:
    addiu      $at, $zero, 0x2
    bne        $t1, $at, .Lledge_edge
     addiu      $t1, $t1, 0x1
/* Is it nearer than the best of the earlier triangles? The tests that follow can
 * still refuse it, but FRAME_BEST is already lowered.
 */
    lwc1       $f0, FRAME_BEST($sp)
    c.ult.s    $f15, $f0
    bc1f       func_150AB6F0
     nop
    swc1       $f15, FRAME_BEST($sp)
    lwc1       $f16, FRAME_END_A($sp)
    lwc1       $f9, FRAME_END_B($sp)
/* The two ends must lie on different sides of the line straight ahead: one x'
 * above 0 and one below.
 */
    addiu      $t0, $zero, 0x0
    mtc1       $zero, $f0
    c.ule.s    $f16, $f0
    bc1fl      .Lends_below
     ori        $t0, $t0, 0x1                       /* One end is above 0. */
    c.ule.s    $f9, $f0
    bc1fl      .Lends_below
     ori        $t0, $t0, 0x1
.Lends_below:
    neg.s      $f0, $f0                             /* Minus zero. */
    c.olt.s    $f16, $f0
    bc1tl      .Lends_done
     ori        $t0, $t0, 0x2                       /* One end is below 0. */
    c.olt.s    $f9, $f0
    bc1tl      .Lends_done
     ori        $t0, $t0, 0x2
.Lends_done:
    addiu      $at, $zero, 0x3
    bne        $t0, $at, func_150AB6F0              /* The edge does not cross the way ahead. */
     lwc1       $f7, FRAME_SLOPE($sp)
    lwc1       $f8, FRAME_INTERCEPT($sp)
    abs.s      $f0, $f7
    lui        $at, (0x40800000 >> 16)              /* 4.0 */
    mtc1       $at, $f16
    c.ult.s    $f0, $f16
    bc1f       func_150AB6F0                        /* Slope of 4 or more: the edge runs too much along the way ahead. */
     c.eq.s     $f20, $f18
    bc1t       func_150AB6F0
     lui        $at, (0x42580000 >> 16)             /* 54.0 */
    mtc1       $at, $f0
    lwc1       $f16, FRAME_MID_Y($sp)
/* $f24 = height to report: the plane at the axis, in world space, less 54. */
    div.s      $f24, $f22, $f20
    sub.s      $f0, $f16, $f0
    add.s      $f24, $f24, $f0
/* Where to hang: on the line through the axis square to the edge, at a distance
 * of 21 (the root of 441) from the edge's line. With m = slope and (x0, z0) = the
 * nearest point, a point (-m*t, t) of that line is 21 from it when
 *   (1 + m^2)*t^2 + 2*(m*x0 - z0)*t + (x0^2 + z0^2 - 441) = 0.
 */
    mul.s      $f0, $f7, $f7
    lui        $at, (0x3F800000 >> 16)
    mtc1       $at, $f2
    lui        $at, (0x40000000 >> 16)
    mtc1       $at, $f3
    add.s      $f2, $f2, $f0                        /* A = 1 + m^2 */
    lwc1       $f0, FRAME_FOOT_X($sp)
    lwc1       $f16, FRAME_FOOT_Z($sp)
    mul.s      $f9, $f7, $f0
    sub.s      $f9, $f9, $f16
    mul.s      $f3, $f3, $f9                        /* B */
    nop
    mul.s      $f0, $f0, $f0
    lui        $at, %hi(D_8009F6FC)                 /* 441.0 */
    lwc1       $f4, %lo(D_8009F6FC)($at)
    mul.s      $f16, $f16, $f16
    sub.s      $f4, $f0, $f4
    add.s      $f4, $f4, $f16                       /* C */
    mul.s      $f0, $f3, $f3
    lui        $at, (0x40800000 >> 16)              /* 4.0 */
    mtc1       $at, $f6
    mul.s      $f6, $f6, $f2
    nop
    mul.s      $f6, $f6, $f4
    sub.s      $f6, $f0, $f6                        /* B^2 - 4*A*C */
    c.ule.s    $f6, $f18
    bc1f       .Lhang_root
     nop
    mtc1       $zero, $f6                           /* Not below 0. */
.Lhang_root:
    sqrt.s     $f6, $f6
    c.ule.s    $f8, $f18
    bc1fl      .Lhang_solve                         /* Take the solution on the actor's side: */
     neg.s      $f6, $f6                            /* the smaller t when the edge is behind (intercept above 0). */
.Lhang_solve:
    sub.s      $f6, $f6, $f3
    lui        $at, (0x40000000 >> 16)
    mtc1       $at, $f13
    mul.s      $f13, $f13, $f2
    div.s      $f13, $f6, $f13                      /* t, the z' of the point ... */
    neg.s      $f12, $f7
    mul.s      $f12, $f12, $f13                     /* ... and its x'. */
    lwc1       $f0, FRAME_SIN($sp)                  /* Back to world space, from the actor's position. */
    lwc1       $f16, FRAME_COS($sp)
    mul.s      $f10, $f12, $f16
    nop
    mul.s      $f9, $f13, $f0
    sub.s      $f10, $f10, $f9
    mul.s      $f11, $f12, $f0
    nop
    mul.s      $f9, $f13, $f16
    add.s      $f11, $f11, $f9
    lw         $t1, FRAME_ACTOR($sp)
    lwc1       $f0, ACTOR_X($t1)
    lwc1       $f16, ACTOR_Z($t1)
    add.s      $f10, $f10, $f0
    add.s      $f11, $f11, $f16
    lui        $at, %hi(D_800CBDFC)
    swc1       $f10, %lo(D_800CBDFC)($at)
    lui        $at, %hi(D_800CBD90)
    swc1       $f11, %lo(D_800CBD90)($at)
    lui        $at, (0x3F800000 >> 16)              /* 1.0 */
    mtc1       $at, $f12
    jal        func_150484A0                        /* Angle whose tangent is 1/slope, in radians. */
     mov.s      $f14, $f7
    lui        $at, %hi(D_8009F700)
    lwc1       $f1, %lo(D_8009F700)($at)            /* 180/pi: to degrees. */
    lui        $at, (0x42B40000 >> 16)              /* 90.0 */
    mtc1       $at, $f2
    mul.s      $f0, $f0, $f1
    sub.s      $f0, $f0, $f2
    lw         $t0, FRAME_INTERCEPT($sp)            /* Sign of the intercept: below 0 is ahead of the actor. */
    bgez       $t0, .Lledge_behind
     lui        $at, %hi(D_800CBDF4)
    swc1       $f24, %lo(D_800CBDF4)($at)           /* Edge ahead: height, and angle relative to the actor's yaw. */
    lui        $at, %hi(D_800CBD94)
    swc1       $f0, %lo(D_800CBD94)($at)
    j          func_150AC964
     nop
.Lledge_behind:
    lui        $at, %hi(D_800CBDF8)                 /* Edge behind: height, and angle relative to the actor's yaw. */
    swc1       $f24, %lo(D_800CBDF8)($at)
    lui        $at, %hi(D_800CBD98)
    swc1       $f0, %lo(D_800CBD98)($at)
/* func_150AC964: note in D_800CBDA0 that the actor has found an edge. $t2 is first
 * set to the placed object's index + 1, or 0 without one, but it is then
 * overwritten with 1 and the object is lost. C reads the entry as index + 1.
 */
.globl func_150AC964
func_150AC964:
    beql       $s1, $zero, .Lledge_found
     addiu      $t2, $zero, 0x0
    lw         $t2, FRAME_OBJECT($sp)
    addiu      $t2, $t2, 0x1
.Lledge_found:
    lui        $t0, %hi(D_800CC2D0)
    addiu      $t0, $t0, %lo(D_800CC2D0)
    lw         $t1, FRAME_ACTOR($sp)
    subu       $t0, $t1, $t0
    addiu      $t1, $zero, ACTOR_SIZE
    div        $zero, $t0, $t1
    mflo       $t0
    sll        $t0, $t0, 1
    lui        $t1, %hi(D_800CBDA0)
    addiu      $t1, $t1, %lo(D_800CBDA0)
    addu       $t0, $t0, $t1
    addiu      $t2, $zero, 0x1                      /* Replaces the index. */
    sh         $t2, 0x0($t0)
    j          func_150AB6F0                        /* Next triangle: a nearer edge may follow. */
     nop
.size func_150AC3E4, . - func_150AC3E4

/* func_150AC9B0: HOOK_FINISH of func_150AC3E4. Leaves by the shared exit without
 * writing a position to the actor.
 *   Inputs:   $sp = the shared frame; reached only through func_150AC2A0.
 *   Outputs:  $v0 = FRAME_RESULT, which func_150AC3E4 leaves at 0.
 *   Keeps, clobbers: the exit restores what the body saved.
 *   Has no jr $ra of its own: func_150AC2D8 returns to func_150AC3E4's caller.
 */
.type func_150AC9B0, @function
.globl func_150AC9B0
func_150AC9B0:
    j          func_150AC2D8
     nop
.size func_150AC9B0, . - func_150AC9B0

/* Original alignment. */
    nop
    nop

/* The unit's .rodata, 0x8009F6F0-0x8009F704 and padding to 0x8009F710. The code above loads
 * each constant with lwc1 at one place. The integrated link checks that
 * this section is 0x20 bytes. */
.section .rodata
.balign 4
.globl D_8009F6F0
D_8009F6F0:
    .float 0.017453292                          /* pi/180, degrees to radians; func_150AB540 loads it at 0x150AB614. */
    .float 0.9                                  /* 0.9; func_150AC3E4 loads it at 0x150AC534. */
.globl D_8009F6F8
D_8009F6F8:
    .float 90000.0                              /* 90000, which stands for an endless slope; func_150AC5FC loads it at 0x150AC648. */
.globl D_8009F6FC
D_8009F6FC:
    .float 441.0                                /* 441; func_150AC738 loads it at 0x150AC858. */
.globl D_8009F700
D_8009F700:
    .float 57.29578                             /* 180/pi, radians to degrees; func_150AC738 loads it at 0x150AC920. */
.balign 16
