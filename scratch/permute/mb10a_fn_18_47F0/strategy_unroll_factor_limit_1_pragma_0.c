#pragma ppc_unroll_factor_limit 1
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

void fn_18_47F0(S *arg0)
{
    S *p;
    f32 sum;
    s32 n;
    s32 i;

    p = arg0->f10;
    arg0->f104 = fn_8003C370(p, lbl_18_rodata_74, lbl_18_rodata_148,
                             lbl_18_rodata_14C, lbl_18_rodata_70,
                             p->f100 - arg0->f100);
    arg0->f100 += arg0->f104;
    n = (*(s32 *) lbl_80385AF4 * 4) / 5;
    if (n > 0x18) {
        n = 0x18;
    }
    arg0->f10C[arg0->f108] = arg0->f104;
    arg0->f108++;
    if ((s32) arg0->f108 >= n) {
        arg0->f108 = 0;
    }
    sum = lbl_18_rodata_74;
    for (i = 0; i < n; i++) {
        sum += arg0->f10C[i];
    }
    arg0->f16C = sum / (f32) n;
    arg0->f16C *= lbl_18_rodata_150;
}
