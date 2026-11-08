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
extern u32 lbl_8_data_1124[];
extern u32 lbl_8_data_11E4[];
extern u32 lbl_8_data_128C[];
extern u32 lbl_8_data_1334[];
extern u32 lbl_8_data_1350[];
extern u32 lbl_8_data_14E0[];
extern u32 lbl_8_data_15CC[];
extern u32 lbl_8_data_16B8[];
extern char lbl_8_rodata_650[];
extern char lbl_8_rodata_658[];
extern void fn_8_42074(void *);
extern s32 fn_8_2BB0(void *, s32, u32);
extern void fn_8_3B644(void *, u32, void *);
extern void fn_8_420C0(void *, void *, void *);
extern void fn_8_39BB0(void *, s32, void *);
extern void fn_8_421B4(void *);
extern void *fn_8_4AB4(u32);
extern void fn_8_7634(void *, void *);
extern void fn_8_2C684(void *, char *, void *);
extern void fn_8_42660(void *);
extern void fn_8_2C630(void *, void *, void *);
extern void *fn_8_3AFC0(void *, void *);
extern void fn_8_2A9F4(void *);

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
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void *m39();
    virtual void m40(void *a);
    virtual void m41();
};

struct Pair {
    void *obj;
    u32 *ctrl;
};

