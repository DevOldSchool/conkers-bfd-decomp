/* US game: draw one textured sprite of the effect list, laid out upright and
 * then turned by its two angles. Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xA6860:0xA6FA0.
 *
 *   func_150A6860  make the four corners of a sprite and append its display list
 *     func_150A6A5C  inside it: the corners are laid out, apply the two turns
 *     func_150A6E3C  inside it: the colour combiner is set, go on with the alpha
 *     func_150A6F2C  inside it: the modes are dealt with, append vertices and triangles
 *
 * The three inner labels are reached only by jumps, branches and fall-through
 * inside this span. They are not separate functions.
 *
 * The routine is the draw callback of effect class 14 in D_8008B4A8
 * (src/done/game/game_1944C0.c). func_15168800 there makes such an effect: a
 * link header of 0x10 bytes, then 0xA8 bytes copied from its caller's packet.
 * The SPR_ offsets below count from the end of that header ($s1 here):
 *
 *   +0x00  2 x 4 vertices of 16 bytes, one set per value of D_800BE9C0. Only the
 *          position half of each vertex is written here; func_1516865C sets the
 *          texture coordinates and the colours when the packet is made.
 *   +0x88  animation position, 1/256 of a frame
 *   +0x8C  position x, y, z
 *   +0x92  half width, half height
 *   +0x98  flags
 *   +0x9C  two angles; only the high byte is used, 256 steps to a turn
 *   +0xA0  index of the texture in D_8008CA4C
 *   +0xA4  alpha
 *
 * Globals (names kept from the reference; meanings read from this code and
 * from the C that shares them):
 *   D_800DBFF0  view records of 0x9A0 bytes
 *   D_8008CA4C  pointers to texture descriptions (TextureSource in C)
 *   D_800DD1D0  sine, then cosine, of the first view's yaw (func_15167310)
 *   D_800BE9C0  which of the two vertex sets belongs to this frame
 *   D_800D2C9C  0, or 0x8000 when the last loaded texture has a palette
 *   D_800DD1B4, D_800DD1B8  image and frame of the texture loaded last
 *   D_800DD1BC  number of the blend mode recorded last, 0 for none
 *   D_800DD1BE  number of the combiner set last, 0 for none
 *   D_800DD1C6  primitive alpha set last
 *
 * func_151674F8 resets the last five before it draws each effect class: the
 * two mode numbers to 0, the others to -1.
 *
 * Do not "fix" the following; the bytes depend on them:
 *   - C declares D_800DD1B4 and D_800DD1B8 as words. This routine reads and
 *     writes only their first (high) halfword.
 *   - $t2 has no value of its own when no combiner flag is set; see
 *     .Lspr_combiner_check.
 *   - func_15094F70 takes nine arguments in C, but only eight are passed. The
 *     ninth is read from 0x20($sp), where this frame keeps the caller's $s0.
 *     The C code hands it on to func_150950D4, which passes it to
 *     func_1510D0EC when the image word is below 0x10000000.
 *   - the bare cvt.w.s conversions, the nops between multiplies, and every
 *     delay slot.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4
/* Values the extracted reference names as D_ symbols although no object is
 * linked at them: device registers and plain numbers. They are defined here
 * as absolute values, so %hi and %lo of them assemble to plain immediates
 * with no relocation, as in the report's reference. */
.equ D_A0000000, 0xA0000000
.equ D_A0000010, 0xA0000010
.equ D_A0000020, 0xA0000020
.equ D_A0000030, 0xA0000030

.equ FRAME_SIZE,            0x50
.equ FRAME_ARG5,            0x10            /* arguments 5 to 8 of func_15094F70 */
.equ FRAME_ARG6,            0x14
.equ FRAME_ARG7,            0x18
.equ FRAME_ARG8,            0x1C
.equ FRAME_S0,              0x20
.equ FRAME_S1,              0x24
.equ FRAME_S2,              0x28
.equ FRAME_S3,              0x2C
.equ FRAME_S4,              0x30
.equ FRAME_F20,             0x34            /* $f20-$f23 are four separate singles */
.equ FRAME_F21,             0x38
.equ FRAME_F22,             0x3C
.equ FRAME_F23,             0x40
.equ FRAME_RA,              0x44

.equ EFFECT_HEADER_SIZE,    0x10

