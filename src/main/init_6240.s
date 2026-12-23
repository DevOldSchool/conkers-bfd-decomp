/* US main: unpacker for deflate streams. Maintained source, not generated
 * disassembly.
 *
 * Evidence: docs/evidence/boundaries/main/main_handwritten_family_boundaries.md
 *           docs/evidence/boundaries/main/main_maintained_assembly.md
 *
 * One original object, ROM 0x6240:0x71D0, ten routines:
 *
 *   func_80006240  o32 wrapper round func_8000625C
 *   func_8000625C  unpack one stream; owns the shared frame
 *   func_8000632C  loop over the blocks of the stream
 *   func_80006380  read a block header and run the block
 *   func_80006424  block with its own code tables
 *   func_80006828  stored block
 *   func_8000692C  block with the fixed code tables
 *   func_8000696C  build a decoding table from a list of code lengths
 *   func_80006E00  decode literals and copies until the end of a block
 *   func_8000709C  build the fixed code tables once
 *
 * Only func_80006240, func_8000625C and func_8000709C follow o32 towards
 * their callers. The others are internal and have no frame of their own.
 * func_8000632C, func_80006380, func_80006424 and func_8000692C keep their
 * return address in a slot of the caller's shared frame; func_80006828,
 * func_8000696C and func_80006E00 are leaves. They share this state:
 *
 *   $s7   next input byte
 *   $gp   bit buffer, next bit at bit 0
 *   $fp   number of valid bits in $gp
 *   $s6   base of the decoding-table area (4-byte entries)
 *   $f16  output base           (integer word, moved with mtc1/mfc1)
 *   $f17  bytes written so far
 *   $f18  output limit: a stored block or a copy that would bring the
 *         count to it or past it is an error; a literal is not checked
 *   $f19  index of the next unused table entry
 *
 * A table entry is four bytes:
 *   +0  operation: 0-14 extra bits follow, 15 end of block, 16 literal,
 *       17 and up a link to a second-level table indexed by (op - 16) bits,
 *       99 not a valid code
 *   +1  bits this entry consumes
 *   +2  halfword: the literal, the base value, or the index of the linked table
 *
 * The algorithm and its table layout are those of the public inflate
 * decoder; the code here is its own hand-written version.
 *
 * Data (names kept from the reference; meanings read from this code):
 *   D_8002C0C0  halfwords, entry n = mask of n low bits
 *   D_8002C15C  bytes, order in which code-length code lengths are stored
 *   D_8002C0E2 / D_8002C16F  length codes: base values (halfwords) / extra bits (bytes)
 *   D_8002C120 / D_8002C18E  distance codes: base values / extra bits
 *   D_8003BE90  table area of the fixed codes; func_8000692C takes the
 *               literal table at D_8003BE94 and the distance table at D_8003C858
 */
.include "macro.inc"
.set noat
.set noreorder
.set gp=64
.section .text, "ax"
.balign 4

/* The shared frame, allocated by func_8000625C and by func_8000709C. */
.equ FRAME_SIZE,            0xA88
.equ FRAME_COUNTS,          0x000           /* 17 words: number of codes of each length */
.equ FRAME_TABLE_STACK,     0x044           /* table address at each level */
.equ FRAME_VALUES,          0x084           /* code numbers in order of length */
.equ FRAME_OFFSETS,         0x504           /* running bit pattern or offset per level/length */
.equ FRAME_LENGTHS,         0x548           /* words: code length of each code */
.equ FIXED_LIT_INDEX,       0x9C8           /* func_8000709C only: outputs of its two builds */
.equ FIXED_LIT_BITS,        0x9CC
.equ FIXED_DIST_INDEX,      0x9D0
.equ FIXED_DIST_BITS,       0x9D4
.equ FRAME_LIT_INDEX,       0xA38           /* halfword: table index of the code-length table, then of the literal/length table */
.equ FRAME_DIST_INDEX,      0xA3A           /* halfword: table index of the distance table */
.equ FRAME_LIT_BITS,        0xA3C           /* first-level bits of the code-length table, then of the literal/length table */
.equ FRAME_DIST_BITS,       0xA40           /* first-level bits of the distance table */
.equ FRAME_RA_BLOCK_BODY,   0xA44           /* return address of func_80006424 / func_8000692C */
.equ FRAME_SAVED_S0,        0xA48           /* $s0-$s7 at 0xA48-0xA64 */
.equ FRAME_RA_BLOCK,        0xA68           /* return address of func_80006380 */
.equ FRAME_RA_STREAM,       0xA6C           /* return address of func_8000632C */
.equ FRAME_LAST_BLOCK,      0xA70           /* set from the block header's first bit */
.equ FRAME_SAVED_S6_FIXED,  0xA74           /* func_8000692C's copy of $s6 */
.equ FRAME_SAVED_FP,        0xA78
.equ FRAME_SAVED_GP,        0xA7C
.equ FRAME_SAVED_RA,        0xA80

.equ STREAM_MAGIC,          0x1172          /* first halfword of a stream with a 2-byte header */
.equ OUTPUT_LIMIT_DEFAULT,  0x70000000

.equ OP_END_OF_BLOCK,       0xF
.equ OP_LITERAL,            0x10
.equ OP_INVALID,            0x63

.equ BLOCK_STORED,          0
.equ BLOCK_FIXED,           1
.equ BLOCK_DYNAMIC,         2



/* func_80006240: call func_8000625C and return its result.
 *   Inputs, outputs: as func_8000625C.
 *   The 0x10 frame keeps $ra at 0($sp), where o32 has the callee's
 *   argument area; func_8000625C does not use that area.
 */
.type func_80006240, @function
.globl func_80006240
func_80006240:
    addiu      $sp, $sp, -0x10
    sw         $ra, 0x0($sp)
    jal        func_8000625C
     nop
    lw         $ra, 0x0($sp)
    jr         $ra
     addiu      $sp, $sp, 0x10
.size func_80006240, . - func_80006240

/* func_8000625C: unpack one stream.
 *   Inputs:   $a0 = packed data, $a1 = where to write,
 *             $a2 = table area for the stream's own code tables.
 *   Outputs:  $v0 = bytes written, or 0 when the stream is bad.
 *   Keeps:    $s0-$s7, $fp, $gp, $ra (saved in the frame).
 *   Clobbers: $at, $a0-$a3, $t0-$t9, $f0-$f11, $f16-$f19.
 *   The first halfword decides the header: 0x1172 means two bytes to
 *   skip, anything else four.
 *   The output limit is the distance to the packed data or to the table
 *   area, whichever lies above the output and nearer. Stored blocks and
 *   copies are checked against it; literal bytes are not.
 */
.type func_8000625C, @function
.globl func_8000625C
func_8000625C:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, FRAME_SAVED_S0($sp)
    sw         $s1, (FRAME_SAVED_S0 + 0x04)($sp)
    sw         $s2, (FRAME_SAVED_S0 + 0x08)($sp)
    sw         $s3, (FRAME_SAVED_S0 + 0x0C)($sp)
    sw         $s4, (FRAME_SAVED_S0 + 0x10)($sp)
    sw         $s5, (FRAME_SAVED_S0 + 0x14)($sp)
    sw         $s6, (FRAME_SAVED_S0 + 0x18)($sp)
    sw         $s7, (FRAME_SAVED_S0 + 0x1C)($sp)
    sw         $fp, FRAME_SAVED_FP($sp)
    sw         $gp, FRAME_SAVED_GP($sp)
    sw         $ra, FRAME_SAVED_RA($sp)
    addiu      $s7, $a0, 0x2                        /* Input starts after a 2-byte header ... */
    mtc1       $a1, $f16                            /* Output base. */
    lwl        $t0, 0x0($a0)
    lwr        $t0, 0x3($a0)
    addiu      $t1, $zero, STREAM_MAGIC
    srl        $t0, $t0, 16
    beq        $t0, $t1, .Lstream_header_done
     or         $s6, $a2, $zero                     /* $s6 = table area (delay slot). */
    addiu      $s7, $s7, 0x2                        /* ... or after a 4-byte one. */
