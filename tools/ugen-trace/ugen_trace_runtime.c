/*
 * Trace runtime for the instrumented IDO 5.3 ugen (./conker ugen-trace).
 *
 * scripts/ugen_trace.py renames a few recompiled ugen functions to
 * f_<name>__orig, appends a wrapper per function that calls this runtime
 * around the original, and appends this file. Without UGEN_TRACE in the
 * environment every wrapper calls the original and nothing else, so the
 * output equals the image ugen's (ugen-trace verify checks that).
 *
 * UGEN_TRACE=FILE      write the trace to FILE.
 * UGEN_POISON_MTYPE=N  give every new tree node memory type N (0-7) instead
 *                      of what an earlier function left in that memory: an
 *                      experiment, never used for builds.
 *
 * The addresses below are ugen 5.3's globals, read from the recompiled code:
 *   0x10019830  register table, 12 bytes per register (0-31 GPR, 32-63 FPR):
 *               +0 tree held, +4 usage count, +6 next register in its list,
 *               +7 allocatable, +8 kind, +9 pair register
 *   0x10019da4  integer free list {head, tail}; 0x10019da8 integer used list
 *   0x10019dac  float free list;                0x10019db0 float used list
 *               (72 ends a list)
 *   0x1001a508  load/store cache count (at most 10), 0x1001a510 its entries
 *   0x10018e6c  instruction buffer (16-byte binasm records), 0x10018e70 the
 *               1-based slot being written
 *   0x1001a550  tree nodes made so far; 0x10005b40 ucode names (4 bytes each);
 *               0x10000550 instruction names (10 bytes each)
 * Tree node: +0/+4 operands, +16 node number << 8, +32 ucode, +33 memory type
 * << 5 | data type, +36 block/offset word, +40 size/offset word. new_tree
 * clears neither +33 nor the low byte of +16, and nodes live in memory that
 * main's alloc_mark/alloc_release hands to every procedure again.
 *
 * Trace lines: "> f(args)" an announced call, "< f(args) = result" a return
 * that changed something, "@ f" the changes it made (instruction records
 * "I seq name form r1 r2 r3 imm=.. sym=..", directives "D ...", the four
 * register lists, "cache N: nodes"), "N num addr MD" a new node and the memory
 * and data type its memory held, "L num addr MD" what each node of the last
 * procedure left behind, "F n" n records written to the .G file.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UGT_NIL 72
#define UGT_REGS 0x10019830u
#define UGT_GP_FREE 0x10019da4u
#define UGT_GP_USED 0x10019da8u
#define UGT_FP_FREE 0x10019dacu
#define UGT_FP_USED 0x10019db0u
#define UGT_CACHE_COUNT 0x1001a508u
#define UGT_CACHE 0x1001a510u
#define UGT_CACHE_MAX 10
#define UGT_IBUF 0x10018e6cu
#define UGT_IBUF_SLOT 0x10018e70u
#define UGT_NODES 0x1001a550u
#define UGT_UNAMES 0x10005b40u
#define UGT_INAMES 0x10000550u

/* ugen's own letters (its tables at 0x10005db0 and 0x10005dc4). */
#define UGT_MTYPES "ZMPRSATK"
static char ugt_dtype(unsigned dtype) {
    return dtype < 18 ? "ACFGHIJKLMNPQRSWXZ"[dtype] : '?';
}

static int ugt_state = -1;
static FILE *ugt_out;
static int ugt_poison = -1;
static int ugt_depth;

struct ugt_snapshot {
    unsigned char lists[4][UGT_NIL + 1];
    int lengths[4];
    unsigned cache_count;
    unsigned cache[UGT_CACHE_MAX];
    unsigned slot;
};

static struct ugt_snapshot ugt_last;
/* Nodes made since the last build_tree, to report what each left behind. */
static uint32_t *ugt_made;
static unsigned ugt_made_count, ugt_made_size;
static unsigned ugt_records; /* records flushed by earlier procedures */

