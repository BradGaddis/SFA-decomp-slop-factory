#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219070;
__declspec(section ".data") extern M2C_UNK lbl_8021909C;

u32 fn_801A9048(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219070);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_8021909C);
    } else if (((s32) M2C_FIELD(arg2, s32 *, 4) > 0) && ((u32) M2C_FIELD(arg2, u32 *, 0) != 0U) && ((s32) arg1 != 0) && ((s32) arg1 != 1)) {
        M2C_FIELD(arg2, s32 *, 4) = 0;
        M2C_FIELD(arg2, u32 *, 0) = 0U;
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x20), -3);
        }
    }
    return fn_801A8CE4();
}