.Lstream_header_done:
    mtc1       $zero, $f17                          /* Nothing written yet. */
    lui        $t2, (OUTPUT_LIMIT_DEFAULT >> 16)
    subu       $t0, $a0, $a1
    bgtzl      $t0, .Lstream_limit_tables           /* Packed data above the output: stop there. */
     or         $t2, $t0, $zero
.Lstream_limit_tables:
    subu       $t0, $a2, $a1
    bltz       $t0, .Lstream_limit_set
     slt        $at, $t0, $t2
    beqz       $at, .Lstream_limit_set
     nop
    or         $t2, $t0, $zero                      /* Table area above the output and nearer: stop there. */
.Lstream_limit_set:
    mtc1       $t2, $f18
    jal        func_8000632C
     nop
    bnez       $v0, .Lstream_bad
     mfc1       $v0, $f17                           /* Result: bytes written (delay slot; replaced by 0 on error). */
/* func_800062F0: common exit. */
.globl func_800062F0
func_800062F0:
    lw         $s0, FRAME_SAVED_S0($sp)
    lw         $s1, (FRAME_SAVED_S0 + 0x04)($sp)
    lw         $s2, (FRAME_SAVED_S0 + 0x08)($sp)
    lw         $s3, (FRAME_SAVED_S0 + 0x0C)($sp)
    lw         $s4, (FRAME_SAVED_S0 + 0x10)($sp)
    lw         $s5, (FRAME_SAVED_S0 + 0x14)($sp)
    lw         $s6, (FRAME_SAVED_S0 + 0x18)($sp)
    lw         $s7, (FRAME_SAVED_S0 + 0x1C)($sp)
    lw         $fp, FRAME_SAVED_FP($sp)
    lw         $gp, FRAME_SAVED_GP($sp)
    lw         $ra, FRAME_SAVED_RA($sp)
    jr         $ra
     addiu      $sp, $sp, FRAME_SIZE
.Lstream_bad:
    j          func_800062F0
     addiu      $v0, $zero, 0x0
.size func_8000625C, . - func_8000625C

/* func_8000632C: run blocks until one is marked last.
 *   Outputs:  $v0 = 0, or the block's error code.
 *   Starts with an empty bit buffer. At the end it steps $s7 back over
 *   whole bytes that were fetched but not used.
 */
.type func_8000632C, @function
.globl func_8000632C
func_8000632C:
    sw         $ra, FRAME_RA_STREAM($sp)
    mtc1       $zero, $f17
    addiu      $gp, $zero, 0x0
    addiu      $fp, $zero, 0x0
.Lstream_next_block:
    mtc1       $zero, $f19                          /* Table entries start again at 0 for every block. */
    jal        func_80006380
     addiu      $a0, $sp, 0xA70
    bnez       $v0, .Lstream_return
     lw         $t3, FRAME_LAST_BLOCK($sp)
    beqz       $t3, .Lstream_next_block             /* Not the last block: go on. */
     slti       $at, $fp, 0x8
    bnez       $at, .Lstream_done
     nop
.Lstream_unread_byte:
    addiu      $fp, $fp, -0x8
    slti       $at, $fp, 0x8
    beqz       $at, .Lstream_unread_byte
     addiu      $s7, $s7, -0x1
.Lstream_done:
    addiu      $v0, $zero, 0x0
.Lstream_return:
    lw         $ra, FRAME_RA_STREAM($sp)
    jr         $ra
     nop
.size func_8000632C, . - func_8000632C

/* func_80006380: read the 3-bit block header and run the block.
 *   Inputs:   $a0 = where to store the last-block flag.
 *   Outputs:  $v0 = 0, the block's error code, or 2 for block type 3.
 */
.type func_80006380, @function
.globl func_80006380
func_80006380:
    sw         $ra, FRAME_RA_BLOCK($sp)
    slti       $at, $fp, 0x3
    beqz       $at, .Lheader_have_bits
     nop
    lbu        $at, 0x0($s7)
.Lheader_fetch:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x3
    bnel       $at, $zero, .Lheader_fetch
     lbu        $at, 0x0($s7)
.Lheader_have_bits:
    andi       $at, $gp, 0x1
    sw         $at, 0x0($a0)                        /* Bit 0: last block. */
    srl        $t3, $gp, 1
    andi       $t3, $t3, 0x3                        /* Bits 1-2: block type. */
    srl        $gp, $gp, 3
    addiu      $fp, $fp, -0x3
    addiu      $at, $zero, BLOCK_DYNAMIC
    bne        $t3, $at, .Lheader_not_dynamic
     nop
    jal        func_80006424
     nop
    j          func_80006418
     nop
.Lheader_not_dynamic:
    bnez       $t3, .Lheader_not_stored             /* Type 0: stored. */
     addiu      $at, $zero, BLOCK_FIXED
    jal        func_80006828
     nop
    j          func_80006418
     nop
.Lheader_not_stored:
    bne        $t3, $at, .Lheader_bad_type
     nop
    jal        func_8000692C
     nop
    j          func_80006418
     nop
.Lheader_bad_type:
    addiu      $v0, $zero, 0x2
/* func_80006418: common exit. */
.globl func_80006418
func_80006418:
    lw         $ra, FRAME_RA_BLOCK($sp)
    jr         $ra
     nop
.size func_80006380, . - func_80006380

/* func_80006424: block that carries its own code tables.
 *   Outputs:  $v0 = 0, or 1 when the block is bad.
 *   Reads the three counts, the code lengths of the code-length code,
 *   then the lengths of the literal/length and distance codes, builds
 *   both tables and decodes the block.
 *   The result of the first table build is not tested.
 */
.type func_80006424, @function
.globl func_80006424
func_80006424:
    sw         $ra, FRAME_RA_BLOCK_BODY($sp)
    lui        $t5, %hi(D_8002C15C)
    addiu      $t5, $t5, %lo(D_8002C15C)            /* Storage order of the code-length code lengths. */
    slti       $at, $fp, 0xE
    beqz       $at, .Ldyn_have_counts
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_counts:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0xE
    bnel       $at, $zero, .Ldyn_fetch_counts
     lbu        $at, 0x0($s7)
.Ldyn_have_counts:
    andi       $t2, $gp, 0x1F
    addiu      $t2, $t2, 0x101                      /* $t2 = number of literal/length codes (257 + 5 bits). */
    andi       $t3, $gp, 0x3E0
    srl        $t3, $t3, 5
    addiu      $t3, $t3, 0x1                        /* $t3 = number of distance codes (1 + 5 bits). */
    andi       $t1, $gp, 0x3C00
    srl        $t1, $t1, 10
    addiu      $t1, $t1, 0x4                        /* $t1 = number of code-length code lengths (4 + 4 bits). */
    srl        $gp, $gp, 14
    addiu      $fp, $fp, -0xE
    slti       $at, $t2, 0x11F
    beqz       $at, .Ldyn_bad                       /* More than 286 literal/length codes: bad. */
     slti       $at, $t3, 0x1F
    beqz       $at, .Ldyn_bad                       /* More than 30 distance codes: bad. */
     addiu      $s1, $zero, 0x0
.Ldyn_read_clen:
    slti       $at, $fp, 0x3
    beqz       $at, .Ldyn_have_clen
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_clen:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x3
    bnel       $at, $zero, .Ldyn_fetch_clen
     lbu        $at, 0x0($s7)
