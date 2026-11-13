#include "types.h"
extern u32 fn_8005EFCC();
extern u32 fn_8005F040();

u32 fn_80018960();                                  /* extern */
s32 fn_8001A128();                                  /* extern */
M2C_UNK fn_800A984C();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8020A750;
__declspec(section ".data") extern M2C_UNK lbl_80229120;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387D08;

u32 fn_8005F1D8(u32 arg0) {
    M2C_UNK *var_r25;
    M2C_UNK *var_r31;
    M2C_UNK *var_r31_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_3;
    u32 temp_r3;
    u32 temp_ret;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x50;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020A750;
        fn_8001A8AC();
        fn_80016FA8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        temp_ret = fn_80018960();
        fn_80067F84(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
        fn_8005760C();
        fn_80044770();
        fn_80095750(0xCD000U, 0x96000U);
        fn_800714F8();
        fn_80071E58(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
        fn_800A984C();
        fn_800B1578();
        fn_80019344(0xBU);
        fn_80019344(6U);
        fn_80019344(1U);
        fn_80019344(2U);
        fn_80019344(0U);
        fn_80019344(4U);
        fn_80019344(0xAU);
        fn_80019344(0x16U);
        var_r24 = 0;
        var_r31 = &lbl_802A2B60;
        do {
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r24)) {
                fn_80019344((u32) *((u8 *)&lbl_80229120 + 0x64 + (M2C_FIELD(var_r31, u8 *, 0x143) * 2)));
            }
            var_r24 += 1;
            var_r31 += 1;
        } while (var_r24 < 4);
        fn_800954EC(0xBU, 3U);
        var_r31_2 = &lbl_802A2B60;
        var_r24_2 = 0;
        do {
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r24_2)) {
                fn_800954EC((u32) *((u8 *)&lbl_80229120 + 0x58 + (M2C_FIELD(var_r31_2, u8 *, 0x143) * 2)), 3U);
            }
            var_r24_2 += 1;
            var_r31_2 += 1;
        } while (var_r24_2 < 4);
        fn_80068420(0x1EU);
        temp_r3_2 = *((u8 *)&lbl_80229120 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) * 2));
        if (temp_r3_2 > 0) {
            fn_80068420((u32) temp_r3_2);
        }
        fn_80017958(0x1E);
        var_r25 = &lbl_802A2B60;
        var_r24_3 = 0;
        do {
            if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r24_3)) {
                temp_r3_3 = *((u8 *)&lbl_80229120 + 0x40 + (M2C_FIELD(var_r25, u8 *, 0x143) * 2));
                if ((temp_r3_3 > 0) != 0) {
                    fn_80017958((s32) temp_r3_3);
                }
            }
            var_r24_3 += 1;
            var_r25 += 1;
        } while (var_r24_3 < 4);
        temp_r3_4 = *((u8 *)&lbl_80229120 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) * 2));
        if ((temp_r3_4 > 0) != 0) {
            fn_80017958((s32) temp_r3_4);
        }
        fn_800715CC((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_8005753C((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_800446B8((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_80104F84((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_8001F1BC(1U, 0U);
        fn_80020D1C((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        M2C_FIELD(temp_r3, s16 *, 0x4C) = 0;
        /* add `extern f32 fn_8001A128(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_5 = fn_8001A128();
        M2C_FIELD(temp_r3, s32 *, 0x3C) = temp_r3_5;
        M2C_FIELD(temp_r3, s32 *, 0x38) = temp_r3_5;
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) lbl_80387D08;
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0xF;
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8005F040);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8005EFCC);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        fn_800C6808((s32) temp_r3, 2);
    }
    return temp_r3;
}
