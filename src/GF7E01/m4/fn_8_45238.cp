#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del {
public:
    virtual ~Del();
};

typedef struct Ref Ref;
struct Ref { s32 cnt; };

struct Sp {
    Del *ptr;
    Ref *ref;
    Sp() {}
    Sp(const Sp &o);
    Sp &operator=(const Sp &o);
};

struct S {
    u32 n;
    u32 pad;
    u8 *p;
};

struct Obj {
    void *vt;
    s32 f4;
    u8 f8;
    u8 pad9[3];
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    S inner;
};

struct A1 {
    u8 *f0;
    s32 f4;
    u8 pad8[4];
    u8 *fC;
};

struct Vec {
    s32 unk0;
    u32 count;
    void *data;
};

extern "C" {
int strlen(const char *);
void abort(void);
void fn_801F7510(void *, void *, ...);
void fn_801F75F0(void *, ...);
u8 *fn_8_2B64(s32, s32);
s32 fn_8_2DA58(u8 *, s32, void *);
u8 *fn_8_4AB4(u32);
void fn_8_37880(void *, s16);
void fn_8_3B7D8(void *, void *);
void fn_8_4AFDC(void *, void *, void *, void *, void *);
void fn_8_4A0E0(void *, u32, void *);
void fn_8_7634(void *, void *);
extern u32 __files;
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern s32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24;
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_1D68;
extern u32 lbl_8_data_1BD8;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern u8 lbl_8_rodata_AB1[];
extern char lbl_8_rodata_B2C[];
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
    size = (1u << (b->idx + *(u32 *)&lbl_8_bss_30 + 1)) + 16;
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
        b->prev = ((Blk **)*(u32 *)&lbl_8_bss_24)[b->idx];
        ((Blk **)*(u32 *)&lbl_8_bss_24)[b->idx] = b;
    }
}

static inline void sp_dtor(Sp *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (Ref *)NULL;
        p->ptr = (Del *)NULL;
    }
}

inline Sp::Sp(const Sp &o)
{
    Ref *r = o.ref;
    Del *p = o.ptr;
    ref = r;
    ptr = p;
    if (r != NULL) {
        r->cnt++;
    }
}

inline Sp &Sp::operator=(const Sp &o)
{
    if (this != &o) {
        sp_dtor(this);
        ptr = o.ptr;
        ref = o.ref;
        if (ref != NULL) {
            ref->cnt++;
        }
    }
    return *this;
}

extern "C" s32 fn_8_45238(u8 *self, A1 *a, Sp *arg2)
{
    Sp tmp(*arg2);
    s32 res;
    S s;
    S *sptr;
    S *op;
    u8 *name;
    u32 len;
    u32 sp1C;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    Sp t;
    Obj obj;
    Blk **buckets;
    u32 shift;
    u32 total;
    u32 count;
    u32 i;
    s32 idx;

    res = fn_8_2DA58(self, (s32)a, &tmp);
    sp_dtor(&tmp);
    if ((u8)res != 0) {
        return 1;
    }

    if (a->f4 == -1) {
        name = *(u8 **)((u8 *)a->fC + 8);
        if (name == NULL) {
            name = lbl_8_rodata_AB1;
        }
    } else {
        name = fn_8_2B64(*(s32 *)((u8 *)a->f0 + 4), 7);
    }
    s.pad = 0;
    sptr = &s;
    len = strlen((const char *)name);

    buckets = (Blk **)lbl_8_bss_24;
    shift = lbl_8_bss_30;
    total = 0;
    count = lbl_8_bss_34;
    for (i = 0; i < count; i++) {
        u32 cnt = 0;
        Blk *b = *buckets++;
        while (b != NULL) {
            b = b->prev;
            cnt++;
        }
        total += (0x10 + (1u << (shift + 1))) * cnt;
        shift++;
    }
    if (len > (u32)(total + lbl_8_bss_1C[0] - 1)) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_B2C);
        abort();
    }
    *(u8 *)&sp14 = *(u8 *)&sp18;
    fn_8_4AFDC(sptr, name, name + len, &sp1C, &sp14);

    op = (S *)((u8 *)&obj + 0x1C);
    obj.vt = (void *)&lbl_8_data_1334;
    obj.vt = (void *)&lbl_8_data_128C;
    obj.f4 = 0;
    obj.vt = (void *)&lbl_8_data_1D68;
    obj.f8 = 1;
    obj.fC = 0;
    obj.f10 = -1;
    obj.f14 = 0;
    obj.f18 = 0;
    *(u32 *)((u8 *)op + 4) = s.pad;

    fn_8_3B7D8(&sp10, op);
    *(u8 *)&sp8 = *(u8 *)&spC;
    fn_8_4AFDC(op, s.p, s.p + s.n, &sp10, &sp8);
    idx = ((s32 (*)(void *))((void **)obj.vt)[0x60 / 4])(&obj);
    fn_8_37880(&obj, -1);
    if (s.p != NULL) {
        lwfree(s.p);
    }

    {
        u8 *n = fn_8_4AB4(8);
        if (n != NULL) {
            *(void **)n = (void *)&lbl_8_data_1334;
            *(void **)n = (void *)&lbl_8_data_128C;
            *(s32 *)(n + 4) = 0;
            *(void **)n = (void *)&lbl_8_data_1BD8;
        }
        fn_8_7634(&t, n);
    }
    fn_8_4A0E0((void *)(self + 0x18), (u32)(idx + 1), &t);
    sp_dtor(&t);

    {
        Sp *dest = (Sp *)(*(u8 **)(self + 0x20) + idx * 8);
        *dest = *arg2;
    }
    return 1;
}