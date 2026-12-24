/* US game: display-list filters that drop triangles outside the view.
 * Maintained source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/boundaries/original_asm_audit.md
 *
 * One family, ROM-relative 0xA50C0:0xA5B90, five routines:
 *
 *   func_150A50C0  copy a display list, testing its one-triangle commands
 *                  against the view: set-up, then jumps into the next routine
 *   func_150A515C  the copy loop, its vertex test and the common return
 *   func_150A5378  walk the spatial tree, mark the triangles of the nodes in
 *                  view, then jump into the next routine
 *   func_150A5708  copy a display list, leaving out triangle commands with no
 *                  marked triangle and state set again to the same value
 *   func_150A5AB8  test one point against the view; private helper
 *
 * func_150A50C0 / func_150A515C and func_150A5378 / func_150A5708 are two
 * routines in two parts each: the first part allocates the frame and the
 * second part releases it and returns to the caller of the first.
 *
 * Both filters are called from C with the same arguments (see
 * src/done/game/game_138B40.c and game_13F9D0.c):
 *   $a0        display list to read
 *   $a1        where to write the filtered list
 *   $a2        4x4 matrix of floats, row vectors: x' = x*m[0][0] + y*m[1][0]
 *              + z*m[2][0] + m[3][0]. The fourth column is not read
 *   $a3        not used (the callers pass 0)
 *   0x10($sp)  not used (the callers pass 0)
 *   0x14($sp)  func_150A50C0: number added to each vertex address;
 *              func_150A5378: one-bit mask of the view being drawn
 *   $v0        returned: next free command after the filtered list. The end
 *              command of the input is not copied
 *
 * In the transformed space points in front of the viewer have z' < 0. The two
 * plane tests differ:
 *   func_150A515C  inside the side planes when |x'| * D_800D35E0 < |z'|
 *   func_150A5AB8  inside the side planes when z' <= -D_800D35E0 * |x'|, and
 *                  inside the top and bottom planes when
 *                  z' <= -D_800D35E4 * |y'|
 *
 * Commands are told apart by their first byte, read signed. The names below
 * are those of the F3DEX2 command set (0xEF is its RDPSETOTHERMODE, not
 * SETOTHERMODE_L or _H); 0x10-0x1F is this game's own command holding four
 * triangles.
 *
 * Tree node (SpatialNode in include/types.h), halfwords; offsets are in bytes
 * from the node itself:
 *   +0x0  lower y bound; its low bits are one flag per view, set = do not draw
 *   +0x2  upper y bound; its low bits are one flag per view, set = in view.
 *         func_150A5378 writes this flag
 *   +0x4  offset of the next node once this subtree is done, 0 = none left
 *   +0x6  half the side of the square around x, z
 *   +0x8  x
 *   +0xA  z
 *   +0xC  offset of the first child, 0 = leaf
 *   +0xE  leaf only: list of triangle numbers, ended by a zero byte. A byte
 *         below 0x80 is added to the previous number; otherwise its low seven
 *         bits and the next byte are the number itself
 *
 * Globals (names kept from the reference; meanings read from this code and
 * from the matched C that writes them):
 *   D_800D35E0, D_800D35E4  side and top/bottom plane factors, see above
 *   D_800D35E8  one 4-byte record for each loaded vertex:
 *               +0 x' is negative, +1 inside the side planes, +2 in front of
 *               the viewer, +3 not written
 *   D_800D3668  start of the triangle marks, one byte each, 1 = draw; the
 *               marks are in the order of the triangles in the list
 *   D_800D366C  end of the triangle marks
 *   D_800D3670  100 minus the far distance: a point at or below it is too far
 *   D_800DBE48  root of the spatial tree
 *
 * The code relies on 64-bit registers and on 32 separate 64-bit
 * floating-point registers: whole commands are held in odd ones too. Keep
 * every delay slot unchanged; several of them are also branch targets.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* First byte of a command, sign-extended. */
.equ CMD_VTX,               0x01            /* load vertices */
.equ CMD_TRI1,              0x05            /* one triangle */
.equ CMD_TRI2,              0x06            /* two triangles */
.equ CMD_TRI4_HIGH,         0x1             /* high four bits of the four-triangle command */
.equ CMD_TEXTURE,           -0x29           /* 0xD7 */
.equ CMD_ENDDL,             -0x21           /* 0xDF */
.equ CMD_LOADSYNC,          -0x1A           /* 0xE6 */
.equ CMD_PIPESYNC,          -0x19           /* 0xE7 */
.equ CMD_RDPSETOTHERMODE,   -0x11          /* 0xEF */
.equ CMD_LOADTLUT,          -0x10           /* 0xF0 */
.equ CMD_SETTILESIZE,       -0xE            /* 0xF2 */
.equ CMD_LOADBLOCK,         -0xD            /* 0xF3 */
.equ CMD_SETTILE,           -0xB            /* 0xF5 */
.equ CMD_SETCOMBINE,        -0x4            /* 0xFC */
.equ CMD_SETTIMG,           -0x3            /* 0xFD */

/* Frame of func_150A50C0, released by func_150A515C. */
.equ F1_SIZE,               0x40
.equ F1_FREGS,              0x00            /* $f20-$f30, even registers */
.equ F1_SREGS,              0x18            /* $s0-$s7 */
.equ F1_RA,                 0x38
.equ F1_GP,                 0x3C
.equ F1_ARG_VTX_OFFSET,     0x54            /* the caller's 0x14($sp) */

/* Frame of func_150A5378, released by func_150A5708. */
.equ F2_SIZE,               0x160
.equ F2_SREGS,              0x00            /* $s0-$s7 */
.equ F2_FP,                 0x20
.equ F2_GP,                 0x24
.equ F2_FREGS,              0x28            /* $f20-$f31 */
.equ F2_TILE_NEW,           0x58            /* 8 commands: SETTILE waiting, by tile */
.equ F2_TILE_LAST,          0x98            /* 8 commands: SETTILE last written */
.equ F2_SIZE_NEW,           0xD8            /* 8 commands: SETTILESIZE waiting */
.equ F2_SIZE_LAST,          0x118           /* 8 commands: SETTILESIZE last written */
.equ F2_RA,                 0x158
.equ F2_ARG_VIEW,           0x174           /* the caller's 0x14($sp) */

/* D_800D35E8 vertex record. */
.equ VREC_X_NEGATIVE,       0x0
.equ VREC_INSIDE_X,         0x1
.equ VREC_IN_FRONT,         0x2
.equ VREC_SIZE,             0x4
.equ VTX_SIZE,              0x10

/* Tree node. */
.equ NODE_Y0,               0x0
.equ NODE_Y1,               0x2
.equ NODE_NEXT,             0x4
.equ NODE_HALF_SIDE,        0x6
.equ NODE_X,                0x8
.equ NODE_Z,                0xA
.equ NODE_CHILD,            0xC
.equ NODE_TRIANGLES,        0xE

.equ TEST_EVERY_NODE,       0x4             /* $a3 in func_150A5378; only compared with INSIDE_SUBTREE */
.equ INSIDE_SUBTREE,        0x1

/* Result bits of func_150A5AB8. */
.equ OUT_Y_NEGATIVE,        0x1
.equ OUT_X_POSITIVE,        0x2
.equ OUT_Y_POSITIVE,        0x4
.equ OUT_X_NEGATIVE,        0x8
.equ OUT_FAR,               0x10
.equ OUT_BEHIND,            0x20

