#include "types.h"

__declspec(section ".data") extern s32 lbl_802971B8;
__declspec(section ".data") extern s32 lbl_8034AEB0;

u32 fn_801A3164(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 var_r30;
    s32 temp_r29;
    u32 var_r28;
    u32 var_r3;
    void **temp_r3;
    void *__restrict temp_r4;

    fn_801A0FE0(M2C_FIELD(arg0, void **, 8), M2C_FIELD(arg0, s16 *, 0x3E) << 0xB, M2C_FIELD(arg0, s16 *, 0x3C) << 0xB);
    fn_801A1654((s32) M2C_FIELD(arg0, void **, 8), lbl_802971B8);
    fn_801A1670(M2C_FIELD(arg0, void **, 8), 0, 0);
    fn_801A18D8(M2C_FIELD(arg0, void **, 8), 0);
    fn_801A1740((s32) M2C_FIELD(arg0, void **, 8));
    fn_801A1A48((s32) M2C_FIELD(arg0, void **, 8));
    fn_801A1ADC((s32) M2C_FIELD(arg0, void **, 8), (s32) arg1, (s32) arg2, (s32) arg3, (s32) arg4);
    fn_801A1838((s32) M2C_FIELD(arg0, void **, 8));
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x10);
    var_r28 = arg0;
    var_r30 = 0;
    goto loop_2;
block_1:
    temp_r3 = M2C_FIELD(var_r28, void ***, 0x18);
    temp_r4 = *temp_r3;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x14)(temp_r3, temp_r4);
    var_r28 += 4;
    var_r30 += 1;
loop_2:
    if (var_r30 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        goto block_1;
    }
    fn_80198E8C(M2C_FIELD(arg0, void **, 4), temp_r29);
    M2C_FIELD(arg0, s32 *, 0x14) = temp_r29;
    fn_80198DF8((s32) M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg0, s8 *, 1) = 1;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 0x71) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x90) = -1;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
    var_r3 = M2C_FIELD(arg0, u32 *, 0x74);
    if (var_r3 == 0) {
        goto block_5;
    }
    var_r3 = fn_8019D9B4(var_r3);
block_5:
    return var_r3;
}
