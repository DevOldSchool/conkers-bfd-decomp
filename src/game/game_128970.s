/* US game: background of small points. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One routine, ROM-relative 0xFB4C0:0xFB8C0.
 *
 *   func_150FB4C0  project 8000 points and draw each visible one as four
 *                  one-pixel rectangles
 *
 * The points are the table at D_800DBE80 that func_15111858
 * (src/done/game/game_13D350.c) fills: 8000 random points on a sphere of
 * radius 256 round the origin, each with a random colour kind (0 to 4) and a
 * random alpha (0x40 to 0xFE). Drawn round the camera this reads as a star
 * field.
 *
 * Point, 8 bytes:
 *   +0, +2, +4  x, y, z: the upper halfword of a float each
 *   +6          colour kind: 0, 1, 2 have a tint, any other value is white
 *   +7          alpha
 *
 * One point becomes 0x40 bytes of display list: four pairs of
 * "set primitive colour" and "fill rectangle". The four rectangles are the
 * pixels (x, y), (x+1, y), (x+1, y+1), (x, y+1), and the alpha of the point is
 * shared between them by the fractions of its screen position. The colour and
 * rectangle commands are built as 64-bit registers and stored with sd.
 *
 * Do not change: delay slots, two of which hold the second compare of a range
 * test; the trapping add at 0x150FB59C; the bare cvt.w.s, which round as
 * the FP control register says, next to trunc.w.s; the nops between
 * multiplications; loads whose value is never used. $gp and $fp hold colours
 * here, and odd FP registers hold singles of their own.
 *
 * %lo(D_20000040) and %lo(D_20000008) are only the numbers 0x40 and 8. The
 * listing pairs them with the lui of 0x2000 into $t0; there is no such data.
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
.equ D_20000008, 0x20000008
.equ D_20000040, 0x20000040

.equ FRAME_SIZE,            0x70
.equ SAVED_S0,              0x10            /* $s0-$s7 at 0x10-0x2C */
.equ SAVED_FP,              0x30
.equ SAVED_GP,              0x34
.equ SAVED_F20,             0x38            /* $f20-$f31 at 0x38-0x64, one word each */
.equ SAVED_RA,              0x68

/* Point table. */
.equ POINT_COUNT,           0x1F40          /* 8000 */
.equ POINT_X,               0x0             /* upper halfword of a float */
.equ POINT_Y,               0x2
.equ POINT_Z,               0x4
.equ POINT_KIND,            0x6             /* unsigned byte */
.equ POINT_ALPHA,           0x7             /* unsigned byte */
.equ POINT_SIZE,            0x8

/* GameRenderView (include/game_render_view.h). */
.equ VIEW_WIDTH,            0x04
.equ VIEW_HEIGHT,           0x08
.equ VIEW_HALF_WIDTH,       0x0C
.equ VIEW_HALF_HEIGHT,      0x10
.equ VIEW_TOP,              0x24
.equ VIEW_LEFT,             0x2C
.equ VIEW_SIZE,             0x180

/* Display-list commands: the upper word, before its operands. */
.equ GFX_SIZE,              0x8
.equ CMD_SET_PRIM_COLOR,    0xFA000000
.equ CMD_FILL_RECT,         0xF6000000
.equ RECT_X_SHIFT,          14              /* whole pixels into the x field (quarter pixels, bit 12) */
.equ RECT_Y_SHIFT,          2               /* whole pixels into the y field (quarter pixels, bit 0) */
.equ RECT_ONE_X,            0x4000          /* one pixel in the x field */
.equ RECT_ONE_Y,            0x4             /* one pixel in the y field */

/* Colours: red, green, blue, and 0 where the alpha goes. */
.equ COLOUR_KIND_0,         0xFFCDCD00
.equ COLOUR_KIND_1,         0xCDD3FF00
.equ COLOUR_KIND_2,         0xDAFBDC00
.equ COLOUR_OTHER,          0xFFFFFF00

.equ UNCACHED_BIT,          0x20000000      /* KSEG0 address to KSEG1 */
.equ FLOAT_ONE,             0x3F800000
.equ FLOAT_MIN_W,           0x434B0000      /* 203.0 */