/* The sprite, from the end of its effect header. */
.equ SPR_ANIM,              0x88
.equ SPR_X,                 0x8C
.equ SPR_Y,                 0x8E
.equ SPR_Z,                 0x90
.equ SPR_HALF_WIDTH,        0x92
.equ SPR_HALF_HEIGHT,       0x94
.equ SPR_FLAGS,             0x98
.equ SPR_ANGLE_X,           0x9C
.equ SPR_ANGLE_Z,           0x9E
.equ SPR_TEXTURE,           0xA0
.equ SPR_ALPHA,             0xA4

/* Bits of SPR_FLAGS read here. */
.equ SPRF_COMBINE_1,        0x0008          /* the first of these five that is set picks the combiner */
.equ SPRF_COMBINE_2,        0x0010
.equ SPRF_COMBINE_4,        0x0400
.equ SPRF_COMBINE_5,        0x1000
.equ SPRF_COMBINE_6,        0x2000          /* also asks for blend mode 3 when SPRF_CUTOUT is clear */
.equ SPRF_CUTOUT,           0x0020          /* blend mode 1 */
.equ SPRF_ABOVE,            0x0200          /* the sprite stands on its position */
.equ SPRF_BELOW,            0x4000          /* the sprite hangs from its position */
.equ SPRF_PRIM_ALPHA,       0x0800          /* set the primitive alpha */
.equ SPRF_VIEW_TEST,        0x8000          /* not drawn in a view with VIEW_FLAG_1 */

.equ VIEW_SIZE,             0x9A0
.equ VIEW_FLAGS,            0x5F0
.equ VIEW_FLAG_1,           0x1

.equ IMAGE_TABLE_MIN,       0x10000000      /* signed test: words 0x10000000-0x7FFFFFFF are a table of images, one
                                             * per frame; negative words count as below (func_15095060 in C
                                             * tests unsigned) */

/* Display-list words. The combiner names give colour, then alpha. */
.equ CMD_PIPE_SYNC,         0xE7000000
.equ CMD_PRIM_COLOR,        0xFA000000
.equ CMD_VERTEX_4,          0x01004008      /* four vertices into slots 0-3 */
.equ CMD_TRIANGLE_021,      0x05000402
.equ CMD_TRIANGLE_032,      0x05000604
.equ COMBINE_1_W0,          0xFC121824      /* texel x shade, texel x shade */
.equ COMBINE_1_W1,          0xFF33FFFF
.equ COMBINE_2_W0,          0xFCFFFFFF      /* texel, texel */
.equ COMBINE_2_W1,          0xFFFCF279
.equ COMBINE_4_W0,          0xFC123224      /* texel x shade, primitive x texel */
.equ COMBINE_4_W1,          0xFF67FFFF
.equ COMBINE_5_W0,          0xFCFFB3FF      /* shade, primitive x texel */
.equ COMBINE_5_W1,          0xFF667F3F
.equ COMBINE_6_W0,          0xFC1235FF      /* texel 0 x shade, primitive x texel 1; second cycle passes it on */
.equ COMBINE_6_W1,          0xFFFFFE38
.equ COMBINE_NONE_W0,       0xFCFF99FF      /* shade, texel x shade */
.equ COMBINE_NONE_W1,       0xFF327F3F
.equ MODE_2CYCLE_W0,        0xEF182C0F      /* set-other-modes: two cycles, perspective, bilinear */
.equ MODE_1CYCLE_W0,        0xEF082C0F      /* the same with one cycle */
.equ MODE_BLEND_2CYCLE_W1,  0x0C184B50      /* alpha blend, depth compared but not written */
.equ MODE_CUTOUT_W1,        0x0F0A3238      /* opaque, coverage taken from alpha, depth compared and written */
.equ MODE_BLEND_W1,         0x00504B50      /* alpha blend, depth compared but not written */



/* func_150A6860: draw one sprite. It is laid out upright, facing by the first
 * view's yaw, and then turned about the world x and z axes by its two angles.
 *   Inputs:   $a0 = display list, $a1 = effect, $a2 = view index. Declared in C
 *             as void *func_150A6860(void *, void *, s16).
 *   Outputs:  $v0 = next free display-list entry, or $a0 unchanged when the
 *             sprite is skipped for this view.
 *             Writes the positions of this frame's four vertices, and the
 *             D_800DD1Bx / D_800DD1C6 records of the modes it sets.
 *   Keeps:    $s0-$s4, $f20-$f23, $ra (in the frame).
 *   Clobbers: $at, $v0, $a0-$a3, $t0-$t7, $f0-$f15, HI/LO, and whatever the
 *             callees do not keep.
 *   Registers through the body:
 *     $s0  next free display-list entry
 *     $s1  sprite (SPR_ offsets)
 *     $s2  1 while no texture was loaded and no pipe sync appended yet; a mode
 *          change then needs the sync
 *     $s3, $s4    the two angles, 0-255
 *     $f20, $f21  sine and cosine of the first angle
 *     $f22, $f23  sine and cosine of the second angle
 *     $f0-$f11    x, y, z of corners 0, 1, 2, 3, one single in each register
 */
