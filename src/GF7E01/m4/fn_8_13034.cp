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
extern "C" u8 lbl_8_data_11E4[];
extern "C" u8 lbl_8_data_1B14[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);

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
    virtual void c13(void *a, Sp *b, s32 c);
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20(s32 a, void *b);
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

struct Obj18 {
    void *vt;
    u32 f4;
    u32 f8;
    u32 fC;
    u8 f10;
    void *f14;
};

struct ObjC {
    void *vt;
    u32 f4;
    void *f8;
};

struct Arg2 {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[8];
    s32 *f28;
};

struct Args4 {
    u8 *self;
    s32 v;
    s32 z0;
    s32 z1;
};

extern "C" s32 fn_8_13034(u8 *self, Sp *arg1, Arg2 *arg2, s32 arg3, u8 arg4)
{
    Args4 args;
    Sp A;
    Sp S1;
    Sp *pS1 = &S1;
    Sp B;
    Sp D;
    Sp C;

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

    volatile u8 tmpb;
    s32 ret;
    int n;
    int i;

    fn_8_7634(&A, NULL);

    ret = (arg2 != NULL) ? arg2->f1C : arg3;

    if (arg2 != NULL) {
        Obj18 *o = (Obj18 *)fn_8_4AB4(0x18);
        if (o != NULL) {
            o->vt = (void *)lbl_8_data_1334;
            o->vt = (void *)lbl_8_data_128C;
            o->f4 = 0;
            o->vt = (void *)lbl_8_data_11E4;
            o->f8 = 0;
            o->fC = 0;
            o->f10 = tmpb;
            o->f14 = (u8 *)o + 0xC;
        }
        fn_8_7634(&B, o);
        A = B;
        sp_release(&B);
    }

    u8 *p138 = self + 0x138;

    sp_copy(pS1, (Sp *)(*(u8 **)(self + 0x138) + 8));

    key1 = *(void **)p138;
    fn_8_39790(&out1, self + 0x134, &key1);

    n = pS1->obj->c22();
    for (i = 0; i < n; i++) {
        if (arg2 != NULL) {
            sp_copy(&D, (Sp *)(*(u8 **)(self + 0x138) + 8));
            args.self = self;
            args.v = arg2->f28[i];
            args.z0 = 0;
            args.z1 = 0;
            A.obj->c13(&args, &D, args.v);
            sp_release(&D);
        }
        key2 = *(void **)(self + 0x138);
        fn_8_39790(&out2, self + 0x134, &key2);
    }

    if (arg2 != NULL) {
        if (arg4 != 0) {
            key3 = p138;
            fn_8_4131C(&out3, self + 0x134, &key3, arg1);
        }

        ObjC *c = (ObjC *)fn_8_4AB4(0xC);
        if (c != NULL) {
            c->vt = (void *)lbl_8_data_1334;
            c->vt = (void *)lbl_8_data_128C;
            c->f4 = 0;
            c->vt = (void *)lbl_8_data_1B14;
            c->f8 = *(void **)(self + 0x140);
        }
        fn_8_7634(&C, c);

        key4 = p138;
        fn_8_4131C(&out4, self + 0x134, &key4, &C);
        sp_release(&C);

        *(u32 *)(self + 0x140) = (u32)p138;
        void *p = *(void **)(self + 0x140);
        *(u32 *)(self + 0x140) = *(u32 *)p;
        ((Cmd *)self)->c20(arg3, p);

        key5 = p138;
        fn_8_4131C(&out5, self + 0x134, &key5, (void *)(self + 0xFC));
        *(Sp *)(self + 0xFC) = A;

        key6 = p138;
        fn_8_4131C(&out6, self + 0x134, &key6, (void *)(self + 0x10C));
        *(Sp *)(self + 0x10C) = *arg1;
    }

    sp_release(pS1);
    sp_release(&A);
    return ret;
}
