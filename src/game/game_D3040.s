/* US game: collect the level and placed-object triangles that a shadow
 * projection can fall on. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One original object, ROM-relative 0xA5B90:0xA6210, three routines:
 *
 *   func_150A5B90  triangles of the level, chosen by a bitmap
 *     func_150A5C88  inside it: take the next word of the bitmap
 *   func_150A5E44  triangles of listed placed objects
 *     func_150A5FA4  inside it: test one triangle
 *     func_150A60C4  inside it: return
 *   func_150A613C  transform one vertex and code it against the view volume
 *
 * func_150A5B90 and func_150A5E44 test and store a triangle in the same way;
 * they differ in how they find the triangles. Both are called only from
 * src/done/game/game_1B1600.c, which clips the triangles they return and draws
 * them. That these are shadows is a reading of that file; nothing here depends
 * on it.
 *
 * Shared registers of the two collectors and func_150A613C:
 *
 *   $f16, $f17   scale of x and of y (D_800D3680, D_800D3684)
 *   $f18, $f19   near and far limit of z (D_800D368C, D_800D3688). The volume
 *                lies along negative z, so the far limit is the lower number.
 *   $f20-$f31    the matrix, one single in each register:
 *                  $f20 $f21 $f22   row 0 (x, y, z)
 *                  $f23 $f24 $f25   row 1
 *                  $f26 $f27 $f28   row 2
 *                  $f29 $f30 $f31   row 3, the translation
 *   $s2          the outside codes of the triangle's vertices, and'ed together
 *   $t4          vertex to transform (func_150A613C's argument)
 *   $t3          outside code of the vertex (result)
 *   $f13-$f15    transformed x, y, z (result)
 *
 * func_150A613C also changes $at, $t0, $t1, $f0-$f3, $f10 and $f11; the
 * collectors rely on it keeping every other register.
 *
 * A vertex in the output is 0x14 bytes, three to a triangle:
 *   +0x00  x, y, z after the transform, x and y scaled; not divided by z
 *   +0x0C  address of the source vertex
 *   +0x10  outside code
 *
 * Globals (names kept from the reference; meanings read from this code and
 * from the code that sets them):
 *   D_800D3690  triangles, 0xC bytes each: three vertex pointers. For a placed
 *               object the three words are offsets into its own vertices.
 *   D_800D3694  end of the bitmap
 *   D_800DBE40  bounds of every triangle, four halfwords: lowest x, lowest z,
 *               highest x, highest z
 *   D_800DF0E8, D_800DF0EC  lowest and highest x of the wanted area
 *   D_800DF0F0, D_800DF0F4  lowest and highest z of the wanted area
 *   D_800DF0E4  number of listed placed objects
 *   D_800DBEF4  placed objects, 0xA0 bytes each
 *   D_800DBEF8  per placed object, a pointer to its world vertices (made by
 *               func_150A44F0 for the listed ones)
 *
 * Do not change: the trapping add/addi, the nops between multiplies, and the
 * delay slots, as in the original. The two collectors use two stack frames
 * each and save $ra three times; $gp is a work register in func_150A5E44.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

.equ GPR_FRAME_SIZE,        0x30            /* $ra, $s0-$s7, $fp, $gp, $ra again */
.equ FPR_FRAME_SIZE,        0x38            /* $ra, $f20-$f31 as singles; the last word is unused */

/* The matrix argument: rows of four floats; the fourth column is not read. */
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

/* Triangle in the output, three vertices of 0x14 bytes. */
.equ OUT_X1,                0x00
.equ OUT_Y1,                0x04
.equ OUT_Z1,                0x08
.equ OUT_SOURCE1,           0x0C
.equ OUT_CODE1,             0x10
.equ OUT_X2,                0x14
.equ OUT_Y2,                0x18
.equ OUT_Z2,                0x1C
.equ OUT_SOURCE2,           0x20
.equ OUT_CODE2,             0x24
.equ OUT_X3,                0x28
.equ OUT_Y3,                0x2C
.equ OUT_Z3,                0x30
.equ OUT_SOURCE3,           0x34
.equ OUT_CODE3,             0x38
.equ OUT_TRIANGLE_SIZE,     0x3C

