#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del44770 {
public:
    virtual ~Del44770();
};

typedef struct R44770 R44770;
struct R44770 { s32 cnt; };

namespace {
class Sp44770 {
public:
    Del44770 *ptr;
    R44770 *ref;
    Sp44770() {}
    Sp44770(const Sp44770 &o);
};
}

typedef struct Src44770 Src44770;
struct Src44770 { u32 pad0; u32 pad4; Sp44770 sp; };

struct X44770 { u32 vt; u32 f4; };
struct B44770 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src44770 *f138;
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
extern void fn_8_39790(void *a, void *b, void *c);
extern void fn_8_7634(void *a, void *b);
extern char lbl_8_data_183C[];
extern char lbl_8_data_1334[];
extern char lbl_8_data_128C[];
extern void fn_8_44A20(void *a, void *b);
extern void *fn_8_4AB4(u32 n);
extern void *fn_8_19D3C(void *a, void *b, void *c, void *d);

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

static inline void sp_dtor(Sp44770 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R44770 *)NULL;
        p->ptr = (Del44770 *)NULL;
    }
}

inline Sp44770::Sp44770(const Sp44770 &o)
{
    ref = o.ref;
    ptr = o.ptr;
    if (ref != NULL) {
        ref->cnt++;
    }
}



void fn_8_44770(B44770 *arg0, void *arg1)
{
    X44770 *n;
    u8 *end;
    u8 *walk;

    n = (X44770 *)fn_8_4AB4(8);
    if (n != NULL) {
        *(u32 **)n = (u32 *)lbl_8_data_1334;
        *(u32 **)n = (u32 *)lbl_8_data_128C;
        *(u32 *)((u8 *)n + 4) = 0;
        *(u32 **)n = (u32 *)lbl_8_data_183C;
    }
    Sp44770 t;
    fn_8_7634(&t, n);
    fn_8_44A20(arg1, &t);
    sp_dtor((Sp44770 *)(void *)&t);
    end = *(u8 **)((u8 *)arg0 + 0x20) + *(s32 *)((u8 *)arg0 + 0x1c) * 8;
    walk = *(u8 **)((u8 *)arg0 + 0x20);
    while (walk != end) {
        fn_8_44A20(arg1, walk);
        walk += 8;
    }
}

}