.type func_150FB4C0, @function
/* func_150FB4C0: draw the points of D_800DBE80 for the current view.
 *   Called from C as func_150FB4C0(display list, matrix), last step of
 *   func_150F9AB0 (src/done/game/game_126F60.c), which sets the other modes,
 *   the combiner and the blender beforehand.
 *   Inputs:   $a0 = where to write commands,
 *             $a1 = matrix of 16 floats, points as row vectors,
 *             D_800DBE80 = point table, D_800BE628 = views,
 *             D_80082FA4 = index of the view to use.
 *   Outputs:  $v0 = $a0 = next free command address. The C prototypes of this
 *             routine and of func_150F9AB0 say void, but the table
 *             D_800891D8 calls func_150F9AB0 as returning that pointer.
 *   Keeps:    $a1, $s0-$s7, $fp, $gp, $f20-$f31, $ra. No call is made.
 *   Clobbers: $at, $v0, $v1, $a0, $a2, $a3, $t0-$t8, $f0-$f19, HI, LO and
 *             the FP condition.
 *   There is no check on the space left in the display list.
 */
.globl func_150FB4C0
func_150FB4C0:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S0+0x04($sp)
    sw         $s2, SAVED_S0+0x08($sp)
    sw         $s3, SAVED_S0+0x0C($sp)
    sw         $s4, SAVED_S0+0x10($sp)
    sw         $s5, SAVED_S0+0x14($sp)
    sw         $s6, SAVED_S0+0x18($sp)
    sw         $s7, SAVED_S0+0x1C($sp)
    sw         $fp, SAVED_FP($sp)
    sw         $gp, SAVED_GP($sp)
    swc1       $f20, SAVED_F20($sp)
    swc1       $f21, SAVED_F20+0x04($sp)
    swc1       $f22, SAVED_F20+0x08($sp)
    swc1       $f23, SAVED_F20+0x0C($sp)
    swc1       $f24, SAVED_F20+0x10($sp)
    swc1       $f25, SAVED_F20+0x14($sp)
    swc1       $f26, SAVED_F20+0x18($sp)
    swc1       $f27, SAVED_F20+0x1C($sp)
    swc1       $f28, SAVED_F20+0x20($sp)
    swc1       $f29, SAVED_F20+0x24($sp)
    swc1       $f30, SAVED_F20+0x28($sp)
    swc1       $f31, SAVED_F20+0x2C($sp)
    sw         $ra, SAVED_RA($sp)
/* Matrix. $f0-$f3, $f4-$f7 and $f8-$f11 are what x, y and z contribute to
 * (x', y', z', w). The z' column ($f2, $f6, $f10) and the translation row
 * ($f12-$f15) are loaded but never used: only a direction is turned.
 */
    lwc1       $f0, 0x0($a1)
    lwc1       $f1, 0x4($a1)
    lwc1       $f2, 0x8($a1)
    lwc1       $f3, 0xC($a1)
    lwc1       $f4, 0x10($a1)
    lwc1       $f5, 0x14($a1)
    lwc1       $f6, 0x18($a1)
    lwc1       $f7, 0x1C($a1)
    lwc1       $f8, 0x20($a1)
    lwc1       $f9, 0x24($a1)
    lwc1       $f10, 0x28($a1)
    lwc1       $f11, 0x2C($a1)
    lwc1       $f12, 0x30($a1)
    lwc1       $f13, 0x34($a1)
    lwc1       $f14, 0x38($a1)
    lwc1       $f15, 0x3C($a1)
    lui        $s0, %hi(D_800DBE80)
    lw         $s0, %lo(D_800DBE80)($s0)            /* First point. */
    addiu      $s1, $zero, POINT_COUNT
    addiu      $t0, $zero, POINT_SIZE
    mult       $t0, $s1
    mflo       $s1
    addu       $s1, $s1, $s0                        /* End of the points. */
    mtc1       $zero, $f18                          /* 0.0f. */
/* View record: D_800BE628 + D_80082FA4 * VIEW_SIZE. */
    lui        $t0, %hi(D_800BE628)
    lw         $t0, %lo(D_800BE628)($t0)
    lui        $t1, %hi(D_80082FA4)
    lw         $t1, %lo(D_80082FA4)($t1)
    addiu      $t2, $zero, VIEW_SIZE
    mult       $t1, $t2
    mflo       $t1
    add        $t0, $t0, $t1
    lwc1       $f16, VIEW_HALF_WIDTH($t0)
    lwc1       $f17, VIEW_HALF_HEIGHT($t0)
    lwc1       $f19, VIEW_WIDTH($t0)
    lwc1       $f20, VIEW_HEIGHT($t0)
    lwc1       $f21, VIEW_LEFT($t0)
    add.s      $f21, $f21, $f16                     /* Screen x of the view centre. */
    lwc1       $f22, VIEW_TOP($t0)
    add.s      $f22, $f22, $f17                     /* Screen y of the view centre. */
