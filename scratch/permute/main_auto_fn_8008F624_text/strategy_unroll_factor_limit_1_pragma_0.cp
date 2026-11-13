#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001747C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008F8FC(M2C_UNK);
extern "C" M2C_UNK fn_8018DC98(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018E0AC(M2C_UNK);
extern "C" M2C_UNK fn_8018E1B8(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" u32 lbl_80385B04;
extern "C" s16 lbl_80385F14;

extern "C" u32 fn_8008F624(u32 arg0) {
    f32 temp_f1;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s32 var_r27;
    s32 var_r3;
    u32 var_r28;
    u32 var_r29;
    void *__restrict temp_r28;
    void *__restrict temp_r30;
    void *__restrict temp_r3;
    void *__restrict temp_r3_2;
    u32 b0;

    temp_f1 = M2C_BITWISE(f32, fn_8008F8FC(arg0));
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x46);
    switch (temp_r0) {                              /* irregular */
    case 7:
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 7U)) {
            temp_r28 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38);
            if (temp_r28 != NULL) {
                temp_r0_2 = M2C_FIELD(temp_r28, s16 *, 0x3E);
                if ((temp_r0_2 == 5) && (temp_r28 != NULL)) {
                    if (temp_r0_2 == 5) {
                        fn_8018E1B8((u32) M2C_FIELD(temp_r28, s16 *, 0x38), 0x7D0U);
                        M2C_FIELD(temp_r28, s16 *, 0x3E) = 7;
                        M2C_FIELD(temp_r28, s32 *, 0x44) = 0x1FFE0;
                    } else if ((temp_r0_2 != 7) && (temp_r28 != NULL)) {
                        M2C_FIELD(temp_r28, s16 *, 0x3E) = 0;
                    }
                }
            }
        }
        break;
    case 8:
        if (((u32) M2C_FIELD((arg0 + ((1 - lbl_80385F14) * 4)), u32 *, 0x38) == 0U) && (temp_r3 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38), ((temp_r3 == NULL) == 0)) && ((temp_r0_3 = M2C_FIELD(temp_r3, s16 *, 0x3E), ((temp_r0_3 == 2) != 0)) || (temp_r0_3 == 5))) {
            M2C_FIELD(arg0, s16 *, 0x46) = 9;
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0x54) <= 0) {
            M2C_FIELD(arg0, s16 *, 0x46) = 9;
        }
        break;
    case 11:
        if ((u32) M2C_FIELD((arg0 + ((1 - lbl_80385F14) * 4)), u32 *, 0x38) == 0U) {
            temp_r30 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38);
            if (temp_r30 != NULL) {
                temp_r0_4 = M2C_FIELD(temp_r30, s16 *, 0x3E);
                if ((temp_r0_4 == 2) || (temp_r0_4 == 1)) {
                    fn_8018E0AC((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
                    var_r3 = 0;
                    M2C_FIELD(temp_r30, s16 *, 0x3E) = 3;
                } else {
                    fn_8001747C(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r3 = -1;
                }
            } else {
                var_r3 = -2;
            }
            if (var_r3 == 0) {
                M2C_FIELD(arg0, s16 *, 0x46) = 7;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0x54) <= 0) {
                M2C_FIELD(arg0, s16 *, 0x46) = 7;
            }
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0x54) <= 0) {
            M2C_FIELD(arg0, s16 *, 0x46) = 7;
        }
        break;
    }
    *((s32 *) &var_r29) = arg0;
    var_r28 = arg0;
    var_r27 = 0;
    do {
        if ((s16) M2C_FIELD(var_r29, s16 *, 0x40) == 1) {
            temp_r3_2 = M2C_FIELD(var_r28, void **, 0x38);
            if (temp_r3_2 != NULL) {
                temp_r0_5 = M2C_FIELD(temp_r3_2, s16 *, 0x3E);
                if ((temp_r0_5 == 5) && ((s32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) != 0)) {
                    M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 6;
                    fn_8018DC98((u32) M2C_FIELD(temp_r3_2, s16 *, 0x38), (u32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148));
                } else if ((temp_r0_5 == 6) && ((s32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0)) {
                    M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 5;
                    fn_8018DC98((u32) M2C_FIELD(temp_r3_2, s16 *, 0x38), (u32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148));
                }
            }
        }
        var_r27 += 1;
        var_r28 += 4;
        var_r29 += 2;
    } while (var_r27 < 2);
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) - lbl_80385B04);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x54) < 0) {
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
    }
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) {
        M2C_FIELD(arg0, s32 *, 0x54) = 0x50000;
    }
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    return lbl_80385B04;
}