static int ugt_active(void) {
    if (ugt_state < 0) {
        const char *path = getenv("UGEN_TRACE");
        const char *poison = getenv("UGEN_POISON_MTYPE");
        ugt_state = 0;
        if (poison != NULL && *poison != '\0') {
            ugt_poison = atoi(poison) & 7;
        }
        if (path != NULL && *path != '\0') {
            ugt_out = fopen(path, "w");
            if (ugt_out == NULL) {
                perror(path);
                exit(1);
            }
            ugt_state = 1;
        }
        if (ugt_poison >= 0 && ugt_state == 0) {
            ugt_state = 2; /* poison without a trace */
        }
    }
    return ugt_state;
}

static const char *ugt_reg_name(unsigned reg) {
    static const char *gpr[32] = {
        "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
        "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra",
    };
    static char buffer[8][8];
    static int next;
    if (reg < 32) {
        return gpr[reg];
    }
    next = (next + 1) & 7;
    if (reg < 64) {
        snprintf(buffer[next], sizeof buffer[next], "f%u", reg - 32);
    } else {
        snprintf(buffer[next], sizeof buffer[next], "r%u", reg);
    }
    return buffer[next];
}

static void ugt_text(uint8_t *mem, uint32_t address, int length, char *out) {
    int i;
    for (i = 0; i < length; i++) {
        char c = (char)MEM_U8(address + i);
        out[i] = (c >= 32 && c < 127) ? c : ' ';
    }
    while (i > 0 && out[i - 1] == ' ') {
        i--;
    }
    out[i] = '\0';
}

/* A tree node as "#number:ucode/memtype dtype[,block,offset]". */
static void ugt_node(uint8_t *mem, uint32_t node) {
    char name[8];
    unsigned op, mt;
    if (node == 0) {
        fputs("-", ugt_out);
        return;
    }
    op = MEM_U8(node + 32);
    mt = MEM_U8(node + 33);
    ugt_text(mem, UGT_UNAMES + op * 4, 4, name);
    fprintf(ugt_out, "#%u:%s/%c%c", MEM_U32(node + 16) >> 8, name, UGT_MTYPES[mt >> 5], ugt_dtype(mt & 31));
    fprintf(ugt_out, "[%d,%d]", (int)MEM_U32(node + 36), (int)MEM_U32(node + 40));
}

static void ugt_take(uint8_t *mem, struct ugt_snapshot *snap) {
    static const uint32_t heads[4] = { UGT_GP_FREE, UGT_GP_USED, UGT_FP_FREE, UGT_FP_USED };
    int list, i;
    for (list = 0; list < 4; list++) {
        unsigned reg = MEM_U8(heads[list]);
        unsigned char seen[UGT_NIL] = { 0 };
        int length = 0;
        /* Before init_regs the lists are zero: stop at a repeat. */
        while (reg < UGT_NIL && !seen[reg]) {
            seen[reg] = 1;
            snap->lists[list][length++] = (unsigned char)reg;
            reg = MEM_U8(UGT_REGS + reg * 12 + 6);
        }
        snap->lengths[list] = length;
    }
    snap->cache_count = MEM_U8(UGT_CACHE_COUNT);
    for (i = 0; i < UGT_CACHE_MAX; i++) {
        snap->cache[i] = MEM_U32(UGT_CACHE + i * 4);
    }
    snap->slot = MEM_U32(UGT_IBUF_SLOT);
}

static void ugt_print_list(const char *tag, const struct ugt_snapshot *snap, int list) {
    int i;
    fprintf(ugt_out, "  %s", tag);
    for (i = 0; i < snap->lengths[list]; i++) {
        fprintf(ugt_out, " %s", ugt_reg_name(snap->lists[list][i]));
    }
    fputc('\n', ugt_out);
}

