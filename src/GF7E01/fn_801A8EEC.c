#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219018;
__declspec(section ".data") extern M2C_UNK lbl_80219044;

u32 fn_801A8EEC(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    M2C_UNK (*temp_r12_2)(s32, M2C_UNK);
    M2C_UNK (*temp_r12_3)(s32, M2C_UNK);
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r0;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219018);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_80219044);
    } else {
        temp_r3 = M2C_FIELD(arg2, s32 *, 4);
        if ((temp_r3 > 0) && ((u32) M2C_FIELD(arg2, u32 *, 0) != 0U)) {
            if ((s32) arg1 == 0) {
                temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
                if (temp_r12 != NULL) {
                    temp_r12(M2C_FIELD(arg0, s32 *, 0x20), -3);
                }
            } else if ((s32) arg1 == 1) {
                temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x10) - temp_r3;
                temp_r4 = temp_r3_2 & ((s32) (-temp_r3_2 & ~temp_r3_2) >> 0x1F);
                M2C_FIELD(arg0, s32 *, 0x10) = temp_r4;
                temp_r5 = M2C_FIELD(arg0, s32 *, 0x18);
                var_r0 = M2C_FIELD(arg0, s32 *, 0xC) + M2C_FIELD(arg2, s32 *, 4);
                if (temp_r5 < var_r0) {
                    var_r0 = temp_r5;
                }
                M2C_FIELD(arg0, s32 *, 0xC) = var_r0;
                if (temp_r4 != (s32) (M2C_FIELD(arg2, u32 *, 0) - M2C_FIELD(arg0, s32 *, 0x14))) {
                    temp_r12_2 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
                    if (temp_r12_2 != NULL) {
                        temp_r12_2(M2C_FIELD(arg0, s32 *, 0x20), -3);
                    }
                }
            } else {
                M2C_FIELD(arg2, s32 *, 4) = 0;
                M2C_FIELD(arg2, u32 *, 0) = 0U;
                temp_r12_3 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
                if (temp_r12_3 != NULL) {
                    temp_r12_3(M2C_FIELD(arg0, s32 *, 0x20), -3);
                }
            }
        }
    }
    return fn_801A8CE4();
}
