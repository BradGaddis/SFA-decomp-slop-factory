#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8037EF0C;

void fn_801DF278(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(&lbl_8037EF0C, s32 *, 4) = (s32) (M2C_FIELD(&lbl_8037EF0C, s32 *, 4) - 1);
}
