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

extern s32 fn_8_2BB0(void *self, s32 a, u32 name);
extern void fn_8_3B644(void *buf, u32 name, void *out);
extern void fn_8_420C0(void *q, void *map, void *buf);
extern void fn_8_39BB0(void *obj, s32 a, void *b);
extern void *fn_8_4AB4(u32 size);
extern void fn_8_7634(void *out, void *obj);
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
        fn_801F75F0(lbl_8_rodata_364);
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
        b->prev = ((Blk **)lbl_8_bss_24[0])[idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

class Cmd;

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o) { obj = o.obj; ctrl = o.ctrl; if (ctrl != 0) { *ctrl += 1; } }
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void *c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual Sp c12(void *key);
    virtual void c13(void *key, Sp *val);
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual f64 c23();
    virtual void c24();
    virtual void c25();
    virtual void c26();
};

struct Key {
    void *owner;   /* 0x00 */
    s32 idx;       /* 0x04 */
    u32 a;         /* 0x08 */
    u32 b;         /* 0x0C */
};

struct Q {
    void *p;       /* 0x00 */
    u8 b;          /* 0x04 */
};

struct Res {
    void *vt;      /* 0x00 */
    u32 f4;        /* 0x04 */
    u32 f8;        /* 0x08 */
    u32 fC;        /* 0x0C */
    u8 b10;        /* 0x10 */
    u8 pad11[3];   /* 0x11 */
    void *f14;     /* 0x14 */
};

static inline void sp_copy(Sp *d, const Sp *s)
{
    u32 *c = s->ctrl;
    Cmd *o = s->obj;
    d->ctrl = c;
    d->obj = o;
    if (c != 0) {
        *c += 1;
    }
}

static inline void sp_release(Sp *p)
{
    Cmd *o;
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

extern "C" void fn_8_2C684(u8 *self, char *name, Sp *arg2)
{
    Sp spT;
    Sp spA;
    Sp spB;
    Q q1;
    volatile Q d1;
    Key k;
    u32 buf[3];
    u32 out;
    u8 b10;
    u8 *m;
    u8 *x;
    void *p;
    void *r29;

    p = fn_8_4AB4(0x18);
    if (p != NULL) {
        ((Res *)p)->vt = (void *)lbl_8_data_1334;
        ((Res *)p)->vt = (void *)lbl_8_data_128C;
        ((Res *)p)->f4 = 0;
        ((Res *)p)->vt = (void *)lbl_8_data_11E4;
        ((Res *)p)->f8 = 0;
        ((Res *)p)->fC = 0;
        ((Res *)p)->b10 = *(u8 *)&b10;
        ((Res *)p)->f14 = (u8 *)p + 0xC;
    }
    fn_8_7634(&spT, p);

    sp_copy(&spA, arg2);
    ((Cmd *)spT.obj)->c13((u8 *)self + 0x94, &spA);
    sp_release(&spA);

    sp_copy(&spB, &spT);

    r29 = *(void **)(self + 0xF4);
    k.owner = self;
    k.a = 0;
    k.b = 0;
    k.idx = fn_8_2BB0(*(void **)(self + 4), 7, (u32)name);
    if (k.idx == -1) {
        fn_8_3B644(buf, (u32)name, &out);
        m = (u8 *)k.owner + 8;
        fn_8_420C0(&q1, m, buf);
        x = (u8 *)q1.p + 0xC;
        d1.p = q1.p;
        d1.b = q1.b;
        k.a = (u32)m;
        k.b = (u32)x;
        fn_8_39BB0(buf, -1, q1.p);
    }
    ((Cmd *)r29)->c13(&k, &spB);
    sp_release(&spB);
    sp_release(&spT);
}
