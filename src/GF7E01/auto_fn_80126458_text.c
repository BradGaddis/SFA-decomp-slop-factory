#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80260448;
__declspec(section ".data") extern M2C_UNK lbl_802DD4C0;
extern const f32 lbl_8038A8E8;
extern const f32 lbl_8038A8EC;

void fn_80142BD8(u32);
void fn_80181630(s32, f32, s32);

void fn_80126458(void) {
    u8 *var_r30;
    f32 temp_f31;
    s32 var_r29;

    fn_80142BD8((u32) &lbl_80260448);
    temp_f31 = lbl_8038A8EC;
    var_r29 = 0;
    do {
        fn_80181630(var_r29 & 3, lbl_8038A8E8, 0);
        var_r30 = (u8 *) &lbl_802DD4C0 + var_r29 * 12;
        M2C_FIELD(var_r30, s8 *, 0) = 0;
        var_r29 += 1;
        M2C_FIELD(var_r30, s8 *, 1) = 0;
        M2C_FIELD(var_r30, f32 *, 4) = temp_f31;
        M2C_FIELD(var_r30, s32 *, 8) = 0;
    } while (var_r29 < 4);
}
