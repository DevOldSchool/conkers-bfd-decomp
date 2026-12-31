/* US game: triangle hit by a ray, over the level's triangle tree and the
 * placed objects. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One original object, ROM-relative 0xAC9C0:0xAD770, two routines:
 *
 *   func_150AC9C0  cast a ray; called from C, returns 1 with the hit it chose
 *   func_150AD364  test the ray against one triangle; internal, private registers
 *
 * How the search runs:
 *   1. Table set 0 (built by func_15003668 from the level's model 0) is
 *      searched leaf by leaf through a quadtree over x and z, approximately
 *      in the order the ray crosses the leaves. The walk stops after the
 *      first leaf that gives a hit, so a nearer triangle listed only in a
 *      later leaf is not tested. Set 1, built from the level's model 3, is
 *      not searched here.
 *   2. Table set 2 (the placed objects) is searched next, hit or no hit. An
 *      object has all its triangles tested when the ray meets a sphere of
 *      radius max(width, depth) at the object's position. A triangle
 *      replaces the earlier hit only when it is nearer.
 *   Before a triangle is tested exactly, its x,z box is tested against the
 *   ray's line seen from above.
 *
 * func_1510F800(n) copies entry n of five tables into the "current set"
 * globals D_800DBE3C, D_800DBE40, D_800DBE44, D_800DBE48 and D_800DBE4C
 * and records n (its body is func_150A49F4). On return set 2 is current,
 * except when a zero direction returned early with set 0 current.
 *
 * Registers shared by the two routines:
 *   $f20-$f22  ray direction x, y, z, scaled to length 65536
 *   $f23-$f25  ray origin x, y, z
 *   $f26, $f27 slope and intercept of the ray's line in the x,z plane:
 *              minor = $f26 * major + $f27. The major axis is x when
 *              |dir x| > |dir z| ($s3 = 1), else z ($s3 = 0)
 *   $f28       distance of the nearest hit so far, at first the limit
 *   $f29-$f31  nearest hit point x, y, z
 *   $f0        0.0
 *   $s0        0 no hit, 1 hit in set 0, 2 hit in a placed object
 *   $s5        triangle record of the nearest hit
 *   $s6        placed object index of the nearest hit, -1 for set 0
 *   $s7        triangle index of the nearest hit
 *   $fp        added to every vertex pointer of a triangle: 0 for set 0,
 *              the object's vertex buffer for set 2
 *   $t2        index of the triangle being tested
 * $s3 above, and $s1 and $s2 as given at func_150AC9C0, have those meanings
 * only until the placed objects' triangles are tested. There $s1 is the end of
 * the object list, $s2 the object and $s3 one past its last triangle. $t2 is
 * the object while the spheres are tested.
 *
 * Data (names kept from the reference; layouts read from this code and from
 * the matched C in game_2DF70.c and game_30E90.c):
 *   D_800DBE3C  current set: triangle records, three vertex pointers each. In
 *               set 2 they are offsets from the object's vertex buffer
 *   D_800DBE40  current set: s16 x min, z min, x max, z max per triangle
 *   D_800DBE44  current set: s16 y min, y max per triangle
 *   D_800DBE08  tree roots, one per set; only set 0's is used here
 *   D_800DBE5C  one word of surface flags per triangle of set 0
 *   D_800DBEF0  number of placed objects
 *   D_800DBEF4  placed objects, 0xA0 bytes each (PlacedObject in types.h)
 *   D_800DBEF8  vertex buffer pointer per placed object
 *   D_800D37E0  halfword list that receives the candidate object indices
 *
 * A tree node is 14 bytes and links are byte offsets from the node itself.
 * A leaf (first child link 0) is followed by its triangle list, built by
 * func_15002008:
 *   byte 0          end of the list
 *   byte 0x01-0x7F  index = previous index + byte
 *   byte 0x80-0xFF  index = (byte & 0x7F) << 8 | next byte
 *
 * Do not change: the delay slots, several of which are themselves branch
 * targets (the instruction is one branch's delay slot and another's target);
 * the nops after mul.s; and the trapping add at 0x150ACEF4, as in the
 * original.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Stack frame of func_150AC9C0. */
.equ FRAME,            0x70
.equ SAVED_S0,         0x10
.equ SAVED_S1,         0x14
.equ SAVED_S2,         0x18
.equ SAVED_S3,         0x1C
.equ SAVED_S4,         0x20
.equ SAVED_S5,         0x24
.equ SAVED_S6,         0x28
.equ SAVED_S7,         0x2C
.equ SAVED_FP,         0x30
.equ SAVED_GP,         0x34
.equ SAVED_F20,        0x38
.equ SAVED_F21,        0x3C
.equ SAVED_F22,        0x40
.equ SAVED_F23,        0x44
.equ SAVED_F24,        0x48
.equ SAVED_F25,        0x4C
.equ SAVED_F26,        0x50
.equ SAVED_F27,        0x54
.equ SAVED_F28,        0x58
.equ SAVED_F29,        0x5C
.equ SAVED_F30,        0x60
.equ SAVED_F31,        0x64
.equ SAVED_RA,         0x68

/* Stack arguments of func_150AC9C0, seen from inside its frame. */
.equ ARG_DIR_Y,        0x80            /* f32 */
.equ ARG_DIR_Z,        0x84            /* f32 */
.equ ARG_OUT_TRI,      0x88            /* receives the triangle record's address */
.equ ARG_OUT_VERTS,    0x8C            /* receives nine s16: x, y, z of the three vertices */
.equ ARG_OUT_X,        0x90            /* f32 * */
.equ ARG_OUT_Y,        0x94            /* f32 * */
.equ ARG_OUT_Z,        0x98            /* f32 * */
.equ ARG_OUT_DIST,     0x9C            /* f32 * */
.equ ARG_OUT_OBJECT,   0xA0            /* s32 *: placed object index or -1 */
.equ ARG_OUT_SURFACE,  0xA4            /* receives the triangle's word of surface flags */
.equ ARG_MAX_DIST,     0xA8            /* f32 distance limit, 0.0 for none */

/* Tree node. */
.equ NODE_NEXT,        0x4             /* s16 offset to the next sibling, 0 = last */
.equ NODE_HALF_SIZE,   0x6             /* u16 half the side of the square */
.equ NODE_CENTRE_X,    0x8             /* s16 */
.equ NODE_CENTRE_Z,    0xA             /* s16 */
.equ NODE_CHILD,       0xC             /* s16 offset to the first child, 0 = leaf */
.equ NODE_SIZE,        0xE             /* a leaf's triangle list starts here */
.equ LIST_WIDE,        0x80            /* list byte: a two-byte index */
.equ LIST_WIDE_MASK,   0x7F

/* Triangle tables. */
.equ TRI_V0,           0x0
.equ TRI_V1,           0x4
.equ TRI_V2,           0x8
.equ TRI_SIZE,         0xC
.equ VTX_X,            0x0             /* s16 */
.equ VTX_Y,            0x2             /* s16 */
.equ VTX_Z,            0x4             /* s16 */
.equ VTX_OUT_SIZE,     0x6
.equ BOX_X_MIN,        0x0
.equ BOX_Z_MIN,        0x2
.equ BOX_X_MAX,        0x4
.equ BOX_Z_MAX,        0x6
.equ BOX_MIN,          0x0             /* either axis, from a base moved to that axis */
.equ BOX_MAX,          0x4
.equ BOX_AXIS_STEP,    0x2             /* from the x fields to the z fields */
.equ YRANGE_MIN,       0x0
.equ YRANGE_MAX,       0x2

/* Placed object. */
.equ OBJ_X,            0x10            /* s16 */
.equ OBJ_Y,            0x12
.equ OBJ_Z,            0x14
.equ OBJ_MATERIAL,     0x40            /* surface flags used when there is no table */
.equ OBJ_MATERIALS,    0x44            /* table of surface flags per triangle, or 0 */
.equ OBJ_FLAGS,        0x4F            /* u8 */
.equ OBJ_WIDTH,        0x50            /* u16 */
.equ OBJ_DEPTH,        0x52            /* u16 */
.equ OBJ_TRI_COUNT,    0x56            /* u16 */
.equ OBJ_FIRST_TRI,    0x58            /* u16 */
.equ OBJ_DISABLED,     0x6E            /* u8 */
.equ OBJ_SIZE,         0xA0
.equ OBJ_FLAGS_60,     0x60
.equ OBJ_FLAGS_20,     0x20            /* the value of those two bits that is skipped */

