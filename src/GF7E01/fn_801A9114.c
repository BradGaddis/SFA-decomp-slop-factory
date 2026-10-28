#include "types.h"

u32 fn_801A8CE4();                                  /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802190C8;
__declspec(section ".data") extern M2C_UNK lbl_802190F4;

u32 fn_801A9114(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r3;
    u32 var_r0;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_802190C8);
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_802190F4);
    } else if ((s32) arg1 == 0) {
        M2C_FIELD(arg3, u32 *, 4) = 0U;
        M2C_FIELD(arg3, s32 *, 0) = 0;
    } else if ((s32) arg1 == 1) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        M2C_FIELD(arg3, u32 *, 4) = (temp_r3 < (s32) arg2) ? (u32) temp_r3 : arg2;
        M2C_FIELD(arg3, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + M2C_FIELD(arg0, s32 *, 0x10));
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + M2C_FIELD(arg3, u32 *, 4));
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg3, u32 *, 4));
    } else {
        M2C_FIELD(arg3, u32 *, 4) = 0U;
        M2C_FIELD(arg3, s32 *, 0) = 0;
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x1C);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x20), -3);
        }
    }
    return fn_801A8CE4();
}