/* $t4 in func_150A5708: what is waiting to be written. LOADTLUT and SETTIMG have no bit. */
.equ WAIT_VTX,              0x1
.equ WAIT_LOADBLOCK,        0x2
.equ WAIT_OTHERMODE,        0x20
.equ WAIT_COMBINE,          0x40
.equ WAIT_TEXTURE,          0x80
.equ WAIT_TILE,             0x200




/* func_150A50C0: copy a display list, leaving out one-triangle commands
 * whose triangle is wholly behind the viewer or wholly beyond one side plane.
 *   Inputs:   $a0 = list to read, $a1 = where to write, $a2 = matrix,
 *             0x14($sp) = number added to each vertex address in the list.
 *             game_13F9D0.c passes its vertex array minus 0x01000000, which
 *             reads as turning a segment 1 address into a real one.
 *   Outputs:  $v0 = next free command (set by func_150A515C).
 *   Keeps:    $s0-$s7, $gp, $ra, $f20-$f30 even (saved in the frame).
 *   Returns:  not from here. It jumps to func_150A5174 inside func_150A515C,
 *             which releases this frame and returns to the caller.
 *   Handed over, live until the end of the copy:
 *     $a0 next command to read     $a1 next command to write
 *     $v0 CMD_TRI1                 $t7 D_800D35E8
 *     $t8 0x80000000
 *     $t9 last LOADBLOCK written, 0 = none since the last one-triangle
 *         command written
 *     $gp vertex address offset    $f0 0.0        $f28 D_800D35E0
 *     $f20 $f22 $f24 $f26  column 0 of the matrix (x')
 *     $f2  $f4  $f6  $f8   column 2 of the matrix (z')
 *   Only one-triangle commands are tested. Every other command, including
 *   those with two or four triangles, is copied, except the end command; see
 *   also the vertex-load and LOADBLOCK handling in func_150A515C.
 */
.type func_150A50C0, @function
.globl func_150A50C0
func_150A50C0:
    addiu      $sp, $sp, -F1_SIZE
    swc1       $f20, F1_FREGS($sp)
    swc1       $f22, (F1_FREGS + 0x04)($sp)
    swc1       $f24, (F1_FREGS + 0x08)($sp)
    swc1       $f26, (F1_FREGS + 0x0C)($sp)
    swc1       $f28, (F1_FREGS + 0x10)($sp)
    swc1       $f30, (F1_FREGS + 0x14)($sp)
    sw         $s0, F1_SREGS($sp)
    sw         $s1, (F1_SREGS + 0x04)($sp)
    sw         $s2, (F1_SREGS + 0x08)($sp)
    sw         $s3, (F1_SREGS + 0x0C)($sp)
    sw         $s4, (F1_SREGS + 0x10)($sp)
    sw         $s5, (F1_SREGS + 0x14)($sp)
    sw         $s6, (F1_SREGS + 0x18)($sp)
    sw         $s7, (F1_SREGS + 0x1C)($sp)
    sw         $ra, F1_RA($sp)
    sw         $gp, F1_GP($sp)
    or         $t0, $a2, $zero                      /* Matrix. */
    lui        $t8, (0x80000000 >> 16)              /* Sign bit of a float. */
    addiu      $s3, $zero, 0x1                      /* $s3, $s4 and $s7 are set here and not read in this family's first pair. */
    addiu      $s4, $zero, 0x0
    addiu      $s7, $zero, 0x100
    mtc1       $zero, $f0                           /* $f0 = 0.0. */
    lui        $at, %hi(D_800D35E0)                 /* Side-plane factor. */
    lwc1       $f28, %lo(D_800D35E0)($at)
    lui        $t7, %hi(D_800D35E8)                 /* Records of the loaded vertices. */
    addiu      $t7, $t7, %lo(D_800D35E8)
    lw         $gp, F1_ARG_VTX_OFFSET($sp)          /* Number to add to vertex addresses. */
    addiu      $v0, $zero, CMD_TRI1
    lwc1       $f20, 0x0($t0)                       /* Columns 0 and 2 of the matrix, row by row. */
    lwc1       $f2, 0x8($t0)
    lwc1       $f22, 0x10($t0)
    lwc1       $f4, 0x18($t0)
    lwc1       $f24, 0x20($t0)
    lwc1       $f6, 0x28($t0)
    lwc1       $f26, 0x30($t0)
    lwc1       $f8, 0x38($t0)
    j          func_150A5174                        /* Enter the copy loop. */
     or         $t9, $zero, $zero                   /* No LOADBLOCK written yet (delay slot). */
.size func_150A50C0, . - func_150A50C0

/* func_150A515C: write a triangle command that passed the test. The span also
 * holds the copy loop, the vertex test and the return of func_150A50C0.
 *   Inputs:   the registers listed at func_150A50C0, and its frame.
 *   Outputs:  $v0 = next free command, at the end command of the input.
 *   Clobbers: $at, $a0, $a1, $t0-$t6, $t9, $f10, $f12, $f14, $f16, $f18; and
 *             $s0-$s2, $f30, which it reloads from the frame.
 *   Entered only from this span and, at func_150A5174, from func_150A50C0.
 */
.type func_150A515C, @function
.globl func_150A515C
func_150A515C:
    addiu      $t0, $zero, 0x1                      /* Overwritten by the ld below before any use. */
    or         $t9, $zero, $zero                    /* A triangle is written: the last LOADBLOCK is needed. */
    ld         $t0, 0x0($a0)                        /* Copy the command. */
    addiu      $a1, $a1, 0x8
    sd         $t0, -0x8($a1)
    addiu      $a0, $a0, 0x8
/* func_150A5174: next command. $a0 = command to read, $a1 = where to write. */
.globl func_150A5174
func_150A5174:
    lb         $t0, 0x0($a0)                        /* First byte, signed. */
    beq        $t0, $v0, .Lview_triangle
     addiu      $at, $zero, CMD_VTX
    beq        $t0, $at, .Lview_vertices
     addiu      $at, $zero, CMD_LOADBLOCK
    beq        $t0, $at, .Lview_loadblock
     addiu      $at, $zero, CMD_ENDDL
    beq        $t0, $at, .Lview_end                 /* End of the list. */
     addiu      $a0, $a0, 0x8                       /* Anything else: step on and copy it. */
/* func_150A5198: copy the command just before $a0, then take the next one. */
.globl func_150A5198
func_150A5198:
    ld         $t0, -0x8($a0)
    addiu      $a1, $a1, 0x8
    j          func_150A5174
     sd         $t0, -0x8($a1)
/* One triangle. The bytes 1, 2 and 3 hold twice the vertex numbers, and a
 * vertex record is 4 bytes. Add up the records of the three vertices:
 *   $t4 = how many have x' negative
 *   $t1 = how many are inside the side planes
 *   $t2 = how many are in front of the viewer
 */