.equ OBJECT_SIZE,           0xA0
.equ OBJ_TRI_COUNT,         0x56
.equ OBJ_FIRST_TRI,         0x58

/* Outside codes: which side of the volume a vertex is beyond. */
.equ OUTSIDE_Y_HIGH,        0x01
.equ OUTSIDE_X_LOW,         0x02
.equ OUTSIDE_Y_LOW,         0x04
.equ OUTSIDE_X_HIGH,        0x08
.equ OUTSIDE_FAR,           0x10
.equ OUTSIDE_NEAR,          0x20
.equ OUTSIDE_START,         0xFF            /* before any vertex is and'ed in */



/* func_150A5B90: collect level triangles named by a bitmap.
 *   Inputs:   $a0 = bitmap, one bit per triangle, lowest bit of a word first,
 *             $a1 = where to write, $a2 = matrix, $a3 = output limit.
 *             D_800D3694 = end of the bitmap. Called from func_1518652C as
 *             s32 func_150A5B90(u32 *, s32, s32, s32).
 *   Outputs:  $v0 = end of the triangles written; the caller subtracts $a1 and
 *             divides by 0x14 to count vertices.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra, $f20-$f31 (two frames).
 *   Clobbers: $at, $v0, $a0, $a1, $t0-$t6, $t8, $t9, $f0-$f11, $f13-$f19.
 *   A triangle that brings the output up to the limit or past it is stored but
 *   not counted in $v0, and ends the search.
 *   Registers through the body:
 *     $t6  triangle number        $s0  rest of the current bitmap word
 *     $t9  triangle bounds        $t2  triangles       $s3  end of the bitmap
 *     $t8, $s7  lowest and highest x of the area
 *     $fp, $s6  lowest and highest z of the area
 */
.type func_150A5B90, @function
.globl func_150A5B90
func_150A5B90:
    addiu      $sp, $sp, -GPR_FRAME_SIZE
    sw         $ra, 0x0($sp)
    sw         $s0, 0x4($sp)
    sw         $s1, 0x8($sp)
    sw         $s2, 0xC($sp)
    sw         $s3, 0x10($sp)
    sw         $s4, 0x14($sp)
    sw         $s5, 0x18($sp)
    sw         $s6, 0x1C($sp)
    sw         $s7, 0x20($sp)
    sw         $fp, 0x24($sp)
    sw         $gp, 0x28($sp)
    sw         $ra, 0x2C($sp)
    addiu      $sp, $sp, -FPR_FRAME_SIZE            /* Second frame, for the float registers. */
    sw         $ra, 0x0($sp)
    swc1       $f20, 0x4($sp)
    swc1       $f21, 0x8($sp)
    swc1       $f22, 0xC($sp)
    swc1       $f23, 0x10($sp)
    swc1       $f24, 0x14($sp)
    swc1       $f25, 0x18($sp)
    swc1       $f26, 0x1C($sp)
    swc1       $f27, 0x20($sp)
    swc1       $f28, 0x24($sp)
    swc1       $f29, 0x28($sp)
    swc1       $f30, 0x2C($sp)
    swc1       $f31, 0x30($sp)
    lui        $at, %hi(D_800D3680)
    lwc1       $f16, %lo(D_800D3680)($at)           /* Scale of x. */
    lui        $at, %hi(D_800D3680 + 0x4)
    lwc1       $f17, %lo(D_800D3680 + 0x4)($at)     /* Scale of y. */
    lui        $at, %hi(D_800D368C)
    lwc1       $f18, %lo(D_800D368C)($at)           /* Near limit of z. */
    lui        $at, %hi(D_800D3688)
    lwc1       $f19, %lo(D_800D3688)($at)           /* Far limit of z. */
    lwc1       $f20, MTX_00($a2)                    /* The matrix. */
    add        $t6, $zero, $zero                    /* Triangle number 0. */
    lwc1       $f21, MTX_01($a2)
    lwc1       $f22, MTX_02($a2)
    lwc1       $f23, MTX_10($a2)
    lwc1       $f24, MTX_11($a2)
    lwc1       $f25, MTX_12($a2)
    lwc1       $f26, MTX_20($a2)
    lwc1       $f27, MTX_21($a2)
    lwc1       $f28, MTX_22($a2)
    lwc1       $f29, MTX_30($a2)
    lui        $s3, %hi(D_800D3694)
    lw         $s3, %lo(D_800D3694)($s3)
    lwc1       $f30, MTX_31($a2)
    lwc1       $f31, MTX_32($a2)
    lui        $t9, %hi(D_800DBE40)
    lw         $t9, %lo(D_800DBE40)($t9)
    lui        $t8, %hi(D_800DF0E8)
    lw         $t8, %lo(D_800DF0E8)($t8)
    lui        $fp, %hi(D_800DF0F0)
    lw         $fp, %lo(D_800DF0F0)($fp)
    lui        $s7, %hi(D_800DF0EC)
    lw         $s7, %lo(D_800DF0EC)($s7)
    lui        $s6, %hi(D_800DF0F4)
    lw         $s6, %lo(D_800DF0F4)($s6)
    lui        $t2, %hi(D_800D3690)
    lw         $t2, %lo(D_800D3690)($t2)
