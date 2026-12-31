/* US game: joint matrices of animated models. Maintained source, not
 * generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *           docs/evidence/data-layout/us_residual_animation_clips.md
 *           docs/evidence/assets/models/us_asset_inventory.md
 *
 * Five routines, ROM-relative 0xA81A0:0xA9C40, then the object's sine table
 * and three format strings, 0xA9C40:0xAA470 (D_150A9C40, at the end of this
 * file). The table was given to this object by a maintainer ruling of
 * 2026-12-23: docs/evidence/boundaries/game/mapping/game_reconciled_text_data_tail_aa470.md
 *
 * The routines:
 *
 *   func_150A81A0  no animation: the parent matrix becomes the only matrix
 *   func_150A81D0  unpack one or two animation poses, build one matrix per
 *                  joint, and compose the first joint with the parent matrix
 *   func_150A94DC  compose the remaining joints, call joint handlers, return
 *   func_150A9984  convert float matrices in place to the RSP's 16.16 form
 *   func_150A9B0C  build the 3x3 part of a matrix from three angles and scales
 *
 * The first three are one routine in three spans. func_150A81D0 branches to
 * func_150A81A0 and jumps into func_150A94DC, which releases func_150A81D0's
 * frame and returns to its caller. func_150A81D0 also holds two private
 * subroutines, func_150A8918 and func_150A8A18, reached by jal with
 * their own register contracts and no frame. Most other func_ labels inside
 * it are only targets of j.
 *
 * Matrices are 4x4 floats, 0x40 bytes, for row vectors: rows at +0x00, +0x10
 * and +0x20, translation at +0x30. The joint routines never write the fourth
 * column (+0x0C, +0x1C, +0x2C, +0x3C) or read it; func_150A9984 replaces it.
 *
 * Joint table entry (0x10 bytes):
 *   +0  byte: matrix slot of the parent joint (not used for the first entry)
 *   +1  byte: matrix slot of this joint
 *   +2  byte: animation slot of this joint
 *   +4  three floats: translation relative to the parent
 *
 * Animation state ($a2 of func_150A81D0). Two animations can be active: the
 * current one, and the old one while it is being blended out:
 *   +0x08 / +0x0C  float: time, in animation frames
 *   +0x18 / +0x1C  float: duration
 *   +0x30 / +0x34  address of the stored frame before that time, 0 for none
 *   +0x38 / +0x39  byte: distance from it to the stored frame after it
 *   +0x3C          halfword: share of the old animation in 1024ths
 *   +0x40 / +0x210 the animation's descriptor
 *
 * Descriptor:
 *   +0, +2, +4  signed bytes: base of the root's X, Y and Z
 *   +1  byte: number of animation slots plus one
 *   +6  byte: bit widths of root X (high four bits) and root Y (low four)
 *   +7  byte: bit width of root Z (low four bits) and flags (high four)
 *   +8  byte: animation frames between stored frames, less one
 *   +10 one optional halfword for flag 0x40, then one for flag 0x20; with
 *       flag 0x80 a mask of the slots that have a translation, in halfwords,
 *       first slot in the top bit; then three angle channels for each slot
 * An angle channel is a halfword: base in the top bits, bit width in the low
 * four, and bit 0x10 when a second halfword, for the scale, follows it.
 *
 * A stored frame is the masked translations (three signed halfwords each,
 * unpacked) followed by one bit stream, highest bit first: root X, Y, Z, then
 * the angles and scales in channel order.
 *
 * Unpacked, a pose is three arrays with 6 bytes for each animation slot:
 *   angles        halfwords, 0x10000 to a turn, order X, Y, Z
 *   scales        halfwords, 0x4000 = 1.0; 0 also stands for 1.0
 *   translations  signed halfwords in sixteenths
 * The arrays lie BELOW the stack pointer, from $sp - 0x100 downwards. The
 * private subroutines therefore must not use the stack. The handlers called
 * from func_150A94DC do, but the arrays are no longer read by then.
 *
 * State words of this unit (names kept from the reference; meanings read
 * from this code):
 *   D_80088540  first output matrix
 *   D_80088544  address of the caller's output pointer
 *   D_80088548  joint table
 *   D_8008854C  translations of the pose unpacked last, 0 if it has none
 *   D_80088550  0 while the current animation is unpacked, 4 for the old one
 *   D_80088554  the root's travel so far in the current animation, times 1024;
 *               not cleared on entry, valid only when D_80088558 is not 0
 *   D_80088558  the root's travel over the whole animation; 0 without flag 0x40
 *               or when the bit width of root Z is 0
 *   D_8008855C  D_80088554 of the first of two poses
 *   D_80088560  the same travel as D_80088558 when the stored frame after the
 *               time is frame 0 again, else 0
 *   D_80088564  not 0 when the two stored frames are unpacked as two poses
 *   D_80088568  end of the translations unpacked so far
 *   D_8008856C  scales of the pose being unpacked
 *   D_80088570 / D_80088574 / D_80088578  the angle, scale and translation arrays
 *   jtbl_8008857C_game  the word D_8008857C: the first slot's Y angle (of the
 *               second pose when two are mixed), or 0 without flag 0x20 in the
 *               descriptor unpacked last; not written when there is no
 *               animation. It is also the base of the
 *               handler table: entry n, from 1, is at +8 * n (D_80088584 on),
 *               a routine address and a word that says how to enter it
 *   D_80088580  position between the two stored frames, in 1024ths; written
 *               only with flag 0x10
 *
 * D_150A9C3C, the last word of func_150A9B0C's registered span, is entry 0
 * of the sine table that goes on at D_150A9C40: 513 floats, entry n =
 * sin(n * pi / 1024).
 *
 * Not to be changed: the sub instructions trap on overflow, as in the
 * original; cvt.w.s rounds by the current rounding mode; the nops after
 * mtc1 and mfc1, those after mflo, those between multiplications and the
 * empty delay slots are the original's.
 */

/* Joint table entry. */
.equ JOINT_PARENT,          0x0
.equ JOINT_MATRIX,          0x1
.equ JOINT_SLOT,            0x2
.equ JOINT_X,               0x4
.equ JOINT_Y,               0x8
.equ JOINT_Z,               0xC
.equ JOINT_SIZE,            0x10
.equ MATRIX_SIZE,           0x40

/* Animation state. */
.equ ANIM_TIME,             0x8
.equ ANIM_OLD_TIME,         0xC
.equ ANIM_DURATION,         0x18            /* the old animation's is 4 further */
.equ ANIM_FRAME,            0x30
.equ ANIM_OLD_FRAME,        0x34
.equ ANIM_NEXT,             0x38
.equ ANIM_OLD_NEXT,         0x39
.equ ANIM_BLEND,            0x3C
.equ ANIM_DESC,             0x40
.equ ANIM_DESC_COUNT,       0x41            /* DESC_COUNT of the current animation */
.equ ANIM_DESC_FLAGS,       0x47            /* DESC_FLAGS of the current animation */
.equ ANIM_OLD_DESC,         0x210
.equ OLD_ANIM,              0x4             /* added to the state address for the old one's words */

/* Animation descriptor. */
.equ DESC_ROOT_X,           0x0
.equ DESC_COUNT,            0x1
.equ DESC_ROOT_Y,           0x2
.equ DESC_ROOT_Z,           0x4
.equ DESC_WIDTHS_XY,        0x6
.equ DESC_FLAGS,            0x7
.equ DESC_STEP,             0x8
.equ DESC_OPTIONAL,         0xA             /* first optional halfword */
.equ FLAG_TWO_POSES,        0x10            /* unpack the two stored frames separately */
.equ FLAG_ROOT_TURN,        0x20            /* report the first slot's Y angle (the second pose's when two are mixed) */
.equ FLAG_TRAVEL,           0x40            /* root Z is reported, not applied, if its width is not 0 */
.equ FLAG_TRANSLATIONS,     0x80            /* a translation mask is present */
.equ CHANNEL_WIDTH,         0xF
.equ CHANNEL_HAS_SCALE,     0x10

.equ SCALE_ONE,             0x4000

/* List of adjustments (sixth argument of func_150A81D0). */
.equ ADJUST_END,            0x1000
.equ ADJUST_SCALES,         0x800           /* at or above: a scale, else an angle */
.equ ADJUST_OFFSET,         0x7FF

/* Byte offsets in the sine table. */
.equ SINE_MASK,             0x7FC           /* entries 0 to 511 */
.equ SINE_QUARTER,          0x800           /* entry 512: a quarter turn */

/* func_150A81D0's two frames and its stack arguments above them. */
.equ FRAME_INT,             0x28            /* $ra, $s0-$s7 */
.equ FRAME_FLOAT,           0x38            /* $ra, $f20-$f31 */
.equ ARG_JOINT_COUNT,       0x70
.equ ARG_ADJUST,            0x74
.equ ARG_HANDLERS,          0x78
.equ ARG_ROOT_HEIGHT,       0x7C

/* func_150A94DC: everything saved round a handler. */
.equ SAVE_INT,              0x80
.equ SAVE_FLOAT,            0x88

.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* func_150A81A0: the model has no animation state; its one matrix is a copy
 * of the parent matrix.
 *   Inputs:   $a0 = where to write, $a1 = matrix to copy (both 8-aligned),
 *             D_80088544 = address of the caller's output pointer.
 *   Outputs:  the output pointer is moved past the matrix.
 *   Clobbers: $a0-$a3.
 *   Entered only by func_150A81D0's branch, before that has built a frame, so
 *   jr $ra returns to func_150A81D0's caller.
 */
.type func_150A81A0, @function
.globl func_150A81A0
func_150A81A0:
    addiu      $a3, $a1, MATRIX_SIZE
.Lcopy_parent_next:
    ld         $a2, 0x0($a1)                        /* Eight bytes a pass. */
    sd         $a2, 0x0($a0)
    addiu      $a0, $a0, 0x8
    addiu      $a1, $a1, 0x8
    bne        $a1, $a3, .Lcopy_parent_next
     nop
    lui        $a2, %hi(D_80088544)
    lw         $a2, %lo(D_80088544)($a2)
    sw         $a0, 0x0($a2)                        /* $a0 is now one matrix further on. */
    jr         $ra
     nop
.size func_150A81A0, . - func_150A81A0

/* func_150A81D0: build the joint matrices of one model from its animation.
 *   Inputs:   $a0 = address of a pointer to the output matrices,
 *             $a1 = parent matrix, $a2 = animation state or 0,
 *             $a3 = joint table; stack arguments (at the o32 places):
 *             0x10 = number of joints,
 *             0x14 = list of adjustments, halfword pairs ended by 0x1000,
 *             0x18 = handler numbers, a byte for each matrix slot, or 0;
 *             the first joint uses byte 0,
 *             0x1C = number added to the root's Y, in units of 4.
 *   Outputs:  one matrix for each joint, in the matrix slot its table entry
 *             names; the output pointer is moved past them all.
 *             C reads D_80088554, D_80088558 and D_8008857C afterwards.
 *   Keeps:    $s0-$s7, $f20-$f31, $ra, $gp, $fp.
 *   Clobbers: every other register except $a1, which only the branch to
 *             func_150A81A0 changes.
 *   Returns through func_150A94DC, which it enters at func_150A956C.
 *   Called from C by func_1502DB84 (game_58F80) and func_1503F4B0 (game_6C960).
 *
 *   One pose is enough when nothing is being blended: the angles of the two
 *   stored frames are interpolated while they are unpacked. Two poses are
 *   unpacked when an old animation is being blended out, or when the
 *   descriptor asks for it (flag 0x10); they are mixed as quaternions.
 */
.type func_150A81D0, @function
.globl func_150A81D0
func_150A81D0:
    lui        $at, %hi(D_80088544)
    sw         $a0, %lo(D_80088544)($at)            /* Address of the output pointer. */
    lw         $a0, 0x0($a0)
    lui        $at, %hi(D_80088540)
    sw         $a0, %lo(D_80088540)($at)            /* First output matrix. */
    lui        $at, %hi(D_80088558)
    sw         $zero, %lo(D_80088558)($at)
    lui        $at, %hi(D_80088564)
    sw         $zero, %lo(D_80088564)($at)
    lui        $at, %hi(D_80088560)
    sw         $zero, %lo(D_80088560)($at)
    beqz       $a2, func_150A81A0                   /* No animation: copy the parent matrix. */
     nop
    lh         $t3, ANIM_BLEND($a2)
    bgtz       $t3, .Lpose_save                     /* Blending: flag 0x10 does not lead to two poses of one animation. */
     nop
    lbu        $t3, ANIM_DESC_FLAGS($a2)
    andi       $t3, $t3, FLAG_TWO_POSES
    lui        $at, %hi(D_80088564)
    sw         $t3, %lo(D_80088564)($at)
.Lpose_save:
    lbu        $t1, ANIM_DESC_COUNT($a2)            /* Not used: $t1 is set again before it is read. */
    addiu      $sp, $sp, -FRAME_INT
    sw         $ra, 0x0($sp)
    sw         $s0, 0x4($sp)
    sw         $s1, 0x8($sp)
    sw         $s2, 0xC($sp)
    sw         $s3, 0x10($sp)
    sw         $s4, 0x14($sp)
    sw         $s5, 0x18($sp)
    sw         $s6, 0x1C($sp)
    sw         $s7, 0x20($sp)
    addiu      $sp, $sp, -FRAME_FLOAT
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
/* Place the three arrays below the stack pointer. Each has 12 bytes for each
 * unit of the current descriptor's count, room for two poses.
 */
    lbu        $t3, ANIM_DESC_COUNT($a2)
    sll        $t3, $t3, 2                          /* $t3 = count * 12. */
    sll        $t1, $t3, 1
    addu       $t3, $t3, $t1
    addiu      $t1, $sp, -0x100
    subu       $t1, $t1, $t3
    lui        $at, %hi(D_80088570)                 /* Angles. */
    sw         $t1, %lo(D_80088570)($at)
    subu       $t1, $t1, $t3
    lui        $at, %hi(D_80088574)                 /* Scales. */
    sw         $t1, %lo(D_80088574)($at)
    subu       $t1, $t1, $t3
    lui        $at, %hi(D_80088578)                 /* Translations, */
    sw         $t1, %lo(D_80088578)($at)
    lui        $at, %hi(D_80088568)                 /* none unpacked yet. */
    sw         $t1, %lo(D_80088568)($at)
    lui        $at, %hi(D_80088548)
    sw         $a3, %lo(D_80088548)($at)            /* Joint table. */
    mtc1       $zero, $f30                          /* 0.0, kept in $f30 until the joints are composed. */
    nop
