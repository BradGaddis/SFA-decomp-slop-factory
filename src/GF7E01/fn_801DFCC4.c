#include "types.h"

__declspec(section ".data") extern char lbl_8021AA54[];

u32 fn_801E0538(char *fmt, ...);

u32 fn_801DFCC4(u32 arg0) {
    s32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 temp_ret;
    u32 var_r3;

    temp_ret = fn_801E5250((s32) arg0);
    if (temp_ret == 0) {
        return fn_801E0538(lbl_8021AA54);
    }
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x7C);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x80);
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x84);
    var_r3 = fn_801E52E4(arg0);
    if (temp_r30 > temp_r29) {
        fn_801D6A94((s32) var_r3, temp_r31);
        var_r3 = (u32) M2C_FIELD(arg0, s32 *, 0x84);
        M2C_FIELD(arg0, s32 *, 0x84) = (s32) (var_r3 + 1);
        M2C_FIELD(arg0, s32 *, 0x80) = (s32) M2C_FIELD(arg0, s32 *, 0x84);
    }
    return var_r3;
}
