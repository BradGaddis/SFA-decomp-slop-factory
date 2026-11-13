#include "types.h"

u32 fn_80200828(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r6;
    s32 temp_r7;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r29;
    s32 var_r5;
    u32 temp_r0;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r30;
    u32 var_r31;
    u32 var_r3;
    u8 *var_r7;

    var_r3 = arg0;
    if (arg2 != 0) {
        var_r29 = 0;
        var_r30 = 0;
        if ((s32) arg1 > 0) {
            temp_r6 = arg1 - 8;
            if ((s32) arg1 > 8) {
                var_ctr = (u32) (temp_r6 + 7) >> 3U;
                var_r31 = var_r3;
                if (temp_r6 > 0) {
                    do {
                        var_r30 = var_r30 | (M2C_FIELD(var_r31, u8 *, 0) << ((3 - var_r29) * 8)) | (M2C_FIELD(var_r31, u8 *, 1) << ((3 - (var_r29 + 1)) * 8)) | (M2C_FIELD(var_r31, u8 *, 2) << ((3 - (var_r29 + 2)) * 8)) | (M2C_FIELD(var_r31, u8 *, 3) << (var_r29 * -8)) | (M2C_FIELD(var_r31, u8 *, 4) << ((3 - (var_r29 + 4)) * 8)) | (M2C_FIELD(var_r31, u8 *, 5) << ((3 - (var_r29 + 5)) * 8)) | (M2C_FIELD(var_r31, u8 *, 6) << ((3 - (var_r29 + 6)) * 8)) | (M2C_FIELD(var_r31, u8 *, 7) << ((3 - (var_r29 + 7)) * 8));
                        var_r31 += 8;
                        var_r29 += 8;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            var_r7 = (unsigned char *)(var_r3 + var_r29);
            var_ctr_2 = arg1 - var_r29;
            if (var_r29 < (s32) arg1) {
                do {
                    var_r30 |= *var_r7 << ((3 - var_r29) * 8);
                    var_r7 += 1;
                    var_r29 += 1;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        *(u32 *)0xCC006838 = var_r30;
    }
    M2C_FIELD((void *)0xCC006800, s32 *, 0x34) = (s32) ((arg2 * 4) | 1 | ((arg1 - 1) * 0x10));
    do {

    } while (M2C_FIELD((void *)0xCC006800, s32 *, 0x34) & 1);
    if (arg2 == 0) {
        var_r5 = 0;
        temp_r0 = (unsigned int)(*(void **)0xCC006838);
        if ((s32) arg1 > 0) {
            temp_r7 = arg1 - 8;
            if ((s32) arg1 > 8) {
                var_ctr_3 = (u32) (temp_r7 + 7) >> 3U;
                if (temp_r7 > 0) {
                    do {
                        M2C_FIELD(var_r3, s8 *, 0) = (s8) (temp_r0 >> ((3 - var_r5) * 8));
                        M2C_FIELD(var_r3, s8 *, 1) = (s8) (temp_r0 >> ((3 - (var_r5 + 1)) * 8));
                        M2C_FIELD(var_r3, s8 *, 2) = (s8) (temp_r0 >> ((3 - (var_r5 + 2)) * 8));
                        M2C_FIELD(var_r3, s8 *, 3) = (s8) (temp_r0 >> (var_r5 * -8));
                        M2C_FIELD(var_r3, s8 *, 4) = (s8) (temp_r0 >> ((3 - (var_r5 + 4)) * 8));
                        M2C_FIELD(var_r3, s8 *, 5) = (s8) (temp_r0 >> ((3 - (var_r5 + 5)) * 8));
                        M2C_FIELD(var_r3, s8 *, 6) = (s8) (temp_r0 >> ((3 - (var_r5 + 6)) * 8));
                        M2C_FIELD(var_r3, s8 *, 7) = (s8) (temp_r0 >> ((3 - (var_r5 + 7)) * 8));
                        var_r3 += 8;
                        var_r5 += 8;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
            var_ctr_4 = arg1 - var_r5;
            if (var_r5 < (s32) arg1) {
                do {
                    M2C_FIELD(var_r3, M2C_UNK *, 0) = (s8) (temp_r0 >> ((3 - var_r5) * 8));
                    var_r3 += 1;
                    var_r5 += 1;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }
    }
    return 1U;
}