/* Unpack the current animation. Between its two stored frames this also
 * interpolates, except with flag 0x10, where it takes the first frame.
 */
    addiu      $a3, $a2, ANIM_DESC
    lui        $t1, %hi(D_80088574)
    lw         $t1, %lo(D_80088574)($t1)
    lui        $t5, %hi(D_80088570)
    lw         $t5, %lo(D_80088570)($t5)
    lw         $t4, ANIM_FRAME($a2)
    lbu        $s4, ANIM_NEXT($a2)
    lwc1       $f4, ANIM_TIME($a2)
    or         $t0, $zero, $zero                    /* The current animation's state words. */
    jal        func_150A8A18
     nop
    lui        $t3, %hi(D_80088564)
    lw         $t3, %lo(D_80088564)($t3)
    beqz       $t3, .Lpose_check_blend              /* One stored frame at a time? If not, look for a blend. */
     nop
/* Two poses of one animation: unpack the second stored frame behind the first. */
    lui        $t4, %hi(D_80088554)
    lw         $t4, %lo(D_80088554)($t4)
    lui        $at, %hi(D_8008855C)
    sw         $t4, %lo(D_8008855C)($at)            /* Travel at the first stored frame. */
    mov.s      $f10, $f22                           /* The first pose's root moves to $f10-$f12. */
    mov.s      $f11, $f23
    mov.s      $f12, $f24
    mtc1       $t5, $f13                            /* $f13 = second pose's angles. */
    nop
    mtc1       $t1, $f14                            /* $f14 = second pose's scales. */
    nop
    addiu      $a3, $a2, ANIM_DESC
    lw         $t4, ANIM_FRAME($a2)
    lbu        $s4, ANIM_NEXT($a2)
    lwc1       $f4, ANIM_TIME($a2)
    or         $t0, $zero, $zero
    addu       $t4, $s4, $t4                        /* The second stored frame. */
    or         $s4, $zero, $zero                    /* Its next frame is itself; it is not used. */
    jal        func_150A8A18
     nop
/* Interpolate the travel here, as each pose only had its own frame's value. */
    lui        $t6, %hi(D_80088580)
    lw         $t6, %lo(D_80088580)($t6)            /* Weight of the second pose, in 1024ths. */
    lui        $s5, %hi(D_80088558)
    lw         $s5, %lo(D_80088558)($s5)
    beqz       $s5, func_150A8414                   /* No travel in this animation. */
     nop
    lui        $s5, %hi(D_8008855C)
    lw         $s5, %lo(D_8008855C)($s5)
    lui        $t0, %hi(D_80088560)                 /* Set when the second frame is frame 0 again: */
    lw         $t0, %lo(D_80088560)($t0)
    bnez       $t0, .Lpose_store_travel             /* then keep the first frame's travel. */
     nop
    lui        $s5, %hi(D_80088554)
    lw         $s5, %lo(D_80088554)($s5)
    lui        $t0, %hi(D_8008855C)
    lw         $t0, %lo(D_8008855C)($t0)
    subu       $s5, $s5, $t0                        /* (second - first) * weight / 1024 + first */
    mult       $s5, $t6
    mflo       $s5
    nop
    nop
    sra        $s5, $s5, 10
    addu       $s5, $s5, $t0
.Lpose_store_travel:
    lui        $at, %hi(D_80088554)
    sw         $s5, %lo(D_80088554)($at)
    j          func_150A8414
     nop
.Lpose_check_blend:
    lh         $t3, ANIM_BLEND($a2)
    blez       $t3, .Lsingle_start                  /* Nothing to blend: a single pose. */
     nop
/* Blending: unpack the old animation behind the current one. */
    mov.s      $f10, $f22                           /* The current pose's root moves to $f10-$f12. */
    mov.s      $f11, $f23
    mov.s      $f12, $f24
    mtc1       $t5, $f13                            /* $f13 = old pose's angles. */
    nop
    mtc1       $t1, $f14                            /* $f14 = old pose's scales. */
    nop
    addiu      $a3, $a2, ANIM_OLD_DESC
    lw         $t4, ANIM_OLD_FRAME($a2)
    lbu        $s4, ANIM_OLD_NEXT($a2)
    lwc1       $f4, ANIM_OLD_TIME($a2)
    addiu      $t0, $zero, OLD_ANIM                 /* Its state words are 4 further on. */
    jal        func_150A8A18
     nop
    lh         $t6, ANIM_BLEND($a2)                 /* Weight of the second pose: what is left of the old one. */
/* Mix two poses. $t6 = weight of the second one in 1024ths, $f10-$f12 = root
 * of the first, $f22-$f24 = root of the second, $f13 / $f14 = addresses of the
 * second pose's angles / scales, $a3 = descriptor of the pose unpacked last.
 */
.globl func_150A8414
func_150A8414:
    lui        $s5, %hi(D_80088574)                 /* First pose's scales; the mix is written over them. */
    lw         $s5, %lo(D_80088574)($s5)
    lui        $t0, %hi(D_80088548)
    lw         $t0, %lo(D_80088548)($t0)
    lui        $t5, %hi(D_80088570)                 /* First pose's angles. */
    lw         $t5, %lo(D_80088570)($t5)
    mfc1       $s7, $f14                            /* Second pose's scales. */
    nop
    mfc1       $t4, $f13                            /* Second pose's angles. */
    nop
    lbu        $t1, DESC_FLAGS($a3)
    andi       $t1, $t1, FLAG_ROOT_TURN
    beqz       $t1, .Lmix_store_turn
     nop
    lh         $t1, 0x2($t4)                        /* Y angle of the second pose's first slot. */
.Lmix_store_turn:
    lui        $at, %hi(jtbl_8008857C_game)         /* That angle, or 0 without the flag. */
    sw         $t1, %lo(jtbl_8008857C_game)($at)
    lw         $t1, ARG_JOINT_COUNT($sp)            /* $t1 = joints to do. */
    mtc1       $t6, $f20
    nop
    lui        $s2, %hi(D_150A9C3C)                 /* $s2 = sine table. */
    addiu      $s2, $s2, %lo(D_150A9C3C)
    cvt.s.w    $f20, $f20
    lui        $at, (0x44800000 >> 16)              /* 1024.0 */
    mtc1       $at, $f21
    nop
    addiu      $t3, $zero, SINE_MASK
    div.s      $f28, $f20, $f21                     /* $f28 = weight of the second pose. */
    addiu      $s6, $zero, SINE_QUARTER
    lui        $at, (0x3F800000 >> 16)              /* $f31 = 1.0 */
    mtc1       $at, $f31
    nop
    lui        $at, (0x40000000 >> 16)              /* $f29 = 2.0 */
    mtc1       $at, $f29
    nop
    sub.s      $f27, $f31, $f28                     /* $f27 = weight of the first pose. */
/* Root: (first - second) * $f27, added to the second one further down. */
    sub.s      $f13, $f10, $f22
    sub.s      $f14, $f11, $f23
    sub.s      $f15, $f12, $f24
    mul.s      $f13, $f13, $f27
    nop
    mul.s      $f14, $f14, $f27
    nop
    mul.s      $f15, $f15, $f27
    nop
/* Scales. Three for each of the first (number of joints) animation slots are
 * interpolated as integers; a 0 on one side counts as 1.0, a 0 on both sides
 * stays 0.
 */
    sll        $t2, $t1, 1
    addu       $t9, $t2, $t1                        /* $t9 = joints * 3, also used for the translations. */
    sll        $s4, $t9, 1
    addu       $s4, $s4, $s7                        /* End of the second pose's scales. */
    addiu      $s1, $zero, SCALE_ONE
.Lmix_scale_next:
    lhu        $t2, 0x0($s7)                        /* Second pose. */
    bnez       $t2, .Lmix_scale_second_set
     addiu      $s7, $s7, 0x2
    lhu        $t7, 0x0($s5)                        /* First pose. */
    bnez       $t7, .Lmix_scale_second_one
     addiu      $s5, $s5, 0x2
    bne        $s4, $s7, .Lmix_scale_next           /* Both 0: leave it. */
     nop
    j          func_150A8538
     nop
.Lmix_scale_second_one:
    j          func_150A851C
     or         $t2, $s1, $zero                     /* Only the second is 0: use 1.0 for it. */
.Lmix_scale_second_set:
    lhu        $t7, 0x0($s5)
    bnez       $t7, func_150A851C
     addiu      $s5, $s5, 0x2
    or         $t7, $s1, $zero                      /* Only the first is 0: use 1.0 for it. */
/* Interpolate one scale from $t7 (first pose) towards $t2 (second pose). */
.globl func_150A851C
func_150A851C:
    subu       $t2, $t2, $t7
    mult       $t2, $t6
    mflo       $t2
    sra        $t2, $t2, 10
    addu       $t2, $t2, $t7
    bne        $s4, $s7, .Lmix_scale_next
     sh         $t2, -0x2($s5)                      /* $s5 has already moved on. */
/* Translations, for the same animation slots as the scales. The cursor D_80088568 stands still when the first pose has
 * none; D_8008854C is 0 when the second has none. A missing one counts as 0.
 * The mix is written over the start of the array.
 */
.globl func_150A8538
func_150A8538:
    lui        $s5, %hi(D_80088578)
    lw         $s5, %lo(D_80088578)($s5)
    or         $t8, $s5, $zero                      /* Output. */
    sll        $t9, $t9, 1
    addu       $t9, $t9, $t8                        /* End of the output. */
    lui        $s7, %hi(D_80088568)
    lw         $s7, %lo(D_80088568)($s7)
    bne        $s5, $s7, .Lmix_move_first_set       /* The first pose has translations. */
     nop
    lui        $s7, %hi(D_8008854C)
    lw         $s7, %lo(D_8008854C)($s7)
    beqz       $s7, .Lmix_joints                    /* Neither pose has any: $s7 = 0 says so below. */
     nop
/* Second pose only: value * weight. */
.Lmix_move_second_next:
    lh         $t2, 0x0($t8)
    mult       $t2, $t6
    mflo       $t2
    nop
    nop
    sra        $t2, $t2, 10
    sh         $t2, 0x0($t8)
    addiu      $t8, $t8, 0x2
    bne        $t9, $t8, .Lmix_move_second_next
     nop
    j          func_150A8620
     nop
.Lmix_move_first_set:
    lui        $s7, %hi(D_8008854C)
    lw         $s7, %lo(D_8008854C)($s7)
    bnez       $s7, .Lmix_move_both_next            /* Both poses have translations. */
     nop
/* First pose only: value - value * weight. */
.Lmix_move_first_next:
    lh         $t7, 0x0($t8)
    negu       $t2, $t7
    mult       $t2, $t6
    mflo       $t2
    nop
    nop
    sra        $t2, $t2, 10
    addu       $t2, $t2, $t7
    sh         $t2, 0x0($t8)
    addiu      $t8, $t8, 0x2
    bne        $t9, $t8, .Lmix_move_first_next
     nop
    j          func_150A8620
     nop
/* Both: interpolate from the first pose ($s5) towards the second ($s7). */
.Lmix_move_both_next:
    lh         $t2, 0x0($s7)
    lh         $t7, 0x0($s5)
    subu       $t2, $t2, $t7
    mult       $t2, $t6
    mflo       $t2
    nop
    nop
    sra        $t2, $t2, 10
    addu       $t2, $t2, $t7
    sh         $t2, 0x0($t8)
    addiu      $s5, $s5, 0x2
    addiu      $s7, $s7, 0x2
    addiu      $t8, $t8, 0x2
    bne        $t9, $t8, .Lmix_move_both_next
     nop
/* Translations are mixed: $s7 = their address. */
.globl func_150A8620
func_150A8620:
    lui        $s7, %hi(D_80088578)
    lw         $s7, %lo(D_80088578)($s7)
.Lmix_joints:
    lui        $s5, %hi(D_80088574)
    lw         $s5, %lo(D_80088574)($s5)
    add.s      $f22, $f13, $f22                     /* $f22-$f24 = mixed root. */
    add.s      $f23, $f14, $f23
    add.s      $f24, $f15, $f24
/* One joint a pass. $t0 = joint table entry, $t1 = joints left. */
.Lmix_joint_next:
    lbu        $s0, JOINT_SLOT($t0)
    sll        $s1, $s0, 1
    addu       $s1, $s1, $s0                        /* Three halfwords for each animation slot. */
    sll        $s1, $s1, 1
    addu       $t9, $s5, $s1                        /* $t9 = its scales. */
    addu       $t8, $s7, $s1                        /* $t8 = its translations (not valid if $s7 is 0). */
    jal        func_150A8918                        /* First pose's angles; returns with $s0 = second pose's. */
     addu       $s0, $s1, $t5
/* First quaternion: $f20 = w, $f21 = x, $f25 = y, $f26 = z. */
    mul.s      $f14, $f7, $f18
    add.s      $f20, $f10, $f11
    mul.s      $f15, $f8, $f19
    sub.s      $f21, $f12, $f13
    mul.s      $f16, $f6, $f19
    add.s      $f25, $f14, $f15
    mul.s      $f17, $f9, $f18
    jal        func_150A8918                        /* Second pose's angles. */
     sub.s      $f26, $f16, $f17                    /* The first z, finished before the call. */
/* Second quaternion: $f4 = w, $f5 = x, $f6 = y, $f7 = z. */
    mul.s      $f14, $f7, $f18
    add.s      $f4, $f10, $f11
    mul.s      $f15, $f8, $f19
    sub.s      $f5, $f12, $f13
    mul.s      $f16, $f6, $f19
    add.s      $f6, $f14, $f15
    mul.s      $f17, $f9, $f18
    sub.s      $f7, $f16, $f17
/* Their dot product, and the first times its weight. */
    mul.s      $f10, $f20, $f4
    nop
    mul.s      $f11, $f21, $f5
    nop
    mul.s      $f12, $f25, $f6
    add.s      $f10, $f10, $f11
    mul.s      $f13, $f26, $f7
    add.s      $f10, $f10, $f12
    mul.s      $f20, $f20, $f27
    add.s      $f10, $f10, $f13
    mul.s      $f21, $f21, $f27
    c.olt.s    $f10, $f30                           /* Opposite signs? */
    mul.s      $f25, $f25, $f27
    bc1f       .Lmix_weigh_second
     nop
    sub.s      $f4, $f30, $f4                       /* Yes: negate the second to go the short way round. */
    sub.s      $f5, $f30, $f5
    sub.s      $f6, $f30, $f6
    sub.s      $f7, $f30, $f7
.Lmix_weigh_second:
    mul.s      $f26, $f26, $f27
    nop
    mul.s      $f4, $f4, $f28
    lbu        $s4, JOINT_MATRIX($t0)               /* Matrix slot. */
    mul.s      $f5, $f5, $f28
