/* US game: waves over the vertices of an object. Maintained source, not
 * generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * ROM-relative 0xA6FA0:0xA7770, six routines:
 *
 *   func_150A6FA0  move heights, one amplitude per vertex
 *   func_150A70C0  move heights, one amplitude for all vertices
 *   func_150A71C8  move heights and set colours, one amplitude for all
 *   func_150A7360  move heights and set colours, one amplitude per vertex
 *   func_150A751C  move heights and set normals, one amplitude per vertex
 *   func_150A76F0  cosine of a byte angle, private to func_150A751C
 *
 * The first five follow o32 towards their only C caller, func_15177A94 in
 * src/done/game/game_1A48C0.c, which picks one from the flags of a
 * VertexEffect (include/game_objects.h), or none when flags & 7 is 2, 3 or 7.
 * Each makes one pass over an array of 16-byte vertices (Vtx). For every
 * vertex:
 *
 *   angle  = low byte of (vertex phase - wave phase / 16)
 *   height = amplitude * cos(angle), converted to an integer
 *            (but see below for amplitudes that are not above zero)
 *   output y = source y + height
 *
 * After the last vertex the wave phase is stepped once. x and z are not
 * written. The caller passes the object's base vertices as the source, or the
 * output array itself when an earlier effect uses the same object.
 *
 * Angles are bytes, 256 to a turn. The wave phase has 4096 to a turn.
 * D_8009A220 holds 65 floats, cos(n * 2 pi / 256) for n = 0 to 0x40; the
 * other three quarters come from it by symmetry:
 *
 *   0x00-0x40   table[angle]
 *   0x41-0x80  -table[0x80 - angle]
 *   0x81-0xC0  -table[angle - 0x80]
 *   0xC1-0xFF   table[0x100 - angle]
 *
 * The lookup is written out in the first four routines and is func_150A76F0
 * for the fifth.
 *
 * $a2 points at the member inverseRadiusSq of the VertexEffect, 4 bytes into
 * the structure, so the WAVE_ offsets below are 4 less than the structure's.
 *
 * Registers with the same use in the first five routines:
 *
 *   $a0  output vertex          $a1  end of the output vertices
 *   $t1  source vertex          $a2  wave parameters (see above)
 *   $t3  wave phase / 16        $t5  wave phase as read at entry
 *   $t4  angle                  $t6  height
 *   $s6  D_8009A220             $s7  0x80
 *   $t9  0x100                  $f8  cosine
 *
 * In func_150A751C $t4 and $f8 also hold the other angles, their cosines and
 * sines, and 64 * sin(angle) before its conversion.
 *
 * The loops test for the end only after writing a vertex, and only for
 * equality, so a count of 0 is not handled: the loop runs on past the array.
 *
 * func_150A7360 and func_150A751C step their vertex-phase and amplitude
 * pointers only for a vertex whose amplitude is above zero. After the first
 * vertex that fails the test they read the same amplitude again for each one that
 * follows, so all the remaining vertices are treated as flat.
 * func_150A6FA0 steps its pointers for every vertex. In all three the height
 * of a flat vertex is 0.
 *
 * Do not change: delay slots, some of which run on both sides of a branch;
 * the trapping add/addi/sub; the bare cvt.w.s, which round as the FP control
 * register says; the setup of values a routine never uses; the nops. The
 * first five routines release the frame first and then reload from below
 * $sp, as in the original.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Frame of the first five routines. */
.equ FRAME_SIZE,            0x20
.equ SAVED_S0,              0x00
.equ SAVED_S1,              0x04
.equ SAVED_S2,              0x08
.equ SAVED_S3,              0x0C
.equ SAVED_S4,              0x10
.equ SAVED_S5,              0x14
.equ SAVED_S6,              0x18
.equ SAVED_S7,              0x1C
.equ STACK_ARG5,            0x30            /* fifth argument, seen from inside the frame */
.equ STACK_ARG6,            0x34
.equ STACK_ARG7,            0x38

/* Wave parameters, from $a2. */
.equ WAVE_AMPLITUDE,        0x04            /* float */
.equ WAVE_PHASE,            0x10            /* unsigned halfword */
.equ WAVE_PHASE_SPEED,      0x12            /* signed byte, added to the phase once per call */
.equ PHASE_MASK,            0xFFF
.equ PHASE_TO_ANGLE_SHIFT,  4

/* Colour wave: a base and a swing for each channel (colour = base +/- swing),
 * unsigned bytes. The swing is called the range in include/game_objects.h. */
.equ RED_BASE,              0
.equ RED_SWING,             1
.equ GREEN_BASE,            2
.equ GREEN_SWING,           3
.equ BLUE_BASE,             4
.equ BLUE_SWING,            5

/* Vertex. */
.equ VTX_Y,                 0x02            /* signed halfword */
.equ VTX_RED_NX,            0x0C            /* red, or x of the normal */
.equ VTX_GREEN_NY,          0x0D            /* green, or y of the normal */
.equ VTX_BLUE_NZ,           0x0E            /* blue, or z of the normal */
.equ VTX_SIZE,              0x10
.equ VTX_SIZE_SHIFT,        4

