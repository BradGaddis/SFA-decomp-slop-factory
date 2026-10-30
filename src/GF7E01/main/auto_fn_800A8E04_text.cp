#include "types.h"

extern "C" {

extern const f32 lbl_80388E74;
__declspec(section ".data") extern u8 lbl_802D1CA0[];

void fn_800A8E04(f32 a, f32 b, f32 c, f32 d) {
    f32 s = lbl_80388E74;

    lbl_802D1CA0[39] = (u8)(s * a);
    lbl_802D1CA0[40] = (u8)(s * b);
    lbl_802D1CA0[41] = (u8)(s * c);
    lbl_802D1CA0[42] = (u8)(s * d);
}
}
