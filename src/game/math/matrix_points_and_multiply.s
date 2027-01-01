/* US game: transform a point by a float matrix, and multiply two float
 * matrices. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One unit, ROM-relative 0xA7960:0xA7B80, four routines:
 *
 *   func_150A7960  transform a point, giving x, y and z
 *   func_150A7A00  the same, giving x, y, z and w; first part
 *   func_150A7A14  second part of func_150A7A00, reached only by its return
 *                  address
 *   func_150A7A48  product of two 4x4 matrices
 *
 * A matrix is sixteen floats, element (row r, column c) at 4 * (4r + c),
 * named FMrc below. Points are row vectors with an implied fourth component
 * of 1, so the translation is row 3:
 *   out[c] = x * m[0][c] + y * m[1][c] + z * m[2][c] + m[3][c]
 *
 * Registers shared by func_150A7960 and func_150A7A14:
 *   $a0            the matrix
 *   $f0, $f2, $f4  x, y, z of the point
 *   $t9            return address of the caller of func_150A7A00
 *
 * Do not change: func_150A7960 must keep $a0, $f0, $f2, $f4 and $t9, and must
 * not move $sp, because func_150A7A14 goes on from that state. The delay
 * slots hold stores and the frame release, as in the original.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Stack arguments of func_150A7960 and func_150A7A00: where to store the result. */
.equ ARG_OUT_X,        0x10
.equ ARG_OUT_Y,        0x14
.equ ARG_OUT_Z,        0x18
.equ ARG_OUT_W,        0x1C                 /* func_150A7A00 only */

/* Element offsets in a float matrix. */
.equ FM00,             0x00
.equ FM01,             0x04
.equ FM02,             0x08
.equ FM03,             0x0C
.equ FM10,             0x10
.equ FM11,             0x14
.equ FM12,             0x18
.equ FM13,             0x1C
.equ FM20,             0x20
.equ FM21,             0x24
.equ FM22,             0x28
.equ FM23,             0x2C
.equ FM30,             0x30
.equ FM31,             0x34
.equ FM32,             0x38
.equ FM33,             0x3C
.equ ROW_SIZE,         0x10

/* Stack frame of func_150A7A48. */
.equ FRAME,            0x20
.equ SAVED_F20,        0x00
.equ SAVED_F21,        0x04
.equ SAVED_F22,        0x08
.equ SAVED_F23,        0x0C
.equ SAVED_F24,        0x10
.equ SAVED_F25,        0x14
.equ SAVED_F26,        0x18
.equ SAVED_F27,        0x1C





/* func_150A7960: transform the point (x, y, z, 1) by a matrix; w is not computed.
 *   Inputs:   $a0 = matrix; $a1, $a2, $a3 = x, y, z as float bits;
 *             0x10($sp), 0x14($sp), 0x18($sp) = where to store x, y, z.
 *   Outputs:  the three floats; also left in $f14, $f16, $f18.
 *   Keeps:    $a0-$a3, $f0 = x, $f2 = y, $f4 = z, $t9 (func_150A7A14 needs
 *             $a0, the three floats and $t9).
 *   Clobbers: $t0-$t2, $f0, $f2, $f4 (set as above), $f6, $f8, $f10,
 *             $f12, $f14, $f16, $f18.
 *   All twelve elements it reads (columns 0-2) are read before the first store.
 *   Called from matched C as (matrix, x, y, z, &x, &y, &z), and entered by a
 *   jump from func_150A7A00, when it returns into func_150A7A14.
 */
.type func_150A7960, @function
.globl func_150A7960
func_150A7960:
    mtc1       $a1, $f0                             /* x */
    mtc1       $a2, $f2                             /* y */
    mtc1       $a3, $f4                             /* z */
/* Column 0: the new x. */
    lwc1       $f6, FM00($a0)
    lwc1       $f8, FM10($a0)
    mul.s      $f6, $f6, $f0
    lwc1       $f10, FM20($a0)
    mul.s      $f8, $f8, $f2
    lwc1       $f12, FM30($a0)
    mul.s      $f10, $f10, $f4
    add.s      $f6, $f6, $f8
    add.s      $f10, $f10, $f12
    lw         $t0, ARG_OUT_X($sp)
    add.s      $f14, $f6, $f10                      /* New x. */
/* Column 1: the new y. */
    lwc1       $f6, FM01($a0)
    lwc1       $f8, FM11($a0)
    mul.s      $f6, $f6, $f0
    lwc1       $f10, FM21($a0)
    mul.s      $f8, $f8, $f2
    lwc1       $f12, FM31($a0)
    mul.s      $f10, $f10, $f4
    add.s      $f6, $f6, $f8
    add.s      $f10, $f10, $f12
    lw         $t1, ARG_OUT_Y($sp)
    add.s      $f16, $f6, $f10                      /* New y. */