.Ldyn_have_clen:
    addu       $t8, $t5, $s1
    lbu        $t8, 0x0($t8)
    sll        $t8, $t8, 2
    addu       $t8, $t8, $sp
    andi       $at, $gp, 0x7
    sw         $at, FRAME_LENGTHS($t8)              /* Three bits each, stored in the table's order. */
    srl        $gp, $gp, 3
    addiu      $fp, $fp, -0x3
    addiu      $s1, $s1, 0x1
    slt        $at, $s1, $t1
    bnez       $at, .Ldyn_read_clen
     slti       $at, $s1, 0x13
    beqz       $at, .Ldyn_build_clen
.Ldyn_clear_clen:
     addu       $t8, $t5, $s1
    lbu        $t8, 0x0($t8)
    addiu      $s1, $s1, 0x1
    sll        $t8, $t8, 2
    addu       $t8, $t8, $sp
    sw         $zero, FRAME_LENGTHS($t8)            /* The lengths not sent are 0. */
    slti       $at, $s1, 0x13
    bnez       $at, .Ldyn_clear_clen
.Ldyn_build_clen:
     addiu      $t8, $zero, 0x7
    sw         $t8, FRAME_LIT_BITS($sp)             /* Ask for 7 first-level bits. */
    mtc1       $t2, $f0                             /* Keep the two counts across the call. */
    mtc1       $t3, $f1
    addiu      $a0, $sp, FRAME_LENGTHS
    addiu      $a1, $zero, 0x13
    addiu      $a2, $zero, 0x13
    addiu      $a3, $zero, 0x0
    addiu      $t7, $zero, 0x0
    addiu      $t8, $sp, 0xA38
    jal        func_8000696C                        /* Table for the 19 code-length codes. */
     addiu      $t9, $sp, 0xA3C
    mfc1       $t2, $f0
    mfc1       $t3, $f1
    lui        $t6, %hi(D_8002C0C0)
    addiu      $t6, $t6, %lo(D_8002C0C0)
    lhu        $s5, FRAME_LIT_INDEX($sp)
    lw         $t0, FRAME_LIT_BITS($sp)             /* $t0 = its first-level bits. */
    addu       $s4, $t2, $t3                        /* $s4 = lengths to read. */
    sll        $s3, $t0, 1
    addu       $s3, $s3, $t6
    addiu      $t9, $zero, 0x0
    addiu      $s2, $zero, 0x0
    slt        $at, $t9, $s4
    beqz       $at, .Ldyn_lengths_done
     lhu        $s3, 0x0($s3)                       /* $s3 = mask of $t0 bits. */
.Ldyn_read_length:
    slt        $at, $fp, $t0
    beqz       $at, .Ldyn_have_length
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_length:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $t0
    bnel       $at, $zero, .Ldyn_fetch_length
     lbu        $at, 0x0($s7)
.Ldyn_have_length:
    and        $s0, $gp, $s3
    addu       $s0, $s0, $s5
    sll        $s1, $s0, 2
    addu       $s1, $s1, $s6
    lbu        $s1, 0x1($s1)
    srlv       $gp, $gp, $s1                        /* Drop the code's bits. */
    subu       $fp, $fp, $s1
    sll        $s1, $s0, 2
    addu       $s1, $s1, $s6
    lhu        $s1, 0x2($s1)                        /* $s1 = the code: 0-15 a length, 16-18 a repeat. */
    slti       $at, $s1, 0x10
    beqz       $at, .Ldyn_code_16
     nop
    sll        $s2, $t9, 2
    addu       $s2, $s2, $sp
    sw         $s1, FRAME_LENGTHS($s2)              /* A length; remember it for code 16. */
    addiu      $t9, $t9, 0x1
    j          func_80006750
     or         $s2, $s1, $zero
.Ldyn_code_16:
    addiu      $at, $zero, 0x10
    bne        $s1, $at, .Ldyn_code_17_or_18
     nop
    slti       $at, $fp, 0x2
    beqz       $at, .Ldyn_have_rep2
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_rep2:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x2
    bnel       $at, $zero, .Ldyn_fetch_rep2
     lbu        $at, 0x0($s7)
.Ldyn_have_rep2:
    andi       $s1, $gp, 0x3
    addiu      $s1, $s1, 0x3                        /* Code 16: the previous length 3-6 more times. */
    srl        $gp, $gp, 2
    addiu      $fp, $fp, -0x2
    addu       $t8, $t9, $s1
    slt        $at, $s4, $t8
    bnez       $at, .Ldyn_bad                       /* Would pass the end of the list: bad. */
     sll        $t8, $t9, 2
    addu       $t8, $t8, $sp
.Ldyn_store_repeat:
    sw         $s2, FRAME_LENGTHS($t8)
    addiu      $t9, $t9, 0x1
    addiu      $s1, $s1, -0x1
    bnez       $s1, .Ldyn_store_repeat
     addiu      $t8, $t8, 0x4
    j          func_80006750
     nop
.Ldyn_code_17_or_18:
    addiu      $at, $zero, 0x11
    bne        $s1, $at, .Ldyn_code_18_bits
     nop
    slti       $at, $fp, 0x3
    beqz       $at, .Ldyn_have_rep3
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_rep3:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x3
    bnel       $at, $zero, .Ldyn_fetch_rep3
     lbu        $at, 0x0($s7)
.Ldyn_have_rep3:
    andi       $s1, $gp, 0x7
    addiu      $s1, $s1, 0x3                        /* Code 17: 3-10 zero lengths. */
    srl        $gp, $gp, 3
    addiu      $fp, $fp, -0x3
    addu       $t8, $t9, $s1
    slt        $at, $s4, $t8
    bnez       $at, .Ldyn_bad
     sll        $t8, $t9, 2
    addu       $t8, $t8, $sp
.Ldyn_store_zeros3:
    sw         $zero, FRAME_LENGTHS($t8)
    addiu      $t9, $t9, 0x1
    addiu      $s1, $s1, -0x1
    bnez       $s1, .Ldyn_store_zeros3
     addiu      $t8, $t8, 0x4
    j          func_80006750
     addiu      $s2, $zero, 0x0
.Ldyn_code_18_bits:
    slti       $at, $fp, 0x7
    beqz       $at, .Ldyn_have_rep7
     nop
    lbu        $at, 0x0($s7)
.Ldyn_fetch_rep7:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x7
    bnel       $at, $zero, .Ldyn_fetch_rep7
     lbu        $at, 0x0($s7)
.Ldyn_have_rep7:
    andi       $s1, $gp, 0x7F
    addiu      $s1, $s1, 0xB                        /* Code 18: 11-138 zero lengths. */
    srl        $gp, $gp, 7
    addiu      $fp, $fp, -0x7
    addu       $t8, $t9, $s1
    slt        $at, $s4, $t8
    bnez       $at, .Ldyn_bad
     sll        $t8, $t9, 2
    addu       $t8, $t8, $sp
.Ldyn_store_zeros7:
    sw         $zero, FRAME_LENGTHS($t8)
    addiu      $t9, $t9, 0x1
    addiu      $s1, $s1, -0x1
    bnez       $s1, .Ldyn_store_zeros7
     addiu      $t8, $t8, 0x4
    addiu      $s2, $zero, 0x0
/* func_80006750: loop test of the length list. */
.globl func_80006750
func_80006750:
    slt        $at, $t9, $s4
    bnez       $at, .Ldyn_read_length
     nop