static void ugt_print_cache(uint8_t *mem, const struct ugt_snapshot *snap) {
    unsigned i;
    fprintf(ugt_out, "  cache %u:", snap->cache_count);
    for (i = 0; i < snap->cache_count && i < UGT_CACHE_MAX; i++) {
        fputc(' ', ugt_out);
        ugt_node(mem, snap->cache[i]);
    }
    fputc('\n', ugt_out);
}

static void ugt_print_record(uint8_t *mem, unsigned index) {
    uint32_t base = MEM_U32(UGT_IBUF) + (index - 1) * 16;
    unsigned form = MEM_U8(base + 5) & 0x3f;
    unsigned op = (MEM_U16(base + 6) >> 1) & 0x1ff;
    uint32_t regs = MEM_U32(base + 8);
    char name[12];
    if (form != 0x17) {
        fprintf(ugt_out, "  D %u form=%u op=%u sym=%u value=%d\n", ugt_records + index, form,
                (MEM_U16(base + 6) >> 1) & 0x1ff, MEM_U32(base), (int)MEM_U32(base + 12));
        return;
    }
    ugt_text(mem, UGT_INAMES + op * 10, 10, name);
    fprintf(ugt_out, "  I %u %s form=%u %s %s %s imm=%d sym=%u\n", ugt_records + index, name,
            (regs >> 14) & 15, ugt_reg_name(regs >> 25), ugt_reg_name((regs >> 18) & 127),
            ugt_reg_name((regs >> 7) & 127), (int)MEM_U32(base + 12), MEM_U32(base));
}

/* Report what changed since the last report, under the heading `what`. */
static void ugt_sync(uint8_t *mem, const char *what) {
    struct ugt_snapshot now;
    int list, header = 0;
    unsigned slot;
    static const char *tags[4] = { "gp-free", "gp-used", "fp-free", "fp-used" };
    ugt_take(mem, &now);
    for (slot = ugt_last.slot < 1 ? 1 : ugt_last.slot; slot < now.slot; slot++) {
        if (!header++) {
            fprintf(ugt_out, "@ %s\n", what);
        }
        ugt_print_record(mem, slot);
    }
    for (list = 0; list < 4; list++) {
        if (now.lengths[list] != ugt_last.lengths[list] ||
            memcmp(now.lists[list], ugt_last.lists[list], (size_t)now.lengths[list]) != 0) {
            if (!header++) {
                fprintf(ugt_out, "@ %s\n", what);
            }
            ugt_print_list(tags[list], &now, list);
        }
    }
    if (now.cache_count != ugt_last.cache_count ||
        memcmp(now.cache, ugt_last.cache, sizeof now.cache) != 0) {
        if (!header++) {
            fprintf(ugt_out, "@ %s\n", what);
        }
        ugt_print_cache(mem, &now);
    }
    ugt_last = now;
}

enum { UGT_TREE_ARGS = 1, UGT_REG_ARGS = 2 };

static void ugt_args(uint8_t *mem, int count, const uint32_t *args, unsigned kinds) {
    int i;
    for (i = 0; i < count; i++) {
        unsigned kind = (kinds >> (i * 2)) & 3;
        fputc(i ? ',' : '(', ugt_out);
        if (kind == UGT_TREE_ARGS) {
            ugt_node(mem, args[i]);
        } else if (kind == UGT_REG_ARGS) {
            fputs(ugt_reg_name(args[i] & 0xff), ugt_out);
        } else {
            fprintf(ugt_out, "%d", (int)args[i]);
        }
    }
    fputs(count ? ")" : "()", ugt_out);
}

/* Called before the original: report changes made outside the wrapped functions. */
static void ugt_enter(uint8_t *mem, const char *name, int count, uint32_t a0, uint32_t a1,
                      uint32_t a2, uint32_t a3, unsigned kinds, int announce) {
    uint32_t args[4] = { a0, a1, a2, a3 };
    if (ugt_state != 1) {
        return;
    }
    ugt_sync(mem, "(unwrapped)");
    if (announce) {
        fprintf(ugt_out, "%*s> %s", ugt_depth * 2, "", name);
        ugt_args(mem, count, args, kinds);
        fputc('\n', ugt_out);
    }
    ugt_depth++;
}