/* Sum: $f10 = w, $f11 = x, $f12 = y, $f13 = z. It is not normalised; dividing
 * 2 by its squared length does the same for the matrix.
 */
    add.s      $f10, $f20, $f4
    mul.s      $f6, $f6, $f28
    add.s      $f11, $f21, $f5
    mul.s      $f7, $f7, $f28
    add.s      $f12, $f25, $f6
    mul.s      $f0, $f10, $f10
    add.s      $f13, $f26, $f7
    mul.s      $f1, $f11, $f11
    nop
    mul.s      $f2, $f12, $f12
    add.s      $f0, $f0, $f1
    mul.s      $f1, $f13, $f13
    add.s      $f0, $f0, $f2
    add.s      $f0, $f0, $f1
    div.s      $f4, $f29, $f0                       /* $f4 = 2 / (w*w + x*x + y*y + z*z) */
    mul.s      $f0, $f11, $f4                       /* $f0-$f2 = x, y, z times that. */
    nop
    mul.s      $f1, $f12, $f4
    sll        $s4, $s4, 6                          /* 0x40 bytes a matrix. */
    mul.s      $f2, $f13, $f4
    lui        $t7, %hi(D_80088540)
    lw         $t7, %lo(D_80088540)($t7)
    mul.s      $f3, $f10, $f0                       /* wx */
    addu       $t7, $t7, $s4                        /* $t7 = this joint's matrix. */
    mul.s      $f4, $f10, $f1                       /* wy */
    nop
    mul.s      $f5, $f10, $f2                       /* wz */
    nop
    mul.s      $f6, $f11, $f0                       /* xx */
    nop
    mul.s      $f7, $f11, $f1                       /* xy */
    nop
    mul.s      $f8, $f11, $f2                       /* xz */
    add.s      $f20, $f7, $f5                       /* Row 0: $f19, $f20, $f21. */
    mul.s      $f17, $f13, $f2                      /* zz */
    sub.s      $f21, $f8, $f4
    mul.s      $f15, $f12, $f1                      /* yy */
    add.s      $f25, $f8, $f4                       /* Row 2: $f25, $f26, $f10. */
    mul.s      $f16, $f12, $f2                      /* yz */
    add.s      $f19, $f15, $f17
    sub.s      $f19, $f31, $f19                     /* 1 - (yy + zz) */
    sub.s      $f26, $f16, $f3
    add.s      $f10, $f6, $f15
    sub.s      $f10, $f31, $f10                     /* 1 - (xx + yy) */
    add.s      $f4, $f16, $f3                       /* Row 1: $f2, $f3, $f4. */
    sub.s      $f2, $f7, $f5
    add.s      $f3, $f6, $f17
    sub.s      $f3, $f31, $f3                       /* 1 - (xx + zz) */
    lui        $at, (0x38800000 >> 16)              /* 1/16384, for the scales. */
    mtc1       $at, $f1
/* Store the rows, each multiplied by its scale unless that is 0 (1.0). */
    lhu        $t2, 0x0($t9)
    bnez       $t2, .Lmix_scale_row0                /* Row 0 has a scale. */
     nop
    swc1       $f19, 0x0($t7)
    lhu        $t2, 0x2($t9)
    swc1       $f20, 0x4($t7)
    bnez       $t2, .Lmix_scale_row1                /* Row 1 has a scale. */
     swc1       $f21, 0x8($t7)
.Lmix_store_row1:
    swc1       $f2, 0x10($t7)
    lhu        $t2, 0x4($t9)
    swc1       $f3, 0x14($t7)
    bnez       $t2, .Lmix_scale_row2                /* Row 2 has a scale. */
     swc1       $f4, 0x18($t7)
.Lmix_store_row2:
    swc1       $f25, 0x20($t7)
    swc1       $f26, 0x24($t7)
    swc1       $f10, 0x28($t7)
/* Translation: the joint table's, plus the animation's in sixteenths. */
.globl func_150A8808
func_150A8808:
    lwc1       $f2, JOINT_X($t0)
    addiu      $t0, $t0, JOINT_SIZE
    lwc1       $f3, JOINT_Y - JOINT_SIZE($t0)
    beqz       $s7, .Lmix_store_translation         /* No translations in the animation. */
     lwc1       $f4, JOINT_Z - JOINT_SIZE($t0)
    lui        $at, (0x3D800000 >> 16)              /* 1/16 */
    mtc1       $at, $f1
    lh         $t6, 0x0($t8)
    mtc1       $t6, $f25
    cvt.s.w    $f25, $f25
    mul.s      $f25, $f25, $f1
    add.s      $f2, $f2, $f25
    lh         $t6, 0x2($t8)
    mtc1       $t6, $f25
    cvt.s.w    $f25, $f25
    mul.s      $f25, $f25, $f1
    add.s      $f3, $f3, $f25
    lh         $t6, 0x4($t8)
    mtc1       $t6, $f25
    cvt.s.w    $f25, $f25
    mul.s      $f25, $f25, $f1
    add.s      $f4, $f4, $f25
.Lmix_store_translation:
    swc1       $f2, 0x30($t7)
    addiu      $t1, $t1, -0x1
    swc1       $f3, 0x34($t7)
    bnez       $t1, .Lmix_joint_next
     swc1       $f4, 0x38($t7)
    j          func_150A9400                        /* All local matrices are done. */
     nop
.Lmix_scale_row0:
    mtc1       $t2, $f0
    nop
    cvt.s.w    $f0, $f0
    mul.s      $f0, $f0, $f1
    lhu        $t2, 0x2($t9)
    mul.s      $f19, $f19, $f0                      /* Row 0 times its scale. */
    nop
    swc1       $f19, 0x0($t7)
    mul.s      $f20, $f20, $f0
    swc1       $f20, 0x4($t7)
    mul.s      $f21, $f21, $f0
    beqz       $t2, .Lmix_store_row1                /* No scale for row 1. */
     swc1       $f21, 0x8($t7)
.Lmix_scale_row1:
    mtc1       $t2, $f0
    nop
    cvt.s.w    $f0, $f0
    mul.s      $f0, $f0, $f1
    lhu        $t2, 0x4($t9)
    mul.s      $f2, $f2, $f0
    nop
    swc1       $f2, 0x10($t7)
    mul.s      $f3, $f3, $f0
    swc1       $f3, 0x14($t7)
    mul.s      $f4, $f4, $f0
    beqz       $t2, .Lmix_store_row2                /* No scale for row 2. */
     swc1       $f4, 0x18($t7)
.Lmix_scale_row2:
    mtc1       $t2, $f0
    nop
    cvt.s.w    $f0, $f0
    mul.s      $f0, $f0, $f1
    nop
    mul.s      $f25, $f25, $f0
    nop
    swc1       $f25, 0x20($t7)
    mul.s      $f26, $f26, $f0
    swc1       $f26, 0x24($t7)
    mul.s      $f10, $f10, $f0
    j          func_150A8808
     swc1       $f10, 0x28($t7)
/* func_150A8918: the products that make a quaternion from three angles.
 * Private to func_150A81D0; no frame.
 *   Inputs:   $s0 = three angles (X, Y, Z), $s1 = byte offset of the slot,
 *             $t4 = second pose's angles, $s2 = sine table, $t3 = SINE_MASK,
 *             $s6 = SINE_QUARTER, $f30 = 0.0.
 *   Outputs:  with c and s the cosine and sine of half an angle,
 *             $f10 = cX cY cZ, $f11 = sX sY sZ, $f12 = sX cY cZ, $f13 = cX sY sZ,
 *             $f6 = cX cY, $f7 = cX sY, $f8 = sX cY, $f9 = sX sY,
 *             $f18 = cZ, $f19 = sZ, and $s0 = the same slot in $t4's angles.
 *             The caller finishes: w = $f10 + $f11, x = $f12 - $f13,
 *             y = cX sY cZ + sX cY sZ, z = cX cY sZ - sX sY cZ.
 *   Clobbers: $t2, $t6, $t7, $s3, $f0-$f3.
 *   64 angle units move one table step (1/2048 turn), so the lookup halves the
 *   angle. An angle with its top bit set, taken as 0x8000 to 0xFFFF, has its half
 *   in the second quarter: cos is then minus the table's sine.
 */
.globl func_150A8918
func_150A8918:
    lh         $t7, 0x0($s0)                        /* X. */
    srl        $t2, $t7, 6
    sll        $t2, $t2, 2
    and        $s3, $t2, $t3
    addu       $t6, $s3, $s2
    bltz       $t7, .Lquat_x_second_quarter
     subu       $s3, $s6, $s3                       /* The entry a quarter turn minus this one: the cosine. */
    lwc1       $f1, 0x0($t6)                        /* $f1 = sin(X/2) */
    addu       $t6, $s3, $s2
    j          func_150A8954
     lwc1       $f0, 0x0($t6)                       /* $f0 = cos(X/2) */
.Lquat_x_second_quarter:
    lwc1       $f0, 0x0($t6)
    addu       $t6, $s3, $s2
    lwc1       $f1, 0x0($t6)
    sub.s      $f0, $f30, $f0
/* The same for Y: $f3 = sine, $f2 = cosine. */
.globl func_150A8954
func_150A8954:
    lh         $t7, 0x2($s0)
    srl        $t2, $t7, 6
    sll        $t2, $t2, 2
    and        $s3, $t2, $t3
    addu       $t6, $s3, $s2
    bltz       $t7, .Lquat_y_second_quarter
     subu       $s3, $s6, $s3
    lwc1       $f3, 0x0($t6)
    addu       $t6, $s3, $s2
    j          func_150A8990
     lwc1       $f2, 0x0($t6)
.Lquat_y_second_quarter:
    lwc1       $f2, 0x0($t6)
    addu       $t6, $s3, $s2
    lwc1       $f3, 0x0($t6)
    sub.s      $f2, $f30, $f2
/* The same for Z, $f19 = sine, $f18 = cosine, between the products of X and Y. */
.globl func_150A8990
func_150A8990:
    lh         $t7, 0x4($s0)
    mul.s      $f6, $f0, $f2
    srl        $t2, $t7, 6
    mul.s      $f7, $f0, $f3
    sll        $t2, $t2, 2
    mul.s      $f8, $f1, $f2
    and        $s3, $t2, $t3
    mul.s      $f9, $f1, $f3
    addu       $t6, $s3, $s2
    bltz       $t7, .Lquat_z_second_quarter
     subu       $s3, $s6, $s3
    lwc1       $f19, 0x0($t6)
    addu       $t6, $s3, $s2
    j          func_150A89DC
     lwc1       $f18, 0x0($t6)
.Lquat_z_second_quarter:
    lwc1       $f18, 0x0($t6)
    addu       $t6, $s3, $s2
    lwc1       $f19, 0x0($t6)
    sub.s      $f18, $f30, $f18
/* All six are loaded: the products of three. */
.globl func_150A89DC
func_150A89DC:
    mul.s      $f10, $f6, $f18
    nop
    mul.s      $f11, $f9, $f19
    nop
    mul.s      $f12, $f8, $f18
    nop
    mul.s      $f13, $f7, $f19
    jr         $ra
     addu       $s0, $s1, $t4                       /* Next call: the second pose. */
/* Flag 0x10: note the position between the frames and unpack the first alone. */
.Lunpack_first_frame_only:
    lui        $at, %hi(D_80088580)
    sw         $t9, %lo(D_80088580)($at)
    or         $s4, $t4, $zero                      /* Second frame = first frame, */
    or         $t9, $zero, $zero                    /* at position 0. */
    j          func_150A8B00
     nop
/* func_150A8A18: unpack one pose. Private to func_150A81D0; no frame.
 *   Inputs:   $a2 = animation state, $a3 = descriptor, $t0 = 0 for the current
 *             animation or 4 for the old one, $f4 = its time,
 *             $t4 = stored frame or 0, $s4 = distance to the next one,
 *             $t5 / $t1 = where to write the angles / scales,
 *             D_80088568 = where to write the translations;
 *             reads ARG_ADJUST and ARG_ROOT_HEIGHT in func_150A81D0's frame.
 *   Outputs:  $f22, $f23, $f24 = root X, Y, Z in 1024ths, $t5 / $t1 = ends of
 *             the arrays written, D_8008854C; with flag 0x10 D_80088580; for the
 *             current animation D_80088568, D_80088554, D_80088558, D_80088560.
 *   Clobbers: $at, $t0, $t2-$t4, $t6-$t9, $s0-$s7, $f4-$f6, $f8, $f25, $hi, $lo.
 *             $a0-$a3 and $f10-$f14 are kept; the caller relies on it.
 *   Returns from the end of the adjustment list, at 0x150A8ED0.
 */
.globl func_150A8A18
func_150A8A18:
    lui        $at, %hi(D_80088550)
    sw         $t0, %lo(D_80088550)($at)
    lui        $at, %hi(D_8008856C)
    sw         $t1, %lo(D_8008856C)($at)
    bnez       $t4, .Lunpack_position               /* Is there a stored frame? */
     nop
    lui        $t4, %hi(D_80088570)                 /* No: point into the angle array instead. */
    lw         $t4, %lo(D_80088570)($t4)
.Lunpack_position:
    or         $t0, $t5, $zero                      /* Start of this pose's angles, for the adjustments. */
    addiu      $t3, $a3, DESC_OPTIONAL
    lbu        $t6, DESC_COUNT($a3)
    addu       $s4, $s4, $t4                        /* $s4 = second stored frame. */
/* Position between the two stored frames. */
    lui        $s1, %hi(D_80088550)
    lw         $s1, %lo(D_80088550)($s1)
    addu       $t9, $s1, $a2
    lwc1       $f24, ANIM_DURATION($t9)
    lui        $at, (0x3F800000 >> 16)              /* 1.0 */
    mtc1       $at, $f6
    nop
    sub.s      $f8, $f24, $f6                       /* $f8 = last animation frame. */
    c.ole.s    $f8, $f4                             /* At or past the last frame: */
    bc1t       .Lunpack_fraction                    /* the fraction of the time itself. */
     nop
    nop
    srl        $s1, $s1, 2                          /* The next two results are not used. */
    addu       $t9, $s1, $a2
    lbu        $t9, DESC_STEP($a3)
    addiu      $t9, $t9, 0x1                        /* $f6 = animation frames between stored frames. */
    mtc1       $t9, $f6
    nop
    cvt.s.w    $f6, $f6
    div.s      $f22, $f8, $f6                       /* $f22 = last frame number that is a multiple of it. */
    floor.w.s  $f22, $f22
    cvt.s.w    $f22, $f22
    mul.s      $f22, $f22, $f6
    nop
    c.olt.s    $f4, $f22
    bc1t       .Lunpack_divide_time                 /* Before it: a full interval. */
     nop
    nop
    sub.s      $f4, $f4, $f22                       /* After it: the shortened interval at the end. */
    sub.s      $f6, $f8, $f22
.Lunpack_divide_time:
    div.s      $f4, $f4, $f6
