#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803882D4;
extern const f32 lbl_803882D8;
extern const f32 lbl_80388334;
extern f32 lbl_80388338;
extern f32 lbl_8038833C;

u32 fn_80081B04(u32 arg0, f32 farg0) {
    f32 temp_f1;
    s16 temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r28_4;
    s32 temp_r30;
    s16 temp_r5;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r4;
    s32 var_r4_2;
    u8 temp_r28;
    u8 temp_r30_2;
    void *__restrict var_r3;

    var_r3 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r5 = M2C_FIELD(var_r3, s16 *, 6);
    if (temp_r5 == 2) {
        temp_r28 = M2C_FIELD(arg0, u8 *, 0x200);
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r30 != 1) {
            temp_r4 = (s8) temp_r28 + 0x21;
            if (temp_r5 != temp_r4) {
                fn_80094B80((u32) var_r3, (u32) temp_r4, (u32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                if (temp_r30 == 0) {
                    fn_80094B80(arg0 + 0x330, (s8) temp_r28 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                }
            }
        }
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
        return 2U;
    }
    if ((s8) M2C_FIELD(var_r3, u8 *, 0x20) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
            var_r4 = 0x78;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                var_r4 = 0x3C;
            }
            M2C_FIELD(arg0, f32 *, 0x254) = (f32) var_r4;
            M2C_FIELD(arg0, s8 *, 0x216) = 0;
            var_r3 = M2C_FIELD(arg0, void **, 0x32C);
            temp_r28_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
            if ((temp_r28_2 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0x1D)) {
                var_r3 = (void *)(fn_80094D18((u32) var_r3, 0x1DU, (u32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                if (temp_r28_2 == 0) {
                    return fn_80094D18(arg0 + 0x330, 0x1DU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                }
            }
            /* Duplicate return node #30. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x260);
        if (temp_f1 > lbl_803882D4) {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f1 == lbl_8038833C) {
                var_r4_2 = 0x78;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    var_r4_2 = 0x3C;
                }
                M2C_FIELD(arg0, f32 *, 0x254) = (f32) var_r4_2;
                M2C_FIELD(arg0, s8 *, 0x216) = 0;
                var_r3 = M2C_FIELD(arg0, void **, 0x32C);
                temp_r28_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
                if ((temp_r28_3 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0x1D)) {
                    var_r3 = (void *)(fn_80094D18((u32) var_r3, 0x1DU, (u32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
                    if (temp_r28_3 == 0) {
                        return fn_80094D18(arg0 + 0x330, 0x1DU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    }
                }
                /* Duplicate return node #30. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
        }
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f1 == lbl_803882D4) {
            M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_803882D8;
            return (u32) var_r3;
        }
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    if (M2C_FIELD(arg0, f32 *, 0x140) < (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80388334)) {
        temp_r30_2 = M2C_FIELD(arg0, u8 *, 0x200);
        temp_r28_4 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if (temp_r28_4 != 1) {
            temp_r4_2 = (s8) temp_r30_2 + 0x21;
            if (temp_r5 != temp_r4_2) {
                fn_80094B80((u32) var_r3, (u32) temp_r4_2, (u32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                if (temp_r28_4 == 0) {
                    fn_80094B80(arg0 + 0x330, (s8) temp_r30_2 + 0x21, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_80388338));
                }
            }
        }
        var_r3 = (void *)2;
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
        M2C_FIELD(arg0, s8 *, 0x1FF) = 2;
        M2C_FIELD(arg0, s8 *, 0x367) = 0;
    }
    return (u32) var_r3;
}