/* Byte angles. */
.equ QUARTER_TURN,          0x40
.equ HALF_TURN,             0x80
.equ THREE_QUARTER_TURN,    0xC0
.equ FULL_TURN,             0x100
.equ ANGLE_MASK,            0xFF

.equ COSINE_FIXED_SHIFT,    10              /* cosine as an integer, 1024 = 1.0 */
.equ NORMAL_ONE,            127             /* length of a normal */

/* Float constants, by their bits. */
.equ FLOAT_1024,            0x44800000
.equ FLOAT_127,             0x42FE0000
.equ FLOAT_64,              0x42800000



.type func_150A6FA0, @function
/* func_150A6FA0: move heights, one amplitude per vertex.
 *   Called from C as func_150A6FA0(output, count, wave, phases, amplitudes,
 *   source) when flags & 7 is 4.
 *   Inputs:   $a0 = output vertices, $a1 = number of vertices,
 *             $a2 = wave parameters, $a3 = vertex phases (bytes),
 *             fifth argument = amplitudes (floats),
 *             sixth argument = source vertices.
 *   Outputs:  y of each output vertex; the wave phase, stepped.
 *             A vertex whose amplitude is not above zero gets the source y.
 *   Keeps:    $a2 and the saved registers. $s0 is stored but never changed,
 *             and is not reloaded.
 *   Clobbers: $at, $a0, $a1, $a3, $t0-$t6, $t8, $t9, $f4, $f6, $f8, $f10,
 *             $f16 and the FP condition.
 */
.globl func_150A6FA0
func_150A6FA0:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    lw         $t1, STACK_ARG6($sp)                 /* Source vertices. */
    lw         $t2, STACK_ARG5($sp)                 /* Amplitudes. */
    lui        $s6, %hi(D_8009A220)                 /* Quarter-wave cosine table. */
    addiu      $s6, $s6, %lo(D_8009A220)
    lhu        $t5, WAVE_PHASE($a2)
    sra        $t3, $t5, PHASE_TO_ANGLE_SHIFT       /* Wave phase as a byte angle. */
    sll        $a1, $a1, VTX_SIZE_SHIFT
    addu       $a1, $a1, $a0                        /* End of the output vertices. */
    mtc1       $zero, $f6                           /* 0.0f. */
    lui        $at, (FLOAT_1024 >> 16)
    mtc1       $at, $f16                            /* 1024.0f, not used in this routine. */
    addiu      $t9, $zero, FULL_TURN
    addiu      $s7, $zero, HALF_TURN
/* One pass writes the height of one vertex. */
.Lvheight_next:
    lbu        $t4, 0x0($a3)                        /* Vertex phase. */
    lwc1       $f4, 0x0($t2)                        /* Its amplitude. */
    sub        $t4, $t4, $t3
    c.lt.s     $f6, $f4
    bc1f       .Lvheight_flat                       /* Not above zero: no movement. */
     andi       $t4, $t4, ANGLE_MASK                /* Runs on both sides. */
/* $f8 = cosine of the angle, from the quarter-wave table. */
    slti       $at, $t4, QUARTER_TURN + 1
    bnez       $at, .Lvheight_first_quarter         /* 0x00-0x40. */
     slti       $at, $t4, HALF_TURN + 1
    bnez       $at, .Lvheight_second_quarter        /* 0x41-0x80. */
     slti       $at, $t4, THREE_QUARTER_TURN + 1
    bnez       $at, .Lvheight_third_quarter         /* 0x81-0xC0. */
     sub        $t6, $t9, $t4                       /* 0xC1-0xFF: table[0x100 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    j          func_150A7068
     lwc1       $f8, 0x0($t6)
.Lvheight_third_quarter:
    addi       $t6, $t4, -HALF_TURN                 /* -table[angle - 0x80]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A7068
     neg.s      $f8, $f8
.Lvheight_second_quarter:
    sub        $t6, $s7, $t4                        /* -table[0x80 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A7068
     neg.s      $f8, $f8
.Lvheight_first_quarter:
    sll        $t6, $t4, 2                          /* table[angle]. */
    add        $t6, $t6, $s6
    lw         $t6, 0x0($t6)
    mtc1       $t6, $f8
/* The four quarters meet here; entered only from inside func_150A6FA0. */
.globl func_150A7068
func_150A7068:
    mul.s      $f10, $f8, $f4                       /* Height = cosine * amplitude. */
    cvt.w.s    $f10, $f10
    mfc1       $t6, $f10
    j          func_150A7080
     nop
.Lvheight_flat:
    and        $t6, $t6, $zero                      /* Height 0. */
/* Both cases meet here; entered only from inside func_150A6FA0. */
.globl func_150A7080
func_150A7080:
    lh         $t8, VTX_Y($t1)                      /* Source y. */
    add        $t8, $t8, $t6
    sh         $t8, VTX_Y($a0)
    addiu      $t2, $t2, 0x4                        /* Next amplitude. */
    addiu      $a3, $a3, 0x1                        /* Next phase. */
    addiu      $a0, $a0, VTX_SIZE
    bne        $a1, $a0, .Lvheight_next
     addiu      $t1, $t1, VTX_SIZE
