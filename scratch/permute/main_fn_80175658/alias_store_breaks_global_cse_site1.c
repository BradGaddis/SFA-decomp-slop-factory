#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FB050;
extern s32 lbl_80386920;

u32 fn_80175658(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r5_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r3;
    u32 var_r4;
    u32 var_r8;
    u8 *temp_r5;
    u8 *temp_r5_2;
    void *temp_r9;
    u8 *var_r5;

    var_r3 = arg0;
    *((s32 *) &var_r4) = arg1;
    var_r8 = arg5;
    temp_r9 = (void *)(M2C_FIELD(((u8 *)&lbl_802FB050 + (lbl_80386920 * 4)), s32 *, 0x28) - 0xC);
    var_r5 = temp_r9;
    if (var_r4 > 0U) {
        temp_r0 = var_r4 >> 2U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                temp_r5 = var_r5 - 0xC;
                M2C_FIELD(var_r5, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0);
                M2C_FIELD(var_r5, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 4);
                M2C_FIELD(var_r5, void **, 4) = temp_r5;
                temp_r5_2 = temp_r5 - 0xC;
                M2C_FIELD(temp_r5, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 8);
                M2C_FIELD(temp_r5, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 0xC);
                M2C_FIELD(temp_r5, void **, 4) = temp_r5_2;
                temp_r5_3 = (unsigned int)(temp_r5_2 - 0xC);
                M2C_FIELD(temp_r5_2, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0x10);
                M2C_FIELD(temp_r5_2, s32 *, 8) = (s32) M2C_FIELD(var_r3, s32 *, 0x14);
                M2C_FIELD(temp_r5_2, u32 *, 4) = temp_r5_3;
                var_r8 = temp_r5_3;
                var_r5 = (unsigned char *)(temp_r5_3 - 0xC);
                M2C_FIELD(var_r8, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0x18);
                temp_r0_2 = M2C_FIELD(var_r3, s32 *, 0x1C);
                var_r3 += 0x20;
                M2C_FIELD(var_r8, s32 *, 8) = temp_r0_2;
                M2C_FIELD(var_r8, void **, 4) = var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 3;
            if (var_r4 != 0) {
                goto block_4;
            }
        } else {
block_4:
            var_ctr_2 = var_r4;
            do {
                var_r8 = (u32) var_r5;
                var_r5 -= 0xC;
                M2C_FIELD(var_r8, s32 *, 0) = (s32) M2C_FIELD(var_r3, s32 *, 0);
                temp_r0_3 = M2C_FIELD(var_r3, s32 *, 4);
                var_r3 += 8;
                M2C_FIELD(var_r8, s32 *, 8) = temp_r0_3;
                M2C_FIELD(var_r8, void **, 4) = var_r5;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    M2C_FIELD(var_r8, void **, -4) = temp_r9;
    temp_r3 = var_r8 - 4;
    M2C_FIELD(((u8 *)&lbl_802FB050 + (lbl_80386920 * 4)), u32 *, 0x28) = temp_r3;
    return temp_r3;
}