.type func_150A6860, @function
.globl func_150A6860
func_150A6860:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, FRAME_S0($sp)
    sw         $s1, FRAME_S1($sp)
    sw         $s2, FRAME_S2($sp)
    sw         $s3, FRAME_S3($sp)
    sw         $s4, FRAME_S4($sp)
    swc1       $f20, FRAME_F20($sp)
    swc1       $f21, FRAME_F21($sp)
    swc1       $f22, FRAME_F22($sp)
    swc1       $f23, FRAME_F23($sp)
    sw         $ra, FRAME_RA($sp)
    addiu      $s1, $a1, EFFECT_HEADER_SIZE         /* Skip the effect's link header. */
    lhu        $t7, SPR_FLAGS($s1)
    andi       $t0, $t7, SPRF_VIEW_TEST
    beqz       $t0, .Lspr_find_image                /* No view test: draw. */
     or         $s0, $a0, $zero                     /* Display list. */
    lui        $t0, %hi(D_800DBFF0)
    addiu      $t0, $t0, %lo(D_800DBFF0)
    addiu      $t1, $zero, VIEW_SIZE
    mult       $t1, $a2
    mflo       $t1
    addu       $t0, $t0, $t1                        /* Record of view $a2. */
    lw         $t0, VIEW_FLAGS($t0)
    andi       $t0, $t0, VIEW_FLAG_1
    bnez       $t0, .Lspr_return                    /* The view has the flag set: append nothing. */
/* Find out which image the sprite needs: $t1 = texture description,
 * $t3 = image, $t0 = frame.
 */
.Lspr_find_image:
     lbu        $t1, SPR_TEXTURE($s1)               /* Also the delay slot of the branch above. */
    lh         $t0, SPR_ANIM($s1)
    sll        $t1, $t1, 2
    lui        $t2, %hi(D_8008CA4C)
    addiu      $t2, $t2, %lo(D_8008CA4C)
    addu       $t1, $t1, $t2
    lw         $t1, 0x0($t1)                        /* Texture description. */
    srl        $t0, $t0, 8                          /* Whole frames. */
    lw         $t3, 0x0($t1)                        /* Image: an id or a table. */
    lui        $t2, (IMAGE_TABLE_MIN >> 16)
    slt        $at, $t3, $t2                        /* Signed, so an address of 0x80000000 and up also counts as below. */
    bnez       $at, .Lspr_compare_image             /* Not a table by that test: keep the word and the frame. */
     nop
    sll        $t2, $t0, 2
    addu       $t3, $t3, $t2
    lw         $t3, 0x0($t3)                        /* Image of this frame. */
    addiu      $t0, $zero, 0x0                      /* The table entry is the frame itself. */
/* Compare with the texture loaded last. Only a sign-extended halfword is
 * kept, so an image word that does not fit in one is loaded every time.
 */
.Lspr_compare_image:
    lui        $t2, %hi(D_800DD1B4)
    lh         $t2, %lo(D_800DD1B4)($t2)
    bne        $t3, $t2, .Lspr_load_image           /* Another image: load. */
     nop
    lui        $t2, %hi(D_800DD1B8)
    lh         $t2, %lo(D_800DD1B8)($t2)
    beq        $t0, $t2, .Lspr_angles               /* Same image and frame: skip the load. */
     addiu      $s2, $zero, 0x1                     /* Assume nothing loaded (the load path clears it). */
/* Load the texture: $v0 = func_15094F70(display list, texture description,
 * animation position, 0, 0, 0, 0, 2), the last four on the stack.
 */
.Lspr_load_image:
    lui        $at, %hi(D_800DD1B4)
    sh         $t3, %lo(D_800DD1B4)($at)            /* Remember the image (halfword). */
    addiu      $s2, $zero, 0x0                      /* The load is appended: no sync wanted. */
    lui        $at, %hi(D_800DD1B8)
    sh         $t0, %lo(D_800DD1B8)($at)            /* Remember the frame (halfword). */
    or         $a0, $s0, $zero
    or         $a1, $t1, $zero
    lh         $a2, SPR_ANIM($s1)                   /* With its fraction. */
    sw         $zero, FRAME_ARG5($sp)
    addiu      $a3, $zero, 0x0
    sw         $a3, FRAME_ARG6($sp)
    sw         $zero, FRAME_ARG7($sp)
    addiu      $a3, $zero, 0x2
    sw         $a3, FRAME_ARG8($sp)
    jal        func_15094F70
     or         $a3, $zero, $zero
    or         $s0, $v0, $zero                      /* Display list after the load. */
