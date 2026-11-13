#include "types.h"

typedef struct S {
    u8 pad0[0x10];
    struct S *f10;
    u8 pad14[0xEC];
    f32 f100;
    f32 f104;
    u8 f108;
    u8 pad[3];
    f32 f10C[1];
    u8 pad2[0x5C];
    f32 f16C;
} S;

extern const f32 lbl_18_rodata_148;
extern const f32 lbl_18_rodata_14C;
extern const f32 lbl_18_rodata_150;
extern const f32 lbl_18_rodata_70;
extern const f32 lbl_18_rodata_74;
extern u8 lbl_80385AF4[];

f32 fn_8003C370(void *, f32, f32, f32, f32, f32);

void fn_18_47F0(S * __restrict arg0) {
    S *self = arg0;
    S *p;
    f32 sum;
    s32 n;
    s32 i;

    p = self->f10;
    self->f104 = fn_8003C370(p, lbl_18_rodata_74, lbl_18_rodata_148,
                             lbl_18_rodata_14C, lbl_18_rodata_70,
                             p->f100 - self->f100);
    self->f100 += self->f104;
    n = (*(s32 *) lbl_80385AF4 * 4) / 5;
    if (n > 0x18) {
        n = 0x18;
    }
    self->f10C[self->f108] = self->f104;
    self->f108++;
    if ((s32) self->f108 >= n) {
        self->f108 = 0;
    }
    sum = lbl_18_rodata_74;
    for (i = 0; i < n; i++) {
        sum += self->f10C[i];
    }
    self->f16C = sum / (f32) n;
    self->f16C *= lbl_18_rodata_150;
}
