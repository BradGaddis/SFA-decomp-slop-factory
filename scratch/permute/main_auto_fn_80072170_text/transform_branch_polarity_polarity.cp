#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015F49C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F4EC(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" void *lbl_80385DD0;
extern "C" s16 lbl_80385E2C;

extern "C" u32 fn_80072170(u32 arg0) {
    u16 s0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 var_r30;
    u32 var_r3;

    u32 saved_reg_r30;
    var_r30 = saved_reg_r30;
    fn_8015F4EC(M2C_BITWISE(f32, fn_8015F49C(0x28, 5)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    if ((void *) lbl_80385DD0 != NULL) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x38);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 0) + (M2C_FIELD(arg0, s16 *, 0x3A) * 8)), s16 *, 6);
            break;
        case 2:                                     /* switch 1 */
            var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 4) + (M2C_FIELD(arg0, s16 *, 0x3A) * 0x18)), s16 *, 6);
            break;
        case 3:                                     /* switch 1 */
            var_r30 = M2C_FIELD((M2C_FIELD(lbl_80385DD0, s32 *, 8) + (M2C_FIELD(arg0, s16 *, 0x3A) * 0x30)), s16 *, 8);
            break;
        default:                                    /* switch 1 */
            var_r30 = 0;
            break;
        }
    }
    temp_f1 = M2C_BITWISE(f32, fn_8015F49C(0x28, 7));
    if (!(var_r30 & 1)) {

    }
    fn_8015F4EC( (f32)(temp_f1) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_f1_2 = M2C_BITWISE(f32, fn_8015F49C(0x28, 8));
    if (!(var_r30 & 2)) {

    }
    fn_8015F4EC( (f32)(temp_f1_2) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_f1_3 = M2C_BITWISE(f32, fn_8015F49C(0x28, 9));
    if (!(var_r30 & 8)) {

    }
    fn_8015F4EC( (f32)(temp_f1_3) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x38);
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 2:                                         /* switch 2 */
        temp_f1_4 = M2C_BITWISE(f32, fn_8015F49C(0x28, 0xB));
        if (!(var_r30 & 0x20)) {
        return var_r3;
    }
        }
        fn_8015F4EC( (f32)(temp_f1_4) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
        case 3:                                         /* switch 2 */
        temp_f1_5 = M2C_BITWISE(f32, fn_8015F49C(0x28, 0xB));
        if (var_r30 & 0x20) {
        }
        fn_8015F4EC( (f32)(temp_f1_5) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        break;
        }
        temp_f1_6 = M2C_BITWISE(f32, fn_8015F49C(0x28, 0xC));
        if (!(var_r30 & 0x40)) {
        }
        var_r3 = fn_8015F4EC( (f32)(temp_f1_6) , M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        if (var_r30 & 0x80) {
        var_r3 = fn_8015F4EC(M2C_BITWISE(f32, fn_8015F49C(0x28, 0xD)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        if (lbl_80385E2C & var_r30) {
        var_r3 = fn_8015F4EC(M2C_BITWISE(f32, fn_8015F49C(0x28, 0x14)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
}