.Ldyn_lengths_done:
    sh         $s5, FRAME_LIT_INDEX($sp)
    sh         $s0, FRAME_DIST_INDEX($sp)
    addiu      $t8, $zero, 0x9
    sw         $t8, FRAME_LIT_BITS($sp)             /* Ask for 9 first-level bits. */
    mtc1       $t2, $f0
    mtc1       $t3, $f1
    addiu      $a0, $sp, FRAME_LENGTHS
    or         $a1, $t2, $zero
    addiu      $a2, $zero, 0x101
    lui        $a3, %hi(D_8002C0E2)
    addiu      $a3, $a3, %lo(D_8002C0E2)
    lui        $t7, %hi(D_8002C16F)
    addiu      $t7, $t7, %lo(D_8002C16F)
    addiu      $t8, $sp, 0xA38
    jal        func_8000696C                        /* Literal/length table. */
     addiu      $t9, $sp, 0xA3C
    mfc1       $t2, $f0
    mfc1       $t3, $f1
    bnez       $v0, .Ldyn_bad
     addiu      $t8, $zero, 0x6
    sw         $t8, FRAME_DIST_BITS($sp)            /* Ask for 6 first-level bits. */
    sll        $a0, $t2, 2
    addu       $a0, $a0, $sp
    addiu      $a0, $a0, 0x548
    or         $a1, $t3, $zero
    addiu      $a2, $zero, 0x0
    lui        $a3, %hi(D_8002C120)
    addiu      $a3, $a3, %lo(D_8002C120)
    lui        $t7, %hi(D_8002C18E)
    addiu      $t7, $t7, %lo(D_8002C18E)
    addiu      $t8, $sp, 0xA3A
    jal        func_8000696C                        /* Distance table, from the lengths after the literal/length ones. */
     addiu      $t9, $sp, 0xA40
    bnez       $v0, .Ldyn_bad
     lhu        $a0, FRAME_LIT_INDEX($sp)
    sll        $a0, $a0, 2
    addu       $a0, $a0, $s6
    lhu        $a1, FRAME_DIST_INDEX($sp)
    sll        $a1, $a1, 2
    addu       $a1, $a1, $s6
    lw         $a2, FRAME_LIT_BITS($sp)
    jal        func_80006E00                        /* Decode the block with both tables. */
     lw         $a3, FRAME_DIST_BITS($sp)
    bnez       $v0, .Ldyn_bad
     nop
    j          func_8000681C
     addiu      $v0, $zero, 0x0
.Ldyn_bad:
    addiu      $v0, $zero, 0x1
/* func_8000681C: common exit. */
.globl func_8000681C
func_8000681C:
    lw         $ra, FRAME_RA_BLOCK_BODY($sp)
    jr         $ra
     nop
.size func_80006424, . - func_80006424

/* func_80006828: stored block.
 *   Outputs:  $v0 = 0, or 1 when the length check fails or the bytes
 *             would reach the output limit.
 *   Leaf: returns with jr $ra without using a frame slot.
 */
.type func_80006828, @function
.globl func_80006828
func_80006828:
    mfc1       $t2, $f17
    mfc1       $t6, $f18
    mfc1       $t7, $f16
    andi       $t3, $fp, 0x7
    srlv       $gp, $gp, $t3                        /* Drop the bits up to the next byte boundary. */
    subu       $fp, $fp, $t3
    slti       $at, $fp, 0x10
    beqz       $at, .Lstored_have_len
     nop
    lbu        $at, 0x0($s7)
.Lstored_fetch_len:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x10
    bnel       $at, $zero, .Lstored_fetch_len
     lbu        $at, 0x0($s7)
.Lstored_have_len:
    andi       $t3, $gp, 0xFFFF                     /* $t3 = length. */
    srl        $gp, $gp, 16
    addiu      $fp, $fp, -0x10
    slti       $at, $fp, 0x10
    beqz       $at, .Lstored_have_check
     nop
    lbu        $at, 0x0($s7)
.Lstored_fetch_check:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x10
    bnel       $at, $zero, .Lstored_fetch_check
     lbu        $at, 0x0($s7)
.Lstored_have_check:
    not        $t5, $gp
    andi       $t5, $t5, 0xFFFF
    bne        $t3, $t5, .Lstored_bad               /* The next 16 bits must be its complement. */
     srl        $gp, $gp, 16
    addiu      $fp, $fp, -0x10
    addu       $t5, $t2, $t3
    slt        $at, $t5, $t6
    beqz       $at, .Lstored_bad                    /* Would reach the limit: bad. */
     addu       $t5, $t7, $t2
    addu       $t2, $t2, $t3                        /* New byte count. */
    beqz       $t3, .Lstored_done
     addiu      $t3, $t3, -0x1
.Lstored_copy:
    slti       $at, $fp, 0x8
    beqz       $at, .Lstored_have_byte
     nop
    lbu        $at, 0x0($s7)
.Lstored_fetch_byte:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slti       $at, $fp, 0x8
    bnel       $at, $zero, .Lstored_fetch_byte
     lbu        $at, 0x0($s7)
.Lstored_have_byte:
    sb         $gp, 0x0($t5)
    addiu      $t5, $t5, 0x1
    srl        $gp, $gp, 8
    addiu      $fp, $fp, -0x8
    bnez       $t3, .Lstored_copy
     addiu      $t3, $t3, -0x1
.Lstored_done:
    mtc1       $t2, $f17
    jr         $ra
     addiu      $v0, $zero, 0x0
.Lstored_bad:
    jr         $ra
     addiu      $v0, $zero, 0x1
.size func_80006828, . - func_80006828

/* func_8000692C: block coded with the fixed tables.
 *   Outputs:  $v0 = 0. The result of func_80006E00 is replaced by 0 in
 *             the return's delay slot.
 *   Uses the tables func_8000709C built: 7 and 5 first-level bits.
 */
.type func_8000692C, @function
.globl func_8000692C
func_8000692C:
    sw         $ra, FRAME_RA_BLOCK_BODY($sp)
    sw         $s6, FRAME_SAVED_S6_FIXED($sp)
    lui        $s6, %hi(D_8003BE90)
    addiu      $s6, $s6, %lo(D_8003BE90)
    lui        $a0, %hi(D_8003BE94)
    addiu      $a0, $a0, %lo(D_8003BE94)
    lui        $a1, %hi(D_8003C858)
    addiu      $a1, $a1, %lo(D_8003C858)
    addiu      $a2, $zero, 0x7
    addiu      $a3, $zero, 0x5
    jal        func_80006E00
     nop
    lw         $s6, FRAME_SAVED_S6_FIXED($sp)
    lw         $ra, FRAME_RA_BLOCK_BODY($sp)
    jr         $ra
     addiu      $v0, $zero, 0x0
.size func_8000692C, . - func_8000692C

/* func_8000696C: build a decoding table.
 *   Inputs:   $a0 = code lengths (words), $a1 = number of codes,
 *             $a2 = number of codes that stand for themselves,
 *             $a3 = base values of the others (halfwords),
 *             $t7 = their extra-bit counts (bytes),
 *             $t8 = where to store the table's index (halfword),
 *             $t9 = address of the wanted first-level bits; the bits
 *                   used are stored back there.
 *   Outputs:  $v0 = 1 when $a1 is 0, or when the lengths do not use the
 *             code space exactly (too few or too many) and the longest
 *             is not 1 bit; otherwise 0. All-zero lengths give 0.
 *             Table entries are added at index $f19, which is advanced.
 *   Keeps:    $s0-$s7, $fp and $gp, parked in $f2-$f11 with no stack use.
 *   Clobbers: $at, $v0, $a0, $t0-$t6, $t8, $t9, $f2-$f11, $f19.
 *   Works in the caller's frame (func_8000625C's or func_8000709C's):
 *   counts, table stack, values, offsets.
 */
