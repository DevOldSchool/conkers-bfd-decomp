/* Named CP0 registers for maintained assembly source.
 *
 * The assembler takes only a number for a coprocessor register, so each macro
 * maps a name to one and emits exactly one instruction:
 *
 *     c0_read  $t0, EntryHi      is      mfc0 $t0, $10
 *     c0_write $t0, EntryHi      is      mtc0 $t0, $10
 *
 * c0_read64 and c0_write64 emit dmfc0 and dmtc0. An unknown name is an error.
 * Register numbers are those of the VR4300 (R4300.h in the SDK).
 */
.macro c0_read rt, name
    .set _c0_known, 0
    .ifc \name,Index
        mfc0 \rt, $0
        .set _c0_known, 1
    .endif
    .ifc \name,Random
        mfc0 \rt, $1
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo0
        mfc0 \rt, $2
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo1
        mfc0 \rt, $3
        .set _c0_known, 1
    .endif
    .ifc \name,Context
        mfc0 \rt, $4
        .set _c0_known, 1
    .endif
    .ifc \name,PageMask
        mfc0 \rt, $5
        .set _c0_known, 1
    .endif
    .ifc \name,Wired
        mfc0 \rt, $6
        .set _c0_known, 1
    .endif
    .ifc \name,BadVAddr
        mfc0 \rt, $8
        .set _c0_known, 1
    .endif
    .ifc \name,Count
        mfc0 \rt, $9
        .set _c0_known, 1
    .endif
    .ifc \name,EntryHi
        mfc0 \rt, $10
        .set _c0_known, 1
    .endif
    .ifc \name,Compare
        mfc0 \rt, $11
        .set _c0_known, 1
    .endif
    .ifc \name,Status
        mfc0 \rt, $12
        .set _c0_known, 1
    .endif
    .ifc \name,Cause
        mfc0 \rt, $13
        .set _c0_known, 1
    .endif
    .ifc \name,EPC
        mfc0 \rt, $14
        .set _c0_known, 1
    .endif
    .ifc \name,PRId
        mfc0 \rt, $15
        .set _c0_known, 1
    .endif
    .ifc \name,Config
        mfc0 \rt, $16
        .set _c0_known, 1
    .endif
    .ifc \name,WatchLo
        mfc0 \rt, $18
        .set _c0_known, 1
    .endif
    .ifc \name,WatchHi
        mfc0 \rt, $19
        .set _c0_known, 1
    .endif
    .ifc \name,XContext
        mfc0 \rt, $20
        .set _c0_known, 1
    .endif
    .ifc \name,ECC
        mfc0 \rt, $26
        .set _c0_known, 1
    .endif
    .ifc \name,CacheErr
        mfc0 \rt, $27
        .set _c0_known, 1
    .endif
    .ifc \name,TagLo
        mfc0 \rt, $28
        .set _c0_known, 1
    .endif
    .ifc \name,TagHi
        mfc0 \rt, $29
        .set _c0_known, 1
    .endif
    .ifc \name,ErrorEPC
        mfc0 \rt, $30
        .set _c0_known, 1
    .endif
    .if _c0_known == 0
        .error "unknown CP0 register name"
    .endif
.endm

.macro c0_write rt, name
    .set _c0_known, 0
    .ifc \name,Index
        mtc0 \rt, $0
        .set _c0_known, 1
    .endif
    .ifc \name,Random
        mtc0 \rt, $1
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo0
        mtc0 \rt, $2
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo1
        mtc0 \rt, $3
        .set _c0_known, 1
    .endif
    .ifc \name,Context
        mtc0 \rt, $4
        .set _c0_known, 1
    .endif
    .ifc \name,PageMask
        mtc0 \rt, $5
        .set _c0_known, 1
    .endif
    .ifc \name,Wired
        mtc0 \rt, $6
        .set _c0_known, 1
    .endif
    .ifc \name,BadVAddr
        mtc0 \rt, $8
        .set _c0_known, 1
    .endif
    .ifc \name,Count
        mtc0 \rt, $9
        .set _c0_known, 1
    .endif
    .ifc \name,EntryHi
        mtc0 \rt, $10
        .set _c0_known, 1
    .endif
    .ifc \name,Compare
        mtc0 \rt, $11
        .set _c0_known, 1
    .endif
    .ifc \name,Status
        mtc0 \rt, $12
        .set _c0_known, 1
    .endif
    .ifc \name,Cause
        mtc0 \rt, $13
        .set _c0_known, 1
    .endif
    .ifc \name,EPC
        mtc0 \rt, $14
        .set _c0_known, 1
    .endif
    .ifc \name,PRId
        mtc0 \rt, $15
        .set _c0_known, 1
    .endif
    .ifc \name,Config
        mtc0 \rt, $16
        .set _c0_known, 1
    .endif
    .ifc \name,WatchLo
        mtc0 \rt, $18
        .set _c0_known, 1
    .endif
    .ifc \name,WatchHi
        mtc0 \rt, $19
        .set _c0_known, 1
    .endif
    .ifc \name,XContext
        mtc0 \rt, $20
        .set _c0_known, 1
    .endif
    .ifc \name,ECC
        mtc0 \rt, $26
        .set _c0_known, 1
    .endif
    .ifc \name,CacheErr
        mtc0 \rt, $27
        .set _c0_known, 1
    .endif
    .ifc \name,TagLo
        mtc0 \rt, $28
        .set _c0_known, 1
    .endif
    .ifc \name,TagHi
        mtc0 \rt, $29
        .set _c0_known, 1
    .endif
    .ifc \name,ErrorEPC
        mtc0 \rt, $30
        .set _c0_known, 1
    .endif
    .if _c0_known == 0
        .error "unknown CP0 register name"
    .endif