.equ SET_LEVEL,        0
.equ SET_OBJECTS,      2
.equ HIT_LEVEL,        1
.equ HIT_OBJECT,       2
.equ ALL_CORNERS,      4

/* Single-precision constants, loaded by their bit patterns. */
.equ F32_2,            0x40000000
.equ F32_4,            0x40800000
.equ F32_10,           0x41200000
.equ F32_65536,        0x47800000
.equ F32_0_0001,       0x38D1B717



/* func_150AC9C0: find a triangle that a ray hits: the nearest hit among the
 * first leaf that gives one, then any nearer object hit.
 *   Called from C as
 *     s32 func_150AC9C0(f32 x, f32 y, f32 z, f32 dx, f32 dy, f32 dz,
 *                       void *triangle, s16 *vertices, f32 *hitX, f32 *hitY,
 *                       f32 *hitZ, f32 *distance, s32 *object,
 *                       void *surface, f32 maxDistance)
 *   Inputs:   $f12, $f14, $a2 = ray origin x, y, z ($a2 holds an f32);
 *             $a3, 0x10($sp), 0x14($sp) = direction x, y, z (f32s), of any
 *             length: the hit may lie beyond origin + direction;
 *             0x18($sp)-0x34($sp) = the eight output pointers above, each may
 *             be 0; 0x38($sp) = distance limit, 0.0 for none.
 *   Outputs:  $v0 = 1 on a hit, else 0 and no output is written. The distance
 *             is in world units, measured from the origin.
 *             When objects pass the sphere test, their indices are written to
 *             D_800D37E0 (u16[40] in globals.h; the number is not checked),
 *             and func_150A44F0 can write D_800DBEF8 (and allocate),
 *             D_800DBEFC and set 2's box tables (D_800DBE40, D_800DBE44).
 *   Keeps:    $s0-$s7, $gp, $fp, $sp, $ra, $f20-$f31.
 *   Clobbers: the other integer registers but $k0 and $k1, HI, LO, $f0-$f19.
 *   The code relies on func_1510F800 leaving $a3 alone (direction x's bits,
 *   tested after the call); the origin and direction x are in callee-saved
 *   float registers by then.
 *   In the leaf walk $s1 = 1 when dir x >= 0 and $s2 = 1 when dir z < 0
 *   (opposite senses).
 *
 *   Surface flags of an object hit are read through $gp, which holds the
 *   object only when the vertex output was also asked for; with a surface
 *   pointer and no vertex pointer, $gp is still the last triangle record that
 *   func_150AD364 looked at.
 */
.type func_150AC9C0, @function
.globl func_150AC9C0
func_150AC9C0:
    addiu      $sp, $sp, -FRAME
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S1($sp)
    sw         $s2, SAVED_S2($sp)
    sw         $s3, SAVED_S3($sp)
    sw         $s4, SAVED_S4($sp)
    sw         $s5, SAVED_S5($sp)
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    sw         $fp, SAVED_FP($sp)
    sw         $gp, SAVED_GP($sp)
    swc1       $f20, SAVED_F20($sp)
    swc1       $f21, SAVED_F21($sp)
    swc1       $f22, SAVED_F22($sp)
    swc1       $f23, SAVED_F23($sp)
    swc1       $f24, SAVED_F24($sp)
    swc1       $f25, SAVED_F25($sp)
    swc1       $f26, SAVED_F26($sp)
    swc1       $f27, SAVED_F27($sp)
    swc1       $f28, SAVED_F28($sp)
    swc1       $f29, SAVED_F29($sp)
    swc1       $f30, SAVED_F30($sp)
    swc1       $f31, SAVED_F31($sp)
    sw         $ra, SAVED_RA($sp)
    mtc1       $a2, $f25                            /* Origin z, passed in an integer register. */
    mtc1       $a3, $f20                            /* Direction x, likewise. */
    mov.s      $f23, $f12                           /* Origin x. */
    mov.s      $f24, $f14                           /* Origin y. */
    jal        func_1510F800
     addiu      $a0, $zero, SET_LEVEL
    mtc1       $zero, $f0
    lwc1       $f21, ARG_DIR_Y($sp)                 /* Direction y. */
    lwc1       $f22, ARG_DIR_Z($sp)                 /* Direction z. */
    addiu      $fp, $zero, 0x0                      /* Set 0's vertex pointers are addresses already. */
/* A direction of (+0.0, 0, 0) returns 0. x is tested by its bits, so -0.0 is not
 * caught; y and z are tested as floats.
 */
    bnez       $a3, .Lcast_normalise                /* $a3 is still direction x. */
     c.eq.s     $f21, $f0
    bc1f       .Lcast_normalise
     c.eq.s     $f22, $f0
    bc1t       .Lcast_return                        /* Zero direction: return 0. */
     or         $v0, $zero, $zero
/* Scale the direction to length 65536. */
.Lcast_normalise:
    mul.s      $f1, $f20, $f20
    or         $s0, $zero, $zero                    /* No hit yet. */
    mul.s      $f2, $f21, $f21
    add.s      $f1, $f1, $f2
    mul.s      $f2, $f22, $f22
    add.s      $f1, $f1, $f2
    lui        $at, (F32_65536 >> 16)
    mtc1       $at, $f2
    sqrt.s     $f1, $f1
    div.s      $f1, $f2, $f1                        /* 65536 / length. */
    mul.s      $f20, $f20, $f1
    addiu      $s6, $zero, -0x1                     /* Hit object: none. */
    mul.s      $f21, $f21, $f1
    nop
    mul.s      $f22, $f22, $f1
    c.ult.s    $f20, $f0                            /* Direction x negative? */
    bc1fl      .Lcast_sign_z
     addiu      $s1, $zero, 0x1                     /* $s1 = 1: toward +x (or no x movement). */
    addiu      $s1, $zero, 0x0                      /* $s1 = 0: toward -x. */
.Lcast_sign_z:
    c.ult.s    $f22, $f0                            /* Direction z negative? */
    bc1fl      .Lcast_line
     addiu      $s2, $zero, 0x0                     /* $s2 = 0: toward +z (or no z movement). */
    addiu      $s2, $zero, 0x1                      /* $s2 = 1: toward -z. */
/* The ray's line seen from above, as minor = slope * major + intercept. The
 * slope uses (origin + direction) - origin, so it has that sum's rounding.
 */
.Lcast_line:
    add.s      $f1, $f23, $f20
    add.s      $f2, $f25, $f22
    abs.s      $f3, $f20
    abs.s      $f4, $f22
    lui        $t0, (F32_0_0001 >> 16)
    c.ole.s    $f3, $f4                             /* |dir x| <= |dir z|: z is the major axis. */
    bc1t       .Lcast_major_z
     ori        $t0, $t0, (F32_0_0001 & 0xFFFF)
    addiu      $s3, $zero, 0x1                      /* x is the major axis. */
    sub.s      $f2, $f2, $f25                       /* Difference in z. */
    sub.s      $f1, $f1, $f23                       /* Difference in x. */
    c.eq.s     $f1, $f0
    bc1tl      .Lcast_slope_x
     mtc1       $t0, $f1                            /* Zero divisor: use 0.0001. */
.Lcast_slope_x:
    div.s      $f26, $f2, $f1                       /* Slope dz/dx. */
    mul.s      $f27, $f26, $f23
    j          func_150ACB28
     sub.s      $f27, $f25, $f27                    /* Intercept: origin z - slope * origin x. */
.Lcast_major_z:
    addiu      $s3, $zero, 0x0                      /* z is the major axis. */
    sub.s      $f2, $f2, $f25
    sub.s      $f1, $f1, $f23
    c.eq.s     $f2, $f0
    bc1tl      .Lcast_slope_z
     mtc1       $t0, $f2                            /* Zero divisor: use 0.0001. */
