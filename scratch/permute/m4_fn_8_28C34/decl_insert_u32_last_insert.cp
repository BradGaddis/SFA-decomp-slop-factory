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
extern void fn_801F7320(char *buf, const char *fmt, ...);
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
extern char lbl_8_rodata_648[];
extern u8 lbl_8_data_11E4[];
extern u8 lbl_8_data_128C[];
extern u8 lbl_8_data_1334[];
extern u8 lbl_8_data_1778[];

extern void *fn_8_4AB4(u32 size);
extern void fn_8_7634(void *out, void *v);
extern s32 fn_8_2BB0(void *self, s32 a, u32 name);
extern void fn_8_3B644(void *buf, u32 name, void *out);
extern void fn_8_420C0(void *q, void *map, void *buf);
extern void fn_8_39BB0(void *buf, s32 a);
extern u32 fn_8_2B54(u32 self, u32 index);
extern u8 *fn_8_3A2C0(void *map, void *key);
extern void fn_8_42E60(void *s, u32 *p, u32 *q, void *a4, u32 a5, u32 a6, void *a7, void *a8);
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
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13(void *key, void *val);
};

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o) { obj = o.obj; ctrl = o.ctrl; if (ctrl != 0) { *ctrl += 1; } }
    Sp &operator=(const Sp &o)
    {
        if (this != &o) {
            if (ctrl != 0) {
                if ((*ctrl -= 1) == 0) {
                    lwfree(ctrl);
                    Cmd *t = obj;
                    delete t;
                }
                ctrl = 0;
                obj = 0;
            }
            obj = o.obj;
            ctrl = o.ctrl;
            if (ctrl != 0) {
                *ctrl += 1;
            }
        }
        return *this;
    }
};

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

static inline void sp_copy(Sp *d, const Sp *s)
{
    d->ctrl = s->ctrl;
    d->obj = s->obj;
    if (d->ctrl != 0) {
        *d->ctrl += 1;
    }
}

struct Key {
    void *owner;
    s32 idx;
    void *a;
    void *b;
};

struct Q {
    void *p;
    u8 b;
};

struct Res18 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    Sp p;
};

struct Node {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    Sp sp;
};

extern "C" void fn_8_28ACC(Res18 *out, Key *key, Sp *p);

struct T42 {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 pad9[3];
    u32 fC;
};

extern "C" void fn_8_28C34(u8 *self, u8 *arg1)
{
    u8 nameBuf[0x2C];
    Res18 res;
    Key key;
    Key blk;
    u32 buf[3];
    Sp sp48;
    Sp sp40;
    Sp t;
    Sp t2;
    Q q;
    volatile Q d;
    void *sp1C;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    volatile u8 spC;
    void *a4;
    u32 a5;
    u32 a6;
    u8 *a1;
    void *a8;
    u8 *obj;
    s32 idx;
    u8 *m;
    u8 *x;
    Node *node;
    Sp *psp;
    u32 b0;

    obj = (u8 *)fn_8_4AB4(0x3C);
    if (obj != NULL) {
        a1 = arg1;
        *(void **)obj = (void *)lbl_8_data_1334;
        *(void **)obj = (void *)lbl_8_data_128C;
        a6 = 0;
        *(u32 *)(obj + 4) = a6;
        *(void **)obj = (void *)lbl_8_data_11E4;
        *(u32 *)(obj + 8) = a6;
        *(u32 *)(obj + 0xC) = a6;
        a5 = spC;
        *(u8 *)(obj + 0x10) = a5;
        a4 = (void *)(obj + 0xC);
        *(void **)(obj + 0x14) = a4;
        *(void **)obj = (void *)lbl_8_data_1778;
        *(u8 *)(obj + 0x1C) = a6;
        *(u32 *)(obj + 0x20) = a6;
        *(u32 *)(obj + 0x24) = a6;
        *(u32 *)(obj + 0x28) = a6;
        *(void **)(obj + 0x18) = (void *)a1;
        fn_8_42E60((T42 *)(obj + 0x2C), &sp14, &sp18, a4, a5, a6, (void *)a1, (void *)obj);
    }
    fn_8_7634(&sp48, obj);
    *(void **)(arg1 + 0x110) = sp48.obj;

    sp40.obj = *(Cmd **)(self + 0x16C);
    sp40.ctrl = *(u32 **)(self + 0x170);
    if (sp40.ctrl != 0) {
        *sp40.ctrl += 1;
    }
    sp48.obj->c13(self + 0x94, &sp40);
    sp_release(&sp40);

    key.owner = 0;
    key.idx = -1;
    key.a = 0;
    key.b = 0;
    if (*(s32 *)(arg1 + 0x94) == -1) {
        fn_801F7320((char *)nameBuf, lbl_8_rodata_648);
        m = 0;
        x = m;
        idx = fn_8_2BB0(*(void **)(self + 4), 7, (u32)nameBuf);
        if (idx == -1) {
            fn_8_3B644(buf, (u32)nameBuf, &sp10);
            m = self + 8;
            fn_8_420C0(&q, m, buf);
            d.p = q.p;
            x = (u8 *)q.p + 0xC;
            d.b = q.b;
            fn_8_39BB0(buf, -1);
        }
        key.owner = self;
        key.idx = idx;
        key.a = (void *)m;
        key.b = (void *)x;
    } else {
        idx = fn_8_2B54(*(u32 *)(self + 4), *(s32 *)(arg1 + 0x94));
        key.owner = self;
        key.idx = idx;
        key.a = 0;
        key.b = 0;
    }

    sp_copy(&t, &sp48);
    blk = key;
    fn_8_28ACC(&res, &blk, &t);
    node = (Node *)fn_8_3A2C0(self + 0x150, &arg1);
    node->f4 = res.f0;
    node->f8 = res.f4;
    node->fC = res.f8;
    node->f10 = res.fC;
    psp = &res.p;
    node->sp = *psp;
    if (psp != 0) {
        sp_release(psp);
    }
    sp_release(&t);

    sp1C = *(void **)(arg1 + 0x14);
    if (sp1C != NULL) {
        sp_copy(&t2, &sp48);
        node = (Node *)fn_8_3A2C0(self + 0x150, &sp1C);
        ((Cmd *)node->sp.obj)->c13(&key, &t2);
        sp_release(&t2);
    } else {
        *(Sp *)(self + 0x104) = sp48;
    }
    sp_release(&sp48);
}
