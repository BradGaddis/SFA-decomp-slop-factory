#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" u32 lbl_8_bss_10[];
extern "C" s32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18[];
extern "C" u32 lbl_8_bss_1C[];
extern "C" u32 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28[];
extern "C" void *lbl_8_bss_2C;
extern "C" u32 lbl_8_bss_30[];
extern "C" u32 lbl_8_bss_34;
extern "C" char lbl_8_rodata_304[];
extern "C" char lbl_8_rodata_330[];
extern "C" char lbl_8_rodata_364[];
extern "C" u8 lbl_8_rodata_65C[];
extern "C" u8 lbl_8_rodata_6C0[];

extern "C" void fn_8_3B174(void **out, void *map, void *key);

typedef struct Entry {
    void *f00;
    s32 f04;
    s32 f08;
} Entry;

typedef struct Node {
    u8 pad_00[0x1C];
    Entry *f1C;
} Node;

class Cmd2 {
public:
    virtual ~Cmd2();
};

class Sp {
public:
    Cmd2 *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o)
    {
        obj = o.obj;
        ctrl = o.ctrl;
        if (ctrl != 0) {
            *ctrl += 1;
        }
    }
};

class Dtor {
public:
    virtual ~Dtor();
};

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

static inline void sp_release(Sp *p)
{
    Cmd2 *o;
    if (p->ctrl != 0) {
        if ((*p->ctrl -= 1) == 0) {
            lwfree(p->ctrl);
            o = p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

typedef struct Obj {
    void **vt;
    u8 pad_04[0x28];
    s32 f2C;
    s32 f30;
    s32 f34;
} Obj;

typedef Sp (*VFn)(Obj *, s32, Entry *);

typedef void (*VFn2)(Sp *, Obj *, s32, Entry *);

typedef void (*VFn2)(Sp *, Obj *, s32, Entry *);

extern "C" s32 fn_8_30444(Obj *self, s32 a2, void *key, s32 a5)
{
    Node *e;
    s32 n;
    s32 m;
    Sp tmp;

    fn_8_3B174((void **)&e, (u8 *)self + 0x18, key);
    if (e != (Node *)((u8 *)self + 0x1C)) {
        if (e->f1C->f04 == 1) {
            self->f2C = a2;
            self->f30 = 1;
            self->f34 = a5;
            m = self->f30;
            n = e->f1C->f08;
            if (n < 0) {
                if (m < -n) {
                    fn_801F75F0((const char *)lbl_8_rodata_65C, e->f1C->f00);
                }
            } else if (n != m) {
                fn_801F75F0((const char *)lbl_8_rodata_6C0, e->f1C->f00);
            }
            ((VFn2)(*(void **)((u8 *)*(void **)self + 0xB0)))(&tmp, self, 1, e->f1C);
            sp_release(&tmp);
            return 1;
        }
    }
    return 0;
}
