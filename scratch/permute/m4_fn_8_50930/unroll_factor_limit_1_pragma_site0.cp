#pragma ppc_unroll_factor_limit 1
#include "types.h"








#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

struct Self;

typedef struct Self {
    u8 pad0[0x20];
    u8 **f20;
    u8 pad24[4];
    u8 *f28;
    u8 pad2C[0x6F];
    u8 f9B;
    u8 pad9C[4];
    s32 fA0;
    u8 padA4[0x14];
    u8 *fB8;
    u8 padBC[0x38];
    s32 fF4;
    s32 fF8;
    u8 padFC[0x14];
    u8 *f110;
} Self;

typedef void (Self::*PMF)();

struct Block { PMF p[6]; };

extern "C" u8 lbl_8_data_2978[];
extern "C" PMF lbl_8021C890[];
extern "C" s8 lbl_8_bss_4C0[];
extern "C" s32 fn_801EF7D0(s32);

extern "C" void fn_8_50930(u8 *arg0, Self *self) {
    u32 *ent;
    s16 n;
    s32 i;
    PMF *pmf;
    u8 *o;
    Block *d;
    Block *s;
        s = (Block *) lbl_8_data_2978;

    if (self->fA0 != -1 && self->f9B != 0) {
        self->fF4 = *(s32 *) (arg0 + 0xF4);
        self->fF8 = *(s32 *) (arg0 + 0xF8);
        ent = (u32 *) (self->f28 + self->fA0 * 8);
        n = (s32) ent[1];
        self->fB8 = (u8 *) (*(u32 *) self->f20 + ent[0]);
        d = (Block *) (lbl_8_data_2978 + 0x48);
        for (i = 0; i < n; i++) {
            if (lbl_8_bss_4C0[0] == 0) {
                d->p[0] = s->p[0];
                d->p[1] = s->p[1];
                d->p[2] = s->p[2];
                d->p[3] = s->p[3];
                d->p[4] = s->p[4];
                d->p[5] = s->p[5];
                d[1].p[0] = lbl_8021C890[0];
                d[1].p[1] = lbl_8021C890[0];
                d[1].p[2] = lbl_8021C890[0];
                d[1].p[3] = lbl_8021C890[0];
                lbl_8_bss_4C0[0] = 1;
            }
            pmf = &d->p[*(u32 *) self->fB8];
            if (fn_801EF7D0((s32) pmf) != 0) {
                (self->*(*pmf))();
            }
        }
        o = self->f110;
        if (o != 0) {
            (*(void (**)(u8 *)) (*(u8 **) o + 0x10))(o);
        }
    }
}
