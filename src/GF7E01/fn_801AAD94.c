#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80363388;

void fn_801AAD94(s32 arg0, s32 arg1) {
    M2C_FIELD(&lbl_80363388, s32 *, 0) = arg0;
    M2C_FIELD(&lbl_80363388, s32 *, 4) = arg1;
}