/* Column 2: the new z. The stores of x and y are mixed in. */
    lwc1       $f6, FM02($a0)
    lwc1       $f8, FM12($a0)
    mul.s      $f6, $f6, $f0
    lwc1       $f10, FM22($a0)
    mul.s      $f8, $f8, $f2
    lwc1       $f12, FM32($a0)
    mul.s      $f10, $f10, $f4
    lw         $t2, ARG_OUT_Z($sp)
    add.s      $f6, $f6, $f8
    swc1       $f14, 0x0($t0)                       /* Store x. */
    add.s      $f10, $f10, $f12
    swc1       $f16, 0x0($t1)                       /* Store y. */
    add.s      $f18, $f6, $f10                      /* New z. */
    jr         $ra                                  /* Returns into func_150A7A14 when entered from func_150A7A00. */
     swc1       $f18, 0x0($t2)                      /* Store z. */
.size func_150A7960, . - func_150A7960

/* func_150A7A00: transform the point (x, y, z, 1) by a matrix, with w.
 *   Inputs:   as func_150A7960, and 0x1C($sp) = where to store w.
 *   Outputs:  the four floats; x and y also left in $f14 and $f16, w in $f18.
 *   Keeps:    $a0-$a3.
 *   Clobbers: $t0-$t2, $t9, $ra (left holding func_150A7A14's address), $f0,
 *             $f2, $f4, $f6, $f8, $f10, $f12, $f14, $f16, $f18.
 *   Returns:  through func_150A7A14's jr $t9. No stack frame: the caller's
 *             address waits in $t9 while $ra makes func_150A7960 return
 *             into func_150A7A14.
 *   Column 3 is read after x, y and z are stored, so those three must not be
 *   stored over the matrix's column 3.
 *   Called from matched C as (matrix, x, y, z, &x, &y, &z, &w).
 */
.type func_150A7A00, @function
.globl func_150A7A00
func_150A7A00:
    or         $t9, $ra, $zero                      /* Keep the caller's return address. */
    lui        $ra, %hi(func_150A7A14)
    addiu      $ra, $ra, %lo(func_150A7A14)         /* func_150A7960 will return to func_150A7A14. */
    j          func_150A7960                        /* Stores x, y and z. */
     nop
.size func_150A7A00, . - func_150A7A00

/* func_150A7A14: second part of func_150A7A00; computes and stores w.
 *   Entered only by func_150A7960's return, never called.
 *   Inputs:   $a0 = matrix; $f0, $f2, $f4 = x, y, z; $t9 = return address;
 *             0x1C($sp) = where to store w.
 *   Outputs:  the float w; also left in $f18.
 *   Clobbers: $t2, $f6, $f8, $f10, $f12, $f18.
 *   Returns:  jr $t9, to the caller of func_150A7A00.
 */
.type func_150A7A14, @function
/* Column 3: the new w. */
.globl func_150A7A14
func_150A7A14:
    lwc1       $f6, FM03($a0)
    lwc1       $f8, FM13($a0)
    mul.s      $f6, $f6, $f0
    lwc1       $f10, FM23($a0)
    mul.s      $f8, $f8, $f2
    lwc1       $f12, FM33($a0)
    mul.s      $f10, $f10, $f4
    add.s      $f6, $f6, $f8
    add.s      $f10, $f10, $f12
    lw         $t2, ARG_OUT_W($sp)
    add.s      $f18, $f6, $f10                      /* New w. */
    jr         $t9                                  /* Back to func_150A7A00's caller. */
     swc1       $f18, 0x0($t2)                      /* Store w. */
.size func_150A7A14, . - func_150A7A14

/* func_150A7A48: multiply two 4x4 float matrices, out = a * b.
 *   Inputs:   $a0 = a, $a1 = b, $a2 = out.
 *   Outputs:  the product at out. For row vectors it applies a first, then b.
 *   Keeps:    $a1, $a3 and $f20-$f27 (saved in the frame).
 *   Clobbers: $t0, $f0-$f19. $a0 and $a2 are left 0x40 higher.
 *   out may be a or b itself: b is read completely first, and each row of a is
 *   read before the same row of out is written. Matched C uses both forms
 *   (game_EC420.c, game_44C40.c).
 *   The first save is made below $sp, before the frame is allocated.
 *   Odd-numbered float registers are used as separate singles.
 */
