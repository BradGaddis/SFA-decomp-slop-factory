#include "types.h"

typedef struct {
    u8 pad0[0xde];
    s16 fde;
    u8 pad1[0x100 - 0xe0];
    f32 f100;
    u8 f104;
    u8 f105;
    u8 f106;
    u8 f107;
    u8 f108;
    u8 f109;
    u8 f10a;
    u8 pad2[0x10c - 0x10b];
    f32 f10c;
} Obj;

typedef struct {
    u8 pad0[0x126];
    u8 f126;
    u8 pad1[0x12f - 0x127];
    u8 f12f;
    u8 pad2[0x131 - 0x130];
    u8 f131;
    u8 pad3[0x13c - 0x132];
    s32 f13c;
    u8 pad4[0x148 - 0x140];
    u8 f148;
} Obj2;

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;
extern u8 lbl_15_data_40[];
extern u8 lbl_802B2900;

extern void fn_8001FDE0(Obj *);
extern void fn_8003CE84(void *, Obj *);
extern void fn_8003CFD0(void *, Obj *);

void fn_15_4A50(Obj *self) {
    Obj2 *ctx;
    s16 v;

    ctx = (Obj2 *) M2C_FIELD(M2C_FIELD(self, u32 *, 0x10), u32 *, 0x10);
    fn_8001FDE0(self);
    v = self->fde;
    if (v <= 0) {
        if (self->f105 == 0) {
            self->f109 = 1;
            if (lbl_15_data_40[lbl_80385C90] & (1 << ctx->f131)) {
                self->f10a = 1;
            }
            ctx->f131 = ctx->f131 + 1;
            ctx->f12f |= (1 << self->f104);
            ctx->f148 = 1;
            self->f105 = self->f105 + 1;
        }
        self->f100 = self->f100 - 0.05f * lbl_80385B00;
        self->f100 = (0.0f > self->f100) ? 0.0f : self->f100;
        if (self->f100 <= 0.0f) {
            fn_8003CE84(&lbl_802B2900, self);
            fn_8003CFD0(&lbl_802B2900, self);
        }
    } else {
        ctx->f13c += v;
        switch (self->f106) {
        case 0:
            if (M2C_FIELD(ctx, u8 *, 0x126) & (1 << self->f104)) {
                self->f108 = 1;
                self->f10c = 1.0f;
                self->f106 = self->f106 + 1;
            }
            break;
        case 1:
            self->f10c = self->f10c - lbl_80385B08;
            if (self->f10c < 0.0f) {
                self->f107 = 1;
                self->f108 = 2;
                M2C_FIELD(ctx, u8 *, 0x126) &= ~(1 << self->f104);
                self->f106 = 0;
            }
            break;
        }
    }
}
