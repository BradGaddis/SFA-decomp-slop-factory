#include "types.h"

extern f32 lbl_80389600;
extern f32 lbl_803896F4;
extern f32 lbl_802D2958[3];
extern u32 lbl_803861F0[2];

void fn_800E86E4(void);

__declspec(section ".ctors") static void (*const ctor_800E86E4)(void) = fn_800E86E4;

void fn_800E86E4(void)
{
    f32 *p = lbl_802D2958;
    p[0] = lbl_80389600;
    p[1] = lbl_803896F4;
    p[2] = lbl_80389600;
    lbl_803861F0[0] = 0;
    lbl_803861F0[1] = 0xFFFFFFFF;
}