.endm

.macro c0_read64 rt, name
    .set _c0_known, 0
    .ifc \name,Index
        dmfc0 \rt, $0
        .set _c0_known, 1
    .endif
    .ifc \name,Random
        dmfc0 \rt, $1
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo0
        dmfc0 \rt, $2
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo1
        dmfc0 \rt, $3
        .set _c0_known, 1
    .endif
    .ifc \name,Context
        dmfc0 \rt, $4
        .set _c0_known, 1
    .endif
    .ifc \name,PageMask
        dmfc0 \rt, $5
        .set _c0_known, 1
    .endif
    .ifc \name,Wired
        dmfc0 \rt, $6
        .set _c0_known, 1
    .endif
    .ifc \name,BadVAddr
        dmfc0 \rt, $8
        .set _c0_known, 1
    .endif
    .ifc \name,Count
        dmfc0 \rt, $9
        .set _c0_known, 1
    .endif
    .ifc \name,EntryHi
        dmfc0 \rt, $10
        .set _c0_known, 1
    .endif
    .ifc \name,Compare
        dmfc0 \rt, $11
        .set _c0_known, 1
    .endif
    .ifc \name,Status
        dmfc0 \rt, $12
        .set _c0_known, 1
    .endif
    .ifc \name,Cause
        dmfc0 \rt, $13
        .set _c0_known, 1
    .endif
    .ifc \name,EPC
        dmfc0 \rt, $14
        .set _c0_known, 1
    .endif
    .ifc \name,PRId
        dmfc0 \rt, $15
        .set _c0_known, 1
    .endif
    .ifc \name,Config
        dmfc0 \rt, $16
        .set _c0_known, 1
    .endif
    .ifc \name,WatchLo
        dmfc0 \rt, $18
        .set _c0_known, 1
    .endif
    .ifc \name,WatchHi
        dmfc0 \rt, $19
        .set _c0_known, 1
    .endif
    .ifc \name,XContext
        dmfc0 \rt, $20
        .set _c0_known, 1
    .endif
    .ifc \name,ECC
        dmfc0 \rt, $26
        .set _c0_known, 1
    .endif
    .ifc \name,CacheErr
        dmfc0 \rt, $27
        .set _c0_known, 1
    .endif
    .ifc \name,TagLo
        dmfc0 \rt, $28
        .set _c0_known, 1
    .endif
    .ifc \name,TagHi
        dmfc0 \rt, $29
        .set _c0_known, 1
    .endif
    .ifc \name,ErrorEPC
        dmfc0 \rt, $30
        .set _c0_known, 1
    .endif
    .if _c0_known == 0
        .error "unknown CP0 register name"
    .endif
.endm

.macro c0_write64 rt, name
    .set _c0_known, 0
    .ifc \name,Index
        dmtc0 \rt, $0
        .set _c0_known, 1
    .endif
    .ifc \name,Random
        dmtc0 \rt, $1
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo0
        dmtc0 \rt, $2
        .set _c0_known, 1
    .endif
    .ifc \name,EntryLo1
        dmtc0 \rt, $3
        .set _c0_known, 1
    .endif
    .ifc \name,Context
        dmtc0 \rt, $4
        .set _c0_known, 1
    .endif
    .ifc \name,PageMask
        dmtc0 \rt, $5
        .set _c0_known, 1
    .endif
    .ifc \name,Wired
        dmtc0 \rt, $6
        .set _c0_known, 1
    .endif
    .ifc \name,BadVAddr
        dmtc0 \rt, $8
        .set _c0_known, 1
    .endif
    .ifc \name,Count
        dmtc0 \rt, $9
        .set _c0_known, 1
    .endif
    .ifc \name,EntryHi
        dmtc0 \rt, $10
        .set _c0_known, 1
    .endif
    .ifc \name,Compare
        dmtc0 \rt, $11
        .set _c0_known, 1
    .endif
    .ifc \name,Status
        dmtc0 \rt, $12
        .set _c0_known, 1
    .endif
    .ifc \name,Cause
        dmtc0 \rt, $13
        .set _c0_known, 1
    .endif
    .ifc \name,EPC
        dmtc0 \rt, $14
        .set _c0_known, 1
    .endif
    .ifc \name,PRId
        dmtc0 \rt, $15
        .set _c0_known, 1
    .endif
    .ifc \name,Config
        dmtc0 \rt, $16
        .set _c0_known, 1
    .endif
    .ifc \name,WatchLo
        dmtc0 \rt, $18
        .set _c0_known, 1
    .endif
    .ifc \name,WatchHi
        dmtc0 \rt, $19
        .set _c0_known, 1
    .endif
    .ifc \name,XContext
        dmtc0 \rt, $20
        .set _c0_known, 1
    .endif
    .ifc \name,ECC
        dmtc0 \rt, $26
        .set _c0_known, 1
    .endif
    .ifc \name,CacheErr
        dmtc0 \rt, $27
        .set _c0_known, 1
    .endif
    .ifc \name,TagLo
        dmtc0 \rt, $28
        .set _c0_known, 1
    .endif
    .ifc \name,TagHi
        dmtc0 \rt, $29
        .set _c0_known, 1
    .endif
    .ifc \name,ErrorEPC
        dmtc0 \rt, $30
        .set _c0_known, 1
    .endif
    .if _c0_known == 0
        .error "unknown CP0 register name"
    .endif
.endm
