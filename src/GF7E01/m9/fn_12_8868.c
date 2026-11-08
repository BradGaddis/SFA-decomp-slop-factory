#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0x10];
    void *unk10;
    u8 pad1[0x2C];
    u8 unk40[0xCF];
    Vec v110;
    f32 f11C;
    u8 pad3[0x40];
    u8 u160;
} Obj;

typedef struct {
    u8 pad0[0x100];
    u16 f100;
    u8 pad1[0xC2];
    s16 s1C4;
    u8 u1C6;
    u8 u1C7;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
} Ctx;

typedef struct {
    s16 s0;
    s16 s2;
    u8 pad4[0x24];
} Rec;

extern u8 lbl_802A3050[];
extern const f64 lbl_12_rodata_400;
extern const f32 lbl_12_rodata_45C;
extern const f32 lbl_12_rodata_460;
extern const f32 lbl_12_rodata_3C4;
extern const f32 lbl_12_rodata_3B8;

extern void fn_8001DA20(s32, void *);
extern f32 fn_8015ECBC(Vec *, Vec *);
extern f32 fn_80124110(void *, void *, void *);
extern void *fn_8011497C(void);
extern void fn_80030E34(Vec *, void *, void *, void *, f32);
extern f32 fn_800284DC(void *, void *, void *, s32);
extern void fn_800CF3D0(void *, s32, void *, f32, void *, s32);
extern void fn_80115770(Vec *, Vec *, f32);

s32 fn_12_8868(Obj *self, Vec *out, void *arg2, f32 a, f32 b) {
    u8 sp20[0x10] __attribute__((aligned(16)));
    f32 sp10[3] __attribute__((aligned(16)));
    Ctx *ctx = self->unk10;

    if ((ctx->f100 & 0x100) == 0 && (ctx->f100 & 1) == 0) {
        return 0;
    }
    fn_8001DA20(0, sp20);
    if (!(fn_8015ECBC(&self->v110, out) > ctx->f1CC)) {
        goto fail;
    }
    if (!((f32)(s32)((Rec *)lbl_802A3050)[ctx->s1C4].s2 >= a)) {
        goto fail;
    }
    if (!(a > ctx->f1D0)) {
        goto fail;
    }
    fn_80124110(sp10, arg2, self);
    if ((ctx->f100 & 2) != 0) {
        void *p = fn_8011497C();

        if (p != NULL) {
            fn_80030E34(out, sp10, p, sp20,
                        (f32)(s32)((Rec *)lbl_802A3050)[ctx->s1C4].s0 /
                            lbl_12_rodata_45C);
        } else {
            out->x = self->v110.x;
            out->y = self->v110.y;
            out->z = self->v110.z;
        }
    } else {
        out->x = self->v110.x;
        out->y = self->v110.y;
        out->z = self->v110.z;
    }
    if ((s8)ctx->u1C6 > 1) {
        fn_80115770(out, out, lbl_12_rodata_460 * (f32)(s32)(s8)ctx->u1C6);
    }
    self->f11C = fn_800284DC(self, sp10, out, (s32)ctx->s1C4);
    fn_800CF3D0(self, (s32)ctx->s1C4, self->unk40, lbl_12_rodata_3C4, arg2, 1);
    if ((s8)ctx->u1C6 > 1) {
        ctx->u1C7 = ctx->u1C7 - 1;
        if ((s8)ctx->u1C7 > 0) {
            ctx->f1C8 = b;
            self->f11C = lbl_12_rodata_3B8;
        } else {
            ctx->u1C7 = ctx->u1C6;
            self->u160 = self->u160 + 1;
        }
    }
    return 1;
fail:
    return 0;
}
