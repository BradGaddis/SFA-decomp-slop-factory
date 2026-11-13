#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217BEC;
__declspec(section ".data") extern M2C_UNK lbl_80217C10;
__declspec(section ".data") extern M2C_UNK lbl_80358D30;

extern M2C_UNK fn_8019EA08(...);
extern M2C_UNK fn_801FA8A0(...);
u32 fn_801A5F60(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 *var_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r29;
    s32 var_r31;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r6;
    u16 *var_r3_2;
    u16 temp_r0_3;
    u16 temp_r0_4;
    u32 var_ctr;
    u32 var_ctr_3;
    u8 *temp_r30;
    void *temp_r3;
    u8 *temp_r5;
    u8 *var_r4;
    u32 b0;

    if ((arg0 < 0) || ((s32) arg0 >= 0x100)) {
        fn_8019EA08((u32) &lbl_80217BEC);
        var_r31 = -3;
    } else {
        temp_r3 = (void *)(*((u8 *)&lbl_80358D30 + (arg0 * 4)));
        if (temp_r3 == NULL) {
            fn_8019EA08((u32) &lbl_80217BEC);
            var_r31 = -3;
        } else if (((s32) arg1 < 0) || ((s32) arg1 >= (s32) M2C_FIELD(temp_r3, s32 *, 8))) {
            fn_8019EA08((u32) &lbl_80217C10);
            var_r31 = -3;
        } else {
            var_r31 = 0;
        }
    }
    if (var_r31 < 0) {
        M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
        M2C_FIELD(arg4, M2C_UNK *, 0) = -1;
        M2C_FIELD(arg5, M2C_UNK *, 0) = -1;
        return (u32) var_r31;
    }
    temp_r30 = (unsigned char *) (*((u8 *)&lbl_80358D30 + (arg0 * 4)));
    if ((s32) M2C_FIELD(temp_r30, u8 *, 0xF) == 1) {
        var_r29 = M2C_FIELD(temp_r30, s32 *, 0x118);
        temp_r5 = temp_r30 + 0x11C;
        var_r6 = 0;
        if ((s32) arg1 > 0) {
            temp_r3_2 = arg1 - 8;
            if ((s32) arg1 > 8) {
                var_r4 = temp_r5;
                var_ctr = (u32) (temp_r3_2 + 7) >> 3U;
                if (temp_r3_2 > 0) {
                    do {
                        var_r6 += 8;
                        temp_r0 = M2C_FIELD(var_r4, s32 *, 0x1C);
                        temp_r29 = var_r29 + M2C_FIELD(var_r4, s32 *, 0) + M2C_FIELD(var_r4, s32 *, 4) + M2C_FIELD(var_r4, s32 *, 8) + M2C_FIELD(var_r4, s32 *, 0xC) + M2C_FIELD(var_r4, s32 *, 0x10) + M2C_FIELD(var_r4, s32 *, 0x14) + M2C_FIELD(var_r4, s32 *, 0x18);
                        var_r4 += 0x20;
                        var_r29 = temp_r29 + temp_r0;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            var_r3 = (int *) (temp_r5 + (var_r6 * 4));
            var_ctr_2 = arg1 - var_r6;
            if (var_r6 < (s32) arg1) {
                do {
                    temp_r0_2 = *var_r3;
                    var_r3 += 4;
                    var_r29 += temp_r0_2;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        M2C_FIELD(arg5, M2C_UNK *, 0) = (s32) *(temp_r5 + (arg1 * 4));
    } else {
        var_r29 = (s32) (u16) M2C_FIELD(temp_r30, s32 *, 0x118);
        var_r6 = (s32) (temp_r30 + 0x11A);
        var_r5 = 0;
        if ((s32) arg1 > 0) {
            temp_r3_3 = arg1 - 8;
            if ((s32) arg1 > 8) {
                var_r4_2 = var_r6;
                var_ctr_3 = (u32) (temp_r3_3 + 7) >> 3U;
                if (temp_r3_3 > 0) {
                    do {
                        var_r5 += 8;
                        temp_r0_3 = M2C_FIELD(var_r4_2, u16 *, 0xE);
                        temp_r29_2 = var_r29 + M2C_FIELD(var_r4_2, u16 *, 0) + M2C_FIELD(var_r4_2, u16 *, 2) + M2C_FIELD(var_r4_2, u16 *, 4) + M2C_FIELD(var_r4_2, u16 *, 6) + M2C_FIELD(var_r4_2, u16 *, 8) + M2C_FIELD(var_r4_2, u16 *, 0xA) + M2C_FIELD(var_r4_2, u16 *, 0xC);
                        var_r4_2 += 0x10;
                        var_r29 = temp_r29_2 + temp_r0_3;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
            var_r3_2 = (unsigned short *) (var_r6 + (var_r5 * 2));
            var_ctr_4 = arg1 - var_r5;
            if (var_r5 < (s32) arg1) {
                do {
                    temp_r0_4 = *var_r3_2;
                    var_r3_2 += 2;
                    var_r29 += temp_r0_4;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }
        M2C_FIELD(arg5, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r6 + (arg1 * 2), M2C_UNK *, 0);
    }
    fn_801FA8A0(arg2, (u32) (temp_r30 + 0x10), 0x100U, (u32) var_r6);
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) M2C_FIELD(temp_r30, s32 *, 0x110);
    M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x114) + var_r29);
    return (u32) var_r31;
}
