#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 __attribute__((aligned(16))) idx;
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
extern "C" u8 lbl_8_data_1BD8[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void fn_8_39790(void *out, void *map, void *key);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);

static inline void lwfree(void * __restrict ptr) {
    void *self_ = ptr;
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (self_ == NULL) {
        return;
    }
    b = (Blk *)((u8 *)self_ - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, self_);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)self_ < lbl_8_bss_10[0] || (u32)self_ >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], self_, end);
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

struct Res { s32 f0; s32 f4; s32 f8; s32 fC; };

class Sp;
class Cmd;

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
    virtual Sp c12(Res *r);
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual Res c19(void *self);
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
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

#define VP(x) ((Sp *)&(x))

struct Obj8 {
    void *vt;
    u32 f4;
};

extern "C" void fn_8_23324(u8 *self)
{
    u8 *p138 = self + 0x138;

    Sp S1;
    Sp S2;
    Sp S3;
    Sp S10;
    Sp *pS1 = &S1;
    Sp *pS2 = &S2;

    void *key1;
    u32 out1;
    void *key2;
    u32 out2;
    void *key3;
    u32 out3;

    Sp *val;
    s8 need;
    Obj8 *o;

    sp_copy(pS1, (Sp *)(*(u8 **)(self + 0x138) + 8));

    key1 = *(void **)p138;
    fn_8_39790(&out1, self + 0x134, &key1);

    sp_copy(pS2, (Sp *)(*(u8 **)(self + 0x138) + 8));

    key2 = *(void **)p138;
    fn_8_39790(&out2, self + 0x134, &key2);

    {
        const Sp &t = pS2->obj->c12(&pS1->obj->c19(self));
        sp_copy(&S3, &t);
        sp_release(VP(t));
    }

    need = 0;
    if (S3.obj != 0) {
        val = &S3;
    } else {
        o = (Obj8 *)fn_8_4AB4(8);
        if (o != NULL) {
            o->vt = (void *)lbl_8_data_1334;
            o->vt = (void *)lbl_8_data_128C;
            o->f4 = 0;
            o->vt = (void *)lbl_8_data_1BD8;
        }
        fn_8_7634(&S10, o);
        val = &S10;
        need = 1;
    }

    key3 = p138;
    fn_8_4131C(&out3, self + 0x134, &key3, val);

    if (need != 0) {
        sp_release(&S10);
    }

    sp_release(&S3);
    sp_release(pS2);
    sp_release(pS1);
}