/* Entered at the start and again after each word of the bitmap. $t6 is the
 * number of the word's first triangle. The word is read before the end is
 * tested, so the word at the end address is read as well.
 */
.globl func_150A5C88
func_150A5C88:
    lw         $s0, 0x0($a0)
    beq        $a0, $s3, .Lbits_return              /* End of the bitmap. */
     addiu      $a0, $a0, 0x4
    beql       $s0, $zero, func_150A5C88            /* No triangle in this word. */
     addiu      $t6, $t6, 0x20                      /* Taken only: skip its 32 numbers. */
    andi       $t0, $s0, 0x1
/* One pass tests one bit; $s0 loses that bit in the delay slot either way. */
.Lbits_test:
    bnez       $t0, .Lbits_triangle                 /* Bit set: test this triangle. */
     srl        $s0, $s0, 1
/* Also where a rejected or stored triangle comes back to. */
.Lbits_next:
    andi       $t0, $s0, 0x1
    bnel       $s0, $zero, .Lbits_test              /* Bits left in this word. */
     addiu      $t6, $t6, 0x1                       /* Taken only: next triangle. */
    addiu      $t6, $t6, 0x20                       /* None left: first number of the next word. */
    j          func_150A5C88
     andi       $t6, $t6, 0xFFE0
/* Does the triangle's x/z rectangle meet the wanted area? Each delay slot
 * loads the bound for the test after it.
 */
.Lbits_triangle:
    sll        $t0, $t6, 3
    addu       $t0, $t0, $t9
    lh         $t1, 0x0($t0)                        /* Lowest x of the triangle. */
    slt        $at, $s7, $t1
    bnez       $at, .Lbits_next                     /* It starts above the area's highest x. */
     lh         $t1, 0x2($t0)                       /* Lowest z. */
    slt        $at, $s6, $t1
    bnez       $at, .Lbits_next                     /* It starts above the area's highest z. */
     lh         $t1, 0x4($t0)                       /* Highest x. */
    slt        $at, $t1, $t8
    bnez       $at, .Lbits_next                     /* It ends below the area's lowest x. */
     lh         $t1, 0x6($t0)                       /* Highest z. */
    slt        $at, $t1, $fp
    bnez       $at, .Lbits_next                     /* It ends below the area's lowest z. */
     or         $t5, $a1, $zero                     /* Where this triangle would be stored. */
    sll        $s1, $t6, 2
    sll        $t4, $t6, 3
    add        $s1, $s1, $t4
    add        $s1, $s1, $t2                        /* Its three vertex pointers. */
    addiu      $s2, $zero, OUTSIDE_START
    jal        func_150A613C                        /* Vertex 1, passed in $t4. */
     lw         $t4, 0x0($s1)
    mov.s      $f4, $f13                            /* Keep its x, y, z and code. */
    or         $s4, $t3, $zero
    mov.s      $f5, $f14
    mov.s      $f6, $f15
    jal        func_150A613C                        /* Vertex 2. */
     lw         $t4, 0x4($s1)
    or         $s5, $t3, $zero
    mov.s      $f7, $f13
    mov.s      $f8, $f14
    mov.s      $f9, $f15
    jal        func_150A613C                        /* Vertex 3; its results stay in $f13-$f15 and $t3. */
     lw         $t4, 0x8($s1)
    bnez       $s2, .Lbits_next                     /* All three are beyond one same side: reject. */
     nop
