/* US game: Huffman tree and row index of the visibility data. Maintained
 * source, not generated disassembly.
 *
 * Evidence: docs/evidence/boundaries/game/families/game_raw_handwritten_function_review.md
 *           docs/evidence/boundaries/game/families/game_blocked_handwritten_function_review.md
 *           docs/evidence/data-layout/us_visibility_reconstruction.md
 *           docs/evidence/data-layout/us_visibility_padding.md
 *
 * ROM-relative 0x183D0:0x186D0, two routines:
 *
 *   func_150183D0  build the tree, then find where each row starts
 *   func_15018500  build the tree; private to func_150183D0
 *
 * The visibility data of a scene is a Huffman stream of rows. All rows have
 * the same number of bytes when decoded, but different lengths in the stream.
 * func_150183D0 walks the whole stream once and notes the start of every row,
 * so that func_150A6760 can decode a single row later.
 *
 * Results, all read by func_150A6760:
 *   D_800BE5D0  the stream (func_150025FC clears it when there is none)
 *   D_800BE5D4  row starts, 4 bytes per row
 *   D_800BE5D8  the tree
 *
 * Codebook, as loaded from the bank:
 *   +0  word: bytes to allocate for the tree
 *   +4  256 pairs of words, one per byte value: code, length in bits. The
 *       code is right-aligned and its highest bit comes first. Length 0 means
 *       that the value does not occur.
 *
 * Tree node, three signed halfwords:
 *   +0  the decoded byte value in a leaf, -1 in an inner node
 *   +2  child for a 0 bit
 *   +4  child for a 1 bit
 * A child is a byte offset from the root, 0 when there is none.
 *
 * Do not change: delay slots, several of which run on both sides of a branch;
 * the absolute j inside each routine; the private contract described at
 * func_15018500, which ties it to the frame of func_150183D0.
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* Frame of func_150183D0. */
.equ FRAME_SIZE,            0x38
.equ SAVED_S0,              0x10            /* $s0-$s7 at 0x10-0x2C */
.equ SAVED_RA,              0x30
.equ ARG_ROW_BYTES,         0x38            /* the caller's slots for $a0-$a3 */
.equ ARG_ROW_COUNT,         0x3C
.equ ARG_STREAM,            0x40
.equ ARG_CODEBOOK,          0x44            /* also read by func_15018500 */
.equ ARG_FIFTH,             0x48

/* Codebook. */
.equ BOOK_TREE_BYTES,       0x0
.equ BOOK_PAIRS,            0x4
.equ PAIR_CODE,             0x0
.equ PAIR_LENGTH,           0x4
.equ PAIR_SIZE,             0x8
.equ PAIR_SIZE_SHIFT,       3
.equ LAST_VALUE,            0xFF

/* Tree node. */
.equ NODE_VALUE,            0x0
.equ NODE_CHILD_0,          0x2
.equ NODE_CHILD_1,          0x4
.equ NODE_SIZE,             0x6
.equ NODE_INNER,            -0x1            /* NODE_VALUE of an inner node */

/* Row start. */
.equ ROW_BYTE,              0x0             /* index of the stream byte in use */
.equ ROW_BITS,              0x2             /* bits of that byte not yet read */
.equ ROW_SIZE,              0x4
.equ ROW_SIZE_SHIFT,        2


.type func_150183D0, @function
/* func_150183D0: build the tree and find where each row starts.
 *   Called from C as func_150183D0(row bytes, row count, stream, codebook) by
 *   func_150025FC (src/done/game/game_2DF70.c).
 *   Inputs:   $a0 = decoded bytes per row, $a1 = number of rows,
 *             $a2 = Huffman stream, $a3 = codebook.
 *             The slot of a fifth argument is loaded into $s3 and never used;
 *             the caller passes four.
 *   Outputs:  D_800BE5D0, D_800BE5D4 and D_800BE5D8 (see the file header).
 *             No return value.
 *   Keeps:    $s0-$s7. $s4 is saved because func_15018500 changes it;
 *             $s5-$s7 are saved but neither routine changes them.
 *   Clobbers: $at, $v0, $v1, $a0-$a3, $t0-$t9, and what func_10003C40 does.
 *   Both loops test only for equality after a pass, so a count of 0 does
 *   not stop. The result of the allocation is not checked.
 */