.Lview_triangle:
    lbu        $t0, 0x1($a0)
    addiu      $at, $zero, 0x1                      /* Compared with $t4 below. */
    sll        $t0, $t0, 1
    addu       $s0, $t0, $t7                        /* $s0 = record of the first vertex. */
    lbu        $t1, VREC_INSIDE_X($s0)
    lbu        $t2, VREC_IN_FRONT($s0)
    lbu        $t0, 0x2($a0)
    lbu        $t4, VREC_X_NEGATIVE($s0)
    sll        $t0, $t0, 1
    addu       $s1, $t0, $t7                        /* $s1 = record of the second vertex. */
    lbu        $t3, VREC_X_NEGATIVE($s1)
    lbu        $t5, VREC_INSIDE_X($s1)
    lbu        $t0, VREC_IN_FRONT($s1)
    addu       $t1, $t1, $t5
    addu       $t2, $t2, $t0
    lbu        $t0, 0x3($a0)
    addu       $t4, $t4, $t3
    sll        $t0, $t0, 1
    addu       $s2, $t0, $t7                        /* $s2 = record of the third vertex. */
    lbu        $t3, VREC_IN_FRONT($s2)
    lbu        $t5, VREC_INSIDE_X($s2)
    lbu        $t0, VREC_X_NEGATIVE($s2)
    addu       $t1, $t1, $t5
    addu       $t2, $t2, $t3
    beql       $t2, $zero, func_150A5174            /* None in front of the viewer: leave the triangle out. */
     addiu      $a0, $a0, 0x8
    bnez       $t1, func_150A515C                   /* At least one between the side planes: write it. */
     addu       $t4, $t4, $t0
    beq        $t4, $at, func_150A515C              /* All outside, but not all on one side (one or two */
     addiu      $at, $zero, 0x2
    beq        $t4, $at, func_150A515C              /* with x' negative): it may cross the view, write it. */
     nop
    j          func_150A5174                        /* All outside on the same side: leave it out. */
     addiu      $a0, $a0, 0x8
/* Load vertices: fill one record per vertex, then copy the command. The
 * records are filled from the first one on, whatever cache position the
 * command names.
 */
.Lview_vertices:
    lb         $t2, -0x8($a1)                       /* First byte of the last command written. */
    lw         $t1, 0x0($a0)                        /* First word: vertex count in bits 12-19. */
    lw         $t0, 0x4($a0)                        /* Vertex address in the list. */
    addiu      $at, $zero, CMD_VTX
    bne        $t2, $at, .Lview_vertices_start      /* Also a vertex load: nothing was written since, */
     addu       $t0, $t0, $gp                       /* $t0 = address the vertices are read from. */
    addiu      $a1, $a1, -0x8                       /* so write over it. */
.Lview_vertices_start:
    or         $t2, $t7, $zero
    srl        $t1, $t1, 8
    andi       $t1, $t1, 0xFFF0                     /* Count times 16 = size in bytes. */
    addu       $t1, $t1, $t0                        /* $t1 = end of the vertices. */
/* One vertex: x, y, z are the first three halfwords. */
.Lview_next_vertex:
    lh         $t4, 0x0($t0)                        /* x. */
    addiu      $t2, $t2, VREC_SIZE                  /* Next record; the stores below use negative offsets. */
    mtc1       $t4, $f18
    lh         $t3, 0x2($t0)                        /* y. */
    cvt.s.w    $f18, $f18
    mtc1       $t3, $f30
    mul.s      $f12, $f18, $f2
    lh         $t4, 0x4($t0)                        /* z. */
    cvt.s.w    $f30, $f30
    add.s      $f12, $f12, $f8
    mtc1       $t4, $f10
    mul.s      $f14, $f30, $f4
    cvt.s.w    $f10, $f10
    add.s      $f12, $f12, $f14
    mul.s      $f14, $f10, $f6
    addiu      $t6, $zero, 0x1                      /* Assume in front. */
    add.s      $f16, $f12, $f14                     /* $f16 = z'. */
    c.ole.s    $f0, $f16                            /* Behind when z' >= 0. */
    bc1f       .Lview_front_known
     addiu      $t0, $t0, VTX_SIZE
    addiu      $t6, $zero, 0x0
.Lview_front_known:
    mul.s      $f12, $f18, $f20
    abs.s      $f16, $f16                           /* |z'|. */
    mul.s      $f14, $f30, $f22
    add.s      $f12, $f12, $f26
    mul.s      $f10, $f10, $f24
    add.s      $f12, $f12, $f14
    sb         $t6, (VREC_IN_FRONT - VREC_SIZE)($t2)
    add.s      $f12, $f12, $f10                     /* $f12 = x'. */
    mfc1       $t3, $f12
    abs.s      $f12, $f12
    and        $t3, $t3, $t8
    srl        $t3, $t3, 31                         /* 1 when x' is negative. */
    mul.s      $f12, $f12, $f28                     /* |x'| * side-plane factor. */
    sb         $t3, (VREC_X_NEGATIVE - VREC_SIZE)($t2)
    c.ole.s    $f16, $f12                           /* Outside when |z'| is not greater. */
    bc1t       .Lview_vertex_outside
     addiu      $t6, $zero, 0x1                     /* Assume inside (delay slot). */
/* func_150A52F4: end of one vertex; $t6 = 1 when inside the side planes. */
.globl func_150A52F4
func_150A52F4:
    bne        $t0, $t1, .Lview_next_vertex
     sb         $t6, (VREC_INSIDE_X - VREC_SIZE)($t2)
    j          func_150A5198                        /* All done: copy the command itself. */
     addiu      $a0, $a0, 0x8
.Lview_vertex_outside:
    j          func_150A52F4
     addiu      $t6, $zero, 0x0
/* LOADBLOCK. When the previous one has had no one-triangle command written
 * after it, clear it to zeros. Commands with two or four triangles do not
 * count here: they are copied without clearing $t9.
 */
.Lview_loadblock:
    beq        $zero, $t9, .Lview_loadblock_copy
     addiu      $t0, $zero, 0x0
    sw         $t0, 0x0($t9)                        /* Clear the previous LOADBLOCK in the output. */
    sw         $t0, 0x4($t9)
.Lview_loadblock_copy:
    addiu      $a0, $a0, 0x8
    j          func_150A5198
     or         $t9, $a1, $zero                     /* Remember where this one goes (delay slot). */
/* End of the list: release the frame of func_150A50C0 and return to its caller. */
.Lview_end:
    or         $v0, $a1, $zero                      /* Result: next free command. */
    lwc1       $f20, F1_FREGS($sp)
    lwc1       $f22, (F1_FREGS + 0x04)($sp)
    lwc1       $f24, (F1_FREGS + 0x08)($sp)
    lwc1       $f26, (F1_FREGS + 0x0C)($sp)
    lwc1       $f28, (F1_FREGS + 0x10)($sp)
    lwc1       $f30, (F1_FREGS + 0x14)($sp)
    lw         $s0, F1_SREGS($sp)
    lw         $s1, (F1_SREGS + 0x04)($sp)
    lw         $s2, (F1_SREGS + 0x08)($sp)
    lw         $s3, (F1_SREGS + 0x0C)($sp)
    lw         $s4, (F1_SREGS + 0x10)($sp)
    lw         $s5, (F1_SREGS + 0x14)($sp)
    lw         $s6, (F1_SREGS + 0x18)($sp)
    lw         $s7, (F1_SREGS + 0x1C)($sp)
    lw         $ra, F1_RA($sp)
    lw         $gp, F1_GP($sp)
    addiu      $sp, $sp, F1_SIZE
    jr         $ra
     nop