/* Command words and colours. */
    lui        $s2, (CMD_SET_PRIM_COLOR >> 16)
    ori        $s2, $s2, (CMD_SET_PRIM_COLOR & 0xFFFF)
    lui        $s3, (CMD_FILL_RECT >> 16)
    lui        $at, (FLOAT_MIN_W >> 16)
    mtc1       $at, $f31                            /* Smallest w drawn, exclusive. */
    lui        $s7, (FLOAT_ONE >> 16)               /* 1.0f, kept as bits in an integer register. */
    lui        $fp, (COLOUR_OTHER >> 16)
    ori        $fp, $fp, (COLOUR_OTHER & 0xFFFF)
    lui        $gp, (COLOUR_KIND_2 >> 16)
    ori        $gp, $gp, (COLOUR_KIND_2 & 0xFFFF)
    lui        $a2, (COLOUR_KIND_1 >> 16)
    ori        $a2, $a2, (COLOUR_KIND_1 & 0xFFFF)
    lui        $a3, (COLOUR_KIND_0 >> 16)
    ori        $a3, $a3, (COLOUR_KIND_0 & 0xFFFF)
/* Turn each colour into a whole 64-bit "set primitive colour" command:
 * clear the sign extension, then put the command word in the upper half.
 */
    addiu      $t0, $zero, 0x1
    dsll32     $t1, $t0, 0
    dsubu      $t1, $t1, $t0                        /* 0x00000000FFFFFFFF. */
    and        $fp, $fp, $t1
    and        $gp, $gp, $t1
    and        $a2, $a2, $t1
    and        $a3, $a3, $t1
    dsll32     $t0, $s2, 0                          /* Shift by 32: command word in the upper half. */
    or         $fp, $fp, $t0
    or         $gp, $gp, $t0
    or         $a2, $a2, $t0
    or         $a3, $a3, $t0
/* Steps that move a rectangle by one pixel. Each has the step in both
 * halves, for the lower right corner (upper word) and upper left (lower word).
 */
    addiu      $v0, $zero, RECT_ONE_X
    dsll32     $v0, $v0, 0
    ori        $v0, $v0, RECT_ONE_X                 /* $v0: one pixel in x. */
    addiu      $v1, $zero, RECT_ONE_Y
    dsll32     $v1, $v1, 0
    ori        $v1, $v1, RECT_ONE_Y                 /* $v1: one pixel in y. */
/* Start on a 16-byte boundary, then write through the uncached address. This
 * reads as keeping the commands clear of a data cache line (16 bytes) that
 * still holds earlier ones.
 */
    andi       $t0, $a0, GFX_SIZE                   /* Bit 3: 8 bytes past a 16-byte boundary. */
    beqz       $t0, .Lpoints_aligned
     lui        $t0, (UNCACHED_BIT >> 16)           /* Runs on both sides. */
    sd         $zero, 0x0($a0)                      /* Fill with a no-op command, through the address as given. */
    addiu      $a0, $a0, GFX_SIZE
.Lpoints_aligned:
    or         $a0, $a0, $t0                        /* Uncached alias of the same memory. */
    lh         $s4, POINT_X($s0)                    /* First point; later passes load x, y and z ahead. */
    lh         $s5, POINT_Y($s0)
    lh         $s6, POINT_Z($s0)
/* One pass handles one point: turn it, reject it or write its 0x40 bytes.
 * The halfwords become floats by moving them to the upper half.
 */
.Lpoints_next:
    sll        $s4, $s4, 16
    sll        $s5, $s5, 16
    sll        $s6, $s6, 16
    mtc1       $s4, $f25                            /* $f25 = x. */
    mul.s      $f30, $f3, $f25
    mtc1       $s5, $f26                            /* $f26 = y. */
    mul.s      $f23, $f7, $f26
    mtc1       $s6, $f27                            /* $f27 = z. */
    add.s      $f30, $f30, $f23
    mul.s      $f23, $f11, $f27
    lh         $s4, POINT_SIZE+POINT_X($s0)         /* x of the next point; the last pass reads past the table. */
    add.s      $f30, $f30, $f23                     /* $f30 = w. */
    lh         $s5, POINT_SIZE+POINT_Y($s0)         /* y of the next point. */
    c.ole.s    $f30, $f31                           /* w not above 203: skip. */
    bc1tl      .Lpoints_check_end
     addiu      $s0, $s0, POINT_SIZE                /* Next point; only when skipping (branch-likely). */
