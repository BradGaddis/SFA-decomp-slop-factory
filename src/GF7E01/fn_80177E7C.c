#include "types.h"

u32 fn_8015E670(f32 *, f32 *);
__declspec(section ".data") extern M2C_UNK lbl_802FBAE0;

u32 fn_80177E7C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    if (arg0 < 8U) {
        u8 *temp_r5 = (u8 *) &lbl_802FBAE0 + (arg0 * 0xC0);

        M2C_FIELD(temp_r5, f32 *, 0x60) = farg0;
        M2C_FIELD(temp_r5, f32 *, 0x64) = farg1;
        M2C_FIELD(temp_r5, f32 *, 0x68) = farg2;
        return fn_8015E670((f32 *) (temp_r5 + 0x60), (f32 *) (temp_r5 + 0x60));
    }
    return arg0;
}
