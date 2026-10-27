#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC100;
extern u32 lbl_80386AB8;
extern s32 lbl_80386ABC;
extern u32 lbl_80386AC0;

u32 fn_8017CB8C(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8015FFD4(arg0 * 8);
    lbl_80386AB8 = temp_r3;
    if (temp_r3 == 0) {
        return 0U;
    }
    lbl_80386AC0 = arg0;
    lbl_80386ABC = 0;
    fn_801603CC((u32) &lbl_802FC100, 0x800U);
    return 1U;
}
