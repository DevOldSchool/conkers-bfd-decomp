/* US game: float rotation matrix from three angles in degrees.
 * Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA8050:0xA81A0.
 *
 *   func_150A8050  build a 4x4 float rotation matrix
 *
 * The matrix is sixteen floats, element (row r, column c) at 4 * (4r + c),
 * named FMrc below. With s and c the sine and cosine of angles 1, 2 and 3:
 *
 *   c2*c3               c2*s3               -s2      0
 *   s1*s2*c3 - c1*s3    s1*s2*s3 + c1*c3    s1*c2    0
 *   c1*s2*c3 + s1*s3    c1*s2*s3 - s1*c3    c1*c2    0
 *   0                   0                   0        1
 *
 * For row vectors, as func_150A7960 uses them, this turns by angle 1 about x,
 * then by angle 2 about y, then by angle 3 about z. func_150A7DF0 builds the
 * matrix of the same formula in fixed point, with func_15047C00 and
 * func_15047D60.
 *
 * Used from outside:
 *   D_8009F6C0     float 0.017453292 (pi / 180), degrees to radians
 *   func_150AD780  cosine of $f12 in $f0; adds a quarter turn and falls into
 *                  func_150AD78C
 *   func_150AD78C  sine of $f12 in $f0
 *   Both are leaves that touch no memory on the stack and write only $at, $t0,
 *   $t1, $f0, $f10, $f12, $f16 and $f18.
 *
 * Do not change: the frame is released in two parts, so $ra and the float
 * registers are saved and reloaded at different offsets; and the delay slots,
 * which pass the angle to each call and store the last element.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

.equ FLOAT_1_0,        0x3F800000

/* The 0x30 frame. Its low 0x10 bytes are released after the last call. */
.equ FRAME,            0x30
.equ FRAME_LOW,        0x10
.equ FRAME_HIGH,       0x20
.equ SAVED_DEST,       0x08                 /* in the low part */
/* Offsets in the high part. */
.equ SAVED_RA,         0x00
.equ SAVED_F20,        0x04
.equ SAVED_F22,        0x08
.equ SAVED_F24,        0x0C
.equ SAVED_F26,        0x10
.equ SAVED_F28,        0x14
.equ SAVED_F30,        0x18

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


/* func_150A8050: build a rotation matrix.
 *   Inputs:   $a0 = destination, sixteen floats; $a1, $a2, $a3 = angles 1, 2
 *             and 3 in degrees, as float bits.
 *   Outputs:  the matrix; $a0 is unchanged on return.
 *   Keeps:    $f20, $f22, $f24, $f26, $f28, $f30, $ra (saved in the frame);
 *             $a1-$a3.
 *   Clobbers: $at, $t0, $t1, $f0, $f2, $f4, $f6, $f8, $f10, $f12, $f14, $f16,
 *             $f18.
 *   Called from matched C as (matrix, angle 1, angle 2, angle 3). One caller,
 *   func_1518A914, then writes a translation into row 3 and scales the 3x3
 *   part.
 */
.type func_150A8050, @function
.globl func_150A8050
func_150A8050:
    swc1       $f24, FRAME_LOW+SAVED_F24-FRAME($sp) /* Saved below $sp, before the frame is allocated. */
    addiu      $sp, $sp, -FRAME
    swc1       $f26, FRAME_LOW+SAVED_F26($sp)
    mtc1       $a1, $f24                            /* Angle 1. */
    swc1       $f28, FRAME_LOW+SAVED_F28($sp)
    swc1       $f30, FRAME_LOW+SAVED_F30($sp)
    mtc1       $a2, $f26                            /* Angle 2. */
    sw         $ra, FRAME_LOW+SAVED_RA($sp)
    lui        $at, %hi(D_8009F6C0)
    lwc1       $f30, %lo(D_8009F6C0)($at)           /* Degrees to radians. */
    sw         $a0, SAVED_DEST($sp)
    mtc1       $a3, $f28                            /* Angle 3. */
    swc1       $f22, FRAME_LOW+SAVED_F22($sp)
    mul.s      $f24, $f24, $f30                     /* Angle 1 in radians. */
    swc1       $f20, FRAME_LOW+SAVED_F20($sp)
    jal        func_150AD780
     mov.s      $f12, $f24
    mov.s      $f20, $f0                            /* c1 */
    jal        func_150AD78C
     mov.s      $f12, $f24
    mov.s      $f22, $f0                            /* s1 */
    mul.s      $f26, $f26, $f30                     /* Angle 2 in radians. */
    jal        func_150AD780
     mov.s      $f12, $f26
    mov.s      $f24, $f0                            /* c2, over angle 1. */
    jal        func_150AD78C
     mov.s      $f12, $f26
    mov.s      $f26, $f0                            /* s2, over angle 2. */
    mul.s      $f30, $f28, $f30                     /* Angle 3 in radians, over the factor. */
    jal        func_150AD780
     mov.s      $f12, $f30
    mov.s      $f28, $f0                            /* c3, over angle 3 in degrees. */
    jal        func_150AD78C
     mov.s      $f12, $f30
    mov.s      $f30, $f0                            /* s3, over angle 3 in radians. */
    lw         $a0, SAVED_DEST($sp)
    addiu      $sp, $sp, FRAME_LOW                  /* First part of the release. */