.Lunpack_fraction:
    floor.w.s  $f6, $f4
    cvt.s.w    $f6, $f6
    sub.s      $f8, $f4, $f6                        /* Fraction part. */
    lui        $at, (0x44800000 >> 16)              /* 1024.0 */
    mtc1       $at, $f5
    nop
    mul.s      $f4, $f8, $f5
    nop
    cvt.w.s    $f4, $f4                             /* Rounded by the current rounding mode. */
    mfc1       $t9, $f4                             /* $t9 = position in 1024ths. */
    nop
    lbu        $s1, DESC_FLAGS($a3)
    andi       $s1, $s1, FLAG_TWO_POSES
    bnez       $s1, .Lunpack_first_frame_only
     nop
/* Skip the optional halfwords, then unpack the translations. */
.globl func_150A8B00
func_150A8B00:
    lbu        $s1, DESC_FLAGS($a3)
    andi       $t7, $s1, FLAG_TRAVEL
    srl        $t7, $t7, 5                          /* 2 bytes if it is set. */
    addu       $t3, $t3, $t7
    andi       $t7, $s1, FLAG_ROOT_TURN
    srl        $t7, $t7, 4
    addu       $t3, $t3, $t7
    andi       $s1, $s1, FLAG_TRANSLATIONS
    beqz       $s1, .Lunpack_root                   /* $s1 = 0: this pose has no translations. */
     nop
    lui        $t7, %hi(D_80088568)
    lw         $t7, %lo(D_80088568)($t7)
    or         $s1, $t7, $zero                      /* $s1 = its translations. */
    addiu      $s6, $t6, -0x1                       /* Animation slots. */
    sll        $s3, $s6, 2
    addu       $s0, $s3, $t7
    srl        $s3, $s3, 1
    addu       $s0, $s0, $s3                        /* End of the output, 6 bytes a slot. */
    ldl        $t2, 0x0($t3)                        /* $t2 = mask, 64 slots at most. */
    ldr        $t2, 0x7($t3)
    addiu      $s6, $s6, 0xF
    srl        $s6, $s6, 4                          /* Mask halfwords: slots / 16, rounded up. */
    sll        $s6, $s6, 1
    addu       $t3, $t3, $s6                        /* $t3 = first angle channel. */
/* One slot a pass, its mask bit at the top of $t2. If the last slot has no
 * translation, the 2 bytes just past the end are cleared too.
 */
.Lunpack_move_next:
    bgez       $t2, .Lunpack_move_none              /* No translation for this slot. */
     nop
    addiu      $s2, $t7, 0x6                        /* Three halfwords. */
    ldl        $s6, 0x0($t4)                        /* First frame, */
    ldr        $s6, 0x7($t4)
    ldl        $s7, 0x0($s4)                        /* second frame. */
    ldr        $s7, 0x7($s4)
    addiu      $t4, $t4, 0x6
    addiu      $s4, $s4, 0x6
.Lunpack_move_value:
    dsra32     $t8, $s6, 16                         /* Top halfword of each, signed. */
    dsra32     $s3, $s7, 16
    subu       $s3, $s3, $t8
    mult       $s3, $t9                             /* first + (second - first) * position / 1024 */
    mflo       $s3
    nop
    nop
    sra        $s3, $s3, 10
    addu       $s3, $s3, $t8
    sh         $s3, 0x0($t7)
    dsll       $s6, $s6, 16
    dsll       $s7, $s7, 16
    addiu      $t7, $t7, 0x2
    bne        $s2, $t7, .Lunpack_move_value
     nop
    dsll       $t2, $t2, 1
    bne        $s0, $t7, .Lunpack_move_next
     nop
    j          func_150A8BEC
     nop
.Lunpack_move_none:
    sdl        $zero, 0x0($t7)                      /* Clears 8 bytes, 2 past the slot; a next slot overwrites them. */
    sdr        $zero, 0x7($t7)
    addiu      $t7, $t7, 0x6
    dsll       $t2, $t2, 1
    bne        $s0, $t7, .Lunpack_move_next
     nop
/* End of the translations. Only the current animation moves the cursor. */
.globl func_150A8BEC
func_150A8BEC:
    lui        $s0, %hi(D_80088550)
    lw         $s0, %lo(D_80088550)($s0)
    bnez       $s0, .Lunpack_root
     nop
    lui        $at, %hi(D_80088568)
    sw         $t7, %lo(D_80088568)($at)
/* The bit stream. $s3 / $s7 = next bits of the first / second frame, highest
 * bit first; $s2 = bits taken since they were loaded. A field of n bits is read
 * by shifting right by $s6 - n = 64 - n.
 */
.Lunpack_root:
    lui        $at, %hi(D_8008854C)
    sw         $s1, %lo(D_8008854C)($at)            /* Translations of this pose, or 0. */
    addiu      $t6, $t6, -0x1
    sll        $t7, $t6, 1
    addu       $t6, $t6, $t7                        /* $t6 = angle channels, three a slot. */
    addiu      $s6, $zero, 0x40
    ldl        $s3, 0x0($t4)
    ldr        $s3, 0x7($t4)
    ldl        $s7, 0x0($s4)
    ldr        $s7, 0x7($s4)
    or         $s2, $zero, $zero
/* Root X = base * 4096 + field * 32, in 1024ths. */
    lbu        $s1, DESC_WIDTHS_XY($a3)
    srl        $s0, $s1, 4                          /* Width; 0 for no field. */
    lb         $t7, DESC_ROOT_X($a3)
    sll        $t7, $t7, 12
    beqz       $s0, .Lunpack_root_y
     nop
    subu       $t2, $s6, $s0
    addu       $s2, $s2, $s0
    dsrlv      $s5, $s3, $t2
    dsrlv      $t8, $s7, $t2                        /* Field of the second frame, */
    sub        $t8, $t8, $s5                        /* less the first's (traps on overflow). */
    mult       $t8, $t9
    sll        $s5, $s5, 10
    mflo       $t8
    nop
    nop
    addu       $s5, $s5, $t8                        /* Interpolated, times 1024, */
    sra        $s5, $s5, 5                          /* to times 32. */
    addu       $t7, $t7, $s5
    dsllv      $s3, $s3, $s0                        /* Drop the bits taken. */
    dsllv      $s7, $s7, $s0
.Lunpack_root_y:
    mtc1       $t7, $f22                            /* $f22 = root X. */
    nop
    andi       $s0, $s1, CHANNEL_WIDTH
    lb         $t7, DESC_ROOT_Y($a3)
    cvt.s.w    $f22, $f22
    sll        $t7, $t7, 12
    beqz       $s0, .Lunpack_root_height
     nop
    subu       $t2, $s6, $s0
    addu       $s2, $s2, $s0
    dsrlv      $s5, $s3, $t2
    dsrlv      $t8, $s7, $t2
    sub        $t8, $t8, $s5
    mult       $t8, $t9
    sll        $s5, $s5, 10
    mflo       $t8
    nop
    nop
    addu       $s5, $s5, $t8
    sra        $s5, $s5, 5
    addu       $t7, $t7, $s5
    dsllv      $s3, $s3, $s0
    dsllv      $s7, $s7, $s0
.Lunpack_root_height:
    lw         $s1, ARG_ROOT_HEIGHT($sp)
    sll        $s1, $s1, 12                         /* The caller's addition, scaled like the base. */
    addu       $t7, $t7, $s1
    mtc1       $t7, $f23                            /* $f23 = root Y. */
    nop
    lbu        $s1, DESC_FLAGS($a3)
    cvt.s.w    $f23, $f23
/* Root Z, or with flag 0x40 and a width that is not 0 the travel. */
    andi       $s0, $s1, CHANNEL_WIDTH
    lb         $t7, DESC_ROOT_Z($a3)
    sll        $t7, $t7, 12
    beqz       $s0, .Lunpack_channels
     nop
    subu       $t2, $s6, $s0
    addu       $s2, $s2, $s0
    dsrlv      $s5, $s3, $t2
    dsrlv      $t8, $s7, $t2
    sub        $t8, $t8, $s5
    lbu        $s1, DESC_FLAGS($a3)
    andi       $s1, $s1, FLAG_TRAVEL
    bnez       $s1, .Lunpack_travel
     nop
    mult       $t8, $t9
    sll        $s5, $s5, 10
    mflo       $t8
    nop
    nop
    addu       $s5, $s5, $t8
    sra        $s5, $s5, 5
    addu       $t7, $t7, $s5
    j          func_150A8DE4
     nop
/* The second stored frame is frame 0 again: move towards the travel of the whole
 * animation, not back to the start.
 */
.Lunpack_travel_wrapped:
    lh         $s1, DESC_OPTIONAL($a3)
    lui        $at, %hi(D_80088560)
    sw         $s1, %lo(D_80088560)($at)
    subu       $t8, $s1, $s5
    j          func_150A8DC4
     nop
.Lunpack_travel:
    or         $t7, $zero, $zero                    /* The root itself stays at Z = 0. */
    lui        $s1, %hi(D_80088550)
    lw         $s1, %lo(D_80088550)($s1)
    bnez       $s1, func_150A8DE4                   /* Not reported for the old animation. */
     nop
    lh         $s1, DESC_OPTIONAL($a3)
    lui        $at, %hi(D_80088558)
    sw         $s1, %lo(D_80088558)($at)            /* Travel over the whole animation. */
    lui        $s1, %hi(D_80088550)
    lw         $s1, %lo(D_80088550)($s1)
    addu       $s1, $s1, $a2
    lwc1       $f24, ANIM_DURATION($s1)
    lui        $at, (0x3F800000 >> 16)              /* 1.0 */
    mtc1       $at, $f25
    nop
    sub.s      $f24, $f24, $f25
    lwc1       $f25, ANIM_TIME($s1)
    c.olt.s    $f24, $f25                           /* Past the last frame? */
    bc1t       .Lunpack_travel_wrapped
     nop
/* Travel = first + difference * position; left multiplied by 1024. */
.globl func_150A8DC4
func_150A8DC4:
    mult       $t8, $t9
    sll        $s5, $s5, 10
    mflo       $t8
    nop
    nop
    addu       $s5, $s5, $t8
    lui        $at, %hi(D_80088554)
    sw         $s5, %lo(D_80088554)($at)
/* Drop root Z's bits. */
.globl func_150A8DE4
func_150A8DE4:
    dsllv      $s3, $s3, $s0
    dsllv      $s7, $s7, $s0
.Lunpack_channels:
    mtc1       $t7, $f24                            /* $f24 = root Z. */
    nop
    cvt.s.w    $f24, $f24
    ori        $t7, $zero, 0xFFF0                   /* Base bits of a channel. */
/* One angle channel a pass. $t3 = channel, $t6 = channels left. */
.Lunpack_channel_next:
    lhu        $s0, 0x0($t3)
    andi       $s1, $s0, CHANNEL_WIDTH
    and        $s0, $s0, $t7
    beqz       $s1, .Lunpack_store_angle            /* No field: the angle is constant. */
     nop
    addu       $s2, $s2, $s1
    slti       $at, $s2, 0x41                       /* Would this pass the 64 bits held? */
    bnez       $at, .Lunpack_angle_field
     nop
/* Yes: move both frames on by the whole bytes used and load again. */
    subu       $s2, $s2, $s1
    srl        $s3, $s2, 3
    addu       $t4, $t4, $s3
    addu       $s4, $s4, $s3
    andi       $s2, $s2, 0x7                        /* Bits already used of the first byte. */
    ldl        $s3, 0x0($t4)
    ldr        $s3, 0x7($t4)
    ldl        $s7, 0x0($s4)
    ldr        $s7, 0x7($s4)
    dsllv      $s3, $s3, $s2
    dsllv      $s7, $s7, $s2
    addu       $s2, $s2, $s1
.Lunpack_angle_field:
    subu       $t2, $s6, $s1
    dsrlv      $s5, $s3, $t2
    dsrlv      $t8, $s7, $t2
    subu       $t8, $t8, $s5
    sll        $t8, $t8, 21                         /* Wrap the difference to 11 bits, one turn, so that */
    sra        $t8, $t8, 21                         /* the angle takes the short way round. */
    mult       $t8, $t9
    mflo       $t8
    nop
    nop
    sra        $t8, $t8, 10
    addu       $s5, $s5, $t8
    sll        $s5, $s5, 5                          /* Fields count in 32 angle units. */
    addu       $s0, $s0, $s5
    dsllv      $s3, $s3, $s1
    dsllv      $s7, $s7, $s1
.Lunpack_store_angle:
    sh         $s0, 0x0($t5)
    andi       $s0, $s0, CHANNEL_HAS_SCALE
    bnez       $s0, .Lunpack_scale                  /* A scale channel follows. */
     nop
    sh         $s0, 0x0($t1)                        /* None: 0 stands for 1.0. */
    addiu      $t1, $t1, 0x2
    addiu      $t5, $t5, 0x2
    addiu      $t3, $t3, 0x2
    addiu      $t6, $t6, -0x1
    bnez       $t6, .Lunpack_channel_next
     nop
/* Channels done: apply the caller's adjustments. */
.globl func_150A8EBC
func_150A8EBC:
    lw         $s3, ARG_ADJUST($sp)
/* One adjustment a pass: a halfword offset into the angles or scales, then a value. */
.globl func_150A8EC0
func_150A8EC0:
    lhu        $s0, 0x0($s3)
    addiu      $at, $zero, ADJUST_END
    bne        $s0, $at, .Ladjust_which
     nop
    jr         $ra                                  /* End of the list: return to func_150A81D0. */
     nop
.Ladjust_which:
    slti       $at, $s0, ADJUST_SCALES
    beqz       $at, .Ladjust_scale
     nop
    addu       $s0, $s0, $t0                        /* An angle of this pose: */
    lh         $s5, 0x0($s0)
    lh         $t8, 0x2($s3)
    addu       $s5, $s5, $t8                        /* add the value. */
    sh         $s5, 0x0($s0)
    addiu      $s3, $s3, 0x4
    j          func_150A8EC0
     nop
.Ladjust_scale:
    lui        $t6, %hi(D_8008856C)
    lw         $t6, %lo(D_8008856C)($t6)
    andi       $s0, $s0, ADJUST_OFFSET
    addu       $s0, $s0, $t6
    lh         $s5, 0x0($s0)
    bnez       $s5, .Ladjust_multiply               /* 0 stands for 1.0. */
     nop
    addiu      $s5, $zero, SCALE_ONE
.Ladjust_multiply:
    lh         $t8, 0x2($s3)
    mult       $s5, $t8
    mflo       $s5
    nop
    nop
    srl        $s5, $s5, 14                         /* Multiply; 0x4000 is 1.0. */
    sh         $s5, 0x0($s0)
    addiu      $s3, $s3, 0x4
    j          func_150A8EC0
     nop
