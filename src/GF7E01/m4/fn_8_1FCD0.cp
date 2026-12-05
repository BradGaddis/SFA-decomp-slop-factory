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
extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_19C4[];
extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_39790(void *out, void *a, void *b);
extern "C" void fn_8_4131C(void *out, void *a, void *b, void *c);
extern "C" void fn_8_7634(void *out, u32 v);

class Cmd {
public:
    virtual ~Cmd();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual u32 d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual u32 d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36(void *a);
};

struct Obj {
    u32 *vt;
    u32 f4;
    u8 f8;
};

class RefPtr { public: Cmd *obj; u32 *ctrl; RefPtr() { } RefPtr(const RefPtr &o) { ctrl = o.ctrl; obj = o.obj; if (o.ctrl != 0) { *o.ctrl += 1; } } };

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

static inline void sp_release(RefPtr *p)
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

extern "C" void fn_8_1FCD0(u8 *self)
{
    u8 *p138 = self + 0x138;
    volatile RefPtr sp = *(RefPtr *)(*(u8 **)(self + 0x138) + 8);
    void *it = *(void **)p138;
    volatile RefPtr sp2;
    u32 out;
    void *it2;
    RefPtr t;
    u32 out2;
    void *it3;
    u32 out3;
    Obj *n;

    fn_8_39790(&out, self + 0x134, &it);
    {
        RefPtr *src = (RefPtr *)(*(u8 **)(p138) + 8);
        sp2.ctrl = src->ctrl;
        sp2.obj = src->obj;
        if (src->ctrl != 0) *src->ctrl += 1;
    }
    it2 = *(void **)p138;
    fn_8_39790(&out2, self + 0x134, &it2);
    n = (Obj *)fn_8_4AB4(0xc);
    if (n != 0) {
        Cmd *p2 = sp2.obj;
        bool same = (p2->d4() == sp.obj->d4());
        if (same) {
            p2->d36(sp.obj);
        }
        n->vt = lbl_8_data_1334;
        n->vt = lbl_8_data_128C;
        n->f4 = 0;
        n->vt = lbl_8_data_19C4;
        n->f8 = same;
    }
    fn_8_7634(&t, (u32)n);
    it3 = p138;
    fn_8_4131C(&out3, self + 0x134, &it3, &t);
    sp_release(&t);
    {
        Cmd *o;
        u32 *p = sp2.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = sp2.obj;
                delete o;
            }
            sp2.ctrl = 0;
            sp2.obj = 0;
        }
    }
    {
        Cmd *o;
        u32 *p = sp.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = sp.obj;
                delete o;
            }
            sp.ctrl = 0;
            sp.obj = 0;
        }
    }
}