.size func_150A515C, . - func_150A515C

/* func_150A5378: mark the triangles of every tree node in view, then copy the
 * display list without the triangle commands that have no marked triangle.
 *   Inputs:   $a0 = list to read, $a1 = where to write, $a2 = matrix,
 *             0x14($sp) = mask with the bit of the view being drawn.
 *             Also $gp: it holds the previous triangle number and has no
 *             first value; the lists built by func_15002008 start with a
 *             full number, so the incoming value is not used for them.
 *   Outputs:  $v0 = next free command (set by func_150A5708). The triangle
 *             marks and the in-view flags of the nodes are left updated.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra, $f20-$f31 (saved in the frame).
 *   Returns:  not from here. It jumps to func_150A579C inside func_150A5708,
 *             which releases this frame and returns to the caller.
 *   During the walk:
 *     $s3 node             $s6 view mask        $s4 triangle marks
 *     $a3 INSIDE_SUBTREE while the nodes need no test   $fp INSIDE_SUBTREE
 *     $s5 the first node after the subtree that needs no test
 *     $f20 $f22 $f24 $f26  column 0 of the matrix (x')
 *     $f1  $f3  $f5  $f7   column 1 (y')
 *     $f2  $f4  $f6  $f8   column 2 (z')
 *     $f0 0.0   $f28 -D_800D35E0   $f27 -D_800D35E4   $f29 D_800D3670
 */
.type func_150A5378, @function
.globl func_150A5378
func_150A5378:
    lui        $t2, %hi(D_800D3668)
    lw         $t2, %lo(D_800D3668)($t2)
    lui        $t3, %hi(D_800D366C)
    lw         $t3, %lo(D_800D366C)($t3)
.Lmark_clear_next:
    sd         $zero, 0x0($t2)                      /* Clear all triangle marks, eight at a time. */
    addiu      $t2, $t2, 0x8
    bne        $t2, $t3, .Lmark_clear_next
     nop
    addiu      $sp, $sp, -F2_SIZE
    sw         $s0, F2_SREGS($sp)
    sw         $s1, (F2_SREGS + 0x04)($sp)
    sw         $s2, (F2_SREGS + 0x08)($sp)
    sw         $s3, (F2_SREGS + 0x0C)($sp)
    sw         $s4, (F2_SREGS + 0x10)($sp)
    sw         $s5, (F2_SREGS + 0x14)($sp)
    sw         $s6, (F2_SREGS + 0x18)($sp)
    sw         $s7, (F2_SREGS + 0x1C)($sp)
    sw         $fp, F2_FP($sp)
    sw         $gp, F2_GP($sp)
    swc1       $f20, F2_FREGS($sp)
    swc1       $f21, (F2_FREGS + 0x04)($sp)
    swc1       $f22, (F2_FREGS + 0x08)($sp)
    swc1       $f23, (F2_FREGS + 0x0C)($sp)
    swc1       $f24, (F2_FREGS + 0x10)($sp)
    swc1       $f25, (F2_FREGS + 0x14)($sp)
    swc1       $f26, (F2_FREGS + 0x18)($sp)
    swc1       $f27, (F2_FREGS + 0x1C)($sp)
    swc1       $f28, (F2_FREGS + 0x20)($sp)
    swc1       $f29, (F2_FREGS + 0x24)($sp)
    swc1       $f30, (F2_FREGS + 0x28)($sp)
    swc1       $f31, (F2_FREGS + 0x2C)($sp)
    sw         $ra, F2_RA($sp)
    lw         $s6, F2_ARG_VIEW($sp)                /* Mask of the view being drawn. */
    mtc1       $zero, $f0                           /* $f0 = 0.0. */
    nop
    lui        $at, %hi(D_800D35E0)
    lwc1       $f28, %lo(D_800D35E0)($at)
    lui        $at, %hi(D_800D35E0 + 0x4)
    lwc1       $f27, %lo(D_800D35E0 + 0x4)($at)
    neg.s      $f28, $f28                           /* Negated: z' <= -factor * |x'| means inside. */
    neg.s      $f27, $f27
    lui        $at, %hi(D_800D3670)                 /* Far limit, negative. */
    lwc1       $f29, %lo(D_800D3670)($at)
    lwc1       $f20, 0x0($a2)                       /* Columns 0 to 2 of the matrix, row by row. */
    lwc1       $f1, 0x4($a2)
    lwc1       $f2, 0x8($a2)
    lwc1       $f22, 0x10($a2)
    lwc1       $f3, 0x14($a2)
    lwc1       $f4, 0x18($a2)
    lwc1       $f24, 0x20($a2)
    lwc1       $f5, 0x24($a2)
    lwc1       $f6, 0x28($a2)
    lwc1       $f26, 0x30($a2)
    lwc1       $f7, 0x34($a2)
    lwc1       $f8, 0x38($a2)
    lui        $s3, %hi(D_800DBE48)                 /* Root of the tree. */
    lw         $s3, %lo(D_800DBE48)($s3)
    lui        $s7, %hi(D_800DBE3C)                 /* Set here; not read in this pass and cleared before the next. */
    lw         $s7, %lo(D_800DBE3C)($s7)
    lui        $s4, %hi(D_800D3668)                 /* Triangle marks. */
    lw         $s4, %lo(D_800D3668)($s4)
    addiu      $t7, $zero, 0x0
    addiu      $fp, $zero, INSIDE_SUBTREE
    addiu      $a3, $zero, TEST_EVERY_NODE
    addiu      $s5, $zero, 0x0                      /* No subtree without tests yet. */
/* func_150A547C: visit node $s3. The walk ends when a node with no next
 * node has been handled, so it has no test for a missing root.
 */
.globl func_150A547C
func_150A547C:
    slt        $at, $s3, $s5                        /* Still before $s5: keep $a3 as it is. */
    bnez       $at, .Lnode_clear_view
     lh         $s0, NODE_X($s3)                    /* x (delay slot, used below). */
    addiu      $a3, $zero, TEST_EVERY_NODE
.Lnode_clear_view:
    lh         $t8, NODE_Y1($s3)                    /* $t8 = upper y bound with this view's flag cleared. */
    not        $t6, $s6
    and        $t8, $t8, $t6
    sh         $t8, NODE_Y1($s3)
    lh         $t6, NODE_Y0($s3)                    /* $t6 = lower y bound and its flags. */
    and        $t0, $t6, $s6                        /* This view's do-not-draw flag. */
    bnez       $t0, .Lnode_out                      /* Set: the whole subtree is out. */
     nop
    beq        $a3, $fp, .Lnode_in_view             /* Inside a subtree wholly in view: no test. */
     lh         $s1, NODE_Z($s3)                    /* z. */
    lhu        $s2, NODE_HALF_SIDE($s3)             /* Half side. */
