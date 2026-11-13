#include "types.h"

M2C_UNK fn_80003488(u32, void *, M2C_UNK);          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80381FE0;

u32 TRKGetNextEvent(u32 arg0) {
    s32 temp_r0;
    u32 var_r30;
    u32 b0;

    var_r30 = 0;
    fn_801EB6C8();
    if ((s32) M2C_FIELD(&lbl_80381FE0, s32 *, 4) > 0) {
        fn_80003488(arg0, (u8 *)&lbl_80381FE0 + (M2C_FIELD(&lbl_80381FE0, s32 *, 8) * 0xC) + 0xC, 0xC);
        temp_r0 = M2C_FIELD(&lbl_80381FE0, s32 *, 8) + 1;
        M2C_FIELD(&lbl_80381FE0, s32 *, 8) = temp_r0;
        M2C_FIELD(&lbl_80381FE0, s32 *, 4) = (s32) (M2C_FIELD(&lbl_80381FE0, s32 *, 4) - 1);
        if (temp_r0 == 2) {
            M2C_FIELD(&lbl_80381FE0, s32 *, 8) = 0;
        }
        var_r30 = 1;
    }
    fn_801EB6C0();
    return var_r30;
}
