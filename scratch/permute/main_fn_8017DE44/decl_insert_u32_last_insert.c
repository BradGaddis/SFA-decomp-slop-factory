#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80295AFC;
__declspec(section ".data") extern M2C_UNK lbl_80295B6C;

u32 fn_8017DE44(u32 arg0, u32 arg1) {
    s16 sp2C;
    s16 sp28;
    s32 sp24;
    s32 sp20;
    s16 sp16;
    s16 sp14;
    s32 spC;
    M2C_UNK *sp8;
    u32 temp_r30;
    u32 temp_r3_3;
    void *temp_r3;
    void *temp_r3_2;
    void *var_r30;
    u32 b0;

    temp_r3 = (void *) (fn_8017C340(M2C_FIELD(arg0, u8 **, 0xC) + 0x70));
    var_r30 = temp_r3;
    if (temp_r3 == NULL) {
        var_r30 = (void *) (arg0 + 0x4C);
    }
    if (M2C_FIELD(M2C_FIELD(var_r30, void **, 0), u32 (**)(void *), 0x24)(var_r30) == 0U) {
        M2C_FIELD(var_r30, s16 *, 0x20) = (s16) (M2C_FIELD(var_r30, s16 *, 0x20) + 1);
        return (u32) var_r30;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0xC);
    if ((u32) M2C_FIELD(temp_r3_2, u32 *, 0x68) >= (u32) M2C_FIELD(temp_r3_2, u32 *, 0x64)) {
        return 0U;
    }
    sp8 = &lbl_80295B6C;
    spC = -1;
    sp14 = 0;
    sp16 = 0;
    sp20 = -1;
    sp24 = 0;
    sp28 = 0;
    sp8 = &lbl_80295AFC;
    sp2C = 0;
    temp_r3_3 = fn_8017F3E0((u32) temp_r3_2);
    temp_r30 = temp_r3_3;
    sp8 = &lbl_80295AFC;
    sp8 = &lbl_80295B6C;
    fn_8017D254((s32) temp_r3_3);
    M2C_FIELD(M2C_FIELD(temp_r30, void **, 0), M2C_UNK (**)(u32, u32), 0xC)(temp_r30, arg1);
    M2C_FIELD(temp_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x20) + 1);
    return temp_r30;
}
