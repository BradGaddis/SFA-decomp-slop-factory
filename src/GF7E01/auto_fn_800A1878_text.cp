#include "types.h"

extern "C" {

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80385FF8;
extern f32 lbl_80388B34;
u32 fn_8003D1D4(u32, u32, u32, u32);
void fn_800A2210(void);

u32 fn_800A1878(u32 arg0) {
    arg0 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0xE0U);
    if (arg0 != 0) {
        lbl_80385FF8 = arg0;
        M2C_FIELD(arg0, f32 *, 0xC8) = lbl_80388B34;
        M2C_FIELD(arg0, u8 *, 4) = 0;
        fn_800A2210();
    }
    return arg0;
}

}