/* Step the wave phase for the next call. */
    lb         $t0, WAVE_PHASE_SPEED($a2)
    add        $t0, $t0, $t5                        /* $t5 still holds the phase read at entry. */
    andi       $t0, $t0, PHASE_MASK
    sh         $t0, WAVE_PHASE($a2)
    addiu      $sp, $sp, FRAME_SIZE
    lw         $s6, SAVED_S6-FRAME_SIZE($sp)
    jr         $ra
     lw         $s7, SAVED_S7-FRAME_SIZE($sp)
.size func_150A6FA0, . - func_150A6FA0

.type func_150A70C0, @function
/* func_150A70C0: move heights, one amplitude for all vertices.
 *   Called from C as func_150A70C0(output, count, wave, phases, source) when
 *   flags & 7 is 0.
 *   Inputs:   $a0 = output vertices, $a1 = number of vertices,
 *             $a2 = wave parameters, $a3 = vertex phases (bytes),
 *             fifth argument = source vertices.
 *             $t2 is stepped by 4 per vertex without being set or used; it
 *             holds the amplitude pointer in func_150A6FA0.
 *   Outputs:  y of each output vertex; the wave phase, stepped.
 *   Keeps:    $a2 and the saved registers. $s0 is stored but never changed,
 *             and is not reloaded.
 *   Clobbers: $at, $a0, $a1, $a3, $t0-$t6, $t8, $t9, $f6, $f8, $f10, $f16,
 *             $f19.
 */
.globl func_150A70C0
func_150A70C0:
    sw         $s0, SAVED_S0-FRAME_SIZE($sp)        /* Stored before the frame is allocated. */
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    lw         $t1, STACK_ARG5($sp)                 /* Source vertices. */
    lui        $s6, %hi(D_8009A220)                 /* Quarter-wave cosine table. */
    addiu      $s6, $s6, %lo(D_8009A220)
    lwc1       $f19, WAVE_AMPLITUDE($a2)            /* Amplitude of the wave. */
    lhu        $t5, WAVE_PHASE($a2)
    sra        $t3, $t5, PHASE_TO_ANGLE_SHIFT       /* Wave phase as a byte angle. */
    sll        $a1, $a1, VTX_SIZE_SHIFT
    addu       $a1, $a1, $a0                        /* End of the output vertices. */
    mtc1       $zero, $f6                           /* 0.0f, not used in this routine. */
    lui        $at, (FLOAT_1024 >> 16)
    mtc1       $at, $f16                            /* 1024.0f, not used in this routine. */
    addiu      $t9, $zero, FULL_TURN
    addiu      $s7, $zero, HALF_TURN
/* One pass writes the height of one vertex. */
.Lheight_next:
    lbu        $t4, 0x0($a3)                        /* Vertex phase. */
    sub        $t4, $t4, $t3
    andi       $t4, $t4, ANGLE_MASK
/* $f8 = cosine of the angle, from the quarter-wave table. */
    slti       $at, $t4, QUARTER_TURN + 1
    bnez       $at, .Lheight_first_quarter          /* 0x00-0x40. */
     slti       $at, $t4, HALF_TURN + 1
    bnez       $at, .Lheight_second_quarter         /* 0x41-0x80. */
     slti       $at, $t4, THREE_QUARTER_TURN + 1
    bnez       $at, .Lheight_third_quarter          /* 0x81-0xC0. */
     sub        $t6, $t9, $t4                       /* 0xC1-0xFF: table[0x100 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    j          func_150A717C
     lwc1       $f8, 0x0($t6)
.Lheight_third_quarter:
    addi       $t6, $t4, -HALF_TURN                 /* -table[angle - 0x80]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A717C
     neg.s      $f8, $f8
.Lheight_second_quarter:
    sub        $t6, $s7, $t4                        /* -table[0x80 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A717C
     neg.s      $f8, $f8
.Lheight_first_quarter:
    sll        $t6, $t4, 2                          /* table[angle]. */
    add        $t6, $t6, $s6
    lw         $t6, 0x0($t6)
    mtc1       $t6, $f8
/* The four quarters meet here; entered only from inside func_150A70C0. */
.globl func_150A717C
func_150A717C:
    mul.s      $f10, $f8, $f19                      /* Height = cosine * amplitude. */
    cvt.w.s    $f10, $f10
    mfc1       $t6, $f10
    addiu      $t2, $t2, 0x4                        /* No effect here; see the header. */
    addiu      $a3, $a3, 0x1                        /* Next phase. */
    lh         $t8, VTX_Y($t1)                      /* Source y. */
    add        $t8, $t8, $t6
    sh         $t8, VTX_Y($a0)
    addiu      $a0, $a0, VTX_SIZE
    bne        $a1, $a0, .Lheight_next
     addiu      $t1, $t1, VTX_SIZE
/* Step the wave phase for the next call. */
    lb         $t0, WAVE_PHASE_SPEED($a2)
    add        $t0, $t0, $t5                        /* $t5 still holds the phase read at entry. */
    andi       $t0, $t0, PHASE_MASK
    sh         $t0, WAVE_PHASE($a2)
    addiu      $sp, $sp, FRAME_SIZE
    lw         $s6, SAVED_S6-FRAME_SIZE($sp)
    jr         $ra
     lw         $s7, SAVED_S7-FRAME_SIZE($sp)
.size func_150A70C0, . - func_150A70C0