.Lcast_slope_z:
    div.s      $f26, $f1, $f2                       /* Slope dx/dz. */
    mul.s      $f27, $f26, $f25
    sub.s      $f27, $f23, $f27                     /* Intercept: origin x - slope * origin z. */
/* Both major-axis cases continue here with slope and intercept set: the distance limit. */
.globl func_150ACB28
func_150ACB28:
    lwc1       $f28, ARG_MAX_DIST($sp)              /* Nearest distance starts at the caller's limit. */
    c.eq.s     $f28, $f0
    bc1f       .Lcast_find_first_leaf
     lui        $at, (F32_65536 >> 16)
    mtc1       $at, $f1
    mul.s      $f28, $f1, $f1
    nop
    mul.s      $f28, $f28, $f1                      /* No limit given: 65536 cubed. */
/* Find the leaf that holds the origin. */
.Lcast_find_first_leaf:
    lui        $s4, %hi(D_800DBE08)
    lw         $s4, %lo(D_800DBE08)($s4)            /* Root of set 0's tree. */
/* Test one node: is the origin inside its square (edges included)? */
.globl func_150ACB50
func_150ACB50:
    lh         $t0, NODE_CENTRE_X($s4)
    lh         $t1, NODE_CENTRE_Z($s4)
    mtc1       $t0, $f2
    mtc1       $t1, $f3
    lhu        $t1, NODE_HALF_SIZE($s4)
    cvt.s.w    $f2, $f2
    mtc1       $t1, $f4
    cvt.s.w    $f3, $f3
    cvt.s.w    $f4, $f4
    sub.s      $f1, $f2, $f4                        /* Lower x edge. */
    c.ule.s    $f1, $f23
    bc1f       .Lcast_first_sibling
     add.s      $f1, $f2, $f4                       /* Upper x edge. */
    c.ule.s    $f23, $f1
    bc1f       .Lcast_first_sibling
     sub.s      $f1, $f3, $f4                       /* Lower z edge. */
    c.ule.s    $f1, $f25
    bc1f       .Lcast_first_sibling
     add.s      $f1, $f3, $f4                       /* Upper z edge. */
    c.ole.s    $f25, $f1
    bc1t       .Lcast_first_inside                  /* Inside. */
     nop
.Lcast_first_sibling:
    lh         $t0, NODE_NEXT($s4)                  /* Outside: try the next sibling. */
    beqz       $t0, .Lcast_first_none
     nop
    j          func_150ACB50
     addu       $s4, $s4, $t0
.Lcast_first_none:
    j          func_150ACBD8
     or         $s4, $zero, $zero                   /* No sibling left: no leaf. */
.Lcast_first_inside:
    lh         $t0, NODE_CHILD($s4)
    beqz       $t0, func_150ACBD8                   /* No children: this is the leaf. */
     nop
    j          func_150ACB50                        /* Go down to the first child. */
     addu       $s4, $s4, $t0
/* One leaf, $s4, or 0 when the walk is over: test every triangle in its list. */
.globl func_150ACBD8
func_150ACBD8:
    beqz       $s4, .Lcast_objects                  /* No leaf: on to the placed objects. */
     addiu      $t1, $s4, NODE_SIZE                 /* $t1 = start of the triangle list. */
    lui        $a2, %hi(D_800DBE40)
    lw         $a2, %lo(D_800DBE40)($a2)
/* $a2 = box table moved to the major axis, $a3 = moved to the minor axis. */
    or         $a3, $a2, $zero
    bnel       $s3, $zero, func_150ACBF8
     addiu      $a3, $a3, BOX_AXIS_STEP             /* Major x: minor is z. */
    addiu      $a2, $a2, BOX_AXIS_STEP              /* Major z: minor is x. */
/* Next entry of the triangle list. $t3 is the previous index. */
.globl func_150ACBF8
func_150ACBF8:
    lbu        $t2, 0x0($t1)
    addiu      $t1, $t1, 0x1
    beqz       $t2, .Lcast_leaf_done                /* End of the list. */
     andi       $t0, $t2, LIST_WIDE
    beql       $t0, $zero, .Lcast_have_index
     addu       $t2, $t2, $t3                       /* One byte: add it to the previous index. */
    andi       $t2, $t2, LIST_WIDE_MASK
    sll        $t2, $t2, 8                          /* Two bytes: the index itself. */
    lbu        $t0, 0x0($t1)
    addiu      $t1, $t1, 0x1
    addu       $t2, $t2, $t0
.Lcast_have_index:
    or         $t3, $t2, $zero                      /* Keep it for the next entry. */
/* Does the ray's line cross the triangle's x,z box? $t4 counts the corners
 * where slope * major + intercept - minor is not negative, $t5 the corners
 * looked at. The test stops as soon as two corners differ.
 */
    or         $t5, $zero, $zero
    or         $t4, $zero, $zero
    sll        $t0, $t2, 3                          /* Eight bytes per box. */
    addu       $t6, $a2, $t0
    addu       $t9, $a3, $t0
    lh         $t7, BOX_MIN($t6)                    /* Major axis minimum. */
    lh         $t8, BOX_MIN($t9)                    /* Minor axis minimum. */
    mtc1       $t7, $f3
    mtc1       $t8, $f4
    cvt.s.w    $f3, $f3
    cvt.s.w    $f4, $f4
    mul.s      $f5, $f26, $f3
    sub.s      $f2, $f27, $f4
    lh         $t8, BOX_MAX($t9)                    /* Minor axis maximum. */
    add.s      $f2, $f2, $f5                        /* Corner 1: major min, minor min. */
    mtc1       $t8, $f4
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_corner2
     addiu      $t4, $t4, 0x1                       /* Not negative. */
.Lcast_corner2:
    addiu      $t5, $t5, 0x1
    cvt.s.w    $f4, $f4
    add.s      $f2, $f5, $f27
    lh         $t7, BOX_MAX($t6)                    /* Major axis maximum. */
    sub.s      $f2, $f2, $f4                        /* Corner 2: major min, minor max. */
    mtc1       $t7, $f3
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_corner2_count
     addiu      $t4, $t4, 0x1
    beqz       $t4, .Lcast_corner3                  /* Both negative: go on. */
.Lcast_corner2_count:
     addiu      $t5, $t5, 0x1                       /* Also the delay slot of the branch above. */
    bne        $t4, $t5, .Lcast_box_done            /* One of each: the line crosses the box. */
.Lcast_corner3:
     cvt.s.w    $f3, $f3                            /* Also the delay slot of the branch above. */
    sub.s      $f1, $f27, $f4
    mul.s      $f5, $f26, $f3
    lh         $t8, BOX_MIN($t9)
    add.s      $f2, $f5, $f1                        /* Corner 3: major max, minor max. */
    mtc1       $t8, $f4
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_corner3_count
     addiu      $t4, $t4, 0x1
    beqz       $t4, .Lcast_corner4                  /* All three negative: go on. */
.Lcast_corner3_count:
     addiu      $t5, $t5, 0x1                       /* Also the delay slot of the branch above. */
    bne        $t4, $t5, .Lcast_box_done            /* Mixed: the line crosses the box. */
.Lcast_corner4:
     cvt.s.w    $f4, $f4                            /* Also the delay slot of the branch above. */
    add.s      $f2, $f5, $f27
    sub.s      $f2, $f2, $f4                        /* Corner 4: major max, minor min. */
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_box_done
     addiu      $t4, $t4, 0x1
.Lcast_box_done:
    beqz       $t4, func_150ACBF8                   /* All negative: the line misses the box. */
     addiu      $at, $zero, ALL_CORNERS
    beq        $t4, $at, func_150ACBF8              /* None negative: it misses the box. */
     nop
    jal        func_150AD364                        /* Exact test; sets $s0 on a nearer hit, keeps $a2, $a3, $t1-$t3. */
     nop
    j          func_150ACBF8
     nop
/* The leaf is finished. Without a hit, work out where the line leaves its
 * square and take a point 10 units further on, ($f3, $f4) = (x, z).
 */
