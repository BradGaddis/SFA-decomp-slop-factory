#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217864;
__declspec(section ".data") extern M2C_UNK lbl_80217890;

void fn_801A277C(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 var_r3;

    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217864);
        return;
    }
    var_r3 = fn_80197F5C(M2C_FIELD(arg0, s32 *, 4), (s32) arg1);
    if ((s16) var_r3 == -0x80) {
        var_r3 = 0;
    }
    M2C_FIELD((arg0 + (arg1 * 2)), s16 *, 0x42) = (s16) (arg2 + (s16) var_r3);
    if ((s32) arg1 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), (s32) arg1, (s32) arg2);
        return;
    }
    fn_8019EA08((u32) &lbl_80217890);
}
