#include "types.h"

M2C_UNK fn_8_37AC(void *, s32);                     /* extern */
extern void fn_8_3120();
extern void fn_8_3304();

void *fn_8_3178(u8 *arg0, s32 arg1, s32 arg2, void *arg3, void *arg4, s32 arg5, void *arg6, s32 arg7, u8 arg_sp8) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;

    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    fn_801EF254((u32) (arg0 + 0x64), (u32) &fn_8_3304, (u32) &fn_8_3120, 0xCU, 9U);
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xE4) = 0;
    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = arg1;
    M2C_FIELD(arg0, void **, 0xD4) = arg3;
    temp_r3 = M2C_FIELD(arg0, void **, 0xD4);
    if (temp_r3 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_r3, void **, 4), M2C_UNK (**)(void *), 0xC)(arg0);
    }
    M2C_FIELD(arg0, void **, 0xD8) = arg4;
    temp_r3_2 = M2C_FIELD(arg0, void **, 0xD8);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_r3_2, void **, 4), M2C_UNK (**)(void *), 0xC)(arg0);
    }
    M2C_FIELD(arg0, s32 *, 0xDC) = arg5;
    M2C_FIELD(arg0, void **, 0xE0) = arg6;
    temp_r3_3 = M2C_FIELD(arg0, void **, 0xE0);
    if (temp_r3_3 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_r3_3, void **, 4), M2C_UNK (**)(void *), 0xC)(arg0);
    }
    fn_8_37AC(arg0 + 8, arg2);
    temp_r3_4 = M2C_FIELD(arg0, void **, 0xE0);
    if (temp_r3_4 != NULL) {
        M2C_FIELD(M2C_FIELD(temp_r3_4, void **, 4), M2C_UNK (**)(), 0x10)();
    }
    M2C_FIELD(arg0, s32 *, 0xF4) = arg7;
    M2C_FIELD(arg0, u8 *, 0xFC) = arg_sp8;
    return arg0;
}
