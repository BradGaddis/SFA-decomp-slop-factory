#include "types.h"

M2C_UNK fn_801B0C68(s32, u32, u32);                 /* extern */
s32 fn_801CEF48(u32);                               /* extern */

typedef struct { u32 w[0x894 / 4]; } Big;

u32 fn_801CE72C(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r4;
    u32 temp_r5;
    u32 temp_r31;
    u32 var_r31;
    u32 var_r3;

    temp_r31 = fn_801D946C(arg0, 0x4BU);
    temp_r5 = fn_801D946C(arg0, 0x4CU);
    if (temp_r31 != 0) {
        ((M2C_UNK (*)(u32, u32, u32)) temp_r31)(temp_r5, arg1, arg2);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x78) != 0) {
        return 0U;
    }
    var_r31 = 0x800;
    if ((s32) arg2 < 0x800) {
        var_r31 = arg2;
    }
    fn_801B0C68(arg0 + 0x10C, arg1, var_r31);
    M2C_FIELD(arg0, u32 *, 0x108) = var_r31;
    fn_801CE62C(arg0 + 0x78);
    M2C_FIELD(arg0, s32 *, 0x930) = (s32) M2C_FIELD(arg0, s32 *, 0x9C);
    M2C_FIELD(arg0, s32 *, 0x934) = (s32) M2C_FIELD(arg0, s32 *, 0xA0);
    M2C_FIELD(arg0, s32 *, 0x938) = (s32) M2C_FIELD(arg0, s32 *, 0xA4);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x34C8) == 0U) {
        var_r3 = 0U;
    } else if (fn_801CEF48(arg0) > 0) {
        var_r3 = 0U;
    } else {
        var_r3 = M2C_FIELD(arg0, u32 *, 0x34C8) + 0xC;
    }
    if (var_r3 != 0U) {
        *(Big *) var_r3 = *(Big *) (arg0 + 0x78);
    }
    return 1U;
}
