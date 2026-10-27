#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219CDC;

s32 fn_801ADB34(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    switch (temp_r0) {                              /* irregular */
    case 0x61:
    case 0x1001:
    case 0x111:
    case 0xF1:
    case 0x71:
    case 0x31:
    case 0x51:
    case 0x41:
    case 0x11:
        return 0;
    case 0x101:
    case 0x21:
        return 1;
    default:
        fn_801ADC44(0U, 0U, (u32) &lbl_80219CDC);
        return 0;
    }
}