struct Ent {
    void *owner;   /* 0x00 */
    s32 idx;       /* 0x04 */
    void *ptr;     /* 0x08 */
    u32 val;       /* 0x0C */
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

struct QQ {
    u32 a;
    u32 b;
};

struct Res {
    u32 *vt;       /* 0x00 */
    u32 f4;        /* 0x04 */
    u32 f8;        /* 0x08 */
    u32 fC;        /* 0x0C */
    u8 b10;        /* 0x10 */
    u8 pad11[3];
    void *f14;     /* 0x14 */
    u32 f18;       /* 0x18 */
    u32 f1C;       /* 0x1C */
    u8 b20;        /* 0x20 */
    u8 pad21[3];
    void *f24;     /* 0x24 */
    u32 f28;       /* 0x28 */
    u32 f2C;       /* 0x2C */
    u32 f30;       /* 0x30 */
    u32 f34;       /* 0x34 */
    u32 f38;       /* 0x38 */
};

struct Self {
    void *f000;        /* 0x000 */
    s32 f004;          /* 0x004 */
    u32 f008[3];       /* 0x008 */
    Ent ents[14];      /* 0x014 */
    Pair p0F4;         /* 0x0F4 */
    u32 unk0FC[2];     /* 0x0FC */
    Pair p104;         /* 0x104 */
    u8 pad10C[0x44];   /* 0x10C */
    u32 f150[4];       /* 0x150 */
    u32 f160[3];       /* 0x160 */
    Pair p16C;         /* 0x16C */
};

static inline void pair_release(Pair *v)
{
    if (v->ctrl != 0) {
        if (--*v->ctrl == 0) {
            lwfree(v->ctrl);
            delete (Cmd *)v->obj;
        }
        v->ctrl = 0;
        v->obj = 0;
    }
}

static inline void pair_assign(Pair *dst, Pair *src)
{
    if (dst != src) {
        if (dst->ctrl != 0) {
            if (--*dst->ctrl == 0) {
                lwfree(dst->ctrl);
                delete (Cmd *)dst->obj;
            }
            dst->ctrl = 0;
            dst->obj = 0;
        }
        dst->obj = src->obj;
        dst->ctrl = src->ctrl;
        if (dst->ctrl != 0) {
            (*dst->ctrl)++;
        }
    }
}

extern "C" void fn_8_2B138(Self *self, void *arg1)
{
    u32 bufTop[4];
    Key k2;
    Key k1;
    u32 buf2[3];
    u32 buf1[3];
    Pair tFirst;
    Pair t18;
    Pair t38;
    Pair t1;
    Pair t2;
    QQ q1;
    QQ q2;
    volatile Q d2;
    Q qTop;
    volatile Q d1;
    u32 out_top;
    u32 b10_18;
    u32 b20_38;
    u32 b20_3c1;
    u32 out_3c1;
    u32 b20_3c2;
    u32 out_3c2;
    u32 b10_38;
    u32 b10_3c1;
    u32 b10_3c2;
    s32 i;
    s32 v;
    u8 *node;
    u32 name;
    void *pp;
    u8 *x;

    self->f004 = (s32)arg1;
    fn_8_42074(&self->f008);
    for (i = 0; i < 14; i++) {
        name = lbl_8_data_1350[i];
        pp = NULL;
        x = (u8 *)pp;
        v = fn_8_2BB0((void *)self->f004, 7, name);
        if (v == -1) {
            fn_8_3B644(bufTop, name, &out_top);
            pp = &self->f008;
            fn_8_420C0(&qTop, pp, bufTop);
            d1.p = qTop.p;
            x = (u8 *)qTop.p + 0xC;
            d1.b = qTop.b;
            d2.p = qTop.p;
            d2.b = qTop.b;
            fn_8_39BB0(bufTop, -1, qTop.p);
        }
        self->ents[i].owner = self;
        self->ents[i].idx = v;
        self->ents[i].ptr = pp;
        self->ents[i].val = (u32)x;
    }
    fn_8_421B4(&self->f150);

    fn_8_7634(&tFirst, NULL);
    pair_assign(&self->p104, &tFirst);
    pair_release(&tFirst);

    {
        Res *p = (Res *)fn_8_4AB4(0x18);
        if (p != 0) {
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_11E4;
            p->f8 = 0;
            p->fC = 0;
            p->b10 = *(u8 *)&b10_18;
            p->f14 = (u8 *)p + 0xC;
        }
        fn_8_7634(&t18, p);
        pair_assign(&self->p0F4, &t18);
        pair_release(&t18);
    }

    {
        Res *p = (Res *)fn_8_4AB4(0x38);
        if (p != 0) {
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_11E4;
            p->f8 = 0;
            p->fC = 0;
            p->b10 = *(u8 *)&b10_38;
            p->f14 = (u8 *)p + 0xC;
            p->vt = lbl_8_data_1124;
            p->f18 = 0;
            p->f1C = 0;
            p->b20 = *(u8 *)&b20_38;
            p->f24 = (u8 *)p + 0x1C;
            p->vt = lbl_8_data_16B8;
        }
        ((Cmd *)p)->m40(self);
        fn_8_7634(&t38, p);
        fn_8_2C684(self, lbl_8_rodata_650, &t38);
        pair_release(&t38);
    }

    {
        Res *p = (Res *)fn_8_4AB4(0x3C);
        if (p != 0) {
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_11E4;
            p->f8 = 0;
            p->fC = 0;
            p->b10 = *(u8 *)&b10_3c1;
            p->f14 = (u8 *)p + 0xC;
            p->vt = lbl_8_data_1124;
            p->f18 = 0;
            p->f1C = 0;
            p->b20 = *(u8 *)&b20_3c1;
            p->f24 = (u8 *)p + 0x1C;
            p->vt = lbl_8_data_15CC;
        }
        v = self->f004;
        p->f28 = (u32)self;
        fn_8_42660((u8 *)&p->f18);
        for (node = (u8 *)((Cmd *)p)->m39(); node != NULL && (name = *(u32 *)node) != 0;
             node += 0x10) {
            k2.owner = self;
            k2.a = 0;
            k2.b = 0;
            k2.idx = fn_8_2BB0((void *)self->f004, 7, name);
            if (k2.idx == -1) {
                fn_8_3B644(buf2, name, &out_3c1);
                fn_8_2C630(&q1, (u8 *)k2.owner + 8, buf2);
                k2.a = q1.a;
                k2.b = q1.b;
                fn_8_39BB0(buf2, -1, (void *)q1.a);
            }
            *(u32 *)((u8 *)fn_8_3AFC0((u8 *)&p->f18, &k2) + 0x10) = (u32)node;
        }
        p->f38 = (u32)v;
        fn_8_7634(&t1, p);
        fn_8_2C684(self, lbl_8_rodata_658, &t1);
        pair_release(&t1);
    }

    {
        Res *p = (Res *)fn_8_4AB4(0x3C);
        if (p != 0) {
            p->vt = lbl_8_data_1334;
            p->vt = lbl_8_data_128C;
            p->f4 = 0;
            p->vt = lbl_8_data_11E4;
            p->f8 = 0;
            p->fC = 0;
            p->b10 = *(u8 *)&b10_3c2;
            p->f14 = (u8 *)p + 0xC;
            p->vt = lbl_8_data_1124;
            p->f18 = 0;
            p->f1C = 0;
            p->b20 = *(u8 *)&b20_3c2;
            p->f24 = (u8 *)p + 0x1C;
            p->vt = lbl_8_data_14E0;
        }
        v = self->f004;
        p->f28 = (u32)self;
        fn_8_42660((u8 *)&p->f18);
        for (node = (u8 *)((Cmd *)p)->m39(); node != NULL && (name = *(u32 *)node) != 0;
             node += 0x10) {
            k1.owner = self;
            k1.a = 0;
            k1.b = 0;
            k1.idx = fn_8_2BB0((void *)self->f004, 7, name);
            if (k1.idx == -1) {
                fn_8_3B644(buf1, name, &out_3c2);
                fn_8_2C630(&q2, (u8 *)k1.owner + 8, buf1);
                k1.a = q2.a;
                k1.b = q2.b;
                fn_8_39BB0(buf1, -1, (void *)q2.a);
            }
            *(u32 *)((u8 *)fn_8_3AFC0((u8 *)&p->f18, &k1) + 0x10) = (u32)node;
        }
        p->f38 = (u32)v;
        fn_8_7634(&t2, p);
        pair_assign(&self->p16C, &t2);
        pair_release(&t2);
    }

    fn_8_2A9F4(&self->f160);
}
}