/* The scale channel that belongs to the angle just stored. */
.Lunpack_scale:
    lhu        $s0, 0x2($t3)
    addiu      $t3, $t3, 0x4                        /* Past both halfwords. */
    addiu      $t5, $t5, 0x2
    andi       $s1, $s0, CHANNEL_WIDTH
    and        $s0, $s0, $t7
    beqz       $s1, .Lunpack_store_scale
     nop
    addu       $s2, $s2, $s1
    slti       $at, $s2, 0x41
    bnez       $at, .Lunpack_scale_field
     nop
/* Load both frames again, as for an angle. */
    subu       $s2, $s2, $s1
    srl        $s3, $s2, 3
    addu       $t4, $t4, $s3
    addu       $s4, $s4, $s3
    andi       $s2, $s2, 0x7
    ldl        $s3, 0x0($t4)
    ldr        $s3, 0x7($t4)
    ldl        $s7, 0x0($s4)
    ldr        $s7, 0x7($s4)
    dsllv      $s3, $s3, $s2
    dsllv      $s7, $s7, $s2
    addu       $s2, $s2, $s1
.Lunpack_scale_field:
    subu       $t2, $s6, $s1
    dsrlv      $s5, $s3, $t2
    dsrlv      $t8, $s7, $t2
    sub        $t8, $t8, $s5                        /* Not wrapped, unlike an angle's. */
    mult       $t8, $t9
    sll        $s5, $s5, 7
    mflo       $t8
    nop
    nop
    sra        $t8, $t8, 3
    addu       $s5, $s5, $t8
    sra        $s5, $s5, 2                          /* Interpolated field, times 32. */
    addu       $s0, $s0, $s5
    dsllv      $s3, $s3, $s1
    dsllv      $s7, $s7, $s1
.Lunpack_store_scale:
    sh         $s0, 0x0($t1)
    addiu      $t1, $t1, 0x2
    addiu      $t6, $t6, -0x1
    bnez       $t6, .Lunpack_channel_next
     nop
    j          func_150A8EBC
     nop
/* A single pose, already interpolated. Its matrices come straight from sines
 * and cosines of the angles, without quaternions.
 */
.Lsingle_start:
    lui        $t0, %hi(D_80088548)
    lw         $t0, %lo(D_80088548)($t0)
    lbu        $t1, ANIM_DESC_FLAGS($a2)
    lui        $a2, %hi(D_80088570)                 /* $a2 is no longer the state: it is the angle array. */
    lw         $a2, %lo(D_80088570)($a2)
    andi       $t1, $t1, FLAG_ROOT_TURN
    beqz       $t1, .Lsingle_setup
     nop
    lh         $t1, 0x2($a2)                        /* Y angle of the first slot. */
.Lsingle_setup:
    lui        $at, %hi(jtbl_8008857C_game)         /* That angle, or 0 without the flag. */
    sw         $t1, %lo(jtbl_8008857C_game)($at)
    lui        $a3, %hi(D_80088540)
    lw         $a3, %lo(D_80088540)($a3)            /* Output matrices. */
    lw         $s0, ARG_JOINT_COUNT($sp)
    sll        $s0, $s0, 4
    addu       $s5, $s0, $t0                        /* $s5 = end of the joint table. */
    addiu      $s2, $zero, 0x200                    /* Quadrant numbers in the angle's top bits: */
    sll        $s3, $s2, 1                          /* $s2 = second, $s3 = third, */
    addu       $s4, $s2, $s3                        /* $s4 = fourth, also the mask. */
    lui        $at, (0x38800000 >> 16)              /* $f21 = 1/16384, for the scales. */
    mtc1       $at, $f21
    addiu      $t3, $zero, SINE_MASK
    addiu      $s6, $zero, SINE_QUARTER
    lui        $t5, %hi(D_150A9C3C)                 /* $t5 = sine table. */
    addiu      $t5, $t5, %lo(D_150A9C3C)
    lui        $t8, %hi(D_80088574)
    lw         $t8, %lo(D_80088574)($t8)            /* Scales. */
    lui        $s0, %hi(D_8008854C)
    lw         $s0, %lo(D_8008854C)($s0)            /* Translations, or 0. */
/* One joint a pass. $t0 = joint table entry. */
.Lsingle_joint_next:
    lbu        $t7, JOINT_MATRIX($t0)
    sll        $t2, $t7, 6
    lbu        $t7, JOINT_SLOT($t0)
    addu       $a0, $t2, $a3                        /* $a0 = its matrix. */
    sll        $t1, $t7, 1
    addu       $t1, $t1, $t7
    sll        $t1, $t1, 1                          /* 6 bytes for each animation slot. */
    beqz       $s0, .Lsingle_plain_translation      /* The animation has no translations. */
     addu       $s7, $t8, $t1                       /* $s7 = its scales. */
    addu       $t2, $s0, $t1
    lui        $at, (0x3D800000 >> 16)              /* 1/16 */
    mtc1       $at, $f5
    lh         $t7, 0x0($t2)
    lwc1       $f0, JOINT_X($t0)
    mtc1       $t7, $f1
    cvt.s.w    $f1, $f1
    mul.s      $f1, $f1, $f5
    add.s      $f0, $f0, $f1                        /* The joint table's X plus the animation's. */
    swc1       $f0, 0x30($a0)
    lh         $t7, 0x2($t2)
    lwc1       $f0, JOINT_Y($t0)
    mtc1       $t7, $f1
    cvt.s.w    $f1, $f1
    mul.s      $f1, $f1, $f5
    add.s      $f0, $f0, $f1                        /* Y. */
    swc1       $f0, 0x34($a0)
    lh         $t7, 0x4($t2)
    lwc1       $f0, JOINT_Z($t0)
    mtc1       $t7, $f1
    cvt.s.w    $f1, $f1
    mul.s      $f1, $f1, $f5
    add.s      $f0, $f0, $f1                        /* Z. */
    j          func_150A9114
     swc1       $f0, 0x38($a0)
.Lsingle_plain_translation:
    lw         $t2, JOINT_X($t0)                    /* The joint table's alone, copied as words. */
    sw         $t2, 0x30($a0)
    lw         $t2, JOINT_Y($t0)
    sw         $t2, 0x34($a0)
    lw         $t2, JOINT_Z($t0)
    sw         $t2, 0x38($a0)
/* Sine and cosine of X: $f1, $f0. A table step is 32 angle units, 1/2048 turn;
 * the quadrant picks which of the two table entries is which, and the signs.
 */
.globl func_150A9114
func_150A9114:
    addu       $t1, $a2, $t1
    lhu        $t2, 0x0($t1)
    srl        $t2, $t2, 5                          /* Table index. */
    and        $t7, $t2, $s4                        /* Its quadrant. */
    sll        $t2, $t2, 2
    beq        $t7, $s4, .Lsingle_x_fourth          /* Fourth quadrant. */
     and        $t4, $t2, $t3
    beq        $t7, $s3, .Lsingle_x_third           /* Third. */
     addu       $t6, $t4, $t5
    beq        $t7, $s2, .Lsingle_x_second          /* Second; what is left is the first. */
     subu       $t4, $s6, $t4
    lwc1       $f1, 0x0($t6)
    addu       $t6, $t4, $t5
    j          func_150A9198
     lwc1       $f0, 0x0($t6)
.Lsingle_x_second:
    lwc1       $f0, 0x0($t6)
    addu       $t6, $t4, $t5
    lwc1       $f1, 0x0($t6)
    j          func_150A9198
     sub.s      $f0, $f30, $f0
.Lsingle_x_fourth:
    addu       $t6, $t4, $t5
    lwc1       $f0, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f1, 0x0($t6)
    j          func_150A9198
     sub.s      $f1, $f30, $f1
.Lsingle_x_third:
    lwc1       $f1, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f0, 0x0($t6)
    sub.s      $f1, $f30, $f1
    sub.s      $f0, $f30, $f0
/* Sine and cosine of Z: $f5, $f4. */
.globl func_150A9198
func_150A9198:
    lhu        $t2, 0x4($t1)
    srl        $t2, $t2, 5
    and        $t7, $t2, $s4
    sll        $t2, $t2, 2
    beq        $t7, $s4, .Lsingle_z_fourth
     and        $t4, $t2, $t3
    beq        $t7, $s3, .Lsingle_z_third
     addu       $t6, $t4, $t5
    beq        $t7, $s2, .Lsingle_z_second
     subu       $t4, $s6, $t4
    lwc1       $f5, 0x0($t6)
    addu       $t6, $t4, $t5
    j          func_150A9218
     lwc1       $f4, 0x0($t6)
.Lsingle_z_second:
    lwc1       $f4, 0x0($t6)
    addu       $t6, $t4, $t5
    lwc1       $f5, 0x0($t6)
    j          func_150A9218
     sub.s      $f4, $f30, $f4
.Lsingle_z_fourth:
    addu       $t6, $t4, $t5
    lwc1       $f4, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f5, 0x0($t6)
    j          func_150A9218
     sub.s      $f5, $f30, $f5
.Lsingle_z_third:
    lwc1       $f5, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f4, 0x0($t6)
    sub.s      $f5, $f30, $f5
    sub.s      $f4, $f30, $f4
/* Sine and cosine of Y: $f3, $f2, between the products of X and Z. */
.globl func_150A9218
func_150A9218:
    mul.s      $f6, $f1, $f5                        /* sX sZ */
    lhu        $t2, 0x2($t1)
    mul.s      $f7, $f0, $f5                        /* cX sZ */
    srl        $t2, $t2, 5
    mul.s      $f8, $f1, $f4                        /* sX cZ */
    and        $t7, $t2, $s4
    mul.s      $f9, $f0, $f4                        /* cX cZ */
    sll        $t2, $t2, 2
    beq        $t7, $s4, .Lsingle_y_fourth
     and        $t4, $t2, $t3
    beq        $t7, $s3, .Lsingle_y_third
     addu       $t6, $t4, $t5
    beq        $t7, $s2, .Lsingle_y_second
     subu       $t4, $s6, $t4
    lwc1       $f3, 0x0($t6)
    addu       $t6, $t4, $t5
    j          func_150A92A8
     lwc1       $f2, 0x0($t6)
.Lsingle_y_second:
    lwc1       $f2, 0x0($t6)
    addu       $t6, $t4, $t5
    lwc1       $f3, 0x0($t6)
    j          func_150A92A8
     sub.s      $f2, $f30, $f2
.Lsingle_y_fourth:
    addu       $t6, $t4, $t5
    lwc1       $f2, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f3, 0x0($t6)
    j          func_150A92A8
     sub.s      $f3, $f30, $f3
.Lsingle_y_third:
    lwc1       $f3, 0x0($t6)
    subu       $t4, $s6, $t4
    addu       $t6, $t4, $t5
    lwc1       $f2, 0x0($t6)
    sub.s      $f3, $f30, $f3
    sub.s      $f2, $f30, $f2
/* The matrix turns about X, then Y, then Z. Each row is multiplied by its scale
 * unless that is 0 (1.0).
 */
.globl func_150A92A8
func_150A92A8:
    mul.s      $f12, $f2, $f4                       /* Row 0: cY cZ, */
    addiu      $t1, $t1, 0x6
    lhu        $t7, 0x0($s7)
    mul.s      $f13, $f2, $f5                       /* cY sZ, */
    bnez       $t7, .Lsingle_scale_row0             /* Row 0 has a scale. */
     nop
    swc1       $f12, 0x0($a0)
    sub.s      $f14, $f30, $f3                      /* -sY. */
    swc1       $f13, 0x4($a0)
.Lsingle_row1:
    mul.s      $f15, $f8, $f3
    swc1       $f14, 0x8($a0)
    sub.s      $f15, $f15, $f7                      /* Row 1: sX sY cZ - cX sZ, */
    lhu        $t7, 0x2($s7)
    mul.s      $f16, $f6, $f3
    bnez       $t7, .Lsingle_scale_row1             /* Row 1 has a scale. */
     nop
    swc1       $f15, 0x10($a0)
    add.s      $f16, $f16, $f9                      /* sX sY sZ + cX cZ, */
    mul.s      $f17, $f1, $f2                       /* sX cY. */
    swc1       $f16, 0x14($a0)
.Lsingle_row2:
    mul.s      $f18, $f9, $f3
    swc1       $f17, 0x18($a0)
    add.s      $f18, $f18, $f6                      /* Row 2: cX sY cZ + sX sZ, */
    lhu        $t7, 0x4($s7)
    mul.s      $f19, $f7, $f3
    bnez       $t7, .Lsingle_scale_row2             /* Row 2 has a scale. */
     nop
    swc1       $f18, 0x20($a0)
    sub.s      $f19, $f19, $f8                      /* cX sY sZ - sX cZ, */
    mul.s      $f20, $f0, $f2                       /* cX cY. */
    swc1       $f19, 0x24($a0)
    addiu      $t0, $t0, JOINT_SIZE
    bne        $t0, $s5, .Lsingle_joint_next
     swc1       $f20, 0x28($a0)
    j          func_150A9400                        /* All local matrices are done. */
     nop
.Lsingle_scale_row0:
    mtc1       $t7, $f10
    nop
    cvt.s.w    $f10, $f10
    mul.s      $f10, $f10, $f21
    sub.s      $f14, $f30, $f3
    mul.s      $f12, $f12, $f10
    nop
    swc1       $f12, 0x0($a0)
    mul.s      $f13, $f13, $f10
    lhu        $t7, 0x2($s7)
    mul.s      $f14, $f14, $f10
    beqz       $t7, .Lsingle_row1                   /* No scale for row 1. */
     swc1       $f13, 0x4($a0)
    mul.s      $f15, $f8, $f3
    swc1       $f14, 0x8($a0)
    sub.s      $f15, $f15, $f7
    mul.s      $f16, $f6, $f3
.Lsingle_scale_row1:
    mtc1       $t7, $f10
    nop
    cvt.s.w    $f10, $f10
    mul.s      $f10, $f10, $f21
    add.s      $f16, $f16, $f9
    mul.s      $f15, $f15, $f10
    nop
    mul.s      $f17, $f1, $f2
    swc1       $f15, 0x10($a0)
    mul.s      $f16, $f16, $f10
    lhu        $t7, 0x4($s7)
    mul.s      $f17, $f17, $f10
    beqz       $t7, .Lsingle_row2                   /* No scale for row 2. */
     swc1       $f16, 0x14($a0)
    mul.s      $f18, $f9, $f3
    swc1       $f17, 0x18($a0)
    add.s      $f18, $f18, $f6
    mul.s      $f19, $f7, $f3
.Lsingle_scale_row2:
    mtc1       $t7, $f10
    nop
    cvt.s.w    $f10, $f10
    mul.s      $f10, $f10, $f21
    sub.s      $f19, $f19, $f8
    mul.s      $f18, $f18, $f10
    nop
    mul.s      $f20, $f0, $f2
    swc1       $f18, 0x20($a0)
    mul.s      $f19, $f19, $f10
    swc1       $f19, 0x24($a0)
    mul.s      $f20, $f20, $f10
    addiu      $t0, $t0, JOINT_SIZE
    bne        $t0, $s5, .Lsingle_joint_next
     swc1       $f20, 0x28($a0)
