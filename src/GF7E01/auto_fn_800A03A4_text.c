#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_8020B8E0;
extern M2C_UNK lbl_80388B0C;
extern M2C_UNK lbl_80388B14;
extern M2C_UNK lbl_80388B18;
extern M2C_UNK lbl_80388B20;
extern M2C_UNK lbl_80388B24;
extern M2C_UNK lbl_80388B28;
extern const f32 lbl_80388AB4;
extern const f32 lbl_80388AB8;
extern f32 lbl_80388AC0;
extern f32 lbl_80388AC4;
extern const f32 lbl_80388AD0;
extern const f32 lbl_80388AD4;
extern const f32 lbl_80388AE8;

extern void fn_800A8D94(s32 a, s32 b);
extern void fn_800A8DA8(s32 a);
extern s32 fn_800A8E98(u32 a, u32 b, u32 c);
extern void fn_800A1160(u32 a, u32 b, s32 c, f32 d);
extern void fn_800A0FF0(u32 a, u32 b, s32 c, f32 d, f32 e, f32 f);
extern void fn_800A719C(s32 a, s32 b);
extern void fn_800A70F4(f32 a, f32 b);
extern void fn_800A6CF4(...);
extern void fn_800A7134(f32 a, f32 b, f32 c, f32 d);
extern s32 fn_800A9068(void *a);
extern void fn_800A6738(...);
extern s32 fn_800A8278(s32 a, s32 b, s32 c, f32 d);
extern s32 fn_800A6FE8(void *a);
extern s32 fn_800A8534(s32 a);
extern void fn_800A8774(s32 a, s32 b, f32 c);
extern f32 fn_800A8E6C(s32 a, s32 b);
extern void fn_800A8DF0(f32 a, f32 b);

void fn_800A03A4(u32 arg0, u32 *arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_ret_2;
    s32 var_r29;
    s8 var_r28;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_3;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_2;
    if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
        var_r28 = 0x18;
        fn_800A8D94(0, 0);
    } else {
        var_r28 = 0x24;
        fn_800A8D94(0, 0);
    }
    temp_f31 = (f32) var_r28 * lbl_80388AC4;
    fn_800A8DA8((s8) var_r28);
    temp_r3 = fn_800A8E98(arg0, arg2, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU);
    if (temp_r3 == 0) {
        temp_f2 = lbl_80388AB4 - (f32) (var_r28 + 0x28);
        temp_r24 = (s32) (temp_f2 * lbl_80388AC0);
        fn_800A1160(0x10003A0FU, 0x38U, temp_r24, lbl_80388AB8);
        fn_800A0FF0(0x10003A10U, 0x38U, temp_r24 + 0x28, lbl_80388AB8, lbl_80388AB8, temp_f31 * lbl_80388AB8);
        fn_800A1160(0x10003A11U, 0x38U, temp_r24 + var_r28 + 0x28, lbl_80388AB8);
        fn_800A719C(0x46, temp_r24 + 0x30);
        fn_800A70F4(lbl_80388AB8, lbl_80388AB8);
        fn_800A6CF4(0x1F4, &lbl_8020B8E0, arg2);
        return;
    }
    var_r29 = fn_800A9068((void *) temp_r3);
    if ((s32) arg3 != 0) {
        var_r29 += 1;
    }
    temp_r30 = var_r28 * var_r29;
    temp_f2_2 = lbl_80388AB4 - (f32) (temp_r30 + 0x28);
    temp_r24_2 = (s32) (temp_f2_2 * lbl_80388AC0);
    fn_800A1160(0x10003A0FU, 0x38U, temp_r24_2, lbl_80388AB8);
    fn_800A0FF0(0x10003A10U, 0x38U, temp_r24_2 + 0x28, lbl_80388AB8, lbl_80388AB8, (temp_f31 * (f32) var_r29) + lbl_80388AD0);
    fn_800A1160(0x10003A11U, 0x38U, (s32) (lbl_80388AD4 + (f32) (temp_r24_2 + temp_r30 + 0x28)), lbl_80388AB8);
    temp_r30_2 = temp_r24_2 + 0x30;
    fn_800A719C(0x46, temp_r30_2 - 0x18);
    fn_800A70F4(lbl_80388AB8, lbl_80388AB8);
    fn_800A7134(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
    if ((s32) arg3 != 0) {
        temp_r24_3 = temp_r30_2 + ((var_r28 * (var_r29 - 1)) + 0xC);
        fn_800A719C(0xF6, temp_r24_3);
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
            fn_800A6738(&lbl_80388B0C);
        } else {
            fn_800A6738(&lbl_80388B14);
        }
        fn_800A719C(0x164, temp_r24_3);
        if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
            fn_800A6738(&lbl_80388B18);
        } else {
            fn_800A6738(&lbl_80388B20);
        }
        if ((s32) arg3 == 1) {
            var_r4 = 0xD8;
        } else if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
            var_r4 = 0x149;
        } else {
            var_r4 = 0x152;
        }
        fn_800A1160(0x10003A17U, var_r4, temp_r24_3 - 4, farg0);
    }
    fn_800A70F4(lbl_80388AE8, lbl_80388AB8);
    fn_800A8DF0(lbl_80388AE8, lbl_80388AB8);
    fn_800A7134(lbl_80388AB8, lbl_80388AB8, lbl_80388AB8, lbl_80388AB8);
    if ((arg1 == 0) || ((s8) *arg1 == 0)) {
        fn_800A8278(0x1F4U, temp_r3, var_r29, fn_800A8E6C(0x46, temp_r30_2));
    } else {
        temp_ret_2 = fn_800A6FE8((void *) arg1);
        temp_r3_2 = temp_ret_2;
        temp_r3_3 = fn_800A8534(temp_r3);
        temp_r3_4 = (0x1E0 - temp_r3_2) - temp_r3_3;
        temp_r31 = ((s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1) + 0x38;
        fn_800A8774(temp_r3, var_r29, fn_800A8E6C(temp_r31, temp_r30_2));
        fn_800A719C(temp_r3_3 + (temp_r31 + 0xC), temp_r30_2);
        fn_800A6738(&lbl_80388B24, arg1);
        fn_800A719C(temp_r3_2 + (temp_r31 + temp_r3_3 + 0x18), temp_r30_2);
        fn_800A6738(&lbl_80388B28);
    }
    fn_800A70F4(lbl_80388AB8, lbl_80388AB8);
    fn_800A8DF0(lbl_80388AB8, lbl_80388AB8);
}