/* Test the eight corners of the node's box. The y bounds are used with their
 * flag bits still in them. $t4 = AND of the results: not zero when all
 * corners are outside one and the same plane. $t7 = sum of the results: zero
 * when no corner so far is outside. As soon as one corner is inside and an
 * earlier one is not, the box is partly in view and the test stops.
 */
    addu       $t0, $s0, $s2
    or         $t1, $t6, $zero
    jal        func_150A5AB8                        /* Corner x+, lower y, z+. */
     addu       $t2, $s1, $s2
    or         $t4, $t3, $zero
    or         $t7, $t3, $zero
    jal        func_150A5AB8                        /* Corner x+, upper y, z+. */
     or         $t1, $t8, $zero
    bnez       $t3, .Lnode_corner_3                 /* This corner is outside: go on. */
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view                  /* Inside, an earlier one outside: partly in view. */
.Lnode_corner_3:
     and        $t4, $t4, $t3
    or         $t1, $t6, $zero
    jal        func_150A5AB8                        /* Corner x-, lower y, z+. */
     subu       $t0, $s0, $s2
    bnez       $t3, .Lnode_corner_4
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view
.Lnode_corner_4:
     and        $t4, $t4, $t3
    jal        func_150A5AB8                        /* Corner x-, upper y, z+. */
     or         $t1, $t8, $zero
    bnez       $t3, .Lnode_corner_5
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view
.Lnode_corner_5:
     and        $t4, $t4, $t3
    addu       $t0, $s0, $s2
    or         $t1, $t6, $zero
    jal        func_150A5AB8                        /* Corner x+, lower y, z-. */
     subu       $t2, $s1, $s2
    bnez       $t3, .Lnode_corner_6
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view
.Lnode_corner_6:
     and        $t4, $t4, $t3
    jal        func_150A5AB8                        /* Corner x+, upper y, z-. */
     or         $t1, $t8, $zero
    bnez       $t3, .Lnode_corner_7
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view
.Lnode_corner_7:
     and        $t4, $t4, $t3
    or         $t1, $t6, $zero
    jal        func_150A5AB8                        /* Corner x-, lower y, z-. */
     subu       $t0, $s0, $s2
    bnez       $t3, .Lnode_corner_8
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view
.Lnode_corner_8:
     and        $t4, $t4, $t3
    jal        func_150A5AB8                        /* Corner x-, upper y, z-. */
     or         $t1, $t8, $zero
    and        $t4, $t4, $t3
    bne        $zero, $t4, .Lnode_out               /* All outside one plane: the subtree is out. */
     addu       $t7, $t7, $t3
    bnez       $t7, .Lnode_in_view                  /* Some corner outside, not all outside one plane: treat as partly in view. */
     nop
/* Wholly in view: no tests until the next node after this subtree. */
    lh         $s5, NODE_NEXT($s3)
    addiu      $a3, $zero, INSIDE_SUBTREE
    addu       $s5, $s5, $s3                        /* Zero offset: $s5 is this node, and tests go on. */
.Lnode_in_view:
    or         $t8, $t8, $s6                        /* Set this view's flag in the node. */
    sh         $t8, NODE_Y1($s3)
    lh         $t5, NODE_CHILD($s3)                 /* First child. */
    beqz       $t5, .Lleaf_mark                     /* Leaf: mark its triangles. */
     addiu      $t7, $s3, NODE_TRIANGLES
    j          func_150A547C                        /* Go down to the first child. */
     addu       $s3, $s3, $t5
    addiu      $t7, $s3, NODE_TRIANGLES             /* Not reached. */
.Lleaf_mark:
    addiu      $s1, $zero, 0x1
/* func_150A55BC: next entry of a leaf's triangle list. $t7 = the entry,
 * $gp = previous triangle number, $s4 = marks, $s1 = 1.
 */
.globl func_150A55BC
func_150A55BC:
    lbu        $t5, 0x0($t7)
    addiu      $t7, $t7, 0x1
    beqz       $t5, .Lnode_next                     /* Zero: end of the list. */
     andi       $s0, $t5, 0x7F
    beql       $t5, $s0, .Lleaf_have_number         /* Below 0x80: add to the previous number (delay slot). */
     addu       $s0, $s0, $gp
    lbu        $s2, 0x0($t7)                        /* Otherwise 15 bits, high byte first. */
    addiu      $t7, $t7, 0x1
    sll        $s0, $s0, 8
    or         $s0, $s0, $s2
.Lleaf_have_number:
    addu       $v0, $s0, $s4
    lb         $t0, 0x0($v0)
    bnez       $t0, func_150A55BC                   /* Already marked. */
     or         $gp, $s0, $zero                     /* This number is now the previous one (delay slot). */
    j          func_150A55BC
     sb         $s1, 0x0($v0)                       /* Mark the triangle. */
/* The subtree is out of view: clear this view's flag in all its nodes. */
.Lnode_out:
    lh         $s0, NODE_NEXT($s3)
    not        $t6, $s6                             /* Everything but this view's bit. */
    or         $s1, $s3, $zero                      /* $s1 = node being cleared. */
    addu       $s0, $s0, $s3                        /* $s0 = first node after the subtree; this node when the offset is 0. */
.Lnode_out_child:
    lh         $t8, NODE_Y1($s1)
/* func_150A5610: clear the flag in node $s1; $t8 = its halfword at NODE_Y1. */
.globl func_150A5610
func_150A5610:
    lh         $s2, NODE_CHILD($s1)
    and        $t8, $t8, $t6
    sh         $t8, NODE_Y1($s1)
    bnez       $s2, .Lnode_out_child                /* Go down while there is a child. */
     addu       $s1, $s1, $s2
    lh         $s2, NODE_NEXT($s1)                  /* Leaf: go to its next node. */
    beqz       $s2, .Lwalk_done                     /* None: that was the last node of the tree. */
     addu       $s1, $s1, $s2
    beq        $s0, $s1, .Lnode_next                /* Past the subtree. */
     nop
    j          func_150A5610
     lh         $t8, NODE_Y1($s1)
/* Node or subtree done: go to the next node. */
.Lnode_next:
    lh         $s0, NODE_NEXT($s3)
    beqz       $s0, .Lwalk_done                     /* None: the walk is over. */
     addu       $s3, $s3, $s0
    j          func_150A547C
     nop
/* Second pass set-up. Clear the four tables of tile commands in the frame. */
.Lwalk_done:
    addiu      $t0, $sp, (F2_RA - F2_TILE_NEW - 0x8)/* Value of $t1 at which the store reaches the last doubleword of the tables. */
    or         $t1, $sp, $zero
.Lwalk_clear_tiles:
    sd         $zero, F2_TILE_NEW($t1)
    bne        $t1, $t0, .Lwalk_clear_tiles
     addiu      $t1, $t1, 0x8