/* Reject the triangle unless
 *   (x1 - x2) * (y1 - y3) > (x1 - x3) * (y1 - y2)
 * which tests the order of its vertices in x and y (no division by z).
 */
    sub.s      $f0, $f4, $f7                        /* x1 - x2. */
    sub.s      $f1, $f4, $f13                       /* x1 - x3. */
    sub.s      $f2, $f5, $f8                        /* y1 - y2. */
    sub.s      $f3, $f5, $f14                       /* y1 - y3. */
    mul.s      $f2, $f1, $f2
    nop
    mul.s      $f3, $f3, $f0
    c.ole.s    $f3, $f2
    bc1t       .Lbits_next                          /* Wrong order, or no area: reject. */
     nop
/* Store the triangle. */
    lw         $t0, 0x0($s1)                        /* Pointers to vertices 1 and 2; the third is still in $t4. */
    lw         $t1, 0x4($s1)
    swc1       $f4, OUT_X1($t5)
    swc1       $f5, OUT_Y1($t5)
    swc1       $f6, OUT_Z1($t5)
    sw         $t0, OUT_SOURCE1($t5)
    sw         $s4, OUT_CODE1($t5)
    swc1       $f7, OUT_X2($t5)
    swc1       $f8, OUT_Y2($t5)
    swc1       $f9, OUT_Z2($t5)
    sw         $t1, OUT_SOURCE2($t5)
    sw         $s5, OUT_CODE2($t5)
    swc1       $f13, OUT_X3($t5)
    swc1       $f14, OUT_Y3($t5)
    swc1       $f15, OUT_Z3($t5)
    sw         $t4, OUT_SOURCE3($t5)
    sw         $t3, OUT_CODE3($t5)
    addi       $t5, $t5, OUT_TRIANGLE_SIZE
    slt        $at, $t5, $a3
    bnel       $at, $zero, .Lbits_next              /* Room below the limit: go on. */
     or         $a1, $t5, $zero                     /* Taken only: count the triangle. */
.Lbits_return:
    or         $v0, $a1, $zero                      /* End of the counted triangles. */
    lw         $ra, 0x0($sp)
    lwc1       $f20, 0x4($sp)
    lwc1       $f21, 0x8($sp)
    lwc1       $f22, 0xC($sp)
    lwc1       $f23, 0x10($sp)
    lwc1       $f24, 0x14($sp)
    lwc1       $f25, 0x18($sp)
    lwc1       $f26, 0x1C($sp)
    lwc1       $f27, 0x20($sp)
    lwc1       $f28, 0x24($sp)
    lwc1       $f29, 0x28($sp)
    lwc1       $f30, 0x2C($sp)
    lwc1       $f31, 0x30($sp)
    addiu      $sp, $sp, FPR_FRAME_SIZE
    lw         $ra, 0x0($sp)
    lw         $s0, 0x4($sp)
    lw         $s1, 0x8($sp)
    lw         $s2, 0xC($sp)
    lw         $s3, 0x10($sp)
    lw         $s4, 0x14($sp)
    lw         $s5, 0x18($sp)
    lw         $s6, 0x1C($sp)
    lw         $s7, 0x20($sp)
    lw         $fp, 0x24($sp)
    lw         $gp, 0x28($sp)
    lw         $ra, 0x2C($sp)
    addiu      $sp, $sp, GPR_FRAME_SIZE
    jr         $ra
     nop