/* Screen x = centre x + x' * half width / w. The centre includes the left edge
 * of the view, but the test below is against 0 and the width; y likewise.
 */
    mul.s      $f28, $f0, $f25
    nop
    mul.s      $f23, $f4, $f26
    add.s      $f28, $f28, $f23
    mul.s      $f23, $f8, $f27
    add.s      $f28, $f28, $f23                     /* x'. */
    mtc1       $s7, $f24
    mul.s      $f28, $f28, $f16
    div.s      $f24, $f24, $f30                     /* $f24 = 1 / w. */
    mul.s      $f28, $f28, $f24
    add.s      $f28, $f28, $f21                     /* $f28 = screen x. */
    c.olt.s    $f28, $f18
    bc1t       .Lpoints_step                        /* Left of 0: skip. */
     c.ult.s    $f28, $f19                          /* Second test, evaluated in the delay slot. */
    bc1f       .Lpoints_step                        /* At or past the width of the view: skip. */
     nop
/* Screen y = centre y - y' * half height / w. */
    mul.s      $f29, $f1, $f25
    nop
    mul.s      $f23, $f5, $f26
    add.s      $f29, $f29, $f23
    mul.s      $f23, $f9, $f27
    add.s      $f29, $f29, $f23                     /* y'. */
    mul.s      $f29, $f29, $f17
    nop
    mul.s      $f29, $f29, $f24
    sub.s      $f29, $f22, $f29                     /* $f29 = screen y. */
    c.olt.s    $f29, $f18
    bc1t       .Lpoints_step                        /* Above 0: skip. */
     c.ult.s    $f29, $f20                          /* Second test, evaluated in the delay slot. */
    bc1f       .Lpoints_step                        /* At or past the height of the view: skip. */
     nop
/* Split the position into whole pixels and fractions. */
    trunc.w.s  $f23, $f28
    trunc.w.s  $f24, $f29
    mfc1       $t4, $f23                            /* $t4 = whole x. */
    mfc1       $t5, $f24                            /* $t5 = whole y. */
    cvt.s.w    $f25, $f23
    cvt.s.w    $f26, $f24
    sub.s      $f25, $f28, $f25                     /* $f25 = fraction of x. */
    mtc1       $s7, $f23
    sub.s      $f26, $f29, $f26                     /* $f26 = fraction of y. */
    sub.s      $f28, $f23, $f25                     /* $f28 = 1 - fraction of x. */
    sub.s      $f29, $f23, $f26                     /* $f29 = 1 - fraction of y. */
    addiu      $t6, $t4, 0x1                        /* Whole x + 1. */
    addiu      $t7, $t5, 0x1                        /* Whole y + 1. */
    lbu        $t3, POINT_ALPHA($s0)
    lbu        $t0, POINT_KIND($s0)
    mtc1       $t3, $f27
    cvt.s.w    $f27, $f27                           /* $f27 = alpha of the point. */
/* $t8 = colour command for the kind. These are branch-likely branches, so
 * each delay slot sets the colour only when its branch is taken.
 */
    beql       $t0, $zero, .Lpoints_emit            /* Kind 0. */
     or         $t8, $a3, $zero
    addiu      $at, $zero, 0x1
    beql       $t0, $at, .Lpoints_emit              /* Kind 1. */
     or         $t8, $a2, $zero
    addiu      $at, $zero, 0x2
    beql       $t0, $at, .Lpoints_emit              /* Kind 2. */
     or         $t8, $gp, $zero
    or         $t8, $fp, $zero                      /* Any other kind. */
/* Pixel (x, y): alpha * (1 - fraction x) * (1 - fraction y). */
.Lpoints_emit:
    mul.s      $f24, $f27, $f29
    sll        $t1, $t6, RECT_X_SHIFT
    mul.s      $f23, $f24, $f28
    addu       $at, $s3, $t1
    cvt.w.s    $f23, $f23                           /* Rounded as the FP control register says. */
    sll        $t1, $t7, RECT_Y_SHIFT
    mfc1       $t3, $f23
    or         $t0, $t8, $t3                        /* Alpha into the lowest byte. */
    sd         $t0, 0x00($a0)                       /* Colour. */
    addu       $t2, $at, $t1                        /* Upper word: command and lower right corner (x + 1, y + 1). */
    dsll32     $t2, $t2, 0                          /* Shift by 32. */
    sll        $at, $t4, RECT_X_SHIFT
    sll        $t0, $t5, RECT_Y_SHIFT
    addu       $at, $at, $t0
    or         $t2, $t2, $at                        /* Lower word: upper left corner (x, y). */
    sd         $t2, 0x08($a0)                       /* Rectangle. */