/* Registers of the second pass:
 *   $a0 next command to read     $a1 next command to write
 *   $t1 next triangle mark       $t4 what is waiting (WAIT_ bits)
 *   $s0 CMD_TRI4_HIGH            $s1 CMD_VTX     $fp 0x01010101
 *   $f0 0   $f1 a load sync command   $f4 a pipe sync command
 *   $a2 1 after a LOADBLOCK, until the next triangle command
 * Commands waiting to be written, 0 = none, and the last one written:
 *   $t9 / $s2  RDPSETOTHERMODE   $f7 / $f8  TEXTURE
 *   $s3 / $s4  SETCOMBINE        $s5 / $s6  SETTIMG
 *   $a3 SETTIMG that follows a LOADBLOCK (its last one is $s6 too)
 *   $t5 LOADBLOCK   $s7 LOADTLUT   $t6 vertex load
 *   frame: SETTILE and SETTILESIZE of each tile
 */
    lui        $t0, (0xE6000000 >> 16)
    dsll32     $t0, $t0, 0                          /* Whole word moved to the high half of the command. */
    dmtc1      $t0, $f1
    lui        $t0, (0xE7000000 >> 16)
    dsll32     $t0, $t0, 0
    dmtc1      $t0, $f4
    lui        $t1, %hi(D_800D3668)                 /* Triangle marks, from the first one. */
    lw         $t1, %lo(D_800D3668)($t1)
    addiu      $s0, $zero, CMD_TRI4_HIGH
    addiu      $s1, $zero, CMD_VTX
    addiu      $v0, $zero, 0x0
    lui        $at, %hi(D_8009F690)                 /* $f13 is not read in the second pass. */
    lwc1       $f13, %lo(D_8009F690)($at)
    lui        $fp, (0x1010101 >> 16)
    ori        $fp, $fp, (0x1010101 & 0xFFFF)
    or         $a2, $zero, $zero                    /* Nothing waiting and nothing written yet. */
    or         $t7, $zero, $zero
    or         $t9, $zero, $zero
    or         $s3, $zero, $zero
    or         $s5, $zero, $zero
    dmtc1      $zero, $f10
    or         $t5, $zero, $zero
    or         $a3, $zero, $zero
    or         $t6, $zero, $zero
    dmtc1      $zero, $f7
    or         $t8, $zero, $zero
    or         $s2, $zero, $zero
    or         $s4, $zero, $zero
    or         $s6, $zero, $zero
    dmtc1      $zero, $f9
    dmtc1      $zero, $f8
    or         $s7, $zero, $zero
    dmtc1      $zero, $f2
    dmtc1      $zero, $f3
    dmtc1      $zero, $f5
    dmtc1      $zero, $f6
    dmtc1      $zero, $f0
    lui        $t2, (0xA0000000 >> 16)              /* Overwritten in the loop before any use. */
    j          func_150A579C                        /* Enter the copy loop. */
     addiu      $t4, $zero, 0x0                     /* Nothing is waiting (delay slot). */
.size func_150A5378, . - func_150A5378

/* func_150A5708: two triangles: write the command when either is marked. The
 * span also holds the copy loop, the writing of waiting state and the return
 * of func_150A5378.
 *   Inputs:   the registers listed in func_150A5378's second-pass set-up, and
 *             its frame.
 *   Outputs:  $v0 = next free command, at the end command of the input.
 *   Clobbers: $at, $a0-$a3, $t0-$t7, $t9, $f2, $f5, $f7, $f8, $f10; and
 *             $s2-$s7, which it reloads from the frame with the others.
 *   Entered only from this span and, at func_150A579C, from func_150A5378.
 *   The commands listed as waiting are held back. A triangle command that is
 *   written writes them first only when $t4 is not 0; LOADTLUT and SETTIMG
 *   set no bit in it, so by themselves they stay waiting.
 *   A later one of the same kind replaces an earlier one that is
 *   still waiting. One that repeats the value last written is dropped; this
 *   test is not made for LOADBLOCK, LOADTLUT, vertex loads and the SETTIMG
 *   after a LOADBLOCK. Commands of other kinds are copied at once, so they
 *   come out ahead of the ones waiting.
 */
.type func_150A5708, @function
.globl func_150A5708
func_150A5708:
    or         $a2, $zero, $zero                    /* Triangle command: no LOADBLOCK before the next SETTIMG. */
    lb         $t2, 0x0($t1)
    lb         $t3, 0x1($t1)
    sll        $t2, $t2, 8                          /* The marks of both triangles in one register. */
    or         $t2, $t2, $t3
    and        $t2, $t2, $fp
    beqz       $t2, func_150A579C                   /* Neither is marked: leave the command out. */
     addiu      $t1, $t1, 0x2
    beqz       $t4, .Ltri2_copy                     /* No WAIT_ bit is set. */
     nop
    jal        func_150A5828                        /* Write the waiting commands first. */
     nop
.Ltri2_copy:
    j          func_150A5790
     nop
/* One triangle. */
.Ltri1:
    lb         $t2, 0x0($t1)
    or         $a2, $zero, $zero
    and        $t2, $t2, $fp
    beqz       $t2, func_150A579C                   /* Not marked: leave the command out. */
     addiu      $t1, $t1, 0x1
    beqz       $t4, .Ltri1_copy
     nop
    jal        func_150A5828                        /* Write the waiting commands first. */
     nop
.Ltri1_copy:
    j          func_150A5790
     nop
/* Four triangles: write the command when any of them is marked. The four marks
 * are read as one unaligned word; its lwl is in the delay slot at the test.
 */
.Ltri4:
    lwr        $t2, 0x3($t1)
    or         $a2, $zero, $zero
    and        $t2, $t2, $fp
    beqz       $t2, func_150A579C                   /* None is marked: leave the command out. */
     addiu      $t1, $t1, 0x4
    beqz       $t4, func_150A5790
     nop
    jal        func_150A5828                        /* Write the waiting commands first. */
     nop
/* func_150A5790: copy the command just before $a0. */
.globl func_150A5790
func_150A5790:
    ld         $t0, -0x8($a0)
    addiu      $a1, $a1, 0x8
/* func_150A5798: store command $t0 just before $a1. */
.globl func_150A5798
func_150A5798:
    sd         $t0, -0x8($a1)
/* func_150A579C: next command. */
.globl func_150A579C
func_150A579C:
    lb         $t0, 0x0($a0)                        /* First byte, signed. */
    addiu      $a0, $a0, 0x8
    srl        $t2, $t0, 4
    beql       $t2, $s0, .Ltri4                     /* Four triangles. */
     lwl        $t2, 0x0($t1)
    beq        $t0, $s1, .Lhold_vertices            /* Vertex load. */
     addiu      $at, $zero, CMD_TRI1
    beq        $t0, $at, .Ltri1
     addiu      $at, $zero, CMD_TRI2
    beq        $t0, $at, func_150A5708
     addiu      $at, $zero, CMD_SETTILE
    beq        $t0, $at, .Lhold_tile
     addiu      $at, $zero, CMD_SETTILESIZE
    beq        $t0, $at, .Lhold_tile_size
     addiu      $at, $zero, CMD_LOADBLOCK
    beq        $t0, $at, .Lhold_loadblock
     addiu      $at, $zero, CMD_RDPSETOTHERMODE
    beq        $t0, $at, .Lhold_othermode
     addiu      $at, $zero, CMD_SETCOMBINE
    beq        $t0, $at, .Lhold_combine
     addiu      $at, $zero, CMD_SETTIMG
    beq        $t0, $at, .Lhold_image
     addiu      $at, $zero, CMD_TEXTURE
    beq        $t0, $at, .Lhold_texture
     addiu      $at, $zero, CMD_LOADTLUT
    beq        $t0, $at, .Lhold_palette
     addiu      $at, $zero, CMD_PIPESYNC
    beq        $t0, $at, func_150A579C              /* Syncs are dropped; they are written again as needed. */
     addiu      $at, $zero, CMD_LOADSYNC
    beq        $t0, $at, func_150A579C
     addiu      $at, $zero, CMD_ENDDL
    beq        $t0, $at, .Lfilter_end
     ld         $t0, -0x8($a0)
    j          func_150A5798                        /* Anything else is copied at once. */
     addiu      $a1, $a1, 0x8