.type func_150A71C8, @function
/* func_150A71C8: move heights and set colours, one amplitude for all vertices.
 *   Called from C as func_150A71C8(output, count, wave, colours, phases,
 *   source) when flags & 7 is 1.
 *   Inputs:   $a0 = output vertices, $a1 = number of vertices,
 *             $a2 = wave parameters, $a3 = six bytes, base and swing of red,
 *             green and blue,
 *             fifth argument = vertex phases (bytes),
 *             sixth argument = source vertices.
 *             $t2 is stepped by 4 per vertex without being set or used.
 *   Outputs:  y and the three colour bytes of each output vertex; the wave
 *             phase, stepped. A colour is base + swing * cos(angle), stored
 *             as its low byte with no clamping. The fourth byte (alpha) is
 *             not written.
 *   Keeps:    $a2, $a3 and the saved registers.
 *   Clobbers: $at, $a0, $a1, $t0-$t9, $f6, $f8, $f10, $f16, $f18, $f19,
 *             HI and LO.
 */
.globl func_150A71C8
func_150A71C8:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S1($sp)
    sw         $s2, SAVED_S2($sp)
    sw         $s3, SAVED_S3($sp)
    sw         $s4, SAVED_S4($sp)
    sw         $s5, SAVED_S5($sp)
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    lbu        $s0, RED_BASE($a3)
    lbu        $s1, RED_SWING($a3)
    lbu        $s2, GREEN_BASE($a3)
    lbu        $s3, GREEN_SWING($a3)
    lbu        $s4, BLUE_BASE($a3)
    lbu        $s5, BLUE_SWING($a3)
    lw         $t1, STACK_ARG6($sp)                 /* Source vertices. */
    lui        $s6, %hi(D_8009A220)                 /* Quarter-wave cosine table. */
    addiu      $s6, $s6, %lo(D_8009A220)
    lwc1       $f19, WAVE_AMPLITUDE($a2)            /* Amplitude of the wave. */
    lw         $t0, STACK_ARG5($sp)                 /* Vertex phases. */
    lhu        $t5, WAVE_PHASE($a2)
    sra        $t3, $t5, PHASE_TO_ANGLE_SHIFT       /* Wave phase as a byte angle. */
    sll        $a1, $a1, VTX_SIZE_SHIFT
    addu       $a1, $a1, $a0                        /* End of the output vertices. */
    mtc1       $zero, $f6                           /* 0.0f, not used in this routine. */
    lui        $at, (FLOAT_1024 >> 16)
    mtc1       $at, $f16                            /* 1024.0f. */
    addiu      $t9, $zero, FULL_TURN
    addiu      $s7, $zero, HALF_TURN
/* One pass writes the height and colour of one vertex. */
.Lcolour_next:
    lbu        $t4, 0x0($t0)                        /* Vertex phase. */
    sub        $t4, $t4, $t3
    andi       $t4, $t4, ANGLE_MASK
/* $f8 = cosine of the angle, from the quarter-wave table. */
    slti       $at, $t4, QUARTER_TURN + 1
    bnez       $at, .Lcolour_first_quarter          /* 0x00-0x40. */
     slti       $at, $t4, HALF_TURN + 1
    bnez       $at, .Lcolour_second_quarter         /* 0x41-0x80. */
     slti       $at, $t4, THREE_QUARTER_TURN + 1
    bnez       $at, .Lcolour_third_quarter          /* 0x81-0xC0. */
     sub        $t6, $t9, $t4                       /* 0xC1-0xFF: table[0x100 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    j          func_150A72B4
     lwc1       $f8, 0x0($t6)
.Lcolour_third_quarter:
    addi       $t6, $t4, -HALF_TURN                 /* -table[angle - 0x80]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A72B4
     neg.s      $f8, $f8
.Lcolour_second_quarter:
    sub        $t6, $s7, $t4                        /* -table[0x80 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A72B4
     neg.s      $f8, $f8
.Lcolour_first_quarter:
    sll        $t6, $t4, 2                          /* table[angle]. */
    add        $t6, $t6, $s6
    lw         $t6, 0x0($t6)
    mtc1       $t6, $f8
/* The four quarters meet here; entered only from inside func_150A71C8. */
.globl func_150A72B4
func_150A72B4:
    mul.s      $f10, $f8, $f19                      /* Height = cosine * amplitude. */
    cvt.w.s    $f10, $f10
    mul.s      $f18, $f8, $f16                      /* Cosine * 1024, for the colours. */
    mfc1       $t6, $f10
    cvt.w.s    $f18, $f18
    addiu      $t2, $t2, 0x4                        /* No effect here; see the header. */
    mfc1       $t7, $f18
    addiu      $t0, $t0, 0x1                        /* Next phase. */
    mult       $t7, $s1                             /* Red = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s0
    sb         $t8, VTX_RED_NX($a0)
    mult       $t7, $s3                             /* Green = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s2
    sb         $t8, VTX_GREEN_NY($a0)
    mult       $t7, $s5                             /* Blue = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s4
    sb         $t8, VTX_BLUE_NZ($a0)
    lh         $t8, VTX_Y($t1)                      /* Source y. */
    add        $t8, $t8, $t6
    sh         $t8, VTX_Y($a0)
    addiu      $a0, $a0, VTX_SIZE
    bne        $a1, $a0, .Lcolour_next
     addiu      $t1, $t1, VTX_SIZE
