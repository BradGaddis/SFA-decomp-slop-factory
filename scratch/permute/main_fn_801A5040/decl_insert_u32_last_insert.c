#include "types.h"

extern s32 fn_801AAB54();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802971C0;
__declspec(section ".data") extern M2C_UNK lbl_802971D8;
__declspec(section ".data") extern M2C_UNK lbl_80350F48;

void fn_801A5040(void) {
    s32 temp_r3;
    u32 b0;
    u32 b0;

    goto loop_8;
block_1:
    temp_r3 = M2C_FIELD(&lbl_80350F48, s32 *, 0x1C);
    M2C_FIELD(&lbl_80350F48, s32 *, 0x1C) = (s32) (temp_r3 + 1);
    if (fn_801AAB54(temp_r3) == 0) {
        goto block_3;
    }
    if ((s32) M2C_FIELD(&lbl_80350F48, s32 *, 0xC) != 1) {
        goto loop_8;
    }
block_3:
    if ((s32) M2C_FIELD(&lbl_80350F48, s32 *, 0xC) != 1) {
        goto block_5;
    }
    M2C_FIELD(&lbl_80350F48, s32 *, 0xC) = 0;
    fn_80136E34((u32) ((u8 *)&lbl_80350F48 + 0x28), M2C_FIELD(&lbl_802971C0, u32 *, 0x14));
block_5:
    if (((M2C_UNK (*)(s32)) M2C_FIELD(&lbl_802971D8, M2C_UNK (**)(s32), 0)) == NULL) {
        goto block_7;
    }
    M2C_FIELD(&lbl_802971D8, M2C_UNK (**)(s32), 0)(M2C_FIELD(&lbl_802971D8, s32 *, 4));
block_7:
    fn_80136AD4((u32) ((u8 *)&lbl_80350F48 + 0x28));
loop_8:
    if ((s32) M2C_FIELD(&lbl_80350F48, s32 *, 0xCA4) == 1) {
        goto block_1;
    }
    M2C_FIELD(&lbl_80350F48, s32 *, 0xCA0) = 1;
    return;
}