.Lcast_leaf_done:
    bnez       $s0, .Lcast_objects                  /* A hit: no more leaves. */
     nop
    lh         $t0, NODE_CENTRE_X($s4)              /* $f5 = centre x. */
    lh         $t1, NODE_CENTRE_Z($s4)              /* $f6 = centre z. */
    mtc1       $t0, $f5
    lhu        $t0, NODE_HALF_SIZE($s4)             /* $f7 = half size. */
    mtc1       $t1, $f6
    mtc1       $t0, $f7
    cvt.s.w    $f5, $f5
    cvt.s.w    $f6, $f6
    lui        $at, (F32_10 >> 16)
    mtc1       $at, $f8                             /* $f8 = 10.0. */
    c.eq.s     $f20, $f0
    bc1f       .Lcast_exit_x_moves                  /* Direction x not zero. */
     cvt.s.w    $f7, $f7
/* No x movement: x stays the origin's, leave through a z side. A vertical ray
 * also comes here and is walked toward +z.
 */
    mov.s      $f3, $f23
    beqz       $s2, .Lcast_exit_plus_z
     addiu      $t3, $zero, 0x0                     /* $t3 = 0 z side, 1 x side; nothing tests it. */
    sub.s      $f4, $f6, $f7                        /* Toward -z: lower edge... */
    j          func_150ACE08
     sub.s      $f4, $f4, $f8                       /* ...less 10. */
.Lcast_exit_plus_z:
    add.s      $f4, $f6, $f7                        /* Toward +z: upper edge... */
    j          func_150ACE08
     add.s      $f4, $f4, $f8                       /* ...plus 10. */
.Lcast_exit_x_moves:
    c.eq.s     $f22, $f0
    bc1f       .Lcast_exit_both                     /* Direction z not zero. */
     mov.s      $f4, $f25                           /* No z movement: z stays the origin's. */
    beqz       $s1, .Lcast_exit_minus_x
     addiu      $t3, $zero, 0x1
    add.s      $f3, $f5, $f7                        /* Toward +x: upper edge... */
    j          func_150ACE08
     add.s      $f3, $f3, $f8                       /* ...plus 10. */
.Lcast_exit_minus_x:
    sub.s      $f3, $f5, $f7                        /* Toward -x: lower edge... */
    j          func_150ACE08
     sub.s      $f3, $f3, $f8                       /* ...less 10. */
/* Both move. Try the x side first. */
.Lcast_exit_both:
    bnel       $s1, $zero, .Lcast_exit_try_x
     add.s      $f3, $f5, $f7                       /* Toward +x: upper x edge. */
    sub.s      $f3, $f5, $f7                        /* Toward -x: lower x edge. */
.Lcast_exit_try_x:
    sub.s      $f9, $f3, $f23
    div.s      $f9, $f9, $f20                       /* Ray parameter at that edge. */
    mul.s      $f4, $f9, $f22
    add.s      $f4, $f4, $f25                       /* z there. */
    sub.s      $f1, $f6, $f7
    c.olt.s    $f4, $f1
    bc1t       .Lcast_exit_z_side                   /* Below the square: it leaves through a z side. */
     add.s      $f1, $f6, $f7
    c.ole.s    $f4, $f1
    bc1tl      .Lcast_exit_push                     /* Within the square: the x side is right. */
     addiu      $t3, $zero, 0x1
.Lcast_exit_z_side:
    addiu      $t3, $zero, 0x0
    bnel       $s2, $zero, .Lcast_exit_at_z
     sub.s      $f4, $f6, $f7                       /* Toward -z: lower z edge. */
    add.s      $f4, $f6, $f7                        /* Toward +z: upper z edge. */
.Lcast_exit_at_z:
    sub.s      $f9, $f4, $f25
    div.s      $f9, $f9, $f22                       /* Ray parameter at that edge. */
    mul.s      $f3, $f9, $f20
    add.s      $f3, $f3, $f23                       /* x there. */
/* Move the point 10 units on along both axes, by the signs of the direction. */
.Lcast_exit_push:
    bnel       $s1, $zero, .Lcast_exit_push_z
     add.s      $f3, $f3, $f8
    sub.s      $f3, $f3, $f8
.Lcast_exit_push_z:
    bnel       $s2, $zero, func_150ACE08
     sub.s      $f4, $f4, $f8
    add.s      $f4, $f4, $f8
/* All exit cases join here: ($f3, $f4) is a point just outside the finished leaf.
 * Find the leaf that holds it.
 */
.globl func_150ACE08
func_150ACE08:
    lwc1       $f1, ARG_MAX_DIST($sp)
    lui        $t4, %hi(D_800DBE08)
    lw         $t4, %lo(D_800DBE08)($t4)            /* $t4 = root of set 0's tree. */
    c.eq.s     $f1, $f0
    bc1t       .Lcast_next_node                     /* No distance limit. */
     nop
    sub.s      $f2, $f23, $f3
    mul.s      $f2, $f2, $f2
    sub.s      $f13, $f25, $f4
    mul.s      $f13, $f13, $f13
    add.s      $f2, $f2, $f13
    sqrt.s     $f2, $f2                             /* Distance to the point, in x and z only. */
    c.olt.s    $f2, $f1
    bc1t       .Lcast_next_node                     /* Still within the limit. */
     nop
    j          func_150ACEC4
     or         $t4, $zero, $zero                   /* Past it: no next leaf. */
/* Test one node, as above but for the new point. The leaf just finished is
 * passed over.
 */
.Lcast_next_node:
    lh         $t0, NODE_CENTRE_X($t4)
    lh         $t1, NODE_CENTRE_Z($t4)
    mtc1       $t0, $f10
    lhu        $t0, NODE_HALF_SIZE($t4)
    mtc1       $t1, $f11
    mtc1       $t0, $f12
    cvt.s.w    $f10, $f10
    cvt.s.w    $f11, $f11
    cvt.s.w    $f12, $f12
    beq        $t4, $s4, .Lcast_next_sibling        /* The finished leaf: treat as outside. */
     sub.s      $f1, $f10, $f12                     /* Lower x edge. */
    c.ule.s    $f1, $f3
    bc1f       .Lcast_next_sibling
     add.s      $f1, $f10, $f12                     /* Upper x edge. */
    c.ule.s    $f3, $f1
    bc1f       .Lcast_next_sibling
     sub.s      $f1, $f11, $f12                     /* Lower z edge. */
    c.ule.s    $f1, $f4
    bc1f       .Lcast_next_sibling
     add.s      $f1, $f11, $f12                     /* Upper z edge. */
    c.ole.s    $f4, $f1
    bc1t       .Lcast_next_inside                   /* Inside. */
.Lcast_next_sibling:
     lh         $t0, NODE_NEXT($t4)                 /* Outside: next sibling. Also the delay slot of the branch above. */
    bnez       $t0, .Lcast_next_node
     addu       $t4, $t4, $t0
    j          func_150ACEC4
     addiu      $t4, $zero, 0x0                     /* No sibling left: outside the tree. */
.Lcast_next_inside:
    lh         $t0, NODE_CHILD($t4)
    bnez       $t0, .Lcast_next_node                /* Has children: go down to the first. */
     addu       $t4, $t4, $t0
/* $t4 = the next leaf, or 0. */
.globl func_150ACEC4
func_150ACEC4:
    j          func_150ACBD8
     or         $s4, $t4, $zero