.size func_150A5B90, . - func_150A5B90

/* func_150A5E44: collect the triangles of listed placed objects.
 *   Inputs:   $a0 = halfword indices of placed objects, $a1 = where to write,
 *             $a2 = matrix, $a3 = output limit. D_800DF0E4 = number of
 *             indices. Called from func_151873E4 as
 *             s32 func_150A5E44(void *, s32, s32, s32), after func_150A44F0
 *             has made the objects' world vertices.
 *   Outputs:  $v0 = end of the triangles written, as in func_150A5B90, with
 *             the same rule at the limit.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra, $f20-$f31 (two frames).
 *   Clobbers: $at, $v0, $a0, $a1, $t0-$t9, $f0-$f11, $f13-$f19, HI/LO.
 *   The list must hold at least one index and every object at least one
 *   triangle: both loops test for the end after a pass, for equality.
 *   Registers through the body:
 *     $t6, $t9  triangle number and end of the object's triangles
 *     $gp  world vertices of the object
 *     $t8  end of the list        $t7  D_800DBEF8      $s0  triangle bounds
 *     $t2  triangles
 *     $s3, $s7  lowest and highest x of the area
 *     $fp, $s6  lowest and highest z of the area
 */
.type func_150A5E44, @function
.globl func_150A5E44
func_150A5E44:
    addiu      $sp, $sp, -GPR_FRAME_SIZE
    sw         $ra, 0x0($sp)
    sw         $s0, 0x4($sp)
    sw         $s1, 0x8($sp)
    sw         $s2, 0xC($sp)
    sw         $s3, 0x10($sp)
    sw         $s4, 0x14($sp)
    sw         $s5, 0x18($sp)
    sw         $s6, 0x1C($sp)
    sw         $s7, 0x20($sp)
    sw         $fp, 0x24($sp)
    sw         $gp, 0x28($sp)
    sw         $ra, 0x2C($sp)
    addiu      $sp, $sp, -FPR_FRAME_SIZE            /* Second frame, for the float registers. */
    sw         $ra, 0x0($sp)
    swc1       $f20, 0x4($sp)
    swc1       $f21, 0x8($sp)
    swc1       $f22, 0xC($sp)
    swc1       $f23, 0x10($sp)
    swc1       $f24, 0x14($sp)
    swc1       $f25, 0x18($sp)
    swc1       $f26, 0x1C($sp)
    swc1       $f27, 0x20($sp)
    swc1       $f28, 0x24($sp)
    swc1       $f29, 0x28($sp)
    swc1       $f30, 0x2C($sp)
    swc1       $f31, 0x30($sp)
    lui        $at, %hi(D_800D3680)
    lwc1       $f16, %lo(D_800D3680)($at)           /* Scale of x. */
    lui        $at, %hi(D_800D3680 + 0x4)
    lwc1       $f17, %lo(D_800D3680 + 0x4)($at)     /* Scale of y. */
    lui        $at, %hi(D_800D368C)
    lwc1       $f18, %lo(D_800D368C)($at)           /* Near limit of z. */
    lui        $at, %hi(D_800D3688)
    lwc1       $f19, %lo(D_800D3688)($at)           /* Far limit of z. */
    lwc1       $f20, MTX_00($a2)                    /* The matrix. */
    lwc1       $f21, MTX_01($a2)
    lwc1       $f22, MTX_02($a2)
    lwc1       $f23, MTX_10($a2)
    lwc1       $f24, MTX_11($a2)
    lwc1       $f25, MTX_12($a2)
    lwc1       $f26, MTX_20($a2)
    lwc1       $f27, MTX_21($a2)
    lwc1       $f28, MTX_22($a2)
    lwc1       $f29, MTX_30($a2)
    lwc1       $f30, MTX_31($a2)
    lwc1       $f31, MTX_32($a2)
    lui        $t2, %hi(D_800D3690)
    lw         $t2, %lo(D_800D3690)($t2)
    lui        $t8, %hi(D_800DF0E4)
    lw         $t8, %lo(D_800DF0E4)($t8)
    lui        $t7, %hi(D_800DBEF8)
    lw         $t7, %lo(D_800DBEF8)($t7)
    sll        $t8, $t8, 1                          /* Two bytes per index. */
    addu       $t8, $t8, $a0
    lui        $s0, %hi(D_800DBE40)
    lw         $s0, %lo(D_800DBE40)($s0)
    lui        $s3, %hi(D_800DF0E8)
    lw         $s3, %lo(D_800DF0E8)($s3)
    lui        $fp, %hi(D_800DF0F0)
    lw         $fp, %lo(D_800DF0F0)($fp)
    lui        $s7, %hi(D_800DF0EC)
    lw         $s7, %lo(D_800DF0EC)($s7)
    lui        $s6, %hi(D_800DF0F4)
    lw         $s6, %lo(D_800DF0F4)($s6)