.type func_8000696C, @function
.globl func_8000696C
func_8000696C:
    beqz       $a1, .Lbuild_no_codes
     mtc1       $s0, $f2                            /* Park the callee-saved registers (first one in the delay slot). */
    mtc1       $s1, $f3
    mtc1       $s2, $f4
    mtc1       $s3, $f5
    mtc1       $s4, $f6
    mtc1       $s5, $f7
    mtc1       $s6, $f8
    mtc1       $s7, $f9
    mtc1       $fp, $f10
    mtc1       $gp, $f11
    mfc1       $s3, $f19                            /* $s3 = next unused table entry. */
    sd         $zero, 0x0($sp)                      /* Clear the 17 counts. */
    sd         $zero, 0x8($sp)
    sd         $zero, 0x10($sp)
    sd         $zero, 0x18($sp)
    sd         $zero, 0x20($sp)
    sd         $zero, 0x28($sp)
    sd         $zero, 0x30($sp)
    sd         $zero, 0x38($sp)
    sw         $zero, 0x40($sp)
    or         $t0, $a0, $zero
    or         $t1, $a1, $zero
.Lbuild_count:
    lw         $s7, 0x0($t0)
    addiu      $t0, $t0, 0x4
    sll        $s7, $s7, 2
    addu       $s7, $s7, $sp
    lw         $at, 0x0($s7)
    addiu      $t1, $t1, -0x1
    addiu      $at, $at, 0x1
    bnez       $t1, .Lbuild_count
     sw         $at, 0x0($s7)                       /* counts[length]++ */
    lw         $s7, 0x0($sp)
    beq        $s7, $a1, .Lbuild_empty              /* Every length is 0: an empty table. */
     lw         $t2, 0x0($t9)                       /* $t2 = wanted bits (delay slot). */
    addiu      $t3, $zero, 0x4
    sll        $t2, $t2, 2
    addiu      $at, $zero, 0x40
.Lbuild_find_shortest:
    addu       $s7, $t3, $sp
    lw         $s7, 0x0($s7)
    bnez       $s7, .Lbuild_have_shortest
     nop
    bne        $t3, $at, .Lbuild_find_shortest
     addiu      $t3, $t3, 0x4
.Lbuild_have_shortest:
    slt        $at, $t2, $t3
    beqz       $at, .Lbuild_bits_ge_shortest
     or         $t4, $t3, $zero                     /* $t4 = shortest length * 4. */
    or         $t2, $t3, $zero
.Lbuild_bits_ge_shortest:
    addiu      $t1, $zero, 0x40
.Lbuild_find_longest:
    addu       $s7, $t1, $sp
    lw         $s7, 0x0($s7)
    bnez       $s7, .Lbuild_have_longest
     nop
    addiu      $t1, $t1, -0x4
    bnez       $t1, .Lbuild_find_longest
     nop
.Lbuild_have_longest:
    slt        $at, $t1, $t2
    beqz       $at, .Lbuild_bits_le_longest
     or         $t5, $t1, $zero                     /* $t5 = longest length * 4. */
    or         $t2, $t1, $zero
.Lbuild_bits_le_longest:
    srl        $t2, $t2, 2
    sw         $t2, 0x0($t9)                        /* Report the first-level bits used. */
    addiu      $t9, $zero, 0x1
    srl        $s7, $t3, 2
    slt        $at, $t3, $t1
    beqz       $at, .Lbuild_left_over_last
     sllv       $t9, $t9, $s7
.Lbuild_left_over:
    addu       $s7, $t3, $sp
    lw         $s7, 0x0($s7)
    addiu      $t3, $t3, 0x4
    subu       $t9, $t9, $s7
    slt        $at, $t3, $t1
    bnez       $at, .Lbuild_left_over
     sll        $t9, $t9, 1
.Lbuild_left_over_last:
    addu       $s7, $t1, $sp
    lw         $at, 0x0($s7)
    sw         $t9, 0x0($s7)
    subu       $t9, $t9, $at                        /* $t9 = codes left unused by these lengths. */
    sw         $zero, 0x508($sp)
    addiu      $t3, $zero, 0x0
    addiu      $t0, $sp, 0x4
    addiu      $t1, $t1, -0x4
    beqz       $t1, .Lbuild_offsets_done
     addiu      $t6, $sp, 0x50C
.Lbuild_offsets:
    lw         $s7, 0x0($t0)
    addiu      $t0, $t0, 0x4
    addu       $t3, $t3, $s7
    sw         $t3, 0x0($t6)                        /* Start position of each length in the sorted values. */
    addiu      $t1, $t1, -0x4
    bnez       $t1, .Lbuild_offsets
     addiu      $t6, $t6, 0x4
.Lbuild_offsets_done:
    srl        $t5, $t5, 2
    srl        $t4, $t4, 2
    or         $t0, $a0, $zero
    addiu      $t1, $zero, 0x0
    lw         $t3, 0x0($t0)
.Lbuild_sort:
    addiu      $t0, $t0, 0x4
    beqz       $t3, .Lbuild_sort_next
     sll        $t3, $t3, 2
    addu       $t3, $t3, $sp
    lw         $s7, FRAME_OFFSETS($t3)
    sll        $fp, $s7, 2
    addiu      $at, $s7, 0x1
    sw         $at, FRAME_OFFSETS($t3)
    addu       $fp, $fp, $sp
    sw         $t1, FRAME_VALUES($fp)               /* values[offset[length]++] = code number */
.Lbuild_sort_next:
    addiu      $t1, $t1, 0x1
    slt        $at, $t1, $a1
    bnel       $at, $zero, .Lbuild_sort
     lw         $t3, 0x0($t0)
    sw         $zero, FRAME_OFFSETS($sp)
    addiu      $t1, $zero, 0x0
    addiu      $t0, $sp, 0x84
    addiu      $v0, $zero, -0x1
    negu       $s1, $t2                             /* $s1 = bits decoded before the current table, starts at -bits. */
    sw         $zero, FRAME_TABLE_STACK($sp)
    j          func_80006D74                        /* Into the loop over code lengths. */
     addiu      $s0, $zero, 0x0
    addu       $s1, $s1, $t2
.Lbuild_new_table:
    subu       $s0, $t5, $s1
    slt        $at, $t2, $s0
    beqz       $at, .Lbuild_table_bits
     addiu      $v0, $v0, 0x1
    or         $s0, $t2, $zero
.Lbuild_table_bits:
    subu       $t3, $t4, $s1
    addiu      $s2, $zero, 0x1
    sllv       $s2, $s2, $t3
    addiu      $s7, $a0, 0x1
    slt        $at, $s7, $s2
    beqz       $at, .Lbuild_table_sized
     nop
    subu       $s2, $s2, $s7
    sll        $t6, $t4, 2
    addu       $t6, $t6, $sp
    addiu      $t6, $t6, 0x0
    addiu      $t3, $t3, 0x1
    slt        $at, $t3, $s0
    beqz       $at, .Lbuild_table_sized
     nop
.Lbuild_widen:
    lw         $s7, 0x4($t6)
    sll        $s2, $s2, 1
    slt        $at, $s7, $s2
    beqz       $at, .Lbuild_table_sized
     addiu      $t6, $t6, 0x4
    addiu      $t3, $t3, 0x1
    slt        $at, $t3, $s0
    bnez       $at, .Lbuild_widen
     subu       $s2, $s2, $s7
