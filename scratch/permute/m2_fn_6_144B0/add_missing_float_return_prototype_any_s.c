#include "types.h"

M2C_UNK fn_6_C108(M2C_UNK, M2C_UNK, M2C_UNK *);     /* extern */
u64 fn_6_C1B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern u32 lbl_6_data_D18;
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_BB4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C38;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C40;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C48;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C54;
__declspec(section ".data") extern const f32 lbl_6_rodata_C58;
__declspec(section ".data") extern const f32 lbl_6_rodata_C5C;
__declspec(section ".data") extern const f32 lbl_6_rodata_C60;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_C9C;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CA4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CAC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CB4;
__declspec(section ".data") extern const f32 lbl_6_rodata_CC0;
extern M2C_UNK lbl_8029E460;
extern M2C_UNK lbl_802A2A4C;

void fn_6_144B0(u8 * __restrict arg0, s32 arg2, s32 arg3) {
    u8 *self = arg0;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r25_2;
    s32 temp_r27_2;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_r22;
    s32 var_r23;
    s32 var_r26;
    s8 var_r22_2;
    s8 var_r31;
    u32 temp_r0_4;
    u32 var_r4;
    u8 temp_r0;
    u8 temp_r25;
    u8 temp_r27;
    u8 temp_r3;
    u8 temp_r4;
    u8 temp_r5;
    u8 var_r3;
    u8 var_r3_2;
    u8 *var_r30;
    u8 var_r3_3;

    fn_800A7134((s32) self, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_C9C), ((s32)0), ((s32)0));
    fn_6_C108(0x46, 0x36, &lbl_6_rodata_CA4);
    if ((s32) M2C_FIELD(self, u8 *, 0x50) != 0x72) {
        return;
    }
    var_r31 = 0;
    var_r22 = 0;
    var_r30 = (unsigned char *) (&lbl_8029E460 + 0xDC);