/* Step the wave phase for the next call. */
    lb         $t0, WAVE_PHASE_SPEED($a2)
    add        $t0, $t0, $t5                        /* $t5 still holds the phase read at entry. */
    andi       $t0, $t0, PHASE_MASK
    sh         $t0, WAVE_PHASE($a2)
    addiu      $sp, $sp, FRAME_SIZE
    lw         $s0, SAVED_S0-FRAME_SIZE($sp)
    lw         $s1, SAVED_S1-FRAME_SIZE($sp)
    lw         $s2, SAVED_S2-FRAME_SIZE($sp)
    lw         $s3, SAVED_S3-FRAME_SIZE($sp)
    lw         $s4, SAVED_S4-FRAME_SIZE($sp)
    lw         $s5, SAVED_S5-FRAME_SIZE($sp)
    lw         $s6, SAVED_S6-FRAME_SIZE($sp)
    jr         $ra
     lw         $s7, SAVED_S7-FRAME_SIZE($sp)
.size func_150A71C8, . - func_150A71C8

.type func_150A7360, @function
/* func_150A7360: move heights and set colours, one amplitude per vertex.
 *   Called from C as func_150A7360(output, count, wave, colours, phases,
 *   amplitudes, source) when flags & 7 is 5.
 *   Inputs:   $a0 = output vertices, $a1 = number of vertices,
 *             $a2 = wave parameters, $a3 = six bytes, base and swing of red,
 *             green and blue,
 *             fifth argument = vertex phases (bytes),
 *             sixth argument = amplitudes (floats),
 *             seventh argument = source vertices.
 *   Outputs:  y and the three colour bytes of each output vertex; the wave
 *             phase, stepped. Colours are made as in func_150A71C8; the
 *             amplitude does not scale them.
 *             A vertex whose amplitude is not above zero gets the source y
 *             and the three base colours, and so do all the vertices after
 *             it: the vertex-phase and amplitude pointers are not stepped there.
 *   Keeps:    $a2 and the saved registers.
 *   Clobbers: $at, $a0, $a1, $a3, $t0-$t9, $f4, $f6, $f8, $f10, $f16, $f18,
 *             HI, LO and the FP condition.
 */
.globl func_150A7360
func_150A7360:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S1($sp)
    sw         $s2, SAVED_S2($sp)
    sw         $s3, SAVED_S3($sp)
    sw         $s4, SAVED_S4($sp)
    sw         $s5, SAVED_S5($sp)
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    lbu        $s0, RED_BASE($a3)
    lbu        $s1, RED_SWING($a3)
    lbu        $s2, GREEN_BASE($a3)
    lbu        $s3, GREEN_SWING($a3)
    lbu        $s4, BLUE_BASE($a3)
    lbu        $s5, BLUE_SWING($a3)
    lw         $a3, STACK_ARG5($sp)                 /* Not used again; $t0 is the phase pointer. */
    lw         $t1, STACK_ARG7($sp)                 /* Source vertices. */
    lw         $t2, STACK_ARG6($sp)                 /* Amplitudes. */
    lui        $s6, %hi(D_8009A220)                 /* Quarter-wave cosine table. */
    addiu      $s6, $s6, %lo(D_8009A220)
    lw         $t0, STACK_ARG5($sp)                 /* Vertex phases. */
    lhu        $t5, WAVE_PHASE($a2)
    sra        $t3, $t5, PHASE_TO_ANGLE_SHIFT       /* Wave phase as a byte angle. */
    sll        $a1, $a1, VTX_SIZE_SHIFT
    addu       $a1, $a1, $a0                        /* End of the output vertices. */
    mtc1       $zero, $f6                           /* 0.0f. */
    lui        $at, (FLOAT_1024 >> 16)
    mtc1       $at, $f16                            /* 1024.0f. */
    addiu      $t9, $zero, FULL_TURN
    addiu      $s7, $zero, HALF_TURN
/* One pass writes the height and colour of one vertex. */
.Lvcolour_next:
    lbu        $t4, 0x0($t0)                        /* Vertex phase. */
    lwc1       $f4, 0x0($t2)                        /* Its amplitude. */
    sub        $t4, $t4, $t3
    c.lt.s     $f6, $f4
    bc1f       .Lvcolour_flat                       /* Not above zero: no movement. */
     andi       $t4, $t4, ANGLE_MASK                /* Runs on both sides. */
/* $f8 = cosine of the angle, from the quarter-wave table. */
    slti       $at, $t4, QUARTER_TURN + 1
    bnez       $at, .Lvcolour_first_quarter         /* 0x00-0x40. */
     slti       $at, $t4, HALF_TURN + 1
    bnez       $at, .Lvcolour_second_quarter        /* 0x41-0x80. */
     slti       $at, $t4, THREE_QUARTER_TURN + 1
    bnez       $at, .Lvcolour_third_quarter         /* 0x81-0xC0. */
     sub        $t6, $t9, $t4                       /* 0xC1-0xFF: table[0x100 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    j          func_150A745C
     lwc1       $f8, 0x0($t6)
.Lvcolour_third_quarter:
    addi       $t6, $t4, -HALF_TURN                 /* -table[angle - 0x80]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A745C
     neg.s      $f8, $f8
.Lvcolour_second_quarter:
    sub        $t6, $s7, $t4                        /* -table[0x80 - angle]. */
    sll        $t6, $t6, 2
    add        $t6, $t6, $s6
    lwc1       $f8, 0x0($t6)
    j          func_150A745C
     neg.s      $f8, $f8
