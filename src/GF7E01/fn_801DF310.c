#include "types.h"

__declspec(section ".data") extern s32 lbl_8037EF08;
__declspec(section ".data") extern M2C_UNK lbl_8037EF0C;

void fn_801DF310(void) {
    s32 temp_r0;

    temp_r0 = lbl_8037EF08 - 1;
    lbl_8037EF08 = temp_r0;
    if (temp_r0 <= 0) {
        M2C_FIELD(&lbl_8037EF0C, s32 *, 0) = 0;
        M2C_FIELD(&lbl_8037EF0C, s32 *, 4) = 0;
        M2C_FIELD(&lbl_8037EF0C, s32 *, 8) = 0;
    }
}
