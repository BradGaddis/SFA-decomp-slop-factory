#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class DelB0C8 {
public:
    virtual ~DelB0C8();
};

typedef struct RB0C8 RB0C8;
struct RB0C8 { s32 cnt; };

typedef struct SpB0C8 SpB0C8;
struct SpB0C8 { DelB0C8 *ptr; RB0C8 *ref; };

typedef struct M4B0C8 M4B0C8;
struct M4B0C8 { u32 d[4]; };

struct OB0C8 {
    u32 f0;
    M4B0C8 m4;
    SpB0C8 sp;
};

extern "C" {
extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern void fn_801778A0(void *self);


static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

static inline void fn_8_B0C8_sp(OB0C8 *o)
{
    if (&o->sp != NULL) {
        if (o->sp.ref != NULL) {
            if (--o->sp.ref->cnt == 0) {
                lwfree(o->sp.ref);
                delete o->sp.ptr;
            }
            o->sp.ref = (RB0C8 *)NULL;
            o->sp.ptr = (DelB0C8 *)NULL;
        }
    }
}

static inline void fn_8_B0C8_m4(OB0C8 *o)
{
    if (&o->m4 != NULL) {
        fn_8_B0C8_sp(o);
    }
}

void *fn_8_B0C8(OB0C8 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        fn_8_B0C8_m4(arg0);
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}

}
