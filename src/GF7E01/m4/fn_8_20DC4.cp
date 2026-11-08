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
extern "C" u8 lbl_8_data_1D68[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);
extern "C" void fn_8_3B768(void *a, void *b, s32 c, void *d, s32 e);
extern "C" void fn_8_39BB0(void *a, s32 b);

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
class Handle;

class Cmd {
public:
    virtual ~Cmd();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual int c05();
    virtual void c06();
    virtual void *c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20(Handle *out);
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26(Cmd *a);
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

struct Obj28 {
    void *vt;
    u32 f4;
    u8 f8;
    u8 pad9[3];
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
};

class Handle {
public:
    u32 a;
    u32 b;
};

extern "C" void fn_8_20DC4(u8 *self)
{
    u8 *p138 = self + 0x138;
    Handle h50;
    Sp A;
    Sp B;
    Sp C;
    Sp D;
    Sp *pB = &B;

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

    s8 flag;

    sp_copy(&A, (Sp *)(*(u8 **)(self + 0x138) + 8));

    key1 = *(void **)p138;
    fn_8_39790(&out1, self + 0x134, &key1);

    sp_copy(pB, (Sp *)(*(u8 **)p138 + 8));

    key2 = *(void **)p138;
    fn_8_39790(&out2, self + 0x134, &key2);

    if (pB->obj->c05() != 7 && A.obj->c05() == 7) {
        flag = 0;
        Obj28 *n = (Obj28 *)fn_8_4AB4(0x28);
        if (n != NULL) {
            ((void (*)(Handle *, Cmd *))((void **)*(void **)pB->obj)[0x58 / 4])(&h50, pB->obj);
            n->vt = (void *)lbl_8_data_1334;
            n->vt = (void *)lbl_8_data_128C;
            n->f4 = 0;
            flag = 1;
            n->vt = (void *)lbl_8_data_1D68;
            n->f8 = 1;
            n->fC = 0;
            n->f10 = -1;
            n->f14 = 0;
            n->f18 = 0;
            fn_8_3B768((u8 *)n + 0x1C, &h50, 1, (void *)lbl_8_data_1D68, 0);
        }
        fn_8_7634(&C, n);
        if (flag != 0) {
            fn_8_39BB0(&h50, -1);
        }
        C.obj->c26(A.obj);

        key3 = p138;
        fn_8_4131C(&out3, self + 0x134, &key3, &C);
        sp_release(&C);
    } else if (pB->obj->c05() == 3) {
        key4 = p138;
        fn_8_4131C(&out4, self + 0x134, &key4, &A);
    } else {
        fn_8_7634(&D, pB->obj->c07());
        D.obj->c26(A.obj);

        key5 = p138;
        fn_8_4131C(&out5, self + 0x134, &key5, &D);
        sp_release(&D);
    }

    sp_release(pB);
    sp_release(&A);
}
