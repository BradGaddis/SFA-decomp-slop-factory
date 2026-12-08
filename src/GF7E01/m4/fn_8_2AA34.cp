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
extern u32 lbl_8_data_11E4[];
extern u32 lbl_8_data_128C[];
extern u32 lbl_8_data_1334[];
extern void *fn_8_4AB4(u32);
extern void fn_8_7634(void *, void *);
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

class Cmd {
public:
    virtual ~Cmd();
};

struct Pair {
    void *obj;
    u32 *ctrl;
};

struct Res {
    u32 *vt;       /* 0x00 */
    u32 f4;        /* 0x04 */
    u32 f8;        /* 0x08 */
    u32 fC;        /* 0x0C */
    u8 b10;        /* 0x10 */
    u8 pad11[3];
    void *f14;     /* 0x14 */
};

struct Self {
    u8 pad000[0xFC];
    Pair p0FC;          /* 0x0FC */
    u8 pad104[8];       /* 0x104 */
    Pair p10C;          /* 0x10C */
    u8 pad114[0x28];    /* 0x114 */
    u32 f13C;           /* 0x13C */
    u32 f140;           /* 0x140 */
    u8 pad144[4];       /* 0x144 */
    void *f148;         /* 0x148 */
};

typedef void (*FnV)(void *);
typedef void (*FnVi)(void *, int);
class VSelf {
public:
    virtual void m08();
    virtual void m0C();
    virtual void m10();
    virtual void m14();
    virtual void m18();
    virtual void m1C();
    virtual void m20();
    virtual void m24();
    virtual void m28();
    virtual void m2C();
    virtual void m30();
    virtual void m34();
    virtual void m38();
    virtual void m3C();
    virtual void m40();
    virtual void m44();
    virtual void m48();
    virtual void m4C();
    virtual void m50();
    virtual void m54();
    virtual void m58(int);
};


extern "C" void fn_8_2AA34(Self *self)
{
    u32 b10;
    Pair t;
    Pair *src;
    Res *p;

    ((VSelf *)self)->m2C();

    src = (Pair *)((u8 *)self->f148 + 8);
    if (&self->p10C != src) {
        if (self->p10C.ctrl != 0) {
            if (--*self->p10C.ctrl == 0) {
                lwfree(self->p10C.ctrl);
                delete (Cmd *)self->p10C.obj;
            }
            self->p10C.ctrl = 0;
            self->p10C.obj = 0;
        }
        self->p10C.obj = src->obj;
        self->p10C.ctrl = src->ctrl;
        if (self->p10C.ctrl != 0) {
            (*self->p10C.ctrl)++;
        }
    }

    ((VSelf *)self)->m58(-1);

    self->f140 = self->f13C;

    p = (Res *)fn_8_4AB4(0x18);
    if (p != 0) {
        p->vt = lbl_8_data_1334;
        p->vt = lbl_8_data_128C;
        p->f4 = 0;
        p->vt = lbl_8_data_11E4;
        p->f8 = 0;
        p->fC = 0;
        p->b10 = *(u8 *)&b10;
        p->f14 = (u8 *)p + 0xC;
    }
    fn_8_7634(&t, p);
    if (&self->p0FC != &t) {
        if (self->p0FC.ctrl != 0) {
            if (--*self->p0FC.ctrl == 0) {
                lwfree(self->p0FC.ctrl);
                delete (Cmd *)self->p0FC.obj;
            }
            self->p0FC.ctrl = 0;
            self->p0FC.obj = 0;
        }
        self->p0FC.obj = t.obj;
        self->p0FC.ctrl = t.ctrl;
        if (self->p0FC.ctrl != 0) {
            (*self->p0FC.ctrl)++;
        }
    }
    if (t.ctrl != 0) {
        if (--*t.ctrl == 0) {
            lwfree(t.ctrl);
            delete (Cmd *)t.obj;
        }
        t.ctrl = 0;
        t.obj = 0;
    }
}
