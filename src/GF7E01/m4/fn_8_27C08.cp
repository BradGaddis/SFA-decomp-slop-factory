#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } T16;

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" void *fn_801EF850(void *a, u32 b, void *c, void *d, u32 e);
extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" void fn_8_28ACC(T16 *out, T16 *in, void *sp, u32 c, u32 b, u32 a);
extern "C" void *fn_8_3A2C0(void *a, void *b);
extern "C" void *fn_8_3B2C8(void *a, void *b, void *c, void *d);
extern "C" void fn_8_3C5B8(void *a, s32 b, void *c);
extern "C" void fn_8_42E60(void *a, void *b, void *c, void *d, void *e, u32 f, u32 g, void *h);
extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_4E02C(void);
extern "C" void *fn_8_4E0C8(u32 a, s32 b);
extern "C" void fn_8_7634(void *out, void *v);

extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;

extern u8 lbl_8_data_11E4[];
extern u8 lbl_8_data_128C[];
extern u8 lbl_8_data_1334[];
extern u8 lbl_8_data_13A4[];
extern u8 lbl_8_data_1778[];
extern u8 lbl_8_data_FF0[];
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];

static inline void lwfree_inline(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == 0) {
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
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    if (b->prev != 0) {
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
        if (lbl_8_bss_28[0] != 0) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)0;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

typedef struct Sp {
    void *obj;
    u32 *ctrl;
} Sp;

typedef struct CObj {
    void *vt;
    u32 f04;
    u32 f08;
    u32 f0C;
    u8 f10;
    u8 pad11[3];
    void *f14;
    void *f18;
    u8 f1C;
    u8 pad1D[3];
    u32 f20;
    u32 f24;
    u32 f28;
    u8 rest[0x10];
} CObj;

static inline void sp_release_pair(void **objp, u32 **ctrlp)
{
    if (*ctrlp != 0) {
        if (--**ctrlp == 0) {
            lwfree_inline(*ctrlp);
            if (*objp != 0) {
                void **vt = *(void ***)*objp;
                typedef void (*Dtor)(void *, int);
                ((Dtor)vt[2])(*objp, 1);
            }
        }
        *ctrlp = (u32 *)0;
        *objp = (void *)0;
    }
}

struct Frame {
    s8 sp8;        /* 0x08 */
    u8 pad09[3];
    u32 spC;       /* 0x0C */
    u32 sp10;      /* 0x10 */
    void *sp14;    /* 0x14 */
    s32 sp18;      /* 0x18 */
    void *sp1C;    /* 0x1C */
    void *sp20;    /* 0x20 */
    Sp sp24;       /* 0x24 */
    Sp sp2C;       /* 0x2C */
    Sp sp34;       /* 0x34 */
    Sp sp3C;       /* 0x3C */
    T16 sp44;      /* 0x44 */
    T16 sp54;      /* 0x54 */
    Sp sp64;       /* 0x64 */
};

extern "C" void fn_8_27C08(void *self, u32 a1, T16 *a2, s32 idx)
{
    struct Frame f;
    void *r30_obj;
    void *tmp;

    if (idx >= 0x4000) {
        idx -= 0x4000;
    }
    if (a1 == 0) {
        return;
    }

    {
        void *p = *(void **)((u8 *)*(void **)((u8 *)self + 0x148) + 8);
        void **vt = *(void ***)p;
        typedef s32 (*F0)(void *);
        f.sp20 = fn_8_4E0C8(a1, ((F0)vt[10])(p));
    }

    r30_obj = (void *)0;
    f.sp1C = *(void **)((u8 *)f.sp20 + 0x14);
    if (f.sp1C != 0) {
        tmp = fn_8_3A2C0((u8 *)self + 0x150, &f.sp1C);
        r30_obj = fn_801EF850(*(void **)((u8 *)tmp + 0x14), 0, lbl_8_data_13A4, lbl_8_data_FF0, 0);
        {
            u32 val;
            if ((u32)idx < *(u32 *)((u8 *)r30_obj + 0x24)) {
                val = (*(u32 **)((u8 *)r30_obj + 0x28))[idx];
            } else {
                val = 0;
            }
            if (val != 0) {
                fn_8_4E02C();
            }
        }
    }

    {
        void *obj = fn_8_4AB4(0x3C);
        if (obj != 0) {
            CObj *o = (CObj *)obj;
            void *sp20v = f.sp20;
            u8 b8 = f.sp8;
            o->vt = lbl_8_data_1334;
            o->f04 = 0;
            o->vt = lbl_8_data_128C;
            o->vt = lbl_8_data_11E4;
            o->f08 = 0;
            o->f0C = 0;
            o->f10 = b8;
            o->f14 = &o->f0C;
            o->vt = lbl_8_data_1778;
            o->f18 = sp20v;
            o->f1C = 1;
            o->f20 = 0;
            o->f24 = 0;
            o->f28 = 0;
            fn_8_42E60((u8 *)o + 0x2C, &f.spC, &f.sp10, lbl_8_data_1778, &o->f0C, (u32)b8, 0, sp20v);
        }
        fn_8_7634(&f.sp3C, obj);
    }

    *(void **)((u8 *)f.sp20 + 0x110) = f.sp3C.obj;

    f.sp34.obj = *(void **)((u8 *)self + 0x16C);
    f.sp34.ctrl = *(u32 **)((u8 *)self + 0x170);
    if (f.sp34.ctrl != 0) {
        *f.sp34.ctrl += 1;
    }

    {
        void **vt = *(void ***)f.sp3C.obj;
        typedef f32 (*F15)(void *, void *, Sp *);
        ((F15)vt[15])(f.sp3C.obj, (u8 *)self + 0x94, &f.sp34);
    }

    sp_release_pair(&f.sp34.obj, &f.sp34.ctrl);

    f.sp2C.obj = f.sp3C.obj;
    f.sp2C.ctrl = f.sp3C.ctrl;
    if (f.sp2C.ctrl != 0) {
        *f.sp2C.ctrl += 1;
    }

    {
        s32 va = a2->a, vb = a2->b, vc = a2->c, vd = a2->d;
        f.sp44.a = va; f.sp44.b = vb; f.sp44.c = vc; f.sp44.d = vd;
        fn_8_28ACC(&f.sp54, &f.sp44, &f.sp2C, vc, vb, va);
    }

    tmp = fn_8_3A2C0((u8 *)self + 0x150, (void **)((u8 *)&f + 0x18));
    *(u32 *)((u8 *)tmp + 4) = f.sp54.a;
    *(u32 *)((u8 *)tmp + 8) = f.sp54.b;
    *(u32 *)((u8 *)tmp + 0xC) = f.sp54.c;
    *(u32 *)((u8 *)tmp + 0x10) = f.sp54.d;
    if ((u8 *)tmp + 0x14 != (u8 *)&f.sp64) {
        if (*(u32 **)((u8 *)tmp + 0x18) != 0) {
            u32 *c = *(u32 **)((u8 *)tmp + 0x18);
            if (--*c == 0) {
                lwfree_inline(c);
                if (*(void **)((u8 *)tmp + 0x14) != 0) {
                    void **vt = *(void ***)*(void **)((u8 *)tmp + 0x14);
                    typedef void (*Dtor)(void *, int);
                    ((Dtor)vt[2])(*(void **)((u8 *)tmp + 0x14), 1);
                }
            }
            *(void **)((u8 *)tmp + 0x18) = (void *)0;
            *(void **)((u8 *)tmp + 0x14) = (void *)0;
        }
        *(void **)((u8 *)tmp + 0x14) = f.sp64.obj;
        *(u32 **)((u8 *)tmp + 0x18) = f.sp64.ctrl;
        if (*(u32 **)((u8 *)tmp + 0x18) != 0) {
            ++**(u32 **)((u8 *)tmp + 0x18);
        }
    }

    {
        if (f.sp64.ctrl != 0) {
            if (--*f.sp64.ctrl == 0) {
                lwfree_inline(f.sp64.ctrl);
                if (f.sp64.obj != 0) {
                    void **vt = *(void ***)f.sp64.obj;
                    typedef void (*Dtor)(void *, int);
                    ((Dtor)vt[2])(f.sp64.obj, 1);
                }
            }
            f.sp64.ctrl = (u32 *)0;
            f.sp64.obj = (void *)0;
        }
    }

    sp_release_pair(&f.sp2C.obj, &f.sp2C.ctrl);

    if (f.sp1C != 0) {
        f.sp24.obj = f.sp3C.obj;
        f.sp24.ctrl = f.sp3C.ctrl;
        if (f.sp24.ctrl != 0) {
            *f.sp24.ctrl += 1;
        }

        {
            void **vt = *(void ***)r30_obj;
            typedef f32 (*F13)(void *, T16 *, Sp *);
            ((F13)vt[15])(r30_obj, a2, &f.sp24);
        }

        sp_release_pair(&f.sp24.obj, &f.sp24.ctrl);

        f.sp14 = f.sp20;
        if ((u32)idx >= *(u32 *)((u8 *)r30_obj + 0x24)) {
            f.sp18 = 0;
            fn_8_3C5B8((u8 *)r30_obj + 0x20, idx + 1, &f.sp18);
        }
        {
            void **arr = *(void ***)((u8 *)r30_obj + 0x28);
            arr[idx] = f.sp14;
            {
                void *r = fn_8_3B2C8((u8 *)r30_obj + 0x2C, &f.sp14, arr, f.sp14);
                *(s32 *)((u8 *)r + 4) = idx;
            }
        }
    }

    sp_release_pair(&f.sp3C.obj, &f.sp3C.ctrl);
}