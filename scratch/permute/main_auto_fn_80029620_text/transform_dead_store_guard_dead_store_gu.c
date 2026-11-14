#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern f32 lbl_80385B08;
extern const f32 lbl_8038711C;
extern f32 lbl_80387120;
extern f32 lbl_80387124;
extern f32 lbl_80387128;
extern const f32 lbl_8038712C;

void fn_80029620(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f31;
    void *__restrict temp_r3;
    u32 *var_r30;

    var_r30 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r30 = NULL;
    }
    if ((var_r30 != NULL) && ((s32) M2C_FIELD(var_r30, s32 *, 0x34) == 1)) {
        temp_f2 = M2C_FIELD(arg2, f32 *, 0);
        temp_f1 = lbl_80387120 + M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(var_r30, f32 *, 0xC0) = temp_f2;
        M2C_FIELD(var_r30, f32 *, 0xC4) = temp_f1;
        if (M2C_FIELD(var_r30, f32 *, 0xC4)) M2C_FIELD(var_r30, f32 *, 0xC8) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) == lbl_80387124) {
            temp_r3 = var_r30 + 0xC0;
            var_f31 = (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E0) / lbl_80387128;
            fn_8015E904(temp_r3, temp_r3);
            temp_f1_2 = M2C_FIELD(var_r30, f32 *, 0xC4);
            if ((temp_f1_2 < lbl_8038711C) != 0) {
                var_f31 *= lbl_8038712C + temp_f1_2;
            }
            fn_8015E8DC(var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        }
        M2C_FIELD(var_r30, f32 *, 0xC0) = (f32) (M2C_FIELD(var_r30, f32 *, 0xC0) + M2C_FIELD(arg3, f32 *, 0));
        temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0xC4);
        M2C_FIELD(var_r30, f32 *, 0xC4) = (f32) (temp_f2_2 + M2C_FIELD(arg3, f32 *, 4));
        M2C_FIELD(var_r30, f32 *, 0xC8) = (f32) (M2C_FIELD(var_r30, f32 *, 0xC8) + M2C_FIELD(arg3, f32 *, 8));
        fn_8015E8DC(lbl_80385B08, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
        if (arg1 != 0) {
            M2C_FIELD(var_r30, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
            M2C_FIELD(var_r30, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x34);
            M2C_FIELD(var_r30, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x38);
            M2C_FIELD(var_r30, f64 *, 0xE0) = (f64) M2C_FIELD(arg1, f64 *, 0);
            M2C_FIELD(var_r30, f64 *, 0xE8) = (f64) M2C_FIELD(arg1, f64 *, 8);
            M2C_FIELD(var_r30, f64 *, 0xF0) = (f64) M2C_FIELD(arg1, f64 *, 0x10);
            M2C_FIELD(var_r30, f64 *, 0xF8) = (f64) M2C_FIELD(arg1, f64 *, 0x18);
            M2C_FIELD(var_r30, f64 *, 0x100) = (f64) M2C_FIELD(arg1, f64 *, 0x20);
            M2C_FIELD(var_r30, f64 *, 0x108) = (f64) M2C_FIELD(arg1, f64 *, 0x28);
            M2C_FIELD(var_r30, f64 *, 0x110) = (f64) M2C_FIELD(arg1, f32 *, 0x30);
            M2C_FIELD(var_r30, f64 *, 0x118) = (f64) M2C_FIELD(arg1, f32 *, 0x38);
            M2C_FIELD(var_r30, f64 *, 0x110) = (f32) lbl_8038711C;
            M2C_FIELD(var_r30, f32 *, 0x114) = (f32) lbl_8038711C;
            M2C_FIELD(var_r30, f64 *, 0x118) = (f32) lbl_8038711C;
        }
        fn_80026448((s32) var_r30, (s32) (u8) M2C_FIELD(var_r30, s16 *, 0xCC), 0xC);
        M2C_FIELD(var_r30, s32 *, 0x34) = 2;
    }
    M2C_FIELD(arg0, u32 **, 0) = NULL;
}