/* One pass takes one placed object from the list. */
.Lobjects_next:
    lhu        $t0, 0x0($a0)
    addiu      $a0, $a0, 0x2
    addiu      $t1, $zero, OBJECT_SIZE
    mult       $t0, $t1
    sll        $t0, $t0, 2
    addu       $gp, $t7, $t0
    lw         $gp, 0x0($gp)                        /* Its world vertices. */
    mflo       $t0
    lui        $t1, %hi(D_800DBEF4)
    lw         $t1, %lo(D_800DBEF4)($t1)
    add        $t0, $t0, $t1                        /* Its record. */
    lhu        $t6, OBJ_FIRST_TRI($t0)              /* Its first triangle. */
    lhu        $t9, OBJ_TRI_COUNT($t0)
    addu       $t9, $t9, $t6                        /* End of its triangles. */
.Lobjects_test:
    j          func_150A5FA4
     nop
/* A rejected or stored triangle comes here. */
.Lobjects_step:
    addiu      $t6, $t6, 0x1
    bne        $t6, $t9, .Lobjects_test             /* More triangles in this object. */
     nop
    bne        $a0, $t8, .Lobjects_next             /* More objects in the list. */
     nop
    j          func_150A60C4
     nop
/* Entered once per triangle. The tests are those of func_150A5B90: first the
 * x/z rectangle against the wanted area, each delay slot loading the bound
 * for the test after it.
 */
.globl func_150A5FA4
func_150A5FA4:
    sll        $t0, $t6, 3
    addu       $t0, $t0, $s0
    lh         $t1, 0x0($t0)                        /* Lowest x of the triangle. */
    slt        $at, $s7, $t1
    bnez       $at, .Lobjects_step                  /* It starts above the area's highest x. */
     lh         $t1, 0x2($t0)                       /* Lowest z. */
    slt        $at, $s6, $t1
    bnez       $at, .Lobjects_step                  /* It starts above the area's highest z. */
     lh         $t1, 0x4($t0)                       /* Highest x. */
    slt        $at, $t1, $s3
    bnez       $at, .Lobjects_step                  /* It ends below the area's lowest x. */
     lh         $t1, 0x6($t0)                       /* Highest z. */
    slt        $at, $t1, $fp
    bnez       $at, .Lobjects_step                  /* It ends below the area's lowest z. */
     or         $t5, $a1, $zero                     /* Where this triangle would be stored. */
    sll        $s1, $t6, 2
    sll        $t4, $t6, 3
    add        $s1, $s1, $t4
    add        $s1, $s1, $t2                        /* Its three vertex offsets. */
    addiu      $s2, $zero, OUTSIDE_START
    lw         $t4, 0x0($s1)
    jal        func_150A613C                        /* Vertex 1, passed in $t4. */
     addu       $t4, $t4, $gp                       /* Offset to address. */
    mov.s      $f4, $f13                            /* Keep its x, y, z and code. */
    or         $s4, $t3, $zero
    mov.s      $f5, $f14
    mov.s      $f6, $f15
    lw         $t4, 0x4($s1)
    jal        func_150A613C                        /* Vertex 2. */
     addu       $t4, $t4, $gp
    or         $s5, $t3, $zero
    mov.s      $f7, $f13
    mov.s      $f8, $f14
    mov.s      $f9, $f15
    lw         $t4, 0x8($s1)
    jal        func_150A613C                        /* Vertex 3; its results stay in $f13-$f15 and $t3. */
     addu       $t4, $t4, $gp
    bnez       $s2, .Lobjects_step                  /* All three are beyond one same side: reject. */
     nop
