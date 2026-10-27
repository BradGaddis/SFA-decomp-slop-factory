#include "types.h"

__declspec(section ".data") extern u32 lbl_8037F034;

u32 fn_801E06A8(u32 arg0, u32 arg1) {
    u32 temp_r3;

    temp_r3 = fn_801AB2E8(6U, arg0, arg1);
    lbl_8037F034 = temp_r3;
    return temp_r3;
}