.Lbuild_table_sized:
    addiu      $s0, $zero, 0x1
    sllv       $s0, $s0, $t3
    sll        $t6, $s3, 2
    addu       $t6, $t6, $s6
    addiu      $s7, $s3, 0x1
    sh         $s7, 0x0($t8)                        /* Store the index where the caller or the previous link wants it. */
    addiu      $t8, $t6, 0x2
    sh         $zero, 0x0($t8)
    addiu      $t6, $t6, 0x4
    sll        $s7, $v0, 2
    addu       $s7, $s7, $sp
    beqz       $v0, .Lbuild_table_linked
     sw         $t6, FRAME_TABLE_STACK($s7)         /* Remember this table's first entry at its level. */
    sll        $s7, $v0, 2
    addu       $s7, $s7, $sp
    sw         $t1, FRAME_OFFSETS($s7)
    or         $s5, $t2, $zero
    addiu      $s4, $t3, 0x10
    addiu      $gp, $s3, 0x1
    subu       $t3, $s1, $t2
    srlv       $t3, $t1, $t3
    addiu      $s7, $v0, -0x1
    sll        $s7, $s7, 2
    addu       $s7, $s7, $sp
    lw         $s7, FRAME_TABLE_STACK($s7)
    sll        $at, $t3, 2
    addu       $s7, $s7, $at
    sb         $s4, 0x0($s7)                        /* Link entry in the table above: op = 16 + bits, ... */
    sb         $s5, 0x1($s7)
    sh         $gp, 0x2($s7)                        /* ... its own bits, and this table's index. */
.Lbuild_table_linked:
    addu       $s3, $s3, $s0
    addiu      $s3, $s3, 0x1
.Lbuild_code:
    addu       $s7, $s1, $t2
/* func_80006C40: next code of this length. Open tables until the
 * length fits.
 */
.globl func_80006C40
func_80006C40:
    slt        $at, $s7, $t4
    bnel       $at, $zero, .Lbuild_new_table
     addu       $s1, $s1, $t2
    subu       $s5, $t4, $s1
    sll        $s7, $a1, 2
    addu       $s7, $s7, $sp
    addiu      $s7, $s7, 0x84
    slt        $at, $t0, $s7
    bnez       $at, .Lbuild_entry_value
     addiu      $s4, $zero, OP_INVALID              /* No values left: an invalid entry (delay slot). */
    j          func_80006CBC
     addiu      $s2, $zero, 0x1
.Lbuild_entry_value:
    lw         $s7, 0x0($t0)
    slt        $at, $s7, $a2
    beqz       $at, .Lbuild_entry_base
     nop
    or         $gp, $s7, $zero
    slti       $at, $s7, 0x100
    bnel       $at, $zero, .Lbuild_entry_simple_done
     addiu      $s4, $zero, OP_LITERAL              /* A code that stands for itself: literal below 256, ... */
    addiu      $s4, $zero, OP_END_OF_BLOCK          /* ... end of block at 256. */
.Lbuild_entry_simple_done:
    j          func_80006CB8
     addiu      $t0, $t0, 0x4
.Lbuild_entry_base:
    subu       $s7, $s7, $a2
    addu       $s4, $s7, $t7
    lbu        $s4, 0x0($s4)                        /* Extra bits ... */
    sll        $s7, $s7, 1
    addu       $s7, $s7, $a3
    lhu        $gp, 0x0($s7)                        /* ... and base value. */
    addiu      $t0, $t0, 0x4
/* func_80006CB8, func_80006CBC: fill every slot of the table whose
 * index ends in this code.
 */
.globl func_80006CB8
func_80006CB8:
    addiu      $s2, $zero, 0x1
.globl func_80006CBC
func_80006CBC:
    subu       $s7, $t4, $s1
    sllv       $s2, $s2, $s7
    srlv       $t3, $t1, $s1
    slt        $at, $t3, $s0
    beqz       $at, .Lbuild_next_pattern
     sll        $s7, $s4, 24
    andi       $s5, $s5, 0xFF
    sll        $s5, $s5, 16
    or         $s7, $s7, $s5
    andi       $s5, $gp, 0xFFFF
    or         $s5, $s5, $s7
    sll        $s2, $s2, 2
    sll        $t3, $t3, 2
    addu       $t3, $t3, $t6
    sll        $s7, $s0, 2
    addu       $s7, $s7, $t6
    sw         $s5, 0x0($t3)
.Lbuild_fill:
    addu       $t3, $t3, $s2
    slt        $at, $t3, $s7
    bnel       $at, $zero, .Lbuild_fill
     sw         $s5, 0x0($t3)
.Lbuild_next_pattern:
    addiu      $s7, $t4, -0x1                       /* Count the bit-reversed code up by one. */
    addiu      $t3, $zero, 0x1
    sllv       $t3, $t3, $s7
    and        $s7, $t1, $t3
    beqz       $s7, .Lbuild_pattern_done
     xor        $t1, $t1, $t3
.Lbuild_carry:
    srl        $t3, $t3, 1
    and        $s7, $t1, $t3
    bnez       $s7, .Lbuild_carry
     xor        $t1, $t1, $t3
.Lbuild_pattern_done:
    j          func_80006D48
     addiu      $fp, $zero, 0x1
    addiu      $v0, $v0, -0x1
.Lbuild_pop_table:
    subu       $s1, $s1, $t2
/* func_80006D48: step back to the table whose prefix still matches. */
.globl func_80006D48
func_80006D48:
    sllv       $s7, $fp, $s1
    addiu      $s7, $s7, -0x1
    sll        $at, $v0, 2
    addu       $at, $at, $sp
    lw         $at, FRAME_OFFSETS($at)
    and        $s7, $s7, $t1
    bnel       $s7, $at, .Lbuild_pop_table
     addiu      $v0, $v0, -0x1
    bnez       $a0, .Lbuild_code
     addiu      $a0, $a0, -0x1
.Lbuild_next_length:
    addiu      $t4, $t4, 0x1
/* func_80006D74: loop over the code lengths, shortest to longest. */
.globl func_80006D74
func_80006D74:
    slt        $at, $t5, $t4
    bnez       $at, .Lbuild_result
     sll        $a0, $t4, 2
    addu       $a0, $a0, $sp
    lw         $a0, 0x0($a0)
    beqz       $a0, .Lbuild_next_length
     addiu      $a0, $a0, -0x1
    j          func_80006C40
     addu       $s7, $s1, $t2
.Lbuild_result:
    bnel       $t9, $zero, .Lbuild_result_longest
     addiu      $s7, $zero, 0x1
    addiu      $s7, $zero, 0x0
.Lbuild_result_longest:
    addiu      $at, $zero, 0x1
    bnel       $t5, $at, .Lbuild_result_set
     addiu      $at, $zero, 0x1
    addiu      $at, $zero, 0x0
.Lbuild_result_set:
    and        $v0, $s7, $at
    mtc1       $s3, $f19                            /* Give back the next unused entry. */
/* func_80006DBC: restore the parked registers and return. */
.globl func_80006DBC
func_80006DBC:
    mfc1       $s0, $f2
    mfc1       $s1, $f3
    mfc1       $s2, $f4
    mfc1       $s3, $f5
    mfc1       $s4, $f6
    mfc1       $s5, $f7
    mfc1       $s6, $f8
    mfc1       $s7, $f9
    mfc1       $fp, $f10
    jr         $ra
     mfc1       $gp, $f11
.Lbuild_no_codes:
    jr         $ra
     addiu      $v0, $zero, 0x1
.Lbuild_empty:
    sh         $zero, 0x0($t8)
    sw         $zero, 0x0($t9)
    j          func_80006DBC
     addiu      $v0, $zero, 0x0
.size func_8000696C, . - func_8000696C

/* func_80006E00: decode until the end-of-block code.
 *   Inputs:   $a0 = literal/length table, $a1 = distance table,
 *             $a2, $a3 = their first-level bits.
 *   Outputs:  $v0 = 0 at the end of the block, with $f17 updated;
 *             $v0 = 1 on an invalid code or when a copy would reach
 *             the output limit ($f17 is then not updated).
 *   Clobbers: $at, $s0-$s5, $t0, $t2, $t3, $t5, $t7-$t9, none saved.
 *   Leaf: returns with jr $ra.
 */