.type func_150A7A48, @function
.globl func_150A7A48
func_150A7A48:
    swc1       $f20, SAVED_F20-FRAME($sp)
    addiu      $sp, $sp, -FRAME
    swc1       $f21, SAVED_F21($sp)
    addiu      $t0, $zero, 0x4                      /* Rows to go. */
    swc1       $f22, SAVED_F22($sp)
    swc1       $f23, SAVED_F23($sp)
    swc1       $f24, SAVED_F24($sp)
    swc1       $f25, SAVED_F25($sp)
    swc1       $f26, SAVED_F26($sp)
    swc1       $f27, SAVED_F27($sp)
/* All of b: element (r,c) in $f(4r + c). */
    lwc1       $f0, FM00($a1)
    lwc1       $f1, FM01($a1)
    lwc1       $f2, FM02($a1)
    lwc1       $f3, FM03($a1)
    lwc1       $f4, FM10($a1)
    lwc1       $f5, FM11($a1)
    lwc1       $f6, FM12($a1)
    lwc1       $f7, FM13($a1)
    lwc1       $f8, FM20($a1)
    lwc1       $f9, FM21($a1)
    lwc1       $f10, FM22($a1)
    lwc1       $f11, FM23($a1)
    lwc1       $f12, FM30($a1)
    lwc1       $f13, FM31($a1)
    lwc1       $f14, FM32($a1)
    lwc1       $f15, FM33($a1)
/* One pass makes one row of out from the same row of a, a[r][0..3] in $f16-$f19:
 *   out[r][c] = a[r][0] * b[0][c] + a[r][1] * b[1][c] + a[r][2] * b[2][c]
 *               + a[r][3] * b[3][c]
 * The sums build up in $f20, $f22, $f24 and $f26 for columns 0 to 3; $f21 and
 * $f25, $f23 and $f27 hold the products being added. The columns are interleaved.
 */
.Lmul_next_row:
    addiu      $a0, $a0, ROW_SIZE
    lwc1       $f16, FM00-ROW_SIZE($a0)             /* a[r][0] */
    lwc1       $f17, FM01-ROW_SIZE($a0)             /* a[r][1] */
    mul.s      $f20, $f16, $f0
    lwc1       $f18, FM02-ROW_SIZE($a0)             /* a[r][2] */
    mul.s      $f22, $f16, $f1
    lwc1       $f19, FM03-ROW_SIZE($a0)             /* a[r][3] */
    mul.s      $f21, $f17, $f4
    addiu      $t0, $t0, -0x1
    mul.s      $f23, $f17, $f5
    add.s      $f20, $f20, $f21
    mul.s      $f21, $f18, $f8
    add.s      $f22, $f22, $f23
    mul.s      $f23, $f18, $f9
    add.s      $f20, $f20, $f21
    mul.s      $f24, $f16, $f2
    add.s      $f22, $f22, $f23
    mul.s      $f21, $f19, $f12
    addiu      $a2, $a2, ROW_SIZE
    add.s      $f20, $f20, $f21                     /* Column 0 complete. */
    mul.s      $f23, $f19, $f13
    swc1       $f20, FM00-ROW_SIZE($a2)
    mul.s      $f26, $f16, $f3
    add.s      $f22, $f22, $f23                     /* Column 1 complete. */
    mul.s      $f25, $f17, $f6
    swc1       $f22, FM01-ROW_SIZE($a2)
    mul.s      $f27, $f17, $f7
    add.s      $f24, $f24, $f25
    mul.s      $f25, $f18, $f10
    add.s      $f26, $f26, $f27
    mul.s      $f27, $f18, $f11
    add.s      $f24, $f24, $f25
    mul.s      $f25, $f19, $f14
    add.s      $f26, $f26, $f27
    mul.s      $f27, $f19, $f15
    add.s      $f24, $f24, $f25                     /* Column 2 complete. */
    add.s      $f26, $f26, $f27                     /* Column 3 complete. */
    swc1       $f24, FM02-ROW_SIZE($a2)
    bnez       $t0, .Lmul_next_row
     swc1       $f26, FM03-ROW_SIZE($a2)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f21, SAVED_F21($sp)
    lwc1       $f22, SAVED_F22($sp)
    lwc1       $f23, SAVED_F23($sp)
    lwc1       $f24, SAVED_F24($sp)
    lwc1       $f25, SAVED_F25($sp)
    lwc1       $f26, SAVED_F26($sp)
    lwc1       $f27, SAVED_F27($sp)
    jr         $ra
     addiu      $sp, $sp, FRAME
.size func_150A7A48, . - func_150A7A48

/* Original alignment. */
    nop
    nop
