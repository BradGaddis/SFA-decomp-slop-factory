#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021AD90;

s32 fn_801AA304(u32, u32, u32);
void fn_801E0538(void *, ...);
void fn_801E1238(u32);

u32 fn_801E0D44(u32 arg0) {
    s32 temp_r0;
    s32 var_r0;
    u32 temp_ret;
    u32 var_r3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2C);
    if ((temp_r0 == 0) || (temp_r0 == 0x101)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 0U;
    }
    temp_ret = fn_801AA304(M2C_FIELD(arg0, u32 *, 0x194), M2C_FIELD(arg0, u32 *, 0x198), 0U);
    var_r3 = temp_ret;
    if (var_r3 == 0) {
        fn_801E0538(&lbl_8021AD90);
        fn_801E1238(arg0);
        var_r3 = 0;
    }
    return var_r3;
}