.Lvcolour_first_quarter:
    sll        $t6, $t4, 2                          /* table[angle]. */
    add        $t6, $t6, $s6
    lw         $t6, 0x0($t6)
    mtc1       $t6, $f8
/* The four quarters meet here; entered only from inside func_150A7360. */
.globl func_150A745C
func_150A745C:
    mul.s      $f10, $f8, $f4                       /* Height = cosine * amplitude. */
    cvt.w.s    $f10, $f10
    mul.s      $f18, $f8, $f16                      /* Cosine * 1024, for the colours. */
    mfc1       $t6, $f10
    cvt.w.s    $f18, $f18
    addiu      $t2, $t2, 0x4                        /* Next amplitude: stepped on this path only. */
    mfc1       $t7, $f18
    addiu      $t0, $t0, 0x1                        /* Next phase: stepped on this path only. */
    mult       $t7, $s1                             /* Red = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s0
    sb         $t8, VTX_RED_NX($a0)
    mult       $t7, $s3                             /* Green = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s2
    sb         $t8, VTX_GREEN_NY($a0)
    mult       $t7, $s5                             /* Blue = base + swing * cosine. */
    mflo       $t8
    sra        $t8, $t8, COSINE_FIXED_SHIFT
    add        $t8, $t8, $s4
    j          func_150A74CC
     sb         $t8, VTX_BLUE_NZ($a0)
/* No wave: base colours and height 0. $t0 and $t2 stay where they are. */
.Lvcolour_flat:
    sb         $s0, VTX_RED_NX($a0)
    and        $t6, $t6, $zero                      /* Height 0. */
    sb         $s2, VTX_GREEN_NY($a0)
    sb         $s4, VTX_BLUE_NZ($a0)
/* Both cases meet here; entered only from inside func_150A7360. */
.globl func_150A74CC
func_150A74CC:
    lh         $t8, VTX_Y($t1)                      /* Source y. */
    add        $t8, $t8, $t6
    sh         $t8, VTX_Y($a0)
    addiu      $a0, $a0, VTX_SIZE
    bne        $a1, $a0, .Lvcolour_next
     addiu      $t1, $t1, VTX_SIZE
/* Step the wave phase for the next call. */
    lb         $t0, WAVE_PHASE_SPEED($a2)
    add        $t0, $t0, $t5                        /* $t5 still holds the phase read at entry. */
    andi       $t0, $t0, PHASE_MASK
    sh         $t0, WAVE_PHASE($a2)
    addiu      $sp, $sp, FRAME_SIZE
    lw         $s0, SAVED_S0-FRAME_SIZE($sp)
    lw         $s1, SAVED_S1-FRAME_SIZE($sp)
    lw         $s2, SAVED_S2-FRAME_SIZE($sp)
    lw         $s3, SAVED_S3-FRAME_SIZE($sp)
    lw         $s4, SAVED_S4-FRAME_SIZE($sp)
    lw         $s5, SAVED_S5-FRAME_SIZE($sp)
    lw         $s6, SAVED_S6-FRAME_SIZE($sp)
    jr         $ra
     lw         $s7, SAVED_S7-FRAME_SIZE($sp)
.size func_150A7360, . - func_150A7360

.type func_150A751C, @function
/* func_150A751C: move heights and set normals, one amplitude per vertex.
 *   Called from C as func_150A751C(output, count, wave, directions, phases,
 *   amplitudes, source) when flags & 7 is 6.
 *   Inputs:   $a0 = output vertices, $a1 = number of vertices,
 *             $a2 = wave parameters, $a3 = vertex directions (byte angles),
 *             fifth argument = vertex phases (bytes),
 *             sixth argument = amplitudes (floats),
 *             seventh argument = source vertices.
 *   Outputs:  y and the three normal bytes of each output vertex; the wave
 *             phase, stepped. With
 *               tilt = 64 * sin(angle), converted to an integer byte angle,
 *             the normal is
 *               x = 127 * sin(tilt) * sin(direction)
 *               y = 127 * cos(tilt)
 *               z = 127 * sin(tilt) * cos(direction)
 *             each converted to an integer and stored as a signed byte.
 *             The amplitude does not enter the tilt.
 *             A vertex whose amplitude is not above zero gets the source y
 *             and the normal (0, 127, 0), and so do all the vertices after
 *             it: the vertex-phase and amplitude pointers are not stepped there.
 *   Keeps:    $a2 and the saved registers.
 *   Clobbers: $at, $v0, $v1, $a0, $a1, $a3, $t0-$t9, $f0, $f1, $f3-$f10,
 *             $f16, $f18 and the FP condition.
 *
 *   Every cosine comes from func_150A76F0, entered by j with the address to
 *   come back to in $v0. A sine is the cosine of the angle less a quarter
 *   turn. $f1, $f3, $f5, $f7 and $f9 each hold a single of their own.
 */