/* Sine and cosine of the two angles. An angle of 0 is not looked up and its
 * turn is left out further down.
 */
.Lspr_angles:
    lhu        $s3, SPR_ANGLE_X($s1)
    lhu        $s4, SPR_ANGLE_Z($s1)
    srl        $s3, $s3, 8
    beqz       $s3, .Lspr_second_angle              /* First angle is 0. */
     srl        $s4, $s4, 8
    jal        func_15048A40                        /* Sine; the angle is in 1/256 turns. */
     or         $a0, $s3, $zero
    mov.s      $f20, $f0
    jal        func_150489B0                        /* Cosine. */
     or         $a0, $s3, $zero
    mov.s      $f21, $f0
.Lspr_second_angle:
    beqz       $s4, .Lspr_corners                   /* Second angle is 0. */
     nop
    jal        func_15048A40                        /* Sine. */
     or         $a0, $s4, $zero
    mov.s      $f22, $f0
    jal        func_150489B0                        /* Cosine. */
     or         $a0, $s4, $zero
    mov.s      $f23, $f0
/* Lay the corners out in a vertical plane that follows the first view's yaw.
 * Corners 0 and 3 lie on one side, 1 and 2 on the other:
 *   x = +/- half width * cos(yaw), z = -/+ half width * sin(yaw)
 * Corners 0 and 1 are the lower edge, 2 and 3 the upper edge.
 */
.Lspr_corners:
    lh         $t0, SPR_HALF_WIDTH($s1)             /* Half width. */
    lui        $t1, %hi(D_800DD1D0)
    addiu      $t1, $t1, %lo(D_800DD1D0)
    mtc1       $t0, $f12
    lwc1       $f14, 0x0($t1)                       /* Sine of the yaw. */
    cvt.s.w    $f12, $f12
    lwc1       $f13, 0x4($t1)                       /* Cosine of the yaw. */
    mul.s      $f0, $f12, $f13                      /* x of corner 0. */
    lh         $t0, SPR_HALF_HEIGHT($s1)            /* Half height. */
    mov.s      $f9, $f0                             /* x of corner 3. */
    neg.s      $f3, $f0                             /* x of corner 1. */
    neg.s      $f6, $f0                             /* x of corner 2. */
    mul.s      $f5, $f12, $f14                      /* z of corner 1. */
    mtc1       $t0, $f12
    mov.s      $f8, $f5                             /* z of corner 2. */
    neg.s      $f2, $f5                             /* z of corner 0. */
    neg.s      $f11, $f5                            /* z of corner 3. */
    lhu        $t7, SPR_FLAGS($s1)                  /* Flags again; the calls do not keep $t7. */
    cvt.s.w    $f12, $f12
    andi       $t0, $t7, SPRF_ABOVE
    beqz       $t0, .Lspr_not_above
     lui        $at, (0x40000000 >> 16)             /* 2.0f, used only on the fall-through path. */
    mtc1       $at, $f13
    mtc1       $zero, $f1                           /* Lower edge at the position, */
    mul.s      $f7, $f12, $f13                      /* upper edge two half heights above it. */
    mtc1       $zero, $f4
    j          func_150A6A5C
     mov.s      $f10, $f7
.Lspr_not_above:
    andi       $t0, $t7, SPRF_BELOW
    beqz       $t0, .Lspr_centred
     lui        $at, (0xC0000000 >> 16)             /* -2.0f, used only on the fall-through path. */
    mtc1       $at, $f13
    mtc1       $zero, $f7                           /* Upper edge at the position, */
    mul.s      $f1, $f12, $f13                      /* lower edge two half heights below it. */
    mtc1       $zero, $f10
    j          func_150A6A5C
     mov.s      $f4, $f1
/* Neither flag: the position is the middle of the sprite. */
.Lspr_centred:
    neg.s      $f1, $f12                            /* Lower edge. */
    mov.s      $f7, $f12                            /* Upper edge. */
    mov.s      $f10, $f12
    mov.s      $f4, $f1
/* Entered from the three ways of placing the edges. Turn all four corners
 * about the world x axis by the first angle, with s = $f20 and c = $f21:
 *   y' = y * c + z * s,  z' = z * c - y * s
 */