/* The local matrices are built; compose them with their parents. The first joint
 * has the parent matrix $a1, moved by the root: the root's translation is turned
 * by that matrix and added to its translation. Sets up func_150A956C's registers.
 */
.globl func_150A9400
func_150A9400:
    lw         $v0, ARG_HANDLERS($sp)
    or         $v1, $a1, $zero
    or         $s1, $v0, $zero                      /* The first joint uses the first handler number. */
    lwc1       $f0, 0x0($v1)                        /* $f0-$f8 = 3x3 part, $f9-$f11 = translation. */
    lui        $s5, %hi(D_80088540)
    lw         $s5, %lo(D_80088540)($s5)
    lwc1       $f1, 0x4($v1)
    lui        $s0, %hi(D_80088548)
    lw         $s0, %lo(D_80088548)($s0)
    lwc1       $f2, 0x8($v1)
    lwc1       $f3, 0x10($v1)
    lui        $at, (0x3A800000 >> 16)              /* 1/1024: the root is in 1024ths. */
    mtc1       $at, $f12
    lwc1       $f4, 0x14($v1)
    mul.s      $f22, $f22, $f12
    lwc1       $f5, 0x18($v1)
    lwc1       $f6, 0x20($v1)
    mul.s      $f23, $f23, $f12
    lwc1       $f7, 0x24($v1)
    lwc1       $f8, 0x28($v1)
    mul.s      $f24, $f24, $f12
    lwc1       $f9, 0x30($v1)
    mul.s      $f12, $f22, $f0
    lwc1       $f10, 0x34($v1)
    mul.s      $f15, $f23, $f3
    lwc1       $f11, 0x38($v1)
    add.s      $f12, $f12, $f15
    lbu        $s6, JOINT_MATRIX($s0)
    mul.s      $f15, $f24, $f6
    lw         $s2, ARG_JOINT_COUNT($sp)            /* $s2 = joints left. */
    sll        $s4, $s2, 6                          /* Move the caller's output pointer */
    addu       $s4, $s4, $s5
    lui        $s7, %hi(D_80088544)
    lw         $s7, %lo(D_80088544)($s7)
    sw         $s4, 0x0($s7)                        /* past the model's matrices. */
    sll        $s4, $s6, 6
    addu       $s7, $s4, $s5                        /* $s7 = the first joint's matrix. */
    mul.s      $f13, $f22, $f1
    add.s      $f12, $f12, $f15
    mul.s      $f15, $f23, $f4
    add.s      $f9, $f9, $f12
    add.s      $f13, $f13, $f15
    mul.s      $f15, $f24, $f7
    lwc1       $f21, 0x0($s7)                       /* func_150A956C expects this one loaded. */
    mul.s      $f14, $f22, $f2
    add.s      $f13, $f13, $f15
    mul.s      $f15, $f23, $f5
    lui        $t1, %hi(D_80088574)                 /* Scales; not read again in this unit. */
    lw         $t1, %lo(D_80088574)($t1)
    add.s      $f14, $f14, $f15
    mul.s      $f15, $f24, $f8
    add.s      $f10, $f10, $f13
    add.s      $f14, $f14, $f15
    j          func_150A956C
     add.s      $f11, $f11, $f14
.size func_150A81D0, . - func_150A81D0

/* func_150A94DC: compose the next joint's matrix with its parent joint's.
 * The second half of func_150A81D0: it runs on that routine's registers and in
 * its frame, and returns to that routine's caller.
 *   Inputs:   $s0 = joint table entry, $s2 = joints left, $s5 = first matrix,
 *             $s6 = matrix slot whose result is still in $f12-$f23, or -1,
 *             $v0 = handler numbers or 0.
 *   Outputs:  the matrices, composed in place.
 *   Restores: $s0-$s7, $f20-$f31 and $ra from func_150A81D0's frame.
 *   Clobbers: $v1, $f0-$f19, and until that restore $s0-$s7 and $f20-$f30.
 *   A joint whose parent comes later in the table would use the parent's local
 *   matrix; the table must list parents first.
 *   Reached only by its own loop; func_150A81D0 enters at func_150A956C.
 */
.type func_150A94DC, @function
.globl func_150A94DC
func_150A94DC:
    lbu        $s3, JOINT_MATRIX($s0)
    sll        $s4, $s3, 6
    addu       $s7, $s4, $s5                        /* $s7 = this joint's matrix. */
    addu       $s1, $v0, $s3                        /* $s1 = address of its handler number (not valid if $v0 is 0). */
    lbu        $s4, JOINT_PARENT($s0)
/* Is the parent the joint just composed? Every way back to this loop goes through
 * func_150A96DC, which sets $s6 to -1, so as the code stands the answer is never
 * yes and the parent is always loaded.
 */
    beq        $s4, $s6, .Lcompose_reuse_last
     or         $s6, $s3, $zero
    lwc1       $f21, 0x0($s7)
    sll        $v1, $s4, 6
    addu       $v1, $v1, $s5
    lwc1       $f0, 0x0($v1)                        /* $f0-$f8 = parent's 3x3 part, $f9-$f11 = its translation. */
    lwc1       $f1, 0x4($v1)
    lwc1       $f2, 0x8($v1)
    lwc1       $f3, 0x10($v1)
    lwc1       $f4, 0x14($v1)
    lwc1       $f5, 0x18($v1)
    lwc1       $f6, 0x20($v1)
    lwc1       $f7, 0x24($v1)
    lwc1       $f8, 0x28($v1)
    lwc1       $f9, 0x30($v1)
    lwc1       $f10, 0x34($v1)
    j          func_150A956C
     lwc1       $f11, 0x38($v1)
.Lcompose_reuse_last:
    mov.s      $f0, $f12
    mov.s      $f1, $f13
    mov.s      $f2, $f14
    mov.s      $f3, $f15
    mov.s      $f4, $f16
    mov.s      $f5, $f17
    mov.s      $f6, $f18
    mov.s      $f7, $f19
    mov.s      $f8, $f20
    mov.s      $f9, $f21
    mov.s      $f10, $f22
    lwc1       $f21, 0x0($s7)
    mov.s      $f11, $f23
/* Entered from func_150A81D0 for the first joint and by the loop above.
 * $s7 = matrix to compose, in place: matrix * parent.
 *   $f0-$f8 = parent's 3x3 part, $f9-$f11 = its translation,
 *   $f21 = first element of the matrix at $s7, already loaded.
 * Leaves the result in $f12-$f20 (3x3 part) and $f21-$f23 (translation).
 */
.globl func_150A956C
func_150A956C:
    lwc1       $f22, 0x4($s7)
    mul.s      $f24, $f21, $f0
    lwc1       $f30, 0x8($s7)
    mul.s      $f26, $f21, $f1
    lwc1       $f28, 0x10($s7)
    mul.s      $f25, $f22, $f3
    lwc1       $f29, 0x14($s7)
    mul.s      $f27, $f22, $f4
    add.s      $f12, $f24, $f25                     /* Row 0 of the result: $f12-$f14. */
    mul.s      $f24, $f30, $f6
    nop
    mul.s      $f25, $f30, $f7
    add.s      $f12, $f12, $f24
    mul.s      $f24, $f21, $f2
    swc1       $f12, 0x0($s7)
    add.s      $f13, $f25, $f26
    mul.s      $f25, $f22, $f5
    add.s      $f13, $f13, $f27
    add.s      $f14, $f24, $f25
    mul.s      $f25, $f30, $f8
    add.s      $f14, $f14, $f25
    swc1       $f13, 0x4($s7)
    mul.s      $f24, $f28, $f0
    lwc1       $f30, 0x18($s7)
    mul.s      $f26, $f28, $f1
    lwc1       $f21, 0x20($s7)
    mul.s      $f25, $f29, $f3
    lwc1       $f22, 0x24($s7)
    mul.s      $f27, $f29, $f4
    add.s      $f15, $f24, $f25                     /* Row 1: $f15-$f17. */
    mul.s      $f24, $f30, $f6
    swc1       $f14, 0x8($s7)
    mul.s      $f25, $f30, $f7
    add.s      $f15, $f15, $f24
    mul.s      $f24, $f28, $f2
    swc1       $f15, 0x10($s7)
    add.s      $f16, $f25, $f26
    mul.s      $f25, $f29, $f5
    add.s      $f16, $f16, $f27
    add.s      $f17, $f24, $f25
    mul.s      $f25, $f30, $f8
    add.s      $f17, $f17, $f25
    swc1       $f16, 0x14($s7)
    mul.s      $f24, $f21, $f0
    lwc1       $f30, 0x28($s7)
    mul.s      $f26, $f21, $f1
    lwc1       $f28, 0x30($s7)
    mul.s      $f25, $f22, $f3
    lwc1       $f29, 0x34($s7)
    mul.s      $f27, $f22, $f4
    add.s      $f18, $f24, $f25                     /* Row 2: $f18-$f20. */
    mul.s      $f24, $f30, $f6
    swc1       $f17, 0x18($s7)
    mul.s      $f25, $f30, $f7
    add.s      $f18, $f18, $f24
    mul.s      $f24, $f21, $f2
    add.s      $f19, $f25, $f26
    mul.s      $f25, $f22, $f5
    add.s      $f19, $f19, $f27
    swc1       $f18, 0x20($s7)
    add.s      $f20, $f24, $f25
    mul.s      $f25, $f30, $f8
    add.s      $f20, $f20, $f25
    swc1       $f19, 0x24($s7)
    mul.s      $f24, $f28, $f0
    lwc1       $f30, 0x38($s7)
    mul.s      $f26, $f28, $f1
    add.s      $f24, $f24, $f9                      /* Translation: also adds the parent's. */
    mul.s      $f25, $f29, $f3
    add.s      $f26, $f26, $f10
    mul.s      $f27, $f29, $f4
    add.s      $f21, $f24, $f25                     /* $f21-$f23. */
    add.s      $f22, $f26, $f27
    mul.s      $f24, $f30, $f6
    swc1       $f20, 0x28($s7)
    mul.s      $f25, $f30, $f7
    add.s      $f21, $f21, $f24
    mul.s      $f24, $f28, $f2
    swc1       $f21, 0x30($s7)
    add.s      $f22, $f22, $f25
    add.s      $f24, $f24, $f11
    mul.s      $f25, $f29, $f5
    swc1       $f22, 0x34($s7)
    add.s      $f23, $f24, $f25
    mul.s      $f25, $f30, $f8
    add.s      $f23, $f23, $f25
    swc1       $f23, 0x38($s7)
    beqz       $v0, func_150A96DC                   /* No handler numbers. */
     addiu      $s2, $s2, -0x1
    lbu        $s3, 0x0($s1)
    bnez       $s3, .Lhandler_enter                 /* This joint has a handler; $s3 = its table offset. */
     sll        $s3, $s3, 3
/* A joint is finished, with or without a handler. */
.globl func_150A96DC
func_150A96DC:
    addiu      $s6, $zero, -0x1                     /* Do not reuse $f12-$f23: a handler may have changed the matrix. */
    bnez       $s2, func_150A94DC                   /* Next joint. */
     addiu      $s0, $s0, JOINT_SIZE
/* All joints done: release func_150A81D0's two frames and return to its caller. */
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
    addiu      $sp, $sp, FRAME_FLOAT
    lw         $ra, 0x0($sp)
    lw         $s0, 0x4($sp)
    lw         $s1, 0x8($sp)
    lw         $s2, 0xC($sp)
    lw         $s3, 0x10($sp)
    lw         $s4, 0x14($sp)
    lw         $s5, 0x18($sp)
    lw         $s6, 0x1C($sp)
    lw         $s7, 0x20($sp)
    addiu      $sp, $sp, FRAME_INT
    jr         $ra
     nop
/* Handler n (1 and up) is in the table entry at +8 * n. */
.Lhandler_enter:
    lui        $s1, %hi(jtbl_8008857C_game)
    addiu      $s1, $s1, %lo(jtbl_8008857C_game)
    addu       $s1, $s1, $s3
    lw         $s3, 0x4($s1)                        /* How to enter it. */
    lw         $s1, 0x0($s1)                        /* Its address. */
    beqz       $s3, .Lhandler_jump                  /* 0: jump to it without saving anything. */
     nop