.globl func_150A751C
func_150A751C:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S1($sp)
    sw         $s2, SAVED_S2($sp)
    sw         $s3, SAVED_S3($sp)
    sw         $s4, SAVED_S4($sp)
    sw         $s5, SAVED_S5($sp)
    sw         $s6, SAVED_S6($sp)
    sw         $s7, SAVED_S7($sp)
    addiu      $s0, $zero, NORMAL_ONE               /* y of an upright normal. */
    or         $s4, $a3, $zero                      /* Vertex directions. */
    lw         $a3, STACK_ARG5($sp)                 /* Not used again; $t0 is the phase pointer. */
    lw         $t1, STACK_ARG7($sp)                 /* Source vertices. */
    lw         $t2, STACK_ARG6($sp)                 /* Amplitudes. */
    lui        $s6, %hi(D_8009A220)                 /* Quarter-wave cosine table. */
    addiu      $s6, $s6, %lo(D_8009A220)
    lw         $t0, STACK_ARG5($sp)                 /* Vertex phases. */
    lhu        $t5, WAVE_PHASE($a2)
    sra        $t3, $t5, PHASE_TO_ANGLE_SHIFT       /* Wave phase as a byte angle. */
    sll        $a1, $a1, VTX_SIZE_SHIFT
    addu       $a1, $a1, $a0                        /* End of the output vertices. */
    mtc1       $zero, $f6                           /* 0.0f. */
    lui        $at, (FLOAT_1024 >> 16)
    mtc1       $at, $f16                            /* 1024.0f. */
    addiu      $t9, $zero, FULL_TURN
    addiu      $s7, $zero, HALF_TURN
    lui        $at, (FLOAT_127 >> 16)
    mtc1       $at, $f0                             /* 127.0f. */
    lui        $at, (FLOAT_64 >> 16)
    mtc1       $at, $f1                             /* 64.0f. */
    addiu      $s5, $zero, -QUARTER_TURN            /* Added to an angle to turn cosine into sine. */
/* One pass writes the height and normal of one vertex. */
.Lnormal_next:
    lbu        $t4, 0x0($t0)                        /* Vertex phase. */
    lwc1       $f4, 0x0($t2)                        /* Its amplitude. */
    sub        $t4, $t4, $t3
    c.lt.s     $f6, $f4
    bc1f       .Lnormal_flat                        /* Not above zero: no movement. */
     lui        $v0, %hi(D_150A75BC)                /* Runs on both sides; no use on the flat one. */
    addiu      $v0, $v0, %lo(D_150A75BC)
    j          func_150A76F0                        /* $f8 = cos(angle). */
     nop
/* Back from func_150A76F0 with cos(angle). */
.globl D_150A75BC
D_150A75BC:
    mul.s      $f10, $f8, $f4                       /* Height = cosine * amplitude. */
    cvt.w.s    $f10, $f10
    mul.s      $f18, $f8, $f16                      /* Cosine * 1024; the result in $t7 is not used. */
    mfc1       $t6, $f10
    cvt.w.s    $f18, $f18
    addiu      $t2, $t2, 0x4                        /* Next amplitude: stepped on this path only. */
    mfc1       $t7, $f18
    addiu      $t0, $t0, 0x1                        /* Next phase: stepped on this path only. */
    add        $t4, $t4, $s5
    lui        $v0, %hi(D_150A75F0)
    addiu      $v0, $v0, %lo(D_150A75F0)
    j          func_150A76F0                        /* $f8 = sin(angle). */
     nop
/* Back from func_150A76F0 with sin(angle). */
.globl D_150A75F0
D_150A75F0:
    mul.s      $f8, $f8, $f1                        /* 64 * sin(angle) ... */
    cvt.w.s    $f8, $f8
    mfc1       $t4, $f8                             /* ... is the tilt, up to a quarter turn each way. */
    lui        $v0, %hi(D_150A760C)
    addiu      $v0, $v0, %lo(D_150A760C)
    j          func_150A76F0                        /* $f8 = cos(tilt). */
     nop
/* Back from func_150A76F0 with cos(tilt). */
.globl D_150A760C
D_150A760C:
    mul.s      $f7, $f8, $f0                        /* Normal y = 127 * cos(tilt). */
    add        $t4, $t4, $s5
    lui        $v0, %hi(D_150A7624)
    addiu      $v0, $v0, %lo(D_150A7624)
    j          func_150A76F0                        /* $f8 = sin(tilt). */
     nop
/* Back from func_150A76F0 with sin(tilt). */
.globl D_150A7624
D_150A7624:
    mul.s      $f9, $f8, $f0                        /* 127 * sin(tilt). */
    lbu        $t4, 0x0($s4)                        /* Direction of this vertex. */
    lui        $v0, %hi(D_150A763C)
    addiu      $v0, $v0, %lo(D_150A763C)
    j          func_150A76F0                        /* $f8 = cos(direction). */
     nop
/* Back from func_150A76F0 with cos(direction). */
.globl D_150A763C
D_150A763C:
    mov.s      $f3, $f8                             /* Kept over the last lookup. */
    add        $t4, $t4, $s5
    lui        $v0, %hi(D_150A7654)
    addiu      $v0, $v0, %lo(D_150A7654)
    j          func_150A76F0                        /* $f8 = sin(direction). */
     nop