.globl func_150A6A5C
func_150A6A5C:
    beqz       $s3, .Lspr_second_turn               /* First angle is 0: no turn. */
     nop
    mul.s      $f12, $f1, $f21                      /* Corner 0. */
    nop
    mul.s      $f13, $f2, $f20
    nop
    mul.s      $f2, $f2, $f21
    add.s      $f12, $f12, $f13
    mul.s      $f1, $f1, $f20
    nop
    mul.s      $f14, $f4, $f21                      /* Corner 1. */
    sub.s      $f2, $f2, $f1
    mul.s      $f15, $f5, $f20
    mov.s      $f1, $f12
    mul.s      $f5, $f5, $f21
    add.s      $f14, $f14, $f15
    mul.s      $f4, $f4, $f20
    nop
    mul.s      $f12, $f7, $f21                      /* Corner 2. */
    sub.s      $f5, $f5, $f4
    mul.s      $f13, $f8, $f20
    mov.s      $f4, $f14
    mul.s      $f8, $f8, $f21
    add.s      $f12, $f12, $f13
    mul.s      $f7, $f7, $f20
    nop
    mul.s      $f14, $f10, $f21                     /* Corner 3. */
    sub.s      $f8, $f8, $f7
    mul.s      $f15, $f11, $f20
    mov.s      $f7, $f12
    mul.s      $f11, $f11, $f21
    add.s      $f14, $f14, $f15
    mul.s      $f10, $f10, $f20
    sub.s      $f11, $f11, $f10
    mov.s      $f10, $f14
/* Turn the corners about the world z axis by the second angle, with s = $f22
 * and c = $f23:
 *   y' = y * c + x * s,  x' = x * c - y * s
 */
.Lspr_second_turn:
    beqz       $s4, .Lspr_store_vertices            /* Second angle is 0: no turn. */
     nop
    mul.s      $f12, $f1, $f23                      /* Corner 0. */
    nop
    mul.s      $f13, $f0, $f22
    nop
    mul.s      $f0, $f0, $f23
    add.s      $f12, $f12, $f13
    mul.s      $f1, $f1, $f22
    nop
    mul.s      $f14, $f4, $f23                      /* Corner 1. */
    sub.s      $f0, $f0, $f1
    mul.s      $f15, $f3, $f22
    mov.s      $f1, $f12
    mul.s      $f3, $f3, $f23
    add.s      $f14, $f14, $f15
    mul.s      $f4, $f4, $f22
    nop
    mul.s      $f12, $f7, $f23                      /* Corner 2. */
    sub.s      $f3, $f3, $f4
    mul.s      $f13, $f6, $f22
    mov.s      $f4, $f14
    mul.s      $f6, $f6, $f23
    add.s      $f12, $f12, $f13
    mul.s      $f7, $f7, $f22
    nop
    mul.s      $f14, $f10, $f23                     /* Corner 3. */
    sub.s      $f6, $f6, $f7
    mul.s      $f15, $f9, $f22
    mov.s      $f7, $f12
    mul.s      $f9, $f9, $f23
    add.s      $f14, $f14, $f15
    mul.s      $f10, $f10, $f22
    sub.s      $f9, $f9, $f10
    mov.s      $f10, $f14
/* Add the sprite's position and store the four vertex positions. Each is one
 * doubleword: x, y, z and a zero halfword. The stores go through the
 * uncached alias of the vertex set (address or'd with 0xA0000000), and that
 * address is also the one given to the vertex command.
 */
