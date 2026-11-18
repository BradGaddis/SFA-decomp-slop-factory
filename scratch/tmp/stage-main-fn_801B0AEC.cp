#include "types.h"
extern f64 lbl_80219FE0[8];
extern f64 lbl_8036A2D8[64];
extern f64 lbl_8036A4D8;


u32 fn_801B0AEC(f32 farg0, f32 farg1) {
    f64 *var_r10;
    s32 temp_r0;
    f64 temp_f10;
    f64 temp_f10_2;
    s32 __attribute__((aligned(16))) temp_r3;
    s32 __attribute__((aligned(16))) temp_r4;
    s32 temp_r5;
    s32 var_ctr;
    s32 var_r11;
    s32 var_r4;

    fn_801B028C();
    var_r10 = lbl_80219FE0;
    var_r11 = 0;
    var_r4 = 0;
    lbl_8036A4D8 = M2C_ERROR(/* Read from unset register $r3 */);
    var_ctr = 4;
loop_1:
    temp_f10 = M2C_FIELD(var_r10, f64 *, 0);
    *(lbl_8036A2D8 + var_r4) = temp_f10 * M2C_FIELD(lbl_80219FE0, f64 *, 0);
    lbl_8036A2D8[var_r11 + 1] = temp_f10 * lbl_80219FE0[1];
    lbl_8036A2D8[var_r11 + 2] = temp_f10 * lbl_80219FE0[2];
    lbl_8036A2D8[var_r11 + 3] = temp_f10 * lbl_80219FE0[3];
    lbl_8036A2D8[var_r11 + 4] = temp_f10 * lbl_80219FE0[4];
    lbl_8036A2D8[var_r11 + 5] = temp_f10 * lbl_80219FE0[5];
    temp_f10_2 = var_r10[1];
    lbl_8036A2D8[var_r11 + 6] = temp_f10 * lbl_80219FE0[6];
    temp_r4 = var_r4 + 0x40;
    lbl_8036A2D8[var_r11 + 7] = temp_f10 * lbl_80219FE0[7];
    *(lbl_8036A2D8 + temp_r4) = temp_f10_2 * M2C_FIELD(lbl_80219FE0, f64 *, 0);
    lbl_8036A2D8[var_r11 + 9] = temp_f10_2 * lbl_80219FE0[1];
    temp_r5 = (var_r11 + 0xD) * 8;
    lbl_8036A2D8[var_r11 + 0xA] = temp_f10_2 * lbl_80219FE0[2];
    lbl_8036A2D8[var_r11 + 0xB] = temp_f10_2 * lbl_80219FE0[3];
    temp_r3 = (var_r11 + 0xE) * 8;
    temp_r0 = (var_r11 + 0xF) * 8;
    var_r10 += 0x10;
    lbl_8036A2D8[var_r11 + 0xC] = temp_f10_2 * lbl_80219FE0[4];
    var_r11 += 0x10;
    *(lbl_8036A2D8 + temp_r5) = temp_f10_2 * lbl_80219FE0[5];
    var_r4 = temp_r4 + 0x40;
    *(lbl_8036A2D8 + temp_r3) = temp_f10_2 * lbl_80219FE0[6];
    *(lbl_8036A2D8 + temp_r0) = temp_f10_2 * lbl_80219FE0[7];
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
    extern "C" return fn_801B0770();
}
