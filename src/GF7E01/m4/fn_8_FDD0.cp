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

extern "C" u8 lbl_8_data_11E4[];
extern "C" u8 lbl_8_data_128C[];
extern "C" u8 lbl_8_data_1334[];
extern "C" u8 lbl_8_data_1CA4[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_40460(void *v, s32 n);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);
extern "C" void fn_8_10734(void *self, void *arg1);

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
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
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

struct Obj28 { void *vt; u32 f4; u8 f8; u8 pad9[3]; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; u32 f20; };

extern "C" void fn_8_FDD0(u8 *self)
{
    u8 *p138 = self + 0x138;
    Sp S1;
    Sp SA;
    Sp SB;
    Sp SN;
    Sp *p1 = &S1;
    Sp *pa = &SA;
    void *k1;
    u32 o1;
    void *k2;
    u32 o2;
    void *k3;
    u32 o3;
    volatile u8 tmpb;
    u8 *n2;
    Obj28 *pn2;
    int n;
    int i;

    sp_copy(p1, (Sp *)(*(u8 **)(self + 0x138) + 8));
    k1 = *(void **)p138;
    fn_8_39790(&o1, self + 0x134, &k1);

    n = S1.obj->c22();
    n2 = (u8 *)fn_8_4AB4(0x24);
    if (n2 != 0) {
        Obj28 *p18;
        pn2 = (Obj28 *)n2;
        *(void **)pn2 = (void *)lbl_8_data_1334;
        *(void **)pn2 = (void *)lbl_8_data_128C;
        *(s32 *)((u8 *)pn2 + 4) = 0;
        *(void **)pn2 = (void *)lbl_8_data_11E4;
        *(s32 *)((u8 *)pn2 + 8) = 0;
        *(s32 *)((u8 *)pn2 + 12) = 0;
        *(u8 *)((u8 *)pn2 + 16) = tmpb;
        *(void **)((u8 *)pn2 + 20) = (u8 *)pn2 + 12;
        *(void **)pn2 = (void *)lbl_8_data_1CA4;
        *(s32 *)((u8 *)pn2 + 0x18) = 0;
        *(s32 *)((u8 *)pn2 + 0x1C) = 0;
        *(s32 *)((u8 *)pn2 + 0x20) = 0;
        p18 = pn2;
        fn_8_40460((u8 *)p18 + 0x18, n);
    }

    for (i = 0; i < n; i++) {
        sp_copy(pa, (Sp *)(*(u8 **)(self + 0x138) + 8));
        k2 = *(void **)(self + 0x138);
        fn_8_39790(&o2, self + 0x134, &k2);
        sp_copy(&SB, pa);
        fn_8_10734(pn2, &SB);
        sp_release(&SB);
        sp_release(pa);
    }

    fn_8_7634(&SN, pn2);
    k3 = p138;
    fn_8_4131C(&o3, self + 0x134, &k3, &SN);
    sp_release(&SN);
    sp_release(p1);
}