.globl func_150183D0
func_150183D0:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, SAVED_S0($sp)
    sw         $s1, SAVED_S0+0x04($sp)
    sw         $s2, SAVED_S0+0x08($sp)
    sw         $s3, SAVED_S0+0x0C($sp)
    sw         $s4, SAVED_S0+0x10($sp)
    sw         $s5, SAVED_S0+0x14($sp)
    sw         $s6, SAVED_S0+0x18($sp)
    sw         $s7, SAVED_S0+0x1C($sp)
    sw         $ra, SAVED_RA($sp)
    sw         $a0, ARG_ROW_BYTES($sp)
    sw         $a1, ARG_ROW_COUNT($sp)
    sw         $a2, ARG_STREAM($sp)
    sw         $a3, ARG_CODEBOOK($sp)               /* func_15018500 reads this slot itself. */
    jal        func_15018500                        /* Build the tree; $a3 still holds the codebook. */
     nop
    lw         $s1, ARG_ROW_COUNT($sp)              /* Fetch the arguments from their slots: the call used up $a0-$a3. */
    lw         $s0, ARG_ROW_BYTES($sp)
    lw         $s2, ARG_STREAM($sp)
    lw         $s3, ARG_FIFTH($sp)                  /* Not used. */
    lui        $at, %hi(D_800BE5D0)
    sw         $s2, %lo(D_800BE5D0)($at)
    sll        $a0, $s1, ROW_SIZE_SHIFT
    addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x0
    jal        func_10003C40                        /* Allocate the row starts: (size, 1, 0, 0). */
     addiu      $a3, $zero, 0x0
    lui        $at, %hi(D_800BE5D4)
    sw         $v0, %lo(D_800BE5D4)($at)
    or         $t2, $v0, $zero                      /* Next row start to fill. */
    addiu      $t3, $zero, -0x1                     /* Index of the byte in $t7; none loaded yet. */
    addiu      $t4, $zero, 0x0                      /* Bits of $t7 not yet read. */
    addiu      $t1, $zero, 0x0                      /* Rows done. */
    lui        $t5, %hi(D_800BE5D8)
    lw         $t5, %lo(D_800BE5D8)($t5)            /* Root of the tree. */
/* One pass notes the start of one row and walks over its symbols. The first
 * row gets byte index -1 with 0 bits left; func_150A6760 reads the index
 * back as an unsigned halfword, 0xFFFF, so for row 0 its first byte would come
 * from stream + 0x10000 and not from the start of the stream. Whether row 0 is
 * ever requested was not checked.
 */
.Lrows_next_row:
    addiu      $t0, $zero, 0x0                      /* Symbols done in this row. */
    sh         $t3, ROW_BYTE($t2)
    sh         $t4, ROW_BITS($t2)
    addiu      $t2, $t2, ROW_SIZE
.Lrows_next_symbol:
    or         $t6, $t5, $zero                      /* Start again at the root. */
/* Look at one node; entered only from inside func_150183D0. The value of a
 * leaf is only tested for its sign: the rows are measured, not decoded.
 */
.globl func_15018470
func_15018470:
    lh         $t9, NODE_VALUE($t6)
    bltz       $t9, .Lrows_inner_node               /* Negative: inner node. */
     nop
    j          func_150184B8                        /* Leaf: the symbol ends here. */
     nop
.Lrows_inner_node:
    bnez       $t4, .Lrows_take_bit                 /* Bits left in the current byte. */
     addiu      $t4, $t4, -0x1                      /* Runs on both sides; replaced below after a new byte. */
    lbu        $t7, 0x0($s2)                        /* Next stream byte, highest bit first. */
    addiu      $s2, $s2, 0x1
    addiu      $t3, $t3, 0x1
    addiu      $t4, $zero, 0x7