loop_6:
    temp_ret = fn_8001CC7C();
    if (temp_ret > var_r22) {
        temp_r0 = M2C_FIELD(var_r30, u8 *, 0x14);
        if (var_r31 < (s8) temp_r0) {
            var_r31 = (s8) temp_r0;
        }
        var_r22 += 1;
        var_r30 += 0x1B4;
    }
    temp_r5 = M2C_FIELD(self, u8 *, 0x154);
    if ((s8) temp_r5 == (s32) (var_r31 + 2)) {
        fn_801FA8E4((u32) &sp8, (u32) &lbl_6_rodata_CAC, (u32) (s8) temp_r5, ((s32)0));
    } else {
        fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_CB4, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    fn_6_C1B8(0xE0, 0x36, 0x146, &sp8);
    fn_800A1160(0x10020010U, 0x108U, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(self, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800A1160(0x10020011U, 0x1E6U, 0x37U, ((s32)0), ((s32)0), M2C_FIELD(self, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_6_C108(0x28, 0x6A, &lbl_6_rodata_C38);
    fn_6_C108(0xC8, 0x6A, &lbl_6_rodata_C40);
    fn_6_C108(0x1E0, 0x6A, &lbl_6_rodata_C48);
    fn_800A1160(0x10020084U, 0x136U, 0x80U, ((s32)0), ((s32)0), M2C_FIELD(self, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = M2C_BITWISE(f32, fn_800A1160(0x10020085U, 0x136U, 0x184U, ((s32)0), ((s32)0), M2C_FIELD(self, f32 *, 0xB4), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    var_r23 = 0x7FFFFFFF;
    var_r22_2 = 0;
    var_r26 = 0;
    do {
        temp_r25 = *(&lbl_802A2A4C + ((s8) M2C_FIELD(self, u8 *, 0x154) * 0x14) + var_r26);
        if ((s8) temp_r25 < 0) {
            var_r22_2 = 1;
        } else {
            /* add `extern f32 fn_8001CAB4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8001CAB4((s32) (s8) temp_r25);
            var_f1 = M2C_BITWISE(f32, temp_ret_2);
            temp_r4 = M2C_FIELD(self, u8 *, 0x154);
            var_r30 = (unsigned char *) (temp_ret_2);
            if ((s8) (temp_r4 == 0)) {
                temp_r0_2 = M2C_FIELD(var_r30, s32 *, 0x30);
                if (temp_r0_2 < var_r23) {
                    var_r23 = temp_r0_2;
                }
            } else if ((s8) temp_r4 == 1) {
                temp_r0_3 = M2C_FIELD(var_r30, s32 *, 0x34);
                if (temp_r0_3 < var_r23) {
                    var_r23 = temp_r0_3;
                }
            } else if ((s8) temp_r4 == (s32) (var_r31 + 2)) {
                temp_r0_4 = *(self + (((s8) temp_r25 * 4) + 0x170));
                if (temp_r0_4 < (u32) var_r23) {
                    var_r23 = (s32) temp_r0_4;
                }
            } else {
                temp_r0_5 = *(var_r30 + (((s8) temp_r4 * 4) + 0x30));
                if (temp_r0_5 < var_r23) {
                    var_r23 = temp_r0_5;
                }
            }
        }
        temp_r27 = M2C_FIELD(self, u8 *, 0x155);
        if ((var_r26 >= (s8) temp_r27) && ((s32) ((s8) temp_r27 + 7) > var_r26)) {
            fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_C54, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_f31 = (lbl_6_rodata_C5C * (f32) (var_r26 - (s8) temp_r27)) + lbl_6_rodata_C58;
            temp_r27_2 = (s32) temp_f31;
            fn_800A719C(0x28, temp_r27_2);
            fn_800A6CF4(0x32U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800A719C(0x64, temp_r27_2);
            if (var_r22_2 != 0) {

            }
            temp_f1 = M2C_BITWISE(f32, fn_800A6CF4(0x154U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (var_r22_2 != 0) {
                var_r4 = (u32) (u64) fn_801FA8E4((u32) &sp8, lbl_6_data_D18, ((s32)0), ((s32)0));
            } else {
                temp_r3 = M2C_FIELD(self, u8 *, 0x154);
                if ((s32) (var_r31 + 2) == (s8) temp_r3) {
                    var_r4 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    var_r3 = 0;
                    if (((s8) M2C_FIELD(var_r30, u8 *, 0x14) == 0) || ((u16) M2C_FIELD(var_r30, u16 *, 0x62) != 0)) {
                        var_r3 = 1;
                    }
                    if (var_r3 != 0) {

                    }
                } else if ((s8) temp_r3 != 1) {
                    if ((s8) temp_r3 < 1) {
                        if ((s8) temp_r3 < 0) {
                            goto block_54;
                        }
                        var_r4 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        var_r3_2 = 0;
                        if (((s8) M2C_FIELD(var_r30, u8 *, 0x14) == 0) || ((u16) M2C_FIELD(var_r30, u16 *, 0x62) != 0)) {
                            var_r3_2 = 1;
                        }
                        if (var_r3_2 != 0) {

                        }
                    } else {
block_54:
                        temp_r25_2 = (s8) temp_r3 - 2;
                        var_r4 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        if ((temp_r25_2 >= (s8) M2C_FIELD(var_r30, u8 *, 0x14)) || (M2C_FIELD(var_r30, u16 *, 0x64) & (1 << temp_r25_2))) {

                        }
                    }
                } else {
                    var_r4 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) &lbl_6_rodata_BB4, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    var_r3_3 = 0;
                    if (((s8) M2C_FIELD(var_r30, u8 *, 0x6D) == 0) || ((u16) M2C_FIELD(var_r30, u16 *, 0x66) != 0)) {
                        var_r3_3 = 1;
                    }
                    if (var_r3_3 != 0) {

                    }
                }
            }
            fn_800A7134((s32) &lbl_6_rodata_A00, (s32) var_r4, ((s32)0), ((s32)0));
            fn_800A719C((s32) (lbl_6_rodata_C60 - (f32) fn_800A6FE8(&sp8)), temp_r27_2);
            fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) (u64) fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0));
            var_f1 = M2C_BITWISE(f32, fn_800A1160(0x1002007AU, 0x230U, (u32) (s32) (lbl_6_rodata_CC0 + temp_f31), ((s32)0), ((s32)0), lbl_6_rodata_A00, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        }
        var_r26 += 1;
    } while (var_r26 < 0x14);
}
