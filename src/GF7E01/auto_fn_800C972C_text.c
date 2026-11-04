#include "types.h"

extern f32 lbl_803892F4;
extern f32 lbl_803892F8;
extern f32 lbl_802D2700[3];
extern f32 lbl_802D270C[12];
extern u16 lbl_80386168[4];

void fn_800C972C(void);

__declspec(section ".ctors") static void (*const ctor_800C972C)(void) = fn_800C972C;

void fn_800C972C(void) {
    f32 a = lbl_803892F4;
    f32 b = lbl_803892F8;

    lbl_802D2700[0] = a;
    lbl_802D2700[1] = a;
    lbl_802D2700[2] = a;
    lbl_80386168[0] = 0;
    lbl_80386168[1] = 0;
    lbl_80386168[2] = 0;
    lbl_802D270C[0] = b;
    lbl_802D270C[1] = a;
    lbl_802D270C[2] = a;
    lbl_802D270C[3] = a;
    lbl_802D270C[4] = b;
    lbl_802D270C[5] = a;
    lbl_802D270C[6] = a;
    lbl_802D270C[7] = a;
    lbl_802D270C[8] = b;
    lbl_802D270C[9] = a;
    lbl_802D270C[10] = a;
    lbl_802D270C[11] = a;
}
