#include "types.h"

typedef struct {
    u8 pad0[0xC0];
    f32 fC0;
    u8 padC4[0x14];
    s16 fD8, fDA, fDC;
    s16 fDE, fE0, fE2;
    u8 fE4[0x30];
    f32 f114;
    u8 pad118[4];
    f32 f11C;
    u8 pad120[4];
    s16 f124;
} Self;

extern u8 lbl_802B2900;
extern Self *lbl_12_bss_38;
extern const f32 lbl_12_rodata_B88[];
extern const f32 lbl_12_rodata_B8C[];
extern const f32 lbl_80385B00[];

extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_8003CFD0(void *, void *);

void fn_12_1CB6C(Self *self) {
    f32 cur;

    if (lbl_12_bss_38 != NULL) {
        self->fD8 += self->fDE;
        self->fDA += self->fE0;
        self->fDC += self->fE2;
        fn_800139B8(self->fE4, &self->fD8, 4, &self->fC0);
        if (lbl_12_bss_38->fC0 > self->f11C) {
            self->f124 = 0;
        }
        cur = self->f114;
        self->f114 += lbl_80385B00[0] * (lbl_12_rodata_B8C[0] * ((f32) self->f124 - cur));
        if (self->f124 == 0) {
            if (self->f114 < lbl_12_rodata_B88[0]) {
                fn_8003CFD0(&lbl_802B2900, self);
            }
        }
    } else {
        fn_8003CFD0(&lbl_802B2900, self);
    }
}