/* Pixel (x + 1, y): alpha * fraction x * (1 - fraction y). */
    mul.s      $f23, $f24, $f25
    cvt.w.s    $f23, $f23
    mfc1       $t3, $f23
    or         $t0, $t8, $t3
    sd         $t0, 0x10($a0)
    daddu      $t2, $t2, $v0                        /* Both corners one pixel right. */
    sd         $t2, 0x18($a0)
/* Pixel (x + 1, y + 1): alpha * fraction x * fraction y. */
    mul.s      $f24, $f27, $f26
    nop
    mul.s      $f23, $f24, $f25
    cvt.w.s    $f23, $f23
    mfc1       $t3, $f23
    or         $t0, $t8, $t3
    sd         $t0, 0x20($a0)
    daddu      $t2, $t2, $v1                        /* Both corners one pixel down. */
    sd         $t2, 0x28($a0)
/* Pixel (x, y + 1): alpha * (1 - fraction x) * fraction y. */
    mul.s      $f23, $f24, $f28
    cvt.w.s    $f23, $f23
    mfc1       $t3, $f23
    or         $t0, $t8, $t3
    sd         $t0, 0x30($a0)
    dsubu      $t2, $t2, $v0                        /* Both corners one pixel left. */
    sd         $t2, 0x38($a0)
    addiu      $a0, $a0, %lo(D_20000040)            /* Eight commands written: 0x40 bytes. */
.Lpoints_step:
    addiu      $s0, $s0, POINT_SIZE
.Lpoints_check_end:
    bnel       $s0, $s1, .Lpoints_next
     lh         $s6, POINT_Z($s0)                   /* z of the next point; only when looping (branch-likely). */
    lw         $s0, SAVED_S0($sp)
    lw         $s1, SAVED_S0+0x04($sp)
    lw         $s2, SAVED_S0+0x08($sp)
    lw         $s3, SAVED_S0+0x0C($sp)
    lw         $s4, SAVED_S0+0x10($sp)
    lw         $s5, SAVED_S0+0x14($sp)
    lw         $s6, SAVED_S0+0x18($sp)
    lw         $s7, SAVED_S0+0x1C($sp)
    lw         $fp, SAVED_FP($sp)
    lw         $gp, SAVED_GP($sp)
    lwc1       $f20, SAVED_F20($sp)
    lwc1       $f21, SAVED_F20+0x04($sp)
    lwc1       $f22, SAVED_F20+0x08($sp)
    lwc1       $f23, SAVED_F20+0x0C($sp)
    lwc1       $f24, SAVED_F20+0x10($sp)
    lwc1       $f25, SAVED_F20+0x14($sp)
    lwc1       $f26, SAVED_F20+0x18($sp)
    lwc1       $f27, SAVED_F20+0x1C($sp)
    lwc1       $f28, SAVED_F20+0x20($sp)
    lwc1       $f29, SAVED_F20+0x24($sp)
    lwc1       $f30, SAVED_F20+0x28($sp)
    lwc1       $f31, SAVED_F20+0x2C($sp)
    lw         $ra, SAVED_RA($sp)
    addiu      $sp, $sp, FRAME_SIZE
/* Pad to a 16-byte boundary again. $a0 was aligned at the start and moves by
 * 0x40, so the branch is always taken and the padding never written.
 */
    andi       $t0, $a0, GFX_SIZE                   /* Bit 3: 8 bytes past a 16-byte boundary. */
    beqz       $t0, .Lpoints_return
     lui        $t0, (UNCACHED_BIT >> 16)           /* Runs on both sides. */
    sd         $zero, 0x00($a0)
    addiu      $a0, $a0, %lo(D_20000008)            /* 8 bytes. */
.Lpoints_return:
    xor        $a0, $a0, $t0                        /* Back to the cached address. */
    jr         $ra
     or         $v0, $a0, $zero                     /* Next free command address. */
.size func_150FB4C0, . - func_150FB4C0

/* Original alignment. */
    nop
    nop
    nop
