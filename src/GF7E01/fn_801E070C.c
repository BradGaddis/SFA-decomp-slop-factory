#include "types.h"

void fn_801AAFEC(s32, s32, s32, s32);               /* extern */
__declspec(section ".data") extern u32 lbl_8037F038;

void fn_801E070C(u32 arg0, u32 arg1, u32 arg2) {
    fn_801AAFEC(2, arg0, arg1, arg2);
    M2C_FIELD(&lbl_8037F038, u32 *, 0) = arg0;
}
