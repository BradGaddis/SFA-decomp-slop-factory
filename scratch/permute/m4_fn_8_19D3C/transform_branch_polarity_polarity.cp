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

extern "C" u8 lbl_8_data_A40[];
extern "C" u8 lbl_8_data_1334[];
extern "C" u8 lbl_8_data_128C[];
extern "C" u8 lbl_8_data_11E4[];

extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_7634(void *out, void *v);
extern "C" void fn_8_39790(void *out, void *a, void *b);
extern "C" void *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);

struct Pmf12 { u32 w[3]; };
extern "C" void fn_8_1B948(void *self, Pmf12 pmf);
extern "C" void fn_8_1B42C(void *self, Pmf12 pmf);
extern "C" void fn_8_1AEA0(void *self, Pmf12 pmf);

struct Res { s32 f0; s32 f4; s32 f8; s32 fC; };

class Cmd;
class Sp;

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (!(ptr == NULL)) {
        return arg1;
    }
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
        virtual void c11();
        virtual Sp c12(void *a);
        virtual void c13(void *a, Sp *b);
        virtual void c14();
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
        Sp(const Sp &o) { ctrl = o.ctrl; obj = o.obj; if (o.ctrl != 0) { *o.ctrl += 1; } }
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
        extern "C" void fn_8_14BD0(Sp *out, void *self, Res *res);
        extern "C" s32 fn_8_13034(void *self, Sp *t, void *h, s32 arg1, s32 flag);
        struct Key { s32 a; s32 pad0; s32 b; s32 pad1; };
        class Self {
        public:
        virtual void s00();
        virtual void s01();
        virtual void s02();
        virtual void s03();
        virtual void s04();
        virtual void s05();
        virtual void s06();
        virtual void s07();
        virtual void s08();
        virtual void s09();
        virtual void s10();
        virtual void s11();
        virtual void s12();
        virtual void s13();
        virtual void s14();
        virtual void s15();
        virtual void s16();
        virtual void s17();
        virtual void s18();
        virtual void s19();
        virtual void s20();
        virtual void s21();
        virtual void s22();
        virtual void s23();
        virtual void s24();
        virtual void s25();
        virtual void s26();
        virtual void s27();
        virtual void s28();
        virtual void s29();
        virtual void s30();
        virtual void s31();
        virtual void s32();
        virtual void s33();
        virtual void s34();
        virtual void s35();
        virtual void s36();
        virtual void s37();
        virtual void s38();
        virtual void s39();
        virtual void s40();
        virtual void s41();
        virtual void s42();
        virtual void s43();
        virtual void s44();
        virtual void s45();
        virtual void s46();
        virtual void s47();
        virtual void s48();
        virtual void s49();
        virtual void s50();
        virtual void s51();
        virtual void s52();
        virtual void s53();
        virtual void s54();
        virtual void s55();
        virtual void s56();
        virtual void s57();
        virtual void s58();
        virtual void s59();
        virtual void s60();
        virtual void s61();
        virtual void s62();
        virtual void s63();
        virtual void s64();
        virtual void s65();
        virtual void s66();
        u8 pad0[0xA4];
        Key keys[5];
        };
        struct Src { u32 pad0; u32 pad4; Sp sp; };
        template <int I>
        static inline bool keymatch(s32 A, Self *self, Res *r)
        {
        if (A != -1 && self->keys[I].a != -1) {
        return A == self->keys[I].a;
        }
        if (A != -1 && self->keys[I].a == -1) {
        return false;
        }
        if (A == -1 && self->keys[I].a != -1) {
        return false;
        }
        return r->fC == self->keys[I].b;
        }
        struct Obj18 {
        void *vt;
        u32 f4;
        u32 f8;
        u32 fC;
        u8 f10;
        void *f14;
        };
        extern "C" s32 fn_8_19D3C(Self *self, s32 arg1, Sp *arg2)
        {
        u8 *s = (u8 *)self;
        u8 *d = lbl_8_data_A40;
        volatile u8 tmpb;
        Res res;
        s32 A;
        res = arg2->obj->c19(self);
        A = res.f4;
        if (keymatch<0>(A, self, &res)) {
        self->s65();
        self->s16();
        } else if (keymatch<1>(A, self, &res)) {
        fn_8_1B948(self, *(Pmf12 *)(d + 0xa50));
        self->s16();
        } else if (keymatch<2>(A, self, &res)) {
        fn_8_1B42C(self, *(Pmf12 *)(d + 0xa5c));
        self->s16();
        } else if (keymatch<3>(A, self, &res)) {
        self->s66();
        self->s16();
        } else if (keymatch<4>(A, self, &res)) {
        fn_8_1AEA0(self, *(Pmf12 *)(d + 0xa68));
        self->s16();
        } else {
        Sp q;
        Sp *qp = &q;
        Sp tif;
        Sp telse;
        Sp tmp;
        Cmd *h;
        fn_8_14BD0(&tmp, self, &res);
        qp->ctrl = tmp.ctrl;
        qp->obj = tmp.obj;
        if (qp->ctrl != 0) {
        *qp->ctrl += 1;
        }
        sp_release(&tmp);
        h = (Cmd *)fn_801EF850(qp->obj, 0, d + 0xa24, d + 0x5b0, 0);
        if (h != 0) {
        Obj18 *n = (Obj18 *)fn_8_4AB4(0x18);
        if (n != 0) {
        *(void **)n = (void *)lbl_8_data_1334;
        *(void **)n = (void *)lbl_8_data_128C;
        *(s32 *)((u8 *)n + 4) = 0;
        *(void **)n = (void *)lbl_8_data_11E4;
        *(s32 *)((u8 *)n + 8) = 0;
        *(s32 *)((u8 *)n + 12) = 0;
        *(u8 *)((u8 *)n + 16) = tmpb;
        *(void **)((u8 *)n + 20) = (u8 *)n + 12;
        }
        fn_8_7634(&tif, n);
        const Sp &r24 = h->c12(s + 0x74);
        tif.obj->c13(s + 0x94, (Sp *)&r24);
        sp_release((Sp *)&r24);
        {
        Sp t2;
        t2.ctrl = tif.ctrl;
        t2.obj = tif.obj;
        if (t2.ctrl != 0) {
        *t2.ctrl += 1;
        }
        arg1 = fn_8_13034(self, &t2, h, arg1, 1);
        sp_release(&t2);
        }
        sp_release(&tif);
        } else {
        Sp *pt = &telse;
        u32 q2;
        u32 out;
        int n;
        int i;
        pt->ctrl = (*(Src **)(s + 0x138))->sp.ctrl;
        pt->obj = (*(Src **)(s + 0x138))->sp.obj;
        if (pt->ctrl != 0) {
        *pt->ctrl += 1;
        }
        q2 = (u32)*(void **)(s + 0x138);
        fn_8_39790(&out, s + 0x134, &q2);
        n = ((Cmd *)telse.obj)->c22();
        for (i = 0; i < n; i++) {
        u32 q3 = (u32)*(void **)(s + 0x138);
        u32 out2;
        fn_8_39790(&out2, s + 0x134, &q3);
        }
        self->s16();
        self->s16();
        sp_release(&telse);
        }
        sp_release(qp);
}