.type func_80006E00, @function
.globl func_80006E00
func_80006E00:
    mfc1       $t3, $f16
    mfc1       $t5, $f18
    mfc1       $s4, $f17                            /* $s4 = bytes written. */
    lui        $s0, %hi(D_8002C0C0)
    addiu      $s0, $s0, %lo(D_8002C0C0)
    sll        $t7, $a2, 1
    addu       $t7, $t7, $s0
    lhu        $t2, 0x0($t7)                        /* $t2 = mask of the literal/length bits. */
    sll        $t7, $a3, 1
    addu       $t7, $t7, $s0
    lhu        $t0, 0x0($t7)                        /* $t0 = mask of the distance bits. */
/* func_80006E2C, func_80006E30: next literal/length code. The second
 * entry is used when the test is already in a delay slot.
 */
.globl func_80006E2C
func_80006E2C:
    slt        $at, $fp, $a2
.globl func_80006E30
func_80006E30:
    beqz       $at, .Lcodes_have_lit
     and        $s5, $gp, $t2
.Lcodes_fetch_lit:
    lbu        $s5, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sllv       $s5, $s5, $fp
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $a2
    bnez       $at, .Lcodes_fetch_lit
     or         $gp, $gp, $s5
    and        $s5, $gp, $t2
.Lcodes_have_lit:
    sll        $s5, $s5, 2
    addu       $s5, $s5, $a0
    lbu        $s1, 0x0($s5)                        /* Operation of the entry. */
    slti       $at, $s1, 0x11
    bnez       $at, .Lcodes_lit_found
     addiu      $t9, $zero, OP_INVALID
    lbu        $t7, 0x1($s5)
.Lcodes_lit_link:
    beq        $s1, $t9, .Lcodes_bad                /* Invalid code: bad. Otherwise follow the link to a second-level table. */
     addiu      $s1, $s1, -0x10
    subu       $fp, $fp, $t7
    slt        $at, $fp, $s1
    beqz       $at, .Lcodes_have_lit2
     srlv       $gp, $gp, $t7
.Lcodes_fetch_lit2:
    lbu        $at, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    addiu      $fp, $fp, 0x8
    slt        $t7, $fp, $s1
    bnez       $t7, .Lcodes_fetch_lit2
     or         $gp, $gp, $at
.Lcodes_have_lit2:
    sll        $t7, $s1, 1
    addu       $t7, $t7, $s0
    lhu        $t7, 0x0($t7)
    lhu        $t8, 0x2($s5)
    and        $t7, $t7, $gp
    addu       $t7, $t7, $t8
    sll        $t7, $t7, 2
    addu       $s5, $s6, $t7
    lbu        $s1, 0x0($s5)
    slti       $at, $s1, 0x11
    beql       $at, $zero, .Lcodes_lit_link
     lbu        $t7, 0x1($s5)
.Lcodes_lit_found:
    lbu        $t7, 0x1($s5)
    addiu      $at, $zero, OP_LITERAL
    srlv       $gp, $gp, $t7
    bne        $s1, $at, .Lcodes_not_literal
     subu       $fp, $fp, $t7
    lhu        $t7, 0x2($s5)
    addu       $t8, $t3, $s4
    sb         $t7, 0x0($t8)                        /* A literal byte. */
    j          func_80006E2C
     addiu      $s4, $s4, 0x1
.Lcodes_not_literal:
    addiu      $at, $zero, OP_END_OF_BLOCK
    beq        $s1, $at, .Lcodes_end_of_block
     slt        $at, $fp, $s1
    beqz       $at, .Lcodes_have_len_extra
     sll        $t7, $s1, 1
.Lcodes_fetch_len_extra:
    lbu        $t9, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sllv       $t9, $t9, $fp
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $s1
    bnez       $at, .Lcodes_fetch_len_extra
     or         $gp, $gp, $t9
.Lcodes_have_len_extra:
    addu       $t7, $t7, $s0
    lhu        $t7, 0x0($t7)
    lhu        $t8, 0x2($s5)
    and        $t7, $t7, $gp
    addu       $s2, $t7, $t8                        /* $s2 = copy length: base + extra bits. */
    subu       $fp, $fp, $s1
    slt        $at, $fp, $a3
    beqz       $at, .Lcodes_have_dist
     srlv       $gp, $gp, $s1
.Lcodes_fetch_dist:
    lbu        $t7, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sllv       $t7, $t7, $fp
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $a3
    bnez       $at, .Lcodes_fetch_dist
     or         $gp, $gp, $t7
.Lcodes_have_dist:
    and        $t7, $gp, $t0
    sll        $t7, $t7, 2
    addu       $s5, $a1, $t7
    lbu        $s1, 0x0($s5)
    slti       $at, $s1, 0x11
    bnez       $at, .Lcodes_dist_found
     addiu      $t7, $zero, OP_INVALID
.Lcodes_dist_link:
    beq        $s1, $t7, .Lcodes_bad
     lbu        $t7, 0x1($s5)
    addiu      $s1, $s1, -0x10
    srlv       $gp, $gp, $t7
    subu       $fp, $fp, $t7
    slt        $at, $fp, $s1
    beqz       $at, .Lcodes_have_dist2
     nop
    lbu        $at, 0x0($s7)
.Lcodes_fetch_dist2:
    addiu      $s7, $s7, 0x1
    sllv       $at, $at, $fp
    or         $gp, $gp, $at
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $s1
    bnel       $at, $zero, .Lcodes_fetch_dist2
     lbu        $at, 0x0($s7)
.Lcodes_have_dist2:
    sll        $t7, $s1, 1
    addu       $t7, $t7, $s0
    lhu        $t7, 0x0($t7)
    lhu        $t8, 0x2($s5)
    and        $t7, $t7, $gp
    addu       $t7, $t7, $t8
    sll        $t7, $t7, 2
    addu       $s5, $s6, $t7
    lbu        $s1, 0x0($s5)
    slti       $at, $s1, 0x11
    beqz       $at, .Lcodes_dist_link
     addiu      $t7, $zero, OP_INVALID
.Lcodes_dist_found:
    lbu        $t7, 0x1($s5)
    sll        $t8, $s1, 1
    subu       $fp, $fp, $t7
    slt        $at, $fp, $s1
    beqz       $at, .Lcodes_have_dist_extra
     srlv       $gp, $gp, $t7
.Lcodes_fetch_dist_extra:
    lbu        $t7, 0x0($s7)
    addiu      $s7, $s7, 0x1
    sllv       $t7, $t7, $fp
    addiu      $fp, $fp, 0x8
    slt        $at, $fp, $s1
    bnez       $at, .Lcodes_fetch_dist_extra
     or         $gp, $gp, $t7
.Lcodes_have_dist_extra:
    addu       $t7, $t8, $s0
    lhu        $t7, 0x0($t7)
    lhu        $t8, 0x2($s5)
    and        $t7, $t7, $gp
    subu       $s3, $s4, $t7
    subu       $s3, $s3, $t8                        /* $s3 = where the copy starts: written - (base + extra bits). */
    srlv       $gp, $gp, $s1
    subu       $fp, $fp, $s1
    addu       $t7, $s4, $s2
    slt        $at, $t7, $t5
    beqz       $at, .Lcodes_bad                     /* Would reach the limit: bad. */
     addu       $t8, $t3, $s3
    addu       $t9, $t3, $s4
    addu       $s4, $s4, $s2
    addu       $v0, $t3, $s4
