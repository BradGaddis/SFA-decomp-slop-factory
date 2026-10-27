#include "types.h"

__declspec(section ".data") extern u32 lbl_8036C3E0;

u32 fn_801CEA44(u32 arg0) {
    lbl_8036C3E0 = arg0;
    if (arg0 == 0) {
        return -1U;
    }
    return (u32) -((M2C_FIELD(arg0, s32 *, 0x48) == 0) & 1);
}
