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
extern char lbl_8_rodata_9C4[];
extern char lbl_8_rodata_9C8[];
extern u32 lbl_8_data_128C[];
extern u32 lbl_8_data_1334[];
extern u32 lbl_8_data_1900[];

extern s32 fn_8_2BB0(void *self, s32 a, u32 name);
extern void fn_8_3B644(void *buf, u32 name, void *out);
extern void fn_8_420C0(void *q, void *map, void *buf);
extern void fn_8_39BB0(void *obj, s32 a, void *b);
extern void fn_8_4E864(void *m, f32 *out1, f32 *out2);
extern void *fn_8_4AB4(u32 size);
extern void *fn_8_7634(void *out, void *obj);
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

class Pair {
public:
    void *obj;
    u32 *ctrl;
    Pair() { }
    Pair(const Pair &o) { obj = o.obj; ctrl = o.ctrl; }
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
    virtual Pair c12(void *key);
    virtual void c13(void *key, Pair *val);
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
    f64 f8;        /* 0x08 */
};

struct Arg1 {
    u8 pad0[0x28];
    void *map;     /* 0x28 */
    void *obj2C;   /* 0x2C */
    u8 pad30[4];   /* 0x30 */
    void *obj34;   /* 0x34 */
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

extern "C" void fn_8_33490(void *arg0, Arg1 *a)
{
    Key k1;
    Key k2;
    u32 buf1[3];
    u32 buf2[3];
    Pair sp40;
    Pair sp38;
    Q q1;
    volatile Q d1;
    Q q2;
    volatile Q d2;
    f32 f14;
    f32 f10;
    u32 out1;
    u32 out2;
    void *mat;
    void *p;
    u8 *m;
    u8 *x;

    mat = ((Cmd *)a->obj2C)->c08();

    k1.owner = a->map;
    k1.a = 0;
    k1.b = 0;
    k1.idx = fn_8_2BB0((void *)*(u32 *)((u8 *)k1.owner + 4), 7, (u32)lbl_8_rodata_9C4);
    if (k1.idx == -1) {
        fn_8_3B644(buf1, (u32)lbl_8_rodata_9C4, &out1);
        m = (u8 *)k1.owner + 8;
        fn_8_420C0(&q1, m, buf1);
        x = (u8 *)q1.p + 0xC;
        d1.p = q1.p;
        d1.b = q1.b;
        k1.a = (u32)m;
        k1.b = (u32)x;
        fn_8_39BB0(buf1, -1, q1.p);
    }

    k2.owner = a->map;
    k2.a = 0;
    k2.b = 0;
    k2.idx = fn_8_2BB0((void *)*(u32 *)((u8 *)k2.owner + 4), 7, (u32)lbl_8_rodata_9C8);
    if (k2.idx == -1) {
        fn_8_3B644(buf2, (u32)lbl_8_rodata_9C8, &out2);
        m = (u8 *)k2.owner + 8;
        fn_8_420C0(&q2, m, buf2);
        x = (u8 *)q2.p + 0xC;
        d2.p = q2.p;
        d2.b = q2.b;
        k2.a = (u32)m;
        k2.b = (u32)x;
        fn_8_39BB0(buf2, -1, q2.p);
    }

    p = *(void **)a->obj34;
    {
        const Pair &t50 = ((Cmd *)p)->c12(&k1);
        f14 = (f32)((Cmd *)t50.obj)->c23();
        pair_release((Pair *)&t50);
    }

    p = *(void **)a->obj34;
    {
        const Pair &t48 = ((Cmd *)p)->c12(&k2);
        f10 = (f32)((Cmd *)t48.obj)->c23();
        pair_release((Pair *)&t48);
    }

    fn_8_4E864(mat, &f14, &f10);

    p = fn_8_4AB4(0x10);
    if (p != NULL) {
        ((Res *)p)->vt = (void *)lbl_8_data_1334;
        ((Res *)p)->vt = (void *)lbl_8_data_128C;
        ((Res *)p)->f4 = 0;
        ((Res *)p)->vt = (void *)lbl_8_data_1900;
        ((Res *)p)->f8 = (f64)f14;
    }
    fn_8_7634(&sp40, p);
    p = *(void **)a->obj34;
    ((Cmd *)p)->c13(&k1, &sp40);
    pair_release(&sp40);

    p = fn_8_4AB4(0x10);
    if (p != NULL) {
        ((Res *)p)->vt = (void *)lbl_8_data_1334;
        ((Res *)p)->vt = (void *)lbl_8_data_128C;
        ((Res *)p)->f4 = 0;
        ((Res *)p)->vt = (void *)lbl_8_data_1900;
        ((Res *)p)->f8 = (f64)f10;
    }
    fn_8_7634(&sp38, p);
    p = *(void **)a->obj34;
    ((Cmd *)p)->c13(&k2, &sp38);
    pair_release(&sp38);

    fn_8_7634(arg0, NULL);
}