.Lspr_store_vertices:
    lh         $t4, SPR_X($s1)                      /* Position x, y, z. */
    lh         $t5, SPR_Y($s1)
    lh         $t6, SPR_Z($s1)
    lui        $t0, %hi(D_800BE9C0)
    lb         $t0, %lo(D_800BE9C0)($t0)
    sll        $t0, $t0, 6                          /* 0x40 bytes per set of four vertices. */
    addu       $t0, $t0, $s1
    lui        $t1, %hi(D_A0000000)
    or         $t0, $t0, $t1
    cvt.w.s    $f0, $f0                             /* To integers, in the current rounding mode. */
    cvt.w.s    $f1, $f1
    cvt.w.s    $f2, $f2
    cvt.w.s    $f3, $f3
    cvt.w.s    $f4, $f4
    cvt.w.s    $f5, $f5
    cvt.w.s    $f6, $f6
    cvt.w.s    $f7, $f7
    cvt.w.s    $f8, $f8
    cvt.w.s    $f9, $f9
    cvt.w.s    $f10, $f10
    cvt.w.s    $f11, $f11
    mfc1       $t1, $f0                             /* Corner 0. */
    mfc1       $t2, $f1
    mfc1       $t3, $f2
    addu       $t1, $t1, $t4
    dsll32     $t1, $t1, 16                         /* x into bits 48-63. */
    addu       $t2, $t2, $t5
    andi       $t2, $t2, 0xFFFF
    dsll32     $t2, $t2, 0                          /* y into bits 32-47. */
    addu       $t3, $t3, $t6
    andi       $t3, $t3, 0xFFFF
    dsll       $t3, $t3, 16                         /* z into bits 16-31. */
    or         $t1, $t1, $t2
    or         $t1, $t1, $t3
    sd         $t1, %lo(D_A0000000)($t0)
    mfc1       $t1, $f3                             /* Corner 1. */
    mfc1       $t2, $f4
    mfc1       $t3, $f5
    addu       $t1, $t1, $t4
    dsll32     $t1, $t1, 16
    addu       $t2, $t2, $t5
    andi       $t2, $t2, 0xFFFF
    dsll32     $t2, $t2, 0
    addu       $t3, $t3, $t6
    andi       $t3, $t3, 0xFFFF
    dsll       $t3, $t3, 16
    or         $t1, $t1, $t2
    or         $t1, $t1, $t3
    sd         $t1, %lo(D_A0000010)($t0)
    mfc1       $t1, $f6                             /* Corner 2. */
    mfc1       $t2, $f7
    mfc1       $t3, $f8
    addu       $t1, $t1, $t4
    dsll32     $t1, $t1, 16
    addu       $t2, $t2, $t5
    andi       $t2, $t2, 0xFFFF
    dsll32     $t2, $t2, 0
    addu       $t3, $t3, $t6
    andi       $t3, $t3, 0xFFFF
    dsll       $t3, $t3, 16
    or         $t1, $t1, $t2
    or         $t1, $t1, $t3
    sd         $t1, %lo(D_A0000020)($t0)
    mfc1       $t1, $f9                             /* Corner 3. */
    mfc1       $t2, $f10
    mfc1       $t3, $f11
    addu       $t1, $t1, $t4
    dsll32     $t1, $t1, 16
    addu       $t2, $t2, $t5
    andi       $t2, $t2, 0xFFFF
    dsll32     $t2, $t2, 0
    addu       $t3, $t3, $t6
    andi       $t3, $t3, 0xFFFF
    dsll       $t3, $t3, 16
    or         $t1, $t1, $t2
    or         $t1, $t1, $t3
    sd         $t1, %lo(D_A0000030)($t0)
/* Pick the combiner number in $t2 from the first flag that is set. */
    andi       $t1, $t7, SPRF_COMBINE_1
    bnel       $t1, $zero, .Lspr_combiner_check
     addiu      $t2, $zero, 0x1
    andi       $t1, $t7, SPRF_COMBINE_2
    bnel       $t1, $zero, .Lspr_combiner_check
     addiu      $t2, $zero, 0x2
    andi       $t1, $t7, SPRF_COMBINE_4
    bnel       $t1, $zero, .Lspr_combiner_check
     addiu      $t2, $zero, 0x4
    andi       $t1, $t7, SPRF_COMBINE_5
    bnel       $t1, $zero, .Lspr_combiner_check
     addiu      $t2, $zero, 0x5
    andi       $t1, $t7, SPRF_COMBINE_6
    bnel       $t1, $zero, .Lspr_combiner_check
     addiu      $t2, $zero, 0x6
/* With none of the five flags $t2 still holds corner 3's y in bits 32-47 and
 * zeros below. The branch compares whole registers: a y other than 0 never
 * equals the number kept, so the last combiner below is set again for every
 * such sprite and 0 is kept for it. A y of 0 passes for "same combiner" when
 * the number kept is 0.
 */
.Lspr_combiner_check:
    lui        $t1, %hi(D_800DD1BE)
    lh         $t1, %lo(D_800DD1BE)($t1)
    beq        $t1, $t2, func_150A6E3C              /* Already set. */
     nop
    lui        $at, %hi(D_800DD1BE)
    sh         $t2, %lo(D_800DD1BE)($at)            /* Remember the number. */
    beqz       $s2, .Lspr_combiner_1                /* A texture load was appended: no sync. */
     or         $s2, $zero, $zero                   /* No further sync, on either path. */
    lui        $at, (CMD_PIPE_SYNC >> 16)
    sw         $at, 0x0($s0)                        /* Pipe sync. */
    sw         $zero, 0x4($s0)
    addiu      $s0, $s0, 0x8