/* Second part: placed objects. Collect those whose sphere the ray meets. */
.Lcast_objects:
    jal        func_1510F800
     addiu      $a0, $zero, SET_OBJECTS
    lui        $t3, %hi(D_800DBEF0)
    lw         $t3, %lo(D_800DBEF0)($t3)
    addiu      $t0, $zero, OBJ_SIZE
    mult       $t3, $t0
    lui        $t2, %hi(D_800DBEF4)
    lw         $t2, %lo(D_800DBEF4)($t2)
    mtc1       $zero, $f0
    mflo       $t3                                  /* Object count * object size. */
    add        $t3, $t3, $t2                        /* $t3 = end of the objects; trapping add. */
    beq        $t2, $t3, .Lcast_results             /* No objects. */
     addiu      $t4, $zero, OBJ_FLAGS_20
    lui        $t5, %hi(D_800D37E0)
    addiu      $t5, $t5, %lo(D_800D37E0)            /* $t5 = where the next index is stored. */
    mul.s      $f8, $f20, $f20
    lui        $at, (F32_4 >> 16)
    mtc1       $at, $f2
    mul.s      $f1, $f21, $f21
    add.s      $f8, $f8, $f1
    mul.s      $f1, $f22, $f22
    add.s      $f8, $f8, $f1
    mul.s      $f8, $f8, $f2                        /* $f8 = 4 * |dir|^2, the 4a of the quadratic. */
    lui        $at, (F32_2 >> 16)
    mtc1       $at, $f2
    mul.s      $f10, $f2, $f20                      /* $f10-$f12 = 2 * direction. */
    nop
    mul.s      $f11, $f2, $f21
    nop
    mul.s      $f12, $f2, $f22
    addiu      $t6, $zero, 0x0                      /* $t6 = object index. */
    addiu      $a0, $zero, 0x0                      /* $a0 = number collected. */
/* One pass tests one object. */
.Lcast_object_next:
    lbu        $t0, OBJ_DISABLED($t2)
    lbu        $t1, OBJ_FLAGS($t2)
/* Objects whose flag bits 0x60 read 0x20 are skipped too. func_15003668 gives
 * objects with this value no triangles when it builds set 2; the bits can also be
 * set later.
 */
    bnez       $t0, .Lcast_object_skip              /* Disabled. */
     andi       $t1, $t1, OBJ_FLAGS_60
    beq        $t1, $t4, .Lcast_object_skip         /* Flag bits 0x60 read 0x20: skip. */
     nop
    lh         $t0, OBJ_X($t2)
    lh         $t1, OBJ_Y($t2)
    mtc1       $t0, $f1
    lh         $t0, OBJ_Z($t2)
    mtc1       $t1, $f2
    mtc1       $t0, $f3
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    cvt.s.w    $f3, $f3
    sub.s      $f1, $f23, $f1                       /* $f1-$f3 = origin - object position. */
    lhu        $t0, OBJ_WIDTH($t2)
    sub.s      $f2, $f24, $f2
    lhu        $t1, OBJ_DEPTH($t2)
    sub.s      $f3, $f25, $f3
/* Radius: the larger of width and depth. */
    slt        $at, $t0, $t1
    bnel       $at, $zero, .Lcast_object_radius
     or         $t0, $t1, $zero
.Lcast_object_radius:
    mtc1       $t0, $f4
    cvt.s.w    $f4, $f4
    mul.s      $f4, $f4, $f4                        /* Radius squared. */
    nop
    mul.s      $f7, $f10, $f1
    nop
    mul.s      $f5, $f11, $f2
    add.s      $f7, $f7, $f5
    mul.s      $f5, $f12, $f3
    add.s      $f7, $f7, $f5                        /* $f7 = b = 2 * direction . offset. */
    mul.s      $f9, $f1, $f1
    nop
    mul.s      $f2, $f2, $f2
    add.s      $f9, $f9, $f2
    mul.s      $f3, $f3, $f3
    add.s      $f9, $f9, $f3
    sub.s      $f9, $f9, $f4                        /* $f9 = c = |offset|^2 - radius^2. */
    mul.s      $f1, $f7, $f7
    nop
    mul.s      $f9, $f9, $f8
    sub.s      $f1, $f1, $f9                        /* b*b - 4ac. */
    c.olt.s    $f1, $f0
    bc1t       .Lcast_object_skip                   /* The line misses the sphere. */
     nop
    sqrt.s     $f1, $f1
    neg.s      $f7, $f7
    add.s      $f2, $f7, $f1                        /* -b + root: sign of the far crossing. */
    c.ult.s    $f2, $f0
    bc1f       .Lcast_object_keep                   /* Not behind the origin: keep it. */
     nop
/* The near crossing is tried too, though it cannot be ahead of the far one. */
    sub.s      $f2, $f7, $f1
    c.olt.s    $f2, $f0
    bc1t       .Lcast_object_skip                   /* The sphere is behind the origin. */
     nop
.Lcast_object_keep:
    sh         $t6, 0x0($t5)                        /* Add the object's index to the list. */
    addiu      $t5, $t5, 0x2
    addiu      $a0, $a0, 0x1
.Lcast_object_skip:
    addiu      $t2, $t2, OBJ_SIZE
    bne        $t2, $t3, .Lcast_object_next
     addiu      $t6, $t6, 0x1
    beqz       $a0, .Lcast_results                  /* None collected. */
     lui        $a1, %hi(D_800D37E0)
    addiu      $a1, $a1, %lo(D_800D37E0)            /* $a1 = the list. */
    or         $fp, $a0, $zero                      /* Keep the count over the call. */
/* func_150A44F0(count, list, 0) goes through the same list. For an object with no
 * buffer in D_800DBEF8 it stores the object's current-frame buffer there (flags70
 * bit 0 set), or else tries to allocate one and fills it with the transformed
 * vertices. Unless viewMask bit 0x80 is set it then recomputes the bounds of the
 * object's triangles. It sets D_800DBEFC[index] = 3 for every listed object.
 */
    jal        func_150A44F0
     addiu      $a2, $zero, 0x0
    mtc1       $zero, $f0                           /* $f0 = 0.0 again. */
    lui        $s4, %hi(D_800D37E0)
    addiu      $s4, $s4, %lo(D_800D37E0)            /* $s4 = next list entry. */
    addu       $s1, $s4, $fp
    addu       $s1, $s1, $fp                        /* $s1 = end of the list. */
    lui        $t1, %hi(D_800DBEF8)
    lw         $t1, %lo(D_800DBEF8)($t1)            /* $t1 = vertex buffer pointers. */
    lui        $a2, %hi(D_800DBE40)
    lw         $a2, %lo(D_800DBE40)($a2)
/* Box table by major and minor axis, as for the leaves. */
    or         $a3, $a2, $zero
    bnel       $s3, $zero, .Lcast_candidate_next
     addiu      $a3, $a3, BOX_AXIS_STEP
    addiu      $a2, $a2, BOX_AXIS_STEP
/* One pass tests all triangles of one collected object. */
.Lcast_candidate_next:
    lhu        $t2, 0x0($s4)                        /* Object index. */
    addiu      $t0, $zero, OBJ_SIZE
    sll        $fp, $t2, 2
    addu       $fp, $fp, $t1
    lw         $fp, 0x0($fp)                        /* $fp = the object's vertex buffer. */
    mult       $t2, $t0
    lui        $t0, %hi(D_800DBEF4)
    lw         $t0, %lo(D_800DBEF4)($t0)
    mflo       $s2
    addu       $s2, $s2, $t0                        /* $s2 = the object. */
    lhu        $t2, OBJ_FIRST_TRI($s2)              /* $t2 = its first triangle. */
    lhu        $s3, OBJ_TRI_COUNT($s2)
    addu       $s3, $s3, $t2                        /* $s3 = one past its last. */
/* Same box test as for the leaves: $t4 corners not negative, $t5 looked at.
 * The first triangle is tested before the count is.
 */
.Lcast_tri_next:
    or         $t5, $zero, $zero
    or         $t4, $zero, $zero
    sll        $t0, $t2, 3
    addu       $t6, $a2, $t0
    addu       $t9, $a3, $t0
    lh         $t7, BOX_MIN($t6)                    /* Major axis minimum. */
    lh         $t8, BOX_MIN($t9)                    /* Minor axis minimum. */
    mtc1       $t7, $f3
    mtc1       $t8, $f4
    cvt.s.w    $f3, $f3
    cvt.s.w    $f4, $f4
    mul.s      $f5, $f26, $f3
    sub.s      $f2, $f27, $f4
    lh         $t8, BOX_MAX($t9)                    /* Minor axis maximum. */
    add.s      $f2, $f2, $f5                        /* Corner 1: major min, minor min. */
    mtc1       $t8, $f4
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_tri_corner2
     addiu      $t4, $t4, 0x1