/* func_150A5828: write the waiting commands. Called with jal from this span.
 *   Inputs:   $a1 = where to write, $t4 = WAIT_ bits, the waiting commands,
 *             $sp = frame with the tile tables, $f0, $f1 and $f4 as set up by
 *             func_150A5378.
 *   Outputs:  $a1 moved past what was written; $t4 and all waiting commands
 *             cleared; the last-written copies updated.
 *   Clobbers: $t0, $t2, $t3, $t7, $v0, $f2, $f5, $f10.
 *   Apart from the tile commands, each command has a fixed place from $a1;
 *   when one is absent $a1 is moved back by its size (0x10 for the load sync
 *   and LOADTLUT together). Each tile command present adds 8 to $a1.
 */
.globl func_150A5828
func_150A5828:
    andi       $t4, $t4, (0xFFFF & ~WAIT_VTX)
    bnel       $t4, $zero, .Lflush_othermode        /* More than a vertex load is waiting: pipe sync. */
     sdc1       $f4, 0x0($a1)
    addiu      $a1, $a1, -0x8
.Lflush_othermode:
    beql       $t9, $zero, .Lflush_texture          /* RDPSETOTHERMODE. */
     addiu      $a1, $a1, -0x8
    sd         $t9, 0x8($a1)
    or         $s2, $t9, $zero
.Lflush_texture:
    c.eq.d     $f7, $f0                             /* TEXTURE; all bits zero = none. */
    bc1tl      .Lflush_combine
     addiu      $a1, $a1, -0x8
    sdc1       $f7, 0x10($a1)
    mov.d      $f8, $f7
.Lflush_combine:
    beql       $s3, $zero, .Lflush_image            /* SETCOMBINE. */
     addiu      $a1, $a1, -0x8
    sd         $s3, 0x18($a1)
    or         $s4, $s3, $zero
.Lflush_image:
    beql       $s5, $zero, .Lflush_tiles            /* SETTIMG. */
     addiu      $a1, $a1, -0x8
    sd         $s5, 0x20($a1)
    or         $s6, $s5, $zero
.Lflush_tiles:
    or         $t0, $sp, $zero
    addiu      $t3, $sp, 0x38                       /* Last pass of the loop: tile 7. */
/* One tile: its SETTILE, then its SETTILESIZE. */
.Lflush_next_tile:
    ld         $t2, F2_TILE_NEW($t0)
    beqz       $t2, .Lflush_tile_size
     nop
    sd         $t2, 0x28($a1)
    addiu      $a1, $a1, 0x8
    sd         $t2, F2_TILE_LAST($t0)
    sd         $zero, F2_TILE_NEW($t0)
.Lflush_tile_size:
    ld         $t2, F2_SIZE_NEW($t0)
    beqz       $t2, .Lflush_tile_done
     nop
    sd         $t2, 0x28($a1)
    addiu      $a1, $a1, 0x8
    sd         $t2, F2_SIZE_LAST($t0)
    sd         $zero, F2_SIZE_NEW($t0)
.Lflush_tile_done:
    bne        $t0, $t3, .Lflush_next_tile
     addiu      $t0, $t0, 0x8
    bnel       $t5, $zero, .Lflush_second_image     /* LOADBLOCK. */
     sd         $t5, 0x28($a1)
    addiu      $a1, $a1, -0x8
.Lflush_second_image:
    beql       $a3, $zero, .Lflush_palette          /* SETTIMG that came after the LOADBLOCK. */
     addiu      $a1, $a1, -0x8
    sd         $a3, 0x30($a1)
    or         $s6, $a3, $zero
.Lflush_palette:
    beql       $s7, $zero, .Lflush_vertices         /* LOADTLUT, with a load sync before it. */
     addiu      $a1, $a1, -0x10
    sdc1       $f1, 0x38($a1)
    sd         $s7, 0x40($a1)
.Lflush_vertices:
    beql       $t6, $zero, .Lflush_done             /* Vertex load. */
     addiu      $a1, $a1, -0x8
    sd         $t6, 0x48($a1)
    addiu      $v0, $a1, 0x48                       /* $v0 = where it was written; not read in this span. */
.Lflush_done:
    or         $t7, $zero, $zero                    /* Nothing is waiting any more. */
    or         $t9, $zero, $zero
    mov.d      $f7, $f0
    or         $s3, $zero, $zero
    mov.d      $f2, $f0
    mov.d      $f5, $f0
    or         $s5, $zero, $zero
    or         $t5, $zero, $zero
    or         $s7, $zero, $zero
    or         $a3, $zero, $zero
    mov.d      $f10, $f0
    or         $t6, $zero, $zero
    addiu      $a1, $a1, 0x50                       /* Total size of the fixed places above. */
    jr         $ra
     addiu      $t4, $zero, 0x0                     /* No WAIT_ bits (delay slot). */
/* Vertex load: hold it back. A later one replaces it. */
.Lhold_vertices:
    ld         $t6, -0x8($a0)
    j          func_150A579C
     ori        $t4, $t4, WAIT_VTX
/* LOADBLOCK: hold it back and forget a waiting LOADTLUT. */
.Lhold_loadblock:
    ld         $t5, -0x8($a0)
    addiu      $a2, $zero, 0x1                      /* The next SETTIMG belongs after this load. */
    addiu      $s7, $zero, 0x0
    j          func_150A579C
     ori        $t4, $t4, WAIT_LOADBLOCK
/* RDPSETOTHERMODE: hold it back, or drop it when it was the last one written. */
.Lhold_othermode:
    ld         $t9, -0x8($a0)
    ori        $t4, $t4, WAIT_OTHERMODE
    bne        $t9, $s2, func_150A579C
     nop
    addiu      $t9, $zero, 0x0
    j          func_150A579C
     xori       $t4, $t4, WAIT_OTHERMODE
/* SETCOMBINE: the same. */
.Lhold_combine:
    ld         $s3, -0x8($a0)
    ori        $t4, $t4, WAIT_COMBINE
    bne        $s3, $s4, func_150A579C
     nop
    addiu      $s3, $zero, 0x0
    j          func_150A579C
     xori       $t4, $t4, WAIT_COMBINE
/* SETTIMG: the same, but it sets no WAIT_ bit. */
.Lhold_image:
    bnez       $a2, .Lhold_second_image             /* Came after a LOADBLOCK. */
     nop
    ld         $s5, -0x8($a0)
    bne        $s5, $s6, func_150A579C
     nop
    j          func_150A579C
     addiu      $s5, $zero, 0x0
.Lhold_second_image:
    j          func_150A579C
     ld         $a3, -0x8($a0)                      /* Kept apart, without the test for a repeat. */
/* SETTILE: hold it back in the frame, or drop a repeat for the same tile. */
.Lhold_tile:
    lbu        $t0, -0x4($a0)                       /* Tile number: top byte of the second word. */
    sll        $t0, $t0, 3
    addu       $t0, $t0, $sp
    ld         $t2, F2_TILE_LAST($t0)               /* Last one written for this tile. */
    ld         $t3, -0x8($a0)
    ori        $t4, $t4, WAIT_TILE
    addiu      $t4, $zero, WAIT_TILE                /* Replaces all the bits, also for a repeat. */
    bne        $t3, $t2, .Lhold_tile_store
     nop
    addiu      $t3, $zero, 0x0
