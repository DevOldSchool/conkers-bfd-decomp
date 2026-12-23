#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_1050.c
 * Boundary evidence: docs/evidence/boundaries/main/main_bootstrap_source_units.md
 */

#if PROFILE_US
#define queue_start func_800226F0
#define configure_task func_800061F8
#define reset_task func_80022790
#define set_interrupt_mask func_80022A30
#define get_interrupt_mask func_80022A40
#define enable_interrupts func_80022A50
#define queue_message func_800037F0
#define start_task func_80022A60
#define bss_start D_8002D4B0
#define task_stack D_8002D8B0
#define task_queue D_800318B0
#define queue_end D_80043B40
#else
#define queue_start func_80022A10
#define configure_task func_800064E8
#define reset_task func_80022AB0
#define set_interrupt_mask func_80022D50
#define get_interrupt_mask func_80022D60
#define enable_interrupts func_80022D70
#define queue_message func_80003880
#define start_task func_80022D80
#define bss_start D_8002D810
#define task_stack D_8002DC10
#define task_queue D_80031C10
#define queue_end D_80043ED0
#endif

/* A range of the ROM. */
typedef struct RomRange {
    u8 *start;
    u8 *end;
} RomRange;

/* The ROM range GAME loads a bank from, by bank number: the first runs from
 * the GAME archive index to the debugger, the second is empty. GAME
 * func_15116EA4 reads it. */
RomRange D_8002AAD0[2] = { { &D_42450, &D_19EA88 } };
/* Set by the pre-NMI thread and by GAME; read by the TLB code and the pre-NMI thread. */
u8 D_8002AAE0 = 0;
u8 D_8002AAE4 = 0;
/* The two framebuffers, allocated below. */
u16 *D_8002AAE8[2] = { 0, 0 };

void queue_message(OSThread *, s32, void *, s32, void *, s32);
void configure_task(s32, s32);
void func_800034E0(s32);
void func_80003920(void);
void func_80003930(void);
void func_80003BD0(void);
s32 func_80003C40(s32, s32, s32, s32);
s32 func_80003C6C(s32, s32, s32, s32, s32);
void func_80004470(void);
void func_80004514(u32, void *, u32, s32);
void func_80005218(void);
s32 func_80006240(s32, void *, s32);
void func_8000709C(void);
void func_80022C90(void *, s32);
void func_80022D10(void *, s32);
void func_80022BB0(OSThread *, s32);
void func_80001420(void);
void func_80004074(s32);
void func_80005B04(s32);
void func_80005BE0(void);
void func_85007830(void);
void queue_start(void *, s32);
void reset_task(void);
void set_interrupt_mask(s32);
s32 get_interrupt_mask(void);
void enable_interrupts(s32);
void start_task(OSThread *);
#if !PROFILE_US
/* globals.h declares these at their US addresses. */
extern u8 bss_start[0x400];
extern u8 task_stack[0x4000];
extern OSThread task_queue;
extern s32 queue_end[508][2];
#endif

void func_80001050(void) {
    queue_start(bss_start, (u8 *)queue_end - bss_start);
    configure_task(1, 0x1F);
    reset_task();
    set_interrupt_mask(get_interrupt_mask() | 0x20000000 | 0x04000000);
    enable_interrupts(0x01000000);
    queue_message(&task_queue, 1, &D_100010F8, 0, task_stack, 5);
    start_task(&task_queue);
}

void func_800010F8(s32 arg0) {
    func_80004470();
    queue_message(&D_80031AE0, 3, &D_10001194, arg0, &task_queue, 10);
    if ((D_8002AC5C == 0) && (D_80000310 == 0x17D9)) {
        start_task(&D_80031AE0);
    }
    func_80022BB0(&task_queue, 0);
    for (;;) {
    }
}

void func_80001194(s32 arg0) {
    u32 sp28;
    u32 block_count;
    s32 sp44;
    s32 sp40;
    s32 offset;
    s32 clear_size;
    s32 i;
    u32 framebufferSize;

    func_80005218();
    clear_size = 0x80400000 - (s32)queue_end;
    if (D_8000030C == 0) {
        queue_start(queue_end, clear_size);
    } else {
        queue_start(&D_800E9D10, 0x80400000 - (s32)&D_800E9D10);
    }
    func_80022C90(queue_end, clear_size);
    func_80022D10(queue_end, clear_size);
    func_80003920();
    func_80003930();
    func_80003BD0();
    func_8000709C();
    framebufferSize = 0x1ECC0;
    D_8002AAE8[0] = (u16 *)func_80003C6C(framebufferSize, 0xFF, 3, 1, 0);
    D_8002AAE8[1] = (u16 *)func_80003C6C(framebufferSize, 0xFF, 3, 1, 0);
    func_800034E0(0xFE);
    offset = (s32)&D_42450;
    func_80004514(offset, D_80082B20, 0x10U, 1);
    /* The game .data address holds the ROM offset table until func_80006240 unpacks the section there. */
    sp44 = (s32)D_80082B20[0] + offset;
    sp28 = (u32)&D_19EA88 - sp44;
    sp40 = func_80003C40(sp28, 1, 2, 0);
    func_80004514(sp44, (void *)sp40, sp28, 1);
    func_80006240(sp40, D_80082B20, D_8003809C);
    func_80004074(sp40);
    D_800354F8 = ((s32)&D_80033330 + 0xF) & ~0xF;
    block_count = ((u32)&D_151FA130 - (u32)&D_15000000 + 0xFFF) >> 12;
    D_800354FC = ((s32)&D_80032B30 + 0xF) & ~0xF;
    sp28 = block_count + 1;
    func_80004514(offset + 4, (void *)D_800354FC,
                  ((((block_count + 2) << 2) + 0xF) | 0xF) ^ 0xF, 1);
    for (i = 0; i < sp28; i++) {
        ((s32 *)D_800354FC)[i] =
            (((s32 *)D_800354FC)[i] ^ 0x8039CCCA) + offset;
    }
    D_8003BE74 = 0;
    func_80005B04(0xEB);
    func_80001420();
    func_80005BE0();
    func_85007830();
}
