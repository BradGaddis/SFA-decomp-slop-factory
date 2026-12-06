#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Key {
    u32 unk0;
    s32 id;
    u32 unk8;
    s32 ver;
} Key;

class Cmd2;

class Sp {
public:
    Cmd2 *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o);
    Sp &operator=(const Sp &o);
};

class Cmd2 {
public:
    virtual ~Cmd2();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void *m9();
    virtual void *m10();
};

class Self {
public:
    virtual ~Self();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11(void *a);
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
extern void *fn_801EF850(void *a, s32 b, void *c, void *e, s32 f);
extern s32 fn_8_2DA58(u8 *self, s32 a1, void *a2);
extern u8 *fn_8_3A884(void *a, void *b);
extern char lbl_8_data_1030[];
extern char lbl_8_data_FF0[];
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

static inline void sp_dtor(Sp *p)
{
    if (p->ctrl != NULL) {
        if (--*p->ctrl == 0) {
            lwfree(p->ctrl);
            delete p->obj;
        }
        p->ctrl = (u32 *)NULL;
        p->obj = (Cmd2 *)NULL;
    }
}

inline Sp::Sp(const Sp &o)
{
    u32 *c = o.ctrl;
    Cmd2 *p = o.obj;
    ctrl = c;
    obj = p;
    if (c != NULL) {
        *c += 1;
    }
}

inline Sp &Sp::operator=(const Sp &o)
{
    if (this != &o) {
        sp_dtor(this);
        obj = o.obj;
        ctrl = o.ctrl;
        if (ctrl != NULL) {
            *ctrl += 1;
        }
    }
    return *this;
}

extern "C" s32 fn_8_2F4A8(Self *self, Key *arg1, Sp *arg2)
{
    Sp tmp(*arg2);
    s32 res;
    u8 *n;
    Sp *sp;
    Cmd2 *obj;
    void *k;
    void *r;

    res = fn_8_2DA58((u8 *)self, (s32)arg1, &tmp);
    sp_dtor(&tmp);
    if ((u8)res != 0) {
        return 1;
    }
    n = fn_8_3A884((u8 *)self + 8, arg1);
    sp = (Sp *)(n + 0x10);
    *sp = *arg2;
    obj = arg2->obj;
    k = obj->m9();
    if (k != NULL) {
        s32 kid = *(s32 *)((u8 *)k + 0x98);
        bool match;
        if (kid != -1 && arg1->id != -1) {
            match = kid == arg1->id;
        } else if (kid != -1 && arg1->id == -1) {
            match = 0;
        } else if (kid == -1 && arg1->id != -1) {
            match = 0;
        } else {
            match = *(s32 *)((u8 *)k + 0xA0) == arg1->ver;
        }
        if (match) {
            r = fn_801EF850(arg2->obj, 0, lbl_8_data_1030, lbl_8_data_FF0, 0);
            if (r == NULL) {
                r = arg2->obj->m10();
            }
            self->s11(r);
        }
    }
    return 1;
}