/* The nine products, mixed with the stores.
 * Now $f20 = c1, $f22 = s1, $f24 = c2, $f26 = s2, $f28 = c3, $f30 = s3.
 */
    mul.s      $f0, $f24, $f28                      /* (0,0) = c2*c3 */
    neg.s      $f4, $f26                            /* (0,2) = -s2 */
    swc1       $f0, FM00($a0)
    mul.s      $f2, $f24, $f30                      /* (0,1) = c2*s3 */
    swc1       $f4, FM02($a0)
    mul.s      $f18, $f22, $f26                     /* s1*s2 */
    sw         $zero, FM03($a0)
    mul.s      $f6, $f18, $f28                      /* s1*s2*c3 */
    sw         $zero, FM13($a0)
    mul.s      $f8, $f20, $f30                      /* c1*s3 */
    sw         $zero, FM23($a0)
    sub.s      $f6, $f6, $f8                        /* (1,0) = s1*s2*c3 - c1*s3 */
    swc1       $f2, FM01($a0)
    mul.s      $f8, $f18, $f30                      /* s1*s2*s3 */
    swc1       $f6, FM10($a0)
    mul.s      $f10, $f20, $f28                     /* c1*c3 */
    add.s      $f8, $f8, $f10                       /* (1,1) = s1*s2*s3 + c1*c3 */
    mul.s      $f10, $f22, $f24                     /* (1,2) = s1*c2 */
    swc1       $f8, FM11($a0)
    mul.s      $f26, $f20, $f26                     /* c1*s2, over s2. */
    sw         $zero, FM30($a0)
    mul.s      $f12, $f26, $f28                     /* c1*s2*c3 */
    sw         $zero, FM31($a0)
    mul.s      $f14, $f22, $f30                     /* s1*s3 */
    sw         $zero, FM32($a0)
    add.s      $f12, $f12, $f14                     /* (2,0) = c1*s2*c3 + s1*s3 */
    swc1       $f10, FM12($a0)
    mul.s      $f14, $f26, $f30                     /* c1*s2*s3 */
    swc1       $f12, FM20($a0)
    mul.s      $f16, $f22, $f28                     /* s1*c3 */
    lui        $at, (FLOAT_1_0 >> 16)
    mtc1       $at, $f18                            /* For (3,3). */
    sub.s      $f14, $f14, $f16                     /* (2,1) = c1*s2*s3 - s1*c3 */
    mul.s      $f16, $f20, $f24                     /* (2,2) = c1*c2 */
    swc1       $f14, FM21($a0)
    swc1       $f16, FM22($a0)
    lw         $ra, SAVED_RA($sp)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f22, SAVED_F22($sp)
    lwc1       $f24, SAVED_F24($sp)
    lwc1       $f26, SAVED_F26($sp)
    lwc1       $f28, SAVED_F28($sp)
    lwc1       $f30, SAVED_F30($sp)
    addiu      $sp, $sp, FRAME_HIGH
    jr         $ra
     swc1       $f18, FM33($a0)                     /* (3,3) = 1.0 */
.size func_150A8050, . - func_150A8050

/* Original alignment. */
    nop

/* The unit's .rodata, 0x8009F6C0-0x8009F6C4 and padding to 0x8009F6D0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F6C0
D_8009F6C0:
    .float 0.017453292                          /* pi/180, degrees to radians; func_150A8050 loads it at 0x150A8074. */
.balign 16