/* Not 0: call it like a C function, with every general and float register the
 * joint loop could need saved round the call. $hi and $lo are not saved. The
 * five handlers in D_80088584 are C functions without arguments and are all
 * entered this way.
 */
    addiu      $sp, $sp, -SAVE_INT
    sw         $ra, 0x0($sp)
    sw         $at, 0x4($sp)
    sw         $v0, 0x8($sp)
    sw         $v1, 0xC($sp)
    sw         $a0, 0x10($sp)
    sw         $a1, 0x14($sp)
    sw         $a2, 0x18($sp)
    sw         $a3, 0x1C($sp)
    sw         $t0, 0x20($sp)
    sw         $t1, 0x24($sp)
    sw         $t2, 0x28($sp)
    sw         $t3, 0x2C($sp)
    sw         $t4, 0x30($sp)
    sw         $t5, 0x34($sp)
    sw         $t6, 0x38($sp)
    sw         $t7, 0x3C($sp)
    sw         $s0, 0x40($sp)
    sw         $s1, 0x44($sp)
    sw         $s2, 0x48($sp)
    sw         $s3, 0x4C($sp)
    sw         $s4, 0x50($sp)
    sw         $s5, 0x54($sp)
    sw         $s6, 0x58($sp)
    sw         $s7, 0x5C($sp)
    sw         $t8, 0x60($sp)
    sw         $t9, 0x64($sp)
    sw         $gp, 0x70($sp)
    sw         $sp, 0x74($sp)                       /* Its value after the subtraction above. */
    sw         $fp, 0x78($sp)
    addiu      $sp, $sp, -SAVE_FLOAT
    sw         $ra, 0x0($sp)                        /* $ra and $f0-$f2 lie in what o32 gives a callee as argument area. */
    swc1       $f0, 0x4($sp)
    swc1       $f1, 0x8($sp)
    swc1       $f2, 0xC($sp)
    swc1       $f3, 0x10($sp)
    swc1       $f4, 0x14($sp)
    swc1       $f5, 0x18($sp)
    swc1       $f6, 0x1C($sp)
    swc1       $f7, 0x20($sp)
    swc1       $f8, 0x24($sp)
    swc1       $f9, 0x28($sp)
    swc1       $f10, 0x2C($sp)
    swc1       $f11, 0x30($sp)
    swc1       $f12, 0x34($sp)
    swc1       $f13, 0x38($sp)
    swc1       $f14, 0x3C($sp)
    swc1       $f15, 0x40($sp)
    swc1       $f16, 0x44($sp)
    swc1       $f17, 0x48($sp)
    swc1       $f18, 0x4C($sp)
    swc1       $f19, 0x50($sp)
    swc1       $f20, 0x54($sp)
    swc1       $f21, 0x58($sp)
    swc1       $f22, 0x5C($sp)
    swc1       $f23, 0x60($sp)
    swc1       $f24, 0x64($sp)
    swc1       $f25, 0x68($sp)
    swc1       $f26, 0x6C($sp)
    swc1       $f27, 0x70($sp)
    swc1       $f28, 0x74($sp)
    swc1       $f29, 0x78($sp)
    swc1       $f30, 0x7C($sp)
    swc1       $f31, 0x80($sp)
    jalr       $s1
     nop
    lw         $ra, 0x0($sp)
    lwc1       $f0, 0x4($sp)
    lwc1       $f1, 0x8($sp)
    lwc1       $f2, 0xC($sp)
    lwc1       $f3, 0x10($sp)
    lwc1       $f4, 0x14($sp)
    lwc1       $f5, 0x18($sp)
    lwc1       $f6, 0x1C($sp)
    lwc1       $f7, 0x20($sp)
    lwc1       $f8, 0x24($sp)
    lwc1       $f9, 0x28($sp)
    lwc1       $f10, 0x2C($sp)
    lwc1       $f11, 0x30($sp)
    lwc1       $f12, 0x34($sp)
    lwc1       $f13, 0x38($sp)
    lwc1       $f14, 0x3C($sp)
    lwc1       $f15, 0x40($sp)
    lwc1       $f16, 0x44($sp)
    lwc1       $f17, 0x48($sp)
    lwc1       $f18, 0x4C($sp)
    lwc1       $f19, 0x50($sp)
    lwc1       $f20, 0x54($sp)
    lwc1       $f21, 0x58($sp)
    lwc1       $f22, 0x5C($sp)
    lwc1       $f23, 0x60($sp)
    lwc1       $f24, 0x64($sp)
    lwc1       $f25, 0x68($sp)
    lwc1       $f26, 0x6C($sp)
    lwc1       $f27, 0x70($sp)
    lwc1       $f28, 0x74($sp)
    lwc1       $f29, 0x78($sp)
    lwc1       $f30, 0x7C($sp)
    lwc1       $f31, 0x80($sp)
    addiu      $sp, $sp, SAVE_FLOAT
    lw         $ra, 0x0($sp)
    lw         $at, 0x4($sp)
    lw         $v0, 0x8($sp)
    lw         $v1, 0xC($sp)
    lw         $a0, 0x10($sp)
    lw         $a1, 0x14($sp)
    lw         $a2, 0x18($sp)
    lw         $a3, 0x1C($sp)
    lw         $t0, 0x20($sp)
    lw         $t1, 0x24($sp)
    lw         $t2, 0x28($sp)
    lw         $t3, 0x2C($sp)
    lw         $t4, 0x30($sp)
    lw         $t5, 0x34($sp)
    lw         $t6, 0x38($sp)
    lw         $t7, 0x3C($sp)
    lw         $s0, 0x40($sp)
    lw         $s1, 0x44($sp)
    lw         $s2, 0x48($sp)
    lw         $s3, 0x4C($sp)
    lw         $s4, 0x50($sp)
    lw         $s5, 0x54($sp)
    lw         $s6, 0x58($sp)
    lw         $s7, 0x5C($sp)
    lw         $t8, 0x60($sp)
    lw         $t9, 0x64($sp)
    lw         $gp, 0x70($sp)
    lw         $sp, 0x74($sp)                       /* The value it already has. */
    lw         $fp, 0x78($sp)
    addiu      $sp, $sp, SAVE_INT
    j          func_150A96DC
     nop
/* Jump with the joint loop's registers live. $ra is not set for it, so such a
 * handler has to find its own way back; no table entry uses this.
 */
.Lhandler_jump:
    jr         $s1
     nop
.size func_150A94DC, . - func_150A94DC

/* func_150A9984: convert float matrices in place to the RSP's fixed-point form.
 *   Inputs:   $a0 = first matrix, $a1 = number of matrices.
 *   Outputs:  each 0x40 bytes become sixteen 16.16 numbers: the integer halves
 *             at +0x00-0x1F, the fraction halves at +0x20-0x3F, in row order.
 *             The fourth column is not read; it becomes 0, 0, 0, 1.
 *             $a0 is left past the last matrix.
 *   Clobbers: $at, $a0-$a2, $t0, $t1, $t4, $t6, $t7, $f1-$f15.
 *   The count is tested after a matrix is converted: a count of 0 wraps and does
 *   not stop. Loads and stores are interleaved so that each float is read before
 *   its place is written. Rounding follows the current rounding mode.
 *   Called from C by game_58F80 and game_6C960 once the palette is complete.
 */
.type func_150A9984, @function
.globl func_150A9984
func_150A9984:
    lui        $at, (0x47800000 >> 16)              /* 65536.0 */
    mtc1       $at, $f1
    nop
    lui        $a2, (0xFFFF0000 >> 16)              /* Mask of an integer half in the upper halfword. */
/* One matrix a pass. Two columns are written as separate halfwords; the third as
 * a word, which clears the fourth column's half beside it.
 */
.Lfixed_matrix_next:
    lwc1       $f2, 0x0($a0)
    mul.s      $f14, $f2, $f1                       /* [0][0] */
    lwc1       $f3, 0x4($a0)
    addiu      $a1, $a1, -0x1
    lwc1       $f4, 0x8($a0)
    cvt.w.s    $f14, $f14
    lwc1       $f5, 0x10($a0)
    mul.s      $f15, $f3, $f1                       /* [0][1] */
    lwc1       $f6, 0x14($a0)
    mfc1       $t4, $f14
    lwc1       $f7, 0x18($a0)
    cvt.w.s    $f15, $f15
    lwc1       $f8, 0x20($a0)
    srl        $t0, $t4, 16
    lwc1       $f9, 0x24($a0)
    mfc1       $t7, $f15
    sh         $t0, 0x0($a0)                        /* Integer half of [0][0]. */
    mul.s      $f14, $f4, $f1                       /* [0][2] */
    lwc1       $f10, 0x28($a0)
    srl        $t1, $t7, 16
    lwc1       $f11, 0x30($a0)
    cvt.w.s    $f14, $f14
    sh         $t1, 0x2($a0)
    mfc1       $t0, $f14
    lwc1       $f12, 0x34($a0)
    mul.s      $f14, $f5, $f1                       /* [1][0] */
    lwc1       $f13, 0x38($a0)
    sll        $t6, $t0, 16
    and        $t0, $a2, $t0
    sw         $t0, 0x4($a0)                        /* Integer half of [0][2], and 0 for [0][3]. */
    cvt.w.s    $f14, $f14
    sh         $t4, 0x20($a0)                       /* Fraction half of [0][0]. */
    mul.s      $f15, $f6, $f1                       /* [1][1] */
    sh         $t7, 0x22($a0)
    mfc1       $t0, $f14
    sw         $t6, 0x24($a0)                       /* Fraction half of [0][2], and 0 for [0][3]. */
    cvt.w.s    $f15, $f15
    sh         $t0, 0x28($a0)
    srl        $t0, $t0, 16
    mfc1       $t1, $f15
    sh         $t0, 0x8($a0)
    mul.s      $f14, $f7, $f1                       /* [1][2] */
    sh         $t1, 0x2A($a0)
    srl        $t1, $t1, 16
    cvt.w.s    $f14, $f14
    sh         $t1, 0xA($a0)
    mfc1       $t0, $f14
    mul.s      $f14, $f8, $f1                       /* [2][0] */
    sll        $t1, $t0, 16
    sw         $t1, 0x2C($a0)
    and        $t1, $a2, $t0
    sw         $t1, 0xC($a0)
    cvt.w.s    $f14, $f14
    mfc1       $t0, $f14
    mul.s      $f15, $f9, $f1                       /* [2][1] */
    sh         $t0, 0x30($a0)
    cvt.w.s    $f15, $f15
    srl        $t0, $t0, 16
    mfc1       $t1, $f15
    sh         $t0, 0x10($a0)
    mul.s      $f14, $f10, $f1                      /* [2][2] */
    sh         $t1, 0x32($a0)
    srl        $t1, $t1, 16
    cvt.w.s    $f14, $f14
    sh         $t1, 0x12($a0)
    mfc1       $t0, $f14
    mul.s      $f14, $f11, $f1                      /* [3][0] */
    sll        $t1, $t0, 16
    sw         $t1, 0x34($a0)
    and        $t1, $a2, $t0
    sw         $t1, 0x14($a0)
    cvt.w.s    $f14, $f14
    mul.s      $f15, $f12, $f1                      /* [3][1] */
    mfc1       $t0, $f14
    cvt.w.s    $f15, $f15
    sh         $t0, 0x38($a0)
    srl        $t0, $t0, 16
    mfc1       $t1, $f15
    sh         $t0, 0x18($a0)
    mul.s      $f14, $f13, $f1                      /* [3][2] */
    sh         $t1, 0x3A($a0)
    srl        $t1, $t1, 16
    cvt.w.s    $f14, $f14
    sh         $t1, 0x1A($a0)
    mfc1       $t0, $f14
    addiu      $a0, $a0, MATRIX_SIZE
    sll        $t1, $t0, 16
    sw         $t1, 0x3C - MATRIX_SIZE($a0)
    and        $t1, $a2, $t0
    addiu      $t1, $t1, 0x1                        /* [3][3] = 1.0 */
    bnez       $a1, .Lfixed_matrix_next
     sw         $t1, 0x1C - MATRIX_SIZE($a0)
    jr         $ra
     nop
.size func_150A9984, . - func_150A9984

/* func_150A9B0C: write a rotation with scales into the 3x3 part of a matrix.
 *   Inputs:   $a0 = matrix, $a1, $a2, $a3 = angles about X, Y and Z (floats in
 *             integer registers, as o32 passes them), 0x10($sp), 0x14($sp),
 *             0x18($sp) = scales of row 0, row 1 and row 2.
 *   Outputs:  +0x00-0x08, +0x10-0x18 and +0x20-0x28 of the matrix; the fourth
 *             column and the translation are not written.
 *   Keeps:    $a0-$a3.
 *   Clobbers: $at, $t0, $t1, $t7, $ra, $f0-$f19, together with the calls.
 *   Has no frame: the return address waits in $t7, and values stay in $a0,
 *   $f1-$f9 and $f13 across the calls. This relies on func_150AD780 and
 *   func_150AD78C leaving those registers alone. Returns by jr $t7.
 *   For a row vector the turns are applied in the order X, Z, Y.
 *   The angles are in degrees. Called from C by game_58F80, game_5D2C0,
 *   game_68C70 and game_71240.
 */
.type func_150A9B0C, @function
.globl func_150A9B0C
func_150A9B0C:
    or         $t7, $ra, $zero
    mtc1       $a1, $f4
    mtc1       $a2, $f6
    lui        $at, %hi(D_8009F6D0)
    lwc1       $f9, %lo(D_8009F6D0)($at)            /* pi/180: degrees to radians. */
    mtc1       $a3, $f8
    mul.s      $f4, $f4, $f9                        /* Angle X. */
    jal        func_150AD780                        /* Cosine of $f12. */
     mov.s      $f12, $f4
    mov.s      $f1, $f0                             /* $f1 = cX */
    jal        func_150AD78C                        /* Sine of $f12. */
     mov.s      $f12, $f4
    mov.s      $f3, $f0                             /* $f3 = sX, $f2 = -sX */
    neg.s      $f2, $f0
    mul.s      $f6, $f6, $f9                        /* Angle Y. */
    jal        func_150AD780
     mov.s      $f12, $f6
    mov.s      $f7, $f0                             /* $f7 = cY */
    jal        func_150AD78C
     mov.s      $f12, $f6
    mov.s      $f13, $f0                            /* $f13 = sY */
    mul.s      $f6, $f8, $f9                        /* Angle Z. */
    neg.s      $f8, $f0                             /* $f8 = -sY */
    jal        func_150AD780
     mov.s      $f12, $f6
    mov.s      $f4, $f0                             /* $f4 = cZ */
    jal        func_150AD78C
     mov.s      $f12, $f6
    mul.s      $f10, $f1, $f4                       /* Row 1: cX cZ. */
    mov.s      $f6, $f0                             /* $f6 = sZ; it is row 0's second element. */
    mul.s      $f12, $f2, $f4                       /* Row 2: -sX cZ. */
    neg.s      $f5, $f0                             /* $f5 = -sZ */
    mul.s      $f9, $f1, $f5                        /* -cX sZ */
    lwc1       $f0, 0x10($sp)                       /* Scale of row 0. */
    mul.s      $f11, $f2, $f5                       /* sX sZ */
    nop
    mul.s      $f2, $f4, $f7                        /* Row 0: cY cZ, */
    nop
    mul.s      $f5, $f4, $f8                        /* -sY cZ. */
    lwc1       $f19, 0x18($sp)                      /* Scale of row 2. */
    mul.s      $f18, $f9, $f7
    nop
    mul.s      $f14, $f3, $f13
    add.s      $f14, $f18, $f14                     /* Row 1: sX sY - cX sZ cY, */
    mul.s      $f18, $f9, $f8
    nop
    mul.s      $f15, $f3, $f7
    add.s      $f15, $f18, $f15                     /* sX cY + cX sZ sY. */
    mul.s      $f18, $f11, $f7
    nop
    mul.s      $f16, $f1, $f13
    add.s      $f16, $f18, $f16                     /* Row 2: cX sY + sX sZ cY, */
    mul.s      $f18, $f11, $f8
    nop
    mul.s      $f17, $f1, $f7
    add.s      $f17, $f18, $f17                     /* cX cY - sX sZ sY. */
/* Multiply each row by its scale and store it. */
    mul.s      $f2, $f2, $f0
    lwc1       $f18, 0x14($sp)                      /* Scale of row 1. */
    mul.s      $f6, $f6, $f0
    swc1       $f2, 0x0($a0)
    mul.s      $f5, $f5, $f0
    swc1       $f6, 0x4($a0)
    mul.s      $f14, $f14, $f18
    swc1       $f5, 0x8($a0)
    mul.s      $f10, $f10, $f18
    swc1       $f14, 0x10($a0)
    mul.s      $f15, $f15, $f18
    swc1       $f10, 0x14($a0)
    mul.s      $f16, $f16, $f19
    swc1       $f15, 0x18($a0)
    mul.s      $f12, $f12, $f19
    swc1       $f16, 0x20($a0)
    mul.s      $f17, $f17, $f19
    swc1       $f12, 0x24($a0)
    jr         $t7                                  /* Return. */
     swc1       $f17, 0x28($a0)