.Lspr_combiner_1:
    addiu      $at, $zero, 0x1
    bne        $t2, $at, .Lspr_combiner_2
     nop
    lui        $at, (COMBINE_1_W0 >> 16)
    ori        $at, $at, (COMBINE_1_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Texel x shade; alpha the same. */
    lui        $at, (COMBINE_1_W1 >> 16)
    ori        $at, $at, (COMBINE_1_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6E3C
     nop
.Lspr_combiner_2:
    addiu      $at, $zero, 0x2
    bne        $t2, $at, .Lspr_combiner_4
     nop
    lui        $at, (COMBINE_2_W0 >> 16)
    ori        $at, $at, (COMBINE_2_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Texel; alpha the same. */
    lui        $at, (COMBINE_2_W1 >> 16)
    ori        $at, $at, (COMBINE_2_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6E3C
     nop
.Lspr_combiner_4:
    addiu      $at, $zero, 0x4
    bne        $t2, $at, .Lspr_combiner_5
     nop
    lui        $at, (COMBINE_4_W0 >> 16)
    ori        $at, $at, (COMBINE_4_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Texel x shade; alpha primitive x texel. */
    lui        $at, (COMBINE_4_W1 >> 16)
    ori        $at, $at, (COMBINE_4_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6E3C
     nop
.Lspr_combiner_5:
    addiu      $at, $zero, 0x5
    bne        $t2, $at, .Lspr_combiner_6
     nop
    lui        $at, (COMBINE_5_W0 >> 16)
    ori        $at, $at, (COMBINE_5_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Shade; alpha primitive x texel. */
    lui        $at, (COMBINE_5_W1 >> 16)
    ori        $at, $at, (COMBINE_5_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6E3C
     nop
/* Combiner 6 needs two cycles, so the other modes are set here with it. */
.Lspr_combiner_6:
    addiu      $at, $zero, 0x6
    bne        $t2, $at, .Lspr_combiner_none
     nop
    lui        $at, (MODE_2CYCLE_W0 >> 16)
    ori        $at, $at, (MODE_2CYCLE_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Two cycles, alpha blend. */
    lui        $at, (MODE_BLEND_2CYCLE_W1 >> 16)
    ori        $at, $at, (MODE_BLEND_2CYCLE_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    lui        $at, (COMBINE_6_W0 >> 16)
    ori        $at, $at, (COMBINE_6_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Texel 0 x shade; alpha primitive x texel 1. */
    lui        $at, (COMBINE_6_W1 >> 16)
    ori        $at, $at, (COMBINE_6_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6E3C
     nop
.Lspr_combiner_none:
    lui        $at, (COMBINE_NONE_W0 >> 16)
    ori        $at, $at, (COMBINE_NONE_W0 & 0xFFFF)
    sw         $at, 0x0($s0)                        /* Shade; alpha texel x shade. */
    lui        $at, (COMBINE_NONE_W1 >> 16)
    ori        $at, $at, (COMBINE_NONE_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
/* Entered when the combiner is in place, new or old. Set the primitive colour
 * to black with the sprite's alpha if the flag asks for it and the alpha
 * differs from the one set last.
 */
.globl func_150A6E3C
func_150A6E3C:
    andi       $t1, $t7, SPRF_PRIM_ALPHA
    beqz       $t1, .Lspr_blend_pick
     nop
    lui        $t1, %hi(D_800DD1C6)
    lh         $t1, %lo(D_800DD1C6)($t1)
    lbu        $t3, SPR_ALPHA($s1)
    beq        $t1, $t3, .Lspr_blend_pick           /* Already set. */
     nop
    lui        $at, %hi(D_800DD1C6)
    sh         $t3, %lo(D_800DD1C6)($at)            /* Remember it. */
    lui        $t1, (CMD_PRIM_COLOR >> 16)
    ori        $t1, $t1, (CMD_PRIM_COLOR & 0xFFFF)
    sw         $t1, 0x0($s0)
    addiu      $s0, $s0, 0x8
    sw         $t3, -0x4($s0)                       /* Second word of the command: red, green, blue 0. */
/* Pick the blend mode in $t2: 1 cut-out, 3 the two-cycle blend, 2 plain blend. */
.Lspr_blend_pick:
    lui        $t3, %hi(D_800D2C9C)
    lw         $t3, %lo(D_800D2C9C)($t3)            /* Palette bit for the other-modes word. */
    andi       $t1, $t7, SPRF_CUTOUT
    bnel       $t1, $zero, .Lspr_blend_check
     addiu      $t2, $zero, 0x1
    andi       $t1, $t7, SPRF_COMBINE_6
    bnel       $t1, $zero, .Lspr_blend_check
     addiu      $t2, $zero, 0x3
    addiu      $t2, $zero, 0x2
/* Mode 3 has no words here: the only ones are those appended with combiner 6,
 * and only when that combiner is set again. The number 3 is recorded even when
 * no mode words were appended.
 */
.Lspr_blend_check:
    lui        $t1, %hi(D_800DD1BC)
    lh         $t1, %lo(D_800DD1BC)($t1)
    beq        $t1, $t2, func_150A6F2C              /* Already set. */
     nop
    lui        $at, %hi(D_800DD1BC)
    sh         $t2, %lo(D_800DD1BC)($at)            /* Remember the number. */
    addiu      $at, $zero, 0x3
    beq        $t2, $at, func_150A6F2C              /* Mode 3: no mode words here, see above. */
     nop
    beqz       $s2, .Lspr_blend_append              /* Loaded a texture or synced already. */
     nop
    lui        $at, (CMD_PIPE_SYNC >> 16)
    sw         $at, 0x0($s0)                        /* Pipe sync. */
    sw         $zero, 0x4($s0)
    addiu      $s0, $s0, 0x8
/* Modes 1 and 2: append the words of the one picked. */
.Lspr_blend_append:
    addiu      $at, $zero, 0x1
    bne        $t2, $at, .Lspr_blend_plain
     nop
    lui        $at, (MODE_1CYCLE_W0 >> 16)
    ori        $at, $at, (MODE_1CYCLE_W0 & 0xFFFF)
    or         $at, $at, $t3                        /* Add the palette bit. */
    sw         $at, 0x0($s0)                        /* One cycle, cut-out. */
    lui        $at, (MODE_CUTOUT_W1 >> 16)
    ori        $at, $at, (MODE_CUTOUT_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
    j          func_150A6F2C
     nop
.Lspr_blend_plain:
    lui        $at, (MODE_1CYCLE_W0 >> 16)
    ori        $at, $at, (MODE_1CYCLE_W0 & 0xFFFF)
    or         $at, $at, $t3                        /* Add the palette bit. */
    sw         $at, 0x0($s0)                        /* One cycle, alpha blend. */
    lui        $at, (MODE_BLEND_W1 >> 16)
    ori        $at, $at, (MODE_BLEND_W1 & 0xFFFF)
    sw         $at, 0x4($s0)
    addiu      $s0, $s0, 0x8
/* Entered when the blend mode is dealt with. Append the vertices and the triangles
 * 0-2-1 and 0-3-2.
 */
.globl func_150A6F2C
func_150A6F2C:
    lui        $at, (CMD_VERTEX_4 >> 16)
    ori        $at, $at, (CMD_VERTEX_4 & 0xFFFF)
    sw         $at, 0x0($s0)
    sw         $t0, 0x4($s0)                        /* This frame's vertices, uncached address. */
    lui        $at, (CMD_TRIANGLE_021 >> 16)
    ori        $at, $at, (CMD_TRIANGLE_021 & 0xFFFF)
    sw         $at, 0x8($s0)
    sw         $zero, 0xC($s0)
    lui        $at, (CMD_TRIANGLE_032 >> 16)
    ori        $at, $at, (CMD_TRIANGLE_032 & 0xFFFF)
    sw         $at, 0x10($s0)
    sw         $zero, 0x14($s0)
    addiu      $s0, $s0, 0x18
.Lspr_return:
    or         $v0, $s0, $zero                      /* Next free display-list entry. */
    lw         $s0, FRAME_S0($sp)
    lw         $s1, FRAME_S1($sp)
    lw         $s2, FRAME_S2($sp)
    lw         $s3, FRAME_S3($sp)
    lw         $s4, FRAME_S4($sp)
    lwc1       $f20, FRAME_F20($sp)
    lwc1       $f21, FRAME_F21($sp)
    lwc1       $f22, FRAME_F22($sp)
    lwc1       $f23, FRAME_F23($sp)
    lw         $ra, FRAME_RA($sp)
    addiu      $sp, $sp, FRAME_SIZE
    jr         $ra
     nop
.size func_150A6860, . - func_150A6860

    nop                                             /* Original alignment. */
    nop                                             /* Original alignment. */
