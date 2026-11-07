#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del5884 {
public:
    virtual ~Del5884();
};

typedef struct R5884 R5884;
struct R5884 { s32 cnt; };

typedef struct Sp5884 Sp5884;
struct Sp5884 { Del5884 *ptr; R5884 *ref; };

typedef struct M5884 M5884;
struct M5884 { u32 f0; void *f4; u32 f8; };

typedef struct L16 L16;
struct L16 { u32 f0; void *f4; u32 f8; u32 fC; };

typedef struct M8 M8;
struct M8 { u32 f0; void *f4; };

typedef struct B5884 B5884;
struct B5884 {
    u32 vt;
    u32 pad4;
    M5884 m8;
    u8 pad0[0xE0];
    Sp5884 mF4;
    Sp5884 mFC;
    Sp5884 m104;
    Sp5884 m10C;
    u8 pad1[0x20];
    L16 m134;
    M5884 m144;
    M8 m150;
    u8 pad2[8];
    M5884 m160;
    Sp5884 m16C;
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
extern u32 lbl_8_data_C00;
extern u32 lbl_8_data_D38;
extern void fn_801EF1DC(void *self, void *dtor, s32 a, s32 b);
extern void fn_8_8C24(void *out, void *self, void *v, void *w);
extern void fn_8_AB18(void *self, void *p);
extern void fn_8_A390(void *self, void *p);
extern void fn_8_6578(void *self, s16 flag);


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

static inline void fn_8_5884_spF4(B5884 *o)
{
    if (&o->mF4 != NULL) {
        if (o->mF4.ref != NULL) {
            if (--o->mF4.ref->cnt == 0) {
                lwfree(o->mF4.ref);
                delete o->mF4.ptr;
            }
            o->mF4.ref = (R5884 *)NULL;
            o->mF4.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_spFC(B5884 *o)
{
    if (&o->mFC != NULL) {
        if (o->mFC.ref != NULL) {
            if (--o->mFC.ref->cnt == 0) {
                lwfree(o->mFC.ref);
                delete o->mFC.ptr;
            }
            o->mFC.ref = (R5884 *)NULL;
            o->mFC.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp104(B5884 *o)
{
    if (&o->m104 != NULL) {
        if (o->m104.ref != NULL) {
            if (--o->m104.ref->cnt == 0) {
                lwfree(o->m104.ref);
                delete o->m104.ptr;
            }
            o->m104.ref = (R5884 *)NULL;
            o->m104.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp10C(B5884 *o)
{
    if (&o->m10C != NULL) {
        if (o->m10C.ref != NULL) {
            if (--o->m10C.ref->cnt == 0) {
                lwfree(o->m10C.ref);
                delete o->m10C.ptr;
            }
            o->m10C.ref = (R5884 *)NULL;
            o->m10C.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_sp16C(B5884 *o)
{
    if (&o->m16C != NULL) {
        if (o->m16C.ref != NULL) {
            if (--o->m16C.ref->cnt == 0) {
                lwfree(o->m16C.ref);
                delete o->m16C.ptr;
            }
            o->m16C.ref = (R5884 *)NULL;
            o->m16C.ptr = (Del5884 *)NULL;
        }
    }
}

static inline void fn_8_5884_m8(B5884 *o)
{
    if (&o->m8 != NULL) {
        if (&((B5884 *)o)->m8 != NULL) {
            if (o->m8.f4 != NULL) {
                fn_8_A390(&o->m8, o->m8.f4);
            }
        }
    }
}

static inline void fn_8_5884_m150(B5884 *o)
{
    if (&o->m150 != NULL) {
        if (&((B5884 *)o)->m150 != NULL) {
            if (o->m150.f4 != NULL) {
                fn_8_AB18(&o->m150, o->m150.f4);
            }
        }
    }
}

static inline void fn_8_5884_l134_body(void *o)
{
    if ((u8 *)o + 0x134 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m134.f4;
        v = ((B5884 *)o)->m134.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m134, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l134_mid(B5884 *o)
{
    if (&((B5884 *)o)->m134 != NULL) {
        fn_8_5884_l134_body((void *)o);
    }
}

static inline void fn_8_5884_l134(B5884 *o)
{
    if (&o->m134 != NULL) {
        fn_8_5884_l134_mid(o);
    }
}

static inline void fn_8_5884_l144_body(void *o)
{
    if ((u8 *)o + 0x144 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m144.f4;
        v = ((B5884 *)o)->m144.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m144, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l144_mid(B5884 *o)
{
    if (&((B5884 *)o)->m144 != NULL) {
        fn_8_5884_l144_body((void *)o);
    }
}

static inline void fn_8_5884_l144(B5884 *o)
{
    if (&o->m144 != NULL) {
        fn_8_5884_l144_mid(o);
    }
}

static inline void fn_8_5884_l160_body(void *o)
{
    if ((u8 *)o + 0x160 != NULL) {
        u32 out;
        u32 v;
        void *w;
        w = (void *)&((B5884 *)o)->m160.f4;
        v = ((B5884 *)o)->m160.f8;
        fn_8_8C24(&out, (void *)&((B5884 *)o)->m160, &v, (void **)&w);
    }
}

static inline void fn_8_5884_l160_mid(B5884 *o)
{
    if (&((B5884 *)o)->m160 != NULL) {
        fn_8_5884_l160_body((void *)o);
    }
}

static inline void fn_8_5884_l160(B5884 *o)
{
    if (&o->m160 != NULL) {
        fn_8_5884_l160_mid(o);
    }
}

void *fn_8_5884(B5884 *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_D38;
        fn_8_5884_sp16C(arg0);
        fn_8_5884_l160(arg0);
        fn_8_5884_m150(arg0);
        fn_8_5884_l144(arg0);
        fn_8_5884_l134(arg0);
        fn_801EF1DC((u8 *)arg0 + 0x114, (void *)fn_8_6578, 8, 4);
        fn_8_5884_sp10C(arg0);
        fn_8_5884_sp104(arg0);
        fn_8_5884_spFC(arg0);
        fn_8_5884_spF4(arg0);
        fn_8_5884_m8(arg0);
        if (arg0 != NULL) {
            *(u32 **)arg0 = &lbl_8_data_C00;
        }
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}

}