.Lcast_tri_corner2:
    addiu      $t5, $t5, 0x1
    cvt.s.w    $f4, $f4
    add.s      $f2, $f5, $f27
    lh         $t7, BOX_MAX($t6)                    /* Major axis maximum. */
    sub.s      $f2, $f2, $f4                        /* Corner 2: major min, minor max. */
    mtc1       $t7, $f3
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_tri_corner2_count
     addiu      $t4, $t4, 0x1
    beqz       $t4, .Lcast_tri_corner3              /* Both negative: go on. */
.Lcast_tri_corner2_count:
     addiu      $t5, $t5, 0x1                       /* Also the delay slot of the branch above. */
    bne        $t4, $t5, .Lcast_tri_box_done        /* One of each: the line crosses the box. */
.Lcast_tri_corner3:
     cvt.s.w    $f3, $f3                            /* Also the delay slot of the branch above. */
    sub.s      $f1, $f27, $f4
    mul.s      $f5, $f26, $f3
    lh         $t8, BOX_MIN($t9)
    add.s      $f2, $f5, $f1                        /* Corner 3: major max, minor max. */
    mtc1       $t8, $f4
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_tri_corner3_count
     addiu      $t4, $t4, 0x1
    beqz       $t4, .Lcast_tri_corner4              /* All three negative: go on. */
.Lcast_tri_corner3_count:
     addiu      $t5, $t5, 0x1                       /* Also the delay slot of the branch above. */
    bne        $t4, $t5, .Lcast_tri_box_done        /* Mixed: the line crosses the box. */
.Lcast_tri_corner4:
     cvt.s.w    $f4, $f4                            /* Also the delay slot of the branch above. */
    add.s      $f2, $f5, $f27
    sub.s      $f2, $f2, $f4                        /* Corner 4: major max, minor min. */
    c.ult.s    $f2, $f0
    bc1fl      .Lcast_tri_box_done
     addiu      $t4, $t4, 0x1
.Lcast_tri_box_done:
    beqz       $t4, .Lcast_tri_skip                 /* All negative: the line misses the box. */
     addiu      $at, $zero, ALL_CORNERS
    beq        $t4, $at, .Lcast_tri_skip            /* None negative: it misses the box. */
     nop
    jal        func_150AD364                        /* Exact test. */
     nop
    beqz       $v0, .Lcast_tri_skip                 /* Not hit, or not nearer. */
     nop
    lhu        $s6, 0x0($s4)                        /* Nearest hit is in this object. */
    addiu      $s0, $zero, HIT_OBJECT
.Lcast_tri_skip:
    addiu      $t2, $t2, 0x1
    bne        $t2, $s3, .Lcast_tri_next
     nop
    addiu      $s4, $s4, 0x2                        /* Next entry of the list. */
    bne        $s4, $s1, .Lcast_candidate_next
     nop
/* Store what the caller asked for. Each output pointer may be 0. */
.Lcast_results:
    beqz       $s0, .Lcast_return                   /* No hit: return 0. */
     addiu      $v0, $zero, 0x0
    lw         $t0, ARG_OUT_TRI($sp)
    beqz       $t0, .Lcast_out_x
     lw         $t1, ARG_OUT_X($sp)
    sw         $s5, 0x0($t0)                        /* Address of the triangle record. */
.Lcast_out_x:
    beqz       $t1, .Lcast_out_y
     lw         $t0, ARG_OUT_Y($sp)
    swc1       $f29, 0x0($t1)                       /* Hit x. */
.Lcast_out_y:
    beqz       $t0, .Lcast_out_z
     lw         $t1, ARG_OUT_Z($sp)
    swc1       $f30, 0x0($t0)                       /* Hit y. */
.Lcast_out_z:
    beqz       $t1, .Lcast_out_verts
     lw         $t6, ARG_OUT_VERTS($sp)
    swc1       $f31, 0x0($t1)                       /* Hit z. */
/* Copy x, y, z of the triangle's three vertices. */
.Lcast_out_verts:
    beqz       $t6, .Lcast_out_dist
     nop
    beqz       $s5, .Lcast_out_dist
     or         $t7, $s5, $zero
    addiu      $t3, $t7, TRI_SIZE                   /* $t3 = end of the three vertex pointers. */
    addiu      $t4, $zero, -0x1
.Lcast_out_vertex_next:
    bne        $s6, $t4, .Lcast_out_object_vertex   /* Hit in a placed object. */
     nop
    j          func_150AD264
     lw         $t5, 0x0($t7)                       /* Set 0: the pointer is an address. */
.Lcast_out_object_vertex:
    addiu      $t0, $zero, OBJ_SIZE
    mult       $t0, $s6
    lui        $t5, %hi(D_800DBEF4)
    lw         $t5, %lo(D_800DBEF4)($t5)
    mflo       $t0
    addu       $gp, $t5, $t0                        /* $gp = the hit object; the surface output below needs it. */
    lui        $t5, %hi(D_800DBEF8)
    lw         $t5, %lo(D_800DBEF8)($t5)
    sll        $t0, $s6, 2
    addu       $t5, $t5, $t0
    lw         $t5, 0x0($t5)                        /* The object's vertex buffer... */
    lw         $t0, 0x0($t7)
    addu       $t5, $t5, $t0                        /* ...plus the vertex's offset in it. */
/* $t5 = address of the vertex, for either kind of hit. */
.globl func_150AD264
func_150AD264:
    lh         $t0, VTX_X($t5)
    lh         $t1, VTX_Y($t5)
    lh         $t2, VTX_Z($t5)
    sh         $t0, VTX_X($t6)
    sh         $t1, VTX_Y($t6)
    sh         $t2, VTX_Z($t6)
    addiu      $t6, $t6, VTX_OUT_SIZE
    addiu      $t7, $t7, 0x4                        /* Next vertex pointer. */
    bne        $t7, $t3, .Lcast_out_vertex_next
     nop
.Lcast_out_dist:
    lw         $t0, ARG_OUT_DIST($sp)
    beqz       $t0, .Lcast_out_object
     lw         $t1, ARG_OUT_OBJECT($sp)
    swc1       $f28, 0x0($t0)                       /* Distance from the origin. */
.Lcast_out_object:
    beqz       $t1, .Lcast_out_surface
     lw         $t2, ARG_OUT_SURFACE($sp)
    sw         $s6, 0x0($t1)                        /* Placed object index, or -1. */
.Lcast_out_surface:
    beqz       $t2, .Lcast_hit
     addiu      $t1, $zero, HIT_LEVEL
    bne        $s0, $t1, .Lcast_out_object_surface  /* Hit in a placed object. */
     sll        $t1, $s7, 2                         /* Triangle index * 4. */
    lui        $t0, %hi(D_800DBE5C)
    lw         $t0, %lo(D_800DBE5C)($t0)            /* Set 0's surface flags; the table's address is not checked for 0. */
    addu       $t1, $t1, $t0
    j          func_150AD2F4
     lw         $t1, 0x0($t1)
.Lcast_out_object_surface:
    lw         $t0, OBJ_MATERIALS($gp)              /* The object's own table, see the note on $gp above. */
    beqz       $t0, .Lcast_out_one_surface
     nop
    lhu        $t1, OBJ_FIRST_TRI($gp)
    subu       $t1, $s7, $t1                        /* Triangle number within the object. */
    sll        $t1, $t1, 2
    addu       $t3, $t0, $t1
    j          func_150AD2F4
     lw         $t1, 0x0($t3)
.Lcast_out_one_surface:
    lw         $t1, OBJ_MATERIAL($gp)               /* No table: one word for the whole object. */
/* $t1 = the surface flags, from any of the three sources. */
.globl func_150AD2F4
func_150AD2F4:
    sw         $t1, 0x0($t2)
.Lcast_hit:
    addiu      $v0, $zero, 0x1                      /* Return 1. */