/* Back from func_150A76F0 with sin(direction). */
.globl D_150A7654
D_150A7654:
    mul.s      $f5, $f9, $f8                        /* Normal x = 127 * sin(tilt) * sin(direction). */
    nop                                             /* Between the two multiplies, as in the original. */
    mul.s      $f9, $f9, $f3                        /* Normal z = 127 * sin(tilt) * cos(direction). */
    cvt.w.s    $f5, $f5
    mfc1       $s1, $f5
    cvt.w.s    $f7, $f7
    mfc1       $s2, $f7
    cvt.w.s    $f9, $f9
    mfc1       $s3, $f9
    sb         $s1, VTX_RED_NX($a0)
    sb         $s2, VTX_GREEN_NY($a0)
    sb         $s3, VTX_BLUE_NZ($a0)
    j          func_150A769C
     nop
/* No wave: upright normal and height 0. $t0 and $t2 stay where they are. */
.Lnormal_flat:
    sb         $zero, VTX_RED_NX($a0)
    and        $t6, $t6, $zero                      /* Height 0. */
    sb         $s0, VTX_GREEN_NY($a0)
    sb         $zero, VTX_BLUE_NZ($a0)
/* Both cases meet here; entered only from inside func_150A751C. */
.globl func_150A769C
func_150A769C:
    lh         $t8, VTX_Y($t1)                      /* Source y. */
    add        $t8, $t8, $t6
    sh         $t8, VTX_Y($a0)
    addiu      $a0, $a0, VTX_SIZE
    addiu      $s4, $s4, 0x1                        /* Next direction: stepped for every vertex. */
    bne        $a1, $a0, .Lnormal_next
     addiu      $t1, $t1, VTX_SIZE
/* Step the wave phase for the next call. */
    lb         $t0, WAVE_PHASE_SPEED($a2)
    add        $t0, $t0, $t5                        /* $t5 still holds the phase read at entry. */
    andi       $t0, $t0, PHASE_MASK
    sh         $t0, WAVE_PHASE($a2)
    addiu      $sp, $sp, FRAME_SIZE
    lw         $s0, SAVED_S0-FRAME_SIZE($sp)
    lw         $s1, SAVED_S1-FRAME_SIZE($sp)
    lw         $s2, SAVED_S2-FRAME_SIZE($sp)
    lw         $s3, SAVED_S3-FRAME_SIZE($sp)
    lw         $s4, SAVED_S4-FRAME_SIZE($sp)
    lw         $s5, SAVED_S5-FRAME_SIZE($sp)
    lw         $s6, SAVED_S6-FRAME_SIZE($sp)
    jr         $ra
     lw         $s7, SAVED_S7-FRAME_SIZE($sp)
.size func_150A751C, . - func_150A751C

.type func_150A76F0, @function
/* func_150A76F0: cosine of a byte angle.
 *   Entered only by j from func_150A751C, six times. Does not follow o32.
 *   Inputs:   $t4 = angle (only the low byte counts), $v0 = where to go back,
 *             $s6 = D_8009A220, $s7 = 0x80, $t9 = 0x100.
 *   Outputs:  $f8 = cosine; $t4 = the angle cut to its low byte.
 *   Keeps:    everything else but $at and $v1.
 *   Returns by jr $v0; $ra and the stack are not touched.
 */
.globl func_150A76F0
func_150A76F0:
    andi       $t4, $t4, ANGLE_MASK
    slti       $at, $t4, QUARTER_TURN + 1
    bnez       $at, .Lcosine_first_quarter          /* 0x00-0x40. */
     slti       $at, $t4, HALF_TURN + 1
    bnez       $at, .Lcosine_second_quarter         /* 0x41-0x80. */
     slti       $at, $t4, THREE_QUARTER_TURN + 1
    bnez       $at, .Lcosine_third_quarter          /* 0x81-0xC0. */
     sub        $v1, $t9, $t4                       /* 0xC1-0xFF: table[0x100 - angle]. */
    sll        $v1, $v1, 2
    add        $v1, $v1, $s6
    jr         $v0
     lwc1       $f8, 0x0($v1)
.Lcosine_third_quarter:
    addi       $v1, $t4, -HALF_TURN                 /* -table[angle - 0x80]. */
    sll        $v1, $v1, 2
    add        $v1, $v1, $s6
    lwc1       $f8, 0x0($v1)
    jr         $v0
     neg.s      $f8, $f8
.Lcosine_second_quarter:
    sub        $v1, $s7, $t4                        /* -table[0x80 - angle]. */
    sll        $v1, $v1, 2
    add        $v1, $v1, $s6
    lwc1       $f8, 0x0($v1)
    jr         $v0
     neg.s      $f8, $f8
.Lcosine_first_quarter:
    sll        $v1, $t4, 2                          /* table[angle]. */
    add        $v1, $v1, $s6
    lw         $v1, 0x0($v1)
    jr         $v0
     mtc1       $v1, $f8
.size func_150A76F0, . - func_150A76F0

/* Original alignment to 16 bytes. */
    nop
    nop
    nop