.Lrows_take_bit:
    srlv       $t9, $t7, $t4
    andi       $t9, $t9, 0x1
    bnel       $t9, $zero, .Lrows_descend
     lh         $t9, NODE_CHILD_1($t6)              /* Bit 1; only when the branch is taken (branch-likely). */
    lh         $t9, NODE_CHILD_0($t6)               /* Bit 0. */
.Lrows_descend:
    j          func_15018470
     addu       $t6, $t9, $t5                       /* Offset from the root to the child's address. */
/* End of a symbol; entered only from inside func_150183D0. */
.globl func_150184B8
func_150184B8:
    addiu      $t0, $t0, 0x1
    bne        $t0, $s0, .Lrows_next_symbol         /* More symbols in this row. */
     nop
    addiu      $t1, $t1, 0x1
    bne        $t1, $s1, .Lrows_next_row            /* More rows. */
     nop
    lw         $s0, SAVED_S0($sp)
    lw         $s1, SAVED_S0+0x04($sp)
    lw         $s2, SAVED_S0+0x08($sp)
    lw         $s3, SAVED_S0+0x0C($sp)
    lw         $s4, SAVED_S0+0x10($sp)
    lw         $s5, SAVED_S0+0x14($sp)
    lw         $s6, SAVED_S0+0x18($sp)
    lw         $s7, SAVED_S0+0x1C($sp)
    lw         $ra, SAVED_RA($sp)
    addiu      $sp, $sp, FRAME_SIZE
    jr         $ra
     nop
.size func_150183D0, . - func_150183D0

.type func_15018500, @function
/* func_15018500: build the Huffman tree from the codebook.
 *   Entered only by the jal in func_150183D0. It does not follow o32: it
 *   has no frame, keeps its return address in $s4 across the call to
 *   func_10003C40 and returns with jr $s4. $sp is still the caller's, so
 *   ARG_CODEBOOK($sp) is the slot where func_150183D0 stored $a3.
 *   Inputs:   $a3 = codebook, and the same pointer at 0x44($sp).
 *   Outputs:  D_800BE5D8 = the tree; $v0 = the same pointer, which the caller
 *             does not use.
 *   Keeps:    $s5-$s7, $sp.
 *   Clobbers: $s0-$s4 without saving them, $at, $v0, $v1, $a0-$a3, $t0-$t6,
 *             $t8, $t9, $ra, and what func_10003C40 does.
 *
 *   The values are inserted in order, 0 to 255. A new leaf goes to the first
 *   free place on the path of its code, even if bits of the code remain.
 *   When a later code runs into that leaf, both are moved down until their
 *   bits differ. A leaf therefore ends at the first bit that tells its code
 *   from every other one. That is before the last bit of the code only if
 *   the set of codes is incomplete; the walk in func_150183D0 would then
 *   also read fewer bits than the code has.
 *   Nothing checks that the nodes fit the allocation, or that no code is the
 *   beginning of another.
 */
.globl func_15018500
func_15018500:
    or         $s4, $ra, $zero                      /* Return address. */
    lw         $a0, BOOK_TREE_BYTES($a3)            /* Size of the tree in bytes. */
    addiu      $a1, $zero, 0x1
    addiu      $a2, $zero, 0x0
    jal        func_10003C40                        /* Allocate the tree: (size, 1, 0, 0). */
     addiu      $a3, $zero, 0x0
    lui        $at, %hi(D_800BE5D8)
    sw         $v0, %lo(D_800BE5D8)($at)
    lw         $a3, ARG_CODEBOOK($sp)               /* Codebook again, from the caller's frame. */
    addiu      $a3, $a3, BOOK_PAIRS
    or         $s0, $a3, $zero                      /* $s0 = first pair, for looking up earlier values. */
    addiu      $t6, $v0, NODE_SIZE                  /* $t6 = next unused node, after the root. */
    addiu      $t8, $zero, 0x0                      /* $t8 = value being inserted. */
    addiu      $t3, $zero, 0x1                      /* $t3 = 1, shifted to make bit masks. */
    addiu      $t9, $zero, NODE_INNER
    sh         $t9, NODE_VALUE($v0)                 /* The root: an inner node without children. */
    sh         $zero, NODE_CHILD_0($v0)
    sh         $zero, NODE_CHILD_1($v0)