.Lcast_return:
    lw         $s0, SAVED_S0($sp)
    lw         $s1, SAVED_S1($sp)
    lw         $s2, SAVED_S2($sp)
    lw         $s3, SAVED_S3($sp)
    lw         $s4, SAVED_S4($sp)
    lw         $s5, SAVED_S5($sp)
    lw         $s6, SAVED_S6($sp)
    lw         $s7, SAVED_S7($sp)
    lw         $fp, SAVED_FP($sp)
    lw         $gp, SAVED_GP($sp)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f21, SAVED_F21($sp)
    lwc1       $f22, SAVED_F22($sp)
    lwc1       $f23, SAVED_F23($sp)
    lwc1       $f24, SAVED_F24($sp)
    lwc1       $f25, SAVED_F25($sp)
    lwc1       $f26, SAVED_F26($sp)
    lwc1       $f27, SAVED_F27($sp)
    lwc1       $f28, SAVED_F28($sp)
    lwc1       $f29, SAVED_F29($sp)
    lwc1       $f30, SAVED_F30($sp)
    lwc1       $f31, SAVED_F31($sp)
    lw         $ra, SAVED_RA($sp)
    addiu      $sp, $sp, FRAME
    jr         $ra
     nop
.size func_150AC9C0, . - func_150AC9C0

/* func_150AD364: test the ray against triangle $t2 of the current set and take it
 * as the nearest hit if it is nearer than the last one.
 *   Internal: called only by func_150AC9C0, with private registers.
 *   Inputs:   $t2 = triangle index; $fp = value added to its vertex pointers;
 *             $f20-$f22 = direction; $f23-$f25 = origin; $f28 = distance to
 *             beat; $f0 = 0.0.
 *   Outputs:  $v0 = 1 when taken, else 0. When taken: $f29-$f31 = hit point,
 *             $f28 = its distance, $s5 = triangle record, $s7 = triangle
 *             index, $s0 = 1 (the caller changes it to 2 for an object).
 *   Keeps:    $f20-$f27 ($f20 through $v1, $f26 and $f27 through $t4 and $t5,
 *             not the stack), $f0 = 0.0, $a0-$a3, $t1-$t3, $s1-$s4, $s6, $fp.
 *   Clobbers: $at, $v0, $v1, $t0, $t4-$t9, $gp (left at the triangle record),
 *             $f1-$f19; and $s0, $s5, $s7, $f28-$f31 when taken.
 *   No stack frame. Both sides of a triangle count.
 */
.type func_150AD364, @function
.globl func_150AD364
func_150AD364:
    mfc1       $t4, $f26                            /* Keep the line's slope in $t4. */
    lui        $t0, %hi(D_800DBE3C)
    lw         $t0, %lo(D_800DBE3C)($t0)            /* Triangle records of the current set. */
    sll        $gp, $t2, 2
    addu       $t0, $t0, $gp
    sll        $gp, $t2, 3
    addu       $gp, $gp, $t0                        /* $gp = record: index * 12. */
    lw         $t6, TRI_V0($gp)
    mfc1       $t5, $f27                            /* Keep the line's intercept in $t5. */
    addu       $t6, $t6, $fp
/* Vertex 0 in $f3-$f5, vertex 1 in $f6-$f8, vertex 2 in $f9-$f11. */
    lh         $t7, VTX_X($t6)
    lh         $t8, VTX_Y($t6)
    mtc1       $t7, $f3
    lh         $t7, VTX_Z($t6)
    mtc1       $t8, $f4
    mtc1       $t7, $f5
    cvt.s.w    $f3, $f3
    cvt.s.w    $f4, $f4
    lw         $t6, TRI_V1($gp)
    cvt.s.w    $f5, $f5
    addu       $t6, $t6, $fp
    lh         $t7, VTX_X($t6)
    lh         $t8, VTX_Y($t6)
    mtc1       $t7, $f6
    lh         $t7, VTX_Z($t6)
    mtc1       $t8, $f7
    mtc1       $t7, $f8
    cvt.s.w    $f6, $f6
    cvt.s.w    $f7, $f7
    lw         $t6, TRI_V2($gp)
    cvt.s.w    $f8, $f8
    addu       $t6, $t6, $fp
    lh         $t7, VTX_X($t6)
    lh         $t8, VTX_Y($t6)
    mtc1       $t7, $f9
    lh         $t7, VTX_Z($t6)
    mtc1       $t8, $f10
    mtc1       $t7, $f11
    cvt.s.w    $f9, $f9
    cvt.s.w    $f10, $f10
    cvt.s.w    $f11, $f11
/* Edges from vertex 0: $f12-$f14 to vertex 1, $f15-$f17 to vertex 2. The plane's
 * normal is their cross product, in $f18, $f19, $f26.
 */
    sub.s      $f13, $f7, $f4
    sub.s      $f16, $f10, $f4
    sub.s      $f17, $f11, $f5
    sub.s      $f14, $f8, $f5
    mul.s      $f18, $f13, $f17
    sub.s      $f15, $f9, $f3
    mul.s      $f1, $f14, $f16
    sub.s      $f18, $f18, $f1                      /* Normal x. */
    mul.s      $f19, $f14, $f15
    sub.s      $f12, $f6, $f3
    mul.s      $f1, $f12, $f17
    sub.s      $f19, $f19, $f1                      /* Normal y. */
    mul.s      $f26, $f12, $f16
    nop
    mul.s      $f1, $f13, $f15
    sub.s      $f26, $f26, $f1                      /* Normal z. */
/* Plane constant $f27 = -(normal . vertex 0). */
    mul.s      $f2, $f18, $f3
    neg.s      $f27, $f2
    mul.s      $f2, $f19, $f4
    sub.s      $f27, $f27, $f2
    mul.s      $f2, $f26, $f5
    sub.s      $f27, $f27, $f2
/* $f1 = normal . direction; zero means the ray runs along the plane. */
    mul.s      $f1, $f18, $f20
    nop
    mul.s      $f2, $f19, $f21
    add.s      $f1, $f1, $f2
    mul.s      $f2, $f26, $f22
    add.s      $f1, $f1, $f2
    c.eq.s     $f1, $f0
    bc1t       .Ltri_miss                           /* Parallel, or a triangle with no area. */
     nop
/* Ray parameter: -(normal . origin + constant) / (normal . direction). */
    mul.s      $f2, $f18, $f23
    neg.s      $f2, $f2
    mul.s      $f0, $f19, $f24
    sub.s      $f2, $f2, $f0
    mul.s      $f0, $f26, $f25
    sub.s      $f2, $f2, $f0
    lui        $t6, %hi(D_800DBE40)
    lw         $t6, %lo(D_800DBE40)($t6)            /* Boxes of the current set. */
    sub.s      $f2, $f2, $f27
    mtc1       $zero, $f0                           /* $f0 = 0.0 again. */
    div.s      $f1, $f2, $f1                        /* $f1 = ray parameter. */
    sll        $t7, $t2, 3                          /* Eight bytes per box. */
    c.olt.s    $f1, $f0
    bc1t       .Ltri_miss                           /* The plane is behind the origin. */
     addu       $t6, $t6, $t7
/* Hit point in $f18, $f19, $f26. It must lie in the triangle's bounds, each
 * widened by 1 unit.
 */
    mul.s      $f2, $f1, $f20
    lh         $t0, BOX_X_MIN($t6)
    add.s      $f18, $f23, $f2                      /* Hit x. */
    mul.s      $f2, $f1, $f21
    lh         $t7, BOX_X_MAX($t6)
    add.s      $f19, $f24, $f2                      /* Hit y. */
    mul.s      $f2, $f1, $f22
    addiu      $t0, $t0, -0x1
    addiu      $t7, $t7, 0x1
    mtc1       $t0, $f1
    add.s      $f26, $f25, $f2                      /* Hit z. */
    mtc1       $t7, $f2
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    c.ule.s    $f1, $f18
    bc1f       .Ltri_miss                           /* Below x min - 1. */
     c.olt.s    $f2, $f18
    bc1t       .Ltri_miss                           /* Above x max + 1. */
     lh         $t0, BOX_Z_MIN($t6)
    lh         $t7, BOX_Z_MAX($t6)
    addiu      $t0, $t0, -0x1
    addiu      $t7, $t7, 0x1
    mtc1       $t0, $f1
    mtc1       $t7, $f2
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    c.ule.s    $f1, $f26
    bc1f       .Ltri_miss                           /* Below z min - 1. */
     c.olt.s    $f2, $f26
    lui        $t6, %hi(D_800DBE44)
    lw         $t6, %lo(D_800DBE44)($t6)            /* y ranges of the current set. */
    bc1t       .Ltri_miss                           /* Above z max + 1 (compared at 0x150AD530). */
     sll        $t7, $t2, 2
    addu       $t6, $t6, $t7
    lh         $t0, YRANGE_MIN($t6)
    lh         $t7, YRANGE_MAX($t6)
    addiu      $t0, $t0, -0x1
    addiu      $t7, $t7, 0x1
    mtc1       $t0, $f1
    mtc1       $t7, $f2
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    c.ule.s    $f1, $f19
    bc1f       .Ltri_miss                           /* Below y min - 1. */
     c.olt.s    $f2, $f19
    bc1t       .Ltri_miss                           /* Above y max + 1. */
