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
extern "C" u8 lbl_8_data_1480[];
extern "C" u8 lbl_8_data_FF0[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);
extern "C" void fn_8_8C24(void *out, void *map, void *key, void *val);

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
    virtual s32 c11();
    virtual void c12();
    virtual void c13();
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

typedef struct L16 L16;
struct L16 { u32 f0; void *f4; u32 f8; u32 fC; };

typedef struct B B;
struct B {
    u8 pad0[0xFC];
    Sp mFC;
    Sp m104;
    Sp m10C;
    u8 pad1[0x20];
    L16 m134;
};

extern "C" s32 fn_8_10770(B *self, u8 arg1)
{
    u8 *p138 = (u8 *)&self->m134.f4;
    s32 r29 = (s32)p138;
    Sp S1;
    Sp S2;
    void *key;
    u32 out;
    s32 v18;
    void *v1C;
    u32 out2;
    s32 vC;
    u32 out3;
    s32 ret;

    if ((u32)self->m134.fC == self->m134.f8) {
        return -1;
    }

    fn_8_7634(&S1, 0);

    if (arg1 != 0) {
        S1 = *(Sp *)((u8 *)(*(void **)p138) + 8);
        key = *(void **)p138;
        fn_8_39790(&out, &self->m134, &key);
    } else {
        Cmd *n = (Cmd *)fn_8_4AB4(8);
        if (n != 0) {
            *(void **)n = (void *)lbl_8_data_1334;
            *(void **)n = (void *)lbl_8_data_128C;
            *(s32 *)((u8 *)n + 4) = 0;
            *(void **)n = (void *)lbl_8_data_1BD8;
        }
        fn_8_7634(&S2, n);
        S1 = S2;
        sp_release(&S2);
    }

    {
        Cmd *c = (Cmd *)self->m134.fC;
        u8 *h = (u8 *)fn_801EF850(*(void **)((u8 *)c + 8), 0, lbl_8_data_1480,
                                  lbl_8_data_FF0, 0);
        self->m134.fC = (u32)*(void **)(h + 8);

        {
            Cmd *a = *(Cmd **)((u8 *)c + 4);
            Cmd *b = *(Cmd **)((u8 *)a + 8);
            ret = b->c11();
            {
                Cmd *d = *(Cmd **)((u8 *)a + 4);
                self->mFC = *(Sp *)((u8 *)d + 8);
                {
                    Cmd *e = *(Cmd **)((u8 *)d + 4);
                    self->m10C = *(Sp *)((u8 *)e + 8);
                }
            }
        }

        v1C = (void *)c;
        v18 = r29;
        fn_8_8C24(&out2, &self->m134, &v1C, &v18);
        vC = r29;
        fn_8_4131C(&out3, &self->m134, &vC, &S1);
    }

    sp_release(&S1);
    return ret;
}