/* Reject the triangle unless
 *   (x1 - x2) * (y1 - y3) > (x1 - x3) * (y1 - y2)
 */
    sub.s      $f0, $f4, $f7                        /* x1 - x2. */
    sub.s      $f1, $f4, $f13                       /* x1 - x3. */
    sub.s      $f2, $f5, $f8                        /* y1 - y2. */
    sub.s      $f3, $f5, $f14                       /* y1 - y3. */
    mul.s      $f2, $f1, $f2
    nop
    mul.s      $f3, $f3, $f0
    c.ole.s    $f3, $f2
    bc1t       .Lobjects_step                       /* Wrong order, or no area: reject. */
     nop
/* Store the triangle, with the vertex offsets turned into addresses. */
    lw         $t0, 0x0($s1)                        /* Vertices 1 and 2; the address of the third is still in $t4. */
    addu       $t0, $t0, $gp
    lw         $t1, 0x4($s1)
    addu       $t1, $t1, $gp
    swc1       $f4, OUT_X1($t5)
    swc1       $f5, OUT_Y1($t5)
    swc1       $f6, OUT_Z1($t5)
    sw         $t0, OUT_SOURCE1($t5)
    sw         $s4, OUT_CODE1($t5)
    swc1       $f7, OUT_X2($t5)
    swc1       $f8, OUT_Y2($t5)
    swc1       $f9, OUT_Z2($t5)
    sw         $t1, OUT_SOURCE2($t5)
    sw         $s5, OUT_CODE2($t5)
    swc1       $f13, OUT_X3($t5)
    swc1       $f14, OUT_Y3($t5)
    swc1       $f15, OUT_Z3($t5)
    sw         $t4, OUT_SOURCE3($t5)
    sw         $t3, OUT_CODE3($t5)
    addi       $t5, $t5, OUT_TRIANGLE_SIZE
    slt        $at, $t5, $a3
    bnel       $at, $zero, .Lobjects_step           /* Room below the limit: go on. */
     or         $a1, $t5, $zero                     /* Taken only: count the triangle. */
/* Entered when the list is done, or by fall-through at the limit. */
.globl func_150A60C4
func_150A60C4:
    or         $v0, $a1, $zero                      /* End of the counted triangles. */
    lw         $ra, 0x0($sp)
    lwc1       $f20, 0x4($sp)
    lwc1       $f21, 0x8($sp)
    lwc1       $f22, 0xC($sp)
    lwc1       $f23, 0x10($sp)
    lwc1       $f24, 0x14($sp)
    lwc1       $f25, 0x18($sp)
    lwc1       $f26, 0x1C($sp)
    lwc1       $f27, 0x20($sp)
    lwc1       $f28, 0x24($sp)
    lwc1       $f29, 0x28($sp)
    lwc1       $f30, 0x2C($sp)
    lwc1       $f31, 0x30($sp)
    addiu      $sp, $sp, FPR_FRAME_SIZE
    lw         $ra, 0x0($sp)
    lw         $s0, 0x4($sp)
    lw         $s1, 0x8($sp)
    lw         $s2, 0xC($sp)
    lw         $s3, 0x10($sp)
    lw         $s4, 0x14($sp)
    lw         $s5, 0x18($sp)
    lw         $s6, 0x1C($sp)
    lw         $s7, 0x20($sp)
    lw         $fp, 0x24($sp)
    lw         $gp, 0x28($sp)
    lw         $ra, 0x2C($sp)
    addiu      $sp, $sp, GPR_FRAME_SIZE
    jr         $ra
     nop
.size func_150A5E44, . - func_150A5E44

