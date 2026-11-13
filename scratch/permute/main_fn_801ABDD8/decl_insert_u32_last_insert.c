#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80364774;

u32 fn_801ABDD8(u32 arg0, u32 arg1) {
    void *temp_r6;
    void *temp_r31;
    u8 *temp_r30;
    void **temp_r3;
    u32 temp_r5;
    u32 temp_r4;
    s8 var_r3;
    s32 temp_r29;
    s32 temp_r0;
    u32 b0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    temp_r4 = temp_r0 & 0x7FFFFFFF;
    temp_r5 = temp_r4 >> 0x1FU;
    temp_r30 = (u8 *)&lbl_80364774 + (((s32) (temp_r5 + temp_r4) >> 1) * 0xE8);
    temp_r29 = ((temp_r0 & 1) ^ temp_r5) - temp_r5;
    var_r3 = temp_r29 * 4;
    temp_r31 = temp_r30 + var_r3;
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x70) == 1) {
        temp_r3 = M2C_FIELD((temp_r30 + var_r3), void ***, 0x38);
        temp_r6 = *temp_r3;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, void *, void *), 0x20)(temp_r3, 1, temp_r30 + ((temp_r29 * 8) + 0x50), temp_r6);
        M2C_FIELD(temp_r31, s32 *, 0x70) = 0;
        var_r3 = (s8) M2C_FIELD(temp_r30, u8 *, 3);
        if (temp_r29 == (s32) (var_r3 - 1)) {
            var_r3 = (s8) M2C_FIELD(temp_r30, s32 *, 0x7C);
            M2C_FIELD(temp_r30, s32 *, 0x7C) = (s32) (var_r3 + M2C_FIELD(temp_r30, s32 *, 0x78));
        }
    }
    return (u32) var_r3;
}
