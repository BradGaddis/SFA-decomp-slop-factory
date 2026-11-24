#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" {
extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(const char *fmt, ...);
extern char __files[];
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
extern char lbl_8_rodata_AB1[];
extern char lbl_8_rodata_B2C[];
extern char lbl_8_data_1334[];
extern char lbl_8_data_128C[];
extern char lbl_8_data_1D68[];
extern void fn_8_2DCDC(void *ret, void *self, void *key);
extern u8 *fn_8_2B64(void *self, s32 a);
extern void fn_8_4AFDC(void *out, u8 *p, u8 *end, void *a, void *b);
extern void fn_8_3B7D8(void *a, void *b);
extern void *fn_8_37880(void *arg0, s16 arg1);
extern void *fn_8_7634(void *out, u32 size);
extern u32 strlen(const char *s);
extern void abort(void);
}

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

static inline u32 mem_avail(void)
{
    u32 total;
    u32 n;
    u32 shift;
    u32 one;
    Blk **slot;
    u32 c;
    Blk *b;

    n = lbl_8_bss_34;
    slot = (Blk **)lbl_8_bss_24[0];
    total = 0;
    shift = lbl_8_bss_30[0];
    one = 1;
    for (; n != 0; n--) {
        b = *slot;
        c = 0;
        while (b != 0) {
            b = b->prev;
            c++;
        }
        total += ((one << (shift + 1)) + 0x10) * c;
        slot++;
        shift++;
    }
    return total;
}

class Del45 {
public:
    virtual ~Del45();
};
struct Ref45 {
    s32 cnt;
};
struct P45 {
    Del45 *ptr;
    Ref45 *ref;
};
struct Key45 {
    void *f0;
    s32 f4;
    u32 f8;
    void *fC;
};
struct Out3 {
    u32 size;
    u32 req;
    u8 *mem;
};

struct X45 {
    void *vt;
    u32 f4;
    u8 f8;
    void *fc;
    s32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    void *f24;
};

typedef u32 (*VF60)(void *);

static inline void spd(P45 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (Ref45 *)NULL;
        p->ptr = (Del45 *)NULL;
    }
}

extern "C" void fn_8_45C88(P45 *arg0, u8 *arg1, Key45 *arg2)
{
    P45 save;
    P45 tmp;
    Out3 A;
    X45 x;
    u32 v1C;
    u8 sp14[8];
    u32 v10;
    u8 sp8[8];
    u8 *q;
    u8 *p;
    u32 len;
    u32 idx;

    fn_8_2DCDC((void *)(void *)&tmp, arg1, arg2);
    save.ref = tmp.ref;
    save.ptr = tmp.ptr;
    if (save.ref != NULL) {
        save.ref->cnt++;
    }
    spd((P45 *)(void *)&tmp);
    if (save.ptr != NULL) {
        arg0->ptr = save.ptr;
        arg0->ref = save.ref;
        if (arg0->ref != NULL) arg0->ref->cnt++;
        spd((P45 *)(void *)&save);
        return;
    }
    if (arg2->f4 == -1) {
        p = *(u8 **)((u8 *)arg2->fC + 8);
        if (p == NULL) {
            p = (u8 *)lbl_8_rodata_AB1;
        }
    } else {
        p = fn_8_2B64(*(void **)((u8 *)arg2->f0 + 4), 7);
    }
    A.req = 0;
    q = (u8 *)(void *)&A;
    len = strlen((const char *)p);
    if (len > mem_avail() + (lbl_8_bss_1C[0] - 1)) {
        fn_801F7510(__files + 0xa0, lbl_8_rodata_B2C);
        abort();
    }
    sp14[0] = sp14[4];
    fn_8_4AFDC((void *)(void *)q, p, p + len, (void *)(void *)&v1C,
               (void *)(void *)sp14);
    q = (u8 *)(void *)&x + 0x1c;
    *(void **)(void *)&x = (void *)lbl_8_data_1334;
    *(void **)(void *)&x = (void *)lbl_8_data_128C;
    x.f4 = 0;
    *(void **)(void *)&x = (void *)lbl_8_data_1D68;
    x.f8 = 1;
    x.fc = 0;
    x.f10 = -1;
    x.f14 = 0;
    x.f18 = 0;
    *(u32 *)(q + 4) = A.req;
    fn_8_3B7D8((void *)(void *)&v10, (void *)(void *)q);
    sp8[0] = sp8[4];
    fn_8_4AFDC((void *)(void *)q, A.mem, A.mem + A.size,
               (void *)(void *)&v10, (void *)(void *)sp8);
    idx = (*(VF60 *)((u8 *)(*(void **)(void *)&x) + 0x60))((void *)(void *)&x);
    fn_8_37880((void *)(void *)&x, -1);
    if (A.mem != NULL) {
        lwfree(A.mem);
    }
    if (idx < *(u32 *)(arg1 + 0x1c)) {
        P45 *e = (P45 *)(*(u8 **)(arg1 + 0x20) + idx * 8);
        arg0->ptr = e->ptr;
        arg0->ref = e->ref;
        if (arg0->ref != NULL) arg0->ref->cnt++;
        spd((P45 *)(void *)&save);
        return;
    }
    fn_8_7634((void *)(void *)arg0, 0);
    spd((P45 *)(void *)&save);
}