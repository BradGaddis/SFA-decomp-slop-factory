#include "types.h"

extern "C" {

__declspec(section ".data") extern u8 lbl_802B2900;
extern u32 lbl_8038614C;
void *fn_8003D1D4(void *, void *, s32, s32);
void fn_800C4C20(void);
void fn_800C4C74(void);

void *fn_800C4A8C(void *arg0) {
    arg0 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x3E0);
    if (arg0 != 0) {
        M2C_FIELD(arg0, u32 *, 0x20) = (u32) fn_800C4C74;
        M2C_FIELD(arg0, u32 *, 0x28) = (u32) fn_800C4C20;
        lbl_8038614C = (u32) arg0;
        M2C_FIELD(arg0, u32 *, 0x38) = -1U;
    }
    return arg0;
}

}