.Lhold_tile_store:
    sd         $t3, F2_TILE_NEW($t0)
    j          func_150A579C
     nop
/* SETTILESIZE: the same, with its own tables. */
.Lhold_tile_size:
    lbu        $t0, -0x4($a0)
    sll        $t0, $t0, 3
    addu       $t0, $t0, $sp
    ld         $t2, F2_SIZE_LAST($t0)
    ld         $t3, -0x8($a0)
    ori        $t4, $t4, WAIT_TILE
    addiu      $t4, $zero, WAIT_TILE                /* Replaces all the bits, also for a repeat. */
    bne        $t3, $t2, .Lhold_tile_size_store
     nop
    addiu      $t3, $zero, 0x0
.Lhold_tile_size_store:
    sd         $t3, F2_SIZE_NEW($t0)
    j          func_150A579C
     nop
/* TEXTURE: hold it back, or drop a repeat. The 64 bits are compared as a double. */
.Lhold_texture:
    ldc1       $f7, -0x8($a0)
    ori        $t4, $t4, WAIT_TEXTURE
    c.eq.d     $f7, $f8
    bc1f       func_150A579C
     nop
    mov.d      $f7, $f0
    j          func_150A579C
     xori       $t4, $t4, WAIT_TEXTURE
/* LOADTLUT: hold it back. It sets no WAIT_ bit. */
.Lhold_palette:
    j          func_150A579C
     ld         $s7, -0x8($a0)
/* End of the list: release the frame of func_150A5378 and return to its caller.
 * State still waiting is not written.
 */
.Lfilter_end:
    lui        $t0, (0x20000000 >> 16)              /* Not read. */
    or         $v0, $a1, $zero                      /* Result: next free command. */
    lw         $s0, F2_SREGS($sp)
    lw         $s1, (F2_SREGS + 0x04)($sp)
    lw         $s2, (F2_SREGS + 0x08)($sp)
    lw         $s3, (F2_SREGS + 0x0C)($sp)
    lw         $s4, (F2_SREGS + 0x10)($sp)
    lw         $s5, (F2_SREGS + 0x14)($sp)
    lw         $s6, (F2_SREGS + 0x18)($sp)
    lw         $s7, (F2_SREGS + 0x1C)($sp)
    lw         $fp, F2_FP($sp)
    lw         $gp, F2_GP($sp)
    lwc1       $f20, F2_FREGS($sp)
    lwc1       $f21, (F2_FREGS + 0x04)($sp)
    lwc1       $f22, (F2_FREGS + 0x08)($sp)
    lwc1       $f23, (F2_FREGS + 0x0C)($sp)
    lwc1       $f24, (F2_FREGS + 0x10)($sp)
    lwc1       $f25, (F2_FREGS + 0x14)($sp)
    lwc1       $f26, (F2_FREGS + 0x18)($sp)
    lwc1       $f27, (F2_FREGS + 0x1C)($sp)
    lwc1       $f28, (F2_FREGS + 0x20)($sp)
    lwc1       $f29, (F2_FREGS + 0x24)($sp)
    lwc1       $f30, (F2_FREGS + 0x28)($sp)
    lwc1       $f31, (F2_FREGS + 0x2C)($sp)
    lw         $ra, F2_RA($sp)
    addiu      $sp, $sp, F2_SIZE
    jr         $ra
     nop
.size func_150A5708, . - func_150A5708

/* func_150A5AB8: test one point against the view.
 *   Inputs:   $t0, $t1, $t2 = x, y, z as whole numbers; the matrix and limits
 *             in the floating-point registers listed at func_150A5378.
 *   Outputs:  $t3 = OUT_ bits, 0 = inside. The bits for x' and y' give the
 *             side on which the point is outside.
 *   Keeps:    everything not listed below, which its caller relies on.
 *   Clobbers: $at, $t3, $f9-$f14, $f16, $f18, $f30.
 *   Called up to eight times for each node, by func_150A5378 only.
 */
.type func_150A5AB8, @function
.globl func_150A5AB8
func_150A5AB8:
    mtc1       $t0, $f18
    mtc1       $t1, $f30
    cvt.s.w    $f18, $f18
    cvt.s.w    $f30, $f30
    mul.s      $f12, $f18, $f2
    mtc1       $t2, $f9
    mul.s      $f11, $f18, $f20
    add.s      $f12, $f12, $f8
    mul.s      $f14, $f30, $f4
    cvt.s.w    $f9, $f9
    mul.s      $f13, $f30, $f22
    add.s      $f12, $f12, $f14
    mul.s      $f14, $f9, $f6
    add.s      $f11, $f11, $f26
    add.s      $f16, $f12, $f14                     /* $f16 = z'. */
    mul.s      $f10, $f9, $f24
    c.ole.s    $f16, $f29                           /* At or past the far limit. */
    bc1tl      .Lpoint_depth_known
     addiu      $t3, $zero, OUT_FAR
    c.ole.s    $f0, $f16                            /* z' >= 0: behind the viewer. */
    bc1tl      .Lpoint_depth_known
     addiu      $t3, $zero, OUT_BEHIND
    or         $t3, $zero, $zero
.Lpoint_depth_known:
    add.s      $f13, $f11, $f13
    mul.s      $f12, $f18, $f1
    add.s      $f14, $f13, $f10                     /* $f14 = x'. */
    mul.s      $f11, $f30, $f3
    mfc1       $at, $f14                            /* Its sign. */
    add.s      $f12, $f12, $f7
    mul.s      $f10, $f9, $f5
    add.s      $f12, $f12, $f11
    abs.s      $f13, $f14
    add.s      $f12, $f12, $f10                     /* $f12 = y'. */
    mul.s      $f13, $f13, $f28                     /* -factor * |x'|. */
    abs.s      $f11, $f12
    c.ole.s    $f16, $f13                           /* Inside the side planes? */
    mul.s      $f11, $f11, $f27                     /* -factor * |y'|. */
    bc1t       .Lpoint_x_known
     c.ole.s    $f16, $f11                          /* Inside the top and bottom planes? (Delay slot; tested below.) */
    bltzl      $at, .Lpoint_x_known
     ori        $t3, $t3, OUT_X_NEGATIVE
    ori        $t3, $t3, OUT_X_POSITIVE
.Lpoint_x_known:
    bc1t       .Lpoint_y_known
     mfc1       $at, $f12                           /* Sign of y' (delay slot). */
    bltzl      $at, .Lpoint_y_known
     ori        $t3, $t3, OUT_Y_NEGATIVE
    ori        $t3, $t3, OUT_Y_POSITIVE
.Lpoint_y_known:
    bnez       $t9, .Lpoint_done                    /* Goes to the same place either way; $t9 is not set for this routine. */
     nop
.Lpoint_done:
    jr         $ra
     nop
.size func_150A5AB8, . - func_150A5AB8

/* Original alignment to 16 bytes. */
    nop
    nop
    nop

/* The unit's .rodata, 0x8009F690-0x8009F694 and padding to 0x8009F6A0. The code above loads
 * the constant with lwc1 at one place. The integrated link checks that
 * this section is 0x10 bytes. */
.section .rodata
.balign 4
.globl D_8009F690
D_8009F690:
    .float 0.1                                  /* 0.1; func_150A5610 loads it at 0x150A5698. */
.balign 16
