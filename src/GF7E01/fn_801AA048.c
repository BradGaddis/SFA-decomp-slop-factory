#include "types.h"

M2C_UNK fn_801A8CE4();                              /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK fn_801AA8A0(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219684;
__declspec(section ".data") extern M2C_UNK lbl_802196B0;

u32 fn_801AA048(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    u32 var_r31;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0(&lbl_80219684);
        var_r31 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0(&lbl_802196B0);
        var_r31 = 0;
    } else if ((s32) arg1 == 1) {
        var_r31 = M2C_FIELD(arg0, u32 *, 0xC);
    } else if ((s32) arg1 == 0) {
        var_r31 = M2C_FIELD(arg0, u32 *, 0x10);
    } else {
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x38);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
        }
        var_r31 = 0;
    }
    fn_801A8CE4();
    return var_r31;
}
