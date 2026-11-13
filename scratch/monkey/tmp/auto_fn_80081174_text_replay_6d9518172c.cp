#include "types.h"


extern "C" {
M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
u32 fn_80029520(void *, M2C_UNK *);                 /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_803882D8;
extern const f32 lbl_80388330;

u32 fn_80081174(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *arg_sp0, M2C_UNK arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, M2C_UNK arg_sp30, M2C_UNK arg_sp40, M2C_UNK arg_sp70, M2C_UNK arg_spA0, M2C_UNK arg_spE0, M2C_UNK arg_sp120, f32 arg_sp138, f32 arg_sp13C, f32 arg_sp140) {
    f32 var_f31;
    f32 var_f31_2;
    s16 temp_r3_5;
    s32 temp_r30;
    u16 temp_r0;
    u32 temp_r3_2;
    u8 temp_r28;
    u8 var_r27;
    void *temp_r29;
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4;
    void *var_r3;

    *(sp + (-0x190 - ((s32) sp & 0xF))) = sp;
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    var_f31 = lbl_803882D4;
    temp_r28 = M2C_FIELD(arg0, u8 *, 0x200);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x352) != 0) {
        M2C_FIELD(arg0, s8 *, 0x135) = 0;
        temp_r30 = (s8) temp_r28 * 0x24;
        temp_r31 = (u8 *)&lbl_8022BB20 + temp_r30;
        if ((M2C_FIELD(temp_r31, s32 *, 0x20) & 8) || (var_r3 = arg0 + ((s8) temp_r28 * 2), (((s16) M2C_FIELD(var_r3, s16 *, 0x21A) == 0) == 0))) {
            fn_80013454(M2C_BITWISE(f32, fn_80013454(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            if (M2C_FIELD(temp_r31, s32 *, 0x20) & 0x10) {
                fn_800139B8((s32) &arg_sp120, arg0 + 0x1E6, 4, 0);
                fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                arg_sp20 = arg_sp138;
                arg_sp24 = arg_sp13C;
                arg_sp28 = arg_sp140;
            } else {
                fn_800139B8((s32) &arg_sp120, arg0 + 0x1E0, 4, 0);
                arg_sp20 = arg_sp138;
                arg_sp24 = arg_sp13C;
                arg_sp28 = arg_sp140;
            }
            if (((u32) M2C_FIELD(arg0, u32 *, 0x130) != 0U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
                fn_800355EC(arg0 + 0x368);
                M2C_FIELD(arg0, f32 *, 0x36C) = arg_sp20;
                M2C_FIELD(arg0, f32 *, 0x370) = arg_sp24;
                M2C_FIELD(arg0, f32 *, 0x374) = arg_sp28;
            }
            temp_r29 = (u8 *)&lbl_8022BB20 + temp_r30;
            var_r27 = M2C_FIELD(temp_r29, u8 *, 0xA);
            if ((u32) (s8) temp_r28 <= 0x10U) {
                switch ((s8) temp_r28) {
                case 1:
                case 16:
                    var_f31 = M2C_BITWISE(f32, fn_80026E48((s32) arg0, (s32) &arg_sp30, (s32) &arg_sp20, (s32) var_r27, M2C_FIELD(arg0, s32 *, 0x368)));
                    fn_800355EC(arg0 + 0x368);
                    break;
                case 5:
                case 13:
                    var_f31 = fn_80028574((void *) arg0, arg0 + 0x368, (s32) &arg_sp30, (s32) var_r27);
                    break;
                case 8:
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A3) == 0) {
                        temp_r3_2 = fn_8011622C(arg0, (u32) &arg_sp30, arg0 + 0x36C, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                        M2C_FIELD(arg0, u32 *, 0x38C) = temp_r3_2;
                        if (temp_r3_2 != 0) {
                            M2C_FIELD(arg0, s32 *, 0x390) = (s32) *temp_r3_2;
                        }
                        M2C_FIELD(arg0, u8 *, 0x3A3) = 1U;
                        var_f31 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (var_r27 * 0x28)), s16 *, 0x20) / lbl_80388330;
                    }
                    break;
                case 0:
                    temp_r0 = M2C_FIELD(arg0, u16 *, 0x24E);
                    if (temp_r0 >= 0x3200U) {
                        if (temp_r0 < 0x6400U) {
                            var_r27 = 1;
                        } else if (temp_r0 < -0x6A00U) {
                            var_r27 = 2;
                        } else {
                            var_r27 = 3;
                        }
                    }
                    var_f31 = fn_80028574((void *) arg0, arg0 + 0x368, (s32) &arg_sp30, (s32) var_r27);
                    M2C_FIELD(arg0, u16 *, 0x24E) = 0U;
                    break;
                case 2:
                    if ((void *) M2C_FIELD(arg0, void **, 0x104) != NULL) {
                        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        fn_80011CCC(&arg_spA0, &arg_sp70);
                        fn_80029620(M2C_FIELD(arg0, void **, 0x104) + 0x154, (u32) &arg_spA0, arg0 + 0x36C, arg0 + 0x378);
                    }
                    break;
                }
            } else {
            case 3:
            case 4:
            case 6:
            case 7:
            case 9:
            case 10:
            case 11:
            case 12:
            case 14:
            case 15:
                var_f31 = fn_80028574((void *) arg0, arg0 + 0x368, (s32) &arg_sp30, (s32) var_r27);
            }
            temp_r3_3 = M2C_FIELD(arg0, void **, 0x104);
            if (temp_r3_3 != NULL) {
                M2C_FIELD(temp_r3_3, u8 *, 0x234) = var_r27;
                temp_r3_4 = M2C_FIELD(arg0, void **, 0x104);
                fn_800CF3D0((u32) temp_r3_4, (u32) M2C_FIELD(temp_r29, u8 *, 0xA), (u32) (temp_r3_4 + 0xA0), 0U, 1U, lbl_803882D0);
            }
            if (!(M2C_FIELD(temp_r31, s32 *, 0x20) & 8)) {
                temp_r4 = arg0 + ((s8) temp_r28 * 2);
                temp_r3_5 = M2C_FIELD(temp_r4, s16 *, 0x21A);
                if (temp_r3_5 > 0) {
                    M2C_FIELD(temp_r4, s16 *, 0x21A) = (s16) (temp_r3_5 - 1);
                }
            }
            M2C_FIELD(arg0, u8 *, 0x219) = 0U;
            temp_r3 = (u8 *)&lbl_8022BB20 + temp_r30;
            if ((s8) M2C_FIELD(temp_r3, u8 *, 0xB) != 0) {
                M2C_FIELD(arg0, s8 *, 0x215) = 1;
            }
            var_f31_2 = (var_f31 * lbl_803882D8) - M2C_FIELD(arg0, f32 *, 0x348);
            if (var_f31_2 < lbl_803882D4) {
                var_f31_2 = lbl_803882D4;
            }
            M2C_FIELD(arg0, f32 *, 0x25C) = var_f31_2;
            return (u32) temp_r3;
        }
        /* Duplicate return node #41. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    var_r3 = (u8 *)&lbl_8022BB20 + ((s8) temp_r28 * 0x24);
    if ((M2C_FIELD(var_r3, s32 *, 0x20) & 8) && ((s8) M2C_FIELD(arg0, u8 *, 0x219) != 0) && ((void *) M2C_FIELD(arg0, void **, 0x104) != NULL)) {
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80011CCC(&arg_spE0, &arg_sp40);
        var_r3 = fn_80029520(M2C_FIELD(arg0, void **, 0x104) + 0x154, &arg_spE0);
    }
    return (u32) var_r3;
}
}