.Lcodes_copy:
    lbu        $t7, 0x0($t8)                        /* Byte by byte, so a copy may overlap what it writes. */
    addiu      $t9, $t9, 0x1
    sb         $t7, -0x1($t9)
    bne        $t9, $v0, .Lcodes_copy
     addiu      $t8, $t8, 0x1
    j          func_80006E30
     slt        $at, $fp, $a2
.Lcodes_end_of_block:
    mtc1       $s4, $f17
    jr         $ra
     addiu      $v0, $zero, 0x0
.Lcodes_bad:
    jr         $ra
     addiu      $v0, $zero, 0x1
.size func_80006E00, . - func_80006E00

/* func_8000709C: build the fixed code tables in D_8003BE90.
 *   Inputs:   none.
 *   Outputs:  none; the results of the two builds are not tested.
 *   Keeps:    $s0-$s7 (saved in the frame; only $s6 is changed here,
 *             func_8000696C keeps the rest itself), $fp, $gp, $ra.
 *   Clobbers: $at, $v0, $a0-$a3, $t0-$t9, $f2-$f11, $f19.
 *   Uses a frame of the shared size so that func_8000696C finds its
 *   work areas at the usual offsets.
 */
.type func_8000709C, @function
.globl func_8000709C
func_8000709C:
    addiu      $sp, $sp, -FRAME_SIZE
    sw         $s0, FRAME_SAVED_S0($sp)
    sw         $s1, (FRAME_SAVED_S0 + 0x04)($sp)
    sw         $s2, (FRAME_SAVED_S0 + 0x08)($sp)
    sw         $s3, (FRAME_SAVED_S0 + 0x0C)($sp)
    sw         $s4, (FRAME_SAVED_S0 + 0x10)($sp)
    sw         $s5, (FRAME_SAVED_S0 + 0x14)($sp)
    sw         $s6, (FRAME_SAVED_S0 + 0x18)($sp)
    sw         $s7, (FRAME_SAVED_S0 + 0x1C)($sp)
    sw         $ra, FRAME_SAVED_RA($sp)
    mtc1       $zero, $f19                          /* Tables start at entry 0. */
    lui        $s6, %hi(D_8003BE90)
    addiu      $s6, $s6, %lo(D_8003BE90)
    addiu      $t0, $zero, 0x8                      /* Literals 0-143: 8 bits. */
    addiu      $t2, $sp, FRAME_LENGTHS
    addiu      $t1, $t2, 0x240
.Lfixed_fill_8:
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .Lfixed_fill_8
     sw         $t0, -0x4($t2)
    addiu      $t0, $zero, 0x9                      /* Literals 144-255: 9 bits. */
    addiu      $t1, $t2, 0x1C0
.Lfixed_fill_9:
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .Lfixed_fill_9
     sw         $t0, -0x4($t2)
    addiu      $t0, $zero, 0x7                      /* Codes 256-279: 7 bits. */
    addiu      $t1, $t2, 0x60
.Lfixed_fill_7:
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .Lfixed_fill_7
     sw         $t0, -0x4($t2)
    addiu      $t0, $zero, 0x8                      /* Codes 280-287: 8 bits. */
    addiu      $t1, $t2, 0x20
.Lfixed_fill_8_tail:
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .Lfixed_fill_8_tail
     sw         $t0, -0x4($t2)
    addiu      $t0, $zero, 0x7
    sw         $t0, FIXED_LIT_BITS($sp)             /* Ask for 7 first-level bits. */
    addiu      $a0, $sp, FRAME_LENGTHS
    addiu      $a1, $zero, 0x120                    /* 288 codes, 257 of them stand for themselves. */
    addiu      $a2, $zero, 0x101
    lui        $a3, %hi(D_8002C0E2)
    addiu      $a3, $a3, %lo(D_8002C0E2)
    lui        $t7, %hi(D_8002C16F)
    addiu      $t7, $t7, %lo(D_8002C16F)
    addiu      $t8, $sp, FIXED_LIT_INDEX
    jal        func_8000696C
     addiu      $t9, $sp, FIXED_LIT_BITS
    addiu      $t0, $sp, FRAME_LENGTHS
    addiu      $t1, $zero, 0x5                      /* 30 distance codes of 5 bits. */
    addiu      $t2, $t0, 0x78
.Lfixed_fill_dist:
    addiu      $t0, $t0, 0x4
    bne        $t0, $t2, .Lfixed_fill_dist
     sw         $t1, -0x4($t0)
    addiu      $t0, $zero, 0x5
    sw         $t0, FIXED_DIST_BITS($sp)
    addiu      $a0, $sp, FRAME_LENGTHS
    addiu      $a1, $zero, 0x1E
    addiu      $a2, $zero, 0x0
    lui        $a3, %hi(D_8002C120)
    addiu      $a3, $a3, %lo(D_8002C120)
    lui        $t7, %hi(D_8002C18E)
    addiu      $t7, $t7, %lo(D_8002C18E)
    addiu      $t8, $sp, FIXED_DIST_INDEX
    jal        func_8000696C
     addiu      $t9, $sp, FIXED_DIST_BITS
    lw         $s0, FRAME_SAVED_S0($sp)
    lw         $s1, (FRAME_SAVED_S0 + 0x04)($sp)
    lw         $s2, (FRAME_SAVED_S0 + 0x08)($sp)
    lw         $s3, (FRAME_SAVED_S0 + 0x0C)($sp)
    lw         $s4, (FRAME_SAVED_S0 + 0x10)($sp)
    lw         $s5, (FRAME_SAVED_S0 + 0x14)($sp)
    lw         $s6, (FRAME_SAVED_S0 + 0x18)($sp)
    lw         $s7, (FRAME_SAVED_S0 + 0x1C)($sp)
    lw         $ra, FRAME_SAVED_RA($sp)
    jr         $ra
     addiu      $sp, $sp, FRAME_SIZE
.size func_8000709C, . - func_8000709C

/* Original object alignment. */
    nop
    nop

/* The tables of the decoder: this object's read-only data, ROM 0x2C0C0:0x2C1B0.
 * They are the tables of the public inflate decoder. Only this file refers
 * to them. */
.section .rodata, "a"
.balign 4

/* Mask of the n low bits, n = 0 to 16. Read by func_80006424 and func_80006E00. */
dlabel D_8002C0C0
    .half 0x0000, 0x0001, 0x0003, 0x0007, 0x000F, 0x001F, 0x003F, 0x007F
    .half 0x00FF, 0x01FF, 0x03FF, 0x07FF, 0x0FFF, 0x1FFF, 0x3FFF, 0x7FFF
    .half 0xFFFF

/* Length codes 257 to 285: first length of each code, then two unused entries.
 * Read by func_80006424 and func_8000709C, which pass it to func_8000696C. */
dlabel D_8002C0E2
    .half 3, 4, 5, 6, 7, 8, 9, 10
    .half 11, 13, 15, 17, 19, 23, 27, 31
    .half 35, 43, 51, 59, 67, 83, 99, 115
    .half 131, 163, 195, 227, 258, 0, 0

/* Distance codes 0 to 29: first distance of each code. */
dlabel D_8002C120
    .half 1, 2, 3, 4, 5, 7, 9, 13
    .half 17, 25, 33, 49, 65, 97, 129, 193
    .half 257, 385, 513, 769, 1025, 1537, 2049, 3073
    .half 4097, 6145, 8193, 12289, 16385, 24577

/* Order in which a block stores the lengths of its 19 code-length codes.
 * Read by func_80006424. */
dlabel D_8002C15C
    .byte 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15

/* Length codes: extra bits of each code; 99 marks the two unused entries. */
dlabel D_8002C16F
    .byte 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2
    .byte 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 99, 99

/* Distance codes: extra bits of each code. */
dlabel D_8002C18E
    .byte 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6
    .byte 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13

/* Original section alignment. */
.balign 16
