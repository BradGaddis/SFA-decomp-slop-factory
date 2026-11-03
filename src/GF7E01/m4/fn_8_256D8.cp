#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};


class Del256D8 {
public:
    virtual ~Del256D8();
};

typedef struct R256D8 R256D8;
struct R256D8 { s32 cnt; };

typedef struct Sp256D8 Sp256D8;
struct Sp256D8 { Del256D8 *ptr; R256D8 *ref; };

typedef struct O256D8 O256D8;
struct O256D8 { u32 vt; u32 f4; };

typedef struct B256D8 B256D8;
struct B256D8 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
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
extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1BD8;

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

static inline void sp_dtor(Sp256D8 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R256D8 *)NULL;
        p->ptr = (Del256D8 *)NULL;
    }
}

void fn_8_256D8(B256D8 *arg0)
{
    O256D8 *o;
    Sp256D8 tmp;
    u32 q;
    u32 out;
    o = (O256D8 *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_1BD8;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)arg0 + 0x138);
    fn_8_4131C(&out, (void *)&arg0->m134, &q, (void *)&tmp);
    sp_dtor(&tmp);
}

}
