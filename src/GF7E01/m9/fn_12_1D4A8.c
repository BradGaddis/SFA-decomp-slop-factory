#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    u8 pad8;
    s8 c;
    s16 h;
    u32 a;
} Elem;

typedef struct {
    u8 pad0[0x122];
    u16 f122;
    u8 pad1[8];
    s32 f12c;
    u8 pad2[4];
    f32 f134;
    f32 f138;
    Elem arr[6][7];
} Obj;

extern u8 *lbl_12_bss_40;
extern u32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u8 lbl_802B2900;

extern void fn_12_1D0D8(Elem *);
extern s16 fn_80067D2C(u32, Obj *, u32, u32, u32);
extern void fn_8003CE84(void *, Obj *);
extern void fn_8003CFD0(void *, Obj *);

void fn_12_1D4A8(Obj *self) {
    u8 *base;
    s32 i;
    s32 j;
    Elem *p;

    base = lbl_12_bss_40;
    if (M2C_FIELD(base, f32 *, 0x38) > self->f134) {
        if (self->f12c <= 0) {
            fn_12_1D0D8(&self->arr[0][0]);
            self->f12c = 0x600;
        } else {
            self->f12c = self->f12c - lbl_80385AFC;
            if (self->f12c < 0) {
                self->f12c = 0;
            }
        }
        self->f122 = 1;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 7; j++) {
            p = &self->arr[i][j];
            p->x += lbl_80385B00 * (0.05f * (p->c - p->x));
            p->y += lbl_80385B00 * (0.1f * (p->c - p->y));
            if (p->x > 0.6f) {
                if (p->h < 0) {
                    p->h = fn_80067D2C(0x281, self, p->a, 0, 0x87d);
                }
            }
        }
    }
    base = lbl_12_bss_40;
    if (base == 0) {
        fn_8003CE84(&lbl_802B2900, self);
        fn_8003CFD0(&lbl_802B2900, self);
    } else if (M2C_FIELD(base, f32 *, 0x38) > self->f138) {
        fn_8003CE84(&lbl_802B2900, self);
        fn_8003CFD0(&lbl_802B2900, self);
    }
}