/* func_150A613C: transform one vertex and find which sides of the volume it is
 * beyond. Called only by the two routines above; not an o32 interface.
 *   Inputs:   $t4 = vertex (halfwords x, y, z), $s2 = codes and'ed so far,
 *             $f16-$f31 as described at the top of the file.
 *   Outputs:  $f13, $f14 = x and y, scaled; $f15 = z; $t3 = outside code;
 *             $s2 = $s2 and $t3.
 *   Clobbers: $at, $t0, $t1, $f0-$f3, $f10, $f11. No stack frame.
 *   Codes: x and y are tested as |scaled x| <= -z and |scaled y| <= -z, so a
 *   vertex with z above 0 is outside in both. At most one bit is set for each
 *   of x, y and z.
 */
.type func_150A613C, @function
.globl func_150A613C
func_150A613C:
    lh         $t0, 0x0($t4)
    lh         $t1, 0x2($t4)
    mtc1       $t0, $f1
    lh         $t0, 0x4($t4)
    mtc1       $t1, $f2
    cvt.s.w    $f1, $f1
    cvt.s.w    $f2, $f2
    mul.s      $f14, $f1, $f22                      /* z builds up in $f14: x * row 0, translation, */
    mtc1       $t0, $f3
    mul.s      $f11, $f1, $f20                      /* x builds up in $f11 and $f0. */
    add.s      $f14, $f14, $f31
    mul.s      $f13, $f2, $f25                      /* y * row 1, */
    cvt.s.w    $f3, $f3
    mul.s      $f0, $f2, $f23
    add.s      $f14, $f14, $f13
    mul.s      $f13, $f3, $f28                      /* z * row 2. */
    add.s      $f11, $f11, $f29
    add.s      $f15, $f14, $f13                     /* z is complete. */
    mul.s      $f10, $f3, $f26
    c.ole.s    $f15, $f19                           /* At the far limit or beyond. */
    bc1tl      .Lvertex_xy
     addiu      $t3, $zero, OUTSIDE_FAR
    c.ole.s    $f18, $f15                           /* At the near limit or nearer. */
    bc1tl      .Lvertex_xy
     addiu      $t3, $zero, OUTSIDE_NEAR
    or         $t3, $zero, $zero
.Lvertex_xy:
    add.s      $f0, $f11, $f0
    mul.s      $f14, $f1, $f21
    add.s      $f13, $f0, $f10                      /* x is complete, not yet scaled. */
    mul.s      $f11, $f2, $f24
    mfc1       $at, $f13                            /* Its sign, for the code. */
    add.s      $f14, $f14, $f30
    mul.s      $f13, $f13, $f16                     /* Scaled x. */
    add.s      $f14, $f14, $f11
    mul.s      $f10, $f3, $f27
    abs.s      $f0, $f13
    add.s      $f14, $f14, $f10                     /* y is complete. */
    neg.s      $f3, $f15                            /* -z. */
    mul.s      $f14, $f14, $f17                     /* Scaled y. */
    c.ole.s    $f0, $f3
    abs.s      $f11, $f14
    bc1t       .Lvertex_y                           /* |x| <= -z: inside in x. */
     c.ole.s    $f11, $f3                           /* The y test, for the branch at .Lvertex_y. */
    bltzl      $at, .Lvertex_y                      /* x is negative. */
     ori        $t3, $t3, OUTSIDE_X_LOW
    ori        $t3, $t3, OUTSIDE_X_HIGH
.Lvertex_y:
    bc1t       .Lvertex_return                      /* |y| <= -z: inside in y. */
     mfc1       $at, $f14                           /* Sign of the scaled y. */
    bltzl      $at, .Lvertex_return                 /* y is negative. */
     ori        $t3, $t3, OUTSIDE_Y_LOW
    ori        $t3, $t3, OUTSIDE_Y_HIGH
.Lvertex_return:
    jr         $ra
     and        $s2, $s2, $t3                       /* Bits left at the end are common to all vertices so far. */
.size func_150A613C, . - func_150A613C
