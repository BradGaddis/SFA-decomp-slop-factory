#include "types.h"

__declspec(section ".data") extern u8 lbl_80218DA8[];
__declspec(section ".data") extern u8 lbl_80218DCC[];
extern void fn_801A8084(char*, ...);

void fn_801A81F8(u32 arg0, s32 arg1) {
    if (arg0 == 0) {
        fn_801A8084((char *)lbl_80218DA8);
    } else if ((arg1 < 0) || (arg1 > M2C_FIELD(arg0, s32 *, 0x18))) {
        fn_801A8084((char *)lbl_80218DCC);
    } else {
        M2C_FIELD(arg0, u32 *, 0x14) = arg1;
    }
}

u32 fn_801A825C(u32 arg0) {
    if (arg0 == 0) {
        fn_801A8084((char *)lbl_80218DA8);
        return -1U;
    }
    return *(u32 *) (arg0 + 0x24);
}

u32 fn_801A829C(u32 arg0) {
    if (arg0 == 0) {
        fn_801A8084((char *)lbl_80218DA8);
        return -1U;
    }
    return (u32) M2C_FIELD(arg0, s8 *, 1);
}