/* Distance from the origin to the hit point. */
     sub.s      $f1, $f18, $f23
    mul.s      $f27, $f1, $f1
    sub.s      $f1, $f19, $f24
    mul.s      $f1, $f1, $f1
    add.s      $f27, $f27, $f1
    sub.s      $f1, $f26, $f25
    mul.s      $f1, $f1, $f1
    add.s      $f27, $f27, $f1
    sqrt.s     $f27, $f27
    c.ult.s    $f27, $f28                           /* Nearer than the last hit? */
    bc1f       .Ltri_miss                           /* No. */
/* Is the point inside the triangle? For each edge, the cross product of the
 * edge and the vector from its start to the point is compared by sign, in one
 * component only. First the full product for edge 0-1, in $f1, $f2, $f20
 * (x, y, z); its largest component is the one used.
 */
     sub.s      $f12, $f6, $f3
    sub.s      $f13, $f7, $f4
    sub.s      $f14, $f8, $f5
    sub.s      $f15, $f18, $f3                      /* $f15-$f17 = point - vertex 0. */
    sub.s      $f16, $f19, $f4
    sub.s      $f17, $f26, $f5
    mfc1       $v1, $f20                            /* Keep direction x in $v1. */
    mfc1       $t9, $f27                            /* Keep the distance in $t9. */
    mul.s      $f1, $f13, $f17
    nop
    mul.s      $f27, $f14, $f16
    sub.s      $f1, $f1, $f27                       /* x component. */
    mul.s      $f2, $f14, $f15
    nop
    mul.s      $f27, $f12, $f17
    sub.s      $f2, $f2, $f27                       /* y component. */
    mul.s      $f20, $f12, $f16
    nop
    mul.s      $f27, $f13, $f15
    sub.s      $f20, $f20, $f27                     /* z component. */
    abs.s      $f27, $f1
    abs.s      $f0, $f2
    c.ule.s    $f27, $f0
    bc1f       .Ltri_x_over_y                       /* |x| is larger than |y|. */
     nop
    abs.s      $f27, $f20
    c.ule.s    $f27, $f0
    bc1f       .Ltri_use_z                          /* |z| is the largest. */
/* y is the largest: y components for edge 1-2 in $f1 and edge 2-0 in $f20; edge
 * 0-1's is in $f2 already. The first line is also the delay slot above.
 */
     sub.s      $f14, $f11, $f8
    sub.s      $f15, $f18, $f6
    sub.s      $f12, $f9, $f6
    sub.s      $f17, $f26, $f8
    mul.s      $f1, $f14, $f15
    nop
    mul.s      $f27, $f12, $f17
    sub.s      $f1, $f1, $f27                       /* Edge 1-2. */
    sub.s      $f14, $f5, $f11
    sub.s      $f15, $f18, $f9
    sub.s      $f12, $f3, $f9
    sub.s      $f17, $f26, $f11
    mul.s      $f20, $f14, $f15
    nop
    mul.s      $f27, $f12, $f17
    j          func_150AD6E8
     sub.s      $f20, $f20, $f27                    /* Edge 2-0. */
.Ltri_x_over_y:
    abs.s      $f0, $f20
    c.ule.s    $f0, $f27
    bc1f       .Ltri_use_z                          /* |z| is the largest. */
/* x is the largest: x components for edge 1-2 in $f2 and edge 2-0 in $f20; edge
 * 0-1's is in $f1 already. The first line is also the delay slot above.
 */
     sub.s      $f13, $f10, $f7
    sub.s      $f17, $f26, $f8
    sub.s      $f14, $f11, $f8
    sub.s      $f16, $f19, $f7
    mul.s      $f2, $f13, $f17
    nop
    mul.s      $f27, $f14, $f16
    sub.s      $f2, $f2, $f27                       /* Edge 1-2. */
    sub.s      $f13, $f4, $f10
    sub.s      $f17, $f26, $f11
    sub.s      $f14, $f5, $f11
    sub.s      $f16, $f19, $f10
    mul.s      $f20, $f13, $f17
    nop
    mul.s      $f27, $f14, $f16
    j          func_150AD6E8
     sub.s      $f20, $f20, $f27                    /* Edge 2-0. */
/* z is the largest: z components for edge 1-2 in $f1 and edge 2-0 in $f2; edge
 * 0-1's is in $f20 already.
 */
.Ltri_use_z:
    sub.s      $f13, $f10, $f7
    sub.s      $f15, $f18, $f6
    sub.s      $f12, $f9, $f6
    sub.s      $f16, $f19, $f7
    mul.s      $f1, $f12, $f16
    nop
    mul.s      $f27, $f13, $f15
    sub.s      $f1, $f1, $f27                       /* Edge 1-2. */
    sub.s      $f13, $f4, $f10
    sub.s      $f15, $f18, $f9
    sub.s      $f12, $f3, $f9
    sub.s      $f16, $f19, $f10
    mul.s      $f2, $f12, $f16
    nop
    mul.s      $f27, $f13, $f15
    sub.s      $f2, $f2, $f27                       /* Edge 2-0. */
/* All three cases join here with one component per edge in $f1, $f2 and $f20.
 * Count the negative ones. The second and third compares each sit in the delay slot
 * of the branch that uses the compare before.
 */
.globl func_150AD6E8
func_150AD6E8:
    mtc1       $zero, $f0
    addiu      $t0, $zero, 0x0
    c.ult.s    $f1, $f0
    bc1f       .Ltri_sign2
     c.ult.s    $f2, $f0
    addiu      $t0, $t0, 0x1
.Ltri_sign2:
    bc1f       .Ltri_sign3
     c.ult.s    $f20, $f0
    addiu      $t0, $t0, 0x1
.Ltri_sign3:
    bc1f       .Ltri_signs_done
     addiu      $at, $zero, 0x3
    addiu      $t0, $t0, 0x1
.Ltri_signs_done:
    mtc1       $t9, $f27                            /* $f27 = the distance again. */
    mtc1       $v1, $f20                            /* Direction x back. */
    beqz       $t0, .Ltri_take                      /* None negative: inside. */
     nop
    bne        $t0, $at, .Ltri_miss                 /* Some but not all three: outside. */
     nop
/* Take this hit as the nearest. */
.Ltri_take:
    addiu      $v0, $zero, 0x1
    mov.s      $f29, $f18                           /* Hit point x, y, z. */
    mov.s      $f30, $f19
    mov.s      $f31, $f26
    mov.s      $f28, $f27                           /* Distance to beat from now on. */
    or         $s5, $gp, $zero                      /* Triangle record. */
    addiu      $s0, $zero, HIT_LEVEL
    or         $s7, $t2, $zero                      /* Triangle index. */
/* Return, for a hit or a miss: put the line's slope and intercept back. */
.globl func_150AD750
func_150AD750:
    mtc1       $t4, $f26
    jr         $ra
     mtc1       $t5, $f27
.Ltri_miss:
    j          func_150AD750                        /* Return 0. */
     or         $v0, $zero, $zero
.size func_150AD364, . - func_150AD364

/* Original alignment to 16 bytes. */
    nop
    nop
    nop