/* Not an instruction: the 0.0 that is entry 0 of the sine table. The table goes on
 * at D_150A9C40, right after it, and must stay next to it.
 */
.globl D_150A9C3C
D_150A9C3C:
    nop                                             /* 0.0 */

/* D_150A9C40: entries 1 to 512 of the sine table, in .text right after entry 0
 * (D_150A9C3C). Entry n = sin(n * pi / 1024); entry 512 is 1.0. Each word is
 * written as the six-place decimal that assembles to it. 500 of them are the
 * sine rounded to six places; twelve differ from that by one in the last place
 * (entries 158, 167, 186, 220, 291, 314, 355, 402, 419, 428, 435 and 455), so
 * the table is kept as written values, not as a formula.
 * The readers found are in this file: two places load the address of
 * D_150A9C3C and index from it. No instruction in the GAME code names
 * D_150A9C40.
 * Three zero-terminated format strings and one more zero byte follow the
 * table. No reference to the strings was found in the GAME code.
 * The report's reference gives this data no symbol of its own: the extractor
 * runs func_150A9B0C on to the end of the object as one symbol of 2,404
 * bytes. The size directive of func_150A9B0C therefore comes after the
 * strings, so that the two objects are compared symbol for symbol. The
 * inventory registers func_150A9B0C as 308 bytes, ending with D_150A9C3C. */
.globl D_150A9C40
D_150A9C40:
    .float 0.003068
    .float 0.006136
    .float 0.009204
    .float 0.012272
    .float 0.015339
    .float 0.018407
    .float 0.021474
    .float 0.024541
    .float 0.027608
    .float 0.030675
    .float 0.033741
    .float 0.036807
    .float 0.039873
    .float 0.042938
    .float 0.046003
    .float 0.049068
    .float 0.052132
    .float 0.055195
    .float 0.058258
    .float 0.061321
    .float 0.064383
    .float 0.067444
    .float 0.070505
    .float 0.073565
    .float 0.076624
    .float 0.079682
    .float 0.082740
    .float 0.085797
    .float 0.088854
    .float 0.091909
    .float 0.094963
    .float 0.098017
    .float 0.101070
    .float 0.104122
    .float 0.107172
    .float 0.110222
    .float 0.113271
    .float 0.116319
    .float 0.119365
    .float 0.122411
    .float 0.125455
    .float 0.128498
    .float 0.131540
    .float 0.134581
    .float 0.137620
    .float 0.140658
    .float 0.143695
    .float 0.146730
    .float 0.149765
    .float 0.152797
    .float 0.155828
    .float 0.158858
    .float 0.161886
    .float 0.164913
    .float 0.167938
    .float 0.170962
    .float 0.173984
    .float 0.177004
    .float 0.180023
    .float 0.183040
    .float 0.186055
    .float 0.189069
    .float 0.192080
    .float 0.195090
    .float 0.198098
    .float 0.201105
    .float 0.204109
    .float 0.207111
    .float 0.210112
    .float 0.213110
    .float 0.216107
    .float 0.219101
    .float 0.222094
    .float 0.225084
    .float 0.228072
    .float 0.231058
    .float 0.234042
    .float 0.237024
    .float 0.240003
    .float 0.242980
    .float 0.245955
    .float 0.248928
    .float 0.251898
    .float 0.254866
    .float 0.257831
    .float 0.260794
    .float 0.263755
    .float 0.266713
    .float 0.269668
    .float 0.272621
    .float 0.275572
    .float 0.278520
    .float 0.281465
    .float 0.284408
    .float 0.287347
    .float 0.290285
    .float 0.293219
    .float 0.296151
    .float 0.299080
    .float 0.302006
    .float 0.304929
    .float 0.307850
    .float 0.310767
    .float 0.313682
    .float 0.316593
    .float 0.319502
    .float 0.322408
    .float 0.325310
    .float 0.328210
    .float 0.331106
    .float 0.334000
    .float 0.336890
    .float 0.339777
    .float 0.342661
    .float 0.345541
    .float 0.348419
    .float 0.351293
    .float 0.354164
    .float 0.357031
    .float 0.359895
    .float 0.362756
    .float 0.365613
    .float 0.368467
    .float 0.371317
    .float 0.374164
    .float 0.377007
    .float 0.379847
    .float 0.382683
    .float 0.385516
    .float 0.388345
    .float 0.391170
    .float 0.393992
    .float 0.396810
    .float 0.399624
    .float 0.402435
    .float 0.405241
    .float 0.408044
    .float 0.410843
    .float 0.413638
    .float 0.416430
    .float 0.419217
    .float 0.422000
    .float 0.424780
    .float 0.427555
    .float 0.430326
    .float 0.433094
    .float 0.435857
    .float 0.438616
    .float 0.441371
    .float 0.444122
    .float 0.446869
    .float 0.449611
    .float 0.452350
    .float 0.455084
    .float 0.457813
    .float 0.460539
    .float 0.463260
    .float 0.465977
    .float 0.468689
    .float 0.471397
    .float 0.474100
    .float 0.476799
    .float 0.479494
    .float 0.482184
    .float 0.484869
    .float 0.487550
    .float 0.490227
    .float 0.492898
    .float 0.495565
    .float 0.498228
    .float 0.500885
    .float 0.503538
    .float 0.506187
    .float 0.508830
    .float 0.511469
    .float 0.514103
    .float 0.516732
    .float 0.519356
    .float 0.521975
    .float 0.524590
    .float 0.527199
    .float 0.529804
    .float 0.532403
    .float 0.534998
    .float 0.537587
    .float 0.540172
    .float 0.542751
    .float 0.545325
    .float 0.547894
    .float 0.550458
    .float 0.553017
    .float 0.555570
    .float 0.558119
    .float 0.560662
    .float 0.563199
    .float 0.565732
    .float 0.568259
    .float 0.570781
    .float 0.573297
    .float 0.575808
    .float 0.578314
    .float 0.580814
    .float 0.583309
    .float 0.585798
    .float 0.588282
    .float 0.590760
    .float 0.593232
    .float 0.595699
    .float 0.598161
    .float 0.600616
    .float 0.603067
    .float 0.605511
    .float 0.607950
    .float 0.610383
    .float 0.612810
    .float 0.615232
    .float 0.617647
    .float 0.620057
    .float 0.622461
    .float 0.624860
    .float 0.627252
    .float 0.629638
    .float 0.632019
    .float 0.634393
    .float 0.636762
    .float 0.639124
    .float 0.641481
    .float 0.643832
    .float 0.646176
    .float 0.648514
    .float 0.650847
    .float 0.653173
    .float 0.655493
    .float 0.657807
    .float 0.660114
    .float 0.662416
    .float 0.664711
    .float 0.667000
    .float 0.669283
    .float 0.671559
    .float 0.673829
    .float 0.676093
    .float 0.678350
    .float 0.680601
    .float 0.682846
    .float 0.685084
    .float 0.687315
    .float 0.689541
    .float 0.691759
    .float 0.693971
    .float 0.696177
    .float 0.698376
    .float 0.700569
    .float 0.702755
    .float 0.704934
    .float 0.707107
    .float 0.709273
    .float 0.711432
    .float 0.713585
    .float 0.715731
    .float 0.717870
    .float 0.720003
    .float 0.722128
    .float 0.724247
    .float 0.726359
    .float 0.728464
    .float 0.730563
    .float 0.732654
    .float 0.734739
    .float 0.736817
    .float 0.738887
    .float 0.740951
    .float 0.743008
    .float 0.745058
    .float 0.747101
    .float 0.749136
    .float 0.751165
    .float 0.753187
    .float 0.755201
    .float 0.757209
    .float 0.759209
    .float 0.761202
    .float 0.763188
    .float 0.765167
    .float 0.767139
    .float 0.769103
    .float 0.771061
    .float 0.773010
    .float 0.774953
    .float 0.776888
    .float 0.778816
    .float 0.780737
    .float 0.782651
    .float 0.784557
    .float 0.786455
    .float 0.788346
    .float 0.790230
    .float 0.792107
    .float 0.793975
    .float 0.795837
    .float 0.797691
    .float 0.799537
    .float 0.801376
    .float 0.803208
    .float 0.805031
    .float 0.806848
    .float 0.808656
    .float 0.810457
    .float 0.812251
    .float 0.814036
    .float 0.815814
    .float 0.817585
    .float 0.819348
    .float 0.821102
    .float 0.822850
    .float 0.824589
    .float 0.826321
    .float 0.828045
    .float 0.829761
    .float 0.831470
    .float 0.833170
    .float 0.834863
    .float 0.836548
    .float 0.838225
    .float 0.839894
    .float 0.841555
    .float 0.843208
    .float 0.844854
    .float 0.846491
    .float 0.848120
    .float 0.849742
    .float 0.851355
    .float 0.852961
    .float 0.854558
    .float 0.856147
    .float 0.857729
    .float 0.859302
    .float 0.860867
    .float 0.862424
    .float 0.863973
    .float 0.865514
    .float 0.867046
    .float 0.868571
    .float 0.870087
    .float 0.871595
    .float 0.873095
    .float 0.874587
    .float 0.876070
    .float 0.877545
    .float 0.879012
    .float 0.880471
    .float 0.881921
    .float 0.883363
    .float 0.884797
    .float 0.886222
    .float 0.887640
    .float 0.889048
    .float 0.890449
    .float 0.891841
    .float 0.893224
    .float 0.894599
    .float 0.895966
    .float 0.897325
    .float 0.898674
    .float 0.900016
    .float 0.901349
    .float 0.902673
    .float 0.903989
    .float 0.905297
    .float 0.906596
    .float 0.907886
    .float 0.909168
    .float 0.910441
    .float 0.911706
    .float 0.912962
    .float 0.914210
    .float 0.915449
    .float 0.916679
    .float 0.917901
    .float 0.919114
    .float 0.920318
    .float 0.921514
    .float 0.922701
    .float 0.923880
    .float 0.925049
    .float 0.926210
    .float 0.927363
    .float 0.928506
    .float 0.929641
    .float 0.930767
    .float 0.931884
    .float 0.932993
    .float 0.934093
    .float 0.935184
    .float 0.936266
    .float 0.937339
    .float 0.938404
    .float 0.939459
    .float 0.940506
    .float 0.941544
    .float 0.942573
    .float 0.943594
    .float 0.944605
    .float 0.945607
    .float 0.946601
    .float 0.947586
    .float 0.948561
    .float 0.949528
    .float 0.950486
    .float 0.951435
    .float 0.952375
    .float 0.953306
    .float 0.954228
    .float 0.955141
    .float 0.956045
    .float 0.956940
    .float 0.957826
    .float 0.958703
    .float 0.959571
    .float 0.960431
    .float 0.961280
    .float 0.962121
    .float 0.962953
    .float 0.963776
    .float 0.964590
    .float 0.965394
    .float 0.966190
    .float 0.966977
    .float 0.967754
    .float 0.968522
    .float 0.969281
    .float 0.970031
    .float 0.970772
    .float 0.971504
    .float 0.972227
    .float 0.972940
    .float 0.973644
    .float 0.974339
    .float 0.975025
    .float 0.975702
    .float 0.976370
    .float 0.977028
    .float 0.977677
    .float 0.978317
    .float 0.978948
    .float 0.979570
    .float 0.980182
    .float 0.980785
    .float 0.981379
    .float 0.981964
    .float 0.982539
    .float 0.983105
    .float 0.983662
    .float 0.984210
    .float 0.984748
    .float 0.985278
    .float 0.985798
    .float 0.986308
    .float 0.986809
    .float 0.987301
    .float 0.987784
    .float 0.988258
    .float 0.988722
    .float 0.989177
    .float 0.989622
    .float 0.990058
    .float 0.990485
    .float 0.990903
    .float 0.991311
    .float 0.991710
    .float 0.992099
    .float 0.992480
    .float 0.992850
    .float 0.993212
    .float 0.993564
    .float 0.993907
    .float 0.994240
    .float 0.994565
    .float 0.994879
    .float 0.995185
    .float 0.995481
    .float 0.995767
    .float 0.996045
    .float 0.996313
    .float 0.996571
    .float 0.996820
    .float 0.997060
    .float 0.997290
    .float 0.997511
    .float 0.997723
    .float 0.997925
    .float 0.998118
    .float 0.998302
    .float 0.998476
    .float 0.998640
    .float 0.998795
    .float 0.998941
    .float 0.999078
    .float 0.999205
    .float 0.999322
    .float 0.999431
    .float 0.999529
    .float 0.999619
    .float 0.999699
    .float 0.999769
    .float 0.999831
    .float 0.999882
    .float 0.999925
    .float 0.999958
    .float 0.999981
    .float 0.999995
    .float 1.000000

/* Format strings. */
    .asciz "%s%sv %f %f %f\n"
    .asciz "%s%sp %f %f %f\n"
    .asciz "n %d %d %d %d\n"
    .byte 0
.size func_150A9B0C, . - func_150A9B0C

/* The unit's .data, 0x80088540-0x800885AC and padding to 0x800885B0. The
 * integrated link checks that this section is 0x70 bytes.
 * Seventeen words that start as 0 (their uses are described at the constants
 * and routines above), then the table of five handler records: routine
 * address and a second word, 1 in every record. */
.section .data
.balign 4
.globl D_80088540
D_80088540:
    .word 0
.globl D_80088544
D_80088544:
    .word 0
.globl D_80088548
D_80088548:
    .word 0
.globl D_8008854C
D_8008854C:
    .word 0
.globl D_80088550
D_80088550:
    .word 0
.globl D_80088554
D_80088554:
    .word 0
.globl D_80088558
D_80088558:
    .word 0
.globl D_8008855C
D_8008855C:
    .word 0
.globl D_80088560
D_80088560:
    .word 0
.globl D_80088564
D_80088564:
    .word 0
.globl D_80088568
D_80088568:
    .word 0
.globl D_8008856C
D_8008856C:
    .word 0
.globl D_80088570
D_80088570:
    .word 0
.globl D_80088574
D_80088574:
    .word 0
.globl D_80088578
D_80088578:
    .word 0
.globl D_8008857C
D_8008857C:
    .word 0
.globl D_80088580
D_80088580:
    .word 0
.globl D_80088584
D_80088584:
    .word func_15036CE8, 1
    .word func_15036F34, 1
    .word func_1503A60C, 1
    .word func_1503A678, 1
    .word func_1503A7F0, 1
.balign 16

/* The unit's .rodata, 0x8009F6D0-0x8009F6D4 and padding to 0x8009F6E0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F6D0
D_8009F6D0:
    .float 0.017453292                          /* pi/180, degrees to radians; func_150A9B0C loads it at 0x150A9B1C. */
.balign 16