/* One pass inserts one value. */
.Ltree_next_value:
    lw         $t1, PAIR_CODE($a3)
    lw         $t0, PAIR_LENGTH($a3)
    beqz       $t0, func_150186B0                   /* Length 0: the value does not occur. */
     addiu      $t0, $t0, -0x1                      /* $t0 = number of the code bit to look at; highest first. */
    or         $t4, $v0, $zero                      /* Start at the root. */
/* One pass follows one bit of the code from node $t4. */
.Ltree_next_bit:
    sllv       $t2, $t3, $t0
    and        $t2, $t1, $t2                        /* Not zero when the bit is 1. */
    lh         $t9, NODE_VALUE($t4)
    addiu      $at, $zero, NODE_INNER
    bne        $t9, $at, .Ltree_leaf_in_way         /* An earlier value's leaf is in the way. */
     nop
    or         $t5, $t4, $zero                      /* $t5 = parent. */
    bnel       $t2, $zero, .Ltree_have_child
     lh         $t4, NODE_CHILD_1($t4)              /* Bit 1; only when the branch is taken (branch-likely). */
    lh         $t4, NODE_CHILD_0($t4)               /* Bit 0. */
.Ltree_have_child:
    bnez       $t4, .Ltree_child_exists             /* There is a child: go on from it. */
     addu       $t4, $t4, $v0                       /* Runs on both sides: offset to address. */
/* No child: put the leaf of this value here. */
    or         $t4, $t6, $zero
    addiu      $t6, $t6, NODE_SIZE
    sh         $t8, NODE_VALUE($t4)                 /* Value. */
    sh         $zero, NODE_CHILD_0($t4)
    sh         $zero, NODE_CHILD_1($t4)
    subu       $t9, $t4, $v0                        /* Offset of the leaf from the root. */
    bnel       $t2, $zero, .Ltree_leaf_linked
     sh         $t9, NODE_CHILD_1($t5)              /* Child for bit 1; only when the branch is taken (branch-likely). */
    sh         $t9, NODE_CHILD_0($t5)               /* Child for bit 0. */
.Ltree_leaf_linked:
    j          func_150186B0                        /* Done with this value. */
     nop
/* Node $t4 is the leaf of an earlier value. Fetch the code of that value and
 * compare the two codes from this depth on.
 */
.Ltree_leaf_in_way:
    lhu        $t9, NODE_VALUE($t4)
    sll        $t9, $t9, PAIR_SIZE_SHIFT
    addu       $t9, $t9, $s0
    lw         $s3, PAIR_LENGTH($t9)                /* $s3 = length of the earlier code. */
    lw         $t9, PAIR_CODE($t9)                  /* $t9 = the earlier code. */
    lw         $s1, PAIR_LENGTH($a3)
    subu       $s1, $s1, $t0                        /* $s1 = position of the bit, counted from 1 at the top. */
/* Compare one bit; entered only from inside func_15018500. */
.globl func_150185D4
func_150185D4:
    srlv       $s2, $t1, $t0
    andi       $s2, $s2, 0x1                        /* Bit of the new code. */
    subu       $t2, $s3, $s1
    srlv       $t2, $t9, $t2
    andi       $t2, $t2, 0x1                        /* Bit of the earlier code at the same position. */
    bne        $s2, $t2, .Ltree_split               /* They differ: split here. */
     nop
