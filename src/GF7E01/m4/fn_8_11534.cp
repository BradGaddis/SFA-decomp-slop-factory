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

extern "C" u8 lbl_8_data_128C[];
extern "C" u8 lbl_8_data_1334[];
extern "C" u8 lbl_8_data_1BD8[];
extern "C" u8 lbl_8_data_1464[];
extern "C" u8 lbl_8_data_FF0[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_40460(void *v, s32 n);
extern "C" void fn_8_3F7E0(void *v, void *p, s32 a, void *b, void *c);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);
extern "C" void fn_8_40CCC(void *v, s32 a);
extern "C" s32 fn_8_13034(void *self, void *t, void *h, s32 a, s32 b);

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

class Sp;

struct Res { s32 f0; s32 f4; s32 f8; s32 fC; };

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
    virtual Sp c12(Res *a);
    virtual void c13();
    virtual Sp c14(Res *r, void *v);
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual Res c19(void *a);
    virtual void c20();
    virtual void c21();
    virtual int c22();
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
    d->obj = s->obj;
    d->ctrl = s->ctrl;
    if (d->ctrl != 0) {
        *d->ctrl += 1;
    }
}

struct Vec {
    u32 f0;
    u32 count;
    void *ptr;
};

#define VP(x) ((Sp *)&(x))

extern "C" s32 fn_8_11534(u8 *self, s32 arg1)
{
    u8 *p138 = self + 0x138;
    s32 r29 = arg1;

    Sp S1;
    Sp S2;
    Sp S3;
    Sp S4;
    Sp S5;
    Sp S6;
    Sp S8;
    Sp S10;

    void *key1;
    u32 out1;
    void *key2;
    u32 out2;
    void *key3;
    u32 out3;
    void *key4;
    u32 out4;
    void *key5;
    u32 out5;
    void *key6;
    u32 out6;

    Vec V;
    Cmd *h;
    int n;
    int i;

    sp_copy(VP(S1), (Sp *)(*(u8 **)p138 + 8));

    key1 = *(void **)p138;
    fn_8_39790(&out1, self + 0x134, &key1);

    sp_copy(VP(S2), (Sp *)(*(u8 **)p138 + 8));

    key2 = *(void **)p138;
    fn_8_39790(&out2, self + 0x134, &key2);

    Cmd *s2 = S2.obj;
    const Res &res = S1.obj->c19(self);

    {
        const Sp &t = s2->c12((Res *)&res);
        sp_copy(VP(S3), VP(t));
        sp_release(VP(t));
    }

    h = (Cmd *)fn_801EF850(S3.obj, 0, lbl_8_data_1464, lbl_8_data_FF0, 0);
    if (h != 0) {
        sp_copy(VP(S8), VP(S2));
        r29 = fn_8_13034(self, (void *)VP(S8), h, r29, 0);
        sp_release(VP(S8));
    } else {
        sp_copy(VP(S4), (Sp *)(*(u8 **)p138 + 8));

        key3 = *(void **)p138;
        fn_8_39790(&out3, self + 0x134, &key3);

        n = S4.obj->c22();
        V.f0 = 0;
        V.count = 0;
        V.ptr = 0;
        fn_8_40460(&V, n);
        for (i = 0; i < n; i++) {
            fn_8_3F7E0(&V, (u8 *)V.ptr + V.count * 8, 1, *(u8 **)(self + 0x138) + 8, V.ptr);
            key4 = *(void **)(self + 0x138);
            fn_8_39790(&out4, self + 0x134, &key4);
        }

        sp_copy(VP(S5), (Sp *)(self + 0x10C));
        *(Sp *)(self + 0x10C) = S2;

        Cmd *s2b = S2.obj;
        const Res &res2 = S1.obj->c19(self);

        {
            const Sp &t = s2b->c14((Res *)&res2, &V);
            sp_copy(VP(S6), VP(t));
            sp_release(VP(t));
        }

        if (S6.obj != 0) {
            key5 = p138;
            fn_8_4131C(&out5, self + 0x134, &key5, (void *)VP(S6));
        } else {
            Cmd *n2 = (Cmd *)fn_8_4AB4(8);
            if (n2 != 0) {
                *(void **)n2 = (void *)lbl_8_data_1334;
                *(void **)n2 = (void *)lbl_8_data_128C;
                *(s32 *)((u8 *)n2 + 4) = 0;
                *(void **)n2 = (void *)lbl_8_data_1BD8;
            }
            fn_8_7634((void *)VP(S10), n2);

            key6 = p138;
            fn_8_4131C(&out6, self + 0x134, &key6, (void *)VP(S10));
            sp_release(VP(S10));
        }

        *(Sp *)(self + 0x10C) = S5;
        sp_release(VP(S6));
        sp_release(VP(S5));
        fn_8_40CCC(&V, 0);
        sp_release(VP(S4));
    }

    sp_release(VP(S3));
    sp_release(VP(S2));
    sp_release(VP(S1));
    return r29;
}
