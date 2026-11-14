#include "types.h"

extern const f32 lbl_18_rodata_70;
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_110;
extern const f32 lbl_18_rodata_134;
extern const f32 lbl_18_rodata_138;
extern const f32 lbl_18_rodata_13C;
extern s32 lbl_80385AF4;

extern f32 fn_8003C370(void *, f32, f32, f32, f32, f32);

typedef struct {
    u8 pad00[0x10];
    u8 *child;
    u8 pad14[0xEC];
    f32 f100;
    f32 f104;
    u8 idx;
    u8 pad109[3];
    f32 arr[24];
    f32 avg;
} Obj;

void fn_18_3C94(Obj * __restrict a) {
    Obj *self = a;
    s32 n;
    u32 i;
    f32 sum;
    Obj *p;

    self->f104 = fn_8003C370(self->child, lbl_18_rodata_110, lbl_18_rodata_70,
                          lbl_18_rodata_134, lbl_18_rodata_138,
                          *(f32 *) (self->child + 0x100) - self->f100);
    self->f100 = self->f100 + self->f104;

    n = lbl_80385AF4 * 4 / 5;
    n = (n > 24) ? 24 : n;

    self->arr[self->idx] = self->f104;
    self->idx = self->idx + 1;
    if (self->idx >= n) {
        self->idx = 0;
    }

    p = self;
    sum = lbl_18_rodata_74;
    for (i = 0; i < n; i++) {
        sum += p->arr[i];
    }

    p->avg = sum / (f32) n;
    self->avg = self->avg * lbl_18_rodata_13C;
}