/* Same bit: move the earlier leaf one level down, into a new node $s2, and
 * turn $t4 into an inner node with that one child.
 */
    addiu      $s1, $s1, 0x1                        /* Next position in the earlier code. */
    addiu      $t0, $t0, -0x1                       /* Next bit of the new code. */
    or         $s2, $t6, $zero
    addiu      $t6, $t6, NODE_SIZE
    lh         $v1, NODE_VALUE($t4)
    sh         $v1, NODE_VALUE($s2)
    lh         $v1, NODE_CHILD_0($t4)
    sh         $v1, NODE_CHILD_0($s2)
    lh         $v1, NODE_CHILD_1($t4)
    sh         $v1, NODE_CHILD_1($s2)
    addiu      $v1, $zero, NODE_INNER
    sh         $v1, NODE_VALUE($t4)
    beqz       $t2, .Ltree_moved_to_0
     subu       $v1, $s2, $v0                       /* Runs on both sides: offset of the moved leaf. */
    sh         $zero, NODE_CHILD_0($t4)             /* Bit 1: the leaf is child 1. */
    j          func_1501863C
     sh         $v1, NODE_CHILD_1($t4)
.Ltree_moved_to_0:
    sh         $v1, NODE_CHILD_0($t4)               /* Bit 0: the leaf is child 0. */
    sh         $zero, NODE_CHILD_1($t4)
/* Both cases meet here; entered only from inside func_15018500. */
.globl func_1501863C
func_1501863C:
    j          func_150185D4
     or         $t4, $s2, $zero                     /* Go on from the moved leaf. */
/* The bits differ: node $t4 becomes an inner node with two leaves, the
 * earlier value in a new node $t9 and the new value in a new node $s3.
 */
.Ltree_split:
    or         $t9, $t6, $zero
    addiu      $t6, $t6, NODE_SIZE
    lh         $s3, NODE_VALUE($t4)
    sh         $s3, NODE_VALUE($t9)
    lh         $s3, NODE_CHILD_0($t4)
    sh         $s3, NODE_CHILD_0($t9)
    lh         $s3, NODE_CHILD_1($t4)
    sh         $s3, NODE_CHILD_1($t9)
    or         $s3, $t6, $zero
    addiu      $t6, $t6, NODE_SIZE
    sh         $t8, NODE_VALUE($s3)                 /* Value. */
    sh         $zero, NODE_CHILD_0($s3)
    sh         $zero, NODE_CHILD_1($s3)
    addiu      $s1, $zero, NODE_INNER
    sh         $s1, NODE_VALUE($t4)
    subu       $t9, $t9, $v0                        /* Offset of the earlier value's leaf. */
    beqz       $t2, .Ltree_split_earlier_0          /* $t2 = bit of the earlier code. */
     subu       $s3, $s3, $v0                       /* Runs on both sides: offset of the new leaf. */
    sh         $s3, NODE_CHILD_0($t4)               /* Earlier code has 1: new leaf is child 0. */
    j          func_150186A0
     sh         $t9, NODE_CHILD_1($t4)
.Ltree_split_earlier_0:
    sh         $t9, NODE_CHILD_0($t4)               /* Earlier code has 0: its leaf is child 0. */
    sh         $s3, NODE_CHILD_1($t4)
/* Both cases meet here; entered only from inside func_15018500. */
.globl func_150186A0
func_150186A0:
    j          func_150186B0
     nop
/* Existing child: go on with the next bit. If the code has no bits left, the
 * value gets no leaf.
 */
.Ltree_child_exists:
    bnez       $t0, .Ltree_next_bit
     addiu      $t0, $t0, -0x1
/* Next value; entered only from inside func_15018500. */
.globl func_150186B0
func_150186B0:
    addiu      $a3, $a3, PAIR_SIZE
    addiu      $at, $zero, LAST_VALUE
    bne        $t8, $at, .Ltree_next_value          /* Values 0 to 255. */
     addiu      $t8, $t8, 0x1
    jr         $s4                                  /* Return through $s4. */
     nop
.size func_15018500, . - func_15018500

/* Original alignment. */
    nop
    nop