static void ugt_exit(uint8_t *mem, const char *name, int count, uint32_t a0, uint32_t a1, uint32_t a2,
                     uint32_t a3, unsigned kinds, int has_result, uint32_t result, int result_kind) {
    uint32_t args[4] = { a0, a1, a2, a3 };
    if (ugt_state != 1) {
        return;
    }
    ugt_depth--;
    {
        /* The heading names the call; arguments are repeated only on a change. */
        struct ugt_snapshot now;
        ugt_take(mem, &now);
        if (now.slot != ugt_last.slot || memcmp(now.lengths, ugt_last.lengths, sizeof now.lengths) != 0 ||
            memcmp(now.lists, ugt_last.lists, sizeof now.lists) != 0 || now.cache_count != ugt_last.cache_count ||
            memcmp(now.cache, ugt_last.cache, sizeof now.cache) != 0 || has_result) {
            fprintf(ugt_out, "%*s< %s", ugt_depth * 2, "", name);
            ugt_args(mem, count, args, kinds);
            if (has_result) {
                fputs(" = ", ugt_out);
                if (result_kind == UGT_TREE_ARGS) {
                    ugt_node(mem, result);
                    if (result != 0 && strcmp(name, "translate") == 0) {
                        /* One level of operands: a store's address, an operator's inputs. */
                        fputs(" <- ", ugt_out);
                        ugt_node(mem, MEM_U32(result + 0));
                        fputc(' ', ugt_out);
                        ugt_node(mem, MEM_U32(result + 4));
                    }
                } else if (result_kind == UGT_REG_ARGS) {
                    fputs(ugt_reg_name(result & 0xff), ugt_out);
                } else {
                    fprintf(ugt_out, "%d", (int)result);
                }
            }
            fputc('\n', ugt_out);
            ugt_sync(mem, name);
        }
    }
}

/* At the next build_tree: the memory type each node of the last procedure left. */
static void ugt_left_behind(uint8_t *mem) {
    unsigned i;
    if (ugt_state == 1) {
        for (i = 0; i < ugt_made_count; i++) {
            unsigned value = MEM_U8(ugt_made[i] + 33);
            fprintf(ugt_out, "L %u %08x %c%c\n", MEM_U32(ugt_made[i] + 16) >> 8, ugt_made[i],
                    UGT_MTYPES[value >> 5], ugt_dtype(value & 31));
        }
    }
    ugt_made_count = 0;
}

/* Node bookkeeping: what the memory held before this function's builder wrote it. */
static void ugt_new_node(uint8_t *mem, uint32_t node) {
    unsigned stale = MEM_U8(node + 33);
    if (ugt_state == 1) {
        if (ugt_made_count == ugt_made_size) {
            ugt_made_size = ugt_made_size ? ugt_made_size * 2 : 1024;
            ugt_made = realloc(ugt_made, ugt_made_size * sizeof *ugt_made);
            if (ugt_made == NULL) {
                exit(1);
            }
        }
        ugt_made[ugt_made_count++] = node;
    }
    if (ugt_poison >= 0) {
        MEM_U8(node + 33) = (uint8_t)((stale & 31) | (ugt_poison << 5));
    }
    if (ugt_state == 1) {
        fprintf(ugt_out, "N %u %08x %c%c\n", MEM_U32(node + 16) >> 8, node, UGT_MTYPES[stale >> 5],
                ugt_dtype(stale & 31));
    }
}

static void ugt_flushed(uint8_t *mem, uint32_t records) {
    if (ugt_state == 1) {
        fprintf(ugt_out, "F %u\n", records);
        fflush(ugt_out);
    }
    ugt_records += records;
    ugt_last.slot = 1;
    (void)mem;
}
