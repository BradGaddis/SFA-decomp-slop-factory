#include "types.h"

extern "C" {

extern const f32 lbl_80388E40;
__declspec(section ".data") extern u8 lbl_802D1920[];

void fn_800A7134(f32 a, f32 b, f32 c, f32 d) {
    f32 s = lbl_80388E40;

    lbl_802D1920[39] = (u8)(s * a);
    lbl_802D1920[40] = (u8)(s * b);
    lbl_802D1920[41] = (u8)(s * c);
    lbl_802D1920[42] = (u8)(s * d);
}
}
